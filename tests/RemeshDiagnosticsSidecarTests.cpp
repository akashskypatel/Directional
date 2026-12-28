#include "FieldConversion.h"
#include "MatrixIO.h"
#include "MeshIO.h"
#include "RemeshOutput.h"

#include <directional/pipeline/RemeshPipeline.h>

#include <Eigen/Core>
#include <gtest/gtest.h>

#include <filesystem>
#include <random>
#include <stdexcept>
#include <string>
#include <system_error>

namespace {

namespace cli = directional::cli;
namespace pipeline = directional::pipeline;

std::filesystem::path milestone_g_fixture(const char *name) {
  return std::filesystem::path(DIRECTIONAL_SOURCE_ROOT) / "benchmarks" / "fixtures" /
         "milestone-g" / name;
}

// A new directory that is removed when the test ends.
class ScratchDirectory {
public:
  ScratchDirectory()
      : path_(std::filesystem::temp_directory_path() /
              ("directional-sidecars-" + std::to_string(std::random_device{}()))) {
    std::filesystem::create_directories(path_);
  }
  ~ScratchDirectory() {
    std::error_code ignored;
    std::filesystem::remove_all(path_, ignored);
  }
  ScratchDirectory(const ScratchDirectory &) = delete;
  ScratchDirectory &operator=(const ScratchDirectory &) = delete;

  const std::filesystem::path &path() const { return path_; }

private:
  std::filesystem::path path_;
};

// The SurfaceCells options of the GUI and command-line runs, on the exact path.
pipeline::RemeshOptions surface_cells_options(const double lengthRatio) {
  pipeline::RemeshOptions options;
  options.lengthRatio = lengthRatio;
  options.integralSeamless = false;
  options.roundSeams = false;
  options.parallelizeComponents = false;
  options.backend = pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy = pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  return options;
}

} // namespace

// The remesh command writes these sidecars for a SurfaceCells quad product. Each one must be
// written without an exception; the quad output is produced by the same run.
TEST(RemeshDiagnosticsSidecars, SurfaceCellsQuadProductWritesEverySidecarFile) {
  const cli::MeshData mesh = cli::load_mesh(milestone_g_fixture("plane.obj"));
  const Eigen::MatrixXd rawField =
      cli::read_field(milestone_g_fixture("plane.rawfield"), cli::FieldFormat::RawField, &mesh)
          .raw;
  const pipeline::RemeshResult result = pipeline::remesh_from_raw_cross_field(
      mesh.vertices, mesh.faces, rawField, surface_cells_options(0.2));
  ASSERT_TRUE(result.is_produced());
  const pipeline::RemeshProduct &product = result.product();
  ASSERT_EQ(4, product.faces.cols());

  const ScratchDirectory scratch;
  const std::string prefix = (scratch.path() / "plane").string();
  EXPECT_NO_THROW(cli::write_remesh_diagnostics(
      prefix, ".obj", product.degrees, product.cutVertices, product.cutFaces,
      product.cutFunctions, product.cutCornerFunctions, product.rawCrossField,
      product.crossFieldMatching, product.crossFieldEffort,
      product.crossFieldSingularCycles, product.crossFieldSingularIndices,
      result.diagnostics));

  for (const char *suffix :
       {".degrees.dmat", ".cut.obj", ".cut_functions.dmat",
        ".cut_corner_functions.dmat", ".cross_field.txt", ".matching.dmat",
        ".effort.dmat", ".singular_cycles.dmat", ".singular_indices.dmat",
        ".diagnostics.json"}) {
    EXPECT_TRUE(std::filesystem::exists(prefix + suffix)) << suffix;
  }
  // SurfaceCells integrates no cut mesh, so the cut sidecar holds no vertices or faces.
  EXPECT_EQ(0U, std::filesystem::file_size(prefix + ".cut.obj"));
}

TEST(RemeshDiagnosticsSidecars, SurfaceCellsQuadProductWritesOffCutMesh) {
  const cli::MeshData mesh = cli::load_mesh(milestone_g_fixture("plane.obj"));
  const Eigen::MatrixXd rawField =
      cli::read_field(milestone_g_fixture("plane.rawfield"), cli::FieldFormat::RawField, &mesh)
          .raw;
  const pipeline::RemeshResult result = pipeline::remesh_from_raw_cross_field(
      mesh.vertices, mesh.faces, rawField, surface_cells_options(0.2));
  ASSERT_TRUE(result.is_produced());
  const pipeline::RemeshProduct &product = result.product();

  const ScratchDirectory scratch;
  const std::string prefix = (scratch.path() / "plane").string();
  EXPECT_NO_THROW(cli::write_remesh_diagnostics(
      prefix, ".off", product.degrees, product.cutVertices, product.cutFaces,
      product.cutFunctions, product.cutCornerFunctions, product.rawCrossField,
      product.crossFieldMatching, product.crossFieldEffort,
      product.crossFieldSingularCycles, product.crossFieldSingularIndices,
      result.diagnostics));
  EXPECT_TRUE(std::filesystem::exists(prefix + ".cut.off"));
}

// The triangle writers keep refusing faces that are not triangles, including the 0x0 matrix that a
// product without a cut mesh would otherwise carry.
TEST(RemeshDiagnosticsSidecars, TriangleWritersStillRefuseNonTriangleFaces) {
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0, 0, 0,
              1, 0, 0,
              1, 1, 0,
              0, 1, 0;
  Eigen::MatrixXi quad(1, 4);
  quad << 0, 1, 2, 3;

  const ScratchDirectory scratch;
  EXPECT_THROW(cli::write_triangle_obj(scratch.path() / "quad.obj", vertices, quad),
               std::runtime_error);
  EXPECT_THROW(cli::write_triangle_off(scratch.path() / "quad.off", vertices, quad),
               std::runtime_error);
  EXPECT_THROW(cli::write_triangle_obj(scratch.path() / "empty.obj", vertices, Eigen::MatrixXi()),
               std::runtime_error);
}
