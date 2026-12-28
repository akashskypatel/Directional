#pragma once

#include <cstddef>
#include <filesystem>
#include <functional>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>

#include <Eigen/Core>

#include <directional/fields/CompareCrossFields.h>
#include <directional/visualization/CutGraphDisplay.h>
#include <directional/visualization/FieldAlignedNetworkPolylines.h>
#include <directional/visualization/MaterializationDiagnosticsDisplay.h>
#include <directional/visualization/SourceRegionDisplay.h>
#include <directional/visualization/SurfaceCellTracingDisplay.h>
#include <directional/visualization/TargetSizeDisplay.h>

namespace directional::gui {

enum class FieldMethod { Smooth, RegularizedCurvature };
enum class FieldFormat { Auto, RawField, CrossField, Rosy };

using ProgressCallback = std::function<void(
    std::size_t current, std::size_t total, std::string_view task)>;

struct MeshData {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
};

struct FieldData {
  int degree = 4;
  Eigen::MatrixXd primary;
  Eigen::MatrixXd secondary;
  Eigen::MatrixXd raw;
  /// Where the field came from, as a refusal names it: "auto-calculated (...)"
  /// from calculate_field, or "uploaded, <file name>" from load_field. Each
  /// creator sets it on every field it returns, so a replaced field is renamed.
  std::string source;
};

/// Remesh backend selected in the GUI. SurfaceCells is the GUI default; the
/// older integer backend stays selectable.
enum class RemeshBackend { LegacyInteger, SurfaceCells };

struct QuadMeshData {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
  /// Backend that produced the mesh.
  RemeshBackend backend = RemeshBackend::LegacyInteger;
  /// Whether the SurfaceCells run used its bounded numeric retry.
  bool boundedNumericRetry = false;
};

struct MeshSimplificationOptions {
  int targetFaceCount = 6000;
  double targetFaceRatio = 0.5;

  Eigen::MatrixXd vertexNvf;
  Eigen::MatrixXd vertexTargets;

  double rootThreshold = -1.0;
  int voxelResolution = 512;
  double topologyWeight = 0.1;
  double rootRelaxationThreshold = 0.0;
  bool preserveBoundary = true;
  bool rejectFaceFlips = true;
  bool verbose = false;
};

struct MeshSimplificationData {
  MeshData mesh;
  Eigen::VectorXi rootLabels;
  int rootCount = 0;
  int collapsedEdges = 0;
};

struct FieldComparisonData {
  fields::CrossFieldComparisonResult details;
  Eigen::VectorXd faceDeviationDegrees;
  double globalPhaseDegrees = 0.0;
  double meanDegrees = 0.0;
  double medianDegrees = 0.0;
  double p95Degrees = 0.0;
  double p99Degrees = 0.0;
  double areaWeightedMeanDegrees = 0.0;
  double areaWeightedRmsDegrees = 0.0;
  double q4WeightedMeanError = 0.0;
  double highErrorAreaFraction = 0.0;
  Eigen::Index highErrorFaceCount = 0;
  int highErrorComponentCount = 0;

  Eigen::Index candidateSingularityCount = 0;
  Eigen::Index referenceSingularityCount = 0;
  Eigen::Index singularityMismatchVertexCount = 0;
  double singularityMismatchAreaFraction = 0.0;
  bool hasTopologyDiagnostics = false;

  bool hasShapeOperatorAlignment = false;
  double firstShapeAlignmentMeanDegrees = 0.0;
  double firstShapeAlignmentP95Degrees = 0.0;
  double firstShapeAlignmentEnergy = 0.0;
  double secondShapeAlignmentMeanDegrees = 0.0;
  double secondShapeAlignmentP95Degrees = 0.0;
  double secondShapeAlignmentEnergy = 0.0;
};

struct FieldOptions {
  FieldMethod method = FieldMethod::RegularizedCurvature;
  bool normalizeDirections = true;

  double proxyFidelityWeight = 1.0;
  double proxySmoothnessWeight = 0.01;
  bool preserveBoundary = true;
  bool preserveSharpFeatures = true;
  double sharpFeatureAngleDegrees = 60.0;
  bool useFeatureAwareCornerNormals = true;
  double fieldSmoothnessWeight = 1.0;
  double curvatureAlignmentWeight = 1.0;
  double boundaryAlignmentWeight = 1.0;
  double sharpFeatureAlignmentWeight = 1.0;
  double minimumConfidence = 1e-3;
  double confidenceExponent = 2.0;
  int curvatureSmoothingIterations = 1;
};

struct RemeshOptions {
  RemeshBackend backend = RemeshBackend::SurfaceCells;
  double lengthRatio = 0.1;
  bool integralSeamless = true;
  bool roundSeams = false;
  bool useTriFlowDcelSimplification = false;
  bool verbose = false;
};

struct AutoRemeshResult {
  FieldData field;
  QuadMeshData quadMesh;
};

/// Where and why SurfaceCells refused a remesh, as the library reports it.
struct RemeshRefusal {
  std::string code;
  std::string stage;
  std::string detail;
  /// Source of the field that was remeshed; empty when the caller named none.
  std::string fieldSource;
  /// Stop location on the input mesh; has no location when the run named none.
  visualization::SurfaceCellTracingDisplay tracing;
};

/// Thrown when a remesh is refused. It carries no quad mesh.
class RemeshRefusedError : public std::runtime_error {
public:
  explicit RemeshRefusedError(RemeshRefusal refusal);

  [[nodiscard]] const RemeshRefusal &refusal() const noexcept {
    return refusal_;
  }

private:
  RemeshRefusal refusal_;
};

/// Display data for the SurfaceCells products retained by one run. A product
/// is absent when the run stopped before publishing it.
struct SurfaceCellDiagnosticsData {
  std::optional<visualization::SourceRegionDisplay> regions;
  std::optional<visualization::FieldAlignedNetworkPolylines> network;
  /// The A2a' cut graph and A2b disc regions, when either was published.
  std::optional<visualization::CutGraphDisplay> cutGraph;
  /// The A5-A7 occurrences, quotient classes and source-attached geometry,
  /// when the run completed them.
  std::optional<visualization::MaterializationDiagnosticsDisplay>
      materialization;
  /// Where the run stopped and, when quad tracing produced them, its cells.
  visualization::SurfaceCellTracingDisplay tracing;
  bool pipelineProduced = false;
  /// The run stopped after quad tracing because the caller asked it to.
  bool stoppedOnRequest = false;
  std::string pipelineStage;
};

MeshData load_mesh(const std::filesystem::path &path);

FieldData load_field(const std::filesystem::path &path, FieldFormat format,
                     const MeshData &mesh);

void save_field(const std::filesystem::path &path, FieldFormat format,
                const FieldData &field);

FieldComparisonData compare_fields(const MeshData &mesh,
                                   const FieldData &first,
                                   const FieldData &second,
                                   double highErrorThresholdDegrees = 20.0,
                                   bool removeGlobalPhase = true,
                                   bool computeShapeOperatorAlignment = false);

void show_field_deviation_heatmap(const char *meshName,
                                  const FieldComparisonData &comparison,
                                  double maximumDegrees = 45.0);

MeshSimplificationData simplify_mesh(
    const MeshData &mesh, const MeshSimplificationOptions &options,
    ProgressCallback progress = {});

FieldData calculate_field(const MeshData &mesh, const FieldOptions &options,
                          ProgressCallback progress = {});

AutoRemeshResult auto_remesh(const MeshData &mesh,
                             const FieldOptions &fieldOptions,
                             const RemeshOptions &remeshOptions,
                             ProgressCallback progress = {});

QuadMeshData remesh_with_field(const MeshData &mesh, const FieldData &field,
                               const RemeshOptions &options,
                               ProgressCallback progress = {});
/// Runs the SurfaceCells backend and returns display data for the products
/// it retains, which are published even when a later stage rejects the remesh.
/// Target edge length and feature map from the first SurfaceCells stages.
struct TargetSizeData {
  visualization::TargetSizeDisplay display;
  std::string pipelineStage;
};

/// Runs SurfaceCells only through its "metric" stage, where the target edge
/// length and the feature map are computed.
TargetSizeData compute_target_size(const MeshData &mesh, const FieldData &field,
                                   const RemeshOptions &options,
                                   ProgressCallback progress = {});

/// With `stopAfterQuadTracing`, the run ends right after quad tracing (A4),
/// which skips the slow later stages that diagnostics do not display.
SurfaceCellDiagnosticsData run_surface_cell_diagnostics(
    const MeshData &mesh, const FieldData &field, const RemeshOptions &options,
    bool stopAfterQuadTracing, ProgressCallback progress = {});
void save_mesh(const std::filesystem::path &path, const MeshData &mesh);
void save_quad_mesh(const std::filesystem::path &path,
                    const QuadMeshData &mesh);

void validate_field(const FieldData &field, Eigen::Index faceCount);
void validate_options(const FieldOptions &fieldOptions,
                      const RemeshOptions &remeshOptions);

} // namespace directional::gui
