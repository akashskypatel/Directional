#include "RemeshRunMapping.h"

#include <stdexcept>
#include <string>
#include <utility>

#include <directional/visualization/SurfaceCellTracingDisplay.h>

namespace directional::gui {
namespace {

RemeshRefusal refusal_from(const MeshData &mesh,
                           const pipeline::RemeshResult &remesh,
                           const std::string &fieldSource) {
  const pipeline::RemeshFailure *failure = remesh.rejection();
  RemeshRefusal refusal;
  refusal.fieldSource = fieldSource;
  if (failure != nullptr &&
      failure->surfaceCellFailure != pipeline::SurfaceCellFailureCode::None) {
    refusal.code = pipeline::surface_cell_failure_code_name(
        failure->surfaceCellFailure);
  } else {
    refusal.code = remesh.diagnostics.terminalFailureCode;
  }
  refusal.stage = failure != nullptr && !failure->stage.empty()
                      ? failure->stage
                      : remesh.diagnostics.terminalFailureStage;
  refusal.detail = remesh.diagnostics.terminalFailureDetailCode;
  // The retained phase front is not kept by the GUI run, so the location comes
  // from the run's terminal failure locus alone.
  refusal.tracing = visualization::surface_cell_tracing_display(
      mesh.vertices, mesh.faces, remesh.diagnostics, nullptr);
  return refusal;
}

} // namespace

RemeshRefusedError::RemeshRefusedError(RemeshRefusal refusal)
    : std::runtime_error(
          "SurfaceCells refused the remesh (code: " + refusal.code +
          ", stage: " + refusal.stage + ", detail: " + refusal.detail + ")." +
          (refusal.fieldSource.empty()
               ? std::string()
               : " Field: " + refusal.fieldSource + ".")),
      refusal_(std::move(refusal)) {}

pipeline::RemeshOptions remesh_pipeline_options(const RemeshOptions &options,
                                                ProgressCallback progress) {
  pipeline::RemeshOptions pipelineOptions;
  const bool surfaceCells = options.backend == RemeshBackend::SurfaceCells;
  pipelineOptions.backend = surfaceCells
                                ? pipeline::RemeshBackend::SurfaceCells
                                : pipeline::RemeshBackend::LegacyInteger;
  if (surfaceCells) {
    pipelineOptions.surfaceCells.enabled = true;
    pipelineOptions.surfaceCells.fallbackPolicy =
        pipeline::SurfaceCellFallbackPolicy::Fail;
  }
  pipelineOptions.lengthRatio = options.lengthRatio;
  pipelineOptions.integralSeamless = options.integralSeamless;
  pipelineOptions.roundSeams = options.roundSeams;
  pipelineOptions.useTriFlowDcelSimplification =
      options.useTriFlowDcelSimplification;
  pipelineOptions.verbose = options.verbose;
  pipelineOptions.progress = std::move(progress);
  return pipelineOptions;
}

QuadMeshData surface_cells_quad_mesh(const MeshData &mesh,
                                     const pipeline::RemeshResult &remesh,
                                     const std::string &fieldSource) {
  if (!remesh.is_produced()) {
    throw RemeshRefusedError(refusal_from(mesh, remesh, fieldSource));
  }
  const std::string surfaceCells =
      pipeline::remesh_backend_name(pipeline::RemeshBackend::SurfaceCells);
  if (remesh.diagnostics.executedBackend != surfaceCells) {
    throw std::runtime_error(
        "The remesh was not produced by SurfaceCells (executed backend: " +
        remesh.diagnostics.executedBackend + ").");
  }
  const pipeline::RemeshProduct &product = remesh.product();
  if (product.degrees.size() == 0 ||
      !(product.degrees.array() == 4).all()) {
    throw std::runtime_error(
        "SurfaceCells produced a mesh that is not pure quads.");
  }
  return {product.vertices, product.faces, RemeshBackend::SurfaceCells,
          remesh.diagnostics.surfaceCellNumericPath == "BoundedRetry"};
}

} // namespace directional::gui
