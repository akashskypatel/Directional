#pragma once

#include "GuiBackend.h"

#include <directional/pipeline/RemeshPipeline.h>

namespace directional::gui {

/// Pipeline options for one GUI remesh run with `options.backend`. SurfaceCells
/// is selected the way the command-line tool selects it, and its fallback policy
/// is Fail, so a refusal never turns into another backend's output.
pipeline::RemeshOptions remesh_pipeline_options(const RemeshOptions &options,
                                                ProgressCallback progress);

/// The SurfaceCells product as the quad mesh that is shown and saved. Its
/// vertices and faces are returned as the library published them. Throws
/// RemeshRefusedError when the run refused, and std::runtime_error when the
/// product is not a pure quad mesh or was not produced by SurfaceCells. A
/// refusal names `fieldSource` when it is not empty.
QuadMeshData surface_cells_quad_mesh(const MeshData &mesh,
                                     const pipeline::RemeshResult &remesh,
                                     const std::string &fieldSource = {});

} // namespace directional::gui
