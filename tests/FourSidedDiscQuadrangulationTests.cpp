#include <directional/geometry/FourSidedDiscQuadrangulation.h>

#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <deque>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <variant>
#include <vector>

namespace {

using directional::geometry::FourSidedDiscQuadrangulation;
using directional::geometry::FourSidedDiscQuadrangulationFailure;
using directional::geometry::quadrangulate_four_sided_disc;
using Sides = std::array<std::size_t, 4>;

std::string sides_text(const Sides &sides) {
  return "(" + std::to_string(sides[0]) + "," + std::to_string(sides[1]) + "," +
         std::to_string(sides[2]) + "," + std::to_string(sides[3]) + ")";
}

// Independent structural check: the first defect found, or none.
std::optional<std::string> structural_defect(const FourSidedDiscQuadrangulation &disc,
                                             const Sides &sides) {
  const std::size_t vertexCount = disc.vertexCount;
  std::size_t total = 0U;
  for (const std::size_t count : sides) total += count;
  if (disc.boundary.size() != total) return "boundary length";
  std::size_t offset = 0U;
  for (std::size_t side = 0U; side < 4U; ++side) {
    if (disc.sideStarts[side] != offset) return "side start";
    offset += sides[side];
  }

  std::map<std::pair<std::size_t, std::size_t>, std::size_t> directed;
  std::vector<std::set<std::size_t>> neighbours(vertexCount);
  std::vector<bool> used(vertexCount, false);
  for (const auto &quad : disc.quads) {
    if (std::set<std::size_t>(quad.begin(), quad.end()).size() != 4U) {
      return "quad repeats a vertex";
    }
    for (std::size_t k = 0U; k < 4U; ++k) {
      const std::size_t from = quad[k];
      const std::size_t to = quad[(k + 1U) % 4U];
      if (from >= vertexCount || to >= vertexCount) return "vertex out of range";
      if (++directed[{from, to}] > 1U) return "directed edge in two quads";
      neighbours[from].insert(to);
      neighbours[to].insert(from);
      used[from] = true;
    }
  }
  if (std::find(used.begin(), used.end(), false) != used.end()) {
    return "vertex in no quad";
  }

  std::set<std::pair<std::size_t, std::size_t>> undirected;
  std::set<std::pair<std::size_t, std::size_t>> unpaired;
  for (const auto &[edge, count] : directed) {
    (void)count;
    undirected.insert(std::minmax(edge.first, edge.second));
    if (directed.count({edge.second, edge.first}) == 0U) unpaired.insert(edge);
  }
  const std::set<std::size_t> onBoundary(disc.boundary.begin(), disc.boundary.end());
  if (onBoundary.size() != total) return "boundary repeats a vertex";
  std::set<std::pair<std::size_t, std::size_t>> cycle;
  for (std::size_t index = 0U; index < total; ++index) {
    cycle.insert({disc.boundary[index], disc.boundary[(index + 1U) % total]});
  }
  if (cycle != unpaired) return "boundary is not the one-quad edges";
  if (static_cast<long long>(vertexCount) -
          static_cast<long long>(undirected.size()) +
          static_cast<long long>(disc.quads.size()) != 1LL) {
    return "Euler characteristic";
  }

  // Manifold: the quads around each vertex form one fan, closed inside and
  // open on the boundary.
  std::vector<std::map<std::size_t, std::vector<std::size_t>>> link(vertexCount);
  for (const auto &quad : disc.quads) {
    for (std::size_t k = 0U; k < 4U; ++k) {
      const std::size_t center = quad[k];
      const std::size_t before = quad[(k + 3U) % 4U];
      const std::size_t after = quad[(k + 1U) % 4U];
      link[center][before].push_back(after);
      link[center][after].push_back(before);
    }
  }
  for (std::size_t center = 0U; center < vertexCount; ++center) {
    std::size_t ends = 0U;
    for (const auto &[node, adjacent] : link[center]) {
      (void)node;
      if (adjacent.size() > 2U) return "non-manifold fan";
      if (adjacent.size() == 1U) ++ends;
    }
    if (ends != (onBoundary.count(center) != 0U ? 2U : 0U)) return "fan not closed";
    std::set<std::size_t> reached{link[center].begin()->first};
    std::deque<std::size_t> pending{link[center].begin()->first};
    while (!pending.empty()) {
      const std::size_t node = pending.front();
      pending.pop_front();
      for (const std::size_t other : link[center][node]) {
        if (reached.insert(other).second) pending.push_back(other);
      }
    }
    if (reached.size() != link[center].size()) return "fan split";
  }

  std::vector<bool> reached(vertexCount, false);
  std::deque<std::size_t> pending{0U};
  reached[0] = true;
  std::size_t reachedCount = 1U;
  while (!pending.empty()) {
    const std::size_t vertex = pending.front();
    pending.pop_front();
    for (const std::size_t other : neighbours[vertex]) {
      if (!reached[other]) {
        reached[other] = true;
        ++reachedCount;
        pending.push_back(other);
      }
    }
  }
  if (reachedCount != vertexCount) return "disconnected";

  std::set<std::size_t> corners;
  for (const std::size_t start : disc.sideStarts) corners.insert(disc.boundary[start]);
  std::vector<directional::geometry::FourSidedDiscIrregularVertex> irregular;
  std::size_t valenceThree = 0U;
  std::size_t valenceFive = 0U;
  for (std::size_t vertex = 0U; vertex < vertexCount; ++vertex) {
    const std::size_t valence = neighbours[vertex].size();
    if (corners.count(vertex) != 0U) {
      if (valence != 2U) return "corner valence";
    } else if (onBoundary.count(vertex) != 0U) {
      if (valence != 3U) return "boundary valence";
    } else if (valence != 4U) {
      if (valence != 3U && valence != 5U) return "interior valence";
      (valence == 3U ? valenceThree : valenceFive) += 1U;
      irregular.push_back({vertex, static_cast<int>(valence)});
    }
  }
  if (irregular != disc.irregularVertices) return "reported irregular vertices";
  if (valenceThree != valenceFive) return "valence-3 and valence-5 counts differ";
  const bool equalOpposite = sides[0] == sides[2] && sides[1] == sides[3];
  if (irregular.size() != (equalOpposite ? 0U : 2U)) return "irregular vertex count";
  return std::nullopt;
}

std::optional<FourSidedDiscQuadrangulationFailure> failure_of(
    const directional::geometry::FourSidedDiscQuadrangulationResult &result) {
  const auto *failure = std::get_if<FourSidedDiscQuadrangulationFailure>(&result);
  return failure != nullptr ? std::optional{*failure} : std::nullopt;
}

void expect_filled(const Sides &sides, const std::size_t irregularVertices) {
  SCOPED_TRACE(sides_text(sides));
  const auto result = quadrangulate_four_sided_disc(sides);
  const auto *disc = std::get_if<FourSidedDiscQuadrangulation>(&result);
  ASSERT_NE(nullptr, disc);
  const auto defect = structural_defect(*disc, sides);
  EXPECT_FALSE(defect.has_value()) << defect.value_or("");
  EXPECT_EQ(irregularVertices, disc->irregularVertices.size());
  EXPECT_TRUE(result == quadrangulate_four_sided_disc(sides));
}

} // namespace

// Every input with sides 1..10 is filled with a valid disc, reported outside
// the construction domain, or (odd total) reported odd, so the domain
// predicate is exercised both ways over the whole box. 2300 of the 5000
// even-total inputs are in the domain: 100 grids and 2200 pentagon-triangle
// discs.
TEST(FourSidedDiscQuadrangulation, ExhaustiveBoxFillsTheConstructionDomainAndRejectsTheRest) {
  constexpr std::size_t kMaxSide = 10U;
  std::size_t evenInputs = 0U;
  std::size_t grids = 0U;
  std::size_t filled = 0U;
  std::size_t defects = 0U;
  for (std::size_t a = 1U; a <= kMaxSide; ++a) {
    for (std::size_t b = 1U; b <= kMaxSide; ++b) {
      for (std::size_t c = 1U; c <= kMaxSide; ++c) {
        for (std::size_t d = 1U; d <= kMaxSide; ++d) {
          const Sides sides{a, b, c, d};
          const auto result = quadrangulate_four_sided_disc(sides);
          if ((a + b + c + d) % 2U != 0U) {
            EXPECT_EQ(std::optional{FourSidedDiscQuadrangulationFailure::OddBoundary},
                      failure_of(result))
                << sides_text(sides);
            continue;
          }
          ++evenInputs;
          const auto *disc = std::get_if<FourSidedDiscQuadrangulation>(&result);
          if (disc == nullptr) {
            EXPECT_EQ(std::optional{
                          FourSidedDiscQuadrangulationFailure::OutsideConstructionDomain},
                      failure_of(result))
                << sides_text(sides);
            continue;
          }
          ++filled;
          if (a == c && b == d) ++grids;
          const auto defect = structural_defect(*disc, sides);
          if (defect.has_value() && ++defects <= 10U) {
            ADD_FAILURE() << sides_text(sides) << ": " << *defect;
          }
        }
      }
    }
  }
  EXPECT_EQ(0U, defects);
  EXPECT_EQ(5000U, evenInputs);
  EXPECT_EQ(100U, grids);
  EXPECT_EQ(2300U, filled);
}

// The prescribed sphere's region schedules, in every rotation and reflection:
// odd/odd opposite differences (30, 35, 35, 32), even/even (31, 35, 35, 31) and
// the equal-sided strip (1, 32, 1, 32).
TEST(FourSidedDiscQuadrangulation, SphereRegionSchedulesAreFilledInEverySymmetry) {
  const std::array<std::pair<Sides, std::size_t>, 3> schedules{{
      {{30U, 35U, 35U, 32U}, 2U},
      {{31U, 35U, 35U, 31U}, 2U},
      {{1U, 32U, 1U, 32U}, 0U}}};
  for (const auto &[sides, irregularVertices] : schedules) {
    const Sides mirrored{sides[3], sides[2], sides[1], sides[0]};
    for (const Sides &base : {sides, mirrored}) {
      for (std::size_t rotation = 0U; rotation < 4U; ++rotation) {
        expect_filled({base[rotation], base[(rotation + 1U) % 4U],
                       base[(rotation + 2U) % 4U], base[(rotation + 3U) % 4U]},
                      irregularVertices);
      }
    }
  }
}

// (3, 1, 1, 1) and (2, 2, 1, 1) have two adjacent one-edge sides, which force
// all four sides to one edge; (4, 1, 2, 1) has b = d = 1, which forces a = c.
// Neither is fillable with corners of valence 2 and every other boundary
// vertex of valence 3, so the construction must reject them.
TEST(FourSidedDiscQuadrangulation, RejectsUnfillableAndInvalidBoundaries) {
  using Failure = FourSidedDiscQuadrangulationFailure;
  for (const Sides &sides : {Sides{3U, 1U, 1U, 1U}, Sides{2U, 2U, 1U, 1U},
                             Sides{4U, 1U, 2U, 1U}}) {
    EXPECT_EQ(std::optional{Failure::OutsideConstructionDomain},
              failure_of(quadrangulate_four_sided_disc(sides)))
        << sides_text(sides);
  }
  EXPECT_EQ(std::optional{Failure::OddBoundary},
            failure_of(quadrangulate_four_sided_disc({1U, 1U, 1U, 2U})));
  EXPECT_EQ(std::optional{Failure::NonPositiveSide},
            failure_of(quadrangulate_four_sided_disc({0U, 2U, 2U, 2U})));
  constexpr std::size_t tooLong =
      directional::geometry::kFourSidedDiscMaxSideCount + 1U;
  EXPECT_EQ(std::optional{Failure::SideBeyondSizeBound},
            failure_of(quadrangulate_four_sided_disc({tooLong, 1U, tooLong, 1U})));
  EXPECT_STREQ("outside-construction-domain",
               directional::geometry::four_sided_disc_quadrangulation_failure_name(
                   Failure::OutsideConstructionDomain));
}

TEST(FourSidedDiscQuadrangulation, RepeatedCallsGiveIdenticalDiscs) {
  for (const Sides &sides : {Sides{30U, 35U, 35U, 32U}, Sides{31U, 35U, 35U, 31U},
                             Sides{1U, 32U, 1U, 32U}, Sides{2U, 3U, 6U, 5U}}) {
    const auto first = quadrangulate_four_sided_disc(sides);
    ASSERT_TRUE(std::holds_alternative<FourSidedDiscQuadrangulation>(first))
        << sides_text(sides);
    EXPECT_TRUE(first == quadrangulate_four_sided_disc(sides)) << sides_text(sides);
  }
}

namespace {

using directional::geometry::EmbeddedFourSidedDisc;
using directional::geometry::PlanarQuadDiscFailure;
using directional::geometry::PlanarQuadDiscFailureReason;
using directional::geometry::embed_four_sided_disc_in_unit_square;
using directional::geometry::verify_planar_quad_disc_in_unit_square;

std::optional<PlanarQuadDiscFailure> verify(const EmbeddedFourSidedDisc &embedded) {
  return verify_planar_quad_disc_in_unit_square(
      embedded.disc.quads, embedded.disc.boundary, embedded.disc.sideStarts,
      embedded.positions);
}

std::string failure_text(const std::optional<PlanarQuadDiscFailure> &failure) {
  if (!failure.has_value()) return "accepted";
  return std::string(directional::geometry::planar_quad_disc_failure_reason_name(
             failure->reason)) +
         " quad=" + (failure->quad ? std::to_string(*failure->quad) : "-") +
         " boundary=" +
         (failure->boundaryIndex ? std::to_string(*failure->boundaryIndex) : "-");
}

// The embedding keeps the combinatorial disc and the verifier accepts it.
void expect_embedded(const Sides &sides) {
  SCOPED_TRACE(sides_text(sides));
  const auto quadrangulated = quadrangulate_four_sided_disc(sides);
  const auto embedded = embed_four_sided_disc_in_unit_square(sides);
  const auto *disc = std::get_if<FourSidedDiscQuadrangulation>(&quadrangulated);
  const auto *placed = std::get_if<EmbeddedFourSidedDisc>(&embedded);
  ASSERT_NE(nullptr, disc);
  ASSERT_NE(nullptr, placed);
  EXPECT_TRUE(placed->disc == *disc);
  ASSERT_EQ(disc->vertexCount, placed->positions.size());
  const auto failure = verify(*placed);
  EXPECT_FALSE(failure.has_value()) << failure_text(failure);
}

} // namespace

// Every in-domain input with sides 1..10 embeds in the unit square and passes
// the independent verifier; every other input fails as the quadrangulation
// does.
TEST(FourSidedDiscQuadrangulation, EveryInDomainBoxInputEmbedsInTheUnitSquare) {
  constexpr std::size_t kMaxSide = 10U;
  std::size_t embeddedCount = 0U;
  for (std::size_t a = 1U; a <= kMaxSide; ++a) {
    for (std::size_t b = 1U; b <= kMaxSide; ++b) {
      for (std::size_t c = 1U; c <= kMaxSide; ++c) {
        for (std::size_t d = 1U; d <= kMaxSide; ++d) {
          const Sides sides{a, b, c, d};
          const auto quadrangulated = quadrangulate_four_sided_disc(sides);
          if (const auto failure = failure_of(quadrangulated)) {
            const auto embedded = embed_four_sided_disc_in_unit_square(sides);
            const auto *embeddingFailure =
                std::get_if<FourSidedDiscQuadrangulationFailure>(&embedded);
            ASSERT_NE(nullptr, embeddingFailure) << sides_text(sides);
            EXPECT_EQ(*failure, *embeddingFailure) << sides_text(sides);
            continue;
          }
          ++embeddedCount;
          expect_embedded(sides);
        }
      }
    }
  }
  EXPECT_EQ(2300U, embeddedCount);
}

TEST(FourSidedDiscQuadrangulation, SphereRegionSchedulesEmbedInEverySymmetry) {
  for (const Sides &sides : {Sides{30U, 35U, 35U, 32U}, Sides{31U, 35U, 35U, 31U},
                             Sides{1U, 32U, 1U, 32U}}) {
    const Sides mirrored{sides[3], sides[2], sides[1], sides[0]};
    for (const Sides &base : {sides, mirrored}) {
      for (std::size_t rotation = 0U; rotation < 4U; ++rotation) {
        expect_embedded({base[rotation], base[(rotation + 1U) % 4U],
                         base[(rotation + 2U) % 4U], base[(rotation + 3U) % 4U]});
      }
    }
  }
}

// Each tamper of a real embedded disc is rejected for its own reason.
TEST(FourSidedDiscQuadrangulation, PlanarQuadDiscVerifierRejectsEachTamper) {
  using Reason = PlanarQuadDiscFailureReason;
  const auto embedded = embed_four_sided_disc_in_unit_square({30U, 35U, 35U, 32U});
  const auto *base = std::get_if<EmbeddedFourSidedDisc>(&embedded);
  ASSERT_NE(nullptr, base);
  ASSERT_FALSE(verify(*base).has_value()) << failure_text(verify(*base));
  const auto &quads = base->disc.quads;
  const auto &boundary = base->disc.boundary;
  const auto &sideStarts = base->disc.sideStarts;

  {
    // An interior vertex reflected through the next corner of one of its
    // quads: that corner's turn changes sign.
    const std::set<std::size_t> onBoundary(boundary.begin(), boundary.end());
    std::optional<std::pair<std::size_t, std::size_t>> moved;
    for (const auto &quad : quads) {
      for (std::size_t k = 0U; k < 4U && !moved; ++k) {
        if (onBoundary.count(quad[k]) == 0U) moved = {quad[k], quad[(k + 1U) % 4U]};
      }
      if (moved) break;
    }
    ASSERT_TRUE(moved.has_value());
    auto positions = base->positions;
    const auto &next = positions[moved->second];
    const auto &vertex = positions[moved->first];
    positions[moved->first] = {next.x + next.x - vertex.x, next.y + next.y - vertex.y};
    const auto failure =
        verify_planar_quad_disc_in_unit_square(quads, boundary, sideStarts, positions);
    ASSERT_TRUE(failure.has_value());
    EXPECT_EQ(Reason::CellNotStrictlyConvex, failure->reason) << failure_text(failure);
    EXPECT_TRUE(failure->quad.has_value());
  }
  {
    auto positions = base->positions;
    positions[boundary[1]].x += ENumber(EInt(1), EInt(1000));
    const auto failure =
        verify_planar_quad_disc_in_unit_square(quads, boundary, sideStarts, positions);
    ASSERT_TRUE(failure.has_value());
    EXPECT_EQ(Reason::BoundaryPositionMismatch, failure->reason) << failure_text(failure);
    EXPECT_EQ(std::optional<std::size_t>{1U}, failure->boundaryIndex);
  }
  {
    auto reversedQuads = quads;
    std::reverse(reversedQuads.front().begin(), reversedQuads.front().end());
    const auto failure = verify_planar_quad_disc_in_unit_square(
        reversedQuads, boundary, sideStarts, base->positions);
    ASSERT_TRUE(failure.has_value());
    EXPECT_EQ(Reason::CellNotStrictlyConvex, failure->reason) << failure_text(failure);
    EXPECT_EQ(std::optional<std::size_t>{0U}, failure->quad);
  }
  {
    auto outOfRange = quads;
    outOfRange.front()[0] = base->positions.size();
    const auto failure = verify_planar_quad_disc_in_unit_square(
        outOfRange, boundary, sideStarts, base->positions);
    ASSERT_TRUE(failure.has_value());
    EXPECT_EQ(Reason::MalformedInput, failure->reason) << failure_text(failure);
    EXPECT_EQ(std::optional<std::size_t>{0U}, failure->quad);
  }
  {
    // Every remaining cell is still strictly convex and the boundary still
    // fits, but the cells no longer tile the square.
    auto missingCell = quads;
    missingCell.pop_back();
    const auto failure = verify_planar_quad_disc_in_unit_square(
        missingCell, boundary, sideStarts, base->positions);
    ASSERT_TRUE(failure.has_value());
    EXPECT_EQ(Reason::AreaMismatch, failure->reason) << failure_text(failure);
  }
}

TEST(FourSidedDiscQuadrangulation, RepeatedEmbeddingsGiveExactlyEqualPositions) {
  for (const Sides &sides : {Sides{30U, 35U, 35U, 32U}, Sides{31U, 35U, 35U, 31U},
                             Sides{1U, 32U, 1U, 32U}, Sides{2U, 3U, 6U, 5U}}) {
    const auto first = embed_four_sided_disc_in_unit_square(sides);
    ASSERT_TRUE(std::holds_alternative<EmbeddedFourSidedDisc>(first)) << sides_text(sides);
    EXPECT_TRUE(first == embed_four_sided_disc_in_unit_square(sides)) << sides_text(sides);
  }
}

namespace {

// The quad and vertex counts of the disc for these sides.
std::pair<std::size_t, std::size_t> quad_and_vertex_counts(const Sides &sides) {
  const auto result = quadrangulate_four_sided_disc(sides);
  const auto *disc = std::get_if<FourSidedDiscQuadrangulation>(&result);
  if (disc == nullptr) return {0U, 0U};
  return {disc->quads.size(), disc->vertexCount};
}

} // namespace

// Pins the spoke choice by counts derived by hand from it (in canonical sides
// A, B, C, D: g5 = 1, hg = (C + D - A - B) / 2 - 1; x = g1 = D - B - 1 and
// y = g4 = C - A - 1 when x is in [1, A - 1] and y in [1, B - 1], else
// x = A - 1 and y = B - 1; quads g1 g2 + g2 g3 + g3 g4 + g4 g5 + g5 g1 +
// hg hu + hu hv + hv hg; vertices quads + (A + B + C + D) / 2 + 1).
// - (30, 35, 35, 32), (31, 35, 35, 31) in every rotation and reflection: the
//   canonical sides are (32, 30, 35, 35), (30, 32, 35, 35) or (31, 31, 35, 35),
//   with spokes (4, 28, 28, 2, 1), (2, 28, 28, 4, 1) or (3, 28, 28, 3, 1) and
//   hg = hu = hv = 3: 958 + 27 = 985 quads and 985 + 66 + 1 = 1052 vertices.
// - (4, 4, 6, 6): spokes (1, 3, 3, 1, 1), hg = hu = hv = 1: 20 quads, 31
//   vertices.
// - (2, 10, 8, 8): D - B - 1 < 1, so spokes (1, 1, 1, 9, 1), hg = 1,
//   hu = hv = 5: 21 + 35 = 56 quads, 71 vertices.
// - (3, 3, 7, 7): D - B - 1 = 3 > A - 1, so spokes (2, 1, 1, 2, 1), hg = 3,
//   hu = hv = 2: 9 + 16 = 25 quads, 36 vertices.
// Fails if the construction takes any other spokes for these sides.
TEST(FourSidedDiscQuadrangulation, LayoutCountsFollowTheSpokeChoice) {
  using Counts = std::pair<std::size_t, std::size_t>;
  for (const Sides &sides : {Sides{30U, 35U, 35U, 32U}, Sides{31U, 35U, 35U, 31U}}) {
    const Sides mirrored{sides[3], sides[2], sides[1], sides[0]};
    for (const Sides &base : {sides, mirrored}) {
      for (std::size_t rotation = 0U; rotation < 4U; ++rotation) {
        const Sides rotated{base[rotation], base[(rotation + 1U) % 4U],
                            base[(rotation + 2U) % 4U], base[(rotation + 3U) % 4U]};
        EXPECT_EQ((Counts{985U, 1052U}), quad_and_vertex_counts(rotated)) << sides_text(rotated);
      }
    }
  }
  EXPECT_EQ((Counts{20U, 31U}), quad_and_vertex_counts({4U, 4U, 6U, 6U}));
  EXPECT_EQ((Counts{56U, 71U}), quad_and_vertex_counts({2U, 10U, 8U, 8U}));
  EXPECT_EQ((Counts{25U, 36U}), quad_and_vertex_counts({3U, 3U, 7U, 7U}));
}

// Every input with sides 1..16: an in-domain input embeds in the unit square,
// passes the independent verifier, and its admitted demand is exactly what
// was built (vertices, quads, two exact numbers per position, no triangles);
// an even input outside the domain is admitted at zero. 19688 of the 32768
// even-total inputs are in the domain: 256 grids and 19432 pentagon-triangle
// discs. Fails if the admission and the construction count different spokes.
TEST(FourSidedDiscQuadrangulation, EveryInDomainInputToSixteenEmbedsAtItsAdmittedSize) {
  using directional::geometry::QuadAssemblyResources;
  constexpr std::size_t kMaxSide = 16U;
  std::size_t evenInputs = 0U;
  std::size_t grids = 0U;
  std::size_t embeddedCount = 0U;
  std::size_t mismatches = 0U;
  for (std::size_t a = 1U; a <= kMaxSide; ++a) {
    for (std::size_t b = 1U; b <= kMaxSide; ++b) {
      for (std::size_t c = 1U; c <= kMaxSide; ++c) {
        for (std::size_t d = 1U; d <= kMaxSide; ++d) {
          const Sides sides{a, b, c, d};
          if ((a + b + c + d) % 2U != 0U) continue;
          ++evenInputs;
          const auto demand = directional::geometry::four_sided_disc_resources(sides, true);
          const auto *need = std::get_if<QuadAssemblyResources>(&demand);
          ASSERT_NE(nullptr, need) << sides_text(sides);
          const auto embedded = embed_four_sided_disc_in_unit_square(sides);
          const auto *placed = std::get_if<EmbeddedFourSidedDisc>(&embedded);
          if (placed == nullptr) {
            const auto *refused = std::get_if<FourSidedDiscQuadrangulationFailure>(&embedded);
            ASSERT_NE(nullptr, refused) << sides_text(sides);
            EXPECT_EQ(FourSidedDiscQuadrangulationFailure::OutsideConstructionDomain, *refused)
                << sides_text(sides);
            EXPECT_TRUE(*need == QuadAssemblyResources{}) << sides_text(sides);
            continue;
          }
          ++embeddedCount;
          if (a == c && b == d) ++grids;
          const auto failure = verify(*placed);
          const bool admitted = need->vertices == placed->disc.vertexCount &&
                                need->quads == placed->disc.quads.size() &&
                                need->triangles == 0U &&
                                need->exactNumbers == 2U * placed->positions.size();
          if ((failure.has_value() || !admitted) && ++mismatches <= 10U) {
            ADD_FAILURE() << sides_text(sides) << ": " << failure_text(failure)
                          << (admitted ? "" : " demand differs from the built disc");
          }
        }
      }
    }
  }
  EXPECT_EQ(0U, mismatches);
  EXPECT_EQ(32768U, evenInputs);
  EXPECT_EQ(256U, grids);
  EXPECT_EQ(19688U, embeddedCount);
}
