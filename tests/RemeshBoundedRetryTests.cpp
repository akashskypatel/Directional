#include <directional/io/ReadOBJ.h>
#include <directional/pipeline/RemeshPipeline.h>

#include <Eigen/Geometry>
#include <gtest/gtest.h>

#include "TestFixturePaths.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <map>
#include <numbers>
#include <stdexcept>
#include <string>
#include <utility>

namespace {

using directional::pipeline::RemeshBackend;
using directional::pipeline::RemeshOptions;
using directional::pipeline::RemeshProduct;
using directional::pipeline::RemeshResult;
using directional::pipeline::SurfaceCellFallbackPolicy;

// The milestone-g plane is the rectangle [0, 1/4] x [0, 1/3] in z = 0, split into 4 x 3 cells.
// Its bounding-box diagonal is sqrt((1/4)^2 + (1/3)^2) = 5/12, a 3-4-5 triangle scaled by 1/12.
// lengthRatio multiplies that diagonal: ratio 0.2 targets 1/12, ratio 0.3 targets 1/8.
constexpr Eigen::Index kPlaneFaces = 24;
// Relative tolerance of the quad-area sum against the area of the input triangles. The quads
// must tile the plane, so the sums agree up to the boundary and planarity error of the output.
constexpr double kAreaRelativeTolerance = 1.0e-3;

struct PlaneInput {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
  // Four 3-vectors per face, in the rawfield layout: columns 3k..3k+2 hold direction k.
  Eigen::MatrixXd rawField;
};

Eigen::MatrixXd read_plane_rawfield(const std::filesystem::path &path) {
  std::ifstream stream(path);
  int degree = 0;
  int faceCount = 0;
  if (!stream || !(stream >> degree >> faceCount) || degree != 4 ||
      faceCount != kPlaneFaces) {
    throw std::runtime_error("Invalid plane rawfield header: " + path.string());
  }
  Eigen::MatrixXd field(faceCount, 3 * degree);
  for (Eigen::Index face = 0; face < faceCount; ++face) {
    for (Eigen::Index column = 0; column < field.cols(); ++column) {
      if (!(stream >> field(face, column))) {
        throw std::runtime_error("Invalid plane rawfield payload: " + path.string());
      }
    }
  }
  return field;
}

// Rotates the fixture plane rigidly. The field is rotated with the geometry, so it stays a
// valid field of the rotated surface.
PlaneInput load_plane(const Eigen::Matrix3d &rotation) {
  directional::TriMesh mesh;
  if (!directional::readOBJ(
          directional::tests::benchmark_fixture_path("milestone-g/plane.obj").string(),
          mesh)) {
    throw std::runtime_error("Failed to read the milestone-g plane fixture");
  }
  PlaneInput plane;
  plane.vertices = mesh.V * rotation.transpose();
  plane.faces = mesh.F;
  plane.rawField = read_plane_rawfield(
      directional::tests::benchmark_fixture_path("milestone-g/plane.rawfield"));
  for (Eigen::Index vector = 0; vector < 4; ++vector) {
    plane.rawField.middleCols<3>(3 * vector) =
        plane.rawField.middleCols<3>(3 * vector) * rotation.transpose();
  }
  return plane;
}

// A rotation about (1, 2, 3), which is not a coordinate axis, by 37 degrees.
Eigen::Matrix3d non_axis_rotation() {
  return Eigen::AngleAxisd(37.0 * std::numbers::pi / 180.0,
                           Eigen::Vector3d(1.0, 2.0, 3.0).normalized())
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

// Area of the input triangles. Rigid motion preserves it, so it is the area of the plane.
double input_area(const PlaneInput &plane) {
  double area = 0.0;
  for (Eigen::Index face = 0; face < plane.faces.rows(); ++face) {
    const Eigen::Vector3d a = plane.vertices.row(plane.faces(face, 0)).transpose();
    const Eigen::Vector3d b = plane.vertices.row(plane.faces(face, 1)).transpose();
    const Eigen::Vector3d c = plane.vertices.row(plane.faces(face, 2)).transpose();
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

RemeshResult remesh_raw(const PlaneInput &plane, const RemeshOptions &options) {
  return directional::pipeline::remesh_from_raw_cross_field(plane.vertices, plane.faces,
                                                            plane.rawField, options);
}

// The result is a produced quad mesh of the plane's area, reached on the given numeric path.
void expect_quad_mesh_of_plane(RemeshResult &result, const PlaneInput &plane,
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
  const double expectedArea = input_area(plane);
  EXPECT_NEAR(expectedArea, quad_area_sum(product), kAreaRelativeTolerance * expectedArea);
}

} // namespace

TEST(RemeshBoundedRetry, UnrotatedPlaneStaysOnTheExactPath) {
  const PlaneInput plane = load_plane(Eigen::Matrix3d::Identity());
  RemeshResult result = remesh_raw(plane, surface_cell_options(0.2));
  expect_quad_mesh_of_plane(result, plane, "Exact");
}

// The target is lengthRatio times the bounding-box diagonal of the input. The exact path
// refuses this rotated input, and the bounded retry produces its quads.
TEST(RemeshBoundedRetry, RotatedPlaneAboutNonAxisDirectionProducesItsQuadsOnTheBoundedRetry) {
  const PlaneInput plane = load_plane(non_axis_rotation());
  RemeshResult result = remesh_raw(plane, surface_cell_options(0.2));
  expect_quad_mesh_of_plane(result, plane, "BoundedRetry");
}

// Ratio 0.3 targets 0.3 * 5/12 = 1/8. The exact path refuses this size, and the bounded retry
// produces its quads.
TEST(RemeshBoundedRetry, PlaneAtRatioThatRefusedOnTheExactPathProducesOnTheBoundedRetry) {
  const PlaneInput plane = load_plane(Eigen::Matrix3d::Identity());
  RemeshResult result = remesh_raw(plane, surface_cell_options(0.3));
  expect_quad_mesh_of_plane(result, plane, "BoundedRetry");
}

// The plane scaled by 0.01 is refused by the field-transport atlas on the exact path and on
// the bounded retry. The result must report the exact path's refusal, not the retry's.
TEST(RemeshBoundedRetry, RefusedOnBothPathsReportsTheExactPathRefusal) {
  PlaneInput plane = load_plane(Eigen::Matrix3d::Identity());
  plane.vertices *= 0.01;
  RemeshResult result = remesh_raw(plane, surface_cell_options(0.2));
  ASSERT_TRUE(result.is_rejected());
  EXPECT_EQ("ExactRefusedBoundedRetryRefused",
            result.diagnostics.surfaceCellNumericPath);
  ASSERT_NE(nullptr, result.rejection());
  EXPECT_EQ("InvalidFieldTransportAtlas",
            directional::pipeline::surface_cell_failure_code_name(
                result.rejection()->surfaceCellFailure));
}
