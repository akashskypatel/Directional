#include "GuiBackend.h"
#include "RemeshRunMapping.h"

#include <directional/pipeline/RemeshPipeline.h>

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <utility>

namespace {

namespace pipeline = directional::pipeline;
using directional::gui::MeshData;
using directional::gui::RemeshBackend;
using directional::gui::RemeshOptions;
using directional::gui::RemeshRefusedError;

// Two triangles forming a unit square: the input mesh the GUI would hold.
MeshData square_mesh() {
  MeshData mesh;
  mesh.vertices.resize(4, 3);
  mesh.vertices << 0, 0, 0,
                   1, 0, 0,
                   1, 1, 0,
                   0, 1, 0;
  mesh.faces.resize(2, 3);
  mesh.faces << 0, 1, 2,
                0, 2, 3;
  return mesh;
}

// Two unit quads on a 3 x 2 vertex grid, listed in a non-canonical order so that
// any reordering of the published faces changes the result.
pipeline::RemeshProduct two_quad_product() {
  pipeline::RemeshProduct product;
  product.vertices.resize(6, 3);
  product.vertices << 0, 0, 0,
                      1, 0, 0,
                      2, 0, 0,
                      0, 1, 0,
                      1, 1, 0,
                      2, 1, 0;
  product.faces.resize(2, 4);
  product.faces << 4, 1, 0, 3,
                   1, 2, 5, 4;
  product.degrees = Eigen::VectorXi::Constant(2, 4);
  return product;
}

pipeline::RemeshResult produced_result(const pipeline::RemeshProduct &product,
                                       const std::string &executedBackend,
                                       const std::string &numericPath) {
  directional::RemeshDiagnostics diagnostics;
  diagnostics.executedBackend = executedBackend;
  diagnostics.surfaceCellNumericPath = numericPath;
  return pipeline::RemeshResult::produced(product, pipeline::RemeshProductKind::Meshed,
                                          true, {}, std::move(diagnostics));
}

pipeline::RemeshResult refused_result(const pipeline::SurfaceCellFailureCode code,
                                      const std::string &stage,
                                      directional::RemeshDiagnostics diagnostics) {
  pipeline::RemeshFailure failure;
  failure.kind = pipeline::RemeshFailureKind::SurfaceCellRejected;
  failure.surfaceCellFailure = code;
  failure.stage = stage;
  failure.crossFieldAccepted = true;
  return pipeline::RemeshResult::rejected(failure, {}, std::move(diagnostics));
}

} // namespace

TEST(GuiRemeshMapping, LibraryDefaultBackendIsUnchangedAndGuiPreselectsSurfaceCells) {
  EXPECT_EQ(RemeshOptions{}.backend, RemeshBackend::SurfaceCells);
  EXPECT_EQ(pipeline::RemeshOptions{}.backend, pipeline::RemeshBackend::LegacyInteger);
}

TEST(GuiRemeshMapping, GuiPreselectsTargetLengthRatioWhileLibraryDefaultIsUnchanged) {
  EXPECT_DOUBLE_EQ(RemeshOptions{}.lengthRatio, 0.1);
  EXPECT_DOUBLE_EQ(pipeline::RemeshOptions{}.lengthRatio, 0.02);
}

TEST(GuiRemeshMapping, SurfaceCellsSelectionReachesPipelineOptionsWithFailFallback) {
  RemeshOptions options;
  options.backend = RemeshBackend::SurfaceCells;
  options.lengthRatio = 0.05;

  const pipeline::RemeshOptions pipelineOptions =
      directional::gui::remesh_pipeline_options(options, {});

  EXPECT_EQ(pipelineOptions.backend, pipeline::RemeshBackend::SurfaceCells);
  EXPECT_TRUE(pipelineOptions.surfaceCells.enabled);
  EXPECT_EQ(pipelineOptions.surfaceCells.fallbackPolicy,
            pipeline::SurfaceCellFallbackPolicy::Fail);
  EXPECT_DOUBLE_EQ(pipelineOptions.lengthRatio, 0.05);
}

TEST(GuiRemeshMapping, LegacyBackendStaysSelectableWithoutSurfaceCellsRoute) {
  RemeshOptions options;
  options.backend = RemeshBackend::LegacyInteger;

  const pipeline::RemeshOptions pipelineOptions =
      directional::gui::remesh_pipeline_options(options, {});

  EXPECT_EQ(pipelineOptions.backend, pipeline::RemeshBackend::LegacyInteger);
  EXPECT_FALSE(pipelineOptions.surfaceCells.enabled);
}

TEST(GuiRemeshMapping, SurfaceCellsProductIsReturnedUnmodified) {
  const pipeline::RemeshResult remesh =
      produced_result(two_quad_product(), "SurfaceCells", "Exact");

  const directional::gui::QuadMeshData quad =
      directional::gui::surface_cells_quad_mesh(square_mesh(), remesh);

  EXPECT_TRUE(quad.vertices == remesh.product().vertices);
  EXPECT_TRUE(quad.faces == remesh.product().faces);
  EXPECT_EQ(quad.backend, RemeshBackend::SurfaceCells);
  EXPECT_FALSE(quad.boundedNumericRetry);
}

TEST(GuiRemeshMapping, BoundedNumericRetryIsReportedOnTheQuadMesh) {
  const pipeline::RemeshResult remesh =
      produced_result(two_quad_product(), "SurfaceCells", "BoundedRetry");

  EXPECT_TRUE(
      directional::gui::surface_cells_quad_mesh(square_mesh(), remesh).boundedNumericRetry);
}

TEST(GuiRemeshMapping, NonQuadSurfaceCellsOutputIsNotSubdivided) {
  pipeline::RemeshProduct product = two_quad_product();
  product.degrees(1) = 3;

  EXPECT_THROW(directional::gui::surface_cells_quad_mesh(
                   square_mesh(), produced_result(product, "SurfaceCells", "Exact")),
               std::runtime_error);
}

TEST(GuiRemeshMapping, OutputOfAnotherBackendIsNotShownAsSurfaceCells) {
  EXPECT_THROW(directional::gui::surface_cells_quad_mesh(
                   square_mesh(),
                   produced_result(two_quad_product(), "LegacyInteger", "Exact")),
               std::runtime_error);
}

TEST(GuiRemeshMapping, RefusalCarriesCodeStageDetailAndStopLocationWithoutMesh) {
  directional::RemeshDiagnostics diagnostics;
  diagnostics.terminalFailureCode = pipeline::surface_cell_failure_code_name(
      pipeline::SurfaceCellFailureCode::EmptyFlowRepNetwork);
  diagnostics.terminalFailureStage = "tracing/flow-rep";
  diagnostics.terminalFailureDetailCode = "NoArcs";
  diagnostics.terminalFailureLocus.sourceFace = std::array<std::size_t, 3>{0, 1, 2};
  const pipeline::RemeshResult remesh = refused_result(
      pipeline::SurfaceCellFailureCode::EmptyFlowRepNetwork, "tracing/flow-rep",
      std::move(diagnostics));

  try {
    (void)directional::gui::surface_cells_quad_mesh(square_mesh(), remesh);
    ADD_FAILURE() << "A refused run must not return a quad mesh.";
  } catch (const RemeshRefusedError &error) {
    EXPECT_EQ(error.refusal().code, "EmptyFlowRepNetwork");
    EXPECT_EQ(error.refusal().stage, "tracing/flow-rep");
    EXPECT_EQ(error.refusal().detail, "NoArcs");
    EXPECT_TRUE(error.refusal().tracing.has_stop_location());
    EXPECT_EQ(error.refusal().tracing.stopFaces.rows(), 1);
    const std::string message = error.what();
    EXPECT_NE(message.find("EmptyFlowRepNetwork"), std::string::npos);
    EXPECT_NE(message.find("tracing/flow-rep"), std::string::npos);
    EXPECT_NE(message.find("NoArcs"), std::string::npos);
  }
}

TEST(GuiRemeshMapping, RefusalWithoutEntityLocationKeepsCodeAndStage) {
  const pipeline::RemeshResult remesh = refused_result(
      pipeline::SurfaceCellFailureCode::InputConditioningRejected,
      "input-conditioning/nonfinite", directional::RemeshDiagnostics{});

  try {
    (void)directional::gui::surface_cells_quad_mesh(square_mesh(), remesh);
    ADD_FAILURE() << "A refused run must not return a quad mesh.";
  } catch (const RemeshRefusedError &error) {
    EXPECT_EQ(error.refusal().code,
              pipeline::surface_cell_failure_code_name(
                  pipeline::SurfaceCellFailureCode::InputConditioningRejected));
    EXPECT_EQ(error.refusal().stage, "input-conditioning/nonfinite");
    EXPECT_EQ(error.refusal().detail, "None");
    EXPECT_FALSE(error.refusal().tracing.has_stop_location());
  }
}

TEST(GuiRemeshMapping, RefusalNamesTheFieldThatWasRemeshed) {
  const pipeline::RemeshResult remesh = refused_result(
      pipeline::SurfaceCellFailureCode::InputConditioningRejected,
      "input-conditioning/nonfinite", directional::RemeshDiagnostics{});

  try {
    (void)directional::gui::surface_cells_quad_mesh(
        square_mesh(), remesh, "auto-calculated (Regularized curvature)");
    ADD_FAILURE() << "A refused run must not return a quad mesh.";
  } catch (const RemeshRefusedError &error) {
    EXPECT_EQ(error.refusal().fieldSource, "auto-calculated (Regularized curvature)");
    const std::string message = error.what();
    EXPECT_NE(message.find("Field: auto-calculated (Regularized curvature)"),
              std::string::npos);
  }
}
