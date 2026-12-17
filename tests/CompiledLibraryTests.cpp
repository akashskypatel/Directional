#include <directional/core/Library.h>
#include <directional/fields/CrossField.h>
#include <directional/geometry/BoundedMeshPreconditioner.h>
#include <directional/integration/IntegerTransitionBasis.h>
#include <directional/io/WriteRawField.h>
#include <directional/numerics/ExactGeometry.h>
#include <directional/pipeline/RemeshPipeline.h>
#include <directional/util/Progress.h>

#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>

TEST(CompiledLibrary, ExposesBuildInformation) {
#if defined(DIRECTIONAL_SHARED)
  EXPECT_STREQ("Directional shared library core; exactArithmeticBackend=GMP",
               directional_build_info());
#else
  EXPECT_STREQ("Directional static library core; exactArithmeticBackend=GMP",
               directional_build_info());
#endif
}

TEST(CompiledLibrary, LinksCrossFieldImplementation) {
  const Eigen::RowVector3d tangent =
      directional::fields::project_tangent(Eigen::RowVector3d(2.0, 0.0, 3.0),
                                           Eigen::RowVector3d(0.0, 0.0, 1.0),
                                           true);

  EXPECT_NEAR(1.0, tangent.x(), 1.0e-12);
  EXPECT_NEAR(0.0, tangent.y(), 1.0e-12);
  EXPECT_NEAR(0.0, tangent.z(), 1.0e-12);
}

TEST(CompiledLibrary, LinksPipelineImplementation) {
  EXPECT_EQ(directional::pipeline::RemeshBackend::SurfaceCells,
            directional::pipeline::parse_remesh_backend("surface-cells"));
  EXPECT_EQ("LegacyInteger",
            directional::pipeline::remesh_backend_name(
                directional::pipeline::RemeshBackend::LegacyInteger));
}

TEST(CompiledLibrary, LinksIoImplementation) {
  directional::CartesianField field;
  field.N = 2;
  field.extField.resize(1, 6);
  field.extField << 1.0, 0.0, 0.0, -1.0, 0.0, 0.0;

  const std::filesystem::path path =
      std::filesystem::current_path() / "directional_compiled_api.rawfield";
  std::error_code error;
  std::filesystem::remove(path, error);

  ASSERT_TRUE(directional::write_raw_field(path.string(), field, true));

  std::ifstream input(path);
  int degree = 0;
  int rows = 0;
  input >> degree >> rows;
  EXPECT_EQ(2, degree);
  EXPECT_EQ(1, rows);

  input.close();
  EXPECT_TRUE(std::filesystem::remove(path, error));
}

TEST(CompiledLibrary, LinksUtilityImplementation) {
  std::size_t current = 0;
  std::size_t total = 0;
  std::string task;
  directional::report_progress(
      [&](const std::size_t value, const std::size_t maximum,
          const std::string_view name) {
        current = value;
        total = maximum;
        task = name;
      },
      3, 7, "compiled utility");

  EXPECT_EQ(3U, current);
  EXPECT_EQ(7U, total);
  EXPECT_EQ("compiled utility", task);
}

TEST(CompiledLibrary, LinksExactGeometryImplementation) {
  const directional::Line2 horizontal(
      directional::EVector2{ENumber(0), ENumber(0)},
      directional::EVector2{ENumber(1), ENumber(0)});
  const directional::Line2 vertical(
      directional::EVector2{ENumber(2), ENumber(-1)},
      directional::EVector2{ENumber(0), ENumber(1)});
  ENumber horizontalParameter;
  ENumber verticalParameter;

  ASSERT_EQ(1, directional::line_line_intersection(
                   horizontal, vertical, horizontalParameter,
                   verticalParameter));
  EXPECT_NEAR(2.0, static_cast<double>(horizontalParameter.to_double()),
              1.0e-12);
  EXPECT_NEAR(1.0, static_cast<double>(verticalParameter.to_double()),
              1.0e-12);
}

TEST(CompiledLibrary, LinksBoundedPreconditionerImplementation) {
  Eigen::MatrixXd vertices(3, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi faces(1, 3);
  faces << 0, 1, 2;

  const auto result =
      directional::geometry::BoundedMeshPreconditioner::precondition(
          vertices, faces, {});

  EXPECT_EQ(1U, result.inputTriangleCount);
  EXPECT_EQ(1U, result.outputTriangleCount);
}

TEST(CompiledLibrary, LinksIntegerTransitionBasisImplementation) {
  const Eigen::SparseMatrix<int> relations(0, 3);
  const auto result =
      directional::detail::IntegerTransitionBasis::analyze_relation_matrix(
          relations);

  EXPECT_EQ(3U, result.rawIntegerVariableCount);
  EXPECT_EQ(3U, result.reducedIntegerVariableCount);
}

// Two disjoint unit squares form two face-connected components. With two
// component workers each component runs on its own thread; with one worker the
// components run in turn on the calling thread. The merged result must not
// depend on the worker count.
TEST(CompiledLibrary, ComponentParallelModeMatchesSingleWorkerResult) {
  Eigen::MatrixXd vertices(8, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 0.0,
      3.0, 0.0, 0.0, 4.0, 0.0, 0.0, 4.0, 1.0, 0.0, 3.0, 1.0, 0.0;
  Eigen::MatrixXi faces(4, 3);
  faces << 0, 1, 2, 0, 2, 3, 4, 5, 6, 4, 6, 7;
  Eigen::MatrixXd rawField(4, 12);
  for (int face = 0; face < 4; ++face) {
    rawField.block(face, 0, 1, 12) << 1.0, 0.0, 0.0, 0.0, 1.0, 0.0, -1.0, 0.0,
        0.0, 0.0, -1.0, 0.0;
  }

  directional::pipeline::RemeshOptions options;
  options.lengthRatio = 0.2;
  options.integralSeamless = false;
  options.roundSeams = false;
  options.parallelizeComponents = true;

  options.maxComponentThreads = 1;
  const auto singleWorker =
      directional::pipeline::remesh_from_raw_cross_field(vertices, faces,
                                                         rawField, options);
  options.maxComponentThreads = 2;
  const auto twoWorkers =
      directional::pipeline::remesh_from_raw_cross_field(vertices, faces,
                                                         rawField, options);

  ASSERT_TRUE(singleWorker.is_produced());
  ASSERT_TRUE(twoWorkers.is_produced());
  EXPECT_EQ(2U, twoWorkers.diagnostics.componentCount);
  EXPECT_EQ(singleWorker.product().vertices, twoWorkers.product().vertices);
  EXPECT_EQ(singleWorker.product().faces, twoWorkers.product().faces);
  EXPECT_EQ(singleWorker.product().degrees, twoWorkers.product().degrees);
}
