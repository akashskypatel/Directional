#include <directional/authority/ExactCrossFieldImport.h>
#include <directional/authority/ExactCrossIndex.h>
#include <directional/authority/ExactCrossSweep.h>
#include <directional/authority/FieldTransportAtlas.h>
#include <directional/core/TriMesh.h>
#include <directional/geometry/SurfaceCellTracing.h>

#include <gtest/gtest.h>

#include <array>
#include <cmath>
#include <cstddef>
#include <optional>
#include <set>
#include <vector>

#include <Eigen/Core>

namespace {

using directional::TriMesh;
using directional::authority::check_poincare_hopf_index_sum;
using directional::authority::ExactCrossImportErrorCode;
using directional::authority::ExactCrossImportResult;
using directional::authority::ExactCrossSweepConstraints;
using directional::authority::ExactCrossSweepOptions;
using directional::authority::ExactVector3;
using directional::authority::ExactVertexIndexNumerators;
using directional::authority::FieldExactRational;
using directional::authority::FieldTransportAtlas;
using directional::authority::import_exact_cross_field;
using directional::authority::exact_vertex_index_numerators;
using directional::authority::kNoEdgeMatchingLabel;
using directional::authority::round_unit_vector;
using directional::authority::sweep_exact_cross_field;
using directional::authority::ExactSweptCrossField;
using Point = std::array<double, 3>;

FieldExactRational R(const int value) { return FieldExactRational::from_integer(value); }

ExactVector3 vec(const int x, const int y, const int z) { return {R(x), R(y), R(z)}; }

TriMesh make_mesh(const std::vector<Point> &vertices,
                  const std::vector<std::array<int, 3>> &faces) {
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

// Three by three vertex grid in the plane z = 0, eight counterclockwise triangles.
// Vertex (x, y) has row 3 * y + x; the only interior vertex is row 4.
TriMesh flat_grid() {
  std::vector<Point> vertices;
  for (int y = 0; y < 3; ++y) {
    for (int x = 0; x < 3; ++x) vertices.push_back({double(x), double(y), 0.0});
  }
  std::vector<std::array<int, 3>> faces;
  for (int y = 0; y < 2; ++y) {
    for (int x = 0; x < 2; ++x) {
      const int a = 3 * y + x;
      const int b = a + 1;
      const int c = a + 4;
      const int d = a + 3;
      faces.push_back({a, b, c});
      faces.push_back({a, c, d});
    }
  }
  return make_mesh(vertices, faces);
}

// Unit cube with outward counterclockwise triangles: twelve faces, eight vertices.
TriMesh closed_cube() {
  const std::vector<Point> vertices = {{0, 0, 0}, {1, 0, 0}, {1, 1, 0}, {0, 1, 0},
                                       {0, 0, 1}, {1, 0, 1}, {1, 1, 1}, {0, 1, 1}};
  const std::vector<std::array<int, 3>> faces = {
      {0, 2, 1}, {0, 3, 2}, {4, 5, 6}, {4, 6, 7}, {0, 1, 5}, {0, 5, 4},
      {3, 7, 6}, {3, 6, 2}, {0, 4, 7}, {0, 7, 3}, {1, 2, 6}, {1, 6, 5}};
  return make_mesh(vertices, faces);
}

ExactSweptCrossField sweep(const TriMesh &mesh) {
  const auto result = sweep_exact_cross_field(mesh, ExactCrossSweepConstraints{}, ExactCrossSweepOptions{});
  EXPECT_TRUE(result.ok());
  return result.value();
}

ExactVertexIndexNumerators numerators(const TriMesh &mesh, const ExactSweptCrossField &field) {
  const auto result = exact_vertex_index_numerators(mesh, field);
  EXPECT_TRUE(result.ok());
  return result.value();
}

directional::geometry::SourceTopologyRegions source_authority(const TriMesh &mesh) {
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  const auto authority = directional::geometry::surface_cell_tracing_detail::
      build_source_topology_regions(mesh.F, options);
  EXPECT_TRUE(authority.has_value());
  return *authority;
}

// Carrier value check: the carried ENumber equals the exact ray component by
// value (both sides are canonical rationals), so a scaled or permuted
// representative fails.
void expect_carries_exact_rays(const ExactSweptCrossField &field,
                               const directional::fields::CrossFieldResult &result) {
  ASSERT_EQ(result.exactFaceRepresentatives.size(), field.faceRays.size());
  for (std::size_t f = 0; f < field.faceRays.size(); ++f) {
    for (std::size_t k = 0; k < 3; ++k) {
      const auto &ray = field.faceRays[f][k];
      const ENumber expected(ray.exact_numerator(), ray.exact_denominator(), true);
      EXPECT_TRUE(result.exactFaceRepresentatives[f][k] == expected)
          << "face " << f << " component " << k;
    }
  }
}

} // namespace

TEST(ExactCrossFieldImport, RoundedUnitVectorsAreNearestBinary64) {
  // (3, 4, 0) / 5 is exact: the nearest doubles of 0.6 and 0.8.
  const auto rational = round_unit_vector(vec(3, 4, 0));
  ASSERT_TRUE(rational.has_value());
  EXPECT_EQ((*rational)[0], 0.6);
  EXPECT_EQ((*rational)[1], 0.8);
  EXPECT_EQ((*rational)[2], 0.0);

  // Axis vectors are exactly 1 and 0.
  const auto axis = round_unit_vector(vec(0, 0, 2));
  ASSERT_TRUE(axis.has_value());
  EXPECT_EQ((*axis)[0], 0.0);
  EXPECT_EQ((*axis)[1], 0.0);
  EXPECT_EQ((*axis)[2], 1.0);

  // (1, 1, 0) / sqrt(2) = 0.70710678118654752440...; the nearest double is
  // 0.7071067811865476 (above the value), not the next double toward zero.
  const auto diagonal = round_unit_vector(vec(1, 1, 0));
  ASSERT_TRUE(diagonal.has_value());
  EXPECT_EQ((*diagonal)[0], 0.7071067811865476);
  EXPECT_EQ((*diagonal)[1], 0.7071067811865476);
  EXPECT_NE((*diagonal)[0], std::nextafter(0.7071067811865476, 0.0));
}

TEST(ExactCrossFieldImport, FlatGridCarriesExactRepresentativesAndRoundedDirections) {
  const TriMesh mesh = flat_grid();
  const ExactSweptCrossField field = sweep(mesh);
  const ExactCrossImportResult imported =
      import_exact_cross_field(mesh, field, numerators(mesh, field));
  ASSERT_TRUE(imported.ok());
  const auto &result = imported.value();

  ASSERT_TRUE(result.exactFaceRepresentativesComputed);
  expect_carries_exact_rays(field, result);
  EXPECT_EQ(result.exactFaceRepresentatives.size(), static_cast<std::size_t>(mesh.F.rows()));
  ASSERT_EQ(result.primaryDirections.rows(), mesh.F.rows());
  for (Eigen::Index face = 0; face < mesh.F.rows(); ++face) {
    const auto expected = round_unit_vector(field.faceRays[static_cast<std::size_t>(face)]);
    ASSERT_TRUE(expected.has_value());
    for (Eigen::Index k = 0; k < 3; ++k) {
      EXPECT_EQ(result.primaryDirections(face, k), (*expected)[static_cast<std::size_t>(k)]);
      EXPECT_EQ(result.rawField(face, k), (*expected)[static_cast<std::size_t>(k)]);
    }
  }
}

TEST(ExactCrossFieldImport, ClosedCubeImportIsAcceptedWithEveryEdgeMatched) {
  const TriMesh mesh = closed_cube();
  const ExactSweptCrossField field = sweep(mesh);
  const ExactCrossImportResult imported =
      import_exact_cross_field(mesh, field, numerators(mesh, field));
  ASSERT_TRUE(imported.ok());
  // Closed mesh: every edge is interior, so every edge carries an exact label
  // that the import's matching must reproduce.
  ASSERT_EQ(imported.value().matching.size(), mesh.EV.rows());
  for (std::size_t e = 0; e < static_cast<std::size_t>(mesh.EV.rows()); ++e) {
    EXPECT_NE(field.edgeLabels[e], kNoEdgeMatchingLabel);
  }
}

TEST(ExactCrossFieldImport, ClosedCubeCarriesExactRepresentatives) {
  const TriMesh mesh = closed_cube();
  const ExactSweptCrossField field = sweep(mesh);
  const ExactCrossImportResult imported =
      import_exact_cross_field(mesh, field, numerators(mesh, field));
  ASSERT_TRUE(imported.ok());
  ASSERT_TRUE(imported.value().exactFaceRepresentativesComputed);
  expect_carries_exact_rays(field, imported.value());
}

TEST(ExactCrossFieldImport, ClosedCubeHasEightSingularitiesOfNumeratorOne) {
  const TriMesh mesh = closed_cube();
  const ExactSweptCrossField field = sweep(mesh);
  const ExactVertexIndexNumerators indices = numerators(mesh, field);
  EXPECT_FALSE(check_poincare_hopf_index_sum(mesh, indices).has_value());

  const ExactCrossImportResult imported = import_exact_cross_field(mesh, field, indices);
  ASSERT_TRUE(imported.ok());
  const auto &result = imported.value();
  ASSERT_EQ(result.singularCycles.size(), 8);
  ASSERT_EQ(result.singularIndices.size(), 8);
  std::set<int> vertices;
  for (Eigen::Index i = 0; i < result.singularCycles.size(); ++i) {
    vertices.insert(result.singularCycles(i));
    EXPECT_EQ(result.singularIndices(i), 1);
  }
  EXPECT_EQ(vertices.size(), 8u);
}

TEST(ExactCrossFieldImport, CorruptedExactLabelIsRefusedAtThatEdge) {
  const TriMesh mesh = closed_cube();
  ExactSweptCrossField field = sweep(mesh);
  const ExactVertexIndexNumerators indices = numerators(mesh, field);
  std::size_t edge = 0;
  while (field.edgeLabels[edge] == kNoEdgeMatchingLabel) ++edge;
  field.edgeLabels[edge] = (field.edgeLabels[edge] + 1) % 4;

  const ExactCrossImportResult imported = import_exact_cross_field(mesh, field, indices);
  ASSERT_FALSE(imported.ok());
  EXPECT_EQ(imported.failure().code, ExactCrossImportErrorCode::ExactImportDisagreement);
  ASSERT_TRUE(imported.failure().edge.has_value());
  EXPECT_EQ(imported.failure().edge.value(), edge);
  EXPECT_FALSE(imported.failure().vertex.has_value());
}

TEST(ExactCrossFieldImport, CorruptedExactIndexIsRefusedAtThatVertex) {
  const TriMesh mesh = closed_cube();
  const ExactSweptCrossField field = sweep(mesh);
  ExactVertexIndexNumerators indices = numerators(mesh, field);
  ASSERT_TRUE(indices[0].has_value());
  indices[0] = *indices[0] + 1;

  const ExactCrossImportResult imported = import_exact_cross_field(mesh, field, indices);
  ASSERT_FALSE(imported.ok());
  EXPECT_EQ(imported.failure().code, ExactCrossImportErrorCode::ExactImportDisagreement);
  ASSERT_TRUE(imported.failure().vertex.has_value());
  EXPECT_EQ(imported.failure().vertex.value(), 0u);
}

TEST(ExactCrossFieldImport, AtlasAcceptsImportedFlatGrid) {
  const TriMesh mesh = flat_grid();
  const ExactSweptCrossField field = sweep(mesh);
  const ExactCrossImportResult imported =
      import_exact_cross_field(mesh, field, numerators(mesh, field));
  ASSERT_TRUE(imported.ok());
  const auto authority = source_authority(mesh);
  const auto atlas = FieldTransportAtlas::make(mesh, authority, {}, imported.value());
  EXPECT_TRUE(atlas) << "atlas refused the imported flat grid";
}

TEST(ExactCrossFieldImport, AtlasAcceptsImportedClosedCube) {
  const TriMesh mesh = closed_cube();
  const ExactSweptCrossField field = sweep(mesh);
  const ExactCrossImportResult imported =
      import_exact_cross_field(mesh, field, numerators(mesh, field));
  ASSERT_TRUE(imported.ok());
  const auto authority = source_authority(mesh);
  const auto atlas = FieldTransportAtlas::make(mesh, authority, {}, imported.value());
  EXPECT_TRUE(atlas) << "atlas refused the imported closed cube";
}
