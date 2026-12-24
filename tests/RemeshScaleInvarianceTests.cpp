#include <directional/io/ReadOBJ.h>
#include <directional/pipeline/RemeshPipeline.h>

#include <Eigen/Core>
#include <gtest/gtest.h>

#include "TestFixturePaths.h"

#include <filesystem>
#include <fstream>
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

} // namespace
