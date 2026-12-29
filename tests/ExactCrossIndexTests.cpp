#include <directional/authority/ExactCrossIndex.h>
#include <directional/authority/ExactCrossSweep.h>
#include <directional/authority/ExactTangentRays.h>
#include <directional/core/TriMesh.h>

#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <vector>

namespace {

using directional::TriMesh;
using directional::authority::check_poincare_hopf_index_sum;
using directional::authority::check_reciprocal_labels;
using directional::authority::ExactCrossIndexErrorCode;
using directional::authority::ExactCrossIndexFailure;
using directional::authority::ExactSweptCrossField;
using directional::authority::ExactVector3;
using directional::authority::ExactVertexIndexNumerators;
using directional::authority::ExactVertexIndexResult;
using directional::authority::exact_face_normal;
using directional::authority::exact_point;
using directional::authority::exact_vertex_index_numerators;
using directional::authority::FieldExactRational;
using directional::authority::nearest_branch_label;

using Point = std::array<double, 3>;
using Rational = FieldExactRational;

Rational R(const int value) { return Rational::from_integer(value); }

ExactVector3 vec(const int x, const int y, const int z) { return {R(x), R(y), R(z)}; }

TriMesh make_mesh(const std::vector<Point> &vertices, const std::vector<std::array<int, 3>> &faces) {
  Eigen::MatrixXd V(static_cast<Eigen::Index>(vertices.size()), 3);
  for (std::size_t v = 0; v < vertices.size(); ++v) {
    V.row(static_cast<Eigen::Index>(v)) << vertices[v][0], vertices[v][1], vertices[v][2];
  }
  Eigen::MatrixXi F(static_cast<Eigen::Index>(faces.size()), 3);
  for (std::size_t f = 0; f < faces.size(); ++f) {
    F.row(static_cast<Eigen::Index>(f)) << faces[f][0], faces[f][1], faces[f][2];
  }
  TriMesh mesh;
  mesh.set_mesh(V, F);
  return mesh;
}

ExactVector3 exact_row(const TriMesh &mesh, const Eigen::Index row) {
  const auto point = exact_point({mesh.V(row, 0), mesh.V(row, 1), mesh.V(row, 2)});
  return point.value();
}

ExactVector3 difference(const ExactVector3 &a, const ExactVector3 &b) {
  return {a[0] - b[0], a[1] - b[1], a[2] - b[2]};
}

std::size_t face_count(const TriMesh &mesh) { return static_cast<std::size_t>(mesh.F.rows()); }
std::size_t edge_count(const TriMesh &mesh) { return static_cast<std::size_t>(mesh.EV.rows()); }

// Builds the field of the given face representatives, with the edge labels the
// sweep would store: nearest-branch labels in the canonical (lower rank first)
// direction, checked for reciprocity. Ranks follow the sweep's sorted-corner order.
ExactSweptCrossField field_from_rays(const TriMesh &mesh, const std::vector<ExactVector3> &rays) {
  const std::size_t faces = face_count(mesh);
  std::vector<ExactVector3> normals(faces);
  std::vector<std::array<ExactVector3, 3>> sortedCorners(faces);
  for (std::size_t f = 0; f < faces; ++f) {
    const auto row = static_cast<Eigen::Index>(f);
    std::array<ExactVector3, 3> corners{exact_row(mesh, mesh.F(row, 0)), exact_row(mesh, mesh.F(row, 1)),
                                        exact_row(mesh, mesh.F(row, 2))};
    normals[f] = exact_face_normal(corners[0], corners[1], corners[2]).value();
    sortedCorners[f] = corners;
    std::sort(sortedCorners[f].begin(), sortedCorners[f].end());
  }
  std::vector<std::size_t> order(faces);
  std::iota(order.begin(), order.end(), std::size_t{0});
  std::stable_sort(order.begin(), order.end(), [&](std::size_t left, std::size_t right) {
    return sortedCorners[left] < sortedCorners[right];
  });
  std::vector<std::size_t> rank(faces);
  for (std::size_t position = 0; position < faces; ++position) rank[order[position]] = position;

  ExactSweptCrossField field;
  field.faceRays = rays;
  field.edgeLabels.assign(edge_count(mesh), -1);
  for (std::size_t e = 0; e < edge_count(mesh); ++e) {
    const auto row = static_cast<Eigen::Index>(e);
    if (mesh.EF(row, 1) < 0) continue;
    const auto a = static_cast<std::size_t>(mesh.EF(row, 0));
    const auto b = static_cast<std::size_t>(mesh.EF(row, 1));
    const std::size_t forward = rank[a] < rank[b] ? a : b;
    const std::size_t backward = forward == a ? b : a;
    const ExactVector3 p = exact_row(mesh, mesh.EV(row, 0));
    const ExactVector3 q = exact_row(mesh, mesh.EV(row, 1));
    const ExactVector3 hinge = q < p ? difference(p, q) : difference(q, p);
    const auto forwardLabel = nearest_branch_label(hinge, normals[forward], rays[forward], normals[backward],
                                                   rays[backward], true);
    const auto backwardLabel = nearest_branch_label(hinge, normals[backward], rays[backward],
                                                    normals[forward], rays[forward], false);
    field.edgeLabels[e] = check_reciprocal_labels(forwardLabel.value(), backwardLabel.value()).value();
  }
  return field;
}

std::vector<ExactVector3> face_normals(const TriMesh &mesh) {
  std::vector<ExactVector3> normals;
  for (std::size_t f = 0; f < face_count(mesh); ++f) {
    const auto row = static_cast<Eigen::Index>(f);
    normals.push_back(exact_face_normal(exact_row(mesh, mesh.F(row, 0)), exact_row(mesh, mesh.F(row, 1)),
                                        exact_row(mesh, mesh.F(row, 2)))
                          .value());
  }
  return normals;
}

// Flat fan of four right-angle triangles around the centre vertex 0 (the ring
// 1..4 is the boundary). Faces (0,1,2), (0,2,3), (0,3,4), (0,4,1).
TriMesh flat_fan() {
  return make_mesh({{0, 0, 0}, {1, 0, 0}, {0, 1, 0}, {-1, 0, 0}, {0, -1, 0}},
                   {{0, 1, 2}, {0, 2, 3}, {0, 3, 4}, {0, 4, 1}});
}

// Closed axis-aligned cube on the unit corners (12 triangles, outward orientation).
TriMesh closed_cube() {
  return make_mesh({{0, 0, 0}, {1, 0, 0}, {1, 1, 0}, {0, 1, 0}, {0, 0, 1}, {1, 0, 1}, {1, 1, 1}, {0, 1, 1}},
                   {{0, 2, 1}, {0, 3, 2}, {4, 5, 6}, {4, 6, 7}, {0, 1, 5}, {0, 5, 4},
                    {3, 7, 6}, {3, 6, 2}, {0, 4, 7}, {0, 7, 3}, {1, 6, 5}, {1, 2, 6}});
}

// Axis-aligned cross: the ray along the axis that is tangent to the face.
std::vector<ExactVector3> axis_rays(const TriMesh &mesh) {
  std::vector<ExactVector3> rays;
  for (const ExactVector3 &normal : face_normals(mesh)) {
    if (normal[0] != R(0)) {
      rays.push_back(vec(0, 1, 0));
    } else if (normal[1] != R(0)) {
      rays.push_back(vec(0, 0, 1));
    } else {
      rays.push_back(vec(1, 0, 0));
    }
  }
  return rays;
}

// First face row that contains the vertex: where the star walk starts.
std::size_t first_row_containing(const TriMesh &mesh, const int vertex) {
  for (std::size_t f = 0; f < face_count(mesh); ++f) {
    const auto row = static_cast<Eigen::Index>(f);
    for (Eigen::Index k = 0; k < 3; ++k) {
      if (mesh.F(row, k) == vertex) return f;
    }
  }
  return face_count(mesh);
}

ExactVertexIndexNumerators numerators_or_fail(const ExactVertexIndexResult &result) {
  EXPECT_TRUE(result.ok()) << "failure code " << static_cast<int>(result.failure().code);
  return result.ok() ? result.value() : ExactVertexIndexNumerators{};
}

} // namespace

// Grid of 3x3 vertices (id = x + 3y), unit cells split along the same diagonal.
// The centre vertex 4 has six incident faces, all with ray (1,0,0). The spokes
// lie at 0, 45, 90, 180, 225, 270 degrees. The four axis rays of each cross are
// counted once in the half-open wedges (0 in the last wedge (270,360]; 90, 180
// and 270 in the wedges that end on them). W = 4 and every hinge matches exactly
// (H = 0), so k = 4 - 4 + 0 = 0.
TEST(ExactCrossIndexTests, FlatInteriorVertexOfAxisGridHasIndexZero) {
  std::vector<Point> vertices;
  for (int y = 0; y < 3; ++y) {
    for (int x = 0; x < 3; ++x) vertices.push_back({static_cast<double>(x), static_cast<double>(y), 0.0});
  }
  const TriMesh mesh = make_mesh(vertices, {{0, 1, 4}, {0, 4, 3}, {1, 2, 5}, {1, 5, 4}, {3, 4, 7},
                                            {3, 7, 6}, {4, 5, 8}, {4, 8, 7}});
  const std::vector<ExactVector3> rays(face_count(mesh), vec(1, 0, 0));
  const ExactVertexIndexNumerators numerators = numerators_or_fail(
      exact_vertex_index_numerators(mesh, field_from_rays(mesh, rays)));
  ASSERT_EQ(numerators.size(), 9u);
  ASSERT_TRUE(numerators[4].has_value());
  EXPECT_EQ(*numerators[4], 0);
  for (std::size_t v = 0; v < numerators.size(); ++v) {
    if (v != 4) {
      EXPECT_FALSE(numerators[v].has_value()) << "boundary vertex " << v;
    }
  }
}

// Every corner of the closed cube has three faces meeting at a right angle, so the
// angle defect is pi/2 and the index is 1/4, k = 1. Sum 8 = 4 chi, chi = 8 - 12 + 6.
TEST(ExactCrossIndexTests, ClosedCubeCornersHaveIndexOneAndSumToFourChi) {
  const TriMesh mesh = closed_cube();
  const ExactVertexIndexNumerators numerators = numerators_or_fail(
      exact_vertex_index_numerators(mesh, field_from_rays(mesh, axis_rays(mesh))));
  ASSERT_EQ(numerators.size(), 8u);
  for (std::size_t v = 0; v < numerators.size(); ++v) {
    ASSERT_TRUE(numerators[v].has_value()) << "vertex " << v;
    EXPECT_EQ(*numerators[v], 1) << "vertex " << v;
  }
  EXPECT_FALSE(check_poincare_hopf_index_sum(mesh, numerators).has_value());
}

TEST(ExactCrossIndexTests, PoincareHopfCheckRejectsCorruptedIndexSet) {
  const TriMesh mesh = closed_cube();
  ExactVertexIndexNumerators numerators(8, 1);
  numerators[3] = 0;
  const auto failure = check_poincare_hopf_index_sum(mesh, numerators);
  ASSERT_TRUE(failure.has_value());
  EXPECT_EQ(failure->code, ExactCrossIndexErrorCode::IndexSumMismatch);
  ASSERT_TRUE(failure->indexSum.has_value());
  ASSERT_TRUE(failure->requiredIndexSum.has_value());
  EXPECT_EQ(*failure->indexSum, 7);
  EXPECT_EQ(*failure->requiredIndexSum, 8);
}

TEST(ExactCrossIndexTests, PoincareHopfCheckRefusesOpenSurface) {
  const TriMesh mesh = flat_fan();
  const ExactVertexIndexNumerators numerators = numerators_or_fail(
      exact_vertex_index_numerators(mesh, field_from_rays(mesh, axis_rays(mesh))));
  const auto failure = check_poincare_hopf_index_sum(mesh, numerators);
  ASSERT_TRUE(failure.has_value());
  EXPECT_EQ(failure->code, ExactCrossIndexErrorCode::NotClosedSurface);
}

// Rays turn by +26.57, +18.43, +18.43, +26.57 degrees around the flat centre: the
// total is +90 degrees and the flat rule gives k = (2/pi)(pi/2) = +1. The labels
// along the star are 0, 0, 0, 1 with residue 1, matching k mod 4.
TEST(ExactCrossIndexTests, FlatFanTurningPlusQuarterTurnHasIndexPlusOne) {
  const TriMesh mesh = flat_fan();
  const std::vector<ExactVector3> rays = {vec(1, 0, 0), vec(2, 1, 0), vec(1, 1, 0), vec(1, 2, 0)};
  const ExactVertexIndexNumerators numerators = numerators_or_fail(
      exact_vertex_index_numerators(mesh, field_from_rays(mesh, rays)));
  ASSERT_EQ(numerators.size(), 5u);
  ASSERT_TRUE(numerators[0].has_value());
  EXPECT_EQ(*numerators[0], 1);
}

// The same fan with the turns reversed (-26.57, -18.43, -18.43, -26.57 degrees): k = -1.
// The labels are 0, 0, 0, 3 with residue 3, matching k mod 4.
TEST(ExactCrossIndexTests, FlatFanTurningMinusQuarterTurnHasIndexMinusOne) {
  const TriMesh mesh = flat_fan();
  const std::vector<ExactVector3> rays = {vec(1, 0, 0), vec(2, -1, 0), vec(1, -1, 0), vec(1, -2, 0)};
  const ExactVertexIndexNumerators numerators = numerators_or_fail(
      exact_vertex_index_numerators(mesh, field_from_rays(mesh, rays)));
  ASSERT_EQ(numerators.size(), 5u);
  ASSERT_TRUE(numerators[0].has_value());
  EXPECT_EQ(*numerators[0], -1);
}

// Each face's representative is rotated by 0 to 3 quarter turns, 256 gauges in all.
// The first face (1,-1,0) and the other three (1,0,0) meet at exact 45-degree
// hinge ties (the first face against the second and the fourth), so the
// hinge choice at those ties must not change the interior index.
TEST(ExactCrossIndexTests, ExactHingeTieIndexIsGaugeInvariant) {
  const TriMesh fan = flat_fan();
  const std::array<ExactVector3, 4> base = {vec(1, -1, 0), vec(1, 0, 0), vec(1, 0, 0), vec(1, 0, 0)};
  const auto quarterTurn = [](const ExactVector3 &v) { return ExactVector3{-v[1], v[0], v[2]}; };
  const auto reference = numerators_or_fail(exact_vertex_index_numerators(
      fan, field_from_rays(fan, {base[0], base[1], base[2], base[3]})));
  ASSERT_EQ(reference.size(), 5u);
  ASSERT_TRUE(reference[0].has_value());
  for (int gauge = 0; gauge < 256; ++gauge) {
    std::vector<ExactVector3> rays;
    int remaining = gauge;
    for (const ExactVector3 &representative : base) {
      ExactVector3 rotated = representative;
      for (int turns = remaining % 4; turns > 0; --turns) rotated = quarterTurn(rotated);
      rays.push_back(rotated);
      remaining /= 4;
    }
    const auto numerators = numerators_or_fail(exact_vertex_index_numerators(fan, field_from_rays(fan, rays)));
    ASSERT_EQ(numerators.size(), 5u) << "gauge " << gauge;
    ASSERT_TRUE(numerators[0].has_value()) << "gauge " << gauge;
    EXPECT_EQ(*numerators[0], *reference[0]) << "gauge " << gauge;
  }
}

// Replacing representatives by N x d or -d names the same cross, so k is unchanged.
TEST(ExactCrossIndexTests, RepresentativeGaugeDoesNotChangeIndex) {
  const TriMesh fan = flat_fan();
  const std::vector<ExactVector3> rays = {vec(1, 0, 0), vec(-2, -1, 0), vec(-1, 1, 0), vec(1, 2, 0)};
  const auto plus = numerators_or_fail(exact_vertex_index_numerators(fan, field_from_rays(fan, {
      vec(1, 0, 0), vec(2, 1, 0), vec(1, 1, 0), vec(1, 2, 0)})));
  const auto gauged = numerators_or_fail(exact_vertex_index_numerators(fan, field_from_rays(fan, rays)));
  ASSERT_EQ(plus.size(), 5u);
  ASSERT_EQ(gauged.size(), 5u);
  ASSERT_TRUE(plus[0].has_value());
  ASSERT_TRUE(gauged[0].has_value());
  EXPECT_EQ(*gauged[0], *plus[0]);

  const TriMesh cube = closed_cube();
  std::vector<ExactVector3> cubeRays = axis_rays(cube);
  const std::vector<ExactVector3> normals = face_normals(cube);
  for (std::size_t f = 0; f < cubeRays.size(); ++f) {
    const ExactVector3 &d = cubeRays[f];
    const ExactVector3 &n = normals[f];
    const ExactVector3 normalCross = {n[1] * d[2] - n[2] * d[1], n[2] * d[0] - n[0] * d[2], n[0] * d[1] - n[1] * d[0]};
    if (f % 3 == 0) cubeRays[f] = {-d[0], -d[1], -d[2]};
    if (f % 3 == 1) cubeRays[f] = normalCross;
  }
  const auto cubeNumerators = numerators_or_fail(exact_vertex_index_numerators(cube, field_from_rays(cube, cubeRays)));
  ASSERT_EQ(cubeNumerators.size(), 8u);
  for (std::size_t v = 0; v < cubeNumerators.size(); ++v) {
    ASSERT_TRUE(cubeNumerators[v].has_value());
    EXPECT_EQ(*cubeNumerators[v], 1) << "vertex " << v;
  }
}

// Reversing the face rows changes which face the walk starts from for every vertex.
// The indices must not change.
TEST(ExactCrossIndexTests, FaceRowOrderAndStartFaceDoNotChangeIndex) {
  const TriMesh cube = closed_cube();
  const std::vector<ExactVector3> rays = axis_rays(cube);
  const auto original = numerators_or_fail(exact_vertex_index_numerators(cube, field_from_rays(cube, rays)));

  std::vector<std::array<int, 3>> reversed;
  std::vector<ExactVector3> reversedRays;
  for (std::size_t f = face_count(cube); f-- > 0;) {
    const auto row = static_cast<Eigen::Index>(f);
    // Rotate the corners by one: the same triangle, a different first corner.
    reversed.push_back({cube.F(row, 1), cube.F(row, 2), cube.F(row, 0)});
    reversedRays.push_back(rays[f]);
  }
  std::vector<Point> vertices;
  for (Eigen::Index v = 0; v < cube.V.rows(); ++v) {
    vertices.push_back({cube.V(v, 0), cube.V(v, 1), cube.V(v, 2)});
  }
  const TriMesh permuted = make_mesh(vertices, reversed);
  ASSERT_NE(first_row_containing(permuted, 0), first_row_containing(cube, 0));
  const auto result = numerators_or_fail(exact_vertex_index_numerators(permuted, field_from_rays(permuted, reversedRays)));
  ASSERT_EQ(original.size(), 8u);
  ASSERT_EQ(result.size(), 8u);
  EXPECT_EQ(result, original);
}

// Labels are the residue of the star: a label changed by one on an edge of the
// centre's star must fail as IndexResidueMismatch.
TEST(ExactCrossIndexTests, CorruptedStarLabelIsResidueMismatch) {
  const TriMesh mesh = flat_fan();
  const std::vector<ExactVector3> rays = {vec(1, 0, 0), vec(2, 1, 0), vec(1, 1, 0), vec(1, 2, 0)};
  ExactSweptCrossField field = field_from_rays(mesh, rays);
  std::size_t spoke = edge_count(mesh);
  for (std::size_t e = 0; e < edge_count(mesh); ++e) {
    const auto row = static_cast<Eigen::Index>(e);
    if (mesh.EV(row, 0) == 0 || mesh.EV(row, 1) == 0) {
      if (mesh.EF(row, 1) >= 0) spoke = e;
    }
  }
  ASSERT_LT(spoke, edge_count(mesh));
  field.edgeLabels[spoke] = (field.edgeLabels[spoke] + 1) % 4;
  const ExactVertexIndexResult result = exact_vertex_index_numerators(mesh, field);
  ASSERT_FALSE(result.ok());
  EXPECT_EQ(result.failure().code, ExactCrossIndexErrorCode::IndexResidueMismatch);
  ASSERT_TRUE(result.failure().vertex.has_value());
  EXPECT_EQ(*result.failure().vertex, 0u);
}

// A representative along the face normal is not a tangent ray of its face.
TEST(ExactCrossIndexTests, RayAlongFaceNormalIsInvalidField) {
  const TriMesh mesh = flat_fan();
  ExactSweptCrossField field = field_from_rays(mesh, {vec(1, 0, 0), vec(2, 1, 0), vec(1, 1, 0), vec(1, 2, 0)});
  field.faceRays[0] = vec(0, 0, 1);
  const ExactVertexIndexResult result = exact_vertex_index_numerators(mesh, field);
  ASSERT_FALSE(result.ok());
  EXPECT_EQ(result.failure().code, ExactCrossIndexErrorCode::InvalidField);
  EXPECT_EQ(result.failure().face, std::optional<std::size_t>(0u));
}
