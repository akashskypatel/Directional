#include <directional/io/ReadOBJ.h>
#include <directional/pipeline/RemeshPipeline.h>

#include <Eigen/Core>
#include <gtest/gtest.h>

#include "TestFixturePaths.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <map>
#include <set>
#include <stdexcept>

namespace {

using directional::pipeline::RemeshBackend;
using directional::pipeline::RemeshOptions;
using directional::pipeline::RemeshProduct;
using directional::pipeline::RemeshResult;
using directional::pipeline::SurfaceCellFallbackPolicy;

// lengthRatio multiplies the bounding-box diagonal of the input, so the target edge length
// scales with the input and a uniformly scaled plane has the same topology as the unscaled one.
constexpr double kPlaneLengthRatio = 0.2;
constexpr Eigen::Index kPlaneFaces = 24;

struct ScaledPlane {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
  // Four 3-vectors per face, in the rawfield layout. The directions are unit vectors, so
  // uniform scaling of the geometry leaves the field unchanged.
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

ScaledPlane load_scaled_plane(const double scale) {
  directional::TriMesh mesh;
  if (!directional::readOBJ(
          directional::tests::benchmark_fixture_path("milestone-g/plane.obj").string(),
          mesh)) {
    throw std::runtime_error("Failed to read the milestone-g plane fixture");
  }
  ScaledPlane plane;
  plane.vertices = mesh.V * scale;
  plane.faces = mesh.F;
  plane.rawField = read_plane_rawfield(
      directional::tests::benchmark_fixture_path("milestone-g/plane.rawfield"));
  return plane;
}

RemeshOptions surface_cell_options() {
  RemeshOptions options;
  options.lengthRatio = kPlaneLengthRatio;
  options.integralSeamless = false;
  options.roundSeams = false;
  options.parallelizeComponents = false;
  options.backend = RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy = SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  return options;
}

RemeshResult remesh_raw_plane(const ScaledPlane &plane) {
  return directional::pipeline::remesh_from_raw_cross_field(
      plane.vertices, plane.faces, plane.rawField, surface_cell_options());
}

// Every output face is a quad of valid, in-range vertex indices.
void expect_quad_indices_in_range(const RemeshProduct &product) {
  EXPECT_EQ(4, product.faces.cols());
  EXPECT_TRUE((product.faces.array() >= 0).all());
  EXPECT_TRUE(
      (product.faces.array() < static_cast<int>(product.vertices.rows())).all());
}

TEST(RemeshScaleInvariance, UniformlyScaledRawPlaneMatchesUnscaledQuadAndVertexCounts) {
  const RemeshResult unscaled = remesh_raw_plane(load_scaled_plane(1.0));
  ASSERT_TRUE(unscaled.is_produced()) << "unscaled plane must produce";
  const RemeshProduct &reference = unscaled.product();
  ASSERT_GT(reference.faces.rows(), 0);

  for (const double scale : {1.0e-3, 1.0e-2, 1.0e2, 1.0e3}) {
    SCOPED_TRACE(testing::Message() << "scale " << scale);
    const RemeshResult scaled = remesh_raw_plane(load_scaled_plane(scale));
    ASSERT_TRUE(scaled.is_produced()) << "scaled plane must produce";
    const RemeshProduct &product = scaled.product();
    EXPECT_EQ(reference.faces.rows(), product.faces.rows());
    EXPECT_EQ(reference.vertices.rows(), product.vertices.rows());
    expect_quad_indices_in_range(product);
  }
}

// Rounding-size pieces where a traced side meets a face edge used to refuse the mesh route here
// as an invalid wedge occurrence.
constexpr double kRoundingSensitiveLengthRatio = 0.3;

double triangle_area(const Eigen::RowVector3d &a, const Eigen::RowVector3d &b,
                     const Eigen::RowVector3d &c) {
  return 0.5 * (b - a).cross(c - a).norm();
}

// Every undirected edge is shared by at most two quads, and no quad repeats a corner.
void expect_manifold_quads(const RemeshProduct &product) {
  std::map<std::pair<int, int>, int> uses;
  int repeatedCornerFaces = 0;
  for (Eigen::Index face = 0; face < product.faces.rows(); ++face) {
    std::set<int> corners;
    for (int corner = 0; corner < 4; ++corner) {
      const int from = product.faces(face, corner);
      const int to = product.faces(face, (corner + 1) % 4);
      corners.insert(from);
      ++uses[{std::min(from, to), std::max(from, to)}];
    }
    if (corners.size() != 4U) ++repeatedCornerFaces;
  }
  EXPECT_EQ(0, repeatedCornerFaces);
  int overusedEdges = 0;
  for (const auto &entry : uses) {
    if (entry.second > 2) ++overusedEdges;
  }
  EXPECT_EQ(0, overusedEdges);
}

double total_triangle_area(const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces) {
  double area = 0.0;
  for (Eigen::Index face = 0; face < faces.rows(); ++face) {
    area += triangle_area(vertices.row(faces(face, 0)), vertices.row(faces(face, 1)),
                          vertices.row(faces(face, 2)));
  }
  return area;
}

double total_quad_area(const RemeshProduct &product) {
  double area = 0.0;
  for (Eigen::Index face = 0; face < product.faces.rows(); ++face) {
    const Eigen::RowVector3d a = product.vertices.row(product.faces(face, 0));
    const Eigen::RowVector3d b = product.vertices.row(product.faces(face, 1));
    const Eigen::RowVector3d c = product.vertices.row(product.faces(face, 2));
    const Eigen::RowVector3d d = product.vertices.row(product.faces(face, 3));
    area += triangle_area(a, b, c) + triangle_area(a, c, d);
  }
  return area;
}

TEST(RemeshScaleInvariance, MeshRoutePlaneAtRoundingSensitiveLengthRatioProducesValidQuads) {
  const ScaledPlane plane = load_scaled_plane(1.0);
  RemeshOptions options = surface_cell_options();
  options.lengthRatio = kRoundingSensitiveLengthRatio;
  const RemeshResult result =
      directional::pipeline::remesh_from_mesh(plane.vertices, plane.faces, options);
  ASSERT_TRUE(result.is_produced()) << "plane must produce on the mesh route";
  const RemeshProduct &product = result.product();
  ASSERT_GT(product.faces.rows(), 0);
  expect_quad_indices_in_range(product);
  expect_manifold_quads(product);
  const double inputArea = total_triangle_area(plane.vertices, plane.faces);
  EXPECT_NEAR(inputArea, total_quad_area(product), 1.0e-9 * inputArea);
}

} // namespace
