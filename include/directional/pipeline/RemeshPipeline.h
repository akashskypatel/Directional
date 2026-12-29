// This file is part of Directional, a library for directional field processing.
// Copyright (C) 2025 Amir Vaxman <avaxman@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#pragma once

#ifndef DIRECTIONAL_PIPELINE_REMESH_PIPELINE_H
#define DIRECTIONAL_PIPELINE_REMESH_PIPELINE_H

#include <chrono>
#include <algorithm>
#include <array>
#include <cmath>
#include <cctype>
#include <cstdint>
#include <future>
#include <iomanip>
#include <functional>
#include <iostream>
#include <limits>
#include <map>
#include <memory>
#include <numeric>
#include <optional>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <thread>
#include <tuple>
#include <utility>
#include <variant>
#include <vector>

#include <Eigen/Core>

#include <directional/core/CartesianField.h>
#include <directional/core/TriMesh.h>
#include <directional/authority/FieldTransportAtlas.h>
#include <directional/diagnostics/RemeshDiagnostics.h>
#include <directional/fields/CrossFieldTransfer.h>
#include <directional/fields/CrossField.h>
#include <directional/fields/FieldMatching.h>
#include <directional/geometry/AdaptiveFeatureMap.h>
#include <directional/geometry/AdaptiveTargetSize.h>
#include <directional/geometry/FlowRepStrands.h>
#include <directional/geometry/GlobalTopologyPlan.h>
#include <directional/geometry/GlobalConformityBaseline.h>
#include <directional/geometry/SurfaceCutGraph.h>
#include <directional/geometry/PatchDescriptor.h>
#include <directional/geometry/PureQuadCompletion.h>
#include <directional/geometry/ReliefTopology.h>
#include <directional/geometry/SurfaceArrangement.h>
#include <directional/geometry/SurfaceCellTracing.h>
#include <directional/geometry/SourceChartTransitions.h>
#include <directional/geometry/SurfaceComplexSimplification.h>
#include <directional/geometry/SurfaceMeshOptimizer.h>
#include <directional/geometry/SurfaceOptimizationRailConstraints.h>
#include <directional/geometry/BoundedMeshPreconditioner.h>
#include <directional/validation/SourceAuthoritativeMeshValidator.h>
#include <directional/geometry/MeshComponents.h>
#include <directional/geometry/SurfacePoint.h>
#include <directional/fields/PCFaceTangentBundle.h>
#include <directional/integration/Integrate.h>
#include <directional/integration/IntegrationData.h>
#include <directional/integration/IntegrationSolveStrategy.h>
#include <directional/integration/SetupIntegration.h>
#include <directional/meshing/Mesher.h>
#include <directional/meshing/MesherData.h>
#include <directional/meshing/SetupMesher.h>
#include <directional/util/Progress.h>
#include <directional/util/DiagnosticSink.h>

/**
 * @file RemeshPipeline.h
 * @brief High-level remeshing pipeline API.
 *
 * Exposes convenience functions that convert mesh vertices, faces, and cross-field directions into a remeshed output by running tangent-bundle construction, matching, combing, integration, and meshing.
 */

namespace directional::authority {
struct StrictCrossFieldImport;
}

namespace directional::pipeline {

enum class RemeshBackend {
  LegacyInteger,
  Legacy = LegacyInteger,
  SurfaceCells
};

enum class SurfaceCellFallbackPolicy {
  Fail,
  ReturnInputMesh,
  ReturnQuadDominant [[deprecated("Use ReturnInputMesh.")]] = ReturnInputMesh,
  TryLegacy [[deprecated(
      "Legacy integration fallback is disabled; use Fail.")]] = Fail
};

enum class SurfaceCellFailureCode {
  None,
  InputConditioningRejected,
  InvalidFieldDimensions,
  MissingMatching,
  MissingSingularities,
  InvalidFieldTransportAtlas,
  MissingConfidence,
  UncoveredFaces,
  UnsupportedInput,
  InvalidClassifierOptions,
  InvalidRailTopology,
  EmptyFlowRepNetwork,
  MissingFlowRepCoverageEvidence,
  MissingFlowRepCycleEvidence,
  InvalidFlowRepCoverageEvidence,
  InvalidFlowRepCycleEvidence,
  InvalidFlowRepArcIdentity,
  IncompleteFlowRepProvenance,
  IncompleteFlowRepCycleCoverage,
  FlowRepMandatoryRailLoss,
  InjectedStageFailure,
  NotProductionReady,
  ExactCrossFieldRefused,
  ExactCrossFieldDisagreement
};

std::string remesh_backend_name(const RemeshBackend backend);

std::string
surface_cell_fallback_policy_name(const SurfaceCellFallbackPolicy policy);

std::string
surface_cell_failure_code_name(const SurfaceCellFailureCode code);

SurfaceCellFailureCode surface_cell_failure_from_flow_rep(
    const geometry::FlowRepSelectionFailureCode code);

std::string normalize_option_token(std::string value);

RemeshBackend parse_remesh_backend(const std::string &value);

SurfaceCellFallbackPolicy
parse_surface_cell_fallback_policy(const std::string &value);

struct SurfaceCellOptions {
  bool enabled = false;
  bool strictValidation = true;
  bool requireMatching = true;
  bool requireSingularities = true;
  bool preserveDebugArtifacts = false;
  /// Retain heavyweight trace, arrangement, simplification, and completion
  /// geometry in SurfaceCellPipelineContext. Disabled by default so production
  /// callers receive scalar diagnostics and lineage without retaining every
  /// consumed stage payload simultaneously.
  bool retainIntermediateGeometry = false;
  /// Proof-fixture mode: skip source-grid recovery when completion returns
  /// only adjacent source-triangle pair boundaries. Completion output that is
  /// only pair boundaries is never accepted as a production remesh; the
  /// authoritative phase front's own output is not subject to that rejection.
  /// With recovery skipped, completion pair-boundary output is refused at the
  /// completion gate, so this option exposes that refusal path directly for
  /// tests and diagnostics.
  bool rejectPairedSourceTriangleBoundaryOutput = false;
  /// Prefer a uniquely identifiable field-aligned source-cell layout when it
  /// is available. Candidate source-triangle pairs identify cells only; each
  /// accepted cell is refined into four new quads using source-edge midpoints
  /// and a source-surface center. Ambiguous or incomplete source-cell matching
  /// leaves general patch completion authoritative.
  bool allowSourceGridRecovery = false;
  /// Maximum factor by which the topology-constrained source-grid recovery
  /// may relax the requested final edge size. Recovery has fixed connectivity;
  /// requests outside this bound remain visible as validation failures.
  double maxSourceGridRecoveryTargetRelaxation = 2.0;
  /// A3 schedules each source-boundary rail as chains, stopped at boundary
  /// field corners and annulus rim vertices, and the uniform producer declines
  /// every planned region. Off: one span per arc. Off by default until the
  /// production switch is accepted.
  bool chainRimSchedules = false;
  bool useSkeletonHints = false;
  /// Diagnostic only (E02-T28): the optimizer timing observation is recorded
  /// and never changes the validation verdict or the backend result.
  bool enforceOptimizerTimeGate = false;
  double maxOptimizerTimeRatio = 0.25;
  int optimizerMaxIterations = 32;
  int optimizerMaxLineSearchTrials = 24;
  SurfaceCellFallbackPolicy fallbackPolicy = SurfaceCellFallbackPolicy::Fail;
  /// Set by the bounded retry only. The exact path runs first; when it ends in a
  /// typed refusal the pipeline runs once more with this set, which uses the binary64
  /// producers that stood before the exact replacements. Callers leave it false.
  bool boundedNumericRetry = false;
  /// Test hook: fail after this stage index (0 feature .. 10 validation). On the region
  /// quad chain route, stages 3 to 7 (tracing to simplification) do not run, so their
  /// index never fires there.
  int injectFailureAfterStage = -1;
  /// Optional component-local injection target used by deterministic
  /// component-execution tests. -1 applies the injection to every component.
  int injectFailureComponentIndex = -1;
  double geometricTolerance = 1.0e-9;
  geometry::AdaptiveFeatureMapOptions featureMap;
  geometry::AdaptiveTargetSizeOptions targetSize;
  geometry::LocalThicknessOptions thickness;
  geometry::ReliefOptions relief;
  geometry::ReliefRootSelectionOptions reliefRoots;
  /// Scale-invariant local-sheet classifier policy. Invalid numeric ranges
  /// fail at source classification rather than silently changing charts.
  geometry::SourceSurfaceClassifierOptions sourceClassifier;
};

/**
 * @brief User-tunable parameters for the high-level remeshing pipeline.
 */
struct RemeshOptions {
  /// Target edge-length ratio passed to integration/meshing.
  double lengthRatio = 0.02;

  /// Whether integration should enforce integral seamlessness.
  bool integralSeamless = true;

  /// Whether seam values should be rounded during integration.
  bool roundSeams = false;

  /// Enables shared adaptive feature-map behavior for feature-aware consumers.
  bool featureAlign = false;

  /// Emits per-stage timing logs when true.
  bool verbose = false;

  /// Normalizes supplied direction vectors after tangent projection.
  bool normalizeDirections = true;

  /// Enables the experimental TriFlow-style generated-DCEL simplification pass.
  bool useTriFlowDcelSimplification = false;

  /// Enables the Phase 04 function-skeleton edit plan for safe mesher cleanup.
  bool useFunctionSkeletonCleanup = true;

  /// Enables Phase 05 local patch prevalidation before low-valence mutation.
  bool useLocalPatchPrevalidation = true;

  /// Enables Phase 06 local patch quadrangulation fallback. Disabled by
  /// default until non-trigger overhead and reinsertion behavior are stable.
  bool useLocalPatchQuadrangulationFallback = false;

  /// Enables Phase 07 bounded input triangle-mesh preconditioning.
  bool preconditionInputMesh = false;

  /// Target/preferred face-count ratio for input preconditioning.
  double preconditionTargetFaceRatio = 1.0;

  /// Maximum allowed face-count ratio for input preconditioning.
  double preconditionMaxFaceRatio = 1.05;

  /// Minimum allowed face-count ratio for input preconditioning.
  double preconditionMinFaceRatio = 0.95;

  /// Dihedral angle threshold for protected feature edges.
  double preconditionSharpAngleDegrees = 45.0;

  /// Shared adaptive feature-map options for Phase 11 feature consumers.
  geometry::AdaptiveFeatureMapOptions featureMap;

  /// Enables Phase 08 component-level parallel remeshing. Disabled by default.
  bool parallelizeComponents = false;

  /// Maximum component worker tasks. 0 selects hardware concurrency.
  int maxComponentThreads = 0;

  /// Internal absolute target length override used for component remeshing.
  double absoluteTargetLength = -1.0;

  /// Selects the remeshing backend. SurfaceCells is explicit experimental.
  RemeshBackend backend = RemeshBackend::LegacyInteger;

  /// Set by a caller whose vertices came from decimal text converted to binary64.
  /// The SurfaceCells certificate records the conversion. The LegacyInteger route
  /// keeps no certificate, so it records nothing (owned by E09 and E10).
  bool decimalTextImportedToBinary64 = false;

  /// Options for the default-off surface-cell backend scaffold.
  SurfaceCellOptions surfaceCells;

  /// Integration KKT solve strategy. DirectOnly remains the default reference.
  IntegrationSolveStrategy integrationSolveStrategy =
      IntegrationSolveStrategy::DirectOnly;

  /// Controls for the adaptive integration solve strategy.
  AdaptiveIntegrationOptions adaptiveIntegration;

  /// Controls mixed-integer rounding batch selection.
  IntegerBatchOptions integerBatching;

  /// Controls diagnostic/experimental integer transition basis reduction.
  IntegerTransitionBasisOptions integerTransitionBasis;

  /// Enables Phase 09 targeted parametrization stiffening. Disabled by default
  /// until benchmark gates justify making it default-on.
  bool useTargetedParametrizationStiffening = false;

  /// Controls the default-off targeted parametrization stiffening pass.
  TargetedStiffeningOptions targetedStiffening;

  /// Stops after field integration and returns integration diagnostics only.
  bool stopAfterIntegration = false;

  /// Skips QR constraint rank reduction for explicit benchmark probes.
  bool skipConstraintRankReduction = false;

  /// Optional progress callback invoked by remeshing stages.
  ProgressCallback progress;

  /// Optional benchmark hook invoked after setup_mesher prepares MesherData.
  std::function<void(const MesherData &)> mesherDataCallback;

  /// Receives this run's diagnostics instead of the process-wide sink. An empty
  /// sink keeps the process-wide sink. Every thread that does the run's work
  /// routes its diagnostic text here, so concurrent runs with different sinks
  /// each receive only their own text. The sink must not call the library.
  DiagnosticSink diagnosticSink;
};

class SurfaceOccurrenceComplex;
class SurfaceQuotientProduct;
class SourceAttachedGeometryProduct;

struct SurfaceCellContextProductDebug {
  std::string name;
  std::string type;
  std::uint64_t structuralHash = 0U;
  std::size_t elementCount = 0U;
  bool available = false;
  /// Canonical cross-platform digest (pipeline/StageDigest.h), absent when the
  /// product is not in the comparable set.
  std::optional<std::uint64_t> semanticDigest;
};

/**
 * @brief Diagnostic-only snapshots of stage products.
 *
 * These copies are one-way observation payloads. Production consumers must
 * use the declared stage products instead of reading these snapshots back as
 * semantic authority.
 */
struct SurfaceCellDiagnosticProductSnapshots {
  fields::CrossFieldResult crossField;
  bool hasCrossField = false;
  /// Strict import product of a cross field: exact representatives, records and their provenance.
  std::shared_ptr<const authority::StrictCrossFieldImport> crossFieldImport;

  std::optional<authority::FieldTransportAtlas> fieldTransportAtlas;
  std::optional<authority::FieldAtlasBuildError> fieldTransportAtlasError;
  std::optional<geometry::FieldAlignedCurveNetwork> fieldAlignedCurveNetwork;
  std::optional<geometry::SurfaceCutGraph> surfaceCutGraph;
  std::optional<geometry::GlobalTopologyPlan> globalTopologyPlan;
  std::optional<geometry::GlobalConformityBaselinePlan> globalConformityBaseline;
  /// The rail facts the baseline reads its corners with, on every path.
  std::optional<geometry::RailCornerFacts> railCorners;

  std::vector<geometry::SurfaceCellRail> authoritativeRails;
  bool hasAuthoritativeRails = false;

  geometry::SourceSurfaceLabels sourceSurfaceLabels;
  bool hasSourceSurfaceLabels = false;
  std::optional<geometry::SourceTopologyRegions> sourceTopologyRegions;

  geometry::SurfaceCellNetwork traceNetwork;
  std::vector<geometry::FlowRepArc> flowRepArcs;
  geometry::FlowRepSparseNetwork flowRepNetwork;
  std::vector<geometry::SurfaceArrangementArc> embeddedArrangementArcs;
  geometry::SurfaceCellComplex arrangement;

  std::vector<geometry::PureQuadMesh> completedPatches;
  geometry::PureQuadOutputLineageValidation outputLineageValidation;

  bool sourceGridRecoveryUsed = false;
  Eigen::VectorXd sourceGridRecoveryTargetSize;
  bool hasSourceGridRecoveryTargetSize = false;
  bool sourceGridRecoveryTargetSizeRelaxed = false;
  double sourceGridRecoveryTargetSizeMaxRelaxationRatio = 1.0;

  geometry::SurfaceOptimizationResult optimizationResult;
  bool hasOptimizationResult = false;
  geometry::SurfaceFinalValidationReport validationResult;
  bool hasValidationResult = false;

  // A5-A7 products of the phase-front materialization, including those
  // completed before a later stage rejected. Retained only when intermediate
  // geometry is retained; immutable copies, never read back.
  std::shared_ptr<const SurfaceOccurrenceComplex> occurrenceComplex;
  std::shared_ptr<const SurfaceQuotientProduct> quotientProduct;
  std::shared_ptr<const SourceAttachedGeometryProduct> sourceAttachedGeometry;
};

/**
 * @brief Diagnostic-only surface-cell observation context.
 *
 * This type must not carry semantic stage authority. Product-shaped members
 * are snapshots for diagnostics, retention, and benchmark observation only.
 */
struct SurfaceCellPipelineContext {
  SurfaceCellDiagnosticProductSnapshots productSnapshots;

  TriMesh sourceMesh;
  bool hasSourceMesh = false;

  bool crossFieldHasMatching = false;
  bool crossFieldHasSingularities = false;

  geometry::AdaptiveFeatureMap featureMap;
  bool hasFeatureMap = false;



  geometry::AdaptiveTargetSizeResult metricField;
  bool hasMetricField = false;

  geometry::ReliefTopologyResult reliefResult;
  bool hasReliefResult = false;

  geometry::ReliefRootSelectionResult reliefRootSelection;
  bool hasReliefRootSelection = false;
  std::set<authority::SourceEdgeTopologyKey> reliefBarrierEdges;
  bool hasReliefBarrierEdges = false;



  bool hasTraceNetwork = false;
  /// Diagnostic proof of the production A2a cutover; semantic authority lives
  /// in the declared FieldAlignedCurveNetwork product, never these booleans.
  bool fieldAlignedNetworkAuthorityUsed = false;
  bool rawSingularityProjectionUsed = false;
  std::uint64_t tracingCurrentOwnedBytes = 0U;
  std::uint64_t tracingPeakOwnedBytes = 0U;
  bool traceStorageReleasedAfterFlowRep = false;

  bool flowRepEndpointCompletionAttempted = false;
  int flowRepOpenEndpointsBeforeCompletion = 0;
  int flowRepResolvedEndpoints = 0;
  int flowRepUnresolvedEndpoints = 0;
  int flowRepUnresolvedRequiredEndpoints = 0;
  int flowRepEndpointCompletionAddedArcs = 0;
  std::array<int, 9> flowRepEndpointTerminationCounts{};
  std::vector<geometry::FlowRepEndpointCompletionDiagnostic>
      flowRepEndpointDiagnostics;
  std::string flowRepEndpointCompletionFailure;
  bool hasFlowRepNetwork = false;
  std::uint64_t flowRepCurrentOwnedBytes = 0U;
  std::uint64_t flowRepPeakOwnedBytes = 0U;
  bool flowRepSelectionStorageReleasedAfterSelection = false;

  bool hasEmbeddedArrangementArcs = false;

  bool hasArrangement = false;
  std::uint64_t arrangementCurrentOwnedBytes = 0U;
  std::uint64_t arrangementPeakOwnedBytes = 0U;
  bool embeddedArrangementStorageReleasedAfterArrangement = false;
  std::uint64_t tracingLogicalPayloadBytes = 0U;
  std::uint64_t tracingRetainedCapacityBytes = 0U;
  std::uint64_t flowRepLogicalPayloadBytes = 0U;
  std::uint64_t flowRepRetainedCapacityBytes = 0U;
  std::uint64_t arrangementLogicalPayloadBytes = 0U;
  std::uint64_t arrangementRetainedCapacityBytes = 0U;
  std::uint64_t simplificationLogicalPayloadBytes = 0U;
  std::uint64_t simplificationRetainedCapacityBytes = 0U;
  std::uint64_t completionLogicalPayloadBytes = 0U;
  std::uint64_t completionRetainedCapacityBytes = 0U;
  std::uint64_t estimatedPeakSimultaneousOwnedBytes = 0U;
  std::vector<SurfaceCellMemoryOwnershipEvent> memoryOwnershipTimeline;

  geometry::SurfaceCellComplex simplifiedComplex;
  bool hasSimplifiedComplex = false;
  int simplificationCandidateCount = 0;
  int simplificationTopologyHealingCandidateCount = 0;
  int simplificationCommitted = 0;
  int simplificationRejected = 0;
  int simplificationGeneratedCandidates = 0;
  int simplificationDeduplicatedCandidates = 0;
  int simplificationInvalidatedCandidates = 0;
  int simplificationStaleGenerationCandidates = 0;
  int simplificationFrontierGenerations = 0;
  int simplificationPeakLiveCandidates = 0;
  double simplificationEvaluatedCandidates = 0.0;
  std::vector<geometry::SurfaceSimplificationCandidate>
      simplificationTopologyHealingCandidates;
  std::vector<geometry::SurfaceSimplificationTransaction>
      simplificationTransactions;
  bool hasSimplificationDiagnostics = false;
  std::uint64_t simplificationCurrentOwnedBytes = 0U;
  std::uint64_t simplificationPeakOwnedBytes = 0U;
  int maxSimultaneousLiveLargeStructures = 0;

  geometry::SurfaceCellComplex completionComplex;
  bool hasCompletionComplex = false;
  int completionOddCellsBeforeRepair = 0;
  int completionOddCellsAfterRepair = 0;
  int completionParitySplitEdges = 0;
  int completionParityHardFeatureSplits = 0;
  int completionParityAlternativeCandidateBudget = 0;
  int completionParityAlternativeCandidatesAttempted = 0;
  int completionParityAlternativeVisitedStates = 0;
  int completionParityAlternativeSelectedExclusion = -1;
  std::uint64_t completionParityAlternativeStateSequenceHash = 0U;
  geometry::SurfaceCellParityAlternativeDisposition
      completionParityAlternativeDisposition =
          geometry::SurfaceCellParityAlternativeDisposition::None;
  int completionSideInfeasibleBeforeRepair = 0;
  int completionSideInfeasibleAfterRepair = 0;
  int completionSideInitialEquationDefect = 0;
  int completionSideFinalEquationDefect = 0;
  int completionSidePropagationPasses = 0;
  int completionSideAttemptedInsertions = 0;
  int completionSideInsertedVertices = 0;
  int completionSideSplitEdges = 0;
  int completionSideHardFeatureSplits = 0;
  bool completionSideRollbackEquivalent = false;
  std::uint64_t completionSideRollbackIdentityHashBefore = 0U;
  std::uint64_t completionSideRollbackIdentityHashAfter = 0U;
  std::uint64_t completionSideRollbackUndoOwnedBytes = 0U;
  int completionAttemptedPatches = 0;
  int completionFailedPatches = 0;
  int completionOwnershipRepairAttempts = 0;
  int completionTemplateInitialConflictCount = 0;
  int completionTemplateFinalConflictCount = 0;
  int completionTemplateConflictComponentCount = 0;
  int completionTemplateChangedPatchCount = 0;
  int completionTemplateAssemblyPasses = 0;
  int completionOwnershipStructuralRepairAttempts = 0;
  int completionOwnershipInsertedBoundaryVertices = 0;
  int completionOwnershipStructuralCandidateBudget = 0;
  int completionOwnershipStructuralCandidatesConsumed = 0;
  int completionOwnershipVisitedStateCount = 0;
  int completionOwnershipFullRecomputationPasses = 0;
  int completionOwnershipIncrementalRecomputationPasses = 0;
  int completionOwnershipPreConflictCount = 0;
  int completionOwnershipPostConflictCount = 0;
  int completionOwnershipRetainedConflictCount = 0;
  int completionOwnershipRemovedConflictCount = 0;
  int completionOwnershipIntroducedConflictCount = 0;
  int completionOwnershipConflictComponentCount = 0;
  int completionOwnershipIndependentComponentCount = 0;
  int completionOwnershipReusedPatchCompletions = 0;
  int completionOwnershipRecomputedPatchCompletions = 0;
  int completionOwnershipProductCacheHashMisses = 0;
  int completionOwnershipProductCacheExactMismatches = 0;
  std::uint64_t completionOwnershipPreConflictInventoryHash = 0U;
  std::uint64_t completionOwnershipPostConflictInventoryHash = 0U;
  std::uint64_t completionOwnershipConflictFrontierOwnedBytes = 0U;
  std::uint64_t completionOwnershipProductCacheOwnedBytes = 0U;
  int completionOwnershipCurrentLiveCandidateComplexes = 0;
  int completionOwnershipPeakLiveCandidateComplexes = 0;
  int completionOwnershipLastCandidateHalfedge = -1;
  std::vector<int> completionOwnershipLastCandidateHalfedges;
  std::vector<int> completionOwnershipLastAffectedPatches;
  int completionOwnershipRouteCandidateCount = 0;
  std::uint64_t completionOwnershipRollbackOwnedBytes = 0U;
  std::uint64_t completionOwnershipCandidateOwnedBytes = 0U;
  std::uint64_t completionOwnershipDescriptorOwnedBytes = 0U;
  std::uint64_t completionOwnershipCompletedPatchOwnedBytes = 0U;
  std::uint64_t completionOwnershipAssemblyOwnedBytes = 0U;
  std::uint64_t completionOwnershipCurrentStructuralOwnedBytes = 0U;
  std::uint64_t completionOwnershipPeakStructuralOwnedBytes = 0U;
  geometry::SurfaceCellStructuralRepairExhaustionReason
      completionOwnershipStructuralExhaustionReason =
          geometry::SurfaceCellStructuralRepairExhaustionReason::None;
  std::vector<geometry::SurfaceCellOwnershipRepairAttempt>
      completionOwnershipRepairLog;
  geometry::PureQuadCompletionOwnershipRejection
      firstCompletionOwnershipRejection;
  geometry::PureQuadEmbeddingFailure firstCompletionEmbeddingFailure;
  std::string completionFailure;
  geometry::SurfaceCellDomainIdentityAudit completionDomainIdentityAudit;
  bool hasCompletionDomainIdentityAudit = false;
  geometry::SurfaceCellReplacementScopeFailure completionParityScopeFailure;
  bool hasCompletionParityScopeFailure = false;
  std::vector<geometry::PatchCompletionReuseMismatch>
      completionOwnershipProductCacheMismatchVector;

  std::vector<geometry::PatchDescriptor> patchDescriptors;
  std::vector<int> completionUnresolvedSingularVertices;
  bool hasPatchDescriptors = false;

  Eigen::MatrixXd completedVertices;
  Eigen::MatrixXi completedQuads;
  std::vector<geometry::SurfacePoint> completedProvenance;
  std::vector<geometry::PureQuadVertexLineage> completedVertexLineage;
  std::vector<geometry::PureQuadFaceLineage> completedQuadLineage;
  bool hasCompletedPatches = false;



  // Final disconnected-aggregate source-authoritative oracle evidence is
  // independent of whether every component published a legacy aggregate
  // validation report. This distinguishes "oracle ran and passed" from
  // "oracle result unavailable" without fabricating incomplete aggregate
  // quality metrics.
  validation::SourceAuthoritativeMeshValidationResult
      finalSourceAuthorityValidationResult;
  bool hasFinalSourceAuthorityValidationResult = false;
  bool componentValidationReportsComplete = false;

  std::vector<SurfaceCellContextProductDebug> debugProducts;
};
/**
 * @brief Closed semantic payload produced by the remeshing pipeline.
 */
struct RemeshProduct {
  /// Generated output vertex positions.
  Eigen::MatrixXd vertices;

  /// Degree/valence metadata for generated vertices.
  Eigen::VectorXi degrees;

  /// Generated output faces.
  Eigen::MatrixXi faces;

  /// Vertices of the cut source mesh used for integration.
  Eigen::MatrixXd cutVertices;

  /// Faces of the cut source mesh used for integration.
  Eigen::MatrixXi cutFaces;

  /// Integrated N-function values on the cut mesh.
  Eigen::MatrixXd cutFunctions;

  /// Integrated N-function values at cut-mesh corners.
  Eigen::MatrixXd cutCornerFunctions;

  /// Source-surface provenance for generated output vertices.
  std::vector<directional::geometry::SurfacePoint> outputVertexProvenance;
  std::vector<directional::geometry::PureQuadVertexLineage> outputVertexLineage;
  std::vector<directional::geometry::PureQuadFaceLineage> outputQuadLineage;

  /// Ordered #F-by-12 cross field consumed by integration.
  Eigen::MatrixXd rawCrossField;

  /// Principal rotational matching across source-mesh edges.
  Eigen::VectorXi crossFieldMatching;

  /// Parallel-transport deviation across source-mesh edges.
  Eigen::VectorXd crossFieldEffort;

  /// Source-mesh local cycles containing cross-field singularities.
  Eigen::VectorXi crossFieldSingularCycles;

  /// Integer singularity numerators; actual indices are divided by four.
  Eigen::VectorXi crossFieldSingularIndices;
};

enum class RemeshProductKind {
  Meshed,
  IntegrationOnly,
  InputMeshFallback
};

struct RemeshPublishedProduct {
  RemeshProduct output;
  RemeshProductKind kind = RemeshProductKind::Meshed;
  bool crossFieldAccepted = false;
};

enum class RemeshFailureKind {
  None,
  SurfaceCellRejected,
  MesherRejected,
  ComponentRejected,
  Exception,
  InputRejected
};

struct RemeshFailure {
  RemeshFailureKind kind = RemeshFailureKind::None;
  SurfaceCellFailureCode surfaceCellFailure = SurfaceCellFailureCode::None;
  std::string stage;
  bool crossFieldAccepted = false;
};

/**
 * @brief Closed remeshing outcome plus diagnostic-only observation channels.
 */
class RemeshResult {
public:
  using Product = RemeshPublishedProduct;
  using Failure = RemeshFailure;
  using Outcome =
      geometry::ProducerOutcome<Product, Failure>;

  RemeshResult() = default;
  RemeshResult(const RemeshResult &) = default;
  RemeshResult(RemeshResult &&) noexcept = default;
  RemeshResult &operator=(const RemeshResult &) = default;
  RemeshResult &operator=(RemeshResult &&) noexcept = default;

  [[nodiscard]] static RemeshResult produced(
      RemeshProduct output, RemeshProductKind kind, bool crossFieldAccepted,
      SurfaceCellPipelineContext diagnosticsContext = {},
      directional::RemeshDiagnostics diagnostics = {}) {
    if (kind != RemeshProductKind::IntegrationOnly &&
        (output.vertices.rows() == 0 || output.faces.rows() == 0)) {
      throw std::invalid_argument(
          "Produced remesh outcome requires a nonempty output mesh.");
    }
    Product product;
    product.output = std::move(output);
    product.kind = kind;
    product.crossFieldAccepted = crossFieldAccepted;
    return RemeshResult(
        Outcome{geometry::Produced<Product>{
            std::move(product)}},
        std::move(diagnosticsContext), std::move(diagnostics));
  }

  [[nodiscard]] static RemeshResult rejected(
      Failure failure, SurfaceCellPipelineContext diagnosticsContext = {},
      directional::RemeshDiagnostics diagnostics = {}) {
    if (failure.kind == RemeshFailureKind::None) {
      throw std::invalid_argument(
          "Rejected remesh outcome requires a typed failure.");
    }
    return RemeshResult(
        Outcome{geometry::Rejected<Failure>{
            std::move(failure)}},
        std::move(diagnosticsContext), std::move(diagnostics));
  }

  [[nodiscard]] bool is_produced() const noexcept {
    return std::holds_alternative<
        geometry::Produced<Product>>(outcome_);
  }
  [[nodiscard]] bool is_rejected() const noexcept {
    return std::holds_alternative<
        geometry::Rejected<Failure>>(outcome_);
  }
  [[nodiscard]] bool is_not_applicable() const noexcept {
    return std::holds_alternative<
        geometry::NotApplicable>(outcome_);
  }
  [[nodiscard]] Product *produced_product() noexcept {
    auto *produced = std::get_if<
        geometry::Produced<Product>>(&outcome_);
    return produced == nullptr ? nullptr : &produced->product;
  }
  [[nodiscard]] const Product *produced_product() const noexcept {
    const auto *produced = std::get_if<
        geometry::Produced<Product>>(&outcome_);
    return produced == nullptr ? nullptr : &produced->product;
  }
  [[nodiscard]] RemeshProduct &product() & {
    return std::get<
               geometry::Produced<Product>>(
               outcome_)
        .product.output;
  }
  [[nodiscard]] const RemeshProduct &product() const & {
    return std::get<
               geometry::Produced<Product>>(
               outcome_)
        .product.output;
  }
  [[nodiscard]] const Failure *rejection() const noexcept {
    const auto *rejected = std::get_if<
        geometry::Rejected<Failure>>(&outcome_);
    return rejected == nullptr ? nullptr : &rejected->failure;
  }
  [[nodiscard]] bool cross_field_accepted() const noexcept {
    if (const Product *product = produced_product()) {
      return product->crossFieldAccepted;
    }
    if (const Failure *failure = rejection()) {
      return failure->crossFieldAccepted;
    }
    return false;
  }
  [[nodiscard]] const Outcome &outcome() const & noexcept { return outcome_; }
  [[nodiscard]] Outcome &&outcome() && noexcept { return std::move(outcome_); }

  /// Diagnostic-only surface-cell snapshots and counters.
  SurfaceCellPipelineContext surfaceCellContext;

  /// Runtime diagnostics and timing measurements.
  directional::RemeshDiagnostics diagnostics;

private:
  RemeshResult(Outcome outcome, SurfaceCellPipelineContext diagnosticsContext,
               directional::RemeshDiagnostics diagnosticsValue)
      : surfaceCellContext(std::move(diagnosticsContext)),
        diagnostics(std::move(diagnosticsValue)), outcome_(std::move(outcome)) {}

  Outcome outcome_;
};

enum class SurfaceOccurrenceRelationKind : std::uint8_t {
  OrdinaryFront = 0,
  HardRail = 1,
  Periodic = 2,
  SingularityPort = 3,
};

struct SurfaceOccurrenceRelationId {
  SurfaceOccurrenceRelationId(
      SurfaceOccurrenceRelationKind relationKind,
      authority::OccurrenceId firstEndpoint,
      authority::OccurrenceId secondEndpoint,
      std::optional<authority::HardRailId> rail = std::nullopt,
      std::optional<authority::PeriodicRelationId> periodic = std::nullopt)
      : kind(relationKind), first(firstEndpoint), second(secondEndpoint),
        hardRail(rail), periodicRelation(periodic) {}

  SurfaceOccurrenceRelationKind kind =
      SurfaceOccurrenceRelationKind::OrdinaryFront;
  authority::OccurrenceId first;
  authority::OccurrenceId second;
  std::optional<authority::HardRailId> hardRail;
  std::optional<authority::PeriodicRelationId> periodicRelation;

  auto operator<=>(const SurfaceOccurrenceRelationId &) const = default;
};

struct CornerWedgeFaceBinding {
  authority::SourceFaceTopologyKey face;
  authority::IsolationSheetId sheet;
  geometry::SourceProjectionChart chart;

  auto operator<=>(const CornerWedgeFaceBinding &) const = default;
};

struct CornerPlacementProvenance {
  authority::SourceFaceTopologyKey selectedFace;
  geometry::LocalLatticeState lattice;
};

struct SurfaceOccurrenceSideSpan {
  authority::SourceSupport support;
  CornerWedgeFaceBinding interiorBinding;
  std::optional<authority::SourceEdgeTopologyKey> collinearEdge;
  std::vector<geometry::CornerWedgeIsolationTransition> isolationTransitions;

  auto operator<=>(const SurfaceOccurrenceSideSpan &) const = default;
};

struct SurfaceOccurrenceDirectedSideAuthority {
  std::vector<SurfaceOccurrenceSideSpan> spans;
  std::vector<geometry::CornerWedgeIsolationTransition> isolationEvidence;

  auto operator<=>(const SurfaceOccurrenceDirectedSideAuthority &) const =
      default;
};

struct SurfaceOccurrence {
  SurfaceOccurrence(authority::OccurrenceId occurrenceId,
                    geometry::SurfacePoint sourcePoint,
                    authority::SourceSupport sourceSupport,
                    geometry::SourceChartComponentIdentity componentIdentity,
                    authority::TopologyRegionId region,
                    std::vector<authority::IsolationSheetId> wedgeSheets,
                    std::vector<CornerWedgeFaceBinding> wedgeBindings,
                    CornerPlacementProvenance placementProvenance,
                    std::vector<geometry::CornerWedgeIsolationTransition>
                        wedgeIsolation)
      : id(occurrenceId), point(std::move(sourcePoint)),
        support(std::move(sourceSupport)),
        chartComponent(std::move(componentIdentity)), topologyRegion(region),
        cornerWedgeSheets(std::move(wedgeSheets)),
        cornerWedgeBindings(std::move(wedgeBindings)),
        placement(std::move(placementProvenance)),
        cornerWedgeIsolation(std::move(wedgeIsolation)) {}

  authority::OccurrenceId id;
  geometry::SurfacePoint point;
  authority::SourceSupport support;
  geometry::SourceChartComponentIdentity chartComponent;
  authority::TopologyRegionId topologyRegion;
  std::vector<authority::IsolationSheetId> cornerWedgeSheets;
  std::vector<CornerWedgeFaceBinding> cornerWedgeBindings;
  CornerPlacementProvenance placement;
  std::vector<geometry::CornerWedgeIsolationTransition> cornerWedgeIsolation;
};

struct SurfaceOccurrenceCell {
  SurfaceOccurrenceCell(
      authority::CellId cellId,
      std::array<authority::OccurrenceId, 4> cornerOccurrenceIds,
      std::array<std::pair<authority::OccurrenceId, authority::OccurrenceId>, 4>
          sideCycle,
      std::array<SurfaceOccurrenceDirectedSideAuthority, 4> sideAuthority = {})
      : id(cellId), cornerOccurrences(std::move(cornerOccurrenceIds)),
        directedSides(std::move(sideCycle)),
        directedSideAuthority(std::move(sideAuthority)) {}

  authority::CellId id;
  std::array<authority::OccurrenceId, 4> cornerOccurrences;
  std::array<std::pair<authority::OccurrenceId, authority::OccurrenceId>, 4>
      directedSides;
  std::array<SurfaceOccurrenceDirectedSideAuthority, 4> directedSideAuthority;
};

struct SurfaceOccurrenceEndpointFaceGaugeAuthority {
  authority::SourceFaceTopologyKey face;
  authority::QuarterTurn localFaceBranchRotation;

  auto operator<=>(const SurfaceOccurrenceEndpointFaceGaugeAuthority &) const =
      default;
};

struct SurfaceOccurrenceRelationEvidence {
  std::optional<authority::GridAutomorphism> canonicalTransport;
  std::optional<authority::GridAutomorphism> canonicalRelationValue;
  geometry::PureQuadEquivalenceProvenance equivalence;
  std::optional<geometry::SelectedRelationStep> canonicalSelectedStep;
  std::optional<SurfaceOccurrenceSideSpan> firstEndpointSpan;
  std::optional<SurfaceOccurrenceSideSpan> secondEndpointSpan;
  std::vector<geometry::CornerWedgeIsolationTransition>
      firstSideIsolationEvidence;
  std::vector<geometry::CornerWedgeIsolationTransition>
      secondSideIsolationEvidence;
  std::optional<SurfaceOccurrenceEndpointFaceGaugeAuthority>
      firstEndpointFaceGauge;
  std::optional<SurfaceOccurrenceEndpointFaceGaugeAuthority>
      secondEndpointFaceGauge;
  std::optional<geometry::SurfaceIsolationSeamTransportCertificate>
      isolationSeamTransportCertificate;
};

struct SurfaceOccurrenceRelation {
  SurfaceOccurrenceRelation(
      SurfaceOccurrenceRelationId relationId,
      authority::OccurrenceId firstEndpoint,
      authority::OccurrenceId secondEndpoint, int firstEdge, int secondEdge,
      SurfaceOccurrenceRelationEvidence relationEvidence = {})
      : id(std::move(relationId)), firstOccurrence(firstEndpoint),
        secondOccurrence(secondEndpoint), firstFrontEdge(firstEdge),
        secondFrontEdge(secondEdge), evidence(std::move(relationEvidence)) {}

  SurfaceOccurrenceRelationId id;
  authority::OccurrenceId firstOccurrence;
  authority::OccurrenceId secondOccurrence;
  int firstFrontEdge = -1;  // representation projection only
  int secondFrontEdge = -1; // representation projection only
  SurfaceOccurrenceRelationEvidence evidence;
};

struct OccurrenceComplexCertificate {
  std::size_t cellCount = 0U;
  std::size_t occurrenceCount = 0U;
  std::size_t directedSideCount = 0U;
  std::size_t ownedRelationCount = 0U;
  std::size_t validatedIsolationCertificateCount = 0U;
  bool exactCellOwnership = false;
  bool exactCornerOwnership = false;
  bool exactDirectedSideCycles = false;
  bool exactRelationEndpointOwnership = false;
  bool geometricCoincidenceInferenceUsed = false;
};

enum class SurfaceOccurrenceComplexErrorCode : std::uint8_t {
  SourceAuthorityMismatch = 0,
  MissingCellOwnership = 1,
  DuplicateCellOwnership = 2,
  MissingCornerOccurrence = 3,
  DuplicateCornerOccurrence = 4,
  InvalidDirectedSideCycle = 5,
  RelationEndpointMissing = 6,
  DuplicateRelationDeclaration = 7,
  UnownedRelation = 8,
  InvalidCornerAuthority = 9,
  InvalidChartAuthority = 10,
  HardRailOwnerMismatch = 11,
  HardRailOwnerMissing = 12,
  PeriodicOwnerMismatch = 13,
  RelationKindMismatch = 14,
  UnsupportedSingularWedge = 15,
  UnsupportedSingularityPort = 16,
  UnsupportedHardRailSeamWedge = 17,
  InvalidWedgeAuthority = 18,
  MissingIsolationEvidence = 19,
  DuplicateIsolationEvidence = 20,
  MismatchedIsolationEvidence = 21,
  HardRailRegionMismatch = 22,
  HardRailRouteMismatch = 23,
  HardRailTransportMismatch = 24,
  PeriodicTransportMismatch = 25,
  HardRailRouteAuthorityInvalid = 26,
  AuthoritativeTopologyRegionMapMismatch = 27,
  InvalidAuthoritativeTopologyRegion = 28,
  MissingAuthoritativeTopologyRegions = 29,
  InvalidAuthoritativeSourceEdgeTransition = 30,
  InvalidAuthoritativeTopologyRegionIsolationAuthority = 31,
  InvalidAuthoritativeIsolationSeamCertificate = 32,
  IsolationSeamCertificateSourceAuthorityMismatch = 33,
  IsolationSeamCertificateBijectionMismatch = 34,
  DisconnectedAuthoritativeIsolationSheetGraph = 35,
  InvalidAuthoritativePhaseFrontCell = 36,
  IncompleteAuthoritativeTopologyRegionConsumption = 37,
  InvalidAuthoritativePhaseFrontOwnership = 38,
  InvalidAuthoritativePhaseFrontSideAuthority = 39,
  InvalidAuthoritativeTransitionSourceEdge = 40,
  IsolationSeamTransitionOwnerMismatch = 41,
  InvalidOrdinaryFrontRelation = 42,
  InvalidSourceBoundaryAuthority = 43,
  FalseAuthoritativeSourceBoundary = 44,
  InvalidHardRailAuthority = 45,
  UnsupportedEmbeddedReliefCut = 46,
  InvalidPeriodicCutAuthority = 47,
  IncompleteAuthoritativePhaseFrontSides = 48,
  MissingAuthoritativePhaseFront = 49,
  InvalidAuthoritativePhaseFrontSource = 50,
  InvalidAuthoritativeSourceChartTransitions = 51,
};

const char *surface_occurrence_complex_error_name(
    SurfaceOccurrenceComplexErrorCode code);

struct SurfaceOccurrenceComplexError {
  SurfaceOccurrenceComplexErrorCode code =
      SurfaceOccurrenceComplexErrorCode::SourceAuthorityMismatch;
  std::optional<authority::CellId> cell;
  std::optional<authority::OccurrenceId> occurrence;
  std::optional<SurfaceOccurrenceRelationId> relation;
  std::optional<int> frontEdge;
  std::string isolationSite;
};

struct SurfaceOccurrenceVerificationRecords {
  std::vector<SurfaceOccurrenceCell> cells;
  std::vector<SurfaceOccurrence> occurrences;
  std::vector<SurfaceOccurrenceRelation> ownedRelations;
  OccurrenceComplexCertificate certificate;
};

class SurfaceOccurrenceComplex {
public:
  [[nodiscard]] const std::vector<SurfaceOccurrenceCell> &cells() const noexcept {
    return cells_;
  }
  [[nodiscard]] const std::vector<SurfaceOccurrence> &occurrences() const noexcept {
    return occurrences_;
  }
  [[nodiscard]] const std::vector<SurfaceOccurrenceRelation> &owned_relations()
      const noexcept {
    return ownedRelations_;
  }
  [[nodiscard]] const OccurrenceComplexCertificate &certificate() const noexcept {
    return certificate_;
  }
  [[nodiscard]] SurfaceOccurrenceVerificationRecords verification_records() const {
    return {cells_, occurrences_, ownedRelations_, certificate_};
  }

private:
  friend class SurfaceOccurrenceComplexProducer;
  SurfaceOccurrenceComplex(std::vector<SurfaceOccurrenceCell> cells,
                           std::vector<SurfaceOccurrence> occurrences,
                           std::vector<SurfaceOccurrenceRelation> relations,
                           OccurrenceComplexCertificate certificate)
      : cells_(std::move(cells)), occurrences_(std::move(occurrences)),
        ownedRelations_(std::move(relations)),
        certificate_(std::move(certificate)) {}

  std::vector<SurfaceOccurrenceCell> cells_;
  std::vector<SurfaceOccurrence> occurrences_;
  std::vector<SurfaceOccurrenceRelation> ownedRelations_;
  OccurrenceComplexCertificate certificate_;
};

class SurfaceOccurrenceComplexProducer {
public:
  using ConstructionResult =
      std::variant<SurfaceOccurrenceComplex, SurfaceOccurrenceComplexError>;

  static ConstructionResult produce(
      const Eigen::MatrixXd &sourceVertices,
      const Eigen::MatrixXi &sourceFaces,
      const geometry::SurfacePhaseFrontProduct &phaseFront);

  // Compile-visible A5 publication gate used by focused ownership tests. The
  // production overload above is the only path that derives records from A4/M5.
  static ConstructionResult publish_records_for_validation(
      std::vector<SurfaceOccurrenceCell> cells,
      std::vector<SurfaceOccurrence> occurrences,
      std::vector<SurfaceOccurrenceRelation> relations);
};

struct SurfaceQuotientClassId {
  std::vector<authority::OccurrenceId> members;

  auto operator<=>(const SurfaceQuotientClassId &) const = default;
};

struct QuotientRelationCertificate {
  QuotientRelationCertificate(
      SurfaceOccurrenceRelationId relationId, authority::OccurrenceId firstEndpoint,
      authority::OccurrenceId secondEndpoint)
      : relation(std::move(relationId)), first(firstEndpoint),
        second(secondEndpoint) {}

  SurfaceOccurrenceRelationId relation;
  authority::OccurrenceId first;
  authority::OccurrenceId second;
  authority::GridAutomorphism relationTransport =
      authority::GridAutomorphism::identity();
  geometry::PureQuadEquivalenceProvenance evidence;
  std::optional<geometry::SelectedRelationStep> selectedRelationStep;

  auto operator<=>(const QuotientRelationCertificate &) const = default;
};

enum class QuotientRelationDisposition : std::uint8_t {
  Joining = 0,
  CycleClosing = 1,
};

struct QuotientRelationConsumption {
  QuotientRelationConsumption(SurfaceOccurrenceRelationId relationId,
                              QuotientRelationDisposition rowDisposition)
      : relation(std::move(relationId)), disposition(rowDisposition) {}

  SurfaceOccurrenceRelationId relation;
  QuotientRelationDisposition disposition =
      QuotientRelationDisposition::Joining;
  authority::GridAutomorphism selectedPathTransport =
      authority::GridAutomorphism::identity();

  auto operator<=>(const QuotientRelationConsumption &) const = default;
};

struct QuotientForestEdge {
  QuotientForestEdge(SurfaceOccurrenceRelationId relationId,
                     authority::OccurrenceId firstEndpoint,
                     authority::OccurrenceId secondEndpoint)
      : relation(std::move(relationId)), first(firstEndpoint),
        second(secondEndpoint) {}

  SurfaceOccurrenceRelationId relation;
  authority::OccurrenceId first;
  authority::OccurrenceId second;

  auto operator<=>(const QuotientForestEdge &) const = default;
};

struct QuotientSelectedPathCertificate {
  QuotientSelectedPathCertificate(SurfaceQuotientClassId classId,
                                  authority::OccurrenceId rootOccurrence,
                                  authority::OccurrenceId targetOccurrence)
      : quotientClass(std::move(classId)), root(rootOccurrence),
        target(targetOccurrence) {}

  SurfaceQuotientClassId quotientClass;
  authority::OccurrenceId root;
  authority::OccurrenceId target;
  std::vector<SurfaceOccurrenceRelationId> orderedRelations;
  std::vector<authority::Orientation> traversalOrientations;
  authority::GridAutomorphism composedTransport =
      authority::GridAutomorphism::identity();
  std::optional<geometry::SelectedRelationPathCertificate> legacyProjection;

  auto operator<=>(const QuotientSelectedPathCertificate &) const = default;
};

struct SurfaceQuotientClass {
  SurfaceQuotientClassId id;
  std::vector<authority::OccurrenceId> members;
  std::vector<geometry::PureQuadEquivalenceProvenance> equivalences;

  auto operator<=>(const SurfaceQuotientClass &) const = default;
};

struct SurfaceQuotientCell {
  SurfaceQuotientCell(
      authority::CellId cellId,
      std::array<SurfaceQuotientClassId, 4> cornerClasses)
      : id(cellId), corners(std::move(cornerClasses)) {}

  authority::CellId id;
  std::array<SurfaceQuotientClassId, 4> corners;

  auto operator<=>(const SurfaceQuotientCell &) const = default;
};

struct SurfaceQuotientSideId {
  authority::CellId cell;
  std::uint8_t side = 0;

  auto operator<=>(const SurfaceQuotientSideId &) const = default;
};

struct SurfaceQuotientEdgeId {
  std::vector<SurfaceQuotientSideId> incidentSides;

  auto operator<=>(const SurfaceQuotientEdgeId &) const = default;
};

enum class SurfaceQuotientEdgeRelationKind : std::uint8_t {
  Ordinary = 0,
  HardRail = 1,
  Periodic = 2,
};

struct SurfaceQuotientBoundaryEdge {
  SurfaceQuotientEdgeId id;
  SurfaceQuotientClassId first;
  SurfaceQuotientClassId second;
  SurfaceQuotientEdgeRelationKind relationKind =
      SurfaceQuotientEdgeRelationKind::Ordinary;
  bool hardFeatureProtected = false;
  std::optional<authority::HardRailId> hardRail;
  std::optional<authority::PeriodicRelationId> periodicRelation;
  std::vector<SurfaceOccurrenceRelationId> evidence;
  std::uint32_t stripOrdinal = 0U;

  auto operator<=>(const SurfaceQuotientBoundaryEdge &) const = default;
};

struct SurfaceQuotientClosedComplexView {
  std::vector<SurfaceQuotientClassId> vertices;
  std::vector<SurfaceQuotientCell> quads;
  std::vector<SurfaceQuotientBoundaryEdge> edges;
  bool closed = false;
  bool edgeIncidenceBijection = false;
  bool protectionLabelsCertified = false;
};

struct SurfaceQuotientSimplificationCandidate {
  int stableId = -1;
  geometry::SurfaceSimplificationCandidateType type =
      geometry::SurfaceSimplificationCandidateType::OpenStrip;
  std::uint32_t stripOrdinal = 0U;
  std::vector<SurfaceQuotientEdgeId> edges;
  std::vector<SurfaceQuotientClassId> vertices;
  std::vector<authority::CellId> cells;
  std::vector<authority::PeriodicRelationId> periodicRelations;
  bool touchesHardFeature = false;
  bool touchesBoundary = false;
  bool touchesSingularity = false;
  bool sideFeasible = true;

  auto operator<=>(const SurfaceQuotientSimplificationCandidate &) const = default;
};

struct SurfaceQuotientSimplificationCandidateSet {
  std::vector<SurfaceQuotientSimplificationCandidate> candidates;
  int protectedCandidates = 0;
  int openStripCandidates = 0;
  int closedLoopCandidates = 0;
};


struct QuotientCertificate {
  std::size_t ownedRelationCount = 0U;
  std::size_t relationCertificateCount = 0U;
  std::size_t consumptionCount = 0U;
  std::size_t joiningCount = 0U;
  std::size_t cycleClosingCount = 0U;
  bool relationBijection = false;
  bool exactForest = false;
  bool exactCycleConsistency = false;
  bool exactTransitivePartition = false;
};

struct MaterializationCertificate {
  std::size_t sourceCellCount = 0U;
  std::size_t classedCellCount = 0U;
  std::size_t sourceOccurrenceCount = 0U;
  std::size_t classMemberCount = 0U;
  bool exactCellBijection = false;
  bool exactOccurrencePartition = false;
  bool noDegenerateClassedQuad = false;
};

enum class SurfaceQuotientProductErrorCode : std::uint8_t {
  SourceAuthorityMismatch = 0,
  RelationEndpointMissing = 1,
  RelationAuthorityConflict = 2,
  RelationCertificateMissing = 3,
  RelationCertificateDuplicate = 4,
  RelationCertificateConflict = 5,
  ReciprocalSideAuthorityMismatch = 6,
  MissingIsolationEvidence = 7,
  InvalidIsolationEvidence = 8,
  InvalidHardRailTransport = 9,
  InvalidPeriodicTransport = 10,
  UnsupportedSingularityPort = 11,
  UnownedRelationUse = 12,
  RelationConsumptionMissing = 13,
  RelationConsumptionDuplicate = 14,
  RelationConsumptionConflict = 15,
  HolonomyConflict = 16,
  InvalidClassPartition = 17,
  MissingOccurrenceMember = 18,
  DegenerateClassedQuad = 19,
  NonBijectiveMaterialization = 20,
  ClosedComplexSideIncidenceMismatch = 21,
  ClosedComplexRelationLabelMismatch = 22,
  ClosedComplexHardFeatureAuthorityMismatch = 23,
  ClosedComplexStripContinuationMismatch = 24,
};

const char *surface_quotient_product_error_name(
    SurfaceQuotientProductErrorCode code);

struct SurfaceQuotientProductError {
  SurfaceQuotientProductErrorCode code =
      SurfaceQuotientProductErrorCode::SourceAuthorityMismatch;
  std::optional<SurfaceOccurrenceRelationId> relation;
  std::optional<authority::OccurrenceId> occurrence;
  std::optional<authority::CellId> cell;
  std::optional<authority::GridAutomorphism> residual;
};

struct SurfaceQuotientValidationRecords {
  std::vector<QuotientRelationCertificate> relationCertificates;
  std::vector<QuotientRelationConsumption> relationConsumptions;
  std::vector<QuotientForestEdge> selectedForest;
  std::vector<QuotientSelectedPathCertificate> selectedPaths;
  std::vector<SurfaceQuotientClass> classes;
  std::vector<SurfaceQuotientCell> classedCells;
};

struct SurfaceQuotientVerificationRecords {
  SurfaceQuotientValidationRecords records;
  QuotientCertificate quotientCertificate;
  MaterializationCertificate materializationCertificate;
  std::optional<SurfaceQuotientClosedComplexView> closedComplexView;
};

class SurfaceQuotientProduct {
public:
  [[nodiscard]] const std::vector<QuotientRelationCertificate> &
  relation_certificates() const noexcept {
    return records_.relationCertificates;
  }
  [[nodiscard]] const std::vector<QuotientRelationConsumption> &
  relation_consumptions() const noexcept {
    return records_.relationConsumptions;
  }
  [[nodiscard]] const std::vector<QuotientForestEdge> &selected_forest() const
      noexcept {
    return records_.selectedForest;
  }
  [[nodiscard]] const std::vector<QuotientSelectedPathCertificate> &
  selected_paths() const noexcept {
    return records_.selectedPaths;
  }
  [[nodiscard]] const std::vector<SurfaceQuotientClass> &classes() const
      noexcept {
    return records_.classes;
  }
  [[nodiscard]] const std::vector<SurfaceQuotientCell> &classed_cells() const
      noexcept {
    return records_.classedCells;
  }
  [[nodiscard]] const QuotientCertificate &certificate() const noexcept {
    return quotientCertificate_;
  }
  [[nodiscard]] const MaterializationCertificate &
  materialization_certificate() const noexcept {
    return materializationCertificate_;
  }
  [[nodiscard]] const SurfaceQuotientValidationRecords &
  validation_records() const noexcept {
    return records_;
  }
  [[nodiscard]] const std::optional<SurfaceQuotientClosedComplexView> &
  closed_complex_view() const noexcept {
    return closedComplexView_;
  }
  [[nodiscard]] SurfaceQuotientVerificationRecords verification_records() const {
    return {records_, quotientCertificate_, materializationCertificate_,
            closedComplexView_};
  }

private:
  friend class SurfaceQuotientProducer;
  SurfaceQuotientProduct(
      SurfaceQuotientValidationRecords records,
      QuotientCertificate quotientCertificate,
      MaterializationCertificate materializationCertificate,
      std::optional<SurfaceQuotientClosedComplexView> closedComplexView = std::nullopt)
      : records_(std::move(records)),
        quotientCertificate_(std::move(quotientCertificate)),
        materializationCertificate_(std::move(materializationCertificate)),
        closedComplexView_(std::move(closedComplexView)) {}

  SurfaceQuotientValidationRecords records_;
  QuotientCertificate quotientCertificate_;
  MaterializationCertificate materializationCertificate_;
  std::optional<SurfaceQuotientClosedComplexView> closedComplexView_;
};

class SurfaceQuotientProducer {
public:
  using ConstructionResult =
      std::variant<SurfaceQuotientProduct, SurfaceQuotientProductError>;

  static ConstructionResult produce(const SurfaceOccurrenceComplex &occurrences);
  static ConstructionResult produce(
      const SurfaceOccurrenceComplex &occurrences,
      const std::set<authority::SourceEdgeTopologyKey> &hardFeatureRailEdges);

  // Focused A6 malformed-ledger publication seam. Production uses produce().
  static ConstructionResult publish_records_for_validation(
      const SurfaceOccurrenceComplex &occurrences,
      SurfaceQuotientValidationRecords records);
};

SurfaceQuotientSimplificationCandidateSet
extract_surface_quotient_simplification_candidates(
    const SurfaceQuotientClosedComplexView &view,
    const geometry::SurfaceSimplificationCandidateExtractionOptions &options = {});

struct SourceSupportCertificate {
  SurfaceQuotientClassId quotientClass;
  authority::SourceSupport publishedSupport;
  authority::OccurrenceId representative;
  std::vector<authority::OccurrenceId> members;
  bool exactCommonSupport = false;
  bool everyMemberFaceIncident = false;
  bool sameSimplexPointCoincidence = false;
  bool relationEvidenceSufficient = false;

  auto operator<=>(const SourceSupportCertificate &) const = default;
};

struct SourceAttachedGeometryVertex {
  SurfaceQuotientClassId quotientClass;
  authority::OccurrenceId representative;
  geometry::SurfacePoint sourcePoint;
  Eigen::RowVector3d position = Eigen::RowVector3d::Zero();
  authority::SourceSupport support;
  std::vector<authority::OccurrenceId> sourceOccurrences;
  std::vector<authority::TopologyRegionId> sourceTopologyRegions;
  std::vector<geometry::SourceProjectionChart> sourceCharts;
  std::vector<authority::IsolationSheetId> sourceIsolationSheets;
  std::vector<geometry::PureQuadEquivalenceProvenance> equivalences;
  std::vector<geometry::SelectedRelationPathCertificate> selectedRelationPaths;
};

struct GeometryEmbeddingCertificate {
  std::size_t quotientClassCount = 0U;
  std::size_t embeddedVertexCount = 0U;
  std::size_t classedCellCount = 0U;
  std::size_t boundaryLoopCount = 0U;
  int connectedComponents = 0;
  int eulerCharacteristic = 0;
  bool exactClassBijection = false;
  bool exactCellTopologyCopy = false;
  bool completeSourceSupport = false;
  bool noPlacementTransportConsumed = false;
  bool materializedMeshValid = false;

  auto operator<=>(const GeometryEmbeddingCertificate &) const = default;
};

enum class GeometryEmbeddingFailureCode : std::uint8_t {
  MissingSourceSupport = 0,
  SourceSupportKindMismatch = 1,
  SourceSupportIdentityMismatch = 2,
  SourceSupportPointMismatch = 3,
  SourceSupportFaceIncidenceMismatch = 4,
  SourceSupportRelationEvidenceMismatch = 5,
  CrossComponentBinding = 6,
  UncertifiedCrossSheetBinding = 7,
  MissingQuotientVertexEmbedding = 8,
  DuplicateQuotientVertexEmbedding = 9,
  NonFiniteEmbeddedGeometry = 10,
  TopologyMutation = 11,
  MaterializedMeshInvalid = 12,
};

const char *geometry_embedding_failure_name(GeometryEmbeddingFailureCode code);

struct GeometryEmbeddingFailure {
  GeometryEmbeddingFailureCode code =
      GeometryEmbeddingFailureCode::MissingSourceSupport;
  std::optional<SurfaceQuotientClassId> quotientClass;
  std::optional<authority::OccurrenceId> occurrence;
  std::optional<authority::CellId> cell;
  std::string site;
};

struct SourceAttachedGeometryVerificationRecords {
  std::vector<SourceAttachedGeometryVertex> vertices;
  std::vector<SurfaceQuotientCell> topology;
  std::vector<SourceSupportCertificate> sourceSupportCertificates;
  std::vector<std::vector<SurfaceQuotientClassId>> boundaryLoops;
  GeometryEmbeddingCertificate certificate;
};

class SourceAttachedGeometryProduct {
public:
  [[nodiscard]] const std::vector<SourceAttachedGeometryVertex> &vertices()
      const noexcept {
    return vertices_;
  }
  [[nodiscard]] const std::vector<SurfaceQuotientCell> &topology()
      const noexcept {
    return topology_;
  }
  [[nodiscard]] const std::vector<SourceSupportCertificate> &
  source_support_certificates() const noexcept {
    return sourceSupportCertificates_;
  }
  [[nodiscard]] const std::vector<std::vector<SurfaceQuotientClassId>> &
  boundary_loops() const noexcept {
    return boundaryLoops_;
  }
  [[nodiscard]] const GeometryEmbeddingCertificate &certificate()
      const noexcept {
    return certificate_;
  }
  [[nodiscard]] SourceAttachedGeometryVerificationRecords verification_records()
      const {
    return {vertices_, topology_, sourceSupportCertificates_, boundaryLoops_,
            certificate_};
  }

private:
  friend class SourceAttachedGeometryProducer;
  SourceAttachedGeometryProduct(
      std::vector<SourceAttachedGeometryVertex> vertices,
      std::vector<SurfaceQuotientCell> topology,
      std::vector<SourceSupportCertificate> sourceSupportCertificates,
      std::vector<std::vector<SurfaceQuotientClassId>> boundaryLoops,
      GeometryEmbeddingCertificate certificate)
      : vertices_(std::move(vertices)), topology_(std::move(topology)),
        sourceSupportCertificates_(std::move(sourceSupportCertificates)),
        boundaryLoops_(std::move(boundaryLoops)),
        certificate_(std::move(certificate)) {}

  std::vector<SourceAttachedGeometryVertex> vertices_;
  std::vector<SurfaceQuotientCell> topology_;
  std::vector<SourceSupportCertificate> sourceSupportCertificates_;
  std::vector<std::vector<SurfaceQuotientClassId>> boundaryLoops_;
  GeometryEmbeddingCertificate certificate_;
};

class SourceAttachedGeometryProducer {
public:
  using ConstructionResult =
      std::variant<SourceAttachedGeometryProduct, GeometryEmbeddingFailure>;

  static ConstructionResult produce(
      const Eigen::MatrixXd &sourceVertices,
      const Eigen::MatrixXi &sourceFaces,
      const SurfaceOccurrenceComplex &occurrences,
      const SurfaceQuotientProduct &quotient);
};

enum class VerificationStage : std::uint8_t {
  A0 = 0,
  A5 = 1,
  A6 = 2,
  A7 = 3,
  CrossStage = 4,
};

enum class VerificationFailureCode : std::uint8_t {
  SourceIncidenceMismatch = 0,
  OccurrenceOwnershipMismatch = 1,
  DirectedSideCycleMismatch = 2,
  SemanticIdentityMismatch = 3,
  QuotientMembershipMismatch = 4,
  QuadIncidenceMismatch = 5,
  NonManifoldTopology = 6,
  BoundaryOrEulerMismatch = 7,
  NamedTransportMismatch = 8,
  SourceSupportIncidenceMismatch = 9,
  CertificatePayloadMismatch = 10,
  MissingPublishedAuthority = 11,
};

const char *verification_failure_code_name(VerificationFailureCode code);

struct VerificationLocus {
  VerificationStage stage = VerificationStage::A0;
  std::optional<authority::CellId> cell;
  std::optional<authority::OccurrenceId> occurrence;
  std::optional<SurfaceOccurrenceRelationId> relation;
  std::optional<SurfaceQuotientClassId> quotientClass;
  std::string site;

  auto operator<=>(const VerificationLocus &) const = default;
};

struct VerificationFailure {
  VerificationFailureCode code = VerificationFailureCode::SourceIncidenceMismatch;
  VerificationLocus locus;

  auto operator<=>(const VerificationFailure &) const = default;
};

struct VerificationReport {
  std::vector<VerificationFailure> findings;

  [[nodiscard]] bool verified() const noexcept { return findings.empty(); }
};

/** Compile-visible result of explicit constructive-front quotient assembly. */
struct AuthoritativePhaseFrontMeshResult {
  bool success = false;
  int invalidCell = -1;
  int invalidEdge = -1;
  int connectedComponents = 0;
  int boundaryLoopCount = 0;
  int eulerCharacteristic = 0;
  std::size_t consumedTopologyRegions = 0U;
  std::size_t consumedInternalIsolationSeams = 0U;
  std::size_t consumedPeriodicHolonomies = 0U;
  std::string failure;
  geometry::PureQuadMesh mesh;
  std::optional<VerificationReport> verificationReport;
};

/// Diagnostic copies of each A5-A7 product as soon as it is produced.
struct AuthoritativePhaseFrontDiagnostics {
  std::shared_ptr<const SurfaceOccurrenceComplex> occurrenceComplex;
  std::shared_ptr<const SurfaceQuotientProduct> quotientProduct;
  std::shared_ptr<const SourceAttachedGeometryProduct> sourceAttachedGeometry;
};

std::string verification_failure_message(const VerificationReport &report);

class SurfaceProductVerifier;

class VerifiedSurfaceProducts {
public:
  [[nodiscard]] const SurfaceOccurrenceComplex &occurrences() const noexcept {
    return occurrences_;
  }
  [[nodiscard]] const SurfaceQuotientProduct &quotient() const noexcept {
    return quotient_;
  }
  [[nodiscard]] const SourceAttachedGeometryProduct &geometry() const noexcept {
    return geometry_;
  }
  [[nodiscard]] const VerificationReport &report() const noexcept {
    return report_;
  }

private:
  friend class SurfaceProductVerifier;
  VerifiedSurfaceProducts(const SurfaceOccurrenceComplex &occurrences,
                          const SurfaceQuotientProduct &quotient,
                          const SourceAttachedGeometryProduct &geometry,
                          VerificationReport report)
      : occurrences_(occurrences), quotient_(quotient), geometry_(geometry),
        report_(std::move(report)) {}

  SurfaceOccurrenceComplex occurrences_;
  SurfaceQuotientProduct quotient_;
  SourceAttachedGeometryProduct geometry_;
  VerificationReport report_;
};

class SurfaceProductVerifier {
public:
  using Result = std::variant<VerifiedSurfaceProducts, VerificationReport>;

  static Result verify(
      const Eigen::MatrixXd &sourceVertices,
      const Eigen::MatrixXi &sourceFaces,
      const geometry::SurfacePhaseFrontProduct &phaseFront,
      const SurfaceOccurrenceComplex &occurrences,
      const SurfaceQuotientProduct &quotient,
      const SourceAttachedGeometryProduct &geometry);

  static VerificationReport verify_records(
      const Eigen::MatrixXd &sourceVertices,
      const Eigen::MatrixXi &sourceFaces,
      const geometry::SurfacePhaseFrontProduct &phaseFront,
      const SurfaceOccurrenceVerificationRecords &occurrences,
      const SurfaceQuotientVerificationRecords &quotient,
      const SourceAttachedGeometryVerificationRecords &geometry);

  // Explicit malformed-record/authority diagnostic seam. The actual A4 is
  // mandatory, and disagreement with its authority can never verify. Only
  // the product API above can construct VerifiedSurfaceProducts.
  static VerificationReport verify_records_with_diagnostic_authority(
      const Eigen::MatrixXd &sourceVertices,
      const Eigen::MatrixXi &sourceFaces,
      const geometry::SurfacePhaseFrontProduct &phaseFront,
      const geometry::SourceTopologyRegions &sourceAuthority,
      const std::set<authority::SourceEdgeTopologyKey> &hardFeatureEdges,
      const SurfaceOccurrenceVerificationRecords &occurrences,
      const SurfaceQuotientVerificationRecords &quotient,
      const SourceAttachedGeometryVerificationRecords &geometry);
};

SurfaceProductVerifier::Result produce_verified_surface_products(
    const Eigen::MatrixXd &sourceVertices,
    const Eigen::MatrixXi &sourceFaces,
    const geometry::SurfacePhaseFrontProduct &phaseFront,
    const SurfaceOccurrenceComplex &occurrences,
    const SurfaceQuotientProduct &quotient,
    const SourceAttachedGeometryProduct &geometry);

AuthoritativePhaseFrontMeshResult project_verified_surface_products(
    const VerifiedSurfaceProducts &verifiedProducts);

AuthoritativePhaseFrontMeshResult build_authoritative_phase_front_mesh(
    const Eigen::MatrixXd &sourceVertices,
    const Eigen::MatrixXi &sourceFaces,
    const geometry::SurfacePhaseFrontProduct &phaseFront);

/// The same materialization, also copying each A5-A7 product into
/// `diagnostics` as soon as it is produced (one-way observation only).
AuthoritativePhaseFrontMeshResult build_authoritative_phase_front_mesh_with_diagnostics(
    const Eigen::MatrixXd &sourceVertices,
    const Eigen::MatrixXi &sourceFaces,
    const geometry::SurfacePhaseFrontProduct &phaseFront,
    AuthoritativePhaseFrontDiagnostics &diagnostics);

using RemeshPipelineClock = std::chrono::steady_clock;

double remesh_elapsed_seconds(
    const RemeshPipelineClock::time_point start);

void set_overall_pipeline_time(
    RemeshResult &result, const RemeshPipelineClock::time_point start);

void copy_adaptive_feature_diagnostics(
    directional::RemeshDiagnostics &diagnostics,
    const geometry::BoundedMeshPreconditionerResult &preconditioned);

void copy_adaptive_feature_map_diagnostics(
    directional::RemeshDiagnostics &diagnostics,
    const geometry::AdaptiveFeatureMap &featureMap);

void copy_adaptive_target_size_diagnostics(
    directional::RemeshDiagnostics &diagnostics,
    const geometry::AdaptiveTargetSizeResult &targetSize);

/**
 * @brief Compatibility wrapper for tangent projection.
 * @see directional::fields::project_tangent
 */
Eigen::RowVector3d project_tangent(const Eigen::RowVector3d &vector,
                                          const Eigen::RowVector3d &normal,
                                          const bool normalize);

/**
 * @brief Compatibility wrapper for constructing a raw 4-RoSy field.
 * @see directional::fields::make_raw_cross_field
 */
Eigen::MatrixXd
make_raw_cross_field(const TriMesh &mesh,
                     const Eigen::MatrixXd &primaryDirections,
                     const Eigen::MatrixXd &secondaryDirections,
                     const bool normalizeDirections);

/**
 * @brief Compatibility wrapper for constructing the second cross axis.
 * @see directional::fields::orthogonal_complement
 */
Eigen::MatrixXd
orthogonal_complement(const TriMesh &mesh,
                      const Eigen::MatrixXd &primaryDirections,
                      const bool normalizeDirections);


void hash_combine_u64(std::uint64_t &seed, const std::uint64_t value);

void hash_combine_i64(std::uint64_t &seed, const std::int64_t value);

void hash_combine_double(std::uint64_t &seed, const double value);

void hash_combine_string(std::uint64_t &seed, const std::string &value);

std::uint64_t structural_hash_seed(const std::string &type);

void hash_matrix(std::uint64_t &seed, const Eigen::MatrixXd &matrix);

void hash_matrix(std::uint64_t &seed, const Eigen::MatrixXi &matrix);

void hash_vector(std::uint64_t &seed, const Eigen::VectorXd &values);

void hash_vector(std::uint64_t &seed, const std::vector<int> &values);


void hash_row_vector(std::uint64_t &seed, const Eigen::RowVector3d &v);

void hash_surface_point(std::uint64_t &seed,
                               const geometry::SurfacePoint &point);

std::uint64_t hash_feature_map(
    const geometry::AdaptiveFeatureMap &map);

void hash_trace_segment(std::uint64_t &seed,
                               const geometry::SurfaceTraceSegment &segment);

void hash_trace_point(std::uint64_t &seed,
                             const geometry::SurfaceTracePoint &point);

std::uint64_t hash_trace_network(
    const geometry::SurfaceCellNetwork &network);

std::uint64_t hash_sparse_network(
    const geometry::FlowRepSparseNetwork &network);

std::uint64_t hash_flow_rep_selection_input(
    const geometry::FlowRepSelectionInput &input);

std::uint64_t hash_arrangement_arcs(
    const std::vector<geometry::SurfaceArrangementArc> &arcs);

std::uint64_t hash_surface_complex(
    const geometry::SurfaceCellComplex &complex);

std::uint64_t hash_completion_mesh(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &quads,
    const std::vector<geometry::SurfacePoint> &provenance);

std::uint64_t hash_completion(const geometry::PureQuadMesh &mesh);
void hash_vector(std::uint64_t &seed, const Eigen::VectorXi &values);

std::uint64_t hash_relief_topology(
    const geometry::ReliefTopologyResult &topology);

std::string structural_hash_string(const std::uint64_t hash);

SurfaceCellObjectIdentity make_surface_cell_identity(
    const std::string &type, const std::uint64_t hash,
    const std::size_t elementCount);

std::string surface_cell_identity_label(
    const SurfaceCellObjectIdentity &identity);

void normalize_surface_cell_cross_field_directions(
    fields::CrossFieldResult &crossField);

fields::CrossFieldResult make_surface_cell_cross_field_context(
    const Eigen::MatrixXd &rawCrossField);

fields::CrossFieldResult finalize_surface_cell_raw_cross_field(
    const TriMesh &meshWhole, const Eigen::MatrixXd &rawCrossField);
authority::SourceEdgeTopologyKey surface_cell_source_edge_key(
    int a, int b, std::size_t vertexExtent);

bool cross_field_transitions_match_source_edges(
    const TriMesh &meshWhole, const fields::CrossFieldResult &crossField);

SurfaceCellFailureCode validate_surface_cell_cross_field(
    const TriMesh &meshWhole, const fields::CrossFieldResult &crossField,
    const SurfaceCellOptions &options);

int surface_cell_local_edge_index(const Eigen::MatrixXi &faces,
                                         const int face, const int a,
                                         const int b);

geometry::SurfaceCellRailSample make_surface_cell_rail_sample(
    const TriMesh &meshWhole, const int face, const int a, const int b,
    const double t, const double railParameter);

bool surface_cell_feature_edge_is_rail(
    const geometry::AdaptiveFeatureEdge &edge);

struct SurfaceCellRailBuildProduct {
  std::vector<geometry::SurfaceCellRail> rails;
};

enum class SurfaceCellRailBuildFailureKind {
  None,
  InvalidFeatureEdge,
  InvalidRailIntervals
};

struct SurfaceCellRailBuildFailure {
  SurfaceCellRailBuildFailureKind kind = SurfaceCellRailBuildFailureKind::None;
  int failedEdgeIndex = -1;
  int failedRailId = -1;
  int failedIntervalIndex = -1;
  geometry::surface_cell_tracing_detail::RailBuildStatus validationStatus =
      geometry::surface_cell_tracing_detail::RailBuildStatus::Valid;
};

class SurfaceCellRailBuildResult {
public:
  using Product = SurfaceCellRailBuildProduct;
  using Failure = SurfaceCellRailBuildFailure;
  using Outcome =
      geometry::ProducerOutcome<Product, Failure>;

  SurfaceCellRailBuildResult() = default;

  [[nodiscard]] static SurfaceCellRailBuildResult produced(Product product) {
    return SurfaceCellRailBuildResult(
        Outcome{geometry::Produced<Product>{
            std::move(product)}});
  }
  [[nodiscard]] static SurfaceCellRailBuildResult rejected(Failure failure) {
    if (failure.kind == SurfaceCellRailBuildFailureKind::None) {
      throw std::invalid_argument(
          "Rejected rail-build outcome requires a typed failure.");
    }
    return SurfaceCellRailBuildResult(
        Outcome{geometry::Rejected<Failure>{
            std::move(failure)}});
  }
  [[nodiscard]] bool is_produced() const noexcept {
    return std::holds_alternative<
        geometry::Produced<Product>>(outcome_);
  }
  [[nodiscard]] bool is_rejected() const noexcept {
    return std::holds_alternative<
        geometry::Rejected<Failure>>(outcome_);
  }
  [[nodiscard]] bool is_not_applicable() const noexcept {
    return std::holds_alternative<
        geometry::NotApplicable>(outcome_);
  }
  [[nodiscard]] const Product *produced_product() const noexcept {
    const auto *produced = std::get_if<
        geometry::Produced<Product>>(&outcome_);
    return produced == nullptr ? nullptr : &produced->product;
  }
  [[nodiscard]] const Product &product() const {
    return std::get<
               geometry::Produced<Product>>(
               outcome_)
        .product;
  }
  [[nodiscard]] const Failure *rejection() const noexcept {
    const auto *rejected = std::get_if<
        geometry::Rejected<Failure>>(&outcome_);
    return rejected == nullptr ? nullptr : &rejected->failure;
  }
  [[nodiscard]] const Outcome &outcome() const & noexcept { return outcome_; }

private:
  explicit SurfaceCellRailBuildResult(Outcome outcome)
      : outcome_(std::move(outcome)) {}

  Outcome outcome_;
};

SurfaceCellRailBuildResult build_authoritative_surface_cell_rails(
    const TriMesh &meshWhole, const geometry::AdaptiveFeatureMap &featureMap);

struct HardRailSourceProvenance {
  geometry::SurfaceHardRailTerminalContacts terminalContacts;
  geometry::SurfaceHardRailClosedChains closedChains;
  geometry::SurfaceHardRailOpenChains openChains;
};

std::optional<HardRailSourceProvenance> hard_rail_source_provenance_from_rails(
    const std::vector<geometry::SurfaceCellRail> &rails,
    std::size_t vertexExtent);

std::set<authority::SourceEdgeTopologyKey> relief_barrier_edges_from_topology(
    const geometry::ReliefTopologyResult &topology, std::size_t vertexExtent);

std::uint64_t hash_relief_operational_inputs(
    const geometry::ReliefRootSelectionResult &roots,
    const std::set<authority::SourceEdgeTopologyKey> &barriers);
std::set<authority::SourceEdgeTopologyKey> hard_feature_edge_keys_from_rails(
    const std::vector<geometry::SurfaceCellRail> &rails,
    std::size_t vertexExtent);

bool project_surface_cell_vertex_chart_authority(
    const std::vector<geometry::PureQuadVertexLineage> &lineages,
    int outputVertexCount, std::size_t railCount,
    std::vector<validation::SourceVertexChartAuthority> &projected);

void fill_surface_cell_rail_constraints(
    const std::vector<geometry::SurfaceCellRail> &rails,
    const Eigen::MatrixXd &outputVertices,
    const std::vector<geometry::SurfacePoint> &outputProvenance,
    geometry::SurfaceOptimizationConstraints &constraints);

// Compatibility overload for callers that only need authoritative rail
// topology. Vertex-to-rail assignments require output geometry and provenance
// and are intentionally left empty here.
void fill_surface_cell_rail_constraints(
    const std::vector<geometry::SurfaceCellRail> &rails,
    geometry::SurfaceOptimizationConstraints &constraints);

std::uint64_t hash_surface_cell_rails(
    const std::vector<geometry::SurfaceCellRail> &rails);
void record_surface_cell_context_product(
    SurfaceCellPipelineContext &context, const std::string &name,
    const SurfaceCellObjectIdentity &identity, const bool available = true,
    const std::optional<std::uint64_t> semanticDigest = std::nullopt);
void record_face_degree_histogram(RemeshResult &result);


std::size_t surface_cell_validation_failure_count(
    const geometry::SurfaceFinalValidationReport &validation);

std::uint64_t hash_surface_cell_validation(
    const geometry::SurfaceFinalValidationReport &validation);

void clear_unavailable_surface_cell_counts(
    directional::RemeshDiagnostics &diagnostics);

void copy_surface_cell_stage_diagnostics(
    const directional::RemeshDiagnostics &source,
    directional::RemeshDiagnostics &target);

std::vector<geometry::SurfaceArrangementArc>
surface_arrangement_arcs_from_flow_rep(
    const std::vector<geometry::FlowRepArc> &arcs,
    const geometry::FlowRepSparseNetwork &sparseNetwork,
    const Eigen::MatrixXi &sourceFaces,
    const geometry::SourceTopologyRegions *sourceAuthority,
    const std::set<authority::SourceEdgeTopologyKey> *hardFeatureEdges);

struct FieldAlignedSourceQuadRecoveryResult {
  bool success = false;
  geometry::PureQuadMesh mesh;
  std::size_t strictCandidatePairCount = 0;
  std::size_t candidatePairCount = 0;
  std::size_t matchedPairCount = 0;
  std::size_t unmatchedFaceCount = 0;
  std::size_t triangleTemplateCount = 0;
  bool usedGeneralMatching = false;
  std::string failure;
};

std::array<int, 4> ordered_source_quad_boundary(
    const TriMesh &mesh, const int firstFace, const int secondFace);

int source_quad_edge_family(
    const TriMesh &mesh, const fields::CrossFieldResult &crossField,
    const int firstFace, const int secondFace, const int a, const int b,
    double &alignment);

/** A supplied source authority must match mesh.F row bindings; referenced
 * vertex IDs are checked against mesh.V.rows() when nonzero. Mismatches
 * are refused before candidate/output construction. A null authority keeps
 * the existing behavior; this contract does not certify that output. */
FieldAlignedSourceQuadRecoveryResult
recover_unique_field_aligned_source_quads(
    const TriMesh &mesh, const fields::CrossFieldResult &crossField,
    const geometry::SourceTopologyRegions *sourceAuthority,
    const std::set<authority::SourceEdgeTopologyKey> *excludedDiagonalEdges);

struct SourceGridRecoveryTargetSizeResult {
  Eigen::VectorXd targetSize;
  bool valid = false;
  bool relaxed = false;
  double maxRelaxationRatio = 1.0;
  std::string failure;
};

SourceGridRecoveryTargetSizeResult
make_source_grid_recovery_target_size(
    const Eigen::MatrixXd &sourceVertices,
    const Eigen::MatrixXi &sourceFaces,
    const Eigen::MatrixXd &outputVertices,
    const Eigen::MatrixXi &outputQuads,
    const std::vector<geometry::SurfacePoint> &outputProvenance,
    const double requestedTargetSize,
    const double maxRelaxationRatio);

double derive_absolute_target_length(const Eigen::MatrixXd &vertices,
                                     const RemeshOptions &options);

/**
 * @brief Runs the full remeshing pipeline on an initialized TriMesh and raw cross field.
 * @param meshWhole Initialized source mesh.
 * @param rawCrossField #F-by-12 raw 4-RoSy field.
 * @param options Pipeline options.
 * @return Remeshing result with generated mesh and cut-mesh diagnostics.
 */
RemeshResult
remesh_from_raw_cross_field_impl(const TriMesh &meshWhole,
                                 const Eigen::MatrixXd &rawCrossField,
                                 const RemeshOptions &options,
                                 const fields::CrossFieldResult *authoritativeCrossField);

RemeshResult remesh_surface_cells_from_cross_field_impl(
    const TriMesh &meshWhole, const fields::CrossFieldResult &crossField,
    const RemeshOptions &options);

double derive_absolute_target_length(const Eigen::MatrixXd &vertices,
                                            const RemeshOptions &options);

fields::CrossFieldResult remap_surface_cell_cross_field_component(
    const TriMesh &sourceMesh, const geometry::FaceComponent &component,
    const TriMesh &componentMesh,
    const fields::CrossFieldResult &sourceCrossField);

geometry::SurfacePoint remap_component_surface_point(
    geometry::SurfacePoint point, const geometry::FaceComponent &component,
    std::size_t componentIndex,
    std::optional<authority::IsolationSheetId> typedGlobalSheet);

struct ComponentTypedAuthorityRemapDomain {
  std::map<authority::TopologyRegionId, authority::TopologyRegionId>
      topologyRegions;
  std::map<authority::IsolationSheetId, authority::IsolationSheetId>
      isolationSheets;
  std::map<authority::FieldChartId, authority::FieldChartId> fieldCharts;
  std::set<std::pair<authority::TopologyRegionId,
                     authority::IsolationSheetId>>
      localRegionSheets;
  std::vector<geometry::SourceProjectionChart> localChartsByFace;
  std::vector<authority::TopologyRegionId> localRegionsByFace;
  std::vector<authority::IsolationSheetId> localSheetsByFace;
  std::size_t nextTopologyRegion = 0U;
  std::size_t nextIsolationSheet = 0U;
  std::size_t nextFieldChart = 0U;

  [[nodiscard]] bool complete() const noexcept {
    return !topologyRegions.empty() && !isolationSheets.empty() &&
           !fieldCharts.empty() && !localRegionSheets.empty() &&
           localChartsByFace.size() == localRegionsByFace.size() &&
           localChartsByFace.size() == localSheetsByFace.size() &&
           !localChartsByFace.empty();
  }
};

std::optional<ComponentTypedAuthorityRemapDomain>
make_component_typed_authority_remap_domain(
    const geometry::FaceComponent &component,
    const geometry::SourceTopologyRegions &sourceAuthority,
    const std::set<authority::SourceEdgeTopologyKey> &hardFeatureEdges,
    std::size_t topologyRegionBase, std::size_t isolationSheetBase,
    std::size_t fieldChartBase);

bool remap_component_typed_lineage_authority(
    geometry::PureQuadVertexLineage &lineage,
    const geometry::FaceComponent &component,
    std::size_t globalSourceVertexCount, std::size_t globalSourceFaceCount,
    const ComponentTypedAuthorityRemapDomain &domain);

namespace remesh_pipeline_detail {

/**
 * Diagnostic-only projection used by the production surface-cell failure path.
 * Tests may call this seam to verify that network error provenance survives the
 * exact projection consumed by CP4c failure rendering.
 */
SurfaceCellFailureLocusDiagnostics
project_field_aligned_curve_network_failure_locus(
    const geometry::FieldAlignedCurveNetworkError &error,
    const authority::FieldTransportAtlas &atlas);

/** Diagnostic-only projection used by the production cut-graph failure path. */
SurfaceCellFailureLocusDiagnostics
project_surface_cut_graph_failure_locus(
    const geometry::SurfaceCutGraphError &error);

/** Diagnostic-only projection used by the production topology-plan failure path. */
SurfaceCellFailureLocusDiagnostics
project_global_topology_plan_failure_locus(
    const geometry::GlobalTopologyPlanError &error);

/** Exact A2b -> baseline-A3 binder. Copies published arc support verbatim. */
geometry::GlobalConformityBaselineInput make_global_conformity_baseline_input(
    const Eigen::MatrixXd &sourceVertices, const Eigen::VectorXd &targetSize,
    const geometry::GlobalTopologyPlan &topology);

/** The same input, with the corner facts of `network` (see region_boundary_corners). */
geometry::GlobalConformityBaselineInput make_global_conformity_baseline_input(
    const Eigen::MatrixXd &sourceVertices, const Eigen::VectorXd &targetSize,
    const geometry::GlobalTopologyPlan &topology,
    const geometry::FieldAlignedCurveNetwork &network);

struct SurfaceCellComponentStageProducts {
  std::optional<geometry::SourceTopologyRegions> sourceTopologyRegions;
  std::optional<authority::FieldTransportAtlas> fieldTransportAtlas;
  std::optional<geometry::FieldAlignedCurveNetwork> fieldAlignedCurveNetwork;
  std::optional<geometry::SurfaceCutGraph> surfaceCutGraph;
  std::optional<geometry::GlobalTopologyPlan> globalTopologyPlan;
  std::optional<geometry::GlobalConformityBaselinePlan> globalConformityBaseline;
  std::vector<geometry::SurfaceCellRail> authoritativeRails;
  std::optional<geometry::SourceSurfaceLabels> sourceSurfaceLabels;
  std::vector<geometry::PureQuadMesh> completedPatches;
  bool sourceGridRecoveryUsed = false;
  Eigen::VectorXd sourceGridRecoveryTargetSize;
  bool hasSourceGridRecoveryTargetSize = false;
  bool sourceGridRecoveryTargetSizeRelaxed = false;
  double sourceGridRecoveryTargetSizeMaxRelaxationRatio = 1.0;
  std::optional<geometry::SurfaceOptimizationResult> optimizationResult;
  std::optional<geometry::SurfaceFinalValidationReport> validationResult;
};

using ComponentAggregationInputMutator =
    std::function<void(std::size_t, RemeshResult &,
                       SurfaceCellComponentStageProducts &)>;
using FinalAggregateValidationAuthorityMutator = std::function<void(
    validation::SourceAuthoritativeMeshValidatorOptions &)>;

/**
 * Counterfactual seam over the production disconnected-component aggregator.
 * The mutator runs after each component has completed and before the first
 * aggregation read. It receives both the component result representation and
 * the declared stage-product authority consumed by aggregation, so tests can
 * mutate the same semantic boundary as production without reconstructing
 * stage products from SurfaceCellPipelineContext.
 */
RemeshResult remesh_surface_cell_components_from_cross_field_counterfactual(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const fields::CrossFieldResult &authoritativeCrossField,
    const RemeshOptions &options,
    const ComponentAggregationInputMutator &beforeAggregation);

/**
 * Counterfactual seam immediately before the final disconnected-aggregate
 * source-authoritative oracle. Component seam/capture checks have already
 * passed, so this hook can prove the final oracle independently rejects
 * missing or corrupted globally remapped authority. Production entry points
 * never supply this mutator.
 */
RemeshResult
remesh_surface_cell_components_from_cross_field_final_validation_counterfactual(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const fields::CrossFieldResult &authoritativeCrossField,
    const RemeshOptions &options,
    const FinalAggregateValidationAuthorityMutator &beforeFinalValidation);

} // namespace remesh_pipeline_detail

void append_polygon_faces(
    Eigen::MatrixXi &targetFaces, Eigen::VectorXi &targetDegrees,
    const Eigen::MatrixXi &sourceFaces, const Eigen::VectorXi &sourceDegrees,
    const int vertexOffset);

void accumulate_surface_optimization_energy(
    geometry::SurfaceOptimizationEnergy &target,
    const geometry::SurfaceOptimizationEnergy &source);

void accumulate_surface_optimization_result(
    geometry::SurfaceOptimizationResult &target,
    const geometry::SurfaceOptimizationResult &source,
    const bool firstComponent);

void accumulate_surface_validation_report(
    geometry::SurfaceFinalValidationReport &target,
    const geometry::SurfaceFinalValidationReport &source,
    const bool firstComponent);

void append_matrix_rows(Eigen::MatrixXd &target,
                               const Eigen::MatrixXd &source);

void append_matrix_rows(Eigen::MatrixXi &target,
                               const Eigen::MatrixXi &source,
                               const int indexOffset = 0);

void append_vector(Eigen::VectorXi &target,
                          const Eigen::VectorXi &source);

void append_vector(Eigen::VectorXd &target,
                          const Eigen::VectorXd &source);

void accumulate_component_diagnostics(
    directional::RemeshDiagnostics &target,
    const directional::RemeshDiagnostics &source,
    const std::size_t componentIndex,
    const bool firstComponent);

void accumulate_component_diagnostics(
    directional::RemeshDiagnostics &target,
    const directional::RemeshDiagnostics &source);

RemeshResult remesh_surface_cell_components_from_cross_field(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const fields::CrossFieldResult &authoritativeCrossField,
    const RemeshOptions &options);

RemeshResult remesh_components_from_raw_cross_field(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const Eigen::MatrixXd &rawCrossField, const RemeshOptions &options);

/**
 * @brief Runs remeshing from raw mesh matrices and a raw 4-RoSy cross field.
 * @param vertices Source vertex positions.
 * @param faces Source triangle indices.
 * @param rawCrossField #F-by-12 raw field.
 * @param options Pipeline options.
 * @return Remeshing result.
 */
RemeshResult remesh_from_raw_cross_field(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const Eigen::MatrixXd &rawCrossField, const RemeshOptions &options = {});

RemeshResult
remesh_from_cross_field_result(const Eigen::MatrixXd &vertices,
                               const Eigen::MatrixXi &faces,
                               const fields::CrossFieldResult &crossField,
                               const RemeshOptions &options = {});

/**
 * @brief Runs remeshing from two direction families per face.
 * @param vertices Source vertex positions.
 * @param faces Source triangle indices.
 * @param primaryDirections Primary ambient/tangent direction per face.
 * @param secondaryDirections Secondary ambient/tangent direction per face.
 * @param options Pipeline options.
 * @return Remeshing result.
 */
RemeshResult
remesh_from_cross_field(const Eigen::MatrixXd &vertices,
                        const Eigen::MatrixXi &faces,
                        const Eigen::MatrixXd &primaryDirections,
                        const Eigen::MatrixXd &secondaryDirections,
                        const RemeshOptions &options = {});

/**
 * @brief Runs remeshing from one direction family per face.
 *
 * The secondary direction is generated as the tangent-plane orthogonal
 * complement of the supplied primary direction.
 *
 * @param vertices Source vertex positions.
 * @param faces Source triangle indices.
 * @param primaryDirections Primary ambient/tangent direction per face.
 * @param options Pipeline options.
 * @return Remeshing result.
 */
RemeshResult
remesh_from_cross_field(const Eigen::MatrixXd &vertices,
                        const Eigen::MatrixXi &faces,
                        const Eigen::MatrixXd &primaryDirections,
                        const RemeshOptions &options = {});

/**
 * @brief Extracts a smooth 4-RoSy cross field and runs the full remeshing pipeline.
 * @param vertices Source vertex positions.
 * @param faces Source triangle indices.
 * @param options Remeshing and direction-normalization options.
 * @return Remeshing result including the automatically extracted raw cross field.
 */
RemeshResult
remesh_from_mesh(const Eigen::MatrixXd &vertices,
                 const Eigen::MatrixXi &faces,
                 const RemeshOptions &options = {});

} // namespace directional::pipeline

#endif // DIRECTIONAL_PIPELINE_REMESH_PIPELINE_H
