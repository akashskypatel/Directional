#include <directional/geometry/SurfaceArrangement.h>
#include <directional/numerics/ExactGeometry.h>

#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <optional>
#include <vector>

namespace {

using directional::exact_predicates::exact_point;
using directional::exact_predicates::ExactPoint2;
using directional::geometry::SurfaceArrangementNodeOccurrence;
using directional::geometry::SurfaceArrangementProvenance;
using directional::geometry::surface_arrangement_detail::
    cell_primary_published_equal;
using directional::geometry::surface_arrangement_detail::
    halfedge_primary_published_equal;
using directional::geometry::surface_arrangement_detail::
    source_projection_chart_scope_less;
using directional::geometry::surface_arrangement_detail::
    halfedge_rail_primary_index;
using directional::geometry::surface_arrangement_detail::
    has_ambiguous_neighbour;
using directional::geometry::surface_arrangement_detail::
    order_boundary_segments;
using directional::geometry::surface_arrangement_detail::
    node_occurrence_order_key;
using directional::geometry::surface_arrangement_detail::
    same_node_occurrence;
using directional::geometry::surface_arrangement_detail::
    same_provenance_entry;
using directional::geometry::surface_arrangement_detail::
    proposal_occurrence_order_key;
using directional::geometry::surface_arrangement_detail::
    proposal_occurrence_tie_is_ambiguous;
using directional::geometry::surface_arrangement_detail::
    provenance_order_key;
using directional::geometry::surface_arrangement_detail::
    order_exact_wedge_rays;
using directional::geometry::surface_arrangement_detail::
    merge_exact_boundary_witnesses;
using directional::geometry::surface_arrangement_detail::
    agree_fan_candidates;
using directional::geometry::surface_arrangement_detail::
    source_edge_exact_direction;
using directional::geometry::surface_arrangement_detail::
    boundary_bucket_order_key;
using directional::geometry::surface_arrangement_detail::
    boundary_bucket_tie_is_ambiguous;
using directional::geometry::surface_arrangement_detail::
    same_vertex_fan_key;
using directional::geometry::surface_arrangement_detail::
    same_directed_wedge_position;

// Synthetic records with the members the ordering functions read.
struct SyntheticRay {
  int halfedge = -1;
  ExactPoint2 exactDirection;
};

struct SyntheticFan {
  int incoming = -1;
  int sourceRay = -1;
  int target = -1;
  int chart = -1;
  int chartRoot = -1;
  double sourceLeftScore = 0.0;
  double targetLeftScore = 0.0;
  double targetAngle = 0.0;
  double sourceAngle = 0.0;
  bool cyclicWrap = false;
};

struct SyntheticWitness {
  int halfedge = -1;
  double parameter0 = 0.0;
};

// Calls check with every permutation of the indices 0..count-1.
template <typename Check>
void for_each_permutation(const std::size_t count, Check check) {
  std::vector<std::size_t> order(count);
  for (std::size_t index = 0; index < count; ++index) {
    order[index] = index;
  }
  do {
    check(order);
  } while (std::next_permutation(order.begin(), order.end()));
}

TEST(SurfaceArrangementOrdering,
     FaceInteriorRaysOneEleventhRadApartOrderInEveryInputPermutation) {
  // Halfedge ids run opposite to the angular order, so a comparator that falls
  // back to halfedge order inside a tolerance band returns the wrong order.
  const std::vector<SyntheticRay> canonical = {{0, exact_point(1.0, 2.0e-11)},
                                               {1, exact_point(1.0, 1.0e-11)},
                                               {2, exact_point(1.0, 0.0)}};
  for_each_permutation(canonical.size(),
                       [&](const std::vector<std::size_t> &order) {
                         std::vector<SyntheticRay> rays;
                         for (const std::size_t index : order) {
                           rays.push_back(canonical[index]);
                         }
                         EXPECT_TRUE(order_exact_wedge_rays(rays).empty());
                         ASSERT_EQ(rays.size(), 3U);
                         EXPECT_EQ(rays[0].halfedge, 2);
                         EXPECT_EQ(rays[1].halfedge, 1);
                         EXPECT_EQ(rays[2].halfedge, 0);
                       });
}

TEST(SurfaceArrangementOrdering,
     FaceInteriorRaysWithExactlyEqualDirectionsReportTheTie) {
  // (3, 6) and (1, 2) have the same exact direction at different magnitudes.
  const std::vector<SyntheticRay> canonical = {{4, exact_point(3.0, 6.0)},
                                               {5, exact_point(1.0, 2.0)},
                                               {6, exact_point(-1.0, 0.0)}};
  for_each_permutation(
      canonical.size(), [&](const std::vector<std::size_t> &order) {
        std::vector<SyntheticRay> rays;
        for (const std::size_t index : order) {
          rays.push_back(canonical[index]);
        }
        const std::vector<std::size_t> tied = order_exact_wedge_rays(rays);
        ASSERT_EQ(tied.size(), 1U);
        EXPECT_EQ(tied[0], 1U);
        ASSERT_EQ(rays.size(), 3U);
        EXPECT_EQ(rays[2].halfedge, 6);
      });
}

TEST(SurfaceArrangementOrdering,
     BoundarySegmentsOneEleventhApartOrderInEveryInputPermutation) {
  // Halfedge ids run opposite to the parameter order, as above.
  const std::vector<SyntheticWitness> witnesses = {
      {7, 0.5 + 2.0e-11}, {8, 0.5 + 1.0e-11}, {9, 0.5}};
  for_each_permutation(witnesses.size(), [&](const std::vector<std::size_t>
                                                 &order) {
    std::vector<int> ascending(order.begin(), order.end());
    EXPECT_EQ(order_boundary_segments(ascending, witnesses, true), -1);
    ASSERT_EQ(ascending.size(), 3U);
    EXPECT_EQ(witnesses[static_cast<std::size_t>(ascending[0])].halfedge, 9);
    EXPECT_EQ(witnesses[static_cast<std::size_t>(ascending[1])].halfedge, 8);
    EXPECT_EQ(witnesses[static_cast<std::size_t>(ascending[2])].halfedge, 7);

    std::vector<int> descending(order.begin(), order.end());
    EXPECT_EQ(order_boundary_segments(descending, witnesses, false), -1);
    ASSERT_EQ(descending.size(), 3U);
    EXPECT_EQ(witnesses[static_cast<std::size_t>(descending[0])].halfedge, 7);
    EXPECT_EQ(witnesses[static_cast<std::size_t>(descending[1])].halfedge, 8);
    EXPECT_EQ(witnesses[static_cast<std::size_t>(descending[2])].halfedge, 9);
  });
}

TEST(SurfaceArrangementOrdering,
     BoundarySegmentsWithEqualParameterReportTheTie) {
  const std::vector<SyntheticWitness> witnesses = {
      {3, 0.25}, {5, 0.75}, {4, 0.25}};
  for_each_permutation(
      witnesses.size(), [&](const std::vector<std::size_t> &order) {
        std::vector<int> segments(order.begin(), order.end());
        // The first tied segment in sorted order is halfedge 3 (witness 0).
        EXPECT_EQ(order_boundary_segments(segments, witnesses, true), 0);
      });
}

// Provenance record with the members primary selection reads. rail < 0 means
// the record has no rail.
SurfaceArrangementProvenance provenance_at(const int row, const int arc,
                                           const int rail, const double t0,
                                           const double t1) {
  SurfaceArrangementProvenance value;
  value.sourceFace = row;
  value.sourceArc = arc;
  if (rail >= 0) {
    value.railId =
        directional::authority::HardRailId::from_index(rail, 1000).value();
  }
  value.railT0 = t0;
  value.railT1 = t1;
  return value;
}

// Face key of a row: distinct rows have distinct keys.
std::array<int, 3> row_key(const int row) { return {row, row, row}; }

// Face key that maps rows 2 and 3 to one vertex triple (duplicate faces).
std::array<int, 3> duplicate_key(const int row) {
  return row < 2 ? row_key(row) : std::array<int, 3>{1, 2, 3};
}

TEST(SurfaceArrangementOrdering, RailLessTieDoesNotRefuse) {
  // Rail-less minima copy nothing from a rail record, so no tie is refused.
  const std::vector<SurfaceArrangementProvenance> records = {
      provenance_at(0, 1, -1, 0.2, 0.5), provenance_at(0, 2, -1, 0.5, 0.2)};
  for_each_permutation(
      records.size(), [&](const std::vector<std::size_t> &order) {
        std::vector<SurfaceArrangementProvenance> entries;
        for (const std::size_t index : order) {
          entries.push_back(records[index]);
        }
        EXPECT_GE(halfedge_rail_primary_index(entries, row_key), 0);
      });
}

TEST(SurfaceArrangementOrdering, RailTieDifferingInRailParameterRefuses) {
  // Both records carry rail 4 and swap railT0/railT1. The published rail
  // parameters differ, so the tie is refused in every input order.
  const std::vector<SurfaceArrangementProvenance> records = {
      provenance_at(0, 1, 4, 0.2, 0.5), provenance_at(0, 2, 4, 0.5, 0.2)};
  for_each_permutation(
      records.size(), [&](const std::vector<std::size_t> &order) {
        std::vector<SurfaceArrangementProvenance> entries;
        for (const std::size_t index : order) {
          entries.push_back(records[index]);
        }
        EXPECT_EQ(halfedge_rail_primary_index(entries, row_key), -1);
      });
}

TEST(SurfaceArrangementOrdering,
     RailTieWithIdenticalPublishedFieldsDoesNotRefuse) {
  // Duplicate faces (rows 2 and 3) with equal rail fields and different arcs.
  // The rail copies agree, so either record gives the same published rail.
  const std::vector<SurfaceArrangementProvenance> records = {
      provenance_at(2, 1, 4, 0.2, 0.5), provenance_at(3, 9, 4, 0.2, 0.5)};
  for_each_permutation(
      records.size(), [&](const std::vector<std::size_t> &order) {
        std::vector<SurfaceArrangementProvenance> entries;
        for (const std::size_t index : order) {
          entries.push_back(records[index]);
        }
        EXPECT_GE(halfedge_rail_primary_index(entries, duplicate_key), 0);
      });
}

TEST(SurfaceArrangementOrdering, FaceRowPermutationPicksSameRecord) {
  // The vertex triple {1,2,3} is the smaller face. Whichever row holds it, the
  // rail primary is its record (arc 1), in every input order.
  for (const bool swapped : {false, true}) {
    const int rowLow = swapped ? 1 : 0;
    const int rowHigh = 1 - rowLow;
    const auto triple_of_row = [&](const int row) {
      return row == rowLow ? std::array<int, 3>{1, 2, 3}
                           : std::array<int, 3>{5, 6, 7};
    };
    const std::vector<SurfaceArrangementProvenance> records = {
        provenance_at(rowLow, 1, 4, 0.2, 0.5),
        provenance_at(rowHigh, 2, 4, 0.3, 0.6)};
    for_each_permutation(
        records.size(), [&](const std::vector<std::size_t> &order) {
          std::vector<SurfaceArrangementProvenance> entries;
          for (const std::size_t index : order) {
            entries.push_back(records[index]);
          }
          const int primary =
              halfedge_rail_primary_index(entries, triple_of_row);
          ASSERT_GE(primary, 0);
          EXPECT_EQ(entries[static_cast<std::size_t>(primary)].sourceArc, 1);
        });
  }
}

TEST(SurfaceArrangementOrdering, HalfedgePrimaryTieRefusesOnPublishedFace) {
  // sourceFace is published from the halfedge primary, so two duplicate-face
  // records that tie on the key are refused. A record tied with itself is not.
  const SurfaceArrangementProvenance first = provenance_at(2, 9, -1, 0.2, 0.5);
  const SurfaceArrangementProvenance second = provenance_at(3, 9, -1, 0.2, 0.5);
  const auto key = [](const SurfaceArrangementProvenance &value) {
    return provenance_order_key(value, duplicate_key);
  };
  EXPECT_TRUE(has_ambiguous_neighbour(
      std::vector<SurfaceArrangementProvenance>{first, second}, key,
      halfedge_primary_published_equal));
  EXPECT_FALSE(has_ambiguous_neighbour(
      std::vector<SurfaceArrangementProvenance>{first, first}, key,
      halfedge_primary_published_equal));
}

TEST(SurfaceArrangementOrdering,
     CellPrimaryRailParametersPublishedOnlyWithoutRail) {
  // A cell edge copies railT0/railT1 from its primary only when it has no rail
  // record, so the same pair is refused without a rail and not with one.
  const SurfaceArrangementProvenance a = provenance_at(0, 1, -1, 0.2, 0.5);
  const SurfaceArrangementProvenance b = provenance_at(0, 1, -1, 0.5, 0.2);
  EXPECT_FALSE(cell_primary_published_equal(a, b, false));
  EXPECT_TRUE(cell_primary_published_equal(a, b, true));
}

// Node occurrence on the given face row at the given barycentric coordinates.
SurfaceArrangementNodeOccurrence occurrence_at(const int row, const int arc,
                                               const Eigen::RowVector3d &bary) {
  SurfaceArrangementNodeOccurrence value;
  value.sourceFace = row;
  value.sourceArc = arc;
  value.barycentric = bary;
  return value;
}

TEST(SurfaceArrangementOrdering, NodeOccurrenceBarycentricComparesExactly) {
  // Barycentric coordinates 1e-13 apart are two stored points, not one.
  const auto base = occurrence_at(0, 1, Eigen::RowVector3d(0.2, 0.3, 0.5));
  const auto near = occurrence_at(
      0, 1, Eigen::RowVector3d(0.2 + 1.0e-13, 0.3, 0.5 - 1.0e-13));
  EXPECT_FALSE(same_node_occurrence(base, near, row_key));
  EXPECT_FALSE(same_node_occurrence(near, base, row_key));
  EXPECT_TRUE(same_node_occurrence(base, base, row_key));
}

TEST(SurfaceArrangementOrdering, NodeOccurrenceOrderIgnoresFaceRow) {
  // Rows 0 and 1 swap which vertex triple they hold. The occurrence on the
  // smaller triple {1,2,3} (arc 1) orders first in every input order.
  for (const bool swapped : {false, true}) {
    const int rowLow = swapped ? 1 : 0;
    const int rowHigh = 1 - rowLow;
    const auto triple_of_row = [&](const int row) {
      return row == rowLow ? std::array<int, 3>{1, 2, 3}
                           : std::array<int, 3>{5, 6, 7};
    };
    const Eigen::RowVector3d bary(0.2, 0.3, 0.5);
    const std::vector<SurfaceArrangementNodeOccurrence> records = {
        occurrence_at(rowLow, 1, bary), occurrence_at(rowHigh, 2, bary)};
    for_each_permutation(
        records.size(), [&](const std::vector<std::size_t> &order) {
          std::vector<SurfaceArrangementNodeOccurrence> entries;
          for (const std::size_t index : order) {
            entries.push_back(records[index]);
          }
          std::sort(entries.begin(), entries.end(),
                    [&](const SurfaceArrangementNodeOccurrence &a,
                        const SurfaceArrangementNodeOccurrence &b) {
                      return node_occurrence_order_key(a, triple_of_row) <
                             node_occurrence_order_key(b, triple_of_row);
                    });
          EXPECT_EQ(entries.front().sourceArc, 1);
        });
  }
}

TEST(SurfaceArrangementOrdering, ProvenanceEntryParametersComparesExactly) {
  // Each stored source or rail parameter 1e-13 apart makes a distinct entry,
  // so both entries survive. provenance_at sets only the rail parameters, so
  // the source parameters are set here.
  SurfaceArrangementProvenance base = provenance_at(0, 1, -1, 0.2, 0.5);
  base.sourceT0 = 0.2;
  base.sourceT1 = 0.5;
  const auto shifted = [&](double SurfaceArrangementProvenance::*field) {
    SurfaceArrangementProvenance value = base;
    value.*field += 1.0e-13;
    return value;
  };
  for (double SurfaceArrangementProvenance::*const field :
       {&SurfaceArrangementProvenance::sourceT0,
        &SurfaceArrangementProvenance::sourceT1,
        &SurfaceArrangementProvenance::railT0,
        &SurfaceArrangementProvenance::railT1}) {
    EXPECT_FALSE(same_provenance_entry(base, shifted(field), row_key));
    EXPECT_FALSE(same_provenance_entry(shifted(field), base, row_key));
  }
  EXPECT_TRUE(same_provenance_entry(base, base, row_key));
}

TEST(SurfaceArrangementOrdering, ProvenanceEntryMergesOnFaceKeyNotRow) {
  // Rows 0 and 2 hold the same vertex triple, so entries on them merge. The
  // entry on row 3 holds another triple and stays distinct.
  const auto triple_of_row = [](const int row) {
    return row == 3 ? std::array<int, 3>{5, 6, 7} : std::array<int, 3>{1, 2, 3};
  };
  const SurfaceArrangementProvenance value = provenance_at(0, 1, -1, 0.2, 0.5);
  EXPECT_TRUE(same_provenance_entry(
      value, provenance_at(2, 1, -1, 0.2, 0.5), triple_of_row));
  EXPECT_FALSE(same_provenance_entry(
      value, provenance_at(3, 1, -1, 0.2, 0.5), triple_of_row));
}

// Proposal boundary occurrence: the halfedge that carries it.
struct SyntheticOccurrence {
  int halfedge = -1;
  int side = -1;
  int segment = -1;
  double sourceT0 = 0.0;
  double sourceT1 = 0.0;
};

// Sorts the occurrences into proposal order and reports the tie check.
bool sorted_tie_is_ambiguous(std::vector<SyntheticOccurrence> entries) {
  std::sort(entries.begin(), entries.end(),
            [](const SyntheticOccurrence &a, const SyntheticOccurrence &b) {
              return proposal_occurrence_order_key(a) <
                     proposal_occurrence_order_key(b);
            });
  return proposal_occurrence_tie_is_ambiguous(entries);
}

TEST(SurfaceArrangementOrdering,
     ProposalOccurrenceTieOnDistinctHalfedgesRefuses) {
  // Two halfedges claim the same side, segment and interval. The order cannot
  // say which one is the successor, so the tie is refused in every input order.
  const std::vector<SyntheticOccurrence> records = {
      {4, 0, 2, 0.2, 0.5}, {7, 0, 2, 0.2, 0.5}};
  for_each_permutation(
      records.size(), [&](const std::vector<std::size_t> &order) {
        std::vector<SyntheticOccurrence> entries;
        for (const std::size_t index : order) {
          entries.push_back(records[index]);
        }
        EXPECT_TRUE(sorted_tie_is_ambiguous(entries));
      });
}

TEST(SurfaceArrangementOrdering, ProposalOccurrenceSameHalfedgeDoesNotRefuse) {
  // A repeated record of one halfedge is removed by the caller, not refused.
  const std::vector<SyntheticOccurrence> records = {
      {4, 0, 2, 0.2, 0.5}, {4, 0, 2, 0.2, 0.5}};
  EXPECT_FALSE(sorted_tie_is_ambiguous(records));
}

TEST(SurfaceArrangementOrdering, ProposalOccurrenceIntervalComparesExactly) {
  // Intervals 1e-13 apart are not a tie: the earlier interval orders first in
  // every input order, whichever halfedge carries it.
  const std::vector<SyntheticOccurrence> records = {
      {4, 0, 2, 0.2, 0.5}, {7, 0, 2, 0.2 + 1.0e-13, 0.5}};
  for_each_permutation(
      records.size(), [&](const std::vector<std::size_t> &order) {
        std::vector<SyntheticOccurrence> entries;
        for (const std::size_t index : order) {
          entries.push_back(records[index]);
        }
        EXPECT_FALSE(sorted_tie_is_ambiguous(entries));
        std::sort(entries.begin(), entries.end(),
                  [](const SyntheticOccurrence &a,
                     const SyntheticOccurrence &b) {
                    return proposal_occurrence_order_key(a) <
                           proposal_occurrence_order_key(b);
                  });
        EXPECT_EQ(entries.front().halfedge, 4);
      });
}

// Boundary witness of one halfedge with the fields the merge reads.
struct SyntheticBoundaryWitness {
  int loop = -1;
  int edgeOrder = -1;
  std::optional<int> sourceEdgeKey;
  std::optional<int> sourceTopologyRegion;
  std::optional<int> sourceChart;
  int side = 0;
  int sourceFace = -1;
  double parameter0 = 0.0;
  double parameter1 = 0.0;
};

SyntheticBoundaryWitness boundary_witness(const int sourceFace,
                                          const double parameter0,
                                          const double parameter1) {
  SyntheticBoundaryWitness value;
  value.loop = 2;
  value.edgeOrder = 1;
  value.sourceEdgeKey = 7;
  value.sourceTopologyRegion = 0;
  value.sourceChart = 3;
  value.side = 1;
  value.sourceFace = sourceFace;
  value.parameter0 = parameter0;
  value.parameter1 = parameter1;
  return value;
}

std::size_t merged_boundary_witness_count(
    const std::vector<SyntheticBoundaryWitness> &records,
    const std::vector<std::size_t> &order) {
  std::vector<SyntheticBoundaryWitness> entries;
  for (const std::size_t index : order) {
    entries.push_back(records[index]);
  }
  return merge_exact_boundary_witnesses(entries);
}

TEST(SurfaceArrangementOrdering, BoundaryWitnessParametersComparesExactly) {
  // Parameters 1e-13 apart are two witnesses in every input order. A 1e12
  // quantized key would merge them and hide the contradiction.
  const std::vector<SyntheticBoundaryWitness> records = {
      boundary_witness(4, 0.25, 0.5), boundary_witness(9, 0.25 + 1.0e-13, 0.5)};
  for_each_permutation(records.size(),
                       [&](const std::vector<std::size_t> &order) {
                         EXPECT_EQ(merged_boundary_witness_count(records, order),
                                   2U);
                       });
}

TEST(SurfaceArrangementOrdering, BoundaryWitnessExactTieMergesWithoutRefusal) {
  // Witnesses that differ only in the source face are one record: nothing
  // reads that field after selection, so the merge must not refuse.
  const std::vector<SyntheticBoundaryWitness> records = {
      boundary_witness(4, 0.25, 0.5), boundary_witness(9, 0.25, 0.5)};
  for_each_permutation(records.size(),
                       [&](const std::vector<std::size_t> &order) {
                         EXPECT_EQ(merged_boundary_witness_count(records, order),
                                   1U);
                       });
}

TEST(SurfaceArrangementOrdering, BoundaryWitnessSideDifferenceStaysDistinct) {
  // A published difference (the side) keeps two witnesses apart in every
  // input order, so the caller refuses ContradictoryBoundarySide.
  SyntheticBoundaryWitness other = boundary_witness(9, 0.25, 0.5);
  other.side = -1;
  const std::vector<SyntheticBoundaryWitness> records = {
      boundary_witness(4, 0.25, 0.5), other};
  for_each_permutation(records.size(),
                       [&](const std::vector<std::size_t> &order) {
                         EXPECT_EQ(merged_boundary_witness_count(records, order),
                                   2U);
                       });
}

// Source-edge frame: the edge runs from (0,0,0) to (1,0,0) and its face's
// third vertex is (0,1,0), so the stored displacement (x, y, 0) has edge-frame
// direction (x, y).
using directional::exact_predicates::ExactPoint3;

ExactPoint3 edge_displacement(const double x, const double y) {
  return exact_point(Eigen::Vector3d(x, y, 0.0));
}

ExactPoint2 source_edge_direction(const double x, const double y,
                                  const bool lowToHigh) {
  return source_edge_exact_direction(
      edge_displacement(x, y), exact_point(Eigen::Vector3d(0.0, 0.0, 0.0)),
      exact_point(Eigen::Vector3d(1.0, 0.0, 0.0)),
      exact_point(Eigen::Vector3d(0.0, 1.0, 0.0)), lowToHigh);
}

TEST(SurfaceArrangementOrdering, SourceEdgeRoundingOffsetIsTheEdgeDirection) {
  // The two faces sharing a source edge decode one halfedge's endpoints with
  // different binary64 rounding. The offset from the edge line is then a
  // rounding-size positive value in one face and zero in the other, and the
  // two directions must agree. The values are from a holed-plane run.
  const ExactPoint2 fromFirstFace = source_edge_direction(
      -2.0526695296636949e-3, 1.3552527156068805e-20, true);
  const ExactPoint2 fromSecondFace =
      source_edge_direction(-2.0526695296636897e-3, 0.0, true);
  EXPECT_EQ(directional::exact_predicates::exact_direction_compare(
                fromFirstFace, fromSecondFace),
            0);
  // An offset far above the rounding bound is a real direction.
  const ExactPoint2 offPlane = source_edge_direction(-2.0e-3, 1.0e-9, true);
  EXPECT_NE(directional::exact_predicates::exact_direction_compare(
                offPlane, fromSecondFace),
            0);
}

TEST(SurfaceArrangementOrdering,
     SourceEdgeRaysOneEleventhRadApartOrderInEveryInputPermutation) {
  // Halfedge ids run opposite to the angular order.
  const std::vector<SyntheticRay> canonical = {
      {0, source_edge_direction(1.0, 2.0e-11, true)},
      {1, source_edge_direction(1.0, 1.0e-11, true)},
      {2, source_edge_direction(1.0, 0.0, true)}};
  for_each_permutation(canonical.size(),
                       [&](const std::vector<std::size_t> &order) {
                         std::vector<SyntheticRay> rays;
                         for (const std::size_t index : order) {
                           rays.push_back(canonical[index]);
                         }
                         EXPECT_TRUE(order_exact_wedge_rays(rays).empty());
                         ASSERT_EQ(rays.size(), 3U);
                         EXPECT_EQ(rays[0].halfedge, 2);
                         EXPECT_EQ(rays[1].halfedge, 1);
                         EXPECT_EQ(rays[2].halfedge, 0);
                       });
}

TEST(SurfaceArrangementOrdering,
     SourceEdgeComplementFaceReflectsTheAngularOrder) {
  // On the face that does not traverse low to high the angle is the clockwise
  // complement, so the same directions order by their reflections.
  const std::vector<SyntheticRay> canonical = {
      {0, source_edge_direction(1.0, 2.0e-11, false)},
      {1, source_edge_direction(1.0, 1.0e-11, false)},
      {2, source_edge_direction(1.0, 0.0, false)}};
  for_each_permutation(canonical.size(),
                       [&](const std::vector<std::size_t> &order) {
                         std::vector<SyntheticRay> rays;
                         for (const std::size_t index : order) {
                           rays.push_back(canonical[index]);
                         }
                         EXPECT_TRUE(order_exact_wedge_rays(rays).empty());
                         ASSERT_EQ(rays.size(), 3U);
                         EXPECT_EQ(rays[0].halfedge, 2);
                         EXPECT_EQ(rays[1].halfedge, 0);
                         EXPECT_EQ(rays[2].halfedge, 1);
                       });
}

TEST(SurfaceArrangementOrdering,
     SourceEdgeRaysWithExactlyEqualDirectionsReportTheTie) {
  // (1, 1) and (2, 2) have the same exact direction at different magnitudes.
  const std::vector<SyntheticRay> canonical = {
      {4, source_edge_direction(1.0, 1.0, true)},
      {5, source_edge_direction(2.0, 2.0, true)},
      {6, source_edge_direction(-1.0, 0.0, true)}};
  for_each_permutation(
      canonical.size(), [&](const std::vector<std::size_t> &order) {
        std::vector<SyntheticRay> rays;
        for (const std::size_t index : order) {
          rays.push_back(canonical[index]);
        }
        const std::vector<std::size_t> tied = order_exact_wedge_rays(rays);
        ASSERT_EQ(tied.size(), 1U);
        EXPECT_EQ(tied[0], 1U);
        ASSERT_EQ(rays.size(), 3U);
        EXPECT_EQ(rays[2].halfedge, 6);
      });
}

SyntheticFan fan_candidate(const int chart, const double targetAngle,
                           const double sourceAngle,
                           const double sourceLeftScore) {
  SyntheticFan fan;
  fan.incoming = 1;
  fan.sourceRay = 2;
  fan.target = 3;
  fan.chart = chart;
  fan.chartRoot = 5;
  fan.targetAngle = targetAngle;
  fan.sourceAngle = sourceAngle;
  fan.sourceLeftScore = sourceLeftScore;
  fan.targetLeftScore = 0.25;
  return fan;
}

TEST(SurfaceArrangementOrdering,
     FanCandidatesOneIdentityWithNearEqualAnglesAgreeWithoutRefusal) {
  // The angles are not published, so a 1e-13 difference merges silently and
  // the smaller angle fixes the order in every input permutation.
  const std::vector<SyntheticFan> canonical = {
      fan_candidate(4, 1.0 + 1.0e-13, 2.0, 0.5),
      fan_candidate(4, 1.0, 2.0, 0.5)};
  for_each_permutation(canonical.size(),
                       [&](const std::vector<std::size_t> &order) {
                         std::vector<SyntheticFan> fans;
                         for (const std::size_t index : order) {
                           fans.push_back(canonical[index]);
                         }
                         const auto agreement = agree_fan_candidates(fans);
                         EXPECT_FALSE(agreement.scoreConflict);
                         ASSERT_EQ(agreement.agreeing.size(), 1U);
                         EXPECT_EQ(agreement.agreeing.front().targetAngle,
                                   1.0);
                       });
}

TEST(SurfaceArrangementOrdering,
     FanCandidatesOneIdentityWithScoresApartByMoreThanTheToleranceConflict) {
  const std::vector<SyntheticFan> canonical = {
      fan_candidate(4, 1.0, 2.0, 0.5), fan_candidate(4, 1.0, 2.0, 0.5 + 1.0e-8)};
  for_each_permutation(canonical.size(),
                       [&](const std::vector<std::size_t> &order) {
                         std::vector<SyntheticFan> fans;
                         for (const std::size_t index : order) {
                           fans.push_back(canonical[index]);
                         }
                         EXPECT_TRUE(agree_fan_candidates(fans).scoreConflict);
                       });
}

TEST(SurfaceArrangementOrdering,
     FanCandidatesWithDifferentChartsStayDistinct) {
  const std::vector<SyntheticFan> fans = {
      fan_candidate(4, 1.0, 2.0, 0.5), fan_candidate(7, 1.0, 2.0, 0.5)};
  const auto agreement = agree_fan_candidates(fans);
  EXPECT_FALSE(agreement.scoreConflict);
  EXPECT_EQ(agreement.agreeing.size(), 2U);
}

namespace detail = directional::geometry::surface_arrangement_detail;

struct VertexRay {
  int halfedge = -1;
  int fanOrder = 0;
  ExactPoint2 exactDirection;
};

// A ray at barycentric corner coefficients (start, end) of face `order` in a
// fan of `faceCount` faces, with its canonical key applied.
VertexRay fan_ray(const int halfedge, const int order, const int faceCount,
                  const bool closed, const double start, const double end) {
  const detail::VertexFanKey key = detail::canonical_vertex_fan_key(
      order, faceCount, closed,
      detail::vertex_corner_exact_direction(start, end));
  return {halfedge, key.fanOrder, key.corner};
}

std::vector<int> sorted_halfedges(std::vector<VertexRay> rays,
                                  std::vector<std::size_t> *ties = nullptr) {
  const std::vector<std::size_t> tied =
      detail::order_exact_vertex_fan_rays(rays);
  if (ties != nullptr) {
    *ties = tied;
  }
  std::vector<int> halfedges;
  for (const VertexRay &ray : rays) {
    halfedges.push_back(ray.halfedge);
  }
  return halfedges;
}

TEST(SurfaceArrangementOrdering, VertexFanWithinCornerNearDirectionsOrder) {
  std::vector<std::size_t> ties;
  const std::vector<VertexRay> rays = {
      fan_ray(0, 0, 3, false, 1.0, 2.0e-11),
      fan_ray(1, 0, 3, false, 1.0, 1.0e-11)};
  EXPECT_EQ(sorted_halfedges(rays, &ties), (std::vector<int>{1, 0}));
  EXPECT_TRUE(ties.empty());
}

TEST(SurfaceArrangementOrdering, VertexFanOneUlpApartOrdersWithoutTie) {
  std::vector<std::size_t> ties;
  const double base = 0.5;
  const double next = std::nextafter(base, 1.0);
  const std::vector<VertexRay> rays = {
      fan_ray(0, 0, 3, false, 1.0, next), fan_ray(1, 0, 3, false, 1.0, base)};
  EXPECT_EQ(sorted_halfedges(rays, &ties), (std::vector<int>{1, 0}));
  EXPECT_TRUE(ties.empty());
}

TEST(SurfaceArrangementOrdering, VertexFanStartCoefficientBelowQuantumOrders) {
  // The start coefficients differ by 2e-11, so both round to the same 1e-10
  // grid point. The larger start has the smaller corner angle and comes first.
  std::vector<std::size_t> ties;
  const double start = 0.5;
  const std::vector<VertexRay> rays = {
      fan_ray(0, 0, 3, false, start, 0.5),
      fan_ray(1, 0, 3, false, start + 2.0e-11, 0.5)};
  EXPECT_EQ(sorted_halfedges(rays, &ties), (std::vector<int>{1, 0}));
  EXPECT_TRUE(ties.empty());
}

TEST(SurfaceArrangementOrdering, VertexFanOrderDominatesCornerDirection) {
  std::vector<std::size_t> ties;
  const std::vector<VertexRay> rays = {
      fan_ray(0, 1, 3, false, 1.0, 0.0),
      fan_ray(1, 0, 3, false, 0.2, 0.9)};
  EXPECT_EQ(sorted_halfedges(rays, &ties), (std::vector<int>{1, 0}));
  EXPECT_TRUE(ties.empty());
}

TEST(SurfaceArrangementOrdering, VertexFanSharedEdgeFromBothSidesIsOneKey) {
  // Face 0 reaches the shared edge through its end edge; face 1 through its
  // start edge. Both must carry the key of face 1's start edge.
  std::vector<std::size_t> ties;
  const std::vector<VertexRay> rays = {
      fan_ray(0, 0, 3, false, 0.0, 0.5), fan_ray(1, 1, 3, false, 1.0, 0.0)};
  sorted_halfedges(rays, &ties);
  EXPECT_EQ(ties.size(), 1U);
}

TEST(SurfaceArrangementOrdering, VertexFanNegativeCoefficientClampsToSharedEdge) {
  std::vector<std::size_t> ties;
  const std::vector<VertexRay> rays = {
      fan_ray(0, 0, 3, false, -1.0e-17, 0.5), fan_ray(1, 1, 3, false, 1.0, 0.0)};
  sorted_halfedges(rays, &ties);
  EXPECT_EQ(ties.size(), 1U);
}

TEST(SurfaceArrangementOrdering, VertexFanSharedEdgeOrdersBeforeNextFaceInterior) {
  std::vector<std::size_t> ties;
  const std::vector<VertexRay> rays = {
      fan_ray(0, 1, 3, false, 1.0, 1.0e-11), fan_ray(1, 0, 3, false, 0.0, 0.5)};
  EXPECT_EQ(sorted_halfedges(rays, &ties), (std::vector<int>{1, 0}));
  EXPECT_TRUE(ties.empty());
}

TEST(SurfaceArrangementOrdering, VertexFanClosedLastEdgeWrapsToFirstFace) {
  std::vector<std::size_t> ties;
  const std::vector<VertexRay> rays = {
      fan_ray(0, 2, 3, true, 0.0, 0.5), fan_ray(1, 0, 3, true, 1.0, 0.0)};
  sorted_halfedges(rays, &ties);
  EXPECT_EQ(ties.size(), 1U);
}

TEST(SurfaceArrangementOrdering, VertexFanOpenLastEdgeStaysLast) {
  std::vector<std::size_t> ties;
  const std::vector<VertexRay> rays = {
      fan_ray(0, 2, 3, false, 0.0, 0.5), fan_ray(1, 1, 3, false, 0.0, 0.5)};
  EXPECT_EQ(rays[0].fanOrder, 2);
  EXPECT_EQ(rays[1].fanOrder, 2);
  EXPECT_EQ(sorted_halfedges(rays, &ties), (std::vector<int>{1, 0}));
  EXPECT_TRUE(ties.empty());
}

TEST(SurfaceArrangementOrdering, VertexFanExactDirectionTieRefuses) {
  std::vector<std::size_t> ties;
  const std::vector<VertexRay> rays = {
      fan_ray(0, 1, 3, false, 1.0, 0.5), fan_ray(1, 1, 3, false, 1.0, 0.5)};
  sorted_halfedges(rays, &ties);
  EXPECT_EQ(ties.size(), 1U);
}

directional::geometry::SourceProjectionChart projection_chart(
    const std::int64_t chartIndex, const std::int64_t a, const std::int64_t b,
    const std::int64_t c) {
  const auto vertex = [](const std::int64_t index) {
    return directional::authority::SourceVertexId::from_index(index, 32U)
        .value();
  };
  return directional::geometry::SourceProjectionChart(
      directional::authority::FieldChartId::from_index(chartIndex, 8U).value(),
      directional::authority::SourceFaceTopologyKey::make(
          {vertex(a), vertex(b), vertex(c)})
          .value());
}

TEST(SurfaceArrangementOrdering, SourceChartOrderIgnoresRowNumbering) {
  const auto lowerChart = projection_chart(0, 0, 1, 2);
  const auto higherChart = projection_chart(1, 3, 4, 5);
  EXPECT_TRUE(source_projection_chart_scope_less(7, lowerChart, 2, higherChart));
  EXPECT_FALSE(source_projection_chart_scope_less(2, higherChart, 7, lowerChart));
}

TEST(SurfaceArrangementOrdering, SourceChartOrderUsesFaceTopologyNotRow) {
  const auto lowerFace = projection_chart(0, 0, 1, 2);
  const auto higherFace = projection_chart(0, 0, 1, 3);
  EXPECT_TRUE(source_projection_chart_scope_less(7, lowerFace, 2, higherFace));
  EXPECT_FALSE(source_projection_chart_scope_less(2, higherFace, 7, lowerFace));
}

TEST(SurfaceArrangementOrdering, SourceChartOrderTiesByRowOnlyForSameChart) {
  const auto chart = projection_chart(0, 0, 1, 2);
  EXPECT_TRUE(source_projection_chart_scope_less(1, chart, 2, chart));
  EXPECT_FALSE(source_projection_chart_scope_less(2, chart, 1, chart));
  EXPECT_FALSE(source_projection_chart_scope_less(1, chart, 1, chart));
}


// Mirrors the fields that the boundary bucket keys read from a witness.
struct BucketWitness {
  int halfedge = -1;
  int loop = 0;
  int edgeOrder = 0;
  std::optional<int> sourceEdgeKey;
  std::optional<int> sourceTopologyRegion;
  std::optional<int> sourceChart;
  int side = 0;
  double parameter0 = 0.0;
  double parameter1 = 0.0;
  double low = 0.0;
  double high = 0.0;
};

BucketWitness bucket_at(const int halfedge, const double high,
                        const double parameter1) {
  BucketWitness value;
  value.halfedge = halfedge;
  value.low = 0.25;
  value.high = high;
  value.parameter1 = parameter1;
  return value;
}

TEST(SurfaceArrangementOrdering, BoundaryBucketTieDifferingInPublishedFieldRefuses) {
  // Same exact (low, high) interval, different published parameter1: the
  // tie has no published order in either argument order.
  const BucketWitness a = bucket_at(1, 0.5, 0.5);
  const BucketWitness b = bucket_at(2, 0.5, 0.7);
  EXPECT_TRUE(boundary_bucket_tie_is_ambiguous(a, b));
  EXPECT_TRUE(boundary_bucket_tie_is_ambiguous(b, a));
}

TEST(SurfaceArrangementOrdering, BoundaryBucketTieOnSameRecordDoesNotRefuse) {
  // Records that differ only in the halfedge id are one published record:
  // the halfedge id is not part of the bucket key and never refuses.
  const BucketWitness a = bucket_at(1, 0.5, 0.5);
  const BucketWitness b = bucket_at(2, 0.5, 0.5);
  EXPECT_EQ(boundary_bucket_order_key(a), boundary_bucket_order_key(b));
  EXPECT_FALSE(boundary_bucket_tie_is_ambiguous(a, b));
  EXPECT_FALSE(boundary_bucket_tie_is_ambiguous(b, a));
}

TEST(SurfaceArrangementOrdering, BoundaryBucketIntervalDifferenceIsNotATie) {
  // Different high values are ordered by the interval, not refused as a tie.
  const BucketWitness a = bucket_at(1, 0.5, 0.5);
  const BucketWitness b = bucket_at(2, 0.6, 0.7);
  EXPECT_FALSE(boundary_bucket_tie_is_ambiguous(a, b));
}

TEST(SurfaceArrangementOrdering, BoundaryBucketAdjacentCheckFindsAmbiguityInEveryOrder) {
  // One ambiguous record among an identical pair: sorted by the bucket key,
  // the mixed pair is adjacent in every input order.
  const std::vector<BucketWitness> records = {
      bucket_at(1, 0.5, 0.5), bucket_at(2, 0.5, 0.5), bucket_at(3, 0.5, 0.7)};
  for_each_permutation(
      records.size(), [&](const std::vector<std::size_t> &order) {
        std::vector<BucketWitness> bucket;
        for (const std::size_t index : order) {
          bucket.push_back(records[index]);
        }
        std::sort(bucket.begin(), bucket.end(),
                  [](const BucketWitness &lhs, const BucketWitness &rhs) {
                    return boundary_bucket_order_key(lhs) <
                           boundary_bucket_order_key(rhs);
                  });
        bool ambiguous = false;
        for (std::size_t index = 1; index < bucket.size(); ++index) {
          ambiguous = ambiguous ||
                      boundary_bucket_tie_is_ambiguous(bucket[index - 1U],
                                                       bucket[index]);
        }
        EXPECT_TRUE(ambiguous);
      });
}

struct VertexWitness {
  int fanOrder = 0;
  directional::exact_predicates::ExactPoint2 exactDirection =
      exact_point(0.5, 0.5);
  double localParameter = 0.0;
  directional::geometry::SourceEntityKind kind =
      directional::geometry::SourceEntityKind::SourceVertex;
};

TEST(SurfaceArrangementOrdering, VertexFanKeyIgnoresLocalParameter) {
  // Same fan order and exact corner: the witnesses are one fan position even
  // though their local parameters differ.
  VertexWitness a;
  a.exactDirection = exact_point(0.25, 0.75);
  a.localParameter = 0.3;
  VertexWitness b = a;
  b.localParameter = 0.8;
  EXPECT_TRUE(same_vertex_fan_key(a, b));
  EXPECT_TRUE(same_directed_wedge_position(a, b));
}

TEST(SurfaceArrangementOrdering, VertexFanKeyRefusesCornerBelowParameterTolerance) {
  // The corners differ by 1e-13, far below the old 1e-10 parameter tolerance,
  // yet the exact fan keys differ and the witnesses are not the same position.
  VertexWitness a;
  a.exactDirection = exact_point(0.25, 0.75);
  VertexWitness b = a;
  b.exactDirection = exact_point(0.25 + 1.0e-13, 0.75 - 1.0e-13);
  EXPECT_FALSE(same_vertex_fan_key(a, b));
  EXPECT_FALSE(same_directed_wedge_position(a, b));
}

TEST(SurfaceArrangementOrdering, VertexFanKeyDiffersByFanOrder) {
  VertexWitness a;
  VertexWitness b = a;
  b.fanOrder = 1;
  EXPECT_FALSE(same_vertex_fan_key(a, b));
}

detail::Segment2 segment_on(const int row, const int arc, const double startX) {
  detail::Segment2 segment;
  segment.sourceFace = row;
  segment.sourceArc = arc;
  segment.start = Eigen::Vector2d(startX, 0.25);
  segment.end = Eigen::Vector2d(0.75, 0.25);
  return segment;
}

TEST(SurfaceArrangementOrdering, SegmentOrderIgnoresFaceRow) {
  // Rows 0 and 1 swap which vertex triple they hold. The segment on the
  // smaller triple {1,2,3} (arc 1) orders first in every input order.
  for (const bool swapped : {false, true}) {
    const int rowLow = swapped ? 1 : 0;
    const int rowHigh = 1 - rowLow;
    const auto triple_of_row = [&](const int row) {
      return row == rowLow ? std::array<int, 3>{1, 2, 3}
                           : std::array<int, 3>{5, 6, 7};
    };
    const std::vector<detail::Segment2> records = {
        segment_on(rowLow, 1, 0.1), segment_on(rowHigh, 2, 0.1)};
    for_each_permutation(
        records.size(), [&](const std::vector<std::size_t> &order) {
          std::vector<detail::Segment2> entries;
          for (const std::size_t index : order) {
            entries.push_back(records[index]);
          }
          std::sort(entries.begin(), entries.end(),
                    [&](const detail::Segment2 &a, const detail::Segment2 &b) {
                      return detail::segment_order_key(a, triple_of_row) <
                             detail::segment_order_key(b, triple_of_row);
                    });
          EXPECT_EQ(entries.front().sourceArc, 1);
        });
  }
}

TEST(SurfaceArrangementOrdering, SegmentOrderComparesEndpointsExactly) {
  // The starts differ by 1e-11, which rounds to the same 1e-10 step, so a
  // quantized comparison would tie and fall through to the arc index. The
  // smaller exact start carries the larger arc index, so only an exact
  // comparison orders it first.
  const auto identity = [](const int) { return std::array<int, 3>{1, 2, 3}; };
  const std::vector<detail::Segment2> records = {
      segment_on(0, 1, 0.5 + 1.0e-11), segment_on(0, 2, 0.5)};
  for_each_permutation(
      records.size(), [&](const std::vector<std::size_t> &order) {
        std::vector<detail::Segment2> entries;
        for (const std::size_t index : order) {
          entries.push_back(records[index]);
        }
        std::sort(entries.begin(), entries.end(),
                  [&](const detail::Segment2 &a, const detail::Segment2 &b) {
                    return detail::segment_order_key(a, identity) <
                           detail::segment_order_key(b, identity);
                  });
        EXPECT_EQ(entries.front().sourceArc, 2);
      });
}

TEST(SurfaceArrangementOrdering, SegmentOrderUsesExactCarrierBeforeArc) {
  // Equal stored endpoints: the segment with no exact start carrier orders
  // before the carried one even though its arc index is larger.
  const auto identity = [](const int) { return std::array<int, 3>{1, 2, 3}; };
  detail::Segment2 bare = segment_on(0, 2, 0.5);
  detail::Segment2 carried = segment_on(0, 1, 0.5);
  carried.startExactPoint =
      directional::authority::SourceVertexId::from_index(4, 32U).value();
  const std::vector<detail::Segment2> records = {bare, carried};
  for_each_permutation(
      records.size(), [&](const std::vector<std::size_t> &order) {
        std::vector<detail::Segment2> entries;
        for (const std::size_t index : order) {
          entries.push_back(records[index]);
        }
        std::sort(entries.begin(), entries.end(),
                  [&](const detail::Segment2 &a, const detail::Segment2 &b) {
                    return detail::segment_order_key(a, identity) <
                           detail::segment_order_key(b, identity);
                  });
        EXPECT_EQ(entries.front().sourceArc, 2);
      });
}

TEST(SurfaceArrangementOrdering, SegmentOrderTotalOverPublishedFields) {
  // Records equal in every field up to sourceArc differ only in railT0. That
  // published field decides the order in every input order.
  const auto identity = [](const int) { return std::array<int, 3>{1, 2, 3}; };
  detail::Segment2 low = segment_on(0, 1, 0.5);
  low.railT0 = 0.25;
  detail::Segment2 high = segment_on(0, 1, 0.5);
  high.railT0 = 0.75;
  const std::vector<detail::Segment2> records = {high, low};
  for_each_permutation(
      records.size(), [&](const std::vector<std::size_t> &order) {
        std::vector<detail::Segment2> entries;
        for (const std::size_t index : order) {
          entries.push_back(records[index]);
        }
        std::sort(entries.begin(), entries.end(),
                  [&](const detail::Segment2 &a, const detail::Segment2 &b) {
                    return detail::segment_order_key(a, identity) <
                           detail::segment_order_key(b, identity);
                  });
        EXPECT_DOUBLE_EQ(entries.front().railT0, 0.25);
      });
}

TEST(SurfaceArrangementOrdering, NodeKeyFaceIgnoresFaceRow) {
  // An interior point of the face on row 0 equals the same point of the face
  // on row 1 when the two rows swap their vertex triples.
  Eigen::MatrixXi facesA(2, 3);
  facesA << 1, 2, 3, 5, 6, 7;
  Eigen::MatrixXi facesB(2, 3);
  facesB << 5, 6, 7, 1, 2, 3;
  const Eigen::Vector2d uv(0.2, 0.3);
  const detail::NodeKey onRowZero = detail::make_node_key(facesA, 0, uv);
  const detail::NodeKey onRowOne = detail::make_node_key(facesB, 1, uv);
  ASSERT_EQ(onRowZero.kind, 2);
  EXPECT_TRUE(!(onRowZero < onRowOne) && !(onRowOne < onRowZero));
}

} // namespace
