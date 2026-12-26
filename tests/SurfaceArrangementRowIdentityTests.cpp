#include <directional/geometry/SourceChartTransitions.h>
#include <directional/geometry/SurfaceArrangement.h>
#include <directional/geometry/SurfaceCellTracing.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <map>
#include <memory>
#include <numeric>
#include <optional>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include <directional/authority/SourceCanonicalOrder.h>
#include <directional/core/TriMesh.h>

namespace directional::geometry::surface_arrangement_detail {
SurfaceCellCanonicalIdentity diagnostic_source_entity_identity(
    const ResolvedSourceEntity &entity,
    const directional::authority::SourceCanonicalOrder &order);
}

namespace {

const directional::geometry::SourceTopologyRegions *
row_identity_source_authority(const Eigen::MatrixXi &faces,
                              const std::vector<int> &components,
                              const std::vector<int> &sheets) {
  directional::geometry::SurfaceCellTracingOptions tracing;
  tracing.sourceFaceComponents = components;
  tracing.sourceFaceSheets = sheets;
  auto authority = directional::geometry::surface_cell_tracing_detail::
      build_source_topology_regions(faces, tracing);
  if (!authority.has_value()) {
    throw std::runtime_error(
        "Failed to construct typed row-identity source authority.");
  }
  static std::vector<
      std::unique_ptr<directional::geometry::SourceTopologyRegions>>
      arena;
  arena.push_back(
      std::make_unique<directional::geometry::SourceTopologyRegions>(
          std::move(*authority)));
  return arena.back().get();
}

TEST(SurfaceArrangementPhase16,
     FaceInteriorSupportAndChartIdentityAreRowIndependentAndDiscriminating) {
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2,
           0, 2, 3;
  const std::vector<int> components = {0, 0};
  const std::vector<int> sheets = {0, 1};
  const auto *firstAuthority =
      row_identity_source_authority(faces, components, sheets);
  const directional::geometry::SourceChartTransitionGraph firstGraph(
      faces, *firstAuthority, directional::geometry::empty_hard_feature_edges());
  ASSERT_TRUE(firstGraph.available());

  directional::geometry::SurfacePoint firstPoint;
  firstPoint.face = 0;
  firstPoint.component = 0;
  firstPoint.sheet = 0;
  firstPoint.barycentric << 0.2, 0.3, 0.5;
  const auto firstEntityResult = firstGraph.resolve_entity(firstPoint);
  ASSERT_TRUE(firstEntityResult.has_value());
  const auto &firstEntity = firstEntityResult.value();
  ASSERT_TRUE(firstEntity.valid());
  EXPECT_EQ(directional::geometry::SourceEntityKind::FaceInterior,
            firstEntity.kind());
  const auto firstChart = firstGraph.chart(0);
  const auto distinctChart = firstGraph.chart(1);
  ASSERT_TRUE(firstChart.has_value());
  ASSERT_TRUE(distinctChart.has_value());
  EXPECT_NE(firstChart.value(), distinctChart.value());

  Eigen::MatrixXd vertices(4, 3);
  vertices << 0, 0, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0;
  directional::TriMesh orderMesh;
  orderMesh.V = vertices;
  orderMesh.F = faces;
  const auto orderResult =
      directional::authority::compute_source_canonical_order(orderMesh);
  ASSERT_TRUE(std::holds_alternative<directional::authority::SourceCanonicalOrder>(
      orderResult));
  const auto &order =
      std::get<directional::authority::SourceCanonicalOrder>(orderResult);
  const auto firstIdentity =
      directional::geometry::surface_arrangement_detail::
          diagnostic_source_entity_identity(firstEntity, order);
  ASSERT_TRUE(firstIdentity.valid);

  Eigen::MatrixXi reorderedFaces = faces;
  reorderedFaces.row(0).swap(reorderedFaces.row(1));
  const std::vector<int> reorderedComponents = {0, 0};
  const std::vector<int> reorderedSheets = {1, 0};
  const auto *reorderedAuthority = row_identity_source_authority(
      reorderedFaces, reorderedComponents, reorderedSheets);
  const directional::geometry::SourceChartTransitionGraph reorderedGraph(
      reorderedFaces, *reorderedAuthority,
      directional::geometry::empty_hard_feature_edges());
  ASSERT_TRUE(reorderedGraph.available());

  directional::geometry::SurfacePoint reorderedPoint = firstPoint;
  reorderedPoint.face = 1;
  const auto reorderedEntityResult =
      reorderedGraph.resolve_entity(reorderedPoint);
  ASSERT_TRUE(reorderedEntityResult.has_value());
  const auto &reorderedEntity = reorderedEntityResult.value();
  ASSERT_TRUE(reorderedEntity.valid());
  const auto reorderedChart = reorderedGraph.chart(1);
  ASSERT_TRUE(reorderedChart.has_value());

  EXPECT_EQ(firstChart.value(), reorderedChart.value());
  EXPECT_EQ(firstEntity.support, reorderedEntity.support);
  const auto reorderedIdentity =
      directional::geometry::surface_arrangement_detail::
          diagnostic_source_entity_identity(reorderedEntity, order);
  ASSERT_TRUE(reorderedIdentity.valid);
  EXPECT_EQ(firstIdentity, reorderedIdentity);

  directional::geometry::SurfacePoint distinctPoint = firstPoint;
  distinctPoint.face = 1;
  distinctPoint.sheet = 1;
  const auto distinctEntityResult = firstGraph.resolve_entity(distinctPoint);
  ASSERT_TRUE(distinctEntityResult.has_value());
  const auto &distinctEntity = distinctEntityResult.value();
  ASSERT_TRUE(distinctEntity.valid());
  EXPECT_EQ(directional::geometry::SourceEntityKind::FaceInterior,
            distinctEntity.kind());
  const auto distinctIdentity =
      directional::geometry::surface_arrangement_detail::
          diagnostic_source_entity_identity(distinctEntity, order);
  ASSERT_TRUE(distinctIdentity.valid);
  EXPECT_NE(firstEntity.support, distinctEntity.support);
  EXPECT_NE(firstIdentity, distinctIdentity);
}

// A directed wedge is one rotation about a source edge or vertex fan.
// A trace crossing a shared source edge or vertex must continue into the next
// face; keying the wedge by the witnessing face chart splits it and turns the
// face walk back along the trace.
directional::geometry::SurfaceArrangementArc wedge_test_arc(
    const int id, const int face, const Eigen::RowVector3d &start,
    const Eigen::RowVector3d &end) {
  directional::geometry::SurfaceArrangementArc arc;
  arc.id = id;
  arc.sourceFace = face;
  arc.startBarycentric = start;
  arc.endBarycentric = end;
  arc.family = 0;
  arc.strand = 0;
  arc.provenance = id;
  return arc;
}

void expect_trace_continues_through_shared_node(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const std::vector<directional::geometry::SurfaceArrangementArc> &arcs,
    const Eigen::RowVector3d &sharedPoint) {
  const std::vector<int> components(static_cast<std::size_t>(faces.rows()), 0);
  const std::vector<int> sheets(static_cast<std::size_t>(faces.rows()), 0);
  directional::geometry::SurfaceArrangementOptions options;
  options.sourceAuthority =
      row_identity_source_authority(faces, components, sheets);
  const auto complex = directional::geometry::build_surface_cell_complex(
      vertices, faces, arcs, options);

  ASSERT_TRUE(complex.diagnostics.incidenceValid)
      << directional::geometry::surface_arrangement_incidence_failure_name(
             complex.diagnostics.incidenceFailure);
  EXPECT_EQ(2, std::count_if(complex.cells.begin(), complex.cells.end(),
                             [](const auto &cell) { return !cell.boundaryCycle; }));
  int sharedNode = -1;
  for (const auto &node : complex.nodes) {
    Eigen::RowVector3d position = Eigen::RowVector3d::Zero();
    for (int corner = 0; corner < 3; ++corner) {
      position += node.barycentric(corner) *
                  vertices.row(faces(node.sourceFace, corner));
    }
    if ((position - sharedPoint).norm() < 1.0e-12) {
      ASSERT_EQ(-1, sharedNode);
      sharedNode = node.id;
    }
  }
  ASSERT_GE(sharedNode, 0);
  int incoming = 0;
  for (const auto &halfedge : complex.halfedges) {
    if (halfedge.to != sharedNode) {
      continue;
    }
    ++incoming;
    EXPECT_NE(halfedge.twin, halfedge.next) << "halfedge " << halfedge.id;
  }
  EXPECT_EQ(2, incoming);
}

TEST(SurfaceArrangementPhase16,
     TraceCrossingInteriorSourceEdgeSharesOneDirectedEdgeWedge) {
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 1.0, 1.0, 0.0;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2,
           1, 3, 2;
  const std::vector<directional::geometry::SurfaceArrangementArc> arcs = {
      wedge_test_arc(0, 0, Eigen::RowVector3d(0.5, 0.0, 0.5),
                     Eigen::RowVector3d(0.0, 0.5, 0.5)),
      wedge_test_arc(1, 1, Eigen::RowVector3d(0.5, 0.0, 0.5),
                     Eigen::RowVector3d(0.5, 0.5, 0.0))};
  expect_trace_continues_through_shared_node(
      vertices, faces, arcs, Eigen::RowVector3d(0.5, 0.5, 0.0));
}

TEST(SurfaceArrangementPhase16,
     TraceThroughInteriorSourceVertexSharesOneDirectedFanWedge) {
  Eigen::MatrixXd vertices(5, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 0.0,
      0.5, 0.5, 0.0;
  Eigen::MatrixXi faces(4, 3);
  faces << 0, 1, 4,
           1, 2, 4,
           2, 3, 4,
           3, 0, 4;
  const std::vector<directional::geometry::SurfaceArrangementArc> arcs = {
      wedge_test_arc(0, 3, Eigen::RowVector3d(0.5, 0.5, 0.0),
                     Eigen::RowVector3d(0.0, 0.0, 1.0)),
      wedge_test_arc(1, 1, Eigen::RowVector3d(0.0, 0.0, 1.0),
                     Eigen::RowVector3d(0.5, 0.5, 0.0))};
  expect_trace_continues_through_shared_node(
      vertices, faces, arcs, Eigen::RowVector3d(0.5, 0.5, 0.0));
}

// A planar n x n grid of 2 n^2 source triangles crossed by k horizontal and
// k vertical lines; each line is one arc per triangle it crosses, edge to
// edge (RA-202).
struct GridLineFixture {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
  std::vector<directional::geometry::SurfaceArrangementArc> arcs;
};

GridLineFixture grid_line_fixture(const int n, const int k) {
  GridLineFixture fixture;
  fixture.vertices.resize((n + 1) * (n + 1), 3);
  for (int j = 0; j <= n; ++j) {
    for (int i = 0; i <= n; ++i) {
      fixture.vertices.row(j * (n + 1) + i) << static_cast<double>(i) / n,
          static_cast<double>(j) / n, 0.0;
    }
  }
  fixture.faces.resize(2 * n * n, 3);
  for (int j = 0; j < n; ++j) {
    for (int i = 0; i < n; ++i) {
      const int v = j * (n + 1) + i;
      fixture.faces.row(2 * (j * n + i)) << v, v + 1, v + n + 2;
      fixture.faces.row(2 * (j * n + i) + 1) << v, v + n + 2, v + n + 1;
    }
  }
  // The offsets keep every line off the grid vertices and every crossing off
  // the cell diagonals.
  for (int axis = 0; axis < 2; ++axis) {
    for (int line = 0; line < k; ++line) {
      const double value = (line + (axis == 0 ? 0.37 : 0.61)) / k;
      for (int face = 0; face < fixture.faces.rows(); ++face) {
        std::vector<Eigen::RowVector3d> hits;
        for (int corner = 0; corner < 3; ++corner) {
          const int next = (corner + 1) % 3;
          const double a = fixture.vertices(fixture.faces(face, corner), axis);
          const double b = fixture.vertices(fixture.faces(face, next), axis);
          if ((a - value) * (b - value) >= 0.0) {
            continue;
          }
          const double t = (value - a) / (b - a);
          Eigen::RowVector3d barycentric = Eigen::RowVector3d::Zero();
          barycentric(corner) = 1.0 - t;
          barycentric(next) = t;
          hits.push_back(barycentric);
        }
        if (hits.size() != 2U) {
          continue;
        }
        auto arc = wedge_test_arc(static_cast<int>(fixture.arcs.size()), face,
                                  hits[0], hits[1]);
        arc.family = axis;
        arc.strand = axis * k + line;
        fixture.arcs.push_back(arc);
      }
    }
  }
  return fixture;
}

TEST(SurfaceArrangementPhase16,
     GeometricTJunctionScanVisitsOnlyHalfedgesOfTheOccurrenceFace) {
  // 1,800 source faces and 3,600 arcs: scanning every halfedge for each node
  // occurrence visits about 10^8 halfedges; the face-local scan visits only
  // the halfedges on each occurrence's source face.
  const GridLineFixture fixture = grid_line_fixture(30, 30);
  const std::vector<int> zeros(static_cast<std::size_t>(fixture.faces.rows()),
                               0);
  directional::geometry::SurfaceArrangementOptions options;
  options.sourceAuthority =
      row_identity_source_authority(fixture.faces, zeros, zeros);

  const auto complex = directional::geometry::build_surface_cell_complex(
      fixture.vertices, fixture.faces, fixture.arcs, options);

  ASSERT_TRUE(complex.diagnostics.incidenceValid)
      << directional::geometry::surface_arrangement_incidence_failure_name(
             complex.diagnostics.incidenceFailure);
  EXPECT_EQ(0, complex.diagnostics.geometricTJunctions);
  std::map<int, std::uint64_t> halfedgesOnFace;
  for (const auto &halfedge : complex.halfedges) {
    ++halfedgesOnFace[halfedge.sourceFace];
  }
  std::uint64_t faceLocalVisits = 0;
  for (const auto &node : complex.nodes) {
    for (const auto &occurrence : node.occurrences) {
      faceLocalVisits += halfedgesOnFace[occurrence.sourceFace];
    }
  }
  EXPECT_EQ(faceLocalVisits,
            complex.diagnostics.geometricTJunctionHalfedgeVisits);
  EXPECT_GT(faceLocalVisits, 0U);
}

// Source-face row permutation (E02-T18). Source-face rows are an input
// ordering with no geometric meaning. Permuting them (vertex rows fixed, arc
// source faces remapped) must leave every published field that is not a row,
// id, or allocation-order artifact unchanged. The signature below keeps only
// row-free content:
//  - faces by sorted vertex triple (SourceFaceTopologyKey for chart faces);
//  - points by quantized 3D position and corner-sorted barycentric weights;
//  - nodes, halfedges, cells and provenance by their structure: cycles are
//    rotation-canonical sequences of halfedge keys, lists are sorted.
// Excluded, with reasons: node/halfedge/cell/arc/ownership-class ids and the
// incidence-failure node/halfedge/twin/next indices (allocation order; a cell
// ownership class is compared by the content of its registry record instead);
// directedIncidenceHash (hashes ids); the boundaryFanInterval* row, component,
// sheet, and index fields (rows and ids; only meaningful at a failure site);
// memory and timing diagnostics (capacity dependent). Weights and areas are
// quantized to 1e-10 to absorb ULP-level summation-order differences caused
// by corner order inside a face, which the row permutation does not change.
namespace authority = directional::authority;
using directional::authority::SourceFaceTopologyKey;
using directional::geometry::SourceProjectionChart;
using directional::geometry::SurfaceArrangementArc;
using directional::geometry::SurfaceArrangementNodeOccurrence;
using directional::geometry::SurfaceArrangementProvenance;
using directional::geometry::SurfaceCellComplex;

struct RowFreeOutput {
  std::vector<std::string> nodes;
  std::vector<std::string> halfedges;
  std::vector<std::string> halfedgeProvenance;
  std::vector<std::string> cycles;
  std::vector<std::string> cells;
  std::vector<std::string> ownershipRegistry;
  std::vector<std::string> diagnostics;
};

std::string quantized(double value) {
  if (std::isnan(value)) {
    return "nan";
  }
  if (!std::isfinite(value)) {
    return value > 0.0 ? "inf" : "-inf";
  }
  return std::to_string(std::llround(value * 1.0e10));
}

std::string joined(std::vector<std::string> parts) {
  std::sort(parts.begin(), parts.end());
  std::string out;
  for (const auto &part : parts) {
    out += part + ";";
  }
  return out;
}

std::string index_or_dash(const std::optional<std::size_t> &index) {
  return index.has_value() ? std::to_string(*index) : "-";
}

std::string rail_key(const std::optional<authority::HardRailId> &rail) {
  return index_or_dash(rail.has_value()
                           ? std::optional<std::size_t>(rail->index())
                           : std::nullopt);
}

std::string region_key(const std::optional<authority::TopologyRegionId> &region) {
  return index_or_dash(region.has_value()
                           ? std::optional<std::size_t>(region->index())
                           : std::nullopt);
}

class RowFreeCanon {
public:
  RowFreeCanon(const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
               const std::vector<SurfaceArrangementArc> &arcs)
      : vertices_(vertices), faces_(faces), arcs_(arcs) {}

  // Vertices are named by their exact coordinates, not by row, so that a
  // vertex row permutation leaves every name unchanged.
  std::string vertex(const int row) const {
    return "V" + quantized(vertices_(row, 0)) + "," +
           quantized(vertices_(row, 1)) + "," + quantized(vertices_(row, 2));
  }

  std::string face(const int row) const {
    std::array<std::string, 3> v = {vertex(faces_(row, 0)), vertex(faces_(row, 1)),
                                    vertex(faces_(row, 2))};
    std::sort(v.begin(), v.end());
    return "F" + v[0] + "/" + v[1] + "/" + v[2];
  }

  std::string face(const SourceFaceTopologyKey &key) const {
    std::array<std::string, 3> v = {
        vertex(static_cast<int>(key.vertices()[0].index())),
        vertex(static_cast<int>(key.vertices()[1].index())),
        vertex(static_cast<int>(key.vertices()[2].index()))};
    std::sort(v.begin(), v.end());
    return "F" + v[0] + "/" + v[1] + "/" + v[2];
  }

  std::string barycentric(const int row,
                          const Eigen::RowVector3d &weights) const {
    std::array<std::pair<std::string, double>, 3> corners;
    for (int c = 0; c < 3; ++c) {
      corners[c] = {vertex(faces_(row, c)), weights(c)};
    }
    std::sort(corners.begin(), corners.end());
    std::string out = "B";
    for (const auto &[name, weight] : corners) {
      out += name + ":" + quantized(weight) + ",";
    }
    return out;
  }

  std::string position(const int row, const Eigen::RowVector3d &weights) const {
    Eigen::RowVector3d point = Eigen::RowVector3d::Zero();
    for (int c = 0; c < 3; ++c) {
      point += weights(c) * vertices_.row(faces_(row, c));
    }
    return "P" + quantized(point(0)) + "," + quantized(point(1)) + "," +
           quantized(point(2));
  }

  // A node on a source edge lies on the edge opposite its zero-weight corner.
  // node.sourceEdge is a row locator (the larger endpoint row), so the edge is
  // named by both endpoint coordinates instead.
  std::string edge(const int row, const Eigen::RowVector3d &weights) const {
    int corner = 0;
    for (int c = 1; c < 3; ++c) {
      if (weights(c) < weights(corner)) corner = c;
    }
    std::array<std::string, 2> ends = {
        vertex(faces_(row, (corner + 1) % 3)),
        vertex(faces_(row, (corner + 2) % 3))};
    std::sort(ends.begin(), ends.end());
    return "E" + ends[0] + "/" + ends[1];
  }

  std::string chart(const SourceProjectionChart &value) const {
    return "K" + std::to_string(value.chart.index()) + "@" + face(value.face);
  }

  std::string optional_chart(
      const std::optional<SourceProjectionChart> &value) const {
    return value.has_value() ? chart(*value) : "-";
  }

  std::string arc(const int id) const {
    for (const auto &candidate : arcs_) {
      if (candidate.id != id) {
        continue;
      }
      return "A" + std::to_string(candidate.id) + "/" +
             std::to_string(candidate.provenance) + "/" +
             std::to_string(candidate.family) + "/" +
             std::to_string(candidate.strand) + "/" +
             std::to_string(candidate.featureClass) + "/" +
             std::to_string(candidate.hardFeature) + "/" +
             std::to_string(candidate.layoutSupport) + "/" +
             std::to_string(candidate.singularitySupport) + "/" +
             rail_key(candidate.railId) + "/" +
             std::to_string(candidate.curveId) + "/" +
             face(candidate.sourceFace) + "/" +
             barycentric(candidate.sourceFace, candidate.startBarycentric) +
             "/" +
             barycentric(candidate.sourceFace, candidate.endBarycentric);
    }
    return "A?" + std::to_string(id);
  }

private:
  const Eigen::MatrixXd &vertices_;
  const Eigen::MatrixXi &faces_;
  const std::vector<SurfaceArrangementArc> &arcs_;
};

std::string provenance_key(const RowFreeCanon &canon,
                           const SurfaceArrangementProvenance &value) {
  return "V" + canon.arc(value.sourceArc) + "/" +
         std::to_string(value.provenance) + "/" + canon.face(value.sourceFace) +
         "/" + std::to_string(value.family) + "/" +
         std::to_string(value.strand) + "/" +
         std::to_string(value.featureClass) + "/" +
         std::to_string(value.hardFeature) + "/" +
         std::to_string(value.layoutSupport) + "/" +
         std::to_string(value.singularitySupport) + "/" + rail_key(value.railId) +
         "/" + std::to_string(value.curveId) + "/" +
         region_key(value.sourceTopologyRegion) + "/" +
         canon.optional_chart(value.sourceChart) + "/" +
         std::to_string(value.proposalId) + "/" +
         std::to_string(value.proposalSeedId) + "/" +
         std::to_string(value.proposalSide) + "/" +
         std::to_string(value.proposalBoundarySegment);
}

std::string occurrence_key(const RowFreeCanon &canon,
                           const SurfaceArrangementNodeOccurrence &value) {
  return "O" + canon.face(value.sourceFace) + "/" +
         canon.barycentric(value.sourceFace, value.barycentric) + "/" +
         region_key(value.sourceTopologyRegion) + "/" +
         canon.optional_chart(value.sourceChart) + "/" +
         canon.arc(value.sourceArc) + "/" + std::to_string(value.provenance) +
         "/" + rail_key(value.railId) + "/" + std::to_string(value.curveId) +
         "/" + quantized(value.sourceT0) + "/" + quantized(value.sourceT1) +
         "/" + quantized(value.railT0) + "/" + quantized(value.railT1);
}

RowFreeOutput row_free_output(const SurfaceCellComplex &complex,
                              const RowFreeCanon &canon) {
  RowFreeOutput out;
  std::vector<std::string> nodeKeys;
  for (const auto &node : complex.nodes) {
    std::vector<std::string> occurrences;
    for (const auto &occurrence : node.occurrences) {
      occurrences.push_back(occurrence_key(canon, occurrence));
    }
    const std::string key =
        canon.position(node.sourceFace, node.barycentric) + " face " +
        canon.face(node.sourceFace) + " " +
        canon.barycentric(node.sourceFace, node.barycentric) + " region " +
        region_key(node.sourceTopologyRegion) + " chart " +
        canon.optional_chart(node.sourceChart) + " barrier " +
        std::to_string(node.hardBarrierCrossing) + " edge " +
        (node.sourceEdge < 0 ? std::string("-")
                             : canon.edge(node.sourceFace, node.barycentric)) +
        " edgeParameter " +
        quantized(node.sourceEdgeParameter) + " occurrences " +
        joined(occurrences);
    nodeKeys.push_back(key);
    out.nodes.push_back(key);
  }

  std::vector<std::string> halfedgeKeys;
  for (const auto &halfedge : complex.halfedges) {
    halfedgeKeys.push_back(
        "from " + nodeKeys.at(halfedge.from) + " to " +
        nodeKeys.at(halfedge.to) + " arc " + canon.arc(halfedge.sourceArc) +
        " face " + canon.face(halfedge.sourceFace) + " family " +
        std::to_string(halfedge.family) + " strand " +
        std::to_string(halfedge.strand) + " feature " +
        std::to_string(halfedge.featureClass) + " hard " +
        std::to_string(halfedge.hardFeature) + " layout " +
        std::to_string(halfedge.layoutSupport) + " singular " +
        std::to_string(halfedge.singularitySupport) + " rail " +
        rail_key(halfedge.railId) + " curve " +
        std::to_string(halfedge.curveId) + " region " +
        region_key(halfedge.sourceTopologyRegion) + " chart " +
        canon.optional_chart(halfedge.sourceChart) + " proposal " +
        std::to_string(halfedge.proposalId) + "/" +
        std::to_string(halfedge.proposalSeedId) + "/" +
        std::to_string(halfedge.proposalSide) + "/" +
        std::to_string(halfedge.proposalBoundarySegment) +
        " chartRoot " + std::to_string(halfedge.authoritativeChartRoot) +
        " sourceT " + quantized(halfedge.sourceT0) + "/" +
        quantized(halfedge.sourceT1) + " railT " +
        quantized(halfedge.railT0) + "/" + quantized(halfedge.railT1));
  }
  for (std::size_t h = 0; h < complex.halfedges.size(); ++h) {
    const auto &halfedge = complex.halfedges[h];
    const std::string twin =
        halfedge.twin >= 0 && halfedge.twin < static_cast<int>(halfedgeKeys.size())
            ? halfedgeKeys[halfedge.twin]
            : "-";
    out.halfedges.push_back(halfedgeKeys[h] + " twin " + twin);
    std::vector<std::string> provenance;
    for (const auto &value : halfedge.provenance) {
      provenance.push_back(provenance_key(canon, value));
    }
    out.halfedgeProvenance.push_back(halfedgeKeys[h] + " provenance " +
                                     joined(provenance));
  }

  for (const auto &cell : complex.cells) {
    // Each directed boundary cycle is a cyclic sequence of halfedge keys; it
    // is rotated to its lexicographically least start so the start halfedge
    // (an id-order artifact) is not compared.
    std::vector<std::string> cycleKeys;
    const std::vector<int> offsets = cell.boundaryCycleOffsets.empty()
                                         ? std::vector<int>{0}
                                         : cell.boundaryCycleOffsets;
    for (std::size_t c = 0; c < offsets.size(); ++c) {
      const int begin = offsets[c];
      const int end = c + 1 < offsets.size()
                          ? offsets[c + 1]
                          : static_cast<int>(cell.halfedges.size());
      std::vector<std::string> sequence;
      for (int i = begin; i < end; ++i) {
        sequence.push_back(halfedgeKeys.at(cell.halfedges.at(i)));
      }
      std::string least;
      for (std::size_t start = 0; start < sequence.size(); ++start) {
        std::string rotated;
        for (std::size_t k = 0; k < sequence.size(); ++k) {
          rotated += sequence[(start + k) % sequence.size()] + " | ";
        }
        if (start == 0 || rotated < least) {
          least = rotated;
        }
      }
      cycleKeys.push_back(least);
    }
    out.cycles.push_back(joined(cycleKeys));

    const auto *record = directional::geometry::find_surface_cell_ownership_class(
        complex, cell.sourceTopologyRegion, cell.sourceOwnershipClass);
    std::vector<std::string> faces;
    for (const int row : cell.sourceFaces) {
      faces.push_back(canon.face(row));
    }
    std::vector<std::string> charts;
    for (const auto &value : cell.sourceCharts) {
      charts.push_back(canon.chart(value));
    }
    std::vector<std::string> loops;
    for (const int loop : cell.sourceBoundaryLoopIds) {
      loops.push_back(std::to_string(loop));
    }
    std::vector<std::string> families;
    for (const int family : cell.sideFamilies) {
      families.push_back(std::to_string(family));
    }
    std::vector<std::string> sideCounts;
    for (const int count : cell.sideEdgeCounts) {
      sideCounts.push_back(std::to_string(count));
    }
    out.cells.push_back(
        "region " + region_key(cell.sourceTopologyRegion) + " sourceFace " +
        (cell.sourceFace < 0 ? std::string("-") : canon.face(cell.sourceFace)) +
        " ownership " +
        (record == nullptr
             ? std::string("-")
             : region_key(record->sourceTopologyRegion) + " " +
                   joined([&] {
                     std::vector<std::string> keys;
                     for (const auto &value : record->exactCharts) {
                       keys.push_back(canon.chart(value));
                     }
                     return keys;
                   }())) +
        " faces " + joined(faces) + " charts " + joined(charts) + " loops " +
        joined(loops) + " sideFamilies " + joined(families) + " sideCounts " +
        joined(sideCounts) + " boundarySide " +
        std::to_string(cell.sourceBoundarySide) + " components " +
        std::to_string(cell.boundaryComponentCount) + " euler " +
        std::to_string(cell.eulerCharacteristic) + " flags " +
        std::to_string(cell.boundaryCycle) + std::to_string(cell.closed) +
        std::to_string(cell.disk) + std::to_string(cell.cutCellDisk) +
        std::to_string(cell.bridgeExcursion) +
        std::to_string(cell.supportOnlyCycle) +
        std::to_string(cell.quadReady) + " signedArea " +
        quantized(cell.signedArea) + " area " + quantized(cell.area));
  }

  for (const auto &record : complex.sourceOwnershipRegistry) {
    std::vector<std::string> keys;
    for (const auto &value : record.exactCharts) {
      keys.push_back(canon.chart(value));
    }
    out.ownershipRegistry.push_back(region_key(record.sourceTopologyRegion) +
                                    " " + joined(keys));
  }

  const auto &d = complex.diagnostics;
  auto add = [&out](const std::string &name, const std::string &value) {
    out.diagnostics.push_back(name + "=" + value);
  };
  add("incidenceValid", std::to_string(d.incidenceValid));
  add("embeddingValid", std::to_string(d.embeddingValid));
  add("orientationValid", std::to_string(d.orientationValid));
  add("cellsDiskValid", std::to_string(d.cellsDiskValid));
  add("boundaryLoopsValid", std::to_string(d.boundaryLoopsValid));
  add("eulerCharacteristicValid", std::to_string(d.eulerCharacteristicValid));
  add("topologyValid", std::to_string(d.topologyValid));
  add("incidenceFailure",
      directional::geometry::surface_arrangement_incidence_failure_name(
          d.incidenceFailure));
  add("boundaryFanConflict", std::to_string(static_cast<int>(d.boundaryFanConflict)));
  add("boundaryFanIntervalFailure",
      std::to_string(static_cast<int>(d.boundaryFanIntervalFailure)));
  add("plantedIntersections", std::to_string(d.plantedIntersections));
  add("uniqueIntersections", std::to_string(d.uniqueIntersections));
  add("unsplitCrossings", std::to_string(d.unsplitCrossings));
  add("geometricTJunctions", std::to_string(d.geometricTJunctions));
  add("geometricTJunctionHalfedgeVisits",
      std::to_string(d.geometricTJunctionHalfedgeVisits));
  add("incompleteArcChains", std::to_string(d.incompleteArcChains));
  add("hardBarrierCrossings", std::to_string(d.hardBarrierCrossings));
  add("eulerCharacteristic", std::to_string(d.eulerCharacteristic));
  add("sourceEulerCharacteristic", std::to_string(d.sourceEulerCharacteristic));
  add("connectedComponentCount", std::to_string(d.connectedComponentCount));
  add("sourceConnectedComponentCount",
      std::to_string(d.sourceConnectedComponentCount));
  add("boundaryLoopCount", std::to_string(d.boundaryLoopCount));
  add("sourceBoundaryLoopCount", std::to_string(d.sourceBoundaryLoopCount));
  add("directedWedgeCount", std::to_string(d.directedWedgeCount));
  add("successorMissingCount", std::to_string(d.successorMissingCount));
  add("successorAmbiguityCount", std::to_string(d.successorAmbiguityCount));
  add("predecessorMultiplicityFailureCount",
      std::to_string(d.predecessorMultiplicityFailureCount));
  add("repeatedNodeCycleCount", std::to_string(d.repeatedNodeCycleCount));
  add("repeatedEdgeCycleCount", std::to_string(d.repeatedEdgeCycleCount));
  add("boundaryRotationalNodeCount",
      std::to_string(d.boundaryRotationalNodeCount));
  add("boundaryDegreeTwoRotationalNodeCount",
      std::to_string(d.boundaryDegreeTwoRotationalNodeCount));
  add("boundaryFanSectorNodeCount", std::to_string(d.boundaryFanSectorNodeCount));
  add("boundaryCanonicalFanPairCount",
      std::to_string(d.boundaryCanonicalFanPairCount));
  add("boundaryExteriorSectorExclusionCount",
      std::to_string(d.boundaryExteriorSectorExclusionCount));
  add("boundaryInteriorSectorCount", std::to_string(d.boundaryInteriorSectorCount));
  add("boundaryHardRailSeparatorCount",
      std::to_string(d.boundaryHardRailSeparatorCount));
  add("boundaryCyclicWrapInteriorSectorCount",
      std::to_string(d.boundaryCyclicWrapInteriorSectorCount));
  add("boundaryHardRailSidePairCount",
      std::to_string(d.boundaryHardRailSidePairCount));
  add("supportedArea", quantized(d.supportedArea));
  add("extractedArea", quantized(d.extractedArea));
  add("relativeAreaError", quantized(d.relativeAreaError));
  // Element order follows node, halfedge and cell ids, which are allocation
  // order artifacts; every list is compared as a sorted multiset.
  for (auto *list : {&out.nodes, &out.halfedges, &out.halfedgeProvenance,
                     &out.cycles, &out.cells, &out.ownershipRegistry,
                     &out.diagnostics}) {
    std::sort(list->begin(), list->end());
  }
  return out;
}

// Fixed-seed Fisher-Yates over mt19937 output. Standard-library shuffle and
// distribution algorithms are implementation-defined, so they are not used.
std::vector<int> seeded_row_permutation(const int rows, const std::uint32_t seed) {
  std::vector<int> rowOf(static_cast<std::size_t>(rows));
  std::iota(rowOf.begin(), rowOf.end(), 0);
  std::mt19937 generator(seed);
  for (int i = rows - 1; i > 0; --i) {
    const int j = static_cast<int>(generator() % static_cast<std::uint32_t>(i + 1));
    std::swap(rowOf[static_cast<std::size_t>(i)], rowOf[static_cast<std::size_t>(j)]);
  }
  return rowOf;
}

struct RowPermutedInput {
  Eigen::MatrixXi faces;
  std::vector<int> components;
  std::vector<int> sheets;
  std::vector<SurfaceArrangementArc> arcs;
};

// newRow[old] is the row a source face moves to. Vertex rows are unchanged.
RowPermutedInput permute_source_rows(const Eigen::MatrixXi &faces,
                                     const std::vector<int> &components,
                                     const std::vector<int> &sheets,
                                     const std::vector<SurfaceArrangementArc> &arcs,
                                     const std::vector<int> &newRow) {
  RowPermutedInput out;
  out.faces.resize(faces.rows(), faces.cols());
  out.components.resize(components.size());
  out.sheets.resize(sheets.size());
  for (int old = 0; old < faces.rows(); ++old) {
    const auto target = static_cast<std::size_t>(newRow[old]);
    out.faces.row(newRow[old]) = faces.row(old);
    out.components[target] = components[static_cast<std::size_t>(old)];
    out.sheets[target] = sheets[static_cast<std::size_t>(old)];
  }
  for (auto arc : arcs) {
    arc.sourceFace = newRow[static_cast<std::size_t>(arc.sourceFace)];
    out.arcs.push_back(arc);
  }
  return out;
}

RowFreeOutput build_row_free_output(
    const Eigen::MatrixXd &vertices, const RowPermutedInput &input) {
  const auto *authority =
      row_identity_source_authority(input.faces, input.components, input.sheets);
  directional::geometry::SurfaceArrangementOptions options;
  options.sourceAuthority = authority;
  const auto complex = directional::geometry::build_surface_cell_complex(
      vertices, input.faces, input.arcs, options);
  const RowFreeCanon canon(vertices, input.faces, input.arcs);
  return row_free_output(complex, canon);
}

struct VertexPermutedInput {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
};

// newRow[old] is the row a source vertex moves to. Faces are remapped so that
// each corner names the same vertex point as before.
VertexPermutedInput permute_vertex_rows(const Eigen::MatrixXd &vertices,
                                        const Eigen::MatrixXi &faces,
                                        const std::vector<int> &newRow) {
  VertexPermutedInput out;
  out.vertices.resize(vertices.rows(), vertices.cols());
  for (int old = 0; old < vertices.rows(); ++old) {
    out.vertices.row(newRow[static_cast<std::size_t>(old)]) = vertices.row(old);
  }
  out.faces.resize(faces.rows(), faces.cols());
  for (int face = 0; face < faces.rows(); ++face) {
    for (int c = 0; c < faces.cols(); ++c) {
      out.faces(face, c) = newRow[static_cast<std::size_t>(faces(face, c))];
    }
  }
  return out;
}

void expect_same_row_free_output(const RowFreeOutput &expected,
                                 const RowFreeOutput &actual) {
  EXPECT_EQ(expected.nodes, actual.nodes);
  EXPECT_EQ(expected.halfedges, actual.halfedges);
  EXPECT_EQ(expected.halfedgeProvenance, actual.halfedgeProvenance);
  EXPECT_EQ(expected.cycles, actual.cycles);
  EXPECT_EQ(expected.cells, actual.cells);
  EXPECT_EQ(expected.ownershipRegistry, actual.ownershipRegistry);
  EXPECT_EQ(expected.diagnostics, actual.diagnostics);
}

TEST(SurfaceArrangementPhase16,
     SourceFaceRowPermutationPreservesRowFreeOutput) {
  // Grid of 18 source triangles, two horizontal and two vertical lines, all
  // arcs edge to edge. The square boundary is a source boundary, so boundary
  // cells and loops are published.
  const GridLineFixture fixture = grid_line_fixture(3, 2);
  const std::vector<int> components(
      static_cast<std::size_t>(fixture.faces.rows()), 0);
  const std::vector<int> sheets(static_cast<std::size_t>(fixture.faces.rows()),
                                0);
  const int rows = static_cast<int>(fixture.faces.rows());
  std::vector<int> identity(static_cast<std::size_t>(rows));
  std::iota(identity.begin(), identity.end(), 0);

  const RowFreeOutput baseline = build_row_free_output(
      fixture.vertices,
      permute_source_rows(fixture.faces, components, sheets, fixture.arcs,
                          identity));
  ASSERT_TRUE(!baseline.cells.empty());
  EXPECT_NE(std::string::npos, joined(baseline.diagnostics).find("incidenceValid=1"));

  for (const std::uint32_t seed : {1U, 2U, 3U, 4U, 5U, 6U}) {
    SCOPED_TRACE("seed " + std::to_string(seed));
    const auto newRow = seeded_row_permutation(rows, seed);
    ASSERT_NE(identity, newRow) << "permutation must move source rows";
    const RowFreeOutput permuted = build_row_free_output(
        fixture.vertices,
        permute_source_rows(fixture.faces, components, sheets, fixture.arcs,
                            newRow));
    expect_same_row_free_output(baseline, permuted);
  }

  // Vertex rows move under a seeded permutation. Faces are remapped to the new
  // vertex rows; arcs keep their face rows and corner barycentrics, which a
  // vertex permutation does not change.
  const int vertexRows = static_cast<int>(fixture.vertices.rows());
  std::vector<int> vertexIdentity(static_cast<std::size_t>(vertexRows));
  std::iota(vertexIdentity.begin(), vertexIdentity.end(), 0);
  for (const std::uint32_t seed : {11U, 12U, 13U, 14U, 15U, 16U}) {
    SCOPED_TRACE("vertex seed " + std::to_string(seed));
    const auto newVertexRow = seeded_row_permutation(vertexRows, seed);
    ASSERT_NE(vertexIdentity, newVertexRow)
        << "permutation must move vertex rows";
    const VertexPermutedInput moved =
        permute_vertex_rows(fixture.vertices, fixture.faces, newVertexRow);
    const RowFreeOutput permuted = build_row_free_output(
        moved.vertices,
        permute_source_rows(moved.faces, components, sheets, fixture.arcs,
                            identity));
    expect_same_row_free_output(baseline, permuted);
  }
}

// A fan of `sides` source triangles around an interior centre vertex, with one
// median arc per triangle from the centre to the midpoint of its rim edge. The
// medians meet at the centre (an even fan has straight crossing pairs through
// it) and end on the source boundary, so the fan exercises vertex wedge
// sectors and boundary edge intervals.
GridLineFixture star_median_fixture(const int sides) {
  GridLineFixture fixture;
  const double pi = std::acos(-1.0);
  fixture.vertices.resize(sides + 1, 3);
  for (int i = 0; i < sides; ++i) {
    const double angle = 2.0 * pi * i / sides;
    fixture.vertices.row(i) << std::cos(angle), std::sin(angle), 0.0;
  }
  fixture.vertices.row(sides) << 0.0, 0.0, 0.0;
  fixture.faces.resize(sides, 3);
  for (int i = 0; i < sides; ++i) {
    fixture.faces.row(i) << i, (i + 1) % sides, sides;
    auto arc = wedge_test_arc(i, i, Eigen::RowVector3d(0.0, 0.0, 1.0),
                              Eigen::RowVector3d(0.5, 0.5, 0.0));
    arc.strand = i;
    fixture.arcs.push_back(arc);
  }
  return fixture;
}

TEST(SurfaceArrangementPhase16,
     SourceFaceRowPermutationPreservesFanSectorOutput) {
  for (const int sides : {5, 6}) {
    SCOPED_TRACE("fan sides " + std::to_string(sides));
    const GridLineFixture fixture = star_median_fixture(sides);
    const int rows = static_cast<int>(fixture.faces.rows());
    const std::vector<int> components(static_cast<std::size_t>(rows), 0);
    const std::vector<int> sheets(static_cast<std::size_t>(rows), 0);
    std::vector<int> identity(static_cast<std::size_t>(rows));
    std::iota(identity.begin(), identity.end(), 0);

    // The fan must reach the interior sector and boundary fan paths that the
    // signature covers; otherwise the permutation check is vacuous here.
    directional::geometry::SurfaceArrangementOptions options;
    options.sourceAuthority =
        row_identity_source_authority(fixture.faces, components, sheets);
    const auto complex = directional::geometry::build_surface_cell_complex(
        fixture.vertices, fixture.faces, fixture.arcs, options);
    ASSERT_TRUE(complex.diagnostics.incidenceValid)
        << directional::geometry::surface_arrangement_incidence_failure_name(
               complex.diagnostics.incidenceFailure);
    EXPECT_EQ(directional::geometry::SurfaceArrangementBoundaryFanConflict::None,
              complex.diagnostics.boundaryFanConflict);
    EXPECT_GT(complex.diagnostics.boundaryInteriorSectorCount, 0);
    EXPECT_GT(complex.diagnostics.boundaryFanSectorNodeCount, 0);

    const RowFreeOutput baseline = build_row_free_output(
        fixture.vertices,
        permute_source_rows(fixture.faces, components, sheets, fixture.arcs,
                            identity));
    for (const std::uint32_t seed : {1U, 2U, 3U, 4U, 5U, 6U}) {
      SCOPED_TRACE("seed " + std::to_string(seed));
      const auto newRow = seeded_row_permutation(rows, seed);
      ASSERT_NE(identity, newRow) << "permutation must move source rows";
      const RowFreeOutput permuted = build_row_free_output(
          fixture.vertices,
          permute_source_rows(fixture.faces, components, sheets, fixture.arcs,
                              newRow));
      expect_same_row_free_output(baseline, permuted);
    }
  }
}

TEST(SurfaceArrangementPhase16, ArcEmissionOrderPreservesRowFreeOutput) {
  // Grids of the row permutation test. Source rows stay fixed and only the
  // order in which arcs are emitted changes, which reassigns halfedge ids.
  for (const auto [n, k] :
       {std::pair<int, int>{3, 2}, {3, 3}, {4, 3}, {4, 4}}) {
    SCOPED_TRACE("grid " + std::to_string(n) + " lines " + std::to_string(k));
    const GridLineFixture fixture = grid_line_fixture(n, k);
    const std::vector<int> components(
        static_cast<std::size_t>(fixture.faces.rows()), 0);
    const std::vector<int> sheets(
        static_cast<std::size_t>(fixture.faces.rows()), 0);
    const int rows = static_cast<int>(fixture.faces.rows());
    std::vector<int> identity(static_cast<std::size_t>(rows));
    std::iota(identity.begin(), identity.end(), 0);

    const RowFreeOutput baseline = build_row_free_output(
        fixture.vertices,
        permute_source_rows(fixture.faces, components, sheets, fixture.arcs,
                            identity));
    ASSERT_TRUE(!baseline.cells.empty());

    for (const std::uint32_t seed : {1U, 2U, 3U, 4U}) {
      SCOPED_TRACE("seed " + std::to_string(seed));
      RowPermutedInput emitted = permute_source_rows(
          fixture.faces, components, sheets, fixture.arcs, identity);
      std::mt19937 generator(seed);
      std::shuffle(emitted.arcs.begin(), emitted.arcs.end(), generator);
      const RowFreeOutput permuted =
          build_row_free_output(fixture.vertices, emitted);
      expect_same_row_free_output(baseline, permuted);
    }
  }
}

TEST(SurfaceArrangementPhase16,
     InteriorNodePositionIsVertexAttachedAndCornerFree) {
  namespace sad = directional::geometry::surface_arrangement_detail;
  // Row 1 lists the triangle's corners rotated. Weights are attached to vertex
  // ids, so the same point has the same position in either row.
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2, 2, 0, 1;
  const Eigen::RowVector3d onRowZero(0.3, 0.5, 0.2);
  const Eigen::RowVector3d onRowOne(0.2, 0.3, 0.5);
  EXPECT_EQ(sad::surface_node_position(faces, {{0, onRowZero}}),
            sad::surface_node_position(faces, {{1, onRowOne}}));

  // Same face, weights swapped between two vertices: a distinct point.
  const Eigen::RowVector3d swapped(0.2, 0.5, 0.3);
  EXPECT_NE(sad::surface_node_position(faces, {{0, onRowZero}}),
            sad::surface_node_position(faces, {{0, swapped}}));
}

TEST(SurfaceArrangementPhase16, CycleSequenceIsRotationAndOccurrenceOrderFree) {
  namespace sad = directional::geometry::surface_arrangement_detail;
  Eigen::MatrixXi faces(1, 3);
  faces << 0, 1, 2;
  using Occurrences = sad::SurfaceNodeOccurrences;
  const Occurrences a{{0, Eigen::RowVector3d(0.3, 0.5, 0.2)}};
  const Occurrences b{{0, Eigen::RowVector3d(0.2, 0.5, 0.3)}};
  const Occurrences c{{0, Eigen::RowVector3d(0.6, 0.2, 0.2)}};
  // Two occurrences of one node, given in both orders.
  const Occurrences aTwice{{0, Eigen::RowVector3d(0.3, 0.5, 0.2)},
                           {0, Eigen::RowVector3d(0.3, 0.5, 0.2)}};
  const Occurrences aTwiceReversed{aTwice[1], aTwice[0]};

  const auto canonical = sad::surface_cycle_sequence(faces, {{a, b, c}});
  EXPECT_EQ(canonical, sad::surface_cycle_sequence(faces, {{b, c, a}}));
  EXPECT_EQ(canonical, sad::surface_cycle_sequence(faces, {{c, a, b}}));
  EXPECT_EQ(sad::surface_cycle_sequence(faces, {{a, b, c}}),
            sad::surface_cycle_sequence(faces, {{aTwice, b, c}}));
  EXPECT_EQ(sad::surface_cycle_sequence(faces, {{aTwice, b, c}}),
            sad::surface_cycle_sequence(faces, {{aTwiceReversed, b, c}}));
  EXPECT_NE(canonical, sad::surface_cycle_sequence(faces, {{a, c, b}}))
      << "reversing the cycle is a different directed boundary";

  // Two cells whose boundaries differ only in the barycentric order of an
  // interior node get a strict, input-independent order.
  const auto withA = sad::surface_cycle_sequence(faces, {{a, c}});
  const auto withB = sad::surface_cycle_sequence(faces, {{b, c}});
  EXPECT_TRUE((withA < withB) != (withB < withA));
  EXPECT_EQ(withA < withB,
            sad::surface_cycle_sequence(faces, {{c, a}}) <
                sad::surface_cycle_sequence(faces, {{c, b}}));
}

namespace {

using PendingRecord = directional::geometry::surface_arrangement_detail::
    PendingCellOrderRecord<int>;

std::vector<std::size_t>
pending_order(std::vector<PendingRecord> records) {
  std::sort(records.begin(), records.end(),
            [](const PendingRecord &lhs, const PendingRecord &rhs) {
              return directional::geometry::surface_arrangement_detail::
                  pending_cell_order_less(lhs, rhs);
            });
  std::vector<std::size_t> order;
  order.reserve(records.size());
  for (const PendingRecord &record : records) {
    order.push_back(record.index);
  }
  return order;
}

} // namespace

TEST(SurfaceArrangementPhase16, PendingCellOrderUsesPositionOnPrimaryTies) {
  namespace sad = directional::geometry::surface_arrangement_detail;
  Eigen::MatrixXi faces(1, 3);
  faces << 0, 1, 2;
  const sad::SurfaceNodeOccurrences low{{0, Eigen::RowVector3d(0.3, 0.5, 0.2)}};
  const sad::SurfaceNodeOccurrences high{
      {0, Eigen::RowVector3d(0.6, 0.2, 0.2)}};
  const auto lowPosition = sad::surface_cycle_sequence(faces, {{low}});
  const auto highPosition = sad::surface_cycle_sequence(faces, {{high}});
  ASSERT_TRUE(lowPosition < highPosition);

  // Equal primary keys: the position decides, even when the halfedge ids point
  // the other way.
  EXPECT_EQ(pending_order({PendingRecord{0, highPosition, {1}, 0},
                           PendingRecord{0, lowPosition, {9}, 1}}),
            (std::vector<std::size_t>{1, 0}));
  EXPECT_EQ(pending_order({PendingRecord{0, lowPosition, {9}, 1},
                           PendingRecord{0, highPosition, {1}, 0}}),
            (std::vector<std::size_t>{1, 0}));

  // A differing primary key decides before any position: the lower primary
  // comes first even though its position is the greater one.
  EXPECT_EQ(pending_order({PendingRecord{1, lowPosition, {3}, 1},
                           PendingRecord{0, highPosition, {5}, 0}}),
            (std::vector<std::size_t>{0, 1}));

  // Halfedge ids decide only a full tie of primary and position.
  EXPECT_EQ(pending_order({PendingRecord{0, lowPosition, {7}, 0},
                           PendingRecord{0, lowPosition, {2}, 1}}),
            (std::vector<std::size_t>{1, 0}));
}

TEST(SurfaceArrangementPhase16, PendingCellOrderIsInputOrderIndependent) {
  namespace sad = directional::geometry::surface_arrangement_detail;
  Eigen::MatrixXi faces(1, 3);
  faces << 0, 1, 2;
  const sad::SurfaceNodeOccurrences low{{0, Eigen::RowVector3d(0.3, 0.5, 0.2)}};
  const sad::SurfaceNodeOccurrences high{
      {0, Eigen::RowVector3d(0.6, 0.2, 0.2)}};
  const auto lowPosition = sad::surface_cycle_sequence(faces, {{low}});
  const auto highPosition = sad::surface_cycle_sequence(faces, {{high}});
  const std::vector<PendingRecord> records{
      PendingRecord{0, highPosition, {4}, 0},
      PendingRecord{0, lowPosition, {8}, 1},
      PendingRecord{0, lowPosition, {3}, 2},
      PendingRecord{1, lowPosition, {1}, 3}};

  std::vector<std::size_t> permutation{0, 1, 2, 3};
  do {
    std::vector<PendingRecord> shuffled;
    for (const std::size_t i : permutation) {
      shuffled.push_back(records[i]);
    }
    EXPECT_EQ(pending_order(shuffled), (std::vector<std::size_t>{2, 1, 0, 3}));
  } while (std::next_permutation(permutation.begin(), permutation.end()));
}

} // namespace
