// This file is part of Directional, a library for directional field processing.
// Copyright (C) 2026 Amir Vaxman <avaxman@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#pragma once

#ifndef DIRECTIONAL_GEOMETRY_SURFACE_ARRANGEMENT_H
#define DIRECTIONAL_GEOMETRY_SURFACE_ARRANGEMENT_H

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <stdexcept>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

#include <Eigen/Dense>

#include <directional/authority/SourceCanonicalOrder.h>
#include <directional/geometry/SourceChartTransitions.h>
#include <directional/geometry/SurfaceCellOwnership.h>
#include <directional/geometry/SurfaceCellTracing.h>
#include <directional/numerics/ExactGeometry.h>

namespace directional::geometry {

enum class SurfaceArrangementCellClass : int {
  Exterior = 0,
  RegularQuad = 1,
  PatchCandidate = 2,
  NonDisk = 3,
};

enum class SurfaceArrangementRejectReason : int {
  None = 0,
  NonAlternatingFamilies = 1,
  NotFourSided = 2,
  OddBoundaryParity = 3,
  HardFeatureCrossing = 4,
  Sliver = 5,
};

enum class SurfaceArrangementIncidenceFailure : int {
  None = 0,
  SourceTransitionUnavailable = 1,
  MissingWedge = 2,
  AmbiguousWedge = 3,
  AmbiguousRayOrder = 4,
  InvalidTwin = 5,
  MissingSuccessor = 6,
  DuplicatePredecessor = 7,
  EndpointDiscontinuity = 8,
  IncompletePermutation = 9,
  RepeatedHalfedgeCycle = 10,
  RepeatedNodeCycle = 11,
  RepeatedEdgeCycle = 12,
  ShortCycle = 13,
  NonManifoldSourceEdge = 14,
  ContradictoryBoundarySide = 15,
  BoundaryLoopOwnerCount = 16,
  BoundaryCoverageGap = 17,
  BoundaryCoverageOverlap = 18,
  BoundaryContinuationDiscontinuity = 19,
  BoundaryAliasConflict = 20,
  BoundaryLocalPermutationConflict = 21,
  BoundaryRotationalSystemConflict = 22,
  BoundaryFanSectorCoverConflict = 23,
  AmbiguousPrimaryProvenance = 24,
  AmbiguousProposalOccurrence = 25,
  SourceCanonicalOrderRefused = 26,
};

inline const char *surface_arrangement_incidence_failure_name(
    const SurfaceArrangementIncidenceFailure failure) {
  switch (failure) {
  case SurfaceArrangementIncidenceFailure::None:
    return "None";
  case SurfaceArrangementIncidenceFailure::SourceTransitionUnavailable:
    return "SourceTransitionUnavailable";
  case SurfaceArrangementIncidenceFailure::MissingWedge:
    return "MissingWedge";
  case SurfaceArrangementIncidenceFailure::AmbiguousWedge:
    return "AmbiguousWedge";
  case SurfaceArrangementIncidenceFailure::AmbiguousRayOrder:
    return "AmbiguousRayOrder";
  case SurfaceArrangementIncidenceFailure::InvalidTwin:
    return "InvalidTwin";
  case SurfaceArrangementIncidenceFailure::MissingSuccessor:
    return "MissingSuccessor";
  case SurfaceArrangementIncidenceFailure::DuplicatePredecessor:
    return "DuplicatePredecessor";
  case SurfaceArrangementIncidenceFailure::EndpointDiscontinuity:
    return "EndpointDiscontinuity";
  case SurfaceArrangementIncidenceFailure::IncompletePermutation:
    return "IncompletePermutation";
  case SurfaceArrangementIncidenceFailure::RepeatedHalfedgeCycle:
    return "RepeatedHalfedgeCycle";
  case SurfaceArrangementIncidenceFailure::RepeatedNodeCycle:
    return "RepeatedNodeCycle";
  case SurfaceArrangementIncidenceFailure::RepeatedEdgeCycle:
    return "RepeatedEdgeCycle";
  case SurfaceArrangementIncidenceFailure::ShortCycle:
    return "ShortCycle";
  case SurfaceArrangementIncidenceFailure::NonManifoldSourceEdge:
    return "NonManifoldSourceEdge";
  case SurfaceArrangementIncidenceFailure::ContradictoryBoundarySide:
    return "ContradictoryBoundarySide";
  case SurfaceArrangementIncidenceFailure::BoundaryLoopOwnerCount:
    return "BoundaryLoopOwnerCount";
  case SurfaceArrangementIncidenceFailure::BoundaryCoverageGap:
    return "BoundaryCoverageGap";
  case SurfaceArrangementIncidenceFailure::BoundaryCoverageOverlap:
    return "BoundaryCoverageOverlap";
  case SurfaceArrangementIncidenceFailure::BoundaryContinuationDiscontinuity:
    return "BoundaryContinuationDiscontinuity";
  case SurfaceArrangementIncidenceFailure::BoundaryAliasConflict:
    return "BoundaryAliasConflict";
  case SurfaceArrangementIncidenceFailure::BoundaryLocalPermutationConflict:
    return "BoundaryLocalPermutationConflict";
  case SurfaceArrangementIncidenceFailure::BoundaryRotationalSystemConflict:
    return "BoundaryRotationalSystemConflict";
  case SurfaceArrangementIncidenceFailure::BoundaryFanSectorCoverConflict:
    return "BoundaryFanSectorCoverConflict";
  case SurfaceArrangementIncidenceFailure::AmbiguousPrimaryProvenance:
    return "AmbiguousPrimaryProvenance";
  case SurfaceArrangementIncidenceFailure::AmbiguousProposalOccurrence:
    return "AmbiguousProposalOccurrence";
  case SurfaceArrangementIncidenceFailure::SourceCanonicalOrderRefused:
    return "SourceCanonicalOrderRefused";
  }
  return "Unknown";
}

enum class SurfaceArrangementBoundaryFanConflict : int {
  None = 0,
  MissingCanonicalPair = 1,
  ExteriorPairMismatch = 2,
  ZeroChartWitness = 3,
  MultipleChartWitnesses = 4,
  NormalizedChartEntityMismatch = 5,
  TransitionRootMismatch = 6,
  ConflictingDuplicateWitnessScores = 7,
  InvalidOrientedInterval = 8,
  IncompleteIncomingTargetCover = 9,
  HardRailSeparatorOrOrbitConflict = 10,
};

enum class SurfaceArrangementIntervalFailure : int {
  None = 0,
  MissingFanIdentity = 1,
  MissingIdentityWedge = 2,
  MissingDirectedProvenance = 3,
  MissingChartWitness = 4,
  EntityMismatch = 5,
  RootMismatch = 6,
  NoAdmissibleLift = 7,
  MultipleAdmissibleLifts = 8,
  NonIntegralLiftTurn = 9,
  DuplicateLiftedAngle = 10,
  MissingSourceRay = 11,
  MissingTargetRay = 12,
  ReverseLiftedOrder = 13,
  NonAdjacentLiftedPair = 14,
  ThirdRayIntrusion = 15,
  InvalidLiftTurnDifference = 16,
  NonPositiveSpan = 17,
  SpanOutsideWedge = 18,
  IdentityIntervalConflict = 19,
};

inline const char *surface_arrangement_boundary_fan_conflict_name(
    const SurfaceArrangementBoundaryFanConflict conflict) {
  switch (conflict) {
  case SurfaceArrangementBoundaryFanConflict::None:
    return "None";
  case SurfaceArrangementBoundaryFanConflict::MissingCanonicalPair:
    return "MissingCanonicalPair";
  case SurfaceArrangementBoundaryFanConflict::ExteriorPairMismatch:
    return "ExteriorPairMismatch";
  case SurfaceArrangementBoundaryFanConflict::ZeroChartWitness:
    return "ZeroChartWitness";
  case SurfaceArrangementBoundaryFanConflict::MultipleChartWitnesses:
    return "MultipleChartWitnesses";
  case SurfaceArrangementBoundaryFanConflict::NormalizedChartEntityMismatch:
    return "NormalizedChartEntityMismatch";
  case SurfaceArrangementBoundaryFanConflict::TransitionRootMismatch:
    return "TransitionRootMismatch";
  case SurfaceArrangementBoundaryFanConflict::ConflictingDuplicateWitnessScores:
    return "ConflictingDuplicateWitnessScores";
  case SurfaceArrangementBoundaryFanConflict::InvalidOrientedInterval:
    return "InvalidOrientedInterval";
  case SurfaceArrangementBoundaryFanConflict::IncompleteIncomingTargetCover:
    return "IncompleteIncomingTargetCover";
  case SurfaceArrangementBoundaryFanConflict::HardRailSeparatorOrOrbitConflict:
    return "HardRailSeparatorOrOrbitConflict";
  }
  return "Unknown";
}

inline const char *surface_arrangement_interval_failure_name(
    const SurfaceArrangementIntervalFailure failure) {
  switch (failure) {
  case SurfaceArrangementIntervalFailure::None:
    return "None";
  case SurfaceArrangementIntervalFailure::MissingFanIdentity:
    return "MissingFanIdentity";
  case SurfaceArrangementIntervalFailure::MissingIdentityWedge:
    return "MissingIdentityWedge";
  case SurfaceArrangementIntervalFailure::MissingDirectedProvenance:
    return "MissingDirectedProvenance";
  case SurfaceArrangementIntervalFailure::MissingChartWitness:
    return "MissingChartWitness";
  case SurfaceArrangementIntervalFailure::EntityMismatch:
    return "EntityMismatch";
  case SurfaceArrangementIntervalFailure::RootMismatch:
    return "RootMismatch";
  case SurfaceArrangementIntervalFailure::NoAdmissibleLift:
    return "NoAdmissibleLift";
  case SurfaceArrangementIntervalFailure::MultipleAdmissibleLifts:
    return "MultipleAdmissibleLifts";
  case SurfaceArrangementIntervalFailure::NonIntegralLiftTurn:
    return "NonIntegralLiftTurn";
  case SurfaceArrangementIntervalFailure::DuplicateLiftedAngle:
    return "DuplicateLiftedAngle";
  case SurfaceArrangementIntervalFailure::MissingSourceRay:
    return "MissingSourceRay";
  case SurfaceArrangementIntervalFailure::MissingTargetRay:
    return "MissingTargetRay";
  case SurfaceArrangementIntervalFailure::ReverseLiftedOrder:
    return "ReverseLiftedOrder";
  case SurfaceArrangementIntervalFailure::NonAdjacentLiftedPair:
    return "NonAdjacentLiftedPair";
  case SurfaceArrangementIntervalFailure::ThirdRayIntrusion:
    return "ThirdRayIntrusion";
  case SurfaceArrangementIntervalFailure::InvalidLiftTurnDifference:
    return "InvalidLiftTurnDifference";
  case SurfaceArrangementIntervalFailure::NonPositiveSpan:
    return "NonPositiveSpan";
  case SurfaceArrangementIntervalFailure::SpanOutsideWedge:
    return "SpanOutsideWedge";
  case SurfaceArrangementIntervalFailure::IdentityIntervalConflict:
    return "IdentityIntervalConflict";
  }
  return "Unknown";
}

struct SurfaceArrangementOptions {
  bool insertBoundaryRails = true;
  /// Use complete proposal cycles as authoritative directed cell incidence.
  /// This bypasses fan-sector inference for the phase-front producer path.
  bool useAuthoritativeProposalCycles = false;
  std::set<authority::SourceEdgeTopologyKey> hardFeatureEdges;
  const SourceTopologyRegions *sourceAuthority = nullptr;
};

struct SurfaceArrangementArc {
  int id = -1;
  int sourceFace = -1;
  Eigen::RowVector3d startBarycentric = Eigen::RowVector3d::Zero();
  Eigen::RowVector3d endBarycentric = Eigen::RowVector3d::Zero();
  // Exact endpoint carriers, as in FlowRepArc. Empty unless the producer holds
  // the exact value; cleared whenever an endpoint moves without one.
  std::optional<authority::ExactSourcePoint> startExactPoint;
  std::optional<authority::ExactSourcePoint> endExactPoint;
  std::optional<std::array<authority::FieldExactRational, 3>>
      startExactBarycentric;
  std::optional<std::array<authority::FieldExactRational, 3>>
      endExactBarycentric;
  int family = 0;
  int strand = -1;
  int featureClass = 0;
  bool hardFeature = false;
  int provenance = -1;
  std::optional<authority::HardRailId> railId;
  int curveId = -1;
  std::optional<authority::TopologyRegionId> sourceTopologyRegion;
  std::optional<SourceProjectionChart> sourceChart;
  int proposalId = -1;
  int proposalSeedId = -1;
  int proposalSide = -1;
  int proposalBoundarySegment = -1;
  double railT0 = 0.0;
  double railT1 = 1.0;
  bool layoutSupport = false;
  bool singularitySupport = false;
};

struct SurfaceArrangementNodeOccurrence {
  int sourceFace = -1;
  Eigen::RowVector3d barycentric = Eigen::RowVector3d::Zero();
  // Exact source-chart scope. Edge-interior arrangement nodes may be shared
  // geometrically by two source sheets, so the node-level primary chart is
  // not sufficient to select an oriented halfedge endpoint.
  std::optional<authority::TopologyRegionId> sourceTopologyRegion;
  std::optional<SourceProjectionChart> sourceChart;
  int sourceArc = -1;
  int provenance = -1;
  std::optional<authority::HardRailId> railId;
  int curveId = -1;
  double sourceT0 = 0.0;
  double sourceT1 = 0.0;
  double railT0 = 0.0;
  double railT1 = 0.0;
};

struct SurfaceArrangementProvenance {
  int sourceArc = -1;
  int provenance = -1;
  int sourceFace = -1;
  int family = -1;
  int strand = -1;
  int featureClass = 0;
  bool hardFeature = false;
  bool layoutSupport = false;
  bool singularitySupport = false;
  std::optional<authority::HardRailId> railId;
  int curveId = -1;
  std::optional<authority::TopologyRegionId> sourceTopologyRegion;
  std::optional<SourceProjectionChart> sourceChart;
  int proposalId = -1;
  int proposalSeedId = -1;
  int proposalSide = -1;
  int proposalBoundarySegment = -1;
  double sourceT0 = 0.0;
  double sourceT1 = 1.0;
  double railT0 = 0.0;
  double railT1 = 1.0;
};

struct SurfaceArrangementNode {
  int id = -1;
  int sourceFace = -1;
  std::optional<authority::TopologyRegionId> sourceTopologyRegion;
  std::optional<SourceProjectionChart> sourceChart;
  bool hardBarrierCrossing = false;
  Eigen::RowVector3d barycentric = Eigen::RowVector3d::Zero();
  int sourceEdge = -1;
  double sourceEdgeParameter = 0.0;
  std::vector<SurfaceArrangementNodeOccurrence> occurrences;
};

struct SurfaceArrangementHalfedge {
  int id = -1;
  int twin = -1;
  int next = -1;
  int from = -1;
  int to = -1;
  int sourceArc = -1;
  int family = -1;
  int strand = -1;
  int featureClass = 0;
  int sourceFace = -1;
  double sourceT0 = 0.0;
  double sourceT1 = 1.0;
  bool hardFeature = false;
  bool layoutSupport = false;
  bool singularitySupport = false;
  std::optional<authority::HardRailId> railId;
  int curveId = -1;
  std::optional<authority::TopologyRegionId> sourceTopologyRegion;
  std::optional<SourceProjectionChart> sourceChart;
  int proposalId = -1;
  int proposalSeedId = -1;
  int proposalSide = -1;
  int proposalBoundarySegment = -1;
  // Exact transition-component root proven for the complete directed bounded
  // orbit. This is distinct from the halfedge's full provenance, which may
  // legitimately contain charts from both sides of a hard rail.
  int authoritativeChartRoot = -1;
  double railT0 = 0.0;
  double railT1 = 1.0;
  std::vector<SurfaceArrangementProvenance> provenance;
  int cell = -1;
};

struct SurfaceArrangementCell {
  int id = -1;
  int sourceFace = -1;
  // Exact ownership scope of the oriented cell.  Source-face support is kept
  // separately because one cell can span many source triangles while still
  // belonging to one connected component and one source sheet.
  std::optional<authority::TopologyRegionId> sourceTopologyRegion;
  std::optional<authority::SurfaceCellOwnershipClassId>
      sourceOwnershipClass;
  std::vector<SourceProjectionChart> sourceCharts;
  std::vector<int> sourceFaces;
  std::vector<int> halfedges;
  // Start offsets of each directed boundary cycle in halfedges. A disk has
  // exactly one offset {0}; multiply connected bounded cells retain every
  // boundary cycle explicitly instead of flattening them into one fake walk.
  std::vector<int> boundaryCycleOffsets;
  // Canonical source-boundary loops touched by this arrangement region.
  // IDs are derived from exact source-edge connectivity and are independent
  // of source-face row order, traversal start, and whole-mesh orientation.
  std::vector<int> sourceBoundaryLoopIds;
  // -1 means this region owns the exterior side of every recorded source
  // boundary loop, +1 means it owns the interior side, and 0 means it has no
  // authoritative source-boundary witness.
  int sourceBoundarySide = 0;
  std::vector<int> sideFamilies;
  std::vector<int> sideEdgeCounts;
  double signedArea = 0.0;
  double area = 0.0;
  bool boundaryCycle = false;
  bool closed = false;
  bool disk = false;
  // A cut-cell disk has a complete face-boundary walk whose bridge tree joins
  // two or more simple boundary cores. The bridge is traversed once on each
  // side but is never decomposed after successor construction.
  bool cutCellDisk = false;
  // A bridge excursion is a dangling bridge tree attached to fewer than two
  // simple boundary cores. It remains an explicit non-disk repair candidate
  // and is never decomposed after successor construction.
  bool bridgeExcursion = false;
  // A support-only cycle has no non-bridge boundary core (for example an
  // isolated open layout strand). It remains an explicit non-disk candidate
  // so every directed halfedge has transactional cell ownership.
  bool supportOnlyCycle = false;
  int boundaryComponentCount = 0;
  int eulerCharacteristic = 0;
  bool quadReady = false;
  SurfaceArrangementCellClass cellClass =
      SurfaceArrangementCellClass::PatchCandidate;
  SurfaceArrangementRejectReason rejectReason =
      SurfaceArrangementRejectReason::None;
};

inline bool surface_arrangement_boundary_cycle_ranges(
    const SurfaceArrangementCell &cell,
    std::vector<std::pair<std::size_t, std::size_t>> &ranges) {
  ranges.clear();
  if (cell.halfedges.empty()) {
    return false;
  }
  std::vector<int> offsets = cell.boundaryCycleOffsets;
  if (offsets.empty()) {
    offsets.push_back(0);
  }
  if (offsets.front() != 0) {
    return false;
  }
  for (std::size_t index = 0; index < offsets.size(); ++index) {
    const int begin = offsets[index];
    const int end = index + 1U < offsets.size()
                        ? offsets[index + 1U]
                        : static_cast<int>(cell.halfedges.size());
    if (begin < 0 || end <= begin ||
        end > static_cast<int>(cell.halfedges.size()) ||
        (index > 0U && offsets[index - 1U] >= begin)) {
      ranges.clear();
      return false;
    }
    const int minimum = cell.supportOnlyCycle ? 2 : 3;
    if (end - begin < minimum) {
      ranges.clear();
      return false;
    }
    ranges.emplace_back(static_cast<std::size_t>(begin),
                        static_cast<std::size_t>(end));
  }
  return static_cast<int>(ranges.size()) == cell.boundaryComponentCount ||
         (cell.supportOnlyCycle && ranges.size() == 1U &&
          cell.boundaryComponentCount == 0);
}

struct SurfaceArrangementDiagnostics {
  int plantedIntersections = 0;
  int uniqueIntersections = 0;
  int unsplitCrossings = 0;
  int geometricTJunctions = 0;
  // Halfedges the geometric T-junction scan visits: those on the source
  // face of each node occurrence (Amendment 34).
  std::uint64_t geometricTJunctionHalfedgeVisits = 0;
  int incompleteArcChains = 0;
  int hardBarrierCrossings = 0;
  int eulerCharacteristic = 0;
  int sourceEulerCharacteristic = 0;
  int connectedComponentCount = 0;
  int sourceConnectedComponentCount = 0;
  int boundaryLoopCount = 0;
  int sourceBoundaryLoopCount = 0;
  int directedWedgeCount = 0;
  int successorMissingCount = 0;
  int successorAmbiguityCount = 0;
  int predecessorMultiplicityFailureCount = 0;
  int repeatedNodeCycleCount = 0;
  int repeatedEdgeCycleCount = 0;
  int boundaryRotationalNodeCount = 0;
  int boundaryDegreeTwoRotationalNodeCount = 0;
  int boundaryFanSectorNodeCount = 0;
  int boundaryCanonicalFanPairCount = 0;
  int boundaryExteriorSectorExclusionCount = 0;
  int boundaryInteriorSectorCount = 0;
  int boundaryHardRailSeparatorCount = 0;
  int boundaryCyclicWrapInteriorSectorCount = 0;
  int boundaryHardRailSidePairCount = 0;
  SurfaceArrangementBoundaryFanConflict boundaryFanConflict =
      SurfaceArrangementBoundaryFanConflict::None;
  int boundaryFanConflictNode = -1;
  int boundaryFanConflictIncoming = -1;
  int boundaryFanConflictSourceRay = -1;
  int boundaryFanConflictTarget = -1;
  SurfaceArrangementIntervalFailure boundaryFanIntervalFailure =
      SurfaceArrangementIntervalFailure::None;
  int boundaryFanIntervalSourceComponent = -1;
  int boundaryFanIntervalSourceFace = -1;
  int boundaryFanIntervalSourceSheet = -1;
  std::vector<std::int64_t> boundaryFanIntervalEntityKey;
  int boundaryFanIntervalTransitionRoot = -1;
  int boundaryFanIntervalIdentityCount = 0;
  int boundaryFanIntervalSourcePosition = -1;
  int boundaryFanIntervalTargetPosition = -1;
  double boundaryFanIntervalSourceRawAngle =
      std::numeric_limits<double>::quiet_NaN();
  double boundaryFanIntervalTargetRawAngle =
      std::numeric_limits<double>::quiet_NaN();
  double boundaryFanIntervalSourceLiftedAngle =
      std::numeric_limits<double>::quiet_NaN();
  double boundaryFanIntervalTargetLiftedAngle =
      std::numeric_limits<double>::quiet_NaN();
  int boundaryFanIntervalSourceLiftTurn = 0;
  int boundaryFanIntervalTargetLiftTurn = 0;
  int boundaryFanIntervalLiftTurnDifference = 0;
  double boundaryFanIntervalWedgeStart =
      std::numeric_limits<double>::quiet_NaN();
  double boundaryFanIntervalWedgeEnd =
      std::numeric_limits<double>::quiet_NaN();
  double boundaryFanIntervalWedgeSpan =
      std::numeric_limits<double>::quiet_NaN();
  int boundaryFanIntervalIntrudingHalfedge = -1;
  SurfaceCellCanonicalIdentity boundaryFanIntervalIdentity;
  SurfaceCellCanonicalIdentity boundaryFanIntervalIntrudingIdentity;
  SurfaceArrangementIncidenceFailure incidenceFailure =
      SurfaceArrangementIncidenceFailure::None;
  int incidenceFailureNode = -1;
  int incidenceFailureHalfedge = -1;
  int incidenceFailureTwin = -1;
  int incidenceFailureNext = -1;
  std::uint64_t directedIncidenceHash = 0U;
  bool incidenceValid = false;
  bool embeddingValid = false;
  bool orientationValid = false;
  bool cellsDiskValid = false;
  bool boundaryLoopsValid = false;
  bool eulerCharacteristicValid = false;
  bool topologyValid = false;
  int peakSegmentsPerFace = 0;
  double supportedArea = 0.0;
  double extractedArea = 0.0;
  double relativeAreaError = 0.0;
  double memoryRatioEstimate = 0.0;
  double measuredMemoryRatio = 0.0;
  std::uint64_t inputMemoryBytes = 0;
  std::uint64_t retainedMemoryBytes = 0;
  std::uint64_t peakMemoryBytes = 0;
};

struct SurfaceCellComplex {
  // Exact canonical ownership memberships are stored once per complex. Cells
  // retain only a fixed-size {component, ordinal} key and their incident chart
  // map, preventing O(cells * component-faces) duplication.
  std::vector<SurfaceCellOwnershipClassRecord> sourceOwnershipRegistry;
  std::vector<SurfaceArrangementNode> nodes;
  std::vector<SurfaceArrangementHalfedge> halfedges;
  std::vector<SurfaceArrangementCell> cells;
  SurfaceArrangementDiagnostics diagnostics;
};

struct SurfaceArrangementOverlay {
  Eigen::MatrixXd splitSegmentStarts;
  Eigen::MatrixXd splitSegmentEnds;
  Eigen::VectorXi sideFamily;
  Eigen::VectorXi cellId;
  Eigen::VectorXi cellClass;
  Eigen::VectorXi sliverCycle;
  Eigen::VectorXi hardRailCrossing;
};

namespace surface_arrangement_detail {

struct Segment2 {
  int sourceArc = -1;
  int provenance = -1;
  int sourceFace = -1;
  Eigen::Vector2d start = Eigen::Vector2d::Zero();
  Eigen::Vector2d end = Eigen::Vector2d::Zero();
  // Exact endpoint points of the input arc, cleared when clipping moves the
  // endpoint.
  std::optional<authority::ExactSourcePoint> startExactPoint;
  std::optional<authority::ExactSourcePoint> endExactPoint;
  int family = -1;
  int strand = -1;
  int featureClass = 0;
  bool hardFeature = false;
  bool layoutSupport = false;
  bool singularitySupport = false;
  std::optional<authority::HardRailId> railId;
  int curveId = -1;
  std::optional<authority::TopologyRegionId> sourceTopologyRegion;
  std::optional<SourceProjectionChart> sourceChart;
  int proposalId = -1;
  int proposalSeedId = -1;
  int proposalSide = -1;
  int proposalBoundarySegment = -1;
  double railT0 = 0.0;
  double railT1 = 1.0;
  double sourceT0 = 0.0;
  double sourceT1 = 1.0;
};

struct NodeKey {
  int kind = 2;
  // Canonical identity (E02-T20): vertex, edge and face are ordered by rank,
  // never by source row. Ranks come from the build's SourceCanonicalOrder; the
  // order-free make_node_key overload ranks by row instead.
  std::int64_t vertexRank = -1;                   // kind 0
  std::array<std::int64_t, 2> edgeRank{-1, -1};   // kind 1, sorted endpoints
  std::array<std::int64_t, 3> face{-1, -1, -1};   // kind 2, sorted vertices
  std::int64_t edgeT = -1;
  std::int64_t u = 0;
  std::int64_t v = 0;
  // Row locators for lookups and diagnostic projections only (vertex fan scope
  // lookup, node.sourceEdge). They never enter the ordering.
  int vertex = -1;
  std::optional<authority::SourceEdgeTopologyKey> edge;

  bool operator<(const NodeKey &other) const {
    return std::tie(kind, vertexRank, edgeRank, edgeT, face, u, v) <
           std::tie(other.kind, other.vertexRank, other.edgeRank, other.edgeT,
                    other.face, other.u, other.v);
  }
};

NodeKey make_node_key(const Eigen::MatrixXi &faces, int face,
                      const Eigen::Vector2d &uv);

NodeKey make_node_key(const Eigen::MatrixXi &faces, int face,
                      const Eigen::Vector2d &uv,
                      const authority::SourceCanonicalOrder &order);

double cross2(const Eigen::Vector2d &a, const Eigen::Vector2d &b);

Eigen::Vector2d bary_to_uv(const Eigen::RowVector3d &bary);

Eigen::RowVector3d uv_to_bary(const Eigen::Vector2d &uv);

double triangle_area_3d(const Eigen::MatrixXd &vertices,
                               const Eigen::MatrixXi &faces,
                               const int face);

Eigen::RowVector3d face_normal_3d(const Eigen::MatrixXd &vertices,
                                         const Eigen::MatrixXi &faces,
                                         const int face);

Eigen::RowVector3d barycentric_position(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const int face, const Eigen::RowVector3d &barycentric);

Eigen::RowVector3d node_position(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const SurfaceArrangementNode &node);

Eigen::RowVector3d node_barycentric_on_face(
    const SurfaceArrangementNode &node, const int face);

Eigen::RowVector3d node_barycentric_on_face(
    const SurfaceArrangementNode &node, const int face,
    const int component, const int sheet);

Eigen::RowVector3d node_reference_normal(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const SurfaceArrangementNode &node);

bool tangent_basis(const Eigen::RowVector3d &normal,
                          Eigen::RowVector3d &axisX,
                          Eigen::RowVector3d &axisY);

bool polygon_geometry(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const std::vector<int> &halfedges,
    const std::vector<SurfaceArrangementHalfedge> &allHalfedges,
    const std::vector<SurfaceArrangementNode> &nodes, double &signedArea,
    double &area, std::vector<int> &sourceFaces);

int source_edge(const Eigen::Vector2d &uv, const double eps = 1.0e-10);

Eigen::RowVector3d canonicalize_barycentric(
    const Eigen::RowVector3d &input, const double eps = 1.0e-10);

double local_edge_parameter(const Eigen::Vector2d &uv, const int edge);

// The parameter runs from the lower-ranked endpoint. A null order ranks by row.
double canonical_edge_parameter(
    const Eigen::MatrixXi &faces, const int face, const int edge,
    const Eigen::Vector2d &uv,
    const authority::SourceCanonicalOrder *order = nullptr);

authority::SourceEdgeTopologyKey source_edge_key(
    const Eigen::MatrixXi &faces, const int face, const int edge);

int source_vertex(const Eigen::RowVector3d &bary,
                         const double eps = 1.0e-10);

NodeKey make_node_key(const Eigen::MatrixXi &faces, const int face,
                             const Eigen::Vector2d &uv);


bool clip_to_triangle(Eigen::Vector2d &a, Eigen::Vector2d &b,
                             double &ta, double &tb);

bool segment_intersection_params(const Segment2 &a, const Segment2 &b,
                                        double &ta, double &tb,
                                        Eigen::Vector2d &point);

bool point_on_segment(const Eigen::Vector2d &p, const Segment2 &s);

double polygon_area(const std::vector<Eigen::Vector2d> &points);

bool point_in_polygon(const Eigen::Vector2d &point,
                             const std::vector<Eigen::Vector2d> &polygon);

bool proper_transverse_crossing(const Segment2 &a, const Segment2 &b,
                                       const double ta, const double tb);

std::uint64_t complex_storage_bytes(const SurfaceCellComplex &complex);

int graph_component_count(
    const int vertexCount, const std::vector<std::pair<int, int>> &edges,
    const std::vector<unsigned char> *activeMask = nullptr);

std::pair<int, bool> boundary_loop_count(
    const int vertexCount, const std::vector<std::pair<int, int>> &edges);

int boundary_orientation_vote(
    const std::vector<int> &cellHalfedges,
    const std::vector<SurfaceArrangementHalfedge> &halfedges,
    const std::vector<SurfaceArrangementNode> &nodes,
    const Eigen::MatrixXi &faces,
    const std::map<authority::SourceEdgeTopologyKey, std::array<int, 2>> &edgeFaces);

void collect_cell_source_faces(
    const std::vector<int> &cellHalfedges,
    const std::vector<SurfaceArrangementHalfedge> &halfedges,
    std::vector<int> &sourceFaces);

bool same_family_collinear(
    const SurfaceArrangementHalfedge &a,
    const SurfaceArrangementHalfedge &b,
    const std::vector<SurfaceArrangementNode> &nodes,
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces);

/** Return whether two consecutive halfedges are one logical field line side. */
bool same_logical_side(
    const SurfaceArrangementHalfedge &a,
    const SurfaceArrangementHalfedge &b,
    const std::vector<SurfaceArrangementNode> &nodes,
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces);

/** Sort wedge rays by exact planar direction. Equal directions are not broken.
 *  Returns the sorted index of every ray whose direction is exactly equal to
 *  its predecessor's; the caller refuses the wedge for each one. Each Ray needs
 *  an `exactDirection` member holding a nonzero direction. */
template <typename Ray>
std::vector<std::size_t> order_exact_wedge_rays(std::vector<Ray> &rays) {
  std::sort(rays.begin(), rays.end(), [](const Ray &lhs, const Ray &rhs) {
    return exact_predicates::exact_direction_compare(lhs.exactDirection,
                                                     rhs.exactDirection) < 0;
  });
  std::vector<std::size_t> tiedIndices;
  for (std::size_t index = 1; index < rays.size(); ++index) {
    if (exact_predicates::exact_direction_compare(
            rays[index].exactDirection, rays[index - 1U].exactDirection) == 0) {
      tiedIndices.push_back(index);
    }
  }
  return tiedIndices;
}

/** Exact key of a source-vertex wedge ray. `fanOrder` is the position of the
 *  incident face in the fan around the vertex. `corner` is the direction inside
 *  that face's corner, given by the barycentric coefficients of the corner's
 *  start edge (vertex to next vertex) and end edge (vertex to the vertex after
 *  next). Both are nonnegative and not both zero. */
struct VertexFanKey {
  int fanOrder = 0;
  exact_predicates::ExactPoint2 corner;
};

/** Corner direction from the two barycentric coefficients of a point. A
 *  negative coefficient, which the accepted tolerance admits, is clamped to
 *  zero as in the parameter path. */
inline exact_predicates::ExactPoint2
vertex_corner_exact_direction(const double startCoefficient,
                              const double endCoefficient) {
  using namespace exact_predicates;
  const ENumber zero(EInt(0LL));
  ENumber start = exact_binary64(startCoefficient);
  ENumber end = exact_binary64(endCoefficient);
  if (exact_sign(start) < 0) {
    start = zero;
  }
  if (exact_sign(end) < 0) {
    end = zero;
  }
  return {start, end};
}

/** Canonical fan key. A direction exactly on the end edge of a face belongs to
 *  the start edge of the next face, so both sides of a shared fan edge give one
 *  key. On a closed fan the next face after the last one is face 0. On an open
 *  fan the last face keeps its end edge, which stays last. */
inline VertexFanKey canonical_vertex_fan_key(
    const int fanOrder, const int faceCount, const bool closed,
    const exact_predicates::ExactPoint2 &corner) {
  using namespace exact_predicates;
  const ENumber zero(EInt(0LL));
  const ENumber one(EInt(1LL));
  if (exact_sign(corner[0]) == 0) {
    if (closed && faceCount > 0) {
      return {(fanOrder + 1) % faceCount, {one, zero}};
    }
    if (!closed && fanOrder + 1 < faceCount) {
      return {fanOrder + 1, {one, zero}};
    }
  }
  return {fanOrder, corner};
}

/** Exact identity of two source-vertex wedge witnesses: the canonical fan order
 *  and the exact corner direction, i.e. the VertexFanKey. Local parameters are
 *  not compared. Each witness needs `fanOrder` and `exactDirection` members. */
template <typename Witness>
bool same_vertex_fan_key(const Witness &lhs, const Witness &rhs) {
  return lhs.fanOrder == rhs.fanOrder &&
         exact_predicates::exact_direction_compare(lhs.exactDirection,
                                                   rhs.exactDirection) == 0;
}

/** Position identity of two directed wedge witnesses of one wedge identity.
 *  Source-vertex witnesses compare by exact fan key. The other kinds keep the
 *  binary64 local parameter comparison (routed to E02-T27). */
template <typename Witness>
bool same_directed_wedge_position(const Witness &lhs, const Witness &rhs) {
  if (lhs.kind == SourceEntityKind::SourceVertex) {
    return same_vertex_fan_key(lhs, rhs);
  }
  return std::abs(lhs.localParameter - rhs.localParameter) <= 1.0e-10;
}

/** Sort source-vertex wedge rays by fan order, then by exact corner direction.
 *  Equal keys are not broken. Returns the sorted index of every ray whose key
 *  equals its predecessor's; the caller refuses the wedge for each one. Each
 *  Ray needs `fanOrder` and `exactDirection` members. */
template <typename Ray>
std::vector<std::size_t> order_exact_vertex_fan_rays(std::vector<Ray> &rays) {
  const auto compare = [](const Ray &lhs, const Ray &rhs) {
    if (lhs.fanOrder != rhs.fanOrder) {
      return lhs.fanOrder < rhs.fanOrder ? -1 : 1;
    }
    return exact_predicates::exact_direction_compare(lhs.exactDirection,
                                                     rhs.exactDirection);
  };
  std::sort(rays.begin(), rays.end(), [&](const Ray &lhs, const Ray &rhs) {
    return compare(lhs, rhs) < 0;
  });
  std::vector<std::size_t> tiedIndices;
  for (std::size_t index = 1; index < rays.size(); ++index) {
    if (compare(rays[index], rays[index - 1U]) == 0) {
      tiedIndices.push_back(index);
    }
  }
  return tiedIndices;
}

/** Exact planar direction of a chart halfedge in the frame of a source edge.
 *  `displacement` is the exact 3D displacement of the halfedge inside the face,
 *  and `third` is the face vertex off the edge `low`-`high`. The x axis is the
 *  edge direction and the y axis is N x e, with N = e x (third - low), so y
 *  points toward `third` and the angle equals the parameter's atan2(y, x) up to
 *  a positive scale. A negative y is clamped to zero as in the parameter path.
 *  The face that does not traverse low to high takes the clockwise complement,
 *  which is the reflection y -> -y. */
inline exact_predicates::ExactPoint2 source_edge_exact_direction(
    const exact_predicates::ExactPoint3 &displacement,
    const exact_predicates::ExactPoint3 &low,
    const exact_predicates::ExactPoint3 &high,
    const exact_predicates::ExactPoint3 &third, const bool lowToHigh) {
  using namespace exact_predicates;
  const ExactPoint3 edge = exact_sub(high, low);
  const ExactPoint3 normal = exact_cross(edge, exact_sub(third, low));
  const ExactPoint3 inward = exact_cross(normal, edge);
  const ENumber zero(EInt(0LL));
  const ENumber x = exact_dot(displacement, edge);
  ENumber y = exact_dot(displacement, inward);
  // The two faces sharing a source edge decode one halfedge's endpoints with
  // their own binary64 rounding, so the offset from the edge line can be a
  // rounding-size value of either sign. The declared bound 1e-12 is the same
  // dimensionless bound as the segment path: |y| <= bound * |displacement| *
  // |inward| is the sine of the displacement's angle to the edge.
  const ENumber bound = ENumber(EInt(1LL)) / ENumber(EInt(1000000000000LL));
  const ENumber squaredLimit =
      bound * bound * exact_dot(displacement, displacement) *
      exact_dot(inward, inward);
  if (exact_sign(squaredLimit - y * y) >= 0) {
    y = zero;
  }
  if (exact_sign(y) < 0) {
    y = zero;
  }
  if (!lowToHigh) {
    y = zero - y;
  }
  return {x, y};
}

/** Result of agree_fan_candidates. `scoreConflict` is set when two candidates
 *  with one identity have left scores that differ by more than 1e-10; the
 *  candidates merged before that point are kept in `agreeing`. */
template <typename Candidate> struct FanCandidateAgreement {
  std::vector<Candidate> agreeing;
  bool scoreConflict = false;
};

/** Order fan candidates by their identity fields, then by their stored angles,
 *  and merge adjacent candidates with one identity. Angles only fix the order
 *  inside an identity group: near-equal angles agree and never refuse on their
 *  own, because the angles are not published. Candidates need the members
 *  incoming, sourceRay, target, chart, chartRoot, sourceLeftScore,
 *  targetLeftScore, targetAngle, sourceAngle and cyclicWrap. */
template <typename Candidate>
FanCandidateAgreement<Candidate>
agree_fan_candidates(std::vector<Candidate> candidates) {
  const auto identity_key = [](const Candidate &candidate) {
    return std::make_tuple(candidate.incoming, candidate.sourceRay,
                           candidate.target, candidate.chart,
                           candidate.chartRoot);
  };
  std::sort(candidates.begin(), candidates.end(),
            [&](const Candidate &lhs, const Candidate &rhs) {
              return std::make_tuple(identity_key(lhs), lhs.targetAngle,
                                     lhs.sourceAngle) <
                     std::make_tuple(identity_key(rhs), rhs.targetAngle,
                                     rhs.sourceAngle);
            });
  FanCandidateAgreement<Candidate> result;
  for (const Candidate &candidate : candidates) {
    if (!result.agreeing.empty() &&
        identity_key(result.agreeing.back()) == identity_key(candidate)) {
      Candidate &kept = result.agreeing.back();
      if (std::abs(kept.sourceLeftScore - candidate.sourceLeftScore) > 1.0e-10 ||
          std::abs(kept.targetLeftScore - candidate.targetLeftScore) > 1.0e-10) {
        result.scoreConflict = true;
        return result;
      }
      kept.cyclicWrap = kept.cyclicWrap || candidate.cyclicWrap;
      continue;
    }
    result.agreeing.push_back(candidate);
  }
  return result;
}

/** Sort boundary subsegments of one source edge by their start parameter in
 *  the given direction, ties broken by halfedge id. Segments index `witnesses`,
 *  whose elements need `halfedge` and `parameter0` members. Returns the first
 *  segment whose start parameter is exactly equal to its predecessor's, or -1
 *  when there is none; the caller refuses the edge in that case. */
template <typename Witness>
int order_boundary_segments(std::vector<int> &segments,
                            const std::vector<Witness> &witnesses,
                            const bool increasing) {
  const auto witness = [&](const int segment) -> const Witness & {
    return witnesses[static_cast<std::size_t>(segment)];
  };
  std::sort(segments.begin(), segments.end(),
            [&](const int lhs, const int rhs) {
              if (witness(lhs).parameter0 != witness(rhs).parameter0) {
                return increasing ? witness(lhs).parameter0 <
                                        witness(rhs).parameter0
                                  : witness(lhs).parameter0 >
                                        witness(rhs).parameter0;
              }
              return witness(lhs).halfedge < witness(rhs).halfedge;
            });
  const auto tied = std::adjacent_find(
      segments.begin(), segments.end(), [&](const int lhs, const int rhs) {
        return witness(lhs).parameter0 == witness(rhs).parameter0;
      });
  return tied == segments.end() ? -1 : *tied;
}

/** Two records tied on the halfedge primary key agree on every field the
 *  halfedge copies from its primary record (provenance.front()). The rail
 *  fields it copies from the primary, when the minimum has no rail, are not
 *  compared: the primary key compares them raw, so ties already agree. */
inline bool halfedge_primary_published_equal(
    const SurfaceArrangementProvenance &a,
    const SurfaceArrangementProvenance &b) {
  return a.sourceArc == b.sourceArc && a.family == b.family &&
         a.strand == b.strand && a.featureClass == b.featureClass &&
         a.sourceFace == b.sourceFace && a.sourceT0 == b.sourceT0 &&
         a.sourceT1 == b.sourceT1 && a.proposalId == b.proposalId &&
         a.proposalSeedId == b.proposalSeedId &&
         a.proposalSide == b.proposalSide &&
         a.proposalBoundarySegment == b.proposalBoundarySegment;
}

/** Two rail-minimal records agree on every field the halfedge copies from
 *  its rail record. A rail-less minimum copies nothing from the rail record,
 *  so any two rail-less records agree. */
inline bool halfedge_rail_published_equal(const SurfaceArrangementProvenance &a,
                                          const SurfaceArrangementProvenance &b) {
  if (!a.railId.has_value() && !b.railId.has_value()) {
    return true;
  }
  return a.railId == b.railId && a.curveId == b.curveId &&
         a.sourceTopologyRegion == b.sourceTopologyRegion &&
         a.sourceChart == b.sourceChart && a.railT0 == b.railT0 &&
         a.railT1 == b.railT1;
}

/** Two cell-edge records agree on every field the cell edge copies from its
 *  primary record. The rail fields are copied from the primary only when the
 *  edge has no rail record (`railPresent` false). */
inline bool cell_primary_published_equal(const SurfaceArrangementProvenance &a,
                                         const SurfaceArrangementProvenance &b,
                                         const bool railPresent) {
  const bool base = a.sourceArc == b.sourceArc && a.family == b.family &&
                    a.strand == b.strand && a.sourceFace == b.sourceFace &&
                    a.sourceTopologyRegion == b.sourceTopologyRegion &&
                    a.sourceChart == b.sourceChart &&
                    a.sourceT0 == b.sourceT0 && a.sourceT1 == b.sourceT1 &&
                    a.proposalId == b.proposalId &&
                    a.proposalSeedId == b.proposalSeedId &&
                    a.proposalSide == b.proposalSide &&
                    a.proposalBoundarySegment == b.proposalBoundarySegment &&
                    a.provenance == b.provenance;
  if (railPresent) {
    return base;
  }
  return base && a.featureClass == b.featureClass && a.railId == b.railId &&
         a.curveId == b.curveId && a.railT0 == b.railT0 &&
         a.railT1 == b.railT1;
}

/** Two cell-edge rail-minimal records agree on every field the cell edge
 *  copies from its rail record. A rail-less minimum copies nothing from it. */
inline bool cell_rail_published_equal(const SurfaceArrangementProvenance &a,
                                      const SurfaceArrangementProvenance &b) {
  if (!a.railId.has_value() && !b.railId.has_value()) {
    return true;
  }
  return a.featureClass == b.featureClass && a.railId == b.railId &&
         a.curveId == b.curveId && a.railT0 == b.railT0 &&
         a.railT1 == b.railT1;
}

/** Order of an optional projection chart. The chart's source simplex is ordered
 *  by its face key (sorted vertex ranks through a rank functor), so vertex rows
 *  never enter the order (E02-T20). A functor that maps only face rows cannot
 *  rank a source simplex, and the chart then compares as stored. */
template <typename FaceKeyOf>
auto chart_order_key(const std::optional<SourceProjectionChart> &chart,
                     const FaceKeyOf &faceKeyOf) {
  if constexpr (std::is_invocable_v<const FaceKeyOf &,
                                    const authority::SourceFaceTopologyKey &>) {
    using FaceOrder = std::invoke_result_t<
        const FaceKeyOf &, const authority::SourceFaceTopologyKey &>;
    using ChartOrder = std::optional<std::pair<authority::FieldChartId, FaceOrder>>;
    if (!chart.has_value()) {
      return ChartOrder{};
    }
    return ChartOrder(std::in_place, chart->chart, faceKeyOf(chart->face));
  } else {
    return chart;
  }
}

/** Keys for provenance primary selection. `faceKeyOf(row)` replaces the face
 *  row with a row-free identity (the face's sorted vertex indices), so a
 *  permutation of face rows does not change the order. Parameters compare
 *  exactly, with no rounding. */
template <typename FaceKeyOf>
auto provenance_order_key(const SurfaceArrangementProvenance &value,
                          const FaceKeyOf &faceKeyOf) {
  return std::make_tuple(
      value.sourceArc >= 0 ? 0 : 1, value.hardFeature ? 0 : 1,
      value.layoutSupport ? 0 : 1, value.singularitySupport ? 0 : 1,
      faceKeyOf(value.sourceFace), value.sourceArc, value.provenance,
      value.family, value.strand, value.featureClass, value.railId,
      value.curveId, value.sourceTopologyRegion, chart_order_key(value.sourceChart, faceKeyOf),
      value.proposalId, value.proposalSeedId, value.proposalSide,
      value.proposalBoundarySegment, value.sourceT0, value.sourceT1,
      value.railT0, value.railT1);
}

/** Total order of pre-split arrangement segments. The source face is compared
 *  by its row-free key, stored endpoints and exact carriers compare exactly
 *  (no rounding), and every other published field follows. Segments are
 *  equivalent only when all published fields are equal, so the order never
 *  depends on the input order of equivalent records. */
template <typename FaceKeyOf>
auto segment_order_key(const Segment2 &value, const FaceKeyOf &faceKeyOf) {
  return std::make_tuple(
      faceKeyOf(value.sourceFace), value.start.x(), value.start.y(),
      value.end.x(), value.end.y(), value.startExactPoint,
      value.endExactPoint, value.family, value.strand, value.featureClass,
      value.hardFeature, value.sourceArc, value.provenance,
      value.layoutSupport, value.singularitySupport, value.railId,
      value.curveId, value.sourceTopologyRegion, chart_order_key(value.sourceChart, faceKeyOf),
      value.proposalId, value.proposalSeedId, value.proposalSide,
      value.proposalBoundarySegment, value.railT0, value.railT1,
      value.sourceT0, value.sourceT1);
}

template <typename FaceKeyOf>
auto provenance_rail_key(const SurfaceArrangementProvenance &value,
                         const FaceKeyOf &faceKeyOf) {
  return std::make_tuple(
      value.railId.has_value() ? 0 : 1, value.hardFeature ? 0 : 1, value.railId,
      value.curveId, value.sourceTopologyRegion, chart_order_key(value.sourceChart, faceKeyOf),
      faceKeyOf(value.sourceFace), std::min(value.railT0, value.railT1),
      std::max(value.railT0, value.railT1));
}

template <typename FaceKeyOf>
auto provenance_cell_key(const SurfaceArrangementProvenance &value,
                         const bool inCellFaces, const FaceKeyOf &faceKeyOf) {
  return std::make_tuple(
      value.railId.has_value() ? 1 : 0, inCellFaces ? 0 : 1,
      faceKeyOf(value.sourceFace), value.sourceTopologyRegion,
      chart_order_key(value.sourceChart, faceKeyOf), value.sourceArc, value.provenance, value.family,
      value.strand, value.featureClass, value.railId, value.curveId,
      value.sourceT0, value.sourceT1);
}

template <typename FaceKeyOf>
auto provenance_cell_rail_key(const SurfaceArrangementProvenance &value,
                              const FaceKeyOf &faceKeyOf) {
  return std::make_tuple(
      value.railId.has_value() ? 0 : 1, value.hardFeature ? 0 : 1, value.railId,
      value.curveId, value.sourceArc, faceKeyOf(value.sourceFace),
      value.railT0, value.railT1);
}

/** True when two neighbours of a sorted range tie on `key` but are not the
 *  same record. The caller refuses with AmbiguousPrimaryProvenance. */
template <typename Item, typename Key, typename Same>
bool has_ambiguous_neighbour(const std::vector<Item> &sorted, const Key &key,
                             const Same &same) {
  for (std::size_t index = 1; index < sorted.size(); ++index) {
    const Item &lhs = sorted[index - 1U];
    const Item &rhs = sorted[index];
    if (!(key(lhs) < key(rhs)) && !(key(rhs) < key(lhs)) && !same(lhs, rhs)) {
      return true;
    }
  }
  return false;
}

/** Index of the item minimal under `key`, or -1 when a different record
 *  (not `same`) ties with it. The caller refuses in that case. */
template <typename Item, typename Key, typename Same>
int exact_minimum_index(const std::vector<Item> &items, const Key &key,
                        const Same &same) {
  if (items.empty()) {
    return -1;
  }
  std::size_t best = 0U;
  for (std::size_t index = 1; index < items.size(); ++index) {
    if (key(items[index]) < key(items[best])) {
      best = index;
    }
  }
  for (std::size_t index = 0; index < items.size(); ++index) {
    if (index != best && !(key(items[best]) < key(items[index])) &&
        !(key(items[index]) < key(items[best])) &&
        !same(items[index], items[best])) {
      return -1;
    }
  }
  return static_cast<int>(best);
}

/** Index of the record that supplies a halfedge's rail, or -1 when the
 *  minimum is tied with a record that differs in a published rail field. */
template <typename FaceKeyOf>
int halfedge_rail_primary_index(
    const std::vector<SurfaceArrangementProvenance> &records,
    const FaceKeyOf &faceKeyOf) {
  return exact_minimum_index(
      records,
      [&](const SurfaceArrangementProvenance &value) {
        return provenance_rail_key(value, faceKeyOf);
      },
      [](const SurfaceArrangementProvenance &lhs,
         const SurfaceArrangementProvenance &rhs) {
        return halfedge_rail_published_equal(lhs, rhs);
      });
}

/** Two node occurrences are the same occurrence when they lie on faces with
 *  equal row-free keys, in the same region, chart, arc and provenance, at
 *  exactly equal barycentric coordinates. Distinct stored points stay distinct
 *  however close they are. */
template <typename FaceKeyOf>
bool same_node_occurrence(const SurfaceArrangementNodeOccurrence &a,
                          const SurfaceArrangementNodeOccurrence &b,
                          const FaceKeyOf &faceKeyOf) {
  return faceKeyOf(a.sourceFace) == faceKeyOf(b.sourceFace) &&
         a.sourceTopologyRegion == b.sourceTopologyRegion &&
         a.sourceChart == b.sourceChart && a.sourceArc == b.sourceArc &&
         a.provenance == b.provenance && a.barycentric == b.barycentric;
}

/** Order of the occurrences of one node. The face is compared by its
 *  row-free key, so a permutation of face rows does not change the order. */
template <typename FaceKeyOf>
auto node_occurrence_order_key(const SurfaceArrangementNodeOccurrence &value,
                               const FaceKeyOf &faceKeyOf) {
  return std::make_tuple(
      value.sourceTopologyRegion, chart_order_key(value.sourceChart, faceKeyOf),
      faceKeyOf(value.sourceFace), value.sourceArc, value.provenance,
      value.railId, value.curveId, value.sourceT0, value.sourceT1,
      value.railT0, value.railT1, value.barycentric[0], value.barycentric[1],
      value.barycentric[2]);
}

/** Two provenance entries of one halfedge merge when every published field
 *  is equal: stored doubles compare exactly, the face by its row-free key. */
template <typename FaceKeyOf>
bool same_provenance_entry(const SurfaceArrangementProvenance &existing,
                           const SurfaceArrangementProvenance &value,
                           const FaceKeyOf &faceKeyOf) {
  return existing.sourceArc == value.sourceArc &&
         existing.provenance == value.provenance &&
         faceKeyOf(existing.sourceFace) == faceKeyOf(value.sourceFace) &&
         existing.family == value.family && existing.strand == value.strand &&
         existing.featureClass == value.featureClass &&
         existing.hardFeature == value.hardFeature &&
         existing.layoutSupport == value.layoutSupport &&
         existing.singularitySupport == value.singularitySupport &&
         existing.railId == value.railId && existing.curveId == value.curveId &&
         existing.sourceTopologyRegion == value.sourceTopologyRegion &&
         existing.sourceChart == value.sourceChart &&
         existing.proposalId == value.proposalId &&
         existing.proposalSeedId == value.proposalSeedId &&
         existing.proposalSide == value.proposalSide &&
         existing.proposalBoundarySegment == value.proposalBoundarySegment &&
         existing.sourceT0 == value.sourceT0 &&
         existing.sourceT1 == value.sourceT1 &&
         existing.railT0 == value.railT0 && existing.railT1 == value.railT1;
}

/** Order of the boundary occurrences of one proposal: side, boundary segment,
 *  then the exact source interval. The halfedge id is emission order and is
 *  not part of the key. */
template <typename Occurrence>
auto proposal_occurrence_order_key(const Occurrence &value) {
  return std::make_tuple(value.side, value.segment, value.sourceT0,
                         value.sourceT1);
}

/** True when two occurrences tie on the proposal order key but come from
 *  different halfedges. The successor of a proposal cycle is then not
 *  determined by the published order, and the caller refuses. */
template <typename Occurrence>
bool proposal_occurrence_tie_is_ambiguous(
    const std::vector<Occurrence> &sorted) {
  return has_ambiguous_neighbour(
      sorted,
      [](const Occurrence &value) {
        return proposal_occurrence_order_key(value);
      },
      [](const Occurrence &lhs, const Occurrence &rhs) {
        return lhs.halfedge == rhs.halfedge;
      });
}

/** Order of the boundary subsegment witnesses of one halfedge. Every field
 *  that the output publishes is in the key, and the parameters compare as
 *  stored binary64 values. The source face and source edge are not in the
 *  key: nothing reads them after selection, so witnesses that differ only in
 *  those fields are the same record. */
template <typename Witness>
auto boundary_witness_order_key(const Witness &value) {
  return std::make_tuple(value.loop, value.edgeOrder, value.sourceEdgeKey,
                         value.sourceTopologyRegion, value.sourceChart,
                         value.side, value.parameter0, value.parameter1);
}

/** Sorts the witnesses of one halfedge by the exact key and merges the exact
 *  ties. Returns the number of distinct witnesses; the caller refuses unless
 *  it is one. */
template <typename Witness>
std::size_t merge_exact_boundary_witnesses(std::vector<Witness> &candidates) {
  std::sort(candidates.begin(), candidates.end(),
            [](const Witness &lhs, const Witness &rhs) {
              return boundary_witness_order_key(lhs) <
                     boundary_witness_order_key(rhs);
            });
  candidates.erase(
      std::unique(candidates.begin(), candidates.end(),
                  [](const Witness &lhs, const Witness &rhs) {
                    return boundary_witness_order_key(lhs) ==
                           boundary_witness_order_key(rhs);
                  }),
      candidates.end());
  return candidates.size();
}

/** Bucket order of the boundary subsegment witnesses of one source-edge side:
 *  the exact (low, high) interval. The halfedge id is emission order and is not
 *  part of the key. */
template <typename Witness>
auto boundary_bucket_order_key(const Witness &value) {
  return std::make_tuple(value.low, value.high);
}

/** True when two witnesses of one bucket tie exactly on (low, high) and differ
 *  in a published field (boundary_witness_order_key). Such a tie has no
 *  published order, so the caller refuses. Witnesses that agree on every
 *  published field are the same record and are not refused. */
template <typename Witness>
bool boundary_bucket_tie_is_ambiguous(const Witness &lhs, const Witness &rhs) {
  return boundary_bucket_order_key(lhs) == boundary_bucket_order_key(rhs) &&
         boundary_witness_order_key(lhs) != boundary_witness_order_key(rhs);
}

/** Orders source-chart scopes by their published projection chart (field chart
 * and source-face topology key). The source-face row is a matrix locator, so it
 * only breaks ties between distinct rows that publish the same chart; row
 * numbering never orders distinct source topology (DESIGN, identity). */
inline bool source_projection_chart_scope_less(
    const int lhsRow, const SourceProjectionChart &lhsChart, const int rhsRow,
    const SourceProjectionChart &rhsChart) {
  if (lhsChart != rhsChart) {
    return lhsChart < rhsChart;
  }
  return lhsRow < rhsRow;
}

/** Row-free value of one surface point: its barycentric weights attached to
 * source vertex ids and sorted by vertex id. The face is identified by its
 * vertex set and corner order does not enter, so neither the source-face row
 * nor the corner order of that row can change the value. */
using SurfacePointRepresentation = std::vector<std::pair<int, double>>;

/** Position of one arrangement node: the sorted, de-duplicated representations
 * of every (source face, barycentric) occurrence of the node. Rows with no
 * valid face are skipped. */
using SurfaceNodePosition = std::vector<SurfacePointRepresentation>;

/** Secondary cell-order key (E02-T18): every directed boundary cycle as the
 * sequence of its node positions, each cycle rotated to its least start and
 * the cycles sorted. Cycle starts, cycle order and row order do not enter. */
using SurfaceCycleSequence = std::vector<std::vector<SurfaceNodePosition>>;

/** One node's occurrences as (source face row, barycentric) pairs. */
using SurfaceNodeOccurrences =
    std::vector<std::pair<int, Eigen::RowVector3d>>;

inline SurfaceNodePosition surface_node_position(
    const Eigen::MatrixXi &faces, const SurfaceNodeOccurrences &occurrences) {
  SurfaceNodePosition position;
  for (const auto &[face, barycentric] : occurrences) {
    if (face < 0 || face >= faces.rows()) {
      continue;
    }
    SurfacePointRepresentation representation;
    representation.reserve(3);
    for (int corner = 0; corner < 3; ++corner) {
      representation.emplace_back(faces(face, corner), barycentric(corner));
    }
    std::sort(representation.begin(), representation.end());
    position.push_back(std::move(representation));
  }
  std::sort(position.begin(), position.end());
  position.erase(std::unique(position.begin(), position.end()), position.end());
  return position;
}

inline SurfaceCycleSequence surface_cycle_sequence(
    const Eigen::MatrixXi &faces,
    const std::vector<std::vector<SurfaceNodeOccurrences>> &cycles) {
  SurfaceCycleSequence sequence;
  sequence.reserve(cycles.size());
  for (const auto &cycle : cycles) {
    std::vector<SurfaceNodePosition> positions;
    positions.reserve(cycle.size());
    for (const SurfaceNodeOccurrences &node : cycle) {
      positions.push_back(surface_node_position(faces, node));
    }
    // Least rotation by index, so no rotated copy is built per start.
    const std::size_t length = positions.size();
    std::size_t best = 0;
    for (std::size_t start = 1; start < length; ++start) {
      for (std::size_t offset = 0; offset < length; ++offset) {
        const SurfaceNodePosition &candidate =
            positions[(start + offset) % length];
        const SurfaceNodePosition &current =
            positions[(best + offset) % length];
        if (candidate != current) {
          if (candidate < current) {
            best = start;
          }
          break;
        }
      }
    }
    std::rotate(positions.begin(),
                positions.begin() + static_cast<std::ptrdiff_t>(best),
                positions.end());
    sequence.push_back(std::move(positions));
  }
  std::sort(sequence.begin(), sequence.end());
  return sequence;
}

/** Sort record of one pending cell (E02-T18 site 27). `primary` is the cycle
 * key, `positions` the secondary key and `halfedges` the final tie-break.
 * `index` is the cell's slot before sorting and does not enter the order. */
template <typename PrimaryKey> struct PendingCellOrderRecord {
  PrimaryKey primary;
  SurfaceCycleSequence positions;
  std::vector<int> halfedges;
  std::size_t index = 0;
};

/** Pending-cell order: primary key, then secondary position key, then
 * halfedge ids. Halfedge ids decide only a full tie of the first two. */
template <typename PrimaryKey>
inline bool pending_cell_order_less(
    const PendingCellOrderRecord<PrimaryKey> &lhs,
    const PendingCellOrderRecord<PrimaryKey> &rhs) {
  if (lhs.primary != rhs.primary) {
    return lhs.primary < rhs.primary;
  }
  if (lhs.positions != rhs.positions) {
    return lhs.positions < rhs.positions;
  }
  return lhs.halfedges < rhs.halfedges;
}

} // namespace surface_arrangement_detail


const SurfaceCellOwnershipClassRecord *find_surface_cell_ownership_class(
    const SurfaceCellComplex &complex,
    const std::optional<authority::TopologyRegionId> &sourceRegion,
    const std::optional<authority::SurfaceCellOwnershipClassId> &key);

bool validate_surface_cell_ownership_registry(
    const SurfaceCellComplex &complex);

bool canonicalize_surface_cell_ownership(
    SurfaceCellComplex &complex, const Eigen::MatrixXi &faces);

SurfaceCellComplex build_surface_cell_complex(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const std::vector<SurfaceArrangementArc> &inputArcs,
    const SurfaceArrangementOptions &options = {});

SurfaceArrangementOverlay
make_surface_arrangement_overlay(const SurfaceCellComplex &complex);

std::uint64_t hash_surface_cell_complex(const SurfaceCellComplex &complex);

} // namespace directional::geometry

#endif // DIRECTIONAL_GEOMETRY_SURFACE_ARRANGEMENT_H
