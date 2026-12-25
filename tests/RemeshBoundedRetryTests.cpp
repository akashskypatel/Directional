#include <directional/io/ReadOBJ.h>
#include <directional/pipeline/RemeshPipeline.h>

#include <Eigen/Geometry>
#include <gtest/gtest.h>

#include "TestFixturePaths.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <map>
#include <numbers>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

using directional::pipeline::RemeshBackend;
using directional::pipeline::RemeshOptions;
using directional::pipeline::RemeshProduct;
using directional::pipeline::RemeshResult;
using directional::pipeline::SurfaceCellFallbackPolicy;

// Relative tolerance of the quad-area sum against the area of the input triangles. The quads
// must tile the plane, so the sums agree up to the boundary and planarity error of the output.
constexpr double kAreaRelativeTolerance = 1.0e-3;

struct SurfaceInput {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
  // Four 3-vectors per face, in the rawfield layout: columns 3k..3k+2 hold direction k.
  Eigen::MatrixXd rawField;
};

Eigen::MatrixXd read_rawfield(const std::filesystem::path &path, const Eigen::Index expectedFaces) {
  std::ifstream stream(path);
  int degree = 0;
  int faceCount = 0;
  if (!stream || !(stream >> degree >> faceCount) || degree != 4 ||
      faceCount != expectedFaces) {
    throw std::runtime_error("Invalid rawfield header: " + path.string());
  }
  Eigen::MatrixXd field(faceCount, 3 * degree);
  for (Eigen::Index face = 0; face < faceCount; ++face) {
    for (Eigen::Index column = 0; column < field.cols(); ++column) {
      if (!(stream >> field(face, column))) {
        throw std::runtime_error("Invalid rawfield payload: " + path.string());
      }
    }
  }
  return field;
}

// Rotates a surface rigidly. The field is rotated with the geometry, so it stays a valid field
// of the rotated surface.
SurfaceInput rotate_input(SurfaceInput input, const Eigen::Matrix3d &rotation) {
  input.vertices = input.vertices * rotation.transpose();
  for (Eigen::Index vector = 0; vector < 4; ++vector) {
    input.rawField.middleCols<3>(3 * vector) =
        input.rawField.middleCols<3>(3 * vector) * rotation.transpose();
  }
  return input;
}

SurfaceInput load_fixture(const std::string &name) {
  directional::TriMesh mesh;
  if (!directional::readOBJ(
          directional::tests::benchmark_fixture_path("milestone-g/" + name + ".obj").string(),
          mesh)) {
    throw std::runtime_error("Failed to read the milestone-g " + name + " fixture");
  }
  SurfaceInput input;
  input.vertices = mesh.V;
  input.faces = mesh.F;
  input.rawField = read_rawfield(
      directional::tests::benchmark_fixture_path("milestone-g/" + name + ".rawfield"),
      mesh.F.rows());
  return input;
}

// The milestone-g plane is the rectangle [0, 1/4] x [0, 1/3] in z = 0, split into 4 x 3 cells.
// Its bounding-box diagonal is sqrt((1/4)^2 + (1/3)^2) = 5/12, a 3-4-5 triangle scaled by 1/12.
// lengthRatio multiplies that diagonal: ratio 0.2 targets 1/12, ratio 0.3 targets 1/8.
SurfaceInput load_plane(const Eigen::Matrix3d &rotation) {
  return rotate_input(load_fixture("plane"), rotation);
}

// A tube of unit radius and height 1 with 16 segments and 4 height rings, open at both rims. Its
// 128 triangles carry the axial and circumferential directions at their angular centres.
SurfaceInput make_tube() {
  constexpr Eigen::Index segments = 16;
  constexpr Eigen::Index heights = 4;
  constexpr double pi = std::numbers::pi;
  SurfaceInput tube;
  tube.vertices.resize((heights + 1) * segments, 3);
  for (Eigen::Index height = 0; height <= heights; ++height) {
    for (Eigen::Index segment = 0; segment < segments; ++segment) {
      const double angle = 2.0 * pi * static_cast<double>(segment) / static_cast<double>(segments);
      tube.vertices.row(height * segments + segment) <<
          std::cos(angle), std::sin(angle),
          static_cast<double>(height) / static_cast<double>(heights);
    }
  }
  tube.faces.resize(2 * segments * heights, 3);
  tube.rawField.resize(tube.faces.rows(), 12);
  const auto vertex = [&](const Eigen::Index segment, const Eigen::Index height) {
    return static_cast<int>(height * segments + (segment % segments));
  };
  const Eigen::Vector3d axial(0.0, 0.0, 1.0);
  Eigen::Index face = 0;
  for (Eigen::Index height = 0; height < heights; ++height) {
    for (Eigen::Index segment = 0; segment < segments; ++segment) {
      const int a = vertex(segment, height);
      const int b = vertex(segment + 1, height);
      const int c = vertex(segment + 1, height + 1);
      const int d = vertex(segment, height + 1);
      const double centre =
          2.0 * pi * (static_cast<double>(segment) + 0.5) / static_cast<double>(segments);
      const Eigen::Vector3d circumferential(-std::sin(centre), std::cos(centre), 0.0);
      for (const Eigen::RowVector3i triangle : {Eigen::RowVector3i(a, b, c),
                                                Eigen::RowVector3i(a, c, d)}) {
        tube.faces.row(face) = triangle;
        tube.rawField.row(face) << circumferential.transpose(), axial.transpose(),
            -circumferential.transpose(), -axial.transpose();
        ++face;
      }
    }
  }
  return tube;
}

// The tube rotated by cylinder_rotation is refused on the exact path at lengthRatio 0.16.
SurfaceInput load_cylinder(const Eigen::Matrix3d &rotation) {
  return rotate_input(make_tube(), rotation);
}

// A rotation about (1, 2, 3), which is not a coordinate axis, by 37 degrees.
Eigen::Matrix3d non_axis_rotation() {
  return Eigen::AngleAxisd(37.0 * std::numbers::pi / 180.0,
                           Eigen::Vector3d(1.0, 2.0, 3.0).normalized())
      .toRotationMatrix();
}

// A rotation about (0.3, -1, 0.5), which is not a coordinate axis, by 71 degrees.
Eigen::Matrix3d cylinder_rotation() {
  return Eigen::AngleAxisd(71.0 * std::numbers::pi / 180.0,
                           Eigen::Vector3d(0.3, -1.0, 0.5).normalized())
      .toRotationMatrix();
}

RemeshOptions surface_cell_options(double lengthRatio) {
  RemeshOptions options;
  options.lengthRatio = lengthRatio;
  options.integralSeamless = false;
  options.roundSeams = false;
  options.parallelizeComponents = false;
  options.backend = RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy = SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  return options;
}

// Area of the input triangles. Rigid motion preserves it, so it is the area of the input surface.
double input_area(const SurfaceInput &input) {
  double area = 0.0;
  for (Eigen::Index face = 0; face < input.faces.rows(); ++face) {
    const Eigen::Vector3d a = input.vertices.row(input.faces(face, 0)).transpose();
    const Eigen::Vector3d b = input.vertices.row(input.faces(face, 1)).transpose();
    const Eigen::Vector3d c = input.vertices.row(input.faces(face, 2)).transpose();
    area += 0.5 * (b - a).cross(c - a).norm();
  }
  return area;
}

// A quad (a, b, c, d) has area |(c - a) x (d - b)| / 2 when planar: the cross product of its
// diagonals is twice its area for any simple quadrilateral.
double quad_area_sum(const RemeshProduct &product) {
  double area = 0.0;
  for (Eigen::Index face = 0; face < product.faces.rows(); ++face) {
    const Eigen::Vector3d a = product.vertices.row(product.faces(face, 0)).transpose();
    const Eigen::Vector3d b = product.vertices.row(product.faces(face, 1)).transpose();
    const Eigen::Vector3d c = product.vertices.row(product.faces(face, 2)).transpose();
    const Eigen::Vector3d d = product.vertices.row(product.faces(face, 3)).transpose();
    const double faceArea = 0.5 * (c - a).cross(d - b).norm();
    EXPECT_GT(faceArea, 0.0) << "degenerate quad at face " << face;
    area += faceArea;
  }
  return area;
}

// Every quad edge is a real edge between two distinct vertices, and no edge is shared by more
// than two faces.
void expect_edge_manifold(const Eigen::MatrixXi &faces, Eigen::Index vertexCount) {
  std::map<std::pair<int, int>, int> uses;
  for (Eigen::Index face = 0; face < faces.rows(); ++face) {
    for (Eigen::Index corner = 0; corner < 4; ++corner) {
      const int from = faces(face, corner);
      const int to = faces(face, (corner + 1) % 4);
      EXPECT_GE(from, 0);
      EXPECT_LT(from, vertexCount);
      EXPECT_NE(from, to);
      ++uses[{std::min(from, to), std::max(from, to)}];
    }
  }
  for (const auto &[edge, count] : uses) {
    EXPECT_LE(count, 2) << "edge (" << edge.first << ", " << edge.second << ") is shared by "
                        << count << " faces";
  }
}

// Counts the closed loops of the boundary. Every boundary vertex lies on exactly two boundary
// edges, so the loops are the connected components of the boundary edges.
int count_boundary_loops(const Eigen::MatrixXi &faces) {
  std::map<std::pair<int, int>, int> uses;
  for (Eigen::Index face = 0; face < faces.rows(); ++face) {
    for (Eigen::Index corner = 0; corner < 4; ++corner) {
      const int from = faces(face, corner);
      const int to = faces(face, (corner + 1) % 4);
      ++uses[{std::min(from, to), std::max(from, to)}];
    }
  }
  std::map<int, std::vector<int>> neighbours;
  for (const auto &[edge, count] : uses) {
    if (count != 1) continue;
    neighbours[edge.first].push_back(edge.second);
    neighbours[edge.second].push_back(edge.first);
  }
  for (const auto &[vertex, adjacent] : neighbours) {
    EXPECT_EQ(2U, adjacent.size()) << "boundary vertex " << vertex
                                   << " is not on exactly two boundary edges";
  }
  int loops = 0;
  std::set<int> visited;
  for (const auto &[start, adjacent] : neighbours) {
    if (!visited.insert(start).second) continue;
    ++loops;
    std::vector<int> pending{start};
    while (!pending.empty()) {
      const int vertex = pending.back();
      pending.pop_back();
      for (const int next : neighbours[vertex]) {
        if (visited.insert(next).second) pending.push_back(next);
      }
    }
  }
  return loops;
}

RemeshResult remesh_raw(const SurfaceInput &input, const RemeshOptions &options) {
  return directional::pipeline::remesh_from_raw_cross_field(input.vertices, input.faces,
                                                            input.rawField, options);
}

// The result is a produced quad mesh of the input's area, reached on the given numeric path.
void expect_quad_mesh_of_input(RemeshResult &result, const SurfaceInput &input,
                               const std::string &expectedPath) {
  ASSERT_TRUE(result.is_produced())
      << "numeric path: " << result.diagnostics.surfaceCellNumericPath;
  EXPECT_EQ(expectedPath, result.diagnostics.surfaceCellNumericPath);
  const RemeshProduct &product = result.product();
  ASSERT_GT(product.faces.rows(), 0);
  EXPECT_EQ(4, product.faces.cols());
  ASSERT_EQ(product.faces.rows(), product.degrees.size());
  EXPECT_TRUE((product.degrees.array() == 4).all());
  expect_edge_manifold(product.faces, product.vertices.rows());
  const double expectedArea = input_area(input);
  EXPECT_NEAR(expectedArea, quad_area_sum(product), kAreaRelativeTolerance * expectedArea);
}

} // namespace

TEST(RemeshBoundedRetry, UnrotatedPlaneStaysOnTheExactPath) {
  const SurfaceInput plane = load_plane(Eigen::Matrix3d::Identity());
  RemeshResult result = remesh_raw(plane, surface_cell_options(0.2));
  expect_quad_mesh_of_input(result, plane, "Exact");
}

// The target is lengthRatio times the bounding-box diagonal of the input. The exact path
// refuses this rotated input, and the bounded retry produces its quads.
TEST(RemeshBoundedRetry, RotatedPlaneAboutNonAxisDirectionProducesItsQuadsOnTheBoundedRetry) {
  const SurfaceInput plane = load_plane(non_axis_rotation());
  RemeshResult result = remesh_raw(plane, surface_cell_options(0.2));
  expect_quad_mesh_of_input(result, plane, "BoundedRetry");
}

// Ratio 0.3 targets 0.3 * 5/12 = 1/8. The exact path refuses the plane rotated about a non-axis
// direction at this size, and the bounded retry produces its quads.
TEST(RemeshBoundedRetry, PlaneAtRatioThatRefusedOnTheExactPathProducesOnTheBoundedRetry) {
  const SurfaceInput plane = load_plane(non_axis_rotation());
  RemeshResult result = remesh_raw(plane, surface_cell_options(0.3));
  expect_quad_mesh_of_input(result, plane, "BoundedRetry");
}

namespace {

// The unit-square cells of a cells x cells grid in z = 0 with the cells at x >= removedX and
// y >= removedY removed, an L-shaped outline with one reflex corner. Unused vertices are dropped
// and the rest are renumbered in grid order. The cross field is the constant planar frame of
// holed_plane().
SurfaceInput l_shaped_grid_plane(int cells, int removedX, int removedY) {
  const int stride = cells + 1;
  std::vector<std::array<int, 3>> triangles;
  for (int y = 0; y < cells; ++y) {
    for (int x = 0; x < cells; ++x) {
      if (removedX <= x && removedY <= y) {
        continue;
      }
      const int v00 = y * stride + x;
      triangles.push_back({v00, v00 + 1, v00 + stride + 1});
      triangles.push_back({v00, v00 + stride + 1, v00 + stride});
    }
  }
  std::vector<char> used(static_cast<std::size_t>(stride * stride), 0);
  for (const auto &triangle : triangles) {
    for (const int vertex : triangle) {
      used[static_cast<std::size_t>(vertex)] = 1;
    }
  }
  std::vector<int> renumbered(used.size(), -1);
  std::vector<int> gridVertices;
  for (std::size_t vertex = 0; vertex < used.size(); ++vertex) {
    if (used[vertex] != 0) {
      renumbered[vertex] = static_cast<int>(gridVertices.size());
      gridVertices.push_back(static_cast<int>(vertex));
    }
  }
  SurfaceInput plane;
  plane.vertices.resize(static_cast<Eigen::Index>(gridVertices.size()), 3);
  for (std::size_t i = 0; i < gridVertices.size(); ++i) {
    plane.vertices.row(static_cast<Eigen::Index>(i))
        << static_cast<double>(gridVertices[i] % stride) / cells,
        static_cast<double>(gridVertices[i] / stride) / cells, 0.0;
  }
  plane.faces.resize(static_cast<Eigen::Index>(triangles.size()), 3);
  plane.rawField.resize(static_cast<Eigen::Index>(triangles.size()), 12);
  for (std::size_t face = 0; face < triangles.size(); ++face) {
    const auto row = static_cast<Eigen::Index>(face);
    plane.faces.row(row) << renumbered[static_cast<std::size_t>(triangles[face][0])],
        renumbered[static_cast<std::size_t>(triangles[face][1])],
        renumbered[static_cast<std::size_t>(triangles[face][2])];
    plane.rawField.row(row) << 1.0, 0.0, 0.0, 0.0, 1.0, 0.0, -1.0, 0.0, 0.0, 0.0, -1.0, 0.0;
  }
  return plane;
}

// The unit-square 6 x 6 grid with its top-right 3 x 3 block of cells removed.
SurfaceInput l_shaped_plane() { return l_shaped_grid_plane(6, 3, 3); }

// The unit square with its top-right corner removed at (0.41, 0.41). The notch lies on no lattice line
// of a count below 100, so no lattice the producer can choose places the boundary on lattice lines.
// The outline is a fan from the origin corner, and the cross field is the planar frame of
// l_shaped_plane().
SurfaceInput off_lattice_l_shaped_plane() {
  constexpr double notch = 0.41;
  SurfaceInput plane;
  plane.vertices.resize(6, 3);
  plane.vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, notch, 0.0, notch, notch, 0.0, notch, 1.0,
      0.0, 0.0, 1.0, 0.0;
  plane.faces.resize(4, 3);
  plane.faces << 0, 1, 2, 0, 2, 3, 0, 3, 4, 0, 4, 5;
  plane.rawField.resize(4, 12);
  for (Eigen::Index face = 0; face < 4; ++face) {
    plane.rawField.row(face) << 1.0, 0.0, 0.0, 0.0, 1.0, 0.0, -1.0, 0.0, 0.0, 0.0, -1.0, 0.0;
  }
  return plane;
}

} // namespace

// The L-shaped plane is refused on the exact path and on the bounded retry. The result must
// report the exact path's refusal, not the retry's.
TEST(RemeshBoundedRetry, RefusedOnBothPathsReportsTheExactPathRefusal) {
  const SurfaceInput plane = off_lattice_l_shaped_plane();
  RemeshResult result = remesh_raw(plane, surface_cell_options(0.2));
  ASSERT_TRUE(result.is_rejected());
  EXPECT_EQ("ExactRefusedBoundedRetryRefused",
            result.diagnostics.surfaceCellNumericPath);
  ASSERT_NE(nullptr, result.rejection());
  EXPECT_EQ("NotProductionReady",
            directional::pipeline::surface_cell_failure_code_name(
                result.rejection()->surfaceCellFailure));
}

namespace {

// The unit-spaced cells x cells grid of the z = 0 plane with the block of cells whose indices lie in
// [holeBegin, holeEnd) in both directions removed. The block must stay inside the grid, away from its
// outer edge, so the result has an outer boundary and one hole. Unused vertices are dropped and the
// rest are renumbered in grid order. The cross field is the constant planar frame of the milestone-g
// plane.
SurfaceInput holed_grid_plane(int cells, int holeBegin, int holeEnd) {
  const int stride = cells + 1;
  std::vector<std::array<int, 3>> triangles;
  for (int y = 0; y < cells; ++y) {
    for (int x = 0; x < cells; ++x) {
      if (holeBegin <= x && x < holeEnd && holeBegin <= y && y < holeEnd) {
        continue;
      }
      const int v00 = y * stride + x;
      triangles.push_back({v00, v00 + 1, v00 + stride + 1});
      triangles.push_back({v00, v00 + stride + 1, v00 + stride});
    }
  }
  std::vector<char> used(static_cast<std::size_t>(stride * stride), 0);
  for (const auto &triangle : triangles) {
    for (const int vertex : triangle) {
      used[static_cast<std::size_t>(vertex)] = 1;
    }
  }
  std::vector<int> renumbered(used.size(), -1);
  std::vector<int> gridVertices;
  for (std::size_t vertex = 0; vertex < used.size(); ++vertex) {
    if (used[vertex] != 0) {
      renumbered[vertex] = static_cast<int>(gridVertices.size());
      gridVertices.push_back(static_cast<int>(vertex));
    }
  }
  SurfaceInput plane;
  plane.vertices.resize(static_cast<Eigen::Index>(gridVertices.size()), 3);
  for (std::size_t i = 0; i < gridVertices.size(); ++i) {
    plane.vertices.row(static_cast<Eigen::Index>(i))
        << static_cast<double>(gridVertices[i] % stride),
        static_cast<double>(gridVertices[i] / stride), 0.0;
  }
  plane.faces.resize(static_cast<Eigen::Index>(triangles.size()), 3);
  plane.rawField.resize(static_cast<Eigen::Index>(triangles.size()), 12);
  for (std::size_t face = 0; face < triangles.size(); ++face) {
    const auto row = static_cast<Eigen::Index>(face);
    plane.faces.row(row) << renumbered[static_cast<std::size_t>(triangles[face][0])],
        renumbered[static_cast<std::size_t>(triangles[face][1])],
        renumbered[static_cast<std::size_t>(triangles[face][2])];
    plane.rawField.row(row) << 1.0, 0.0, 0.0, 0.0, 1.0, 0.0, -1.0, 0.0, 0.0, 0.0, -1.0, 0.0;
  }
  return plane;
}

SurfaceInput holed_plane() { return holed_grid_plane(8, 3, 5); }

SurfaceInput scaled(SurfaceInput input, double factor) {
  input.vertices *= factor;
  return input;
}

// The same surface with its vertices and faces in reverse order: every vertex index is renumbered
// and every face row, with its field row, moves.
SurfaceInput reversed_rows(const SurfaceInput &input) {
  SurfaceInput result = input;
  const Eigen::Index vertexCount = input.vertices.rows();
  const Eigen::Index faceCount = input.faces.rows();
  for (Eigen::Index vertex = 0; vertex < vertexCount; ++vertex) {
    result.vertices.row(vertex) = input.vertices.row(vertexCount - 1 - vertex);
  }
  for (Eigen::Index face = 0; face < faceCount; ++face) {
    const Eigen::Index source = faceCount - 1 - face;
    for (int corner = 0; corner < 3; ++corner) {
      result.faces(face, corner) =
          static_cast<int>(vertexCount - 1) - input.faces(source, corner);
    }
    result.rawField.row(face) = input.rawField.row(source);
  }
  return result;
}

// A region with two boundary loops has no bounded producer, and the whole-surface tracer's arrangement
// of it does not complete to a valid quad decomposition. The refusal is the typed unsupported-topology
// reason at tracing, so completion never builds quads for the region.
void expect_unsupported_topology_refusal(const RemeshResult &result) {
  ASSERT_TRUE(result.is_rejected())
      << "numeric path: " << result.diagnostics.surfaceCellNumericPath;
  ASSERT_NE(nullptr, result.rejection());
  EXPECT_EQ("tracing", result.rejection()->stage);
  EXPECT_EQ("UnsupportedSourceSheetTopology",
            result.diagnostics.surfaceCellFirstInvalidProducerReason);
}

} // namespace

// A plane with a hole has complete endpoint provenance on every flow-representation arc. Its
// zero-length proposal arcs used to fail that check at the strands stage. The test pins the
// refusal reason only, so a later refusal by another stage does not fail it.
TEST(RemeshBoundedRetry, PlaneWithHoleDoesNotRefuseFlowRepArcProvenance) {
  const SurfaceInput plane = holed_plane();
  RemeshResult result = remesh_raw(plane, surface_cell_options(0.2));
  EXPECT_NE("IncompleteFlowRepProvenance", result.diagnostics.terminalFailureCode);
  EXPECT_NE("IncompleteFlowRepProvenance", result.diagnostics.originalSurfaceCellFailureCode);
}

// The plane with a hole has two boundary loops and no bounded producer. Its refusal is the typed
// unsupported-topology reason at tracing. Before it, completion built 3305 quads from the
// whole-surface tracer's arrangement and then refused them.
TEST(RemeshBoundedRetry, PlaneWithHoleRawRouteRefusesAtTracingAsUnsupportedTopology) {
  expect_unsupported_topology_refusal(remesh_raw(holed_plane(), surface_cell_options(0.2)));
}

TEST(RemeshBoundedRetry, PlaneWithHoleMeshRouteRefusesAtTracingAsUnsupportedTopology) {
  const SurfaceInput plane = holed_plane();
  expect_unsupported_topology_refusal(directional::pipeline::remesh_from_mesh(
      plane.vertices, plane.faces, surface_cell_options(0.2)));
}

// The refusal does not depend on rigid motion, uniform scale, the order of vertices and faces, or
// where the hole is. Every variant is the same planar region with two boundary loops.
TEST(RemeshBoundedRetry, PlaneWithHoleRefusalIsInvariantToMotionScaleOrderAndHolePosition) {
  const std::vector<SurfaceInput> variants = {
      rotate_input(holed_plane(), non_axis_rotation()),
      scaled(holed_plane(), 3.0),
      scaled(holed_plane(), 0.01),
      reversed_rows(holed_plane()),
      holed_grid_plane(8, 1, 3),
      holed_grid_plane(8, 4, 6),
  };
  for (std::size_t variant = 0; variant < variants.size(); ++variant) {
    SCOPED_TRACE(variant);
    expect_unsupported_topology_refusal(remesh_raw(variants[variant], surface_cell_options(0.2)));
  }
}

// The milestone-g plane scaled by 0.01 is the same surface at a smaller absolute size. The mesh
// route must produce it: a corner of the phase-front lattice sits a binary64 rounding away from its
// source vertex and must still be that vertex, not an edge point beside it.
TEST(RemeshBoundedRetry, ScaledPlaneMeshRouteProducesWithoutArcIdentityRefusal) {
  directional::TriMesh mesh;
  ASSERT_TRUE(directional::readOBJ(
      directional::tests::benchmark_fixture_path("milestone-g/plane.obj").string(), mesh));
  const Eigen::MatrixXd vertices = 0.01 * mesh.V;
  RemeshResult result =
      directional::pipeline::remesh_from_mesh(vertices, mesh.F, surface_cell_options(0.2));
  EXPECT_TRUE(result.is_produced())
      << "terminal failure: " << result.diagnostics.terminalFailureCode;
  if (result.is_produced()) {
    EXPECT_GT(result.product().faces.rows(), 0);
  }
}

// The tube rotated by cylinder_rotation is produced on the exact path at lengthRatio 0.16, with no
// bounded retry. Its quads form a tube whose two boundary loops are its rims.
TEST(RemeshBoundedRetry, RotatedCylinderProducesItsQuadsOnTheExactPath) {
  const SurfaceInput cylinder = load_cylinder(cylinder_rotation());
  RemeshResult result = remesh_raw(cylinder, surface_cell_options(0.16));
  expect_quad_mesh_of_input(result, cylinder, "Exact");
  ASSERT_TRUE(result.is_produced());
  EXPECT_EQ(2, count_boundary_loops(result.product().faces));
}

namespace {

// Hand derivation for an aligned L-shape: a square of `side` lattice cells per edge with a `notch` by
// `notch` block of cells removed at one corner. The region has side^2 - notch^2 quads and 4 * side
// boundary edges. Its edge count is (4F + B) / 2 and its Euler characteristic is 1, since it is a disk.
// Its boundary length is 4, and its area is 1 - (notch / side)^2. Its six corners are five convex and one
// reflex, so a convex corner lies on one quad, the reflex corner on three, every other boundary vertex on
// two, and every interior vertex on four.
void expect_aligned_l_shape_lattice(const RemeshProduct &product, const int side, const int notch) {
  const int quads = side * side - notch * notch;
  const int boundaryEdges = 4 * side;
  const int edges = (4 * quads + boundaryEdges) / 2;
  const int vertices = 1 + edges - quads;
  ASSERT_EQ(quads, product.faces.rows());
  ASSERT_EQ(vertices, product.vertices.rows());
  EXPECT_TRUE((product.degrees.array() == 4).all());
  expect_edge_manifold(product.faces, product.vertices.rows());
  EXPECT_EQ(1, count_boundary_loops(product.faces));

  std::map<std::pair<int, int>, int> uses;
  std::vector<int> quadsAt(static_cast<std::size_t>(vertices), 0);
  for (Eigen::Index face = 0; face < product.faces.rows(); ++face) {
    for (Eigen::Index corner = 0; corner < 4; ++corner) {
      const int from = product.faces(face, corner);
      const int to = product.faces(face, (corner + 1) % 4);
      ++uses[{std::min(from, to), std::max(from, to)}];
      ++quadsAt[static_cast<std::size_t>(from)];
    }
  }
  std::vector<char> onBoundary(static_cast<std::size_t>(vertices), static_cast<char>(0));
  int boundaryEdgeCount = 0;
  double boundaryLength = 0.0;
  for (const auto &[edge, count] : uses) {
    if (count != 1) {
      continue;
    }
    ++boundaryEdgeCount;
    onBoundary[static_cast<std::size_t>(edge.first)] = static_cast<char>(1);
    onBoundary[static_cast<std::size_t>(edge.second)] = static_cast<char>(1);
    boundaryLength += (product.vertices.row(edge.first) - product.vertices.row(edge.second)).norm();
  }
  EXPECT_EQ(edges, static_cast<int>(uses.size()));
  EXPECT_EQ(boundaryEdges, boundaryEdgeCount);
  EXPECT_NEAR(4.0, boundaryLength, 1.0e-9);
  const double area = 1.0 - static_cast<double>(notch * notch) / static_cast<double>(side * side);
  EXPECT_NEAR(area, quad_area_sum(product), 1.0e-9);

  int convexCorners = 0;
  int reflexCorners = 0;
  int boundaryPlain = 0;
  int interiorValence = 0;
  int unexpected = 0;
  for (std::size_t vertex = 0; vertex < quadsAt.size(); ++vertex) {
    const int valence = quadsAt[vertex];
    if (onBoundary[vertex] == 0) {
      if (valence == 4) {
        ++interiorValence;
      } else {
        ++unexpected;
      }
    } else if (valence == 1) {
      ++convexCorners;
    } else if (valence == 2) {
      ++boundaryPlain;
    } else if (valence == 3) {
      ++reflexCorners;
    } else {
      ++unexpected;
    }
  }
  EXPECT_EQ(5, convexCorners);
  EXPECT_EQ(1, reflexCorners);
  EXPECT_EQ(boundaryEdges - 6, boundaryPlain);
  EXPECT_EQ(vertices - boundaryEdges, interiorValence);
  EXPECT_EQ(0, unexpected);
}

// Cells of the unit square with cellsPerSide cells per side: each node is a point k / cellsPerSide,
// and each quad is a square of side 1 / cellsPerSide, so its edges have that length and its corners
// are right angles. These expectations follow from the lattice, not from the producer output.
void expect_unit_lattice_cells(const RemeshProduct &product, const int cellsPerSide) {
  constexpr double tolerance = 1.0e-9;
  const double side = 1.0 / static_cast<double>(cellsPerSide);
  double worstNodeOffset = 0.0;
  for (Eigen::Index vertex = 0; vertex < product.vertices.rows(); ++vertex) {
    for (Eigen::Index axis = 0; axis < 2; ++axis) {
      const double node = product.vertices(vertex, axis) * cellsPerSide;
      worstNodeOffset = std::max(worstNodeOffset, std::abs(node - std::round(node)));
    }
  }
  double worstEdgeError = 0.0;
  double worstCornerCosine = 0.0;
  for (Eigen::Index face = 0; face < product.faces.rows(); ++face) {
    for (Eigen::Index corner = 0; corner < 4; ++corner) {
      const Eigen::RowVector3d previous =
          product.vertices.row(product.faces(face, (corner + 3) % 4));
      const Eigen::RowVector3d current = product.vertices.row(product.faces(face, corner));
      const Eigen::RowVector3d next = product.vertices.row(product.faces(face, (corner + 1) % 4));
      worstEdgeError = std::max(worstEdgeError, std::abs((next - current).norm() - side));
      worstCornerCosine = std::max(
          worstCornerCosine, std::abs((previous - current).dot(next - current)) / (side * side));
    }
  }
  EXPECT_LE(worstNodeOffset, tolerance) << "largest offset of a node coordinate from k / cells";
  EXPECT_LE(worstEdgeError, tolerance) << "largest edge length error against the cell side";
  EXPECT_LE(worstCornerCosine, tolerance) << "largest corner cosine; a right angle gives 0";
}

// A square lattice of the unit square with n cells per side has n * n quads and (n + 1) * (n + 1)
// nodes, so the quad count gives n.
void expect_unit_square_lattice(const RemeshProduct &product) {
  const auto quads = static_cast<int>(product.faces.rows());
  ASSERT_GT(quads, 0);
  const int cellsPerSide = static_cast<int>(std::lround(std::sqrt(static_cast<double>(quads))));
  ASSERT_EQ(quads, cellsPerSide * cellsPerSide);
  EXPECT_EQ((cellsPerSide + 1) * (cellsPerSide + 1), product.vertices.rows());
  expect_unit_lattice_cells(product, cellsPerSide);
}

} // namespace

// The L-shape is the 6 x 6 cell grid of l_shaped_plane() without its top-right 3 x 3 cells. At
// lengthRatio 0.2 the lattice has 8 cells per edge, so the notch is 4 cells per edge.
TEST(AlignedLatticeRegion, RawRouteProducesTheLatticeCellsOfTheLShape) {
  const SurfaceInput plane = l_shaped_plane();
  RemeshResult result = remesh_raw(plane, surface_cell_options(0.2));
  ASSERT_TRUE(result.is_produced())
      << "numeric path: " << result.diagnostics.surfaceCellNumericPath;
  expect_quad_mesh_of_input(result, plane, "Exact");
  expect_aligned_l_shape_lattice(result.product(), 8, 4);
  expect_unit_lattice_cells(result.product(), 8);
}

TEST(AlignedLatticeRegion, MeshRouteProducesTheLatticeCellsOfTheLShape) {
  const SurfaceInput plane = l_shaped_plane();
  RemeshResult result =
      directional::pipeline::remesh_from_mesh(plane.vertices, plane.faces, surface_cell_options(0.2));
  ASSERT_TRUE(result.is_produced())
      << "terminal failure: " << result.diagnostics.terminalFailureCode;
  expect_aligned_l_shape_lattice(result.product(), 8, 4);
  expect_unit_lattice_cells(result.product(), 8);
}

// The milestone-g plane is the unit square. At lengthRatio 0.15 the producer lattice is a square
// n x n grid of cells, and every cell must be exact: right angles and equal edges.
TEST(AlignedLatticeRegion, RawRouteProducesTheSquareLatticeOfTheUnitSquare) {
  const SurfaceInput plane = load_plane(Eigen::Matrix3d::Identity());
  RemeshResult result = remesh_raw(plane, surface_cell_options(0.15));
  ASSERT_TRUE(result.is_produced())
      << "numeric path: " << result.diagnostics.surfaceCellNumericPath;
  expect_unit_square_lattice(result.product());
}

TEST(AlignedLatticeRegion, MeshRouteProducesTheSquareLatticeOfTheUnitSquare) {
  const SurfaceInput plane = load_plane(Eigen::Matrix3d::Identity());
  RemeshResult result =
      directional::pipeline::remesh_from_mesh(plane.vertices, plane.faces, surface_cell_options(0.15));
  ASSERT_TRUE(result.is_produced())
      << "terminal failure: " << result.diagnostics.terminalFailureCode;
  expect_unit_square_lattice(result.product());
}

// The notch at 0.41 is on no lattice the producer can choose, so both routes refuse the region.
TEST(AlignedLatticeRegion, OffLatticeNotchIsRefusedOnBothRoutes) {
  const SurfaceInput plane = off_lattice_l_shaped_plane();
  RemeshResult raw = remesh_raw(plane, surface_cell_options(0.2));
  ASSERT_TRUE(raw.is_rejected());
  EXPECT_EQ("ExactRefusedBoundedRetryRefused", raw.diagnostics.surfaceCellNumericPath);
  ASSERT_NE(nullptr, raw.rejection());
  EXPECT_EQ("NotProductionReady",
            directional::pipeline::surface_cell_failure_code_name(raw.rejection()->surfaceCellFailure));

  RemeshResult mesh =
      directional::pipeline::remesh_from_mesh(plane.vertices, plane.faces, surface_cell_options(0.2));
  ASSERT_TRUE(mesh.is_rejected());
  ASSERT_NE(nullptr, mesh.rejection());
  EXPECT_EQ("NotProductionReady",
            directional::pipeline::surface_cell_failure_code_name(mesh.rejection()->surfaceCellFailure));
}

namespace {

// Hand derivation for the 5 x 5 grid with its top-right 2 x 3 block removed, scaled by `scale`.
// Its 19 cells have side 0.2 * scale, so the quads have area 0.04 * scale^2 each and total
// 0.76 * scale^2. The outline has 20 boundary edges of length 0.2 * scale in one loop, perimeter
// 4 * scale. With 30 vertices and 19 quads, E = (4 * 19 + 20) / 2 = 48 edges, and V - E + F = 1.
void expect_grid_coincident_l_shape(RemeshResult &result, const double scale) {
  ASSERT_TRUE(result.is_produced())
      << "terminal failure: " << result.diagnostics.terminalFailureCode;
  const RemeshProduct &product = result.product();
  ASSERT_EQ(19, product.faces.rows());
  ASSERT_EQ(30, product.vertices.rows());
  EXPECT_TRUE((product.degrees.array() == 4).all());
  expect_edge_manifold(product.faces, product.vertices.rows());
  EXPECT_EQ(1, count_boundary_loops(product.faces));

  std::map<std::pair<int, int>, int> uses;
  for (Eigen::Index face = 0; face < product.faces.rows(); ++face) {
    for (Eigen::Index corner = 0; corner < 4; ++corner) {
      const int from = product.faces(face, corner);
      const int to = product.faces(face, (corner + 1) % 4);
      ++uses[{std::min(from, to), std::max(from, to)}];
    }
  }
  EXPECT_EQ(48, static_cast<int>(uses.size()));
  // Consistent orientation: each directed edge belongs to at most one face, so the two faces on an
  // interior edge traverse it in opposite directions. A flipped quad would repeat a directed edge.
  std::map<std::pair<int, int>, int> directedUses;
  for (Eigen::Index face = 0; face < product.faces.rows(); ++face) {
    for (Eigen::Index corner = 0; corner < 4; ++corner) {
      ++directedUses[{product.faces(face, corner), product.faces(face, (corner + 1) % 4)}];
    }
  }
  for (const auto &[edge, count] : directedUses) {
    EXPECT_EQ(1, count) << "directed edge (" << edge.first << ", " << edge.second
                        << ") is used by " << count << " faces";
  }
  int boundaryEdges = 0;
  double boundaryLength = 0.0;
  for (const auto &[edge, count] : uses) {
    if (count != 1) {
      continue;
    }
    ++boundaryEdges;
    boundaryLength += (product.vertices.row(edge.first) - product.vertices.row(edge.second)).norm();
  }
  EXPECT_EQ(20, boundaryEdges);
  EXPECT_NEAR(4.0 * scale, boundaryLength, 1.0e-9);
  EXPECT_NEAR(0.76 * scale * scale, quad_area_sum(product), 1.0e-9);
  // The output is the input's own triangle pairs, so this test covers the coincidence itself.
  EXPECT_TRUE(
      result.surfaceCellContext.productSnapshots.outputLineageValidation.solelyPairedSourceTriangleBoundaries);
}

} // namespace

// The 5 x 5 grid's L-shape of 19 cells. At lengthRatio 0.25 the field-aligned producer chooses
// exactly these cells, so every output quad is the two input triangles of one cell.
TEST(AlignedLatticeRegion, RawRouteProducesTheCellsOfAGridCoincidentLShape) {
  const SurfaceInput lShape = l_shaped_grid_plane(5, 3, 2);
  RemeshResult result = remesh_raw(lShape, surface_cell_options(0.25));
  expect_grid_coincident_l_shape(result, 1.0);
}

TEST(AlignedLatticeRegion, MeshRouteProducesTheCellsOfAGridCoincidentLShape) {
  const SurfaceInput lShape = l_shaped_grid_plane(5, 3, 2);
  RemeshResult result = directional::pipeline::remesh_from_mesh(
      lShape.vertices, lShape.faces, surface_cell_options(0.25));
  expect_grid_coincident_l_shape(result, 1.0);
}

// The same surface turned about a non-axis direction, scaled by 2.5 and renumbered in reverse. The
// lengthRatio target follows the bounding box, so the same 19 cells are produced at the larger size.
TEST(AlignedLatticeRegion, GridCoincidentLShapeIsProducedWhenTurnedScaledAndRenumbered) {
  const SurfaceInput lShape = l_shaped_grid_plane(5, 3, 2);
  const SurfaceInput variant =
      reversed_rows(scaled(rotate_input(lShape, non_axis_rotation()), 2.5));
  RemeshResult result = remesh_raw(variant, surface_cell_options(0.25));
  expect_grid_coincident_l_shape(result, 2.5);
}
