// This file is part of Directional, a library for directional field processing.
// Copyright (C) 2026 Amir Vaxman <avaxman@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#pragma once

#ifndef DIRECTIONAL_GEOMETRY_SURFACE_CELL_TRACING_H
#define DIRECTIONAL_GEOMETRY_SURFACE_CELL_TRACING_H

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <queue>
#include <set>
#include <stdexcept>
#include <string>
#include <tuple>
#include <utility>
#include <variant>
#include <vector>

#include <Eigen/Dense>

#include <directional/authority/AuthorityIds.h>
#include <directional/authority/CanonicalRoute.h>
#include <directional/authority/FieldTransportAtlas.h>
#include <directional/authority/ExactSourcePath.h>
#include <directional/authority/GridAutomorphism.h>
#include <directional/fields/CrossField.h>
#include <directional/geometry/ReliefTopology.h>
#include <directional/geometry/SourceTopologyRegions.h>

namespace directional {
class TriMesh;
}

namespace directional::geometry {

class GlobalTopologyPlan;
struct GlobalTopologyArc;
class GlobalConformityBaselinePlan;

enum class SurfaceSeedProvenance : int {
  Boundary = 0,
  Feature = 1,
  Singularity = 2,
  ReliefCritical = 3,
  Separatrix = 4,
  Anchor = 5,
  AdaptiveFarthest = 6,
};

enum class TraceTerminationReason : int {
  Boundary = 0,
  Feature = 1,
  Captured = 2,
  Singularity = 3,
  RepeatedState = 4,
  Budget = 5,
  Degenerate = 6,
  FieldMetadata = 7,
  SourceSheet = 8,
};

enum class CellRejectionReason : int {
  Accepted = 0,
  Closure = 1,
  Barrier = 2,
  Degenerate = 3,
  SourceSheet = 4,
  FieldMetadata = 5,
  SelfIntersection = 6,
  Inverted = 7,
  DuplicateCorner = 8,
  OutOfSize = 9,
  HardRailCrossing = 10,
};

enum class SurfaceCellRailKind : int {
  Boundary = 0,
  HardFeature = 1,
};

struct SurfaceTracePoint {
  int face = -1;
  Eigen::RowVector3d barycentric = Eigen::RowVector3d::Zero();
  // Exact source support: a vertex, an edge point at its canonical parameter,
  // or a face interior point. Set only by a producer that holds the exact value
  // (a vertex is an exact corner). The binary64 barycentric is a rounded view and
  // never sets it. Empty when the producer has no exact source.
  std::optional<authority::ExactSourcePoint> exactPoint;
};

struct SurfaceCellRailSample {
  int sourceFace = -1;
  int sourceEdge = -1;
  double parameter = 0.0;
  double railParameter = 0.0;
  Eigen::RowVector3d barycentric = Eigen::RowVector3d::Zero();
  Eigen::RowVector3d position = Eigen::RowVector3d::Zero();
};

struct SurfaceCellRail {
  explicit SurfaceCellRail(authority::HardRailId railId) : id(railId) {}

  authority::HardRailId id;
  SurfaceCellRailKind kind = SurfaceCellRailKind::Boundary;
  int curveId = -1;
  int component = -1;
  bool closed = false;
  std::vector<int> sourceVertices;
  std::vector<authority::SourceEdgeTopologyKey> sourceEdges;
  std::vector<SurfaceCellRailSample> samples;
};


enum class FieldAlignedCurveNetworkErrorCode : int {
  InvalidSourceBinding = 0,
  InvalidAtlasBinding = 1,
  DuplicateRailId = 2,
  InvalidRailGeometry = 3,
  MissingMandatoryEdge = 4,
  DuplicateMandatoryEdge = 5,
  ForeignMandatoryEdge = 6,
  MandatoryKindMismatch = 7,
  MandatoryOwnerMismatch = 8,
  InvalidSingularityBinding = 9,
  InvalidSingularityPortCount = 10,
  InvalidSingularityPortOwnership = 11,
  InvalidCandidateTraceBinding = 12,
  InvalidCandidateTraceTransport = 13,
  InvalidNetworkEventBinding = 14,
  InvalidNetworkEventIncidence = 15,
  InvalidNetworkTerminalOwnership = 16,
  BranchDirectionNotBarycentric = 17,
  BranchContinuationNoOutflow = 18,
  BranchContinuationDegenerateEntry = 19,
  BranchContinuationMinimizerImpossible = 20,
  BranchContinuationOutsideOutflowSet = 21,
  BoundaryPointParameterOutOfRange = 22,
  BoundaryPointEdgeNotIncidentToFace = 23,
  VertexTransitSectorUnresolved = 24,
  // Retired production rejection. Grazing is now a classified continuation
  // and this value is retained only for stable historical diagnostics.
  BranchTransportFlowDisagreement = 25,
  TraceStateCycleDetected = 26,
  TraceStepBudgetExhausted = 27,
  BranchGrazingSlideDirectionAmbiguous = 28,
  // A trace re-entered a position-free (face, branch, incoming carrier) state
  // more times than a terminating trace ever needs. Until crash-on-contact
  // (docs/DESIGN.md, motorcycle-graph decomposition) is produced by A2a, this is the sound combinatorial
  // stand-in for it: it is exact, position-free, and never a tolerance.
  TraceCombinatorialRecurrenceExceeded = 29,
  // An exact continuation value grew past the deterministic magnitude policy.
  // Independent backstop for a circulation that never repeats a combinatorial
  // state; it declines to answer rather than answering approximately.
  BranchContinuationExactMagnitudeExceeded = 30,
  // The vertex-transit producer could not construct its first exact state.
  // Appended for Amendment 19; existing numeric values remain frozen.
  VertexTransitSeedUnavailable = 31,
  // The transit walk was seeded but no state reached the sector predicates.
  // Appended for Amendment 19; existing numeric values remain frozen.
  VertexTransitWalkUnexamined = 32,
  // Amendment 22: the admissible open star ends before the intrinsic
  // half-cone continuation.
  VertexStarTruncatedBeforeContinuation = 33,
  // Amendment 22: an incident source triangle has zero or pi vertex angle.
  VertexStarDegenerateSector = 34,
  // Amendment 23: exact algebraic election is bounded by the published fan
  // length budget and fails closed above it.
  VertexStarExactBudgetExceeded = 35,
  // Thin-strip collapse (requested by make_collapsing_thin_strips): a
  // strip that matches the collapse pattern cannot be removed without touching
  // a mandatory edge, merging two singularities, or dropping evidence another
  // trace depends on. The condition names the refusal.
  StripCollapseRefused = 36,
  // SCRATCH TRIAL (CLAUDE_TRIAL_CORNER_NODES): a line stopping on a sharp edge does not cross it.
  ContactLineAlongEdge = 37,
  // SCRATCH TRIAL (CLAUDE_TRIAL_CORNER_NODES): a line stopping on a sharp edge ends in a face that
  // does not carry that edge as a tangent boundary.
  ContactEdgeNotInLastFace = 38,
};

// Diagnostic-only discriminator for distinct producer conditions that retain
// the frozen FieldAlignedCurveNetworkErrorCode::InvalidNetworkTerminalOwnership
// or InvalidCandidateTraceBinding authority. Values are additive observations
// only; they must never select tracing, ownership, or termination behavior.
enum class FieldAlignedCurveNetworkErrorCondition : std::uint8_t {
  SingularityTerminationTraceIncomplete = 0,
  SingularityTerminationPortOwnershipMismatch = 1,
  BarrierTerminationTraceIncomplete = 2,
  BarrierTerminationMandatoryEdgeMissing = 3,
  ContactFirstProposalMissing = 4,
  ContactSecondProposalMissing = 5,
  ContactActiveWallCannotBeShortened = 6,
  ContactExactTieAgainstRetiredWall = 7,
  TraceQueueEmpty = 8,
  TraceTerminalKindInvalid = 9,
  FinalizeBarrierMandatoryEdgeMissing = 10,
  FinalizeLoopClosureUnavailable = 11,
  SingularityTerminationBarrierAbsorbedNodeMissing = 12,
  // DESIGN 7.2 Amendment 35: step 7 deletes a port trace whose separatrix
  // another trace's arrival realizes, and rejects the claims it cannot apply.
  CoTraceDeletionArrivalMatchesNoPort = 13,
  CoTraceDeletionArrivalMatchesSeveralPorts = 14,
  CoTraceDeletionPortClaimedTwice = 15,
  CoTraceDeletionClaimedTraceArrives = 16,
  CoTraceDeletionKeptTraceEndsOnDeletedTrace = 17,
  // Retraced-trace remap (InvalidCandidateTraceBinding): the exact contact
  // point already names another node, or the node names another contact point.
  RetracedContactPointNamesOtherNode = 18,
  RetracedNodeNamesOtherContactPoint = 19,
  // Arrival order overlaps at the local width limit: the contact is refused.
  ContactArrivalOrderUnresolvedAtWidthLimit = 20,
  // Thin-strip collapse refusals (StripCollapseRefused).
  StripCollapseMandatoryInvolved = 21,
  StripCollapseSingularMerge = 22,
  StripCollapseSharedContactNode = 23,
  StripCollapseStruckTraceDropped = 24,
  StripCollapsePartnerAmbiguous = 25,
  StripCollapseCaptureGeometry = 26,
  // The removal left the network inconsistent with its own invariants.
  StripCollapseInvariantBroken = 27,
  // Scratch launch selection: a sector's interior directions do not match its quarter turns.
  TrialLaunchSectorCountMismatch = 28,
  // Scratch launch selection: a launch ray lies in no sector of its corner.
  TrialLaunchFaceUnassigned = 29,
};

/** Scratch: one sector of the boundary field at a corner, with the fan faces it spans. */
struct TrialLaunchSector {
  authority::SourceVertexId vertex;
  std::optional<int> gap;
  std::vector<authority::SourceFaceTopologyKey> faces;
  // Exact branch the reader assigns to each sharp edge of the sector, in each face on either side.
  std::vector<std::pair<authority::SourceFaceTopologyKey, int>> sharpBranches;
  // Scratch trial: the field branch carried through the sector walk in each face (reader frame).
  std::vector<std::pair<authority::SourceFaceTopologyKey, int>> carried;
  // SCRATCH TRIAL: the sector's sharp edges as vertex index pairs. `fromEdge` is where the walk's
  // counter-clockwise wedge starts (quarter-turn number 0); `toEdge` is where it ends (number gap).
  std::pair<std::size_t, std::size_t> fromEdge{0U, 0U};
  std::pair<std::size_t, std::size_t> toEdge{0U, 0U};
};
void set_trial_launch_sectors(std::vector<TrialLaunchSector> sectors);
[[nodiscard]] const std::vector<TrialLaunchSector> &trial_launch_sectors();

struct FieldAlignedTraceStepDiagnostic {
  authority::SourceFaceTopologyKey sourceFace;
  authority::FieldBranch branch;
  std::optional<authority::SourceEdgeTopologyKey> incomingCarrier;
  authority::ExactUnitParameter entryParameter;

  auto operator<=>(const FieldAlignedTraceStepDiagnostic &) const = default;
};

enum class FieldVertexArrivalMode : std::uint8_t {
  FaceInterior = 0,
  EdgeTransit = 1,
};

inline constexpr std::size_t kVertexStarExactFanLengthBudget = 16U;

enum class VertexStarDecisionKernelRoute : std::uint8_t {
  Filter = 0,
  ExactFallback = 1,
  RationalShortCircuit = 2,
  NotRun = 3,
};

enum class VertexStarTransitState : std::uint8_t {
  Owner = 0,
  TruncatedBeforeContinuation = 1,
  DegenerateSector = 2,
  ExactBudgetExceeded = 3,
  SeedUnavailable = 4,
};

struct VertexStarRaySeed {
  authority::SourceVertexId sourceVertex;
  authority::SourceFaceTopologyKey arrivalFace;
  authority::FieldBranch arrivalBranch;
  authority::FieldBranchDirection arrivalRay;
  FieldVertexArrivalMode arrivalMode = FieldVertexArrivalMode::FaceInterior;
  bool onRadialRay = false;
  std::optional<authority::SourceVertexId> radialRay;
  std::optional<authority::TraceId> provenanceTrace;
  std::optional<std::size_t> provenanceEvent;

  auto operator<=>(const VertexStarRaySeed &) const = default;
};

struct VertexStarSectorAudit {
  authority::SourceFaceTopologyKey sourceFace;
  authority::FieldBranch branch;
  authority::SourceVertexId nextRadialVertex;
  authority::SourceVertexId previousRadialVertex;
  authority::FieldExactRational dot;
  authority::FieldExactRational normProduct;
  authority::FieldExactRational crossSquared;
  bool eligibleForElection = false;
  bool containsContinuation = false;
  bool candidateRepresentativeInOwnSector = false;

  auto operator<=>(const VertexStarSectorAudit &) const = default;
};

struct VertexStarTransitAudit {
  std::optional<VertexStarRaySeed> seed;
  VertexStarDecisionKernelRoute kernelRoute =
      VertexStarDecisionKernelRoute::NotRun;
  VertexStarTransitState state = VertexStarTransitState::SeedUnavailable;
  std::size_t fanLength = 0U;
  std::size_t exactFanLengthBudget = kVertexStarExactFanLengthBudget;
  bool closedFan = false;
  std::string truncationReason;
  std::string coneAngleDefinition = "sum(acos(D/sqrt(P)))";
  std::vector<VertexStarSectorAudit> sectors;
  std::size_t ownerCardinality = 0U;
  std::optional<authority::SourceFaceTopologyKey> ownerFace;
  std::optional<authority::FieldBranch> ownerBranch;
  bool onRadialRay = false;
  std::optional<authority::SourceVertexId> radialRay;

  auto operator<=>(const VertexStarTransitAudit &) const = default;
};

enum class FieldVertexTransitStateOutcome : std::uint8_t {
  Evaluated = 0,
  SeedFrameUnavailable = 1,
  SeedAuthorityMismatch = 2,
  SeedBranchPairingMissing = 3,
  SeedBranchPairingAmbiguous = 4,
  StateFrameUnavailable = 5,
  StateAuthorityMismatch = 6,
  StateBranchPairingMissing = 7,
  StateBranchPairingAmbiguous = 8,
  StateSourceFaceRowUnavailable = 9,
  DirectedTransportUnavailable = 10,
  TransportTargetFrameUnavailable = 11,
  TransportTargetAuthorityMismatch = 12,
  TransportTargetBranchPairingMissing = 13,
  TransportTargetBranchPairingAmbiguous = 14,
  SeedDirectionNotBarycentric = 15,
  StateRepresentativeDirectionNotBarycentric = 16,
  StateIncomingDirectionNotBarycentric = 17,
  TransportTargetDirectionNotBarycentric = 18,
  DuplicateStateSuppressed = 19,
  SeedArrivalFaceRowUnavailable = 20,
  SeedDirectionOutsideClosedWedge = 21,
};

struct FieldVertexTransitStateDiagnostic {
  authority::SourceFaceTopologyKey sourceFace;
  authority::FieldBranch branch;
  std::optional<authority::FieldBranchDirection> representativeDirection;
  std::optional<authority::FieldBranchDirection> incomingDirection;
  std::optional<authority::SourceEdgeTopologyKey> transportEdge;
  std::vector<authority::SourceEdgeTopologyKey> transportPath;
  int composedQuarterTurn = 0;
  FieldVertexTransitStateOutcome outcome =
      FieldVertexTransitStateOutcome::Evaluated;
  bool eligibleForElection = false;
  bool representativeInSector = false;
  bool incomingInSector = false;

  auto operator<=>(const FieldVertexTransitStateDiagnostic &) const = default;
};

struct FieldAlignedCurveNetworkError {
  FieldAlignedCurveNetworkErrorCode code =
      FieldAlignedCurveNetworkErrorCode::InvalidSourceBinding;
  std::optional<FieldAlignedCurveNetworkErrorCondition> condition;
  std::optional<authority::SourceVertexId> sourceVertex;
  std::optional<authority::SourceEdgeTopologyKey> sourceEdge;
  std::optional<authority::HardRailId> rail;
  std::optional<authority::FieldSingularityId> singularity;
  std::optional<authority::SourceFaceTopologyKey> sourceFace;
  std::optional<authority::SourceFaceTopologyKey> relatedSourceFace;
  std::optional<authority::FieldBranch> branch;
  std::optional<authority::FieldBranch> relatedBranch;
  std::optional<authority::TopologyRegionId> topologyRegion;
  std::optional<FieldVertexArrivalMode> vertexArrivalMode;
  std::optional<int> signedLift;
  std::optional<authority::ExactUnitParameter> parameter;
  std::vector<authority::FieldExactRational> exactValues;
  std::vector<authority::SourceEdgeTopologyKey> publishedEdges;
  std::vector<authority::SourceFaceTopologyKey> publishedFaces;
  std::vector<FieldVertexTransitStateDiagnostic> vertexTransitStates;
  std::optional<VertexStarTransitAudit> vertexStarTransit;
  std::optional<authority::SourceVertexId> traceSeedVertex;
  std::optional<authority::FieldSingularityId> traceSeedSingularity;
  std::vector<FieldAlignedTraceStepDiagnostic> traceHistory;
  std::optional<std::size_t> traceSteps;
  std::optional<std::size_t> traceStepBudget;
  std::optional<std::size_t> traceCombinatorialVisits;
  std::optional<std::size_t> traceCombinatorialVisitAllowance;

  auto operator<=>(const FieldAlignedCurveNetworkError &) const = default;
};

struct FieldAlignedCurveNetworkNode {
  FieldAlignedCurveNetworkNode(authority::NetworkNodeId nodeId,
                               authority::SourceVertexId vertex)
      : id(nodeId), sourceVertex(vertex) {}

  authority::NetworkNodeId id;
  authority::SourceVertexId sourceVertex;

  auto operator<=>(const FieldAlignedCurveNetworkNode &) const = default;
};

/** SCRATCH TRIAL: where a launch line sits in its corner sector: `quarterTurns` counter-clockwise from
 *  the sector's `fromEdge`, strictly between 0 and the sector's quarter turns (toward `toEdge`). */
struct TrialLaunchNumber {
  std::pair<std::size_t, std::size_t> fromEdge{0U, 0U};
  std::pair<std::size_t, std::size_t> toEdge{0U, 0U};
  int quarterTurns = 0;

  auto operator<=>(const TrialLaunchNumber &) const = default;
};

/** SCRATCH TRIAL: the number of a line that is in `face` at `vertex` with atlas branch `atlasBranch`,
 *  counted in the vertex's sector that holds `face`; nothing when the face is in no sector or the number
 *  is not strictly inside it. The launch selection and the corner reader share this. */
[[nodiscard]] std::optional<TrialLaunchNumber> trial_number_in_sector(
    std::size_t vertex, const authority::SourceFaceTopologyKey &face, int atlasBranch, std::string *reason = nullptr);

struct FieldAlignedSingularityPort {
  FieldAlignedSingularityPort(
      authority::SingularityPortId portId,
      authority::FieldSingularityId singularityId,
      authority::NetworkNodeId nodeId, authority::SourceVertexId vertex,
      authority::SourceComponentId component,
      authority::TopologyRegionId topologyRegion, int index, int portOrdinal)
      : id(portId), singularity(singularityId), node(nodeId),
        sourceVertex(vertex), sourceComponent(component),
        sourceTopologyRegion(topologyRegion), indexNumerator(index),
        ordinal(portOrdinal) {}

  authority::SingularityPortId id;
  authority::FieldSingularityId singularity;
  authority::NetworkNodeId node;
  authority::SourceVertexId sourceVertex;
  authority::SourceComponentId sourceComponent;
  authority::TopologyRegionId sourceTopologyRegion;
  int indexNumerator = 0;
  int ordinal = 0;
  // SCRATCH TRIAL: the launch number of a scratch launch port (absent otherwise).
  std::optional<TrialLaunchNumber> trialLaunch;

  auto operator<=>(const FieldAlignedSingularityPort &) const = default;
};

struct FieldAlignedCandidateTraceTransition {
  FieldAlignedCandidateTraceTransition(
      authority::SourceEdgeTopologyKey sourceEdgeValue,
      authority::SourceFaceTopologyKey fromFaceValue,
      authority::SourceFaceTopologyKey toFaceValue,
      authority::FieldDirectedBranchTransport directedValue)
      : sourceEdge(std::move(sourceEdgeValue)),
        fromFace(std::move(fromFaceValue)), toFace(std::move(toFaceValue)),
        directed(std::move(directedValue)) {}

  authority::SourceEdgeTopologyKey sourceEdge;
  authority::SourceFaceTopologyKey fromFace;
  authority::SourceFaceTopologyKey toFace;
  authority::FieldDirectedBranchTransport directed;

  auto operator<=>(const FieldAlignedCandidateTraceTransition &) const = default;
};

struct FieldAlignedCandidateTraceSegment {
  FieldAlignedCandidateTraceSegment(
      authority::SourceFaceTopologyKey faceValue,
      authority::FieldBranch branchValue,
      authority::FieldBoundaryPoint entryPointValue,
      std::optional<authority::SourceEdgeTopologyKey> incomingCarrierValue,
      authority::SourceEdgeTopologyKey outgoingCarrierValue,
      std::optional<FieldAlignedCandidateTraceTransition> entryTransportValue)
      : sourceFace(std::move(faceValue)), branch(branchValue),
        entryPoint(std::move(entryPointValue)),
        incomingCarrier(std::move(incomingCarrierValue)),
        outgoingCarrier(std::move(outgoingCarrierValue)),
        entryTransport(std::move(entryTransportValue)) {}

  authority::SourceFaceTopologyKey sourceFace;
  authority::FieldBranch branch;
  authority::FieldBoundaryPoint entryPoint;
  std::optional<authority::SourceEdgeTopologyKey> incomingCarrier;
  authority::SourceEdgeTopologyKey outgoingCarrier;
  std::optional<FieldAlignedCandidateTraceTransition> entryTransport;
  // Point of outgoingCarrier where the trace reaches the carrier and starts
  // sliding along it to edgeTransitExit; the slide length is measured from
  // it. Set together with edgeTransitExit. Not part of the candidate digest:
  // it comes from the same exact face-exit decision as outgoingCarrier.
  std::optional<authority::FieldBoundaryPoint> edgeTransitEntry;
  std::optional<authority::FieldBoundaryPoint> edgeTransitExit;

  auto operator<=>(const FieldAlignedCandidateTraceSegment &) const = default;
};

struct FieldAlignedTerminalContact {
  authority::SourceFaceTopologyKey sourceFace;
  std::array<authority::FieldExactRational, 3> barycentric{};
  authority::TraceId struckTrace;
  std::size_t struckSegmentIndex = 0U;
  // The contact's point on a shared source edge, set only when the
  // carrier-contact rule produced it; `sourceFace`/`barycentric` hold the
  // same point in the ending segment's face. Not yet produced.
  std::optional<authority::FieldBoundaryPoint> carrierLocus{};

  auto operator<=>(const FieldAlignedTerminalContact &) const = default;
};

struct FieldAlignedLimitCycleTermination {
  authority::SourceFaceTopologyKey sourceFace;
  authority::FieldBranch branch;
  std::optional<authority::SourceEdgeTopologyKey> incomingCarrier;
  authority::FieldBoundaryPoint entryPoint;

  auto operator<=>(const FieldAlignedLimitCycleTermination &) const = default;
};

struct FieldAlignedCandidateTrace {
  FieldAlignedCandidateTrace(
      authority::TraceId traceId, authority::SingularityPortId portId,
      authority::FieldSingularityId singularityId,
      authority::SourceVertexId sourceVertexValue,
      authority::SourceComponentId sourceComponentValue,
      authority::TopologyRegionId sourceTopologyRegionValue)
      : id(traceId), port(portId), singularity(singularityId),
        sourceVertex(sourceVertexValue), sourceComponent(sourceComponentValue),
        sourceTopologyRegion(sourceTopologyRegionValue) {}

  authority::TraceId id;
  authority::SingularityPortId port;
  authority::FieldSingularityId singularity;
  authority::SourceVertexId sourceVertex;
  authority::SourceComponentId sourceComponent;
  authority::TopologyRegionId sourceTopologyRegion;
  std::vector<FieldAlignedCandidateTraceSegment> segments;
  std::optional<authority::SourceEdgeTopologyKey> terminalBarrier;
  std::optional<authority::FieldBoundaryPoint> terminalPoint;
  std::optional<authority::FieldSingularityId> terminalSingularity;
  std::optional<FieldAlignedTerminalContact> terminalContact;
  std::optional<FieldAlignedLimitCycleTermination> terminalLimitCycle;
  // The opposite departure port owned by this arrival after exact retrace selection.
  std::optional<authority::SingularityPortId> arrivalPort;

  auto operator<=>(const FieldAlignedCandidateTrace &) const = default;
};

enum class FieldTraceArrivalPriority : std::uint8_t {
  ArcLengthFiltered = 0,
  StepCount = 1,
};

enum class FieldAlignedNetworkEventKind : std::uint8_t {
  SingularityPortOrigin = 0,
  FirstContact = 1,
  TraceIntersection = 2,
  MandatoryBarrierTermination = 3,
  SingularityTermination = 4,
  SingularityPortJunction = 5,
  TraceSelfClosure = 6,
  LimitCycleTermination = 7,
};

enum class FieldAlignedTraceEventRole : std::uint8_t {
  Interior = 0,
  Origin = 1,
  Terminal = 2,
};

struct FieldAlignedNetworkEventIncidence {
  FieldAlignedNetworkEventIncidence(
      authority::TraceId traceValue, authority::SingularityPortId sourcePortValue,
      FieldAlignedTraceEventRole roleValue)
      : trace(traceValue), sourcePort(sourcePortValue), role(roleValue) {}

  authority::TraceId trace;
  authority::SingularityPortId sourcePort;
  FieldAlignedTraceEventRole role = FieldAlignedTraceEventRole::Interior;

  auto operator<=>(const FieldAlignedNetworkEventIncidence &) const = default;
};

struct FieldAlignedNetworkEvent {
  FieldAlignedNetworkEvent(
      authority::NetworkNodeId nodeValue, FieldAlignedNetworkEventKind kindValue,
      authority::SourceFaceTopologyKey sourceFaceValue,
      std::optional<authority::SourceEdgeTopologyKey> sourceEdgeValue,
      std::vector<FieldAlignedNetworkEventIncidence> incidencesValue)
      : node(nodeValue), kind(kindValue), sourceFace(std::move(sourceFaceValue)),
        sourceEdge(std::move(sourceEdgeValue)),
        incidences(std::move(incidencesValue)) {}

  authority::NetworkNodeId node;
  FieldAlignedNetworkEventKind kind =
      FieldAlignedNetworkEventKind::FirstContact;
  authority::SourceFaceTopologyKey sourceFace;
  std::optional<authority::SourceEdgeTopologyKey> sourceEdge;
  std::vector<FieldAlignedNetworkEventIncidence> incidences;

  auto operator<=>(const FieldAlignedNetworkEvent &) const = default;
};

struct FieldAlignedMandatoryEdge {
  FieldAlignedMandatoryEdge(
      authority::NetworkEdgeId edgeId, authority::HardRailId railId,
      authority::SourceEdgeTopologyKey sourceEdgeValue,
      SurfaceCellRailKind edgeKind, authority::NetworkNodeId first,
      authority::NetworkNodeId second,
      authority::SourceComponentId component,
      std::vector<authority::TopologyRegionId> topologyRegions)
      : id(edgeId), rail(railId), sourceEdge(std::move(sourceEdgeValue)),
        kind(edgeKind), firstNode(first), secondNode(second),
        sourceComponent(component),
        sourceTopologyRegions(std::move(topologyRegions)) {}

  authority::NetworkEdgeId id;
  authority::HardRailId rail;
  authority::SourceEdgeTopologyKey sourceEdge;
  SurfaceCellRailKind kind = SurfaceCellRailKind::Boundary;
  authority::NetworkNodeId firstNode;
  authority::NetworkNodeId secondNode;
  authority::SourceComponentId sourceComponent;
  std::vector<authority::TopologyRegionId> sourceTopologyRegions;

  auto operator<=>(const FieldAlignedMandatoryEdge &) const = default;
};

/** A thin strip removed by the target-length collapse of the canonical layout. */
struct FieldAlignedStripCollapse {
  /** The dropped striker, which is no longer a trace of the network. */
  authority::TraceId removedTrace;
  /** The kept striker, which now ends at the singular vertex that captured it. */
  authority::TraceId keptTrace;
  /** The largest distance from a side's vertex to the other side, in source units. */
  double separation = 0.0;
  /** The target edge length the strip was tested against, in source units. */
  double threshold = 0.0;

  auto operator<=>(const FieldAlignedStripCollapse &) const = default;
};

/**
 * A short connector joined by the target-length layout: two traced lines that stopped on opposite
 * sides of a third line, closer together than the requested quad size. The join is recorded in the
 * network (see FieldAlignedCurveNetwork::connector_joins).
 */
struct FieldAlignedConnectorJoin {
  /** The line that the two stops end on. */
  authority::TraceId struckTrace;
  /** The first of the two stopping lines, in the network's trace order. */
  authority::TraceId firstTrace;
  /** The second of the two stopping lines, in the network's trace order. */
  authority::TraceId secondTrace;
  /** The distance between the two stops, in source units. */
  double separation = 0.0;
  /** The requested quad size the pair was tested against, in source units. */
  double requestedLength = 0.0;

  auto operator<=>(const FieldAlignedConnectorJoin &) const = default;
};

/**
 * Mutable representation snapshot accepted only by the checked construction
 * seam. It is not semantic authority and is exposed solely for independent
 * tamper/negative contracts.
 */
struct FieldAlignedCurveNetworkCandidate {
  std::vector<FieldAlignedCurveNetworkNode> nodes;
  std::vector<FieldAlignedSingularityPort> singularityPorts;
  std::vector<FieldAlignedMandatoryEdge> mandatoryEdges;
  std::vector<FieldAlignedCandidateTrace> candidateTraces;
  std::vector<FieldAlignedNetworkEvent> events;
  FieldTraceArrivalPriority arrivalPriority =
      FieldTraceArrivalPriority::ArcLengthFiltered;
  // Exact construction provenance. These bind validation snapshots to the
  // source/atlas instances that produced them; they are intentionally not the
  // network semantic identity.
  std::uint64_t sourceDigest = 0U;
  std::uint64_t atlasDigest = 0U;

  // Construction-only policy provenance. This keeps legal no-port
  // BarrierAbsorbed arrivals distinct from inconsistent missing Emit ports.
  // It is not part of the published network semantic identity.
  std::map<authority::FieldSingularityId,
           authority::FieldSingularityFact::PortPolicy>
      singularityPortPolicies;
  // Strips removed by the target-length collapse, in removal order.
  std::vector<FieldAlignedStripCollapse> stripCollapses;
  // Short connectors joined by the target-length layout, in join order.
  std::vector<FieldAlignedConnectorJoin> connectorJoins;
};

class FieldAlignedCurveNetworkBuildResult;

/**
 * Immutable A2a ownership/tracing product. Construction is the only writer;
 * CP3b extends accepted branch-consistent candidate traces with a typed
 * first-contact/intersection/termination event graph. Global topology
 * selection, region emission, and schedules remain later-stage authority.
 */
class FieldAlignedCurveNetwork {
public:
  [[nodiscard]] static FieldAlignedCurveNetworkBuildResult make(
      const TriMesh &sourceMesh,
      const SourceTopologyRegions &sourceAuthority,
      const authority::FieldTransportAtlas &fieldTransportAtlas,
      const std::vector<SurfaceCellRail> &authoritativeRails);

  // `make` with the thin-strip collapse of the canonical layout at the target
  // edge length `targetLength` (source units; see
  // `surface_cell_tracing_detail::field_aligned_collapse_thin_strips`). A
  // refused collapse returns its StripCollapseRefused error. With `joinShortConnectors`, opposite
  // stops closer than `targetLength` are also joined into crossings (see
  // `surface_cell_tracing_detail::field_aligned_join_crossing_stops`).
  [[nodiscard]] static FieldAlignedCurveNetworkBuildResult
  make_collapsing_thin_strips(
      const TriMesh &sourceMesh,
      const SourceTopologyRegions &sourceAuthority,
      const authority::FieldTransportAtlas &fieldTransportAtlas,
      const std::vector<SurfaceCellRail> &authoritativeRails,
      double targetLength, bool joinShortConnectors = false);

  // `deleteClaimedCoTraces` selects the canonical derivation the candidate is
  // validated against and published from (see
  // `diagnose_with_arrival_priority`). Production keeps the default; false
  // only observes the traced network in tests and diagnostics.
  // `stripCollapseLength` and `joinShortConnectors` must match the values used to produce the
  // candidate.
  [[nodiscard]] static FieldAlignedCurveNetworkBuildResult make_from_candidate(
      const TriMesh &sourceMesh,
      const SourceTopologyRegions &sourceAuthority,
      const authority::FieldTransportAtlas &fieldTransportAtlas,
      const std::vector<SurfaceCellRail> &authoritativeRails,
      FieldAlignedCurveNetworkCandidate candidate,
      bool deleteClaimedCoTraces = true,
      std::optional<double> stripCollapseLength = std::nullopt,
      bool joinShortConnectors = false);

  // Diagnostic/offline comparison surface only. Production `make` has no
  // priority parameter and always selects ArcLengthFiltered.
  // `stopAtLaterSlideEntry` stages the slide-entry stop: a pending trace whose
  // entry crossing lies strictly inside another trace's slide, reached later
  // than that trace reaches it, stops at the crossing before entering
  // (`field_aligned_slide_entry_stops_moving_trace`). Production `make` never
  // stops there.
  // `deleteClaimedCoTraces` applies DESIGN 7.2 Amendment 35 after the exact
  // retrace selection (`surface_cell_tracing_detail::
  // field_aligned_delete_claimed_co_traces`). Production default true; false
  // only observes the traced network in tests and diagnostics.
  [[nodiscard]] static FieldAlignedCurveNetworkBuildResult
  diagnose_with_arrival_priority(
      const TriMesh &sourceMesh,
      const SourceTopologyRegions &sourceAuthority,
      const authority::FieldTransportAtlas &fieldTransportAtlas,
      const std::vector<SurfaceCellRail> &authoritativeRails,
      FieldTraceArrivalPriority priority, bool stopAtLaterSlideEntry = false,
      bool deleteClaimedCoTraces = true);

  [[nodiscard]] const std::vector<FieldAlignedCurveNetworkNode> &nodes() const
      noexcept {
    return nodes_;
  }
  [[nodiscard]] const std::vector<FieldAlignedSingularityPort> &
  singularity_ports() const noexcept {
    return singularityPorts_;
  }
  [[nodiscard]] const std::vector<FieldAlignedMandatoryEdge> &
  mandatory_edges() const noexcept {
    return mandatoryEdges_;
  }
  [[nodiscard]] const std::vector<FieldAlignedCandidateTrace> &
  candidate_traces() const noexcept {
    return candidateTraces_;
  }
  [[nodiscard]] const std::vector<FieldAlignedNetworkEvent> &events() const
      noexcept {
    return events_;
  }
  [[nodiscard]] FieldTraceArrivalPriority arrival_priority() const noexcept {
    return arrivalPriority_;
  }

  [[nodiscard]] const FieldAlignedMandatoryEdge *find_mandatory_edge(
      const authority::SourceEdgeTopologyKey &sourceEdge) const noexcept;
  [[nodiscard]] bool
  has_singularity(authority::SourceVertexId sourceVertex) const noexcept;
  [[nodiscard]] std::optional<int> singularity_index_numerator(
      authority::SourceVertexId sourceVertex) const noexcept;
  [[nodiscard]] std::size_t singularity_port_count(
      authority::SourceVertexId sourceVertex) const noexcept;
  [[nodiscard]] std::vector<authority::SourceVertexId>
  singularity_vertices() const;

  [[nodiscard]] FieldAlignedCurveNetworkCandidate validation_candidate() const;
  [[nodiscard]] std::uint64_t source_digest() const noexcept {
    return sourceDigest_;
  }
  [[nodiscard]] std::uint64_t atlas_digest() const noexcept {
    return atlasDigest_;
  }
  [[nodiscard]] std::uint64_t semantic_digest() const noexcept {
    return semanticDigest_;
  }
  [[nodiscard]] const std::vector<FieldAlignedStripCollapse> &strip_collapses()
      const noexcept {
    return stripCollapses_;
  }
  [[nodiscard]] const std::vector<FieldAlignedConnectorJoin> &connector_joins()
      const noexcept {
    return connectorJoins_;
  }

private:
  friend class FieldAlignedCurveNetworkBuildResult;

  // `make` and `make_collapsing_thin_strips`; `stripCollapseLength` absent
  // leaves the canonical layout unchanged.
  [[nodiscard]] static FieldAlignedCurveNetworkBuildResult
  make_with_strip_collapse(
      const TriMesh &sourceMesh,
      const SourceTopologyRegions &sourceAuthority,
      const authority::FieldTransportAtlas &fieldTransportAtlas,
      const std::vector<SurfaceCellRail> &authoritativeRails,
      std::optional<double> stripCollapseLength, bool joinShortConnectors);

  // Publishes `published`, a canonical derivation of the inputs or a candidate
  // that passed the rule check against one. The digests bind the network to them.
  [[nodiscard]] static FieldAlignedCurveNetworkBuildResult publish_canonical(
      const SourceTopologyRegions &sourceAuthority,
      const authority::FieldTransportAtlas &fieldTransportAtlas,
      FieldAlignedCurveNetworkCandidate published);

  FieldAlignedCurveNetwork(
      std::vector<FieldAlignedCurveNetworkNode> nodes,
      std::vector<FieldAlignedSingularityPort> singularityPorts,
      std::vector<FieldAlignedMandatoryEdge> mandatoryEdges,
      std::vector<FieldAlignedCandidateTrace> candidateTraces,
      std::vector<FieldAlignedNetworkEvent> events,
      FieldTraceArrivalPriority arrivalPriority,
      std::uint64_t sourceDigest, std::uint64_t atlasDigest,
      std::uint64_t semanticDigest,
      std::vector<FieldAlignedStripCollapse> stripCollapses,
      std::vector<FieldAlignedConnectorJoin> connectorJoins)
      : nodes_(std::move(nodes)), singularityPorts_(std::move(singularityPorts)),
        mandatoryEdges_(std::move(mandatoryEdges)),
        candidateTraces_(std::move(candidateTraces)), events_(std::move(events)),
        arrivalPriority_(arrivalPriority), sourceDigest_(sourceDigest),
        atlasDigest_(atlasDigest), semanticDigest_(semanticDigest),
        stripCollapses_(std::move(stripCollapses)),
        connectorJoins_(std::move(connectorJoins)) {}

  std::vector<FieldAlignedCurveNetworkNode> nodes_;
  std::vector<FieldAlignedSingularityPort> singularityPorts_;
  std::vector<FieldAlignedMandatoryEdge> mandatoryEdges_;
  std::vector<FieldAlignedCandidateTrace> candidateTraces_;
  std::vector<FieldAlignedNetworkEvent> events_;
  FieldTraceArrivalPriority arrivalPriority_ =
      FieldTraceArrivalPriority::ArcLengthFiltered;
  std::uint64_t sourceDigest_ = 0U;
  std::uint64_t atlasDigest_ = 0U;
  std::uint64_t semanticDigest_ = 0U;
  std::vector<FieldAlignedStripCollapse> stripCollapses_;
  std::vector<FieldAlignedConnectorJoin> connectorJoins_;
};

class FieldAlignedCurveNetworkBuildResult {
public:
  explicit FieldAlignedCurveNetworkBuildResult(FieldAlignedCurveNetwork network)
      : state_(std::move(network)) {}
  explicit FieldAlignedCurveNetworkBuildResult(FieldAlignedCurveNetworkError error)
      : state_(std::move(error)) {}

  [[nodiscard]] bool has_value() const noexcept {
    return std::holds_alternative<FieldAlignedCurveNetwork>(state_);
  }
  [[nodiscard]] explicit operator bool() const noexcept { return has_value(); }
  [[nodiscard]] const FieldAlignedCurveNetwork &value() const {
    return std::get<FieldAlignedCurveNetwork>(state_);
  }
  [[nodiscard]] FieldAlignedCurveNetwork &value() {
    return std::get<FieldAlignedCurveNetwork>(state_);
  }
  [[nodiscard]] const FieldAlignedCurveNetworkError &error() const {
    return std::get<FieldAlignedCurveNetworkError>(state_);
  }

private:
  std::variant<FieldAlignedCurveNetwork, FieldAlignedCurveNetworkError> state_;
};

[[nodiscard]] const char *field_aligned_curve_network_error_code_name(
    FieldAlignedCurveNetworkErrorCode code) noexcept;
[[nodiscard]] const char *field_aligned_curve_network_error_condition_name(
    FieldAlignedCurveNetworkErrorCondition condition) noexcept;
[[nodiscard]] const char *field_vertex_transit_state_outcome_name(
    FieldVertexTransitStateOutcome outcome) noexcept;
[[nodiscard]] std::uint64_t field_aligned_curve_network_hash(
    const FieldAlignedCurveNetwork &network) noexcept;

/** How a trace's last piece reaches the singular vertex it ends at. */
enum class FieldAlignedArrivalApproach : std::uint8_t {
  FaceInterior = 0,
  RadialEdge = 1,
};

/**
 * A trace that ends at a singularity, and the port of that singularity whose
 * separatrix class its final approach realizes. `port` is empty when no class
 * matches; `portTraced` says whether that port still departs along its own
 * trace.
 */
struct FieldAlignedSingularityArrival {
  authority::TraceId trace;
  authority::FieldSingularityId singularity;
  authority::NetworkNodeId node;
  FieldAlignedArrivalApproach approach = FieldAlignedArrivalApproach::FaceInterior;
  std::optional<authority::SourceEdgeTopologyKey> radialEdge;
  std::optional<authority::SingularityPortId> port;
  bool portTraced = false;

  auto operator<=>(const FieldAlignedSingularityArrival &) const = default;
};

[[nodiscard]] const char *field_aligned_arrival_approach_name(
    FieldAlignedArrivalApproach approach) noexcept;

/**
 * Every trace of `network` that ends at a singularity, in trace order, as
 * classify_field_aligned_candidate_arrivals classifies it against the atlas's
 * singularity rays and port attachments. `port` is set when exactly one port
 * slot matches. Empty when `fieldTransportAtlas` is not the atlas `network`
 * was traced on, a trace's exact path is unavailable, or any arrival matches
 * more than one port slot. Read by no stage.
 */
[[nodiscard]] std::optional<std::vector<FieldAlignedSingularityArrival>>
classify_field_aligned_singularity_arrivals(
    const FieldAlignedCurveNetwork &network,
    const authority::FieldTransportAtlas &fieldTransportAtlas);

/** How many port slots of its singularity an arrival's last piece matches. */
enum class FieldAlignedArrivalPortMatch : std::uint8_t {
  Unique = 0,
  NoPortSlot = 1,
  SeveralPortSlots = 2,
};

/**
 * One arrival of a candidate and how its last piece matches the port slots
 * of the singularity it ends at. `arrival.port` is set only when `match` is
 * Unique and the candidate publishes a port of that singularity with that
 * slot as its ordinal.
 */
struct FieldAlignedCandidateArrival {
  FieldAlignedSingularityArrival arrival;
  FieldAlignedArrivalPortMatch match = FieldAlignedArrivalPortMatch::NoPortSlot;

  auto operator<=>(const FieldAlignedCandidateArrival &) const = default;
};

/**
 * Every trace of `candidate` that ends at a singularity, in trace order.
 * Collects every port slot of that singularity that the last piece matches.
 * A last piece along a radial edge (a slide, or a face piece on the edge)
 * matches the slot of an edge-supported attachment on that edge, of a ray
 * on that edge, and of a class with rays in both faces of the edge. A last
 * piece through a face interior matches the slot of a ray in that face whose
 * branch its own branch runs back along. A slot matched by several rules
 * counts once. `node` is the lowest-id node at the vertex the last piece
 * ends at. Empty when a trace's exact last piece is unavailable or does not
 * end at a node's vertex.
 */
[[nodiscard]] std::optional<std::vector<FieldAlignedCandidateArrival>>
classify_field_aligned_candidate_arrivals(
    const FieldAlignedCurveNetworkCandidate &candidate,
    const std::vector<authority::FieldSingularityRay> &rays,
    const std::vector<authority::FieldSingularityPortAttachment> &attachments);

namespace surface_cell_tracing_detail {
/** The shared coincidence threshold (DESIGN "Coincidence within rounding") of a source vertex or
 *  edge, from its candidate triangles (corner positions) and its own source norm. */
double coincidence_feature_threshold(const std::vector<std::array<Eigen::Vector3d, 3>> &candidates,
                                     double featureNorm);


/** The coincidence threshold (DESIGN "Coincidence within rounding") of a feature, from the corner
 *  positions of its candidate triangles and its own norm. Degenerate candidates add nothing. */
double coincidence_feature_threshold(const std::vector<std::array<Eigen::Vector3d, 3>> &candidates,
                                     double featureNorm);

using FieldVertexArrivalMode = directional::geometry::FieldVertexArrivalMode;

struct FieldAlignedArrivalMeasure {
  std::size_t segmentCount = 0U;
  // Exact arc length: the arrival is the sum of sqrt(radicand) over its
  // pieces, each radicand a non-negative exact squared length.
  std::vector<authority::FieldExactRational> radicands;

  auto operator<=>(const FieldAlignedArrivalMeasure &) const = default;
};

enum class FieldAlignedArrivalOrdering : std::int8_t {
  Earlier = -1,
  // The sums are exactly equal.
  ExactTie = 0,
  Later = 1,
  // Sums still overlap at the local width limit. Not a tie and not an order.
  Unresolved = 2,
};

struct FieldAlignedContactTerminationDecision {
  bool terminateFirst = false;
  bool terminateSecond = false;

  auto operator<=>(const FieldAlignedContactTerminationDecision &) const = default;
};

// Unresolved has no decision: the caller refuses the contact.
[[nodiscard]] constexpr std::optional<FieldAlignedContactTerminationDecision>
field_aligned_contact_termination_decision(
    const FieldAlignedArrivalOrdering ordering,
    const bool selfContact) noexcept {
  if (ordering == FieldAlignedArrivalOrdering::Unresolved) return std::nullopt;
  if (selfContact) return FieldAlignedContactTerminationDecision{true, false};
  if (ordering == FieldAlignedArrivalOrdering::Earlier) {
    return FieldAlignedContactTerminationDecision{false, true};
  }
  if (ordering == FieldAlignedArrivalOrdering::Later) {
    return FieldAlignedContactTerminationDecision{true, false};
  }
  return FieldAlignedContactTerminationDecision{true, true};
}

enum class FieldAlignedSegmentContactKind : std::uint8_t {
  Disjoint = 0,
  ProperCrossing = 1,
  EndpointTouch = 2,
  CollinearOverlap = 3,
  Unevaluated = 4,
};

struct FieldAlignedSegmentContactClassification {
  FieldAlignedSegmentContactKind kind = FieldAlignedSegmentContactKind::Disjoint;
  std::optional<std::array<authority::FieldExactRational, 3>> barycentric;
};

[[nodiscard]] constexpr FieldTraceArrivalPriority
field_aligned_production_arrival_priority() noexcept {
  return FieldTraceArrivalPriority::ArcLengthFiltered;
}

// Exact order of two arc-length arrivals: the sign of the difference of their
// sums of square roots. ExactTie is proven exactly, by cancelling shared
// radicands and by square class, with no enclosure. Unresolved is a genuinely
// unequal pair whose sign is undecided at the local width limit, or a
// comparison that would exceed that limit. The queue falls back to its identity
// order for both; a contact decision refuses.
[[nodiscard]] FieldAlignedArrivalOrdering field_aligned_compare_arrivals(
    const FieldAlignedArrivalMeasure &first,
    const FieldAlignedArrivalMeasure &second);

enum class FieldAlignedQueueEventKind : std::uint8_t {
  Contact = 0,
  SegmentEnd = 1,
};

// The fields that order a field-aligned queue event. ArcLengthFiltered events
// order by `arrival`; StepCount orders by `key`, the exact step count. A tie
// falls to the kind, the canonical source face, the canonical trace keys, and
// the segment index. The trace and face keys are row-free (E02-T20); the trace
// indices and `sourceFace` stay as locators.
struct FieldAlignedQueueEventOrder {
  FieldAlignedQueueEventKind kind = FieldAlignedQueueEventKind::SegmentEnd;
  std::size_t key = 0U;
  std::size_t firstTrace = 0U;
  std::size_t secondTrace = 0U;
  std::size_t secondSegment = 0U;
  FieldAlignedArrivalMeasure arrival;
  authority::SourceFaceTopologyKey sourceFace;
  // Sorted canonical vertex ranks of sourceFace.
  std::array<std::size_t, 3> sourceFaceRanks{};
  // (canonical vertex rank, port ordinal) of the first and second trace.
  std::array<std::size_t, 2> firstTraceRank{};
  std::array<std::size_t, 2> secondTraceRank{};
};

// True when `first` is popped later than `second` under `priority`.
[[nodiscard]] bool field_aligned_queue_event_is_later(
    FieldTraceArrivalPriority priority, const FieldAlignedQueueEventOrder &first,
    const FieldAlignedQueueEventOrder &second);

// Exact arc length of the straight segment between two barycentric points on
// a source face, as a single arrival with one radicand. Callers do not supply a
// tolerance.
[[nodiscard]] std::optional<FieldAlignedArrivalMeasure>
field_aligned_exact_arrival_measure(
    const TriMesh &sourceMesh,
    const authority::SourceFaceTopologyKey &sourceFace,
    const std::array<authority::FieldExactRational, 3> &first,
    const std::array<authority::FieldExactRational, 3> &second);

[[nodiscard]] FieldAlignedSegmentContactClassification
classify_field_aligned_barycentric_contact(
    const std::array<authority::FieldExactRational, 3> &firstEntry,
    const std::array<authority::FieldExactRational, 3> &firstExit,
    const std::array<authority::FieldExactRational, 3> &secondEntry,
    const std::array<authority::FieldExactRational, 3> &secondExit);

[[nodiscard]] FieldAlignedSegmentContactClassification
classify_field_aligned_segment_contact(
    const authority::FieldBranchTopology &topology,
    const FieldAlignedCandidateTraceSegment &first,
    const FieldAlignedCandidateTraceSegment &second);

// M3-CP4c-0b S1 diagnostic-only census. These observations are populated by
// the canonical A2a construction path without changing any production contact,
// event, node, trace, or termination decision.
enum class FieldAlignedContactCensusSite : std::uint8_t {
  SingularityJunction = 0,
  SharedFaceTraceContact = 1,
  SelfClosure = 2,
};

enum class FieldAlignedContactCensusPriorTerminalKind : std::uint8_t {
  None = 0,
  Singularity = 1,
  Barrier = 2,
};

struct FieldAlignedContactCensusObservation {
  authority::TraceId trace;
  std::size_t segmentIndex = 0U;
  authority::TraceId existingTrace;
  std::size_t existingSegmentIndex = 0U;
  authority::SourceFaceTopologyKey sourceFace;
  std::optional<authority::SourceEdgeTopologyKey> sharedCarrier;
  std::optional<bool> properCrossing;
  FieldAlignedContactCensusPriorTerminalKind priorTerminalKind =
      FieldAlignedContactCensusPriorTerminalKind::None;
};

struct FieldAlignedContactCensusNode {
  authority::NetworkNodeId node;
  authority::SourceVertexId sourceVertex;
  FieldAlignedContactCensusSite site =
      FieldAlignedContactCensusSite::SharedFaceTraceContact;
};

struct FieldAlignedContactCensus {
  std::vector<FieldAlignedContactCensusObservation> sharedFaceContacts;
  std::vector<FieldAlignedContactCensusNode> contactNodes;
  std::map<FieldAlignedNetworkEventKind, std::size_t> eventKindHistogram;
  std::size_t nodeCount = 0U;
  std::size_t siteA = 0U;
  std::size_t siteB = 0U;
  std::size_t siteC = 0U;
};

using FieldAlignedContactCensusResult =
    std::variant<FieldAlignedContactCensus, FieldAlignedCurveNetworkError>;

[[nodiscard]] FieldAlignedContactCensusResult
diagnose_field_aligned_contact_census(
    const TriMesh &sourceMesh,
    const SourceTopologyRegions &sourceAuthority,
    const authority::FieldTransportAtlas &fieldTransportAtlas,
    const std::vector<SurfaceCellRail> &authoritativeRails);

// M4-CP-SCALE S1 diagnostic-only exact trace-entry scale census. Collection
// observes the canonical production traversal state after it has been accepted
// by the existing traversal guard and never participates in a tracing decision.
enum class FieldAlignedTraceScaleSampleClass : std::uint8_t {
  ExactZero = 0,
  Interior = 1,
  ExactOne = 2,
};

struct FieldAlignedTraceScaleMeasurement {
  FieldAlignedTraceScaleSampleClass sampleClass =
      FieldAlignedTraceScaleSampleClass::Interior;
  std::size_t numeratorBits = 0U;
  std::size_t denominatorBits = 0U;
  std::size_t magnitudeBits = 0U;

  auto operator<=>(const FieldAlignedTraceScaleMeasurement &) const = default;
};

struct FieldAlignedTraceScaleCensusRow {
  FieldAlignedTraceScaleCensusRow(
      authority::TraceId traceValue, std::size_t stepValue,
      authority::SourceFaceTopologyKey sourceFaceValue,
      authority::FieldBranch branchValue,
      std::optional<authority::SourceEdgeTopologyKey> incomingCarrierValue,
      FieldAlignedTraceScaleMeasurement measurement)
      : trace(traceValue), step(stepValue), sourceFace(std::move(sourceFaceValue)),
        branch(branchValue), incomingCarrier(std::move(incomingCarrierValue)),
        sampleClass(measurement.sampleClass),
        numeratorBits(measurement.numeratorBits),
        denominatorBits(measurement.denominatorBits),
        magnitudeBits(measurement.magnitudeBits) {}

  authority::TraceId trace;
  std::size_t step = 0U;
  authority::SourceFaceTopologyKey sourceFace;
  authority::FieldBranch branch;
  std::optional<authority::SourceEdgeTopologyKey> incomingCarrier;
  FieldAlignedTraceScaleSampleClass sampleClass =
      FieldAlignedTraceScaleSampleClass::Interior;
  std::size_t numeratorBits = 0U;
  std::size_t denominatorBits = 0U;
  std::size_t magnitudeBits = 0U;

  auto operator<=>(const FieldAlignedTraceScaleCensusRow &) const = default;
};

struct FieldAlignedTraceScaleExactMean {
  std::uint64_t sum = 0U;
  std::size_t count = 0U;

  auto operator<=>(const FieldAlignedTraceScaleExactMean &) const = default;
};

struct FieldAlignedTraceScaleCensusAggregate {
  std::size_t sampleCount = 0U;
  std::uint64_t numeratorBitsSum = 0U;
  std::uint64_t denominatorBitsSum = 0U;
  std::uint64_t magnitudeBitsSum = 0U;
  std::size_t numeratorBitsMax = 0U;
  std::size_t denominatorBitsMax = 0U;
  std::size_t magnitudeBitsMax = 0U;
  FieldAlignedTraceScaleExactMean numeratorBitsMean;
  FieldAlignedTraceScaleExactMean denominatorBitsMean;
  FieldAlignedTraceScaleExactMean magnitudeBitsMean;

  auto operator<=>(const FieldAlignedTraceScaleCensusAggregate &) const = default;
};

struct FieldAlignedTraceScaleCensus {
  std::vector<FieldAlignedTraceScaleCensusRow> rows;
  FieldAlignedTraceScaleCensusAggregate aggregate;

  auto operator<=>(const FieldAlignedTraceScaleCensus &) const = default;
};

struct FieldAlignedTraceScaleCensusSuccess {
  FieldAlignedTraceScaleCensus census;
  std::uint64_t semanticDigest = 0U;
};

struct FieldAlignedTraceScaleCensusFailure {
  FieldAlignedTraceScaleCensus census;
  FieldAlignedCurveNetworkError error;
};

using FieldAlignedTraceScaleCensusResult =
    std::variant<FieldAlignedTraceScaleCensusSuccess,
                 FieldAlignedTraceScaleCensusFailure>;

[[nodiscard]] FieldAlignedTraceScaleMeasurement
measure_field_aligned_trace_parameter_scale(
    const authority::FieldExactRational &parameter);

// Observes, validates and digests the traced network: the canonical derivation
// without claimed co-trace deletion.
[[nodiscard]] FieldAlignedTraceScaleCensusResult
diagnose_field_aligned_trace_scale_census(
    const TriMesh &sourceMesh,
    const SourceTopologyRegions &sourceAuthority,
    const authority::FieldTransportAtlas &fieldTransportAtlas,
    const std::vector<SurfaceCellRail> &authoritativeRails);

enum class FieldBranchExitTimeOrdering : std::int8_t {
  Less = -1,
  Equal = 0,
  Greater = 1,
};

enum class FieldBranchContinuationKind : std::uint8_t {
  EdgeExit = 0,
  VertexHit = 1,
  EdgeTransit = 2,
};

enum class FieldBranchEdgeFlowRelation : std::uint8_t {
  Inflow = 0,
  Tangent = 1,
  Outflow = 2,
};

struct FieldBranchContinuationDecision {
  FieldBranchContinuationKind kind = FieldBranchContinuationKind::EdgeExit;
  authority::FieldBoundaryPoint exitPoint;
  authority::SourceEdgeTopologyKey outgoingCarrier;
  std::optional<authority::SourceVertexId> sourceVertex;

  auto operator<=>(const FieldBranchContinuationDecision &) const = default;
};

using FieldBranchContinuationResult =
    std::variant<FieldBranchContinuationDecision, FieldAlignedCurveNetworkError>;

struct FieldVertexTransitDecision {
  FieldVertexTransitDecision(
      authority::SourceFaceTopologyKey faceValue,
      authority::FieldBranch branchValue,
      std::optional<VertexStarTransitAudit> auditValue = std::nullopt)
      : nextFace(std::move(faceValue)), nextBranch(branchValue),
        vertexStarTransit(std::move(auditValue)) {}

  authority::SourceFaceTopologyKey nextFace;
  authority::FieldBranch nextBranch;
  std::optional<VertexStarTransitAudit> vertexStarTransit;
  // Scratch rail stop: the continuation past this vertex is blocked by this sharp edge or rim.
  // When set, nextFace and nextBranch are placeholders and the line ends at the vertex.
  std::optional<authority::SourceEdgeTopologyKey> railStop;

  auto operator<=>(const FieldVertexTransitDecision &) const = default;
};

using FieldVertexTransitResult =
    std::variant<FieldVertexTransitDecision, FieldAlignedCurveNetworkError>;

struct FieldAlignedTraceTraversalState {
  authority::SourceFaceTopologyKey sourceFace;
  authority::FieldBranch branch;
  std::optional<authority::SourceEdgeTopologyKey> incomingCarrier;
  authority::FieldBoundaryPoint entryPoint;

  auto operator<=>(const FieldAlignedTraceTraversalState &) const = default;
};

enum class FieldAlignedTraceTraversalStatus : std::uint8_t {
  Advanced = 0,
  CycleDetected = 1,
  StepBudgetExhausted = 2,
  CombinatorialRecurrenceExceeded = 3,
};

/// Position-free traversal state: the combinatorial identity of a trace step
/// with the exact entry position deliberately removed.
struct FieldAlignedTraceCombinatorialState {
  authority::SourceFaceTopologyKey sourceFace;
  authority::FieldBranch branch;
  std::optional<authority::SourceEdgeTopologyKey> incomingCarrier;

  auto operator<=>(const FieldAlignedTraceCombinatorialState &) const = default;
};

/**
 * @brief How many times one position-free state may be entered by one trace.
 *
 * Measured on the prescribed sphere from the committed fixture: every trace that
 * terminates at a singularity enters each `(face, branch, incoming carrier)`
 * exactly **once**, while every circulating trace re-enters its whole circuit
 * indefinitely. The allowance is set to twice the observed terminating maximum
 * so a legitimate trace keeps headroom, and any circulation is still caught
 * within two laps.
 */
inline constexpr std::size_t kFieldAlignedTraceMaxCombinatorialVisits = 2U;

class FieldAlignedTraceTraversalGuard {
public:
  explicit FieldAlignedTraceTraversalGuard(std::size_t stepBudget)
      : stepBudget_(stepBudget) {}

  [[nodiscard]] FieldAlignedTraceTraversalStatus
  observe(const FieldAlignedTraceTraversalState &state) {
    if (visited_.find(state) != visited_.end()) {
      return FieldAlignedTraceTraversalStatus::CycleDetected;
    }
    if (steps_ >= stepBudget_) {
      return FieldAlignedTraceTraversalStatus::StepBudgetExhausted;
    }
    // The exact-state test above cannot see a circulation whose position drifts
    // every lap, and such a trace never repeats a full state. The position-free
    // counter below closes exactly that gap.
    const FieldAlignedTraceCombinatorialState combinatorial{
        state.sourceFace, state.branch, state.incomingCarrier};
    std::size_t &visits = combinatorialVisits_[combinatorial];
    if (visits >= kFieldAlignedTraceMaxCombinatorialVisits) {
      combinatorialRecurrence_ = visits + 1U;
      return FieldAlignedTraceTraversalStatus::CombinatorialRecurrenceExceeded;
    }
    ++visits;
    visited_.insert(state);
    ++steps_;
    return FieldAlignedTraceTraversalStatus::Advanced;
  }

  [[nodiscard]] std::size_t steps() const noexcept { return steps_; }
  [[nodiscard]] std::size_t step_budget() const noexcept { return stepBudget_; }
  [[nodiscard]] std::size_t combinatorial_recurrence() const noexcept {
    return combinatorialRecurrence_;
  }
  [[nodiscard]] static std::size_t combinatorial_visit_allowance() noexcept {
    return kFieldAlignedTraceMaxCombinatorialVisits;
  }

private:
  std::size_t stepBudget_ = 0U;
  std::size_t steps_ = 0U;
  std::size_t combinatorialRecurrence_ = 0U;
  std::set<FieldAlignedTraceTraversalState> visited_;
  std::map<FieldAlignedTraceCombinatorialState, std::size_t> combinatorialVisits_;
};

enum class FieldAlignedTraceTraversalPublicationStatus : std::uint8_t {
  Advanced = 0,
  LimitCycleTermination = 1,
};

using FieldAlignedTraceTraversalPublicationResult =
    std::variant<FieldAlignedTraceTraversalPublicationStatus,
                 FieldAlignedCurveNetworkError>;

/**
 * Publish the semantic outcome of observing one exact traversal state. Only a
 * complete repeat of (sourceFace, branch, incomingCarrier, exact entryPoint)
 * becomes a typed limit-cycle terminal. Position-free recurrence and the step
 * budget remain fail-closed errors. This is the production projection seam
 * used by the canonical tracer and the S3 contract test.
 */
[[nodiscard]] FieldAlignedTraceTraversalPublicationResult
publish_field_aligned_trace_traversal_state(
    FieldAlignedCandidateTrace &trace, FieldAlignedTraceTraversalGuard &guard,
    const FieldAlignedTraceTraversalState &state);

using authority::kFieldExactContinuationMagnitudeBits;

[[nodiscard]] FieldBranchExitTimeOrdering compare_field_branch_exit_times(
    const authority::FieldExactRational &firstPosition,
    const authority::FieldExactRational &firstNegativeDirection,
    const authority::FieldExactRational &secondPosition,
    const authority::FieldExactRational &secondNegativeDirection);

[[nodiscard]] FieldBranchContinuationResult resolve_field_branch_continuation(
    const authority::SourceFaceTopologyKey &sourceFace,
    const authority::FieldBranchBoundaryPairing &pairing,
    const authority::FieldBoundaryPoint &entryPoint);

[[nodiscard]] FieldBranchEdgeFlowRelation classify_field_branch_transport_flow(
    const authority::SourceFaceTopologyKey &sourceFace,
    const authority::FieldBranchBoundaryPairing &sourcePairing,
    const authority::SourceFaceTopologyKey &targetFace,
    const authority::FieldBranchBoundaryPairing &targetPairing,
    const authority::SourceEdgeTopologyKey &carrier);

[[nodiscard]] FieldBranchContinuationResult resolve_field_branch_grazing_transit(
    const authority::SourceFaceTopologyKey &sourceFace,
    const authority::FieldBranchBoundaryPairing &sourcePairing,
    const authority::SourceFaceTopologyKey &targetFace,
    const authority::FieldBranchBoundaryPairing &targetPairing,
    const authority::SourceEdgeTopologyKey &carrier, int signedLift,
    const authority::ExactUnitParameter &entryParameter);

/**
 * @brief First continuation of an edge-supported singularity port.
 *
 * Such a port's separatrix lies on its radial carrier, which contains the
 * singular vertex. The in-face part is empty, so the decision exits at the
 * singular vertex on that carrier; the trace then slides along the carrier by
 * resolve_field_edge_port_slide. Fails closed when the carrier is not a radial
 * outflow edge of the start face for this branch.
 */
[[nodiscard]] FieldBranchContinuationResult resolve_field_edge_port_departure(
    const authority::SourceFaceTopologyKey &startFace,
    const authority::FieldBranchBoundaryPairing &pairing,
    const authority::SourceEdgeTopologyKey &carrier,
    authority::SourceVertexId singularVertex);

/**
 * @brief Slide of an edge-supported port from its vertex along its carrier.
 *
 * The atlas publishes an edge-supported port only when both incident faces'
 * branches advance along the carrier away from the singular vertex, measured
 * exactly on the source geometry, so the slide ends at the carrier's other
 * vertex. The grazing transit's endpoint-rate test is not used here: it is
 * undecided when the start face is obtuse at the singular vertex. The carrier
 * contains singularVertex; resolve_field_edge_port_departure has checked it.
 */
[[nodiscard]] FieldBranchContinuationDecision resolve_field_edge_port_slide(
    const authority::SourceEdgeTopologyKey &carrier,
    authority::SourceVertexId singularVertex);

[[nodiscard]] FieldVertexTransitResult resolve_field_vertex_transit(
    const TriMesh &sourceMesh,
    const authority::FieldBranchTopology &topology,
    authority::SourceComponentId sourceComponent,
    authority::TopologyRegionId topologyRegion,
    const authority::SourceFaceTopologyKey &currentFace,
    authority::FieldBranch currentBranch,
    authority::SourceVertexId sourceVertex,
    FieldVertexArrivalMode arrivalMode = FieldVertexArrivalMode::FaceInterior,
    std::optional<authority::TraceId> provenanceTrace = std::nullopt,
    std::optional<std::size_t> provenanceEvent = std::nullopt,
    // Only diagnostic direct callers may omit this source-owned barrier map.
    // The canonical production trace must supply its validated A1 map.
    const std::map<authority::SourceEdgeTopologyKey,
                   const authority::FieldNonTraversableEdge *> *sourceBarriers = nullptr,
    // EdgeTransit only: the other end of the carrier the trace slid along.
    // AX1 seeds the election on the ray from the vertex back along the
    // incoming trace, which after a slide is this carrier, not the arrival
    // face's negated field. Omitted, the negated field seeds the election.
    std::optional<authority::SourceVertexId> arrivalCarrierEnd = std::nullopt);

enum class FieldVertexOutflowFollowKind : std::uint8_t {
  OwnerLeaves,
  Cross,
  Slide,
  Unresolved
};

struct FieldVertexOutflowFollow {
  FieldVertexOutflowFollowKind kind = FieldVertexOutflowFollowKind::OwnerLeaves;
  FieldVertexTransitDecision continuation;
  // Slide only: the radial edge to slide along, away from the vertex.
  std::optional<authority::SourceEdgeTopologyKey> slideCarrier;
};

/**
 * @brief Continuation of a vertex transit whose elected owner has no outflow.
 *
 * Amendment 22 elects the owner sector from geometry alone, so its field can
 * point back into its own wedge (a negative weight on a corner other than the
 * vertex). Decision D12 = A follows the field by the existing edge rules:
 * starting at the owner, cross the radial edge the field points over until a
 * sector's field leaves the vertex (Cross: that sector continues). When two
 * adjacent sectors' fields point at each other across their shared radial
 * edge, the trace slides along that edge (Slide), as an edge-supported port
 * does: only when both fields advance along the edge away from the vertex,
 * measured exactly on the source geometry, and from the sector it is in.
 * Anything else (a field pointing into the vertex, an open fan's end, a full
 * turn, a slide towards the vertex) is Unresolved and keeps the election, so
 * the next step fails closed as before.
 */
[[nodiscard]] FieldVertexOutflowFollow follow_field_vertex_transit_outflow(
    const TriMesh &sourceMesh, const authority::FieldBranchTopology &topology,
    authority::SourceVertexId sourceVertex,
    const FieldVertexTransitDecision &transit);

[[nodiscard]] std::size_t field_aligned_trace_step_budget(
    const authority::FieldBranchTopology &topology) noexcept;

[[nodiscard]] FieldAlignedCurveNetworkError
field_aligned_trace_traversal_error(
    FieldAlignedTraceTraversalStatus status,
    const FieldAlignedTraceTraversalState &state,
    const FieldAlignedTraceTraversalGuard &guard);

void annotate_field_aligned_trace_seed(
    FieldAlignedCurveNetworkError &error,
    authority::SourceVertexId traceSeedVertex,
    authority::FieldSingularityId traceSeedSingularity);

[[nodiscard]] std::optional<FieldAlignedCurveNetworkError>
append_field_aligned_singularity_termination(
    FieldAlignedCurveNetworkCandidate &candidate,
    const FieldAlignedCandidateTrace &trace);

/**
 * Thin-strip collapse of the canonical layout (see FieldAlignedCurveNetwork::make_collapsing_thin_strips).
 * Removes each strip whose two sides lie closer than `targetLength` and whose
 * stops are shorter than it. A strip that matches the pattern but that a rule
 * forbids returns StripCollapseRefused and leaves the candidate unchanged.
 */
[[nodiscard]] std::optional<FieldAlignedCurveNetworkError>
field_aligned_collapse_thin_strips(FieldAlignedCurveNetworkCandidate &candidate,
                                   const TriMesh &sourceMesh,
                                   double targetLength);

/**
 * Crossing merge of the canonical layout (docs/DESIGN.md, "Coincidence within rounding" and
 * "Short connectors"). Two stops of traces on opposite sides of one struck chord, inside one
 * triangle, with no other stop of the chord between them, become one four-way crossing on the
 * chord, placed at the midpoint of the two stops. They are joined when they are within the
 * coincidence threshold of that triangle or, with `connectorLength`, closer than that length; a
 * short connector is recorded in the candidate. A pair that a guard refuses (a boundary or sharp
 * edge at a corner, a singular corner, a stop on a mesh edge, a singular or mandatory contact node)
 * is left unchanged.
 */
void field_aligned_join_crossing_stops(FieldAlignedCurveNetworkCandidate &candidate,
                                       const TriMesh &sourceMesh,
                                       std::optional<double> connectorLength);

/**
 * The invariants of the strip removals recorded in `after` beyond those in
 * `before`: one trace and two nodes fewer per removal, every port and
 * mandatory edge unchanged, and each trace still ends at a singular vertex
 * that owns ports.
 */
[[nodiscard]] bool field_aligned_strip_removal_holds(
    const FieldAlignedCurveNetworkCandidate &before,
    const FieldAlignedCurveNetworkCandidate &after);

/**
 * DESIGN 7.2 Amendment 35, a step-7 selection. An arrival whose last piece
 * matches exactly one port (classify_field_aligned_candidate_arrivals), whose
 * `arrivalPort` is unset, and whose port still departs along its own trace
 * claims that port. Every claim is read before anything changes. Each claimed
 * trace is deleted and the claimant's `arrivalPort` records the port. The
 * deleted traces' event incidences are removed, then every event left without
 * the incidences it requires: an origin keeps any departure, a junction keeps
 * two, and every other event records one meeting of exactly its traces. Nodes
 * no longer referenced are deleted and the rest re-indexed densely in id
 * order, in nodes, ports, mandatory edges and events. Trace ids are kept.
 * Never re-traces. Fails with an InvalidNetworkTerminalOwnership condition,
 * leaving `candidate` unchanged, when an arrival at a singularity that
 * publishes ports matches no port or several, two arrivals claim one port, a
 * claimed trace itself ends at a singularity, or a kept trace ends on a
 * deleted one.
 */
[[nodiscard]] std::optional<FieldAlignedCurveNetworkError>
field_aligned_delete_claimed_co_traces(
    FieldAlignedCurveNetworkCandidate &candidate,
    const std::vector<authority::FieldSingularityRay> &rays,
    const std::vector<authority::FieldSingularityPortAttachment> &attachments);

// Diagnostic-only test seam over finalize_field_aligned_events, the finalizer
// of the legacy diagnostic observation (the contact census path). It does not
// feed production: production first-stop selection is the event queue. The seam
// exposes the finalizer's typed failure observation so unit witnesses can prove
// which frozen error condition was reached.
[[nodiscard]] std::optional<FieldAlignedCurveNetworkError>
diagnose_finalize_field_aligned_events(
    const authority::FieldBranchTopology &topology,
    FieldAlignedCurveNetworkCandidate &candidate);

// Where a trace lies on one source edge: exact parameters measured from
// carrier.first(), in the trace's direction of travel. `from` is where the
// trace reaches the carrier and `to` where it leaves it; a transverse crossing
// occupies a single point (from == to).
struct FieldAlignedCarrierOccupancy {
  authority::SourceEdgeTopologyKey carrier;
  authority::FieldExactRational from;
  authority::FieldExactRational to;

  auto operator<=>(const FieldAlignedCarrierOccupancy &) const = default;
};

// The first parameter met while walking `moving` from `from` to `to` that
// `wall` also occupies (closed intervals). Empty when the carriers differ or
// the occupancies are disjoint.
[[nodiscard]] std::optional<authority::FieldExactRational>
first_shared_carrier_parameter(const FieldAlignedCarrierOccupancy &moving,
                               const FieldAlignedCarrierOccupancy &wall);

// The point where the segment crosses its incoming carrier. Empty for a
// segment that does not enter through an edge crossing.
[[nodiscard]] std::optional<FieldAlignedCarrierOccupancy>
field_aligned_segment_entry_occupancy(
    const FieldAlignedCandidateTraceSegment &segment);

// The segment's slide along its outgoing carrier, from edgeTransitEntry to
// edgeTransitExit. Empty for a segment without a recorded slide.
[[nodiscard]] std::optional<FieldAlignedCarrierOccupancy>
field_aligned_segment_slide_occupancy(
    const FieldAlignedCandidateTraceSegment &segment);

// True when the recorded slide start (edgeTransitEntry) is the entry point
// itself, compared by position in the source face rather than by edge key:
// the traced face piece has zero length and the segment is all slide.
[[nodiscard]] bool field_aligned_segment_departs_along_carrier(
    const FieldAlignedCandidateTraceSegment &segment);

// Arrival at carrier parameter `parameter` inside the segment's slide: the
// face piece to the slide start, then along the carrier, summed and advanced
// once as the producer advances a sliding segment. At the slide end this is
// the segment's end arrival. Empty when the segment has no slide or the
// parameter lies outside it.
[[nodiscard]] std::optional<FieldAlignedArrivalMeasure>
field_aligned_arrival_at_slide_parameter(
    const TriMesh &sourceMesh,
    const FieldAlignedCandidateTraceSegment &segment,
    FieldAlignedArrivalMeasure start,
    const authority::FieldExactRational &parameter);

// Where a moving segment first meets a wall segment on one mesh edge. Each
// side occupies the edge at its entry crossing or along its slide; occupancies
// are keyed by edge, so the two segments may lie in different faces. The
// moving entry comes before its slide, and along the slide the first shared
// parameter wins. A meeting that is a single point at an edge end is a vertex
// meeting, owned by the vertex transit rules, and is not reported.
struct FieldAlignedCarrierContact {
  authority::SourceEdgeTopologyKey carrier;
  authority::FieldExactRational parameter;
  bool movingInSlide = false;
  bool wallInSlide = false;

  auto operator<=>(const FieldAlignedCarrierContact &) const = default;
};

[[nodiscard]] std::optional<FieldAlignedCarrierContact>
first_field_aligned_carrier_contact(
    const FieldAlignedCandidateTraceSegment &moving,
    const FieldAlignedCandidateTraceSegment &wall);

// Where carrier parameter `parameter` falls along `slide`, as the fraction of
// the way from `slide.from` to `slide.to`. Empty unless the slide has positive
// length and the parameter lies strictly inside it: a slide end is not an
// interior point. The producer's slide-entry stop and the cut-graph consumer
// both use this rule, so a stop the producer publishes is a point the consumer
// can cut.
[[nodiscard]] std::optional<authority::FieldExactRational>
field_aligned_slide_interior_fraction(
    const FieldAlignedCarrierOccupancy &slide,
    const authority::FieldExactRational &parameter);

// A moving segment entering across a wall segment's slide: the entry point on
// the carrier, whether it lies strictly inside the wall's slide, and the
// moving end's arrival there ordered against the wall's arrival along its
// slide by the active priority (empty when the wall's arrival is unavailable).
struct FieldAlignedSlideEntryContact {
  authority::FieldBoundaryPoint locus;
  bool slideInterior = false;
  std::optional<FieldAlignedArrivalOrdering> movingArrival;

  auto operator<=>(const FieldAlignedSlideEntryContact &) const = default;
};

// The slide-entry contact of `moving` on `wall`. Empty unless the first
// carrier contact of `moving` with `wall` is `moving`'s entry crossing meeting
// the wall's slide. The roles are not symmetric: a slide of `moving` over the
// entry of `wall` is the contact with the roles swapped.
[[nodiscard]] std::optional<FieldAlignedSlideEntryContact>
field_aligned_slide_entry_contact(
    const TriMesh &sourceMesh, FieldTraceArrivalPriority priority,
    const FieldAlignedCandidateTraceSegment &moving,
    FieldAlignedArrivalMeasure movingArrival,
    const FieldAlignedCandidateTraceSegment &wall,
    FieldAlignedArrivalMeasure wallStart);

// True when the moving trace stops before entering, at the contact's locus:
// the locus is strictly inside the wall's slide and the moving end arrives
// conclusively later. An earlier or inconclusive arrival never stops it here.
[[nodiscard]] bool field_aligned_slide_entry_stops_moving_trace(
    const FieldAlignedSlideEntryContact &contact) noexcept;

} // namespace surface_cell_tracing_detail

struct SurfaceTraceSeed {
  int id = -1;
  SurfaceTracePoint point;
  SurfaceSeedProvenance provenance = SurfaceSeedProvenance::AdaptiveFarthest;
  /// Provenance ID for source-vertex-like seed classes; never hard-rail authority.
  int sourceId = -1;
  /// Exact hard-rail owner for Boundary/Feature seeds emitted from authoritative rails.
  std::optional<authority::HardRailId> hardRailId;
};

struct SurfaceTraceSegment {
  int face = -1;
  Eigen::RowVector3d startBarycentric = Eigen::RowVector3d::Zero();
  Eigen::RowVector3d endBarycentric = Eigen::RowVector3d::Zero();
  int family = 0;
  int sign = 1;
  int entryEdge = -1;
  int exitEdge = -1;
  int matching = 0;
  double matchingEffort = 0.0;
  /// Connected field chart containing this segment.
  std::optional<authority::FieldChartId> sourceChart;
  /// Canonical typed transport route crossed to enter this segment.
  /// The first interval has an empty route; every stored step is an interior
  /// transition and owns topology, transition identity, transport, and orientation.
  authority::CanonicalRoute entryRoute;
  std::optional<authority::HardRailId> railId;
  int curveId = -1;
  int railIntervalIndex = -1;
  int railSideSign = 0;
  double railT0 = 0.0;
  double railT1 = 0.0;
  /// Exact source point of each endpoint, in the representation of
  /// SurfaceTracePoint::exactPoint. Set only by a producer that holds the exact
  /// endpoint (the uniform and periodic phase-front producers); empty otherwise.
  /// The binary64 barycentrics are rounded views of the exact barycentrics.
  std::optional<authority::ExactSourcePoint> startExactPoint;
  std::optional<authority::ExactSourcePoint> endExactPoint;
  /// Exact barycentric of each endpoint in the corner order of `face` (the
  /// order of its vertices in the face list). Set with the exact points above
  /// and empty when they are; the local order is what makes it face-relative.
  std::optional<std::array<authority::FieldExactRational, 3>>
      startExactBarycentric;
  std::optional<std::array<authority::FieldExactRational, 3>>
      endExactBarycentric;
};

/**
 * @brief Canonical intrinsic state used to detect deterministic trace cycles.
 *
 * `entryEdge` is the local edge index in `sourceFace`, not the edge index in
 * the preceding face. Barycentric coordinates are quantized so repeated-state
 * detection is independent of insignificant floating-point drift.
 */
struct SurfaceTraceState {
  int sourceFace = -1;
  int entryEdge = -1;
  int family = 0;
  int sign = 1;
  std::array<std::int64_t, 3> quantizedBarycentric{0, 0, 0};

  bool operator<(const SurfaceTraceState &other) const {
    return std::tie(sourceFace, entryEdge, family, sign,
                    quantizedBarycentric) <
           std::tie(other.sourceFace, other.entryEdge, other.family,
                    other.sign, other.quantizedBarycentric);
  }

  bool operator==(const SurfaceTraceState &other) const {
    return sourceFace == other.sourceFace && entryEdge == other.entryEdge &&
           family == other.family && sign == other.sign &&
           quantizedBarycentric == other.quantizedBarycentric;
  }
};

struct SurfaceTraceResult {
  std::vector<SurfaceTraceState> states;
  std::vector<SurfaceTraceSegment> segments;
  TraceTerminationReason termination = TraceTerminationReason::Budget;
  double length = 0.0;
};

/** Authoritative local lattice state carried by the constructive front. */
struct LocalLatticeState {
  Eigen::Vector2d phase = Eigen::Vector2d::Zero();
  authority::LatticeTranslation latticeCoordinate;
  /// Local branch index that represents the domain +U lattice direction.
  int branchRotation = 0;
  int scaleLevel = 0;
  /// Authoritative field chart owning this point's selected source face.
  std::optional<authority::FieldChartId> sourceChart;
};

[[nodiscard]] bool periodic_lattice_action_matches(
    const LocalLatticeState &first, int firstFace,
    const LocalLatticeState &second, int secondFace,
    const authority::GridAutomorphism &action,
    const std::vector<int> &sourceFaceBranchRotations);

enum class SurfaceFrontEventKind : int {
  CompatibleFrontMerge = 0,
  BoundaryTermination = 1,
  HardRailCapture = 2,
  PhaseMismatch = 3,
  PeriodicHolonomyConflict = 4,
  PeriodicFrontMerge = 5,
  HardRailMerge = 6,
};

/** Source-authoritative ownership of one constructive-front side. */
enum class SurfaceFrontBoundaryKind : int {
  OrdinaryInterior = 0,
  GenuineSourceBoundary = 1,
  HardRail = 2,
  EmbeddedReliefCut = 3,
  PeriodicCut = 4,
};

/**
 * Reciprocal source-field transport across one retained local-isolation seam.
 *
 * Face identities are canonical sorted source-vertex triples so certificate
 * identity does not depend on face-row or discovery order. The published
 * certificate is immutable and can only be created by the checked factory.
 */
enum class SurfaceIsolationSeamTransportCertificateErrorCode : int {
  UnknownRegion = 0,
  SeamNotOwnedByRegion = 1,
  NonCanonicalFaceOrder = 2,
  FaceNotOwnedByRegion = 3,
  SeamIncidenceMismatch = 4,
  SheetOwnershipMismatch = 5,
  SameSheet = 6,
  NonReciprocalTransport = 7,
};

struct SurfaceIsolationSeamTransportCertificateError {
  SurfaceIsolationSeamTransportCertificateErrorCode code =
      SurfaceIsolationSeamTransportCertificateErrorCode::UnknownRegion;
  std::optional<authority::TopologyRegionId> region;
  std::optional<authority::SourceEdgeTopologyKey> seam;
  std::optional<authority::InteriorTransitionId> transition;
  std::optional<authority::SourceFaceTopologyKey> firstFace;
  std::optional<authority::SourceFaceTopologyKey> secondFace;
  std::optional<authority::IsolationSheetId> firstSheet;
  std::optional<authority::IsolationSheetId> secondSheet;
};

class SurfaceIsolationSeamTransportCertificate {
public:
  using ConstructionResult =
      std::variant<SurfaceIsolationSeamTransportCertificate,
                   SurfaceIsolationSeamTransportCertificateError>;

  [[nodiscard]] static ConstructionResult
  make(const SourceTopologyRegions &sourceAuthority,
       authority::TopologyRegionId region,
       authority::SourceEdgeTopologyKey seam,
       authority::InteriorTransitionId transition,
       authority::SourceFaceTopologyKey firstFace,
       authority::SourceFaceTopologyKey secondFace,
       authority::IsolationSheetId firstSheet,
       authority::IsolationSheetId secondSheet,
       authority::QuarterTurn forward, authority::QuarterTurn reverse);

  [[nodiscard]] authority::TopologyRegionId region() const noexcept {
    return region_;
  }
  [[nodiscard]] const authority::SourceEdgeTopologyKey &seam() const noexcept {
    return seam_;
  }
  [[nodiscard]] authority::InteriorTransitionId transition() const noexcept {
    return transition_;
  }
  [[nodiscard]] const authority::SourceFaceTopologyKey &firstFace() const noexcept {
    return firstFace_;
  }
  [[nodiscard]] const authority::SourceFaceTopologyKey &secondFace() const noexcept {
    return secondFace_;
  }
  [[nodiscard]] authority::IsolationSheetId firstSheet() const noexcept {
    return firstSheet_;
  }
  [[nodiscard]] authority::IsolationSheetId secondSheet() const noexcept {
    return secondSheet_;
  }
  [[nodiscard]] authority::QuarterTurn forward() const noexcept {
    return forward_;
  }
  [[nodiscard]] authority::QuarterTurn reverse() const noexcept {
    return reverse_;
  }

  auto operator<=>(const SurfaceIsolationSeamTransportCertificate &) const = default;

private:
  SurfaceIsolationSeamTransportCertificate(
      authority::TopologyRegionId regionValue,
      authority::SourceEdgeTopologyKey seamValue,
      authority::InteriorTransitionId transitionValue,
      authority::SourceFaceTopologyKey firstFaceValue,
      authority::SourceFaceTopologyKey secondFaceValue,
      authority::IsolationSheetId firstSheetValue,
      authority::IsolationSheetId secondSheetValue,
      authority::QuarterTurn forwardValue, authority::QuarterTurn reverseValue)
      : region_(regionValue), seam_(seamValue), transition_(transitionValue),
        firstFace_(firstFaceValue), secondFace_(secondFaceValue),
        firstSheet_(firstSheetValue), secondSheet_(secondSheetValue),
        forward_(forwardValue), reverse_(reverseValue) {}

  authority::TopologyRegionId region_;
  authority::SourceEdgeTopologyKey seam_;
  authority::InteriorTransitionId transition_;
  authority::SourceFaceTopologyKey firstFace_;
  authority::SourceFaceTopologyKey secondFace_;
  authority::IsolationSheetId firstSheet_;
  authority::IsolationSheetId secondSheet_;
  authority::QuarterTurn forward_;
  authority::QuarterTurn reverse_;
};

/**
 * Exact A3-owned interval on one shared hard-rail boundary.
 *
 * `span` is the owning A2b NetworkArcId. Endpoint ordinals are exact integer
 * values encoded in the already backend-neutral FieldExactRational authority;
 * they are never reconstructed from A4 floating geometry. `orientation` is the
 * exact direction of the A4 chart copy relative to increasing A3 ordinals.
 */
struct SurfaceBoundaryOccurrenceId {
  authority::NetworkRegionId region;
  std::size_t canonicalBoundaryOccurrenceOrdinal = 0U;

  auto operator<=>(const SurfaceBoundaryOccurrenceId &) const = default;
};

struct SurfaceSharedBoundaryInterval {
  authority::NetworkArcId span;
  authority::FieldExactRational firstOrdinal;
  authority::FieldExactRational secondOrdinal;
  authority::Orientation orientation = authority::Orientation::Forward;
  /// Exact A2b/A3 cut-boundary occurrence when this interval is materialized
  /// from a planned cut-open chart. Physical-boundary producers may leave it unset.
  std::optional<SurfaceBoundaryOccurrenceId> boundaryOccurrence;

  auto operator<=>(const SurfaceSharedBoundaryInterval &) const = default;
};

/** Exact face-gauge inputs used to re-express one relation endpoint branch. */
struct SurfacePeriodicRelationEndpointBranchAuthority {
  authority::SourceFaceId localFace;
  authority::QuarterTurn localFaceBranchRotation;
  authority::SourceFaceId occurrenceCarrierFace;
  authority::QuarterTurn occurrenceCarrierFaceBranchRotation;

  auto operator<=>(const SurfacePeriodicRelationEndpointBranchAuthority &) const =
      default;
};

/**
 * Exact same-region periodic endpoint state in the quotient-relation gauge.
 *
 * This state is distinct from LocalLatticeState: the latter owns cut-domain
 * cell placement, while this value owns only PeriodicCut correspondence.
 */
struct SurfacePeriodicRelationEndpointState {
  authority::LatticeTranslation latticeCoordinate;
  authority::QuarterTurn branchRotation;
  int scaleLevel = 0;
  authority::FieldChartId sourceChart;
  SurfacePeriodicRelationEndpointBranchAuthority branchAuthority;
  SurfaceBoundaryOccurrenceId boundaryOccurrence;
  authority::Orientation occurrenceOrientation = authority::Orientation::Forward;
  authority::QuarterTurn relationRotation;

  auto operator<=>(const SurfacePeriodicRelationEndpointState &) const = default;
};

[[nodiscard]] authority::QuarterTurn periodic_relation_rotation(
    authority::QuarterTurn sourceTransport,
    authority::QuarterTurn forwardCutGauge,
    authority::QuarterTurn reverseCutGauge) noexcept;

[[nodiscard]] std::optional<SurfacePeriodicRelationEndpointState>
make_periodic_relation_endpoint_state(
    const LocalLatticeState &localState,
    const SurfaceSharedBoundaryInterval &interval,
    authority::QuarterTurn relationRotation,
    const SurfacePeriodicRelationEndpointBranchAuthority &branchAuthority);

/**
 * Immutable binding of the accepted A2b/A3 plans supplied to A4. It is minted
 * before any regional producer runs, so it does not prove consumption; use
 * summarize_a3_span_coverage for what the product actually recorded (RA-214).
 */
struct SurfaceConformityPlanReceipt {
  std::uint64_t topologyPlanDigest = 0U;
  std::uint64_t baselinePlanDigest = 0U;
  std::size_t scheduleEntryCount = 0U;

  auto operator<=>(const SurfaceConformityPlanReceipt &) const = default;
};

/** A4-published oriented A3 transport across a nontraversable hard rail. */
struct SurfaceHardRailFieldTransition {
  authority::SourceEdgeTopologyKey edge;
  authority::SourceFaceTopologyKey firstFace;
  authority::SourceFaceTopologyKey secondFace;
  authority::QuarterTurn firstToSecond;

  auto operator<=>(const SurfaceHardRailFieldTransition &) const = default;
};

/** A4-certified cross-rail mapping at one spatial endpoint. */
struct SurfaceHardRailRouteEndpointCertificate {
  authority::SourceFaceTopologyKey firstAttachment;
  authority::SourceFaceTopologyKey secondAttachment;
  SurfaceHardRailFieldTransition terminalCarrier;
  // Producer-authored A2b terminal star contact. The trace attachments need
  // not be the source faces immediately incident to the hard-rail carrier.
  std::optional<authority::SourceVertexId> terminalVertex;
  std::array<std::vector<SurfaceHardRailFieldTransition>, 2> contactPaths;
  // Strictly interior vertex of this route's published open chain; never a
  // terminal, and exclusive with terminalVertex.
  std::optional<authority::SourceVertexId> railVertex;

  [[nodiscard]] authority::QuarterTurn attachmentTransport() const noexcept {
    auto phi = std::array{authority::QuarterTurn::from_integer(0),
                          authority::QuarterTurn::from_integer(0)};
    for (std::size_t side = 0U; side < contactPaths.size(); ++side)
      for (const auto &step : contactPaths[side])
        phi[side] = compose(step.firstToSecond, phi[side]);
    return compose(phi[1].inverse(),
                   compose(terminalCarrier.firstToSecond, phi[0]));
  }
};

/** Two disjoint, non-rail A3 paths through one cut source-vertex star. */
struct SurfaceHardRailRouteJunctionCertificate {
  authority::SourceVertexId junction;
  std::array<std::vector<SurfaceHardRailFieldTransition>, 2> sectorPaths;
};

/** One paired A4 HardRail route with two independently certified endpoints. */
struct SurfaceHardRailRouteCertificate {
  int firstFrontEdge = -1;
  int secondFrontEdge = -1;
  authority::HardRailId rail;
  authority::CanonicalRoute route;
  std::array<SurfaceHardRailRouteEndpointCertificate, 2> endpoints;
  std::vector<SurfaceHardRailRouteJunctionCertificate> junctions;
};

// Producer-owned terminal source identities. These are not inferred from
// trace-point barycentric coordinates or raw source-face row indices.
struct SurfaceHardRailTerminalContact {
  int component = -1;
  std::array<authority::SourceVertexId, 2> endpoints;
};
using SurfaceHardRailTerminalContacts =
    std::map<authority::HardRailId, SurfaceHardRailTerminalContact>;

// Exact ordered closed-rail source chain; closed rails have no terminal contact.
struct SurfaceHardRailClosedChain {
  int component = -1;
  std::vector<authority::SourceVertexId> vertices;
};
using SurfaceHardRailClosedChains =
    std::map<authority::HardRailId, SurfaceHardRailClosedChain>;

// Open hard rails retain every ordered source vertex, including interior
// vertices omitted by the terminal-contact projection.
struct SurfaceHardRailOpenChain {
  int component = -1;
  std::vector<authority::SourceVertexId> vertices;
};
using SurfaceHardRailOpenChains =
    std::map<authority::HardRailId, SurfaceHardRailOpenChain>;

namespace surface_cell_tracing_detail {
[[nodiscard]] std::optional<SurfaceTracePoint> accepted_boundary_trace_point(
    const Eigen::MatrixXi &faces, int face, int firstVertex, int secondVertex,
    const authority::FieldExactRational &parameter,
    const authority::SourceEdgeTopologyKey &edge);
[[nodiscard]] bool exact_interior_witness_binds(
    const SurfaceTracePoint &point, const Eigen::MatrixXi &faces,
    const authority::SourceEdgeTopologyKey &edge);
[[nodiscard]] bool same_interior_carrier_point(
    const SurfaceTracePoint &first, const SurfaceTracePoint &second,
    const Eigen::MatrixXi &faces,
    const authority::SourceEdgeTopologyKey &edge);
// A route occupies one contiguous, non-wrapping interval of the source chain.
// Only a genuine chain-end vertex may be certified as a terminal; a rail
// vertex must coincide with the route end and be strictly inside the chain.
[[nodiscard]] bool open_rail_route_interval_valid(
    const std::vector<authority::SourceEdgeTopologyKey> &steps,
    const std::optional<authority::SourceVertexId> &firstVertex,
    const std::optional<authority::SourceVertexId> &lastVertex,
    const SurfaceHardRailOpenChain &chain,
    const std::optional<authority::SourceVertexId> &firstRailVertex = std::nullopt,
    const std::optional<authority::SourceVertexId> &lastRailVertex = std::nullopt);
[[nodiscard]] bool open_rail_interior_vertex_valid(
    authority::SourceVertexId vertex, const SurfaceHardRailOpenChain &chain,
    const std::set<authority::SourceEdgeTopologyKey> &hardFeatureEdges);
} // namespace surface_cell_tracing_detail

namespace surface_cell_tracing_detail {
[[nodiscard]] bool hard_rail_open_chains_valid(
    const SurfaceHardRailOpenChains &openChains,
    const SurfaceHardRailTerminalContacts &terminalContacts,
    const SurfaceHardRailClosedChains &closedChains,
    const std::set<authority::SourceEdgeTopologyKey> &hardFeatureEdges,
    const SourceTopologyRegions &sourceTopologyRegions);
} // namespace surface_cell_tracing_detail

namespace surface_cell_tracing_detail {
/**
 * Whether plan arc `arc` supplies the schedule of bounded-disk run edge `edge`.
 * A Mandatory arc supplies it for the field-aligned mandatory edge
 * `mandatoryEdge`. A Cut arc supplies it for its own cut edge, and only when no
 * mandatory edge is given. Every other pairing is refused.
 */
[[nodiscard]] bool arc_supplies_run_edge_schedule(
    const GlobalTopologyArc &arc,
    const std::optional<authority::NetworkEdgeId> &mandatoryEdge,
    const authority::SourceEdgeTopologyKey &edge);

/**
 * Run-loop precheck for one bounded-disk run edge: true when the edge has a
 * mandatory edge, or when its accepted boundary segment reads a Cut arc keyed by
 * the edge (`acceptedCutArc`, nullptr when the edge has no accepted segment).
 */
[[nodiscard]] bool run_edge_has_schedule_key(
    bool hasMandatoryEdge, const GlobalTopologyArc *acceptedCutArc,
    const authority::SourceEdgeTopologyKey &edge);

/**
 * Retained-cut edges a bounded disk may pair as PeriodicCut. Only a region with
 * a hard feature (`useAcceptedCutDomain`) admits its accepted cut edges; any
 * other region admits none, so its cut segments refuse.
 */
[[nodiscard]] std::set<authority::SourceEdgeTopologyKey>
retained_cut_edges_for_region(
    bool useAcceptedCutDomain,
    const std::set<authority::SourceEdgeTopologyKey> &acceptedCutEdges);
} // namespace surface_cell_tracing_detail

struct SurfaceFrontEdge {
  SurfaceFrontEdge(authority::TopologyRegionId region, authority::CellId owner)
      : filledCell(owner), sourceTopologyRegion(region) {}

  SurfaceTracePoint from;
  SurfaceTracePoint to;
  int family = 0;
  int advanceSign = 1;
  LocalLatticeState fromLattice;
  LocalLatticeState toLattice;
  authority::CellId filledCell;
  /// Counter-clockwise side of filledCell represented by this edge.
  int filledSide = -1;
  int oppositeEdge = -1;
  int unfilledSide = 1;
  bool exterior = false;
  /// Authoritative topology region owning this front side.
  authority::TopologyRegionId sourceTopologyRegion;
  SurfaceFrontBoundaryKind boundaryKind =
      SurfaceFrontBoundaryKind::OrdinaryInterior;
  /// Exact owner in SurfacePhaseFrontProduct::periodicHolonomies.
  std::optional<authority::PeriodicRelationId> periodicRelation;
  /// Optional exact rail owner.
  std::optional<authority::HardRailId> railId;
  /// Exact A3 shared-boundary provenance. Required for production HardRail
  /// pairing and retained when an exact same-region pair is promoted to
  /// PeriodicCut; periodicRelation remains the quotient owner. A curved-disk
  /// GenuineSourceBoundary edge records its single-sided A3 interval too; the
  /// span's source attachment is the producer's, not checked by the factory.
  std::optional<SurfaceSharedBoundaryInterval> sharedBoundaryInterval;
  /// Relation-owned endpoint states for same-region A3 PeriodicCut pairing.
  /// Ordinary cell placement remains in fromLattice/toLattice unchanged.
  std::optional<SurfacePeriodicRelationEndpointState> periodicFromLattice;
  std::optional<SurfacePeriodicRelationEndpointState> periodicToLattice;
  /// Canonical source route carrying topology, transition identity, and transport.
  authority::CanonicalRoute route;
};

struct SurfaceFrontEvent {
  SurfaceFrontEventKind kind = SurfaceFrontEventKind::BoundaryTermination;
  int firstEdge = -1;
  int secondEdge = -1;
};

/** Exact quotient relation between the two copies of an intrinsic annulus cut. */
enum class SurfacePeriodicHolonomyErrorCode : int {
  ZeroTranslation = 0,
  MissingRoute = 1,
  MissingCutRoute = 2,
  InvalidRelationIdentity = 3,
};

struct SurfacePeriodicHolonomyError {
  SurfacePeriodicHolonomyErrorCode code =
      SurfacePeriodicHolonomyErrorCode::ZeroTranslation;
  std::optional<authority::PeriodicRelationId> id;
  std::optional<authority::TopologyRegionId> region;
};

class SurfacePeriodicHolonomy {
public:
  using ConstructionResult =
      std::variant<SurfacePeriodicHolonomy, SurfacePeriodicHolonomyError>;

  [[nodiscard]] static ConstructionResult
  make(authority::TopologyRegionId sourceTopologyRegion,
       authority::GridAutomorphism action,
       authority::CanonicalRoute route,
       authority::CanonicalRoute cutRoute);

  [[nodiscard]] authority::PeriodicRelationId id() const noexcept { return id_; }
  [[nodiscard]] authority::TopologyRegionId sourceTopologyRegion() const noexcept {
    return sourceTopologyRegion_;
  }
  [[nodiscard]] const authority::GridAutomorphism &action() const noexcept {
    return action_;
  }
  [[nodiscard]] const authority::CanonicalRoute &route() const noexcept {
    return route_;
  }
  [[nodiscard]] const authority::CanonicalRoute &cutRoute() const noexcept {
    return cutRoute_;
  }


  auto operator<=>(const SurfacePeriodicHolonomy &) const = default;

private:
  SurfacePeriodicHolonomy(authority::PeriodicRelationId id,
                          authority::TopologyRegionId sourceTopologyRegion,
                          authority::GridAutomorphism action,
                          authority::CanonicalRoute route,
                          authority::CanonicalRoute cutRoute)
      : id_(id), sourceTopologyRegion_(sourceTopologyRegion),
        action_(action), route_(std::move(route)), cutRoute_(std::move(cutRoute)) {}

  authority::PeriodicRelationId id_;
  authority::TopologyRegionId sourceTopologyRegion_;
  authority::GridAutomorphism action_ = authority::GridAutomorphism::identity();
  authority::CanonicalRoute route_;
  authority::CanonicalRoute cutRoute_;
};

[[nodiscard]] std::optional<authority::GridAutomorphism>
resolve_periodic_relation_semantic_action(
    const SurfacePeriodicHolonomy &storedRelation,
    const SurfaceFrontEdge &semanticForwardEdge,
    const SurfaceFrontEdge &semanticReverseEdge);

enum class SurfacePeriodicHolonomyInsertStatus : int {
  Inserted = 0,
  Equivalent = 1,
  Incompatible = 2,
};

/** Provenance flags for one source edge on a bounded-disk chart boundary. */
struct SurfaceBoundedDiskBoundaryEdgeAuthority {
  bool sourceBoundary = false;
  bool hardFeature = false;
  bool sourceSheet = false;
};

/**
 * One maximal transported 4-RoSy run on an authoritative bounded-disk boundary.
 *
 * Source vertex/face IDs are retained only as provenance. Semantic ordering is
 * the source-attached cyclic boundary order canonicalized from source geometry.
 */
struct SurfaceBoundedDiskBoundaryRun {
  int branch = -1;
  int family = 0;
  int sign = 1;
  int startVertex = -1;
  int endVertex = -1;
  int signedQuarterTurnToNext = 0;
  double cumulativeIntrinsicLength = 0.0;
  double intrinsicLength = 0.0;
  Eigen::Vector2d chartStart = Eigen::Vector2d::Zero();
  Eigen::Vector2d chartEnd = Eigen::Vector2d::Zero();
  std::vector<int> sourceVertices;
  std::vector<int> sourceFaces;
  std::vector<authority::SourceEdgeTopologyKey> sourceEdgeTopology;
  std::vector<SurfaceBoundedDiskBoundaryEdgeAuthority> edgeAuthority;
};

/**
 * First-class transported boundary phase for one source-authoritative disk.
 *
 * The phase is valid only after every run is field-authoritative and the
 * oriented cyclic quarter-turn index closes. `rectangular` identifies the
 * legacy four-left-turn special case; non-rectangular phases keep their exact
 * run/corner authority for polygonal chart construction.
 */
struct SurfaceBoundedDiskBoundaryPhase {
  explicit SurfaceBoundedDiskBoundaryPhase(authority::TopologyRegionId region)
      : sourceTopologyRegion(region) {}

  authority::TopologyRegionId sourceTopologyRegion;
  int chartUBranch = 0;
  int signedQuarterTurnSum = 0;
  double totalIntrinsicLength = 0.0;
  bool rectangular = false;
  bool polygonClosed = false;
  bool chartConstructed = false;
  std::uint64_t structuralHash = 0;
  std::vector<SurfaceBoundedDiskBoundaryRun> runs;
};

struct SurfacePhaseFrontCell {
  SurfacePhaseFrontCell(authority::TopologyRegionId region, authority::CellId cell)
      : id(cell), sourceTopologyRegion(region) {}

  authority::CellId id;
  /// Authoritative source-topology region owning this cell.
  authority::TopologyRegionId sourceTopologyRegion;
  bool orientationValidated = false;
  std::array<SurfaceTracePoint, 4> corners;
  std::array<LocalLatticeState, 4> lattice;
  std::array<std::vector<SurfaceTraceSegment>, 4> boundaryPaths;
};

enum class SurfacePhaseFrontProductErrorCode : int;
enum class SurfacePhaseFrontSourceAuthorityDetail : int;

enum class SurfacePhaseFrontFailureReason : int {
  None = 0,
  InvalidInput = 1,
  DegenerateReferenceFrame = 2,
  NonPlanarSource = 3,
  InconsistentFaceOrientation = 4,
  IncompatibleFaceBranch = 5,
  IncompatibleSecondaryBranch = 6,
  DuplicateTransitionMetadata = 7,
  InvalidOrdinaryTransition = 8,
  NonReciprocalOrdinaryTransition = 9,
  NonRectangularDomain = 10,
  InvalidTargetSize = 11,
  InvalidGridStep = 12,
  PointProjectionFailure = 13,
  MissingFaceState = 14,
  MissingSegmentCoverage = 15,
  DisconnectedSegmentAttachment = 16,
  NonManifoldVertexFan = 17,
  AmbiguousVertexFan = 18,
  InvalidVertexFanTransition = 19,
  VertexFanBranchMismatch = 20,
  MissingTransitionProvenance = 21,
  InvalidCellOrientation = 22,
  InvalidLatticeEdge = 23,
  FrontOwnershipConflict = 24,
  InvalidFinalCellState = 25,
  InvalidFinalEdgeState = 26,
  InvalidPeriodicTopology = 27,
  InvalidPeriodicChart = 28,
  PeriodicHolonomyMismatch = 29,
  InvalidPeriodicFrontPairing = 30,
  InvalidPeriodicRingCorrespondence = 31,
  AmbiguousPeriodicRingCorrespondence = 32,
  AmbiguousPeriodicRelationBasis = 33,
  IncompatiblePeriodicRelation = 34,
  UnsupportedSourceSheetTopology = 35,
  IncompleteSourceSheetCoverage = 36,
  InvalidBoundedDiskTopology = 37,
  InvalidBoundedDiskTransport = 38,
  InvalidBoundedDiskBoundaryPhase = 39,
  InvalidBoundedDiskChart = 40,
  InvalidBoundedDiskFrontPairing = 41,
  InvalidBoundedDiskBoundaryTurn = 42,
  InvalidBoundedDiskBoundaryIndex = 43,
  InvalidTopologyRegion = 44,
  InvalidTopologyRegionTransport = 45,
  InvalidFrontBoundaryAuthority = 46,
  UnsupportedEmbeddedReliefCut = 47,
  InvalidHardRailPairing = 48,
  InvalidIsolationSeamTransportCertificate = 49,
  PeriodicGeneratorRouteUnavailable = 50,
  PeriodicActionCorrespondenceMismatch = 51,
  PeriodicHolonomyZeroTranslation = 52,
  PeriodicHolonomyMissingGeneratorRoute = 53,
  PeriodicHolonomyMissingCutRoute = 54,
  PeriodicHolonomyInvalidRelationIdentity = 55,
  PeriodicActionEndpointStateUnavailable = 56,
  PeriodicActionOccurrenceOrientationMismatch = 57,
  PeriodicActionRelationRotationMismatch = 58,
  PeriodicActionSourceChartMismatch = 59,
  PeriodicActionBoundaryOccurrenceMismatch = 60,
  PeriodicActionScaleMismatch = 61,
  PeriodicActionFirstBranchMismatch = 62,
  PeriodicActionSecondBranchMismatch = 63,
  PeriodicActionTransportedDeltaMismatch = 64,
  PeriodicActionFirstEndpointMismatch = 65,
  PeriodicActionSecondEndpointMismatch = 66,
  InvalidHardRailRouteCertificate = 67,
  PublishedProductRejected = 68,
  BoundaryParameterMagnitudeExceeded = 69,
  UncertifiedBoundedDiskChart = 70,
  BoundedDiskChartWidthExceeded = 71,
  UniformLatticeMagnitudeExceeded = 72,
  ExactBarycentricRoundingChangedPattern = 73,
  UncertifiedPeriodicChart = 74,
  PeriodicChartWidthExceeded = 75,
};

/** Exact action of one same-region periodic pair, or the reason it is refused. */
struct PeriodicActionForPairResult {
  std::optional<authority::GridAutomorphism> action;
  SurfacePhaseFrontFailureReason failureReason =
      SurfacePhaseFrontFailureReason::None;
};

/**
 * Exact action that maps the forward bank's endpoints onto the reverse bank's for
 * a same-region periodic pair, given the relation rotation. The forward bank's
 * endpoints are Forward and the reverse bank's are Reverse, every endpoint carries
 * `rotation`, and each bank lies on one boundary occurrence. Refuses with the
 * reason of the first failed check.
 */
[[nodiscard]] PeriodicActionForPairResult periodic_action_for_pair(
    const SurfacePeriodicRelationEndpointState &firstFrom,
    const SurfacePeriodicRelationEndpointState &firstTo,
    const SurfacePeriodicRelationEndpointState &secondFrom,
    const SurfacePeriodicRelationEndpointState &secondTo,
    authority::QuarterTurn rotation);

namespace surface_cell_tracing_detail {
// One side of a bounded disk chart boundary. `vertices` are chart keys in
// boundary order, the first at `start` and the last at `end`. `values[i]` is
// the value this side assigns to `vertices[i]`; it must equal the stored value.
struct BoundedDiskBoundarySide {
  Eigen::Vector2d start;
  Eigen::Vector2d end;
  std::vector<int> vertices;
  std::vector<Eigen::Vector2d> values;
};

enum class BoundedDiskChartVerdict { Certified, Uncertified, WidthExceeded };

// Places the interior values of a bounded disk chart and certifies them. `uv`
// holds the boundary values on entry and every chart value on exit. Interior
// vertices start at the mean boundary value and take synchronous unit-weight
// Jacobi sweeps over `interiorNeighbors`, summed in the order given. The
// placement is accepted only at an exact binary64 fixed point of those sweeps
// reached within `sweepBudget` sweeps, and then only if every triangle
// certifies. The boundary is certified once before the sweeps. Certification
// is exact on the stored binary64 values, so no value is rounded after it.
[[nodiscard]] BoundedDiskChartVerdict solve_bounded_disk_chart(
    std::map<int, Eigen::Vector2d> &uv, const std::vector<int> &interiorVertices,
    const std::map<int, std::vector<int>> &interiorNeighbors,
    const std::vector<std::array<int, 3>> &triangles,
    const std::vector<BoundedDiskBoundarySide> &sides, int sweepBudget);

// One certified bounded-disk chart triangle: its source face row, the source
// vertex index of each corner and the chart value of each corner, in corner order.
struct BoundedDiskLocatorTriangle {
  int face;
  std::array<int, 3> vertices;
  std::array<Eigen::Vector2d, 3> uv;
};

enum class BoundedDiskPointLocation { Located, NotLocated, WidthExceeded };

// Locates `uv` in the certified bounded-disk triangles. Containment is exact, after
// `uv` is published on the coincidence snap: a point within the coincidence threshold of
// a source vertex or edge is published on that feature, so a point within rounding of
// a shared edge or vertex is located as on it (docs/DESIGN.md, Exactness policy). A
// point in several triangles takes the one with the smallest sorted vertex key. On
// success `point` holds the exact published source point in `exactPoint` and the
// nearest binary64 projection of its barycentric coordinates. A candidate whose exact
// determinants exceed the bound of solve_bounded_disk_chart returns WidthExceeded. A
// point that no triangle contains after publication returns NotLocated.
[[nodiscard]] BoundedDiskPointLocation locate_bounded_disk_point(
    const std::vector<BoundedDiskLocatorTriangle> &triangles,
    std::size_t sourceVertexExtent, const Eigen::Vector2d &uv,
    SurfaceTracePoint &point);

// One stored periodic chart triangle as the periodic locator reads it: its source
// face row, the source vertex of each corner and the stored binary64 chart value
// of each corner, all in face corner order.
struct PeriodicLocatorTriangle {
  int face;
  std::array<int, 3> vertices;
  std::array<Eigen::Vector2d, 3> uv;
};

// Exact form of one periodic locator triangle, converted once per chart with its
// corners in chart orientation. The two statuses are the refusals that depend on
// the triangle alone, in the order a node location meets them; Located means the
// stage passed.
struct PeriodicExactTriangle {
  BoundedDiskPointLocation cornerStatus = BoundedDiskPointLocation::NotLocated;
  BoundedDiskPointLocation determinantStatus = BoundedDiskPointLocation::NotLocated;
  int face = -1;
  /// Source vertex rows in face corner order, the order of the published barycentric coordinates.
  std::array<int, 3> vertices{};
  std::array<int, 3> sortedVertices{};
  std::array<authority::FieldExactRational, 2> origin;
  std::array<authority::FieldExactRational, 2> edgeU;
  std::array<authority::FieldExactRational, 2> edgeV;
  authority::FieldExactRational determinant;
};

enum class PeriodicChartVerdict { Positive, Reversed, Uncertified };

// Certifies the orientation of every stored periodic chart triangle exactly. All
// triangles must share one strict sign. A chart negative everywhere is Reversed
// and is located with a global corner swap; no triangle is reoriented alone. A
// zero or mixed sign is Uncertified, and `offending` names the first triangle
// that breaks the sign (the triangle count when no sign exists).
[[nodiscard]] PeriodicChartVerdict certify_periodic_chart_orientation(
    const std::vector<PeriodicLocatorTriangle> &triangles, std::size_t &offending);

// Locates an exact periodic node on a chart certified by
// certify_periodic_chart_orientation; `reversed` is its Reversed flag. The node is
// published on the coincidence snap first (see locate_bounded_disk_point), and
// containment of the published point is exact. A node in several triangles takes the
// least sorted vertex key. On success `selected` is the triangle index, `point` holds
// the face row, the exact published source point and the nearest binary64 barycentric
// coordinates in face corner order. Returns None, PeriodicChartWidthExceeded when an
// exact value exceeds the locator bound, ExactBarycentricRoundingChangedPattern when a
// published projection would change the exact zero/one pattern (an invariant that only
// sliver triangles can reach), and InvalidPeriodicChart otherwise.
[[nodiscard]] SurfacePhaseFrontFailureReason locate_periodic_chart_node(
    const std::vector<PeriodicLocatorTriangle> &triangles, bool reversed,
    const std::array<authority::FieldExactRational, 2> &node,
    std::size_t sourceVertexExtent, std::size_t &selected, SurfaceTracePoint &point);

// One exact piece of a periodic side: its locator triangle index, its exact
// parameter interval on the side, and the nearest binary64 projections of the exact
// barycentric coordinates at its start and end, in face corner order.
struct PeriodicSidePiece {
  std::size_t triangle = 0;
  authority::FieldExactRational startParameter;
  authority::FieldExactRational endParameter;
  Eigen::RowVector3d startBarycentric = Eigen::RowVector3d::Zero();
  Eigen::RowVector3d endBarycentric = Eigen::RowVector3d::Zero();
  // The exact barycentric coordinates behind the two projections above, in the
  // same face corner order.
  std::array<authority::FieldExactRational, 3> startExact{};
  std::array<authority::FieldExactRational, 3> endExact{};
};

// Clips the side from `start` to `end` against a chart certified by
// certify_periodic_chart_orientation; `reversed` is its Reversed flag. Breakpoints
// are exact parameters where a barycentric coordinate of a triangle crosses zero.
// Breakpoints whose side parameters differ by at most the rounding unit are one exit,
// and the side ends publish the coincidence-snapped corners, as in
// locate_periodic_chart_node. Each piece belongs to the least sorted vertex key among
// the triangles that contain its midpoint. Pieces are in increasing parameter order,
// and a piece whose published endpoints coincide is dropped. Refusals are those of
// locate_periodic_chart_node.
[[nodiscard]] SurfacePhaseFrontFailureReason clip_periodic_chart_side(
    const std::vector<PeriodicLocatorTriangle> &triangles, bool reversed,
    const std::array<authority::FieldExactRational, 2> &start,
    const std::array<authority::FieldExactRational, 2> &end,
    std::vector<PeriodicSidePiece> &pieces);

// The same clip for triangles already converted by their chart, which callers that
// clip many sides of one chart use to avoid converting the corners on every call.
[[nodiscard]] SurfacePhaseFrontFailureReason clip_periodic_chart_side(
    const std::vector<PeriodicExactTriangle> &triangles, bool reversed,
    const std::array<authority::FieldExactRational, 2> &start,
    const std::array<authority::FieldExactRational, 2> &end,
    std::vector<PeriodicSidePiece> &pieces);

enum class BoundedDiskSideVerdict { Clipped, Refused, WidthExceeded };

// One piece of a bounded-disk side: the certified triangle's source face row and
// the nearest binary64 projections of the exact barycentric coordinates at the
// piece's start and end.
struct BoundedDiskSidePiece {
  int face = -1;
  Eigen::RowVector3d startBarycentric = Eigen::RowVector3d::Zero();
  Eigen::RowVector3d endBarycentric = Eigen::RowVector3d::Zero();
};

struct BoundedDiskSideClip {
  BoundedDiskSideVerdict verdict = BoundedDiskSideVerdict::Refused;
  std::vector<BoundedDiskSidePiece> pieces;
};

// Clips the chart segment from `start` to `end` against the certified bounded-disk
// triangles. Barycentric coordinates are exact and projected to the nearest binary64
// value; the coverage window, merges and snaps are unchanged from the binary64 clip.
// A triangle whose exact orientation is not positive is skipped. A width beyond the
// bound of solve_bounded_disk_chart returns WidthExceeded.
[[nodiscard]] BoundedDiskSideClip clip_bounded_disk_side(
    const std::vector<BoundedDiskLocatorTriangle> &triangles,
    const Eigen::Vector2d &start, const Eigen::Vector2d &end);

// The chart value of an accepted boundary point: the exact parameter along the edge
// from `first` to `second`, projected to the nearest binary64 value. `forward` is
// false when the side walks the edge from `second` to `first`.
[[nodiscard]] Eigen::Vector2d bounded_disk_boundary_uv(
    const Eigen::Vector2d &first, const Eigen::Vector2d &second,
    const authority::FieldExactRational &parameter, bool forward);
// The accepted-boundary producer's point builder. It returns the same result
// as accepted_boundary_trace_point, and sets `refusal` to
// BoundaryParameterMagnitudeExceeded when the exact parameter is wider than the
// local limit.
[[nodiscard]] std::optional<SurfaceTracePoint>
accepted_boundary_trace_point_or_refusal(
    const Eigen::MatrixXi &faces, int face, int firstVertex, int secondVertex,
    const authority::FieldExactRational &parameter,
    const authority::SourceEdgeTopologyKey &edge,
    std::optional<SurfacePhaseFrontFailureReason> &refusal);
// The segment traversed in the opposite direction: its start and end, entry and
// exit edges, exact endpoint carriers, rails, sign and matching are exchanged or
// inverted together.
[[nodiscard]] SurfaceTraceSegment reversed_trace_segment(SurfaceTraceSegment segment);
} // namespace surface_cell_tracing_detail

/** First failed producer predicate for an A4 hard-rail route; diagnostic only. */
enum class SurfaceHardRailRouteFailureLocus : int {
  None = 0,
  Pairing = 1,
  EmptyRoute = 2,
  EndpointAttachment = 3,
  MissingCarrier = 4,
  InvalidJunction = 5,
  InvalidStar = 6,
  SectorPath = 7,
  SectorTransport = 8,
  TerminalCarrier = 9,
};

struct SurfacePhaseFrontFailure {
  SurfacePhaseFrontFailureReason reason = SurfacePhaseFrontFailureReason::None;
  SurfaceHardRailRouteFailureLocus hardRailRouteLocus = SurfaceHardRailRouteFailureLocus::None;
  // Factory rejection is distinct from a pre-publication producer failure.
  std::optional<SurfacePhaseFrontProductErrorCode> publishedProductError;
  // Preserve the checked factory's typed first failed source predicate.
  std::optional<SurfacePhaseFrontSourceAuthorityDetail>
      publishedProductSourceAuthorityDetail;
  int firstFrontEdge = -1;
  int secondFrontEdge = -1;
  int routeStepIndex = -1;
  int cell = -1;
  int side = -1;
  int face = -1;
  int targetFace = -1;
  int sourceVertex = -1;
  int sourceEdge = -1;
  int secondarySourceEdge = -1;
  // Bounded, byte-stable source-topology first-predicate evidence; never used
  // to authorize production or change an A4 disposition.
  std::string hardRailRouteDiagnostic;
  std::string publishedProductSourceAuthoritySite;
};

const char *surface_phase_front_failure_reason_name(
    SurfacePhaseFrontFailureReason reason);

enum class SurfaceCellProducerDisposition : int {
  NotApplicable = 0,
  Produced = 1,
  Rejected = 2,
};

const char *surface_cell_producer_disposition_name(
    SurfaceCellProducerDisposition disposition);

enum class SurfacePhaseFrontProductErrorCode : int {
  InvalidSourceAuthority = 0,
  EmptyCells = 1,
  EmptyEdges = 2,
  DuplicateCellId = 3,
  InvalidCellRegion = 4,
  InvalidEdgeCell = 5,
  InvalidEdgeRegion = 6,
  InvalidOppositeEdge = 7,
  InvalidEventEdge = 8,
  DuplicatePeriodicRelationId = 9,
  InvalidPeriodicRelationRegion = 10,
  MissingPeriodicRelationOwner = 11,
  InvalidPeriodicRelationOwner = 12,
  DuplicateIsolationCertificate = 13,
  IsolationCertificateBijectionMismatch = 14,
  InvalidBoundedDiskRegion = 15,
  DuplicateBoundedDiskRegion = 16,
  InvalidSharedBoundaryInterval = 17,
  ConflictingPeriodicRelation = 18,
  NonReciprocalPeriodicRelation = 19,
  RepresentationRenumberedPeriodicRelation = 20,
};

// Typed detail for a checked factory's source-star route rejection.
enum class SurfacePhaseFrontSourceAuthorityDetail : int {
  MissingTerminalA3Path = 0,
  AmbiguousTerminalA3Path = 1,
  AtlasSourceMismatch = 2,
  MalformedSourceEdgeKey = 3,
  AbsentHardFeatureIncidence = 4,
  OverfullHardFeatureIncidence = 5,
  MissingRailTerminalContact = 6,
};

struct SurfacePhaseFrontProductError {
  SurfacePhaseFrontProductErrorCode code =
      SurfacePhaseFrontProductErrorCode::InvalidSourceAuthority;
  std::optional<SurfacePhaseFrontSourceAuthorityDetail> sourceAuthorityDetail;
  int edge = -1;
  int event = -1;
  std::optional<authority::CellId> cell;
  std::optional<authority::TopologyRegionId> region;
  std::optional<authority::PeriodicRelationId> periodicRelation;
  std::string sourceAuthoritySite;
};

/**
 * Exact reference frame of one produced uniform phase-front region. axisU is
 * the reference face's exact cross representative d and axisV is N x d for the
 * exact face normal N; both are unnormalised.
 */
struct UniformPhaseExactFrame {
  int referenceFaceRow = 0;
  std::array<ENumber, 3> axisU = {};
  std::array<ENumber, 3> axisV = {};
  /// the binary64 axes that drive location
  Eigen::RowVector3d binaryAxisU = Eigen::RowVector3d::Zero();
  /// the binary64 axes that drive location
  Eigen::RowVector3d binaryAxisV = Eigen::RowVector3d::Zero();
};

class SurfacePhaseFrontProduct {
public:
  using ConstructionResult =
      std::variant<SurfacePhaseFrontProduct, SurfacePhaseFrontProductError>;

  [[nodiscard]] static ConstructionResult
  make(int gridU, int gridV, SourceTopologyRegions sourceTopologyRegions,
       const Eigen::MatrixXi &sourceFaces, std::size_t sourceVertexCount,
       const authority::FieldTransportAtlas *fieldTransportAtlas,
       std::vector<SurfaceIsolationSeamTransportCertificate>
           isolationSeamTransportCertificates,
       std::vector<SurfacePeriodicHolonomy> periodicHolonomies,
       std::vector<SurfaceBoundedDiskBoundaryPhase> boundedDiskBoundaryPhases,
       std::vector<SurfaceFrontEdge> edges,
       std::vector<SurfaceFrontEvent> events,
       std::vector<SurfacePhaseFrontCell> cells,
       std::optional<SurfaceConformityPlanReceipt> conformityPlanReceipt =
           std::nullopt,
       std::set<authority::SourceEdgeTopologyKey> hardFeatureEdges = {},
       std::vector<int> sourceFaceBranchRotations = {},
       std::vector<SurfaceHardRailFieldTransition> hardRailFieldTransitions = {},
       std::vector<SurfaceHardRailRouteCertificate> hardRailRouteCertificates = {},
       SurfaceHardRailTerminalContacts hardRailTerminalContacts = {},
       SurfaceHardRailClosedChains hardRailClosedChains = {},
       SurfaceHardRailOpenChains hardRailOpenChains = {},
       std::vector<UniformPhaseExactFrame> uniformExactFrames = {});

  [[nodiscard]] int gridU() const noexcept { return gridU_; }
  [[nodiscard]] int gridV() const noexcept { return gridV_; }
  [[nodiscard]] const std::vector<UniformPhaseExactFrame> &
  uniformExactFrames() const noexcept {
    return uniformExactFrames_;
  }
  [[nodiscard]] const SourceTopologyRegions &sourceTopologyRegions() const noexcept {
    return sourceTopologyRegions_;
  }
  [[nodiscard]] const std::vector<SurfaceIsolationSeamTransportCertificate> &
  isolationSeamTransportCertificates() const noexcept {
    return isolationSeamTransportCertificates_;
  }
  [[nodiscard]] const std::vector<SurfacePeriodicHolonomy> &
  periodicHolonomies() const noexcept {
    return periodicHolonomies_;
  }
  [[nodiscard]] const std::vector<SurfaceBoundedDiskBoundaryPhase> &
  boundedDiskBoundaryPhases() const noexcept {
    return boundedDiskBoundaryPhases_;
  }
  [[nodiscard]] const std::vector<SurfaceFrontEdge> &edges() const noexcept {
    return edges_;
  }
  [[nodiscard]] const std::vector<SurfaceFrontEvent> &events() const noexcept {
    return events_;
  }
  [[nodiscard]] const std::vector<SurfacePhaseFrontCell> &cells() const noexcept {
    return cells_;
  }
  [[nodiscard]] const std::optional<SurfaceConformityPlanReceipt> &
  conformityPlanReceipt() const noexcept {
    return conformityPlanReceipt_;
  }
  [[nodiscard]] const std::set<authority::SourceEdgeTopologyKey> &
  hardFeatureEdges() const noexcept {
    return hardFeatureEdges_;
  }
  [[nodiscard]] const std::vector<int> &sourceFaceBranchRotations() const noexcept {
    return sourceFaceBranchRotations_;
  }
  [[nodiscard]] const std::vector<SurfaceHardRailFieldTransition> &
  hardRailFieldTransitions() const noexcept {
    return hardRailFieldTransitions_;
  }
  [[nodiscard]] const std::vector<SurfaceHardRailRouteCertificate> &
  hardRailRouteCertificates() const noexcept {
    return hardRailRouteCertificates_;
  }
  [[nodiscard]] const SurfaceHardRailTerminalContacts &
  hardRailTerminalContacts() const noexcept { return hardRailTerminalContacts_; }
  [[nodiscard]] const SurfaceHardRailClosedChains &
  hardRailClosedChains() const noexcept { return hardRailClosedChains_; }
  [[nodiscard]] const SurfaceHardRailOpenChains &
  hardRailOpenChains() const noexcept { return hardRailOpenChains_; }

private:
  SurfacePhaseFrontProduct(
      int gridU, int gridV, SourceTopologyRegions sourceTopologyRegions,
      std::vector<SurfaceIsolationSeamTransportCertificate>
          isolationSeamTransportCertificates,
      std::vector<SurfacePeriodicHolonomy> periodicHolonomies,
      std::vector<SurfaceBoundedDiskBoundaryPhase> boundedDiskBoundaryPhases,
      std::vector<SurfaceFrontEdge> edges,
      std::vector<SurfaceFrontEvent> events,
      std::vector<SurfacePhaseFrontCell> cells,
      std::optional<SurfaceConformityPlanReceipt> conformityPlanReceipt,
      std::set<authority::SourceEdgeTopologyKey> hardFeatureEdges,
      std::vector<int> sourceFaceBranchRotations,
      std::vector<SurfaceHardRailFieldTransition> hardRailFieldTransitions,
      std::vector<SurfaceHardRailRouteCertificate> hardRailRouteCertificates,
      SurfaceHardRailTerminalContacts hardRailTerminalContacts,
      SurfaceHardRailClosedChains hardRailClosedChains,
      SurfaceHardRailOpenChains hardRailOpenChains,
      std::vector<UniformPhaseExactFrame> uniformExactFrames)
      : gridU_(gridU), gridV_(gridV),
        sourceTopologyRegions_(std::move(sourceTopologyRegions)),
        isolationSeamTransportCertificates_(
            std::move(isolationSeamTransportCertificates)),
        periodicHolonomies_(std::move(periodicHolonomies)),
        boundedDiskBoundaryPhases_(std::move(boundedDiskBoundaryPhases)),
        edges_(std::move(edges)), events_(std::move(events)),
        cells_(std::move(cells)),
        conformityPlanReceipt_(std::move(conformityPlanReceipt)),
        hardFeatureEdges_(std::move(hardFeatureEdges)),
        sourceFaceBranchRotations_(std::move(sourceFaceBranchRotations)),
        hardRailFieldTransitions_(std::move(hardRailFieldTransitions)),
        hardRailRouteCertificates_(std::move(hardRailRouteCertificates)),
        hardRailTerminalContacts_(std::move(hardRailTerminalContacts)),
        hardRailClosedChains_(std::move(hardRailClosedChains)),
        hardRailOpenChains_(std::move(hardRailOpenChains)),
        uniformExactFrames_(std::move(uniformExactFrames)) {}

  int gridU_ = 0;
  int gridV_ = 0;
  SourceTopologyRegions sourceTopologyRegions_;
  std::vector<SurfaceIsolationSeamTransportCertificate>
      isolationSeamTransportCertificates_;
  std::vector<SurfacePeriodicHolonomy> periodicHolonomies_;
  std::vector<SurfaceBoundedDiskBoundaryPhase> boundedDiskBoundaryPhases_;
  std::vector<SurfaceFrontEdge> edges_;
  std::vector<SurfaceFrontEvent> events_;
  std::vector<SurfacePhaseFrontCell> cells_;
  std::optional<SurfaceConformityPlanReceipt> conformityPlanReceipt_;
  std::set<authority::SourceEdgeTopologyKey> hardFeatureEdges_;
  std::vector<int> sourceFaceBranchRotations_;
  std::vector<SurfaceHardRailFieldTransition> hardRailFieldTransitions_;
  std::vector<SurfaceHardRailRouteCertificate> hardRailRouteCertificates_;
  SurfaceHardRailTerminalContacts hardRailTerminalContacts_;
  SurfaceHardRailClosedChains hardRailClosedChains_;
  SurfaceHardRailOpenChains hardRailOpenChains_;
  std::vector<UniformPhaseExactFrame> uniformExactFrames_;
};

/** Report-only A3 consumption recorded for one scheduled span (RA-214 D4). */
struct SurfaceA3SpanCoverage {
  authority::NetworkArcId span;
  /// A3 region-boundary occurrences of the span: one per side to be tiled.
  std::size_t incidences = 0U;
  /// Front edges recording a shared-boundary interval on the span.
  std::size_t intervalEdges = 0U;
  /// Unit intervals tile [0, count] exactly once per incidence.
  bool covered = false;
};

struct SurfaceA3CoverageSummary {
  std::size_t scheduledSpans = 0U;
  std::size_t coveredSpans = 0U;
  std::size_t partialSpans = 0U;
  std::size_t unrecordedSpans = 0U;
  /// Interval edges naming a span absent from the A3 schedule.
  std::size_t foreignIntervalEdges = 0U;
  /// One entry per A3 schedule entry, in schedule order.
  std::vector<SurfaceA3SpanCoverage> spans;
};

/**
 * Observe which A3 spans an A4 edge set records as consumed. Pure and
 * report-only: it neither validates nor rejects, and a span whose breakpoints a
 * producer used without recording intervals reads as unrecorded.
 */
[[nodiscard]] SurfaceA3CoverageSummary summarize_a3_span_coverage(
    const std::vector<SurfaceFrontEdge> &edges,
    const GlobalConformityBaselinePlan &baseline);

struct NotApplicable {};

template <typename T> struct Produced {
  T product;
};

template <typename Failure> struct Rejected {
  Failure failure;
};

template <typename T, typename Failure = SurfacePhaseFrontFailure>
using ProducerOutcome =
    std::variant<NotApplicable, Produced<T>, Rejected<Failure>>;

class SurfacePhaseFrontResult {
public:
  using Product = SurfacePhaseFrontProduct;
  using Outcome = ProducerOutcome<Product>;

  SurfacePhaseFrontResult() = default;

  [[nodiscard]] static SurfacePhaseFrontResult not_applicable() {
    return SurfacePhaseFrontResult(Outcome{NotApplicable{}});
  }

  [[nodiscard]] static SurfacePhaseFrontResult produced(Product product) {
    if (product.cells().empty() || product.edges().empty() ||
        product.sourceTopologyRegions().regions().empty() ||
        product.sourceTopologyRegions().face_count() == 0U) {
      throw std::invalid_argument(
          "Produced phase-front outcome requires a complete nonempty product.");
    }
    return SurfacePhaseFrontResult(Outcome{Produced<Product>{std::move(product)}});
  }

  [[nodiscard]] static SurfacePhaseFrontResult rejected(
      SurfacePhaseFrontFailure failure) {
    if (failure.reason == SurfacePhaseFrontFailureReason::None) {
      throw std::invalid_argument(
          "Rejected phase-front outcome requires a typed failure.");
    }
    return SurfacePhaseFrontResult(
        Outcome{Rejected<SurfacePhaseFrontFailure>{std::move(failure)}});
  }

  [[nodiscard]] SurfaceCellProducerDisposition disposition() const noexcept {
    if (std::holds_alternative<Produced<Product>>(outcome_)) {
      return SurfaceCellProducerDisposition::Produced;
    }
    if (std::holds_alternative<Rejected<SurfacePhaseFrontFailure>>(outcome_)) {
      return SurfaceCellProducerDisposition::Rejected;
    }
    return SurfaceCellProducerDisposition::NotApplicable;
  }

  [[nodiscard]] bool is_produced() const noexcept {
    return std::holds_alternative<Produced<Product>>(outcome_);
  }

  [[nodiscard]] bool is_rejected() const noexcept {
    return std::holds_alternative<Rejected<SurfacePhaseFrontFailure>>(outcome_);
  }

  [[nodiscard]] bool is_not_applicable() const noexcept {
    return std::holds_alternative<NotApplicable>(outcome_);
  }

  [[nodiscard]] const Product *produced_product() const noexcept {
    const auto *produced = std::get_if<Produced<Product>>(&outcome_);
    return produced == nullptr ? nullptr : &produced->product;
  }

  [[nodiscard]] const Product &product() const {
    return std::get<Produced<Product>>(outcome_).product;
  }

  [[nodiscard]] SurfacePhaseFrontFailure *rejection() noexcept {
    auto *rejected =
        std::get_if<Rejected<SurfacePhaseFrontFailure>>(&outcome_);
    return rejected == nullptr ? nullptr : &rejected->failure;
  }

  [[nodiscard]] const SurfacePhaseFrontFailure *rejection() const noexcept {
    const auto *rejected =
        std::get_if<Rejected<SurfacePhaseFrontFailure>>(&outcome_);
    return rejected == nullptr ? nullptr : &rejected->failure;
  }

  [[nodiscard]] SurfacePhaseFrontFailureReason rejection_reason() const noexcept {
    const SurfacePhaseFrontFailure *failure = rejection();
    return failure == nullptr ? SurfacePhaseFrontFailureReason::None
                              : failure->reason;
  }

  [[nodiscard]] const Outcome &outcome() const noexcept { return outcome_; }

private:
  explicit SurfacePhaseFrontResult(Outcome outcome)
      : outcome_(std::move(outcome)) {}

  Outcome outcome_{NotApplicable{}};
};

/**
 * One cross-field separatrix emitted by a source-field singularity.
 *
 * A degree-four field singularity with integer numerator `k` owns `4-k`
 * outgoing branches.  These branches cannot be represented by the four
 * generic `(family, sign)` traces launched from one arbitrary incident face:
 * the field branch can move between families while the one-ring is unrolled.
 */
struct SurfaceSingularitySeparatrix {
  int sourceVertex = -1;
  int singularityIndexNumerator = 0;
  int expectedValence = 0;
  int branch = -1;
  int initialFace = -1;
  int family = -1;
  int sign = 0;
  double oneRingAngle = 0.0;
  SurfaceTraceResult trace;
};

struct SurfaceSingularitySeparatrixStats {
  int singularityCount = 0;
  int expectedBranches = 0;
  int enumeratedBranches = 0;
  int nonemptyBranches = 0;
  int reconciledSingularities = 0;
  int incompleteSingularities = 0;
  int invalidIndexCount = 0;
  bool metadataValid = true;
};

struct SurfaceCellProposal {
  int seedId = -1;
  bool accepted = false;
  CellRejectionReason rejection = CellRejectionReason::Accepted;
  double closureError = 0.0;
  std::array<SurfaceTracePoint, 4> corners;
  std::vector<SurfaceTraceSegment> sides;
  std::array<std::vector<SurfaceTraceSegment>, 4> boundaryPaths;
};

struct SurfaceWalkResult {
  SurfaceTracePoint point;
  SurfaceTraceResult trace;
};

struct SurfaceCellProposalStats {
  int attempted = 0;
  int accepted = 0;
  int rejectedClosure = 0;
  int rejectedBarrier = 0;
  int rejectedDegenerate = 0;
  int rejectedSourceSheet = 0;
  int rejectedFieldMetadata = 0;
  int rejectedSelfIntersection = 0;
  int rejectedInverted = 0;
  int rejectedDuplicateCorner = 0;
  int rejectedOutOfSize = 0;
  int rejectedHardRailCrossing = 0;
};

enum class SurfaceGuidePotentialStatus : int {
  SkippedUnresolved = 0,
  Available = 1,
};

struct SurfaceGuidePotential {
  SurfaceGuidePotentialStatus status =
      SurfaceGuidePotentialStatus::SkippedUnresolved;
};

struct SourceSurfaceLabels {
  std::vector<int> componentByFace;
  std::vector<int> localSheetByFace;
};

/**
 * Policy for intrinsic source-face charts used to prevent proximity-based
 * capture and projection from jumping between nearby surface sheets.
 */
struct SourceSurfaceClassifierOptions {
  /// Ordinary manifold curvature is traversable unless an edge is explicitly
  /// supplied in barrierEdges. Set false to split at adjacent face-normal dots
  /// below normalCompatibility.
  bool traverseUnmarkedSharpBends = true;
  /// Unitless cosine threshold in [0, 1]. Adjacent faces whose normal dot is
  /// below it form a sharp bend: the optional sharp-bend split separates them,
  /// and a close-sheet route may not cross them. With opposite sign it
  /// identifies opposing sheets.
  double normalCompatibility = 0.25;
  /// Euclidean close-sheet search radius measured in mean source-edge lengths.
  /// Opposing faces inside the radius stay in one sheet when a surface route
  /// between their centroids that crosses no sharp bend is at most pi times
  /// their separation, as the opposite walls of a round tube are; otherwise
  /// they are split.
  double closeSheetRadiusMeanEdges = 2.5;
  /// Faces within this many source-edge adjacency rings are intrinsically
  /// local and therefore excluded from close/opposing-sheet conflicts.
  int geodesicExclusionDepth = 2;
};

struct SurfaceCellTracingOptions {
  /// Enable the bounded uniform phase-labelled advancing-front proof.
  bool enableUniformPhaseFront = true;
  double defaultTargetSize = 1.0;
  double coverageRadiusFactor = 1.0;
  double maxTraceLength = 1.0;
  int maxTraceSegments = 128;
  double captureRadius = 0.0;
  double closureToleranceFactor = 0.25;
  double minimumCellSideFactor = 0.1;
  double maximumCellSideFactor = 4.0;
  double duplicateCornerToleranceFactor = 1.0e-6;
  std::vector<int> singularityVertices;
  /// Integer index numerators parallel to singularityVertices. When present,
  /// the tracer emits the exact `4-index` one-ring separatrix valence.
  std::vector<int> singularityIndexNumerators;
  std::vector<int> reliefCriticalVertices;
  std::vector<int> reliefRootVertices;
  Eigen::VectorXi reliefRegionLabels;
  std::set<authority::SourceEdgeTopologyKey> reliefBarrierEdges;
  /// Relief separatrices remain guidance until the arrangement embeds them.
  /// Only embedded separatrices are allowed to stop traces as hard barriers.
  bool reliefBarriersEmbedded = false;
  std::vector<int> separatrixVertices;
  std::vector<int> anchors;
  std::vector<SurfaceTracePoint> capturePoints;
  std::set<authority::SourceEdgeTopologyKey> hardFeatureEdges;
  std::vector<SurfaceCellRail> authoritativeRails;
  SurfaceHardRailTerminalContacts hardRailTerminalContacts;
  SurfaceHardRailClosedChains hardRailClosedChains;
  SurfaceHardRailOpenChains hardRailOpenChains;
  bool followCompatibleHardFeatureRails = true;
  // Raw classifier labels are ingress-only. Once SourceTopologyRegions is
  // constructed, downstream semantic consumers use sourceAuthority instead.
  std::vector<int> sourceFaceComponents;
  std::vector<int> sourceFaceSheets;
  const SourceTopologyRegions *sourceAuthority = nullptr;
  /// Production cross-field branch transport authority. Raw matching/effort
  /// inputs remain available only to legacy and focused test seams when this
  /// pointer is null.
  const authority::FieldTransportAtlas *fieldTransportAtlas = nullptr;
  /// Checked A2a ownership authority. When non-null it is authoritative for
  /// singularity membership/index/ports and mandatory rail ownership; raw
  /// singularity vectors remain legacy/focused-test ingress only.
  const FieldAlignedCurveNetwork *fieldAlignedNetwork = nullptr;
  /// Accepted A2b/A3 authority consumed by the production A4 shared-boundary cutover.
  const GlobalTopologyPlan *globalTopologyPlan = nullptr;
  const GlobalConformityBaselinePlan *globalConformityBaselinePlan = nullptr;
  /// D4: under a plan the uniform producer declines every region, so a
  /// producer that reads the plan builds it. Off by default until the
  /// production switch.
  bool declinePlannedUniformRegions = false;
  /// Set by the bounded numeric retry only. Periodic phase-front sides are then clipped
  /// in binary64, as before the exact side clip. Callers leave it false.
  bool boundedNumericRetry = false;
  [[nodiscard]] bool has_legacy_raw_singularity_ingress() const noexcept {
    return !singularityVertices.empty() || !singularityIndexNumerators.empty();
  }
  SurfaceGuidePotential guidePotential;
};

struct SurfaceCellNetwork {
  SurfacePhaseFrontResult phaseFront;
  std::vector<SurfaceTraceSeed> seeds;
  std::vector<SurfaceTraceResult> traces;
  std::vector<SurfaceSingularitySeparatrix> singularSeparatrices;
  SurfaceSingularitySeparatrixStats singularSeparatrixStats;
  std::vector<SurfaceCellProposal> proposals;
  std::vector<SurfaceCellRail> authoritativeRails;
  std::optional<SourceTopologyRegions> sourceTopologyRegions;
  std::vector<int> reliefRootVertices;
  Eigen::VectorXi reliefRegionLabels;
  std::set<authority::SourceEdgeTopologyKey> reliefBarrierEdges;
  SurfaceCellProposalStats stats;
};

struct SurfaceCellTracingOverlay {
  Eigen::MatrixXd crossGlyphStarts;
  Eigen::MatrixXd crossGlyphEnds;
  Eigen::VectorXi crossGlyphFamily;
  Eigen::MatrixXd seedPositions;
  Eigen::VectorXi seedProvenance;
  Eigen::MatrixXd traceSegmentStarts;
  Eigen::MatrixXd traceSegmentEnds;
  Eigen::VectorXi traceFamily;
  Eigen::VectorXi traceSign;
  Eigen::VectorXi traceTermination;
  Eigen::VectorXd cellClosureError;
  Eigen::VectorXi cellRejection;
};

namespace surface_cell_tracing_detail {

std::size_t source_vertex_extent(const Eigen::MatrixXi &faces);
authority::SourceEdgeTopologyKey edge_key(const int a, const int b,
                                           std::size_t vertexExtent);

Eigen::RowVector3d row3(const Eigen::MatrixXd &vertices,
                               const int vertex);

Eigen::RowVector3d cross3(const Eigen::RowVector3d &a,
                                 const Eigen::RowVector3d &b);

Eigen::RowVector3d point_position(const Eigen::MatrixXd &vertices,
                                         const Eigen::MatrixXi &faces,
                                         const SurfaceTracePoint &point);

Eigen::RowVector3d face_normal(const Eigen::MatrixXd &vertices,
                                      const Eigen::MatrixXi &faces,
                                      const int face);

Eigen::RowVector3d project_tangent(const Eigen::RowVector3d &direction,
                                          const Eigen::RowVector3d &normal);

std::map<authority::SourceEdgeTopologyKey, std::array<int, 2>>
edge_faces(const Eigen::MatrixXi &faces);

std::map<authority::SourceEdgeTopologyKey, int>
edge_matching_indices(
    const std::map<authority::SourceEdgeTopologyKey, std::array<int, 2>> &edgeFaces);

std::uint64_t isolation_seam_transport_certificate_hash(
    const SurfaceIsolationSeamTransportCertificate &certificate);

struct EdgeTransitionLookup {
  std::map<authority::SourceEdgeTopologyKey, fields::CrossFieldEdgeTransition> byEdge;
  const authority::FieldTransportAtlas *atlas = nullptr;
  bool duplicate = false;
};

EdgeTransitionLookup edge_transition_lookup(
    const std::vector<fields::CrossFieldEdgeTransition> &transitions,
    std::size_t vertexExtent);

EdgeTransitionLookup edge_transition_lookup(
    const authority::FieldTransportAtlas &atlas);

bool contains_vertex(const std::vector<int> &vertices,
                            const int vertex);

std::vector<std::vector<int>>
incident_faces_by_vertex(const int vertexCount, const Eigen::MatrixXi &faces);

SurfaceTracePoint vertex_point(
    const int vertex, const std::vector<std::vector<int>> &incident,
    const Eigen::MatrixXi &faces);

double target_size_at_vertex(const Eigen::VectorXd &targetSize,
                                    const int vertex,
                                    const double fallback);

void append_seed(std::vector<SurfaceTraceSeed> &seeds,
                        std::set<std::tuple<int, std::int64_t, std::int64_t,
                                                std::int64_t>> &seen,
                        const SurfaceTracePoint &point,
                        const SurfaceSeedProvenance provenance,
                        const int sourceId);

void append_hard_rail_seed(
    std::vector<SurfaceTraceSeed> &seeds,
    std::set<std::tuple<int, std::int64_t, std::int64_t, std::int64_t>> &seen,
    const SurfaceTracePoint &point, const SurfaceSeedProvenance provenance,
    authority::HardRailId railId);

bool point_on_edge(const Eigen::RowVector3d &bary, const int edgeCorner,
                          const double eps = 1.0e-10);

int hit_vertex(const Eigen::RowVector3d &bary,
                      const double eps = 1.0e-10);

int dominant_vertex_corner(const Eigen::RowVector3d &bary);

Eigen::RowVector3d remap_barycentric_to_neighbor(
    const Eigen::MatrixXi &faces, const int fromFace, const int toFace,
    const Eigen::RowVector3d &fromBary);

bool barycentric_derivative(const Eigen::MatrixXd &vertices,
                                   const Eigen::MatrixXi &faces,
                                   const int face,
                                   const Eigen::RowVector3d &direction,
                                   Eigen::RowVector3d &dbary);

bool source_faces_compatible(const SurfaceCellTracingOptions &options,
                                    const int a, const int b);

bool source_edge_is_authoritative_local_boundary(
    const SurfaceCellTracingOptions &options, const int faceCount,
    const int localFace, const std::array<int, 2> &fullIncident,
    const authority::SourceEdgeTopologyKey &edgeKey);

bool source_faces_share_component(const SurfaceCellTracingOptions &options,
                                  const int a, const int b);

struct SurfaceCellRailIntervalRef {
  explicit SurfaceCellRailIntervalRef(authority::HardRailId rail)
      : railId(rail) {}

  authority::HardRailId railId;
  int curveId = -1;
  int intervalIndex = -1;
  int sourceFace = -1;
  int sourceEdge = -1;
  std::optional<authority::SourceEdgeTopologyKey> edgeKey;
  bool closed = false;
  SurfaceCellRailKind kind = SurfaceCellRailKind::Boundary;
  SurfaceCellRailSample start;
  SurfaceCellRailSample end;
  struct FaceSideEmbedding {
    int sourceFace = -1;
    int sourceEdge = -1;
    int sideSign = 0;
    Eigen::RowVector3d startBarycentric = Eigen::RowVector3d::Zero();
    Eigen::RowVector3d endBarycentric = Eigen::RowVector3d::Zero();
  };
  std::vector<FaceSideEmbedding> incidentSides;
};

struct SurfaceCellRailIntervalSelection {
  const SurfaceCellRailIntervalRef *interval = nullptr;
  SurfaceCellRailIntervalRef::FaceSideEmbedding side;
};

enum class RailBuildStatus : int {
  Valid = 0,
  OddSampleCount = 1,
  InvalidSamplePair = 2,
  InvalidSourceEdge = 3,
  DuplicateRailId = 4,
  DuplicateInterval = 5,
  NonContiguousIntervals = 6,
  InvalidClosedLoop = 7,
  InvalidIncidentSides = 8,
  InvalidRailId = 9,
  EmptyRail = 10,
  InvalidSampleGeometry = 11,
  InvalidRailParameters = 12,
  DisconnectedIntervals = 13,
  TypedAuthorityMismatch = 14,
};

struct RailIntervalBuildResult {
  RailBuildStatus status = RailBuildStatus::Valid;
  std::vector<SurfaceCellRailIntervalRef> intervals;
  std::optional<authority::HardRailId> railId;
  int intervalIndex = -1;
};

enum class RailContinuationStatus : int {
  Found = 0,
  OpenEndpoint = 1,
  MissingInterval = 2,
  SideDiscontinuity = 3,
  SourceSheetBlocked = 4,
};

struct RailContinuationResult {
  RailContinuationStatus status = RailContinuationStatus::MissingInterval;
  SurfaceCellRailIntervalSelection selection;
};

int local_edge_for_key(const Eigen::MatrixXi &faces, const int face,
                       const authority::SourceEdgeTopologyKey &key);

authority::SourceEdgeTopologyKey local_edge_key(
    const Eigen::MatrixXi &faces, const int face, const int edge);

bool rail_sample_is_finite(const SurfaceCellRailSample &sample);

double rail_position_tolerance(const Eigen::RowVector3d &a,
                                      const Eigen::RowVector3d &b);

double rail_parameter_tolerance(const double a, const double b);

int rail_sample_source_vertex(const Eigen::MatrixXi &faces,
                                     const SurfaceCellRailSample &sample);

// Typed rail callers supply producer-owned source incidence; sample
// barycentrics can confirm a corner but must not invent source identity.
bool rail_sample_geometry_is_valid(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const SurfaceCellRailSample &sample,
    const std::optional<int> &publishedSourceVertex = std::nullopt);

// Exact production source identities are mandatory by default. The named
// diagnostic-only exception preserves historical first-failure oracles but
// must never serve as a producer or network authority boundary.
enum class RailIntervalAuthorityMode : int {
  RequireTypedSource = 0,
  LegacyStandaloneDiagnostic = 1,
};

RailIntervalBuildResult
rail_interval_refs(
    const std::vector<SurfaceCellRail> &rails,
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const std::map<authority::SourceEdgeTopologyKey, std::array<int, 2>>
        &edgeFaces,
    const FieldAlignedCurveNetwork *fieldAlignedNetwork = nullptr,
    RailIntervalAuthorityMode authorityMode =
        RailIntervalAuthorityMode::RequireTypedSource);

SurfaceCellRailIntervalSelection find_rail_interval(
    const std::vector<SurfaceCellRailIntervalRef> &intervals, const int face,
    const int edge);

RailContinuationResult find_next_rail_interval(
    const std::vector<SurfaceCellRailIntervalRef> &intervals,
    const SurfaceCellRailIntervalSelection &current, const int direction,
    const SurfaceCellTracingOptions &options);

double rail_parameter_at_position(
    const SurfaceCellRailIntervalRef &interval,
    const Eigen::RowVector3d &position);

Eigen::RowVector3d rail_direction(
    const SurfaceCellRailIntervalRef &interval, const int direction);

int branch_from_family_sign(const int family, const int sign);

void family_sign_from_branch(const int branch, int &family, int &sign);

Eigen::RowVector3d axis_for_family(const Eigen::MatrixXd &faceAxisX,
                                          const Eigen::MatrixXd &faceAxisY,
                                          const int face, const int family,
                                          const int sign);

std::int64_t quantized_barycentric_value(const double value);

SurfaceTraceState make_trace_state(const SurfaceTracePoint &point,
                                          const int entryEdge,
                                          const int family,
                                          const int sign);

int normalized_branch(const int branch);

// The field branch of `face` (0 +X, 1 +Y, 2 -X, 3 -Y) that follows the
// directed source edge a -> b, decided exactly on the stored doubles (O39);
// nothing when undecided.
[[nodiscard]] std::optional<int> exact_boundary_edge_field_branch(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const Eigen::MatrixXd &faceAxisX, const Eigen::MatrixXd &faceAxisY,
    int face, int a, int b);

// D4/D5 (RA-228): the A3 span breakpoints one Mandatory arc carries on its
// source edge, in ascending ordinal; a breakpoint on either end of the arc is
// included. Parameters are on the edge from its first vertex, and the arc
// covers [first, second] there.
struct SourceEdgeSpanBreakpoint {
  std::size_t ordinal = 0U;
  authority::FieldExactRational parameter;
};

struct SourceEdgeArcBreakpoints {
  authority::NetworkArcId span;
  authority::FieldExactRational first;
  authority::FieldExactRational second;
  std::vector<SourceEdgeSpanBreakpoint> breakpoints;
};

// D4/D5 (RA-228): every Mandatory arc on `mandatoryEdge`, read on source edge
// `edge` from the plan, in edge order. Nothing unless at most two arcs tile
// the edge and their spans locate every ordinal. Producers read source edges
// through the same rule.
[[nodiscard]] std::optional<std::vector<SourceEdgeArcBreakpoints>>
source_edge_arc_breakpoints(const GlobalTopologyPlan &topology,
                            const GlobalConformityBaselinePlan &baseline,
                            authority::NetworkEdgeId mandatoryEdge,
                            const authority::SourceEdgeTopologyKey &edge);

// D4 (RA-228): one unit interval of an annulus rim edge, with its span and the
// ordinals at the start and the end of the walk across it.
struct AnnulusRimInterval {
  authority::NetworkArcId span;
  std::size_t startOrdinal = 0U;
  std::size_t endOrdinal = 0U;
};

// D4 (RA-228): a rim source edge of a periodic annulus strip, read from the
// arcs on it (in edge order) as the strip walks it, from the edge's first
// vertex when `forward`. Entry k runs from walk parameter k/n to (k+1)/n,
// where n is the entry count. Nothing unless every arc starts and ends on a
// breakpoint, consecutive breakpoints are consecutive ordinals, and the
// breakpoints split the edge evenly.
[[nodiscard]] std::optional<std::vector<AnnulusRimInterval>>
read_annulus_rim_edge(const std::vector<SourceEdgeArcBreakpoints> &arcs,
                      bool forward);

SurfacePeriodicHolonomy canonicalize_periodic_holonomy(
    SurfacePeriodicHolonomy relation);

SurfacePeriodicHolonomyInsertStatus insert_periodic_holonomy(
    std::vector<SurfacePeriodicHolonomy> &relations,
    SurfacePeriodicHolonomy relation);

Eigen::RowVector3d transport_direction_between_faces(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const int sourceFace, const int targetFace,
    const Eigen::RowVector3d &direction);

struct BranchTransitionResult {
  bool valid = false;
  int matching = 0;
  double effort = 0.0;
  int family = 0;
  int sign = 1;
  double turnAngle = std::numeric_limits<double>::infinity();
  Eigen::RowVector3d direction = Eigen::RowVector3d::Zero();
  Eigen::RowVector3d transportedInput = Eigen::RowVector3d::Zero();
};

bool transition_faces_match(
    const fields::CrossFieldEdgeTransition &transition, const int sourceFace,
    const int targetFace);

BranchTransitionResult resolve_branch_transition(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const Eigen::MatrixXd &faceAxisX, const Eigen::MatrixXd &faceAxisY,
    const std::map<authority::SourceEdgeTopologyKey, std::array<int, 2>>
        &edgeFaces,
    const std::map<authority::SourceEdgeTopologyKey, int> &edgeMatchingIndices,
    const EdgeTransitionLookup &transitionLookup,
    const authority::SourceEdgeTopologyKey &edgeKey,
    const int sourceFace, const int targetFace, const int sourceFamily,
    const int sourceSign, const Eigen::RowVector3d &sourceDirection,
    const Eigen::VectorXi *edgeMatching, const Eigen::VectorXd *edgeEffort,
    const std::vector<fields::CrossFieldEdgeTransition> *edgeTransitions);

bool direction_enters_face_from_vertex(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const int face, const int vertex, const Eigen::RowVector3d &direction);

enum class VertexContinuationStatus : int {
  Found = 0,
  Boundary = 1,
  Feature = 2,
  SourceSheet = 3,
  FieldMetadata = 4,
};

struct VertexContinuationResult {
  VertexContinuationStatus status = VertexContinuationStatus::Boundary;
  int face = -1;
  int family = 0;
  int sign = 1;
  int matching = 0;
  double matchingEffort = 0.0;
  double turnAngle = std::numeric_limits<double>::infinity();
  Eigen::RowVector3d direction = Eigen::RowVector3d::Zero();
  std::vector<int> facePath;
};

struct VertexPathStep {
  int face = -1;
  std::optional<authority::SourceEdgeTopologyKey> edgeKey;
};

std::map<int, std::vector<VertexPathStep>> vertex_face_adjacency(
    const int vertex,
    const std::map<authority::SourceEdgeTopologyKey, std::array<int, 2>>
        &edgeFaces);

bool continuation_is_better(const VertexContinuationResult &candidate,
                                   const VertexContinuationResult &best);

VertexContinuationResult resolve_vertex_continuation(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const Eigen::MatrixXd &faceAxisX, const Eigen::MatrixXd &faceAxisY,
    const std::map<authority::SourceEdgeTopologyKey, std::array<int, 2>>
        &edgeFaces,
    const std::map<authority::SourceEdgeTopologyKey, int> &edgeMatchingIndices,
    const EdgeTransitionLookup &transitionLookup, const int currentFace,
    const int vertex, const int currentFamily, const int currentSign,
    const Eigen::RowVector3d &incomingDirection,
    const SurfaceCellTracingOptions &options,
    const Eigen::VectorXi *edgeMatching, const Eigen::VectorXd *edgeEffort,
    const std::vector<fields::CrossFieldEdgeTransition> *edgeTransitions);

Eigen::Vector2d project_for_quad_test(const Eigen::RowVector3d &point,
                                             const int dropAxis);

double orient2d(const Eigen::Vector2d &a, const Eigen::Vector2d &b,
                       const Eigen::Vector2d &c);

bool segments_intersect_2d(const Eigen::Vector2d &a,
                                  const Eigen::Vector2d &b,
                                  const Eigen::Vector2d &c,
                                  const Eigen::Vector2d &d);

bool point_on_segment_2d(const Eigen::Vector2d &point,
                                const Eigen::Vector2d &a,
                                const Eigen::Vector2d &b,
                                const double tolerance);

bool segments_intersect_beyond_shared_endpoint_2d(
    const Eigen::Vector2d &a, const Eigen::Vector2d &b,
    const Eigen::Vector2d &c, const Eigen::Vector2d &d);

CellRejectionReason classify_quad_loop(
    const std::array<Eigen::RowVector3d, 4> &corners, const double h,
    const Eigen::RowVector3d &expectedNormal,
    const SurfaceCellTracingOptions &options);

bool quad_loop_is_valid(const std::array<Eigen::RowVector3d, 4> &corners,
                               const double h);


bool trace_segment_crosses_authoritative_rail(
    const SurfaceTraceSegment &segment,
    const std::vector<SurfaceCellRail> &rails);

CellRejectionReason validate_closed_boundary_paths(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const std::array<SurfaceTracePoint, 4> &corners,
    const std::array<std::vector<SurfaceTraceSegment>, 4> &boundaryPaths,
    const double tolerance);

SurfaceTracePoint vertex_point_in_face(const Eigen::MatrixXi &faces,
                                              const int face,
                                              const int vertex);

struct AdaptiveSeedCandidate {
  double normalizedDistance = 0.0;
  int face = -1;
  int corner = -1;
  int vertex = -1;

  bool operator<(const AdaptiveSeedCandidate &other) const {
    if (std::abs(normalizedDistance - other.normalizedDistance) > 1.0e-14) {
      return normalizedDistance < other.normalizedDistance;
    }
    return std::tie(face, corner, vertex) >
           std::tie(other.face, other.corner, other.vertex);
  }
};

std::set<authority::SourceEdgeTopologyKey> combined_barrier_edges(
    const SurfaceCellTracingOptions &options);

int seed_anchor_vertex(const SurfaceTraceSeed &seed,
                              const Eigen::MatrixXi &faces,
                              const int vertexCount);

int face_label_or_default(const std::vector<int> &labels,
                                 const int face,
                                 const int fallback);

bool trace_respects_face_labels(const SurfaceTraceResult &trace,
                                       const std::vector<int> &components,
                                       const std::vector<int> &sheets);

/**
 * Topological field traces may cross local sheet-chart boundaries through
 * source adjacency, but may never cross a connected-component boundary.
 */
bool trace_respects_source_component(const SurfaceTraceResult &trace,
                                     const std::vector<int> &components);

SourceSurfaceLabels classify_source_surface_labels(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const std::set<authority::SourceEdgeTopologyKey> &barrierEdges = {},
    const SourceSurfaceClassifierOptions &options = {});

std::optional<SourceTopologyRegions> build_source_topology_regions(
    const Eigen::MatrixXi &faces,
    const SurfaceCellTracingOptions &options);

bool source_edge_is_internal_isolation_seam(
    const SurfaceCellTracingOptions &options, const int faceCount,
    const std::vector<authority::TopologyRegionId> &regionByFace,
    const int firstFace,
    const int secondFace, const authority::SourceEdgeTopologyKey &edgeKey);

bool source_surface_classifier_options_valid(
    const SourceSurfaceClassifierOptions &options);
struct IntrinsicSurfaceGraph {
  std::vector<std::vector<std::pair<int, double>>> adjacency;
  int faceCount = 0;

  int node(const int face, const int corner) const {
    return face * 3 + corner;
  }
};

bool trace_point_is_valid(const SurfaceTracePoint &point,
                                 const Eigen::MatrixXi &faces);

IntrinsicSurfaceGraph build_intrinsic_surface_graph(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const SurfaceCellTracingOptions &options,
    const std::set<authority::SourceEdgeTopologyKey> &barrierEdges);

Eigen::VectorXd intrinsic_distances_from_points(
    const IntrinsicSurfaceGraph &graph, const Eigen::MatrixXd &vertices,
    const Eigen::MatrixXi &faces,
    const std::vector<SurfaceTracePoint> &sources);

double intrinsic_distance_to_point(
    const IntrinsicSurfaceGraph &graph, const Eigen::MatrixXd &vertices,
    const Eigen::MatrixXi &faces, const Eigen::VectorXd &distance,
    const SurfaceTracePoint &target);

double intrinsic_same_sheet_distance(
    const IntrinsicSurfaceGraph &graph, const Eigen::MatrixXd &vertices,
    const Eigen::MatrixXi &faces, const SurfaceTracePoint &source,
    const SurfaceTracePoint &target);

Eigen::VectorXd graph_distances_from_vertices(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const std::vector<int> &sourceVertices,
    const std::set<authority::SourceEdgeTopologyKey> &barrierEdges = {});

} // namespace surface_cell_tracing_detail

std::vector<SurfaceTraceSeed> generate_deterministic_surface_seeds(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const Eigen::VectorXd &targetSize,
    const SurfaceCellTracingOptions &options = {});

SurfaceTraceResult trace_surface_field(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const Eigen::MatrixXd &faceAxisX, const Eigen::MatrixXd &faceAxisY,
    const SurfaceTraceSeed &seed, const int family, const int sign,
    const SurfaceCellTracingOptions &options = {},
    const Eigen::VectorXi *edgeMatching = nullptr,
    const Eigen::VectorXd *edgeEffort = nullptr,
    const std::vector<fields::CrossFieldEdgeTransition> *edgeTransitions =
        nullptr);

SurfaceWalkResult walk_surface_field(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const Eigen::MatrixXd &faceAxisX, const Eigen::MatrixXd &faceAxisY,
    const SurfaceTracePoint &start, const int family, const int sign,
    const double distance, const SurfaceCellTracingOptions &options = {},
    const Eigen::VectorXi *edgeMatching = nullptr,
    const Eigen::VectorXd *edgeEffort = nullptr,
    const std::vector<fields::CrossFieldEdgeTransition> *edgeTransitions =
        nullptr);

void cross_field_axes(const fields::CrossFieldResult &crossField,
                             Eigen::MatrixXd &faceAxisX,
                             Eigen::MatrixXd &faceAxisY);

SurfaceTraceResult trace_surface_field(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const fields::CrossFieldResult &crossField, const SurfaceTraceSeed &seed,
    const int family, const int sign,
    const SurfaceCellTracingOptions &options = {});

SurfaceCellProposal make_surface_cell_proposal(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const Eigen::MatrixXd &faceAxisX, const Eigen::MatrixXd &faceAxisY,
    const Eigen::VectorXd &targetSize, const SurfaceTraceSeed &seed,
    const SurfaceCellTracingOptions &options = {},
    const Eigen::VectorXi *edgeMatching = nullptr,
    const Eigen::VectorXd *edgeEffort = nullptr,
    const std::vector<fields::CrossFieldEdgeTransition> *edgeTransitions =
        nullptr);

SurfaceCellProposal make_surface_cell_proposal(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const fields::CrossFieldResult &crossField, const Eigen::VectorXd &targetSize,
    const SurfaceTraceSeed &seed,
    const SurfaceCellTracingOptions &options = {});

SurfaceCellNetwork build_surface_cell_network(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const Eigen::MatrixXd &faceAxisX, const Eigen::MatrixXd &faceAxisY,
    const Eigen::VectorXd &targetSize,
    const SurfaceCellTracingOptions &options = {},
    const Eigen::VectorXi *edgeMatching = nullptr,
    const Eigen::VectorXd *edgeEffort = nullptr,
    const std::vector<fields::CrossFieldEdgeTransition> *edgeTransitions =
        nullptr,
    const std::vector<std::array<ENumber, 3>> *exactRepresentatives = nullptr);

SurfaceCellNetwork build_surface_cell_network(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const fields::CrossFieldResult &crossField, const Eigen::VectorXd &targetSize,
    const SurfaceCellTracingOptions &options = {});

/**
 * D5 disc corners (RA-224): the source-boundary vertices where the field
 * branch that follows the boundary changes. The branch of the rim edge that
 * enters a vertex is carried across the vertex's face fan and compared with
 * the branch of the rim edge that leaves it, by the bounded-disk producer's
 * alignment and transport rules. A vertex where a branch is undecided or the
 * fan cannot be crossed is reported too. Sorted; independent of regions and of
 * face-row order. Without an atlas the transport is the principal matching.
 * Each side of every hard-feature edge is read the same way, from that side's
 * faces: the walk around a vertex on one side stops at the next rim or
 * hard-feature edge on that side.
 */
[[nodiscard]] std::vector<authority::SourceVertexId>
derive_boundary_field_corner_vertices(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const Eigen::MatrixXd &faceAxisX, const Eigen::MatrixXd &faceAxisY,
    const authority::FieldTransportAtlas *fieldTransportAtlas = nullptr,
    const std::set<authority::SourceEdgeTopologyKey> &hardFeatureEdges = {});

/**
 * SCRATCH TRIAL: quarter turns of each sector at a boundary vertex, read from the field. Each tuple is
 * (vertex, from, to, gap): the wedge runs counter-clockwise from the side edge `from` to the side edge
 * `to`, and gap is the interior of the region on that wedge in quarter turns (1, 2, 3 or 4), or nothing
 * when a side edge has no field branch or the fan cannot be carried (not a whole number of quarter turns).
 */
[[nodiscard]] std::vector<std::tuple<authority::SourceVertexId, authority::SourceEdgeTopologyKey,
                                     authority::SourceEdgeTopologyKey, std::optional<int>>>
derive_boundary_field_sector_quarter_turns(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const Eigen::MatrixXd &faceAxisX, const Eigen::MatrixXd &faceAxisY,
    const authority::FieldTransportAtlas *fieldTransportAtlas = nullptr,
    const std::set<authority::SourceEdgeTopologyKey> &hardFeatureEdges = {},
    std::vector<TrialLaunchSector> *withFaces = nullptr);

/**
 * D4 annulus rims (RA-228): every endpoint of a boundary edge of a region with
 * Euler characteristic 0 and two boundary loops, the regions the periodic
 * annulus producer can take. A chained A3 schedule stops at these vertices,
 * so each annulus rim edge keeps a breakpoint at both ends. Sorted, unique.
 */
[[nodiscard]] std::vector<authority::SourceVertexId>
derive_annulus_rim_stop_vertices(const SourceTopologyRegions &regions);

SurfaceCellTracingOverlay make_surface_cell_tracing_overlay(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const Eigen::MatrixXd &faceAxisX, const Eigen::MatrixXd &faceAxisY,
    const Eigen::VectorXd &targetSize, const SurfaceCellNetwork &network,
    const double glyphScale = 0.25);

} // namespace directional::geometry

#endif // DIRECTIONAL_GEOMETRY_SURFACE_CELL_TRACING_H
