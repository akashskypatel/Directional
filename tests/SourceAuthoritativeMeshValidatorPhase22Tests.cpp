#include <directional/validation/SourceAuthoritativeMeshValidator.h>
#include <directional/geometry/SurfaceCellTracing.h>

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <set>
#include <vector>

#include <gtest/gtest.h>

namespace {

const std::set<directional::authority::SourceEdgeTopologyKey> &no_hard_feature_edges() {
  static const std::set<directional::authority::SourceEdgeTopologyKey> edges;
  return edges;
}

using directional::geometry::SurfacePoint;
using directional::validation::MeshValidationFailureCode;

directional::geometry::SourceTopologyRegions test_source_authority(
    const Eigen::MatrixXi &faces, const std::vector<int> &components,
    const std::vector<int> &sheets) {
  directional::geometry::SurfaceCellTracingOptions tracing;
  tracing.sourceFaceComponents = components;
  tracing.sourceFaceSheets = sheets;
  auto authority = directional::geometry::surface_cell_tracing_detail::
      build_source_topology_regions(faces, tracing);
  if (!authority.has_value()) {
    throw std::runtime_error("Failed to construct typed test source authority.");
  }
  return std::move(*authority);
}

directional::validation::source_authoritative_detail::TrianglePrimitive
make_triangle_primitive(const Eigen::MatrixXd &vertices, const int a,
                        const int b, const int c, const int parentFace) {
  using directional::validation::source_authoritative_detail::TrianglePrimitive;
  TrianglePrimitive triangle;
  triangle.vertices = {a, b, c};
  triangle.parentFace = parentFace;
  for (const int vertex : triangle.vertices) {
    triangle.bounds.expand(vertices.row(vertex).transpose());
  }
  triangle.bounds.pad(1.0e-9);
  return triangle;
}

bool has_code(
    const directional::validation::SourceAuthoritativeMeshValidationResult &result,
    const MeshValidationFailureCode code) {
  return std::any_of(result.issues.begin(), result.issues.end(),
                     [&](const auto &issue) { return issue.code == code; });
}

std::vector<SurfacePoint> square_provenance(const Eigen::MatrixXd &vertices) {
  std::vector<SurfacePoint> provenance(4);
  provenance[0].face = 0;
  provenance[0].barycentric << 1.0, 0.0, 0.0;
  provenance[1].face = 0;
  provenance[1].barycentric << 0.0, 1.0, 0.0;
  provenance[2].face = 0;
  provenance[2].barycentric << 0.0, 0.0, 1.0;
  provenance[3].face = 1;
  provenance[3].barycentric << 0.0, 0.0, 1.0;
  for (int vertex = 0; vertex < 4; ++vertex) {
    provenance[static_cast<std::size_t>(vertex)].position =
        vertices.row(vertex).transpose();
    provenance[static_cast<std::size_t>(vertex)].component = 0;
    provenance[static_cast<std::size_t>(vertex)].sheet = 0;
  }
  return provenance;
}

Eigen::MatrixXd unit_square_corners() {
  Eigen::MatrixXd corners(4, 3);
  corners << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 0.0;
  return corners;
}

// Rhombus whose output edge (0,1) is diagonal, from (0,0) to (2,2).
Eigen::MatrixXd diagonal_edge_corners() {
  Eigen::MatrixXd corners(4, 3);
  corners << 0.0, 0.0, 0.0, 2.0, 2.0, 0.0, 0.0, 4.0, 0.0, -2.0, 2.0, 0.0;
  return corners;
}

directional::validation::SourceAuthoritativeMeshValidationResult
validate_quad_with_vertex_on_edge(const Eigen::MatrixXd &corners,
                                  const Eigen::Vector3d &vertex4) {
  // Output quad (0,1,2,3) is given by corners. Vertex 4 is not used by any
  // face; it lies on the unsplit output edge (0,1) when vertex4 is the midpoint
  // of corners 0 and 1.
  Eigen::MatrixXd vertices(5, 3);
  vertices.topRows(4) = corners;
  vertices.row(4) = vertex4.transpose();
  const Eigen::MatrixXd sourceVertices = vertices.topRows(4);
  Eigen::MatrixXi sourceFaces(2, 3);
  sourceFaces << 0, 1, 2,
      0, 2, 3;
  Eigen::MatrixXi quads(1, 4);
  quads << 0, 1, 2, 3;
  const std::vector<int> components = {0, 0};
  const std::vector<int> sheets = {0, 0};
  const auto sourceAuthority =
      test_source_authority(sourceFaces, components, sheets);
  std::vector<SurfacePoint> provenance = square_provenance(sourceVertices);
  SurfacePoint freeVertex;
  freeVertex.face = 0;
  freeVertex.barycentric << 0.5, 0.5, 0.0;
  freeVertex.position = vertex4;
  freeVertex.component = 0;
  freeVertex.sheet = 0;
  provenance.push_back(freeVertex);

  directional::validation::SourceAuthoritativeMeshValidatorOptions options;
  options.sourceVertices = &sourceVertices;
  options.sourceFaces = &sourceFaces;
  options.sourceAuthority = &sourceAuthority;
  options.vertexProvenance = &provenance;
  options.authoritativeBoundaryLoops = {{0, 1, 2, 3}};
  options.requireLocalSheetCompatibility = false;
  return directional::validation::validate_source_authoritative_surface_mesh(
      vertices, quads, options);
}

} // namespace

TEST(SourceAuthoritativeMeshValidatorPhase22,
     SharedEdgeAllowsLegalAdjacencyButRejectsCoplanarFoldover) {
  using directional::validation::source_authoritative_detail::triangles_intersect;

  Eigen::MatrixXd legal(4, 3);
  legal << 0.0, 0.0, 0.0,
      2.0, 0.0, 0.0,
      0.5, 1.0, 0.0,
      1.5, -1.0, 0.0;
  EXPECT_FALSE(triangles_intersect(
      legal, make_triangle_primitive(legal, 0, 1, 2, 0),
      make_triangle_primitive(legal, 1, 0, 3, 1)));

  Eigen::MatrixXd overlap(4, 3);
  overlap << 0.0, 0.0, 0.0,
      2.0, 0.0, 0.0,
      0.5, 1.0, 0.0,
      1.5, 1.0, 0.0;
  EXPECT_TRUE(triangles_intersect(
      overlap, make_triangle_primitive(overlap, 0, 1, 2, 0),
      make_triangle_primitive(overlap, 1, 0, 3, 1)));
}

TEST(SourceAuthoritativeMeshValidatorPhase22,
     CoplanarContactIsMeasuredInLengthUnits) {
  using directional::validation::source_authoritative_detail::triangles_intersect;
  // Two coplanar triangles whose facing edges are 1e-2 long and 5e-6 apart.
  // The gap is positive in exact arithmetic, so the triangles do not touch.
  // Moving the second triangle 2e-3 into the first makes them overlap (RA-210).
  // Exact predicates decide both cases; no length tolerance applies.
  const auto pair = [](const double offset) {
    Eigen::MatrixXd vertices(6, 3);
    vertices << 0.0, 0.0, 0.0,
        1.0e-2, 0.0, 0.0,
        5.0e-3, -1.0e-2, 0.0,
        0.0, offset, 0.0,
        1.0e-2, offset, 0.0,
        5.0e-3, offset + 1.0e-2, 0.0;
    return vertices;
  };
  const Eigen::MatrixXd apart = pair(5.0e-6);
  EXPECT_FALSE(triangles_intersect(
      apart, make_triangle_primitive(apart, 0, 1, 2, 0),
      make_triangle_primitive(apart, 3, 4, 5, 1)));
  const Eigen::MatrixXd overlapping = pair(-2.0e-3);
  EXPECT_TRUE(triangles_intersect(
      overlapping, make_triangle_primitive(overlapping, 0, 1, 2, 0),
      make_triangle_primitive(overlapping, 3, 4, 5, 1)));
}

TEST(SourceAuthoritativeMeshValidatorPhase22,
     NearTouchAcrossAnEdgeIsDecidedByItsExactSign) {
  using directional::validation::source_authoritative_detail::triangles_intersect;
  // Triangle A has hypotenuse x + y = 1. In the far case every vertex of B has
  // x + y >= 1 + 1e-12, so B lies strictly beyond A and the triangles are
  // disjoint. In the near case B's vertex (0.5, 0.5 - 1e-12) has x + y < 1 and
  // lies strictly inside A. The 1e-12 offsets are far above binary64 rounding
  // near 1 (about 1.1e-16), so the exact sign is the sign of the offset.
  Eigen::MatrixXd apart(6, 3);
  apart << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0,
      0.5, 0.5 + 1.0e-12, 0.0, 2.0, 0.5, 0.0, 0.5, 2.0, 0.0;
  EXPECT_FALSE(triangles_intersect(
      apart, make_triangle_primitive(apart, 0, 1, 2, 0),
      make_triangle_primitive(apart, 3, 4, 5, 1)));
  Eigen::MatrixXd near = apart;
  near(3, 1) = 0.5 - 1.0e-12;
  EXPECT_TRUE(triangles_intersect(
      near, make_triangle_primitive(near, 0, 1, 2, 0),
      make_triangle_primitive(near, 3, 4, 5, 1)));
}

TEST(SourceAuthoritativeMeshValidatorPhase22,
     ExactContactOffSharedVerticesIsRefusedAndSharedVertexIsAllowed) {
  using directional::validation::source_authoritative_detail::triangles_intersect;
  // F lies in z = 0. G's vertex (0.25, 0.25, 0) is strictly inside F, so G
  // touches F at a point that is not a shared vertex: contact, true.
  Eigen::MatrixXd touch(6, 3);
  touch << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0,
      0.25, 0.25, 0.0, 2.0, 0.0, 1.0, 0.0, 2.0, 1.0;
  EXPECT_TRUE(triangles_intersect(
      touch, make_triangle_primitive(touch, 0, 1, 2, 0),
      make_triangle_primitive(touch, 3, 4, 5, 1)));
  // Lifting that vertex to z = 1e-12 leaves every vertex of G above z = 0,
  // so G does not meet F: false.
  Eigen::MatrixXd lifted = touch;
  lifted(3, 2) = 1.0e-12;
  EXPECT_FALSE(triangles_intersect(
      lifted, make_triangle_primitive(lifted, 0, 1, 2, 0),
      make_triangle_primitive(lifted, 3, 4, 5, 1)));
  // C and D share only the vertex (0, 0, 0), which is an allowed contact: false.
  Eigen::MatrixXd shared(5, 3);
  shared << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0,
      -1.0, 0.0, 0.0, 0.0, -1.0, 1.0;
  EXPECT_FALSE(triangles_intersect(
      shared, make_triangle_primitive(shared, 0, 1, 2, 0),
      make_triangle_primitive(shared, 0, 3, 4, 1)));
}

TEST(SourceAuthoritativeMeshValidatorPhase22,
     TinyNonDegenerateFaceIsNotRejectedByAnAbsoluteTolerance) {
  using directional::validation::source_authoritative_detail::triangles_intersect;
  // The near-touch configuration scaled by 1e-300. Scaling keeps every relative
  // offset, and binary64 values near 1e-300 are normal numbers, so the signs
  // are those of the unscaled case: far is disjoint, near overlaps. An absolute
  // tolerance of 1e-9 would report contact for both.
  Eigen::MatrixXd apart(6, 3);
  apart << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0,
      0.5, 0.5 + 1.0e-12, 0.0, 2.0, 0.5, 0.0, 0.5, 2.0, 0.0;
  apart *= 1.0e-300;
  EXPECT_FALSE(triangles_intersect(
      apart, make_triangle_primitive(apart, 0, 1, 2, 0),
      make_triangle_primitive(apart, 3, 4, 5, 1)));
  Eigen::MatrixXd near = apart;
  near(3, 1) = (0.5 - 1.0e-12) * 1.0e-300;
  EXPECT_TRUE(triangles_intersect(
      near, make_triangle_primitive(near, 0, 1, 2, 0),
      make_triangle_primitive(near, 3, 4, 5, 1)));
}

TEST(SourceAuthoritativeMeshValidatorPhase22,
     ConcaveQuadContactUsesTrianglesInsideTheQuad) {
  using directional::validation::source_authoritative_detail::TrianglePrimitive;
  using directional::validation::source_authoritative_detail::triangles_intersect;
  using directional::validation::source_authoritative_detail::triangulate_faces;
  // Quad 0 is concave with its reflex corner at index 1, so its fan from
  // corner 0 covers the notch. A square inside the notch does not touch the
  // quad; a square inside the quad overlaps it. CB96 Vase faces 4304 and 4308
  // were rejected through such a fan (RA-210).
  Eigen::MatrixXd vertices(12, 3);
  vertices << 4.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 4.0, 0.0, 0.0, 0.0, 0.0,
      1.6, 1.6, 0.0, 1.9, 1.6, 0.0, 1.9, 1.9, 0.0, 1.6, 1.9, 0.0,
      0.3, 0.3, 0.0, 0.6, 0.3, 0.0, 0.6, 0.6, 0.0, 0.3, 0.6, 0.0;
  const auto collide = [&](const int square) {
    Eigen::MatrixXi faces(2, 4);
    faces << 0, 1, 2, 3, square, square + 1, square + 2, square + 3;
    const std::vector<TrianglePrimitive> triangles =
        triangulate_faces(vertices, faces);
    for (const TrianglePrimitive &first : triangles) {
      for (const TrianglePrimitive &second : triangles) {
        if (first.parentFace < second.parentFace &&
            triangles_intersect(vertices, first, second)) {
          return true;
        }
      }
    }
    return false;
  };
  EXPECT_FALSE(collide(4));
  EXPECT_TRUE(collide(8));
}

TEST(SourceAuthoritativeMeshValidatorPhase22,
     MissingSourceAuthorityRejectsEvenWhenOptionalGatesAreDisabled) {
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0,
      1.0, 0.0, 0.0,
      1.0, 1.0, 0.0,
      0.0, 1.0, 0.0;
  Eigen::MatrixXi sourceFaces(2, 3);
  sourceFaces << 0, 1, 2,
      0, 2, 3;
  Eigen::MatrixXi quads(1, 4);
  quads << 0, 1, 2, 3;
  const std::vector<SurfacePoint> provenance = square_provenance(vertices);

  directional::validation::SourceAuthoritativeMeshValidatorOptions options;
  options.sourceVertices = &vertices;
  options.sourceFaces = &sourceFaces;
  options.vertexProvenance = &provenance;
  options.requireBoundaryAuthority = false;
  options.requireFeatureRailAuthority = false;
  options.requireLocalSheetCompatibility = false;

  const auto result =
      directional::validation::validate_source_authoritative_surface_mesh(
          vertices, quads, options);
  EXPECT_FALSE(result.accepted);
  EXPECT_FALSE(result.sourceAuthorityUsed);
  EXPECT_TRUE(has_code(result, MeshValidationFailureCode::MissingSourceAuthority));
}

TEST(SourceAuthoritativeMeshValidatorPhase22,
     SameExtentForeignSourceAuthorityRejectsBeforeOptionalGates) {
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0,
      1.0, 0.0, 0.0,
      1.0, 1.0, 0.0,
      0.0, 1.0, 0.0;
  Eigen::MatrixXi sourceFaces(2, 3);
  sourceFaces << 0, 1, 2,
      0, 2, 3;
  Eigen::MatrixXi foreignFaces(2, 3);
  foreignFaces << 0, 1, 3,
      1, 2, 3;
  Eigen::MatrixXi quads(1, 4);
  quads << 0, 1, 2, 3;
  const std::vector<SurfacePoint> provenance = square_provenance(vertices);
  const auto foreignAuthority =
      test_source_authority(foreignFaces, {0, 0}, {0, 0});
  ASSERT_FALSE(foreignAuthority.matches_source_faces(
      sourceFaces, static_cast<std::size_t>(vertices.rows())));

  directional::validation::SourceAuthoritativeMeshValidatorOptions options;
  options.sourceVertices = &vertices;
  options.sourceFaces = &sourceFaces;
  options.sourceAuthority = &foreignAuthority;
  options.vertexProvenance = &provenance;
  options.requireBoundaryAuthority = false;
  options.requireFeatureRailAuthority = false;
  options.requireLocalSheetCompatibility = false;

  const auto result =
      directional::validation::validate_source_authoritative_surface_mesh(
          vertices, quads, options);
  EXPECT_FALSE(result.accepted);
  EXPECT_FALSE(result.sourceAuthorityUsed);
  EXPECT_TRUE(has_code(result, MeshValidationFailureCode::MissingSourceAuthority));
}

TEST(SourceAuthoritativeMeshValidatorPhase22,
     SourceOrientationRemainsAuthoritativeWhenSheetGateIsDisabled) {
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0,
      1.0, 0.0, 0.0,
      1.0, 1.0, 0.0,
      0.0, 1.0, 0.0;
  Eigen::MatrixXi sourceFaces(2, 3);
  sourceFaces << 0, 1, 2,
      0, 2, 3;
  Eigen::MatrixXi reversed(1, 4);
  reversed << 0, 3, 2, 1;
  const std::vector<int> components = {0, 0};
  const std::vector<int> sheets = {0, 0};
  const std::vector<SurfacePoint> provenance = square_provenance(vertices);

  const auto sourceAuthority =
      test_source_authority(sourceFaces, components, sheets);
  directional::validation::SourceAuthoritativeMeshValidatorOptions options;
  options.sourceVertices = &vertices;
  options.sourceFaces = &sourceFaces;
  options.sourceAuthority = &sourceAuthority;
  options.vertexProvenance = &provenance;
  options.authoritativeBoundaryLoops = {{0, 1, 2, 3}};
  options.requireLocalSheetCompatibility = false;

  const auto result =
      directional::validation::validate_source_authoritative_surface_mesh(
          vertices, reversed, options);
  EXPECT_FALSE(result.accepted);
  EXPECT_TRUE(has_code(result, MeshValidationFailureCode::FlippedFace));
}

TEST(SourceAuthoritativeMeshValidatorPhase22,
     EdgeAdjacentSourceChartsMaySupportOneOutputQuad) {
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0,
      1.0, 0.0, 0.0,
      1.0, 1.0, 0.0,
      0.0, 1.0, 0.0;
  Eigen::MatrixXi sourceFaces(2, 3);
  sourceFaces << 0, 1, 2,
      0, 2, 3;
  Eigen::MatrixXi quads(1, 4);
  quads << 0, 1, 2, 3;
  const std::vector<int> components = {0, 0};
  const std::vector<int> sheets = {0, 0};

  std::vector<SurfacePoint> provenance(4);
  const auto assign = [&](const int outputVertex, const int sourceFace,
                          const int sourceCorner) {
    SurfacePoint &point = provenance[static_cast<std::size_t>(outputVertex)];
    point.face = sourceFace;
    point.component = components[static_cast<std::size_t>(sourceFace)];
    point.sheet = sheets[static_cast<std::size_t>(sourceFace)];
    point.barycentric = Eigen::Vector3d::Zero();
    point.barycentric(sourceCorner) = 1.0;
    point.position = vertices.row(outputVertex).transpose();
    point.squaredDistance = 0.0;
  };
  assign(0, 0, 0);
  assign(1, 0, 1);
  assign(2, 0, 2);
  assign(3, 1, 2);

  const auto sourceAuthority =
      test_source_authority(sourceFaces, components, sheets);
  directional::validation::SourceAuthoritativeMeshValidatorOptions options;
  options.sourceVertices = &vertices;
  options.sourceFaces = &sourceFaces;
  options.sourceAuthority = &sourceAuthority;
  options.vertexProvenance = &provenance;
  options.authoritativeBoundaryLoops = {{0, 1, 2, 3}};

  const auto result =
      directional::validation::validate_source_authoritative_surface_mesh(
          vertices, quads, options);
  EXPECT_TRUE(result.accepted);
  EXPECT_TRUE(result.localSheetCompatibilityPassed);
}

TEST(SourceAuthoritativeMeshValidatorPhase22,
     NonAdjacentChartsInOneComponentRemainIncompatible) {
  Eigen::MatrixXd vertices(6, 3);
  vertices << 0.0, 0.0, 0.0,
      1.0, 0.0, 0.0,
      0.0, 1.0, 0.0,
      0.0, 0.0, 0.001,
      1.0, 0.0, 0.001,
      0.0, 1.0, 0.001;
  Eigen::MatrixXi sourceFaces(2, 3);
  sourceFaces << 0, 1, 2,
      3, 4, 5;
  const std::vector<int> components = {0, 0};
  const std::vector<int> sheets = {0, 1};
  std::vector<SurfacePoint> provenance(4);
  const std::array<std::pair<int, int>, 4> sourceCorners = {
      std::pair<int, int>{0, 0}, {0, 1}, {1, 1}, {1, 2}};
  for (int vertex = 0; vertex < 4; ++vertex) {
    const auto [face, corner] = sourceCorners[static_cast<std::size_t>(vertex)];
    SurfacePoint &point = provenance[static_cast<std::size_t>(vertex)];
    point.face = face;
    point.component = 0;
    point.sheet = sheets[static_cast<std::size_t>(face)];
    point.barycentric = Eigen::Vector3d::Zero();
    point.barycentric(corner) = 1.0;
    point.position = vertices.row(sourceFaces(face, corner)).transpose();
    point.squaredDistance = 0.0;
  }

  const auto sourceAuthority =
      test_source_authority(sourceFaces, components, sheets);
  const directional::validation::source_authoritative_detail::
      SourcePointLabelSupport support(&sourceFaces, &sourceAuthority,
                                      &no_hard_feature_edges());
  std::vector<const SurfacePoint *> points;
  for (const SurfacePoint &point : provenance) {
    points.push_back(&point);
  }
  EXPECT_FALSE(support.have_compatible_chart(points));
}


TEST(SourceAuthoritativeMeshValidatorPhase22,
     HardRailPreventsChartCompatibilityAcrossSharedSourceEdge) {
  Eigen::MatrixXi sourceFaces(2, 3);
  sourceFaces << 0, 1, 2,
      2, 1, 3;
  const std::vector<int> components = {0, 0};
  const std::vector<int> sheets = {0, 0};
  const auto hardEdge = directional::authority::SourceEdgeTopologyKey::from_indices(
      1, 2, 4);
  ASSERT_TRUE(hardEdge);
  const std::set<directional::authority::SourceEdgeTopologyKey> hardEdges = {
      hardEdge.value()};

  SurfacePoint first;
  first.face = 0;
  first.component = 0;
  first.sheet = 0;
  first.barycentric << 0.0, 0.5, 0.5;
  SurfacePoint second = first;
  second.face = 1;
  second.barycentric << 0.5, 0.5, 0.0;

  const auto sourceAuthority =
      test_source_authority(sourceFaces, components, sheets);
  const directional::validation::source_authoritative_detail::
      SourcePointLabelSupport support(&sourceFaces, &sourceAuthority, &hardEdges);
  const std::vector<const SurfacePoint *> points = {&first, &second};
  EXPECT_FALSE(support.have_compatible_chart(points));
}

TEST(SourceAuthoritativeMeshValidatorPhase22,
     NonConsecutiveChartsReconcileThroughOneIntrinsicVertexFan) {
  Eigen::MatrixXi sourceFaces(4, 3);
  sourceFaces << 0, 1, 2,
      0, 2, 3,
      0, 3, 4,
      0, 4, 1;
  const std::vector<int> components = {0, 0, 0, 0};
  const std::vector<int> sheets = {0, 0, 0, 0};

  SurfacePoint first;
  first.face = 0;
  first.component = 0;
  first.sheet = 0;
  first.barycentric << 1.0, 0.0, 0.0;
  SurfacePoint opposite = first;
  opposite.face = 2;

  const auto sourceAuthority =
      test_source_authority(sourceFaces, components, sheets);
  const directional::validation::source_authoritative_detail::
      SourcePointLabelSupport support(&sourceFaces, &sourceAuthority,
                                      &no_hard_feature_edges());
  const std::vector<const SurfacePoint *> points = {&first, &opposite};
  EXPECT_TRUE(support.have_compatible_chart(points));
}

namespace {

bool has_bow_tie(const directional::validation::MeshValidationResult &result,
                 const int vertex) {
  return std::any_of(result.issues.begin(), result.issues.end(),
                     [&](const auto &issue) {
                       return issue.code ==
                                  MeshValidationFailureCode::BowTieVertex &&
                              issue.vertex == vertex;
                     });
}

} // namespace

TEST(SourceAuthoritativeMeshValidatorPhase22,
     BowTieVertexReadsEdgesNamingItFirstOrSecond) {
  // Vertex 2 is the centre of a closed four-triangle fan. Its edges to
  // vertices 0 and 1 name it second and its edges to 3 and 4 name it first,
  // so a vertex that reads only one end of its edges sees a split fan
  // (RA-202).
  Eigen::MatrixXd vertices(5, 3);
  vertices << -1.0, 0.0, 0.0, 0.0, -1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0,
      0.0, 1.0, 0.0;
  Eigen::MatrixXi fan(4, 3);
  fan << 2, 0, 1,
         2, 1, 3,
         2, 3, 4,
         2, 4, 0;
  directional::validation::MeshValidatorOptions options;
  options.topologyOnly = true;
  const auto fanResult =
      directional::validation::MeshValidator::validate_surface_mesh(
          vertices, fan, options);
  EXPECT_FALSE(has_bow_tie(fanResult, 2));

  // Two triangles that share only vertex 2.
  Eigen::MatrixXi bowTie(2, 3);
  bowTie << 2, 0, 1,
            2, 3, 4;
  const auto bowTieResult =
      directional::validation::MeshValidator::validate_surface_mesh(
          vertices, bowTie, options);
  EXPECT_TRUE(has_bow_tie(bowTieResult, 2));
}

TEST(SourceAuthoritativeMeshValidatorPhase22,
     BowTieCheckReadsOnlyTheEdgesOfEachVertex) {
  // A 150 x 150 quad grid: 22,801 vertices and 45,300 edges. Reading every
  // edge for every vertex visits about 10^9 map entries; reading each
  // vertex's own edges visits about 10^5 (RA-202).
  constexpr int n = 150;
  Eigen::MatrixXd vertices((n + 1) * (n + 1), 3);
  for (int j = 0; j <= n; ++j) {
    for (int i = 0; i <= n; ++i) {
      vertices.row(j * (n + 1) + i) << static_cast<double>(i) / n,
          static_cast<double>(j) / n, 0.0;
    }
  }
  Eigen::MatrixXi quads(n * n, 4);
  for (int j = 0; j < n; ++j) {
    for (int i = 0; i < n; ++i) {
      const int v = j * (n + 1) + i;
      quads.row(j * n + i) << v, v + 1, v + n + 2, v + n + 1;
    }
  }
  directional::validation::MeshValidatorOptions options;
  options.topologyOnly = true;

  const auto start = std::chrono::steady_clock::now();
  const auto result =
      directional::validation::MeshValidator::validate_surface_mesh(
          vertices, quads, options);
  const double seconds =
      std::chrono::duration<double>(std::chrono::steady_clock::now() - start)
          .count();

  EXPECT_TRUE(result.accepted);
  EXPECT_LT(seconds, 2.0);
}

TEST(SourceAuthoritativeMeshValidatorPhase22,
     OutputVertexExactlyOnUnsplitEdgeIsRefused) {
  // Vertex (0.5, 0, 0) lies on the open edge (0,1) of the output quad, so the
  // exact test reports a T-junction.
  const auto result = validate_quad_with_vertex_on_edge(
      unit_square_corners(), Eigen::Vector3d(0.5, 0.0, 0.0));
  EXPECT_TRUE(
      has_code(result, MeshValidationFailureCode::GeometricVertexOnUnsplitEdge));
}

TEST(SourceAuthoritativeMeshValidatorPhase22,
     OutputVertexExactlyOnDiagonalUnsplitEdgeIsRefused) {
  // Midpoint (1, 1, 0) of the diagonal edge (0,1) lies exactly on it.
  const auto result = validate_quad_with_vertex_on_edge(
      diagonal_edge_corners(), Eigen::Vector3d(1.0, 1.0, 0.0));
  EXPECT_TRUE(
      has_code(result, MeshValidationFailureCode::GeometricVertexOnUnsplitEdge));
}

TEST(SourceAuthoritativeMeshValidatorPhase22,
     OutputVertexOneStepOffUnsplitEdgeIsNotRefused) {
  // (1, 1 + 1e-12, 0) is off the diagonal edge by 1e-12/sqrt(2), which is
  // nonzero in exact arithmetic, so no T-junction is reported. A length
  // tolerance of 1e-9 would refuse it. The edge is diagonal on purpose: the
  // unpadded edge box of an axis-aligned edge has zero width across the edge,
  // so an off-edge point there would be pruned before any predicate runs.
  const auto result = validate_quad_with_vertex_on_edge(
      diagonal_edge_corners(), Eigen::Vector3d(1.0, 1.0 + 1.0e-12, 0.0));
  EXPECT_FALSE(
      has_code(result, MeshValidationFailureCode::GeometricVertexOnUnsplitEdge));
}

TEST(SourceAuthoritativeMeshValidatorPhase22,
     OrientationFilterFallsBackToExactSignWhereNaiveDoubleIsWrong) {
  using directional::exact_predicates::orient3d_sign;
  using directional::exact_predicates::orient3d_static_filter;
  // Witness found by an exact rational search (Python fractions), with p at the
  // origin. The orientation is ((b - a) x (c - a)) . (p - a), whose exact value
  // is +3.69778549322347e-32. The binary64 determinant det[a, b, c] of the same
  // formula evaluates to +5.9164567891576e-31, so the naive orientation
  // (its negative) is -5.9e-31, the opposite sign. The coordinate differences are
  // within the filter's usable range, but the error bound is about 2e-15, far
  // larger than the value, so the filter must decline and the exact path decides.
  const Eigen::Vector3d a(1.0000000000000004, 0.9999999999999999,
                          0.9999999999999998);
  const Eigen::Vector3d b(0.9999999999999998, 0.9999999999999996,
                          0.9999999999999993);
  const Eigen::Vector3d c(0.9999999999999999, 1.0000000000000007, 1.0);
  const Eigen::Vector3d p = Eigen::Vector3d::Zero();
  const double naiveDeterminant =
      a.z() * (b.x() * c.y() - c.x() * b.y()) -
      b.z() * (a.x() * c.y() - a.y() * c.x()) +
      c.z() * (a.x() * b.y() - a.y() * b.x());
  // The naive orientation is -naiveDeterminant, which is negative: wrong sign.
  EXPECT_GT(naiveDeterminant, 0.0);
  EXPECT_FALSE(orient3d_static_filter(a, b, c, p).has_value());
  EXPECT_EQ(orient3d_sign(a, b, c, p), 1);
}

TEST(SourceAuthoritativeMeshValidatorPhase22,
     OrientationFilterDecidesWellSeparatedCaseOnItsOwn) {
  using directional::exact_predicates::orient3d_sign;
  using directional::exact_predicates::orient3d_static_filter;
  // ((1,0,0) - 0) x ((0,1,0) - 0) = (0,0,1), dotted with (0,0,1) is +1. The
  // bound is about 1e-15, so the filter decides without the exact path.
  const Eigen::Vector3d origin = Eigen::Vector3d::Zero();
  const Eigen::Vector3d x(1.0, 0.0, 0.0);
  const Eigen::Vector3d y(0.0, 1.0, 0.0);
  const Eigen::Vector3d z(0.0, 0.0, 1.0);
  const auto sign = orient3d_static_filter(origin, x, y, z);
  ASSERT_TRUE(sign.has_value());
  EXPECT_EQ(*sign, 1);
  EXPECT_EQ(orient3d_sign(origin, x, y, z), 1);
}

namespace {

// One output quad (0,1,2,3) whose source is its own two triangles, with the
// square loop authoritative. The corners serve as both source and output.
directional::validation::SourceAuthoritativeMeshValidationResult
validate_single_quad(const Eigen::MatrixXd &corners) {
  Eigen::MatrixXi sourceFaces(2, 3);
  sourceFaces << 0, 1, 2,
      0, 2, 3;
  Eigen::MatrixXi quads(1, 4);
  quads << 0, 1, 2, 3;
  const std::vector<int> components = {0, 0};
  const std::vector<int> sheets = {0, 0};
  const auto sourceAuthority =
      test_source_authority(sourceFaces, components, sheets);
  const std::vector<SurfacePoint> provenance = square_provenance(corners);
  directional::validation::SourceAuthoritativeMeshValidatorOptions options;
  options.sourceVertices = &corners;
  options.sourceFaces = &sourceFaces;
  options.sourceAuthority = &sourceAuthority;
  options.vertexProvenance = &provenance;
  options.authoritativeBoundaryLoops = {{0, 1, 2, 3}};
  options.requireLocalSheetCompatibility = false;
  return directional::validation::validate_source_authoritative_surface_mesh(
      corners, quads, options);
}

const directional::validation::MeshValidationIssue *
find_issue(const directional::validation::SourceAuthoritativeMeshValidationResult &result,
           const MeshValidationFailureCode code) {
  for (const auto &issue : result.issues) {
    if (issue.code == code) {
      return &issue;
    }
  }
  return nullptr;
}

} // namespace

TEST(SourceAuthoritativeMeshValidatorPhase22,
     RefusesAQuadWhoseEdgeCollapsesWithinTheFloatingPositionTolerance) {
  // Corner 1 is a binary64 point 1e-16 from corner 0. The quad's exact area is
  // nonzero, so only the position tolerance sees the zero-length edge.
  Eigen::MatrixXd corners = unit_square_corners();
  corners(1, 0) = 1.0e-16;
  const auto result = validate_single_quad(corners);
  EXPECT_FALSE(result.accepted);
  const auto *issue =
      find_issue(result, MeshValidationFailureCode::CoincidentFaceCorners);
  ASSERT_NE(issue, nullptr);
  EXPECT_EQ(issue->face, 0);
  EXPECT_EQ(issue->edgeFirst, 0);
  EXPECT_EQ(issue->edgeSecond, 1);
}

TEST(SourceAuthoritativeMeshValidatorPhase22,
     AcceptsAQuadWhoseShortestEdgeIsFarAboveThePositionTolerance) {
  // The tolerance for this quad is about 4.5e-8 (1e-9 * 32 * the diagonal of
  // the unit square). The short edge is 1e-5, more than two hundred times that.
  Eigen::MatrixXd corners = unit_square_corners();
  corners(1, 0) = 1.0e-5;
  const auto result = validate_single_quad(corners);
  EXPECT_TRUE(result.accepted);
  EXPECT_EQ(find_issue(result,
                       MeshValidationFailureCode::CoincidentFaceCorners),
            nullptr);
}

TEST(SourceAuthoritativeMeshValidatorPhase22,
     RefusesAQuadWhoseOppositeCornersCoincideWithinThePositionTolerance) {
  // Corners 0 and 2 are 1.4e-16 apart, but no edge of the quad is short. Only
  // a test over every corner pair sees this pinched quad.
  Eigen::MatrixXd corners = unit_square_corners();
  corners(2, 0) = 1.0e-16;
  corners(2, 1) = 1.0e-16;
  const auto result = validate_single_quad(corners);
  EXPECT_FALSE(result.accepted);
  const auto *issue =
      find_issue(result, MeshValidationFailureCode::CoincidentFaceCorners);
  ASSERT_NE(issue, nullptr);
  EXPECT_EQ(issue->face, 0);
  EXPECT_EQ(issue->edgeFirst, 0);
  EXPECT_EQ(issue->edgeSecond, 2);
}
