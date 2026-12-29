#include <directional/authority/SourceCanonicalOrder.h>
#include <directional/core/TriMesh.h>

#include <gtest/gtest.h>

#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <random>
#include <stdexcept>
#include <utility>
#include <variant>
#include <vector>

namespace {

using directional::TriMesh;
using directional::authority::compute_source_canonical_order;
using directional::authority::SourceCanonicalOrder;
using directional::authority::SourceCanonicalOrderErrorCode;
using directional::authority::SourceCanonicalOrderFailure;
using directional::authority::SourceCanonicalOrderResult;
using directional::authority::SourceEdgeTopologyKey;
using directional::authority::SourceFaceId;
using directional::authority::SourceVertexId;

using Point = std::array<double, 3>;
using Triangle = std::array<int, 3>;

TriMesh make_mesh(const std::vector<Point> &points,
                  const std::vector<Triangle> &triangles) {
  TriMesh mesh;
  mesh.V.resize(static_cast<Eigen::Index>(points.size()), 3);
  for (std::size_t v = 0; v < points.size(); ++v) {
    for (int k = 0; k < 3; ++k) {
      mesh.V(static_cast<Eigen::Index>(v), k) = points[v][k];
    }
  }
  mesh.F.resize(static_cast<Eigen::Index>(triangles.size()), 3);
  for (std::size_t f = 0; f < triangles.size(); ++f) {
    for (int c = 0; c < 3; ++c) {
      mesh.F(static_cast<Eigen::Index>(f), c) = triangles[f][c];
    }
  }
  return mesh;
}

SourceCanonicalOrder order_of(const TriMesh &mesh) {
  auto result = compute_source_canonical_order(mesh);
  if (!std::holds_alternative<SourceCanonicalOrder>(result)) {
    ADD_FAILURE() << "expected an order, got refusal code "
                  << static_cast<int>(
                         std::get<SourceCanonicalOrderFailure>(result).code);
    throw std::runtime_error("canonical order refused");
  }
  return std::get<SourceCanonicalOrder>(std::move(result));
}

SourceVertexId vertex(std::size_t row, std::size_t extent) {
  return SourceVertexId::from_index(static_cast<std::int64_t>(row), extent)
      .value();
}

SourceFaceId face(std::size_t row, std::size_t extent) {
  return SourceFaceId::from_index(static_cast<std::int64_t>(row), extent).value();
}

// Row permutations of one mesh: vertexTo[v] and faceTo[f] are the new rows.
struct PermutedMesh {
  TriMesh mesh;
  std::vector<std::size_t> vertexTo;
  std::vector<std::size_t> faceTo;
};

std::vector<std::size_t> seeded_permutation(std::size_t n, std::uint32_t seed) {
  std::vector<std::size_t> perm(n);
  std::iota(perm.begin(), perm.end(), std::size_t{0});
  std::mt19937 rng(seed);
  // rng() % k is used instead of a standard distribution, so the permutation
  // does not depend on the standard library.
  for (std::size_t i = n; i > 1; --i) {
    std::swap(perm[i - 1], perm[rng() % i]);
  }
  return perm;
}

PermutedMesh permute_rows(const TriMesh &base, std::uint32_t seed) {
  const auto vertexCount = static_cast<std::size_t>(base.V.rows());
  const auto faceCount = static_cast<std::size_t>(base.F.rows());
  PermutedMesh out;
  out.vertexTo = seeded_permutation(vertexCount, seed);
  out.faceTo = seeded_permutation(faceCount, seed ^ 0x9e3779b9u);
  out.mesh.V.resize(base.V.rows(), 3);
  out.mesh.F.resize(base.F.rows(), 3);
  for (std::size_t v = 0; v < vertexCount; ++v) {
    out.mesh.V.row(static_cast<Eigen::Index>(out.vertexTo[v])) =
        base.V.row(static_cast<Eigen::Index>(v));
  }
  for (std::size_t f = 0; f < faceCount; ++f) {
    for (int c = 0; c < 3; ++c) {
      out.mesh.F(static_cast<Eigen::Index>(out.faceTo[f]), c) = static_cast<int>(
          out.vertexTo[static_cast<std::size_t>(base.F(static_cast<Eigen::Index>(f), c))]);
    }
  }
  return out;
}

// Ranks and face keys of the permuted mesh, read at the permuted rows, must equal
// those of the base mesh read at the base rows.
void expect_row_permutation_invariant(const TriMesh &base,
                                      const std::vector<std::uint32_t> &seeds) {
  const auto baseOrder = order_of(base);
  const auto vertexCount = static_cast<std::size_t>(base.V.rows());
  const auto faceCount = static_cast<std::size_t>(base.F.rows());
  for (const auto seed : seeds) {
    const auto permuted = permute_rows(base, seed);
    const auto permutedOrder = order_of(permuted.mesh);
    for (std::size_t v = 0; v < vertexCount; ++v) {
      EXPECT_EQ(baseOrder.vertex_rank(vertex(v, vertexCount)),
                permutedOrder.vertex_rank(vertex(permuted.vertexTo[v], vertexCount)))
          << "seed " << seed << " vertex row " << v;
    }
    for (std::size_t f = 0; f < faceCount; ++f) {
      EXPECT_EQ(baseOrder.face_rank(face(f, faceCount)),
                permutedOrder.face_rank(face(permuted.faceTo[f], faceCount)))
          << "seed " << seed << " face row " << f;
      EXPECT_EQ(baseOrder.face_key(face(f, faceCount)),
                permutedOrder.face_key(face(permuted.faceTo[f], faceCount)))
          << "seed " << seed << " face row " << f;
    }
  }
}

std::vector<Point> fan_points() {
  return {{0, 0, 0},  {2, 0, 0},  {1, 1, 0},  {-1, 1, 0},
          {-2, 0, 0}, {-1, -1, 0}, {1, -1, 0}};
}

std::vector<Triangle> fan_triangles() {
  std::vector<Triangle> triangles;
  for (int i = 1; i <= 6; ++i) {
    triangles.push_back({0, i, i % 6 + 1});
  }
  return triangles;
}

std::vector<Point> cube_points() {
  return {{-1, -1, -1}, {1, -1, -1}, {1, 1, -1}, {-1, 1, -1},
          {-1, -1, 1},  {1, -1, 1},  {1, 1, 1},  {-1, 1, 1}};
}

std::vector<Triangle> cube_triangles() {
  return {{0, 2, 1}, {0, 3, 2}, {4, 5, 6}, {4, 6, 7}, {0, 1, 5}, {0, 5, 4},
          {3, 6, 2}, {3, 7, 6}, {0, 4, 7}, {0, 7, 3}, {1, 2, 6}, {1, 6, 5}};
}

// Two triangles that meet at one point. Row 0 and row 3 are coincident, but each
// sheet has a different fan, so refinement must separate them.
std::vector<Point> bowtie_points() {
  return {{0, 0, 0}, {1, 0, 0}, {0, 1, 0}, {0, 0, 0}, {-1, 0, 0}, {0, -1, 0}};
}

std::vector<Triangle> bowtie_triangles() { return {{0, 1, 2}, {3, 4, 5}}; }

const std::vector<std::uint32_t> kSeeds = {1, 2, 3, 5, 8, 13};

TEST(SourceCanonicalOrderTests, FanRanksAreInvariantUnderRowPermutations) {
  expect_row_permutation_invariant(make_mesh(fan_points(), fan_triangles()), kSeeds);
}

TEST(SourceCanonicalOrderTests, ClosedCubeRanksAreInvariantUnderRowPermutations) {
  expect_row_permutation_invariant(make_mesh(cube_points(), cube_triangles()), kSeeds);
}

TEST(SourceCanonicalOrderTests, CoincidentVerticesWithDistinctFansAreSeparatedAndInvariant) {
  const auto mesh = make_mesh(bowtie_points(), bowtie_triangles());
  const auto order = order_of(mesh);
  // Lexicographic coordinate order is (-1,0,0) < (0,-1,0) < (0,0,0) < (0,1,0) < (1,0,0).
  // The two coincident rows split on their incident faces: row 3 sees the colour
  // pair (0,1) and row 0 sees (3,4), so row 3 ranks first.
  EXPECT_EQ(order.vertex_rank(vertex(4, 6)), 0u);
  EXPECT_EQ(order.vertex_rank(vertex(5, 6)), 1u);
  EXPECT_EQ(order.vertex_rank(vertex(3, 6)), 2u);
  EXPECT_EQ(order.vertex_rank(vertex(0, 6)), 3u);
  EXPECT_EQ(order.vertex_rank(vertex(2, 6)), 4u);
  EXPECT_EQ(order.vertex_rank(vertex(1, 6)), 5u);
  EXPECT_EQ(order.face_rank(face(1, 2)), 0u);
  EXPECT_EQ(order.face_rank(face(0, 2)), 1u);
  expect_row_permutation_invariant(mesh, kSeeds);
}

TEST(SourceCanonicalOrderTests, HandDerivedRanksOnSmallFan) {
  // Lexicographic order of the points: (-1,0,0) < (0,0,0) < (0,1,0) < (1,0,0).
  const auto mesh = make_mesh({{0, 0, 0}, {1, 0, 0}, {0, 1, 0}, {-1, 0, 0}},
                              {{0, 1, 2}, {0, 2, 3}});
  const auto order = order_of(mesh);
  EXPECT_EQ(order.vertex_rank(vertex(0, 4)), 1u);
  EXPECT_EQ(order.vertex_rank(vertex(1, 4)), 3u);
  EXPECT_EQ(order.vertex_rank(vertex(2, 4)), 2u);
  EXPECT_EQ(order.vertex_rank(vertex(3, 4)), 0u);
  // Face 0 has ranks {1,3,2}, sorted key (1,2,3). Face 1 has ranks {1,2,0}, sorted key (0,1,2).
  EXPECT_EQ(order.face_key(face(0, 2)), (std::array<std::size_t, 3>{1, 2, 3}));
  EXPECT_EQ(order.face_key(face(1, 2)), (std::array<std::size_t, 3>{0, 1, 2}));
  EXPECT_EQ(order.face_rank(face(1, 2)), 0u);
  EXPECT_EQ(order.face_rank(face(0, 2)), 1u);
  const auto edge = SourceEdgeTopologyKey::make(vertex(1, 4), vertex(2, 4)).value();
  EXPECT_EQ(order.edge_key(edge), (std::array<std::size_t, 2>{2, 3}));
}

TEST(SourceCanonicalOrderTests, UnbrokenSymmetricDuplicateRefuses) {
  // Two identical, disjoint, coincident triangles: rows {0,3}, {1,4} and {2,5}
  // keep one class each. The class at the lowest coordinate is reported.
  const auto mesh = make_mesh(
      {{0, 0, 0}, {1, 0, 0}, {0, 1, 0}, {0, 0, 0}, {1, 0, 0}, {0, 1, 0}},
      {{0, 1, 2}, {3, 4, 5}});
  const auto result = compute_source_canonical_order(mesh);
  ASSERT_TRUE(std::holds_alternative<SourceCanonicalOrderFailure>(result));
  const auto &failure = std::get<SourceCanonicalOrderFailure>(result);
  EXPECT_EQ(failure.code, SourceCanonicalOrderErrorCode::AmbiguousSourceVertexOrder);
  EXPECT_EQ(failure.vertexRows, (std::vector<std::size_t>{0, 3}));
}

TEST(SourceCanonicalOrderTests, DuplicateFaceTripleRefuses) {
  // The same vertex triple in two rows, in different corner order.
  const auto mesh = make_mesh({{0, 0, 0}, {1, 0, 0}, {0, 1, 0}, {0, 0, 1}},
                              {{0, 1, 2}, {2, 0, 1}, {0, 1, 3}});
  const auto result = compute_source_canonical_order(mesh);
  ASSERT_TRUE(std::holds_alternative<SourceCanonicalOrderFailure>(result));
  const auto &failure = std::get<SourceCanonicalOrderFailure>(result);
  EXPECT_EQ(failure.code, SourceCanonicalOrderErrorCode::DuplicateSourceFace);
  EXPECT_EQ(failure.faceRows, (std::vector<std::size_t>{0, 1}));
}

TEST(SourceCanonicalOrderTests, SignedZeroDoesNotChangeTheOrder) {
  // The bowtie with a -0.0 coordinate in the coincident row must rank exactly as
  // the +0.0 version does, and must not refuse.
  auto negativeZero = bowtie_points();
  negativeZero[3] = {-0.0, 0.0, -0.0};
  const auto positive = order_of(make_mesh(bowtie_points(), bowtie_triangles()));
  const auto negative = order_of(make_mesh(negativeZero, bowtie_triangles()));
  for (std::size_t v = 0; v < 6; ++v) {
    EXPECT_EQ(positive.vertex_rank(vertex(v, 6)), negative.vertex_rank(vertex(v, 6)))
        << "vertex row " << v;
  }
}

TEST(SourceCanonicalOrderTests, RefusesNonFiniteCoordinatesAndInvalidFaces) {
  auto nan = fan_points();
  nan[4][1] = std::nan("");
  auto result = compute_source_canonical_order(make_mesh(nan, fan_triangles()));
  ASSERT_TRUE(std::holds_alternative<SourceCanonicalOrderFailure>(result));
  EXPECT_EQ(std::get<SourceCanonicalOrderFailure>(result).code,
            SourceCanonicalOrderErrorCode::NonFiniteVertex);
  EXPECT_EQ(std::get<SourceCanonicalOrderFailure>(result).vertexRows,
            (std::vector<std::size_t>{4}));

  result = compute_source_canonical_order(
      make_mesh(fan_points(), {{0, 1, 2}, {0, 2, 7}}));
  ASSERT_TRUE(std::holds_alternative<SourceCanonicalOrderFailure>(result));
  EXPECT_EQ(std::get<SourceCanonicalOrderFailure>(result).code,
            SourceCanonicalOrderErrorCode::InvalidSourceFace);
  EXPECT_EQ(std::get<SourceCanonicalOrderFailure>(result).faceRows,
            (std::vector<std::size_t>{1}));
  EXPECT_TRUE(std::get<SourceCanonicalOrderFailure>(result).domainError.has_value());

  result = compute_source_canonical_order(make_mesh(fan_points(), {{0, 1, 1}}));
  ASSERT_TRUE(std::holds_alternative<SourceCanonicalOrderFailure>(result));
  EXPECT_EQ(std::get<SourceCanonicalOrderFailure>(result).code,
            SourceCanonicalOrderErrorCode::InvalidSourceFace);
}

} // namespace
