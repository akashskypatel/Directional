#include <directional/pipeline/RemeshPipeline.h>
#include <directional/util/DiagnosticSink.h>
#include <directional/pipeline/InputConditioner.h>
#include <directional/pipeline/StageDigest.h>
#include <directional/geometry/GeneralGraphMatching.h>
#include <directional/geometry/SourceChartTransitions.h>
#include <directional/authority/ExactCrossFieldImport.h>
#include <directional/authority/ExactCrossIndex.h>
#include <directional/authority/ExactCrossSweep.h>
#include <directional/authority/PrescribedFieldImport.h>

#include <exception>
#include <iterator>

namespace directional::pipeline {

std::string remesh_backend_name(const RemeshBackend backend) {
  switch (backend) {
  case RemeshBackend::LegacyInteger:
    return "LegacyInteger";
  case RemeshBackend::SurfaceCells:
    return "SurfaceCells";
  }
  return "Unknown";
}

} // namespace directional::pipeline

namespace directional::pipeline {

std::string
surface_cell_fallback_policy_name(const SurfaceCellFallbackPolicy policy) {
  switch (policy) {
  case SurfaceCellFallbackPolicy::Fail:
    return "Fail";
  case SurfaceCellFallbackPolicy::ReturnInputMesh:
    return "ReturnInputMesh";
  }
  return "Unknown";
}

} // namespace directional::pipeline

namespace directional::pipeline {

std::string
surface_cell_failure_code_name(const SurfaceCellFailureCode code) {
  switch (code) {
  case SurfaceCellFailureCode::None:
    return "None";
  case SurfaceCellFailureCode::InputConditioningRejected:
    return "InputConditioningRejected";
  case SurfaceCellFailureCode::InvalidFieldDimensions:
    return "InvalidFieldDimensions";
  case SurfaceCellFailureCode::MissingMatching:
    return "MissingMatching";
  case SurfaceCellFailureCode::MissingSingularities:
    return "MissingSingularities";
  case SurfaceCellFailureCode::InvalidFieldTransportAtlas:
    return "InvalidFieldTransportAtlas";
  case SurfaceCellFailureCode::MissingConfidence:
    return "MissingConfidence";
  case SurfaceCellFailureCode::UncoveredFaces:
    return "UncoveredFaces";
  case SurfaceCellFailureCode::UnsupportedInput:
    return "UnsupportedInput";
  case SurfaceCellFailureCode::InvalidClassifierOptions:
    return "InvalidClassifierOptions";
  case SurfaceCellFailureCode::InvalidRailTopology:
    return "InvalidRailTopology";
  case SurfaceCellFailureCode::EmptyFlowRepNetwork:
    return "EmptyFlowRepNetwork";
  case SurfaceCellFailureCode::MissingFlowRepCoverageEvidence:
    return "MissingFlowRepCoverageEvidence";
  case SurfaceCellFailureCode::MissingFlowRepCycleEvidence:
    return "MissingFlowRepCycleEvidence";
  case SurfaceCellFailureCode::InvalidFlowRepCoverageEvidence:
    return "InvalidFlowRepCoverageEvidence";
  case SurfaceCellFailureCode::InvalidFlowRepCycleEvidence:
    return "InvalidFlowRepCycleEvidence";
  case SurfaceCellFailureCode::InvalidFlowRepArcIdentity:
    return "InvalidFlowRepArcIdentity";
  case SurfaceCellFailureCode::IncompleteFlowRepProvenance:
    return "IncompleteFlowRepProvenance";
  case SurfaceCellFailureCode::IncompleteFlowRepCycleCoverage:
    return "IncompleteFlowRepCycleCoverage";
  case SurfaceCellFailureCode::FlowRepMandatoryRailLoss:
    return "FlowRepMandatoryRailLoss";
  case SurfaceCellFailureCode::InjectedStageFailure:
    return "InjectedStageFailure";
  case SurfaceCellFailureCode::NotProductionReady:
    return "NotProductionReady";
  case SurfaceCellFailureCode::ExactCrossFieldRefused:
    return "ExactCrossFieldRefused";
  case SurfaceCellFailureCode::ExactCrossFieldDisagreement:
    return "ExactCrossFieldDisagreement";
  }
  return "Unknown";
}

} // namespace directional::pipeline

namespace directional::pipeline {

SurfaceCellFailureCode surface_cell_failure_from_flow_rep(
    const geometry::FlowRepSelectionFailureCode code) {
  switch (code) {
  case geometry::FlowRepSelectionFailureCode::None:
    return SurfaceCellFailureCode::None;
  case geometry::FlowRepSelectionFailureCode::EmptyNetwork:
    return SurfaceCellFailureCode::EmptyFlowRepNetwork;
  case geometry::FlowRepSelectionFailureCode::MissingCoverageEvidence:
    return SurfaceCellFailureCode::MissingFlowRepCoverageEvidence;
  case geometry::FlowRepSelectionFailureCode::MissingCycleEvidence:
    return SurfaceCellFailureCode::MissingFlowRepCycleEvidence;
  case geometry::FlowRepSelectionFailureCode::InvalidCoverageEvidence:
    return SurfaceCellFailureCode::InvalidFlowRepCoverageEvidence;
  case geometry::FlowRepSelectionFailureCode::InvalidCycleEvidence:
    return SurfaceCellFailureCode::InvalidFlowRepCycleEvidence;
  case geometry::FlowRepSelectionFailureCode::InvalidArcIdentity:
    return SurfaceCellFailureCode::InvalidFlowRepArcIdentity;
  case geometry::FlowRepSelectionFailureCode::IncompleteArcProvenance:
    return SurfaceCellFailureCode::IncompleteFlowRepProvenance;
  case geometry::FlowRepSelectionFailureCode::IncompleteCycleCoverage:
    return SurfaceCellFailureCode::IncompleteFlowRepCycleCoverage;
  case geometry::FlowRepSelectionFailureCode::MandatoryRailLoss:
    return SurfaceCellFailureCode::FlowRepMandatoryRailLoss;
  }
  return SurfaceCellFailureCode::InvalidFlowRepCycleEvidence;
}

SurfaceCellFailureCode surface_cell_failure_from_endpoint_completion(
    const geometry::FlowRepEndpointCompletionFailureKind kind) {
  switch (kind) {
  case geometry::FlowRepEndpointCompletionFailureKind::None:
    return SurfaceCellFailureCode::None;
  case geometry::FlowRepEndpointCompletionFailureKind::InvalidRetainedArcIdentity:
  case geometry::FlowRepEndpointCompletionFailureKind::DuplicateRetainedArc:
    return SurfaceCellFailureCode::InvalidFlowRepArcIdentity;
  case geometry::FlowRepEndpointCompletionFailureKind::
      IncompleteRetainedArcProvenance:
  case geometry::FlowRepEndpointCompletionFailureKind::
      GeneratedEndpointArcMissingProvenance:
    return SurfaceCellFailureCode::IncompleteFlowRepProvenance;
  case geometry::FlowRepEndpointCompletionFailureKind::InvalidOptions:
  case geometry::FlowRepEndpointCompletionFailureKind::IncompleteCrossFieldAxes:
  case geometry::FlowRepEndpointCompletionFailureKind::EndpointTraceLimitExceeded:
  case geometry::FlowRepEndpointCompletionFailureKind::
      UnresolvedRequiredEndpoints:
    return SurfaceCellFailureCode::NotProductionReady;
  }
  return SurfaceCellFailureCode::NotProductionReady;
}


} // namespace directional::pipeline

namespace directional::pipeline::remesh_pipeline_detail {

SurfaceCellFailureLocusDiagnostics
project_field_aligned_curve_network_failure_locus(
    const geometry::FieldAlignedCurveNetworkError &error,
    const authority::FieldTransportAtlas &atlas) {
  constexpr std::size_t kPublishedFailureEntryLimit = 8U;
  const auto topology_face_locus = [](
      const authority::SourceFaceTopologyKey &face) {
    const auto &vertices = face.vertices();
    return std::array<std::size_t, 3>{vertices[0].index(),
                                      vertices[1].index(),
                                      vertices[2].index()};
  };
  const auto topology_edge_locus = [](
      const authority::SourceEdgeTopologyKey &edge) {
    return std::array<std::size_t, 2>{edge.first().index(),
                                      edge.second().index()};
  };
  const auto exact_string = [](const authority::FieldExactRational &value) {
    return value.numerator_string() + "/" + value.denominator_string();
  };

  SurfaceCellFailureLocusDiagnostics locus;
  if (error.condition.has_value()) {
    locus.networkErrorCondition =
        geometry::field_aligned_curve_network_error_condition_name(
            *error.condition);
  }
  if (error.sourceVertex.has_value())
    locus.sourceVertex = error.sourceVertex->index();
  if (error.sourceEdge.has_value())
    locus.sourceEdge = topology_edge_locus(*error.sourceEdge);
  if (error.rail.has_value()) locus.rail = error.rail->index();
  if (error.singularity.has_value())
    locus.singularity = error.singularity->index();
  if (error.sourceFace.has_value())
    locus.sourceFace = topology_face_locus(*error.sourceFace);
  if (error.singularity.has_value())
    locus.singularity = error.singularity->index();
  if (error.relatedSourceFace.has_value())
    locus.relatedSourceFace = topology_face_locus(*error.relatedSourceFace);
  if (error.branch.has_value())
    locus.branch = static_cast<int>(error.branch->value());
  if (error.relatedBranch.has_value())
    locus.relatedBranch = static_cast<int>(error.relatedBranch->value());
  if (error.topologyRegion.has_value())
    locus.topologyRegion = error.topologyRegion->index();
  locus.signedLift = error.signedLift;
  if (error.parameter.has_value())
    locus.parameter = exact_string(error.parameter->value);
  locus.exactValues.reserve(error.exactValues.size());
  for (const auto &value : error.exactValues)
    locus.exactValues.push_back(exact_string(value));
  locus.publishedEdges.reserve(error.publishedEdges.size());
  for (const auto &edge : error.publishedEdges)
    locus.publishedEdges.push_back(topology_edge_locus(edge));
  locus.publishedFaces.reserve(error.publishedFaces.size());
  for (const auto &face : error.publishedFaces)
    locus.publishedFaces.push_back(topology_face_locus(face));
  if (error.traceSeedVertex.has_value())
    locus.traceSeedVertex = error.traceSeedVertex->index();
  if (error.traceSeedSingularity.has_value())
    locus.traceSeedSingularity = error.traceSeedSingularity->index();
  locus.traceHistoryCount = error.traceHistory.size();
  locus.traceHistoryTruncated =
      error.traceHistory.size() > kPublishedFailureEntryLimit;
  const std::size_t traceLimit =
      std::min(kPublishedFailureEntryLimit, error.traceHistory.size());
  locus.traceHistory.reserve(traceLimit);
  for (std::size_t index = 0U; index < traceLimit; ++index) {
    const auto &step = error.traceHistory[index];
    SurfaceCellTraceStepDiagnostics projected;
    projected.sourceFace = topology_face_locus(step.sourceFace);
    projected.branch = static_cast<int>(step.branch.value());
    if (step.incomingCarrier.has_value())
      projected.incomingCarrier = topology_edge_locus(*step.incomingCarrier);
    projected.entryParameter = exact_string(step.entryParameter.value);
    locus.traceHistory.push_back(std::move(projected));
  }
  locus.traceSteps = error.traceSteps;
  locus.traceStepBudget = error.traceStepBudget;
  locus.traceCombinatorialVisits = error.traceCombinatorialVisits;
  locus.traceCombinatorialVisitAllowance =
      error.traceCombinatorialVisitAllowance;
  if (error.vertexArrivalMode.has_value()) {
    locus.vertexArrivalMode =
        *error.vertexArrivalMode == geometry::FieldVertexArrivalMode::FaceInterior
            ? "FaceInterior"
            : "EdgeTransit";
  }

  locus.vertexTransitStates.reserve(error.vertexTransitStates.size());
  for (const auto &state : error.vertexTransitStates) {
    SurfaceCellVertexTransitStateDiagnostics projected;
    projected.sourceFace = topology_face_locus(state.sourceFace);
    projected.branch = static_cast<int>(state.branch.value());
    projected.outcome =
        geometry::field_vertex_transit_state_outcome_name(state.outcome);
    if (state.representativeDirection.has_value()) {
      for (const auto &coordinate : state.representativeDirection->barycentric)
        projected.representativeDirection.push_back(exact_string(coordinate));
    }
    if (state.incomingDirection.has_value()) {
      for (const auto &coordinate : state.incomingDirection->barycentric)
        projected.incomingDirection.push_back(exact_string(coordinate));
    }
    if (state.transportEdge.has_value())
      projected.transportEdge = topology_edge_locus(*state.transportEdge);
    projected.transportPath.reserve(state.transportPath.size());
    for (const auto &edge : state.transportPath)
      projected.transportPath.push_back(topology_edge_locus(edge));
    projected.composedQuarterTurn = state.composedQuarterTurn;
    projected.eligibleForElection = state.eligibleForElection;
    projected.representativeInSector = state.representativeInSector;
    projected.incomingInSector = state.incomingInSector;
    locus.vertexTransitStates.push_back(std::move(projected));
  }

  if (error.vertexStarTransit.has_value()) {
    const auto &audit = *error.vertexStarTransit;
    switch (audit.kernelRoute) {
    case geometry::VertexStarDecisionKernelRoute::Filter:
      locus.vertexStarKernelRoute = "Filter"; break;
    case geometry::VertexStarDecisionKernelRoute::ExactFallback:
      locus.vertexStarKernelRoute = "ExactFallback"; break;
    case geometry::VertexStarDecisionKernelRoute::RationalShortCircuit:
      locus.vertexStarKernelRoute = "RationalShortCircuit"; break;
    case geometry::VertexStarDecisionKernelRoute::NotRun:
      locus.vertexStarKernelRoute = "NotRun"; break;
    }
    switch (audit.state) {
    case geometry::VertexStarTransitState::Owner:
      locus.vertexStarState = "Owner"; break;
    case geometry::VertexStarTransitState::TruncatedBeforeContinuation:
      locus.vertexStarState = "VertexStarTruncatedBeforeContinuation"; break;
    case geometry::VertexStarTransitState::DegenerateSector:
      locus.vertexStarState = "VertexStarDegenerateSector"; break;
    case geometry::VertexStarTransitState::ExactBudgetExceeded:
      locus.vertexStarState = "VertexStarExactBudgetExceeded"; break;
    case geometry::VertexStarTransitState::SeedUnavailable:
      locus.vertexStarState = "SeedUnavailable"; break;
    }
    locus.vertexStarFanLength = audit.fanLength;
    locus.vertexStarExactFanLengthBudget = audit.exactFanLengthBudget;
    locus.vertexStarClosedFan = audit.closedFan;
    locus.vertexStarTruncationReason = audit.truncationReason;
    locus.vertexStarConeAngleDefinition = audit.coneAngleDefinition;
    if (audit.seed.has_value()) {
      locus.vertexStarArrivalFace = topology_face_locus(audit.seed->arrivalFace);
      locus.vertexStarArrivalBranch =
          static_cast<int>(audit.seed->arrivalBranch.value());
      for (const auto &coordinate : audit.seed->arrivalRay.barycentric)
        locus.vertexStarArrivalRay.push_back(exact_string(coordinate));
      locus.vertexStarArrivalOnRadialRay = audit.seed->onRadialRay;
      if (audit.seed->radialRay.has_value())
        locus.vertexStarArrivalRadialRay = audit.seed->radialRay->index();
      if (audit.seed->provenanceTrace.has_value())
        locus.vertexStarProvenanceTrace = audit.seed->provenanceTrace->index();
      locus.vertexStarProvenanceEvent = audit.seed->provenanceEvent;
    }
    for (const auto &sector : audit.sectors) {
      locus.vertexStarFanFaces.push_back(topology_face_locus(sector.sourceFace));
      locus.vertexStarFanBranches.push_back(static_cast<int>(sector.branch.value()));
      locus.vertexStarFanNextRadialVertices.push_back(sector.nextRadialVertex.index());
      locus.vertexStarFanPreviousRadialVertices.push_back(
          sector.previousRadialVertex.index());
      locus.vertexStarSectorExactDPQ.push_back(
          {exact_string(sector.dot), exact_string(sector.normProduct),
           exact_string(sector.crossSquared)});
      locus.vertexStarSectorEligibleForElection.push_back(
          sector.eligibleForElection);
      locus.vertexStarSectorContainsContinuation.push_back(
          sector.containsContinuation);
      locus.vertexStarCandidateRepresentativeInOwnSector.push_back(
          sector.candidateRepresentativeInOwnSector);
    }
    locus.vertexStarOwnerCardinality = audit.ownerCardinality;
    if (audit.ownerFace.has_value())
      locus.vertexStarOwnerFace = topology_face_locus(*audit.ownerFace);
    if (audit.ownerBranch.has_value())
      locus.vertexStarOwnerBranch = static_cast<int>(audit.ownerBranch->value());
    locus.vertexStarOnRadialRay = audit.onRadialRay;
    if (audit.radialRay.has_value())
      locus.vertexStarRadialRay = audit.radialRay->index();
  }

  if (error.sourceVertex.has_value()) {
    locus.barrierAbsorbed = false;
    for (const auto &singularity : atlas.singularities()) {
      if (singularity.sourceVertex != *error.sourceVertex) continue;
      if (error.topologyRegion.has_value() &&
          singularity.topologyRegion != error.topologyRegion)
        continue;
      if (singularity.portPolicy ==
          authority::FieldSingularityFact::PortPolicy::BarrierAbsorbed) {
        locus.barrierAbsorbed = true;
        break;
      }
    }

    locus.barrierIncident = false;
    for (const auto &region : atlas.region_transport_diagnostics()) {
      if (error.topologyRegion.has_value() &&
          region.topologyRegion != *error.topologyRegion)
        continue;
      const auto found = std::find_if(
          region.barrierIncidentSingularities.begin(),
          region.barrierIncidentSingularities.end(),
          [&](const authority::FieldBarrierIncidentSingularityDiagnostics &row) {
            return row.sourceVertex == *error.sourceVertex;
          });
      if (found == region.barrierIncidentSingularities.end()) continue;
      locus.barrierIncident = true;
      locus.barrierDegree = found->barrierDegree;
      locus.transportStarComponentCount = found->transportStarComponentCount;
      break;
    }
  }
  return locus;
}

SurfaceCellFailureLocusDiagnostics
project_surface_cut_graph_failure_locus(
    const geometry::SurfaceCutGraphError &error) {
  const auto topology_face_locus = [](
      const authority::SourceFaceTopologyKey &face) {
    const auto &vertices = face.vertices();
    return std::array<std::size_t, 3>{vertices[0].index(),
                                      vertices[1].index(),
                                      vertices[2].index()};
  };
  const auto topology_edge_locus = [](
      const authority::SourceEdgeTopologyKey &edge) {
    return std::array<std::size_t, 2>{edge.first().index(),
                                      edge.second().index()};
  };
  const auto source_support_locus = [&](const authority::SourceSupport &support) {
    return std::visit(
        [&](const auto &typedSupport) {
          using Support = std::decay_t<decltype(typedSupport)>;
          std::ostringstream out;
          if constexpr (std::is_same_v<Support, authority::SourceVertexSupport>) {
            out << "Vertex(" << typedSupport.vertex.index() << ')';
          } else if constexpr (std::is_same_v<Support,
                                              authority::SourceEdgeSupport>) {
            const auto edge = topology_edge_locus(typedSupport.edge);
            out << "Edge(" << edge[0] << '-' << edge[1] << ')';
          } else {
            const auto face = topology_face_locus(typedSupport.face);
            out << "Face(" << face[0] << ',' << face[1] << ',' << face[2]
                << ')';
          }
          return out.str();
        },
        support);
  };
  const auto rotation_ray_diagnostics = [&](
      const geometry::RotationRayOrderDiagnostic &ray) {
    SurfaceCellRotationRayDiagnostics diagnostic;
    switch (ray.kind) {
    case geometry::GlobalTopologyArcKind::Mandatory:
      diagnostic.kind = "Mandatory";
      break;
    case geometry::GlobalTopologyArcKind::Trace:
      diagnostic.kind = "Trace";
      break;
    case geometry::GlobalTopologyArcKind::Cut:
      diagnostic.kind = "Cut";
      break;
    }
    diagnostic.primary = ray.primary;
    diagnostic.secondary = ray.secondary;
    diagnostic.secondaryAvailable = ray.secondaryAvailable;
    diagnostic.arc = ray.arc.index();
    if (ray.trace.has_value()) diagnostic.trace = ray.trace->index();
    diagnostic.orientation =
        ray.orientation == authority::Orientation::Forward ? "Forward"
                                                           : "Reverse";
    if (ray.sourceFace.has_value())
      diagnostic.sourceFace = topology_face_locus(*ray.sourceFace);
    diagnostic.fanSlot = ray.fanSlot;
    diagnostic.originPortOrdinal = ray.originPortOrdinal;
    if (ray.originPortSourceVertex.has_value())
      diagnostic.originPortSourceVertex = ray.originPortSourceVertex->index();
    return diagnostic;
  };

  SurfaceCellFailureLocusDiagnostics locus;
  if (error.sourceVertex.has_value())
    locus.sourceVertex = error.sourceVertex->index();
  if (error.sourceEdge.has_value())
    locus.sourceEdge = topology_edge_locus(*error.sourceEdge);
  if (error.sourceFace.has_value())
    locus.sourceFace = topology_face_locus(*error.sourceFace);
  if (error.secondSourceFace.has_value())
    locus.relatedSourceFace = topology_face_locus(*error.secondSourceFace);
  if (error.originatingRotationSystemInconsistencyReason.has_value())
    locus.rotationSystemInconsistencyReason =
        geometry::rotation_system_inconsistency_reason_name(
            *error.originatingRotationSystemInconsistencyReason);
  if (error.vertexTraceSecondaryParameterFailureReason.has_value())
    locus.vertexTraceSecondaryParameterFailureReason =
        geometry::vertex_trace_secondary_parameter_failure_reason_name(
            *error.vertexTraceSecondaryParameterFailureReason);
  if (error.edgeTraceSecondaryRankFailureReason.has_value())
    locus.edgeTraceSecondaryRankFailureReason =
        geometry::edge_trace_secondary_rank_failure_reason_name(
            *error.edgeTraceSecondaryRankFailureReason);
  if (error.rotationTraceOrientation.has_value())
    locus.rotationTraceOrientation =
        *error.rotationTraceOrientation == authority::Orientation::Forward
            ? "Forward"
            : "Reverse";
  locus.traceFirstSegment = error.traceFirstSegment;
  locus.traceOnePastLastSegment = error.traceOnePastLastSegment;
  if (error.traceIncomingCarrier.has_value())
    locus.traceIncomingCarrier = topology_edge_locus(*error.traceIncomingCarrier);
  if (error.traceOutgoingCarrier.has_value())
    locus.traceOutgoingCarrier = topology_edge_locus(*error.traceOutgoingCarrier);
  if (error.traceSegmentOrientation.has_value())
    locus.traceSegmentOrientation =
        *error.traceSegmentOrientation == authority::Orientation::Forward
            ? "Forward"
            : "Reverse";
  locus.traceSegmentIndex = error.traceSegmentIndex;
  locus.traceSegmentIsFirst = error.traceSegmentIsFirst;
  if (error.traceSourcePort.has_value())
    locus.traceSourcePort = error.traceSourcePort->index();
  if (error.traceBoundCorner.has_value())
    locus.traceBoundCorner = error.traceBoundCorner->index();
  if (error.traceBoundCornerProvenance.has_value())
    locus.traceBoundCornerProvenance =
        geometry::trace_corner_binding_provenance_name(
            *error.traceBoundCornerProvenance);
  if (error.traceEntrySupport.has_value())
    locus.traceEntrySupport = source_support_locus(*error.traceEntrySupport);
  if (error.traceExitSupport.has_value())
    locus.traceExitSupport = source_support_locus(*error.traceExitSupport);
  locus.edgeTraceContactIndex = error.edgeTraceContactIndex;
  if (error.edgeTraceOtherCarrier.has_value())
    locus.edgeTraceOtherCarrier = topology_edge_locus(*error.edgeTraceOtherCarrier);
  if (error.edgeTraceFaceCorners.has_value()) {
    locus.edgeTraceFaceCorners = std::array<std::size_t, 3>{
        (*error.edgeTraceFaceCorners)[0].index(),
        (*error.edgeTraceFaceCorners)[1].index(),
        (*error.edgeTraceFaceCorners)[2].index()};
  }
  if (error.arc.has_value()) locus.arc = error.arc->index();
  if (error.secondArc.has_value()) locus.secondArc = error.secondArc->index();
  if (error.trace.has_value()) locus.trace = error.trace->index();
  if (error.secondTrace.has_value())
    locus.secondTrace = error.secondTrace->index();
  if (error.rotationPreviousRay.has_value())
    locus.rotationPreviousRay =
        rotation_ray_diagnostics(*error.rotationPreviousRay);
  if (error.rotationCurrentRay.has_value())
    locus.rotationCurrentRay =
        rotation_ray_diagnostics(*error.rotationCurrentRay);
  locus.rotationFanCensus.totalRayCount = error.rotationFanCensus.totalRayCount;
  locus.rotationFanCensus.truncated = error.rotationFanCensus.truncated;
  locus.rotationFanCensus.rays.reserve(error.rotationFanCensus.rays.size());
  for (const auto &ray : error.rotationFanCensus.rays)
    locus.rotationFanCensus.rays.push_back(rotation_ray_diagnostics(ray));
  locus.traceEventIndex = error.traceEventIndex;
  if (error.traceEventPositionFailureReason.has_value())
    locus.traceEventPositionFailureReason =
        geometry::trace_event_position_failure_reason_name(
            *error.traceEventPositionFailureReason);
  if (error.traceEventPositionPass.has_value())
    locus.traceEventPositionPass = geometry::trace_event_position_pass_name(
        *error.traceEventPositionPass);
  if (!error.cutCandidates.empty())
    locus.cutCandidateCount = error.cutCandidates.size();
  locus.nonDiscComponentCount = error.nonDiscComponentCount;
  locus.remainingAdmissibleEdgeCount = error.remainingAdmissibleEdgeCount;
  locus.certificationAttemptIndex = error.certificationAttemptIndex;
  locus.certificationCutEdgeCount = error.certificationCutEdgeCount;
  locus.embeddedGraphEulerCensusComplete =
      error.embeddedGraphEulerCensusComplete;
  locus.embeddedGraphNodeCount = error.embeddedGraphNodeCount;
  locus.embeddedGraphArcCount = error.embeddedGraphArcCount;
  locus.embeddedGraphFaceWalkOrbitCount =
      error.embeddedGraphFaceWalkOrbitCount;
  locus.embeddedGraphComponentCount = error.embeddedGraphComponentCount;
  locus.embeddedGraphSourceEulerCharacteristic =
      error.embeddedGraphSourceEulerCharacteristic;
  locus.embeddedGraphEulerResidual = error.embeddedGraphEulerResidual;
  return locus;
}

SurfaceCellFailureLocusDiagnostics
project_global_topology_plan_failure_locus(
    const geometry::GlobalTopologyPlanError &error) {
  const auto topology_edge_locus = [](
      const authority::SourceEdgeTopologyKey &edge) {
    return std::array<std::size_t, 2>{edge.first().index(),
                                      edge.second().index()};
  };
  const auto topology_face_locus = [](
      const authority::SourceFaceTopologyKey &face) {
    const auto vertices = face.vertices();
    return std::array<std::size_t, 3>{vertices[0].index(), vertices[1].index(),
                                      vertices[2].index()};
  };
  const auto partition_identity_locus = [](
      const geometry::UncutComponentPartitionIdentity &identity) {
    SurfaceCellUncutComponentPartitionIdentityDiagnostics row;
    row.domainRule =
        geometry::uncut_component_partition_domain_rule_name(
            identity.domainRule);
    row.cutGraphCutEdges = identity.barriers.cutGraphCutEdges;
    row.networkMandatoryEdges = identity.barriers.networkMandatoryEdges;
    row.embeddedMandatoryArcSourceEdges =
        identity.barriers.embeddedMandatoryArcSourceEdges;
    row.embeddedCutArcSourceEdges =
        identity.barriers.embeddedCutArcSourceEdges;
    row.nonTerminalTraceCarrierEdges =
        identity.barriers.nonTerminalTraceCarrierEdges;
    return row;
  };
  const auto uncut_arc_locus = [&](
      const geometry::SurfaceCutGraphUncutComponentArcIncidenceCensus &arc) {
    SurfaceCellUncutComponentArcIncidenceDiagnostics row;
    row.arc = arc.arc.index();
    row.kind = geometry::surface_cut_graph_uncut_component_arc_kind_name(
        arc.kind);
    row.forwardOrbit = arc.forwardOrbit;
    row.reverseOrbit = arc.reverseOrbit;
    row.crossedFaceCount = arc.crossedFaceCount;
    row.crossedFaces.reserve(arc.crossedFaces.size());
    for (const auto &crossed : arc.crossedFaces) {
      SurfaceCellUncutComponentArcFaceDiagnostics face;
      face.sourceFace = topology_face_locus(crossed.sourceFace);
      face.certifierComponent = crossed.certifierComponent;
      face.planComponent = crossed.planComponent;
      if (crossed.notTraceCutReason.has_value()) {
        face.notTraceCutReason =
            geometry::surface_cut_graph_trace_cut_exclusion_reason_name(
                *crossed.notTraceCutReason);
      }
      row.crossedFaces.push_back(std::move(face));
    }
    row.crossedFacesTruncated = arc.crossedFacesTruncated;
    return row;
  };
  const auto fragment_incidence_locus = [&](
      const geometry::TraceCutFaceFragmentIncidenceDiagnostic &incidence) {
    SurfaceCellTraceCutFaceFragmentIncidenceDiagnostics row;
    row.trace = incidence.trace.index();
    row.arc = incidence.arc.index();
    row.segmentIndex = incidence.segmentIndex;
    row.orientation = incidence.orientation == authority::Orientation::Forward
                          ? "Forward"
                          : "Reverse";
    if (incidence.incomingCarrier.has_value())
      row.incomingCarrier = topology_edge_locus(*incidence.incomingCarrier);
    row.outgoingCarrier = topology_edge_locus(incidence.outgoingCarrier);
    row.forwardOrbit = incidence.forwardOrbit;
    row.reverseOrbit = incidence.reverseOrbit;
    row.forwardOrbitDroppedByExteriorFilter =
        incidence.forwardOrbitDroppedByExteriorFilter;
    row.reverseOrbitDroppedByExteriorFilter =
        incidence.reverseOrbitDroppedByExteriorFilter;
    return row;
  };

  geometry::SurfaceCutGraphError projected;
  projected.sourceVertex = error.sourceVertex;
  projected.sourceEdge = error.sourceEdge;
  projected.sourceFace = error.sourceFace;
  projected.singularity = error.singularity;
  projected.secondSourceFace = error.secondSourceFace;
  projected.arc = error.arc;
  projected.secondArc = error.secondArc;
  projected.trace = error.trace;
  projected.secondTrace = error.secondTrace;
  projected.originatingRotationSystemInconsistencyReason =
      error.rotationSystemInconsistencyReason;
  projected.vertexTraceSecondaryParameterFailureReason =
      error.vertexTraceSecondaryParameterFailureReason;
  projected.edgeTraceSecondaryRankFailureReason =
      error.edgeTraceSecondaryRankFailureReason;
  projected.rotationTraceOrientation = error.rotationTraceOrientation;
  projected.traceFirstSegment = error.traceFirstSegment;
  projected.traceOnePastLastSegment = error.traceOnePastLastSegment;
  projected.traceIncomingCarrier = error.traceIncomingCarrier;
  projected.traceOutgoingCarrier = error.traceOutgoingCarrier;
  projected.traceSegmentOrientation = error.traceSegmentOrientation;
  projected.traceSegmentIndex = error.traceSegmentIndex;
  projected.traceSegmentIsFirst = error.traceSegmentIsFirst;
  projected.traceSourcePort = error.traceSourcePort;
  projected.traceBoundCorner = error.traceBoundCorner;
  projected.traceBoundCornerProvenance = error.traceBoundCornerProvenance;
  projected.traceEntrySupport = error.traceEntrySupport;
  projected.traceExitSupport = error.traceExitSupport;
  projected.edgeTraceContactIndex = error.edgeTraceContactIndex;
  projected.edgeTraceOtherCarrier = error.edgeTraceOtherCarrier;
  projected.edgeTraceFaceCorners = error.edgeTraceFaceCorners;
  projected.rotationPreviousRay = error.rotationPreviousRay;
  projected.rotationCurrentRay = error.rotationCurrentRay;
  projected.rotationFanCensus = error.rotationFanCensus;
  projected.embeddedGraphEulerCensusComplete =
      error.embeddedGraphEulerCensusComplete;
  projected.embeddedGraphNodeCount = error.embeddedGraphNodeCount;
  projected.embeddedGraphArcCount = error.embeddedGraphArcCount;
  projected.embeddedGraphFaceWalkOrbitCount =
      error.embeddedGraphFaceWalkOrbitCount;
  projected.embeddedGraphComponentCount = error.embeddedGraphComponentCount;
  projected.embeddedGraphSourceEulerCharacteristic =
      error.embeddedGraphSourceEulerCharacteristic;
  projected.embeddedGraphEulerResidual = error.embeddedGraphEulerResidual;

  SurfaceCellFailureLocusDiagnostics locus =
      project_surface_cut_graph_failure_locus(projected);
  if (error.code ==
          geometry::GlobalTopologyPlanErrorCode::
              RegionSourceFaceOwningFragmentMissing &&
      error.region.has_value()) {
    locus.topologyRegion = error.region->index();
  }
  locus.fragmentOrbitCount = error.fragmentOrbitCount;
  locus.tracePieceCount = error.tracePieceCount;
  locus.expectedFragmentCount = error.expectedFragmentCount;
  locus.fragmentIncidenceCount = error.fragmentIncidenceCount;
  locus.fragmentIncidencesTruncated = error.fragmentIncidencesTruncated;
  locus.fragmentIncidences.reserve(error.fragmentIncidences.size());
  for (const auto &incidence : error.fragmentIncidences)
    locus.fragmentIncidences.push_back(fragment_incidence_locus(incidence));
  locus.fragmentEdgeOrbitEvidence.reserve(
      error.fragmentEdgeOrbitEvidence.size());
  for (const auto &evidence : error.fragmentEdgeOrbitEvidence) {
    SurfaceCellTraceCutFaceEdgeOrbitEvidenceDiagnostics row;
    row.sourceEdge = topology_edge_locus(evidence.sourceEdge);
    row.orbitIds = evidence.orbitIds;
    row.totalOrbitCount = evidence.totalOrbitCount;
    row.truncated = evidence.truncated;
    locus.fragmentEdgeOrbitEvidence.push_back(std::move(row));
  }
  if (error.regionBoundaryWalkReason.has_value()) {
    locus.regionBoundaryWalkReason = geometry::region_boundary_walk_reason_name(
        *error.regionBoundaryWalkReason);
  }
  if (error.regionBoundaryProvenance.has_value()) {
    locus.regionBoundaryProvenance =
        geometry::region_boundary_provenance_name(
            *error.regionBoundaryProvenance);
  }
  locus.regionBoundaryOrbit = error.regionBoundaryOrbit;
  locus.regionOwningFragmentOrbit = error.regionOwningFragmentOrbit;
  locus.regionOwningFragmentOrbitIds = error.regionOwningFragmentOrbitIds;
  locus.regionOwningFragmentOrbitCount = error.regionOwningFragmentOrbitCount;
  locus.regionOwningFragmentOrbitPresent =
      error.regionOwningFragmentOrbitPresent;
  locus.regionBoundaryArcOccurrenceCount =
      error.regionBoundaryArcOccurrenceCount;
  locus.regionBoundaryDistinctArcCount = error.regionBoundaryDistinctArcCount;
  locus.regionBoundaryNodeOccurrenceCount =
      error.regionBoundaryNodeOccurrenceCount;
  locus.regionBoundaryDistinctNodeCount =
      error.regionBoundaryDistinctNodeCount;
  locus.regionBoundaryRepeatedNodeOccurrenceCount =
      error.regionBoundaryRepeatedNodeOccurrenceCount;
  locus.regionBoundaryStartRevisitBeforeEndCount =
      error.regionBoundaryStartRevisitBeforeEndCount;
  if (error.regionBoundaryArcOccurrenceCount.has_value() ||
      error.regionBoundaryDistinctArcCount.has_value() ||
      error.regionBoundaryNodeOccurrenceCount.has_value() ||
      error.regionBoundaryDistinctNodeCount.has_value()) {
    locus.regionBoundaryCensusDomain = "NetworkGraph";
  }
  locus.regionBoundaryNodeOccurrenceCountDerived =
      error.regionBoundaryNodeOccurrenceCount.has_value();
  locus.eulerCharacteristic = error.eulerCharacteristic;
  locus.vertexCount = error.vertexCount;
  locus.edgeCount = error.edgeCount;
  locus.faceCount = error.faceCount;
  if (error.regionFrontierFailureStage.has_value()) {
    locus.regionFrontierFailureStage =
        geometry::region_frontier_failure_stage_name(
            *error.regionFrontierFailureStage);
  }
  if (error.regionFrontierSubjectDomainRelation.has_value()) {
    locus.regionFrontierSubjectDomainRelation =
        geometry::region_frontier_subject_domain_relation_name(
            *error.regionFrontierSubjectDomainRelation);
  }
  locus.regionFrontierUnlabeledFaceCount =
      error.regionFrontierUnlabeledFaceCount;
  locus.regionFrontierPartitionComponentCount =
      error.regionFrontierPartitionComponentCount;
  locus.regionFrontierOwnerConsistencyRowCount =
      error.regionFrontierOwnerConsistencyRowCount;
  if (error.regionFrontierLocator.has_value()) {
    locus.regionFrontierLocator = geometry::region_frontier_locator_kind_name(
        *error.regionFrontierLocator);
  }
  locus.regionFrontierLocatorSurvivedGuard =
      error.regionFrontierLocatorSurvivedGuard;
  locus.regionFrontierFailureSourceFaceInPartition =
      error.regionFrontierFailureSourceFaceInPartition;
  locus.regionFrontierFailureRegionSourceFaceCount =
      error.regionFrontierFailureRegionSourceFaceCount;
  locus.regionFrontierFailureRegionSourceFacesInPartitionCount =
      error.regionFrontierFailureRegionSourceFacesInPartitionCount;
  locus.regionFrontierComponentCount = error.regionFrontierComponentCount;
  locus.regionFrontierComponentsTruncated =
      error.regionFrontierComponentsTruncated;
  locus.regionFrontierComponents.reserve(error.regionFrontierComponents.size());
  for (const auto &component : error.regionFrontierComponents) {
    SurfaceCellRegionFrontierComponentEvidenceDiagnostics row;
    row.component = component.component;
    row.faces.reserve(component.faces.size());
    for (const auto &face : component.faces)
      row.faces.push_back(topology_face_locus(face));
    row.partitionIdentity =
        partition_identity_locus(component.partitionIdentity);
    row.faceSetDigest = component.faceSetDigest;
    row.censusCorrespondence =
        geometry::region_frontier_census_correspondence_name(
            component.censusCorrespondence);
    row.censusComponent = component.censusComponent;
    if (component.censusPartitionIdentity.has_value()) {
      row.censusPartitionIdentity =
          partition_identity_locus(*component.censusPartitionIdentity);
    }
    row.censusFaceSetDigest = component.censusFaceSetDigest;
    row.componentSubsetOfCensusComponent =
        component.componentSubsetOfCensusComponent;
    row.interiorArcIncidenceCensusPublished =
        component.interiorArcIncidenceCensusPublished;
    row.interiorArcIncidenceCount = component.interiorArcIncidenceCount;
    row.interiorArcIncidences.reserve(component.interiorArcIncidences.size());
    for (const auto &arc : component.interiorArcIncidences)
      row.interiorArcIncidences.push_back(uncut_arc_locus(arc));
    row.interiorArcIncidencesTruncated =
        component.interiorArcIncidencesTruncated;
    locus.regionFrontierComponents.push_back(std::move(row));
  }
  locus.uncutFaceComponent = error.uncutFaceComponent;
  locus.uncutFaceComponentSeedCount = error.uncutFaceComponentSeedCount;
  if (error.uncutFaceComponentSeedState.has_value()) {
    locus.uncutFaceComponentSeedState =
        geometry::uncut_face_component_seed_state_name(
            *error.uncutFaceComponentSeedState);
  }
  if (error.sourceFaceLocusKind.has_value()) {
    locus.sourceFaceLocusKind = geometry::uncut_face_source_face_locus_kind_name(
        *error.sourceFaceLocusKind);
  }
  locus.uncutFaceComponentFaceCount = error.uncutFaceComponentFaceCount;
  locus.uncutFaceComponentFaces.reserve(error.uncutFaceComponentFaces.size());
  for (const auto &face : error.uncutFaceComponentFaces) {
    const auto vertices = face.vertices();
    locus.uncutFaceComponentFaces.push_back(
        {vertices[0].index(), vertices[1].index(), vertices[2].index()});
  }
  locus.uncutFaceComponentFacesTruncated =
      error.uncutFaceComponentFacesTruncated;
  if (error.uncutFaceComponentPartitionIdentity.has_value()) {
    locus.uncutFaceComponentPartitionIdentity =
        partition_identity_locus(*error.uncutFaceComponentPartitionIdentity);
  }
  locus.uncutFaceComponentFaceSetDigest =
      error.uncutFaceComponentFaceSetDigest;
  locus.uncutComponentCensusComponent = error.uncutComponentCensusComponent;
  if (error.uncutComponentCensusPartitionIdentity.has_value()) {
    locus.uncutComponentCensusPartitionIdentity =
        partition_identity_locus(*error.uncutComponentCensusPartitionIdentity);
  }
  locus.uncutComponentCensusFaceSetDigest =
      error.uncutComponentCensusFaceSetDigest;
  locus.uncutComponentCensusMatchesFailingComponent =
      error.uncutComponentCensusMatchesFailingComponent;
  locus.uncutFaceComponentSubsetOfCensusComponent =
      error.uncutFaceComponentSubsetOfCensusComponent;
  locus.uncutFaceComponentInteriorArcCensusPublished =
      error.uncutFaceComponentInteriorArcCensusPublished;
  locus.uncutFaceComponentInteriorArcCount =
      error.uncutFaceComponentInteriorArcCount;
  locus.uncutFaceComponentInteriorArcIncidences.reserve(
      error.uncutFaceComponentInteriorArcIncidences.size());
  for (const auto &arc : error.uncutFaceComponentInteriorArcIncidences) {
    locus.uncutFaceComponentInteriorArcIncidences.push_back(
        uncut_arc_locus(arc));
  }
  locus.uncutFaceComponentInteriorArcIncidencesTruncated =
      error.uncutFaceComponentInteriorArcIncidencesTruncated;
  locus.uncutFaceComponentBoundaryEdgeCount =
      error.uncutFaceComponentBoundaryEdgeCount;
  locus.uncutFaceComponentBoundaryEdges.reserve(
      error.uncutFaceComponentBoundaryEdges.size());
  for (const auto &edge : error.uncutFaceComponentBoundaryEdges) {
    SurfaceCellUncutFaceComponentBoundaryEdgeDiagnostics row;
    row.sourceEdge = topology_edge_locus(edge.sourceEdge);
    if (edge.componentFace.has_value())
      row.componentFace = topology_face_locus(*edge.componentFace);
    if (edge.labeledFace.has_value())
      row.labeledFace = topology_face_locus(*edge.labeledFace);
    row.otherSideLabeled = edge.otherSideLabeled;
    row.labeledFaceOwnerCount = edge.labeledFaceOwnerCount;
    row.barrierClass = geometry::uncut_face_component_barrier_class_name(
        edge.barrierClass);
    row.contributedSeed = edge.contributedSeed;
    if (edge.seedRule.has_value()) {
      row.seedRule = geometry::uncut_face_component_seed_rule_name(*edge.seedRule);
    }
    if (edge.noSeedReason.has_value()) {
      row.noSeedReason = geometry::uncut_face_component_no_seed_reason_name(
          *edge.noSeedReason);
    }
    row.minoritySeedOrbit = edge.minoritySeedOrbit;
    row.componentSideCertifiedFace = edge.componentSideCertifiedFace;
    row.labeledSideCertifiedFace = edge.labeledSideCertifiedFace;
    locus.uncutFaceComponentBoundaryEdges.push_back(std::move(row));
  }
  locus.uncutFaceComponentBoundaryEdgesTruncated =
      error.uncutFaceComponentBoundaryEdgesTruncated;
  locus.uncutFaceComponentBoundaryOrbitCount =
      error.uncutFaceComponentBoundaryOrbitCount;
  locus.uncutFaceComponentBoundaryOrbits.reserve(
      error.uncutFaceComponentBoundaryOrbits.size());
  for (const auto &orbit : error.uncutFaceComponentBoundaryOrbits) {
    locus.uncutFaceComponentBoundaryOrbits.push_back(
        SurfaceCellUncutFaceComponentBoundaryOrbitDiagnostics{
            orbit.orbit, orbit.boundaryEdgeCount});
  }
  locus.uncutFaceComponentBoundaryOrbitsTruncated =
      error.uncutFaceComponentBoundaryOrbitsTruncated;
  locus.uncutFaceCertificatePairExaminedCount =
      error.uncutFaceCertificatePairExaminedCount;
  locus.uncutFaceCertificatePairDifferingCount =
      error.uncutFaceCertificatePairDifferingCount;
  locus.uncutFaceCertificatePairs.reserve(error.uncutFaceCertificatePairs.size());
  for (const auto &edge : error.uncutFaceCertificatePairs) {
    SurfaceCellUncutFaceCertificatePairDiagnostics row;
    row.sourceEdge = topology_edge_locus(edge.sourceEdge);
    row.firstFace = topology_face_locus(edge.firstFace);
    row.secondFace = topology_face_locus(edge.secondFace);
    row.firstCertifiedFace = edge.firstCertifiedFace;
    row.secondCertifiedFace = edge.secondCertifiedFace;
    locus.uncutFaceCertificatePairs.push_back(std::move(row));
  }
  locus.uncutFaceCertificatePairsTruncated =
      error.uncutFaceCertificatePairsTruncated;
  locus.uncutFaceComponentCertifiedFaceObservationCount =
      error.uncutFaceComponentCertifiedFaceObservationCount;
  locus.uncutFaceComponentCertifiedFaceObservations.reserve(
      error.uncutFaceComponentCertifiedFaceObservations.size());
  for (const auto &observation :
       error.uncutFaceComponentCertifiedFaceObservations) {
    locus.uncutFaceComponentCertifiedFaceObservations.push_back(
        SurfaceCellUncutFaceComponentCertifiedFaceObservationDiagnostics{
            topology_face_locus(observation.sourceFace),
            observation.certifiedFace});
  }
  locus.uncutFaceComponentCertifiedFaceObservationsTruncated =
      error.uncutFaceComponentCertifiedFaceObservationsTruncated;
  locus.uncutFaceComponentCertifiedFaceUnavailableCount =
      error.uncutFaceComponentCertifiedFaceUnavailableCount;
  locus.uncutFaceComponentCertifiedFaceDistinctCount =
      error.uncutFaceComponentCertifiedFaceDistinctCount;
  locus.uncutFaceComponentCertifiedFaceMultiset.reserve(
      error.uncutFaceComponentCertifiedFaceMultiset.size());
  for (const auto &entry : error.uncutFaceComponentCertifiedFaceMultiset) {
    locus.uncutFaceComponentCertifiedFaceMultiset.push_back(
        SurfaceCellUncutFaceComponentCertifiedFaceMultiplicityDiagnostics{
            entry.certifiedFace, entry.sourceFaceCount});
  }
  locus.uncutFaceComponentCertifiedFaceMultisetTruncated =
      error.uncutFaceComponentCertifiedFaceMultisetTruncated;

  const auto &ownerEvidence = error.fragmentOwnerEvidence;
  auto &projectedOwnerEvidence = locus.fragmentOwnerEvidence;
  projectedOwnerEvidence.faceCount = ownerEvidence.faceCount;
  projectedOwnerEvidence.facesTruncated = ownerEvidence.facesTruncated;
  projectedOwnerEvidence.faces.reserve(ownerEvidence.faces.size());
  for (const auto &face : ownerEvidence.faces) {
    SurfaceCellTraceCutFaceFragmentOwnerEvidenceDiagnostics row;
    const auto vertices = face.sourceFace.vertices();
    row.sourceFace = {vertices[0].index(), vertices[1].index(),
                      vertices[2].index()};
    row.localFragmentCount = face.localFragmentCount;
    row.ownerCount = face.ownerCount;
    row.expectedFragmentCount = face.expectedFragmentCount;
    row.ownerDeficit = face.ownerDeficit;
    row.traceChordCount = face.traceChordCount;
    row.chordsCrossInside = face.chordsCrossInside;
    row.localArrangementEvaluated = face.localArrangementEvaluated;
    row.sharedOwnerChordCount = face.sharedOwnerChordCount;
    row.sharedOwnerChordsTruncated = face.sharedOwnerChordsTruncated;
    row.sharedOwnerChords.reserve(face.sharedOwnerChords.size());
    for (const auto &chord : face.sharedOwnerChords)
      row.sharedOwnerChords.push_back(fragment_incidence_locus(chord));
    projectedOwnerEvidence.faces.push_back(std::move(row));
  }
  projectedOwnerEvidence.arcCount = ownerEvidence.arcCount;
  projectedOwnerEvidence.arcsTruncated = ownerEvidence.arcsTruncated;
  projectedOwnerEvidence.arcs.reserve(ownerEvidence.arcs.size());
  for (const auto &arc : ownerEvidence.arcs) {
    SurfaceCellTraceArcOwnerCensusDiagnostics row;
    row.arc = arc.arc.index();
    if (arc.trace.has_value()) row.trace = arc.trace->index();
    row.forwardOrbit = arc.forwardOrbit;
    row.reverseOrbit = arc.reverseOrbit;
    row.sharesOrbit = arc.sharesOrbit;
    projectedOwnerEvidence.arcs.push_back(std::move(row));
  }
  projectedOwnerEvidence.traceCount = ownerEvidence.traceCount;
  projectedOwnerEvidence.tracesTruncated = ownerEvidence.tracesTruncated;
  projectedOwnerEvidence.traces.reserve(ownerEvidence.traces.size());
  for (const auto &trace : ownerEvidence.traces) {
    projectedOwnerEvidence.traces.push_back(
        SurfaceCellTraceTerminalSlitCensusDiagnostics{
            trace.trace.index(), trace.terminatesInTerminalSlit});
  }
  projectedOwnerEvidence.totalOrbitCount = ownerEvidence.totalOrbitCount;
  projectedOwnerEvidence.exteriorOrbitCount = ownerEvidence.exteriorOrbitCount;
  projectedOwnerEvidence.nonExteriorOrbitCount =
      ownerEvidence.nonExteriorOrbitCount;
  projectedOwnerEvidence.componentCount = ownerEvidence.componentCount;
  projectedOwnerEvidence.componentsTruncated = ownerEvidence.componentsTruncated;
  projectedOwnerEvidence.components.reserve(ownerEvidence.components.size());
  for (const auto &component : ownerEvidence.components) {
    SurfaceCellUncutFaceComponentSeedCensusDiagnostics row;
    row.component = component.component;
    row.faceCount = component.faceCount;
    row.seedCount = component.seedCount;
    row.seedState = geometry::uncut_face_component_seed_state_name(
        component.seedState);
    row.seedOrbitIds = component.seedOrbitIds;
    row.seedOrbitCount = component.seedOrbitCount;
    row.seedOrbitsTruncated = component.seedOrbitsTruncated;
    projectedOwnerEvidence.components.push_back(std::move(row));
  }
  return locus;
}

geometry::GlobalConformityBaselineInput make_global_conformity_baseline_input(
    const Eigen::MatrixXd &sourceVertices, const Eigen::VectorXd &targetSize,
    const geometry::GlobalTopologyPlan &topology,
    const geometry::FieldAlignedCurveNetwork &network) {
  geometry::GlobalConformityBaselineInput input =
      make_global_conformity_baseline_input(sourceVertices, targetSize, topology);
  input.regionCorners = geometry::region_boundary_corners(topology, network);
  return input;
}

geometry::GlobalConformityBaselineInput make_global_conformity_baseline_input(
    const Eigen::MatrixXd &sourceVertices, const Eigen::VectorXd &targetSize,
    const geometry::GlobalTopologyPlan &topology) {
  geometry::GlobalConformityBaselineInput input;
  input.sourceVertices = sourceVertices;
  input.targetSize = targetSize;
  input.spans.reserve(topology.arcs().size());
  for (const auto &arc : topology.arcs()) {
    input.spans.push_back(geometry::ConformitySpanInput{
        geometry::ConformitySpanId::from_network_arc(arc.id), arc.sourcePath});
  }
  return input;
}

} // namespace directional::pipeline::remesh_pipeline_detail

namespace directional::pipeline {

namespace {

template <typename T>
std::uint64_t vector_owned_bytes(const std::vector<T> &values) {
  return static_cast<std::uint64_t>(values.capacity()) * sizeof(T);
}

template <typename T>
std::uint64_t vector_logical_bytes(const std::vector<T> &values) {
  return static_cast<std::uint64_t>(values.size()) * sizeof(T);
}

template <typename Derived>
std::uint64_t eigen_logical_bytes(const Eigen::MatrixBase<Derived> &values) {
  return static_cast<std::uint64_t>(values.size()) *
         sizeof(typename Derived::Scalar);
}

template <typename T>
std::uint64_t set_payload_owned_bytes(const std::set<T> &values) {
  // std::set does not expose allocator node capacity. Count the payload plus
  // the three links owned by each balanced-tree node; allocator bookkeeping is
  // intentionally excluded, matching the capacity-based completion telemetry.
  return static_cast<std::uint64_t>(values.size()) *
         (sizeof(T) + 3U * sizeof(void *));
}

template <typename T>
std::uint64_t set_payload_logical_bytes(const std::set<T> &values) {
  return static_cast<std::uint64_t>(values.size()) * sizeof(T);
}

std::uint64_t surface_trace_segment_owned_bytes(
    const geometry::SurfaceTraceSegment &segment) {
  return vector_owned_bytes(segment.entryRoute.steps());
}

std::uint64_t surface_trace_segment_logical_bytes(
    const geometry::SurfaceTraceSegment &segment) {
  return vector_logical_bytes(segment.entryRoute.steps());
}

std::uint64_t surface_trace_path_owned_bytes(
    const std::vector<geometry::SurfaceTraceSegment> &path) {
  std::uint64_t bytes = vector_owned_bytes(path);
  for (const geometry::SurfaceTraceSegment &segment : path) {
    bytes += surface_trace_segment_owned_bytes(segment);
  }
  return bytes;
}

std::uint64_t surface_trace_path_logical_bytes(
    const std::vector<geometry::SurfaceTraceSegment> &path) {
  std::uint64_t bytes = vector_logical_bytes(path);
  for (const geometry::SurfaceTraceSegment &segment : path) {
    bytes += surface_trace_segment_logical_bytes(segment);
  }
  return bytes;
}

std::uint64_t surface_trace_result_owned_bytes(
    const geometry::SurfaceTraceResult &trace) {
  return vector_owned_bytes(trace.states) +
         surface_trace_path_owned_bytes(trace.segments);
}

std::uint64_t surface_cell_rail_owned_bytes(
    const geometry::SurfaceCellRail &rail) {
  return vector_owned_bytes(rail.samples);
}

std::uint64_t trace_network_owned_bytes(
    const geometry::SurfaceCellNetwork &network) {
  std::uint64_t bytes = vector_owned_bytes(network.seeds) +
                        vector_owned_bytes(network.traces) +
                        vector_owned_bytes(network.singularSeparatrices) +
                        vector_owned_bytes(network.proposals) +
                        vector_owned_bytes(network.authoritativeRails) +
                        vector_owned_bytes(network.reliefRootVertices) +
                        static_cast<std::uint64_t>(
                            network.reliefRegionLabels.size()) * sizeof(int) +
                        set_payload_owned_bytes(network.reliefBarrierEdges);
  if (const auto *phaseFront = network.phaseFront.produced_product()) {
    bytes += vector_owned_bytes(phaseFront->edges()) +
             vector_owned_bytes(phaseFront->events()) +
             vector_owned_bytes(phaseFront->cells()) +
             vector_owned_bytes(phaseFront->isolationSeamTransportCertificates()) +
             set_payload_owned_bytes(phaseFront->hardFeatureEdges()) +
             vector_owned_bytes(phaseFront->sourceFaceBranchRotations()) +
             static_cast<std::uint64_t>(phaseFront->sourceTopologyRegions().face_count()) *
                 (sizeof(authority::TopologyRegionId) + sizeof(std::size_t) +
                  sizeof(authority::SourceFaceTopologyKey) +
                  sizeof(authority::SourceFaceId)) +
             vector_owned_bytes(phaseFront->sourceTopologyRegions().regions());
    for (const geometry::SurfacePhaseFrontCell &cell : phaseFront->cells()) {
      for (const auto &path : cell.boundaryPaths) {
        bytes += surface_trace_path_owned_bytes(path);
      }
    }
    for (const geometry::SurfaceFrontEdge &edge : phaseFront->edges()) {
      bytes += vector_owned_bytes(edge.route.steps());
    }
    for (const geometry::SurfaceTopologyRegion &region :
         phaseFront->sourceTopologyRegions().regions()) {
      bytes += vector_owned_bytes(region.faces()) +
               vector_owned_bytes(region.boundary_edges()) +
               vector_owned_bytes(region.isolation_seams());
    }
  }
  for (const geometry::SurfaceTraceResult &trace : network.traces) {
    bytes += surface_trace_result_owned_bytes(trace);
  }
  for (const geometry::SurfaceSingularitySeparatrix &separatrix :
       network.singularSeparatrices) {
    bytes += surface_trace_result_owned_bytes(separatrix.trace);
  }
  for (const geometry::SurfaceCellProposal &proposal : network.proposals) {
    bytes += surface_trace_path_owned_bytes(proposal.sides);
    for (const auto &path : proposal.boundaryPaths) {
      bytes += surface_trace_path_owned_bytes(path);
    }
  }
  for (const geometry::SurfaceCellRail &rail : network.authoritativeRails) {
    bytes += surface_cell_rail_owned_bytes(rail);
  }
  return bytes;
}

std::uint64_t trace_network_logical_bytes(
    const geometry::SurfaceCellNetwork &network) {
  std::uint64_t bytes = vector_logical_bytes(network.seeds) +
                        vector_logical_bytes(network.traces) +
                        vector_logical_bytes(network.singularSeparatrices) +
                        vector_logical_bytes(network.proposals) +
                        vector_logical_bytes(network.authoritativeRails) +
                        vector_logical_bytes(network.reliefRootVertices) +
                        eigen_logical_bytes(network.reliefRegionLabels) +
                        set_payload_logical_bytes(network.reliefBarrierEdges);
  if (const auto *phaseFront = network.phaseFront.produced_product()) {
    bytes += vector_logical_bytes(phaseFront->edges()) +
             vector_logical_bytes(phaseFront->events()) +
             vector_logical_bytes(phaseFront->cells()) +
             vector_logical_bytes(phaseFront->isolationSeamTransportCertificates()) +
             set_payload_logical_bytes(phaseFront->hardFeatureEdges()) +
             vector_logical_bytes(phaseFront->sourceFaceBranchRotations()) +
             static_cast<std::uint64_t>(phaseFront->sourceTopologyRegions().face_count()) *
                 (sizeof(authority::TopologyRegionId) + sizeof(std::size_t) +
                  sizeof(authority::SourceFaceTopologyKey) +
                  sizeof(authority::SourceFaceId)) +
             vector_logical_bytes(phaseFront->sourceTopologyRegions().regions());
    for (const geometry::SurfacePhaseFrontCell &cell : phaseFront->cells()) {
      for (const auto &path : cell.boundaryPaths) {
        bytes += surface_trace_path_logical_bytes(path);
      }
    }
    for (const geometry::SurfaceFrontEdge &edge : phaseFront->edges()) {
      bytes += vector_logical_bytes(edge.route.steps());
    }
    for (const geometry::SurfaceTopologyRegion &region :
         phaseFront->sourceTopologyRegions().regions()) {
      bytes += vector_logical_bytes(region.faces()) +
               vector_logical_bytes(region.boundary_edges()) +
               vector_logical_bytes(region.isolation_seams());
    }
  }
  for (const geometry::SurfaceTraceResult &trace : network.traces) {
    bytes += vector_logical_bytes(trace.states) +
             surface_trace_path_logical_bytes(trace.segments);
  }
  for (const geometry::SurfaceSingularitySeparatrix &separatrix :
       network.singularSeparatrices) {
    bytes += vector_logical_bytes(separatrix.trace.states) +
             surface_trace_path_logical_bytes(separatrix.trace.segments);
  }
  for (const geometry::SurfaceCellProposal &proposal : network.proposals) {
    bytes += surface_trace_path_logical_bytes(proposal.sides);
    for (const auto &path : proposal.boundaryPaths) {
      bytes += surface_trace_path_logical_bytes(path);
    }
  }
  for (const geometry::SurfaceCellRail &rail : network.authoritativeRails) {
    bytes += vector_logical_bytes(rail.samples);
  }
  return bytes;
}

std::uint64_t flow_rep_arc_vector_owned_bytes(
    const std::vector<geometry::FlowRepArc> &arcs) {
  std::uint64_t bytes = vector_owned_bytes(arcs);
  for (const geometry::FlowRepArc &arc : arcs) {
    bytes += vector_owned_bytes(arc.substitutions);
  }
  return bytes;
}

std::uint64_t flow_rep_arc_vector_logical_bytes(
    const std::vector<geometry::FlowRepArc> &arcs) {
  std::uint64_t bytes = vector_logical_bytes(arcs);
  for (const geometry::FlowRepArc &arc : arcs) {
    bytes += vector_logical_bytes(arc.substitutions);
  }
  return bytes;
}

std::uint64_t flow_rep_cycle_owned_bytes(
    const geometry::FlowRepCycleInput &cycle) {
  std::uint64_t bytes = vector_owned_bytes(cycle.sideArcIds) +
                        vector_owned_bytes(cycle.boundaryArcIds) +
                        vector_owned_bytes(cycle.normals) +
                        vector_owned_bytes(cycle.boundaryNormalA) +
                        vector_owned_bytes(cycle.boundaryNormalB) +
                        vector_owned_bytes(cycle.distanceA) +
                        vector_owned_bytes(cycle.distanceB) +
                        vector_owned_bytes(cycle.surfaceDistances) +
                        vector_owned_bytes(cycle.sideCounts);
  for (const std::vector<int> &side : cycle.sideArcIds) {
    bytes += vector_owned_bytes(side);
  }
  return bytes;
}

std::uint64_t flow_rep_selection_input_owned_bytes(
    const geometry::FlowRepSelectionInput &input) {
  std::uint64_t bytes = flow_rep_arc_vector_owned_bytes(input.arcs) +
                        vector_owned_bytes(input.coverageSamples) +
                        vector_owned_bytes(input.cycles);
  for (const geometry::FlowRepCycleInput &cycle : input.cycles) {
    bytes += flow_rep_cycle_owned_bytes(cycle);
  }
  return bytes;
}

std::uint64_t sparse_flow_rep_owned_bytes(
    const geometry::FlowRepSparseNetwork &network) {
  return vector_owned_bytes(network.retainedArcIds) +
         vector_owned_bytes(network.removedArcIds) +
         vector_owned_bytes(network.endpointTags) +
         vector_owned_bytes(network.cycleEvaluations);
}

std::uint64_t sparse_flow_rep_logical_bytes(
    const geometry::FlowRepSparseNetwork &network) {
  return vector_logical_bytes(network.retainedArcIds) +
         vector_logical_bytes(network.removedArcIds) +
         vector_logical_bytes(network.endpointTags) +
         vector_logical_bytes(network.cycleEvaluations);
}

std::uint64_t endpoint_completion_owned_bytes(
    const geometry::FlowRepEndpointCompletionResult &completion) {
  std::uint64_t bytes = vector_owned_bytes(completion.diagnostics);
  if (const auto *failure = completion.rejection()) {
    bytes += static_cast<std::uint64_t>(failure->detail.capacity());
  }
  if (const auto *product = completion.produced_product()) {
    bytes += flow_rep_arc_vector_owned_bytes(product->arcs) +
             vector_owned_bytes(product->retainedArcIds) +
             vector_owned_bytes(product->endpointTags);
  }
  return bytes;
}

std::uint64_t endpoint_completion_logical_bytes(
    const geometry::FlowRepEndpointCompletionResult &completion) {
  std::uint64_t bytes = vector_logical_bytes(completion.diagnostics);
  if (const auto *failure = completion.rejection()) {
    bytes += static_cast<std::uint64_t>(failure->detail.size());
  }
  if (const auto *product = completion.produced_product()) {
    bytes += flow_rep_arc_vector_logical_bytes(product->arcs) +
             vector_logical_bytes(product->retainedArcIds) +
             vector_logical_bytes(product->endpointTags);
  }
  return bytes;
}

std::uint64_t surface_complex_owned_bytes(
    const geometry::SurfaceCellComplex &complex) {
  if (complex.diagnostics.retainedMemoryBytes != 0U) {
    return complex.diagnostics.retainedMemoryBytes;
  }
  std::uint64_t bytes = vector_owned_bytes(complex.nodes) +
                        vector_owned_bytes(complex.halfedges) +
                        vector_owned_bytes(complex.cells);
  for (const geometry::SurfaceArrangementNode &node : complex.nodes) {
    bytes += vector_owned_bytes(node.occurrences);
  }
  for (const geometry::SurfaceArrangementHalfedge &edge : complex.halfedges) {
    bytes += vector_owned_bytes(edge.provenance);
  }
  for (const geometry::SurfaceArrangementCell &cell : complex.cells) {
    bytes += vector_owned_bytes(cell.sourceFaces) +
             vector_owned_bytes(cell.halfedges) +
             vector_owned_bytes(cell.sideFamilies) +
             vector_owned_bytes(cell.sideEdgeCounts);
  }
  return bytes;
}

std::uint64_t surface_complex_logical_bytes(
    const geometry::SurfaceCellComplex &complex) {
  std::uint64_t bytes = vector_logical_bytes(complex.nodes) +
                        vector_logical_bytes(complex.halfedges) +
                        vector_logical_bytes(complex.cells);
  for (const geometry::SurfaceArrangementNode &node : complex.nodes) {
    bytes += vector_logical_bytes(node.occurrences);
  }
  for (const geometry::SurfaceArrangementHalfedge &edge : complex.halfedges) {
    bytes += vector_logical_bytes(edge.provenance);
  }
  for (const geometry::SurfaceArrangementCell &cell : complex.cells) {
    bytes += vector_logical_bytes(cell.sourceFaces) +
             vector_logical_bytes(cell.halfedges) +
             vector_logical_bytes(cell.sideFamilies) +
             vector_logical_bytes(cell.sideEdgeCounts);
  }
  return bytes;
}

std::uint64_t simplification_candidate_owned_bytes(
    const geometry::SurfaceSimplificationCandidate &candidate) {
  return vector_owned_bytes(candidate.elementIds) +
         vector_owned_bytes(candidate.affectedNodeIds) +
         vector_owned_bytes(candidate.affectedCellIds) +
         vector_owned_bytes(candidate.affectedStrandIds);
}

std::uint64_t simplification_candidate_vector_owned_bytes(
    const std::vector<geometry::SurfaceSimplificationCandidate> &candidates) {
  std::uint64_t bytes = vector_owned_bytes(candidates);
  for (const geometry::SurfaceSimplificationCandidate &candidate :
       candidates) {
    bytes += simplification_candidate_owned_bytes(candidate);
  }
  return bytes;
}

std::uint64_t simplification_candidates_owned_bytes(
    const geometry::SurfaceSimplificationCandidateSet &set) {
  return simplification_candidate_vector_owned_bytes(set.candidates);
}

std::uint64_t simplification_transaction_vector_owned_bytes(
    const std::vector<geometry::SurfaceSimplificationTransaction> &transactions) {
  std::uint64_t bytes = vector_owned_bytes(transactions);
  for (const geometry::SurfaceSimplificationTransaction &transaction :
       transactions) {
    bytes += vector_owned_bytes(transaction.elementIds) +
             vector_owned_bytes(transaction.affectedCellIds);
  }
  return bytes;
}

std::uint64_t simplification_candidate_vector_logical_bytes(
    const std::vector<geometry::SurfaceSimplificationCandidate> &candidates) {
  std::uint64_t bytes = vector_logical_bytes(candidates);
  for (const geometry::SurfaceSimplificationCandidate &candidate : candidates) {
    bytes += vector_logical_bytes(candidate.elementIds) +
             vector_logical_bytes(candidate.affectedNodeIds) +
             vector_logical_bytes(candidate.affectedCellIds) +
             vector_logical_bytes(candidate.affectedStrandIds);
  }
  return bytes;
}

std::uint64_t simplification_transaction_vector_logical_bytes(
    const std::vector<geometry::SurfaceSimplificationTransaction> &transactions) {
  std::uint64_t bytes = vector_logical_bytes(transactions);
  for (const geometry::SurfaceSimplificationTransaction &transaction :
       transactions) {
    bytes += vector_logical_bytes(transaction.elementIds) +
             vector_logical_bytes(transaction.affectedCellIds);
  }
  return bytes;
}

std::uint64_t simplification_result_logical_bytes(
    const geometry::SurfaceSimplificationResult &result) {
  return vector_logical_bytes(result.elements) +
         surface_complex_logical_bytes(result.complex) +
         simplification_transaction_vector_logical_bytes(result.transactions);
}

std::uint64_t simplification_result_owned_bytes(
    const geometry::SurfaceSimplificationResult &result) {
  return vector_owned_bytes(result.elements) +
         surface_complex_owned_bytes(result.complex) +
         simplification_transaction_vector_owned_bytes(result.transactions);
}

} // namespace

std::string normalize_option_token(std::string value) {
  value.erase(std::remove_if(value.begin(), value.end(),
                             [](const char character) {
                               return character == '-' || character == '_';
                             }),
              value.end());
  std::transform(value.begin(), value.end(), value.begin(),
                 [](const unsigned char character) {
                   return static_cast<char>(std::tolower(character));
                 });
  return value;
}

} // namespace directional::pipeline

namespace directional::pipeline {

RemeshBackend parse_remesh_backend(const std::string &value) {
  const std::string token = normalize_option_token(value);
  if (token == "legacy" || token == "legacyinteger") {
    return RemeshBackend::LegacyInteger;
  }
  if (token == "surfacecells" || token == "surfacecell") {
    return RemeshBackend::SurfaceCells;
  }
  throw std::runtime_error(
      "Backend must be LegacyInteger or SurfaceCells.");
}

} // namespace directional::pipeline

namespace directional::pipeline {

SurfaceCellFallbackPolicy
parse_surface_cell_fallback_policy(const std::string &value) {
  const std::string token = normalize_option_token(value);
  if (token == "fail") {
    return SurfaceCellFallbackPolicy::Fail;
  }
  if (token == "returninputmesh" || token == "inputmesh" ||
      token == "returnquaddominant" || token == "quaddominant") {
    return SurfaceCellFallbackPolicy::ReturnInputMesh;
  }
  if (token == "trylegacy") {
    throw std::runtime_error(
        "TryLegacy is disabled for SurfaceCells; failures must terminate "
        "without entering legacy integer integration.");
  }
  throw std::runtime_error(
      "Surface-cell fallback must be Fail or ReturnInputMesh.");
}

} // namespace directional::pipeline

namespace directional::pipeline {

double remesh_elapsed_seconds(
    const RemeshPipelineClock::time_point start) {
  return std::chrono::duration<double>(RemeshPipelineClock::now() - start)
      .count();
}

} // namespace directional::pipeline

namespace directional::pipeline {

namespace {

struct RemeshResultBuilder : RemeshProduct {
  SurfaceCellPipelineContext surfaceCellContext;
  directional::RemeshDiagnostics diagnostics;

  [[nodiscard]] RemeshResult finish_produced(
      const RemeshProductKind kind, const bool crossFieldAccepted) && {
    RemeshProduct output =
        std::move(static_cast<RemeshProduct &>(*this));
    return RemeshResult::produced(
        std::move(output), kind, crossFieldAccepted,
        std::move(surfaceCellContext), std::move(diagnostics));
  }

  [[nodiscard]] RemeshResult finish_rejected(RemeshFailure failure) && {
    return RemeshResult::rejected(
        std::move(failure), std::move(surfaceCellContext),
        std::move(diagnostics));
  }
};

void set_overall_pipeline_time(
    RemeshResultBuilder &result, const RemeshPipelineClock::time_point start) {
  result.diagnostics.overallPipelineSeconds = remesh_elapsed_seconds(start);
  result.diagnostics.overallPipelineTimeAvailable = true;
}

} // namespace

void set_overall_pipeline_time(
    RemeshResult &result, const RemeshPipelineClock::time_point start) {
  result.diagnostics.overallPipelineSeconds = remesh_elapsed_seconds(start);
  result.diagnostics.overallPipelineTimeAvailable = true;
}

} // namespace directional::pipeline

namespace directional::pipeline {

void copy_adaptive_feature_diagnostics(
    directional::RemeshDiagnostics &diagnostics,
    const geometry::BoundedMeshPreconditionerResult &preconditioned) {
  diagnostics.adaptiveFeatureMapSeconds =
      preconditioned.adaptiveFeatureMapSeconds;
  diagnostics.adaptiveFeatureHardEdgeCount =
      preconditioned.adaptiveFeatureHardEdgeCount;
  diagnostics.adaptiveFeatureSoftEdgeCount =
      preconditioned.adaptiveFeatureSoftEdgeCount;
  diagnostics.adaptiveFeatureBoundaryEdgeCount =
      preconditioned.adaptiveFeatureBoundaryEdgeCount;
  diagnostics.adaptiveFeatureNonManifoldEdgeCount =
      preconditioned.adaptiveFeatureNonManifoldEdgeCount;
  diagnostics.adaptiveFeatureCurveCount =
      preconditioned.adaptiveFeatureCurveCount;
  diagnostics.adaptiveFeatureClosedCurveCount =
      preconditioned.adaptiveFeatureClosedCurveCount;
  diagnostics.adaptiveFeatureMaxDensity =
      preconditioned.adaptiveFeatureMaxDensity;
}

} // namespace directional::pipeline

namespace directional::pipeline {

void copy_adaptive_feature_map_diagnostics(
    directional::RemeshDiagnostics &diagnostics,
    const geometry::AdaptiveFeatureMap &featureMap) {
  diagnostics.adaptiveFeatureHardEdgeCount = 0;
  diagnostics.adaptiveFeatureSoftEdgeCount = 0;
  diagnostics.adaptiveFeatureBoundaryEdgeCount = 0;
  diagnostics.adaptiveFeatureNonManifoldEdgeCount = 0;
  for (const geometry::AdaptiveFeatureEdge &edge : featureMap.edges) {
    switch (edge.edgeClass) {
    case geometry::AdaptiveFeatureClass::Hard:
      ++diagnostics.adaptiveFeatureHardEdgeCount;
      break;
    case geometry::AdaptiveFeatureClass::Soft:
      ++diagnostics.adaptiveFeatureSoftEdgeCount;
      break;
    case geometry::AdaptiveFeatureClass::Boundary:
      ++diagnostics.adaptiveFeatureBoundaryEdgeCount;
      break;
    case geometry::AdaptiveFeatureClass::NonManifold:
      ++diagnostics.adaptiveFeatureNonManifoldEdgeCount;
      break;
    case geometry::AdaptiveFeatureClass::Smooth:
      break;
    }
  }
  diagnostics.adaptiveFeatureCurveCount = featureMap.curves.size();
  diagnostics.adaptiveFeatureClosedCurveCount = 0;
  for (const geometry::AdaptiveFeatureCurve &curve : featureMap.curves) {
    if (curve.closed) {
      ++diagnostics.adaptiveFeatureClosedCurveCount;
    }
  }
  diagnostics.adaptiveFeatureMaxDensity =
      featureMap.vertexDensity.size() == 0 ? 0.0
                                           : featureMap.vertexDensity.maxCoeff();
}

} // namespace directional::pipeline

namespace directional::pipeline {

void copy_adaptive_target_size_diagnostics(
    directional::RemeshDiagnostics &diagnostics,
    const geometry::AdaptiveTargetSizeResult &targetSize) {
  diagnostics.adaptiveTargetSizeResolvedSurfaceError =
      targetSize.resolvedSurfaceError;
  diagnostics.adaptiveTargetSizeFiniteVertexCount = 0;
  diagnostics.adaptiveTargetSizeNonFiniteVertexCount = 0;
  diagnostics.adaptiveTargetSizeMin = 0.0;
  diagnostics.adaptiveTargetSizeMax = 0.0;
  bool initialized = false;
  for (int vertex = 0; vertex < targetSize.targetSize.size(); ++vertex) {
    const double value = targetSize.targetSize[vertex];
    if (std::isfinite(value)) {
      ++diagnostics.adaptiveTargetSizeFiniteVertexCount;
      if (!initialized) {
        diagnostics.adaptiveTargetSizeMin = value;
        diagnostics.adaptiveTargetSizeMax = value;
        initialized = true;
      } else {
        diagnostics.adaptiveTargetSizeMin =
            std::min(diagnostics.adaptiveTargetSizeMin, value);
        diagnostics.adaptiveTargetSizeMax =
            std::max(diagnostics.adaptiveTargetSizeMax, value);
      }
    } else {
      ++diagnostics.adaptiveTargetSizeNonFiniteVertexCount;
    }
  }
}

} // namespace directional::pipeline

namespace directional::pipeline {

Eigen::RowVector3d project_tangent(const Eigen::RowVector3d &vector,
                                          const Eigen::RowVector3d &normal,
                                          const bool normalize) {
  return fields::project_tangent(vector, normal, normalize);
}

} // namespace directional::pipeline

namespace directional::pipeline {

Eigen::MatrixXd
make_raw_cross_field(const TriMesh &mesh,
                     const Eigen::MatrixXd &primaryDirections,
                     const Eigen::MatrixXd &secondaryDirections,
                     const bool normalizeDirections) {
  return fields::make_raw_cross_field(mesh, primaryDirections,
                                      secondaryDirections,
                                      normalizeDirections);
}

} // namespace directional::pipeline

namespace directional::pipeline {

Eigen::MatrixXd
orthogonal_complement(const TriMesh &mesh,
                      const Eigen::MatrixXd &primaryDirections,
                      const bool normalizeDirections) {
  return fields::orthogonal_complement(mesh, primaryDirections,
                                       normalizeDirections);
}

} // namespace directional::pipeline

namespace directional::pipeline {

void hash_combine_u64(std::uint64_t &seed, const std::uint64_t value) {
  seed ^= value + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2);
}

} // namespace directional::pipeline

namespace directional::pipeline {

void hash_combine_i64(std::uint64_t &seed, const std::int64_t value) {
  hash_combine_u64(seed, static_cast<std::uint64_t>(value));
}

} // namespace directional::pipeline

namespace directional::pipeline {

void hash_combine_double(std::uint64_t &seed, const double value) {
  const double sanitized = std::isfinite(value) ? value : 0.0;
  hash_combine_i64(seed, static_cast<std::int64_t>(std::llround(sanitized * 1.0e9)));
}

} // namespace directional::pipeline

namespace directional::pipeline {

void hash_combine_string(std::uint64_t &seed, const std::string &value) {
  for (const char ch : value) {
    hash_combine_u64(seed, static_cast<unsigned char>(ch));
  }
}

} // namespace directional::pipeline

namespace directional::pipeline {

std::uint64_t structural_hash_seed(const std::string &type) {
  std::uint64_t seed = 1469598103934665603ULL;
  hash_combine_string(seed, type);
  return seed;
}

} // namespace directional::pipeline

namespace directional::pipeline {

void hash_matrix(std::uint64_t &seed, const Eigen::MatrixXd &matrix) {
  hash_combine_i64(seed, matrix.rows());
  hash_combine_i64(seed, matrix.cols());
  for (Eigen::Index row = 0; row < matrix.rows(); ++row) {
    for (Eigen::Index col = 0; col < matrix.cols(); ++col) {
      hash_combine_double(seed, matrix(row, col));
    }
  }
}

} // namespace directional::pipeline

namespace directional::pipeline {

void hash_matrix(std::uint64_t &seed, const Eigen::MatrixXi &matrix) {
  hash_combine_i64(seed, matrix.rows());
  hash_combine_i64(seed, matrix.cols());
  for (Eigen::Index row = 0; row < matrix.rows(); ++row) {
    for (Eigen::Index col = 0; col < matrix.cols(); ++col) {
      hash_combine_i64(seed, matrix(row, col));
    }
  }
}

} // namespace directional::pipeline

namespace directional::pipeline {

void hash_vector(std::uint64_t &seed, const Eigen::VectorXd &values) {
  hash_combine_i64(seed, values.size());
  for (Eigen::Index index = 0; index < values.size(); ++index) {
    hash_combine_double(seed, values(index));
  }
}

} // namespace directional::pipeline

namespace directional::pipeline {

void hash_vector(std::uint64_t &seed, const std::vector<int> &values) {
  hash_combine_u64(seed, values.size());
  for (const int value : values) {
    hash_combine_i64(seed, value);
  }
}

void hash_vector(std::uint64_t &seed,
                 const std::vector<std::uint64_t> &values) {
  hash_combine_u64(seed, values.size());
  for (const std::uint64_t value : values) {
    hash_combine_u64(seed, value);
  }
}

template <typename Tag>
void hash_semantic_id(
    std::uint64_t &seed, const authority::SemanticId<Tag> &value) {
  hash_combine_u64(seed, value.index());
}

void hash_semantic_id(
    std::uint64_t &seed, const authority::PeriodicRelationId &value) {
  hash_semantic_id(seed, value.region());
  const auto hash_carrier = [&](
      const std::vector<authority::PeriodicCarrierStepIdentity> &carrier) {
    hash_combine_u64(seed, carrier.size());
    for (const auto &step : carrier) {
      hash_combine_i64(seed, static_cast<int>(step.kind));
      hash_semantic_id(seed, step.topology.first());
      hash_semantic_id(seed, step.topology.second());
      hash_combine_i64(seed, step.interior.has_value() ? 1 : 0);
      if (step.interior.has_value()) {
        hash_semantic_id(seed, step.interior.value());
      }
    }
  };
  hash_carrier(value.generator_carrier());
  hash_carrier(value.cut_carrier());
}

template <typename Tag>
void hash_optional_semantic_id(
    std::uint64_t &seed,
    const std::optional<authority::SemanticId<Tag>> &value) {
  hash_combine_i64(seed, value.has_value() ? 1 : 0);
  if (value.has_value()) hash_semantic_id(seed, value.value());
}

template <typename Tag>
void hash_vector(
    std::uint64_t &seed,
    const std::vector<authority::SemanticId<Tag>> &values) {
  hash_combine_u64(seed, values.size());
  for (const auto &value : values) {
    hash_semantic_id(seed, value);
  }
}

void hash_occurrence_id(
    std::uint64_t &seed, const authority::OccurrenceId &value) {
  hash_semantic_id(seed, value.cell());
  hash_combine_u64(seed, value.canonical_corner_role());
}

void hash_vector(
    std::uint64_t &seed,
    const std::vector<authority::OccurrenceId> &values) {
  hash_combine_u64(seed, values.size());
  for (const auto &value : values) {
    hash_occurrence_id(seed, value);
  }
}

void hash_source_edge_topology_key(
    std::uint64_t &seed, const authority::SourceEdgeTopologyKey &topology) {
  hash_semantic_id(seed, topology.first());
  hash_semantic_id(seed, topology.second());
}

void hash_vector(
    std::uint64_t &seed,
    const std::vector<authority::SourceEdgeTopologyKey> &values) {
  hash_combine_u64(seed, values.size());
  for (const auto &value : values) {
    hash_source_edge_topology_key(seed, value);
  }
}

void hash_grid_automorphism(
    std::uint64_t &seed, const authority::GridAutomorphism &action) {
  hash_combine_i64(seed, action.rotation.value());
  hash_combine_i64(seed, action.shift.x);
  hash_combine_i64(seed, action.shift.y);
}

void hash_canonical_route(
    std::uint64_t &seed, const authority::CanonicalRoute &route) {
  hash_combine_u64(seed, route.steps().size());
  for (const authority::TransitionStep &step : route.steps()) {
    hash_source_edge_topology_key(seed, step.topology());
    hash_combine_i64(seed, static_cast<int>(step.kind()));
    hash_combine_i64(seed, step.interior().has_value() ? 1 : 0);
    if (step.interior().has_value()) {
      hash_semantic_id(seed, step.interior().value());
    }
    hash_grid_automorphism(seed, step.transport());
    hash_combine_i64(seed, static_cast<int>(step.orientation()));
  }
  hash_combine_i64(seed, static_cast<int>(route.canonical_orientation()));
}

void hash_source_face_topology_key(
    std::uint64_t &seed, const authority::SourceFaceTopologyKey &topology) {
  for (const authority::SourceVertexId vertex : topology.vertices()) {
    hash_semantic_id(seed, vertex);
  }
}

void hash_source_support(
    std::uint64_t &seed,
    const std::optional<authority::SourceSupport> &support) {
  hash_combine_i64(seed, support.has_value() ? 1 : 0);
  if (!support.has_value()) return;
  hash_combine_i64(seed, static_cast<int>(authority::support_kind(*support)));
  if (const auto *vertex =
          std::get_if<authority::SourceVertexSupport>(&*support)) {
    hash_semantic_id(seed, vertex->vertex);
  } else if (const auto *edge =
                 std::get_if<authority::SourceEdgeSupport>(&*support)) {
    hash_source_edge_topology_key(seed, edge->edge);
  } else if (const auto *face =
                 std::get_if<authority::SourceFaceInteriorSupport>(&*support)) {
    hash_source_face_topology_key(seed, face->face);
  }
}

void hash_source_projection_chart(
    std::uint64_t &seed, const geometry::SourceProjectionChart &chart) {
  hash_semantic_id(seed, chart.chart);
  hash_source_face_topology_key(seed, chart.face);
}

void hash_optional_source_projection_chart(
    std::uint64_t &seed,
    const std::optional<geometry::SourceProjectionChart> &chart) {
  hash_combine_i64(seed, chart.has_value() ? 1 : 0);
  if (chart.has_value()) hash_source_projection_chart(seed, *chart);
}

void hash_source_chart_component_identity(
    std::uint64_t &seed,
    const geometry::SourceChartComponentIdentity &identity) {
  hash_combine_i64(seed, identity.valid ? 1 : 0);
  hash_combine_u64(seed, identity.members.size());
  for (const auto &member : identity.members) {
    hash_semantic_id(seed, member.component);
    hash_semantic_id(seed, member.sheet);
    hash_source_face_topology_key(seed, member.face);
  }
}

} // namespace directional::pipeline

namespace directional::pipeline {

void hash_row_vector(std::uint64_t &seed, const Eigen::RowVector3d &v) {
  hash_combine_double(seed, v.x());
  hash_combine_double(seed, v.y());
  hash_combine_double(seed, v.z());
}

} // namespace directional::pipeline

namespace directional::pipeline {

void hash_surface_point(std::uint64_t &seed,
                               const geometry::SurfacePoint &point) {
  hash_combine_i64(seed, point.face);
  hash_combine_double(seed, point.barycentric.x());
  hash_combine_double(seed, point.barycentric.y());
  hash_combine_double(seed, point.barycentric.z());
  hash_combine_double(seed, point.position.x());
  hash_combine_double(seed, point.position.y());
  hash_combine_double(seed, point.position.z());
  hash_combine_double(seed, point.squaredDistance);
}

} // namespace directional::pipeline

namespace directional::pipeline {

std::uint64_t hash_feature_map(
    const geometry::AdaptiveFeatureMap &map) {
  std::uint64_t seed = structural_hash_seed("feature");
  for (const auto &entry : map.edgeIndex) {
    hash_combine_i64(seed, entry.first.first);
    hash_combine_i64(seed, entry.first.second);
    hash_combine_i64(seed, entry.second);
  }
  for (const geometry::AdaptiveFeatureEdge &edge : map.edges) {
    hash_combine_i64(seed, edge.vertices.first);
    hash_combine_i64(seed, edge.vertices.second);
    hash_vector(seed, edge.incidentFaces);
    hash_combine_i64(seed, edge.component);
    hash_combine_i64(seed, edge.curve);
    hash_combine_double(seed, edge.angleRadians);
    hash_combine_double(seed, edge.strength);
    hash_combine_double(seed, edge.ridgeValleyConfidence);
    hash_combine_double(seed, edge.length);
    hash_combine_i64(seed, static_cast<int>(edge.edgeClass));
    hash_combine_i64(seed, edge.userTagged ? 1 : 0);
  }
  for (const geometry::AdaptiveFeatureCurve &curve : map.curves) {
    hash_combine_i64(seed, curve.id);
    hash_combine_i64(seed, curve.component);
    hash_vector(seed, curve.edges);
    hash_vector(seed, curve.vertices);
    hash_combine_i64(seed, curve.closed ? 1 : 0);
    hash_vector(seed, curve.corners);
    hash_vector(seed, curve.junctions);
  }
  for (const geometry::AdaptiveFeatureComponentStats &stats : map.componentStats) {
    hash_combine_u64(seed, stats.manifoldInteriorEdgeCount);
    hash_combine_double(seed, stats.p50Degrees);
    hash_combine_double(seed, stats.p75Degrees);
    hash_combine_double(seed, stats.p90Degrees);
    hash_combine_double(seed, stats.p95Degrees);
    hash_combine_double(seed, stats.p98Degrees);
    hash_combine_double(seed, stats.maxDegrees);
    hash_combine_i64(seed, stats.cadLike ? 1 : 0);
  }
  hash_vector(seed, map.vertexDensity);
  hash_combine_i64(seed, map.hasNonManifold ? 1 : 0);
  hash_combine_u64(seed, map.tangentRejectedEdges);
  hash_combine_u64(seed, map.indexedLookupCount);
  return seed;
}

} // namespace directional::pipeline

namespace directional::pipeline {

void hash_trace_segment(std::uint64_t &seed,
                               const geometry::SurfaceTraceSegment &segment) {
  hash_combine_i64(seed, segment.face);
  hash_row_vector(seed, segment.startBarycentric);
  hash_row_vector(seed, segment.endBarycentric);
  hash_combine_i64(seed, segment.family);
  hash_combine_i64(seed, segment.sign);
  hash_combine_i64(seed, segment.entryEdge);
  hash_combine_i64(seed, segment.exitEdge);
  hash_combine_i64(seed, segment.matching);
  hash_combine_double(seed, segment.matchingEffort);
  hash_combine_i64(seed, segment.sourceChart.has_value() ? 1 : 0);
  if (segment.sourceChart.has_value()) {
    hash_semantic_id(seed, segment.sourceChart.value());
  }
  hash_canonical_route(seed, segment.entryRoute);
  hash_optional_semantic_id(seed, segment.railId);
  hash_combine_i64(seed, segment.curveId);
  hash_combine_i64(seed, segment.railIntervalIndex);
  hash_combine_i64(seed, segment.railSideSign);
  hash_combine_double(seed, segment.railT0);
  hash_combine_double(seed, segment.railT1);
}

} // namespace directional::pipeline

namespace directional::pipeline {

void hash_trace_point(std::uint64_t &seed,
                             const geometry::SurfaceTracePoint &point) {
  hash_combine_i64(seed, point.face);
  hash_row_vector(seed, point.barycentric);
}

} // namespace directional::pipeline

namespace directional::pipeline {

std::uint64_t hash_trace_network(
    const geometry::SurfaceCellNetwork &network) {
  std::uint64_t seed = structural_hash_seed("tracing");
  hash_vector(seed, network.reliefRootVertices);
  hash_combine_i64(seed, network.reliefRegionLabels.size());
  for (Eigen::Index index = 0; index < network.reliefRegionLabels.size(); ++index) {
    hash_combine_i64(seed, network.reliefRegionLabels(index));
  }
  hash_combine_u64(seed, network.reliefBarrierEdges.size());
  for (const authority::SourceEdgeTopologyKey &barrier : network.reliefBarrierEdges) {
    hash_combine_i64(seed, barrier.first().index());
    hash_combine_i64(seed, barrier.second().index());
  }
  hash_combine_u64(seed, network.authoritativeRails.size());
  for (const geometry::SurfaceCellRail &rail : network.authoritativeRails) {
    hash_semantic_id(seed, rail.id);
    hash_combine_i64(seed, static_cast<int>(rail.kind));
    hash_combine_i64(seed, rail.curveId);
    hash_combine_i64(seed, rail.component);
    hash_combine_i64(seed, rail.closed ? 1 : 0);
    hash_vector(seed, rail.sourceVertices);
    hash_combine_u64(seed, rail.sourceEdges.size());
    for (const authority::SourceEdgeTopologyKey &edge : rail.sourceEdges) {
      hash_combine_i64(seed, edge.first().index());
      hash_combine_i64(seed, edge.second().index());
    }
    hash_combine_u64(seed, rail.samples.size());
    for (const geometry::SurfaceCellRailSample &sample : rail.samples) {
      hash_combine_i64(seed, sample.sourceFace);
      hash_combine_i64(seed, sample.sourceEdge);
      hash_combine_double(seed, sample.parameter);
      hash_combine_double(seed, sample.railParameter);
      hash_row_vector(seed, sample.barycentric);
      hash_row_vector(seed, sample.position);
    }
  }
  hash_combine_i64(
      seed, static_cast<int>(network.phaseFront.disposition()));
  if (const auto *failure = network.phaseFront.rejection()) {
    hash_combine_i64(seed, static_cast<int>(failure->reason));
    hash_combine_i64(seed, failure->cell);
    hash_combine_i64(seed, failure->side);
    hash_combine_i64(seed, failure->face);
    hash_combine_i64(seed, failure->targetFace);
    hash_combine_i64(seed, failure->sourceVertex);
    hash_combine_i64(seed, failure->sourceEdge);
    hash_combine_i64(seed, failure->secondarySourceEdge);
  }
  if (const auto *phaseFront = network.phaseFront.produced_product()) {
    // Source-face rows are representation locators and never participate in
    // semantic hashes. The region product is already ordered canonically by
    // row-independent source-face topology.
    hash_combine_u64(seed, phaseFront->sourceTopologyRegions().regions().size());
    for (const auto &region : phaseFront->sourceTopologyRegions().regions()) {
      hash_semantic_id(seed, region.id());
      hash_semantic_id(seed, region.component());
      hash_combine_i64(seed, region.euler_characteristic());
      hash_combine_i64(seed, region.boundary_loop_count());
      hash_combine_u64(seed, geometry::surface_topology_region_hash(region));
      hash_vector(seed, region.boundary_edges());
      hash_vector(seed, region.isolation_seams());
      for (const geometry::SourceRegionFaceAuthority &face : region.faces()) {
        hash_source_face_topology_key(seed, face.topology);
        hash_semantic_id(seed, face.sheet);
      }
    }
    hash_combine_i64(seed, phaseFront->gridU());
    hash_combine_i64(seed, phaseFront->gridV());
    hash_combine_i64(seed,
                     phaseFront->conformityPlanReceipt().has_value() ? 1 : 0);
    if (phaseFront->conformityPlanReceipt().has_value()) {
      const auto &receipt = *phaseFront->conformityPlanReceipt();
      hash_combine_u64(seed, receipt.topologyPlanDigest);
      hash_combine_u64(seed, receipt.baselinePlanDigest);
      hash_combine_u64(seed, receipt.scheduleEntryCount);
    }
    hash_combine_u64(seed, phaseFront->hardFeatureEdges().size());
    for (const authority::SourceEdgeTopologyKey &edge :
         phaseFront->hardFeatureEdges()) {
      hash_source_edge_topology_key(seed, edge);
    }
    hash_combine_u64(seed, phaseFront->hardRailFieldTransitions().size());
    for (const auto &transition : phaseFront->hardRailFieldTransitions()) {
      hash_source_edge_topology_key(seed, transition.edge);
      hash_source_face_topology_key(seed, transition.firstFace);
      hash_source_face_topology_key(seed, transition.secondFace);
      hash_combine_i64(seed, transition.firstToSecond.value());
    }
    hash_combine_u64(seed, phaseFront->hardRailRouteCertificates().size());
    for (const auto &certificate : phaseFront->hardRailRouteCertificates()) {
      hash_combine_i64(seed, certificate.firstFrontEdge);
      hash_combine_i64(seed, certificate.secondFrontEdge);
      hash_semantic_id(seed, certificate.rail);
      for (const auto &endpoint : certificate.endpoints) {
        hash_source_face_topology_key(seed, endpoint.firstAttachment);
        hash_source_face_topology_key(seed, endpoint.secondAttachment);
        const auto &carrier = endpoint.terminalCarrier;
        hash_source_edge_topology_key(seed, carrier.edge);
        hash_source_face_topology_key(seed, carrier.firstFace);
        hash_source_face_topology_key(seed, carrier.secondFace);
        hash_combine_i64(seed, carrier.firstToSecond.value());
        hash_combine_i64(seed, endpoint.terminalVertex.has_value() ?
            static_cast<std::int64_t>(endpoint.terminalVertex->index()) : -1);
        if (endpoint.railVertex) {
          hash_combine_u64(seed, 0x5241494c56455254ULL); // RAILVERT
          hash_combine_i64(seed,
              static_cast<std::int64_t>(endpoint.railVertex->index()));
        }
        for (const auto &path : endpoint.contactPaths) {
          hash_combine_u64(seed, path.size());
          for (const auto &step : path) {
            hash_source_edge_topology_key(seed, step.edge);
            hash_source_face_topology_key(seed, step.firstFace);
            hash_source_face_topology_key(seed, step.secondFace);
            hash_combine_i64(seed, step.firstToSecond.value());
          }
        }
      }
      hash_combine_u64(seed, certificate.junctions.size());
      for (const auto &junction : certificate.junctions) {
        hash_semantic_id(seed, junction.junction);
        for (const auto &path : junction.sectorPaths) {
          hash_combine_u64(seed, path.size());
          for (const auto &step : path) {
            hash_source_edge_topology_key(seed, step.edge);
            hash_source_face_topology_key(seed, step.firstFace);
            hash_source_face_topology_key(seed, step.secondFace);
            hash_combine_i64(seed, step.firstToSecond.value());
          }
        }
      }
    }
    hash_combine_u64(seed, phaseFront->sourceFaceBranchRotations().size());
    if (!phaseFront->sourceFaceBranchRotations().empty()) {
      for (const auto &region : phaseFront->sourceTopologyRegions().regions()) {
        for (const geometry::SourceRegionFaceAuthority &face : region.faces()) {
          const auto row =
              phaseFront->sourceTopologyRegions().row_for_topology(face.topology);
          if (row.has_value() &&
              row->index() < phaseFront->sourceFaceBranchRotations().size()) {
            hash_source_face_topology_key(seed, face.topology);
            hash_combine_i64(
                seed, phaseFront->sourceFaceBranchRotations()[static_cast<std::size_t>(
                          row->index())]);
          }
        }
      }
    }
    hash_combine_u64(
        seed, phaseFront->isolationSeamTransportCertificates().size());
    for (const auto &certificate :
         phaseFront->isolationSeamTransportCertificates()) {
      hash_semantic_id(seed, certificate.region());
      hash_source_edge_topology_key(seed, certificate.seam());
      hash_semantic_id(seed, certificate.transition());
      hash_source_face_topology_key(seed, certificate.firstFace());
      hash_source_face_topology_key(seed, certificate.secondFace());
      hash_semantic_id(seed, certificate.firstSheet());
      hash_semantic_id(seed, certificate.secondSheet());
      hash_combine_i64(seed, certificate.forward().value());
      hash_combine_i64(seed, certificate.reverse().value());
      hash_combine_u64(
          seed, geometry::surface_cell_tracing_detail::
                    isolation_seam_transport_certificate_hash(certificate));
    }
    hash_combine_u64(seed, phaseFront->periodicHolonomies().size());
    for (const auto &relation : phaseFront->periodicHolonomies()) {
      hash_semantic_id(seed, relation.sourceTopologyRegion());
      hash_grid_automorphism(seed, relation.action());
      hash_canonical_route(seed, relation.route());
      hash_canonical_route(seed, relation.cutRoute());
    }
    if (!phaseFront->boundedDiskBoundaryPhases().empty()) {
      hash_combine_u64(seed, phaseFront->boundedDiskBoundaryPhases().size());
    }
    for (const auto &phase : phaseFront->boundedDiskBoundaryPhases()) {
      hash_semantic_id(seed, phase.sourceTopologyRegion);
      hash_combine_i64(seed, phase.chartUBranch);
      hash_combine_i64(seed, phase.signedQuarterTurnSum);
      hash_combine_double(seed, phase.totalIntrinsicLength);
      hash_combine_i64(seed, phase.rectangular ? 1 : 0);
      hash_combine_i64(seed, phase.polygonClosed ? 1 : 0);
      hash_combine_i64(seed, phase.chartConstructed ? 1 : 0);
      hash_combine_u64(seed, phase.structuralHash);
      hash_combine_u64(seed, phase.runs.size());
      for (const auto &run : phase.runs) {
        hash_combine_i64(seed, run.branch);
        hash_combine_i64(seed, run.family);
        hash_combine_i64(seed, run.sign);
        hash_combine_i64(seed, run.signedQuarterTurnToNext);
        hash_combine_double(seed, run.cumulativeIntrinsicLength);
        hash_combine_double(seed, run.intrinsicLength);
        hash_combine_double(seed, run.chartStart.x());
        hash_combine_double(seed, run.chartStart.y());
        hash_combine_double(seed, run.chartEnd.x());
        hash_combine_double(seed, run.chartEnd.y());
        hash_vector(seed, run.sourceEdgeTopology);
        hash_combine_u64(seed, run.edgeAuthority.size());
        for (const auto &authority : run.edgeAuthority) {
          hash_combine_i64(seed, authority.sourceBoundary ? 1 : 0);
          hash_combine_i64(seed, authority.hardFeature ? 1 : 0);
          hash_combine_i64(seed, authority.sourceSheet ? 1 : 0);
        }
      }
    }
    const auto hash_lattice_state = [&](
        const geometry::LocalLatticeState &state) {
      hash_combine_double(seed, state.phase.x());
      hash_combine_double(seed, state.phase.y());
      hash_combine_i64(seed, state.latticeCoordinate.x);
      hash_combine_i64(seed, state.latticeCoordinate.y);
      hash_combine_i64(seed, state.branchRotation);
      hash_combine_i64(seed, state.scaleLevel);
      hash_combine_i64(seed, state.sourceChart.has_value() ? 1 : 0);
      if (state.sourceChart.has_value()) {
        hash_combine_i64(
            seed, static_cast<std::int64_t>(
                      (
                          state.sourceChart.value()).index()));
      }
    };
    const auto hash_periodic_relation_endpoint_state = [&](
        const geometry::SurfacePeriodicRelationEndpointState &state) {
      hash_combine_i64(seed, state.latticeCoordinate.x);
      hash_combine_i64(seed, state.latticeCoordinate.y);
      hash_combine_i64(seed, static_cast<int>(state.branchRotation.value()));
      hash_combine_i64(seed, state.scaleLevel);
      hash_semantic_id(seed, state.sourceChart);
      hash_semantic_id(seed, state.branchAuthority.localFace);
      hash_combine_i64(
          seed, static_cast<int>(
                    state.branchAuthority.localFaceBranchRotation.value()));
      hash_semantic_id(seed, state.branchAuthority.occurrenceCarrierFace);
      hash_combine_i64(
          seed, static_cast<int>(state.branchAuthority
                                     .occurrenceCarrierFaceBranchRotation
                                     .value()));
      hash_semantic_id(seed, state.boundaryOccurrence.region);
      hash_combine_u64(
          seed, state.boundaryOccurrence.canonicalBoundaryOccurrenceOrdinal);
      hash_combine_i64(seed, static_cast<int>(state.occurrenceOrientation));
      hash_combine_i64(seed, static_cast<int>(state.relationRotation.value()));
    };
    hash_combine_u64(seed, phaseFront->edges().size());
    for (const geometry::SurfaceFrontEdge &edge : phaseFront->edges()) {
      hash_trace_point(seed, edge.from);
      hash_trace_point(seed, edge.to);
      hash_combine_i64(seed, edge.family);
      hash_combine_i64(seed, edge.advanceSign);
      hash_lattice_state(edge.fromLattice);
      hash_lattice_state(edge.toLattice);
      hash_semantic_id(seed, edge.filledCell);
      hash_combine_i64(seed, edge.filledSide);
      hash_combine_i64(seed, edge.oppositeEdge);
      hash_combine_i64(seed, edge.unfilledSide);
      hash_combine_i64(seed, edge.exterior ? 1 : 0);
      hash_semantic_id(seed, edge.sourceTopologyRegion);
      hash_combine_i64(seed, static_cast<int>(edge.boundaryKind));
      hash_combine_i64(seed, edge.periodicRelation.has_value() ? 1 : 0);
      if (edge.periodicRelation.has_value()) {
        hash_semantic_id(seed, edge.periodicRelation.value());
      }
      hash_optional_semantic_id(seed, edge.railId);
      hash_combine_i64(seed, edge.sharedBoundaryInterval.has_value() ? 1 : 0);
      if (edge.sharedBoundaryInterval.has_value()) {
        const auto &interval = *edge.sharedBoundaryInterval;
        hash_semantic_id(seed, interval.span);
        hash_combine_string(seed, interval.firstOrdinal.numerator_string());
        hash_combine_string(seed, interval.firstOrdinal.denominator_string());
        hash_combine_string(seed, interval.secondOrdinal.numerator_string());
        hash_combine_string(seed, interval.secondOrdinal.denominator_string());
        hash_combine_i64(seed, static_cast<int>(interval.orientation));
      }
      hash_combine_i64(seed, edge.periodicFromLattice.has_value() ? 1 : 0);
      if (edge.periodicFromLattice.has_value()) {
        hash_periodic_relation_endpoint_state(*edge.periodicFromLattice);
      }
      hash_combine_i64(seed, edge.periodicToLattice.has_value() ? 1 : 0);
      if (edge.periodicToLattice.has_value()) {
        hash_periodic_relation_endpoint_state(*edge.periodicToLattice);
      }
      hash_canonical_route(seed, edge.route);
    }
    hash_combine_u64(seed, phaseFront->events().size());
    for (const geometry::SurfaceFrontEvent &event : phaseFront->events()) {
      hash_combine_i64(seed, static_cast<int>(event.kind));
      hash_combine_i64(seed, event.firstEdge);
      hash_combine_i64(seed, event.secondEdge);
    }
    hash_combine_u64(seed, phaseFront->cells().size());
    for (const geometry::SurfacePhaseFrontCell &cell : phaseFront->cells()) {
      hash_semantic_id(seed, cell.id);
      hash_semantic_id(seed, cell.sourceTopologyRegion);
      hash_combine_i64(seed, cell.orientationValidated ? 1 : 0);
      for (const geometry::SurfaceTracePoint &corner : cell.corners) {
        hash_trace_point(seed, corner);
      }
      for (const geometry::LocalLatticeState &state : cell.lattice) {
        hash_lattice_state(state);
      }
      for (const auto &path : cell.boundaryPaths) {
        hash_combine_u64(seed, path.size());
        for (const geometry::SurfaceTraceSegment &segment : path) {
          hash_trace_segment(seed, segment);
        }
      }
    }
  }
  hash_combine_u64(seed, network.seeds.size());
  for (const geometry::SurfaceTraceSeed &traceSeed : network.seeds) {
    hash_combine_i64(seed, traceSeed.id);
    hash_trace_point(seed, traceSeed.point);
    hash_combine_i64(seed, static_cast<int>(traceSeed.provenance));
    hash_combine_i64(seed, traceSeed.sourceId);
    hash_optional_semantic_id(seed, traceSeed.hardRailId);
  }
  hash_combine_u64(seed, network.traces.size());
  for (const geometry::SurfaceTraceResult &trace : network.traces) {
    hash_combine_u64(seed, trace.segments.size());
    for (const geometry::SurfaceTraceSegment &segment : trace.segments) {
      hash_trace_segment(seed, segment);
    }
    hash_combine_i64(seed, static_cast<int>(trace.termination));
    hash_combine_double(seed, trace.length);
  }
  hash_combine_u64(seed, network.singularSeparatrices.size());
  for (const geometry::SurfaceSingularitySeparatrix &separatrix :
       network.singularSeparatrices) {
    hash_combine_i64(seed, separatrix.sourceVertex);
    hash_combine_i64(seed, separatrix.singularityIndexNumerator);
    hash_combine_i64(seed, separatrix.expectedValence);
    hash_combine_i64(seed, separatrix.branch);
    hash_combine_i64(seed, separatrix.initialFace);
    hash_combine_i64(seed, separatrix.family);
    hash_combine_i64(seed, separatrix.sign);
    hash_combine_double(seed, separatrix.oneRingAngle);
    hash_combine_u64(seed, separatrix.trace.segments.size());
    for (const geometry::SurfaceTraceSegment &segment :
         separatrix.trace.segments) {
      hash_trace_segment(seed, segment);
    }
    hash_combine_i64(seed,
                     static_cast<int>(separatrix.trace.termination));
    hash_combine_double(seed, separatrix.trace.length);
  }
  hash_combine_i64(seed, network.singularSeparatrixStats.singularityCount);
  hash_combine_i64(seed, network.singularSeparatrixStats.expectedBranches);
  hash_combine_i64(seed, network.singularSeparatrixStats.enumeratedBranches);
  hash_combine_i64(seed, network.singularSeparatrixStats.nonemptyBranches);
  hash_combine_i64(seed,
                   network.singularSeparatrixStats.reconciledSingularities);
  hash_combine_i64(seed,
                   network.singularSeparatrixStats.incompleteSingularities);
  hash_combine_i64(seed, network.singularSeparatrixStats.invalidIndexCount);
  hash_combine_i64(seed,
                   network.singularSeparatrixStats.metadataValid ? 1 : 0);
  hash_combine_u64(seed, network.proposals.size());
  for (const geometry::SurfaceCellProposal &proposal : network.proposals) {
    hash_combine_i64(seed, proposal.seedId);
    hash_combine_i64(seed, proposal.accepted ? 1 : 0);
    hash_combine_i64(seed, static_cast<int>(proposal.rejection));
    hash_combine_double(seed, proposal.closureError);
    for (const geometry::SurfaceTracePoint &corner : proposal.corners) {
      hash_trace_point(seed, corner);
    }
    hash_combine_u64(seed, proposal.sides.size());
    for (const geometry::SurfaceTraceSegment &side : proposal.sides) {
      hash_trace_segment(seed, side);
    }
    hash_combine_u64(seed, proposal.boundaryPaths.size());
    for (const auto &path : proposal.boundaryPaths) {
      hash_combine_u64(seed, path.size());
      for (const geometry::SurfaceTraceSegment &segment : path) {
        hash_trace_segment(seed, segment);
      }
    }
  }
  hash_combine_i64(seed, network.stats.attempted);
  hash_combine_i64(seed, network.stats.accepted);
  hash_combine_i64(seed, network.stats.rejectedClosure);
  hash_combine_i64(seed, network.stats.rejectedBarrier);
  hash_combine_i64(seed, network.stats.rejectedDegenerate);
  hash_combine_i64(seed, network.stats.rejectedSourceSheet);
  hash_combine_i64(seed, network.stats.rejectedFieldMetadata);
  hash_combine_i64(seed, network.stats.rejectedSelfIntersection);
  hash_combine_i64(seed, network.stats.rejectedInverted);
  hash_combine_i64(seed, network.stats.rejectedDuplicateCorner);
  hash_combine_i64(seed, network.stats.rejectedOutOfSize);
  hash_combine_i64(seed, network.stats.rejectedHardRailCrossing);
  return seed;
}

} // namespace directional::pipeline

namespace directional::pipeline {

std::uint64_t hash_sparse_network(
    const geometry::FlowRepSparseNetwork &network) {
  std::uint64_t seed = structural_hash_seed("strands");
  hash_combine_i64(seed, network.selectionSucceeded ? 1 : 0);
  hash_combine_i64(seed, static_cast<int>(network.failureCode));
  hash_vector(seed, network.retainedArcIds);
  hash_vector(seed, network.removedArcIds);
  for (const geometry::FlowRepEndpointTag tag : network.endpointTags) {
    hash_combine_i64(seed, static_cast<int>(tag));
  }
  for (const geometry::FlowRepCycleEvaluation &cycle : network.cycleEvaluations) {
    hash_combine_i64(seed, cycle.descriptive ? 1 : 0);
    hash_combine_i64(seed, cycle.quadrangulable ? 1 : 0);
    hash_combine_double(seed, cycle.normalP90);
    hash_combine_double(seed, cycle.surfaceP95);
    hash_combine_double(seed, cycle.sizePenalty);
    hash_combine_double(seed, cycle.quadPenalty);
    hash_combine_double(seed, cycle.energy);
    hash_combine_i64(seed, static_cast<int>(cycle.patchClass));
  }
  hash_combine_i64(seed, network.mandatoryRails);
  hash_combine_i64(seed, network.retainedMandatoryRails);
  hash_combine_i64(seed, network.acceptedTransactions);
  hash_combine_i64(seed, network.attemptedStrandTransactions);
  hash_combine_i64(seed, network.rejectedStrandTransactions);
  hash_combine_i64(seed, network.retainedFlowlines);
  hash_combine_i64(seed, network.removedFlowlines);
  hash_combine_i64(seed, network.cycleRebuilds);
  hash_combine_i64(seed, network.coverageSampleCount);
  hash_combine_i64(seed, network.cycleEvidenceCount);
  hash_combine_i64(seed, network.coverageEvidenceUsed ? 1 : 0);
  hash_combine_i64(seed, network.cycleEvidenceUsed ? 1 : 0);
  hash_combine_double(seed, network.denseCoverageMax);
  hash_combine_double(seed, network.sparseCoverageMax);
  return seed;
}

} // namespace directional::pipeline

namespace directional::pipeline {

std::uint64_t hash_flow_rep_selection_input_components(
    const std::vector<geometry::FlowRepArc> &arcs,
    const std::vector<geometry::FlowRepCoverageSample> &coverageSamples,
    const std::vector<geometry::FlowRepCycleInput> &cycles) {
  std::uint64_t seed = structural_hash_seed("flow-rep-selection-input");
  hash_combine_u64(seed, arcs.size());
  for (const geometry::FlowRepArc &arc : arcs) {
    hash_combine_i64(seed, arc.id);
    hash_row_vector(seed, arc.start);
    hash_row_vector(seed, arc.end);
    hash_combine_i64(seed, arc.sourceFace);
    hash_row_vector(seed, arc.startBarycentric);
    hash_row_vector(seed, arc.endBarycentric);
    hash_combine_i64(seed, arc.startIntrinsicEndpointKeyValid ? 1 : 0);
    hash_combine_i64(seed, arc.endIntrinsicEndpointKeyValid ? 1 : 0);
    hash_combine_u64(seed, arc.startIntrinsicEndpointKey);
    hash_combine_u64(seed, arc.endIntrinsicEndpointKey);
    hash_optional_semantic_id(seed, arc.sourceTopologyRegion);
    hash_optional_semantic_id(seed, arc.sourceIsolationSheet);
    hash_combine_i64(seed, arc.family);
    hash_combine_i64(seed, arc.featureClass);
    hash_combine_i64(seed, arc.mandatoryRail ? 1 : 0);
    hash_combine_i64(seed, arc.boundaryRail ? 1 : 0);
    hash_combine_i64(seed, arc.hardFeatureRail ? 1 : 0);
    hash_combine_i64(seed, arc.strandProvenance);
    hash_combine_i64(seed, arc.featureProvenance);
    hash_optional_semantic_id(seed, arc.railId);
    hash_combine_i64(seed, arc.curveId);
    hash_combine_double(seed, arc.railT0);
    hash_combine_double(seed, arc.railT1);
    hash_combine_i64(seed, arc.layoutSupport ? 1 : 0);
    hash_combine_i64(seed, arc.singularitySupport ? 1 : 0);
    hash_combine_double(seed, arc.dominance);
    hash_combine_double(seed, arc.alignmentCost);
    hash_combine_i64(seed, arc.sameStrandHint);
    hash_combine_i64(seed, arc.initiallyActive ? 1 : 0);
    hash_combine_i64(seed, arc.proposalId);
    hash_combine_i64(seed, arc.proposalSeedId);
    hash_combine_i64(seed, arc.proposalSide);
    hash_combine_i64(seed, arc.proposalBoundarySegment);
    hash_combine_i64(seed, arc.layoutSupport ? 1 : 0);
    hash_combine_i64(seed, arc.supportTraceId);
    hash_combine_i64(seed, arc.supportSeedId);
    hash_combine_i64(seed, arc.supportSegment);
    hash_combine_i64(seed, arc.startEmbeddedAnchor ? 1 : 0);
    hash_combine_i64(seed, arc.endEmbeddedAnchor ? 1 : 0);
    hash_combine_i64(seed, arc.singularitySupport ? 1 : 0);
    hash_vector(seed, arc.substitutions);
  }
  hash_combine_u64(seed, coverageSamples.size());
  for (const geometry::FlowRepCoverageSample &sample : coverageSamples) {
    hash_row_vector(seed, sample.position);
    hash_combine_i64(seed, sample.sourceFace);
    hash_row_vector(seed, sample.barycentric);
    hash_optional_semantic_id(seed, sample.sourceTopologyRegion);
    hash_optional_semantic_id(seed, sample.sourceIsolationSheet);
    hash_combine_double(seed, sample.targetSize);
    hash_combine_i64(seed, sample.sourceArcId);
  }
  hash_combine_u64(seed, cycles.size());
  for (const geometry::FlowRepCycleInput &cycle : cycles) {
    hash_combine_i64(seed, cycle.id);
    hash_combine_i64(seed, cycle.proposalId);
    hash_combine_u64(seed, cycle.sideArcIds.size());
    for (const std::vector<int> &side : cycle.sideArcIds) {
      hash_vector(seed, side);
    }
    hash_vector(seed, cycle.boundaryArcIds);
    hash_vector(seed, cycle.sideCounts);
    hash_combine_u64(seed, cycle.normals.size());
    for (const Eigen::RowVector3d &normal : cycle.normals) {
      hash_row_vector(seed, normal);
    }
    for (const Eigen::RowVector3d &normal : cycle.boundaryNormalA) {
      hash_row_vector(seed, normal);
    }
    for (const Eigen::RowVector3d &normal : cycle.boundaryNormalB) {
      hash_row_vector(seed, normal);
    }
    hash_combine_u64(seed, cycle.distanceA.size());
    for (const double value : cycle.distanceA) {
      hash_combine_double(seed, value);
    }
    hash_combine_u64(seed, cycle.distanceB.size());
    for (const double value : cycle.distanceB) {
      hash_combine_double(seed, value);
    }
    hash_combine_u64(seed, cycle.surfaceDistances.size());
    for (const double value : cycle.surfaceDistances) {
      hash_combine_double(seed, value);
    }
    hash_combine_double(seed, cycle.targetSize);
    hash_combine_double(seed, cycle.normalThresholdRadians);
    hash_combine_i64(seed, cycle.diskTopology ? 1 : 0);
    hash_combine_i64(seed, cycle.forbiddenTurn ? 1 : 0);
    hash_combine_i64(seed, cycle.unresolvedHardFeatureCrossing ? 1 : 0);
    hash_combine_i64(seed, cycle.impossibleSideCounts ? 1 : 0);
  }
  return seed;
}

std::uint64_t hash_flow_rep_selection_input(
    const geometry::FlowRepSelectionInput &input) {
  return hash_flow_rep_selection_input_components(
      input.arcs, input.coverageSamples, input.cycles);
}

} // namespace directional::pipeline

namespace directional::pipeline {

std::uint64_t hash_arrangement_arcs(
    const std::vector<geometry::SurfaceArrangementArc> &arcs) {
  std::uint64_t seed = structural_hash_seed("embedded-network");
  hash_combine_u64(seed, arcs.size());
  for (const geometry::SurfaceArrangementArc &arc : arcs) {
    hash_combine_i64(seed, arc.id);
    hash_combine_i64(seed, arc.sourceFace);
    hash_row_vector(seed, arc.startBarycentric);
    hash_row_vector(seed, arc.endBarycentric);
    hash_combine_i64(seed, arc.family);
    hash_combine_i64(seed, arc.strand);
    hash_combine_i64(seed, arc.featureClass);
    hash_combine_i64(seed, arc.hardFeature ? 1 : 0);
    hash_combine_i64(seed, arc.provenance);
    hash_optional_semantic_id(seed, arc.railId);
    hash_combine_i64(seed, arc.curveId);
    hash_optional_semantic_id(seed, arc.sourceTopologyRegion);
    hash_optional_source_projection_chart(seed, arc.sourceChart);
    hash_combine_i64(seed, arc.proposalId);
    hash_combine_i64(seed, arc.proposalSeedId);
    hash_combine_i64(seed, arc.proposalSide);
    hash_combine_i64(seed, arc.proposalBoundarySegment);
    hash_combine_double(seed, arc.railT0);
    hash_combine_double(seed, arc.railT1);
  }
  return seed;
}

} // namespace directional::pipeline

namespace directional::pipeline {

std::uint64_t hash_surface_complex(
    const geometry::SurfaceCellComplex &complex) {
  std::uint64_t seed = structural_hash_seed("arrangement");
  for (const geometry::SurfaceArrangementNode &node : complex.nodes) {
    hash_combine_i64(seed, node.id);
    hash_combine_i64(seed, node.sourceFace);
    hash_combine_i64(seed, node.hardBarrierCrossing ? 1 : 0);
    hash_row_vector(seed, node.barycentric);
    hash_combine_i64(seed, static_cast<int>(node.occurrences.size()));
    for (const geometry::SurfaceArrangementNodeOccurrence &occurrence :
         node.occurrences) {
      hash_combine_i64(seed, occurrence.sourceFace);
      hash_row_vector(seed, occurrence.barycentric);
      hash_optional_semantic_id(seed, occurrence.sourceTopologyRegion);
      hash_optional_source_projection_chart(seed, occurrence.sourceChart);
      hash_combine_i64(seed, occurrence.sourceArc);
      hash_combine_i64(seed, occurrence.provenance);
      hash_optional_semantic_id(seed, occurrence.railId);
      hash_combine_i64(seed, occurrence.curveId);
      hash_combine_double(seed, occurrence.sourceT0);
      hash_combine_double(seed, occurrence.sourceT1);
      hash_combine_double(seed, occurrence.railT0);
      hash_combine_double(seed, occurrence.railT1);
    }
    hash_combine_i64(seed, node.sourceEdge);
    hash_combine_double(seed, node.sourceEdgeParameter);
  }
  for (const geometry::SurfaceArrangementHalfedge &halfedge : complex.halfedges) {
    hash_combine_i64(seed, halfedge.id);
    hash_combine_i64(seed, halfedge.twin);
    hash_combine_i64(seed, halfedge.next);
    hash_combine_i64(seed, halfedge.from);
    hash_combine_i64(seed, halfedge.to);
    hash_combine_i64(seed, halfedge.sourceArc);
    hash_combine_i64(seed, halfedge.family);
    hash_combine_i64(seed, halfedge.strand);
    hash_combine_i64(seed, halfedge.featureClass);
    hash_combine_i64(seed, halfedge.sourceFace);
    hash_combine_double(seed, halfedge.sourceT0);
    hash_combine_double(seed, halfedge.sourceT1);
    hash_combine_i64(seed, halfedge.hardFeature ? 1 : 0);
    hash_combine_i64(seed, halfedge.layoutSupport ? 1 : 0);
    hash_combine_i64(seed, halfedge.singularitySupport ? 1 : 0);
    hash_optional_semantic_id(seed, halfedge.railId);
    hash_combine_i64(seed, halfedge.curveId);
    hash_optional_semantic_id(seed, halfedge.sourceTopologyRegion);
    hash_optional_source_projection_chart(seed, halfedge.sourceChart);
    hash_combine_i64(seed, halfedge.proposalId);
    hash_combine_i64(seed, halfedge.proposalSeedId);
    hash_combine_i64(seed, halfedge.proposalSide);
    hash_combine_i64(seed, halfedge.proposalBoundarySegment);
    hash_combine_double(seed, halfedge.railT0);
    hash_combine_double(seed, halfedge.railT1);
    hash_combine_i64(seed, halfedge.cell);
  }
  for (const geometry::SurfaceArrangementCell &cell : complex.cells) {
    hash_combine_i64(seed, cell.id);
    hash_combine_i64(seed, cell.sourceFace);
    hash_optional_semantic_id(seed, cell.sourceTopologyRegion);
    hash_combine_u64(seed, cell.sourceCharts.size());
    for (const auto &chart : cell.sourceCharts) {
      hash_source_projection_chart(seed, chart);
    }
    hash_vector(seed, cell.sourceFaces);
    hash_vector(seed, cell.halfedges);
    hash_vector(seed, cell.boundaryCycleOffsets);
    hash_vector(seed, cell.sourceBoundaryLoopIds);
    hash_vector(seed, cell.sideFamilies);
    hash_vector(seed, cell.sideEdgeCounts);
    hash_combine_double(seed, cell.signedArea);
    hash_combine_double(seed, cell.area);
    hash_combine_i64(seed, cell.boundaryCycle ? 1 : 0);
    hash_combine_i64(seed, cell.closed ? 1 : 0);
    hash_combine_i64(seed, cell.disk ? 1 : 0);
    hash_combine_i64(seed, cell.boundaryComponentCount);
    hash_combine_i64(seed, cell.eulerCharacteristic);
    hash_combine_i64(seed, cell.sourceBoundarySide);
    hash_combine_i64(seed, cell.quadReady ? 1 : 0);
    hash_combine_i64(seed, static_cast<int>(cell.cellClass));
    hash_combine_i64(seed, static_cast<int>(cell.rejectReason));
  }
  hash_combine_i64(seed, complex.diagnostics.plantedIntersections);
  hash_combine_i64(seed, complex.diagnostics.uniqueIntersections);
  hash_combine_i64(seed, complex.diagnostics.unsplitCrossings);
  hash_combine_i64(seed, complex.diagnostics.geometricTJunctions);
  hash_combine_i64(seed, complex.diagnostics.incompleteArcChains);
  hash_combine_i64(seed, complex.diagnostics.hardBarrierCrossings);
  hash_combine_i64(seed, complex.diagnostics.eulerCharacteristic);
  hash_combine_i64(seed, complex.diagnostics.sourceEulerCharacteristic);
  hash_combine_i64(seed, complex.diagnostics.connectedComponentCount);
  hash_combine_i64(seed, complex.diagnostics.sourceConnectedComponentCount);
  hash_combine_i64(seed, complex.diagnostics.boundaryLoopCount);
  hash_combine_i64(seed, complex.diagnostics.sourceBoundaryLoopCount);
  hash_combine_i64(seed, complex.diagnostics.directedWedgeCount);
  hash_combine_i64(seed, complex.diagnostics.successorMissingCount);
  hash_combine_i64(seed, complex.diagnostics.successorAmbiguityCount);
  hash_combine_i64(
      seed, complex.diagnostics.predecessorMultiplicityFailureCount);
  hash_combine_i64(seed, complex.diagnostics.repeatedNodeCycleCount);
  hash_combine_i64(seed, complex.diagnostics.repeatedEdgeCycleCount);
  hash_combine_i64(seed,
                   static_cast<int>(complex.diagnostics.incidenceFailure));
  hash_combine_i64(seed, complex.diagnostics.incidenceFailureNode);
  hash_combine_i64(seed, complex.diagnostics.incidenceFailureHalfedge);
  hash_combine_i64(seed, complex.diagnostics.incidenceFailureTwin);
  hash_combine_i64(seed, complex.diagnostics.incidenceFailureNext);
  hash_combine_i64(
      seed, static_cast<std::int64_t>(complex.diagnostics.directedIncidenceHash));
  hash_combine_i64(seed, complex.diagnostics.incidenceValid ? 1 : 0);
  hash_combine_i64(seed, complex.diagnostics.embeddingValid ? 1 : 0);
  hash_combine_i64(seed, complex.diagnostics.orientationValid ? 1 : 0);
  hash_combine_i64(seed, complex.diagnostics.cellsDiskValid ? 1 : 0);
  hash_combine_i64(seed, complex.diagnostics.boundaryLoopsValid ? 1 : 0);
  hash_combine_i64(seed, complex.diagnostics.eulerCharacteristicValid ? 1 : 0);
  hash_combine_i64(seed, complex.diagnostics.topologyValid ? 1 : 0);
  hash_combine_double(seed, complex.diagnostics.supportedArea);
  hash_combine_double(seed, complex.diagnostics.extractedArea);
  hash_combine_double(seed, complex.diagnostics.relativeAreaError);
  hash_combine_double(seed, complex.diagnostics.memoryRatioEstimate);
  return seed;
}

} // namespace directional::pipeline

namespace directional::pipeline {

std::uint64_t hash_completion_mesh(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &quads,
    const std::vector<geometry::SurfacePoint> &provenance) {
  std::uint64_t seed = structural_hash_seed("completion");
  hash_matrix(seed, vertices);
  hash_matrix(seed, quads);
  for (const geometry::SurfacePoint &point : provenance) {
    hash_surface_point(seed, point);
  }
  return seed;
}

} // namespace directional::pipeline

namespace directional::pipeline {

std::uint64_t hash_completion(const geometry::PureQuadMesh &mesh) {
  std::uint64_t seed = structural_hash_seed("completion");
  hash_combine_i64(seed, mesh.sourcePatch);
  hash_combine_u64(seed, mesh.domainIdentity.hash());
  hash_combine_i64(seed, mesh.domainIdentity.boundaryNodeCount);
  hash_combine_i64(seed, mesh.domainIdentity.boundaryHalfedgeCount);
  hash_combine_i64(seed, mesh.domainIdentity.sourceSupportCount);
  hash_vector(seed, mesh.vertices);
  hash_combine_u64(seed, mesh.boundaryNodeIdentities.size());
  for (const geometry::SurfaceCellCanonicalIdentity &identity :
       mesh.boundaryNodeIdentities) {
    hash_combine_u64(seed, identity.hash());
  }
  hash_matrix(seed, mesh.vertexPositions);
  hash_combine_u64(seed, mesh.quads.size());
  for (const std::vector<int> &quad : mesh.quads) {
    hash_vector(seed, quad);
  }
  for (const geometry::SurfacePoint &point : mesh.vertexProvenance) {
    hash_surface_point(seed, point);
  }
  hash_combine_u64(seed, mesh.vertexLineage.size());
  for (const geometry::PureQuadVertexLineage &lineage : mesh.vertexLineage) {
    hash_combine_i64(seed, lineage.outputVertex);
    hash_combine_i64(seed, lineage.sourcePatch);
    hash_combine_i64(seed, lineage.localVertex);
    hash_combine_i64(seed, static_cast<int>(lineage.stitchIdentity.kind));
    hash_combine_u64(seed, lineage.stitchIdentity.hash());
    hash_combine_i64(seed,
                     static_cast<int>(lineage.authoritativeIdentity.kind));
    hash_combine_u64(seed, lineage.authoritativeIdentity.hash());
    hash_vector(seed, lineage.sourceTopologyRegions);
    hash_vector(seed, lineage.sourceIsolationSheets);
    hash_source_support(seed, lineage.sourceSupport);
    hash_combine_i64(seed, lineage.quotientClass.has_value() ? 1 : 0);
    if (lineage.quotientClass.has_value()) {
      hash_semantic_id(seed, lineage.quotientClass.value());
    }
    hash_vector(seed, lineage.sourceOccurrences);
    hash_combine_u64(seed, lineage.sourceCharts.size());
    for (const auto &chart : lineage.sourceCharts) {
      hash_semantic_id(seed, chart.chart);
      hash_source_face_topology_key(seed, chart.face);
    }
    hash_combine_u64(seed, lineage.equivalences.size());
    for (const auto &equivalence : lineage.equivalences) {
      hash_combine_i64(seed, static_cast<int>(equivalence.kind));
      hash_combine_i64(seed, equivalence.firstFrontEdge);
      hash_combine_i64(seed, equivalence.secondFrontEdge);
      hash_combine_i64(seed, equivalence.periodicRelation.has_value() ? 1 : 0);
      if (equivalence.periodicRelation.has_value()) {
        hash_semantic_id(seed, equivalence.periodicRelation.value());
      }
      hash_optional_semantic_id(seed, equivalence.railId);
      hash_grid_automorphism(seed, equivalence.action);
      hash_canonical_route(seed, equivalence.route);
      hash_canonical_route(seed, equivalence.cutRoute);
      hash_vector(seed, equivalence.isolationSeams);
      hash_combine_u64(seed, equivalence.isolationTransitions.size());
      for (const auto &transition : equivalence.isolationTransitions) {
        hash_semantic_id(seed, transition.region);
        hash_source_edge_topology_key(seed, transition.seam);
        hash_semantic_id(seed, transition.fromSheet);
        hash_semantic_id(seed, transition.toSheet);
      }
    }
    hash_combine_u64(seed, lineage.selectedRelationPaths.size());
    for (const auto &certificate : lineage.selectedRelationPaths) {
      hash_source_support(seed, certificate.sourceSupport);
      hash_source_chart_component_identity(seed,
                                           certificate.startChartComponent);
      hash_source_chart_component_identity(seed, certificate.endChartComponent);
      hash_optional_source_projection_chart(seed, certificate.startChart);
      hash_optional_source_projection_chart(seed, certificate.endChart);
      hash_combine_u64(seed, certificate.orderedSteps.size());
      for (const auto &step : certificate.orderedSteps) {
        hash_combine_i64(seed, static_cast<int>(step.relationKind));
        hash_optional_semantic_id(seed, step.railId);
        hash_combine_i64(seed, step.periodicRelation.has_value() ? 1 : 0);
        if (step.periodicRelation.has_value()) {
          hash_semantic_id(seed, step.periodicRelation.value());
        }
        hash_combine_i64(seed, static_cast<int>(step.direction));
        hash_optional_source_projection_chart(seed, step.fromChart);
        hash_optional_source_projection_chart(seed, step.toChart);
        hash_source_chart_component_identity(seed, step.fromChartComponent);
        hash_source_chart_component_identity(seed, step.toChartComponent);
        hash_grid_automorphism(seed, step.appliedTransport);
      }
      hash_grid_automorphism(seed, certificate.composedTransport);
    }
  }
  // Mixed before a set region. Its high word is neither 0 nor all ones, so it
  // cannot equal the word that follows a record without a region: the next
  // record's sign-extended outputQuad or the boundary vertex count.
  constexpr std::uint64_t kFaceLineageRegionTag = 0x5245474E5155414CULL;
  hash_combine_u64(seed, mesh.quadLineage.size());
  for (const geometry::PureQuadFaceLineage &lineage : mesh.quadLineage) {
    hash_combine_i64(seed, lineage.outputQuad);
    hash_combine_i64(seed, lineage.sourcePatch);
    hash_combine_i64(seed, static_cast<int>(lineage.operation));
    hash_combine_i64(seed, lineage.operationLocalQuad);
    hash_combine_i64(seed, lineage.completionVariant);
    hash_combine_i64(seed, lineage.boundaryOnly ? 1 : 0);
    hash_combine_u64(seed, lineage.canonicalStitchCycleHash);
    hash_combine_u64(seed, lineage.canonicalAuthoritativeCycleHash);
    // Records without a region (every producer but region assembly) keep
    // their previous digest.
    if (lineage.region >= 0) {
      hash_combine_u64(seed, kFaceLineageRegionTag);
      hash_combine_i64(seed, lineage.region);
    }
  }
  hash_vector(seed, mesh.boundaryVertices);
  hash_combine_i64(seed, static_cast<int>(mesh.backend));
  hash_combine_i64(seed, mesh.usesCenterFan ? 1 : 0);
  return seed;
}

} // namespace directional::pipeline

namespace directional::pipeline {

void hash_vector(std::uint64_t &seed, const Eigen::VectorXi &values) {
  hash_combine_i64(seed, values.size());
  for (Eigen::Index index = 0; index < values.size(); ++index) {
    hash_combine_i64(seed, values(index));
  }
}

} // namespace directional::pipeline

namespace directional::pipeline {

std::uint64_t hash_relief_topology(
    const geometry::ReliefTopologyResult &topology) {
  std::uint64_t seed = structural_hash_seed("relief");
  hash_vector(seed, topology.relief);
  hash_vector(seed, topology.watershedLabels);
  hash_vector(seed, topology.watershedRoots);
  for (const geometry::ReliefCriticalPoint &point : topology.criticalPoints) {
    hash_combine_i64(seed, point.vertex);
    hash_combine_i64(seed, static_cast<int>(point.type));
    hash_combine_i64(seed, point.lowerComponents);
    hash_combine_i64(seed, point.upperComponents);
    hash_combine_i64(seed, point.multiplicity);
    hash_combine_i64(seed, point.retained ? 1 : 0);
  }
  for (const geometry::ReliefPersistencePair &pair : topology.persistencePairs) {
    hash_combine_i64(seed, pair.extremum);
    hash_combine_i64(seed, pair.saddle);
    hash_combine_i64(seed, pair.minimumPair ? 1 : 0);
    hash_combine_double(seed, pair.persistence);
    hash_combine_i64(seed, pair.canceled ? 1 : 0);
  }
  for (const geometry::ReliefBranch &branch : topology.branches) {
    hash_combine_i64(seed, branch.saddle);
    hash_combine_i64(seed, branch.extremum);
    hash_combine_i64(seed, branch.ascending ? 1 : 0);
    hash_vector(seed, branch.vertices);
  }
  return seed;
}

} // namespace directional::pipeline

namespace directional::pipeline {

std::string structural_hash_string(const std::uint64_t hash) {
  std::ostringstream out;
  out << std::hex << std::setw(16) << std::setfill('0') << hash;
  return out.str();
}

} // namespace directional::pipeline

namespace directional::pipeline {

SurfaceCellObjectIdentity make_surface_cell_identity(
    const std::string &type, const std::uint64_t hash,
    const std::size_t elementCount) {
  SurfaceCellObjectIdentity identity;
  identity.type = type;
  identity.structuralHash = hash;
  identity.elementCount = elementCount;
  return identity;
}

} // namespace directional::pipeline

namespace directional::pipeline {

std::string surface_cell_identity_label(
    const SurfaceCellObjectIdentity &identity) {
  return identity.type + ":hash=" +
         structural_hash_string(identity.structuralHash) + ";count=" +
         std::to_string(identity.elementCount);
}

} // namespace directional::pipeline

namespace directional::pipeline {

void normalize_surface_cell_cross_field_directions(
    fields::CrossFieldResult &crossField) {
  if (crossField.primaryDirections.rows() != crossField.rawField.rows() &&
      crossField.rawField.cols() >= 6) {
    crossField.primaryDirections =
        crossField.rawField.block(0, 0, crossField.rawField.rows(), 3);
    crossField.secondaryDirections =
        crossField.rawField.block(0, 3, crossField.rawField.rows(), 3);
  }
}

} // namespace directional::pipeline

namespace directional::pipeline {

fields::CrossFieldResult make_surface_cell_cross_field_context(
    const Eigen::MatrixXd &rawCrossField) {
  fields::CrossFieldResult crossField;
  crossField.degree = fields::kCrossFieldDegree;
  crossField.rawField = rawCrossField;
  normalize_surface_cell_cross_field_directions(crossField);
  return crossField;
}

} // namespace directional::pipeline

namespace directional::pipeline {

fields::CrossFieldResult finalize_surface_cell_raw_cross_field(
    const TriMesh &meshWhole, const Eigen::MatrixXd &rawCrossField) {
  if (rawCrossField.rows() != meshWhole.F.rows() ||
      rawCrossField.cols() != 3 * fields::kCrossFieldDegree) {
    throw std::invalid_argument(
        "SurfaceCells raw cross field must have shape (#F, 12).");
  }
  for (Eigen::Index face = 0; face < rawCrossField.rows(); ++face) {
    for (Eigen::Index col = 0; col < rawCrossField.cols(); ++col) {
      if (!std::isfinite(rawCrossField(face, col))) {
        throw std::invalid_argument(
            "SurfaceCells raw cross field contains a nonfinite value.");
      }
    }
    for (int branch = 0; branch < fields::kCrossFieldDegree; ++branch) {
      const auto branchValues =
          rawCrossField.block(face, 3 * branch, 1, 3).array();
      if ((branchValues == 0.0).all()) {
        throw std::invalid_argument(
            "SurfaceCells raw cross field contains an exactly zero branch.");
      }
    }
  }
  PCFaceTangentBundle tangentBundle;
  tangentBundle.init(meshWhole);

  CartesianField rawField;
  rawField.init(tangentBundle, fieldTypeEnum::RAW_FIELD,
                fields::kCrossFieldDegree);
  rawField.set_extrinsic_field(rawCrossField);

  // Boundary cycles measure the total turning of an open surface boundary,
  // which is not a point singularity and need not be an integer multiple of
  // 1/N. Compute edge matching first, then derive singularities only from
  // interior vertex cycles. Treating the aggregate boundary cycle as a local
  // singularity caused valid open strips and cylinders to fail raw-field
  // finalization before tracing.
  principal_matching(rawField, false);

  fields::CrossFieldResult crossField;
  crossField.degree = fields::kCrossFieldDegree;
  crossField.rawField = rawField.extField;
  normalize_surface_cell_cross_field_directions(crossField);
  crossField.matching = rawField.matching;
  crossField.effort = rawField.effort;
  fields::populate_cross_field_edge_transitions(rawField, crossField);
  crossField.matchingComputed = true;

  Eigen::VectorXd interiorEffort(tangentBundle.innerAdjacencies.size());
  for (int index = 0; index < tangentBundle.innerAdjacencies.size(); ++index) {
    interiorEffort(index) =
        rawField.effort(tangentBundle.innerAdjacencies(index));
  }
  const Eigen::VectorXd cycleIndices =
      ((tangentBundle.cycles * interiorEffort +
        static_cast<double>(fields::kCrossFieldDegree) *
            tangentBundle.cycleCurvatures)
           .array() /
       (2.0 * std::numbers::pi));

  std::vector<char> boundaryVertex(
      static_cast<std::size_t>(meshWhole.V.rows()), 0);
  for (const std::vector<int> &loop : meshWhole.boundaryLoops) {
    for (const int vertex : loop) {
      if (vertex >= 0 && vertex < meshWhole.V.rows()) {
        boundaryVertex[static_cast<std::size_t>(vertex)] = 1;
      }
    }
  }
  std::vector<int> singularVertices;
  std::vector<int> singularNumerators;
  for (int vertex = 0; vertex < tangentBundle.local2Cycle.size(); ++vertex) {
    if (boundaryVertex[static_cast<std::size_t>(vertex)] != 0) {
      continue;
    }
    const int cycle = tangentBundle.local2Cycle(vertex);
    if (cycle < 0 || cycle >= cycleIndices.size()) {
      throw std::runtime_error(
          "SurfaceCells cross field contains an invalid interior cycle map.");
    }
    const double value = cycleIndices(cycle);
    const double rounded = std::round(value);
    if (!std::isfinite(value)) {
      throw std::runtime_error(
          "SurfaceCells interior singularity index is nonfinite.");
    }
    // CP-COND owns admissibility. This floating computation is a derived
    // diagnostic/metadata path only; it must not introduce an independent
    // epsilon rejection authority after conditioning.
    const int numerator = static_cast<int>(rounded);
    if (numerator != 0) {
      singularVertices.push_back(vertex);
      singularNumerators.push_back(numerator);
    }
  }
  crossField.singularCycles.resize(
      static_cast<Eigen::Index>(singularVertices.size()));
  crossField.singularIndices.resize(
      static_cast<Eigen::Index>(singularNumerators.size()));
  for (Eigen::Index index = 0; index < crossField.singularCycles.size();
       ++index) {
    crossField.singularCycles(index) =
        singularVertices[static_cast<std::size_t>(index)];
    crossField.singularIndices(index) =
        singularNumerators[static_cast<std::size_t>(index)];
  }
  crossField.singularitiesComputed = true;

  crossField.confidence = Eigen::VectorXd::Ones(meshWhole.F.rows());
  crossField.uncoveredFaces.resize(0);
  crossField.confidenceComputed = true;
  crossField.uncoveredFacePolicyApplied = true;
  return crossField;
}

} // namespace directional::pipeline

namespace directional::pipeline {

authority::SourceEdgeTopologyKey surface_cell_source_edge_key(
    const int a, const int b, const std::size_t vertexExtent) {
  const auto key = authority::SourceEdgeTopologyKey::from_indices(
      a, b, vertexExtent);
  if (!key) {
    throw std::invalid_argument("invalid pipeline source-edge topology key");
  }
  return key.value();
}

std::uint64_t surface_cell_source_edge_diagnostic_key(
    const authority::SourceEdgeTopologyKey &key) {
  const auto first = static_cast<std::uint64_t>(key.first().index());
  const auto second = static_cast<std::uint64_t>(key.second().index());
  // One-way diagnostic projection only. This value is never decoded back into
  // source-edge authority.
  return (first << 32U) | second;
}

std::set<std::uint64_t> relief_representation_edges(
    const std::set<authority::SourceEdgeTopologyKey> &semanticEdges) {
  std::set<std::uint64_t> representation;
  for (const authority::SourceEdgeTopologyKey &edge : semanticEdges) {
    representation.insert(geometry::relief_topology_detail::edge_key(
        static_cast<int>(edge.first().index()),
        static_cast<int>(edge.second().index())));
  }
  // ReliefTopology owns an operation-local integer representation. It is a
  // one-way projection from typed source-edge authority and is never decoded.
  return representation;
}

} // namespace directional::pipeline

namespace directional::pipeline {

const char *surface_occurrence_complex_error_name(
    const SurfaceOccurrenceComplexErrorCode code) {
  switch (code) {
  case SurfaceOccurrenceComplexErrorCode::SourceAuthorityMismatch:
    return "OccurrenceSourceAuthorityMismatch";
  case SurfaceOccurrenceComplexErrorCode::MissingCellOwnership:
    return "OccurrenceMissingCellOwnership";
  case SurfaceOccurrenceComplexErrorCode::DuplicateCellOwnership:
    return "OccurrenceDuplicateCellOwnership";
  case SurfaceOccurrenceComplexErrorCode::MissingCornerOccurrence:
    return "OccurrenceMissingCorner";
  case SurfaceOccurrenceComplexErrorCode::DuplicateCornerOccurrence:
    return "OccurrenceDuplicateCorner";
  case SurfaceOccurrenceComplexErrorCode::InvalidDirectedSideCycle:
    return "OccurrenceInvalidDirectedSideCycle";
  case SurfaceOccurrenceComplexErrorCode::RelationEndpointMissing:
    return "OccurrenceRelationEndpointMissing";
  case SurfaceOccurrenceComplexErrorCode::DuplicateRelationDeclaration:
    return "OccurrenceDuplicateRelationDeclaration";
  case SurfaceOccurrenceComplexErrorCode::UnownedRelation:
    return "OccurrenceUnownedRelation";
  case SurfaceOccurrenceComplexErrorCode::InvalidCornerAuthority:
    return "OccurrenceInvalidCornerAuthority";
  case SurfaceOccurrenceComplexErrorCode::InvalidChartAuthority:
    return "OccurrenceInvalidChartAuthority";
  case SurfaceOccurrenceComplexErrorCode::HardRailOwnerMismatch:
    return "OccurrenceHardRailOwnerMismatch";
  case SurfaceOccurrenceComplexErrorCode::HardRailOwnerMissing:
    return "OccurrenceHardRailOwnerMissing";
  case SurfaceOccurrenceComplexErrorCode::PeriodicOwnerMismatch:
    return "OccurrencePeriodicOwnerMismatch";
  case SurfaceOccurrenceComplexErrorCode::RelationKindMismatch:
    return "OccurrenceRelationKindMismatch";
  case SurfaceOccurrenceComplexErrorCode::UnsupportedSingularWedge:
    return "OccurrenceUnsupportedSingularWedge";
  case SurfaceOccurrenceComplexErrorCode::UnsupportedSingularityPort:
    return "OccurrenceUnsupportedSingularityPort";
  case SurfaceOccurrenceComplexErrorCode::UnsupportedHardRailSeamWedge:
    return "OccurrenceUnsupportedHardRailSeamWedge";
  case SurfaceOccurrenceComplexErrorCode::InvalidWedgeAuthority:
    return "OccurrenceInvalidWedgeAuthority";
  case SurfaceOccurrenceComplexErrorCode::MissingIsolationEvidence:
    return "OccurrenceMissingIsolationEvidence";
  case SurfaceOccurrenceComplexErrorCode::DuplicateIsolationEvidence:
    return "OccurrenceDuplicateIsolationEvidence";
  case SurfaceOccurrenceComplexErrorCode::MismatchedIsolationEvidence:
    return "OccurrenceMismatchedIsolationEvidence";
  case SurfaceOccurrenceComplexErrorCode::HardRailRegionMismatch:
    return "OccurrenceHardRailRegionMismatch";
  case SurfaceOccurrenceComplexErrorCode::HardRailRouteMismatch:
    return "OccurrenceHardRailRouteMismatch";
  case SurfaceOccurrenceComplexErrorCode::HardRailTransportMismatch:
    return "OccurrenceHardRailTransportMismatch";
  case SurfaceOccurrenceComplexErrorCode::PeriodicTransportMismatch:
    return "OccurrencePeriodicTransportMismatch";
  case SurfaceOccurrenceComplexErrorCode::HardRailRouteAuthorityInvalid:
    return "OccurrenceHardRailRouteAuthorityInvalid";
  case SurfaceOccurrenceComplexErrorCode::AuthoritativeTopologyRegionMapMismatch:
    return "AuthoritativeTopologyRegionMapMismatch";
  case SurfaceOccurrenceComplexErrorCode::InvalidAuthoritativeTopologyRegion:
    return "InvalidAuthoritativeTopologyRegion";
  case SurfaceOccurrenceComplexErrorCode::MissingAuthoritativeTopologyRegions:
    return "MissingAuthoritativeTopologyRegions";
  case SurfaceOccurrenceComplexErrorCode::InvalidAuthoritativeSourceEdgeTransition:
    return "InvalidAuthoritativeSourceEdgeTransition";
  case SurfaceOccurrenceComplexErrorCode::InvalidAuthoritativeTopologyRegionIsolationAuthority:
    return "InvalidAuthoritativeTopologyRegionIsolationAuthority";
  case SurfaceOccurrenceComplexErrorCode::InvalidAuthoritativeIsolationSeamCertificate:
    return "InvalidAuthoritativeIsolationSeamCertificate";
  case SurfaceOccurrenceComplexErrorCode::IsolationSeamCertificateSourceAuthorityMismatch:
    return "IsolationSeamCertificateSourceAuthorityMismatch";
  case SurfaceOccurrenceComplexErrorCode::IsolationSeamCertificateBijectionMismatch:
    return "IsolationSeamCertificateBijectionMismatch";
  case SurfaceOccurrenceComplexErrorCode::DisconnectedAuthoritativeIsolationSheetGraph:
    return "DisconnectedAuthoritativeIsolationSheetGraph";
  case SurfaceOccurrenceComplexErrorCode::InvalidAuthoritativePhaseFrontCell:
    return "InvalidAuthoritativePhaseFrontCell";
  case SurfaceOccurrenceComplexErrorCode::IncompleteAuthoritativeTopologyRegionConsumption:
    return "IncompleteAuthoritativeTopologyRegionConsumption";
  case SurfaceOccurrenceComplexErrorCode::InvalidAuthoritativePhaseFrontOwnership:
    return "InvalidAuthoritativePhaseFrontOwnership";
  case SurfaceOccurrenceComplexErrorCode::InvalidAuthoritativePhaseFrontSideAuthority:
    return "InvalidAuthoritativePhaseFrontSideAuthority";
  case SurfaceOccurrenceComplexErrorCode::InvalidAuthoritativeTransitionSourceEdge:
    return "InvalidAuthoritativeTransitionSourceEdge";
  case SurfaceOccurrenceComplexErrorCode::IsolationSeamTransitionOwnerMismatch:
    return "IsolationSeamTransitionOwnerMismatch";
  case SurfaceOccurrenceComplexErrorCode::InvalidOrdinaryFrontRelation:
    return "InvalidOrdinaryFrontRelation";
  case SurfaceOccurrenceComplexErrorCode::InvalidSourceBoundaryAuthority:
    return "InvalidSourceBoundaryAuthority";
  case SurfaceOccurrenceComplexErrorCode::FalseAuthoritativeSourceBoundary:
    return "FalseAuthoritativeSourceBoundary";
  case SurfaceOccurrenceComplexErrorCode::InvalidHardRailAuthority:
    return "InvalidHardRailAuthority";
  case SurfaceOccurrenceComplexErrorCode::UnsupportedEmbeddedReliefCut:
    return "UnsupportedEmbeddedReliefCut";
  case SurfaceOccurrenceComplexErrorCode::InvalidPeriodicCutAuthority:
    return "InvalidPeriodicCutAuthority";
  case SurfaceOccurrenceComplexErrorCode::IncompleteAuthoritativePhaseFrontSides:
    return "IncompleteAuthoritativePhaseFrontSides";
  case SurfaceOccurrenceComplexErrorCode::MissingAuthoritativePhaseFront:
    return "MissingAuthoritativePhaseFront";
  case SurfaceOccurrenceComplexErrorCode::InvalidAuthoritativePhaseFrontSource:
    return "InvalidAuthoritativePhaseFrontSource";
  case SurfaceOccurrenceComplexErrorCode::InvalidAuthoritativeSourceChartTransitions:
    return "InvalidAuthoritativeSourceChartTransitions";
  }
  return "OccurrenceUnknownFailure";
}

static const char *surface_occurrence_complex_legacy_failure_name(
    const SurfaceOccurrenceComplexError &error) {
  switch (error.code) {
  case SurfaceOccurrenceComplexErrorCode::HardRailOwnerMissing:
    return "MissingHardRailRelationOwner";
  case SurfaceOccurrenceComplexErrorCode::HardRailRouteAuthorityInvalid:
    return "InvalidHardRailAuthority";
  case SurfaceOccurrenceComplexErrorCode::HardRailOwnerMismatch:
  case SurfaceOccurrenceComplexErrorCode::HardRailRegionMismatch:
  case SurfaceOccurrenceComplexErrorCode::HardRailRouteMismatch:
  case SurfaceOccurrenceComplexErrorCode::HardRailTransportMismatch:
    return "InvalidHardRailTransport";
  case SurfaceOccurrenceComplexErrorCode::PeriodicTransportMismatch:
    return "InvalidPeriodicFrontTransport";
  case SurfaceOccurrenceComplexErrorCode::PeriodicOwnerMismatch:
    return "InvalidPeriodicRelationOwner";
  case SurfaceOccurrenceComplexErrorCode::RelationKindMismatch:
    return "IncompatibleAuthoritativeFrontPair";
  case SurfaceOccurrenceComplexErrorCode::MissingIsolationEvidence:
    return error.occurrence.has_value()
               ? "MissingIsolationSeamEquivalenceAuthority:a5-wedge"
               : "MissingIsolationSeamEquivalenceAuthority:a5-side";
  case SurfaceOccurrenceComplexErrorCode::MismatchedIsolationEvidence:
    return error.occurrence.has_value()
               ? "InvalidIsolationSeamEquivalenceAuthority:a5-wedge"
               : "InvalidIsolationSeamEquivalenceAuthority:a5-side";
  default:
    return surface_occurrence_complex_error_name(error.code);
  }
}

namespace {

SurfaceOccurrenceRelationId make_occurrence_relation_id(
    const SurfaceOccurrenceRelationKind kind,
    authority::OccurrenceId first, authority::OccurrenceId second,
    const std::optional<authority::HardRailId> hardRail,
    const std::optional<authority::PeriodicRelationId> periodicRelation) {
  if (second < first) std::swap(first, second);
  return SurfaceOccurrenceRelationId(kind, first, second, hardRail,
                                     periodicRelation);
}

template <typename IncidenceMap, typename TransitionMap>
bool exact_interior_route_valid(
    const authority::CanonicalRoute &route, const IncidenceMap &incidenceByEdge,
    const TransitionMap &transitionByEdge) {
  if (route.empty()) return false;
  std::set<authority::SourceEdgeTopologyKey> uniqueTopology;
  for (const authority::TransitionStep &step : route.steps()) {
    if (step.kind() != authority::TransitionStepKind::Interior ||
        !step.interior().has_value() ||
        !uniqueTopology.insert(step.topology()).second) {
      return false;
    }
    const auto incidence = incidenceByEdge.find(step.topology());
    const auto expectedTransition = transitionByEdge.find(step.topology());
    if (incidence == incidenceByEdge.end() || incidence->second[0] < 0 ||
        incidence->second[1] < 0 || expectedTransition == transitionByEdge.end() ||
        step.interior().value() != expectedTransition->second) {
      return false;
    }
  }
  return true;
}

std::optional<SurfaceOccurrenceComplexError>
validate_phase_front_authority_after_a5(
    const Eigen::MatrixXd &sourceVertices, const Eigen::MatrixXi &sourceFaces,
    const geometry::SurfacePhaseFrontProduct &phaseFront,
    const SurfaceOccurrenceComplex &complex,
    std::size_t &validatedIsolationCertificateCount) {
  const auto fail = [](const SurfaceOccurrenceComplexErrorCode code,
                       const std::optional<authority::CellId> cell = std::nullopt,
                       const std::optional<int> frontEdge = std::nullopt) {
    SurfaceOccurrenceComplexError error;
    error.code = code;
    error.cell = cell;
    error.frontEdge = frontEdge;
    return std::optional<SurfaceOccurrenceComplexError>(std::move(error));
  };
  const auto trace_equal = [](const geometry::SurfaceTracePoint &first,
                              const geometry::SurfaceTracePoint &second) {
    return first.face == second.face &&
           (first.barycentric - second.barycentric).norm() <= 1.0e-10;
  };
  const auto lattice_equal = [](const geometry::LocalLatticeState &first,
                                const geometry::LocalLatticeState &second) {
    return first.sourceChart.has_value() && second.sourceChart.has_value() &&
           first.latticeCoordinate == second.latticeCoordinate &&
           first.branchRotation == second.branchRotation &&
           first.scaleLevel == second.scaleLevel &&
           first.sourceChart.value() == second.sourceChart.value() &&
           (first.phase - second.phase).norm() <= 1.0e-10;
  };
  const auto source_face_id = [&](const int face)
      -> std::optional<authority::SourceFaceId> {
    const auto id = authority::SourceFaceId::from_index(
        face, static_cast<std::size_t>(sourceFaces.rows()));
    return id ? std::optional<authority::SourceFaceId>(id.value())
              : std::nullopt;
  };

  std::map<authority::TopologyRegionId,
           const geometry::SurfaceTopologyRegion *> regionById;
  if (phaseFront.sourceTopologyRegions().face_count() !=
      static_cast<std::size_t>(sourceFaces.rows())) {
    return fail(SurfaceOccurrenceComplexErrorCode::
                    AuthoritativeTopologyRegionMapMismatch);
  }
  std::vector<char> mappedFaces(static_cast<std::size_t>(sourceFaces.rows()), 0);
  for (const auto &region : phaseFront.sourceTopologyRegions().regions()) {
    if (region.faces().empty() || !regionById.emplace(region.id(), &region).second) {
      return fail(SurfaceOccurrenceComplexErrorCode::
                      InvalidAuthoritativeTopologyRegion);
    }
    for (const geometry::SourceRegionFaceAuthority &member : region.faces()) {
      const auto faceId =
          phaseFront.sourceTopologyRegions().row_for_topology(member.topology);
      if (!faceId.has_value()) {
        return fail(SurfaceOccurrenceComplexErrorCode::
                        AuthoritativeTopologyRegionMapMismatch);
      }
      const int face = static_cast<int>(faceId->index());
      if (face < 0 || face >= sourceFaces.rows() ||
          mappedFaces[static_cast<std::size_t>(face)] != 0 ||
          phaseFront.sourceTopologyRegions().region_for_row(*faceId) != region.id()) {
        return fail(SurfaceOccurrenceComplexErrorCode::
                        AuthoritativeTopologyRegionMapMismatch);
      }
      mappedFaces[static_cast<std::size_t>(face)] = 1;
    }
  }
  if (regionById.empty()) {
    return fail(SurfaceOccurrenceComplexErrorCode::MissingAuthoritativeTopologyRegions);
  }
  if (std::any_of(mappedFaces.begin(), mappedFaces.end(),
                  [](const char mapped) { return mapped == 0; })) {
    return fail(SurfaceOccurrenceComplexErrorCode::
                    AuthoritativeTopologyRegionMapMismatch);
  }

  const auto exactSourceIncidenceByTopology =
      geometry::surface_cell_tracing_detail::edge_faces(sourceFaces);
  const auto sourceEdgeIndices =
      geometry::surface_cell_tracing_detail::edge_matching_indices(
          exactSourceIncidenceByTopology);
  std::map<authority::SourceEdgeTopologyKey, authority::InteriorTransitionId>
      sourceTransitionByTopology;
  for (const auto &[topology, transitionRow] : sourceEdgeIndices) {
    const auto transition = authority::InteriorTransitionId::from_index(
        transitionRow, sourceEdgeIndices.size());
    if (!transition) {
      return fail(SurfaceOccurrenceComplexErrorCode::
                      InvalidAuthoritativeSourceEdgeTransition);
    }
    sourceTransitionByTopology.emplace(topology, transition.value());
  }
  const auto canonical_source_face = [&](const int face)
      -> std::optional<authority::SourceFaceTopologyKey> {
    std::array<authority::SourceVertexId, 3> vertices = {
        authority::SourceVertexId::from_index(sourceFaces(face, 0),
                                              sourceVertices.rows()).value(),
        authority::SourceVertexId::from_index(sourceFaces(face, 1),
                                              sourceVertices.rows()).value(),
        authority::SourceVertexId::from_index(sourceFaces(face, 2),
                                              sourceVertices.rows()).value()};
    const auto topology = authority::SourceFaceTopologyKey::make(vertices);
    return topology ? std::optional<authority::SourceFaceTopologyKey>(
                          topology.value())
                    : std::nullopt;
  };

  using IsolationSeamKey =
      std::pair<authority::TopologyRegionId, authority::SourceEdgeTopologyKey>;
  std::map<IsolationSeamKey,
           const geometry::SurfaceIsolationSeamTransportCertificate *>
      isolationCertificateBySeam;
  std::map<authority::TopologyRegionId,
           std::map<authority::IsolationSheetId,
                    std::set<authority::IsolationSheetId>>>
      isolationSheetGraphByRegion;
  std::map<authority::TopologyRegionId,
           std::vector<authority::IsolationSheetId>> regionSheetsById;
  std::size_t requiredIsolationSeams = 0U;
  for (const auto &[regionId, region] : regionById) {
    std::vector<authority::IsolationSheetId> regionSheets =
        region->isolation_sheets();
    if (regionSheets.empty() ||
        !std::is_sorted(regionSheets.begin(), regionSheets.end()) ||
        std::adjacent_find(regionSheets.begin(), regionSheets.end()) !=
            regionSheets.end() ||
        !std::is_sorted(region->isolation_seams().begin(),
                        region->isolation_seams().end()) ||
        std::adjacent_find(region->isolation_seams().begin(),
                           region->isolation_seams().end()) !=
            region->isolation_seams().end()) {
      return fail(SurfaceOccurrenceComplexErrorCode::
                      InvalidAuthoritativeTopologyRegionIsolationAuthority);
    }
    regionSheetsById.emplace(regionId, regionSheets);
    auto &graph = isolationSheetGraphByRegion[regionId];
    for (const auto sheet : regionSheets) graph[sheet];
    requiredIsolationSeams += region->isolation_seams().size();
  }

  for (const auto &certificate :
       phaseFront.isolationSeamTransportCertificates()) {
    const auto region = regionById.find(certificate.region());
    const IsolationSeamKey key{certificate.region(), certificate.seam()};
    const auto incidence =
        exactSourceIncidenceByTopology.find(certificate.seam());
    const auto sourceTransition =
        sourceTransitionByTopology.find(certificate.seam());
    if (region == regionById.end() ||
        !std::binary_search(region->second->isolation_seams().begin(),
                            region->second->isolation_seams().end(),
                            certificate.seam()) ||
        !isolationCertificateBySeam.emplace(key, &certificate).second ||
        incidence == exactSourceIncidenceByTopology.end() ||
        incidence->second[0] < 0 || incidence->second[1] < 0 ||
        incidence->second[0] == incidence->second[1] ||
        sourceTransition == sourceTransitionByTopology.end() ||
        certificate.transition() != sourceTransition->second ||
        certificate.firstSheet() == certificate.secondSheet() ||
        certificate.forward().inverse() != certificate.reverse()) {
      return fail(SurfaceOccurrenceComplexErrorCode::
                      InvalidAuthoritativeIsolationSeamCertificate);
    }
    int firstFace = incidence->second[0];
    int secondFace = incidence->second[1];
    auto firstTopology = canonical_source_face(firstFace);
    auto secondTopology = canonical_source_face(secondFace);
    if (!firstTopology.has_value() || !secondTopology.has_value()) {
      return fail(SurfaceOccurrenceComplexErrorCode::
                      InvalidAuthoritativeIsolationSeamCertificate);
    }
    if (secondTopology.value() < firstTopology.value()) {
      std::swap(firstFace, secondFace);
      std::swap(firstTopology, secondTopology);
    }
    const auto firstFaceId = source_face_id(firstFace);
    const auto secondFaceId = source_face_id(secondFace);
    if (firstTopology.value() != certificate.firstFace() ||
        secondTopology.value() != certificate.secondFace() ||
        !firstFaceId.has_value() || !secondFaceId.has_value() ||
        phaseFront.sourceTopologyRegions().region_for_row(*firstFaceId) !=
            certificate.region() ||
        phaseFront.sourceTopologyRegions().region_for_row(*secondFaceId) !=
            certificate.region() ||
        phaseFront.sourceTopologyRegions().component_for_row(*firstFaceId) !=
            region->second->component() ||
        phaseFront.sourceTopologyRegions().component_for_row(*secondFaceId) !=
            region->second->component() ||
        phaseFront.sourceTopologyRegions().sheet_for_row(*firstFaceId) !=
            certificate.firstSheet() ||
        phaseFront.sourceTopologyRegions().sheet_for_row(*secondFaceId) !=
            certificate.secondSheet() ||
        !std::binary_search(regionSheetsById.at(certificate.region()).begin(),
                            regionSheetsById.at(certificate.region()).end(),
                            certificate.firstSheet()) ||
        !std::binary_search(regionSheetsById.at(certificate.region()).begin(),
                            regionSheetsById.at(certificate.region()).end(),
                            certificate.secondSheet())) {
      return fail(SurfaceOccurrenceComplexErrorCode::
                      IsolationSeamCertificateSourceAuthorityMismatch);
    }
    auto &graph = isolationSheetGraphByRegion[certificate.region()];
    graph[certificate.firstSheet()].insert(certificate.secondSheet());
    graph[certificate.secondSheet()].insert(certificate.firstSheet());
  }
  if (isolationCertificateBySeam.size() != requiredIsolationSeams) {
    return fail(SurfaceOccurrenceComplexErrorCode::
                    IsolationSeamCertificateBijectionMismatch);
  }
  for (const auto &[regionId, region] : regionById) {
    for (const auto &seam : region->isolation_seams()) {
      if (isolationCertificateBySeam.count({regionId, seam}) != 1U) {
        return fail(SurfaceOccurrenceComplexErrorCode::
                        IsolationSeamCertificateBijectionMismatch);
      }
    }
  }
  validatedIsolationCertificateCount = isolationCertificateBySeam.size();
  const auto isolation_sheets_connected = [&](const auto regionId,
                                               const auto &sheets) {
    const auto graph = isolationSheetGraphByRegion.find(regionId);
    if (graph == isolationSheetGraphByRegion.end() || sheets.empty() ||
        !std::is_sorted(sheets.begin(), sheets.end()) ||
        std::adjacent_find(sheets.begin(), sheets.end()) != sheets.end()) {
      return false;
    }
    std::set<authority::IsolationSheetId> reached;
    std::vector<authority::IsolationSheetId> stack{sheets.front()};
    while (!stack.empty()) {
      const auto sheet = stack.back();
      stack.pop_back();
      if (!reached.insert(sheet).second) continue;
      const auto neighbors = graph->second.find(sheet);
      if (neighbors == graph->second.end()) continue;
      for (const auto neighbor : neighbors->second) {
        if (reached.count(neighbor) == 0U) stack.push_back(neighbor);
      }
    }
    return std::all_of(sheets.begin(), sheets.end(), [&](const auto sheet) {
      return reached.count(sheet) != 0U;
    });
  };
  for (const auto &[regionId, region] : regionById) {
    (void)region;
    if (!isolation_sheets_connected(regionId, regionSheetsById.at(regionId))) {
      return fail(SurfaceOccurrenceComplexErrorCode::
                      DisconnectedAuthoritativeIsolationSheetGraph);
    }
  }

  std::map<authority::CellId, const geometry::SurfacePhaseFrontCell *> cellById;
  for (const auto &cell : phaseFront.cells()) {
    if (!cellById.emplace(cell.id, &cell).second) {
      return fail(SurfaceOccurrenceComplexErrorCode::InvalidAuthoritativePhaseFrontCell,
                  cell.id);
    }
  }
  std::set<authority::TopologyRegionId> consumedTopologyRegions;
  for (const auto &occurrence : complex.occurrences()) {
    consumedTopologyRegions.insert(occurrence.topologyRegion);
  }
  if (consumedTopologyRegions.size() != regionById.size()) {
    return fail(SurfaceOccurrenceComplexErrorCode::
                    IncompleteAuthoritativeTopologyRegionConsumption);
  }

  std::map<std::pair<authority::CellId, int>, int> edgeByCellSide;
  const auto interior_source_route_valid = [&](const auto &edge) {
    return exact_interior_route_valid(edge.route, exactSourceIncidenceByTopology,
                                      sourceTransitionByTopology);
  };
  for (int edgeIndex = 0;
       edgeIndex < static_cast<int>(phaseFront.edges().size()); ++edgeIndex) {
    const auto &edge = phaseFront.edges()[static_cast<std::size_t>(edgeIndex)];
    const auto cell = cellById.find(edge.filledCell);
    if (cell == cellById.end() || edge.filledSide < 0 || edge.filledSide >= 4 ||
        edge.unfilledSide != 0) {
      return fail(SurfaceOccurrenceComplexErrorCode::
                      InvalidAuthoritativePhaseFrontOwnership,
                  edge.filledCell, edgeIndex);
    }
    const auto &owner = *cell->second;
    const auto sideOwner = std::pair{edge.filledCell, edge.filledSide};
    const auto edgeRegion = regionById.find(edge.sourceTopologyRegion);
    if (edgeByCellSide.count(sideOwner) != 0U ||
        edge.sourceTopologyRegion != owner.sourceTopologyRegion ||
        edgeRegion == regionById.end() ||
        !trace_equal(edge.from,
                     owner.corners[static_cast<std::size_t>(edge.filledSide)]) ||
        !trace_equal(edge.to, owner.corners[static_cast<std::size_t>(
                                  (edge.filledSide + 1) % 4)]) ||
        !lattice_equal(edge.fromLattice,
                       owner.lattice[static_cast<std::size_t>(edge.filledSide)]) ||
        !lattice_equal(edge.toLattice,
                       owner.lattice[static_cast<std::size_t>(
                           (edge.filledSide + 1) % 4)]) ||
        !isolation_sheets_connected(edge.sourceTopologyRegion,
                                    edgeRegion->second->isolation_sheets())) {
      return fail(SurfaceOccurrenceComplexErrorCode::
                      InvalidAuthoritativePhaseFrontSideAuthority,
                  edge.filledCell, edgeIndex);
    }
    edgeByCellSide.emplace(sideOwner, edgeIndex);
    for (const auto &segment :
         owner.boundaryPaths[static_cast<std::size_t>(edge.filledSide)]) {
      for (const auto &step : segment.entryRoute.oriented_steps()) {
        if (step.kind() != authority::TransitionStepKind::Interior ||
            !step.interior().has_value()) {
          return fail(SurfaceOccurrenceComplexErrorCode::
                          InvalidAuthoritativeTransitionSourceEdge,
                      edge.filledCell, edgeIndex);
        }
        const auto incidence = exactSourceIncidenceByTopology.find(step.topology());
        const auto transition = sourceTransitionByTopology.find(step.topology());
        if (incidence == exactSourceIncidenceByTopology.end() ||
            incidence->second[0] < 0 || incidence->second[1] < 0 ||
            transition == sourceTransitionByTopology.end() ||
            step.interior().value() != transition->second) {
          return fail(SurfaceOccurrenceComplexErrorCode::
                          InvalidAuthoritativeTransitionSourceEdge,
                      edge.filledCell, edgeIndex);
        }
        if (isolationCertificateBySeam.count(
                {edge.sourceTopologyRegion, step.topology()}) != 0U) {
          continue;
        }
        const bool belongsToOtherRegion = std::any_of(
            isolationCertificateBySeam.begin(), isolationCertificateBySeam.end(),
            [&](const auto &entry) { return entry.first.second == step.topology(); });
        if (belongsToOtherRegion) {
          return fail(SurfaceOccurrenceComplexErrorCode::
                          IsolationSeamTransitionOwnerMismatch,
                      edge.filledCell, edgeIndex);
        }
      }
    }
    const bool hasOpposite = edge.oppositeEdge >= 0;
    if (hasOpposite == edge.exterior ||
        (hasOpposite &&
         (edge.oppositeEdge >= static_cast<int>(phaseFront.edges().size()) ||
          phaseFront.edges()[static_cast<std::size_t>(edge.oppositeEdge)]
                  .oppositeEdge != edgeIndex))) {
      return fail(SurfaceOccurrenceComplexErrorCode::
                      InvalidAuthoritativePhaseFrontOwnership,
                  edge.filledCell, edgeIndex);
    }
    switch (edge.boundaryKind) {
    case geometry::SurfaceFrontBoundaryKind::OrdinaryInterior:
      if (!hasOpposite || edge.periodicRelation.has_value() || edge.exterior ||
          !edge.route.empty()) {
        return fail(SurfaceOccurrenceComplexErrorCode::InvalidOrdinaryFrontRelation,
                    edge.filledCell, edgeIndex);
      }
      break;
    case geometry::SurfaceFrontBoundaryKind::GenuineSourceBoundary:
      if (hasOpposite || !edge.exterior || edge.periodicRelation.has_value() ||
          edge.route.empty()) {
        return fail(SurfaceOccurrenceComplexErrorCode::InvalidSourceBoundaryAuthority,
                    edge.filledCell, edgeIndex);
      }
      {
        std::set<authority::SourceEdgeTopologyKey> uniqueTopology;
        for (const auto &step : edge.route.steps()) {
          const auto sourceEdge = exactSourceIncidenceByTopology.find(step.topology());
          if (step.kind() != authority::TransitionStepKind::Boundary ||
              step.interior().has_value() ||
              !uniqueTopology.insert(step.topology()).second ||
              sourceEdge == exactSourceIncidenceByTopology.end() ||
              sourceEdge->second[1] >= 0) {
            return fail(SurfaceOccurrenceComplexErrorCode::
                            FalseAuthoritativeSourceBoundary,
                        edge.filledCell, edgeIndex);
          }
        }
      }
      break;
    case geometry::SurfaceFrontBoundaryKind::HardRail:
      if (!hasOpposite || edge.exterior || !interior_source_route_valid(edge)) {
        return fail(SurfaceOccurrenceComplexErrorCode::InvalidHardRailAuthority,
                    edge.filledCell, edgeIndex);
      }
      break;
    case geometry::SurfaceFrontBoundaryKind::EmbeddedReliefCut:
      return fail(SurfaceOccurrenceComplexErrorCode::UnsupportedEmbeddedReliefCut,
                  edge.filledCell, edgeIndex);
    case geometry::SurfaceFrontBoundaryKind::PeriodicCut:
      if (!hasOpposite || edge.exterior || !edge.periodicRelation.has_value() ||
          !interior_source_route_valid(edge)) {
        return fail(SurfaceOccurrenceComplexErrorCode::InvalidPeriodicCutAuthority,
                    edge.filledCell, edgeIndex);
      }
      break;
    }
  }
  if (edgeByCellSide.size() != complex.certificate().directedSideCount) {
    return fail(SurfaceOccurrenceComplexErrorCode::IncompleteAuthoritativePhaseFrontSides);
  }
  for (const auto &cell : complex.cells()) {
    for (int side = 0; side < 4; ++side) {
      if (edgeByCellSide.count({cell.id, side}) != 1U) {
        return fail(SurfaceOccurrenceComplexErrorCode::IncompleteAuthoritativePhaseFrontSides,
                    cell.id);
      }
    }
  }
  return std::nullopt;
}

} // namespace

SurfaceOccurrenceComplexProducer::ConstructionResult
SurfaceOccurrenceComplexProducer::publish_records_for_validation(
    std::vector<SurfaceOccurrenceCell> cells,
    std::vector<SurfaceOccurrence> occurrences,
    std::vector<SurfaceOccurrenceRelation> relations) {
  SurfaceOccurrenceComplexError error;

  std::sort(cells.begin(), cells.end(),
            [](const auto &first, const auto &second) {
              return first.id < second.id;
            });
  std::sort(occurrences.begin(), occurrences.end(),
            [](const auto &first, const auto &second) {
              return first.id < second.id;
            });
  std::sort(relations.begin(), relations.end(),
            [](const auto &first, const auto &second) {
              return first.id < second.id;
            });

  std::map<authority::CellId, const SurfaceOccurrenceCell *> cellById;
  for (const SurfaceOccurrenceCell &cell : cells) {
    if (!cellById.emplace(cell.id, &cell).second) {
      error.code = SurfaceOccurrenceComplexErrorCode::DuplicateCellOwnership;
      error.cell = cell.id;
      return error;
    }
    for (std::size_t corner = 0; corner < cell.cornerOccurrences.size(); ++corner) {
      const authority::OccurrenceId occurrence = cell.cornerOccurrences[corner];
      if (occurrence.cell() != cell.id ||
          occurrence.canonical_corner_role() != corner) {
        error.code = SurfaceOccurrenceComplexErrorCode::InvalidCornerAuthority;
        error.cell = cell.id;
        error.occurrence = occurrence;
        return error;
      }
      const auto expectedSide = std::pair{
          occurrence,
          cell.cornerOccurrences[(corner + 1U) % cell.cornerOccurrences.size()]};
      if (cell.directedSides[corner] != expectedSide) {
        error.code = SurfaceOccurrenceComplexErrorCode::InvalidDirectedSideCycle;
        error.cell = cell.id;
        return error;
      }
    }
  }
  if (cellById.empty()) {
    error.code = SurfaceOccurrenceComplexErrorCode::MissingCellOwnership;
    return error;
  }

  std::map<authority::OccurrenceId, const SurfaceOccurrence *> occurrenceById;
  std::map<authority::CellId, std::size_t> occurrenceCountByCell;
  for (const SurfaceOccurrence &occurrence : occurrences) {
    const auto cell = cellById.find(occurrence.id.cell());
    if (cell == cellById.end()) {
      error.code = SurfaceOccurrenceComplexErrorCode::MissingCellOwnership;
      error.occurrence = occurrence.id;
      return error;
    }
    if (!occurrenceById.emplace(occurrence.id, &occurrence).second) {
      error.code = SurfaceOccurrenceComplexErrorCode::DuplicateCornerOccurrence;
      error.cell = occurrence.id.cell();
      error.occurrence = occurrence.id;
      return error;
    }
    ++occurrenceCountByCell[occurrence.id.cell()];
  }

  for (const SurfaceOccurrenceCell &cell : cells) {
    if (occurrenceCountByCell[cell.id] != cell.cornerOccurrences.size()) {
      error.code = SurfaceOccurrenceComplexErrorCode::MissingCornerOccurrence;
      error.cell = cell.id;
      return error;
    }
    for (const authority::OccurrenceId occurrence : cell.cornerOccurrences) {
      if (occurrenceById.count(occurrence) != 1U) {
        error.code = SurfaceOccurrenceComplexErrorCode::MissingCornerOccurrence;
        error.cell = cell.id;
        error.occurrence = occurrence;
        return error;
      }
    }
  }
  if (occurrences.size() != cells.size() * 4U) {
    error.code = SurfaceOccurrenceComplexErrorCode::MissingCornerOccurrence;
    return error;
  }

  std::set<SurfaceOccurrenceRelationId> relationIds;
  for (const SurfaceOccurrenceRelation &relation : relations) {
    if (relation.firstOccurrence == relation.secondOccurrence ||
        occurrenceById.count(relation.firstOccurrence) != 1U ||
        occurrenceById.count(relation.secondOccurrence) != 1U) {
      error.code = SurfaceOccurrenceComplexErrorCode::RelationEndpointMissing;
      error.relation = relation.id;
      return error;
    }
    const SurfaceOccurrenceRelationId expectedId = make_occurrence_relation_id(
        relation.id.kind, relation.firstOccurrence, relation.secondOccurrence,
        relation.id.hardRail, relation.id.periodicRelation);
    const bool ownerValid =
        (relation.id.kind == SurfaceOccurrenceRelationKind::OrdinaryFront &&
         !relation.id.hardRail.has_value() &&
         !relation.id.periodicRelation.has_value()) ||
        (relation.id.kind == SurfaceOccurrenceRelationKind::HardRail &&
         relation.id.hardRail.has_value() &&
         !relation.id.periodicRelation.has_value()) ||
        (relation.id.kind == SurfaceOccurrenceRelationKind::Periodic &&
         !relation.id.hardRail.has_value() &&
         relation.id.periodicRelation.has_value()) ||
        (relation.id.kind == SurfaceOccurrenceRelationKind::SingularityPort &&
         !relation.id.hardRail.has_value() &&
         !relation.id.periodicRelation.has_value());
    if (!ownerValid || relation.id != expectedId) {
      error.code = SurfaceOccurrenceComplexErrorCode::UnownedRelation;
      error.relation = relation.id;
      return error;
    }
    if (!relationIds.insert(relation.id).second) {
      error.code =
          SurfaceOccurrenceComplexErrorCode::DuplicateRelationDeclaration;
      error.relation = relation.id;
      return error;
    }
  }

  OccurrenceComplexCertificate certificate;
  certificate.cellCount = cells.size();
  certificate.occurrenceCount = occurrences.size();
  certificate.directedSideCount = cells.size() * 4U;
  certificate.ownedRelationCount = relations.size();
  certificate.exactCellOwnership = true;
  certificate.exactCornerOwnership = true;
  certificate.exactDirectedSideCycles = true;
  certificate.exactRelationEndpointOwnership = true;
  certificate.geometricCoincidenceInferenceUsed = false;
  return SurfaceOccurrenceComplex(std::move(cells), std::move(occurrences),
                                  std::move(relations), certificate);
}

namespace {

enum class CertifiedSeamSide { First, Second, NotOnSeam };

// A4 fixes the seam orientation by its source-face topology keys. A5 only
// supplies the wedge's typed source-face/sheet binding; sheet labels never
// select a side or decide whether a certificate can be looked up.
std::optional<CertifiedSeamSide> certified_seam_wedge_side(
    const SurfaceOccurrence &occurrence,
    const CornerWedgeFaceBinding &binding,
    const geometry::SurfaceIsolationSeamTransportCertificate &certificate) {
  const auto side = binding.face == certificate.firstFace()
                        ? CertifiedSeamSide::First
                    : binding.face == certificate.secondFace()
                        ? CertifiedSeamSide::Second
                        : CertifiedSeamSide::NotOnSeam;
  if (side == CertifiedSeamSide::NotOnSeam) return side;
  const auto expectedSheet = side == CertifiedSeamSide::First
                                 ? certificate.firstSheet()
                                 : certificate.secondSheet();
  if (binding.sheet != expectedSheet ||
      std::find(occurrence.cornerWedgeBindings.begin(),
                occurrence.cornerWedgeBindings.end(), binding) ==
          occurrence.cornerWedgeBindings.end()) {
    return std::nullopt;
  }
  return side;
}

// A shared producer node may have different certified seam-side faces.
bool certified_seam_shared_node(const SurfaceOccurrence &first,
                                const SurfaceOccurrence &second) {
  return first.support == second.support &&
         first.placement.selectedFace == second.placement.selectedFace &&
         first.placement.lattice.latticeCoordinate ==
             second.placement.lattice.latticeCoordinate;
}

// The A4 certificate owns the source-face directions. Determine a single
// typed direction before any ordinary-front sheet/branch/phase comparison;
// labels outside the certificate never select the seam path.
std::optional<authority::Orientation> certified_seam_direction(
    const SurfaceOccurrence &firstOccurrence,
    const SurfaceOccurrence &secondOccurrence,
    const SurfaceOccurrenceSideSpan &firstSpan,
    const SurfaceOccurrenceSideSpan &secondSpan,
    const geometry::SurfaceIsolationSeamTransportCertificate &certificate) {
  const bool sharedNode =
      certified_seam_shared_node(firstOccurrence, secondOccurrence);
  if (!firstSpan.collinearEdge.has_value() ||
      firstSpan.collinearEdge != secondSpan.collinearEdge ||
      firstSpan.collinearEdge != certificate.seam() ||
      firstOccurrence.topologyRegion != certificate.region() ||
      secondOccurrence.topologyRegion != certificate.region() ||
      (!sharedNode && firstSpan.interiorBinding.face !=
                          firstOccurrence.placement.selectedFace) ||
      (!sharedNode && secondSpan.interiorBinding.face !=
                          secondOccurrence.placement.selectedFace) ||
      certificate.firstSheet() == certificate.secondSheet()) {
    return std::nullopt;
  }
  const auto firstSide = certified_seam_wedge_side(
      firstOccurrence, firstSpan.interiorBinding, certificate);
  const auto secondSide = certified_seam_wedge_side(
      secondOccurrence, secondSpan.interiorBinding, certificate);
  if (!firstSide.has_value() || !secondSide.has_value()) {
    return std::nullopt;
  }
  if (*firstSide == CertifiedSeamSide::First &&
      *secondSide == CertifiedSeamSide::Second) {
    return authority::Orientation::Forward;
  }
  if (*firstSide == CertifiedSeamSide::Second &&
      *secondSide == CertifiedSeamSide::First) {
    return authority::Orientation::Reverse;
  }
  return std::nullopt;
}

} // namespace

SurfaceOccurrenceComplexProducer::ConstructionResult
SurfaceOccurrenceComplexProducer::produce(
    const Eigen::MatrixXd &sourceVertices, const Eigen::MatrixXi &sourceFaces,
    const geometry::SurfacePhaseFrontProduct &phaseFront) {
  SurfaceOccurrenceComplexError error;
  if (phaseFront.cells().empty() || phaseFront.edges().empty()) {
    error.code = SurfaceOccurrenceComplexErrorCode::MissingAuthoritativePhaseFront;
    return error;
  }
  if (sourceVertices.cols() != 3 || sourceFaces.cols() != 3 ||
      phaseFront.sourceTopologyRegions().face_count() !=
          static_cast<std::size_t>(sourceFaces.rows())) {
    error.code =
        SurfaceOccurrenceComplexErrorCode::InvalidAuthoritativePhaseFrontSource;
    return error;
  }

  const std::set<authority::SourceEdgeTopologyKey> &hardFeatureEdges =
      phaseFront.hardFeatureEdges();
  const geometry::SourceChartTransitionGraph chartTransitions(
      sourceFaces, phaseFront.sourceTopologyRegions(), hardFeatureEdges);
  if (!chartTransitions.available()) {
    error.code = SurfaceOccurrenceComplexErrorCode::
        InvalidAuthoritativeSourceChartTransitions;
    return error;
  }
  const geometry::SurfacePointSourceSupportResolver supportResolver(
      sourceFaces,
      geometry::SurfacePointSourceSupportResolver::default_barycentric_tolerance());

  const auto exactSourceIncidenceByTopology =
      geometry::surface_cell_tracing_detail::edge_faces(sourceFaces);
  const auto sourceEdgeIndices =
      geometry::surface_cell_tracing_detail::edge_matching_indices(
          exactSourceIncidenceByTopology);
  std::map<authority::SourceEdgeTopologyKey, authority::InteriorTransitionId>
      sourceTransitionByTopology;
  for (const auto &[topology, transitionRow] : sourceEdgeIndices) {
    const auto transition = authority::InteriorTransitionId::from_index(
        transitionRow, sourceEdgeIndices.size());
    if (!transition) {
      error.code = SurfaceOccurrenceComplexErrorCode::SourceAuthorityMismatch;
      return error;
    }
    sourceTransitionByTopology.emplace(topology, transition.value());
  }

  std::map<authority::TopologyRegionId,
           const geometry::SurfaceTopologyRegion *>
      regionById;
  for (const geometry::SurfaceTopologyRegion &region :
       phaseFront.sourceTopologyRegions().regions()) {
    if (!regionById.emplace(region.id(), &region).second) {
      error.code = SurfaceOccurrenceComplexErrorCode::SourceAuthorityMismatch;
      return error;
    }
  }

  const auto source_face_id = [&](const int face)
      -> std::optional<authority::SourceFaceId> {
    const auto id = authority::SourceFaceId::from_index(
        face, static_cast<std::size_t>(sourceFaces.rows()));
    return id ? std::optional<authority::SourceFaceId>(id.value())
              : std::nullopt;
  };
  const auto make_surface_point = [&](const geometry::SurfaceTracePoint &trace) {
    geometry::SurfacePoint point;
    if (trace.face < 0 || trace.face >= sourceFaces.rows() ||
        !trace.barycentric.allFinite() ||
        std::abs(trace.barycentric.sum() - 1.0) > 1.0e-8 ||
        trace.barycentric.minCoeff() < -1.0e-8) {
      return point;
    }
    point.face = trace.face;
    point.component = -1;
    point.sheet = -1;
    point.barycentric = trace.barycentric.transpose();
    point.position =
        point.barycentric(0) *
            sourceVertices.row(sourceFaces(trace.face, 0)).transpose() +
        point.barycentric(1) *
            sourceVertices.row(sourceFaces(trace.face, 1)).transpose() +
        point.barycentric(2) *
            sourceVertices.row(sourceFaces(trace.face, 2)).transpose();
    point.squaredDistance = 0.0;
    return point;
  };

  using IsolationCertificateKey =
      std::pair<authority::TopologyRegionId, authority::SourceEdgeTopologyKey>;
  std::map<IsolationCertificateKey,
           const geometry::SurfaceIsolationSeamTransportCertificate *>
      isolationCertificateBySeam;
  for (const auto &certificate :
       phaseFront.isolationSeamTransportCertificates()) {
    if (!isolationCertificateBySeam
             .emplace(IsolationCertificateKey{certificate.region(),
                                              certificate.seam()},
                      &certificate)
             .second) {
      error.code = SurfaceOccurrenceComplexErrorCode::DuplicateIsolationEvidence;
      return error;
    }
  }

  std::map<authority::SourceEdgeTopologyKey, std::vector<int>> faceRowsByEdge;
  for (int face = 0; face < sourceFaces.rows(); ++face) {
    for (int edge = 0; edge < 3; ++edge) {
      const auto topology = authority::SourceEdgeTopologyKey::from_indices(
          sourceFaces(face, edge), sourceFaces(face, (edge + 1) % 3),
          static_cast<std::size_t>(sourceVertices.rows()));
      if (!topology) {
        error.code = SurfaceOccurrenceComplexErrorCode::SourceAuthorityMismatch;
        return error;
      }
      faceRowsByEdge[topology.value()].push_back(face);
    }
  }
  for (auto &[edge, faces] : faceRowsByEdge) {
    (void)edge;
    std::sort(faces.begin(), faces.end());
    faces.erase(std::unique(faces.begin(), faces.end()), faces.end());
  }

  const auto binding_for_row = [&](const int face,
                                   const authority::TopologyRegionId region)
      -> std::optional<CornerWedgeFaceBinding> {
    const auto faceId = source_face_id(face);
    const auto chart = chartTransitions.chart(face);
    if (!faceId.has_value() || !chart.has_value() ||
        phaseFront.sourceTopologyRegions().region_for_row(*faceId) != region) {
      return std::nullopt;
    }
    return CornerWedgeFaceBinding{
        phaseFront.sourceTopologyRegions().topology_for_row(*faceId),
        phaseFront.sourceTopologyRegions().sheet_for_row(*faceId),
        chart.value()};
  };
  const auto binding_component = [&](const CornerWedgeFaceBinding &binding)
      -> std::optional<geometry::SourceChartComponentIdentity> {
    const int componentIndex = chartTransitions.chart_component(binding.chart);
    if (componentIndex < 0) return std::nullopt;
    const auto &identity =
        chartTransitions.chart_component_identity(componentIndex);
    return identity.valid
               ? std::optional<geometry::SourceChartComponentIdentity>(identity)
               : std::nullopt;
  };
  const auto support_in_edge_closure = [](
      const authority::SourceSupport &support,
      const authority::SourceEdgeTopologyKey &edge) {
    if (const auto *vertex =
            std::get_if<authority::SourceVertexSupport>(&support)) {
      return vertex->vertex == edge.first() || vertex->vertex == edge.second();
    }
    if (const auto *edgeSupport =
            std::get_if<authority::SourceEdgeSupport>(&support)) {
      return edgeSupport->edge == edge;
    }
    return false;
  };
  const auto row_orients_edge = [&](const int face,
                                    const authority::SourceVertexId from,
                                    const authority::SourceVertexId to) {
    if (face < 0 || face >= sourceFaces.rows()) return false;
    for (int corner = 0; corner < 3; ++corner) {
      if (sourceFaces(face, corner) == static_cast<int>(from.index()) &&
          sourceFaces(face, (corner + 1) % 3) ==
              static_cast<int>(to.index())) {
        return true;
      }
    }
    return false;
  };
  const auto collinear_interior_binding = [&]
      (const geometry::SurfaceTraceSegment &segment,
       const authority::SourceEdgeTopologyKey &edge,
       const authority::TopologyRegionId region)
      -> std::optional<CornerWedgeFaceBinding> {
    const auto incidence = faceRowsByEdge.find(edge);
    if (incidence == faceRowsByEdge.end() || incidence->second.empty() ||
        incidence->second.size() > 2U) {
      return std::nullopt;
    }
    const auto parameter = [&](const Eigen::RowVector3d &barycentric)
        -> std::optional<double> {
      if (segment.face < 0 || segment.face >= sourceFaces.rows()) {
        return std::nullopt;
      }
      for (int corner = 0; corner < 3; ++corner) {
        if (sourceFaces(segment.face, corner) ==
            static_cast<int>(edge.second().index())) {
          return barycentric(corner);
        }
      }
      return std::nullopt;
    };
    const auto startParameter = parameter(segment.startBarycentric);
    const auto endParameter = parameter(segment.endBarycentric);
    if (!startParameter.has_value() || !endParameter.has_value() ||
        startParameter.value() == endParameter.value()) {
      return std::nullopt;
    }
    const authority::SourceVertexId from =
        endParameter.value() > startParameter.value() ? edge.first()
                                                       : edge.second();
    const authority::SourceVertexId to =
        endParameter.value() > startParameter.value() ? edge.second()
                                                       : edge.first();
    std::optional<CornerWedgeFaceBinding> selected;
    for (const int face : incidence->second) {
      if (!row_orients_edge(face, from, to)) continue;
      const auto candidate = binding_for_row(face, region);
      if (!candidate.has_value() || selected.has_value()) {
        return std::nullopt;
      }
      selected = candidate;
    }
    return selected;
  };
  const auto transition_between = [&]
      (const authority::TopologyRegionId region,
       const authority::SourceEdgeTopologyKey &seam,
       const CornerWedgeFaceBinding &from, const CornerWedgeFaceBinding &to,
       std::optional<geometry::CornerWedgeIsolationTransition> &transition)
      -> std::optional<SurfaceOccurrenceComplexErrorCode> {
    transition.reset();
    const auto certificate =
        isolationCertificateBySeam.find(IsolationCertificateKey{region, seam});
    if (certificate == isolationCertificateBySeam.end()) {
      return from.sheet == to.sheet
                 ? std::nullopt
                 : std::optional<SurfaceOccurrenceComplexErrorCode>(
                       SurfaceOccurrenceComplexErrorCode::MissingIsolationEvidence);
    }
    const auto &value = *certificate->second;
    const bool forward = from.face == value.firstFace() &&
                         to.face == value.secondFace() &&
                         from.sheet == value.firstSheet() &&
                         to.sheet == value.secondSheet();
    const bool reverse = from.face == value.secondFace() &&
                         to.face == value.firstFace() &&
                         from.sheet == value.secondSheet() &&
                         to.sheet == value.firstSheet();
    if (!forward && !reverse) {
      return SurfaceOccurrenceComplexErrorCode::MismatchedIsolationEvidence;
    }
    transition = geometry::CornerWedgeIsolationTransition{
        region, seam, from.sheet, to.sheet};
    return std::nullopt;
  };
  // Rejection-only source/sheet witness; no isolation decision uses this data.
  const auto isolation_binding_label = [&](const auto face, const auto sheet) {
    const auto row = phaseFront.sourceTopologyRegions().row_for_topology(face);
    return (row.has_value() ? std::to_string(row->index()) : "none") +
           "/" + std::to_string(sheet.index());
  };
  const auto isolation_side_site = [&](const char *site,
                                       const authority::TopologyRegionId region,
                                       const authority::SourceEdgeTopologyKey &seam,
                                       const CornerWedgeFaceBinding &from,
                                       const CornerWedgeFaceBinding &to,
                                       const authority::CellId cell) {
    std::string detail =
        std::string(site) + ";region=" + std::to_string(region.index()) +
        ";seam=" + std::to_string(seam.first().index()) + "," +
        std::to_string(seam.second().index()) +
        ";from=" + isolation_binding_label(from.face, from.sheet) +
        ";to=" + isolation_binding_label(to.face, to.sheet) + ";cert=";
    const auto certificate =
        isolationCertificateBySeam.find(IsolationCertificateKey{region, seam});
    if (certificate == isolationCertificateBySeam.end()) {
      detail += "none";
    } else {
      const auto &value = *certificate->second;
      detail += isolation_binding_label(value.firstFace(), value.firstSheet()) +
                "->" +
                isolation_binding_label(value.secondFace(), value.secondSheet());
    }
    return detail + ";cell=" + std::to_string(cell.index());
  };
  const auto append_transition = [](
      std::vector<geometry::CornerWedgeIsolationTransition> &target,
      const geometry::CornerWedgeIsolationTransition &transition) {
    if (target.empty() || target.back() != transition) {
      target.push_back(transition);
    }
  };
  const auto reverse_transition = [](
      const geometry::CornerWedgeIsolationTransition &transition) {
    return geometry::CornerWedgeIsolationTransition{
        transition.region, transition.seam, transition.toSheet,
        transition.fromSheet};
  };
  const auto make_trace_point = [&](const int face,
                                    const Eigen::RowVector3d &barycentric) {
    geometry::SurfaceTracePoint trace;
    trace.face = face;
    trace.barycentric = barycentric;
    return make_surface_point(trace);
  };

  std::vector<SurfaceOccurrenceCell> cells;
  std::vector<SurfaceOccurrence> occurrences;
  cells.reserve(phaseFront.cells().size());
  occurrences.reserve(phaseFront.cells().size() * 4U);
  std::map<authority::CellId, std::array<authority::OccurrenceId, 4>>
      occurrenceIdsByCell;

  for (const geometry::SurfacePhaseFrontCell &cell : phaseFront.cells()) {
    const auto region = regionById.find(cell.sourceTopologyRegion);
    if (!cell.orientationValidated || region == regionById.end()) {
      error.code = SurfaceOccurrenceComplexErrorCode::MissingCellOwnership;
      error.cell = cell.id;
      return error;
    }

    std::array<authority::OccurrenceId, 4> cornerOccurrences = {
        authority::OccurrenceId::from_cell_corner(cell.id, 0).value(),
        authority::OccurrenceId::from_cell_corner(cell.id, 1).value(),
        authority::OccurrenceId::from_cell_corner(cell.id, 2).value(),
        authority::OccurrenceId::from_cell_corner(cell.id, 3).value()};
    if (!occurrenceIdsByCell.emplace(cell.id, cornerOccurrences).second) {
      error.code = SurfaceOccurrenceComplexErrorCode::DuplicateCellOwnership;
      error.cell = cell.id;
      return error;
    }

    std::array<std::pair<authority::OccurrenceId, authority::OccurrenceId>, 4>
        directedSides = {
            std::pair{cornerOccurrences[0], cornerOccurrences[1]},
            std::pair{cornerOccurrences[1], cornerOccurrences[2]},
            std::pair{cornerOccurrences[2], cornerOccurrences[3]},
            std::pair{cornerOccurrences[3], cornerOccurrences[0]}};
    std::array<SurfaceOccurrenceDirectedSideAuthority, 4> sideAuthority;

    for (int side = 0; side < 4; ++side) {
      const auto &path = cell.boundaryPaths[static_cast<std::size_t>(side)];
      auto &published = sideAuthority[static_cast<std::size_t>(side)];
      for (const geometry::SurfaceTraceSegment &segment : path) {
        const geometry::SurfacePoint startPoint =
            make_trace_point(segment.face, segment.startBarycentric);
        const geometry::SurfacePoint endPoint =
            make_trace_point(segment.face, segment.endBarycentric);
        if (!startPoint.valid() || !endPoint.valid() ||
            !startPoint.position.allFinite() || !endPoint.position.allFinite()) {
          error.code = SurfaceOccurrenceComplexErrorCode::InvalidDirectedSideCycle;
          error.cell = cell.id;
          return error;
        }
        if ((endPoint.position - startPoint.position).squaredNorm() == 0.0) {
          continue;
        }
        const Eigen::RowVector3d midpointBarycentric =
            0.5 * (segment.startBarycentric + segment.endBarycentric);
        const geometry::SurfacePoint midpoint =
            make_trace_point(segment.face, midpointBarycentric);
        const auto startSupport = supportResolver.resolve(startPoint);
        const auto endSupport = supportResolver.resolve(endPoint);
        const auto midpointSupport = supportResolver.resolve(midpoint);
        if (!startSupport.valid() || !startSupport.identity.has_value() ||
            !endSupport.valid() || !endSupport.identity.has_value() ||
            !midpointSupport.valid() || !midpointSupport.identity.has_value()) {
          error.code = SurfaceOccurrenceComplexErrorCode::InvalidWedgeAuthority;
          error.cell = cell.id;
          return error;
        }

        std::optional<authority::SourceEdgeTopologyKey> collinearEdge;
        if (const auto *edge = std::get_if<authority::SourceEdgeSupport>(
                &midpointSupport.identity.value());
            edge != nullptr &&
            support_in_edge_closure(startSupport.identity.value(), edge->edge) &&
            support_in_edge_closure(endSupport.identity.value(), edge->edge)) {
          collinearEdge = edge->edge;
        }

        const auto segmentBinding =
            binding_for_row(segment.face, cell.sourceTopologyRegion);
        const auto interiorBinding =
            collinearEdge.has_value()
                ? collinear_interior_binding(segment, collinearEdge.value(),
                                             cell.sourceTopologyRegion)
                : segmentBinding;
        if (!segmentBinding.has_value() || !interiorBinding.has_value()) {
          error.code = SurfaceOccurrenceComplexErrorCode::InvalidWedgeAuthority;
          error.cell = cell.id;
          return error;
        }

        std::vector<geometry::CornerWedgeIsolationTransition> segmentTransitions;
        CornerWedgeFaceBinding currentBinding = segmentBinding.value();
        const auto orientedSteps = segment.entryRoute.oriented_steps();
        for (auto stepIt = orientedSteps.rbegin();
             stepIt != orientedSteps.rend(); ++stepIt) {
          const authority::TransitionStep &step = *stepIt;
          if (step.kind() != authority::TransitionStepKind::Interior ||
              !step.interior().has_value()) {
            error.code = SurfaceOccurrenceComplexErrorCode::InvalidWedgeAuthority;
            error.cell = cell.id;
            return error;
          }
          const auto incidence = faceRowsByEdge.find(step.topology());
          if (incidence == faceRowsByEdge.end() || incidence->second.size() != 2U) {
            error.code = SurfaceOccurrenceComplexErrorCode::UnsupportedSingularWedge;
            error.cell = cell.id;
            return error;
          }
          const auto currentRow =
              phaseFront.sourceTopologyRegions().row_for_topology(
                  currentBinding.face);
          if (!currentRow.has_value()) {
            error.code = SurfaceOccurrenceComplexErrorCode::InvalidWedgeAuthority;
            error.cell = cell.id;
            return error;
          }
          const int current = static_cast<int>(currentRow->index());
          const int previous = incidence->second[0] == current
                                   ? incidence->second[1]
                                   : incidence->second[1] == current
                                         ? incidence->second[0]
                                         : -1;
          const auto previousBinding =
              previous >= 0
                  ? binding_for_row(previous, cell.sourceTopologyRegion)
                  : std::nullopt;
          if (!previousBinding.has_value()) {
            error.code = SurfaceOccurrenceComplexErrorCode::UnsupportedSingularWedge;
            error.cell = cell.id;
            return error;
          }
          std::optional<geometry::CornerWedgeIsolationTransition> crossing;
          const auto transitionError = transition_between(
              cell.sourceTopologyRegion, step.topology(), previousBinding.value(),
              currentBinding, crossing);
          if (crossing.has_value()) {
            segmentTransitions.push_back(crossing.value());
          } else if (transitionError.has_value()) {
            error.code = transitionError.value();
            error.cell = cell.id;
            error.isolationSite = isolation_side_site(
                "side-step", cell.sourceTopologyRegion, step.topology(),
                previousBinding.value(), currentBinding, cell.id);
            return error;
          }
          currentBinding = previousBinding.value();
        }
        std::reverse(segmentTransitions.begin(), segmentTransitions.end());

        if (collinearEdge.has_value()) {
          const auto incidence = faceRowsByEdge.find(collinearEdge.value());
          if (incidence == faceRowsByEdge.end() || incidence->second.empty() ||
              incidence->second.size() > 2U) {
            error.code = SurfaceOccurrenceComplexErrorCode::UnsupportedSingularWedge;
            error.cell = cell.id;
            return error;
          }
          if (hardFeatureEdges.count(collinearEdge.value()) == 0U &&
              incidence->second.size() == 2U) {
            const auto selectedRow =
                phaseFront.sourceTopologyRegions().row_for_topology(
                    interiorBinding->face);
            const int selected = selectedRow.has_value()
                                     ? static_cast<int>(selectedRow->index())
                                     : -1;
            const int other = incidence->second[0] == selected
                                  ? incidence->second[1]
                                  : incidence->second[1] == selected
                                        ? incidence->second[0]
                                        : -1;
            const auto oppositeBinding =
                other >= 0
                    ? binding_for_row(other, cell.sourceTopologyRegion)
                    : std::nullopt;
            if (oppositeBinding.has_value()) {
              std::optional<geometry::CornerWedgeIsolationTransition> crossing;
              const auto transitionError = transition_between(
                  cell.sourceTopologyRegion, collinearEdge.value(),
                  interiorBinding.value(), oppositeBinding.value(), crossing);
              if (crossing.has_value()) {
                append_transition(segmentTransitions, crossing.value());
              } else if (transitionError.has_value()) {
                error.code = transitionError.value();
                error.cell = cell.id;
                error.isolationSite = isolation_side_site(
                    "side-collinear", cell.sourceTopologyRegion,
                    collinearEdge.value(), interiorBinding.value(),
                    oppositeBinding.value(), cell.id);
                return error;
              }
            }
          }
        }

        SurfaceOccurrenceSideSpan span{midpointSupport.identity.value(),
                                       interiorBinding.value(), collinearEdge,
                                       segmentTransitions};
        const bool extendsPrevious =
            !published.spans.empty() &&
            published.spans.back().support == span.support &&
            published.spans.back().interiorBinding == span.interiorBinding &&
            published.spans.back().collinearEdge == span.collinearEdge;
        if (extendsPrevious) {
          for (const auto &transition : span.isolationTransitions) {
            append_transition(published.spans.back().isolationTransitions,
                              transition);
          }
        } else {
          published.spans.push_back(std::move(span));
        }
      }
      if (published.spans.empty()) {
        error.code = SurfaceOccurrenceComplexErrorCode::InvalidDirectedSideCycle;
        error.cell = cell.id;
        return error;
      }
      for (const auto &span : published.spans) {
        for (const auto &transition : span.isolationTransitions) {
          append_transition(published.isolationEvidence, transition);
        }
      }
    }

    cells.emplace_back(cell.id, cornerOccurrences, directedSides, sideAuthority);

    for (int corner = 0; corner < 4; ++corner) {
      const std::size_t cornerIndex = static_cast<std::size_t>(corner);
      const geometry::SurfaceTracePoint &canonicalTrace =
          cell.corners[cornerIndex];
      geometry::SurfacePoint canonicalPoint = make_surface_point(canonicalTrace);
      const auto canonicalSupport = supportResolver.resolve(canonicalPoint);
      const geometry::LocalLatticeState &lattice = cell.lattice[cornerIndex];
      const auto selectedFaceId = source_face_id(canonicalTrace.face);
      if (!canonicalPoint.valid() || !canonicalPoint.position.allFinite() ||
          !canonicalSupport.valid() || !canonicalSupport.identity.has_value() ||
          !lattice.sourceChart.has_value() || !selectedFaceId.has_value()) {
        error.code = SurfaceOccurrenceComplexErrorCode::InvalidCornerAuthority;
        error.cell = cell.id;
        error.occurrence = cornerOccurrences[cornerIndex];
        return error;
      }
      const authority::SourceFaceTopologyKey selectedFace =
          phaseFront.sourceTopologyRegions().topology_for_row(*selectedFaceId);

      const auto &incomingSide = sideAuthority[(cornerIndex + 3U) % 4U];
      const auto &outgoingSide = sideAuthority[cornerIndex];
      if (incomingSide.spans.empty() || outgoingSide.spans.empty()) {
        error.code = SurfaceOccurrenceComplexErrorCode::InvalidWedgeAuthority;
        error.cell = cell.id;
        error.occurrence = cornerOccurrences[cornerIndex];
        return error;
      }
      const CornerWedgeFaceBinding incoming =
          incomingSide.spans.back().interiorBinding;
      const CornerWedgeFaceBinding outgoing =
          outgoingSide.spans.front().interiorBinding;

      std::vector<CornerWedgeFaceBinding> wedgeBindings;
      std::vector<geometry::CornerWedgeIsolationTransition> traversalTransitions;
      const authority::SourceSupport &support = canonicalSupport.identity.value();
      if (const auto *faceSupport =
              std::get_if<authority::SourceFaceInteriorSupport>(&support)) {
        if (incoming.face != faceSupport->face ||
            outgoing.face != faceSupport->face) {
          error.code = SurfaceOccurrenceComplexErrorCode::InvalidWedgeAuthority;
          error.cell = cell.id;
          error.occurrence = cornerOccurrences[cornerIndex];
          return error;
        }
        wedgeBindings.push_back(outgoing);
      } else if (const auto *edgeSupport =
                     std::get_if<authority::SourceEdgeSupport>(&support)) {
        const auto incidence = faceRowsByEdge.find(edgeSupport->edge);
        if (incidence == faceRowsByEdge.end() || incidence->second.empty() ||
            incidence->second.size() > 2U) {
          error.code = SurfaceOccurrenceComplexErrorCode::UnsupportedSingularWedge;
          error.cell = cell.id;
          error.occurrence = cornerOccurrences[cornerIndex];
          return error;
        }
        wedgeBindings.push_back(outgoing);
        if (incoming.face != outgoing.face) {
          if (hardFeatureEdges.count(edgeSupport->edge) != 0U) {
            error.code =
                SurfaceOccurrenceComplexErrorCode::UnsupportedHardRailSeamWedge;
            error.cell = cell.id;
            error.occurrence = cornerOccurrences[cornerIndex];
            return error;
          }
          wedgeBindings.push_back(incoming);
          std::optional<geometry::CornerWedgeIsolationTransition> crossing;
          const auto transitionError = transition_between(
              cell.sourceTopologyRegion, edgeSupport->edge, outgoing, incoming,
              crossing);
          if (crossing.has_value()) {
            traversalTransitions.push_back(crossing.value());
          } else if (transitionError.has_value()) {
            error.code = transitionError.value();
            error.cell = cell.id;
            error.occurrence = cornerOccurrences[cornerIndex];
            error.isolationSite = isolation_side_site(
                "wedge-edge", cell.sourceTopologyRegion, edgeSupport->edge,
                outgoing, incoming, cell.id);
            return error;
          }
        }
      } else if (const auto *vertexSupport =
                     std::get_if<authority::SourceVertexSupport>(&support)) {
        wedgeBindings.push_back(outgoing);
        CornerWedgeFaceBinding current = outgoing;
        std::set<authority::SourceFaceTopologyKey> visited{current.face};
        while (current.face != incoming.face) {
          const auto row = phaseFront.sourceTopologyRegions().row_for_topology(
              current.face);
          if (!row.has_value()) {
            error.code = SurfaceOccurrenceComplexErrorCode::InvalidWedgeAuthority;
            error.cell = cell.id;
            error.occurrence = cornerOccurrences[cornerIndex];
            return error;
          }
          const int face = static_cast<int>(row->index());
          int vertexCorner = -1;
          for (int local = 0; local < 3; ++local) {
            if (sourceFaces(face, local) ==
                static_cast<int>(vertexSupport->vertex.index())) {
              vertexCorner = local;
              break;
            }
          }
          if (vertexCorner < 0) {
            error.code = SurfaceOccurrenceComplexErrorCode::InvalidWedgeAuthority;
            error.cell = cell.id;
            error.occurrence = cornerOccurrences[cornerIndex];
            return error;
          }
          const int previousVertex = sourceFaces(face, (vertexCorner + 2) % 3);
          const auto crossingEdge = authority::SourceEdgeTopologyKey::from_indices(
              previousVertex, static_cast<int>(vertexSupport->vertex.index()),
              static_cast<std::size_t>(sourceVertices.rows()));
          if (!crossingEdge) {
            error.code = SurfaceOccurrenceComplexErrorCode::InvalidWedgeAuthority;
            error.cell = cell.id;
            error.occurrence = cornerOccurrences[cornerIndex];
            return error;
          }
          if (hardFeatureEdges.count(crossingEdge.value()) != 0U) {
            error.code =
                SurfaceOccurrenceComplexErrorCode::UnsupportedHardRailSeamWedge;
            error.cell = cell.id;
            error.occurrence = cornerOccurrences[cornerIndex];
            return error;
          }
          const auto incidence = faceRowsByEdge.find(crossingEdge.value());
          if (incidence == faceRowsByEdge.end() || incidence->second.size() != 2U) {
            error.code = SurfaceOccurrenceComplexErrorCode::UnsupportedSingularWedge;
            error.cell = cell.id;
            error.occurrence = cornerOccurrences[cornerIndex];
            return error;
          }
          const int nextFace = incidence->second[0] == face
                                   ? incidence->second[1]
                                   : incidence->second[1] == face
                                         ? incidence->second[0]
                                         : -1;
          const auto next = nextFace >= 0
                                ? binding_for_row(nextFace,
                                                  cell.sourceTopologyRegion)
                                : std::nullopt;
          if (!next.has_value() || !visited.insert(next->face).second) {
            error.code = SurfaceOccurrenceComplexErrorCode::UnsupportedSingularWedge;
            error.cell = cell.id;
            error.occurrence = cornerOccurrences[cornerIndex];
            return error;
          }
          std::optional<geometry::CornerWedgeIsolationTransition> crossing;
          const auto transitionError = transition_between(
              cell.sourceTopologyRegion, crossingEdge.value(), current,
              next.value(), crossing);
          if (crossing.has_value()) {
            traversalTransitions.push_back(crossing.value());
          } else if (transitionError.has_value()) {
            error.code = transitionError.value();
            error.cell = cell.id;
            error.occurrence = cornerOccurrences[cornerIndex];
            error.isolationSite = isolation_side_site(
                "wedge-fan", cell.sourceTopologyRegion, crossingEdge.value(),
                current, next.value(), cell.id);
            return error;
          }
          current = next.value();
          wedgeBindings.push_back(current);
        }
      }

      if (wedgeBindings.empty()) {
        error.code = SurfaceOccurrenceComplexErrorCode::InvalidWedgeAuthority;
        error.cell = cell.id;
        error.occurrence = cornerOccurrences[cornerIndex];
        return error;
      }
      const auto wedgeComponent = binding_component(wedgeBindings.front());
      if (!wedgeComponent.has_value() ||
          std::any_of(wedgeBindings.begin(), wedgeBindings.end(),
                      [&](const CornerWedgeFaceBinding &binding) {
                        const auto component = binding_component(binding);
                        return !component.has_value() ||
                               component.value() != wedgeComponent.value();
                      })) {
        error.code = SurfaceOccurrenceComplexErrorCode::UnsupportedSingularWedge;
        error.cell = cell.id;
        error.occurrence = cornerOccurrences[cornerIndex];
        return error;
      }

      std::vector<authority::IsolationSheetId> wedgeSheets;
      wedgeSheets.reserve(wedgeBindings.size());
      for (const auto &binding : wedgeBindings) {
        wedgeSheets.push_back(binding.sheet);
      }
      std::sort(wedgeSheets.begin(), wedgeSheets.end());
      wedgeSheets.erase(std::unique(wedgeSheets.begin(), wedgeSheets.end()),
                        wedgeSheets.end());
      if (wedgeSheets.empty()) {
        error.code = SurfaceOccurrenceComplexErrorCode::InvalidWedgeAuthority;
        error.cell = cell.id;
        error.occurrence = cornerOccurrences[cornerIndex];
        return error;
      }

      std::vector<geometry::CornerWedgeIsolationTransition> wedgeEvidence;
      for (auto transition = traversalTransitions.rbegin();
           transition != traversalTransitions.rend(); ++transition) {
        append_transition(wedgeEvidence, reverse_transition(*transition));
      }
      occurrences.emplace_back(
          cornerOccurrences[cornerIndex], std::move(canonicalPoint), support,
          wedgeComponent.value(), cell.sourceTopologyRegion,
          std::move(wedgeSheets), std::move(wedgeBindings),
          CornerPlacementProvenance{selectedFace, lattice},
          std::move(wedgeEvidence));
    }
  }

  std::map<authority::CellId, const SurfaceOccurrenceCell *> publishedCellById;
  for (const SurfaceOccurrenceCell &cell : cells) {
    publishedCellById.emplace(cell.id, &cell);
  }
  std::map<authority::OccurrenceId, const SurfaceOccurrence *>
      publishedOccurrenceById;
  for (const SurfaceOccurrence &occurrence : occurrences) {
    publishedOccurrenceById.emplace(occurrence.id, &occurrence);
  }
  const auto endpoint_face_gauge =
      [&](const authority::OccurrenceId occurrence)
      -> std::optional<SurfaceOccurrenceEndpointFaceGaugeAuthority> {
    const auto found = publishedOccurrenceById.find(occurrence);
    if (found == publishedOccurrenceById.end()) return std::nullopt;
    const auto &gauges = phaseFront.sourceFaceBranchRotations();
    if (gauges.size() != static_cast<std::size_t>(sourceFaces.rows())) {
      return std::nullopt;
    }
    const auto row = phaseFront.sourceTopologyRegions().row_for_topology(
        found->second->placement.selectedFace);
    if (!row.has_value() || row->index() >= gauges.size()) return std::nullopt;
    const int gauge = gauges[static_cast<std::size_t>(row->index())];
    if (gauge < 0 || gauge >= 4) return std::nullopt;
    return SurfaceOccurrenceEndpointFaceGaugeAuthority{
        found->second->placement.selectedFace,
        authority::QuarterTurn::from_integer(gauge)};
  };
  const auto seam_transport_certificate =
      [&](const SurfaceOccurrence &firstOccurrence,
          const SurfaceOccurrence &secondOccurrence,
          const SurfaceOccurrenceSideSpan &firstSpan,
          const SurfaceOccurrenceSideSpan &secondSpan)
      -> std::optional<geometry::SurfaceIsolationSeamTransportCertificate> {
    std::optional<geometry::SurfaceIsolationSeamTransportCertificate> selected;
    for (const auto &certificate :
         phaseFront.isolationSeamTransportCertificates()) {
      if (!certified_seam_direction(firstOccurrence, secondOccurrence,
                                    firstSpan, secondSpan, certificate)
               .has_value()) {
        continue;
      }
      if (selected.has_value()) return std::nullopt; // Ambiguous owner.
      selected = certificate;
    }
    return selected;
  };
  const auto side_authority_for_front_edge =
      [&](const int frontEdge)
      -> const SurfaceOccurrenceDirectedSideAuthority * {
    if (frontEdge < 0 ||
        frontEdge >= static_cast<int>(phaseFront.edges().size())) {
      return nullptr;
    }
    const auto &edge = phaseFront.edges()[static_cast<std::size_t>(frontEdge)];
    const auto cell = publishedCellById.find(edge.filledCell);
    if (cell == publishedCellById.end() || edge.filledSide < 0 ||
        edge.filledSide >= 4) {
      return nullptr;
    }
    return &cell->second->directedSideAuthority[static_cast<std::size_t>(
        edge.filledSide)];
  };
  const auto endpoint_span_for_front_edge =
      [&](const int frontEdge, const authority::OccurrenceId occurrence)
      -> const SurfaceOccurrenceSideSpan * {
    if (frontEdge < 0 ||
        frontEdge >= static_cast<int>(phaseFront.edges().size())) {
      return nullptr;
    }
    const auto &edge = phaseFront.edges()[static_cast<std::size_t>(frontEdge)];
    const auto cell = publishedCellById.find(edge.filledCell);
    if (cell == publishedCellById.end() || edge.filledSide < 0 ||
        edge.filledSide >= 4) {
      return nullptr;
    }
    const std::size_t side = static_cast<std::size_t>(edge.filledSide);
    const auto &sideAuthority = cell->second->directedSideAuthority[side];
    if (sideAuthority.spans.empty()) return nullptr;
    if (cell->second->directedSides[side].first == occurrence) {
      return &sideAuthority.spans.front();
    }
    if (cell->second->directedSides[side].second == occurrence) {
      return &sideAuthority.spans.back();
    }
    return nullptr;
  };
  std::map<authority::PeriodicRelationId,
           const geometry::SurfacePeriodicHolonomy *>
      periodicRelationById;
  for (const auto &relation : phaseFront.periodicHolonomies()) {
    periodicRelationById.emplace(relation.id(), &relation);
  }
  const auto coordinate_scale_action_matches =
      [&](const geometry::LocalLatticeState &first,
          const geometry::LocalLatticeState &second,
          const authority::GridAutomorphism &action) {
        // A coordinate image outside the signed 64-bit range cannot equal a
        // stored coordinate, so a refused apply is a mismatch.
        const auto image = action.checked_apply(first.latticeCoordinate);
        return image.has_value() && image.value() == second.latticeCoordinate &&
               first.scaleLevel == second.scaleLevel;
      };
  const auto relation_state_action_matches =
      [&](const geometry::SurfacePeriodicRelationEndpointState &first,
          const geometry::SurfacePeriodicRelationEndpointState &second,
          const authority::GridAutomorphism &action) {
        const auto image = action.checked_apply(first.latticeCoordinate);
        return image.has_value() && image.value() == second.latticeCoordinate &&
               compose(action.rotation, first.branchRotation) ==
                   second.branchRotation &&
               first.scaleLevel == second.scaleLevel;
      };
  const auto periodic_endpoint_gauge = [&](
      const geometry::LocalLatticeState &placement,
      const geometry::SurfaceSharedBoundaryInterval &interval,
      const authority::QuarterTurn relationRotation,
      const geometry::SurfacePeriodicRelationEndpointState &published)
      -> std::optional<authority::GridAutomorphism> {
    const auto relationState = geometry::make_periodic_relation_endpoint_state(
        placement, interval, relationRotation, published.branchAuthority);
    if (!relationState.has_value() || relationState.value() != published) {
      return std::nullopt;
    }
    // Placement lattice coordinates live in the gauge-free regional chart;
    // only the branch label carries the local source-face gauge. Strip that
    // gauge so the coordinate gauge is the relation turn alone (G3, RA-168).
    const authority::QuarterTurn placementBranch =
        authority::QuarterTurn::from_integer(placement.branchRotation);
    const authority::QuarterTurn cutPlacementBranch = compose(
        published.branchAuthority.localFaceBranchRotation.inverse(),
        placementBranch);
    const authority::QuarterTurn gaugeRotation =
        compose(relationState->branchRotation, cutPlacementBranch.inverse());
    // A gauge shift outside the signed 64-bit range has no value, so the gauge
    // is refused like any other gauge that does not close.
    const auto rotatedPlacement =
        authority::checked_rotate(gaugeRotation, placement.latticeCoordinate);
    if (!rotatedPlacement) return std::nullopt;
    const auto gaugeShift = authority::checked_subtract(
        relationState->latticeCoordinate, rotatedPlacement.value());
    if (!gaugeShift) return std::nullopt;
    const authority::GridAutomorphism gauge{gaugeRotation, gaugeShift.value()};
    const auto image = gauge.checked_apply(placement.latticeCoordinate);
    if (!image.has_value() || image.value() != relationState->latticeCoordinate ||
        compose(gauge.rotation, cutPlacementBranch) !=
            relationState->branchRotation ||
        placement.scaleLevel != relationState->scaleLevel) {
      return std::nullopt;
    }
    return gauge;
  };
  const auto periodic_placement_transport = [&](
      const geometry::SurfaceFrontEdge &forward,
      const geometry::SurfaceFrontEdge &reverse,
      const authority::GridAutomorphism &semanticAction)
      -> std::optional<authority::GridAutomorphism> {
    if (!forward.sharedBoundaryInterval.has_value() ||
        !reverse.sharedBoundaryInterval.has_value() ||
        !forward.periodicFromLattice.has_value() ||
        !forward.periodicToLattice.has_value() ||
        !reverse.periodicFromLattice.has_value() ||
        !reverse.periodicToLattice.has_value()) {
      return std::nullopt;
    }
    const auto forwardFromGauge = periodic_endpoint_gauge(
        forward.fromLattice, *forward.sharedBoundaryInterval,
        semanticAction.rotation, *forward.periodicFromLattice);
    const auto forwardToGauge = periodic_endpoint_gauge(
        forward.toLattice, *forward.sharedBoundaryInterval,
        semanticAction.rotation, *forward.periodicToLattice);
    const auto reverseFromGauge = periodic_endpoint_gauge(
        reverse.fromLattice, *reverse.sharedBoundaryInterval,
        semanticAction.rotation, *reverse.periodicFromLattice);
    const auto reverseToGauge = periodic_endpoint_gauge(
        reverse.toLattice, *reverse.sharedBoundaryInterval,
        semanticAction.rotation, *reverse.periodicToLattice);
    if (!forwardFromGauge.has_value() || !forwardToGauge.has_value() ||
        !reverseFromGauge.has_value() || !reverseToGauge.has_value()) {
      return std::nullopt;
    }

    // A transport outside the signed 64-bit range has no value, so the
    // placement is refused.
    const auto gauged_placement_transport =
        [&](const authority::GridAutomorphism &reverseGauge,
            const authority::GridAutomorphism &forwardGauge)
        -> std::optional<authority::GridAutomorphism> {
      const auto inverted = reverseGauge.checked_inverse();
      if (!inverted) return std::nullopt;
      const auto inner = authority::checked_compose(semanticAction, forwardGauge);
      if (!inner) return std::nullopt;
      const auto transport =
          authority::checked_compose(inverted.value(), inner.value());
      if (!transport) return std::nullopt;
      return transport.value();
    };
    const auto fromTransport =
        gauged_placement_transport(*reverseToGauge, *forwardFromGauge);
    const auto toTransport =
        gauged_placement_transport(*reverseFromGauge, *forwardToGauge);
    if (!fromTransport.has_value() || !toTransport.has_value() ||
        *fromTransport != *toTransport) {
      return std::nullopt;
    }
    return fromTransport;
  };

  std::vector<SurfaceOccurrenceRelation> relations;
  relations.reserve(phaseFront.edges().size());
  for (int edgeIndex = 0;
       edgeIndex < static_cast<int>(phaseFront.edges().size()); ++edgeIndex) {
    const geometry::SurfaceFrontEdge &first =
        phaseFront.edges()[static_cast<std::size_t>(edgeIndex)];
    if (first.oppositeEdge < 0 || edgeIndex > first.oppositeEdge) continue;
    if (first.oppositeEdge >= static_cast<int>(phaseFront.edges().size())) {
      error.code = SurfaceOccurrenceComplexErrorCode::RelationEndpointMissing;
      return error;
    }
    const geometry::SurfaceFrontEdge &second =
        phaseFront.edges()[static_cast<std::size_t>(first.oppositeEdge)];
    const auto firstCell = occurrenceIdsByCell.find(first.filledCell);
    const auto secondCell = occurrenceIdsByCell.find(second.filledCell);
    if (firstCell == occurrenceIdsByCell.end() ||
        secondCell == occurrenceIdsByCell.end() || first.filledSide < 0 ||
        first.filledSide >= 4 || second.filledSide < 0 ||
        second.filledSide >= 4) {
      error.code = SurfaceOccurrenceComplexErrorCode::RelationEndpointMissing;
      return error;
    }

    SurfaceOccurrenceRelationKind relationKind;
    std::optional<authority::HardRailId> hardRail;
    std::optional<authority::PeriodicRelationId> periodicRelation;
    if (first.boundaryKind != second.boundaryKind) {
      error.code = SurfaceOccurrenceComplexErrorCode::RelationKindMismatch;
      return error;
    }
    if (first.boundaryKind ==
        geometry::SurfaceFrontBoundaryKind::OrdinaryInterior) {
      if (first.railId.has_value() || second.railId.has_value() ||
          first.periodicRelation.has_value() ||
          second.periodicRelation.has_value()) {
        error.code = SurfaceOccurrenceComplexErrorCode::RelationKindMismatch;
        return error;
      }
      relationKind = SurfaceOccurrenceRelationKind::OrdinaryFront;
    } else if (first.boundaryKind ==
               geometry::SurfaceFrontBoundaryKind::HardRail) {
      if (!exact_interior_route_valid(first.route, exactSourceIncidenceByTopology,
                                      sourceTransitionByTopology) ||
          !exact_interior_route_valid(second.route, exactSourceIncidenceByTopology,
                                      sourceTransitionByTopology)) {
        error.code =
            SurfaceOccurrenceComplexErrorCode::HardRailRouteAuthorityInvalid;
        return error;
      }
      if (!first.railId.has_value() || !second.railId.has_value()) {
        error.code = SurfaceOccurrenceComplexErrorCode::HardRailOwnerMissing;
        return error;
      }
      if (first.railId != second.railId) {
        error.code = SurfaceOccurrenceComplexErrorCode::HardRailOwnerMismatch;
        return error;
      }
      if (first.sourceTopologyRegion == second.sourceTopologyRegion) {
        error.code = SurfaceOccurrenceComplexErrorCode::HardRailRegionMismatch;
        return error;
      }
      if (first.route != second.route.reversed()) {
        error.code = SurfaceOccurrenceComplexErrorCode::HardRailRouteMismatch;
        return error;
      }
      if (std::any_of(first.route.steps().begin(), first.route.steps().end(),
                      [&](const authority::TransitionStep &step) {
                        return !hardFeatureEdges.contains(step.topology());
                      })) {
        error.code = SurfaceOccurrenceComplexErrorCode::InvalidHardRailAuthority;
        return error;
      }
      hardRail = first.railId;
      relationKind = SurfaceOccurrenceRelationKind::HardRail;
    } else if (first.boundaryKind ==
               geometry::SurfaceFrontBoundaryKind::PeriodicCut) {
      if (!first.periodicRelation.has_value() ||
          !second.periodicRelation.has_value() ||
          first.periodicRelation != second.periodicRelation) {
        error.code = SurfaceOccurrenceComplexErrorCode::PeriodicOwnerMismatch;
        return error;
      }
      periodicRelation = first.periodicRelation;
      relationKind = SurfaceOccurrenceRelationKind::Periodic;
    } else {
      error.code = SurfaceOccurrenceComplexErrorCode::UnownedRelation;
      return error;
    }

    const std::size_t firstSide = static_cast<std::size_t>(first.filledSide);
    const std::size_t secondSide = static_cast<std::size_t>(second.filledSide);
    const std::array<std::pair<authority::OccurrenceId, authority::OccurrenceId>,
                     2>
        endpointPairs = {
            std::pair{firstCell->second[firstSide],
                      secondCell->second[(secondSide + 1U) % 4U]},
            std::pair{firstCell->second[(firstSide + 1U) % 4U],
                      secondCell->second[secondSide]}};
    geometry::PureQuadEquivalenceProvenance sharedEquivalence;
    sharedEquivalence.firstFrontEdge = edgeIndex;
    sharedEquivalence.secondFrontEdge = first.oppositeEdge;
    std::optional<authority::GridAutomorphism> storageTransport;
    std::optional<authority::GridAutomorphism> storageRelationValue;
    std::optional<geometry::SelectedRelationKind> selectedKind;
    bool exactA3PeriodicAuthority = false;
    if (relationKind == SurfaceOccurrenceRelationKind::OrdinaryFront) {
      sharedEquivalence.kind = geometry::PureQuadEquivalenceKind::OrdinaryFront;
      const auto *frontSide = side_authority_for_front_edge(edgeIndex);
      if (frontSide != nullptr) {
        sharedEquivalence.isolationTransitions = frontSide->isolationEvidence;
        for (const auto &transition : sharedEquivalence.isolationTransitions) {
          sharedEquivalence.isolationSeams.push_back(transition.seam);
        }
        std::sort(sharedEquivalence.isolationSeams.begin(),
                  sharedEquivalence.isolationSeams.end());
        sharedEquivalence.isolationSeams.erase(
            std::unique(sharedEquivalence.isolationSeams.begin(),
                        sharedEquivalence.isolationSeams.end()),
            sharedEquivalence.isolationSeams.end());
      }
      storageTransport = authority::GridAutomorphism::identity();
      storageRelationValue = authority::GridAutomorphism::identity();
    } else if (relationKind == SurfaceOccurrenceRelationKind::HardRail) {
      sharedEquivalence.kind = geometry::PureQuadEquivalenceKind::HardRail;
      sharedEquivalence.railId = hardRail;
      sharedEquivalence.route = first.route;
      const auto routeAction = first.route.composed_transport();
      if (!routeAction.has_value()) {
        error.code = SurfaceOccurrenceComplexErrorCode::HardRailTransportMismatch;
        return error;
      }
      sharedEquivalence.action = routeAction.value();
      storageRelationValue = sharedEquivalence.action;

      const auto firstFrom = publishedOccurrenceById.find(endpointPairs[0].first);
      const auto firstTo = publishedOccurrenceById.find(endpointPairs[1].first);
      const auto secondTo = publishedOccurrenceById.find(endpointPairs[0].second);
      const auto secondFrom = publishedOccurrenceById.find(endpointPairs[1].second);
      if (firstFrom == publishedOccurrenceById.end() ||
          firstTo == publishedOccurrenceById.end() ||
          secondTo == publishedOccurrenceById.end() ||
          secondFrom == publishedOccurrenceById.end()) {
        error.code = SurfaceOccurrenceComplexErrorCode::RelationEndpointMissing;
        return error;
      }
      const auto &firstFromState = firstFrom->second->placement.lattice;
      const auto &firstToState = firstTo->second->placement.lattice;
      const auto &secondToState = secondTo->second->placement.lattice;
      const auto &secondFromState = secondFrom->second->placement.lattice;
      if (firstFromState.scaleLevel != firstToState.scaleLevel ||
          firstFromState.scaleLevel != secondToState.scaleLevel ||
          firstFromState.scaleLevel != secondFromState.scaleLevel) {
        error.code =
            SurfaceOccurrenceComplexErrorCode::HardRailTransportMismatch;
        return error;
      }
      const auto eDifference = authority::checked_subtract(
          firstToState.latticeCoordinate, firstFromState.latticeCoordinate);
      const auto ePrimeDifference = authority::checked_subtract(
          secondFromState.latticeCoordinate, secondToState.latticeCoordinate);
      if (!eDifference.has_value() || !ePrimeDifference.has_value()) {
        error.code =
            SurfaceOccurrenceComplexErrorCode::HardRailTransportMismatch;
        return error;
      }
      const authority::LatticeTranslation e = eDifference.value();
      const authority::LatticeTranslation ePrime = ePrimeDifference.value();
      if (e == authority::LatticeTranslation{0, 0}) {
        error.code =
            SurfaceOccurrenceComplexErrorCode::HardRailTransportMismatch;
        return error;
      }
      std::optional<authority::QuarterTurn> rigidRotation;
      for (int quarterTurns = 0; quarterTurns < 4; ++quarterTurns) {
        const auto rotation = authority::QuarterTurn::from_integer(quarterTurns);
        // A rotated difference outside the signed 64-bit range cannot equal the
        // in-range ePrime, so that rotation is not a match.
        const auto rotated = authority::checked_rotate(rotation, e);
        if (rotated.has_value() && rotated.value() == ePrime) {
          if (rigidRotation.has_value()) {
            error.code =
                SurfaceOccurrenceComplexErrorCode::HardRailTransportMismatch;
            return error;
          }
          rigidRotation = rotation;
        }
      }
      if (!rigidRotation.has_value()) {
        error.code =
            SurfaceOccurrenceComplexErrorCode::HardRailTransportMismatch;
        return error;
      }
      // A4, not A5, owns route traversal, endpoint attachment and A3 tau.
      const auto routeCertificate = std::find_if(
          phaseFront.hardRailRouteCertificates().begin(),
          phaseFront.hardRailRouteCertificates().end(),
          [&](const geometry::SurfaceHardRailRouteCertificate &record) {
            return record.firstFrontEdge == edgeIndex &&
                   record.secondFrontEdge == first.oppositeEdge &&
                   record.rail == *first.railId && record.route == first.route;
          });
      if (routeCertificate == phaseFront.hardRailRouteCertificates().end()) {
        error.code = SurfaceOccurrenceComplexErrorCode::HardRailRouteAuthorityInvalid;
        return error;
      }
      for (std::size_t endpointIndex = 0; endpointIndex < endpointPairs.size();
           ++endpointIndex) {
        const auto &[fromOccurrence, toOccurrence] = endpointPairs[endpointIndex];
        const auto from = publishedOccurrenceById.find(fromOccurrence);
        const auto to = publishedOccurrenceById.find(toOccurrence);
        if (from == publishedOccurrenceById.end() ||
            to == publishedOccurrenceById.end()) {
          error.code = SurfaceOccurrenceComplexErrorCode::RelationEndpointMissing;
          return error;
        }
        const auto &published = routeCertificate->endpoints[endpointIndex];
        if (from->second->placement.selectedFace != published.firstAttachment ||
            to->second->placement.selectedFace != published.secondAttachment) {
          error.code = SurfaceOccurrenceComplexErrorCode::HardRailRouteAuthorityInvalid;
          return error;
        }
        const auto &fromLattice = from->second->placement.lattice;
        const auto &toLattice = to->second->placement.lattice;
        // Endpoint relation across the rail: the second branch turned by the
        // rigid rotation R equals the first branch turned by the A3 attachment
        // transport tau, mod 4. Both sides are transported, never subtracted
        // across regions (branchRotation is source-local).
        if (compose(authority::QuarterTurn::from_integer(
                        toLattice.branchRotation),
                    *rigidRotation) !=
            compose(authority::QuarterTurn::from_integer(
                        fromLattice.branchRotation),
                    published.attachmentTransport())) {
          error.code = SurfaceOccurrenceComplexErrorCode::HardRailTransportMismatch;
          return error;
        }
      }
      const auto rigidFromImage = authority::checked_rotate(
          rigidRotation.value(), firstFromState.latticeCoordinate);
      if (!rigidFromImage.has_value()) {
        error.code =
            SurfaceOccurrenceComplexErrorCode::HardRailTransportMismatch;
        return error;
      }
      const auto rigidShift = authority::checked_subtract(
          secondToState.latticeCoordinate, rigidFromImage.value());
      if (!rigidShift.has_value()) {
        error.code =
            SurfaceOccurrenceComplexErrorCode::HardRailTransportMismatch;
        return error;
      }
      storageTransport = authority::GridAutomorphism{rigidRotation.value(),
                                                     rigidShift.value()};
      const auto mappedFrom =
          storageTransport->checked_apply(firstFromState.latticeCoordinate);
      const auto mappedTo =
          storageTransport->checked_apply(firstToState.latticeCoordinate);
      if (!mappedFrom.has_value() ||
          mappedFrom.value() != secondToState.latticeCoordinate ||
          !mappedTo.has_value() ||
          mappedTo.value() != secondFromState.latticeCoordinate) {
        error.code =
            SurfaceOccurrenceComplexErrorCode::HardRailTransportMismatch;
        return error;
      }
      selectedKind = geometry::SelectedRelationKind::HardRail;
    } else if (relationKind == SurfaceOccurrenceRelationKind::Periodic) {
      sharedEquivalence.kind = geometry::PureQuadEquivalenceKind::PeriodicHolonomy;
      sharedEquivalence.periodicRelation = periodicRelation;
      selectedKind = geometry::SelectedRelationKind::PeriodicHolonomy;
      const auto owner = periodicRelationById.find(*periodicRelation);
      if (owner != periodicRelationById.end()) {
        const auto &storedRelation = *owner->second;
        sharedEquivalence.action = storedRelation.action();
        sharedEquivalence.route = storedRelation.route();
        sharedEquivalence.cutRoute = storedRelation.cutRoute();
        const bool exactA3Pair =
            first.sharedBoundaryInterval.has_value() &&
            second.sharedBoundaryInterval.has_value() &&
            first.sharedBoundaryInterval->boundaryOccurrence.has_value() &&
            second.sharedBoundaryInterval->boundaryOccurrence.has_value();
        if (exactA3Pair) {
          const geometry::SurfaceFrontEdge *forwardEdge = nullptr;
          const geometry::SurfaceFrontEdge *reverseEdge = nullptr;
          const bool firstIsForward =
              first.sharedBoundaryInterval->orientation ==
              authority::Orientation::Forward;
          if (firstIsForward &&
              second.sharedBoundaryInterval->orientation ==
                  authority::Orientation::Reverse) {
            forwardEdge = &first;
            reverseEdge = &second;
          } else if (!firstIsForward &&
                     first.sharedBoundaryInterval->orientation ==
                         authority::Orientation::Reverse &&
                     second.sharedBoundaryInterval->orientation ==
                         authority::Orientation::Forward) {
            forwardEdge = &second;
            reverseEdge = &first;
          }
          if (forwardEdge != nullptr && reverseEdge != nullptr) {
            const auto semanticAction =
                geometry::resolve_periodic_relation_semantic_action(
                    storedRelation, *forwardEdge, *reverseEdge);
            if (semanticAction.has_value() &&
                forwardEdge->periodicFromLattice.has_value() &&
                forwardEdge->periodicToLattice.has_value() &&
                reverseEdge->periodicFromLattice.has_value() &&
                reverseEdge->periodicToLattice.has_value() &&
                relation_state_action_matches(
                    *forwardEdge->periodicFromLattice,
                    *reverseEdge->periodicToLattice, *semanticAction) &&
                relation_state_action_matches(
                    *forwardEdge->periodicToLattice,
                    *reverseEdge->periodicFromLattice, *semanticAction)) {
              // The reverse orientation needs the inverse. An inverse outside
              // the signed 64-bit range has no value, so the relation is refused.
              const auto reversedAction = semanticAction->checked_inverse();
              if (!firstIsForward && !reversedAction.has_value()) {
                error.code =
                    SurfaceOccurrenceComplexErrorCode::PeriodicTransportMismatch;
                return error;
              }
              storageRelationValue =
                  firstIsForward ? *semanticAction : reversedAction.value();
              const auto placementTransport = periodic_placement_transport(
                  *forwardEdge, *reverseEdge, *semanticAction);
              if (placementTransport.has_value()) {
                const auto reversedPlacement =
                    placementTransport->checked_inverse();
                if (!firstIsForward && !reversedPlacement.has_value()) {
                  error.code =
                      SurfaceOccurrenceComplexErrorCode::PeriodicTransportMismatch;
                  return error;
                }
                const authority::GridAutomorphism candidate =
                    firstIsForward ? *placementTransport
                                   : reversedPlacement.value();
                const auto firstPairFrom =
                    publishedOccurrenceById.find(endpointPairs[0].first);
                const auto firstPairTo =
                    publishedOccurrenceById.find(endpointPairs[0].second);
                const auto secondPairFrom =
                    publishedOccurrenceById.find(endpointPairs[1].first);
                const auto secondPairTo =
                    publishedOccurrenceById.find(endpointPairs[1].second);
                if (firstPairFrom != publishedOccurrenceById.end() &&
                    firstPairTo != publishedOccurrenceById.end() &&
                    secondPairFrom != publishedOccurrenceById.end() &&
                    secondPairTo != publishedOccurrenceById.end() &&
                    coordinate_scale_action_matches(
                        firstPairFrom->second->placement.lattice,
                        firstPairTo->second->placement.lattice, candidate) &&
                    coordinate_scale_action_matches(
                        secondPairFrom->second->placement.lattice,
                        secondPairTo->second->placement.lattice, candidate)) {
                  storageTransport = candidate;
                  exactA3PeriodicAuthority = true;
                }
              }
            }
          }
        } else {
          // The reverse test needs the stored action's inverse. An inverse
          // outside the signed 64-bit range refuses the periodic relation.
          const auto reversedStoredAction =
              storedRelation.action().checked_inverse();
          if (!reversedStoredAction.has_value()) {
            error.code =
                SurfaceOccurrenceComplexErrorCode::PeriodicTransportMismatch;
            return error;
          }
          const authority::GridAutomorphism inverseAction =
              reversedStoredAction.value();
          const bool forward =
              geometry::periodic_lattice_action_matches(
                  first.fromLattice, first.from.face,
                  second.toLattice, second.to.face, storedRelation.action(),
                  phaseFront.sourceFaceBranchRotations()) &&
              geometry::periodic_lattice_action_matches(
                  first.toLattice, first.to.face,
                  second.fromLattice, second.from.face, storedRelation.action(),
                  phaseFront.sourceFaceBranchRotations());
          const bool reverse =
              geometry::periodic_lattice_action_matches(
                  first.fromLattice, first.from.face,
                  second.toLattice, second.to.face, inverseAction,
                  phaseFront.sourceFaceBranchRotations()) &&
              geometry::periodic_lattice_action_matches(
                  first.toLattice, first.to.face,
                  second.fromLattice, second.from.face, inverseAction,
                  phaseFront.sourceFaceBranchRotations());
          if (forward != reverse) {
            storageTransport = forward ? storedRelation.action() : inverseAction;
            storageRelationValue = storageTransport;
          }
        }
      }
      if (!storageTransport.has_value() ||
          (!exactA3PeriodicAuthority &&
           (!geometry::periodic_lattice_action_matches(
                first.fromLattice, first.from.face, second.toLattice,
                second.to.face, *storageTransport,
                phaseFront.sourceFaceBranchRotations()) ||
            !geometry::periodic_lattice_action_matches(
                first.toLattice, first.to.face, second.fromLattice,
                second.from.face, *storageTransport,
                phaseFront.sourceFaceBranchRotations())))) {
        error.code = SurfaceOccurrenceComplexErrorCode::PeriodicTransportMismatch;
        return error;
      }
    }

    const auto *firstSideAuthority = side_authority_for_front_edge(edgeIndex);
    const auto *secondSideAuthority =
        side_authority_for_front_edge(first.oppositeEdge);
    for (const auto &[firstOccurrence, secondOccurrence] : endpointPairs) {
      const SurfaceOccurrenceRelationId relationId =
          make_occurrence_relation_id(relationKind, firstOccurrence,
                                      secondOccurrence, hardRail,
                                      periodicRelation);
      SurfaceOccurrenceRelationEvidence evidence;
      evidence.equivalence = sharedEquivalence;
      if (firstSideAuthority != nullptr) {
        evidence.firstSideIsolationEvidence =
            firstSideAuthority->isolationEvidence;
      }
      if (secondSideAuthority != nullptr) {
        evidence.secondSideIsolationEvidence =
            secondSideAuthority->isolationEvidence;
      }
      const auto *firstSpan =
          endpoint_span_for_front_edge(edgeIndex, firstOccurrence);
      const auto *secondSpan =
          endpoint_span_for_front_edge(first.oppositeEdge, secondOccurrence);
      const bool storageIsCanonical = firstOccurrence == relationId.first;
      if (storageIsCanonical) {
        if (firstSpan != nullptr) evidence.firstEndpointSpan = *firstSpan;
        if (secondSpan != nullptr) evidence.secondEndpointSpan = *secondSpan;
      } else {
        if (secondSpan != nullptr) evidence.firstEndpointSpan = *secondSpan;
        if (firstSpan != nullptr) evidence.secondEndpointSpan = *firstSpan;
        std::swap(evidence.firstSideIsolationEvidence,
                  evidence.secondSideIsolationEvidence);
      }
      // The non-canonical side stores the inverse. An inverse outside the
      // signed 64-bit range refuses the relation with its transport code.
      const auto transportMismatchCode =
          relationKind == SurfaceOccurrenceRelationKind::HardRail
              ? SurfaceOccurrenceComplexErrorCode::HardRailTransportMismatch
              : SurfaceOccurrenceComplexErrorCode::PeriodicTransportMismatch;
      if (storageTransport.has_value()) {
        if (storageIsCanonical) {
          evidence.canonicalTransport = storageTransport;
        } else {
          const auto reversed = storageTransport->checked_inverse();
          if (!reversed.has_value()) {
            error.code = transportMismatchCode;
            return error;
          }
          evidence.canonicalTransport = reversed.value();
        }
      }
      if (storageRelationValue.has_value()) {
        if (storageIsCanonical) {
          evidence.canonicalRelationValue = storageRelationValue;
        } else {
          const auto reversed = storageRelationValue->checked_inverse();
          if (!reversed.has_value()) {
            error.code = transportMismatchCode;
            return error;
          }
          evidence.canonicalRelationValue = reversed.value();
        }
      }

      evidence.firstEndpointFaceGauge = endpoint_face_gauge(relationId.first);
      evidence.secondEndpointFaceGauge = endpoint_face_gauge(relationId.second);
      const auto firstRecord = publishedOccurrenceById.find(relationId.first);
      const auto secondRecord = publishedOccurrenceById.find(relationId.second);
      if (firstRecord != publishedOccurrenceById.end() &&
          secondRecord != publishedOccurrenceById.end() &&
          evidence.firstEndpointSpan.has_value() &&
          evidence.secondEndpointSpan.has_value()) {
        evidence.isolationSeamTransportCertificate = seam_transport_certificate(
            *firstRecord->second, *secondRecord->second,
            *evidence.firstEndpointSpan, *evidence.secondEndpointSpan);
        // A certified seam with an invalid typed face/wedge join is not an
        // ordinary same-sheet relation. Reject instead of silently falling
        // back when the A4 certificate was present but unusable at this pair.
        if (relationKind == SurfaceOccurrenceRelationKind::OrdinaryFront &&
            evidence.firstEndpointSpan->collinearEdge.has_value() &&
            evidence.firstEndpointSpan->collinearEdge ==
                evidence.secondEndpointSpan->collinearEdge &&
            !evidence.isolationSeamTransportCertificate.has_value() &&
            std::any_of(phaseFront.isolationSeamTransportCertificates().begin(),
                        phaseFront.isolationSeamTransportCertificates().end(),
                        [&](const auto &certificate) {
                          return certificate.region() ==
                                     firstRecord->second->topologyRegion &&
                                 certificate.seam() ==
                                     *evidence.firstEndpointSpan->collinearEdge;
                        })) {
          error.code = SurfaceOccurrenceComplexErrorCode::MismatchedIsolationEvidence;
          error.relation = relationId;
          const auto &canonicalFirstSpan = *evidence.firstEndpointSpan;
          const auto &canonicalSecondSpan = *evidence.secondEndpointSpan;
          const auto &canonicalFirstOccurrence = *firstRecord->second;
          const auto &canonicalSecondOccurrence = *secondRecord->second;
          const auto region = canonicalFirstOccurrence.topologyRegion;
          const auto seam = *canonicalFirstSpan.collinearEdge;
          std::string site =
              "relation-collinear-seam;region=" + std::to_string(region.index()) +
              ";seam=" + std::to_string(seam.first().index()) + "," +
              std::to_string(seam.second().index()) +
              ";relation=" + std::to_string(relationId.first.cell().index()) + ":" +
              std::to_string(static_cast<int>(
                  relationId.first.canonical_corner_role())) + "," +
              std::to_string(relationId.second.cell().index()) + ":" +
              std::to_string(static_cast<int>(
                  relationId.second.canonical_corner_role())) +
              ";first=" + isolation_binding_label(
                  canonicalFirstSpan.interiorBinding.face,
                  canonicalFirstSpan.interiorBinding.sheet) +
              ";second=" + isolation_binding_label(
                  canonicalSecondSpan.interiorBinding.face,
                  canonicalSecondSpan.interiorBinding.sheet);
          std::size_t matchingCount = 0U;
          std::size_t passingCount = 0U;
          for (const auto &certificate :
               phaseFront.isolationSeamTransportCertificates()) {
            if (certificate.region() != region || certificate.seam() != seam)
              continue;
            ++matchingCount;
            if (certified_seam_direction(canonicalFirstOccurrence, canonicalSecondOccurrence,
                                         canonicalFirstSpan, canonicalSecondSpan, certificate))
              ++passingCount;
          }
          site += ";certs=" + std::to_string(matchingCount);
          const bool sharedNode = certified_seam_shared_node(
              canonicalFirstOccurrence, canonicalSecondOccurrence);
          std::size_t certificateIndex = 0U;
          for (const auto &certificate :
               phaseFront.isolationSeamTransportCertificates()) {
            if (certificate.region() != region || certificate.seam() != seam)
              continue;
            std::string clause;
            if (!canonicalFirstSpan.collinearEdge.has_value() ||
                canonicalFirstSpan.collinearEdge != canonicalSecondSpan.collinearEdge ||
                canonicalFirstSpan.collinearEdge != certificate.seam()) {
              clause = "collinear";
            } else if (canonicalFirstOccurrence.topologyRegion != certificate.region() ||
                       canonicalSecondOccurrence.topologyRegion != certificate.region()) {
              clause = "region";
            } else if (!sharedNode && canonicalFirstSpan.interiorBinding.face !=
                                          canonicalFirstOccurrence.placement.selectedFace) {
              clause = "first-face";
            } else if (!sharedNode && canonicalSecondSpan.interiorBinding.face !=
                                          canonicalSecondOccurrence.placement.selectedFace) {
              clause = "second-face";
            } else if (certificate.firstSheet() == certificate.secondSheet()) {
              clause = "same-sheet";
            } else {
              const auto canonicalFirstSide = certified_seam_wedge_side(
                  canonicalFirstOccurrence, canonicalFirstSpan.interiorBinding, certificate);
              const auto canonicalSecondSide = certified_seam_wedge_side(
                  canonicalSecondOccurrence, canonicalSecondSpan.interiorBinding, certificate);
              if (!canonicalFirstSide.has_value()) {
                clause = "first-side";
              } else if (!canonicalSecondSide.has_value()) {
                clause = "second-side";
              } else if (*canonicalFirstSide == *canonicalSecondSide ||
                         *canonicalFirstSide == CertifiedSeamSide::NotOnSeam ||
                         *canonicalSecondSide == CertifiedSeamSide::NotOnSeam) {
                clause = "same-side";
              } else {
                clause = passingCount > 1U ? "ambiguous" : "valid";
              }
            }
            site += ";cert" + std::to_string(certificateIndex++) + "=" +
                    isolation_binding_label(certificate.firstFace(),
                                            certificate.firstSheet()) +
                    "->" + isolation_binding_label(certificate.secondFace(),
                                                   certificate.secondSheet()) +
                    ":" + clause;
          }
          // Rejection-only chart, support and seam-side witnesses. No
          // admission or transport decision reads the appended site fields.
          const auto selected_face_label = [&](const SurfaceOccurrence &occurrence) {
            const auto row = phaseFront.sourceTopologyRegions().row_for_topology(
                occurrence.placement.selectedFace);
            if (!row.has_value()) return std::string("none");
            return isolation_binding_label(
                occurrence.placement.selectedFace,
                phaseFront.sourceTopologyRegions().sheet_for_row(*row));
          };
          const auto support_label = [](const SurfaceOccurrence &occurrence) {
            switch (authority::support_kind(occurrence.support)) {
            case authority::SourceSupportKind::Vertex: return "vertex";
            case authority::SourceSupportKind::Edge: return "edge";
            case authority::SourceSupportKind::FaceInterior: return "face";
            }
            return "unknown";
          };
          const auto wedge_label = [&](const SurfaceOccurrence &occurrence) {
            std::string labels;
            for (const auto &binding : occurrence.cornerWedgeBindings) {
              if (!labels.empty()) labels += "+";
              labels += isolation_binding_label(binding.face, binding.sheet);
            }
            return labels;
          };
          site += ";sel=" + selected_face_label(canonicalFirstOccurrence) + "," +
                  selected_face_label(canonicalSecondOccurrence);
          site += ";support=" + std::string(support_label(canonicalFirstOccurrence)) +
                  "," + support_label(canonicalSecondOccurrence);
          site += ";wedge=" + wedge_label(canonicalFirstOccurrence) + "," +
                  wedge_label(canonicalSecondOccurrence);
          std::size_t spanOnlyIndex = 0U;
          for (const auto &certificate :
               phaseFront.isolationSeamTransportCertificates()) {
            if (certificate.region() != region || certificate.seam() != seam)
              continue;
            std::string clause;
            if (!canonicalFirstSpan.collinearEdge.has_value() ||
                canonicalFirstSpan.collinearEdge != canonicalSecondSpan.collinearEdge ||
                canonicalFirstSpan.collinearEdge != certificate.seam()) {
              clause = "collinear";
            } else if (canonicalFirstOccurrence.topologyRegion != certificate.region() ||
                       canonicalSecondOccurrence.topologyRegion != certificate.region()) {
              clause = "region";
            } else if (certificate.firstSheet() == certificate.secondSheet()) {
              clause = "same-sheet";
            } else {
              const auto canonicalFirstSide = certified_seam_wedge_side(
                  canonicalFirstOccurrence, canonicalFirstSpan.interiorBinding,
                  certificate);
              const auto canonicalSecondSide = certified_seam_wedge_side(
                  canonicalSecondOccurrence, canonicalSecondSpan.interiorBinding,
                  certificate);
              if (!canonicalFirstSide.has_value()) {
                clause = "first-side";
              } else if (!canonicalSecondSide.has_value()) {
                clause = "second-side";
              } else if (*canonicalFirstSide == *canonicalSecondSide ||
                         *canonicalFirstSide == CertifiedSeamSide::NotOnSeam ||
                         *canonicalSecondSide == CertifiedSeamSide::NotOnSeam) {
                clause = "same-side";
              } else {
                clause = *canonicalFirstSide == CertifiedSeamSide::First ? "forward" : "reverse";
              }
            }
            site += ";spanOnly" + std::to_string(spanOnlyIndex++) + "=" + clause;
          }
          // Report the producer frame values without changing seam admission.
          const auto face_gauge_label = [&](const authority::SourceFaceTopologyKey &face) {
            const auto row = phaseFront.sourceTopologyRegions().row_for_topology(face);
            const auto &gauges = phaseFront.sourceFaceBranchRotations();
            if (!row.has_value() || row->index() >= gauges.size())
              return std::string("none");
            const int gauge = gauges[static_cast<std::size_t>(row->index())];
            if (gauge < 0 || gauge >= 4) return std::string("none");
            return std::to_string(gauge);
          };
          site += ";branch=" + std::to_string(
              canonicalFirstOccurrence.placement.lattice.branchRotation) + "," +
              std::to_string(canonicalSecondOccurrence.placement.lattice.branchRotation);
          site += ";gaugeSel=" + face_gauge_label(
              canonicalFirstOccurrence.placement.selectedFace) + "," +
              face_gauge_label(canonicalSecondOccurrence.placement.selectedFace);
          site += ";gaugeSpan=" + face_gauge_label(
              canonicalFirstSpan.interiorBinding.face) + "," +
              face_gauge_label(canonicalSecondSpan.interiorBinding.face);
          std::size_t turnIndex = 0U;
          for (const auto &certificate :
               phaseFront.isolationSeamTransportCertificates()) {
            if (certificate.region() != region || certificate.seam() != seam)
              continue;
            site += ";turn" + std::to_string(turnIndex++) + "=" +
                    std::to_string(certificate.forward().value()) + "," +
                    std::to_string(certificate.reverse().value());
          }
          error.isolationSite = std::move(site);
          return error;
        }
      }

      if (selectedKind.has_value() && evidence.canonicalTransport.has_value() &&
          evidence.canonicalRelationValue.has_value() &&
          evidence.firstEndpointSpan.has_value() &&
          evidence.secondEndpointSpan.has_value()) {
        if (firstRecord != publishedOccurrenceById.end() &&
            secondRecord != publishedOccurrenceById.end()) {
          geometry::SelectedRelationStep step;
          step.relationKind = selectedKind.value();
          step.railId = hardRail;
          step.periodicRelation = periodicRelation;
          step.direction = authority::Orientation::Forward;
          step.fromChart = evidence.firstEndpointSpan->interiorBinding.chart;
          step.toChart = evidence.secondEndpointSpan->interiorBinding.chart;
          step.fromChartComponent = firstRecord->second->chartComponent;
          step.toChartComponent = secondRecord->second->chartComponent;
          step.appliedTransport = evidence.canonicalRelationValue.value();
          evidence.canonicalSelectedStep = std::move(step);
        }
      }
      relations.emplace_back(relationId, firstOccurrence, secondOccurrence,
                             edgeIndex, first.oppositeEdge,
                             std::move(evidence));
    }
  }

  auto published = publish_records_for_validation(std::move(cells),
                                                  std::move(occurrences),
                                                  std::move(relations));
  auto *complex = std::get_if<SurfaceOccurrenceComplex>(&published);
  if (complex == nullptr) {
    return published;
  }

  std::size_t validatedIsolationCertificateCount = 0U;
  if (const auto validation = validate_phase_front_authority_after_a5(
          sourceVertices, sourceFaces, phaseFront, *complex,
          validatedIsolationCertificateCount);
      validation.has_value()) {
    return validation.value();
  }
  complex->certificate_.validatedIsolationCertificateCount =
      validatedIsolationCertificateCount;

  return published;
}

const char *surface_quotient_product_error_name(
    const SurfaceQuotientProductErrorCode code) {
  switch (code) {
  case SurfaceQuotientProductErrorCode::SourceAuthorityMismatch:
    return "QuotientSourceAuthorityMismatch";
  case SurfaceQuotientProductErrorCode::RelationEndpointMissing:
    return "QuotientRelationEndpointMissing";
  case SurfaceQuotientProductErrorCode::RelationAuthorityConflict:
    return "QuotientRelationAuthorityConflict";
  case SurfaceQuotientProductErrorCode::RelationCertificateMissing:
    return "QuotientRelationCertificateMissing";
  case SurfaceQuotientProductErrorCode::RelationCertificateDuplicate:
    return "QuotientRelationCertificateDuplicate";
  case SurfaceQuotientProductErrorCode::RelationCertificateConflict:
    return "QuotientRelationCertificateConflict";
  case SurfaceQuotientProductErrorCode::ReciprocalSideAuthorityMismatch:
    return "QuotientReciprocalSideAuthorityMismatch";
  case SurfaceQuotientProductErrorCode::MissingIsolationEvidence:
    return "QuotientMissingIsolationEvidence";
  case SurfaceQuotientProductErrorCode::InvalidIsolationEvidence:
    return "QuotientInvalidIsolationEvidence";
  case SurfaceQuotientProductErrorCode::InvalidHardRailTransport:
    return "QuotientInvalidHardRailTransport";
  case SurfaceQuotientProductErrorCode::InvalidPeriodicTransport:
    return "QuotientInvalidPeriodicTransport";
  case SurfaceQuotientProductErrorCode::UnsupportedSingularityPort:
    return "QuotientUnsupportedSingularityPort";
  case SurfaceQuotientProductErrorCode::UnownedRelationUse:
    return "QuotientUnownedRelationUse";
  case SurfaceQuotientProductErrorCode::RelationConsumptionMissing:
    return "QuotientRelationConsumptionMissing";
  case SurfaceQuotientProductErrorCode::RelationConsumptionDuplicate:
    return "QuotientRelationConsumptionDuplicate";
  case SurfaceQuotientProductErrorCode::RelationConsumptionConflict:
    return "QuotientRelationConsumptionConflict";
  case SurfaceQuotientProductErrorCode::HolonomyConflict:
    return "QuotientHolonomyConflict";
  case SurfaceQuotientProductErrorCode::InvalidClassPartition:
    return "QuotientInvalidClassPartition";
  case SurfaceQuotientProductErrorCode::MissingOccurrenceMember:
    return "QuotientMissingOccurrenceMember";
  case SurfaceQuotientProductErrorCode::DegenerateClassedQuad:
    return "QuotientDegenerateClassedQuad";
  case SurfaceQuotientProductErrorCode::NonBijectiveMaterialization:
    return "QuotientNonBijectiveMaterialization";
  case SurfaceQuotientProductErrorCode::ClosedComplexSideIncidenceMismatch:
    return "QuotientClosedComplexSideIncidenceMismatch";
  case SurfaceQuotientProductErrorCode::ClosedComplexRelationLabelMismatch:
    return "QuotientClosedComplexRelationLabelMismatch";
  case SurfaceQuotientProductErrorCode::ClosedComplexHardFeatureAuthorityMismatch:
    return "QuotientClosedComplexHardFeatureAuthorityMismatch";
  case SurfaceQuotientProductErrorCode::ClosedComplexStripContinuationMismatch:
    return "QuotientClosedComplexStripContinuationMismatch";
  }
  return "QuotientUnknownFailure";
}

namespace {

bool reciprocal_isolation_evidence(
    const std::vector<geometry::CornerWedgeIsolationTransition> &first,
    const std::vector<geometry::CornerWedgeIsolationTransition> &second) {
  if (first.size() != second.size()) return false;
  for (std::size_t index = 0; index < first.size(); ++index) {
    const auto &a = first[index];
    const auto &b = second[second.size() - 1U - index];
    if (a.region != b.region || a.seam != b.seam ||
        a.fromSheet != b.toSheet || a.toSheet != b.fromSheet) {
      return false;
    }
  }
  return true;
}

bool wedge_contains_sheet(const SurfaceOccurrence &occurrence,
                          const authority::IsolationSheetId sheet) {
  return std::any_of(occurrence.cornerWedgeBindings.begin(),
                     occurrence.cornerWedgeBindings.end(),
                     [&](const CornerWedgeFaceBinding &binding) {
                       return binding.sheet == sheet;
                     });
}

bool span_has_transition(
    const SurfaceOccurrenceSideSpan &span,
    const geometry::CornerWedgeIsolationTransition &expected) {
  return std::find(span.isolationTransitions.begin(),
                   span.isolationTransitions.end(), expected) !=
         span.isolationTransitions.end();
}

// Empty when the applied transport's inverse is outside the signed 64-bit
// range; the caller refuses the relation.
std::optional<geometry::SelectedRelationStep> reverse_selected_relation_step(
    const geometry::SelectedRelationStep &forward) {
  const auto appliedInverse = forward.appliedTransport.checked_inverse();
  if (!appliedInverse.has_value()) return std::nullopt;
  geometry::SelectedRelationStep reverse = forward;
  reverse.direction = authority::reverse_orientation(forward.direction);
  std::swap(reverse.fromChart, reverse.toChart);
  std::swap(reverse.fromChartComponent, reverse.toChartComponent);
  reverse.appliedTransport = appliedInverse.value();
  return reverse;
}

struct QuotientForestTraversalEdge {
  authority::OccurrenceId next;
  SurfaceOccurrenceRelationId relation;
  authority::Orientation orientation;
};

// Sorted traversal records of a selected forest, keyed by occurrence. Each
// forest edge contributes one forward and one reverse record. Every field takes
// part in the order, so equivalent records are identical and incremental
// insertion yields the same lists as appending all records and sorting.
using QuotientForestAdjacency =
    std::map<authority::OccurrenceId, std::vector<QuotientForestTraversalEdge>>;

void add_quotient_forest_edge(QuotientForestAdjacency &adjacency,
                              const QuotientForestEdge &edge) {
  const auto insert = [&adjacency](const authority::OccurrenceId from,
                                   QuotientForestTraversalEdge traversal) {
    auto &edges = adjacency[from];
    const auto position = std::upper_bound(
        edges.begin(), edges.end(), traversal,
        [](const auto &a, const auto &b) {
          return std::tie(a.next, a.relation, a.orientation) <
                 std::tie(b.next, b.relation, b.orientation);
        });
    edges.insert(position, std::move(traversal));
  };
  insert(edge.first, {edge.second, edge.relation, authority::Orientation::Forward});
  insert(edge.second, {edge.first, edge.relation, authority::Orientation::Reverse});
}

QuotientForestAdjacency
quotient_forest_adjacency(const std::vector<QuotientForestEdge> &forest) {
  QuotientForestAdjacency adjacency;
  for (const QuotientForestEdge &edge : forest) {
    add_quotient_forest_edge(adjacency, edge);
  }
  return adjacency;
}

std::optional<std::vector<QuotientForestTraversalEdge>> quotient_forest_path(
    const authority::OccurrenceId start, const authority::OccurrenceId target,
    const QuotientForestAdjacency &adjacency) {
  struct Parent {
    authority::OccurrenceId previous;
    SurfaceOccurrenceRelationId relation;
    authority::Orientation orientation;
  };
  std::map<authority::OccurrenceId, std::optional<Parent>> parent;
  parent.emplace(start, std::nullopt);
  std::vector<authority::OccurrenceId> stack{start};
  while (!stack.empty() && parent.count(target) == 0U) {
    const authority::OccurrenceId current = stack.back();
    stack.pop_back();
    const auto adjacent = adjacency.find(current);
    if (adjacent == adjacency.end()) continue;
    for (auto it = adjacent->second.rbegin(); it != adjacent->second.rend();
         ++it) {
      if (parent.count(it->next) != 0U) continue;
      parent.emplace(it->next,
                     Parent{current, it->relation, it->orientation});
      stack.push_back(it->next);
    }
  }
  if (parent.count(target) == 0U) return std::nullopt;

  std::vector<QuotientForestTraversalEdge> reversed;
  for (authority::OccurrenceId current = target; current != start;) {
    const auto found = parent.find(current);
    if (found == parent.end() || !found->second.has_value()) {
      return std::nullopt;
    }
    const Parent &entry = found->second.value();
    reversed.push_back({current, entry.relation, entry.orientation});
    current = entry.previous;
  }
  std::reverse(reversed.begin(), reversed.end());
  return reversed;
}

} // namespace

SurfaceQuotientProducer::ConstructionResult SurfaceQuotientProducer::produce(
    const SurfaceOccurrenceComplex &occurrenceComplex) {
  SurfaceQuotientValidationRecords records;
  const auto &occurrences = occurrenceComplex.occurrences();
  const auto &relations = occurrenceComplex.owned_relations();
  if (occurrences.empty() || occurrenceComplex.cells().empty()) {
    SurfaceQuotientProductError error;
    error.code = SurfaceQuotientProductErrorCode::SourceAuthorityMismatch;
    return error;
  }

  std::map<authority::OccurrenceId, const SurfaceOccurrence *> occurrenceById;
  for (const SurfaceOccurrence &occurrence : occurrences) {
    if (!occurrenceById.emplace(occurrence.id, &occurrence).second) {
      SurfaceQuotientProductError error;
      error.code = SurfaceQuotientProductErrorCode::SourceAuthorityMismatch;
      error.occurrence = occurrence.id;
      return error;
    }
  }

  std::vector<const SurfaceOccurrenceRelation *> orderedRelations;
  orderedRelations.reserve(relations.size());
  for (const SurfaceOccurrenceRelation &relation : relations) {
    orderedRelations.push_back(&relation);
  }
  std::sort(orderedRelations.begin(), orderedRelations.end(),
            [](const auto *first, const auto *second) {
              return first->id < second->id;
            });

  std::map<authority::OccurrenceId, int> occurrenceIndex;
  for (int index = 0; index < static_cast<int>(occurrences.size()); ++index) {
    occurrenceIndex.emplace(occurrences[static_cast<std::size_t>(index)].id,
                            index);
  }
  std::vector<int> parent(occurrences.size());
  std::vector<int> rank(occurrences.size(), 0);
  std::iota(parent.begin(), parent.end(), 0);
  const auto find_root = [&](int value) {
    int root = value;
    while (parent[static_cast<std::size_t>(root)] != root) {
      root = parent[static_cast<std::size_t>(root)];
    }
    while (parent[static_cast<std::size_t>(value)] != value) {
      const int next = parent[static_cast<std::size_t>(value)];
      parent[static_cast<std::size_t>(value)] = root;
      value = next;
    }
    return root;
  };
  const auto unite = [&](int first, int second) {
    int firstRoot = find_root(first);
    int secondRoot = find_root(second);
    if (firstRoot == secondRoot) return false;
    if (rank[static_cast<std::size_t>(firstRoot)] <
        rank[static_cast<std::size_t>(secondRoot)]) {
      std::swap(firstRoot, secondRoot);
    }
    parent[static_cast<std::size_t>(secondRoot)] = firstRoot;
    if (rank[static_cast<std::size_t>(firstRoot)] ==
        rank[static_cast<std::size_t>(secondRoot)]) {
      ++rank[static_cast<std::size_t>(firstRoot)];
    }
    return true;
  };

  std::map<SurfaceOccurrenceRelationId, QuotientRelationCertificate>
      certificateByRelation;
  QuotientForestAdjacency selectedForestAdjacency;
  for (const SurfaceOccurrenceRelation *relation : orderedRelations) {
    const auto firstOccurrence = occurrenceById.find(relation->id.first);
    const auto secondOccurrence = occurrenceById.find(relation->id.second);
    if (firstOccurrence == occurrenceById.end() ||
        secondOccurrence == occurrenceById.end()) {
      SurfaceQuotientProductError error;
      error.code = SurfaceQuotientProductErrorCode::RelationEndpointMissing;
      error.relation = relation->id;
      return error;
    }
    if (firstOccurrence->second->support != secondOccurrence->second->support) {
      SurfaceQuotientProductError error;
      error.code = SurfaceQuotientProductErrorCode::RelationAuthorityConflict;
      error.relation = relation->id;
      return error;
    }

    QuotientRelationCertificate certificate(relation->id, relation->id.first,
                                            relation->id.second);
    certificate.evidence = relation->evidence.equivalence;
    certificate.selectedRelationStep =
        relation->evidence.canonicalSelectedStep;

    switch (relation->id.kind) {
    case SurfaceOccurrenceRelationKind::OrdinaryFront: {
      const auto &firstLattice = firstOccurrence->second->placement.lattice;
      const auto &secondLattice = secondOccurrence->second->placement.lattice;
      if (relation->id.hardRail.has_value() ||
          relation->id.periodicRelation.has_value() ||
          !relation->evidence.canonicalTransport.has_value() ||
          relation->evidence.canonicalTransport.value() !=
              authority::GridAutomorphism::identity() ||
          certificate.evidence.kind !=
              geometry::PureQuadEquivalenceKind::OrdinaryFront ||
          !firstLattice.sourceChart.has_value() ||
          !secondLattice.sourceChart.has_value() ||
          firstLattice.latticeCoordinate != secondLattice.latticeCoordinate ||
          firstLattice.scaleLevel != secondLattice.scaleLevel ||
          (firstLattice.phase - secondLattice.phase).norm() > 1.0e-10) {
        SurfaceQuotientProductError error;
        error.code = SurfaceQuotientProductErrorCode::RelationCertificateConflict;
        error.relation = relation->id;
        return error;
      }
      if (!relation->evidence.firstEndpointSpan.has_value() ||
          !relation->evidence.secondEndpointSpan.has_value()) {
        SurfaceQuotientProductError error;
        error.code =
            SurfaceQuotientProductErrorCode::ReciprocalSideAuthorityMismatch;
        error.relation = relation->id;
        return error;
      }
      const SurfaceOccurrenceSideSpan &firstSpan =
          relation->evidence.firstEndpointSpan.value();
      const SurfaceOccurrenceSideSpan &secondSpan =
          relation->evidence.secondEndpointSpan.value();
      if (firstSpan.collinearEdge.has_value() !=
          secondSpan.collinearEdge.has_value()) {
        SurfaceQuotientProductError error;
        error.code =
            SurfaceQuotientProductErrorCode::ReciprocalSideAuthorityMismatch;
        error.relation = relation->id;
        return error;
      }

      const bool sameSeamCarrier =
          firstSpan.collinearEdge.has_value() &&
          firstSpan.collinearEdge == secondSpan.collinearEdge;
      const bool hasSeamCertificate =
          relation->evidence.isolationSeamTransportCertificate.has_value();
      if (hasSeamCertificate && !sameSeamCarrier) {
        SurfaceQuotientProductError error;
        error.code = SurfaceQuotientProductErrorCode::InvalidIsolationEvidence;
        error.relation = relation->id;
        return error;
      }
      if (!hasSeamCertificate) {
        const bool fullRepresentationEqual =
            firstLattice.sourceChart.value() == secondLattice.sourceChart.value() &&
            firstLattice.branchRotation == secondLattice.branchRotation;
        if (!fullRepresentationEqual) {
          SurfaceQuotientProductError error;
          error.code =
              SurfaceQuotientProductErrorCode::RelationCertificateConflict;
          error.relation = relation->id;
          return error;
        }
        if (!firstSpan.collinearEdge.has_value()) {
          const auto sheet = firstSpan.interiorBinding.sheet;
          if (sheet != secondSpan.interiorBinding.sheet ||
              !wedge_contains_sheet(*firstOccurrence->second, sheet) ||
              !wedge_contains_sheet(*secondOccurrence->second, sheet)) {
            SurfaceQuotientProductError error;
            error.code = SurfaceQuotientProductErrorCode::
                ReciprocalSideAuthorityMismatch;
            error.relation = relation->id;
            return error;
          }
        } else if (firstSpan.collinearEdge != secondSpan.collinearEdge ||
                   firstSpan.interiorBinding.sheet !=
                       secondSpan.interiorBinding.sheet) {
          SurfaceQuotientProductError error;
          error.code =
              SurfaceQuotientProductErrorCode::ReciprocalSideAuthorityMismatch;
          error.relation = relation->id;
          return error;
        }
      } else {
        if (!reciprocal_isolation_evidence(
                relation->evidence.firstSideIsolationEvidence,
                relation->evidence.secondSideIsolationEvidence)) {
          SurfaceQuotientProductError error;
          error.code =
              SurfaceQuotientProductErrorCode::ReciprocalSideAuthorityMismatch;
          error.relation = relation->id;
          return error;
        }
        const geometry::CornerWedgeIsolationTransition forward{
            firstOccurrence->second->topologyRegion,
            firstSpan.collinearEdge.value(), firstSpan.interiorBinding.sheet,
            secondSpan.interiorBinding.sheet};
        const geometry::CornerWedgeIsolationTransition reverse{
            firstOccurrence->second->topologyRegion,
            firstSpan.collinearEdge.value(), secondSpan.interiorBinding.sheet,
            firstSpan.interiorBinding.sheet};
        if (!span_has_transition(firstSpan, forward) ||
            !span_has_transition(secondSpan, reverse) ||
            !relation->evidence.isolationSeamTransportCertificate.has_value() ||
            !relation->evidence.firstEndpointFaceGauge.has_value() ||
            !relation->evidence.secondEndpointFaceGauge.has_value()) {
          SurfaceQuotientProductError error;
          error.code = SurfaceQuotientProductErrorCode::MissingIsolationEvidence;
          error.relation = relation->id;
          return error;
        }

        const auto &seam =
            relation->evidence.isolationSeamTransportCertificate.value();
        const auto &firstGauge = relation->evidence.firstEndpointFaceGauge.value();
        const auto &secondGauge =
            relation->evidence.secondEndpointFaceGauge.value();
        if (seam.region() != firstOccurrence->second->topologyRegion ||
            firstOccurrence->second->topologyRegion !=
                secondOccurrence->second->topologyRegion ||
            seam.seam() != firstSpan.collinearEdge.value() ||
            firstGauge.face != firstOccurrence->second->placement.selectedFace ||
            secondGauge.face != secondOccurrence->second->placement.selectedFace) {
          SurfaceQuotientProductError error;
          error.code =
              SurfaceQuotientProductErrorCode::ReciprocalSideAuthorityMismatch;
          error.relation = relation->id;
          return error;
        }

        const auto direction = certified_seam_direction(
            *firstOccurrence->second, *secondOccurrence->second,
            firstSpan, secondSpan, seam);
        if (!direction.has_value()) {
          SurfaceQuotientProductError error;
          error.code = SurfaceQuotientProductErrorCode::InvalidIsolationEvidence;
          error.relation = relation->id;
          return error;
        }
        const auto expectedTurn =
            *direction == authority::Orientation::Forward
                ? seam.forward() : seam.reverse();
        const auto firstRegional = compose(
            firstGauge.localFaceBranchRotation.inverse(),
            authority::QuarterTurn::from_integer(firstLattice.branchRotation));
        const auto secondRegional = compose(
            secondGauge.localFaceBranchRotation.inverse(),
            authority::QuarterTurn::from_integer(secondLattice.branchRotation));
        const auto strippedTurn =
            compose(secondRegional, firstRegional.inverse());
        if (strippedTurn != expectedTurn) {
          SurfaceQuotientProductError error;
          error.code =
              SurfaceQuotientProductErrorCode::RelationCertificateConflict;
          error.relation = relation->id;
          return error;
        }
      }
      certificate.relationTransport = authority::GridAutomorphism::identity();
      certificate.selectedRelationStep.reset();
      break;
    }
    case SurfaceOccurrenceRelationKind::HardRail:
      if (!relation->id.hardRail.has_value() ||
          relation->id.periodicRelation.has_value() ||
          certificate.evidence.kind !=
              geometry::PureQuadEquivalenceKind::HardRail ||
          certificate.evidence.railId != relation->id.hardRail ||
          certificate.evidence.route.empty() ||
          !relation->evidence.canonicalTransport.has_value() ||
          !relation->evidence.canonicalRelationValue.has_value() ||
          !certificate.selectedRelationStep.has_value() ||
          !certificate.selectedRelationStep->valid() ||
          certificate.selectedRelationStep->relationKind !=
              geometry::SelectedRelationKind::HardRail ||
          certificate.selectedRelationStep->railId != relation->id.hardRail ||
          certificate.selectedRelationStep->appliedTransport !=
              relation->evidence.canonicalRelationValue.value()) {
        SurfaceQuotientProductError error;
        error.code = SurfaceQuotientProductErrorCode::InvalidHardRailTransport;
        error.relation = relation->id;
        return error;
      }
      certificate.relationTransport =
          relation->evidence.canonicalTransport.value();
      break;
    case SurfaceOccurrenceRelationKind::Periodic:
      if (relation->id.hardRail.has_value() ||
          !relation->id.periodicRelation.has_value() ||
          certificate.evidence.kind !=
              geometry::PureQuadEquivalenceKind::PeriodicHolonomy ||
          certificate.evidence.periodicRelation !=
              relation->id.periodicRelation ||
          certificate.evidence.route.empty() ||
          certificate.evidence.cutRoute.empty() ||
          !relation->evidence.canonicalTransport.has_value() ||
          !relation->evidence.canonicalRelationValue.has_value() ||
          !certificate.selectedRelationStep.has_value() ||
          !certificate.selectedRelationStep->valid() ||
          certificate.selectedRelationStep->relationKind !=
              geometry::SelectedRelationKind::PeriodicHolonomy ||
          certificate.selectedRelationStep->periodicRelation !=
              relation->id.periodicRelation ||
          certificate.selectedRelationStep->appliedTransport !=
              relation->evidence.canonicalRelationValue.value()) {
        SurfaceQuotientProductError error;
        error.code = SurfaceQuotientProductErrorCode::InvalidPeriodicTransport;
        error.relation = relation->id;
        return error;
      }
      certificate.relationTransport =
          relation->evidence.canonicalTransport.value();
      break;
    case SurfaceOccurrenceRelationKind::SingularityPort: {
      SurfaceQuotientProductError error;
      error.code = SurfaceQuotientProductErrorCode::UnsupportedSingularityPort;
      error.relation = relation->id;
      return error;
    }
    }

    if (!certificateByRelation.emplace(relation->id, certificate).second) {
      SurfaceQuotientProductError error;
      error.code = SurfaceQuotientProductErrorCode::RelationCertificateDuplicate;
      error.relation = relation->id;
      return error;
    }
    records.relationCertificates.push_back(certificate);

    const int firstIndex = occurrenceIndex.at(relation->id.first);
    const int secondIndex = occurrenceIndex.at(relation->id.second);
    if (unite(firstIndex, secondIndex)) {
      records.relationConsumptions.emplace_back(
          relation->id, QuotientRelationDisposition::Joining);
      records.relationConsumptions.back().selectedPathTransport =
          certificate.relationTransport;
      records.selectedForest.emplace_back(relation->id, relation->id.first,
                                          relation->id.second);
      add_quotient_forest_edge(selectedForestAdjacency,
                               records.selectedForest.back());
    } else {
      const auto path = quotient_forest_path(relation->id.first,
                                             relation->id.second,
                                             selectedForestAdjacency);
      if (!path.has_value()) {
        SurfaceQuotientProductError error;
        error.code = SurfaceQuotientProductErrorCode::RelationConsumptionConflict;
        error.relation = relation->id;
        return error;
      }
      authority::GridAutomorphism pathTransport =
          authority::GridAutomorphism::identity();
      for (const QuotientForestTraversalEdge &edge : path.value()) {
        const auto prior = certificateByRelation.find(edge.relation);
        if (prior == certificateByRelation.end()) {
          SurfaceQuotientProductError error;
          error.code = SurfaceQuotientProductErrorCode::RelationCertificateMissing;
          error.relation = edge.relation;
          return error;
        }
        authority::GridAutomorphism transport =
            prior->second.relationTransport;
        if (edge.orientation == authority::Orientation::Reverse) {
          const auto reversedTransport = transport.checked_inverse();
          if (!reversedTransport.has_value()) {
            SurfaceQuotientProductError error;
            error.code = SurfaceQuotientProductErrorCode::HolonomyConflict;
            error.relation = relation->id;
            return error;
          }
          transport = reversedTransport.value();
        }
        const auto composedPath =
            authority::checked_compose(transport, pathTransport);
        if (!composedPath.has_value()) {
          SurfaceQuotientProductError error;
          error.code = SurfaceQuotientProductErrorCode::HolonomyConflict;
          error.relation = relation->id;
          return error;
        }
        pathTransport = composedPath.value();
      }
      records.relationConsumptions.emplace_back(
          relation->id, QuotientRelationDisposition::CycleClosing);
      records.relationConsumptions.back().selectedPathTransport = pathTransport;
      if (pathTransport != certificate.relationTransport) {
        SurfaceQuotientProductError error;
        error.code = SurfaceQuotientProductErrorCode::HolonomyConflict;
        error.relation = relation->id;
        // The residual is diagnostic. It is omitted when it has no value.
        const auto reversedPath = pathTransport.checked_inverse();
        if (reversedPath.has_value()) {
          const auto residual = authority::checked_compose(
              reversedPath.value(), certificate.relationTransport);
          if (residual.has_value()) error.residual = residual.value();
        }
        return error;
      }
    }
  }

  std::map<int, std::vector<authority::OccurrenceId>> membersByRoot;
  for (const auto &[id, index] : occurrenceIndex) {
    membersByRoot[find_root(index)].push_back(id);
  }
  std::map<authority::OccurrenceId, SurfaceQuotientClassId> classByOccurrence;
  for (auto &[root, members] : membersByRoot) {
    (void)root;
    std::sort(members.begin(), members.end());
    members.erase(std::unique(members.begin(), members.end()), members.end());
    SurfaceQuotientClass quotient;
    quotient.id.members = members;
    quotient.members = members;
    for (const authority::OccurrenceId member : members) {
      classByOccurrence.emplace(member, quotient.id);
      const auto &occurrence = *occurrenceById.at(member);
      if (!occurrence.cornerWedgeIsolation.empty()) {
        geometry::PureQuadEquivalenceProvenance equivalence;
        equivalence.kind =
            geometry::PureQuadEquivalenceKind::CornerWedgeIsolation;
        equivalence.isolationTransitions = occurrence.cornerWedgeIsolation;
        for (const auto &transition : equivalence.isolationTransitions) {
          equivalence.isolationSeams.push_back(transition.seam);
        }
        std::sort(equivalence.isolationSeams.begin(),
                  equivalence.isolationSeams.end());
        equivalence.isolationSeams.erase(
            std::unique(equivalence.isolationSeams.begin(),
                        equivalence.isolationSeams.end()),
            equivalence.isolationSeams.end());
        quotient.equivalences.push_back(std::move(equivalence));
      }
    }
    for (const QuotientRelationCertificate &certificate :
         records.relationCertificates) {
      if (std::binary_search(members.begin(), members.end(), certificate.first) &&
          std::binary_search(members.begin(), members.end(), certificate.second)) {
        quotient.equivalences.push_back(certificate.evidence);
      }
    }
    std::sort(quotient.equivalences.begin(), quotient.equivalences.end());
    quotient.equivalences.erase(
        std::unique(quotient.equivalences.begin(), quotient.equivalences.end()),
        quotient.equivalences.end());
    records.classes.push_back(std::move(quotient));
  }
  std::sort(records.classes.begin(), records.classes.end(),
            [](const auto &first, const auto &second) {
              return first.id < second.id;
            });

  for (const SurfaceQuotientClass &quotient : records.classes) {
    const authority::OccurrenceId root = quotient.id.members.front();
    for (const authority::OccurrenceId target : quotient.id.members) {
      if (target == root) continue;
      const auto path =
          quotient_forest_path(root, target, selectedForestAdjacency);
      if (!path.has_value()) {
        SurfaceQuotientProductError error;
        error.code = SurfaceQuotientProductErrorCode::InvalidClassPartition;
        error.occurrence = target;
        return error;
      }
      QuotientSelectedPathCertificate pathCertificate(quotient.id, root, target);
      geometry::SelectedRelationPathCertificate legacy;
      legacy.sourceSupport = occurrenceById.at(root)->support;
      legacy.composedTransport = authority::GridAutomorphism::identity();
      bool hasProjectedStep = false;
      for (const QuotientForestTraversalEdge &edge : path.value()) {
        const auto certificate = certificateByRelation.find(edge.relation);
        if (certificate == certificateByRelation.end()) {
          SurfaceQuotientProductError error;
          error.code = SurfaceQuotientProductErrorCode::RelationCertificateMissing;
          error.relation = edge.relation;
          return error;
        }
        pathCertificate.orderedRelations.push_back(edge.relation);
        pathCertificate.traversalOrientations.push_back(edge.orientation);
        authority::GridAutomorphism transport =
            certificate->second.relationTransport;
        std::optional<geometry::SelectedRelationStep> projectedStep =
            certificate->second.selectedRelationStep;
        if (edge.orientation == authority::Orientation::Reverse) {
          const auto reversedTransport = transport.checked_inverse();
          if (!reversedTransport.has_value()) {
            SurfaceQuotientProductError error;
            error.code = SurfaceQuotientProductErrorCode::RelationCertificateConflict;
            error.relation = edge.relation;
            return error;
          }
          transport = reversedTransport.value();
          if (projectedStep.has_value()) {
            const auto reversedStep =
                reverse_selected_relation_step(projectedStep.value());
            if (!reversedStep.has_value()) {
              SurfaceQuotientProductError error;
              error.code = SurfaceQuotientProductErrorCode::RelationCertificateConflict;
              error.relation = edge.relation;
              return error;
            }
            projectedStep = reversedStep;
          }
        }
        const auto composedPath =
            authority::checked_compose(transport, pathCertificate.composedTransport);
        if (!composedPath.has_value()) {
          SurfaceQuotientProductError error;
          error.code = SurfaceQuotientProductErrorCode::RelationCertificateConflict;
          error.relation = edge.relation;
          return error;
        }
        pathCertificate.composedTransport = composedPath.value();
        if (projectedStep.has_value()) {
          if (!legacy.orderedSteps.empty() &&
              legacy.orderedSteps.back().toChartComponent !=
                  projectedStep->fromChartComponent) {
            SurfaceQuotientProductError error;
            error.code = SurfaceQuotientProductErrorCode::RelationCertificateConflict;
            error.relation = edge.relation;
            return error;
          }
          const auto composedLegacy = authority::checked_compose(
              projectedStep->appliedTransport, legacy.composedTransport);
          if (!composedLegacy.has_value()) {
            SurfaceQuotientProductError error;
            error.code = SurfaceQuotientProductErrorCode::RelationCertificateConflict;
            error.relation = edge.relation;
            return error;
          }
          legacy.composedTransport = composedLegacy.value();
          legacy.orderedSteps.push_back(projectedStep.value());
          hasProjectedStep = true;
        }
      }
      if (hasProjectedStep) {
        legacy.startChartComponent = legacy.orderedSteps.front().fromChartComponent;
        legacy.endChartComponent = legacy.orderedSteps.back().toChartComponent;
        legacy.startChart = legacy.orderedSteps.front().fromChart;
        legacy.endChart = legacy.orderedSteps.back().toChart;
        if (!legacy.valid()) {
          SurfaceQuotientProductError error;
          error.code = SurfaceQuotientProductErrorCode::RelationCertificateConflict;
          return error;
        }
        pathCertificate.legacyProjection = std::move(legacy);
      }
      records.selectedPaths.push_back(std::move(pathCertificate));
    }
  }
  std::sort(records.selectedPaths.begin(), records.selectedPaths.end());

  for (const SurfaceOccurrenceCell &cell : occurrenceComplex.cells()) {
    std::array<SurfaceQuotientClassId, 4> cornerClasses = {
        classByOccurrence.at(cell.cornerOccurrences[0]),
        classByOccurrence.at(cell.cornerOccurrences[1]),
        classByOccurrence.at(cell.cornerOccurrences[2]),
        classByOccurrence.at(cell.cornerOccurrences[3])};
    records.classedCells.emplace_back(cell.id, std::move(cornerClasses));
  }
  std::sort(records.classedCells.begin(), records.classedCells.end(),
            [](const auto &first, const auto &second) {
              return first.id < second.id;
            });

  return publish_records_for_validation(occurrenceComplex, std::move(records));
}

SurfaceQuotientProducer::ConstructionResult
SurfaceQuotientProducer::publish_records_for_validation(
    const SurfaceOccurrenceComplex &occurrenceComplex,
    SurfaceQuotientValidationRecords records) {
  SurfaceQuotientProductError error;
  const auto &ownedRelations = occurrenceComplex.owned_relations();
  const auto &occurrences = occurrenceComplex.occurrences();

  std::map<authority::OccurrenceId, const SurfaceOccurrence *> occurrenceById;
  for (const SurfaceOccurrence &occurrence : occurrences) {
    if (!occurrenceById.emplace(occurrence.id, &occurrence).second) {
      error.code = SurfaceQuotientProductErrorCode::SourceAuthorityMismatch;
      error.occurrence = occurrence.id;
      return error;
    }
  }
  std::set<SurfaceOccurrenceRelationId> ownedIds;
  std::map<SurfaceOccurrenceRelationId, const SurfaceOccurrenceRelation *>
      ownedById;
  for (const SurfaceOccurrenceRelation &relation : ownedRelations) {
    ownedIds.insert(relation.id);
    ownedById.emplace(relation.id, &relation);
  }

  std::map<SurfaceOccurrenceRelationId, const QuotientRelationCertificate *>
      certificateById;
  for (const QuotientRelationCertificate &certificate :
       records.relationCertificates) {
    if (ownedIds.count(certificate.relation) == 0U) {
      error.code = SurfaceQuotientProductErrorCode::UnownedRelationUse;
      error.relation = certificate.relation;
      return error;
    }
    if (!certificateById.emplace(certificate.relation, &certificate).second) {
      error.code = SurfaceQuotientProductErrorCode::RelationCertificateDuplicate;
      error.relation = certificate.relation;
      return error;
    }
    if (certificate.first != certificate.relation.first ||
        certificate.second != certificate.relation.second ||
        occurrenceById.count(certificate.first) == 0U ||
        occurrenceById.count(certificate.second) == 0U) {
      error.code = SurfaceQuotientProductErrorCode::RelationCertificateConflict;
      error.relation = certificate.relation;
      return error;
    }
    if (certificate.relation.kind ==
            SurfaceOccurrenceRelationKind::OrdinaryFront &&
        certificate.relationTransport != authority::GridAutomorphism::identity()) {
      error.code = SurfaceQuotientProductErrorCode::RelationCertificateConflict;
      error.relation = certificate.relation;
      return error;
    }
  }
  for (const SurfaceOccurrenceRelationId &owned : ownedIds) {
    if (certificateById.count(owned) == 0U) {
      error.code = SurfaceQuotientProductErrorCode::RelationCertificateMissing;
      error.relation = owned;
      return error;
    }
  }

  std::map<SurfaceOccurrenceRelationId, const QuotientRelationConsumption *>
      consumptionById;
  for (const QuotientRelationConsumption &consumption :
       records.relationConsumptions) {
    if (ownedIds.count(consumption.relation) == 0U) {
      error.code = SurfaceQuotientProductErrorCode::UnownedRelationUse;
      error.relation = consumption.relation;
      return error;
    }
    if (!consumptionById.emplace(consumption.relation, &consumption).second) {
      error.code = SurfaceQuotientProductErrorCode::RelationConsumptionDuplicate;
      error.relation = consumption.relation;
      return error;
    }
  }
  for (const SurfaceOccurrenceRelationId &owned : ownedIds) {
    if (consumptionById.count(owned) == 0U) {
      error.code = SurfaceQuotientProductErrorCode::RelationConsumptionMissing;
      error.relation = owned;
      return error;
    }
  }

  std::map<authority::OccurrenceId, int> dispositionIndex;
  for (int index = 0; index < static_cast<int>(occurrences.size()); ++index) {
    dispositionIndex.emplace(occurrences[static_cast<std::size_t>(index)].id,
                             index);
  }
  std::vector<int> dispositionParent(occurrences.size());
  std::vector<int> dispositionRank(occurrences.size(), 0);
  std::iota(dispositionParent.begin(), dispositionParent.end(), 0);
  const auto disposition_find = [&](int value) {
    int root = value;
    while (dispositionParent[static_cast<std::size_t>(root)] != root) {
      root = dispositionParent[static_cast<std::size_t>(root)];
    }
    while (dispositionParent[static_cast<std::size_t>(value)] != value) {
      const int next = dispositionParent[static_cast<std::size_t>(value)];
      dispositionParent[static_cast<std::size_t>(value)] = root;
      value = next;
    }
    return root;
  };
  const auto disposition_unite = [&](const authority::OccurrenceId first,
                                     const authority::OccurrenceId second) {
    int firstRoot = disposition_find(dispositionIndex.at(first));
    int secondRoot = disposition_find(dispositionIndex.at(second));
    if (firstRoot == secondRoot) return false;
    if (dispositionRank[static_cast<std::size_t>(firstRoot)] <
        dispositionRank[static_cast<std::size_t>(secondRoot)]) {
      std::swap(firstRoot, secondRoot);
    }
    dispositionParent[static_cast<std::size_t>(secondRoot)] = firstRoot;
    if (dispositionRank[static_cast<std::size_t>(firstRoot)] ==
        dispositionRank[static_cast<std::size_t>(secondRoot)]) {
      ++dispositionRank[static_cast<std::size_t>(firstRoot)];
    }
    return true;
  };
  for (const auto &[relation, certificate] : certificateById) {
    const bool joining = disposition_unite(certificate->first, certificate->second);
    const auto expectedDisposition =
        joining ? QuotientRelationDisposition::Joining
                : QuotientRelationDisposition::CycleClosing;
    const auto *consumption = consumptionById.at(relation);
    if (consumption->disposition != expectedDisposition ||
        (joining && consumption->selectedPathTransport !=
                        certificate->relationTransport)) {
      error.code = SurfaceQuotientProductErrorCode::RelationConsumptionConflict;
      error.relation = relation;
      return error;
    }
  }

  std::set<SurfaceOccurrenceRelationId> forestRelations;
  for (const QuotientForestEdge &edge : records.selectedForest) {
    const auto consumption = consumptionById.find(edge.relation);
    const auto certificate = certificateById.find(edge.relation);
    if (consumption == consumptionById.end() ||
        certificate == certificateById.end() ||
        consumption->second->disposition !=
            QuotientRelationDisposition::Joining ||
        edge.first != certificate->second->first ||
        edge.second != certificate->second->second ||
        !forestRelations.insert(edge.relation).second) {
      error.code = SurfaceQuotientProductErrorCode::RelationConsumptionConflict;
      error.relation = edge.relation;
      return error;
    }
  }
  const QuotientForestAdjacency forestAdjacency =
      quotient_forest_adjacency(records.selectedForest);
  for (const auto &[relation, consumption] : consumptionById) {
    const bool inForest = forestRelations.count(relation) != 0U;
    if ((consumption->disposition == QuotientRelationDisposition::Joining) !=
        inForest) {
      error.code = SurfaceQuotientProductErrorCode::RelationConsumptionConflict;
      error.relation = relation;
      return error;
    }
    if (consumption->disposition == QuotientRelationDisposition::CycleClosing) {
      const auto path = quotient_forest_path(
          certificateById.at(relation)->first,
          certificateById.at(relation)->second, forestAdjacency);
      if (!path.has_value()) {
        error.code = SurfaceQuotientProductErrorCode::RelationConsumptionConflict;
        error.relation = relation;
        return error;
      }
      authority::GridAutomorphism pathTransport =
          authority::GridAutomorphism::identity();
      for (const QuotientForestTraversalEdge &edge : path.value()) {
        const auto pathCertificate = certificateById.find(edge.relation);
        if (pathCertificate == certificateById.end()) {
          error.code = SurfaceQuotientProductErrorCode::RelationCertificateMissing;
          error.relation = edge.relation;
          return error;
        }
        authority::GridAutomorphism transport =
            pathCertificate->second->relationTransport;
        if (edge.orientation == authority::Orientation::Reverse) {
          const auto reversedTransport = transport.checked_inverse();
          if (!reversedTransport.has_value()) {
            error.code = SurfaceQuotientProductErrorCode::RelationConsumptionConflict;
            error.relation = relation;
            return error;
          }
          transport = reversedTransport.value();
        }
        const auto composedPath =
            authority::checked_compose(transport, pathTransport);
        if (!composedPath.has_value()) {
          error.code = SurfaceQuotientProductErrorCode::RelationConsumptionConflict;
          error.relation = relation;
          return error;
        }
        pathTransport = composedPath.value();
      }
      if (pathTransport != consumption->selectedPathTransport) {
        error.code = SurfaceQuotientProductErrorCode::RelationConsumptionConflict;
        error.relation = relation;
        return error;
      }
      if (pathTransport != certificateById.at(relation)->relationTransport) {
        error.code = SurfaceQuotientProductErrorCode::HolonomyConflict;
        error.relation = relation;
        // The residual is diagnostic. It is omitted when it has no value.
        const auto reversedPath = pathTransport.checked_inverse();
        if (reversedPath.has_value()) {
          const auto residual = authority::checked_compose(
              reversedPath.value(), certificateById.at(relation)->relationTransport);
          if (residual.has_value()) error.residual = residual.value();
        }
        return error;
      }
    }
  }

  for (const QuotientRelationCertificate &certificate :
       records.relationCertificates) {
    const auto owner = ownedById.find(certificate.relation);
    if (owner == ownedById.end()) {
      error.code = SurfaceQuotientProductErrorCode::UnownedRelationUse;
      error.relation = certificate.relation;
      return error;
    }
    const SurfaceOccurrenceRelationEvidence &authorityEvidence =
        owner->second->evidence;
    const bool matchesAuthority =
        authorityEvidence.canonicalTransport.has_value() &&
        certificate.relationTransport ==
            authorityEvidence.canonicalTransport.value() &&
        certificate.evidence == authorityEvidence.equivalence &&
        certificate.selectedRelationStep ==
            authorityEvidence.canonicalSelectedStep;
    if (matchesAuthority) continue;

    error.relation = certificate.relation;
    switch (certificate.relation.kind) {
    case SurfaceOccurrenceRelationKind::HardRail:
      error.code = SurfaceQuotientProductErrorCode::InvalidHardRailTransport;
      break;
    case SurfaceOccurrenceRelationKind::Periodic:
      error.code = SurfaceQuotientProductErrorCode::InvalidPeriodicTransport;
      break;
    case SurfaceOccurrenceRelationKind::OrdinaryFront:
    case SurfaceOccurrenceRelationKind::SingularityPort:
      error.code = SurfaceQuotientProductErrorCode::RelationCertificateConflict;
      break;
    }
    return error;
  }

  std::set<authority::OccurrenceId> partitionedOccurrences;
  std::map<authority::OccurrenceId, SurfaceQuotientClassId> classByOccurrence;
  for (const SurfaceQuotientClass &quotient : records.classes) {
    if (quotient.id.members.empty() || quotient.members != quotient.id.members ||
        !std::is_sorted(quotient.id.members.begin(), quotient.id.members.end()) ||
        std::adjacent_find(quotient.id.members.begin(), quotient.id.members.end()) !=
            quotient.id.members.end()) {
      error.code = SurfaceQuotientProductErrorCode::InvalidClassPartition;
      return error;
    }
    for (const authority::OccurrenceId member : quotient.id.members) {
      if (occurrenceById.count(member) == 0U) {
        error.code = SurfaceQuotientProductErrorCode::MissingOccurrenceMember;
        error.occurrence = member;
        return error;
      }
      if (!partitionedOccurrences.insert(member).second) {
        error.code = SurfaceQuotientProductErrorCode::InvalidClassPartition;
        error.occurrence = member;
        return error;
      }
      classByOccurrence.emplace(member, quotient.id);
    }
  }
  if (partitionedOccurrences.size() != occurrences.size()) {
    error.code = SurfaceQuotientProductErrorCode::MissingOccurrenceMember;
    return error;
  }
  for (const QuotientRelationCertificate &certificate :
       records.relationCertificates) {
    if (classByOccurrence.at(certificate.first) !=
        classByOccurrence.at(certificate.second)) {
      error.code = SurfaceQuotientProductErrorCode::InvalidClassPartition;
      error.relation = certificate.relation;
      return error;
    }
  }

  std::map<authority::OccurrenceId, int> closureIndex;
  for (int index = 0; index < static_cast<int>(occurrences.size()); ++index) {
    closureIndex.emplace(occurrences[static_cast<std::size_t>(index)].id, index);
  }
  std::vector<int> closureParent(occurrences.size());
  std::iota(closureParent.begin(), closureParent.end(), 0);
  const auto closure_find = [&](int value) {
    int root = value;
    while (closureParent[static_cast<std::size_t>(root)] != root) {
      root = closureParent[static_cast<std::size_t>(root)];
    }
    while (closureParent[static_cast<std::size_t>(value)] != value) {
      const int next = closureParent[static_cast<std::size_t>(value)];
      closureParent[static_cast<std::size_t>(value)] = root;
      value = next;
    }
    return root;
  };
  const auto closure_unite = [&](const authority::OccurrenceId first,
                                 const authority::OccurrenceId second) {
    const int firstRoot = closure_find(closureIndex.at(first));
    const int secondRoot = closure_find(closureIndex.at(second));
    if (firstRoot != secondRoot) {
      closureParent[static_cast<std::size_t>(secondRoot)] = firstRoot;
    }
  };
  for (const QuotientRelationCertificate &certificate :
       records.relationCertificates) {
    closure_unite(certificate.first, certificate.second);
  }
  std::map<int, std::vector<authority::OccurrenceId>> closureMembers;
  for (const auto &[id, index] : closureIndex) {
    closureMembers[closure_find(index)].push_back(id);
  }
  std::set<SurfaceQuotientClassId> expectedClasses;
  for (auto &[root, members] : closureMembers) {
    (void)root;
    std::sort(members.begin(), members.end());
    expectedClasses.insert(SurfaceQuotientClassId{members});
  }
  std::set<SurfaceQuotientClassId> publishedClasses;
  for (const SurfaceQuotientClass &quotient : records.classes) {
    publishedClasses.insert(quotient.id);
  }
  if (expectedClasses != publishedClasses) {
    error.code = SurfaceQuotientProductErrorCode::InvalidClassPartition;
    return error;
  }

  std::set<std::pair<SurfaceQuotientClassId, authority::OccurrenceId>>
      publishedPathTargets;
  for (const QuotientSelectedPathCertificate &published : records.selectedPaths) {
    if (published.quotientClass.members.empty() ||
        published.root != published.quotientClass.members.front() ||
        published.target == published.root ||
        !std::binary_search(published.quotientClass.members.begin(),
                            published.quotientClass.members.end(),
                            published.target) ||
        published.orderedRelations.size() !=
            published.traversalOrientations.size() ||
        !publishedPathTargets
             .insert({published.quotientClass, published.target})
             .second) {
      error.code = SurfaceQuotientProductErrorCode::RelationConsumptionConflict;
      return error;
    }
    const auto expectedPath = quotient_forest_path(
        published.root, published.target, forestAdjacency);
    if (!expectedPath.has_value() ||
        expectedPath->size() != published.orderedRelations.size()) {
      error.code = SurfaceQuotientProductErrorCode::RelationConsumptionConflict;
      return error;
    }
    authority::GridAutomorphism composed =
        authority::GridAutomorphism::identity();
    std::vector<geometry::SelectedRelationStep> projectedSteps;
    for (std::size_t index = 0; index < expectedPath->size(); ++index) {
      const auto &edge = expectedPath.value()[index];
      if (published.orderedRelations[index] != edge.relation ||
          published.traversalOrientations[index] != edge.orientation) {
        error.code = SurfaceQuotientProductErrorCode::RelationConsumptionConflict;
        error.relation = edge.relation;
        return error;
      }
      const auto certificate = certificateById.find(edge.relation);
      if (certificate == certificateById.end()) {
        error.code = SurfaceQuotientProductErrorCode::RelationCertificateMissing;
        error.relation = edge.relation;
        return error;
      }
      authority::GridAutomorphism transport =
          certificate->second->relationTransport;
      std::optional<geometry::SelectedRelationStep> step =
          certificate->second->selectedRelationStep;
      if (edge.orientation == authority::Orientation::Reverse) {
        const auto reversedTransport = transport.checked_inverse();
        if (!reversedTransport.has_value()) {
          error.code = SurfaceQuotientProductErrorCode::RelationConsumptionConflict;
          error.relation = edge.relation;
          return error;
        }
        transport = reversedTransport.value();
        if (step.has_value()) {
          const auto reversedStep = reverse_selected_relation_step(step.value());
          if (!reversedStep.has_value()) {
            error.code = SurfaceQuotientProductErrorCode::RelationConsumptionConflict;
            error.relation = edge.relation;
            return error;
          }
          step = reversedStep;
        }
      }
      const auto composedPath = authority::checked_compose(transport, composed);
      if (!composedPath.has_value()) {
        error.code = SurfaceQuotientProductErrorCode::RelationConsumptionConflict;
        error.relation = edge.relation;
        return error;
      }
      composed = composedPath.value();
      if (step.has_value()) projectedSteps.push_back(step.value());
    }
    if (published.composedTransport != composed ||
        published.legacyProjection.has_value() != !projectedSteps.empty()) {
      error.code = SurfaceQuotientProductErrorCode::RelationConsumptionConflict;
      return error;
    }
    if (published.legacyProjection.has_value()) {
      const auto &legacy = published.legacyProjection.value();
      if (legacy.orderedSteps != projectedSteps || !legacy.valid()) {
        error.code = SurfaceQuotientProductErrorCode::RelationConsumptionConflict;
        return error;
      }
    }
  }
  std::size_t expectedPathCount = 0U;
  for (const SurfaceQuotientClass &quotient : records.classes) {
    expectedPathCount += quotient.id.members.size() - 1U;
  }
  if (publishedPathTargets.size() != expectedPathCount) {
    error.code = SurfaceQuotientProductErrorCode::RelationConsumptionConflict;
    return error;
  }

  std::set<authority::CellId> classedCellIds;
  for (const SurfaceQuotientCell &cell : records.classedCells) {
    if (!classedCellIds.insert(cell.id).second) {
      error.code = SurfaceQuotientProductErrorCode::NonBijectiveMaterialization;
      error.cell = cell.id;
      return error;
    }
    if (std::set<SurfaceQuotientClassId>(cell.corners.begin(), cell.corners.end())
            .size() != 4U) {
      error.code = SurfaceQuotientProductErrorCode::DegenerateClassedQuad;
      error.cell = cell.id;
      return error;
    }
  }
  std::set<authority::CellId> sourceCellIds;
  for (const SurfaceOccurrenceCell &cell : occurrenceComplex.cells()) {
    sourceCellIds.insert(cell.id);
    const auto classed = std::find_if(
        records.classedCells.begin(), records.classedCells.end(),
        [&](const SurfaceQuotientCell &candidate) { return candidate.id == cell.id; });
    if (classed == records.classedCells.end()) {
      error.code = SurfaceQuotientProductErrorCode::NonBijectiveMaterialization;
      error.cell = cell.id;
      return error;
    }
    for (std::size_t corner = 0; corner < 4U; ++corner) {
      if (classed->corners[corner] !=
          classByOccurrence.at(cell.cornerOccurrences[corner])) {
        error.code = SurfaceQuotientProductErrorCode::NonBijectiveMaterialization;
        error.cell = cell.id;
        return error;
      }
    }
  }
  if (sourceCellIds != classedCellIds) {
    error.code = SurfaceQuotientProductErrorCode::NonBijectiveMaterialization;
    return error;
  }

  QuotientCertificate quotientCertificate;
  quotientCertificate.ownedRelationCount = ownedIds.size();
  quotientCertificate.relationCertificateCount =
      records.relationCertificates.size();
  quotientCertificate.consumptionCount = records.relationConsumptions.size();
  quotientCertificate.joiningCount = forestRelations.size();
  quotientCertificate.cycleClosingCount =
      records.relationConsumptions.size() - forestRelations.size();
  quotientCertificate.relationBijection =
      certificateById.size() == ownedIds.size() &&
      consumptionById.size() == ownedIds.size();
  quotientCertificate.exactForest = true;
  quotientCertificate.exactCycleConsistency = true;
  quotientCertificate.exactTransitivePartition = true;

  MaterializationCertificate materializationCertificate;
  materializationCertificate.sourceCellCount = occurrenceComplex.cells().size();
  materializationCertificate.classedCellCount = records.classedCells.size();
  materializationCertificate.sourceOccurrenceCount = occurrences.size();
  materializationCertificate.classMemberCount = partitionedOccurrences.size();
  materializationCertificate.exactCellBijection = true;
  materializationCertificate.exactOccurrencePartition = true;
  materializationCertificate.noDegenerateClassedQuad = true;

  return SurfaceQuotientProduct(std::move(records), quotientCertificate,
                                materializationCertificate);
}


namespace {

using QuotientOccurrencePair =
    std::pair<authority::OccurrenceId, authority::OccurrenceId>;

QuotientOccurrencePair canonical_occurrence_pair(authority::OccurrenceId first,
                                                   authority::OccurrenceId second) {
  if (second < first) std::swap(first, second);
  return {first, second};
}

std::optional<authority::SourceEdgeTopologyKey> quotient_side_span_carrier(
    const SurfaceOccurrenceSideSpan &span) {
  if (span.collinearEdge.has_value()) return span.collinearEdge;
  if (const auto *edge =
          std::get_if<authority::SourceEdgeSupport>(&span.support)) {
    return edge->edge;
  }
  return std::nullopt;
}

bool quotient_side_is_hard_feature_protected(
    const SurfaceOccurrenceCell &cell, const std::size_t side,
    const std::set<authority::SourceEdgeTopologyKey> &hardFeatureRailEdges) {
  const auto &authority = cell.directedSideAuthority[side];
  if (authority.spans.empty()) return false;
  for (const SurfaceOccurrenceSideSpan &span : authority.spans) {
    const auto carrier = quotient_side_span_carrier(span);
    if (!carrier.has_value() || hardFeatureRailEdges.count(*carrier) == 0U) {
      return false;
    }
  }
  return true;
}

std::variant<SurfaceQuotientClosedComplexView, SurfaceQuotientProductError>
build_surface_quotient_closed_complex_view(
    const SurfaceOccurrenceComplex &occurrenceComplex,
    const SurfaceQuotientProduct &quotientProduct,
    const std::set<authority::SourceEdgeTopologyKey> &hardFeatureRailEdges) {
  struct SideRecord {
    SurfaceQuotientSideId id;
    authority::OccurrenceId firstOccurrence;
    authority::OccurrenceId secondOccurrence;
    SurfaceQuotientClassId firstClass;
    SurfaceQuotientClassId secondClass;
    const SurfaceOccurrenceCell *cell = nullptr;
    std::size_t side = 0U;
  };

  SurfaceQuotientProductError error;
  std::map<authority::OccurrenceId, SurfaceQuotientClassId> classByOccurrence;
  for (const SurfaceQuotientClass &quotientClass : quotientProduct.classes()) {
    for (const authority::OccurrenceId member : quotientClass.id.members) {
      if (!classByOccurrence.emplace(member, quotientClass.id).second) {
        error.code = SurfaceQuotientProductErrorCode::InvalidClassPartition;
        error.occurrence = member;
        return error;
      }
    }
  }

  std::map<authority::CellId, const SurfaceQuotientCell *> quotientCellById;
  for (const SurfaceQuotientCell &cell : quotientProduct.classed_cells()) {
    quotientCellById.emplace(cell.id, &cell);
  }

  std::vector<SideRecord> sides;
  sides.reserve(occurrenceComplex.cells().size() * 4U);
  for (const SurfaceOccurrenceCell &cell : occurrenceComplex.cells()) {
    const auto quotientCell = quotientCellById.find(cell.id);
    if (quotientCell == quotientCellById.end()) {
      error.code = SurfaceQuotientProductErrorCode::ClosedComplexSideIncidenceMismatch;
      error.cell = cell.id;
      return error;
    }
    for (std::size_t side = 0U; side < 4U; ++side) {
      const auto [firstOccurrence, secondOccurrence] = cell.directedSides[side];
      const auto firstClass = classByOccurrence.find(firstOccurrence);
      const auto secondClass = classByOccurrence.find(secondOccurrence);
      if (firstClass == classByOccurrence.end() ||
          secondClass == classByOccurrence.end() ||
          quotientCell->second->corners[side] != firstClass->second ||
          quotientCell->second->corners[(side + 1U) % 4U] != secondClass->second) {
        error.code = SurfaceQuotientProductErrorCode::ClosedComplexSideIncidenceMismatch;
        error.cell = cell.id;
        return error;
      }
      sides.push_back({SurfaceQuotientSideId{cell.id,
                                             static_cast<std::uint8_t>(side)},
                       firstOccurrence, secondOccurrence, firstClass->second,
                       secondClass->second, &cell, side});
    }
  }
  std::sort(sides.begin(), sides.end(),
            [](const SideRecord &a, const SideRecord &b) { return a.id < b.id; });

  std::map<QuotientOccurrencePair, const QuotientRelationCertificate *>
      relationByEndpoints;
  for (const QuotientRelationCertificate &certificate :
       quotientProduct.relation_certificates()) {
    const auto key =
        canonical_occurrence_pair(certificate.first, certificate.second);
    if (!relationByEndpoints.emplace(key, &certificate).second) {
      error.code = SurfaceQuotientProductErrorCode::ClosedComplexRelationLabelMismatch;
      error.relation = certificate.relation;
      return error;
    }
  }

  SurfaceQuotientClosedComplexView view;
  view.vertices.reserve(quotientProduct.classes().size());
  for (const SurfaceQuotientClass &quotientClass : quotientProduct.classes()) {
    view.vertices.push_back(quotientClass.id);
  }
  std::sort(view.vertices.begin(), view.vertices.end());
  view.quads = quotientProduct.classed_cells();

  std::vector<unsigned char> consumed(sides.size(), 0U);
  for (std::size_t i = 0U; i < sides.size(); ++i) {
    if (consumed[i] != 0U) continue;
    const SideRecord &firstSide = sides[i];
    std::optional<std::size_t> matched;
    const QuotientRelationCertificate *firstEndpointRelation = nullptr;
    const QuotientRelationCertificate *secondEndpointRelation = nullptr;
    for (std::size_t j = i + 1U; j < sides.size(); ++j) {
      if (consumed[j] != 0U) continue;
      const SideRecord &secondSide = sides[j];
      if (firstSide.firstClass != secondSide.secondClass ||
          firstSide.secondClass != secondSide.firstClass) {
        continue;
      }
      const auto firstRelation = relationByEndpoints.find(
          canonical_occurrence_pair(firstSide.firstOccurrence,
                                    secondSide.secondOccurrence));
      const auto secondRelation = relationByEndpoints.find(
          canonical_occurrence_pair(firstSide.secondOccurrence,
                                    secondSide.firstOccurrence));
      if (firstRelation == relationByEndpoints.end() ||
          secondRelation == relationByEndpoints.end()) {
        continue;
      }
      if (matched.has_value()) {
        error.code = SurfaceQuotientProductErrorCode::ClosedComplexSideIncidenceMismatch;
        error.cell = firstSide.id.cell;
        return error;
      }
      matched = j;
      firstEndpointRelation = firstRelation->second;
      secondEndpointRelation = secondRelation->second;
    }

    SurfaceQuotientBoundaryEdge edge;
    edge.id.incidentSides.push_back(firstSide.id);
    edge.first = std::min(firstSide.firstClass, firstSide.secondClass);
    edge.second = std::max(firstSide.firstClass, firstSide.secondClass);
    const bool firstProtected = quotient_side_is_hard_feature_protected(
        *firstSide.cell, firstSide.side, hardFeatureRailEdges);
    edge.hardFeatureProtected = firstProtected;

    if (matched.has_value()) {
      const SideRecord &secondSide = sides[*matched];
      consumed[*matched] = 1U;
      edge.id.incidentSides.push_back(secondSide.id);
      std::sort(edge.id.incidentSides.begin(), edge.id.incidentSides.end());
      const bool secondProtected = quotient_side_is_hard_feature_protected(
          *secondSide.cell, secondSide.side, hardFeatureRailEdges);
      edge.hardFeatureProtected = firstProtected && secondProtected;

      if (firstEndpointRelation == nullptr || secondEndpointRelation == nullptr ||
          firstEndpointRelation->relation.kind !=
              secondEndpointRelation->relation.kind) {
        error.code = SurfaceQuotientProductErrorCode::ClosedComplexRelationLabelMismatch;
        error.cell = firstSide.id.cell;
        return error;
      }
      edge.evidence = {firstEndpointRelation->relation,
                       secondEndpointRelation->relation};
      std::sort(edge.evidence.begin(), edge.evidence.end());
      switch (firstEndpointRelation->relation.kind) {
      case SurfaceOccurrenceRelationKind::OrdinaryFront:
        edge.relationKind = SurfaceQuotientEdgeRelationKind::Ordinary;
        break;
      case SurfaceOccurrenceRelationKind::HardRail:
        if (firstEndpointRelation->relation.hardRail !=
                secondEndpointRelation->relation.hardRail ||
            !firstEndpointRelation->relation.hardRail.has_value()) {
          error.code = SurfaceQuotientProductErrorCode::ClosedComplexRelationLabelMismatch;
          error.relation = firstEndpointRelation->relation;
          return error;
        }
        edge.relationKind = SurfaceQuotientEdgeRelationKind::HardRail;
        edge.hardRail = firstEndpointRelation->relation.hardRail;
        if (!edge.hardFeatureProtected) {
          error.code = SurfaceQuotientProductErrorCode::ClosedComplexHardFeatureAuthorityMismatch;
          error.relation = firstEndpointRelation->relation;
          return error;
        }
        break;
      case SurfaceOccurrenceRelationKind::Periodic:
        if (firstEndpointRelation->relation.periodicRelation !=
                secondEndpointRelation->relation.periodicRelation ||
            !firstEndpointRelation->relation.periodicRelation.has_value()) {
          error.code = SurfaceQuotientProductErrorCode::ClosedComplexRelationLabelMismatch;
          error.relation = firstEndpointRelation->relation;
          return error;
        }
        edge.relationKind = SurfaceQuotientEdgeRelationKind::Periodic;
        edge.periodicRelation = firstEndpointRelation->relation.periodicRelation;
        break;
      case SurfaceOccurrenceRelationKind::SingularityPort:
        error.code = SurfaceQuotientProductErrorCode::ClosedComplexRelationLabelMismatch;
        error.relation = firstEndpointRelation->relation;
        return error;
      }
    }
    consumed[i] = 1U;
    view.edges.push_back(std::move(edge));
  }

  std::sort(view.edges.begin(), view.edges.end(),
            [](const SurfaceQuotientBoundaryEdge &a,
               const SurfaceQuotientBoundaryEdge &b) { return a.id < b.id; });
  std::map<SurfaceQuotientSideId, std::size_t> edgeBySide;
  bool allClosed = true;
  for (std::size_t edgeIndex = 0U; edgeIndex < view.edges.size(); ++edgeIndex) {
    const auto &edge = view.edges[edgeIndex];
    if (edge.id.incidentSides.size() != 2U) allClosed = false;
    for (const SurfaceQuotientSideId &side : edge.id.incidentSides) {
      if (!edgeBySide.emplace(side, edgeIndex).second) {
        error.code = SurfaceQuotientProductErrorCode::ClosedComplexSideIncidenceMismatch;
        error.cell = side.cell;
        return error;
      }
    }
  }
  if (edgeBySide.size() != sides.size()) {
    error.code = SurfaceQuotientProductErrorCode::ClosedComplexSideIncidenceMismatch;
    return error;
  }

  std::vector<std::size_t> stripParent(view.edges.size());
  std::iota(stripParent.begin(), stripParent.end(), 0U);
  const auto stripFind = [&](std::size_t value) {
    std::size_t root = value;
    while (stripParent[root] != root) root = stripParent[root];
    while (stripParent[value] != value) {
      const std::size_t next = stripParent[value];
      stripParent[value] = root;
      value = next;
    }
    return root;
  };
  const auto stripUnite = [&](const std::size_t first,
                              const std::size_t second) {
    const std::size_t a = stripFind(first);
    const std::size_t b = stripFind(second);
    if (a != b) stripParent[b] = a;
  };
  std::map<SurfaceQuotientClassId, std::vector<std::size_t>> incidentEdges;
  for (std::size_t edgeIndex = 0U; edgeIndex < view.edges.size(); ++edgeIndex) {
    incidentEdges[view.edges[edgeIndex].first].push_back(edgeIndex);
    incidentEdges[view.edges[edgeIndex].second].push_back(edgeIndex);
  }
  for (const auto &[vertex, edges] : incidentEdges) {
    (void)vertex;
    if (edges.size() != 4U ||
        std::any_of(edges.begin(), edges.end(), [&](const std::size_t edgeIndex) {
          return view.edges[edgeIndex].id.incidentSides.size() != 2U;
        })) {
      continue;
    }
    for (const std::size_t first : edges) {
      const auto &firstSides = view.edges[first].id.incidentSides;
      std::optional<std::size_t> opposite;
      std::size_t oppositeCount = 0U;
      for (const std::size_t second : edges) {
        if (second == first) continue;
        const auto &secondSides = view.edges[second].id.incidentSides;
        const bool sharesQuad = std::any_of(
            firstSides.begin(), firstSides.end(), [&](const SurfaceQuotientSideId &a) {
              return std::any_of(
                  secondSides.begin(), secondSides.end(),
                  [&](const SurfaceQuotientSideId &b) { return a.cell == b.cell; });
            });
        if (sharesQuad) continue;
        ++oppositeCount;
        if (!opposite.has_value()) opposite = second;
      }
      if (oppositeCount != 1U || !opposite.has_value()) {
        error.code = SurfaceQuotientProductErrorCode::
            ClosedComplexStripContinuationMismatch;
        return error;
      }
      stripUnite(first, *opposite);
    }
  }

  std::map<std::size_t, SurfaceQuotientEdgeId> minimumEdgeByRoot;
  for (std::size_t edgeIndex = 0U; edgeIndex < view.edges.size(); ++edgeIndex) {
    const std::size_t root = stripFind(edgeIndex);
    const auto found = minimumEdgeByRoot.find(root);
    if (found == minimumEdgeByRoot.end() ||
        view.edges[edgeIndex].id < found->second) {
      minimumEdgeByRoot[root] = view.edges[edgeIndex].id;
    }
  }
  std::vector<std::pair<SurfaceQuotientEdgeId, std::size_t>> orderedStrips;
  for (const auto &[root, minimumEdge] : minimumEdgeByRoot) {
    orderedStrips.emplace_back(minimumEdge, root);
  }
  std::sort(orderedStrips.begin(), orderedStrips.end());
  std::map<std::size_t, std::uint32_t> stripOrdinalByRoot;
  for (std::size_t ordinal = 0U; ordinal < orderedStrips.size(); ++ordinal) {
    stripOrdinalByRoot.emplace(
        orderedStrips[ordinal].second, static_cast<std::uint32_t>(ordinal));
  }
  for (std::size_t edgeIndex = 0U; edgeIndex < view.edges.size(); ++edgeIndex) {
    view.edges[edgeIndex].stripOrdinal =
        stripOrdinalByRoot.at(stripFind(edgeIndex));
  }

  view.closed = allClosed;
  view.edgeIncidenceBijection = edgeBySide.size() == sides.size();
  view.protectionLabelsCertified = true;
  return view;
}

} // namespace

SurfaceQuotientProducer::ConstructionResult SurfaceQuotientProducer::produce(
    const SurfaceOccurrenceComplex &occurrences,
    const std::set<authority::SourceEdgeTopologyKey> &hardFeatureRailEdges) {
  ConstructionResult base = produce(occurrences);
  auto *product = std::get_if<SurfaceQuotientProduct>(&base);
  if (product == nullptr) return base;
  auto view = build_surface_quotient_closed_complex_view(
      occurrences, *product, hardFeatureRailEdges);
  if (const auto *error = std::get_if<SurfaceQuotientProductError>(&view)) {
    return *error;
  }
  product->closedComplexView_ =
      std::get<SurfaceQuotientClosedComplexView>(std::move(view));
  return base;
}

SurfaceQuotientSimplificationCandidateSet
extract_surface_quotient_simplification_candidates(
    const SurfaceQuotientClosedComplexView &view,
    const geometry::SurfaceSimplificationCandidateExtractionOptions &options) {
  SurfaceQuotientSimplificationCandidateSet result;
  if (!view.edgeIncidenceBijection || !view.protectionLabelsCertified) {
    return result;
  }

  std::map<SurfaceQuotientClassId, int> valence;
  std::set<SurfaceQuotientClassId> boundaryVertices;
  std::map<std::uint32_t, std::vector<const SurfaceQuotientBoundaryEdge *>>
      edgesByStrip;
  for (const SurfaceQuotientBoundaryEdge &edge : view.edges) {
    ++valence[edge.first];
    ++valence[edge.second];
    if (edge.id.incidentSides.size() == 1U) {
      boundaryVertices.insert(edge.first);
      boundaryVertices.insert(edge.second);
    }
    edgesByStrip[edge.stripOrdinal].push_back(&edge);
  }

  int stableId = 0;
  for (const auto &[stripOrdinal, stripEdges] : edgesByStrip) {
    if (static_cast<int>(stripEdges.size()) < options.minimumElements) continue;
    std::map<SurfaceQuotientClassId, int> stripDegree;
    SurfaceQuotientSimplificationCandidate candidate;
    candidate.stableId = stableId++;
    candidate.stripOrdinal = stripOrdinal;
    std::set<SurfaceQuotientClassId> candidateVertices;
    std::set<authority::CellId> candidateCells;
    std::set<authority::PeriodicRelationId> periodicRelations;
    for (const SurfaceQuotientBoundaryEdge *edge : stripEdges) {
      candidate.edges.push_back(edge->id);
      candidateVertices.insert(edge->first);
      candidateVertices.insert(edge->second);
      ++stripDegree[edge->first];
      ++stripDegree[edge->second];
      candidate.touchesHardFeature =
          candidate.touchesHardFeature || edge->hardFeatureProtected;
      candidate.touchesBoundary =
          candidate.touchesBoundary || edge->id.incidentSides.size() == 1U;
      if (edge->periodicRelation.has_value()) {
        periodicRelations.insert(edge->periodicRelation.value());
      }
      for (const SurfaceQuotientSideId &side : edge->id.incidentSides) {
        candidateCells.insert(side.cell);
      }
    }
    candidate.vertices.assign(candidateVertices.begin(), candidateVertices.end());
    candidate.cells.assign(candidateCells.begin(), candidateCells.end());
    candidate.periodicRelations.assign(periodicRelations.begin(),
                                       periodicRelations.end());
    for (const SurfaceQuotientClassId &vertex : candidate.vertices) {
      if (boundaryVertices.count(vertex) == 0U && valence[vertex] != 4) {
        candidate.touchesSingularity = true;
      }
    }

    int degreeOne = 0;
    bool validPathDegree = true;
    for (const auto &[vertex, degree] : stripDegree) {
      (void)vertex;
      if (degree == 1) {
        ++degreeOne;
      } else if (degree != 2) {
        validPathDegree = false;
      }
    }
    if (!validPathDegree) continue;
    if (degreeOne == 0 && options.classifyClosedLoops) {
      candidate.type = geometry::SurfaceSimplificationCandidateType::ClosedLoop;
      ++result.closedLoopCandidates;
    } else if (degreeOne == 2) {
      candidate.type = geometry::SurfaceSimplificationCandidateType::OpenStrip;
      ++result.openStripCandidates;
    } else {
      continue;
    }
    candidate.sideFeasible = !candidate.cells.empty();
    const bool protectedCandidate = candidate.touchesHardFeature ||
                                    candidate.touchesBoundary ||
                                    candidate.touchesSingularity;
    if (protectedCandidate) ++result.protectedCandidates;
    if (protectedCandidate &&
        !options.includeProtectedCandidatesForDiagnostics) {
      continue;
    }
    result.candidates.push_back(std::move(candidate));
  }
  return result;
}

const char *geometry_embedding_failure_name(
    const GeometryEmbeddingFailureCode code) {
  switch (code) {
  case GeometryEmbeddingFailureCode::MissingSourceSupport:
    return "MissingSourceSupport";
  case GeometryEmbeddingFailureCode::SourceSupportKindMismatch:
    return "SourceSupportKindMismatch";
  case GeometryEmbeddingFailureCode::SourceSupportIdentityMismatch:
    return "SourceSupportIdentityMismatch";
  case GeometryEmbeddingFailureCode::SourceSupportPointMismatch:
    return "SourceSupportPointMismatch";
  case GeometryEmbeddingFailureCode::SourceSupportFaceIncidenceMismatch:
    return "SourceSupportFaceIncidenceMismatch";
  case GeometryEmbeddingFailureCode::SourceSupportRelationEvidenceMismatch:
    return "SourceSupportRelationEvidenceMismatch";
  case GeometryEmbeddingFailureCode::CrossComponentBinding:
    return "CrossComponentBinding";
  case GeometryEmbeddingFailureCode::UncertifiedCrossSheetBinding:
    return "UncertifiedCrossSheetBinding";
  case GeometryEmbeddingFailureCode::MissingQuotientVertexEmbedding:
    return "MissingQuotientVertexEmbedding";
  case GeometryEmbeddingFailureCode::DuplicateQuotientVertexEmbedding:
    return "DuplicateQuotientVertexEmbedding";
  case GeometryEmbeddingFailureCode::NonFiniteEmbeddedGeometry:
    return "NonFiniteEmbeddedGeometry";
  case GeometryEmbeddingFailureCode::TopologyMutation:
    return "TopologyMutation";
  case GeometryEmbeddingFailureCode::MaterializedMeshInvalid:
    return "MaterializedMeshInvalid";
  }
  return "GeometryEmbeddingUnknownFailure";
}

SourceAttachedGeometryProducer::ConstructionResult
SourceAttachedGeometryProducer::produce(
    const Eigen::MatrixXd &sourceVertices,
    const Eigen::MatrixXi &sourceFaces,
    const SurfaceOccurrenceComplex &occurrenceComplex,
    const SurfaceQuotientProduct &quotientProduct) {
  const double sourceSupportPointTolerance =
      geometry::SurfacePointSourceSupportResolver::default_barycentric_tolerance();
  const geometry::SurfacePointSourceSupportResolver supportResolver(
      sourceFaces, sourceSupportPointTolerance);

  const auto fail = [&](const GeometryEmbeddingFailureCode code,
                        std::optional<SurfaceQuotientClassId> quotientClass = {},
                        std::optional<authority::OccurrenceId> occurrence = {},
                        std::optional<authority::CellId> cell = {},
                        std::string site = {}) -> ConstructionResult {
    GeometryEmbeddingFailure failure;
    failure.code = code;
    failure.quotientClass = std::move(quotientClass);
    failure.occurrence = occurrence;
    failure.cell = cell;
    failure.site = std::move(site);
    return failure;
  };

  if (sourceFaces.cols() != 3 || sourceVertices.cols() != 3 ||
      !supportResolver.available()) {
    return fail(GeometryEmbeddingFailureCode::SourceSupportFaceIncidenceMismatch,
                {}, {}, {}, "support-face");
  }

  std::map<authority::OccurrenceId, const SurfaceOccurrence *> occurrenceById;
  for (const SurfaceOccurrence &occurrence : occurrenceComplex.occurrences()) {
    if (!occurrenceById.emplace(occurrence.id, &occurrence).second) {
      return fail(GeometryEmbeddingFailureCode::TopologyMutation, {},
                  occurrence.id, {}, "occurrence-identity");
    }
  }

  std::map<authority::CellId, const SurfaceOccurrenceCell *> sourceCellById;
  for (const SurfaceOccurrenceCell &cell : occurrenceComplex.cells()) {
    if (!sourceCellById.emplace(cell.id, &cell).second) {
      return fail(GeometryEmbeddingFailureCode::TopologyMutation, {}, {},
                  cell.id, "cell-bijection");
    }
  }

  std::map<SurfaceOccurrenceRelationId, const SurfaceOccurrenceRelation *>
      relationById;
  for (const SurfaceOccurrenceRelation &relation :
       occurrenceComplex.owned_relations()) {
    if (!relationById.emplace(relation.id, &relation).second) {
      return fail(GeometryEmbeddingFailureCode::SourceSupportRelationEvidenceMismatch,
                  {}, relation.firstOccurrence, {}, "relation-evidence");
    }
  }

  std::map<authority::OccurrenceId, SurfaceQuotientClassId> classByOccurrence;
  for (const SurfaceQuotientClass &quotient : quotientProduct.classes()) {
    if (quotient.members.empty() || quotient.members != quotient.id.members) {
      return fail(GeometryEmbeddingFailureCode::TopologyMutation, quotient.id,
                  {}, {}, "class-bijection");
    }
    for (const authority::OccurrenceId member : quotient.members) {
      if (!classByOccurrence.emplace(member, quotient.id).second) {
        return fail(GeometryEmbeddingFailureCode::TopologyMutation, quotient.id,
                    member, {}, "class-bijection");
      }
    }
  }

  std::map<SurfaceQuotientClassId, std::size_t> selectedForestEdgesByClass;
  for (const QuotientForestEdge &edge : quotientProduct.selected_forest()) {
    const auto firstClass = classByOccurrence.find(edge.first);
    const auto secondClass = classByOccurrence.find(edge.second);
    if (firstClass == classByOccurrence.end() ||
        secondClass == classByOccurrence.end() ||
        firstClass->second != secondClass->second ||
        relationById.count(edge.relation) != 1U) {
      return fail(GeometryEmbeddingFailureCode::SourceSupportRelationEvidenceMismatch,
                  firstClass != classByOccurrence.end()
                      ? std::optional<SurfaceQuotientClassId>(firstClass->second)
                      : std::nullopt,
                  edge.first, {}, "relation-evidence");
    }
    ++selectedForestEdgesByClass[firstClass->second];
  }

  const auto source_vertex_at = [&](const int face, const int corner)
      -> std::optional<authority::SourceVertexId> {
    if (face < 0 || face >= sourceFaces.rows() || corner < 0 || corner >= 3) {
      return std::nullopt;
    }
    const auto id = authority::SourceVertexId::from_index(
        sourceFaces(face, corner),
        static_cast<std::size_t>(sourceVertices.rows()));
    if (!id.has_value()) return std::nullopt;
    return id.value();
  };

  std::map<authority::SourceEdgeTopologyKey, std::vector<int>>
      sourceFaceRowsByEdge;
  for (int face = 0; face < sourceFaces.rows(); ++face) {
    for (int side = 0; side < 3; ++side) {
      const auto edge = authority::SourceEdgeTopologyKey::from_indices(
          sourceFaces(face, side), sourceFaces(face, (side + 1) % 3),
          static_cast<std::size_t>(sourceVertices.rows()));
      if (!edge.has_value()) {
        return fail(
            GeometryEmbeddingFailureCode::SourceSupportFaceIncidenceMismatch,
            {}, {}, {}, "support-face");
      }
      sourceFaceRowsByEdge[edge.value()].push_back(face);
    }
  }
  for (auto &[edge, rows] : sourceFaceRowsByEdge) {
    (void)edge;
    std::sort(rows.begin(), rows.end());
    rows.erase(std::unique(rows.begin(), rows.end()), rows.end());
  }

  const auto edge_parameter =
      [&](const SurfaceOccurrence &occurrence,
          const authority::SourceEdgeTopologyKey &edge)
      -> std::optional<double> {
    if (!occurrence.point.valid() ||
        occurrence.point.face >= sourceFaces.rows() ||
        !occurrence.point.barycentric.allFinite()) {
      return std::nullopt;
    }
    std::optional<double> firstWeight;
    std::optional<double> secondWeight;
    for (int corner = 0; corner < 3; ++corner) {
      const auto vertex = source_vertex_at(occurrence.point.face, corner);
      if (!vertex.has_value()) return std::nullopt;
      if (*vertex == edge.first()) {
        firstWeight = occurrence.point.barycentric(corner);
      } else if (*vertex == edge.second()) {
        secondWeight = occurrence.point.barycentric(corner);
      }
    }
    if (!firstWeight.has_value() || !secondWeight.has_value()) {
      return std::nullopt;
    }
    const double denominator = *firstWeight + *secondWeight;
    if (!std::isfinite(denominator) || denominator == 0.0) {
      return std::nullopt;
    }
    const double parameter = *secondWeight / denominator;
    return std::isfinite(parameter) ? std::optional<double>(parameter)
                                    : std::nullopt;
  };

  const auto face_barycentrics =
      [&](const SurfaceOccurrence &occurrence,
          const authority::SourceFaceTopologyKey &face)
      -> std::optional<std::array<double, 3>> {
    if (!occurrence.point.valid() ||
        occurrence.point.face >= sourceFaces.rows() ||
        !occurrence.point.barycentric.allFinite()) {
      return std::nullopt;
    }
    std::array<double, 3> canonical = {0.0, 0.0, 0.0};
    std::array<bool, 3> assigned = {false, false, false};
    const auto &vertices = face.vertices();
    for (int corner = 0; corner < 3; ++corner) {
      const auto vertex = source_vertex_at(occurrence.point.face, corner);
      if (!vertex.has_value()) return std::nullopt;
      const auto found = std::find(vertices.begin(), vertices.end(), *vertex);
      if (found == vertices.end()) return std::nullopt;
      const std::size_t index =
          static_cast<std::size_t>(std::distance(vertices.begin(), found));
      canonical[index] = occurrence.point.barycentric(corner);
      assigned[index] = true;
    }
    if (!std::all_of(assigned.begin(), assigned.end(),
                     [](const bool value) { return value; })) {
      return std::nullopt;
    }
    return canonical;
  };

  const auto vertex_incident =
      [&](const SurfaceOccurrence &occurrence,
          const authority::SourceVertexSupport &support) {
    if (!occurrence.point.valid() ||
        occurrence.point.face >= sourceFaces.rows()) {
      return false;
    }
    for (int corner = 0; corner < 3; ++corner) {
      const auto vertex = source_vertex_at(occurrence.point.face, corner);
      if (vertex.has_value() && *vertex == support.vertex) return true;
    }
    return false;
  };

  std::multimap<SurfaceQuotientClassId,
                const QuotientSelectedPathCertificate *>
      selectedPathsByClass;
  for (const QuotientSelectedPathCertificate &path :
       quotientProduct.selected_paths()) {
    selectedPathsByClass.emplace(path.quotientClass, &path);
  }

  std::vector<SourceAttachedGeometryVertex> vertices;
  std::vector<SourceSupportCertificate> supportCertificates;
  std::set<SurfaceQuotientClassId> embeddedClasses;
  vertices.reserve(quotientProduct.classes().size());
  supportCertificates.reserve(quotientProduct.classes().size());
  // Each class visits only its own forest edges, in forest order.
  std::map<SurfaceQuotientClassId, std::vector<const QuotientForestEdge *>>
      forestEdgesByClass;
  for (const QuotientForestEdge &edge : quotientProduct.selected_forest()) {
    const auto edgeClass = classByOccurrence.find(edge.first);
    if (edgeClass != classByOccurrence.end()) {
      forestEdgesByClass[edgeClass->second].push_back(&edge);
    }
  }

  for (const SurfaceQuotientClass &quotient : quotientProduct.classes()) {
    if (quotient.members.empty()) {
      return fail(GeometryEmbeddingFailureCode::MissingQuotientVertexEmbedding,
                  quotient.id, {}, {}, "class-bijection");
    }
    if (!embeddedClasses.insert(quotient.id).second) {
      return fail(GeometryEmbeddingFailureCode::DuplicateQuotientVertexEmbedding,
                  quotient.id, {}, {}, "class-bijection");
    }
    if (selectedForestEdgesByClass[quotient.id] + 1U !=
        quotient.members.size()) {
      return fail(GeometryEmbeddingFailureCode::SourceSupportRelationEvidenceMismatch,
                  quotient.id, quotient.members.front(), {},
                  "relation-evidence");
    }

    for (const authority::OccurrenceId member : quotient.members) {
      if (occurrenceById.count(member) == 0U) {
        return fail(GeometryEmbeddingFailureCode::MissingSourceSupport,
                    quotient.id, member, {}, "support-missing");
      }
    }

    const auto representative_key = [&](const authority::OccurrenceId member) {
      const SurfaceOccurrence &occurrence = *occurrenceById.at(member);
      return std::tuple{occurrence.support, occurrence.cornerWedgeBindings,
                        occurrence.id};
    };
    const authority::OccurrenceId representative = *std::min_element(
        quotient.members.begin(), quotient.members.end(),
        [&](const authority::OccurrenceId first,
            const authority::OccurrenceId second) {
          return representative_key(first) < representative_key(second);
        });
    const SurfaceOccurrence &representativeOccurrence =
        *occurrenceById.at(representative);
    if (!representativeOccurrence.point.position.allFinite() ||
        !representativeOccurrence.point.barycentric.allFinite()) {
      return fail(GeometryEmbeddingFailureCode::NonFiniteEmbeddedGeometry,
                  quotient.id, representative, {}, "embedded-geometry");
    }

    const authority::SourceSupport publishedSupport =
        representativeOccurrence.support;
    const authority::SourceSupportKind publishedKind =
        authority::support_kind(publishedSupport);

    std::optional<double> representativeEdgeParameter;
    std::optional<std::array<double, 3>> representativeFaceBarycentrics;
    if (const auto *edge =
            std::get_if<authority::SourceEdgeSupport>(&publishedSupport)) {
      representativeEdgeParameter =
          edge_parameter(representativeOccurrence, edge->edge);
      if (!representativeEdgeParameter.has_value()) {
        return fail(
            GeometryEmbeddingFailureCode::SourceSupportFaceIncidenceMismatch,
            quotient.id, representative, {}, "support-face");
      }
    } else if (const auto *face =
                   std::get_if<authority::SourceFaceInteriorSupport>(
                       &publishedSupport)) {
      representativeFaceBarycentrics =
          face_barycentrics(representativeOccurrence, face->face);
      if (!representativeFaceBarycentrics.has_value()) {
        return fail(
            GeometryEmbeddingFailureCode::SourceSupportFaceIncidenceMismatch,
            quotient.id, representative, {}, "support-face");
      }
    } else {
      const auto *vertex =
          std::get_if<authority::SourceVertexSupport>(&publishedSupport);
      if (vertex == nullptr ||
          !vertex_incident(representativeOccurrence, *vertex)) {
        return fail(
            GeometryEmbeddingFailureCode::SourceSupportFaceIncidenceMismatch,
            quotient.id, representative, {}, "support-face");
      }
    }

    // A7 sheet membership is owned by the retained face-to-wedge bindings.
    // The flattened A5 list is only a consistency cache, not a source of
    // cross-sheet authority.
    const auto typed_wedge_sheets = [](const SurfaceOccurrence &occurrence) {
      std::set<authority::IsolationSheetId> sheets;
      for (const CornerWedgeFaceBinding &binding :
           occurrence.cornerWedgeBindings) {
        sheets.insert(binding.sheet);
      }
      return sheets;
    };
    std::set<geometry::SourceProjectionChart> charts;
    std::set<authority::SourceComponentId> sourceComponents;
    std::set<authority::TopologyRegionId> topologyRegions;
    std::set<authority::IsolationSheetId> isolationSheets;
    for (const authority::OccurrenceId member : quotient.members) {
      const SurfaceOccurrence &occurrence = *occurrenceById.at(member);
      if (!occurrence.point.position.allFinite() ||
          !occurrence.point.barycentric.allFinite()) {
        return fail(GeometryEmbeddingFailureCode::NonFiniteEmbeddedGeometry,
                    quotient.id, member, {}, "embedded-geometry");
      }
      if (authority::support_kind(occurrence.support) != publishedKind) {
        return fail(GeometryEmbeddingFailureCode::SourceSupportKindMismatch,
                    quotient.id, member, {}, "support-kind");
      }
      if (occurrence.support != publishedSupport) {
        return fail(GeometryEmbeddingFailureCode::SourceSupportIdentityMismatch,
                    quotient.id, member, {}, "support-identity");
      }

      if (const auto *edge =
              std::get_if<authority::SourceEdgeSupport>(&publishedSupport)) {
        const auto parameter = edge_parameter(occurrence, edge->edge);
        if (!parameter.has_value()) {
          return fail(
              GeometryEmbeddingFailureCode::SourceSupportFaceIncidenceMismatch,
              quotient.id, member, {}, "support-face");
        }
        if (std::abs(*parameter - *representativeEdgeParameter) >
            sourceSupportPointTolerance) {
          return fail(GeometryEmbeddingFailureCode::SourceSupportPointMismatch,
                      quotient.id, member, {}, "support-point");
        }
      } else if (const auto *face =
                     std::get_if<authority::SourceFaceInteriorSupport>(
                         &publishedSupport)) {
        const auto barycentrics = face_barycentrics(occurrence, face->face);
        if (!barycentrics.has_value()) {
          return fail(
              GeometryEmbeddingFailureCode::SourceSupportFaceIncidenceMismatch,
              quotient.id, member, {}, "support-face");
        }
        for (std::size_t component = 0; component < 3U; ++component) {
          if (std::abs((*barycentrics)[component] -
                       (*representativeFaceBarycentrics)[component]) >
              sourceSupportPointTolerance) {
            return fail(
                GeometryEmbeddingFailureCode::SourceSupportPointMismatch,
                quotient.id, member, {}, "support-point");
          }
        }
      } else {
        const auto *vertex =
            std::get_if<authority::SourceVertexSupport>(&publishedSupport);
        if (vertex == nullptr || !vertex_incident(occurrence, *vertex)) {
          return fail(
              GeometryEmbeddingFailureCode::SourceSupportFaceIncidenceMismatch,
              quotient.id, member, {}, "support-face");
        }
      }

      if (!occurrence.chartComponent.valid ||
          occurrence.chartComponent.members.empty()) {
        return fail(GeometryEmbeddingFailureCode::CrossComponentBinding,
                    quotient.id, member, {}, "cross-component");
      }
      for (const geometry::SourceChartComponentMemberIdentity &componentMember :
           occurrence.chartComponent.members) {
        sourceComponents.insert(componentMember.component);
      }
      for (const CornerWedgeFaceBinding &binding :
           occurrence.cornerWedgeBindings) {
        charts.insert(binding.chart);
      }
      topologyRegions.insert(occurrence.topologyRegion);
      const auto boundSheets = typed_wedge_sheets(occurrence);
      const std::set<authority::IsolationSheetId> flattenedSheets(
          occurrence.cornerWedgeSheets.begin(),
          occurrence.cornerWedgeSheets.end());
      if (boundSheets.empty() || boundSheets != flattenedSheets) {
        return fail(GeometryEmbeddingFailureCode::UncertifiedCrossSheetBinding,
                    quotient.id, member, {}, "cross-sheet:wedge");
      }
      isolationSheets.insert(boundSheets.begin(), boundSheets.end());
    }

    if (sourceComponents.size() != 1U) {
      return fail(GeometryEmbeddingFailureCode::CrossComponentBinding,
                  quotient.id, representative, {}, "cross-component");
    }

    const auto wedge_isolation_connected = [&typed_wedge_sheets](
        const SurfaceOccurrence &occurrence) {
      const auto sheets = typed_wedge_sheets(occurrence);
      if (sheets.empty()) return false;
      if (sheets.size() == 1U) return true;

      std::set<authority::IsolationSheetId> reachable{*sheets.begin()};
      bool changed = true;
      while (changed) {
        changed = false;
        for (const auto &transition : occurrence.cornerWedgeIsolation) {
          if (transition.region != occurrence.topologyRegion ||
              !sheets.contains(transition.fromSheet) ||
              !sheets.contains(transition.toSheet)) {
            continue;
          }
          if (reachable.contains(transition.fromSheet)) {
            changed |= reachable.insert(transition.toSheet).second;
          }
          if (reachable.contains(transition.toSheet)) {
            changed |= reachable.insert(transition.fromSheet).second;
          }
        }
      }
      return reachable == sheets;
    };
    for (const authority::OccurrenceId member : quotient.members) {
      const SurfaceOccurrence &occurrence = *occurrenceById.at(member);
      if (!wedge_isolation_connected(occurrence)) {
        return fail(GeometryEmbeddingFailureCode::UncertifiedCrossSheetBinding,
                    quotient.id, member, {}, "cross-sheet:wedge");
      }
    }
    for (const QuotientForestEdge *classEdge : forestEdgesByClass[quotient.id]) {
      const QuotientForestEdge &edge = *classEdge;
      const SurfaceOccurrence &first = *occurrenceById.at(edge.first);
      const SurfaceOccurrence &second = *occurrenceById.at(edge.second);
      const SurfaceOccurrenceRelation &relation = *relationById.at(edge.relation);
      switch (relation.id.kind) {
      case SurfaceOccurrenceRelationKind::HardRail:
        if (first.topologyRegion == second.topologyRegion ||
            !relation.evidence.firstEndpointFaceGauge.has_value() ||
            !relation.evidence.secondEndpointFaceGauge.has_value()) {
          return fail(GeometryEmbeddingFailureCode::UncertifiedCrossSheetBinding,
                      quotient.id, edge.first, {}, "cross-sheet:hard-rail");
        }
        continue;
      case SurfaceOccurrenceRelationKind::OrdinaryFront:
      case SurfaceOccurrenceRelationKind::Periodic:
        if (first.topologyRegion != second.topologyRegion) {
          return fail(GeometryEmbeddingFailureCode::UncertifiedCrossSheetBinding,
                      quotient.id, edge.first, {}, "cross-sheet:region");
        }
        break;
      case SurfaceOccurrenceRelationKind::SingularityPort:
        return fail(GeometryEmbeddingFailureCode::UncertifiedCrossSheetBinding,
                    quotient.id, edge.first, {}, "cross-sheet:relation-kind");
      }

      const auto firstSheets = typed_wedge_sheets(first);
      const auto secondSheets = typed_wedge_sheets(second);
      std::vector<authority::IsolationSheetId> sharedSheets;
      std::set_intersection(firstSheets.begin(), firstSheets.end(),
                            secondSheets.begin(), secondSheets.end(),
                            std::back_inserter(sharedSheets));
      if (!sharedSheets.empty()) continue;
      if (relation.id.kind == SurfaceOccurrenceRelationKind::OrdinaryFront &&
          relation.evidence.isolationSeamTransportCertificate.has_value()) {
        const auto &certificate =
            *relation.evidence.isolationSeamTransportCertificate;
        const auto &firstSpan = relation.evidence.firstEndpointSpan;
        const auto &secondSpan = relation.evidence.secondEndpointSpan;
        std::optional<authority::Orientation> direction;
        if (firstSpan.has_value() && secondSpan.has_value()) {
          direction = certified_seam_direction(
              *occurrenceById.at(relation.id.first),
              *occurrenceById.at(relation.id.second),
              *firstSpan, *secondSpan, certificate);
        }
        if (!direction.has_value()) {
          return fail(GeometryEmbeddingFailureCode::UncertifiedCrossSheetBinding,
                      quotient.id, edge.first, {}, "cross-sheet:seam-direction");
        }
        const auto firstSheet = *direction == authority::Orientation::Forward
                                    ? certificate.firstSheet()
                                    : certificate.secondSheet();
        const auto secondSheet = *direction == authority::Orientation::Forward
                                     ? certificate.secondSheet()
                                     : certificate.firstSheet();
        const auto matches_certificate = [&](const auto &transition) {
          return transition.region == certificate.region() &&
                 transition.seam == certificate.seam() &&
                 ((transition.fromSheet == firstSheet &&
                   transition.toSheet == secondSheet) ||
                  (transition.fromSheet == secondSheet &&
                   transition.toSheet == firstSheet));
        };
        const auto has_certificate = [&](const auto &transitions) {
          return std::any_of(transitions.begin(), transitions.end(),
                             matches_certificate);
        };
        if (!has_certificate(relation.evidence.firstSideIsolationEvidence) &&
            !has_certificate(relation.evidence.secondSideIsolationEvidence) &&
            !has_certificate(relation.evidence.equivalence.isolationTransitions)) {
          return fail(GeometryEmbeddingFailureCode::UncertifiedCrossSheetBinding,
                      quotient.id, edge.first, {}, "cross-sheet");
        }
        continue;
      }
      const auto transition_connects_endpoints =
          [&](const geometry::CornerWedgeIsolationTransition &transition) {
            return (firstSheets.contains(transition.fromSheet) &&
                    secondSheets.contains(transition.toSheet)) ||
                   (firstSheets.contains(transition.toSheet) &&
                    secondSheets.contains(transition.fromSheet));
          };
      const auto any_connecting_transition = [&](const auto &transitions) {
        return std::any_of(transitions.begin(), transitions.end(),
                           transition_connects_endpoints);
      };
      const bool relationCertified =
          any_connecting_transition(
              relation.evidence.firstSideIsolationEvidence) ||
          any_connecting_transition(
              relation.evidence.secondSideIsolationEvidence) ||
          any_connecting_transition(
              relation.evidence.equivalence.isolationTransitions);
      const bool occurrenceCertified =
          any_connecting_transition(first.cornerWedgeIsolation) ||
          any_connecting_transition(second.cornerWedgeIsolation);
      if (!relationCertified || !occurrenceCertified) {
        const char *site = relation.id.kind == SurfaceOccurrenceRelationKind::Periodic
                               ? "cross-sheet:periodic"
                               : "cross-sheet:no-certificate";
        return fail(GeometryEmbeddingFailureCode::UncertifiedCrossSheetBinding,
                    quotient.id, edge.first, {}, site);
      }
    }

    std::vector<geometry::SelectedRelationPathCertificate> selectedPaths;
    const auto range = selectedPathsByClass.equal_range(quotient.id);
    for (auto path = range.first; path != range.second; ++path) {
      if (path->second->legacyProjection.has_value()) {
        selectedPaths.push_back(path->second->legacyProjection.value());
      }
    }
    std::sort(selectedPaths.begin(), selectedPaths.end());
    selectedPaths.erase(std::unique(selectedPaths.begin(), selectedPaths.end()),
                        selectedPaths.end());

    SourceSupportCertificate supportCertificate{
        .quotientClass = quotient.id,
        .publishedSupport = publishedSupport,
        .representative = representative,
        .members = {}};
    supportCertificate.quotientClass = quotient.id;
    supportCertificate.publishedSupport = publishedSupport;
    supportCertificate.representative = representative;
    supportCertificate.members = quotient.members;
    supportCertificate.exactCommonSupport = true;
    supportCertificate.everyMemberFaceIncident = true;
    supportCertificate.sameSimplexPointCoincidence = true;
    supportCertificate.relationEvidenceSufficient = true;
    supportCertificates.push_back(std::move(supportCertificate));

    SourceAttachedGeometryVertex vertex{
        .quotientClass = quotient.id,
        .representative = representative,
        .sourcePoint = representativeOccurrence.point,
        .position = representativeOccurrence.point.position.transpose(),
        .support = publishedSupport,
        .sourceOccurrences = {},
        .sourceTopologyRegions = {},
        .sourceCharts = {},
        .sourceIsolationSheets = {},
        .equivalences = {},
        .selectedRelationPaths = {}};
    vertex.quotientClass = quotient.id;
    vertex.representative = representative;
    vertex.sourcePoint = representativeOccurrence.point;
    vertex.position = representativeOccurrence.point.position.transpose();
    vertex.support = publishedSupport;
    vertex.sourceOccurrences = quotient.members;
    vertex.sourceTopologyRegions.assign(topologyRegions.begin(),
                                        topologyRegions.end());
    vertex.sourceCharts.assign(charts.begin(), charts.end());
    vertex.sourceIsolationSheets.assign(isolationSheets.begin(),
                                        isolationSheets.end());
    vertex.equivalences = quotient.equivalences;
    vertex.selectedRelationPaths = std::move(selectedPaths);
    vertices.push_back(std::move(vertex));
  }

  std::map<SurfaceQuotientClassId, int> vertexRowByClass;
  for (int row = 0; row < static_cast<int>(vertices.size()); ++row) {
    if (!vertexRowByClass.emplace(
             vertices[static_cast<std::size_t>(row)].quotientClass, row)
             .second) {
      return fail(GeometryEmbeddingFailureCode::DuplicateQuotientVertexEmbedding,
                  vertices[static_cast<std::size_t>(row)].quotientClass, {}, {},
                  "class-bijection");
    }
  }

  struct CertifiedCell {
    authority::CellId id;
    std::array<int, 4> vertices{};
  };
  std::vector<CertifiedCell> certifiedCells;
  certifiedCells.reserve(quotientProduct.classed_cells().size());
  std::set<std::vector<int>> duplicateFaces;
  const auto canonical_cycle = [](const std::array<int, 4> &cycle,
                                  const bool allowReverse) {
    std::vector<int> best;
    const auto consume = [&](const std::array<int, 4> &candidate) {
      for (std::size_t offset = 0; offset < candidate.size(); ++offset) {
        std::vector<int> rotated;
        rotated.reserve(candidate.size());
        for (std::size_t index = 0; index < candidate.size(); ++index) {
          rotated.push_back(candidate[(offset + index) % candidate.size()]);
        }
        if (best.empty() || rotated < best) best = std::move(rotated);
      }
    };
    consume(cycle);
    if (allowReverse) {
      const std::array<int, 4> reversed = {
          cycle[3], cycle[2], cycle[1], cycle[0]};
      consume(reversed);
    }
    return best;
  };

  for (const SurfaceQuotientCell &cell : quotientProduct.classed_cells()) {
    const auto sourceCell = sourceCellById.find(cell.id);
    if (sourceCell == sourceCellById.end()) {
      return fail(GeometryEmbeddingFailureCode::TopologyMutation, {}, {},
                  cell.id, "cell-bijection");
    }
    CertifiedCell certified{cell.id};
    certified.id = cell.id;
    std::array<Eigen::RowVector3d, 4> positions;
    Eigen::RowVector3d expectedNormal = Eigen::RowVector3d::Zero();
    for (std::size_t corner = 0; corner < 4U; ++corner) {
      const auto row = vertexRowByClass.find(cell.corners[corner]);
      if (row == vertexRowByClass.end()) {
        return fail(GeometryEmbeddingFailureCode::MissingQuotientVertexEmbedding,
                    cell.corners[corner], {}, cell.id, "class-bijection");
      }
      certified.vertices[corner] = row->second;
      positions[corner] = vertices[static_cast<std::size_t>(row->second)].position;
      const authority::OccurrenceId occurrenceId =
          sourceCell->second->cornerOccurrences[corner];
      const auto occurrence = occurrenceById.find(occurrenceId);
      if (occurrence == occurrenceById.end() || !occurrence->second->point.valid() ||
          occurrence->second->point.face < 0 ||
          occurrence->second->point.face >= sourceFaces.rows()) {
        return fail(GeometryEmbeddingFailureCode::TopologyMutation, {},
                    occurrenceId, cell.id, "cell-topology");
      }
      const int face = occurrence->second->point.face;
      const Eigen::RowVector3d a = sourceVertices.row(sourceFaces(face, 0));
      const Eigen::RowVector3d b = sourceVertices.row(sourceFaces(face, 1));
      const Eigen::RowVector3d c = sourceVertices.row(sourceFaces(face, 2));
      expectedNormal += (b - a).cross(c - a);
    }
    if (std::set<int>(certified.vertices.begin(), certified.vertices.end()).size() !=
            4U ||
        expectedNormal.squaredNorm() <= 1.0e-24) {
      return fail(GeometryEmbeddingFailureCode::MaterializedMeshInvalid, {}, {},
                  cell.id, "quad-degenerate");
    }
    Eigen::RowVector3d quadNormal = Eigen::RowVector3d::Zero();
    for (std::size_t corner = 0; corner < 4U; ++corner) {
      quadNormal += positions[corner].cross(positions[(corner + 1U) % 4U]);
    }
    if (!quadNormal.allFinite() || quadNormal.squaredNorm() <= 1.0e-24 ||
        quadNormal.dot(expectedNormal) <= 0.0) {
      return fail(GeometryEmbeddingFailureCode::MaterializedMeshInvalid, {}, {},
                  cell.id, "quad-orientation");
    }
    if (!duplicateFaces.insert(canonical_cycle(certified.vertices, true)).second) {
      return fail(GeometryEmbeddingFailureCode::MaterializedMeshInvalid, {}, {},
                  cell.id, "quad-duplicate");
    }
    certifiedCells.push_back(std::move(certified));
  }

  if (certifiedCells.size() != occurrenceComplex.cells().size()) {
    return fail(GeometryEmbeddingFailureCode::TopologyMutation, {}, {}, {},
                "cell-bijection");
  }

  struct CertifiedSide {
    int cell = -1;
    int side = -1;
    int from = -1;
    int to = -1;
  };
  std::map<std::pair<int, int>, std::vector<CertifiedSide>> meshEdges;
  for (int cellRow = 0; cellRow < static_cast<int>(certifiedCells.size());
       ++cellRow) {
    const CertifiedCell &cell = certifiedCells[static_cast<std::size_t>(cellRow)];
    for (int side = 0; side < 4; ++side) {
      const int from = cell.vertices[static_cast<std::size_t>(side)];
      const int to = cell.vertices[static_cast<std::size_t>((side + 1) % 4)];
      if (from == to) {
        return fail(GeometryEmbeddingFailureCode::MaterializedMeshInvalid, {}, {},
                    cell.id, "edge-collapsed");
      }
      meshEdges[std::minmax(from, to)].push_back({cellRow, side, from, to});
    }
  }

  std::vector<std::set<int>> cellAdjacency(certifiedCells.size());
  std::vector<std::pair<int, int>> directedBoundary;
  for (const auto &[edgeKey, incidence] : meshEdges) {
    (void)edgeKey;
    if (incidence.empty() || incidence.size() > 2U) {
      return fail(GeometryEmbeddingFailureCode::MaterializedMeshInvalid, {}, {},
                  {}, "edge-incidence");
    }
    if (incidence.size() == 1U) {
      const CertifiedSide &boundary = incidence.front();
      const CertifiedCell &cell =
          certifiedCells[static_cast<std::size_t>(boundary.cell)];
      const auto sourceCell = sourceCellById.find(cell.id);
      if (sourceCell == sourceCellById.end() || boundary.side < 0 ||
          boundary.side >= 4) {
        return fail(GeometryEmbeddingFailureCode::TopologyMutation, {}, {},
                    cell.id, "cell-topology");
      }
      const SurfaceOccurrenceDirectedSideAuthority &sideAuthority =
          sourceCell->second->directedSideAuthority[
              static_cast<std::size_t>(boundary.side)];
      const bool genuineSourceBoundary =
          !sideAuthority.spans.empty() &&
          std::all_of(
              sideAuthority.spans.begin(), sideAuthority.spans.end(),
              [&](const SurfaceOccurrenceSideSpan &span) {
                if (!span.collinearEdge.has_value()) return false;
                const auto sourceIncidence =
                    sourceFaceRowsByEdge.find(*span.collinearEdge);
                return sourceIncidence != sourceFaceRowsByEdge.end() &&
                       sourceIncidence->second.size() == 1U;
              });
      if (!genuineSourceBoundary) {
        return fail(GeometryEmbeddingFailureCode::MaterializedMeshInvalid, {},
                    {}, cell.id, "boundary-unjustified");
      }
      directedBoundary.emplace_back(boundary.from, boundary.to);
      continue;
    }
    if (incidence[0].from != incidence[1].to ||
        incidence[0].to != incidence[1].from) {
      return fail(GeometryEmbeddingFailureCode::MaterializedMeshInvalid, {}, {},
                  {}, "edge-relation");
    }
    cellAdjacency[static_cast<std::size_t>(incidence[0].cell)].insert(
        incidence[1].cell);
    cellAdjacency[static_cast<std::size_t>(incidence[1].cell)].insert(
        incidence[0].cell);
  }

  int connectedComponents = 0;
  std::set<int> unvisitedCells;
  for (int cell = 0; cell < static_cast<int>(certifiedCells.size()); ++cell) {
    unvisitedCells.insert(cell);
  }
  while (!unvisitedCells.empty()) {
    ++connectedComponents;
    std::vector<int> stack{*unvisitedCells.begin()};
    while (!stack.empty()) {
      const int cell = stack.back();
      stack.pop_back();
      if (unvisitedCells.erase(cell) == 0U) continue;
      for (const int adjacent :
           cellAdjacency[static_cast<std::size_t>(cell)]) {
        if (unvisitedCells.count(adjacent) != 0U) stack.push_back(adjacent);
      }
    }
  }

  std::map<int, int> boundaryNext;
  std::map<int, int> boundaryPrevious;
  std::set<std::pair<int, int>> unvisitedBoundary(directedBoundary.begin(),
                                                  directedBoundary.end());
  for (const auto &[from, to] : directedBoundary) {
    if (!boundaryNext.emplace(from, to).second ||
        !boundaryPrevious.emplace(to, from).second) {
      return fail(GeometryEmbeddingFailureCode::MaterializedMeshInvalid, {}, {},
                  {}, "boundary-vertex");
    }
  }
  if (boundaryNext.size() != boundaryPrevious.size()) {
    return fail(GeometryEmbeddingFailureCode::MaterializedMeshInvalid, {}, {},
                {}, "boundary-open");
  }

  std::vector<std::vector<SurfaceQuotientClassId>> boundaryLoops;
  while (!unvisitedBoundary.empty()) {
    const int start = unvisitedBoundary.begin()->first;
    int current = start;
    std::vector<int> rowLoop;
    do {
      const auto next = boundaryNext.find(current);
      if (next == boundaryNext.end() ||
          unvisitedBoundary.erase({current, next->second}) == 0U) {
        return fail(GeometryEmbeddingFailureCode::MaterializedMeshInvalid, {}, {},
                    {}, "boundary-loop");
      }
      rowLoop.push_back(current);
      current = next->second;
      if (rowLoop.size() > directedBoundary.size()) {
        return fail(GeometryEmbeddingFailureCode::MaterializedMeshInvalid, {}, {},
                    {}, "boundary-loop");
      }
    } while (current != start);
    if (rowLoop.size() < 3U) {
      return fail(GeometryEmbeddingFailureCode::MaterializedMeshInvalid, {}, {},
                  {}, "boundary-degenerate");
    }
    const auto minimum = std::min_element(rowLoop.begin(), rowLoop.end());
    std::rotate(rowLoop.begin(), minimum, rowLoop.end());
    std::vector<SurfaceQuotientClassId> classLoop;
    classLoop.reserve(rowLoop.size());
    for (const int row : rowLoop) {
      classLoop.push_back(vertices[static_cast<std::size_t>(row)].quotientClass);
    }
    boundaryLoops.push_back(std::move(classLoop));
  }
  std::sort(boundaryLoops.begin(), boundaryLoops.end());

  std::vector<std::set<int>> incidentCellsByVertex(vertices.size());
  std::vector<std::map<int, std::set<int>>> fanAdjacency(vertices.size());
  std::vector<int> boundaryEdgesByVertex(vertices.size(), 0);
  for (const auto &[edgeKey, incidence] : meshEdges) {
    for (const CertifiedSide &side : incidence) {
      incidentCellsByVertex[static_cast<std::size_t>(edgeKey.first)].insert(
          side.cell);
      incidentCellsByVertex[static_cast<std::size_t>(edgeKey.second)].insert(
          side.cell);
    }
    if (incidence.size() == 1U) {
      ++boundaryEdgesByVertex[static_cast<std::size_t>(edgeKey.first)];
      ++boundaryEdgesByVertex[static_cast<std::size_t>(edgeKey.second)];
    } else {
      for (const int vertex : {edgeKey.first, edgeKey.second}) {
        fanAdjacency[static_cast<std::size_t>(vertex)][incidence[0].cell]
            .insert(incidence[1].cell);
        fanAdjacency[static_cast<std::size_t>(vertex)][incidence[1].cell]
            .insert(incidence[0].cell);
      }
    }
  }
  for (int vertex = 0; vertex < static_cast<int>(vertices.size()); ++vertex) {
    const auto &incident = incidentCellsByVertex[static_cast<std::size_t>(vertex)];
    if (incident.empty()) {
      return fail(GeometryEmbeddingFailureCode::MaterializedMeshInvalid,
                  vertices[static_cast<std::size_t>(vertex)].quotientClass,
                  vertices[static_cast<std::size_t>(vertex)].representative, {},
                  "vertex-unreferenced");
    }
    std::set<int> unvisited = incident;
    std::vector<int> stack{*unvisited.begin()};
    while (!stack.empty()) {
      const int cell = stack.back();
      stack.pop_back();
      if (unvisited.erase(cell) == 0U) continue;
      const auto neighbors =
          fanAdjacency[static_cast<std::size_t>(vertex)].find(cell);
      if (neighbors == fanAdjacency[static_cast<std::size_t>(vertex)].end()) {
        continue;
      }
      for (const int adjacent : neighbors->second) {
        if (unvisited.count(adjacent) != 0U) stack.push_back(adjacent);
      }
    }
    if (!unvisited.empty()) {
      return fail(GeometryEmbeddingFailureCode::MaterializedMeshInvalid,
                  vertices[static_cast<std::size_t>(vertex)].quotientClass,
                  vertices[static_cast<std::size_t>(vertex)].representative, {},
                  "vertex-fan-disconnected");
    }
    int degreeOne = 0;
    bool invalidDegree = false;
    for (const int cell : incident) {
      const auto found = fanAdjacency[static_cast<std::size_t>(vertex)].find(cell);
      const std::size_t degree =
          found == fanAdjacency[static_cast<std::size_t>(vertex)].end()
              ? 0U
              : found->second.size();
      degreeOne += degree == 1U ? 1 : 0;
      if (degree > 2U) invalidDegree = true;
    }
    const int boundaryDegree =
        boundaryEdgesByVertex[static_cast<std::size_t>(vertex)];
    const bool validInterior =
        boundaryDegree == 0 && !invalidDegree &&
        std::all_of(incident.begin(), incident.end(), [&](const int cell) {
          return fanAdjacency[static_cast<std::size_t>(vertex)][cell].size() ==
                 2U;
        });
    const bool validBoundary =
        boundaryDegree == 2 && !invalidDegree &&
        ((incident.size() == 1U && degreeOne == 0) || degreeOne == 2);
    if (!validInterior && !validBoundary) {
      return fail(GeometryEmbeddingFailureCode::MaterializedMeshInvalid,
                  vertices[static_cast<std::size_t>(vertex)].quotientClass,
                  vertices[static_cast<std::size_t>(vertex)].representative, {},
                  "vertex-fan");
    }
  }

  GeometryEmbeddingCertificate certificate;
  certificate.quotientClassCount = quotientProduct.classes().size();
  certificate.embeddedVertexCount = vertices.size();
  certificate.classedCellCount = quotientProduct.classed_cells().size();
  certificate.boundaryLoopCount = boundaryLoops.size();
  certificate.connectedComponents = connectedComponents;
  certificate.eulerCharacteristic =
      static_cast<int>(vertices.size()) - static_cast<int>(meshEdges.size()) +
      static_cast<int>(certifiedCells.size());
  certificate.exactClassBijection =
      certificate.quotientClassCount == certificate.embeddedVertexCount;
  certificate.exactCellTopologyCopy =
      certifiedCells.size() == quotientProduct.classed_cells().size();
  certificate.completeSourceSupport =
      supportCertificates.size() == vertices.size() &&
      std::all_of(supportCertificates.begin(), supportCertificates.end(),
                  [](const SourceSupportCertificate &support) {
                    return support.exactCommonSupport &&
                           support.everyMemberFaceIncident &&
                           support.sameSimplexPointCoincidence &&
                           support.relationEvidenceSufficient;
                  });
  certificate.noPlacementTransportConsumed = true;
  certificate.materializedMeshValid = true;

  return SourceAttachedGeometryProduct(
      std::move(vertices), quotientProduct.classed_cells(),
      std::move(supportCertificates), std::move(boundaryLoops), certificate);
}

const char *verification_failure_code_name(const VerificationFailureCode code) {
  switch (code) {
  case VerificationFailureCode::SourceIncidenceMismatch:
    return "SourceIncidenceMismatch";
  case VerificationFailureCode::OccurrenceOwnershipMismatch:
    return "OccurrenceOwnershipMismatch";
  case VerificationFailureCode::DirectedSideCycleMismatch:
    return "DirectedSideCycleMismatch";
  case VerificationFailureCode::SemanticIdentityMismatch:
    return "SemanticIdentityMismatch";
  case VerificationFailureCode::QuotientMembershipMismatch:
    return "QuotientMembershipMismatch";
  case VerificationFailureCode::QuadIncidenceMismatch:
    return "QuadIncidenceMismatch";
  case VerificationFailureCode::NonManifoldTopology:
    return "NonManifoldTopology";
  case VerificationFailureCode::BoundaryOrEulerMismatch:
    return "BoundaryOrEulerMismatch";
  case VerificationFailureCode::NamedTransportMismatch:
    return "NamedTransportMismatch";
  case VerificationFailureCode::SourceSupportIncidenceMismatch:
    return "SourceSupportIncidenceMismatch";
  case VerificationFailureCode::CertificatePayloadMismatch:
    return "CertificatePayloadMismatch";
  case VerificationFailureCode::MissingPublishedAuthority:
    return "MissingPublishedAuthority";
  }
  return "Unknown";
}

namespace {

bool verification_support_incident_to_face(
    const authority::SourceSupport &support,
    const authority::SourceFaceTopologyKey &face) {
  const auto &vertices = face.vertices();
  if (const auto *vertex =
          std::get_if<authority::SourceVertexSupport>(&support)) {
    return std::find(vertices.begin(), vertices.end(), vertex->vertex) !=
           vertices.end();
  }
  if (const auto *edge = std::get_if<authority::SourceEdgeSupport>(&support)) {
    return std::find(vertices.begin(), vertices.end(), edge->edge.first()) !=
               vertices.end() &&
           std::find(vertices.begin(), vertices.end(), edge->edge.second()) !=
               vertices.end();
  }
  const auto *interior =
      std::get_if<authority::SourceFaceInteriorSupport>(&support);
  return interior != nullptr && interior->face == face;
}

bool verification_support_incident_to_edge(
    const authority::SourceSupport &support,
    const authority::SourceEdgeTopologyKey &edge) {
  if (const auto *vertex =
          std::get_if<authority::SourceVertexSupport>(&support)) {
    return vertex->vertex == edge.first() || vertex->vertex == edge.second();
  }
  if (const auto *sourceEdge =
          std::get_if<authority::SourceEdgeSupport>(&support)) {
    return sourceEdge->edge == edge;
  }
  return false;
}

template <typename T>
bool verification_exact_once(const std::vector<T> &values) {
  std::set<T> unique(values.begin(), values.end());
  return unique.size() == values.size();
}

void finalize_verification_report(VerificationReport &report) {
  std::sort(report.findings.begin(), report.findings.end(),
            [](const VerificationFailure &first,
               const VerificationFailure &second) {
              return std::tie(first.locus.stage, first.code, first.locus.cell,
                              first.locus.occurrence, first.locus.relation,
                              first.locus.quotientClass, first.locus.site) <
                     std::tie(second.locus.stage, second.code,
                              second.locus.cell, second.locus.occurrence,
                              second.locus.relation,
                              second.locus.quotientClass, second.locus.site);
            });
  report.findings.erase(
      std::unique(report.findings.begin(), report.findings.end()),
      report.findings.end());
}

} // namespace

std::string verification_failure_message(const VerificationReport &report) {
  if (report.findings.empty()) return "VerificationFailed:Unknown:unknown";
  const VerificationFailure &first = report.findings.front();
  return std::string("VerificationFailed:") +
         verification_failure_code_name(first.code) + ":" + first.locus.site;
}

VerificationReport SurfaceProductVerifier::verify_records(
    const Eigen::MatrixXd &sourceVertices, const Eigen::MatrixXi &sourceFaces,
    const geometry::SurfacePhaseFrontProduct &phaseFront,
    const SurfaceOccurrenceVerificationRecords &occurrences,
    const SurfaceQuotientVerificationRecords &quotient,
    const SourceAttachedGeometryVerificationRecords &geometry) {
  return verify_records_with_diagnostic_authority(
      sourceVertices, sourceFaces, phaseFront, phaseFront.sourceTopologyRegions(),
      phaseFront.hardFeatureEdges(), occurrences, quotient, geometry);
}

VerificationReport SurfaceProductVerifier::verify_records_with_diagnostic_authority(
    const Eigen::MatrixXd &sourceVertices, const Eigen::MatrixXi &sourceFaces,
    const geometry::SurfacePhaseFrontProduct &phaseFront,
    const geometry::SourceTopologyRegions &sourceAuthority,
    const std::set<authority::SourceEdgeTopologyKey> &hardFeatureEdges,
    const SurfaceOccurrenceVerificationRecords &occurrences,
    const SurfaceQuotientVerificationRecords &quotient,
    const SourceAttachedGeometryVerificationRecords &geometry) {
  VerificationReport report;
  const auto add = [&](const VerificationStage stage,
                       const VerificationFailureCode code,
                       const std::string &site,
                       const std::optional<authority::CellId> cell = {},
                       const std::optional<authority::OccurrenceId> occurrence = {},
                       const std::optional<SurfaceOccurrenceRelationId> relation = {},
                       const std::optional<SurfaceQuotientClassId> quotientClass = {}) {
    VerificationFailure finding;
    finding.code = code;
    finding.locus.stage = stage;
    finding.locus.cell = cell;
    finding.locus.occurrence = occurrence;
    finding.locus.relation = relation;
    finding.locus.quotientClass = quotientClass;
    finding.locus.site = site;
    report.findings.push_back(std::move(finding));
  };

  // A0 dependency partition.
  std::map<authority::SourceEdgeTopologyKey,
           std::vector<authority::SourceFaceTopologyKey>>
      facesByEdge;
  if (sourceVertices.cols() != 3 || sourceFaces.cols() != 3 ||
      !sourceAuthority.matches_source_faces(
          sourceFaces, static_cast<std::size_t>(sourceVertices.rows()))) {
    add(VerificationStage::A0, VerificationFailureCode::SourceIncidenceMismatch,
        "a0:source-faces");
  } else {
    for (int face = 0; face < sourceFaces.rows(); ++face) {
      const auto row = authority::SourceFaceId::from_index(
          face, static_cast<std::size_t>(sourceFaces.rows()));
      if (!row.has_value()) continue;
      const auto topology = sourceAuthority.topology_for_row(row.value());
      for (int side = 0; side < 3; ++side) {
        const auto edge = authority::SourceEdgeTopologyKey::from_indices(
            sourceFaces(face, side), sourceFaces(face, (side + 1) % 3),
            static_cast<std::size_t>(sourceVertices.rows()));
        if (edge.has_value()) {
          facesByEdge[edge.value()].push_back(topology);
        }
      }
    }
    for (const auto &edge : hardFeatureEdges) {
      if (!facesByEdge.contains(edge)) {
        add(VerificationStage::A0,
            VerificationFailureCode::SourceIncidenceMismatch,
            "a0:hard-feature-edge");
      }
    }
  }
  if (!report.findings.empty()) {
    finalize_verification_report(report);
    return report;
  }

  // A5 identity/indexing partition.
  std::map<authority::OccurrenceId, const SurfaceOccurrence *> occurrenceById;
  for (const auto &occurrence : occurrences.occurrences) {
    if (!occurrenceById.emplace(occurrence.id, &occurrence).second) {
      add(VerificationStage::A5,
          VerificationFailureCode::OccurrenceOwnershipMismatch,
          "a5:duplicate-occurrence", {}, occurrence.id);
    }
  }
  std::map<authority::CellId, const SurfaceOccurrenceCell *> cellById;
  std::map<authority::OccurrenceId, int> cornerOwnership;
  for (const auto &cell : occurrences.cells) {
    if (!cellById.emplace(cell.id, &cell).second) {
      add(VerificationStage::A5,
          VerificationFailureCode::OccurrenceOwnershipMismatch,
          "a5:duplicate-cell", cell.id);
    }
    for (std::size_t corner = 0; corner < 4U; ++corner) {
      const auto occurrenceId = cell.cornerOccurrences[corner];
      ++cornerOwnership[occurrenceId];
      const auto expected = authority::OccurrenceId::from_cell_corner(
          cell.id, static_cast<std::int64_t>(corner));
      if (!expected.has_value() || occurrenceId != expected.value() ||
          !occurrenceById.contains(occurrenceId)) {
        add(VerificationStage::A5,
            VerificationFailureCode::OccurrenceOwnershipMismatch,
            "a5:corner-owner", cell.id, occurrenceId);
      }
      const auto expectedSide = std::pair{
          cell.cornerOccurrences[corner], cell.cornerOccurrences[(corner + 1U) % 4U]};
      if (cell.directedSides[corner] != expectedSide) {
        add(VerificationStage::A5,
            VerificationFailureCode::DirectedSideCycleMismatch,
            "a5:directed-side-cycle", cell.id, occurrenceId);
      }
    }
  }
  for (const auto &[id, occurrence] : occurrenceById) {
    if (cornerOwnership[id] != 1 || occurrence->id.cell() != id.cell()) {
      add(VerificationStage::A5,
          VerificationFailureCode::OccurrenceOwnershipMismatch,
          "a5:exact-corner-ownership", id.cell(), id);
    }
  }
  if (!report.findings.empty()) {
    finalize_verification_report(report);
    return report;
  }

  // A5 source-incidence partition, independently against A0.
  const geometry::SurfacePointSourceSupportResolver supportResolver(sourceFaces);
  const geometry::SourceChartTransitionGraph chartTransitions(
      sourceFaces, sourceAuthority, hardFeatureEdges);
  for (const auto &[id, occurrence] : occurrenceById) {
    const auto pointRow = authority::SourceFaceId::from_index(
        occurrence->point.face, static_cast<std::size_t>(sourceFaces.rows()));
    const auto resolvedSupport = supportResolver.resolve(occurrence->point);
    if (!resolvedSupport.identity.has_value() ||
        resolvedSupport.identity.value() != occurrence->support) {
      add(VerificationStage::A5,
          VerificationFailureCode::SourceSupportIncidenceMismatch,
          "a5:support-resolver", id.cell(), id);
      continue;
    }
    if (!occurrence->point.valid() || !pointRow.has_value() ||
        !verification_support_incident_to_face(
            occurrence->support,
            sourceAuthority.topology_for_row(pointRow.value()))) {
      add(VerificationStage::A5,
          VerificationFailureCode::SourceSupportIncidenceMismatch,
          "a5:support-incidence", id.cell(), id);
      continue;
    }
    std::vector<authority::IsolationSheetId> bindingSheets;
    bool bindingValid = true;
    for (const auto &binding : occurrence->cornerWedgeBindings) {
      const auto row = sourceAuthority.row_for_topology(binding.face);
      if (!row.has_value() ||
          !verification_support_incident_to_face(occurrence->support,
                                                 binding.face) ||
          sourceAuthority.sheet_for_row(row.value()) != binding.sheet) {
        bindingValid = false;
      }
      bindingSheets.push_back(binding.sheet);
    }
    std::sort(bindingSheets.begin(), bindingSheets.end());
    bindingSheets.erase(std::unique(bindingSheets.begin(), bindingSheets.end()),
                        bindingSheets.end());
    if (!bindingValid || bindingSheets != occurrence->cornerWedgeSheets) {
      add(VerificationStage::A5,
          VerificationFailureCode::SourceIncidenceMismatch,
          "a5:wedge-bindings", id.cell(), id);
      continue;
    }
    // Wedge faces own the occurrence's region. The representative point face
    // remains a representation choice and need not belong to the wedge.
    const std::size_t ownerIndex = occurrence->topologyRegion.index();
    if (ownerIndex >= sourceAuthority.regions().size() ||
        sourceAuthority.regions()[ownerIndex].id() != occurrence->topologyRegion ||
        occurrence->cornerWedgeBindings.empty() ||
        std::any_of(occurrence->cornerWedgeBindings.begin(),
                    occurrence->cornerWedgeBindings.end(),
                    [&](const CornerWedgeFaceBinding &binding) {
                      const auto row = sourceAuthority.row_for_topology(binding.face);
                      return !row.has_value() ||
                             sourceAuthority.region_for_row(row.value()) !=
                                 occurrence->topologyRegion;
                    })) {
      add(VerificationStage::A5,
          VerificationFailureCode::SourceIncidenceMismatch,
          "a5:wedge-region-owner", id.cell(), id);
      continue;
    }
    const auto &region = sourceAuthority.region(occurrence->topologyRegion);
    const std::size_t findingsBeforeIsolation = report.findings.size();
    for (const auto &transition : occurrence->cornerWedgeIsolation) {
      const auto incidence = facesByEdge.find(transition.seam);
      if (transition.region != occurrence->topologyRegion ||
          std::find(region.isolation_seams().begin(), region.isolation_seams().end(),
                    transition.seam) == region.isolation_seams().end() ||
          !verification_support_incident_to_edge(occurrence->support,
                                                 transition.seam) ||
          incidence == facesByEdge.end() || incidence->second.size() != 2U) {
        add(VerificationStage::A5,
            VerificationFailureCode::SourceIncidenceMismatch,
            "a5:wedge-isolation", id.cell(), id);
        continue;
      }
      const auto firstRow = sourceAuthority.row_for_topology(incidence->second[0]);
      const auto secondRow = sourceAuthority.row_for_topology(incidence->second[1]);
      if (!firstRow.has_value() || !secondRow.has_value()) {
        add(VerificationStage::A5,
            VerificationFailureCode::SourceIncidenceMismatch,
            "a5:wedge-isolation", id.cell(), id);
        continue;
      }
      const std::set<authority::IsolationSheetId> expected{
          sourceAuthority.sheet_for_row(firstRow.value()),
          sourceAuthority.sheet_for_row(secondRow.value())};
      const std::set<authority::IsolationSheetId> actual{
          transition.fromSheet, transition.toSheet};
      if (expected != actual) {
        add(VerificationStage::A5,
            VerificationFailureCode::SourceIncidenceMismatch,
            "a5:wedge-isolation", id.cell(), id);
      }
    }
    if (report.findings.size() != findingsBeforeIsolation) continue;
    if (std::any_of(occurrence->cornerWedgeBindings.begin(),
                    occurrence->cornerWedgeBindings.end(),
                    [&](const CornerWedgeFaceBinding &binding) {
                      const auto row = sourceAuthority.row_for_topology(binding.face);
                      if (!row.has_value()) return true;
                      const auto expected = chartTransitions.chart(
                          static_cast<int>(row->index()));
                      return !expected.has_value() || expected.value() != binding.chart;
                    })) {
      add(VerificationStage::A5,
          VerificationFailureCode::SourceIncidenceMismatch,
          "a5:wedge-chart-owner", id.cell(), id);
    }
  }
  if (!report.findings.empty()) {
    finalize_verification_report(report);
    return report;
  }

  // A5 chart-component identity partition. Preserve the complete earlier
  // source-incidence failure partition before checking component identities.
  for (const auto &[id, occurrence] : occurrenceById) {
    // The ordinal is local to this graph; the complete typed identity remains
    // the occurrence's semantic authority and is compared without repair.
    const int expectedComponent = chartTransitions.chart_component(
        occurrence->cornerWedgeBindings.front().chart);
    const auto &expectedIdentity =
        chartTransitions.chart_component_identity(expectedComponent);
    if (expectedComponent < 0 || !expectedIdentity.valid ||
        expectedIdentity != occurrence->chartComponent ||
        std::any_of(occurrence->cornerWedgeBindings.begin(),
                    occurrence->cornerWedgeBindings.end(),
                    [&](const CornerWedgeFaceBinding &binding) {
                      return chartTransitions.chart_component(binding.chart) !=
                             expectedComponent;
                    })) {
      add(VerificationStage::A5,
          VerificationFailureCode::SourceIncidenceMismatch,
          "a5:wedge-chart-component", id.cell(), id);
    }
  }
  if (!report.findings.empty()) {
    finalize_verification_report(report);
    return report;
  }

  // A5 selected-step/value binding. The selected step is an A5-published
  // projection of canonicalRelationValue, so no downstream search is needed.
  for (const auto &relation : occurrences.ownedRelations) {
    if (!relation.evidence.canonicalSelectedStep.has_value()) continue;
    const auto &step = relation.evidence.canonicalSelectedStep.value();
    if (!relation.evidence.canonicalRelationValue.has_value() ||
        step.appliedTransport !=
            relation.evidence.canonicalRelationValue.value() ||
        step.direction != authority::Orientation::Forward) {
      add(VerificationStage::A5,
          VerificationFailureCode::CertificatePayloadMismatch,
          "a5:selected-step-value", {}, {}, relation.id);
    }
  }
  if (!report.findings.empty()) {
    finalize_verification_report(report);
    return report;
  }

  // Bind the supplied diagnostic authority to the actual immutable A4.
  // Keep the complete earlier A0/A5 refusal partitions, including the chart
  // findings for an omitted hard-feature barrier, before this equality check.
  const auto &actualAuthority = phaseFront.sourceTopologyRegions();
  bool sameAuthority =
      actualAuthority.face_count() == sourceAuthority.face_count() &&
      actualAuthority.regions() == sourceAuthority.regions();
  for (std::size_t i = 0; sameAuthority && i < sourceAuthority.face_count(); ++i) {
    const auto row = authority::SourceFaceId::from_index(
        static_cast<std::int64_t>(i), sourceAuthority.face_count());
    sameAuthority = row.has_value() &&
        actualAuthority.topology_for_row(row.value()) ==
            sourceAuthority.topology_for_row(row.value()) &&
        actualAuthority.region_for_row(row.value()) ==
            sourceAuthority.region_for_row(row.value());
  }
  if (!sameAuthority) {
    add(VerificationStage::A0, VerificationFailureCode::SourceIncidenceMismatch,
        "a0:a4-source-authority");
  }
  if (phaseFront.hardFeatureEdges() != hardFeatureEdges) {
    add(VerificationStage::A0, VerificationFailureCode::SourceIncidenceMismatch,
        "a0:a4-hard-feature-authority");
  }
  if (!report.findings.empty()) {
    finalize_verification_report(report);
    return report;
  }

  // A4 owns the cell domain and region; never derive expectations from A5.
  std::map<authority::CellId, authority::TopologyRegionId> actualCellRegions;
  for (const auto &cell : phaseFront.cells()) {
    if (!actualCellRegions.emplace(cell.id, cell.sourceTopologyRegion).second) {
      add(VerificationStage::A5, VerificationFailureCode::OccurrenceOwnershipMismatch,
          "a5:a4-duplicate-cell", cell.id);
    }
    const auto region = cell.sourceTopologyRegion;
    if (region.index() >= actualAuthority.regions().size() ||
        actualAuthority.regions()[region.index()].id() != region) {
      add(VerificationStage::A5, VerificationFailureCode::OccurrenceOwnershipMismatch,
          "a5:a4-invalid-cell-region", cell.id);
    }
  }
  if (!report.findings.empty()) {
    finalize_verification_report(report);
    return report;
  }
  // Both directions of the bijection are required, including an empty
  // submitted domain. Report every missing/foreign CellId deterministically.
  for (const auto &[id, unused] : cellById) {
    if (!actualCellRegions.contains(id)) {
      add(VerificationStage::A5, VerificationFailureCode::OccurrenceOwnershipMismatch,
          "a5:a4-foreign-cell", id);
    }
  }
  for (const auto &[id, unused] : actualCellRegions) {
    if (!cellById.contains(id)) {
      add(VerificationStage::A5, VerificationFailureCode::OccurrenceOwnershipMismatch,
          "a5:a4-omitted-cell", id);
    }
  }
  if (!report.findings.empty()) {
    finalize_verification_report(report);
    return report;
  }
  for (const auto &[id, occurrence] : occurrenceById) {
    if (occurrence->topologyRegion != actualCellRegions.at(id.cell())) {
      add(VerificationStage::A5, VerificationFailureCode::OccurrenceOwnershipMismatch,
          "a5:a4-cell-region", id.cell(), id);
    }
  }
  if (!report.findings.empty()) {
    finalize_verification_report(report);
    return report;
  }

  // A5 wedge-face uniqueness is local to each occurrence. Preserve every
  // complete earlier partition, including actual A4 authority and ownership.
  for (const auto &[id, occurrence] : occurrenceById) {
    std::set<authority::SourceFaceTopologyKey> faces;
    for (const auto &binding : occurrence->cornerWedgeBindings) {
      if (!faces.insert(binding.face).second) {
        add(VerificationStage::A5,
            VerificationFailureCode::SourceIncidenceMismatch,
            "a5:wedge-face-uniqueness", id.cell(), id);
        break;
      }
    }
  }
  if (!report.findings.empty()) {
    finalize_verification_report(report);
    return report;
  }

  // Bind each occurrence's source entity to its actual A4 canonical corner.
  // Earlier identity/domain partitions authenticate the A5 lookup keys; A4
  // alone supplies the expected support. This does not bind point coordinates
  // or infer either directed-side anchor or the ordered corner fan.
  for (const auto &actualCell : phaseFront.cells()) {
    const auto *publishedCell = cellById.at(actualCell.id);
    for (std::size_t corner = 0; corner < 4U; ++corner) {
      const auto id = publishedCell->cornerOccurrences[corner];
      const auto *occurrence = occurrenceById.at(id);
      const auto &actualCorner = actualCell.corners[corner];
      geometry::SurfacePoint point;
      point.face = actualCorner.face;
      point.barycentric = actualCorner.barycentric.transpose();
      const auto expected = supportResolver.resolve(point);
      if (!expected.valid() ||
          expected.identity.value() != occurrence->support) {
        add(VerificationStage::A5,
            VerificationFailureCode::SourceSupportIncidenceMismatch,
            "a5:a4-corner-support", actualCell.id, id);
      }
    }
  }
  if (!report.findings.empty()) {
    finalize_verification_report(report);
    return report;
  }

  // Authenticate only the two endpoint anchors of each actual A4 side.
  // No A5 span/support claim supplies expected authority and no fan is built.
  // Keep A5's binary64 reconstructed-position zero predicate verbatim; this
  // local access check does not bind supplied source coordinates to A4/A7.
  const auto anchor_point = [&](const int face,
                                const Eigen::RowVector3d &weights)
      -> std::optional<geometry::SurfacePoint> {
    if (face < 0 || face >= sourceFaces.rows() || !weights.allFinite() ||
        std::abs(weights.sum() - 1.0) > 1.0e-8 ||
        weights.minCoeff() < -1.0e-8) return std::nullopt;
    for (int local = 0; local < 3; ++local) {
      if (sourceFaces(face, local) < 0 ||
          sourceFaces(face, local) >= sourceVertices.rows()) return std::nullopt;
    }
    geometry::SurfacePoint point;
    point.face = face;
    point.barycentric = weights.transpose();
    point.position =
        point.barycentric(0) * sourceVertices.row(sourceFaces(face, 0)).transpose() +
        point.barycentric(1) * sourceVertices.row(sourceFaces(face, 1)).transpose() +
        point.barycentric(2) * sourceVertices.row(sourceFaces(face, 2)).transpose();
    return point.position.allFinite()
               ? std::optional<geometry::SurfacePoint>(point) : std::nullopt;
  };
  const auto anchor_matches = [&](const geometry::SurfaceTraceSegment &segment,
                                   const authority::TopologyRegionId region,
                                   const CornerWedgeFaceBinding &claimed) {
    const auto segmentRow = authority::SourceFaceId::from_index(
        segment.face, static_cast<std::size_t>(sourceFaces.rows()));
    const auto claimedRow = actualAuthority.row_for_topology(claimed.face);
    if (!segmentRow.has_value() || !claimedRow.has_value() ||
        actualAuthority.region_for_row(segmentRow.value()) != region ||
        actualAuthority.region_for_row(claimedRow.value()) != region ||
        actualAuthority.sheet_for_row(claimedRow.value()) != claimed.sheet) {
      return false;
    }
    const auto segmentChart = chartTransitions.chart(segment.face);
    const auto claimedChart = chartTransitions.chart(
        static_cast<int>(claimedRow->index()));
    if (!segmentChart.has_value() || !claimedChart.has_value() ||
        claimedChart.value() != claimed.chart) return false;
    const auto start = anchor_point(segment.face, segment.startBarycentric);
    const auto end = anchor_point(segment.face, segment.endBarycentric);
    const Eigen::RowVector3d midpointWeights =
        0.5 * (segment.startBarycentric + segment.endBarycentric);
    if (!start.has_value() || !end.has_value() || !midpointWeights.allFinite() ||
        std::abs(midpointWeights.sum() - 1.0) > 1.0e-8 ||
        midpointWeights.minCoeff() < -1.0e-8) return false;
    geometry::SurfacePoint midpoint;
    midpoint.face = segment.face;
    midpoint.barycentric = midpointWeights.transpose();
    const auto startSupport = supportResolver.resolve(start.value());
    const auto endSupport = supportResolver.resolve(end.value());
    const auto midpointSupport = supportResolver.resolve(midpoint);
    if (!startSupport.valid() || !endSupport.valid() ||
        !midpointSupport.valid()) return false;
    const auto *edge = std::get_if<authority::SourceEdgeSupport>(
        &midpointSupport.identity.value());
    const auto in_closure = [&](const authority::SourceSupport &support) {
      if (const auto *vertex = std::get_if<authority::SourceVertexSupport>(&support))
        return vertex->vertex == edge->edge.first() ||
               vertex->vertex == edge->edge.second();
      const auto *supportedEdge = std::get_if<authority::SourceEdgeSupport>(&support);
      return supportedEdge != nullptr && supportedEdge->edge == edge->edge;
    };
    if (edge == nullptr || !in_closure(startSupport.identity.value()) ||
        !in_closure(endSupport.identity.value())) {
      return claimed.face == actualAuthority.topology_for_row(segmentRow.value());
    }
    const auto incident = facesByEdge.find(edge->edge);
    if (incident == facesByEdge.end() || incident->second.empty() ||
        incident->second.size() > 2U ||
        std::find(incident->second.begin(), incident->second.end(), claimed.face) ==
            incident->second.end()) return false;
    int parameterColumn = -1;
    for (int local = 0; local < 3; ++local)
      if (sourceFaces(segment.face, local) ==
          static_cast<int>(edge->edge.second().index())) parameterColumn = local;
    if (parameterColumn < 0 ||
        segment.startBarycentric(parameterColumn) ==
            segment.endBarycentric(parameterColumn)) return false;
    const bool forward = segment.endBarycentric(parameterColumn) >
                         segment.startBarycentric(parameterColumn);
    const auto from = forward ? edge->edge.first() : edge->edge.second();
    const auto to = forward ? edge->edge.second() : edge->edge.first();
    // RA-1 is a local incidence/winding predicate, not an A5 fan search.
    std::size_t windingMatches = 0U;
    bool claimedWinding = false;
    for (const auto &face : incident->second) {
      const auto row = actualAuthority.row_for_topology(face);
      if (!row.has_value()) return false;
      for (int local = 0; local < 3; ++local) {
        if (sourceFaces(row->index(), local) == static_cast<int>(from.index()) &&
            sourceFaces(row->index(), (local + 1) % 3) ==
                static_cast<int>(to.index())) {
          ++windingMatches;
          claimedWinding = face == claimed.face;
        }
      }
    }
    return windingMatches == 1U && claimedWinding;
  };
  for (const auto &actualCell : phaseFront.cells()) {
    if (!actualCell.orientationValidated) {
      add(VerificationStage::A5, VerificationFailureCode::SourceIncidenceMismatch,
          "a5:a4-cell-orientation", actualCell.id);
      continue;
    }
    const auto *publishedCell = cellById.at(actualCell.id);
    for (std::size_t side = 0; side < 4U; ++side) {
      const geometry::SurfaceTraceSegment *first = nullptr;
      const geometry::SurfaceTraceSegment *last = nullptr;
      bool validPath = true;
      for (const auto &segment : actualCell.boundaryPaths[side]) {
        const auto start = anchor_point(segment.face, segment.startBarycentric);
        const auto end = anchor_point(segment.face, segment.endBarycentric);
        if (!start.has_value() || !end.has_value()) { validPath = false; break; }
        if ((end->position - start->position).squaredNorm() == 0.0) continue;
        if (first == nullptr) first = &segment;
        last = &segment;
      }
      const auto outgoingId = publishedCell->cornerOccurrences[side];
      const auto incomingId = publishedCell->cornerOccurrences[(side + 1U) % 4U];
      const auto &outgoing = occurrenceById.at(outgoingId)->cornerWedgeBindings.front();
      const auto &incoming = occurrenceById.at(incomingId)->cornerWedgeBindings.back();
      const auto &spans = publishedCell->directedSideAuthority[side].spans;
      if (!validPath || first == nullptr || spans.empty() ||
          !anchor_matches(*first, actualCell.sourceTopologyRegion, outgoing) ||
          spans.front().interiorBinding != outgoing) {
        add(VerificationStage::A5, VerificationFailureCode::SourceIncidenceMismatch,
            "a5:a4-outgoing-anchor", actualCell.id, outgoingId);
      }
      if (!validPath || last == nullptr || spans.empty() ||
          !anchor_matches(*last, actualCell.sourceTopologyRegion, incoming) ||
          spans.back().interiorBinding != incoming) {
        add(VerificationStage::A5, VerificationFailureCode::SourceIncidenceMismatch,
            "a5:a4-incoming-anchor", actualCell.id, incomingId);
      }
    }
  }
  if (!report.findings.empty()) {
    finalize_verification_report(report);
    return report;
  }

  for (const auto &[id, occurrence] : occurrenceById) {
    const auto &bindings = occurrence->cornerWedgeBindings;
    bool valid = false;
    if (const auto *face = std::get_if<authority::SourceFaceInteriorSupport>(
            &occurrence->support)) {
      valid = bindings.size() == 1U && bindings.front().face == face->face;
    } else if (const auto *edge = std::get_if<authority::SourceEdgeSupport>(
                   &occurrence->support)) {
      const auto incident = facesByEdge.find(edge->edge);
      valid = incident != facesByEdge.end() && !incident->second.empty() &&
              incident->second.size() <= 2U && bindings.size() <= 2U;
      if (valid && bindings.size() == 2U) {
        valid = !hardFeatureEdges.contains(edge->edge) &&
                incident->second.size() == 2U &&
                std::find(incident->second.begin(), incident->second.end(),
                          bindings[0].face) != incident->second.end() &&
                std::find(incident->second.begin(), incident->second.end(),
                          bindings[1].face) != incident->second.end();
      }
    } else if (const auto *vertex = std::get_if<authority::SourceVertexSupport>(
                   &occurrence->support)) {
      valid = true;
      for (std::size_t index = 1U; valid && index < bindings.size(); ++index) {
        const auto &first = bindings[index - 1U].face;
        const auto &second = bindings[index].face;
        const auto firstRow = actualAuthority.row_for_topology(first);
        const auto secondRow = actualAuthority.row_for_topology(second);
        if (!firstRow.has_value() || !secondRow.has_value()) {
          valid = false;
          break;
        }
        int corner = -1;
        for (int local = 0; local < 3; ++local) {
          if (sourceFaces(firstRow->index(), local) ==
              static_cast<int>(vertex->vertex.index())) corner = local;
        }
        if (corner < 0) { valid = false; break; }
        const int previousVertex =
            sourceFaces(firstRow->index(), (corner + 2) % 3);
        const auto crossing = authority::SourceEdgeTopologyKey::from_indices(
            previousVertex, static_cast<int>(vertex->vertex.index()),
            static_cast<std::size_t>(sourceVertices.rows()));
        if (!crossing.has_value() || hardFeatureEdges.contains(crossing.value())) {
          valid = false;
          break;
        }
        const auto incident = facesByEdge.find(crossing.value());
        valid = incident != facesByEdge.end() && incident->second.size() == 2U &&
                std::find(incident->second.begin(), incident->second.end(), first) !=
                    incident->second.end() &&
                std::find(incident->second.begin(), incident->second.end(), second) !=
                    incident->second.end();
        bool oppositeWinding = false;
        for (int local = 0; local < 3; ++local) {
          oppositeWinding = oppositeWinding ||
              (sourceFaces(secondRow->index(), local) ==
                   static_cast<int>(vertex->vertex.index()) &&
               sourceFaces(secondRow->index(), (local + 1) % 3) == previousVertex);
        }
        valid = valid && oppositeWinding;
      }
    }
    if (!valid) {
      add(VerificationStage::A5, VerificationFailureCode::SourceIncidenceMismatch,
          "a5:ordered-corner-fan", id.cell(), id);
    }
  }
  if (!report.findings.empty()) {
    finalize_verification_report(report);
    return report;
  }

  for (const auto &[id, occurrence] : occurrenceById) {
    const auto &bindings = occurrence->cornerWedgeBindings;
    const auto &seams =
        actualAuthority.region(occurrence->topologyRegion).isolation_seams();
    std::size_t expectedCount = 0U;
    bool valid = true;
    for (std::size_t index = bindings.size(); index > 1U; --index) {
      const auto &from = bindings[index - 1U];
      const auto &to = bindings[index - 2U];
      std::vector<authority::SourceVertexId> shared;
      for (const auto vertex : from.face.vertices()) {
        if (std::find(to.face.vertices().begin(), to.face.vertices().end(), vertex) !=
            to.face.vertices().end()) shared.push_back(vertex);
      }
      if (shared.size() != 2U) { valid = false; break; }
      const auto crossing = authority::SourceEdgeTopologyKey::make(shared[0], shared[1]);
      if (!crossing.has_value()) { valid = false; break; }
      if (!std::binary_search(seams.begin(), seams.end(), crossing.value())) continue;
      const geometry::CornerWedgeIsolationTransition expected{
          occurrence->topologyRegion, crossing.value(), from.sheet, to.sheet};
      if (expectedCount >= occurrence->cornerWedgeIsolation.size() ||
          occurrence->cornerWedgeIsolation[expectedCount] != expected) valid = false;
      ++expectedCount;
    }
    if (!valid || expectedCount != occurrence->cornerWedgeIsolation.size()) {
      add(VerificationStage::A5, VerificationFailureCode::SourceIncidenceMismatch,
          "a5:wedge-seam-inventory", id.cell(), id);
    }
  }
  if (!report.findings.empty()) {
    finalize_verification_report(report);
    return report;
  }

  const auto side_span_matches = [&](const geometry::SurfaceTraceSegment &segment,
                                      const authority::TopologyRegionId region,
                                      const SurfaceOccurrenceSideSpan &span) {
    const auto start = anchor_point(segment.face, segment.startBarycentric);
    const auto end = anchor_point(segment.face, segment.endBarycentric);
    const Eigen::RowVector3d midpointWeights =
        0.5 * (segment.startBarycentric + segment.endBarycentric);
    if (!start.has_value() || !end.has_value() || !midpointWeights.allFinite() ||
        std::abs(midpointWeights.sum() - 1.0) > 1.0e-8 ||
        midpointWeights.minCoeff() < -1.0e-8) return false;
    geometry::SurfacePoint midpoint;
    midpoint.face = segment.face;
    midpoint.barycentric = midpointWeights.transpose();
    const auto startSupport = supportResolver.resolve(start.value());
    const auto endSupport = supportResolver.resolve(end.value());
    const auto midpointSupport = supportResolver.resolve(midpoint);
    if (!startSupport.valid() || !endSupport.valid() ||
        !midpointSupport.valid() || midpointSupport.identity.value() != span.support)
      return false;
    std::optional<authority::SourceEdgeTopologyKey> carrier;
    if (const auto *edge = std::get_if<authority::SourceEdgeSupport>(
            &midpointSupport.identity.value());
        edge != nullptr &&
        verification_support_incident_to_edge(startSupport.identity.value(), edge->edge) &&
        verification_support_incident_to_edge(endSupport.identity.value(), edge->edge)) {
      carrier = edge->edge;
    }
    return span.collinearEdge == carrier &&
           anchor_matches(segment, region, span.interiorBinding);
  };
  for (const auto &actualCell : phaseFront.cells()) {
    const auto *publishedCell = cellById.at(actualCell.id);
    for (std::size_t side = 0U; side < 4U; ++side) {
      const auto &spans = publishedCell->directedSideAuthority[side].spans;
      std::size_t spanIndex = 0U;
      bool consumed = false;
      bool valid = !spans.empty();
      for (const auto &segment : actualCell.boundaryPaths[side]) {
        if (!valid) break;
        const auto start = anchor_point(segment.face, segment.startBarycentric);
        const auto end = anchor_point(segment.face, segment.endBarycentric);
        if (!start.has_value() || !end.has_value()) { valid = false; break; }
        if ((end->position - start->position).squaredNorm() == 0.0) continue;
        if (!side_span_matches(segment, actualCell.sourceTopologyRegion,
                               spans[spanIndex])) {
          if (!consumed || ++spanIndex >= spans.size() ||
              !side_span_matches(segment, actualCell.sourceTopologyRegion,
                                 spans[spanIndex])) {
            valid = false;
            break;
          }
        }
        consumed = true;
      }
      if (!valid || !consumed || spanIndex + 1U != spans.size()) {
        add(VerificationStage::A5,
            VerificationFailureCode::SourceSupportIncidenceMismatch,
            "a5:side-span-carrier", actualCell.id,
            publishedCell->cornerOccurrences[side]);
      }
    }
  }
  if (!report.findings.empty()) {
    finalize_verification_report(report);
    return report;
  }

  // A6 identity/indexing and exact-ledger partition.
  std::map<SurfaceOccurrenceRelationId, const SurfaceOccurrenceRelation *> relationById;
  for (const auto &relation : occurrences.ownedRelations) {
    if (!relationById.emplace(relation.id, &relation).second) {
      add(VerificationStage::A6,
          VerificationFailureCode::QuotientMembershipMismatch,
          "a6:duplicate-a5-relation", {}, {}, relation.id);
    }
  }
  std::map<SurfaceOccurrenceRelationId, const QuotientRelationCertificate *>
      certificateByRelation;
  for (const auto &certificate : quotient.records.relationCertificates) {
    if (!certificateByRelation.emplace(certificate.relation, &certificate).second) {
      add(VerificationStage::A6,
          VerificationFailureCode::QuotientMembershipMismatch,
          "a6:duplicate-certificate", {}, {}, certificate.relation);
    }
  }
  std::map<SurfaceOccurrenceRelationId, const QuotientRelationConsumption *>
      consumptionByRelation;
  for (const auto &consumption : quotient.records.relationConsumptions) {
    if (!consumptionByRelation.emplace(consumption.relation, &consumption).second) {
      add(VerificationStage::A6,
          VerificationFailureCode::QuotientMembershipMismatch,
          "a6:duplicate-consumption", {}, {}, consumption.relation);
    }
  }
  std::set<SurfaceOccurrenceRelationId> a5Relations;
  std::set<SurfaceOccurrenceRelationId> a6Certificates;
  std::set<SurfaceOccurrenceRelationId> a6Consumptions;
  for (const auto &[id, unused] : relationById) a5Relations.insert(id);
  for (const auto &[id, unused] : certificateByRelation) a6Certificates.insert(id);
  for (const auto &[id, unused] : consumptionByRelation) a6Consumptions.insert(id);
  if (a5Relations != a6Certificates || a5Relations != a6Consumptions) {
    add(VerificationStage::A6,
        VerificationFailureCode::QuotientMembershipMismatch,
        "a6:exact-once-ledger");
  }
  for (const auto &[id, certificate] : certificateByRelation) {
    const auto relation = relationById.find(id);
    if (relation == relationById.end()) {
      add(VerificationStage::CrossStage,
          VerificationFailureCode::MissingPublishedAuthority,
          "a6:a5-relation", {}, {}, id);
      continue;
    }
    const auto *a5 = relation->second;
    if (!a5->evidence.canonicalTransport.has_value()) {
      add(VerificationStage::CrossStage,
          VerificationFailureCode::MissingPublishedAuthority,
          "a6:a5-transport", {}, {}, id);
      continue;
    }
    if (certificate->relation != a5->id ||
        certificate->first != a5->id.first ||
        certificate->second != a5->id.second ||
        certificate->relationTransport != a5->evidence.canonicalTransport.value() ||
        certificate->evidence != a5->evidence.equivalence ||
        certificate->selectedRelationStep !=
            a5->evidence.canonicalSelectedStep) {
      add(VerificationStage::CrossStage,
          VerificationFailureCode::CertificatePayloadMismatch,
          "a6:a5-binding", {}, {}, id);
    }
  }
  if (!report.findings.empty()) {
    finalize_verification_report(report);
    return report;
  }

  std::map<std::tuple<SurfaceQuotientClassId, authority::OccurrenceId,
                      authority::OccurrenceId>,
           authority::GridAutomorphism>
      publishedPathTransport;

  std::map<authority::OccurrenceId, SurfaceQuotientClassId> classByOccurrence;
  std::map<SurfaceQuotientClassId, const SurfaceQuotientClass *> classById;
  for (const auto &quotientClass : quotient.records.classes) {
    if (quotientClass.id.members != quotientClass.members ||
        !verification_exact_once(quotientClass.members) ||
        !classById.emplace(quotientClass.id, &quotientClass).second) {
      add(VerificationStage::A6,
          VerificationFailureCode::SemanticIdentityMismatch,
          "a6:class-identity", {}, {}, {}, quotientClass.id);
      continue;
    }
    for (const auto member : quotientClass.members) {
      if (!occurrenceById.contains(member) ||
          !classByOccurrence.emplace(member, quotientClass.id).second) {
        add(VerificationStage::A6,
            VerificationFailureCode::QuotientMembershipMismatch,
            "a6:class-membership", {}, member, {}, quotientClass.id);
      }
    }
  }
  if (classByOccurrence.size() != occurrenceById.size()) {
    add(VerificationStage::A6,
        VerificationFailureCode::QuotientMembershipMismatch,
        "a6:partition-cover");
  }
  for (const auto &[relationId, unusedRelation] : relationById) {
    const auto firstClass = classByOccurrence.find(relationId.first);
    const auto secondClass = classByOccurrence.find(relationId.second);
    if (firstClass == classByOccurrence.end() ||
        secondClass == classByOccurrence.end() ||
        firstClass->second != secondClass->second) {
      add(VerificationStage::A6,
          VerificationFailureCode::QuotientMembershipMismatch,
          "a6:relation-class", {}, {}, relationId);
    }
  }
  std::set<SurfaceOccurrenceRelationId> joiningRelations;
  for (const auto &[id, consumption] : consumptionByRelation) {
    if (consumption->disposition == QuotientRelationDisposition::Joining)
      joiningRelations.insert(id);
  }
  std::set<SurfaceOccurrenceRelationId> forestRelations;
  for (const auto &edge : quotient.records.selectedForest) {
    forestRelations.insert(edge.relation);
    const auto certificate = certificateByRelation.find(edge.relation);
    if (certificate == certificateByRelation.end() ||
        edge.first != certificate->second->first ||
        edge.second != certificate->second->second) {
      add(VerificationStage::A6,
          VerificationFailureCode::QuotientMembershipMismatch,
          "a6:forest-endpoints", {}, {}, edge.relation);
    }
  }
  if (forestRelations != joiningRelations ||
      forestRelations.size() != quotient.records.selectedForest.size()) {
    add(VerificationStage::A6,
        VerificationFailureCode::QuotientMembershipMismatch,
        "a6:forest-joining-set");
  }
  std::size_t expectedForestSize = 0U;
  for (const auto &[unusedClassId, quotientClass] : classById) {
    if (!quotientClass->members.empty())
      expectedForestSize += quotientClass->members.size() - 1U;
  }
  if (quotient.records.selectedForest.size() != expectedForestSize) {
    add(VerificationStage::A6,
        VerificationFailureCode::QuotientMembershipMismatch,
        "a6:relation-class");
  }
  // Bucket forest edges by the class owning both endpoints in one pass, in
  // forest order, so each class reads only its own edges.
  std::map<SurfaceQuotientClassId, std::vector<const QuotientForestEdge *>>
      forestEdgesByClass;
  for (const auto &edge : quotient.records.selectedForest) {
    const auto first = classByOccurrence.find(edge.first);
    const auto second = classByOccurrence.find(edge.second);
    if (first != classByOccurrence.end() && second != classByOccurrence.end() &&
        first->second == second->second) {
      forestEdgesByClass[first->second].push_back(&edge);
    }
  }
  for (const auto &[classId, quotientClass] : classById) {
    const auto bucket = forestEdgesByClass.find(classId);
    const std::vector<const QuotientForestEdge *> edges =
        bucket == forestEdgesByClass.end()
            ? std::vector<const QuotientForestEdge *>{}
            : bucket->second;
    if (edges.size() + 1U != quotientClass->members.size()) {
      add(VerificationStage::A6,
          VerificationFailureCode::QuotientMembershipMismatch,
          "a6:forest-cardinality", {}, {}, {}, classId);
      continue;
    }
    std::set<authority::OccurrenceId> reached;
    if (!quotientClass->members.empty()) reached.insert(quotientClass->members.front());
    bool changed = true;
    while (changed) {
      changed = false;
      for (const auto *edge : edges) {
        if (reached.contains(edge->first))
          changed |= reached.insert(edge->second).second;
        if (reached.contains(edge->second))
          changed |= reached.insert(edge->first).second;
      }
    }
    if (reached.size() != quotientClass->members.size()) {
      add(VerificationStage::A6,
          VerificationFailureCode::QuotientMembershipMismatch,
          "a6:forest-spanning", {}, {}, {}, classId);
    }
  }
  std::set<std::tuple<SurfaceQuotientClassId, authority::OccurrenceId,
                      authority::OccurrenceId>>
      publishedPathTargets;
  const QuotientForestAdjacency forestAdjacency =
      quotient_forest_adjacency(quotient.records.selectedForest);
  for (const auto &path : quotient.records.selectedPaths) {
    const auto classFound = classById.find(path.quotientClass);
    if (classFound == classById.end() || classFound->second->members.empty() ||
        path.root != classFound->second->members.front() ||
        path.target == path.root ||
        !classByOccurrence.contains(path.target) ||
        classByOccurrence.at(path.target) != path.quotientClass) {
      add(VerificationStage::A6,
          VerificationFailureCode::QuotientMembershipMismatch,
          "a6:selected-path-membership", {}, path.target, {}, path.quotientClass);
      continue;
    }
    const auto expectedPath = quotient_forest_path(
        path.root, path.target, forestAdjacency);
    if (!expectedPath.has_value() ||
        expectedPath->size() != path.orderedRelations.size() ||
        path.orderedRelations.size() != path.traversalOrientations.size()) {
      add(VerificationStage::A6,
          VerificationFailureCode::NamedTransportMismatch,
          "a6:selected-path-shape", {}, path.target, {}, path.quotientClass);
      continue;
    }
    authority::GridAutomorphism composed =
        authority::GridAutomorphism::identity();
    authority::GridAutomorphism legacyComposed =
        authority::GridAutomorphism::identity();
    std::vector<geometry::SelectedRelationStep> projectedSteps;
    bool valid = true;
    for (std::size_t index = 0; index < expectedPath->size(); ++index) {
      const auto &edge = expectedPath.value()[index];
      if (path.orderedRelations[index] != edge.relation ||
          path.traversalOrientations[index] != edge.orientation) {
        add(VerificationStage::A6,
            VerificationFailureCode::NamedTransportMismatch,
            "a6:selected-path-structure", {}, path.target, edge.relation,
            path.quotientClass);
        valid = false;
        break;
      }
      const auto found = certificateByRelation.find(edge.relation);
      if (found == certificateByRelation.end()) {
        add(VerificationStage::A6,
            VerificationFailureCode::MissingPublishedAuthority,
            "a6:selected-path-certificate", {}, path.target, edge.relation,
            path.quotientClass);
        valid = false;
        break;
      }
      authority::GridAutomorphism transport = found->second->relationTransport;
      std::optional<geometry::SelectedRelationStep> selectedStep =
          found->second->selectedRelationStep;
      // A transport or step outside the signed 64-bit range is a named
      // transport mismatch: the published path cannot be verified.
      bool orientedOk = true;
      if (edge.orientation == authority::Orientation::Reverse) {
        const auto reversedTransport = transport.checked_inverse();
        orientedOk = reversedTransport.has_value();
        if (orientedOk) transport = reversedTransport.value();
        if (orientedOk && selectedStep.has_value()) {
          const auto reversedStep =
              reverse_selected_relation_step(selectedStep.value());
          orientedOk = reversedStep.has_value();
          if (orientedOk) selectedStep = reversedStep;
        }
      }
      const auto composedPath = authority::checked_compose(transport, composed);
      if (!orientedOk || !composedPath.has_value()) {
        add(VerificationStage::A6,
            VerificationFailureCode::NamedTransportMismatch,
            "a6:selected-path-transport", {}, path.target, edge.relation,
            path.quotientClass);
        valid = false;
        break;
      }
      composed = composedPath.value();
      if (selectedStep.has_value()) {
        const auto composedLegacy = authority::checked_compose(
            selectedStep->appliedTransport, legacyComposed);
        if (!composedLegacy.has_value()) {
          add(VerificationStage::A6,
              VerificationFailureCode::NamedTransportMismatch,
              "a6:selected-path-transport", {}, path.target, edge.relation,
              path.quotientClass);
          valid = false;
          break;
        }
        legacyComposed = composedLegacy.value();
        projectedSteps.push_back(selectedStep.value());
      }
    }
    if (valid && composed != path.composedTransport) {
      add(VerificationStage::A6,
          VerificationFailureCode::NamedTransportMismatch,
          "a6:selected-path-transport", {}, path.target, {}, path.quotientClass);
      valid = false;
    }
    if (valid &&
        path.legacyProjection.has_value() != !projectedSteps.empty()) {
      add(VerificationStage::A6,
          VerificationFailureCode::CertificatePayloadMismatch,
          "a6:legacy-projection", {}, path.target, {}, path.quotientClass);
      valid = false;
    }
    if (valid && path.legacyProjection.has_value()) {
      const auto &legacy = path.legacyProjection.value();
      const bool endpointMismatch =
          legacy.startChart != projectedSteps.front().fromChart ||
          legacy.endChart != projectedSteps.back().toChart ||
          legacy.startChartComponent !=
              projectedSteps.front().fromChartComponent ||
          legacy.endChartComponent != projectedSteps.back().toChartComponent;
      if (legacy.orderedSteps != projectedSteps ||
          legacy.composedTransport != legacyComposed || endpointMismatch) {
        add(VerificationStage::A6,
            VerificationFailureCode::CertificatePayloadMismatch,
            "a6:legacy-projection", {}, path.target, {}, path.quotientClass);
        valid = false;
      }
    }
    const auto key = std::tuple{path.quotientClass, path.root, path.target};
    if (valid && !publishedPathTargets.insert(key).second) {
      add(VerificationStage::A6,
          VerificationFailureCode::QuotientMembershipMismatch,
          "a6:duplicate-selected-path", {}, path.target, {}, path.quotientClass);
      valid = false;
    }
    if (valid) publishedPathTransport.emplace(key, composed);
  }
  std::size_t expectedPathCount = 0U;
  for (const auto &[classId, quotientClass] : classById) {
    if (quotientClass->members.empty()) continue;
    const auto root = quotientClass->members.front();
    for (const auto member : quotientClass->members) {
      if (member == root) continue;
      ++expectedPathCount;
      if (!publishedPathTargets.contains(std::tuple{classId, root, member})) {
        add(VerificationStage::A6,
            VerificationFailureCode::MissingPublishedAuthority,
            "a6:selected-path-cover", {}, member, {}, classId);
      }
    }
  }
  if (publishedPathTargets.size() != expectedPathCount) {
    add(VerificationStage::A6,
        VerificationFailureCode::QuotientMembershipMismatch,
        "a6:selected-path-cover");
  }
  for (const auto &[relationId, consumption] : consumptionByRelation) {
    if (consumption->disposition != QuotientRelationDisposition::CycleClosing)
      continue;
    const auto certificate = certificateByRelation.find(relationId);
    if (certificate == certificateByRelation.end()) continue;
    const auto firstClass = classByOccurrence.find(certificate->second->first);
    const auto secondClass = classByOccurrence.find(certificate->second->second);
    if (firstClass == classByOccurrence.end() ||
        secondClass == classByOccurrence.end() ||
        firstClass->second != secondClass->second) {
      add(VerificationStage::A6,
          VerificationFailureCode::QuotientMembershipMismatch,
          "a6:cycle-class", {}, {}, relationId);
      continue;
    }
    const auto &classId = firstClass->second;
    const auto root = classId.members.front();
    const auto transport_from_root = [&](const authority::OccurrenceId target)
        -> std::optional<authority::GridAutomorphism> {
      if (target == root) return authority::GridAutomorphism::identity();
      const auto found = publishedPathTransport.find(
          std::tuple{classId, root, target});
      if (found == publishedPathTransport.end()) return std::nullopt;
      return found->second;
    };
    const auto firstTransport = transport_from_root(certificate->second->first);
    const auto secondTransport = transport_from_root(certificate->second->second);
    if (!firstTransport.has_value() || !secondTransport.has_value()) {
      add(VerificationStage::A6,
          VerificationFailureCode::MissingPublishedAuthority,
          "a6:cycle-selected-path", {}, {}, relationId, classId);
      continue;
    }
    // A closure transport outside the signed 64-bit range is unverified, so it
    // is reported as a mismatch.
    std::optional<authority::GridAutomorphism> pathTransport;
    const auto reversedFirst = firstTransport->checked_inverse();
    if (reversedFirst.has_value()) {
      const auto composedClosure = authority::checked_compose(
          secondTransport.value(), reversedFirst.value());
      if (composedClosure.has_value()) pathTransport = composedClosure.value();
    }
    if (!pathTransport.has_value() ||
        *pathTransport != certificate->second->relationTransport ||
        *pathTransport != consumption->selectedPathTransport) {
      add(VerificationStage::A6,
          VerificationFailureCode::NamedTransportMismatch,
          "a6:cycle-closure", {}, {}, relationId, classId);
    }
  }
  if (!report.findings.empty()) {
    finalize_verification_report(report);
    return report;
  }

  // A6 classed topology and independent edge/manifoldness checks.
  std::map<authority::CellId, const SurfaceQuotientCell *> quotientCellById;
  std::map<std::pair<SurfaceQuotientClassId, SurfaceQuotientClassId>, int>
      edgeIncidence;
  std::map<std::pair<SurfaceQuotientClassId, SurfaceQuotientClassId>,
           std::vector<authority::CellId>>
      edgeOwners;
  std::map<SurfaceQuotientClassId,
           std::vector<std::pair<SurfaceQuotientClassId, SurfaceQuotientClassId>>>
      incidentEdges;
  std::map<SurfaceQuotientClassId, std::vector<authority::CellId>> incidentCells;
  for (const auto &cell : quotient.records.classedCells) {
    if (!quotientCellById.emplace(cell.id, &cell).second ||
        !cellById.contains(cell.id)) {
      add(VerificationStage::A6, VerificationFailureCode::QuadIncidenceMismatch,
          "a6:cell-bijection", cell.id);
      continue;
    }
    const auto *sourceCell = cellById.at(cell.id);
    for (std::size_t corner = 0; corner < 4U; ++corner) {
      const auto foundClass = classByOccurrence.find(sourceCell->cornerOccurrences[corner]);
      if (foundClass == classByOccurrence.end() ||
          foundClass->second != cell.corners[corner]) {
        add(VerificationStage::A6,
            VerificationFailureCode::QuotientMembershipMismatch,
            "a6:cell-membership", cell.id,
            sourceCell->cornerOccurrences[corner], {}, cell.corners[corner]);
      }
      if (cell.corners[corner] == cell.corners[(corner + 1U) % 4U]) {
        add(VerificationStage::A6,
            VerificationFailureCode::QuadIncidenceMismatch,
            "a6:collapsed-edge", cell.id, {}, {}, cell.corners[corner]);
      }
      auto first = cell.corners[corner];
      auto second = cell.corners[(corner + 1U) % 4U];
      if (second < first) std::swap(first, second);
      const auto edge = std::pair{first, second};
      ++edgeIncidence[edge];
      edgeOwners[edge].push_back(cell.id);
      incidentEdges[first].push_back(edge);
      incidentEdges[second].push_back(edge);
      incidentCells[cell.corners[corner]].push_back(cell.id);
    }
  }
  if (quotientCellById.size() != cellById.size()) {
    add(VerificationStage::A6, VerificationFailureCode::QuadIncidenceMismatch,
        "a6:cell-cover");
  }
  for (const auto &[edge, count] : edgeIncidence) {
    if (count < 1 || count > 2) {
      add(VerificationStage::A6,
          VerificationFailureCode::NonManifoldTopology,
          "a6:edge-manifoldness", {}, {}, {}, edge.first);
    }
  }

  std::map<authority::CellId, std::set<authority::CellId>> cellAdjacency;
  std::map<SurfaceQuotientClassId, std::set<SurfaceQuotientClassId>>
      boundaryAdjacency;
  for (const auto &[edge, count] : edgeIncidence) {
    const auto &owners = edgeOwners[edge];
    if (count == 2 && owners.size() == 2U) {
      cellAdjacency[owners[0]].insert(owners[1]);
      cellAdjacency[owners[1]].insert(owners[0]);
    } else if (count == 1) {
      boundaryAdjacency[edge.first].insert(edge.second);
      boundaryAdjacency[edge.second].insert(edge.first);
    }
  }
  int connectedComponents = 0;
  std::set<authority::CellId> visitedCells;
  for (const auto &[cellId, unused] : quotientCellById) {
    if (!visitedCells.insert(cellId).second) continue;
    ++connectedComponents;
    std::vector<authority::CellId> stack{cellId};
    while (!stack.empty()) {
      const auto current = stack.back();
      stack.pop_back();
      for (const auto next : cellAdjacency[current])
        if (visitedCells.insert(next).second) stack.push_back(next);
    }
  }
  int boundaryLoops = 0;
  std::set<SurfaceQuotientClassId> visitedBoundary;
  for (const auto &[vertex, neighbors] : boundaryAdjacency) {
    if (neighbors.size() != 2U) {
      add(VerificationStage::A6,
          VerificationFailureCode::NonManifoldTopology,
          "a6:boundary-degree", {}, {}, {}, vertex);
    }
    if (!visitedBoundary.insert(vertex).second) continue;
    ++boundaryLoops;
    std::vector<SurfaceQuotientClassId> stack{vertex};
    while (!stack.empty()) {
      const auto current = stack.back();
      stack.pop_back();
      for (const auto &next : boundaryAdjacency[current])
        if (visitedBoundary.insert(next).second) stack.push_back(next);
    }
  }
  const int eulerCharacteristic =
      static_cast<int>(classById.size()) - static_cast<int>(edgeIncidence.size()) +
      static_cast<int>(quotientCellById.size());

  // Independent vertex-link connectivity: a pinched union has disconnected
  // incident-cell components even when every edge has incidence <= 2.
  for (auto &[vertex, cells] : incidentCells) {
    std::sort(cells.begin(), cells.end());
    cells.erase(std::unique(cells.begin(), cells.end()), cells.end());
    if (cells.size() <= 1U) continue;
    std::map<authority::CellId, std::set<authority::CellId>> adjacency;
    auto edges = incidentEdges[vertex];
    std::sort(edges.begin(), edges.end());
    edges.erase(std::unique(edges.begin(), edges.end()), edges.end());
    for (const auto &edge : edges) {
      const auto &owners = edgeOwners[edge];
      if (owners.size() == 2U) {
        adjacency[owners[0]].insert(owners[1]);
        adjacency[owners[1]].insert(owners[0]);
      }
    }
    std::set<authority::CellId> reached{cells.front()};
    std::vector<authority::CellId> stack{cells.front()};
    while (!stack.empty()) {
      const auto current = stack.back();
      stack.pop_back();
      for (const auto next : adjacency[current]) {
        if (reached.insert(next).second) stack.push_back(next);
      }
    }
    if (reached.size() != cells.size()) {
      add(VerificationStage::A6,
          VerificationFailureCode::NonManifoldTopology,
          "a6:vertex-link", {}, {}, {}, vertex);
    }
  }
  if (!report.findings.empty()) {
    finalize_verification_report(report);
    return report;
  }

  // A7 identity/support/topology partition.
  std::map<SurfaceQuotientClassId, const SourceAttachedGeometryVertex *> vertexByClass;
  for (const auto &vertex : geometry.vertices) {
    const auto sourceRow = authority::SourceFaceId::from_index(
        vertex.sourcePoint.face, static_cast<std::size_t>(sourceFaces.rows()));
    const auto resolvedSupport = supportResolver.resolve(vertex.sourcePoint);
    if (!vertexByClass.emplace(vertex.quotientClass, &vertex).second ||
        !classById.contains(vertex.quotientClass) ||
        vertex.sourceOccurrences != classById.at(vertex.quotientClass)->members ||
        !vertex.sourcePoint.valid() || !sourceRow.has_value() ||
        !resolvedSupport.identity.has_value() ||
        resolvedSupport.identity.value() != vertex.support ||
        !verification_support_incident_to_face(
            vertex.support, sourceAuthority.topology_for_row(sourceRow.value()))) {
      add(VerificationStage::A7,
          VerificationFailureCode::QuotientMembershipMismatch,
          "a7:class-binding", {}, vertex.representative, {},
          vertex.quotientClass);
    }
  }
  if (vertexByClass.size() != classById.size()) {
    add(VerificationStage::A7,
        VerificationFailureCode::QuotientMembershipMismatch,
        "a7:class-cover");
  }
  std::map<SurfaceQuotientClassId, const SourceSupportCertificate *> supportByClass;
  bool supportCertificatePayloadValid = true;
  for (const auto &support : geometry.sourceSupportCertificates) {
    supportCertificatePayloadValid =
        supportCertificatePayloadValid && support.exactCommonSupport &&
        support.everyMemberFaceIncident && support.sameSimplexPointCoincidence &&
        support.relationEvidenceSufficient;
    if (!supportByClass.emplace(support.quotientClass, &support).second ||
        !classById.contains(support.quotientClass) ||
        support.members != classById.at(support.quotientClass)->members) {
      add(VerificationStage::A7,
          VerificationFailureCode::SourceSupportIncidenceMismatch,
          "a7:support-class", {}, support.representative, {},
          support.quotientClass);
      continue;
    }
    for (const auto member : support.members) {
      const auto occurrence = occurrenceById.find(member);
      if (occurrence == occurrenceById.end() ||
          occurrence->second->support != support.publishedSupport) {
        add(VerificationStage::A7,
            VerificationFailureCode::SourceSupportIncidenceMismatch,
            "a7:common-support", {}, member, {}, support.quotientClass);
      }
    }
  }
  if (supportByClass.size() != classById.size()) {
    add(VerificationStage::A7,
        VerificationFailureCode::SourceSupportIncidenceMismatch,
        "a7:support-cover");
  }
  // A7 vertices must bind exactly to their published A6 representative and
  // A7 source-support certificate. This is an independent verifier check: the
  // embedded point may not be moved, welded, or rebound even when the resulting
  // support identity would still be geometrically plausible.
  const auto exactVector3 = [](const Eigen::Vector3d &first,
                               const Eigen::Vector3d &second) {
    return (first.array() == second.array()).all();
  };
  for (const auto &vertex : geometry.vertices) {
    const auto quotientClass = classById.find(vertex.quotientClass);
    const auto representative = occurrenceById.find(vertex.representative);
    const auto support = supportByClass.find(vertex.quotientClass);
    const bool representativeIsMember =
        quotientClass != classById.end() &&
        std::find(quotientClass->second->members.begin(),
                  quotientClass->second->members.end(), vertex.representative) !=
            quotientClass->second->members.end();
    const bool sourcePointMatchesRepresentative =
        representative != occurrenceById.end() &&
        vertex.sourcePoint.face == representative->second->point.face &&
        exactVector3(vertex.sourcePoint.barycentric,
                     representative->second->point.barycentric) &&
        exactVector3(vertex.sourcePoint.position,
                     representative->second->point.position);
    const bool embeddedPositionMatchesSourcePoint =
        (vertex.position.array() ==
         vertex.sourcePoint.position.transpose().array())
            .all();
    const bool supportMatchesCertificate =
        support != supportByClass.end() &&
        vertex.support == support->second->publishedSupport;
    if (!representativeIsMember || !sourcePointMatchesRepresentative ||
        !embeddedPositionMatchesSourcePoint || !supportMatchesCertificate) {
      add(VerificationStage::A7,
          VerificationFailureCode::SourceSupportIncidenceMismatch,
          "a7:vertex-binding", {}, vertex.representative, {},
          vertex.quotientClass);
    }
  }
  std::vector<SurfaceQuotientCell> a6Topology = quotient.records.classedCells;
  std::vector<SurfaceQuotientCell> a7Topology = geometry.topology;
  std::sort(a6Topology.begin(), a6Topology.end(),
            [](const auto &first, const auto &second) { return first.id < second.id; });
  std::sort(a7Topology.begin(), a7Topology.end(),
            [](const auto &first, const auto &second) { return first.id < second.id; });
  if (a6Topology != a7Topology) {
    add(VerificationStage::A7, VerificationFailureCode::QuadIncidenceMismatch,
        "a7:topology-copy");
  }
  if (!report.findings.empty()) {
    finalize_verification_report(report);
    return report;
  }

  // Cross-stage A7 selected paths are exactly the class-local, sorted-unique
  // projections already published by A6.
  std::map<SurfaceQuotientClassId,
           std::vector<geometry::SelectedRelationPathCertificate>>
      expectedSelectedPathsByClass;
  for (const auto &path : quotient.records.selectedPaths) {
    if (path.legacyProjection.has_value()) {
      expectedSelectedPathsByClass[path.quotientClass].push_back(
          path.legacyProjection.value());
    }
  }
  for (auto &[classId, paths] : expectedSelectedPathsByClass) {
    (void)classId;
    std::sort(paths.begin(), paths.end());
    paths.erase(std::unique(paths.begin(), paths.end()), paths.end());
  }
  for (const auto &vertex : geometry.vertices) {
    const auto expected = expectedSelectedPathsByClass.find(vertex.quotientClass);
    const std::vector<geometry::SelectedRelationPathCertificate> empty;
    const auto &paths =
        expected == expectedSelectedPathsByClass.end() ? empty : expected->second;
    if (vertex.selectedRelationPaths != paths) {
      add(VerificationStage::A7,
          VerificationFailureCode::CertificatePayloadMismatch,
          "a7:selected-paths", {}, vertex.representative, {},
          vertex.quotientClass);
    }
  }

  // Deterministic certificate payload checks over independently counted records.
  if (occurrences.certificate.cellCount != occurrences.cells.size() ||
      occurrences.certificate.occurrenceCount != occurrences.occurrences.size() ||
      occurrences.certificate.directedSideCount != occurrences.cells.size() * 4U ||
      occurrences.certificate.ownedRelationCount !=
          occurrences.ownedRelations.size() ||
      !occurrences.certificate.exactCellOwnership ||
      !occurrences.certificate.exactCornerOwnership ||
      !occurrences.certificate.exactDirectedSideCycles ||
      !occurrences.certificate.exactRelationEndpointOwnership ||
      occurrences.certificate.geometricCoincidenceInferenceUsed) {
    add(VerificationStage::CrossStage,
        VerificationFailureCode::CertificatePayloadMismatch,
        "certificate:a5");
  }
  if (quotient.quotientCertificate.ownedRelationCount != a5Relations.size() ||
      quotient.quotientCertificate.relationCertificateCount !=
          quotient.records.relationCertificates.size() ||
      quotient.quotientCertificate.consumptionCount !=
          quotient.records.relationConsumptions.size() ||
      quotient.quotientCertificate.joiningCount != joiningRelations.size() ||
      quotient.quotientCertificate.cycleClosingCount !=
          a5Relations.size() - joiningRelations.size() ||
      !quotient.quotientCertificate.relationBijection ||
      !quotient.quotientCertificate.exactForest ||
      !quotient.quotientCertificate.exactCycleConsistency ||
      !quotient.quotientCertificate.exactTransitivePartition ||
      quotient.materializationCertificate.sourceCellCount != occurrences.cells.size() ||
      quotient.materializationCertificate.classedCellCount !=
          quotient.records.classedCells.size() ||
      quotient.materializationCertificate.sourceOccurrenceCount !=
          occurrences.occurrences.size() ||
      quotient.materializationCertificate.classMemberCount !=
          classByOccurrence.size() ||
      !quotient.materializationCertificate.exactCellBijection ||
      !quotient.materializationCertificate.exactOccurrencePartition ||
      !quotient.materializationCertificate.noDegenerateClassedQuad) {
    add(VerificationStage::CrossStage,
        VerificationFailureCode::CertificatePayloadMismatch,
        "certificate:a6");
  }
  if (geometry.certificate.connectedComponents != connectedComponents) {
    add(VerificationStage::CrossStage,
        VerificationFailureCode::BoundaryOrEulerMismatch,
        "a6:components");
  }
  if (geometry.certificate.boundaryLoopCount !=
      static_cast<std::size_t>(boundaryLoops)) {
    add(VerificationStage::CrossStage,
        VerificationFailureCode::BoundaryOrEulerMismatch,
        "a6:boundary-loops");
  }
  if (geometry.certificate.eulerCharacteristic != eulerCharacteristic) {
    add(VerificationStage::CrossStage,
        VerificationFailureCode::BoundaryOrEulerMismatch,
        "a6:euler");
  }
  if (!supportCertificatePayloadValid ||
      geometry.certificate.quotientClassCount != quotient.records.classes.size() ||
      geometry.certificate.embeddedVertexCount != geometry.vertices.size() ||
      geometry.certificate.classedCellCount != geometry.topology.size() ||
      geometry.certificate.boundaryLoopCount != geometry.boundaryLoops.size() ||
      !geometry.certificate.exactClassBijection ||
      !geometry.certificate.exactCellTopologyCopy ||
      !geometry.certificate.completeSourceSupport ||
      !geometry.certificate.noPlacementTransportConsumed ||
      !geometry.certificate.materializedMeshValid) {
    add(VerificationStage::CrossStage,
        VerificationFailureCode::CertificatePayloadMismatch,
        "certificate:a7");
  }

  finalize_verification_report(report);
  return report;
}

SurfaceProductVerifier::Result SurfaceProductVerifier::verify(
    const Eigen::MatrixXd &sourceVertices, const Eigen::MatrixXi &sourceFaces,
    const geometry::SurfacePhaseFrontProduct &phaseFront,
    const SurfaceOccurrenceComplex &occurrences,
    const SurfaceQuotientProduct &quotient,
    const SourceAttachedGeometryProduct &geometry) {
  VerificationReport report = verify_records(
      sourceVertices, sourceFaces, phaseFront,
      occurrences.verification_records(), quotient.verification_records(),
      geometry.verification_records());
  if (!report.verified()) return report;
  return VerifiedSurfaceProducts(occurrences, quotient, geometry,
                                 std::move(report));
}

SurfaceProductVerifier::Result produce_verified_surface_products(
    const Eigen::MatrixXd &sourceVertices, const Eigen::MatrixXi &sourceFaces,
    const geometry::SurfacePhaseFrontProduct &phaseFront,
    const SurfaceOccurrenceComplex &occurrences,
    const SurfaceQuotientProduct &quotient,
    const SourceAttachedGeometryProduct &geometry) {
  return SurfaceProductVerifier::verify(sourceVertices, sourceFaces,
                                        phaseFront,
                                        occurrences, quotient, geometry);
}

AuthoritativePhaseFrontMeshResult project_verified_surface_products(
    const VerifiedSurfaceProducts &verifiedProducts) {
  AuthoritativePhaseFrontMeshResult result;
  result.mesh.sourcePatch = 0;
  result.mesh.backend = geometry::PureQuadCompletionBackend::ClosedForm;
  result.mesh.usesCenterFan = false;
  result.verificationReport = verifiedProducts.report();

  const SourceAttachedGeometryProduct &verifiedGeometry =
      verifiedProducts.geometry();

  std::map<SurfaceQuotientClassId, int> outputVertexByClass;
  result.mesh.vertexPositions.resize(
      static_cast<int>(verifiedGeometry.vertices().size()), 3);
  for (int outputVertex = 0;
       outputVertex < static_cast<int>(verifiedGeometry.vertices().size());
       ++outputVertex) {
    const SourceAttachedGeometryVertex &embedded =
        verifiedGeometry.vertices()[static_cast<std::size_t>(outputVertex)];
    outputVertexByClass.emplace(embedded.quotientClass, outputVertex);

    result.mesh.vertices.push_back(outputVertex);
    result.mesh.vertexPositions.row(outputVertex) = embedded.position;
    result.mesh.vertexProvenance.push_back(embedded.sourcePoint);
    geometry::PureQuadVertexLineage lineage;
    lineage.outputVertex = outputVertex;
    lineage.kind = geometry::PureQuadVertexLineageKind::SourceTriangle;
    lineage.sourcePoint = embedded.sourcePoint;
    lineage.sourcePatch = 0;
    lineage.localVertex = outputVertex;
    lineage.sourceTopologyRegions = embedded.sourceTopologyRegions;
    lineage.sourceCharts = embedded.sourceCharts;
    lineage.sourceIsolationSheets = embedded.sourceIsolationSheets;
    lineage.sourceSupport = embedded.support;
    const auto compatibilityId = authority::QuotientClassId::from_index(
        outputVertex, verifiedGeometry.vertices().size());
    if (!compatibilityId.has_value()) {
      result.failure = "InvalidAuthoritativeQuotientClassId";
      return result;
    }
    lineage.quotientClass = compatibilityId.value();
    lineage.sourceOccurrences = embedded.sourceOccurrences;
    lineage.equivalences = embedded.equivalences;
    lineage.selectedRelationPaths = embedded.selectedRelationPaths;
    result.mesh.vertexLineage.push_back(std::move(lineage));
  }

  const auto canonical_cycle = [](const std::vector<int> &cycle) {
    std::vector<int> best;
    for (std::size_t offset = 0; offset < cycle.size(); ++offset) {
      std::vector<int> rotated;
      rotated.reserve(cycle.size());
      for (std::size_t index = 0; index < cycle.size(); ++index) {
        rotated.push_back(cycle[(offset + index) % cycle.size()]);
      }
      if (best.empty() || rotated < best) best = std::move(rotated);
    }
    return best;
  };

  struct PendingQuad {
    std::vector<int> vertices;
    std::vector<int> canonicalCycle;
    int cellIndex = -1;
  };
  std::vector<PendingQuad> pendingQuads;
  pendingQuads.reserve(verifiedGeometry.topology().size());
  for (const SurfaceQuotientCell &cell : verifiedGeometry.topology()) {
    PendingQuad pending;
    pending.cellIndex = static_cast<int>(cell.id.index());
    pending.vertices.reserve(4U);
    for (const SurfaceQuotientClassId &corner : cell.corners) {
      pending.vertices.push_back(outputVertexByClass.at(corner));
    }
    pending.canonicalCycle = canonical_cycle(pending.vertices);
    pendingQuads.push_back(std::move(pending));
  }
  std::sort(pendingQuads.begin(), pendingQuads.end(),
            [](const PendingQuad &first, const PendingQuad &second) {
              return first.canonicalCycle < second.canonicalCycle;
            });
  for (int outputQuad = 0;
       outputQuad < static_cast<int>(pendingQuads.size()); ++outputQuad) {
    const PendingQuad &pending =
        pendingQuads[static_cast<std::size_t>(outputQuad)];
    result.mesh.quads.push_back(pending.vertices);
    geometry::PureQuadFaceLineage lineage;
    lineage.outputQuad = outputQuad;
    lineage.sourcePatch = 0;
    lineage.operation = geometry::PureQuadCompletionBackend::ClosedForm;
    // operationLocalQuad is a local completed-quad row, not CellId authority.
    lineage.operationLocalQuad = pending.cellIndex;
    lineage.completionVariant = 0;
    lineage.boundaryOnly = false;
    result.mesh.quadLineage.push_back(std::move(lineage));
  }

  for (const std::vector<SurfaceQuotientClassId> &classLoop :
       verifiedGeometry.boundary_loops()) {
    std::vector<int> loop;
    loop.reserve(classLoop.size());
    for (const SurfaceQuotientClassId &quotientClass : classLoop) {
      loop.push_back(outputVertexByClass.at(quotientClass));
    }
    if (!loop.empty()) {
      const auto minimum = std::min_element(loop.begin(), loop.end());
      std::rotate(loop.begin(), minimum, loop.end());
    }
    result.mesh.boundaryLoops.push_back(std::move(loop));
  }
  std::sort(result.mesh.boundaryLoops.begin(), result.mesh.boundaryLoops.end());
  for (const auto &loop : result.mesh.boundaryLoops) {
    result.mesh.boundaryVertices.insert(result.mesh.boundaryVertices.end(),
                                        loop.begin(), loop.end());
  }

  const GeometryEmbeddingCertificate &embeddingCertificate =
      verifiedGeometry.certificate();
  result.boundaryLoopCount =
      static_cast<int>(embeddingCertificate.boundaryLoopCount);
  result.connectedComponents = embeddingCertificate.connectedComponents;
  result.eulerCharacteristic = embeddingCertificate.eulerCharacteristic;

  result.invalidCell = -1;
  result.invalidEdge = -1;
  result.success = true;
  return result;
}

static AuthoritativePhaseFrontMeshResult
build_authoritative_phase_front_mesh_with_hard_features(
    const Eigen::MatrixXd &sourceVertices,
    const Eigen::MatrixXi &sourceFaces,
    const geometry::SurfacePhaseFrontProduct &phaseFront,
    const std::set<authority::SourceEdgeTopologyKey> *hardFeatureRailEdges,
    AuthoritativePhaseFrontDiagnostics *diagnostics) {
  AuthoritativePhaseFrontMeshResult result;

  result.mesh.sourcePatch = 0;
  result.mesh.backend = geometry::PureQuadCompletionBackend::ClosedForm;
  result.mesh.usesCenterFan = false;

  if (hardFeatureRailEdges != nullptr &&
      *hardFeatureRailEdges != phaseFront.hardFeatureEdges()) {
    result.failure = "InvalidHardFeatureAuthority:a4-a5-adapter";
    return result;
  }

  auto occurrenceConstruction = SurfaceOccurrenceComplexProducer::produce(
      sourceVertices, sourceFaces, phaseFront);
  const auto *occurrenceComplex =
      std::get_if<SurfaceOccurrenceComplex>(&occurrenceConstruction);
  if (occurrenceComplex == nullptr) {
    const auto *occurrenceError =
        std::get_if<SurfaceOccurrenceComplexError>(&occurrenceConstruction);
    result.failure = occurrenceError == nullptr
                         ? "OccurrenceUnknownFailure"
                         : surface_occurrence_complex_legacy_failure_name(
                               *occurrenceError);
    if (occurrenceError != nullptr && !occurrenceError->isolationSite.empty()) {
      result.failure += ";site=" + occurrenceError->isolationSite;
    }
    if (occurrenceError != nullptr && occurrenceError->cell.has_value()) {
      result.invalidCell =
          static_cast<int>(occurrenceError->cell->index());
    }
    if (occurrenceError != nullptr && occurrenceError->frontEdge.has_value()) {
      result.invalidEdge = occurrenceError->frontEdge.value();
    }
    return result;
  }
  if (diagnostics != nullptr) {
    diagnostics->occurrenceComplex =
        std::make_shared<const SurfaceOccurrenceComplex>(*occurrenceComplex);
  }

  auto quotientConstruction =
      hardFeatureRailEdges == nullptr
          ? SurfaceQuotientProducer::produce(*occurrenceComplex)
          : SurfaceQuotientProducer::produce(*occurrenceComplex,
                                             *hardFeatureRailEdges);
  const auto *quotientProduct =
      std::get_if<SurfaceQuotientProduct>(&quotientConstruction);
  if (quotientProduct == nullptr) {
    const auto *quotientError =
        std::get_if<SurfaceQuotientProductError>(&quotientConstruction);
    if (quotientError == nullptr) {
      result.failure = "QuotientUnknownFailure";
      return result;
    }
    switch (quotientError->code) {
    case SurfaceQuotientProductErrorCode::MissingIsolationEvidence:
      result.failure =
          "MissingIsolationSeamEquivalenceAuthority:a6-side-evidence";
      break;
    case SurfaceQuotientProductErrorCode::InvalidIsolationEvidence:
      result.failure =
          "InvalidIsolationSeamEquivalenceAuthority:a6-side-evidence";
      break;
    case SurfaceQuotientProductErrorCode::ReciprocalSideAuthorityMismatch:
      result.failure = "QuotientReciprocalSideAuthorityMismatch";
      break;
    case SurfaceQuotientProductErrorCode::InvalidHardRailTransport:
      result.failure = "InvalidHardRailTransport";
      break;
    case SurfaceQuotientProductErrorCode::InvalidPeriodicTransport:
      result.failure = "InvalidPeriodicFrontTransport";
      break;
    case SurfaceQuotientProductErrorCode::HolonomyConflict:
      result.failure = surface_quotient_product_error_name(quotientError->code);
      if (quotientError->residual.has_value()) {
        const auto &residual = quotientError->residual.value();
        result.failure +=
            ":residual=Q" +
            std::to_string(static_cast<int>(residual.rotation.value())) +
            ",t=(" + std::to_string(residual.shift.x) + "," +
            std::to_string(residual.shift.y) + ")";
      }
      break;
    default:
      result.failure = surface_quotient_product_error_name(quotientError->code);
      break;
    }
    if (quotientError->cell.has_value()) {
      result.invalidCell = static_cast<int>(quotientError->cell->index());
    }
    return result;
  }
  if (diagnostics != nullptr) {
    diagnostics->quotientProduct =
        std::make_shared<const SurfaceQuotientProduct>(*quotientProduct);
  }

  auto geometryConstruction = SourceAttachedGeometryProducer::produce(
      sourceVertices, sourceFaces, *occurrenceComplex, *quotientProduct);
  const auto *geometryProduct =
      std::get_if<SourceAttachedGeometryProduct>(&geometryConstruction);
  if (geometryProduct == nullptr) {
    const auto *geometryError =
        std::get_if<GeometryEmbeddingFailure>(&geometryConstruction);
    if (geometryError == nullptr) {
      result.failure = "GeometryEmbeddingUnknownFailure";
      return result;
    }
    result.failure = geometry_embedding_failure_name(geometryError->code);
    if (geometryError->code ==
            GeometryEmbeddingFailureCode::UncertifiedCrossSheetBinding &&
        !geometryError->site.empty()) {
      result.failure += ":" + geometryError->site;
    }
    if (geometryError->code ==
        GeometryEmbeddingFailureCode::SourceSupportPointMismatch) {
      result.failure += ":support-point";
    } else if (geometryError->code ==
               GeometryEmbeddingFailureCode::MaterializedMeshInvalid) {
      const std::map<std::string, std::string> legacyFailureBySite = {
          {"quad-degenerate", "DegenerateAuthoritativePhaseFrontQuad"},
          {"quad-orientation", "InvertedAuthoritativePhaseFrontQuad"},
          {"quad-duplicate", "DuplicateAuthoritativePhaseFrontQuad"},
          {"edge-collapsed", "CollapsedAuthoritativeMeshEdge"},
          {"edge-incidence", "NonManifoldAuthoritativeMeshEdge"},
          {"boundary-unjustified", "UnjustifiedAuthoritativeMeshBoundary"},
          {"edge-relation", "AuthoritativeMeshEdgeRelationMismatch"},
          {"boundary-vertex", "NonManifoldAuthoritativeBoundaryVertex"},
          {"boundary-open", "OpenAuthoritativeBoundary"},
          {"boundary-loop", "InvalidAuthoritativeBoundaryLoop"},
          {"boundary-degenerate", "DegenerateAuthoritativeBoundaryLoop"},
          {"vertex-unreferenced", "UnreferencedAuthoritativeVertex"},
          {"vertex-fan-disconnected", "DisconnectedAuthoritativeVertexFan"},
          {"vertex-fan", "NonManifoldAuthoritativeVertexFan"},
      };
      const auto legacy = legacyFailureBySite.find(geometryError->site);
      if (legacy != legacyFailureBySite.end()) result.failure = legacy->second;
    }
    return result;
  }
  if (diagnostics != nullptr) {
    diagnostics->sourceAttachedGeometry =
        std::make_shared<const SourceAttachedGeometryProduct>(*geometryProduct);
  }

  auto verificationConstruction = produce_verified_surface_products(
      sourceVertices, sourceFaces, phaseFront, *occurrenceComplex, *quotientProduct,
      *geometryProduct);
  const auto *verifiedProducts =
      std::get_if<VerifiedSurfaceProducts>(&verificationConstruction);
  if (verifiedProducts == nullptr) {
    const auto *verificationReport =
        std::get_if<VerificationReport>(&verificationConstruction);
    result.failure = verificationReport == nullptr
                         ? "VerificationFailed:Unknown:unknown"
                         : verification_failure_message(*verificationReport);
    return result;
  }
  result = project_verified_surface_products(*verifiedProducts);
  if (!result.success) return result;

  const SurfaceOccurrenceComplex &verifiedOccurrences =
      verifiedProducts->occurrences();
  const SurfaceQuotientProduct &verifiedQuotient = verifiedProducts->quotient();
  std::set<authority::TopologyRegionId> consumedTopologyRegions;
  for (const SurfaceOccurrence &occurrence : verifiedOccurrences.occurrences()) {
    consumedTopologyRegions.insert(occurrence.topologyRegion);
  }
  std::set<authority::PeriodicRelationId> consumedPeriodicRelations;
  for (const QuotientRelationCertificate &certificate :
       verifiedQuotient.relation_certificates()) {
    if (certificate.relation.periodicRelation.has_value()) {
      consumedPeriodicRelations.insert(
          certificate.relation.periodicRelation.value());
    }
  }
  result.consumedTopologyRegions = consumedTopologyRegions.size();
  result.consumedInternalIsolationSeams =
      verifiedOccurrences.certificate().validatedIsolationCertificateCount;
  result.consumedPeriodicHolonomies = consumedPeriodicRelations.size();
  result.invalidCell = -1;
  result.invalidEdge = -1;
  result.success = true;
  return result;
}

AuthoritativePhaseFrontMeshResult build_authoritative_phase_front_mesh(
    const Eigen::MatrixXd &sourceVertices,
    const Eigen::MatrixXi &sourceFaces,
    const geometry::SurfacePhaseFrontProduct &phaseFront) {
  return build_authoritative_phase_front_mesh_with_hard_features(
      sourceVertices, sourceFaces, phaseFront, nullptr, nullptr);
}

AuthoritativePhaseFrontMeshResult build_authoritative_phase_front_mesh_with_diagnostics(
    const Eigen::MatrixXd &sourceVertices,
    const Eigen::MatrixXi &sourceFaces,
    const geometry::SurfacePhaseFrontProduct &phaseFront,
    AuthoritativePhaseFrontDiagnostics &diagnostics) {
  return build_authoritative_phase_front_mesh_with_hard_features(
      sourceVertices, sourceFaces, phaseFront, nullptr, &diagnostics);
}

} // namespace directional::pipeline

namespace directional::pipeline {

bool cross_field_transitions_match_source_edges(
    const TriMesh &meshWhole, const fields::CrossFieldResult &crossField) {
  if (crossField.matching.size() != meshWhole.EF.rows() ||
      crossField.effort.size() != meshWhole.EF.rows()) {
    return false;
  }
  std::set<int> seenEdges;
  for (const fields::CrossFieldEdgeTransition &transition :
       crossField.edgeTransitions) {
    if (transition.sourceEdge < 0 ||
        transition.sourceEdge >= meshWhole.EF.rows() ||
        !seenEdges.insert(transition.sourceEdge).second) {
      return false;
    }
    const int edge = transition.sourceEdge;
    if (surface_cell_source_edge_key(
            transition.sourceVertex0, transition.sourceVertex1,
            static_cast<std::size_t>(meshWhole.V.rows())) !=
        surface_cell_source_edge_key(
            meshWhole.EV(edge, 0), meshWhole.EV(edge, 1),
            static_cast<std::size_t>(meshWhole.V.rows()))) {
      return false;
    }
    if (transition.firstFace != meshWhole.EF(edge, 0) ||
        transition.secondFace != meshWhole.EF(edge, 1)) {
      return false;
    }
    if (transition.matching != crossField.matching(edge) ||
        !std::isfinite(transition.effort) ||
        std::abs(transition.effort - crossField.effort(edge)) > 1.0e-12) {
      return false;
    }
  }
  for (int edge = 0; edge < meshWhole.EF.rows(); ++edge) {
    if (meshWhole.EF(edge, 0) >= 0 && meshWhole.EF(edge, 1) >= 0 &&
        seenEdges.count(edge) == 0) {
      return false;
    }
  }
  return true;
}

} // namespace directional::pipeline

namespace directional::pipeline {

SurfaceCellFailureCode validate_surface_cell_cross_field(
    const TriMesh &meshWhole, const fields::CrossFieldResult &crossField,
    const SurfaceCellOptions &options) {
  if (crossField.degree != fields::kCrossFieldDegree ||
      crossField.rawField.rows() != meshWhole.F.rows() ||
      crossField.rawField.cols() != 12 ||
      crossField.primaryDirections.rows() != meshWhole.F.rows() ||
      crossField.secondaryDirections.rows() != meshWhole.F.rows()) {
    return SurfaceCellFailureCode::InvalidFieldDimensions;
  }
  if (options.requireMatching &&
      (!crossField.matchingComputed || crossField.matching.size() == 0 ||
       crossField.effort.size() != crossField.matching.size() ||
       !cross_field_transitions_match_source_edges(meshWhole, crossField))) {
    return SurfaceCellFailureCode::MissingMatching;
  }
  if (options.requireSingularities && !crossField.singularitiesComputed) {
    return SurfaceCellFailureCode::MissingSingularities;
  }
  if (!crossField.confidenceComputed ||
      crossField.confidence.rows() != meshWhole.F.rows()) {
    return SurfaceCellFailureCode::MissingConfidence;
  }
  if (!crossField.uncoveredFacePolicyApplied ||
      crossField.uncoveredFaces.size() > 0) {
    return SurfaceCellFailureCode::UncoveredFaces;
  }
  return SurfaceCellFailureCode::None;
}

} // namespace directional::pipeline

namespace directional::pipeline {

int surface_cell_local_edge_index(const Eigen::MatrixXi &faces,
                                         const int face, const int a,
                                         const int b) {
  if (face < 0 || face >= faces.rows()) {
    return -1;
  }
  for (const auto &[u, v, edge] :
       {std::tuple<int, int, int>{0, 1, 2}, {1, 2, 0}, {2, 0, 1}}) {
    const int fu = faces(face, u);
    const int fv = faces(face, v);
    if ((fu == a && fv == b) || (fu == b && fv == a)) {
      return edge;
    }
  }
  return -1;
}

} // namespace directional::pipeline

namespace directional::pipeline {

geometry::SurfaceCellRailSample make_surface_cell_rail_sample(
    const TriMesh &meshWhole, const int face, const int a, const int b,
    const double t, const double railParameter) {
  geometry::SurfaceCellRailSample sample;
  sample.sourceFace = face;
  sample.sourceEdge = surface_cell_local_edge_index(meshWhole.F, face, a, b);
  sample.parameter = t;
  sample.railParameter = railParameter;
  if (face >= 0 && face < meshWhole.F.rows()) {
    for (int corner = 0; corner < 3; ++corner) {
      if (meshWhole.F(face, corner) == a) {
        sample.barycentric[corner] = 1.0 - t;
      } else if (meshWhole.F(face, corner) == b) {
        sample.barycentric[corner] = t;
      }
    }
    sample.position = sample.barycentric[0] * meshWhole.V.row(meshWhole.F(face, 0)) +
                      sample.barycentric[1] * meshWhole.V.row(meshWhole.F(face, 1)) +
                      sample.barycentric[2] * meshWhole.V.row(meshWhole.F(face, 2));
  }
  return sample;
}

} // namespace directional::pipeline

namespace directional::pipeline {

bool surface_cell_feature_edge_is_rail(
    const geometry::AdaptiveFeatureEdge &edge) {
  return edge.edgeClass == geometry::AdaptiveFeatureClass::Boundary ||
         edge.edgeClass == geometry::AdaptiveFeatureClass::Hard;
}

} // namespace directional::pipeline

namespace directional::pipeline {

SurfaceCellRailBuildResult build_authoritative_surface_cell_rails(
    const TriMesh &meshWhole, const geometry::AdaptiveFeatureMap &featureMap) {
  SurfaceCellRailBuildProduct product;
  SurfaceCellRailBuildFailure failure;
  std::set<int> coveredEdges;
  // Source components belong to the actual face/edge topology, not to
  // mutually agreeing labels in an externally supplied feature map. Use the
  // same shared-edge connectivity and ascending-face component order as the
  // AdaptiveFeatureMapBuilder, independently of all feature-map metadata.
  std::map<std::pair<int, int>, std::vector<int>> sourceFacesByEdge;
  for (int face = 0; face < meshWhole.F.rows(); ++face) {
    for (int corner = 0; corner < 3; ++corner) {
      const int a = meshWhole.F(face, corner);
      const int b = meshWhole.F(face, (corner + 1) % 3);
      sourceFacesByEdge[geometry::AdaptiveFeatureMap::canonical_edge(a, b)]
          .push_back(face);
    }
  }
  std::vector<std::vector<int>> sourceFaceNeighbors(
      static_cast<std::size_t>(meshWhole.F.rows()));
  for (const auto &[key, faces] : sourceFacesByEdge) {
    (void)key;
    for (const int a : faces) {
      for (const int b : faces) {
        if (a != b) sourceFaceNeighbors[static_cast<std::size_t>(a)].push_back(b);
      }
    }
  }
  std::vector<int> sourceFaceComponents(
      static_cast<std::size_t>(meshWhole.F.rows()), -1);
  int sourceComponent = 0;
  for (int seed = 0; seed < meshWhole.F.rows(); ++seed) {
    if (sourceFaceComponents[static_cast<std::size_t>(seed)] != -1) continue;
    std::vector<int> stack{seed};
    sourceFaceComponents[static_cast<std::size_t>(seed)] = sourceComponent;
    while (!stack.empty()) {
      const int current = stack.back();
      stack.pop_back();
      for (const int adjacent : sourceFaceNeighbors[static_cast<std::size_t>(current)]) {
        int &label = sourceFaceComponents[static_cast<std::size_t>(adjacent)];
        if (label != -1) continue;
        label = sourceComponent;
        stack.push_back(adjacent);
      }
    }
    ++sourceComponent;
  }
  // Preserve feature-map ordinals only for diagnostics, never rail identity.
  std::map<authority::HardRailId, std::vector<int>> railFeatureIndices;
  const auto fail_edge = [&](const int edgeIndex) {
    failure.kind = SurfaceCellRailBuildFailureKind::InvalidFeatureEdge;
    failure.failedEdgeIndex = edgeIndex;
    return false;
  };
  std::set<authority::HardRailId> railOwners;
  // The feature-map producer creates one record per canonical source edge.
  // Independently reject alias records before emitting duplicate rail support.
  std::set<std::pair<int, int>> emittedRailSourceEdges;
  const auto allocate_rail_id = [&]() -> std::optional<authority::HardRailId> {
    const std::size_t ownerExtent = railOwners.size() + 1U;
    for (std::size_t candidateIndex = 0; candidateIndex < ownerExtent;
         ++candidateIndex) {
      const auto candidate = authority::HardRailId::from_index(
          static_cast<std::int64_t>(candidateIndex), ownerExtent);
      if (!candidate) return std::nullopt;
      if (railOwners.insert(candidate.value()).second) {
        return candidate.value();
      }
    }
    return std::nullopt;
  };
  const auto append_edge_interval = [&](geometry::SurfaceCellRail &rail,
                                        const geometry::AdaptiveFeatureEdge &edge,
                                        const int edgeIndex, const int a,
                                        const int b, const double t0,
                                        const double t1) {
    if (a < 0 || b < 0 || a >= meshWhole.V.rows() ||
        b >= meshWhole.V.rows() || a == b) {
      return fail_edge(edgeIndex);
    }
    const auto support = sourceFacesByEdge.find(
        geometry::AdaptiveFeatureMap::canonical_edge(a, b));
    std::vector<int> claimedFaces = edge.incidentFaces;
    std::sort(claimedFaces.begin(), claimedFaces.end());
    if (support == sourceFacesByEdge.end() ||
        claimedFaces != support->second || claimedFaces.empty() ||
        // Rail incident-side authority cannot represent three or more faces.
        // Reject nonmanifold user-hard edges rather than dropping a side.
        claimedFaces.size() > 2U ||
        (edge.edgeClass == geometry::AdaptiveFeatureClass::Boundary &&
         claimedFaces.size() != 1U)) {
      return fail_edge(edgeIndex);
    }
    const int face = claimedFaces.front();
    bool hasA = false;
    bool hasB = false;
    for (int corner = 0; corner < 3; ++corner) {
      hasA = hasA || meshWhole.F(face, corner) == a;
      hasB = hasB || meshWhole.F(face, corner) == b;
    }
    if (!hasA || !hasB ||
        edge.component != sourceFaceComponents[static_cast<std::size_t>(face)]) {
      return fail_edge(edgeIndex);
    }
    // A distinct feature record cannot publish the same source-edge rail
    // twice, even when both records carry individually valid source claims.
    if (!emittedRailSourceEdges.insert(
             geometry::AdaptiveFeatureMap::canonical_edge(a, b)).second) {
      return fail_edge(edgeIndex);
    }
    const geometry::SurfaceCellRailSample startSample =
        make_surface_cell_rail_sample(meshWhole, face, a, b, 0.0, t0);
    const geometry::SurfaceCellRailSample endSample =
        make_surface_cell_rail_sample(meshWhole, face, a, b, 1.0, t1);
    if (startSample.sourceEdge < 0 || endSample.sourceEdge < 0) {
      return fail_edge(edgeIndex);
    }
    rail.samples.push_back(startSample);
    rail.samples.push_back(endSample);
    return true;
  };

  struct OrderedCurveEdge {
    int edgeIndex = -1;
    int startVertex = -1;
    int endVertex = -1;
    bool isRail = false;
    geometry::SurfaceCellRailKind kind =
        geometry::SurfaceCellRailKind::Boundary;
  };

  const auto emit_run = [&](const geometry::AdaptiveFeatureCurve &curve,
                            const std::vector<OrderedCurveEdge> &ordered,
                            const std::vector<int> &run,
                            const bool closed) {
    if (run.empty()) {
      return true;
    }
    const auto railId = allocate_rail_id();
    if (!railId) return fail_edge(
        ordered[static_cast<std::size_t>(run.front())].edgeIndex);
    geometry::SurfaceCellRail rail(railId.value());
    rail.kind = ordered[static_cast<std::size_t>(run.front())].kind;
    rail.curveId = curve.id;
    rail.component = curve.component;
    rail.closed = closed;
    rail.sourceVertices.push_back(
        ordered[static_cast<std::size_t>(run.front())].startVertex);
    for (int localIndex = 0; localIndex < static_cast<int>(run.size());
         ++localIndex) {
      const OrderedCurveEdge &entry =
          ordered[static_cast<std::size_t>(run[static_cast<std::size_t>(localIndex)])];
      if (entry.kind != rail.kind || !entry.isRail ||
          rail.sourceVertices.back() != entry.startVertex) {
        return fail_edge(entry.edgeIndex);
      }
      const geometry::AdaptiveFeatureEdge &edge =
          featureMap.edges[static_cast<std::size_t>(entry.edgeIndex)];
      const double t0 = static_cast<double>(localIndex) /
                        static_cast<double>(run.size());
      const double t1 = static_cast<double>(localIndex + 1) /
                        static_cast<double>(run.size());
      if (!append_edge_interval(rail, edge, entry.edgeIndex, entry.startVertex,
                                entry.endVertex, t0, t1)) {
        return false;
      }
      rail.sourceEdges.push_back(surface_cell_source_edge_key(
          entry.startVertex, entry.endVertex,
          static_cast<std::size_t>(meshWhole.V.rows())));
      railFeatureIndices[rail.id].push_back(entry.edgeIndex);
      rail.sourceVertices.push_back(entry.endVertex);
      coveredEdges.insert(entry.edgeIndex);
    }
    if (closed) {
      if (rail.sourceVertices.front() != rail.sourceVertices.back()) {
        return fail_edge(railFeatureIndices.at(rail.id).back());
      }
      rail.sourceVertices.pop_back();
    }
    product.rails.push_back(std::move(rail));
    return true;
  };

  // A produced feature-map curve owns each source feature edge exactly once.
  // A repeated member cannot create another authoritative rail interval.
  std::set<int> curveMemberEdges;
  std::set<int> seenCurveIds;
  for (const geometry::AdaptiveFeatureCurve &curve : featureMap.curves) {
    const int edgeCount = static_cast<int>(curve.edges.size());
    if (edgeCount == 0) {
      continue;
    }
    // Feature-map curves have unique producer IDs. Allowing two disjoint
    // curves to reuse one ID would alias their published rail ownership.
    if (curve.id < 0 || !seenCurveIds.insert(curve.id).second) {
      fail_edge(curve.edges.front());
      return SurfaceCellRailBuildResult::rejected(std::move(failure));
    }
    const bool hasExplicitClosingVertex =
        curve.vertices.size() == static_cast<std::size_t>(edgeCount + 1);
    const bool hasImplicitClosingVertex =
        curve.closed &&
        curve.vertices.size() == static_cast<std::size_t>(edgeCount);
    if (!hasExplicitClosingVertex && !hasImplicitClosingVertex) {
      fail_edge(curve.edges.front());
      return SurfaceCellRailBuildResult::rejected(std::move(failure));
    }
    // The source feature builder derives closure from returning to the first
    // vertex. Check both directions of that claim: mixed hard/soft curves
    // split into open rail runs, so rail-level closure cannot certify it.
    if (hasExplicitClosingVertex &&
        curve.closed != (curve.vertices.size() > 2U &&
                         curve.vertices.front() == curve.vertices.back())) {
      fail_edge(curve.edges.front());
      return SurfaceCellRailBuildResult::rejected(std::move(failure));
    }

    std::vector<OrderedCurveEdge> ordered;
    ordered.reserve(static_cast<std::size_t>(edgeCount));
    for (int index = 0; index < edgeCount; ++index) {
      const int edgeIndex = curve.edges[static_cast<std::size_t>(index)];
      if (edgeIndex < 0 ||
          edgeIndex >= static_cast<int>(featureMap.edges.size())) {
        fail_edge(edgeIndex);
        return SurfaceCellRailBuildResult::rejected(std::move(failure));
      }
      if (!curveMemberEdges.insert(edgeIndex).second) {
        fail_edge(edgeIndex);
        return SurfaceCellRailBuildResult::rejected(std::move(failure));
      }
      const geometry::AdaptiveFeatureEdge &edge =
          featureMap.edges[static_cast<std::size_t>(edgeIndex)];
      const int a = curve.vertices[static_cast<std::size_t>(index)];
      const int b = hasExplicitClosingVertex
                        ? curve.vertices[static_cast<std::size_t>(index + 1)]
                        : curve.vertices[static_cast<std::size_t>(
                              (index + 1) % edgeCount)];
      if (geometry::AdaptiveFeatureMap::canonical_edge(a, b) !=
              geometry::AdaptiveFeatureMap::canonical_edge(
                  edge.vertices.first, edge.vertices.second) ||
          edge.component != curve.component || edge.curve != curve.id) {
        fail_edge(edgeIndex);
        return SurfaceCellRailBuildResult::rejected(std::move(failure));
      }
      // Even a non-rail curve member partitions authoritative rail runs.
      // Its mesh-edge incidence and component therefore must be sourced from
      // the mesh rather than accepted solely from feature-map claims.
      if (!surface_cell_feature_edge_is_rail(edge)) {
        const auto support = sourceFacesByEdge.find(
            geometry::AdaptiveFeatureMap::canonical_edge(a, b));
        std::vector<int> claimedFaces = edge.incidentFaces;
        std::sort(claimedFaces.begin(), claimedFaces.end());
        if (support == sourceFacesByEdge.end() || claimedFaces.empty() ||
            claimedFaces != support->second ||
            edge.component != sourceFaceComponents[
                                  static_cast<std::size_t>(claimedFaces.front())]) {
          fail_edge(edgeIndex);
          return SurfaceCellRailBuildResult::rejected(std::move(failure));
        }
      }
      OrderedCurveEdge entry;
      entry.edgeIndex = edgeIndex;
      entry.startVertex = a;
      entry.endVertex = b;
      entry.isRail = surface_cell_feature_edge_is_rail(edge);
      entry.kind = edge.edgeClass == geometry::AdaptiveFeatureClass::Hard
                       ? geometry::SurfaceCellRailKind::HardFeature
                       : geometry::SurfaceCellRailKind::Boundary;
      ordered.push_back(entry);
    }

    const bool allRail = std::all_of(
        ordered.begin(), ordered.end(),
        [](const OrderedCurveEdge &entry) { return entry.isRail; });
    const bool oneKind = allRail &&
                         std::all_of(ordered.begin() + 1, ordered.end(),
                                     [&](const OrderedCurveEdge &entry) {
                                       return entry.kind == ordered.front().kind;
                                     });
    if (curve.closed && allRail && oneKind) {
      std::vector<int> run(static_cast<std::size_t>(edgeCount));
      std::iota(run.begin(), run.end(), 0);
      if (!emit_run(curve, ordered, run, true)) {
        return SurfaceCellRailBuildResult::rejected(std::move(failure));
      }
      continue;
    }

    int startIndex = 0;
    if (curve.closed) {
      for (int index = 0; index < edgeCount; ++index) {
        const int previous = (index + edgeCount - 1) % edgeCount;
        if (!ordered[static_cast<std::size_t>(index)].isRail ||
            !ordered[static_cast<std::size_t>(previous)].isRail ||
            ordered[static_cast<std::size_t>(index)].kind !=
                ordered[static_cast<std::size_t>(previous)].kind) {
          startIndex = index;
          break;
        }
      }
    }

    int processed = 0;
    int index = startIndex;
    while (processed < edgeCount) {
      const OrderedCurveEdge &entry =
          ordered[static_cast<std::size_t>(index)];
      if (!entry.isRail) {
        index = (index + 1) % edgeCount;
        ++processed;
        continue;
      }
      const geometry::SurfaceCellRailKind kind = entry.kind;
      std::vector<int> run;
      while (processed < edgeCount) {
        const OrderedCurveEdge &candidate =
            ordered[static_cast<std::size_t>(index)];
        if (!candidate.isRail || candidate.kind != kind) {
          break;
        }
        run.push_back(index);
        index = (index + 1) % edgeCount;
        ++processed;
      }
      if (!emit_run(curve, ordered, run, false)) {
        return SurfaceCellRailBuildResult::rejected(std::move(failure));
      }
    }
  }

  for (int edgeIndex = 0;
       edgeIndex < static_cast<int>(featureMap.edges.size()); ++edgeIndex) {
    if (coveredEdges.count(edgeIndex) != 0) {
      continue;
    }
    const geometry::AdaptiveFeatureEdge &edge =
        featureMap.edges[static_cast<std::size_t>(edgeIndex)];
    if (!surface_cell_feature_edge_is_rail(edge)) {
      continue;
    }
    // A curve-owned rail edge cannot be published outside its owning curve.
    // A standalone source rail is valid only when it claims no curve.
    if (edge.curve != -1 &&
        (edge.curve < -1 || curveMemberEdges.count(edgeIndex) == 0)) {
      fail_edge(edgeIndex);
      return SurfaceCellRailBuildResult::rejected(std::move(failure));
    }
    const auto railId = allocate_rail_id();
    if (!railId) {
      fail_edge(edgeIndex);
      return SurfaceCellRailBuildResult::rejected(std::move(failure));
    }
    geometry::SurfaceCellRail rail(railId.value());
    rail.kind = edge.edgeClass == geometry::AdaptiveFeatureClass::Hard
                    ? geometry::SurfaceCellRailKind::HardFeature
                    : geometry::SurfaceCellRailKind::Boundary;
    rail.curveId = edge.curve;
    rail.component = edge.component;
    rail.closed = false;
    rail.sourceVertices = {edge.vertices.first, edge.vertices.second};
    rail.sourceEdges = {surface_cell_source_edge_key(
        edge.vertices.first, edge.vertices.second,
        static_cast<std::size_t>(meshWhole.V.rows()))};
    railFeatureIndices[rail.id] = {edgeIndex};
    if (!append_edge_interval(rail, edge, edgeIndex, edge.vertices.first,
                              edge.vertices.second, 0.0, 1.0)) {
      return SurfaceCellRailBuildResult::rejected(std::move(failure));
    }
    product.rails.push_back(std::move(rail));
  }

  const auto railValidation =
      geometry::surface_cell_tracing_detail::rail_interval_refs(
          product.rails, meshWhole.V, meshWhole.F,
          geometry::surface_cell_tracing_detail::edge_faces(meshWhole.F),
          nullptr, geometry::surface_cell_tracing_detail::
                       RailIntervalAuthorityMode::RequireTypedSource);
  if (railValidation.status !=
      geometry::surface_cell_tracing_detail::RailBuildStatus::Valid) {
    failure.kind = SurfaceCellRailBuildFailureKind::InvalidRailIntervals;
    failure.validationStatus = railValidation.status;
    failure.failedRailId =
        railValidation.railId.has_value()
            ? static_cast<int>(railValidation.railId->index())
            : -1;
    failure.failedIntervalIndex = railValidation.intervalIndex;
    if (railValidation.railId.has_value() &&
        railValidation.intervalIndex >= 0) {
      const auto owner = railFeatureIndices.find(*railValidation.railId);
      if (owner != railFeatureIndices.end() &&
          railValidation.intervalIndex <
              static_cast<int>(owner->second.size())) {
        failure.failedEdgeIndex = owner->second[static_cast<std::size_t>(
            railValidation.intervalIndex)];
      }
    }
    return SurfaceCellRailBuildResult::rejected(std::move(failure));
  }
  return SurfaceCellRailBuildResult::produced(std::move(product));
}

} // namespace directional::pipeline

namespace directional::pipeline {

std::set<authority::SourceEdgeTopologyKey> relief_barrier_edges_from_topology(
    const geometry::ReliefTopologyResult &topology,
    const std::size_t vertexExtent) {
  std::set<authority::SourceEdgeTopologyKey> barriers;
  for (const geometry::ReliefBranch &branch : topology.branches) {
    for (int index = 0; index + 1 < static_cast<int>(branch.vertices.size());
         ++index) {
      barriers.insert(surface_cell_source_edge_key(
          branch.vertices[static_cast<std::size_t>(index)],
          branch.vertices[static_cast<std::size_t>(index + 1)],
          vertexExtent));
    }
  }
  return barriers;
}

} // namespace directional::pipeline

namespace directional::pipeline {

std::uint64_t hash_relief_operational_inputs(
    const geometry::ReliefRootSelectionResult &roots,
    const std::set<authority::SourceEdgeTopologyKey> &barriers) {
  std::uint64_t seed = structural_hash_seed("relief-consumption");
  hash_vector(seed, roots.roots);
  hash_vector(seed, roots.labels);
  hash_matrix(seed, roots.targets);
  hash_combine_u64(seed, barriers.size());
  for (const authority::SourceEdgeTopologyKey &barrier : barriers) {
    hash_combine_u64(seed, barrier.first().index());
    hash_combine_u64(seed, barrier.second().index());
  }
  return seed;
}

} // namespace directional::pipeline

namespace directional::pipeline {

std::set<authority::SourceEdgeTopologyKey> hard_feature_edge_keys_from_rails(
    const std::vector<geometry::SurfaceCellRail> &rails,
    const std::size_t vertexExtent) {
  std::set<authority::SourceEdgeTopologyKey> keys;
  for (const geometry::SurfaceCellRail &rail : rails) {
    if (rail.kind != geometry::SurfaceCellRailKind::HardFeature) {
      continue;
    }
    for (int index = 0; index + 1 < static_cast<int>(rail.sourceVertices.size());
         ++index) {
      keys.insert(surface_cell_source_edge_key(
          rail.sourceVertices[static_cast<std::size_t>(index)],
          rail.sourceVertices[static_cast<std::size_t>(index + 1)],
          vertexExtent));
    }
    if (rail.closed && rail.sourceVertices.size() > 1U &&
        rail.sourceVertices.back() != rail.sourceVertices.front()) {
      keys.insert(surface_cell_source_edge_key(
          rail.sourceVertices.back(), rail.sourceVertices.front(),
          vertexExtent));
    }
  }
  return keys;
}

std::optional<HardRailSourceProvenance> hard_rail_source_provenance_from_rails(
    const std::vector<geometry::SurfaceCellRail> &rails,
    const std::size_t vertexExtent) {
  HardRailSourceProvenance result;
  for (const geometry::SurfaceCellRail &rail : rails) {
    if (rail.kind != geometry::SurfaceCellRailKind::HardFeature) continue;
    if (rail.sourceVertices.size() < 2U || rail.component < 0) {
      return std::nullopt;
    }
    if (rail.closed) {
      geometry::SurfaceHardRailClosedChain chain;
      chain.component = rail.component;
      for (const int vertex : rail.sourceVertices) {
        const auto id = authority::SourceVertexId::from_index(vertex, vertexExtent);
        if (!id) return std::nullopt;
        chain.vertices.push_back(id.value());
      }
      // Some producers explicitly repeat the first vertex to close the loop.
      if (chain.vertices.size() > 1U &&
          chain.vertices.front() == chain.vertices.back()) chain.vertices.pop_back();
      if (!result.closedChains.emplace(rail.id, std::move(chain)).second)
        return std::nullopt;
      continue;
    }
    const auto first = authority::SourceVertexId::from_index(
        rail.sourceVertices.front(), vertexExtent);
    const auto last = authority::SourceVertexId::from_index(
        rail.sourceVertices.back(), vertexExtent);
    if (!first || !last || first.value() == last.value() ||
        !result.terminalContacts.emplace(
            rail.id, geometry::SurfaceHardRailTerminalContact{
                         rail.component, {first.value(), last.value()}}).second) {
      return std::nullopt;
    }
    geometry::SurfaceHardRailOpenChain chain;
    chain.component = rail.component;
    for (const int vertex : rail.sourceVertices) {
      const auto id = authority::SourceVertexId::from_index(vertex, vertexExtent);
      if (!id) return std::nullopt;
      chain.vertices.push_back(id.value());
    }
    if (!result.openChains.emplace(rail.id, std::move(chain)).second)
      return std::nullopt;
  }
  return result;
}

bool project_surface_cell_vertex_chart_authority(
    const std::vector<geometry::PureQuadVertexLineage> &lineages,
    const int outputVertexCount, const std::size_t railCount,
    std::vector<validation::SourceVertexChartAuthority> &projected) {
  if (outputVertexCount < 0 ||
      lineages.size() != static_cast<std::size_t>(outputVertexCount)) {
    projected.clear();
    return false;
  }
  projected.assign(static_cast<std::size_t>(outputVertexCount), {});
  bool valid = true;
  for (const geometry::PureQuadVertexLineage &lineage : lineages) {
    if (!valid || lineage.outputVertex < 0 ||
        lineage.outputVertex >= outputVertexCount) {
      valid = false;
      break;
    }
    validation::SourceVertexChartAuthority &authority =
        projected[static_cast<std::size_t>(lineage.outputVertex)];
    if (authority.retained) {
      valid = false;
      break;
    }
    authority.retained = true;
    authority.sourceCharts = lineage.sourceCharts;
    std::sort(authority.sourceCharts.begin(), authority.sourceCharts.end());
    authority.sourceCharts.erase(
        std::unique(authority.sourceCharts.begin(), authority.sourceCharts.end()),
        authority.sourceCharts.end());
    if (authority.sourceCharts.empty()) {
      valid = false;
      break;
    }
    for (const geometry::PureQuadEquivalenceProvenance &equivalence :
         lineage.equivalences) {
      if (equivalence.kind != geometry::PureQuadEquivalenceKind::HardRail) {
        continue;
      }
      if (!equivalence.railId.has_value() ||
          equivalence.railId->index() >= railCount) {
        valid = false;
        break;
      }
      validation::SourceHardRailChartEquivalence entry;
      entry.firstFrontEdge = equivalence.firstFrontEdge;
      entry.secondFrontEdge = equivalence.secondFrontEdge;
      entry.rail = equivalence.railId.value();
      entry.route = equivalence.route;
      authority.hardRailEquivalences.push_back(std::move(entry));
    }
    if (!valid) break;
    std::sort(authority.hardRailEquivalences.begin(),
              authority.hardRailEquivalences.end());
    authority.hardRailEquivalences.erase(
        std::unique(authority.hardRailEquivalences.begin(),
                    authority.hardRailEquivalences.end()),
        authority.hardRailEquivalences.end());
  }
  if (!valid ||
      std::any_of(projected.begin(), projected.end(), [](const auto &authority) {
        return !authority.retained || authority.sourceCharts.empty();
      })) {
    for (auto &authority : projected) authority.retained = false;
    return false;
  }
  return true;
}

bool project_materialized_hard_feature_rails_from_lineage(
    const std::vector<geometry::SurfaceCellRail> &rails,
    const Eigen::MatrixXi &outputQuads,
    const std::vector<geometry::PureQuadVertexLineage> &lineages,
    geometry::SurfaceOptimizationConstraints &constraints) {
  std::map<authority::HardRailId, const geometry::SurfaceCellRail *> hardRails;
  for (const geometry::SurfaceCellRail &rail : rails) {
    if (rail.kind != geometry::SurfaceCellRailKind::HardFeature) continue;
    if (!hardRails.emplace(rail.id, &rail).second) return false;
  }
  constraints.requiredFeatureRailCount = hardRails.size();
  constraints.authoritativeFeatureRails.clear();
  constraints.missingFeatureRailIds.clear();
  if (hardRails.empty()) return true;

  if (outputQuads.rows() <= 0 || outputQuads.cols() < 2) return false;
  std::set<std::pair<int, int>> outputEdges;
  for (int face = 0; face < outputQuads.rows(); ++face) {
    for (int corner = 0; corner < outputQuads.cols(); ++corner) {
      const int first = outputQuads(face, corner);
      const int second = outputQuads(face, (corner + 1) % outputQuads.cols());
      if (first < 0 || second < 0 || first == second) return false;
      outputEdges.insert(std::minmax(first, second));
    }
  }

  using SegmentKey = std::tuple<authority::HardRailId, int, int>;
  std::map<SegmentKey, std::set<int>> verticesBySegment;
  for (const geometry::PureQuadVertexLineage &lineage : lineages) {
    if (lineage.outputVertex < 0 ||
        static_cast<std::size_t>(lineage.outputVertex) >= lineages.size()) {
      return false;
    }
    for (const geometry::PureQuadEquivalenceProvenance &equivalence :
         lineage.equivalences) {
      if (equivalence.kind != geometry::PureQuadEquivalenceKind::HardRail) {
        continue;
      }
      if (!equivalence.railId.has_value() || equivalence.firstFrontEdge < 0 ||
          equivalence.secondFrontEdge < 0 ||
          equivalence.firstFrontEdge == equivalence.secondFrontEdge ||
          hardRails.count(equivalence.railId.value()) == 0U) {
        return false;
      }
      const auto frontEdges = std::minmax(equivalence.firstFrontEdge,
                                          equivalence.secondFrontEdge);
      verticesBySegment[{equivalence.railId.value(), frontEdges.first,
                         frontEdges.second}]
          .insert(lineage.outputVertex);
    }
  }

  std::map<authority::HardRailId, std::set<std::pair<int, int>>>
      segmentsByRail;
  std::set<authority::HardRailId> invalidRails;
  for (const auto &[key, vertices] : verticesBySegment) {
    const authority::HardRailId rail = std::get<0>(key);
    if (vertices.size() != 2U) {
      invalidRails.insert(rail);
      continue;
    }
    const auto first = vertices.begin();
    auto second = first;
    ++second;
    const int a = *first;
    const int b = *second;
    const auto edge = std::minmax(a, b);
    if (outputEdges.count(edge) == 0U) {
      invalidRails.insert(rail);
      continue;
    }
    segmentsByRail[rail].insert(edge);
  }

  const auto append_sequence = [&](const geometry::SurfaceCellRail &rail,
                                   const std::set<std::pair<int, int>> &segments,
                                   std::vector<int> &sequence) {
    std::map<int, std::set<int>> adjacency;
    for (const auto &[first, second] : segments) {
      adjacency[first].insert(second);
      adjacency[second].insert(first);
    }
    if (adjacency.empty() || std::any_of(
                                 adjacency.begin(), adjacency.end(),
                                 [](const auto &entry) {
                                   return entry.second.empty() ||
                                          entry.second.size() > 2U;
                                 })) {
      return false;
    }

    int start = -1;
    if (rail.closed) {
      if (adjacency.size() < 3U ||
          std::any_of(adjacency.begin(), adjacency.end(),
                      [](const auto &entry) {
                        return entry.second.size() != 2U;
                      })) {
        return false;
      }
      start = adjacency.begin()->first;
    } else {
      std::vector<int> endpoints;
      for (const auto &[vertex, neighbors] : adjacency) {
        if (neighbors.size() == 1U) endpoints.push_back(vertex);
      }
      if (endpoints.size() != 2U) return false;
      start = std::min(endpoints[0], endpoints[1]);
    }

    std::set<std::pair<int, int>> traversed;
    int previous = -1;
    int current = start;
    while (true) {
      sequence.push_back(current);
      int next = -1;
      for (const int neighbor : adjacency.at(current)) {
        const auto edge = std::minmax(current, neighbor);
        if (traversed.count(edge) == 0U && neighbor != previous) {
          next = neighbor;
          break;
        }
      }
      if (next < 0) {
        for (const int neighbor : adjacency.at(current)) {
          const auto edge = std::minmax(current, neighbor);
          if (traversed.count(edge) == 0U) {
            next = neighbor;
            break;
          }
        }
      }
      if (next < 0) break;
      traversed.insert(std::minmax(current, next));
      previous = current;
      current = next;
      if (rail.closed && current == start) {
        sequence.push_back(start);
        break;
      }
      if (sequence.size() > adjacency.size()) return false;
    }
    return traversed.size() == segments.size() &&
           ((!rail.closed && sequence.size() == adjacency.size()) ||
            (rail.closed && sequence.size() == adjacency.size() + 1U));
  };

  std::set<authority::HardRailId> missing;
  for (const auto &[railId, rail] : hardRails) {
    const auto found = segmentsByRail.find(railId);
    std::vector<int> sequence;
    if (invalidRails.count(railId) != 0U || found == segmentsByRail.end() ||
        !append_sequence(*rail, found->second, sequence)) {
      missing.insert(railId);
      continue;
    }
    constraints.authoritativeFeatureRails.push_back(std::move(sequence));
  }
  constraints.missingFeatureRailIds.clear();
  for (const authority::HardRailId railId : missing) {
    constraints.missingFeatureRailIds.push_back(railId);
  }
  return true;
}

bool has_materialized_phase_front_lineage(
    const std::vector<geometry::PureQuadVertexLineage> &lineages) {
  return !lineages.empty() &&
         std::all_of(lineages.begin(), lineages.end(), [](const auto &lineage) {
           return lineage.quotientClass.has_value() &&
                  !lineage.sourceOccurrences.empty();
         });
}

bool same_surface_cell_rail_authority(
    const std::vector<geometry::SurfaceCellRail> &first,
    const std::vector<geometry::SurfaceCellRail> &second) {
  if (first.size() != second.size()) return false;
  for (std::size_t railIndex = 0; railIndex < first.size(); ++railIndex) {
    const geometry::SurfaceCellRail &a = first[railIndex];
    const geometry::SurfaceCellRail &b = second[railIndex];
    if (a.id != b.id || a.kind != b.kind || a.curveId != b.curveId ||
        a.component != b.component || a.closed != b.closed ||
        a.sourceVertices != b.sourceVertices || a.sourceEdges != b.sourceEdges ||
        a.samples.size() != b.samples.size()) {
      return false;
    }
    for (std::size_t sampleIndex = 0; sampleIndex < a.samples.size();
         ++sampleIndex) {
      const geometry::SurfaceCellRailSample &x = a.samples[sampleIndex];
      const geometry::SurfaceCellRailSample &y = b.samples[sampleIndex];
      if (x.sourceFace != y.sourceFace || x.sourceEdge != y.sourceEdge ||
          x.parameter != y.parameter || x.railParameter != y.railParameter ||
          !(x.barycentric.array() == y.barycentric.array()).all() ||
          !(x.position.array() == y.position.array()).all()) {
        return false;
      }
    }
  }
  return true;
}

} // namespace directional::pipeline

namespace directional::pipeline {

void fill_surface_cell_rail_constraints(
    const std::vector<geometry::SurfaceCellRail> &rails,
    const Eigen::MatrixXd &outputVertices,
    const std::vector<geometry::SurfacePoint> &outputProvenance,
    geometry::SurfaceOptimizationConstraints &constraints) {
  geometry::fill_surface_optimization_rail_constraints(
      rails, outputVertices, outputProvenance, constraints);
}

} // namespace directional::pipeline

namespace directional::pipeline {

void fill_surface_cell_rail_constraints(
    const std::vector<geometry::SurfaceCellRail> &rails,
    geometry::SurfaceOptimizationConstraints &constraints) {
  constraints.featureCurveIntervals.clear();
  constraints.featureVertices.clear();
  constraints.orderedFeatureVertices.clear();
  constraints.authoritativeBoundaryEdges.clear();
  constraints.authoritativeBoundaryLoop.clear();
  constraints.authoritativeBoundaryLoops.clear();
  constraints.authoritativeFeatureRails.clear();
  constraints.requiredFeatureRailCount = 0;
  constraints.missingFeatureRailIds.clear();
  constraints.featureRailAuthorityProvided = true;
  constraints.featureCurveIds.resize(0);
  constraints.featureRailIds.resize(0);
  constraints.featureIntervalIds.resize(0);
  constraints.featureParameters.resize(0);

  for (const geometry::SurfaceCellRail &rail : rails) {
    if (rail.kind != geometry::SurfaceCellRailKind::Boundary) {
      continue;
    }
    for (int index = 0;
         index + 1 < static_cast<int>(rail.sourceVertices.size()); ++index) {
      const int a = rail.sourceVertices[static_cast<std::size_t>(index)];
      const int b = rail.sourceVertices[static_cast<std::size_t>(index + 1)];
      constraints.authoritativeBoundaryEdges.insert(
          {std::min(a, b), std::max(a, b)});
    }
    if (rail.closed && rail.sourceVertices.size() > 1U) {
      if (rail.sourceVertices.back() != rail.sourceVertices.front()) {
        constraints.authoritativeBoundaryEdges.insert(
            {std::min(rail.sourceVertices.back(), rail.sourceVertices.front()),
             std::max(rail.sourceVertices.back(), rail.sourceVertices.front())});
      }
      if (constraints.authoritativeBoundaryLoop.empty()) {
        constraints.authoritativeBoundaryLoop = rail.sourceVertices;
        if (constraints.authoritativeBoundaryLoop.size() > 1U &&
            constraints.authoritativeBoundaryLoop.front() ==
                constraints.authoritativeBoundaryLoop.back()) {
          constraints.authoritativeBoundaryLoop.pop_back();
        }
      }
    }
  }
}

} // namespace directional::pipeline

namespace directional::pipeline {

std::uint64_t hash_surface_cell_rails(
    const std::vector<geometry::SurfaceCellRail> &rails) {
  std::uint64_t seed = structural_hash_seed("rails");
  hash_combine_u64(seed, rails.size());
  for (const geometry::SurfaceCellRail &rail : rails) {
    hash_semantic_id(seed, rail.id);
    hash_combine_i64(seed, static_cast<int>(rail.kind));
    hash_combine_i64(seed, rail.curveId);
    hash_combine_i64(seed, rail.component);
    hash_combine_i64(seed, rail.closed ? 1 : 0);
    hash_vector(seed, rail.sourceVertices);
    hash_combine_u64(seed, rail.sourceEdges.size());
    for (const authority::SourceEdgeTopologyKey &edge : rail.sourceEdges) {
      hash_combine_i64(seed, edge.first().index());
      hash_combine_i64(seed, edge.second().index());
    }
    hash_combine_u64(seed, rail.samples.size());
    for (const geometry::SurfaceCellRailSample &sample : rail.samples) {
      hash_combine_i64(seed, sample.sourceFace);
      hash_combine_i64(seed, sample.sourceEdge);
      hash_combine_double(seed, sample.parameter);
      hash_combine_double(seed, sample.railParameter);
      hash_row_vector(seed, sample.barycentric);
      hash_row_vector(seed, sample.position);
    }
  }
  return seed;
}

} // namespace directional::pipeline

namespace directional::pipeline {

void record_surface_cell_context_product(
    SurfaceCellPipelineContext &context, const std::string &name,
    const SurfaceCellObjectIdentity &identity, const bool available,
    const std::optional<std::uint64_t> semanticDigest) {
  SurfaceCellContextProductDebug product;
  product.name = name;
  product.type = identity.type;
  product.structuralHash = identity.structuralHash;
  product.elementCount = identity.elementCount;
  product.available = available;
  product.semanticDigest = semanticDigest;
  context.debugProducts.push_back(product);
}

} // namespace directional::pipeline

namespace directional::pipeline {

namespace {

void record_face_degree_histogram_impl(
    directional::RemeshDiagnostics &diagnostics,
    const Eigen::VectorXi &degrees) {
  diagnostics.faceDegreeHistogram.clear();
  for (Eigen::Index face = 0; face < degrees.size(); ++face) {
    const int degree = degrees(face);
    if (degree < 0) {
      continue;
    }
    const std::size_t index = static_cast<std::size_t>(degree);
    if (diagnostics.faceDegreeHistogram.size() <= index) {
      diagnostics.faceDegreeHistogram.resize(index + 1U, 0U);
    }
    ++diagnostics.faceDegreeHistogram[index];
  }
}

void record_face_degree_histogram(RemeshResultBuilder &result) {
  record_face_degree_histogram_impl(result.diagnostics, result.degrees);
}

} // namespace

void record_face_degree_histogram(RemeshResult &result) {
  if (!result.is_produced()) {
    result.diagnostics.faceDegreeHistogram.clear();
    return;
  }
  record_face_degree_histogram_impl(result.diagnostics, result.product().degrees);
}

} // namespace directional::pipeline

namespace directional::pipeline {

std::size_t surface_cell_validation_failure_count(
    const geometry::SurfaceFinalValidationReport &validation) {
  if (validation.accepted) {
    return 0U;
  }

  auto nonnegative = [](const int value) -> std::size_t {
    return value > 0 ? static_cast<std::size_t>(value) : 0U;
  };

  std::size_t failures = 0U;
  failures += nonnegative(validation.tJunctions);
  failures += nonnegative(validation.nonManifold);
  failures += nonnegative(validation.degenerate);
  failures += nonnegative(validation.inverted);
  failures += nonnegative(validation.selfIntersecting);
  failures += nonnegative(validation.nonConvex);
  failures += nonnegative(validation.boundaryValenceMismatchCount);
  failures += nonnegative(validation.requiredSingularityValenceMismatchCount);
  failures += nonnegative(validation.connectedComponentMismatchCount);
  failures += nonnegative(validation.eulerCharacteristicMismatchCount);
  failures += nonnegative(validation.boundaryCycleMismatchCount);
  failures += nonnegative(validation.featureRailMismatchCount);
  failures += nonnegative(validation.provenanceFailureCount);
  failures += nonnegative(validation.localSheetMismatchCount);
  failures += nonnegative(validation.duplicateFaceCount);
  failures += nonnegative(validation.bowTieVertexCount);

  failures += validation.softMisses.size();
  failures += validation.topologyHashFixed ? 0U : 1U;
  failures += validation.featureParametersOrdered ? 0U : 1U;
  failures += validation.projectionStayedOnComponents ? 0U : 1U;
  if (validation.authoritativeBoundaryUsed &&
      !validation.orderedBoundaryCyclesPassed &&
      validation.boundaryCycleMismatchCount <= 0) {
    failures += 1U;
  }
  if (validation.authoritativeFeatureRailsUsed &&
      !validation.authoritativeFeatureRailsPassed &&
      validation.featureRailMismatchCount <= 0) {
    failures += 1U;
  }
  if (validation.provenanceValidationUsed &&
      !validation.localSheetCompatibilityPassed &&
      validation.localSheetMismatchCount <= 0) {
    failures += 1U;
  }

  if (!validation.accepted && failures == 0U) {
    failures = 1U;
  }
  return failures;
}

} // namespace directional::pipeline

namespace directional::pipeline {

std::uint64_t hash_surface_cell_validation(
    const geometry::SurfaceFinalValidationReport &validation) {
  std::uint64_t seed = structural_hash_seed("validation");
  hash_combine_i64(seed, validation.accepted ? 1 : 0);
  hash_combine_u64(seed, surface_cell_validation_failure_count(validation));
  hash_combine_i64(seed, validation.tJunctions);
  hash_combine_i64(seed, validation.nonManifold);
  hash_combine_i64(seed, validation.degenerate);
  hash_combine_i64(seed, validation.inverted);
  hash_combine_i64(seed, validation.selfIntersecting);
  hash_combine_i64(seed, validation.nonConvex);
  hash_combine_i64(seed, validation.connectedComponentMismatchCount);
  hash_combine_i64(seed, validation.eulerCharacteristicMismatchCount);
  hash_combine_i64(seed, validation.boundaryCycleMismatchCount);
  hash_combine_i64(seed, validation.featureRailMismatchCount);
  hash_combine_i64(seed, validation.provenanceFailureCount);
  hash_combine_i64(seed, validation.localSheetMismatchCount);
  hash_combine_i64(seed, validation.duplicateFaceCount);
  hash_combine_i64(seed, validation.bowTieVertexCount);
  hash_combine_i64(seed, validation.topologyHashFixed ? 1 : 0);
  hash_combine_i64(seed, validation.featureParametersOrdered ? 1 : 0);
  hash_combine_i64(seed, validation.projectionStayedOnComponents ? 1 : 0);
  hash_combine_i64(seed, validation.orderedBoundaryCyclesPassed ? 1 : 0);
  hash_combine_i64(seed, validation.authoritativeFeatureRailsPassed ? 1 : 0);
  hash_combine_i64(seed, validation.localSheetCompatibilityPassed ? 1 : 0);
  hash_combine_double(seed, validation.surfaceP95);
  hash_combine_double(seed, validation.surfaceMax);
  hash_combine_double(seed, validation.fieldMedianDegrees);
  hash_combine_double(seed, validation.fieldP95Degrees);
  hash_combine_double(seed, validation.scaledJacobianMin);
  return seed;
}

} // namespace directional::pipeline

namespace directional::pipeline {

void clear_unavailable_surface_cell_counts(
    directional::RemeshDiagnostics &diagnostics) {
  if (!diagnostics.surfaceCellValidationFailureCountAvailable) {
    diagnostics.surfaceCellValidationFailures = 0U;
  }
  if (!diagnostics.surfaceCellProvenanceVertexCountAvailable) {
    diagnostics.surfaceCellProvenanceVertexCount = 0U;
  }
  if (!diagnostics.surfaceCellFeatureCountAvailable) {
    diagnostics.surfaceCellFeatureCount = 0U;
  }
  if (!diagnostics.surfaceCellMetricSampleCountAvailable) {
    diagnostics.surfaceCellMetricSampleCount = 0U;
  }
  if (!diagnostics.surfaceCellReliefCountAvailable) {
    diagnostics.surfaceCellReliefPatchCount = 0U;
  }
  if (!diagnostics.surfaceCellTraceCountAvailable) {
    diagnostics.surfaceCellTraceSegmentCount = 0U;
  }
  if (!diagnostics.surfaceCellArrangementCountAvailable) {
    diagnostics.surfaceCellArrangementCellCount = 0U;
  }
  if (!diagnostics.surfaceCellSimplifiedCountAvailable) {
    diagnostics.surfaceCellSimplifiedCellCount = 0U;
  }
  if (!diagnostics.surfaceCellCompletedQuadCountAvailable) {
    diagnostics.surfaceCellCompletedQuadCount = 0U;
  }
  if (!diagnostics.surfaceCellCompletionOwnershipRepairAttemptsAvailable) {
    diagnostics.surfaceCellCompletionOwnershipRepairAttempts = 0U;
  }
  if (!diagnostics.surfaceCellCompletionOwnershipStructuralLedgerAvailable) {
    diagnostics.surfaceCellCompletionOwnershipStructuralRepairAttempts = 0U;
    diagnostics.surfaceCellCompletionOwnershipInsertedBoundaryVertices = 0U;
    diagnostics.surfaceCellCompletionOwnershipStructuralCandidateBudget = 0U;
    diagnostics.surfaceCellCompletionOwnershipStructuralCandidatesConsumed = 0U;
    diagnostics.surfaceCellCompletionOwnershipVisitedStateCount = 0U;
    diagnostics.surfaceCellCompletionOwnershipFullRecomputationPasses = 0U;
    diagnostics.surfaceCellCompletionOwnershipIncrementalRecomputationPasses = 0U;
    diagnostics.surfaceCellCompletionOwnershipCurrentLiveCandidateComplexes = 0U;
    diagnostics.surfaceCellCompletionOwnershipPeakLiveCandidateComplexes = 0U;
    diagnostics.surfaceCellCompletionOwnershipLastCandidateHalfedge = -1;
    diagnostics.surfaceCellCompletionOwnershipLastAffectedPatches.clear();
    diagnostics.surfaceCellCompletionOwnershipStructuralExhaustionReason =
        "none";
  }
  if (!diagnostics.surfaceCellOptimizationIterationCountAvailable) {
    diagnostics.surfaceCellOptimizationIterationCount = 0U;
  }
}

} // namespace directional::pipeline

namespace directional::pipeline {

void copy_surface_cell_stage_diagnostics(
    const directional::RemeshDiagnostics &source,
    directional::RemeshDiagnostics &target) {
  target.surfaceCellFeatureSeconds = source.surfaceCellFeatureSeconds;
  target.surfaceCellMetricSeconds = source.surfaceCellMetricSeconds;
  target.surfaceCellReliefSeconds = source.surfaceCellReliefSeconds;
  target.surfaceCellTracingSeconds = source.surfaceCellTracingSeconds;
  target.surfaceCellArrangementSeconds = source.surfaceCellArrangementSeconds;
  target.surfaceCellSimplificationSeconds =
      source.surfaceCellSimplificationSeconds;
  target.surfaceCellCompletionSeconds = source.surfaceCellCompletionSeconds;
  target.surfaceCellOptimizationSeconds = source.surfaceCellOptimizationSeconds;
  target.surfaceCellValidationSeconds = source.surfaceCellValidationSeconds;

  target.surfaceCellValidationFailures = source.surfaceCellValidationFailures;
  target.surfaceCellProvenanceVertexCount =
      source.surfaceCellProvenanceVertexCount;
  target.surfaceCellFeatureCount = source.surfaceCellFeatureCount;
  target.surfaceCellMetricSampleCount = source.surfaceCellMetricSampleCount;
  target.surfaceCellReliefPatchCount = source.surfaceCellReliefPatchCount;
  target.surfaceCellTraceSegmentCount = source.surfaceCellTraceSegmentCount;
  target.surfaceCellArrangementCellCount =
      source.surfaceCellArrangementCellCount;
  target.surfaceCellSimplifiedCellCount =
      source.surfaceCellSimplifiedCellCount;
  target.surfaceCellCompletedQuadCount = source.surfaceCellCompletedQuadCount;
  target.surfaceCellCompletionOwnershipRepairAttempts =
      source.surfaceCellCompletionOwnershipRepairAttempts;
  target.surfaceCellCompletionOwnershipStructuralRepairAttempts =
      source.surfaceCellCompletionOwnershipStructuralRepairAttempts;
  target.surfaceCellCompletionOwnershipInsertedBoundaryVertices =
      source.surfaceCellCompletionOwnershipInsertedBoundaryVertices;
  target.surfaceCellCompletionOwnershipStructuralCandidateBudget =
      source.surfaceCellCompletionOwnershipStructuralCandidateBudget;
  target.surfaceCellCompletionOwnershipStructuralCandidatesConsumed =
      source.surfaceCellCompletionOwnershipStructuralCandidatesConsumed;
  target.surfaceCellCompletionOwnershipVisitedStateCount =
      source.surfaceCellCompletionOwnershipVisitedStateCount;
  target.surfaceCellCompletionOwnershipFullRecomputationPasses =
      source.surfaceCellCompletionOwnershipFullRecomputationPasses;
  target.surfaceCellCompletionOwnershipIncrementalRecomputationPasses =
      source.surfaceCellCompletionOwnershipIncrementalRecomputationPasses;
  target.surfaceCellCompletionOwnershipCurrentLiveCandidateComplexes =
      source.surfaceCellCompletionOwnershipCurrentLiveCandidateComplexes;
  target.surfaceCellCompletionOwnershipPeakLiveCandidateComplexes =
      source.surfaceCellCompletionOwnershipPeakLiveCandidateComplexes;
  target.surfaceCellCompletionOwnershipLastCandidateHalfedge =
      source.surfaceCellCompletionOwnershipLastCandidateHalfedge;
  target.surfaceCellCompletionOwnershipLastAffectedPatches =
      source.surfaceCellCompletionOwnershipLastAffectedPatches;
  target.surfaceCellCompletionOwnershipStructuralExhaustionReason =
      source.surfaceCellCompletionOwnershipStructuralExhaustionReason;
  target.surfaceCellTracingLogicalPayloadBytes =
      source.surfaceCellTracingLogicalPayloadBytes;
  target.surfaceCellTracingRetainedCapacityBytes =
      source.surfaceCellTracingRetainedCapacityBytes;
  target.surfaceCellFlowRepLogicalPayloadBytes =
      source.surfaceCellFlowRepLogicalPayloadBytes;
  target.surfaceCellFlowRepRetainedCapacityBytes =
      source.surfaceCellFlowRepRetainedCapacityBytes;
  target.surfaceCellArrangementLogicalPayloadBytes =
      source.surfaceCellArrangementLogicalPayloadBytes;
  target.surfaceCellArrangementRetainedCapacityBytes =
      source.surfaceCellArrangementRetainedCapacityBytes;
  target.surfaceCellSimplificationLogicalPayloadBytes =
      source.surfaceCellSimplificationLogicalPayloadBytes;
  target.surfaceCellSimplificationRetainedCapacityBytes =
      source.surfaceCellSimplificationRetainedCapacityBytes;
  target.surfaceCellCompletionLogicalPayloadBytes =
      source.surfaceCellCompletionLogicalPayloadBytes;
  target.surfaceCellCompletionRetainedCapacityBytes =
      source.surfaceCellCompletionRetainedCapacityBytes;
  target.surfaceCellEstimatedPeakSimultaneousOwnedBytes =
      source.surfaceCellEstimatedPeakSimultaneousOwnedBytes;
  target.surfaceCellMemoryOwnershipTimeline =
      source.surfaceCellMemoryOwnershipTimeline;
  target.surfaceCellCompletionParityScopeFailureAvailable =
      source.surfaceCellCompletionParityScopeFailureAvailable;
  target.surfaceCellCompletionParityOriginalCell =
      source.surfaceCellCompletionParityOriginalCell;
  target.surfaceCellCompletionParityReplacementCell =
      source.surfaceCellCompletionParityReplacementCell;
  target.surfaceCellCompletionParityHalfedge =
      source.surfaceCellCompletionParityHalfedge;
  target.surfaceCellCompletionParityTwin =
      source.surfaceCellCompletionParityTwin;
  target.surfaceCellCompletionParitySelectedComponent =
      source.surfaceCellCompletionParitySelectedComponent;
  target.surfaceCellCompletionParitySelectedSheet =
      source.surfaceCellCompletionParitySelectedSheet;
  target.surfaceCellCompletionParityAvailableComponents =
      source.surfaceCellCompletionParityAvailableComponents;
  target.surfaceCellCompletionParityAvailableSheets =
      source.surfaceCellCompletionParityAvailableSheets;
  target.surfaceCellCompletionParityMutationPhase =
      source.surfaceCellCompletionParityMutationPhase;
  target.surfaceCellAuthoritativeProducerDisposition =
      source.surfaceCellAuthoritativeProducerDisposition;
  target.surfaceCellTopologyRegionCount = source.surfaceCellTopologyRegionCount;
  target.surfaceCellInternalIsolationSeamCount =
      source.surfaceCellInternalIsolationSeamCount;
  target.surfaceCellTopologyRegionHashes = source.surfaceCellTopologyRegionHashes;
  target.surfaceCellTopologyRegionEulerCharacteristics =
      source.surfaceCellTopologyRegionEulerCharacteristics;
  target.surfaceCellTopologyRegionBoundaryLoopCounts =
      source.surfaceCellTopologyRegionBoundaryLoopCounts;
  target.surfaceCellTopologyRegionIsolationSheetCounts =
      source.surfaceCellTopologyRegionIsolationSheetCounts;
  target.surfaceCellBoundedDiskBoundaryPhaseCount =
      source.surfaceCellBoundedDiskBoundaryPhaseCount;
  target.surfaceCellBoundedDiskBoundaryRunCount =
      source.surfaceCellBoundedDiskBoundaryRunCount;
  target.surfaceCellPolygonalBoundedDiskBoundaryPhaseCount =
      source.surfaceCellPolygonalBoundedDiskBoundaryPhaseCount;
  target.surfaceCellBoundedDiskConstructedChartCount =
      source.surfaceCellBoundedDiskConstructedChartCount;
  target.surfaceCellBoundedDiskBoundaryPhaseHashes =
      source.surfaceCellBoundedDiskBoundaryPhaseHashes;
  target.surfaceCellPeriodicHolonomies = source.surfaceCellPeriodicHolonomies;
  target.surfaceCellPeriodicHolonomyAvailable =
      source.surfaceCellPeriodicHolonomyAvailable;
  target.surfaceCellPeriodicHolonomyQuarterTurnRotation =
      source.surfaceCellPeriodicHolonomyQuarterTurnRotation;
  target.surfaceCellPeriodicHolonomyTranslationU =
      source.surfaceCellPeriodicHolonomyTranslationU;
  target.surfaceCellPeriodicHolonomyTranslationV =
      source.surfaceCellPeriodicHolonomyTranslationV;
  target.surfaceCellPeriodicHolonomyRouteEdgeCount =
      source.surfaceCellPeriodicHolonomyRouteEdgeCount;
  target.surfaceCellPeriodicCutEdgeCount =
      source.surfaceCellPeriodicCutEdgeCount;
  target.surfaceCellFirstInvalidProducerStage =
      source.surfaceCellFirstInvalidProducerStage;
  target.surfaceCellFirstInvalidProducerReason =
      source.surfaceCellFirstInvalidProducerReason;
  target.surfaceCellFirstInvalidProducerValidationIssue =
      source.surfaceCellFirstInvalidProducerValidationIssue;
  target.surfaceCellFirstInvalidProducerCell =
      source.surfaceCellFirstInvalidProducerCell;
  target.surfaceCellFirstInvalidProducerHalfedge =
      source.surfaceCellFirstInvalidProducerHalfedge;
  target.surfaceCellFirstInvalidProducerTwin =
      source.surfaceCellFirstInvalidProducerTwin;
  target.surfaceCellFirstInvalidProducerNode =
      source.surfaceCellFirstInvalidProducerNode;
  target.surfaceCellFirstInvalidProducerFace =
      source.surfaceCellFirstInvalidProducerFace;
  target.surfaceCellFirstInvalidProducerVertex =
      source.surfaceCellFirstInvalidProducerVertex;
  target.surfaceCellFirstInvalidProducerEdgeFirst =
      source.surfaceCellFirstInvalidProducerEdgeFirst;
  target.surfaceCellFirstInvalidProducerEdgeSecond =
      source.surfaceCellFirstInvalidProducerEdgeSecond;
  target.surfaceCellCompletionOwnershipRejectionAvailable =
      source.surfaceCellCompletionOwnershipRejectionAvailable;
  target.surfaceCellCompletionOwnershipFailure =
      source.surfaceCellCompletionOwnershipFailure;
  target.surfaceCellCompletionOwnershipSourcePatch =
      source.surfaceCellCompletionOwnershipSourcePatch;
  target.surfaceCellCompletionOwnershipLocalVertex =
      source.surfaceCellCompletionOwnershipLocalVertex;
  target.surfaceCellCompletionOwnershipBoundaryVertex =
      source.surfaceCellCompletionOwnershipBoundaryVertex;
  target.surfaceCellCompletionOwnershipBackend =
      source.surfaceCellCompletionOwnershipBackend;
  target.surfaceCellCompletionOwnershipVariant =
      source.surfaceCellCompletionOwnershipVariant;
  target.surfaceCellCompletionOwnershipStoredFace =
      source.surfaceCellCompletionOwnershipStoredFace;
  target.surfaceCellCompletionOwnershipBarycentric =
      source.surfaceCellCompletionOwnershipBarycentric;
  target.surfaceCellCompletionOwnershipEntityKind =
      source.surfaceCellCompletionOwnershipEntityKind;
  target.surfaceCellCompletionOwnershipSourceVertex =
      source.surfaceCellCompletionOwnershipSourceVertex;
  target.surfaceCellCompletionOwnershipSourceEdge =
      source.surfaceCellCompletionOwnershipSourceEdge;
  target.surfaceCellCompletionOwnershipCandidateFaces =
      source.surfaceCellCompletionOwnershipCandidateFaces;
  target.surfaceCellCompletionOwnershipPatchFaces =
      source.surfaceCellCompletionOwnershipPatchFaces;
  target.surfaceCellCompletionOwnershipComponent =
      source.surfaceCellCompletionOwnershipComponent;
  target.surfaceCellCompletionOwnershipSheet =
      source.surfaceCellCompletionOwnershipSheet;
  target.surfaceCellOptimizationIterationCount =
      source.surfaceCellOptimizationIterationCount;

  target.surfaceCellValidationFailureCountAvailable =
      source.surfaceCellValidationFailureCountAvailable;
  target.surfaceCellProvenanceVertexCountAvailable =
      source.surfaceCellProvenanceVertexCountAvailable;
  target.surfaceCellFeatureCountAvailable =
      source.surfaceCellFeatureCountAvailable;
  target.surfaceCellMetricSampleCountAvailable =
      source.surfaceCellMetricSampleCountAvailable;
  target.surfaceCellReliefCountAvailable =
      source.surfaceCellReliefCountAvailable;
  target.surfaceCellTraceCountAvailable = source.surfaceCellTraceCountAvailable;
  target.surfaceCellArrangementCountAvailable =
      source.surfaceCellArrangementCountAvailable;
  target.surfaceCellSimplifiedCountAvailable =
      source.surfaceCellSimplifiedCountAvailable;
  target.surfaceCellCompletedQuadCountAvailable =
      source.surfaceCellCompletedQuadCountAvailable;
  target.surfaceCellCompletionOwnershipRepairAttemptsAvailable =
      source.surfaceCellCompletionOwnershipRepairAttemptsAvailable;
  target.surfaceCellCompletionOwnershipStructuralRepairAttemptsAvailable =
      source.surfaceCellCompletionOwnershipStructuralRepairAttemptsAvailable;
  target.surfaceCellCompletionOwnershipStructuralLedgerAvailable =
      source.surfaceCellCompletionOwnershipStructuralLedgerAvailable;
  target.surfaceCellOptimizationIterationCountAvailable =
      source.surfaceCellOptimizationIterationCountAvailable;

  target.adaptiveFeatureMapSeconds = source.adaptiveFeatureMapSeconds;
  target.adaptiveFeatureHardEdgeCount = source.adaptiveFeatureHardEdgeCount;
  target.adaptiveFeatureSoftEdgeCount = source.adaptiveFeatureSoftEdgeCount;
  target.adaptiveFeatureBoundaryEdgeCount =
      source.adaptiveFeatureBoundaryEdgeCount;
  target.adaptiveFeatureNonManifoldEdgeCount =
      source.adaptiveFeatureNonManifoldEdgeCount;
  target.adaptiveFeatureCurveCount = source.adaptiveFeatureCurveCount;
  target.adaptiveFeatureClosedCurveCount =
      source.adaptiveFeatureClosedCurveCount;
  target.adaptiveFeatureMaxDensity = source.adaptiveFeatureMaxDensity;
  target.adaptiveTargetSizeSeconds = source.adaptiveTargetSizeSeconds;
  target.adaptiveTargetSizeResolvedSurfaceError =
      source.adaptiveTargetSizeResolvedSurfaceError;
  target.adaptiveTargetSizeMin = source.adaptiveTargetSizeMin;
  target.adaptiveTargetSizeMax = source.adaptiveTargetSizeMax;
  target.adaptiveTargetSizeFiniteVertexCount =
      source.adaptiveTargetSizeFiniteVertexCount;
  target.adaptiveTargetSizeNonFiniteVertexCount =
      source.adaptiveTargetSizeNonFiniteVertexCount;

  target.surfaceCellDebugArtifactsPreserved =
      source.surfaceCellDebugArtifactsPreserved;
  target.surfaceCellDebugArtifacts = source.surfaceCellDebugArtifacts;
  target.surfaceCellStageLineage = source.surfaceCellStageLineage;
  clear_unavailable_surface_cell_counts(target);
}

} // namespace directional::pipeline

namespace directional::pipeline {

std::vector<geometry::SurfaceArrangementArc>
surface_arrangement_arcs_from_flow_rep(
    const std::vector<geometry::FlowRepArc> &arcs,
    const geometry::FlowRepSparseNetwork &sparseNetwork,
    const Eigen::MatrixXi &sourceFaces,
    const geometry::SourceTopologyRegions *sourceAuthority,
    const std::set<authority::SourceEdgeTopologyKey> *hardFeatureEdges) {
  std::optional<geometry::SourceChartTransitionGraph> transitionGraph;
  if (sourceAuthority != nullptr &&
      sourceAuthority->matches_source_faces(sourceFaces)) {
    transitionGraph.emplace(
        sourceFaces, *sourceAuthority,
        hardFeatureEdges != nullptr ? *hardFeatureEdges
                                    : geometry::empty_hard_feature_edges());
  }
  std::set<int> retained(sparseNetwork.retainedArcIds.begin(),
                         sparseNetwork.retainedArcIds.end());
  if (retained.empty() && sparseNetwork.removedArcIds.empty()) {
    for (const geometry::FlowRepArc &arc : arcs) {
      retained.insert(arc.id);
    }
  }
  std::vector<geometry::SurfaceArrangementArc> arrangementArcs;
  arrangementArcs.reserve(retained.size());
  for (const geometry::FlowRepArc &arc : arcs) {
    if (retained.count(arc.id) == 0 || arc.sourceFace < 0) {
      continue;
    }
    geometry::SurfaceArrangementArc arrangementArc;
    arrangementArc.id = static_cast<int>(arrangementArcs.size());
    arrangementArc.sourceFace = arc.sourceFace;
    arrangementArc.startBarycentric = arc.startBarycentric;
    arrangementArc.endBarycentric = arc.endBarycentric;
    arrangementArc.startExactPoint = arc.startExactPoint;
    arrangementArc.endExactPoint = arc.endExactPoint;
    arrangementArc.startExactBarycentric = arc.startExactBarycentric;
    arrangementArc.endExactBarycentric = arc.endExactBarycentric;
    arrangementArc.family = arc.family;
    arrangementArc.strand = arc.strandProvenance;
    arrangementArc.featureClass = arc.featureClass;
    arrangementArc.hardFeature = arc.hardFeatureRail || arc.mandatoryRail;
    arrangementArc.provenance = arc.id;
    arrangementArc.railId = arc.railId;
    arrangementArc.curveId = arc.curveId;
    if (sourceAuthority != nullptr && transitionGraph.has_value()) {
      const auto row = authority::SourceFaceId::from_index(
          arc.sourceFace, sourceAuthority->face_count());
      const auto chart = transitionGraph->chart(arc.sourceFace);
      if (row && chart.has_value()) {
        arrangementArc.sourceTopologyRegion =
            sourceAuthority->region_for_row(row.value());
        arrangementArc.sourceChart = chart.value();
      }
    }
    arrangementArc.proposalId = arc.proposalId;
    arrangementArc.proposalSeedId = arc.proposalSeedId;
    arrangementArc.proposalSide = arc.proposalSide;
    arrangementArc.proposalBoundarySegment = arc.proposalBoundarySegment;
    arrangementArc.railT0 = arc.railT0;
    arrangementArc.railT1 = arc.railT1;
    // Every non-authoritative FlowRep arc is optional layout support at the
    // arrangement layer. Proposal boundaries that participate in cycles are
    // retained; a proposal segment that is a graph bridge cannot bound a cell
    // and is eligible for the conservative topology-healing pass.
    arrangementArc.layoutSupport = !arc.mandatoryRail;
    arrangementArc.singularitySupport = arc.singularitySupport;
    arrangementArcs.push_back(arrangementArc);
  }
  return arrangementArcs;
}

} // namespace directional::pipeline

namespace directional::pipeline {

std::array<int, 4> ordered_source_quad_boundary(
    const TriMesh &mesh, const int firstFace, const int secondFace) {
  std::map<authority::SourceEdgeTopologyKey, int> counts;
  std::map<authority::SourceEdgeTopologyKey, std::pair<int, int>> endpoints;
  for (const int face : {firstFace, secondFace}) {
    for (int corner = 0; corner < 3; ++corner) {
      const int a = mesh.F(face, corner);
      const int b = mesh.F(face, (corner + 1) % 3);
      const auto key = surface_cell_source_edge_key(
          a, b, static_cast<std::size_t>(mesh.V.rows()));
      ++counts[key];
      endpoints[key] = {a, b};
    }
  }

  std::map<int, std::vector<int>> adjacency;
  for (const auto &[key, count] : counts) {
    if (count != 1) {
      continue;
    }
    const auto [a, b] = endpoints.at(key);
    adjacency[a].push_back(b);
    adjacency[b].push_back(a);
  }
  if (adjacency.size() != 4U) {
    return {-1, -1, -1, -1};
  }
  for (auto &[vertex, neighbors] : adjacency) {
    (void)vertex;
    std::sort(neighbors.begin(), neighbors.end());
    if (neighbors.size() != 2U) {
      return {-1, -1, -1, -1};
    }
  }

  std::array<int, 4> order{-1, -1, -1, -1};
  order[0] = adjacency.begin()->first;
  order[1] = adjacency.at(order[0]).front();
  for (int index = 2; index < 4; ++index) {
    const auto &neighbors = adjacency.at(order[index - 1]);
    order[index] = neighbors[0] == order[index - 2] ? neighbors[1] : neighbors[0];
  }
  if (adjacency.at(order[3])[0] != order[0] &&
      adjacency.at(order[3])[1] != order[0]) {
    return {-1, -1, -1, -1};
  }

  Eigen::RowVector3d polygonNormal = Eigen::RowVector3d::Zero();
  for (int index = 0; index < 4; ++index) {
    const Eigen::RowVector3d current = mesh.V.row(order[index]);
    const Eigen::RowVector3d next = mesh.V.row(order[(index + 1) % 4]);
    polygonNormal += current.cross(next);
  }
  Eigen::RowVector3d sourceNormal =
      mesh.faceNormals.row(firstFace) + mesh.faceNormals.row(secondFace);
  if (polygonNormal.dot(sourceNormal) < 0.0) {
    std::swap(order[1], order[3]);
  }
  return order;
}

} // namespace directional::pipeline

namespace directional::pipeline {

int source_quad_edge_family(
    const TriMesh &mesh, const fields::CrossFieldResult &crossField,
    const int firstFace, const int secondFace, const int a, const int b,
    double &alignment) {
  int ownerFace = -1;
  for (const int face : {firstFace, secondFace}) {
    bool hasA = false;
    bool hasB = false;
    for (int corner = 0; corner < 3; ++corner) {
      hasA = hasA || mesh.F(face, corner) == a;
      hasB = hasB || mesh.F(face, corner) == b;
    }
    if (hasA && hasB) {
      ownerFace = face;
      break;
    }
  }
  if (ownerFace < 0) {
    alignment = 0.0;
    return -1;
  }

  Eigen::RowVector3d direction = mesh.V.row(b) - mesh.V.row(a);
  const double directionNorm = direction.norm();
  if (!(directionNorm > 1.0e-12)) {
    alignment = 0.0;
    return -1;
  }
  direction /= directionNorm;
  Eigen::RowVector3d primary = crossField.primaryDirections.row(ownerFace);
  Eigen::RowVector3d secondary = crossField.secondaryDirections.row(ownerFace);
  const double primaryNorm = primary.norm();
  const double secondaryNorm = secondary.norm();
  if (!(primaryNorm > 1.0e-12) || !(secondaryNorm > 1.0e-12)) {
    alignment = 0.0;
    return -1;
  }
  primary /= primaryNorm;
  secondary /= secondaryNorm;
  const double primaryAlignment = std::abs(direction.dot(primary));
  const double secondaryAlignment = std::abs(direction.dot(secondary));
  alignment = std::max(primaryAlignment, secondaryAlignment);
  return primaryAlignment >= secondaryAlignment ? 0 : 1;
}

} // namespace directional::pipeline

namespace directional::pipeline {

FieldAlignedSourceQuadRecoveryResult
recover_unique_field_aligned_source_quads(
    const TriMesh &mesh, const fields::CrossFieldResult &crossField,
    const geometry::SourceTopologyRegions *sourceAuthority,
    const std::set<authority::SourceEdgeTopologyKey> *excludedDiagonalEdges) {
  FieldAlignedSourceQuadRecoveryResult result;
  if (mesh.F.cols() != 3 || mesh.F.rows() == 0 ||
      crossField.primaryDirections.rows() != mesh.F.rows() ||
      crossField.secondaryDirections.rows() != mesh.F.rows()) {
    result.failure = "InvalidSourceGridInput";
    return result;
  }
  if (sourceAuthority != nullptr &&
      !sourceAuthority->matches_source_faces(
          mesh.F, static_cast<std::size_t>(mesh.V.rows()))) {
    result.failure = "SourceGridRecoverySourceAuthorityMismatch";
    return result;
  }

  struct Candidate {
    int firstFace = -1;
    int secondFace = -1;
    int diagonalEdge = -1;
    std::array<int, 4> boundary{-1, -1, -1, -1};
    double score = std::numeric_limits<double>::infinity();
  };
  std::vector<Candidate> candidates;
  std::vector<std::vector<int>> candidatesByFace(
      static_cast<std::size_t>(mesh.F.rows()));
  constexpr double kMinimumBoundaryAlignment = 0.80;
  constexpr double kMaximumDiagonalAlignment = 0.99;

  for (int edge = 0; edge < mesh.EF.rows(); ++edge) {
    const int firstFace = mesh.EF(edge, 0);
    const int secondFace = mesh.EF(edge, 1);
    if (firstFace < 0 || secondFace < 0) {
      continue;
    }
    if (excludedDiagonalEdges != nullptr &&
        excludedDiagonalEdges->count(surface_cell_source_edge_key(
            mesh.EV(edge, 0), mesh.EV(edge, 1),
            static_cast<std::size_t>(mesh.V.rows()))) != 0U) {
      continue;
    }
    const std::array<int, 4> boundary =
        ordered_source_quad_boundary(mesh, firstFace, secondFace);
    if (boundary[0] < 0) {
      continue;
    }

    const int diagonalA = mesh.EV(edge, 0);
    const int diagonalB = mesh.EV(edge, 1);
    double diagonalAlignment = 0.0;
    const int diagonalFamily = source_quad_edge_family(
        mesh, crossField, firstFace, secondFace, diagonalA, diagonalB,
        diagonalAlignment);
    if (diagonalFamily < 0 || diagonalAlignment >= kMaximumDiagonalAlignment) {
      continue;
    }

    std::array<int, 4> families{-1, -1, -1, -1};
    bool aligned = true;
    double boundaryAlignmentPenalty = 0.0;
    for (int side = 0; side < 4; ++side) {
      double sideAlignment = 0.0;
      families[side] = source_quad_edge_family(
          mesh, crossField, firstFace, secondFace, boundary[side],
          boundary[(side + 1) % 4], sideAlignment);
      aligned = aligned && families[side] >= 0 &&
                sideAlignment >= kMinimumBoundaryAlignment;
      boundaryAlignmentPenalty += 1.0 - sideAlignment;
    }
    if (!aligned || families[0] == families[1] ||
        families[0] != families[2] || families[1] != families[3]) {
      continue;
    }

    const int candidateIndex = static_cast<int>(candidates.size());
    candidates.push_back(
        {firstFace, secondFace, edge, boundary,
         diagonalAlignment + 0.25 * boundaryAlignmentPenalty});
    candidatesByFace[static_cast<std::size_t>(firstFace)].push_back(
        candidateIndex);
    candidatesByFace[static_cast<std::size_t>(secondFace)].push_back(
        candidateIndex);
  }
  result.strictCandidatePairCount = candidates.size();
  result.candidatePairCount = candidates.size();

  bool strictGraphEligible = true;
  for (int face = 0; face < mesh.F.rows(); ++face) {
    const std::size_t candidateCount =
        candidatesByFace[static_cast<std::size_t>(face)].size();
    if (candidateCount == 0U || candidateCount > 2U) {
      strictGraphEligible = false;
      break;
    }
  }

  struct MatchingSolution {
    double score = std::numeric_limits<double>::infinity();
    std::vector<int> candidateIndices;
  };
  std::vector<int> selectedCandidateIndices;
  std::vector<int> unmatchedFaces;
  std::vector<char> componentVisited(
      static_cast<std::size_t>(mesh.F.rows()), 0);
  std::vector<char> matched(static_cast<std::size_t>(mesh.F.rows()), 0);
  bool strictMatchingSucceeded = strictGraphEligible;

  for (int seedFace = 0;
       strictMatchingSucceeded && seedFace < mesh.F.rows(); ++seedFace) {
    if (componentVisited[static_cast<std::size_t>(seedFace)] != 0) {
      continue;
    }
    std::vector<int> componentFaces;
    std::vector<int> stack{seedFace};
    componentVisited[static_cast<std::size_t>(seedFace)] = 1;
    while (!stack.empty()) {
      const int face = stack.back();
      stack.pop_back();
      componentFaces.push_back(face);
      for (const int candidateIndex :
           candidatesByFace[static_cast<std::size_t>(face)]) {
        const Candidate &candidate =
            candidates[static_cast<std::size_t>(candidateIndex)];
        const int adjacentFace = candidate.firstFace == face
                                     ? candidate.secondFace
                                     : candidate.firstFace;
        if (componentVisited[static_cast<std::size_t>(adjacentFace)] == 0) {
          componentVisited[static_cast<std::size_t>(adjacentFace)] = 1;
          stack.push_back(adjacentFace);
        }
      }
    }
    std::sort(componentFaces.begin(), componentFaces.end());

    std::vector<MatchingSolution> solutions;
    std::vector<int> currentSelection;
    std::function<void(double)> searchMatching = [&](const double score) {
      if (solutions.size() > 2U) {
        return;
      }
      const auto unmatched = std::find_if(
          componentFaces.begin(), componentFaces.end(), [&](const int face) {
            return matched[static_cast<std::size_t>(face)] == 0;
          });
      if (unmatched == componentFaces.end()) {
        std::vector<int> orderedSelection = currentSelection;
        std::sort(orderedSelection.begin(), orderedSelection.end());
        solutions.push_back({score, std::move(orderedSelection)});
        return;
      }

      const int face = *unmatched;
      matched[static_cast<std::size_t>(face)] = 1;
      for (const int candidateIndex :
           candidatesByFace[static_cast<std::size_t>(face)]) {
        const Candidate &candidate =
            candidates[static_cast<std::size_t>(candidateIndex)];
        const int adjacentFace = candidate.firstFace == face
                                     ? candidate.secondFace
                                     : candidate.firstFace;
        if (matched[static_cast<std::size_t>(adjacentFace)] != 0) {
          continue;
        }
        matched[static_cast<std::size_t>(adjacentFace)] = 1;
        currentSelection.push_back(candidateIndex);
        searchMatching(score + candidate.score);
        currentSelection.pop_back();
        matched[static_cast<std::size_t>(adjacentFace)] = 0;
      }
      matched[static_cast<std::size_t>(face)] = 0;
    };
    searchMatching(0.0);

    if (solutions.empty()) {
      strictMatchingSucceeded = false;
      break;
    }
    std::sort(solutions.begin(), solutions.end(),
              [](const MatchingSolution &lhs, const MatchingSolution &rhs) {
                if (lhs.score != rhs.score) {
                  return lhs.score < rhs.score;
                }
                return lhs.candidateIndices < rhs.candidateIndices;
              });
    if (solutions.size() > 1U &&
        std::abs(solutions[0].score - solutions[1].score) <= 1.0e-10) {
      strictMatchingSucceeded = false;
      break;
    }
    selectedCandidateIndices.insert(selectedCandidateIndices.end(),
                                    solutions.front().candidateIndices.begin(),
                                    solutions.front().candidateIndices.end());
  }

  if (!strictMatchingSucceeded ||
      selectedCandidateIndices.size() * 2U !=
          static_cast<std::size_t>(mesh.F.rows())) {
    // The strict route intentionally recognizes only grid-like inputs.  An
    // arbitrary manifold triangulation normally gives every dual vertex three
    // legal neighbors and must not be rejected as "ambiguous".  Fall back to
    // deterministic general-graph matching and use cross-field/shape quality
    // as a soft preference rather than an eligibility threshold.
    result.usedGeneralMatching = true;
    candidates.clear();
    candidatesByFace.assign(static_cast<std::size_t>(mesh.F.rows()), {});
    selectedCandidateIndices.clear();

    std::vector<geometry::GeneralGraphMatchingEdge> matchingEdges;
    std::map<std::pair<int, int>, int> candidateByFacePair;
    constexpr double kIdealDiagonalAlignment =
        0.707106781186547524400844362104849039;
    for (int edge = 0; edge < mesh.EF.rows(); ++edge) {
      const int firstFace = mesh.EF(edge, 0);
      const int secondFace = mesh.EF(edge, 1);
      if (firstFace < 0 || secondFace < 0) {
        continue;
      }
      if (excludedDiagonalEdges != nullptr &&
          excludedDiagonalEdges->count(surface_cell_source_edge_key(
              mesh.EV(edge, 0), mesh.EV(edge, 1),
              static_cast<std::size_t>(mesh.V.rows()))) != 0U) {
        continue;
      }
      const std::array<int, 4> boundary =
          ordered_source_quad_boundary(mesh, firstFace, secondFace);
      if (boundary[0] < 0) {
        continue;
      }

      double diagonalAlignment = 0.0;
      const int diagonalFamily = source_quad_edge_family(
          mesh, crossField, firstFace, secondFace, mesh.EV(edge, 0),
          mesh.EV(edge, 1), diagonalAlignment);
      if (diagonalFamily < 0 || !std::isfinite(diagonalAlignment)) {
        continue;
      }

      std::array<int, 4> families{-1, -1, -1, -1};
      double boundaryAlignmentPenalty = 0.0;
      bool validDirections = true;
      std::array<double, 4> sideLengths{};
      for (int side = 0; side < 4; ++side) {
        double sideAlignment = 0.0;
        families[side] = source_quad_edge_family(
            mesh, crossField, firstFace, secondFace, boundary[side],
            boundary[(side + 1) % 4], sideAlignment);
        validDirections = validDirections && families[side] >= 0 &&
                          std::isfinite(sideAlignment);
        boundaryAlignmentPenalty += 1.0 - sideAlignment;
        sideLengths[side] =
            (mesh.V.row(boundary[side]) -
             mesh.V.row(boundary[(side + 1) % 4]))
                .norm();
      }
      if (!validDirections ||
          std::any_of(sideLengths.begin(), sideLengths.end(),
                      [](const double length) {
                        return !(length > 1.0e-12) || !std::isfinite(length);
                      })) {
        continue;
      }

      double familyPenalty = 0.0;
      familyPenalty += families[0] == families[1] ? 1.0 : 0.0;
      familyPenalty += families[1] == families[2] ? 1.0 : 0.0;
      familyPenalty += families[2] == families[3] ? 1.0 : 0.0;
      familyPenalty += families[3] == families[0] ? 1.0 : 0.0;
      familyPenalty += families[0] != families[2] ? 0.5 : 0.0;
      familyPenalty += families[1] != families[3] ? 0.5 : 0.0;
      const auto [minimumLength, maximumLength] =
          std::minmax_element(sideLengths.begin(), sideLengths.end());
      const double aspectPenalty =
          std::log(std::max(1.0, *maximumLength / *minimumLength));
      const double normalAlignment = std::clamp(
          mesh.faceNormals.row(firstFace).dot(
              mesh.faceNormals.row(secondFace)),
          -1.0, 1.0);
      const Eigen::RowVector3d pairNormal =
          mesh.faceNormals.row(firstFace) +
          mesh.faceNormals.row(secondFace);
      bool convexPair = pairNormal.norm() > 1.0e-12;
      for (int corner = 0; convexPair && corner < 4; ++corner) {
        const Eigen::RowVector3d point = mesh.V.row(boundary[corner]);
        const Eigen::RowVector3d next =
            mesh.V.row(boundary[(corner + 1) % 4]) - point;
        const Eigen::RowVector3d previous =
            mesh.V.row(boundary[(corner + 3) % 4]) - point;
        convexPair = next.cross(previous).dot(pairNormal) > 1.0e-14;
      }
      // A paired template spans the removed source diagonal. Concave pairs
      // invert at least one refined quad. Keeping the source-face bend below
      // 30 degrees bounds both per-quad warpage and the normal deviation from
      // either authoritative face; sharper pairs use the conforming
      // three-sided template below instead.
      constexpr double kMinimumPairNormalAlignment =
          0.866025403784438646763723170752936183;
      if (!convexPair || normalAlignment <= kMinimumPairNormalAlignment) {
        continue;
      }

      const auto pair_surface_sample =
          [&](const double u,
              const double v) -> std::pair<Eigen::RowVector3d, int> {
        const int c0 = boundary[0];
        const int c1 = boundary[1];
        const int c2 = boundary[2];
        const int c3 = boundary[3];
        const std::pair<int, int> diagonal =
            geometry::AdaptiveFeatureMap::canonical_edge(
                mesh.EV(edge, 0), mesh.EV(edge, 1));
        std::array<std::pair<int, double>, 3> weights{};
        if (diagonal ==
            geometry::AdaptiveFeatureMap::canonical_edge(c0, c2)) {
          if (v <= u) {
            weights = {{{c0, 1.0 - u}, {c1, u - v}, {c2, v}}};
          } else {
            weights = {{{c0, 1.0 - v}, {c2, u}, {c3, v - u}}};
          }
        } else if (u + v <= 1.0) {
          weights = {{{c0, 1.0 - u - v}, {c1, u}, {c3, v}}};
        } else {
          weights =
              {{{c1, 1.0 - v}, {c2, u + v - 1.0}, {c3, 1.0 - u}}};
        }

        for (const int sourceFace : {firstFace, secondFace}) {
          Eigen::Vector3d barycentric = Eigen::Vector3d::Zero();
          bool supported = true;
          for (const auto &[sourceVertex, weight] : weights) {
            if (weight <= 1.0e-12) {
              continue;
            }
            int sourceCorner = -1;
            for (int corner = 0; corner < 3; ++corner) {
              if (mesh.F(sourceFace, corner) == sourceVertex) {
                sourceCorner = corner;
                break;
              }
            }
            if (sourceCorner < 0) {
              supported = false;
              break;
            }
            barycentric(sourceCorner) += weight;
          }
          if (supported) {
            const Eigen::RowVector3d position =
                barycentric(0) *
                    mesh.V.row(mesh.F(sourceFace, 0)) +
                barycentric(1) *
                    mesh.V.row(mesh.F(sourceFace, 1)) +
                barycentric(2) *
                    mesh.V.row(mesh.F(sourceFace, 2));
            return {position, sourceFace};
          }
        }
        return {Eigen::RowVector3d::Zero(), -1};
      };
      bool refinedPairValid = true;
      for (int vCell = 0; refinedPairValid && vCell < 2; ++vCell) {
        for (int uCell = 0; refinedPairValid && uCell < 2; ++uCell) {
          Eigen::MatrixXd localVertices(4, 3);
          Eigen::MatrixXi localQuad(1, 4);
          localQuad.row(0) << 0, 1, 2, 3;
          const std::array<std::pair<double, double>, 4> parameters{{
              {0.5 * uCell, 0.5 * vCell},
              {0.5 * (uCell + 1), 0.5 * vCell},
              {0.5 * (uCell + 1), 0.5 * (vCell + 1)},
              {0.5 * uCell, 0.5 * (vCell + 1)},
          }};
          for (int corner = 0; corner < 4; ++corner) {
            const auto [position, sourceFace] = pair_surface_sample(
                parameters[static_cast<std::size_t>(corner)].first,
                parameters[static_cast<std::size_t>(corner)].second);
            if (sourceFace < 0) {
              refinedPairValid = false;
              break;
            }
            localVertices.row(corner) = position;
          }
          const auto [centerPosition, centerFace] = pair_surface_sample(
              0.25 + 0.5 * uCell, 0.25 + 0.5 * vCell);
          (void)centerPosition;
          if (!refinedPairValid || centerFace < 0) {
            refinedPairValid = false;
            break;
          }
          const geometry::SurfaceQuadQualityMetrics quality =
              geometry::evaluate_surface_quad_quality(
                  localVertices, localQuad, 0,
                  mesh.faceNormals.row(centerFace));
          refinedPairValid = quality.convex &&
                             quality.signedScaledJacobian > 0.0 &&
                             quality.warpageDegrees <= 30.0;
        }
      }
      if (!refinedPairValid) {
        continue;
      }
      const double score =
          boundaryAlignmentPenalty + 0.5 * familyPenalty +
          std::abs(diagonalAlignment - kIdealDiagonalAlignment) +
          0.1 * aspectPenalty + 0.1 * (1.0 - normalAlignment);
      if (!std::isfinite(score)) {
        continue;
      }

      const int candidateIndex = static_cast<int>(candidates.size());
      candidates.push_back(
          {firstFace, secondFace, edge, boundary, score});
      candidatesByFace[static_cast<std::size_t>(firstFace)].push_back(
          candidateIndex);
      candidatesByFace[static_cast<std::size_t>(secondFace)].push_back(
          candidateIndex);
      matchingEdges.push_back({firstFace, secondFace, score});
      candidateByFacePair[std::minmax(firstFace, secondFace)] =
          candidateIndex;
    }
    result.candidatePairCount = candidates.size();

    const geometry::GeneralGraphMatchingResult matching =
        geometry::maximum_cardinality_matching(
            static_cast<int>(mesh.F.rows()), matchingEdges);
    result.matchedPairCount =
        static_cast<std::size_t>(matching.matchedEdgeCount);
    result.unmatchedFaceCount =
        static_cast<std::size_t>(mesh.F.rows() -
                                 2 * matching.matchedEdgeCount);
    for (int face = 0; face < mesh.F.rows(); ++face) {
      const int mate = matching.mate[static_cast<std::size_t>(face)];
      if (mate < 0) {
        unmatchedFaces.push_back(face);
        continue;
      }
      if (face >= mate) {
        continue;
      }
      const auto found = candidateByFacePair.find({face, mate});
      if (found == candidateByFacePair.end()) {
        result.failure = "MissingGeneralSourceCellCandidate";
        return result;
      }
      selectedCandidateIndices.push_back(found->second);
    }
    result.triangleTemplateCount = unmatchedFaces.size();
  } else {
    result.matchedPairCount = selectedCandidateIndices.size();
    result.unmatchedFaceCount = 0U;
  }

  std::vector<Candidate> selected;
  selected.reserve(selectedCandidateIndices.size());
  for (const int candidateIndex : selectedCandidateIndices) {
    selected.push_back(candidates[static_cast<std::size_t>(candidateIndex)]);
  }
  std::sort(selected.begin(), selected.end(), [](const Candidate &lhs,
                                                  const Candidate &rhs) {
    return std::tie(lhs.firstFace, lhs.secondFace, lhs.diagonalEdge) <
           std::tie(rhs.firstFace, rhs.secondFace, rhs.diagonalEdge);
  });

  std::set<int> usedSourceVertices;
  std::map<authority::SourceEdgeTopologyKey, int> subdivisionsBySourceEdge;
  constexpr int kBaseSourceGridSubdivisions = 2;
  constexpr int kMaximumSourceGridSubdivisions = 64;
  constexpr double kMaximumRecoveredQuadAspect = 3.0;
  for (const Candidate &candidate : selected) {
    usedSourceVertices.insert(candidate.boundary.begin(),
                              candidate.boundary.end());
    std::array<double, 4> sideLengths{};
    for (int side = 0; side < 4; ++side) {
      const int a = candidate.boundary[side];
      const int b = candidate.boundary[(side + 1) % 4];
      subdivisionsBySourceEdge[surface_cell_source_edge_key(
          a, b, static_cast<std::size_t>(mesh.V.rows()))] =
          kBaseSourceGridSubdivisions;
      sideLengths[side] = (mesh.V.row(a) - mesh.V.row(b)).norm();
    }
    if (result.usedGeneralMatching) {
      continue;
    }
    const double firstDirection =
        0.5 * (sideLengths[0] + sideLengths[2]);
    const double secondDirection =
        0.5 * (sideLengths[1] + sideLengths[3]);
    const double shorter = std::min(firstDirection, secondDirection);
    const double longer = std::max(firstDirection, secondDirection);
    if (!(shorter > 1.0e-12) || !std::isfinite(longer)) {
      result.failure = "DegenerateSourceGridCell";
      return result;
    }
    const double sourceNormalAlignment = std::clamp(
        mesh.faceNormals.row(candidate.firstFace).dot(
            mesh.faceNormals.row(candidate.secondFace)),
        -1.0, 1.0);
    constexpr double kCoplanarNormalTolerance = 1.0e-10;
    const bool nonCoplanar =
        sourceNormalAlignment < 1.0 - kCoplanarNormalTolerance;
    const bool anisotropic =
        !nonCoplanar &&
        longer > kMaximumRecoveredQuadAspect * shorter;
    const int shortSubdivisions =
        anisotropic ? 1 : kBaseSourceGridSubdivisions;
    const int requiredLongSubdivisions = std::max(
        kBaseSourceGridSubdivisions,
        static_cast<int>(std::ceil(
            shortSubdivisions * longer /
            (kMaximumRecoveredQuadAspect * shorter))));
    if (requiredLongSubdivisions > kMaximumSourceGridSubdivisions) {
      result.failure = "SourceGridRecoveryAspectSubdivisionLimitExceeded";
      return result;
    }
    const int longSide = firstDirection >= secondDirection ? 0 : 1;
    if (anisotropic) {
      for (const int side : {1 - longSide, 3 - longSide}) {
        const auto key = surface_cell_source_edge_key(
            candidate.boundary[side], candidate.boundary[(side + 1) % 4],
            static_cast<std::size_t>(mesh.V.rows()));
        subdivisionsBySourceEdge[key] = shortSubdivisions;
      }
    }
    for (const int side : {longSide, longSide + 2}) {
      const auto key = surface_cell_source_edge_key(
            candidate.boundary[side], candidate.boundary[(side + 1) % 4],
            static_cast<std::size_t>(mesh.V.rows()));
      subdivisionsBySourceEdge[key] =
          std::max(subdivisionsBySourceEdge[key], requiredLongSubdivisions);
    }
  }
  for (const int face : unmatchedFaces) {
    for (int corner = 0; corner < 3; ++corner) {
      const int a = mesh.F(face, corner);
      const int b = mesh.F(face, (corner + 1) % 3);
      usedSourceVertices.insert(a);
      usedSourceVertices.insert(b);
      subdivisionsBySourceEdge[surface_cell_source_edge_key(
          a, b, static_cast<std::size_t>(mesh.V.rows()))] =
          kBaseSourceGridSubdivisions;
    }
  }

  // Opposite source-cell edges must use the same subdivision count. Propagate
  // increases across neighboring cells until every shared grid line agrees.
  bool subdivisionChanged = true;
  while (subdivisionChanged) {
    subdivisionChanged = false;
    for (const Candidate &candidate : selected) {
      for (const int direction : {0, 1}) {
        const int opposite = direction + 2;
        const auto firstKey = surface_cell_source_edge_key(
            candidate.boundary[direction], candidate.boundary[(direction + 1) % 4], static_cast<std::size_t>(mesh.V.rows()));
        const auto oppositeKey = surface_cell_source_edge_key(
            candidate.boundary[opposite], candidate.boundary[(opposite + 1) % 4], static_cast<std::size_t>(mesh.V.rows()));
        const int agreed = std::max(subdivisionsBySourceEdge[firstKey],
                                    subdivisionsBySourceEdge[oppositeKey]);
        if (subdivisionsBySourceEdge[firstKey] != agreed ||
            subdivisionsBySourceEdge[oppositeKey] != agreed) {
          subdivisionsBySourceEdge[firstKey] = agreed;
          subdivisionsBySourceEdge[oppositeKey] = agreed;
          subdivisionChanged = true;
        }
      }
    }
  }

  result.mesh.sourcePatch = 0;
  result.mesh.backend = geometry::PureQuadCompletionBackend::SourceGridRecovery;
  std::vector<Eigen::RowVector3d> outputPositions;
  std::map<int, int> sourceToOutput;
  std::map<std::tuple<authority::SourceEdgeTopologyKey, int, int>, int>
      outputBySourceEdgeSubdivision;

  auto surface_point_on_source_face = [&](const int sourceFace,
                                          const Eigen::Vector3d &barycentric) {
    geometry::SurfacePoint point;
    point.face = sourceFace;
    point.barycentric = barycentric;
    point.position =
        barycentric(0) * mesh.V.row(mesh.F(sourceFace, 0)).transpose() +
        barycentric(1) * mesh.V.row(mesh.F(sourceFace, 1)).transpose() +
        barycentric(2) * mesh.V.row(mesh.F(sourceFace, 2)).transpose();
    point.squaredDistance = 0.0;
    if (sourceAuthority != nullptr && sourceFace >= 0 &&
        static_cast<std::size_t>(sourceFace) < sourceAuthority->face_count()) {
      const auto sourceFaceId = authority::SourceFaceId::from_index(
          sourceFace, sourceAuthority->face_count());
      if (!sourceFaceId) {
        point.face = -1;
        return point;
      }
      point.component = static_cast<int>(sourceAuthority->component_for_row(sourceFaceId.value()).index());
      point.sheet = static_cast<int>(sourceAuthority->sheet_for_row(sourceFaceId.value()).index());
    }
    return point;
  };
  auto append_surface_vertex = [&](const geometry::SurfacePoint &point) {
    const int outputVertex = static_cast<int>(outputPositions.size());
    outputPositions.push_back(point.position.transpose());
    result.mesh.vertexProvenance.push_back(point);
    geometry::PureQuadVertexLineage lineage;
    lineage.outputVertex = outputVertex;
    lineage.kind = geometry::PureQuadVertexLineageKind::SourceTriangle;
    lineage.sourcePoint = point;
    result.mesh.vertexLineage.push_back(lineage);
    return outputVertex;
  };
  auto find_source_face_and_barycentric =
      [&](const int a, const int b, const double weightA,
          const double weightB, const int preferredFace = -1) {
        for (const int sourceFace : {preferredFace, -1}) {
          const int faceBegin = sourceFace >= 0 ? sourceFace : 0;
          const int faceEnd = sourceFace >= 0 ? sourceFace + 1 : static_cast<int>(mesh.F.rows());
          for (int face = faceBegin; face < faceEnd; ++face) {
            int cornerA = -1;
            int cornerB = -1;
            for (int corner = 0; corner < 3; ++corner) {
              if (mesh.F(face, corner) == a) {
                cornerA = corner;
              }
              if (mesh.F(face, corner) == b) {
                cornerB = corner;
              }
            }
            if (cornerA >= 0 && cornerB >= 0) {
              Eigen::Vector3d barycentric = Eigen::Vector3d::Zero();
              barycentric(cornerA) = weightA;
              barycentric(cornerB) = weightB;
              return std::pair<int, Eigen::Vector3d>{face, barycentric};
            }
          }
          if (sourceFace < 0) {
            break;
          }
        }
        return std::pair<int, Eigen::Vector3d>{-1,
                                               Eigen::Vector3d::Zero()};
      };

  const auto source_edge_vertex =
      [&](const int a, const int b, const int index, const int subdivisions,
          const int preferredFace) -> int {
    if (index == 0) {
      return sourceToOutput.at(a);
    }
    if (index == subdivisions) {
      return sourceToOutput.at(b);
    }
    const auto edgeKey = surface_cell_source_edge_key(
          a, b, static_cast<std::size_t>(mesh.V.rows()));
    const int canonicalIndex = a <= b ? index : subdivisions - index;
    const auto subdivisionKey =
        std::make_tuple(edgeKey, subdivisions, canonicalIndex);
    const auto found = outputBySourceEdgeSubdivision.find(subdivisionKey);
    if (found != outputBySourceEdgeSubdivision.end()) {
      return found->second;
    }
    const double t =
        static_cast<double>(index) / static_cast<double>(subdivisions);
    const auto [sourceFace, barycentric] =
        find_source_face_and_barycentric(a, b, 1.0 - t, t, preferredFace);
    if (sourceFace < 0) {
      return -1;
    }
    const int outputVertex = append_surface_vertex(
        surface_point_on_source_face(sourceFace, barycentric));
    outputBySourceEdgeSubdivision[subdivisionKey] = outputVertex;
    return outputVertex;
  };

  const auto candidate_surface_point =
      [&](const Candidate &candidate, const double u,
          const double v) -> geometry::SurfacePoint {
    const int c0 = candidate.boundary[0];
    const int c1 = candidate.boundary[1];
    const int c2 = candidate.boundary[2];
    const int c3 = candidate.boundary[3];
    const std::pair<int, int> diagonal =
        geometry::AdaptiveFeatureMap::canonical_edge(
            mesh.EV(candidate.diagonalEdge, 0),
            mesh.EV(candidate.diagonalEdge, 1));
    std::array<std::pair<int, double>, 3> weights{};
    if (diagonal ==
        geometry::AdaptiveFeatureMap::canonical_edge(c0, c2)) {
      if (v <= u) {
        weights = {{{c0, 1.0 - u}, {c1, u - v}, {c2, v}}};
      } else {
        weights = {{{c0, 1.0 - v}, {c2, u}, {c3, v - u}}};
      }
    } else {
      if (u + v <= 1.0) {
        weights = {{{c0, 1.0 - u - v}, {c1, u}, {c3, v}}};
      } else {
        weights = {{{c1, 1.0 - v}, {c2, u + v - 1.0}, {c3, 1.0 - u}}};
      }
    }

    for (const int sourceFace :
         {candidate.firstFace, candidate.secondFace}) {
      Eigen::Vector3d barycentric = Eigen::Vector3d::Zero();
      bool supported = true;
      for (const auto &[sourceVertex, weight] : weights) {
        if (weight <= 1.0e-12) {
          continue;
        }
        int sourceCorner = -1;
        for (int corner = 0; corner < 3; ++corner) {
          if (mesh.F(sourceFace, corner) == sourceVertex) {
            sourceCorner = corner;
            break;
          }
        }
        if (sourceCorner < 0) {
          supported = false;
          break;
        }
        barycentric(sourceCorner) += weight;
      }
      if (supported) {
        return surface_point_on_source_face(sourceFace, barycentric);
      }
    }
    return {};
  };

  for (const int sourceVertex : usedSourceVertices) {
    int sourceFace = -1;
    int sourceCorner = -1;
    for (int face = 0; face < mesh.F.rows() && sourceFace < 0; ++face) {
      for (int corner = 0; corner < 3; ++corner) {
        if (mesh.F(face, corner) == sourceVertex) {
          sourceFace = face;
          sourceCorner = corner;
          break;
        }
      }
    }
    if (sourceFace < 0) {
      result.failure = "MissingSourceVertexProvenance";
      return result;
    }
    Eigen::Vector3d barycentric = Eigen::Vector3d::Zero();
    barycentric(sourceCorner) = 1.0;
    sourceToOutput[sourceVertex] = append_surface_vertex(
        surface_point_on_source_face(sourceFace, barycentric));
  }

  for (const Candidate &candidate : selected) {
    const int uSubdivisions = subdivisionsBySourceEdge.at(
        surface_cell_source_edge_key(
            candidate.boundary[0], candidate.boundary[1],
            static_cast<std::size_t>(mesh.V.rows())));
    const int vSubdivisions = subdivisionsBySourceEdge.at(
        surface_cell_source_edge_key(
            candidate.boundary[1], candidate.boundary[2],
            static_cast<std::size_t>(mesh.V.rows())));
    std::vector<int> grid(static_cast<std::size_t>(
                              (uSubdivisions + 1) * (vSubdivisions + 1)),
                          -1);
    const auto grid_index = [&](const int u, const int v) {
      return static_cast<std::size_t>(v * (uSubdivisions + 1) + u);
    };
    for (int vIndex = 0; vIndex <= vSubdivisions; ++vIndex) {
      for (int uIndex = 0; uIndex <= uSubdivisions; ++uIndex) {
        int outputVertex = -1;
        if (vIndex == 0) {
          outputVertex = source_edge_vertex(
              candidate.boundary[0], candidate.boundary[1], uIndex,
              uSubdivisions, candidate.firstFace);
        } else if (uIndex == uSubdivisions) {
          outputVertex = source_edge_vertex(
              candidate.boundary[1], candidate.boundary[2], vIndex,
              vSubdivisions, candidate.firstFace);
        } else if (vIndex == vSubdivisions) {
          outputVertex = source_edge_vertex(
              candidate.boundary[3], candidate.boundary[2], uIndex,
              uSubdivisions, candidate.secondFace);
        } else if (uIndex == 0) {
          outputVertex = source_edge_vertex(
              candidate.boundary[0], candidate.boundary[3], vIndex,
              vSubdivisions, candidate.secondFace);
        } else {
          const double u = static_cast<double>(uIndex) /
                           static_cast<double>(uSubdivisions);
          const double v = static_cast<double>(vIndex) /
                           static_cast<double>(vSubdivisions);
          const geometry::SurfacePoint point =
              candidate_surface_point(candidate, u, v);
          if (!point.valid()) {
            result.failure = "MissingSourceGridInteriorProvenance";
            return result;
          }
          outputVertex = append_surface_vertex(point);
        }
        if (outputVertex < 0) {
          result.failure = "MissingSourceEdgeProvenance";
          return result;
        }
        grid[grid_index(uIndex, vIndex)] = outputVertex;
      }
    }

    int localQuad = 0;
    for (int vIndex = 0; vIndex < vSubdivisions; ++vIndex) {
      for (int uIndex = 0; uIndex < uSubdivisions; ++uIndex) {
        std::array<int, 4> quad{
            grid[grid_index(uIndex, vIndex)],
            grid[grid_index(uIndex + 1, vIndex)],
            grid[grid_index(uIndex + 1, vIndex + 1)],
            grid[grid_index(uIndex, vIndex + 1)]};
        const std::pair<int, int> sourceDiagonal =
            geometry::AdaptiveFeatureMap::canonical_edge(
                mesh.EV(candidate.diagonalEdge, 0),
                mesh.EV(candidate.diagonalEdge, 1));
        if (sourceDiagonal ==
            geometry::AdaptiveFeatureMap::canonical_edge(
                candidate.boundary[1], candidate.boundary[3])) {
          // The strict validator triangulates a quad through corners 0--2.
          // Rotate the cyclic order so that this implicit geometric diagonal
          // follows the authoritative c1--c3 source diagonal rather than
          // cutting a chord away from the input surface.
          quad = {quad[1], quad[2], quad[3], quad[0]};
        }
        const int outputQuad = static_cast<int>(result.mesh.quads.size());
        result.mesh.quads.emplace_back(quad.begin(), quad.end());
        const geometry::SurfacePoint centerPoint = candidate_surface_point(
            candidate,
            (static_cast<double>(uIndex) + 0.5) /
                static_cast<double>(uSubdivisions),
            (static_cast<double>(vIndex) + 0.5) /
                static_cast<double>(vSubdivisions));
        result.mesh.quadLineage.push_back(
            {outputQuad,
             centerPoint.valid() ? centerPoint.face : candidate.firstFace,
             geometry::PureQuadCompletionBackend::SourceGridRecovery,
             localQuad++});
      }
    }
  }

  // Standard conforming 3-sided patch template.  It is used only for source
  // triangles that cannot participate in a convex, bounded-warpage pair.  The
  // center has valence three (not an unbounded polygon fan), every generated
  // quad lies in one authoritative source triangle, and edge midpoints are
  // canonical so adjacent paired/unpaired patches stitch exactly.
  for (const int sourceFace : unmatchedFaces) {
    const int a = mesh.F(sourceFace, 0);
    const int b = mesh.F(sourceFace, 1);
    const int c = mesh.F(sourceFace, 2);
    const int midpointAB = source_edge_vertex(a, b, 1, 2, sourceFace);
    const int midpointBC = source_edge_vertex(b, c, 1, 2, sourceFace);
    const int midpointCA = source_edge_vertex(c, a, 1, 2, sourceFace);
    const auto outputA = sourceToOutput.find(a);
    const auto outputB = sourceToOutput.find(b);
    const auto outputC = sourceToOutput.find(c);
    if (midpointAB < 0 || midpointBC < 0 || midpointCA < 0 ||
        outputA == sourceToOutput.end() ||
        outputB == sourceToOutput.end() ||
        outputC == sourceToOutput.end()) {
      result.failure = "MissingTriangleTemplateBoundaryProvenance";
      return result;
    }
    const geometry::SurfacePoint centerPoint = surface_point_on_source_face(
        sourceFace, Eigen::Vector3d::Constant(1.0 / 3.0));
    const int center = append_surface_vertex(centerPoint);
    const std::array<std::array<int, 4>, 3> quads{{
        {outputA->second, midpointAB, center, midpointCA},
        {outputB->second, midpointBC, center, midpointAB},
        {outputC->second, midpointCA, center, midpointBC},
    }};
    for (int localQuad = 0; localQuad < 3; ++localQuad) {
      const int outputQuad = static_cast<int>(result.mesh.quads.size());
      result.mesh.quads.emplace_back(
          quads[static_cast<std::size_t>(localQuad)].begin(),
          quads[static_cast<std::size_t>(localQuad)].end());
      result.mesh.quadLineage.push_back(
          {outputQuad, sourceFace,
           geometry::PureQuadCompletionBackend::SourceGridRecovery,
           localQuad});
    }
  }

  result.mesh.vertices.resize(outputPositions.size());
  result.mesh.vertexPositions.resize(static_cast<int>(outputPositions.size()),
                                     3);
  for (int outputVertex = 0;
       outputVertex < static_cast<int>(outputPositions.size());
       ++outputVertex) {
    result.mesh.vertices[static_cast<std::size_t>(outputVertex)] =
        outputVertex;
    result.mesh.vertexPositions.row(outputVertex) =
        outputPositions[static_cast<std::size_t>(outputVertex)];
  }

  std::set<int> boundaryVertices;
  for (const std::vector<int> &sourceLoop : mesh.boundaryLoops) {
    std::vector<int> outputLoop;
    for (std::size_t index = 0; index < sourceLoop.size(); ++index) {
      const int sourceVertex = sourceLoop[index];
      const int nextSourceVertex =
          sourceLoop[(index + 1U) % sourceLoop.size()];
      const auto sourceFound = sourceToOutput.find(sourceVertex);
      if (sourceFound == sourceToOutput.end()) {
        continue;
      }
      const auto edgeKey = surface_cell_source_edge_key(
          sourceVertex, nextSourceVertex,
          static_cast<std::size_t>(mesh.V.rows()));
      const auto subdivisions = subdivisionsBySourceEdge.find(edgeKey);
      if (subdivisions == subdivisionsBySourceEdge.end()) {
        outputLoop.push_back(sourceFound->second);
        boundaryVertices.insert(sourceFound->second);
        continue;
      }
      for (int subdivision = 0; subdivision < subdivisions->second;
           ++subdivision) {
        const int outputVertex = source_edge_vertex(
            sourceVertex, nextSourceVertex, subdivision, subdivisions->second,
            -1);
        if (outputVertex < 0) {
          result.failure = "MissingSourceBoundarySubdivisionProvenance";
          return result;
        }
        outputLoop.push_back(outputVertex);
        boundaryVertices.insert(outputVertex);
      }
    }
    if (!outputLoop.empty()) {
      result.mesh.boundaryLoops.push_back(std::move(outputLoop));
    }
  }
  result.mesh.boundaryVertices.assign(boundaryVertices.begin(),
                                      boundaryVertices.end());
  result.success = !result.mesh.quads.empty();
  if (!result.success) {
    result.failure = "EmptySourceGridRecovery";
  }
  return result;
}

} // namespace directional::pipeline

namespace directional::pipeline {

SourceGridRecoveryTargetSizeResult
make_source_grid_recovery_target_size(
    const Eigen::MatrixXd &sourceVertices,
    const Eigen::MatrixXi &sourceFaces,
    const Eigen::MatrixXd &outputVertices,
    const Eigen::MatrixXi &outputQuads,
    const std::vector<geometry::SurfacePoint> &outputProvenance,
    const double requestedTargetSize,
    const double maxRelaxationRatio) {
  SourceGridRecoveryTargetSizeResult result;
  if (sourceVertices.rows() == 0 || sourceVertices.cols() != 3 ||
      sourceFaces.cols() != 3 || outputVertices.cols() != 3 ||
      outputQuads.cols() != 4 || outputQuads.rows() == 0 ||
      outputProvenance.size() <
          static_cast<std::size_t>(outputVertices.rows()) ||
      !(requestedTargetSize > 0.0) ||
      !std::isfinite(requestedTargetSize) ||
      !(maxRelaxationRatio >= 1.0) ||
      !std::isfinite(maxRelaxationRatio)) {
    result.failure = "InvalidSourceGridRecoveryTargetInput";
    return result;
  }

  const int sourceVertexCount = static_cast<int>(sourceVertices.rows());
  Eigen::VectorXd minimumIncidentEdge = Eigen::VectorXd::Constant(
      sourceVertexCount, std::numeric_limits<double>::infinity());
  Eigen::VectorXd maximumIncidentEdge = Eigen::VectorXd::Zero(sourceVertexCount);
  std::set<std::pair<int, int>> visitedEdges;

  const auto accumulate_at_point = [&](const geometry::SurfacePoint &point,
                                       const double edgeLength) {
    if (!point.valid() || point.face < 0 || point.face >= sourceFaces.rows() ||
        !point.barycentric.allFinite()) {
      return false;
    }
    bool supported = false;
    for (int corner = 0; corner < 3; ++corner) {
      if (point.barycentric(corner) <= 1.0e-10) {
        continue;
      }
      const int sourceVertex = sourceFaces(point.face, corner);
      if (sourceVertex < 0 || sourceVertex >= sourceVertexCount) {
        return false;
      }
      minimumIncidentEdge(sourceVertex) =
          std::min(minimumIncidentEdge(sourceVertex), edgeLength);
      maximumIncidentEdge(sourceVertex) =
          std::max(maximumIncidentEdge(sourceVertex), edgeLength);
      supported = true;
    }
    return supported;
  };

  for (int face = 0; face < outputQuads.rows(); ++face) {
    for (int corner = 0; corner < 4; ++corner) {
      const int first = outputQuads(face, corner);
      const int second = outputQuads(face, (corner + 1) % 4);
      if (first < 0 || second < 0 || first >= outputVertices.rows() ||
          second >= outputVertices.rows() || first == second) {
        result.failure = "InvalidSourceGridRecoveryOutputEdge";
        return result;
      }
      const std::pair<int, int> edge =
          first < second ? std::pair<int, int>{first, second}
                         : std::pair<int, int>{second, first};
      if (!visitedEdges.insert(edge).second) {
        continue;
      }
      const double edgeLength =
          (outputVertices.row(first) - outputVertices.row(second)).norm();
      if (!(edgeLength > 1.0e-12) || !std::isfinite(edgeLength) ||
          !accumulate_at_point(
              outputProvenance[static_cast<std::size_t>(first)], edgeLength) ||
          !accumulate_at_point(
              outputProvenance[static_cast<std::size_t>(second)], edgeLength)) {
        result.failure = "InvalidSourceGridRecoveryOutputProvenance";
        return result;
      }
    }
  }

  // The final validator accepts edge-size ratios in [0.5, 2.0]. Keep a small
  // numerical margin so interpolation of source-vertex targets cannot land
  // exactly on a rejection threshold. This is a topology-feasibility
  // projection, not an unconditional validator bypass: requests requiring a
  // larger relaxation than the configured bound remain rejected.
  constexpr double kMinimumAcceptedSizeRatio = 0.55;
  constexpr double kMaximumAcceptedSizeRatio = 1.90;
  result.targetSize =
      Eigen::VectorXd::Constant(sourceVertexCount, requestedTargetSize);
  for (int sourceVertex = 0; sourceVertex < sourceVertexCount; ++sourceVertex) {
    if (!(maximumIncidentEdge(sourceVertex) > 0.0) ||
        !std::isfinite(minimumIncidentEdge(sourceVertex))) {
      continue;
    }
    const double minimumFeasible =
        maximumIncidentEdge(sourceVertex) / kMaximumAcceptedSizeRatio;
    const double maximumFeasible =
        minimumIncidentEdge(sourceVertex) / kMinimumAcceptedSizeRatio;
    if (!(minimumFeasible <= maximumFeasible) ||
        !(maximumFeasible > 0.0) || !std::isfinite(minimumFeasible) ||
        !std::isfinite(maximumFeasible)) {
      result.failure = "IncompatibleSourceGridRecoveryEdgeScales";
      return result;
    }
    const double effectiveTarget =
        std::clamp(requestedTargetSize, minimumFeasible, maximumFeasible);
    result.targetSize(sourceVertex) = effectiveTarget;
    const double relaxation = std::max(
        effectiveTarget / requestedTargetSize,
        requestedTargetSize / effectiveTarget);
    result.maxRelaxationRatio =
        std::max(result.maxRelaxationRatio, relaxation);
  }

  result.relaxed = result.maxRelaxationRatio > 1.0 + 1.0e-12;
  result.valid = result.targetSize.allFinite() &&
                 result.targetSize.minCoeff() > 0.0 &&
                 result.maxRelaxationRatio <= maxRelaxationRatio + 1.0e-12;
  if (!result.valid) {
    result.failure = "SourceGridRecoveryTargetRelaxationExceeded";
  }
  return result;
}

} // namespace directional::pipeline

namespace directional::pipeline {

namespace {

using remesh_pipeline_detail::SurfaceCellComponentStageProducts;

// Shared default for failure exits without a locus. A `= {}` default would
// build a separate locus object in the caller's frame at every call site.
const SurfaceCellFailureLocusDiagnostics &no_surface_cell_failure_locus() {
  static const SurfaceCellFailureLocusDiagnostics none{};
  return none;
}

// Feature map and authoritative rails of one whole mesh. The strict SurfaceCells
// route builds them before field extraction and hands them to the stage that
// used to build them. A feature-map exception is held here and rethrown, and a
// rail rejection is read there, both at that stage, so failure order is kept.
struct SurfaceCellFeatureRailStage {
  std::exception_ptr featureMapError;
  geometry::AdaptiveFeatureMap featureMap;
  double featureSeconds = 0.0;
  // Set whenever featureMapError is not set.
  std::optional<SurfaceCellRailBuildResult> railBuild;
};

SurfaceCellFeatureRailStage
build_surface_cell_feature_rail_stage(const TriMesh &meshWhole,
                                      const RemeshOptions &options) {
  SurfaceCellFeatureRailStage stage;
  const auto featureStart = RemeshPipelineClock::now();
  try {
    stage.featureMap = geometry::AdaptiveFeatureMapBuilder::build(
        meshWhole.V, meshWhole.F,
        options.featureAlign ? options.featureMap
                             : options.surfaceCells.featureMap);
  } catch (...) {
    stage.featureMapError = std::current_exception();
    return stage;
  }
  stage.featureSeconds =
      static_cast<double>(std::chrono::duration_cast<std::chrono::microseconds>(
          RemeshPipelineClock::now() - featureStart)
          .count()) /
      1.0e6;
  stage.railBuild = build_authoritative_surface_cell_rails(meshWhole, stage.featureMap);
  return stage;
}

SurfaceCellFailureLocusDiagnostics
exact_field_locus(const TriMesh &meshWhole, std::optional<std::size_t> face,
                  std::optional<std::size_t> edge,
                  std::optional<std::size_t> vertex) {
  SurfaceCellFailureLocusDiagnostics locus;
  if (face) {
    locus.sourceFace = std::array<std::size_t, 3>{
        static_cast<std::size_t>(meshWhole.F(*face, 0)),
        static_cast<std::size_t>(meshWhole.F(*face, 1)),
        static_cast<std::size_t>(meshWhole.F(*face, 2))};
  }
  if (edge) {
    locus.sourceEdge = std::array<std::size_t, 2>{
        static_cast<std::size_t>(meshWhole.EV(*edge, 0)),
        static_cast<std::size_t>(meshWhole.EV(*edge, 1))};
  }
  locus.sourceVertex = vertex;
  return locus;
}

// Field of the strict SurfaceCells route, from the exact chain: the sweep over
// the HardFeature rails, the vertex index numerators, then the import with
// combing. Boundary rails and soft features are not passed to the sweep, so they
// do not constrain this field. A failed rail stage passes no hard rails; the
// stage that reads it then reports the same rail failure as before.
struct ExactSurfaceCellFieldOutcome {
  std::optional<fields::CrossFieldResult> field;
  SurfaceCellFailureCode refusal = SurfaceCellFailureCode::None;
  SurfaceCellFailureLocusDiagnostics locus;
};

ExactSurfaceCellFieldOutcome
extract_exact_surface_cell_cross_field(const TriMesh &meshWhole,
                                       const SurfaceCellFeatureRailStage &stage) {
  ExactSurfaceCellFieldOutcome outcome;
  authority::ExactCrossSweepConstraints constraints;
  if (!stage.featureMapError && stage.railBuild) {
    if (const SurfaceCellRailBuildProduct *product =
            stage.railBuild->produced_product()) {
      for (const geometry::SurfaceCellRail &rail : product->rails) {
        if (rail.kind == geometry::SurfaceCellRailKind::HardFeature) {
          constraints.hardRails.push_back(
              authority::ExactHardRail{rail.id, rail.sourceEdges});
        }
      }
    }
  }

  const authority::ExactCrossSweepResult sweep =
      authority::sweep_exact_cross_field(meshWhole, constraints,
                                         authority::ExactCrossSweepOptions{});
  if (!sweep.ok()) {
    const authority::ExactCrossSweepFailure &failure = sweep.failure();
    outcome.refusal =
        failure.code == authority::ExactCrossSweepErrorCode::HardRailEdgeNotInMesh
            ? SurfaceCellFailureCode::InvalidRailTopology
            : SurfaceCellFailureCode::ExactCrossFieldRefused;
    outcome.locus = exact_field_locus(meshWhole, failure.face, failure.edge,
                                      failure.vertex);
    return outcome;
  }

  const authority::ExactVertexIndexResult indices =
      authority::exact_vertex_index_numerators(meshWhole, sweep.value());
  if (!indices.ok()) {
    const authority::ExactCrossIndexFailure &failure = indices.failure();
    outcome.refusal = SurfaceCellFailureCode::ExactCrossFieldRefused;
    outcome.locus = exact_field_locus(meshWhole, failure.face, std::nullopt,
                                      failure.vertex);
    return outcome;
  }

  const authority::ExactCrossImportResult imported =
      authority::import_exact_cross_field(meshWhole, sweep.value(),
                                          indices.value(), true);
  if (!imported.ok()) {
    const authority::ExactCrossImportFailure &failure = imported.failure();
    outcome.refusal =
        failure.code == authority::ExactCrossImportErrorCode::ExactImportDisagreement
            ? SurfaceCellFailureCode::ExactCrossFieldDisagreement
            : SurfaceCellFailureCode::ExactCrossFieldRefused;
    outcome.locus = exact_field_locus(meshWhole, std::nullopt, failure.edge,
                                      failure.vertex);
    return outcome;
  }
  outcome.field = imported.value();
  return outcome;
}

// The one way to build a surface-cell refusal: it records the terminal failure
// and, when none is recorded yet, the original failure, then applies the
// fallback policy (input mesh, or a rejected result).
RemeshResult finish_surface_cell_refusal(
    RemeshResultBuilder &result, const TriMesh &meshWhole,
    const RemeshOptions &options, const SurfaceCellFailureCode code,
    const std::string &stage, const std::string &detailCode,
    const SurfaceCellFailureLocusDiagnostics &locus, const bool crossFieldAccepted) {
  const std::string failureCode = surface_cell_failure_code_name(code);
  const std::string backend = remesh_backend_name(RemeshBackend::SurfaceCells);
  result.diagnostics.remeshBackend = backend;
  result.diagnostics.requestedBackend = backend;
  result.diagnostics.executedBackend = backend;
  result.diagnostics.terminalFailureCode = failureCode;
  result.diagnostics.terminalFailureStage = stage;
  result.diagnostics.terminalFailureDetailCode = detailCode;
  result.diagnostics.terminalFailureLocus = locus;
  const std::string noneFailure = surface_cell_failure_code_name(
      SurfaceCellFailureCode::None);
  if (result.diagnostics.originalSurfaceCellFailureCode.empty() ||
      result.diagnostics.originalSurfaceCellFailureCode == noneFailure) {
    result.diagnostics.originalSurfaceCellFailureCode = failureCode;
    result.diagnostics.originalSurfaceCellFailureStage = stage;
    result.diagnostics.originalSurfaceCellFailureDetailCode = detailCode;
    result.diagnostics.originalSurfaceCellFailureLocus = locus;
  }

  if (options.surfaceCells.fallbackPolicy ==
      SurfaceCellFallbackPolicy::ReturnInputMesh) {
    result.vertices = meshWhole.V;
    result.faces = meshWhole.F;
    result.degrees =
        Eigen::VectorXi::Constant(meshWhole.F.rows(), static_cast<int>(meshWhole.F.cols()));
    result.diagnostics.executedBackend = "InputMesh";
    result.diagnostics.remeshBackend = result.diagnostics.executedBackend;
    result.diagnostics.surfaceCellFallbackAttempted = true;
    result.diagnostics.surfaceCellFallbackCause = failureCode;
    result.diagnostics.surfaceCellReturnedInputMeshFallback = true;
    result.diagnostics.surfaceCellOutputOrigin =
        SurfaceCellOutputOrigin::InputMeshFallback;
    result.diagnostics.terminalFailureCode =
        surface_cell_failure_code_name(SurfaceCellFailureCode::None);
    result.diagnostics.terminalFailureStage.clear();
    result.diagnostics.terminalFailureDetailCode = "None";
    result.diagnostics.terminalFailureLocus = {};
    result.diagnostics.surfaceCellRemeshOccurred = false;
    record_face_degree_histogram(result);
    return std::move(result).finish_produced(RemeshProductKind::InputMeshFallback,
                                             crossFieldAccepted);
  }

  RemeshFailure failure;
  failure.kind = RemeshFailureKind::SurfaceCellRejected;
  failure.surfaceCellFailure = code;
  failure.stage = stage;
  failure.crossFieldAccepted = crossFieldAccepted;
  return std::move(result).finish_rejected(std::move(failure));
}

// Refusal of the strict route before any stage ran.
RemeshResult reject_surface_cells_before_stages(
    const TriMesh &meshWhole, const RemeshOptions &options,
    const SurfaceCellFailureCode code, const std::string &stage,
    const SurfaceCellFailureLocusDiagnostics &locus) {
  RemeshResultBuilder result;
  return finish_surface_cell_refusal(result, meshWhole, options, code, stage,
                                     "None", locus, false);
}

enum class CrossFieldOrigin : std::uint8_t {
  /// Rays finalized internally from a raw cross field. Records are generated exactly.
  RawRays,
  /// A caller's CrossFieldResult. Its matching and singularities are checked, never generated.
  CallerResult,
  /// Exact field already imported by extract_exact_surface_cell_cross_field. Not imported again.
  ExactMeshChain,
};

const char *prescribed_field_code_name(const authority::PrescribedFieldErrorCode code) {
  switch (code) {
  case authority::PrescribedFieldErrorCode::InvalidShape: return "InvalidShape";
  case authority::PrescribedFieldErrorCode::NonFiniteInput: return "NonFiniteInput";
  case authority::PrescribedFieldErrorCode::DegenerateFace: return "DegenerateFace";
  case authority::PrescribedFieldErrorCode::ZeroRay: return "ZeroRay";
  case authority::PrescribedFieldErrorCode::NonTangentRay: return "NonTangentRay";
  case authority::PrescribedFieldErrorCode::ZeroProjection: return "ZeroProjection";
  case authority::PrescribedFieldErrorCode::RayOrderInvalid: return "RayOrderInvalid";
  case authority::PrescribedFieldErrorCode::SignRuleViolated: return "SignRuleViolated";
  case authority::PrescribedFieldErrorCode::MagnitudeExceeded: return "MagnitudeExceeded";
  }
  return "UnknownFieldCode";
}

const char *prescribed_record_code_name(const authority::PrescribedRecordErrorCode code) {
  switch (code) {
  case authority::PrescribedRecordErrorCode::InvalidShape: return "InvalidShape";
  case authority::PrescribedRecordErrorCode::NonFiniteVertex: return "NonFiniteVertex";
  case authority::PrescribedRecordErrorCode::TangentRayRefused: return "TangentRayRefused";
  case authority::PrescribedRecordErrorCode::MissingMatchingRecord: return "MissingMatchingRecord";
  case authority::PrescribedRecordErrorCode::DuplicateMatchingRecord: return "DuplicateMatchingRecord";
  case authority::PrescribedRecordErrorCode::UnexpectedMatchingRecord: return "UnexpectedMatchingRecord";
  case authority::PrescribedRecordErrorCode::MatchingFaceMismatch: return "MatchingFaceMismatch";
  case authority::PrescribedRecordErrorCode::InvalidMatchingLabel: return "InvalidMatchingLabel";
  case authority::PrescribedRecordErrorCode::PrescribedMatchingMismatch: return "PrescribedMatchingMismatch";
  case authority::PrescribedRecordErrorCode::DuplicateSingularityRecord: return "DuplicateSingularityRecord";
  case authority::PrescribedRecordErrorCode::UnexpectedSingularityRecord: return "UnexpectedSingularityRecord";
  case authority::PrescribedRecordErrorCode::PrescribedSingularityMismatch: return "PrescribedSingularityMismatch";
  case authority::PrescribedRecordErrorCode::IndexRefused: return "IndexRefused";
  }
  return "UnknownRecordCode";
}

/** A strict import refusal as the pipeline's failure code, a detail string and the refused rows. */
struct StrictCrossFieldRefusal {
  SurfaceCellFailureCode code = SurfaceCellFailureCode::ExactCrossFieldRefused;
  std::string detail;
  std::optional<std::size_t> face;
  std::optional<std::size_t> edge;
  std::optional<std::size_t> vertex;
};

StrictCrossFieldRefusal
strict_cross_field_refusal(const authority::StrictCrossFieldFailure &failure) {
  StrictCrossFieldRefusal refusal;
  refusal.face = failure.face;
  std::string name;
  switch (failure.code) {
  case authority::StrictCrossFieldErrorCode::MissingMatching:
    refusal.code = SurfaceCellFailureCode::MissingMatching;
    name = "MissingMatching";
    break;
  case authority::StrictCrossFieldErrorCode::MissingSingularities:
    refusal.code = SurfaceCellFailureCode::MissingSingularities;
    name = "MissingSingularities";
    break;
  case authority::StrictCrossFieldErrorCode::InvalidResultShape:
    name = "InvalidResultShape";
    break;
  case authority::StrictCrossFieldErrorCode::RepresentativeRefused:
    name = "RepresentativeRefused";
    break;
  case authority::StrictCrossFieldErrorCode::InvalidRays:
    name = "InvalidRays";
    if (failure.field) {
      name += "/";
      name += prescribed_field_code_name(failure.field->code);
      refusal.face = failure.field->face;
    }
    break;
  case authority::StrictCrossFieldErrorCode::InvalidRecords:
    name = "InvalidRecords";
    if (failure.record) {
      name += "/";
      name += prescribed_record_code_name(failure.record->code);
      refusal.face = failure.record->face;
      refusal.edge = failure.record->edge;
      refusal.vertex = failure.record->vertex;
    }
    break;
  }
  refusal.detail = "strict-import " + name;
  if (refusal.face) refusal.detail += " face " + std::to_string(*refusal.face);
  if (refusal.edge) refusal.detail += " edge " + std::to_string(*refusal.edge);
  if (refusal.vertex) refusal.detail += " vertex " + std::to_string(*refusal.vertex);
  return refusal;
}

} // namespace

RemeshResult
remesh_from_raw_cross_field_impl_with_stage_products(
    const TriMesh &meshWhole, const Eigen::MatrixXd &rawCrossField,
    const RemeshOptions &options,
    const fields::CrossFieldResult *authoritativeCrossField,
    SurfaceCellComponentStageProducts *componentProducts,
    const SurfaceCellFeatureRailStage *prebuiltStage,
    const CrossFieldOrigin origin) {
  using Clock = RemeshPipelineClock;
  const auto pipelineStart = Clock::now();
  auto phaseStart = pipelineStart;
  if (options.backend == RemeshBackend::SurfaceCells ||
      options.surfaceCells.enabled) {
    RemeshResultBuilder result;
    fields::CrossFieldResult crossFieldProduct;
    std::optional<geometry::SourceTopologyRegions> sourceTopologyRegionsProduct;
    std::optional<authority::FieldTransportAtlas> fieldTransportAtlasProduct;
    std::optional<geometry::FieldAlignedCurveNetwork> fieldAlignedNetworkProduct;
    std::optional<geometry::SurfaceCutGraph> surfaceCutGraphProduct;
    std::optional<geometry::GlobalTopologyPlan> globalTopologyPlanProduct;
    std::optional<geometry::GlobalConformityBaselinePlan>
        globalConformityBaselineProduct;
    std::vector<geometry::PureQuadMesh> completedPatchesProduct;
    bool sourceGridRecoveryUsedProduct = false;
    Eigen::VectorXd sourceGridRecoveryTargetSizeProduct;
    bool hasSourceGridRecoveryTargetSizeProduct = false;
    bool sourceGridRecoveryTargetSizeRelaxedProduct = false;
    double sourceGridRecoveryTargetSizeMaxRelaxationRatioProduct = 1.0;
    std::optional<geometry::SurfaceOptimizationResult> optimizationProduct;
    std::optional<geometry::SurfaceFinalValidationReport> validationProduct;
    const bool retainRequested =
        options.surfaceCells.retainIntermediateGeometry;
    const bool retainForExecution =
        retainRequested || options.surfaceCells.injectFailureAfterStage >= 0;
    result.diagnostics.remeshBackend =
        remesh_backend_name(RemeshBackend::SurfaceCells);
    result.diagnostics.requestedBackend =
        remesh_backend_name(RemeshBackend::SurfaceCells);
    result.diagnostics.executedBackend =
        remesh_backend_name(RemeshBackend::SurfaceCells);
    result.diagnostics.surfaceCellFallbackPolicy =
        surface_cell_fallback_policy_name(options.surfaceCells.fallbackPolicy);
    result.diagnostics.surfaceCellOutputOrigin = SurfaceCellOutputOrigin::None;
    result.surfaceCellContext.sourceMesh = meshWhole;
    result.surfaceCellContext.hasSourceMesh = true;
    std::vector<std::string> completedSurfaceCellStages;
    std::map<std::string, std::uint64_t> liveOwnedBytesByStage;
    bool crossFieldAccepted = false;
    auto record_memory_ownership = [&](const std::string &stage,
                                       const std::string &action,
                                       const std::uint64_t logicalPayloadBytes,
                                       const std::uint64_t retainedCapacityBytes) {
      if (action == "release" || retainedCapacityBytes == 0U) {
        liveOwnedBytesByStage.erase(stage);
      } else {
        liveOwnedBytesByStage[stage] = retainedCapacityBytes;
      }
      std::uint64_t simultaneousOwnedBytes = 0U;
      for (const auto &[liveStage, bytes] : liveOwnedBytesByStage) {
        (void)liveStage;
        simultaneousOwnedBytes += bytes;
      }
      SurfaceCellMemoryOwnershipEvent event;
      event.stage = stage;
      event.action = action;
      event.logicalPayloadBytes = logicalPayloadBytes;
      event.retainedCapacityBytes = retainedCapacityBytes;
      event.simultaneousOwnedBytes = simultaneousOwnedBytes;
      result.surfaceCellContext.memoryOwnershipTimeline.push_back(event);
      result.diagnostics.surfaceCellMemoryOwnershipTimeline.push_back(
          std::move(event));
      result.surfaceCellContext.estimatedPeakSimultaneousOwnedBytes = std::max(
          result.surfaceCellContext.estimatedPeakSimultaneousOwnedBytes,
          simultaneousOwnedBytes);
      result.diagnostics.surfaceCellEstimatedPeakSimultaneousOwnedBytes =
          result.surfaceCellContext.estimatedPeakSimultaneousOwnedBytes;
    };
    auto update_overall_pipeline_time = [&]() {
      set_overall_pipeline_time(result, pipelineStart);
    };
    auto preserve_completed_debug_artifacts = [&]() {
      result.diagnostics.surfaceCellDebugArtifactsPreserved =
          options.surfaceCells.preserveDebugArtifacts;
      if (options.surfaceCells.preserveDebugArtifacts) {
        result.diagnostics.surfaceCellDebugArtifacts =
            completedSurfaceCellStages;
      } else {
        result.diagnostics.surfaceCellDebugArtifacts.clear();
      }
    };
    auto clear_unrequested_intermediate_context = [&]() {
      if (retainRequested) return;

      result.surfaceCellContext.productSnapshots.traceNetwork =
          geometry::SurfaceCellNetwork{};
      result.surfaceCellContext.hasTraceNetwork = false;
      result.surfaceCellContext.productSnapshots.flowRepArcs =
          std::vector<geometry::FlowRepArc>{};
      result.surfaceCellContext.productSnapshots.flowRepNetwork =
          geometry::FlowRepSparseNetwork{};
      result.surfaceCellContext.hasFlowRepNetwork = false;
      result.surfaceCellContext.productSnapshots.embeddedArrangementArcs =
          std::vector<geometry::SurfaceArrangementArc>{};
      result.surfaceCellContext.hasEmbeddedArrangementArcs = false;
      result.surfaceCellContext.productSnapshots.arrangement = geometry::SurfaceCellComplex{};
      result.surfaceCellContext.hasArrangement = false;
      result.surfaceCellContext.productSnapshots.occurrenceComplex.reset();
      result.surfaceCellContext.productSnapshots.quotientProduct.reset();
      result.surfaceCellContext.productSnapshots.sourceAttachedGeometry.reset();

      result.surfaceCellContext.tracingCurrentOwnedBytes = 0U;
      result.surfaceCellContext.flowRepCurrentOwnedBytes = 0U;
      result.surfaceCellContext.arrangementCurrentOwnedBytes = 0U;
      result.surfaceCellContext.tracingRetainedCapacityBytes = 0U;
      result.surfaceCellContext.flowRepRetainedCapacityBytes = 0U;
      result.surfaceCellContext.arrangementRetainedCapacityBytes = 0U;
      result.diagnostics.surfaceCellTracingCurrentOwnedBytes = 0U;
      result.diagnostics.surfaceCellFlowRepCurrentOwnedBytes = 0U;
      result.diagnostics.surfaceCellArrangementCurrentOwnedBytes = 0U;
      result.diagnostics.surfaceCellTracingRetainedCapacityBytes = 0U;
      result.diagnostics.surfaceCellFlowRepRetainedCapacityBytes = 0U;
      result.diagnostics.surfaceCellArrangementRetainedCapacityBytes = 0U;
    };
    auto fail_surface_cells = [&](
                                  const SurfaceCellFailureCode code,
                                  const std::string &stage,
                                  const std::string &detailCode = "None",
                                  const SurfaceCellFailureLocusDiagnostics &locus =
                                      no_surface_cell_failure_locus())
        -> RemeshResult {
      const std::string failureCode = surface_cell_failure_code_name(code);
      result.vertices.resize(0, 3);
      result.faces.resize(0, 0);
      result.degrees.resize(0);
      result.outputVertexProvenance.clear();
      result.outputVertexLineage.clear();
      result.outputQuadLineage.clear();

      result.diagnostics.surfaceCellFallbackCause.clear();
      result.diagnostics.surfaceCellFallbackAttempted = false;
      result.diagnostics.surfaceCellUsedLegacyFallback = false;
      result.diagnostics.surfaceCellReturnedInputMeshFallback = false;
      result.diagnostics.surfaceCellOutputOrigin = SurfaceCellOutputOrigin::None;
      result.diagnostics.surfaceCellRemeshOccurred = false;
      if (!result.diagnostics.surfaceCellStageLineage.empty()) {
        SurfaceCellStageLineage &lineage =
            result.diagnostics.surfaceCellStageLineage.back();
        if (lineage.stage == stage) {
          lineage.terminalFailureCode = failureCode;
          lineage.terminalFailureStage = stage;
          lineage.consumedByNextStage = false;
          lineage.consumptionKind = SurfaceCellConsumptionKind::None;
        }
      }
      clear_unavailable_surface_cell_counts(result.diagnostics);
      preserve_completed_debug_artifacts();
      update_overall_pipeline_time();
      clear_unrequested_intermediate_context();
      return finish_surface_cell_refusal(result, meshWhole, options, code, stage,
                                         detailCode, locus, crossFieldAccepted);
    };
    if (authoritativeCrossField != nullptr) {
      crossFieldProduct = *authoritativeCrossField;
    } else {
      try {
        crossFieldProduct =
            finalize_surface_cell_raw_cross_field(meshWhole, rawCrossField);
      } catch (const std::invalid_argument &) {
        return fail_surface_cells(
            SurfaceCellFailureCode::InvalidFieldDimensions,
            "cross-field-validation");
      } catch (const std::runtime_error &) {
        return fail_surface_cells(SurfaceCellFailureCode::MissingMatching,
                                  "cross-field-validation");
      }
    }
    normalize_surface_cell_cross_field_directions(crossFieldProduct);
    auto make_identity = [](const std::string &type,
                            const std::uint64_t hash,
                            const std::size_t count) {
      return make_surface_cell_identity(type, hash, count);
    };
    auto record_surface_cell_stage = [&](const std::string &stage,
                                         const SurfaceCellObjectIdentity &input,
                                         const SurfaceCellObjectIdentity &output,
                                         const bool available,
                                         const double durationSeconds) {
      SurfaceCellStageLineage lineage;
      lineage.stage = stage;
      lineage.inputObject = input;
      lineage.outputObject = output;
      lineage.inputObjectHash = surface_cell_identity_label(input);
      lineage.outputObjectHash = surface_cell_identity_label(output);
      lineage.objectCount = output.elementCount;
      lineage.available = available;
      lineage.noOp = input.structuralHash == output.structuralHash &&
                     input.type == output.type;
      lineage.durationSeconds = durationSeconds;
      result.diagnostics.surfaceCellStageLineage.push_back(lineage);
      record_surface_cell_context_product(result.surfaceCellContext, stage,
                                          output, available);
    };
    auto set_last_semantic_digest = [&](const std::uint64_t digest) {
      result.diagnostics.surfaceCellStageLineage.back().semanticDigest = digest;
    };
    auto mark_stage_consumed = [&](const std::string &stage,
                                   const SurfaceCellObjectIdentity &identity,
                                   const SurfaceCellConsumptionKind kind) {
      for (SurfaceCellStageLineage &lineage :
           result.diagnostics.surfaceCellStageLineage) {
        if (lineage.stage != stage) {
          continue;
        }
        const bool identityMatches =
            lineage.outputObject.structuralHash == identity.structuralHash &&
            lineage.outputObject.type == identity.type;
        lineage.consumedByNextStage =
            identityMatches && kind != SurfaceCellConsumptionKind::None &&
            kind != SurfaceCellConsumptionKind::Discontinuous;
        lineage.consumptionKind = identityMatches
                                      ? kind
                                      : SurfaceCellConsumptionKind::Discontinuous;
        return;
      }
    };
    std::uint64_t sourceHash = structural_hash_seed("source");
    hash_matrix(sourceHash, meshWhole.V);
    hash_matrix(sourceHash, meshWhole.F);
    const SurfaceCellObjectIdentity sourceIdentity = make_identity(
        "source", sourceHash, static_cast<std::size_t>(meshWhole.F.rows()));
    record_surface_cell_context_product(
        result.surfaceCellContext, "source", sourceIdentity, true,
        stage_digest_source(meshWhole.V, meshWhole.F));
    auto record_cross_field_lineage = [&]() {
      result.surfaceCellContext.productSnapshots.crossField = crossFieldProduct;
      result.surfaceCellContext.productSnapshots.hasCrossField = true;
      result.surfaceCellContext.crossFieldHasMatching =
          crossFieldProduct.matchingComputed;
      result.surfaceCellContext.crossFieldHasSingularities =
          crossFieldProduct.singularitiesComputed;
      result.rawCrossField = crossFieldProduct.rawField;
      result.crossFieldMatching = crossFieldProduct.matching;
      result.crossFieldEffort = crossFieldProduct.effort;
      result.crossFieldSingularCycles =
          crossFieldProduct.singularCycles;
      result.crossFieldSingularIndices =
          crossFieldProduct.singularIndices;
      std::uint64_t crossFieldHash = structural_hash_seed("cross-field");
      hash_matrix(crossFieldHash, crossFieldProduct.rawField);
      hash_vector(crossFieldHash, crossFieldProduct.matching);
      hash_vector(crossFieldHash, crossFieldProduct.effort);
      hash_combine_u64(
          crossFieldHash,
          crossFieldProduct.edgeTransitions.size());
      for (const fields::CrossFieldEdgeTransition &transition :
           crossFieldProduct.edgeTransitions) {
        hash_combine_i64(crossFieldHash, transition.sourceEdge);
        hash_combine_i64(crossFieldHash, transition.sourceVertex0);
        hash_combine_i64(crossFieldHash, transition.sourceVertex1);
        hash_combine_i64(crossFieldHash, transition.firstFace);
        hash_combine_i64(crossFieldHash, transition.secondFace);
        hash_combine_i64(crossFieldHash, transition.matching);
        hash_combine_double(crossFieldHash, transition.effort);
      }
      hash_vector(crossFieldHash,
                  crossFieldProduct.singularCycles);
      hash_vector(crossFieldHash,
                  crossFieldProduct.singularIndices);
      hash_vector(crossFieldHash, crossFieldProduct.confidence);
      hash_vector(crossFieldHash,
                  crossFieldProduct.uncoveredFaces);
      hash_combine_i64(crossFieldHash,
                       crossFieldProduct.matchingComputed ? 1 : 0);
      hash_combine_i64(
          crossFieldHash,
          crossFieldProduct.singularitiesComputed ? 1 : 0);
      hash_combine_i64(crossFieldHash,
                       crossFieldProduct.confidenceComputed ? 1 : 0);
      hash_combine_i64(
          crossFieldHash,
          crossFieldProduct.uncoveredFacePolicyApplied ? 1 : 0);
      auto &debugProducts = result.surfaceCellContext.debugProducts;
      debugProducts.erase(
          std::remove_if(debugProducts.begin(), debugProducts.end(),
                         [](const SurfaceCellContextProductDebug &product) {
                           return product.name == "cross-field";
                         }),
          debugProducts.end());
      record_surface_cell_context_product(
          result.surfaceCellContext, "cross-field",
          make_identity("cross-field", crossFieldHash,
                        static_cast<std::size_t>(
                            crossFieldProduct.rawField.rows())),
          true);
    };
    record_cross_field_lineage();
    const SurfaceCellFailureCode crossFieldFailure =
        validate_surface_cell_cross_field(
            meshWhole, crossFieldProduct,
            options.surfaceCells);
    if (crossFieldFailure != SurfaceCellFailureCode::None) {
      return fail_surface_cells(crossFieldFailure, "cross-field-validation");
    }
    crossFieldAccepted = true;
    if (origin != CrossFieldOrigin::ExactMeshChain) {
      std::vector<std::array<double, 12>> rays(
          static_cast<std::size_t>(rawCrossField.rows()));
      for (Eigen::Index row = 0; row < rawCrossField.rows(); ++row) {
        for (Eigen::Index column = 0; column < 12; ++column) {
          rays[static_cast<std::size_t>(row)][static_cast<std::size_t>(column)] =
              rawCrossField(row, column);
        }
      }
      const authority::StrictCrossFieldResult strict =
          authority::import_strict_cross_field(
              meshWhole, rays,
              origin == CrossFieldOrigin::CallerResult ? &crossFieldProduct
                                                       : nullptr);
      if (!strict.ok()) {
        const StrictCrossFieldRefusal refusal =
            strict_cross_field_refusal(strict.failure());
        return fail_surface_cells(
            refusal.code, "cross-field-import", refusal.detail,
            exact_field_locus(meshWhole, refusal.face, refusal.edge,
                              refusal.vertex));
      }
      authority::apply_strict_cross_field_import(meshWhole, strict.value(),
                                                 crossFieldProduct);
      // The applied field is a changed product, so it passes the same checks again.
      const SurfaceCellFailureCode importedFailure =
          validate_surface_cell_cross_field(meshWhole, crossFieldProduct,
                                            options.surfaceCells);
      if (importedFailure != SurfaceCellFailureCode::None) {
        return fail_surface_cells(importedFailure, "cross-field-import-validation");
      }
      // The strict import verified every representative. Tracing gets them unless the caller
      // supplied its own (those were verified as given and stay as supplied). A bounded retry
      // publishes none, so tracing takes the binary64 inverse.
      if (!options.surfaceCells.boundedNumericRetry &&
          (origin == CrossFieldOrigin::RawRays ||
           !crossFieldProduct.exactFaceRepresentativesComputed)) {
        crossFieldProduct.exactFaceRepresentatives =
            strict.value().field.exactFaceRepresentatives;
        crossFieldProduct.exactFaceRepresentativesComputed = true;
      }
      result.surfaceCellContext.productSnapshots.crossFieldImport =
          std::make_shared<const authority::StrictCrossFieldImport>(strict.value());
      record_cross_field_lineage();
    }

    // Backstop for every origin, the exact mesh chain included: tracing reads representatives
    // that are present, one per face, and exactly tangent. The import verifies the ones it
    // derives or receives, so this refuses a cross field that reached tracing unverified.
    // A bounded retry without representatives has nothing to check here.
    const auto representativeRefusal =
        options.surfaceCells.boundedNumericRetry &&
                !crossFieldProduct.exactFaceRepresentativesComputed
            ? std::nullopt
            : authority::check_exact_face_representatives(meshWhole, crossFieldProduct);
    if (representativeRefusal) {
      return fail_surface_cells(
          SurfaceCellFailureCode::ExactCrossFieldRefused,
          "cross-field-representatives", representativeRefusal->code,
          exact_field_locus(meshWhole, representativeRefusal->face, std::nullopt,
                            std::nullopt));
    }

    SurfaceCellFeatureRailStage ownFeatureRailStage;
    if (prebuiltStage == nullptr) {
      ownFeatureRailStage =
          build_surface_cell_feature_rail_stage(meshWhole, options);
    }
    const SurfaceCellFeatureRailStage &featureRailStage =
        prebuiltStage != nullptr ? *prebuiltStage : ownFeatureRailStage;
    if (featureRailStage.featureMapError) {
      std::rethrow_exception(featureRailStage.featureMapError);
    }
    const geometry::AdaptiveFeatureMap &featureMap =
        featureRailStage.featureMap;
    result.diagnostics.surfaceCellFeatureSeconds =
        featureRailStage.featureSeconds;
    result.diagnostics.adaptiveFeatureMapSeconds =
        result.diagnostics.surfaceCellFeatureSeconds;
    result.diagnostics.surfaceCellFeatureCount = featureMap.edges.size();
    result.diagnostics.surfaceCellFeatureCountAvailable = true;
    copy_adaptive_feature_map_diagnostics(result.diagnostics, featureMap);
    result.surfaceCellContext.featureMap = featureMap;
    result.surfaceCellContext.hasFeatureMap = true;
    const std::uint64_t featureHash = hash_feature_map(featureMap);
    const SurfaceCellObjectIdentity featureIdentity = make_identity(
        "feature", featureHash, featureMap.edges.size());
    record_surface_cell_stage("feature", sourceIdentity, featureIdentity, true,
                              result.diagnostics.surfaceCellFeatureSeconds);
    set_last_semantic_digest(stage_digest_feature(featureMap));
    completedSurfaceCellStages.push_back("feature");
    const SurfaceCellRailBuildResult &railBuild = *featureRailStage.railBuild;
    if (railBuild.is_rejected()) {
      return fail_surface_cells(SurfaceCellFailureCode::InvalidRailTopology,
                                "feature");
    }
    const SurfaceCellRailBuildProduct *railProduct = railBuild.produced_product();
    if (railProduct == nullptr) {
      return fail_surface_cells(SurfaceCellFailureCode::InvalidRailTopology,
                                "feature");
    }
    const std::vector<geometry::SurfaceCellRail> &authoritativeRails =
        railProduct->rails;
    const std::set<authority::SourceEdgeTopologyKey> hardFeatureRailEdges =
        hard_feature_edge_keys_from_rails(
            authoritativeRails, static_cast<std::size_t>(meshWhole.V.rows()));
    result.surfaceCellContext.productSnapshots.authoritativeRails = authoritativeRails;
    result.surfaceCellContext.productSnapshots.hasAuthoritativeRails = true;
    const SurfaceCellObjectIdentity railsIdentity = make_identity(
        "rails", hash_surface_cell_rails(authoritativeRails),
        authoritativeRails.size());
    record_surface_cell_context_product(result.surfaceCellContext, "rails",
                                        railsIdentity, true);
    if (options.surfaceCells.injectFailureAfterStage == 0) {
      return fail_surface_cells(SurfaceCellFailureCode::InjectedStageFailure,
                                "feature");
    }
    const auto targetSizeStart = Clock::now();
    geometry::AdaptiveTargetSizeOptions targetSizeOptions =
        options.surfaceCells.targetSize;
    const geometry::AdaptiveTargetSizeOptions defaultTargetSizeOptions;
    if (targetSizeOptions.baseSize == defaultTargetSizeOptions.baseSize) {
      const double derivedBaseSize =
          derive_absolute_target_length(meshWhole.V, options);
      if (derivedBaseSize > 0.0 && std::isfinite(derivedBaseSize)) {
        targetSizeOptions.baseSize = derivedBaseSize;
      }
    }
    const geometry::AdaptiveTargetSizeResult targetSize =
        geometry::compute_adaptive_target_size(
            meshWhole.V, meshWhole.F, featureMap, targetSizeOptions,
            options.surfaceCells.thickness);
    result.diagnostics.adaptiveTargetSizeSeconds =
        static_cast<double>(std::chrono::duration_cast<std::chrono::microseconds>(
            Clock::now() - targetSizeStart)
            .count()) /
        1.0e6;
    result.diagnostics.surfaceCellMetricSeconds =
        result.diagnostics.adaptiveTargetSizeSeconds;
    result.diagnostics.surfaceCellMetricSampleCount =
        static_cast<std::size_t>(targetSize.targetSize.size());
    result.diagnostics.surfaceCellMetricSampleCountAvailable = true;
    copy_adaptive_target_size_diagnostics(result.diagnostics, targetSize);
    result.surfaceCellContext.metricField = targetSize;
    result.surfaceCellContext.hasMetricField = true;
    std::uint64_t metricHash = structural_hash_seed("metric");
    hash_combine_u64(metricHash, featureIdentity.structuralHash);
    hash_vector(metricHash, targetSize.targetSize);
    hash_vector(metricHash, targetSize.normalizedSalience);
    const SurfaceCellObjectIdentity metricIdentity = make_identity(
        "metric", metricHash, result.diagnostics.surfaceCellMetricSampleCount);
    mark_stage_consumed("feature", featureIdentity,
                        SurfaceCellConsumptionKind::Full);
    record_surface_cell_stage("metric", featureIdentity, metricIdentity, true,
                              result.diagnostics.surfaceCellMetricSeconds);
    completedSurfaceCellStages.push_back("metric");

    if (options.surfaceCells.injectFailureAfterStage == 1) {
      return fail_surface_cells(SurfaceCellFailureCode::InjectedStageFailure,
                                "metric");
    }

    const auto reliefStart = Clock::now();
    geometry::ReliefInput reliefInput;
    reliefInput.salience = targetSize.normalizedSalience;
    reliefInput.curvature = targetSize.curvature;
    reliefInput.density = targetSize.normalizedFeatureDensity;
    reliefInput.thickness = targetSize.thickness;
    reliefInput.patchEnergy = Eigen::VectorXd::Zero(meshWhole.V.rows());
    const geometry::ReliefOptions reliefOptions = options.surfaceCells.relief;
    const std::set<std::uint64_t> reliefHardFeatureRepresentation =
        relief_representation_edges(hardFeatureRailEdges);
    geometry::ReliefTopologyResult reliefTopology;
    try {
      const std::vector<ENumber> reliefValues =
          geometry::compute_salience_relief(reliefInput, reliefOptions);
      const geometry::ExactReliefOrder reliefOrder =
          geometry::build_exact_relief_order(meshWhole.V, reliefValues);
      reliefTopology = geometry::analyze_relief_topology(
          meshWhole.V, meshWhole.F, reliefOrder,
          reliefHardFeatureRepresentation, reliefOptions);
    } catch (const std::invalid_argument &) {
      // Invalid relief weights or threshold, or two vertices the exact order cannot separate.
      return fail_surface_cells(SurfaceCellFailureCode::UnsupportedInput,
                                "relief");
    }
    const std::set<authority::SourceEdgeTopologyKey> reliefBarrierEdges =
        relief_barrier_edges_from_topology(
            reliefTopology, static_cast<std::size_t>(meshWhole.V.rows()));
    std::set<authority::SourceEdgeTopologyKey> operationalBarrierEdges = hardFeatureRailEdges;
    operationalBarrierEdges.insert(reliefBarrierEdges.begin(),
                                   reliefBarrierEdges.end());
    geometry::ReliefRootSelectionOptions reliefRootOptions =
        options.surfaceCells.reliefRoots;
    reliefRootOptions.hardBarrierEdges =
        relief_representation_edges(operationalBarrierEdges);
    const geometry::ReliefRootSelectionResult reliefRootSelection =
        geometry::select_relief_roots(meshWhole.V, meshWhole.F, reliefTopology,
                                      targetSize.targetSize, reliefRootOptions);
    result.diagnostics.surfaceCellReliefSeconds =
        static_cast<double>(std::chrono::duration_cast<std::chrono::microseconds>(
            Clock::now() - reliefStart)
            .count()) /
        1.0e6;
    result.diagnostics.surfaceCellReliefPatchCount =
        reliefTopology.branches.size();
    result.diagnostics.surfaceCellReliefCountAvailable = true;
    result.surfaceCellContext.reliefResult = reliefTopology;
    result.surfaceCellContext.hasReliefResult = true;
    result.surfaceCellContext.reliefRootSelection = reliefRootSelection;
    result.surfaceCellContext.hasReliefRootSelection = true;
    result.surfaceCellContext.reliefBarrierEdges = reliefBarrierEdges;
    result.surfaceCellContext.hasReliefBarrierEdges = true;
    const std::uint64_t reliefHash = hash_relief_topology(reliefTopology);
    const SurfaceCellObjectIdentity reliefIdentity = make_identity(
        "relief", reliefHash, result.diagnostics.surfaceCellReliefPatchCount);
    mark_stage_consumed("metric", metricIdentity,
                        SurfaceCellConsumptionKind::Full);
    record_surface_cell_stage("relief", metricIdentity, reliefIdentity, true,
                              result.diagnostics.surfaceCellReliefSeconds);
    const SurfaceCellObjectIdentity reliefConsumptionIdentity = make_identity(
        "relief-consumption",
        hash_relief_operational_inputs(reliefRootSelection, reliefBarrierEdges),
        reliefRootSelection.roots.size() + reliefBarrierEdges.size());
    record_surface_cell_context_product(result.surfaceCellContext,
                                        "relief-consumption",
                                        reliefConsumptionIdentity, true);
    completedSurfaceCellStages.push_back("relief");
    if (options.surfaceCells.injectFailureAfterStage == 2) {
      return fail_surface_cells(SurfaceCellFailureCode::InjectedStageFailure,
                                "relief");
    }

    const auto tracingStart = Clock::now();
    const Eigen::MatrixXd &faceAxisX =
        crossFieldProduct.primaryDirections;
    const Eigen::MatrixXd &faceAxisY =
        crossFieldProduct.secondaryDirections;
    geometry::SurfaceCellTracingOptions tracingOptions;
    tracingOptions.authoritativeRails = authoritativeRails;
    const auto railProvenance = hard_rail_source_provenance_from_rails(
        authoritativeRails, static_cast<std::size_t>(meshWhole.V.rows()));
    if (!railProvenance.has_value()) {
      return fail_surface_cells(SurfaceCellFailureCode::InvalidRailTopology,
                                "feature");
    }
    tracingOptions.hardRailTerminalContacts = railProvenance->terminalContacts;
    tracingOptions.hardRailClosedChains = railProvenance->closedChains;
    tracingOptions.hardRailOpenChains = railProvenance->openChains;
    tracingOptions.hardFeatureEdges = hardFeatureRailEdges;
    tracingOptions.reliefRootVertices = reliefRootSelection.roots;
    tracingOptions.reliefRegionLabels = reliefRootSelection.labels;
    tracingOptions.reliefBarrierEdges = reliefBarrierEdges;
    tracingOptions.reliefBarriersEmbedded = false;
    tracingOptions.boundedNumericRetry = options.surfaceCells.boundedNumericRetry;
    if (!geometry::surface_cell_tracing_detail::
            source_surface_classifier_options_valid(
                options.surfaceCells.sourceClassifier)) {
      return fail_surface_cells(
          SurfaceCellFailureCode::InvalidClassifierOptions,
          "source-classification");
    }
    // Hard-feature rails already own topology-region/chart separation. They
    // are not isolation-sheet barriers; close-sheet classification and any
    // future explicit isolation barriers remain a separate authority domain.
    const std::set<authority::SourceEdgeTopologyKey> sourceIsolationBarrierEdges;
    const geometry::SourceSurfaceLabels sourceSurfaceLabels =
        geometry::surface_cell_tracing_detail::classify_source_surface_labels(
            meshWhole.V, meshWhole.F, sourceIsolationBarrierEdges,
            options.surfaceCells.sourceClassifier);
    result.surfaceCellContext.productSnapshots.sourceSurfaceLabels = sourceSurfaceLabels;
    result.surfaceCellContext.productSnapshots.hasSourceSurfaceLabels = true;
    std::uint64_t sourceLabelHash = structural_hash_seed("source-labels");
    hash_combine_i64(
        sourceLabelHash,
        options.surfaceCells.sourceClassifier.traverseUnmarkedSharpBends ? 1
                                                                         : 0);
    hash_combine_double(
        sourceLabelHash,
        options.surfaceCells.sourceClassifier.normalCompatibility);
    hash_combine_double(
        sourceLabelHash,
        options.surfaceCells.sourceClassifier.closeSheetRadiusMeanEdges);
    hash_combine_i64(
        sourceLabelHash,
        options.surfaceCells.sourceClassifier.geodesicExclusionDepth);
    hash_vector(sourceLabelHash, sourceSurfaceLabels.componentByFace);
    hash_vector(sourceLabelHash, sourceSurfaceLabels.localSheetByFace);
    record_surface_cell_context_product(
        result.surfaceCellContext, "source-labels",
        make_identity("source-labels", sourceLabelHash,
                      sourceSurfaceLabels.localSheetByFace.size()),
        true, stage_digest_source_labels(sourceSurfaceLabels));
    tracingOptions.sourceFaceComponents = sourceSurfaceLabels.componentByFace;
    tracingOptions.sourceFaceSheets = sourceSurfaceLabels.localSheetByFace;
    sourceTopologyRegionsProduct =
        geometry::surface_cell_tracing_detail::build_source_topology_regions(
            meshWhole.F, tracingOptions);
    if (!sourceTopologyRegionsProduct.has_value() ||
        !sourceTopologyRegionsProduct->matches_source_faces(
            meshWhole.F, static_cast<std::size_t>(meshWhole.V.rows()))) {
      return fail_surface_cells(
          SurfaceCellFailureCode::InvalidFieldTransportAtlas,
          "field-transport-atlas/source-authority");
    }
    result.surfaceCellContext.productSnapshots.sourceTopologyRegions =
        sourceTopologyRegionsProduct;
    tracingOptions.sourceAuthority = &*sourceTopologyRegionsProduct;

    const auto topology_edge_locus = [](
        const authority::SourceEdgeTopologyKey &edge) {
      return std::array<std::size_t, 2>{edge.first().index(),
                                        edge.second().index()};
    };
    const auto atlas_failure_locus = [&](
        const authority::FieldAtlasBuildError &error) {
      SurfaceCellFailureLocusDiagnostics locus;
      if (error.sourceVertex.has_value())
        locus.sourceVertex = error.sourceVertex->index();
      if (error.sourceEdge.has_value())
        locus.sourceEdge = topology_edge_locus(*error.sourceEdge);
      if (error.sourceFace.has_value() &&
          error.sourceFace->index() <
              static_cast<std::size_t>(meshWhole.F.rows())) {
        const Eigen::Index row =
            static_cast<Eigen::Index>(error.sourceFace->index());
        locus.sourceFace = std::array<std::size_t, 3>{
            static_cast<std::size_t>(meshWhole.F(row, 0)),
            static_cast<std::size_t>(meshWhole.F(row, 1)),
            static_cast<std::size_t>(meshWhole.F(row, 2))};
      }
      if (error.branch.has_value())
        locus.branch = static_cast<int>(error.branch->value());
      if (error.topologyRegion.has_value())
        locus.topologyRegion = error.topologyRegion->index();
      return locus;
    };
    const auto network_failure_locus = [&](
        const geometry::FieldAlignedCurveNetworkError &error,
        const authority::FieldTransportAtlas &atlas) {
      return remesh_pipeline_detail::
          project_field_aligned_curve_network_failure_locus(error, atlas);
    };
    const auto cut_graph_failure_locus = [&](
        const geometry::SurfaceCutGraphError &error) {
      return remesh_pipeline_detail::project_surface_cut_graph_failure_locus(
          error);
    };
    const auto topology_plan_failure_locus = [&](
        const geometry::GlobalTopologyPlanError &error) {
      return remesh_pipeline_detail::project_global_topology_plan_failure_locus(
          error);
    };

    authority::FieldTransportAtlasBuildResult atlasBuild =
        authority::FieldTransportAtlas::make(
            meshWhole, *sourceTopologyRegionsProduct, hardFeatureRailEdges,
            crossFieldProduct);
    if (!atlasBuild) {
      const authority::FieldAtlasBuildError &error = atlasBuild.error();
      result.surfaceCellContext.productSnapshots.fieldTransportAtlasError =
          error;
      std::ostringstream stage;
      stage << "field-transport-atlas/"
            << authority::field_atlas_build_error_code_name(error.code);
      if (error.sourceEdge.has_value()) {
        stage << ";sourceEdge=" << error.sourceEdge->first().index() << '-'
              << error.sourceEdge->second().index();
      }
      if (error.sourceFace.has_value()) {
        stage << ";sourceFace=" << error.sourceFace->index();
      }
      if (error.sourceVertex.has_value()) {
        stage << ";sourceVertex=" << error.sourceVertex->index();
      }
      if (error.topologyRegion.has_value()) {
        stage << ";topologyRegion=" << error.topologyRegion->index();
      }
      if (error.branch.has_value()) {
        stage << ";branch=" << static_cast<int>(error.branch->value());
      }
      if (error.incompleteCycleBasisReason.has_value()) {
        stage << ";incompleteCycleBasisReason="
              << authority::incomplete_cycle_basis_reason_name(
                     *error.incompleteCycleBasisReason);
      }
      for (std::size_t index = 0U;
           index < error.regionCycleBasisDiagnostics.size(); ++index) {
        const auto &row = error.regionCycleBasisDiagnostics[index];
        stage << ";cycleBasisRegion[" << index << "]={topologyRegion="
              << row.topologyRegion.index()
              << ",localMeshAvailable="
              << (row.localMeshAvailable ? "true" : "false")
              << ",bundleInitialized="
              << (row.bundleInitialized ? "true" : "false")
              << ",V=" << row.vertexCount << ",E=" << row.edgeCount
              << ",F=" << row.faceCount
              << ",eulerCharacteristic=" << row.eulerCharacteristic
              << ",boundaryLoopCount=" << row.boundaryLoopCount
              << ",genus=" << row.genus
              << ",interiorLocalVertexCount=" << row.interiorLocalVertexCount
              << ",expectedCycleCount=" << row.expectedCycleCount
              << ",cycleRows=" << row.cycleRowCount
              << ",cycleCurvatures=" << row.cycleCurvatureCount
              << ",innerAdjacencies=" << row.innerAdjacencyCount << '}';
      }
      for (std::size_t index = 0U;
           index < error.regionTransportDiagnostics.size(); ++index) {
        const auto &row = error.regionTransportDiagnostics[index];
        stage << ";transportRegion[" << index << "]={topologyRegion="
              << row.topologyRegion.index()
              << ",hardFeatureEdges=" << row.hardFeatureEdgeCount
              << ",barrierEdges=" << row.barrierEdgeCount
              << ",barrierVertices=" << row.barrierVertexCount
              << ",barrierComponents=" << row.barrierComponentCount
              << ",barrierChi=" << row.barrierEulerCharacteristic
              << ",boundaryBarrierVertices="
              << row.barrierRegionBoundaryVertexCount
              << ",barrierIncidentSingularities="
              << row.barrierIncidentSingularityCount
              << ",uncutChi=" << row.uncutEulerCharacteristic
              << ",cutChi=" << row.cutEulerCharacteristic
              << ",uncutBoundaryLoops=" << row.uncutBoundaryLoopCount
              << ",cutBoundaryLoops=" << row.cutBoundaryLoopCount << '}';
        for (std::size_t singularityIndex = 0U;
             singularityIndex < row.barrierIncidentSingularities.size();
             ++singularityIndex) {
          const auto &singularity =
              row.barrierIncidentSingularities[singularityIndex];
          stage << ";transportRegion[" << index
                << "].barrierSingularity[" << singularityIndex
                << "]={sourceVertex=" << singularity.sourceVertex.index()
                << ",indexNumerator=" << singularity.indexNumerator
                << ",barrierDegree=" << singularity.barrierDegree
                << ",transportStarComponents="
                << singularity.transportStarComponentCount << '}';
        }
      }
      return fail_surface_cells(
          SurfaceCellFailureCode::InvalidFieldTransportAtlas, stage.str(),
          authority::field_atlas_build_error_code_name(error.code),
          atlas_failure_locus(error));
    }
    fieldTransportAtlasProduct = std::move(atlasBuild.value());
    result.surfaceCellContext.productSnapshots.fieldTransportAtlas =
        fieldTransportAtlasProduct;
    tracingOptions.fieldTransportAtlas = &*fieldTransportAtlasProduct;
    auto fieldAlignedBuild = geometry::FieldAlignedCurveNetwork::make(
        meshWhole,
        *sourceTopologyRegionsProduct, *fieldTransportAtlasProduct,
        authoritativeRails);
    if (!fieldAlignedBuild) {
      const geometry::FieldAlignedCurveNetworkError &error =
          fieldAlignedBuild.error();
      return fail_surface_cells(
          SurfaceCellFailureCode::NotProductionReady,
          "field-aligned-network",
          geometry::field_aligned_curve_network_error_code_name(error.code),
          network_failure_locus(error, *fieldTransportAtlasProduct));
    }
    fieldAlignedNetworkProduct = std::move(fieldAlignedBuild.value());
    result.surfaceCellContext.productSnapshots.fieldAlignedCurveNetwork =
        fieldAlignedNetworkProduct;
    tracingOptions.fieldAlignedNetwork = &*fieldAlignedNetworkProduct;
    auto surfaceCutGraphBuild = geometry::SurfaceCutGraph::make(
        meshWhole.F, static_cast<std::size_t>(meshWhole.V.rows()),
        *sourceTopologyRegionsProduct, *fieldTransportAtlasProduct,
        *fieldAlignedNetworkProduct);
    if (!surfaceCutGraphBuild) {
      std::string detail = std::string("surface-cut-graph/") +
          geometry::surface_cut_graph_error_code_name(
              surfaceCutGraphBuild.error().code);
      if (surfaceCutGraphBuild.error().originatingTopologyError.has_value()) {
        detail += "/origin=";
        detail += geometry::global_topology_plan_error_code_name(
            *surfaceCutGraphBuild.error().originatingTopologyError);
      }
      return fail_surface_cells(
          SurfaceCellFailureCode::NotProductionReady, std::move(detail),
          geometry::surface_cut_graph_error_code_name(
              surfaceCutGraphBuild.error().code),
          cut_graph_failure_locus(surfaceCutGraphBuild.error()));
    }
    surfaceCutGraphProduct = std::move(surfaceCutGraphBuild.value());
    result.surfaceCellContext.productSnapshots.surfaceCutGraph =
        surfaceCutGraphProduct;
    auto globalTopologyBuild = geometry::GlobalTopologyPlan::make(
        meshWhole.F, static_cast<std::size_t>(meshWhole.V.rows()),
        *sourceTopologyRegionsProduct, *fieldAlignedNetworkProduct,
        *surfaceCutGraphProduct);
    if (!globalTopologyBuild) {
      const geometry::GlobalTopologyPlanError &error =
          globalTopologyBuild.error();
      return fail_surface_cells(
          SurfaceCellFailureCode::NotProductionReady,
          std::string("global-topology-plan/") +
              geometry::global_topology_plan_error_code_name(error.code),
          geometry::global_topology_plan_error_code_name(error.code),
          topology_plan_failure_locus(error));
    }
    globalTopologyPlanProduct = std::move(globalTopologyBuild.value());
    result.surfaceCellContext.productSnapshots.globalTopologyPlan =
        globalTopologyPlanProduct;
    result.surfaceCellContext.fieldAlignedNetworkAuthorityUsed =
        tracingOptions.fieldAlignedNetwork != nullptr;
    result.surfaceCellContext.rawSingularityProjectionUsed =
        tracingOptions.has_legacy_raw_singularity_ingress();
    record_surface_cell_context_product(
        result.surfaceCellContext, "field-transport-atlas",
        make_identity(
            "field-transport-atlas",
            authority::field_transport_atlas_hash(*fieldTransportAtlasProduct),
            fieldTransportAtlasProduct->adjacencies().size() +
                fieldTransportAtlasProduct->cycles().size()),
        true);
    record_surface_cell_context_product(
        result.surfaceCellContext, "field-aligned-network",
        make_identity(
            "field-aligned-network",
            geometry::field_aligned_curve_network_hash(
                *fieldAlignedNetworkProduct),
            fieldAlignedNetworkProduct->nodes().size() +
                fieldAlignedNetworkProduct->singularity_ports().size() +
                fieldAlignedNetworkProduct->mandatory_edges().size()),
        true);
    record_surface_cell_context_product(
        result.surfaceCellContext, "surface-cut-graph",
        make_identity(
            "surface-cut-graph",
            geometry::surface_cut_graph_hash(*surfaceCutGraphProduct),
            surfaceCutGraphProduct->cut_edges().size() +
                surfaceCutGraphProduct->certificate().faces.size()),
        true,
        stage_digest_surface_cut_graph(surfaceCutGraphProduct->cut_edges(),
                                       surfaceCutGraphProduct->certificate()));
    record_surface_cell_context_product(
        result.surfaceCellContext, "global-topology-plan",
        make_identity(
            "global-topology-plan",
            geometry::global_topology_plan_hash(*globalTopologyPlanProduct),
            globalTopologyPlanProduct->arcs().size() +
                globalTopologyPlanProduct->regions().size() +
                globalTopologyPlanProduct->rotation_system().size()),
        true);

    std::optional<geometry::GlobalConformityBaselineInput> conformityBaselineInput;
    if (options.surfaceCells.chainRimSchedules) {
      // Rim chains stop where the field turns (D5 corners) and at every
      // annulus rim vertex (RA-228), and the uniform producer declines every
      // planned region (D4).
      std::vector<authority::SourceVertexId> rimStops =
          geometry::derive_boundary_field_corner_vertices(
              meshWhole.V, meshWhole.F, faceAxisX, faceAxisY,
              &*fieldTransportAtlasProduct);
      const std::vector<authority::SourceVertexId> annulusStops =
          geometry::derive_annulus_rim_stop_vertices(*sourceTopologyRegionsProduct);
      rimStops.insert(rimStops.end(), annulusStops.begin(), annulusStops.end());
      std::sort(rimStops.begin(), rimStops.end());
      rimStops.erase(std::unique(rimStops.begin(), rimStops.end()),
                     rimStops.end());
      conformityBaselineInput =
          geometry::make_chained_global_conformity_baseline_input(
              meshWhole.V, targetSize.targetSize, *globalTopologyPlanProduct,
              *fieldAlignedNetworkProduct, featureMap.curves, rimStops);
      if (!conformityBaselineInput) {
        return fail_surface_cells(SurfaceCellFailureCode::NotProductionReady,
                                  "global-conformity-baseline/chained-input",
                                  "chained-input");
      }
      conformityBaselineInput->regionCorners = geometry::region_boundary_corners(
          *globalTopologyPlanProduct, *fieldAlignedNetworkProduct);
      tracingOptions.declinePlannedUniformRegions = true;
    } else {
      conformityBaselineInput =
          remesh_pipeline_detail::make_global_conformity_baseline_input(
              meshWhole.V, targetSize.targetSize, *globalTopologyPlanProduct,
              *fieldAlignedNetworkProduct);
    }
    auto conformityBaselineBuild = geometry::build_global_conformity_baseline(
        *globalTopologyPlanProduct, *conformityBaselineInput,
        &*fieldAlignedNetworkProduct);
    if (!conformityBaselineBuild) {
      const auto &error = conformityBaselineBuild.error();
      return fail_surface_cells(
          SurfaceCellFailureCode::NotProductionReady,
          std::string("global-conformity-baseline/") +
              geometry::global_conformity_plan_error_code_name(error.code),
          geometry::global_conformity_plan_error_code_name(error.code));
    }
    globalConformityBaselineProduct =
        std::move(conformityBaselineBuild.value());
    result.surfaceCellContext.productSnapshots.globalConformityBaseline =
        globalConformityBaselineProduct;
    record_surface_cell_context_product(
        result.surfaceCellContext, "global-conformity-baseline",
        make_identity(
            "global-conformity-baseline",
            globalConformityBaselineProduct->semantic_digest(),
            globalConformityBaselineProduct->schedule().size() +
                globalConformityBaselineProduct->incidences().size()),
        true);

    tracingOptions.globalTopologyPlan = &*globalTopologyPlanProduct;
    tracingOptions.globalConformityBaselinePlan =
        &*globalConformityBaselineProduct;

    if (targetSize.targetSize.size() > 0) {
      tracingOptions.defaultTargetSize = targetSize.targetSize.mean();
    }
    for (const geometry::ReliefCriticalPoint &point :
         reliefTopology.criticalPoints) {
      if (point.retained && point.vertex >= 0) {
        tracingOptions.reliefCriticalVertices.push_back(point.vertex);
      }
    }
    geometry::SurfaceCellNetwork traceNetwork =
        geometry::build_surface_cell_network(
            meshWhole.V, meshWhole.F, crossFieldProduct,
            targetSize.targetSize, tracingOptions);
    result.diagnostics.surfaceCellAuthoritativeProducerDisposition =
        geometry::surface_cell_producer_disposition_name(
            traceNetwork.phaseFront.disposition());
    const geometry::SurfacePhaseFrontProduct *phaseFrontProduct =
        traceNetwork.phaseFront.produced_product();
    result.diagnostics.surfaceCellTopologyRegionCount = 0U;
    result.diagnostics.surfaceCellInternalIsolationSeamCount = 0U;
    result.diagnostics.surfaceCellTopologyRegionHashes.clear();
    result.diagnostics.surfaceCellTopologyRegionEulerCharacteristics.clear();
    result.diagnostics.surfaceCellTopologyRegionBoundaryLoopCounts.clear();
    result.diagnostics.surfaceCellTopologyRegionIsolationSheetCounts.clear();
    result.diagnostics.surfaceCellBoundedDiskBoundaryPhaseCount = 0U;
    result.diagnostics.surfaceCellBoundedDiskBoundaryRunCount = 0U;
    result.diagnostics.surfaceCellPolygonalBoundedDiskBoundaryPhaseCount = 0U;
    result.diagnostics.surfaceCellBoundedDiskConstructedChartCount = 0U;
    result.diagnostics.surfaceCellBoundedDiskBoundaryPhaseHashes.clear();
    result.diagnostics.surfaceCellPeriodicHolonomies.clear();
    result.diagnostics.surfaceCellPeriodicHolonomyAvailable = false;
    if (phaseFrontProduct != nullptr) {
      // Preserve the independently validated typed source-authority domain for
      // disconnected-component aggregation even when the heavyweight trace
      // network is released later in this pipeline execution.
      if (!sourceTopologyRegionsProduct.has_value() ||
          !phaseFrontProduct->sourceTopologyRegions().matches_source_faces(
              meshWhole.F, static_cast<std::size_t>(meshWhole.V.rows())) ||
          !fieldTransportAtlasProduct.has_value() ||
          !fieldTransportAtlasProduct->matches_source_faces(
              meshWhole.F, phaseFrontProduct->sourceTopologyRegions(),
              static_cast<std::size_t>(meshWhole.V.rows()))) {
        return fail_surface_cells(
            SurfaceCellFailureCode::InvalidFieldTransportAtlas,
            "field-transport-atlas/phase-front-binding");
      }
      result.diagnostics.surfaceCellTopologyRegionCount =
          phaseFrontProduct->sourceTopologyRegions().regions().size();
      result.diagnostics.surfaceCellInternalIsolationSeamCount = 0U;
      result.diagnostics.surfaceCellTopologyRegionHashes.clear();
      result.diagnostics.surfaceCellTopologyRegionEulerCharacteristics.clear();
      result.diagnostics.surfaceCellTopologyRegionBoundaryLoopCounts.clear();
      result.diagnostics.surfaceCellTopologyRegionIsolationSheetCounts.clear();
      for (const auto &region : phaseFrontProduct->sourceTopologyRegions().regions()) {
        result.diagnostics.surfaceCellInternalIsolationSeamCount +=
            region.isolation_seams().size();
        result.diagnostics.surfaceCellTopologyRegionHashes.push_back(
            geometry::surface_topology_region_hash(region));
        result.diagnostics.surfaceCellTopologyRegionEulerCharacteristics.push_back(
            region.euler_characteristic());
        result.diagnostics.surfaceCellTopologyRegionBoundaryLoopCounts.push_back(
            region.boundary_loop_count());
        result.diagnostics.surfaceCellTopologyRegionIsolationSheetCounts.push_back(
            region.isolation_sheets().size());
      }
      result.diagnostics.surfaceCellBoundedDiskBoundaryPhaseCount =
          phaseFrontProduct->boundedDiskBoundaryPhases().size();
      result.diagnostics.surfaceCellBoundedDiskBoundaryRunCount = 0U;
      result.diagnostics.surfaceCellPolygonalBoundedDiskBoundaryPhaseCount = 0U;
      result.diagnostics.surfaceCellBoundedDiskConstructedChartCount = 0U;
      result.diagnostics.surfaceCellBoundedDiskBoundaryPhaseHashes.clear();
      for (const auto &phase : phaseFrontProduct->boundedDiskBoundaryPhases()) {
        result.diagnostics.surfaceCellBoundedDiskBoundaryRunCount +=
            phase.runs.size();
        if (!phase.rectangular) {
          ++result.diagnostics.surfaceCellPolygonalBoundedDiskBoundaryPhaseCount;
        }
        if (phase.chartConstructed) {
          ++result.diagnostics.surfaceCellBoundedDiskConstructedChartCount;
        }
        result.diagnostics.surfaceCellBoundedDiskBoundaryPhaseHashes.push_back(
            phase.structuralHash);
      }
      result.diagnostics.surfaceCellPeriodicHolonomies.clear();
      for (const auto &relation : phaseFrontProduct->periodicHolonomies()) {
        const auto region = std::find_if(
            phaseFrontProduct->sourceTopologyRegions().regions().begin(),
            phaseFrontProduct->sourceTopologyRegions().regions().end(),
            [&](const geometry::SurfaceTopologyRegion &candidate) {
              return candidate.id() == relation.sourceTopologyRegion();
            });
        if (region == phaseFrontProduct->sourceTopologyRegions().regions().end()) {
          result.diagnostics.surfaceCellFirstInvalidProducerStage =
              "tracing/phase-front";
          result.diagnostics.surfaceCellFirstInvalidProducerReason =
              "InvalidAuthoritativePeriodicTopologyRegion";
          return fail_surface_cells(SurfaceCellFailureCode::NotProductionReady,
                                    "tracing");
        }
        SurfaceCellPeriodicHolonomyDiagnostics diagnostic;
        diagnostic.sourceComponent =
            static_cast<int>(region->component().index());
        diagnostic.sourceTopologyRegion =
            static_cast<int>(relation.sourceTopologyRegion().index());
        const std::vector<authority::IsolationSheetId> regionSheets =
            region->isolation_sheets();
        diagnostic.sourceSheet =
            regionSheets.size() == 1U
                ? static_cast<int>(regionSheets.front().index())
                : -1;
        diagnostic.sourceIsolationSheets.reserve(regionSheets.size());
        for (const authority::IsolationSheetId sheet : regionSheets) {
          diagnostic.sourceIsolationSheets.push_back(
              static_cast<int>(sheet.index()));
        }
        const auto diagnosticQuarterTurn = relation.action().rotation.value();
        diagnostic.quarterTurnRotation =
            static_cast<int>(diagnosticQuarterTurn);
        diagnostic.translationU = static_cast<int>(relation.action().shift.x);
        diagnostic.translationV = static_cast<int>(relation.action().shift.y);
        for (const authority::TransitionStep &step : relation.route().steps()) {
          diagnostic.routeTransitionIndices.push_back(
              step.interior().has_value()
                  ? static_cast<int>(step.interior()->index())
                  : -1);
          diagnostic.routeTopologyKeys.push_back(
              surface_cell_source_edge_diagnostic_key(step.topology()));
        }
        for (const authority::TransitionStep &step : relation.cutRoute().steps()) {
          diagnostic.cutSourceEdges.push_back(
              step.interior().has_value()
                  ? static_cast<int>(step.interior()->index())
                  : -1);
          diagnostic.cutSourceTopology.push_back(
              surface_cell_source_edge_diagnostic_key(step.topology()));
        }
        result.diagnostics.surfaceCellPeriodicHolonomies.push_back(
            std::move(diagnostic));
      }
      result.diagnostics.surfaceCellPeriodicHolonomyAvailable =
          !phaseFrontProduct->periodicHolonomies().empty();
      if (!phaseFrontProduct->periodicHolonomies().empty()) {
        const auto &primary = phaseFrontProduct->periodicHolonomies().front();
        result.diagnostics.surfaceCellPeriodicHolonomyQuarterTurnRotation =
            static_cast<int>(primary.action().rotation.value());
        result.diagnostics.surfaceCellPeriodicHolonomyTranslationU =
            static_cast<int>(primary.action().shift.x);
        result.diagnostics.surfaceCellPeriodicHolonomyTranslationV =
            static_cast<int>(primary.action().shift.y);
        result.diagnostics.surfaceCellPeriodicHolonomyRouteEdgeCount =
            primary.route().steps().size();
        result.diagnostics.surfaceCellPeriodicCutEdgeCount =
            primary.cutRoute().steps().size();
      }
    }
    if (const auto *failure = traceNetwork.phaseFront.rejection();
        failure != nullptr &&
        failure->reason != geometry::SurfacePhaseFrontFailureReason::None &&
        result.diagnostics.surfaceCellFirstInvalidProducerStage.empty()) {
      result.diagnostics.surfaceCellFirstInvalidProducerStage =
          "tracing/phase-front";
      result.diagnostics.surfaceCellFirstInvalidProducerReason =
          geometry::surface_phase_front_failure_reason_name(failure->reason);
      if (failure->reason == geometry::SurfacePhaseFrontFailureReason::
                                 PublishedProductRejected) {
        // Keep the checked A4 factory's first typed failure visible at the
        // public pipeline diagnostic boundary; the broad rejection reason
        // alone conflates distinct source-authority predicates.
        if (failure->publishedProductError.has_value()) {
          result.diagnostics.surfaceCellFirstInvalidProducerReason +=
              ":product=" + std::to_string(
                  static_cast<int>(*failure->publishedProductError));
        }
        if (failure->publishedProductSourceAuthorityDetail.has_value()) {
          result.diagnostics.surfaceCellFirstInvalidProducerReason +=
              ":source=" + std::to_string(static_cast<int>(
                  *failure->publishedProductSourceAuthorityDetail));
        }
      }
      if (failure->reason == geometry::SurfacePhaseFrontFailureReason::
                                 InvalidHardRailRouteCertificate) {
        // Persist the first failed A4 predicate without changing rejection semantics.
        result.diagnostics.surfaceCellFirstInvalidProducerReason +=
            ":locus=" + std::to_string(static_cast<int>(failure->hardRailRouteLocus)) +
            ":front=" + std::to_string(failure->firstFrontEdge) +
            ":opposite=" + std::to_string(failure->secondFrontEdge) +
            ":routeStep=" + std::to_string(failure->routeStepIndex);
        if (!failure->hardRailRouteDiagnostic.empty()) {
          result.diagnostics.surfaceCellFirstInvalidProducerReason +=
              ":" + failure->hardRailRouteDiagnostic;
        }
      }
      result.diagnostics.surfaceCellFirstInvalidProducerCell = failure->cell;
      result.diagnostics.surfaceCellFirstInvalidProducerHalfedge = failure->side;
      result.diagnostics.surfaceCellFirstInvalidProducerFace = failure->face;
      result.diagnostics.surfaceCellFirstInvalidProducerVertex =
          failure->sourceVertex;
      result.diagnostics.surfaceCellFirstInvalidProducerEdgeFirst =
          failure->sourceEdge;
      result.diagnostics.surfaceCellFirstInvalidProducerEdgeSecond =
          failure->secondarySourceEdge;
      if (failure->reason ==
          geometry::SurfacePhaseFrontFailureReason::UnsupportedSourceSheetTopology) {
        // This public reason is emitted only after the ordered regional
        // producer chain has returned NotApplicable from uniform, periodic
        // annulus, and curved bounded-disk production for the same region.
        result.diagnostics.surfaceCellUniformPhaseFrontProducerDeclined = true;
        result.diagnostics.surfaceCellPeriodicPhaseFrontProducerDeclined = true;
        result.diagnostics.surfaceCellBoundedDiskPhaseFrontProducerDeclined = true;
      }
    }
    if (traceNetwork.phaseFront.rejection_reason() ==
            geometry::SurfacePhaseFrontFailureReason::
                UnsupportedSourceSheetTopology &&
        !hardFeatureRailEdges.empty()) {
      // NotApplicable is the only outcome allowed to enter the legacy tracing
      // fallback. A hard-feature region that every authoritative producer
      // declined cannot silently continue without its mandatory barrier.
      if (retainForExecution) {
        result.surfaceCellContext.productSnapshots.traceNetwork = std::move(traceNetwork);
        result.surfaceCellContext.hasTraceNetwork = true;
      }
      return fail_surface_cells(SurfaceCellFailureCode::NotProductionReady,
                                "tracing");
    }
    const bool useAuthoritativePhaseFront = phaseFrontProduct != nullptr;
    if (useAuthoritativePhaseFront &&
        globalConformityBaselineProduct.has_value()) {
      // RA-214 D4: observation only; no disposition reads these counters.
      const geometry::SurfaceA3CoverageSummary coverage =
          geometry::summarize_a3_span_coverage(
              phaseFrontProduct->edges(), *globalConformityBaselineProduct);
      result.diagnostics.surfaceCellA3CoverageObserved = true;
      result.diagnostics.surfaceCellA3ScheduledSpans = coverage.scheduledSpans;
      result.diagnostics.surfaceCellA3CoveredSpans = coverage.coveredSpans;
      result.diagnostics.surfaceCellA3PartialSpans = coverage.partialSpans;
      result.diagnostics.surfaceCellA3UnrecordedSpans = coverage.unrecordedSpans;
      result.diagnostics.surfaceCellA3ForeignIntervalEdges =
          coverage.foreignIntervalEdges;
    }
    AuthoritativePhaseFrontMeshResult authoritativePhaseFrontMesh;
    if (useAuthoritativePhaseFront) {
      AuthoritativePhaseFrontDiagnostics materializationDiagnostics;
      authoritativePhaseFrontMesh =
          build_authoritative_phase_front_mesh_with_hard_features(
              meshWhole.V, meshWhole.F, *phaseFrontProduct,
              &hardFeatureRailEdges,
              retainForExecution ? &materializationDiagnostics : nullptr);
      if (retainForExecution) {
        auto &snapshots = result.surfaceCellContext.productSnapshots;
        snapshots.occurrenceComplex =
            std::move(materializationDiagnostics.occurrenceComplex);
        snapshots.quotientProduct =
            std::move(materializationDiagnostics.quotientProduct);
        snapshots.sourceAttachedGeometry =
            std::move(materializationDiagnostics.sourceAttachedGeometry);
      }
      if (!authoritativePhaseFrontMesh.success) {
        result.diagnostics.surfaceCellFirstInvalidProducerStage =
            "tracing/phase-front-materialization";
        result.diagnostics.surfaceCellFirstInvalidProducerReason =
            authoritativePhaseFrontMesh.failure;
        result.diagnostics.surfaceCellFirstInvalidProducerCell =
            authoritativePhaseFrontMesh.invalidCell;
        result.diagnostics.surfaceCellFirstInvalidProducerHalfedge =
            authoritativePhaseFrontMesh.invalidEdge;
        if (retainForExecution) {
          result.surfaceCellContext.productSnapshots.traceNetwork = std::move(traceNetwork);
          result.surfaceCellContext.hasTraceNetwork = true;
        }
        return fail_surface_cells(SurfaceCellFailureCode::NotProductionReady,
                                  "tracing");
      }
      result.diagnostics.surfaceCellConsumedTopologyRegionCount =
          authoritativePhaseFrontMesh.consumedTopologyRegions;
      result.diagnostics.surfaceCellConsumedInternalIsolationSeamCount =
          authoritativePhaseFrontMesh.consumedInternalIsolationSeams;
      result.diagnostics.surfaceCellConsumedPeriodicHolonomyCount =
          authoritativePhaseFrontMesh.consumedPeriodicHolonomies;
      result.diagnostics.surfaceCellMaterializedConnectedComponentCount =
          authoritativePhaseFrontMesh.connectedComponents;
      result.diagnostics.surfaceCellMaterializedBoundaryLoopCount =
          authoritativePhaseFrontMesh.boundaryLoopCount;
      result.diagnostics.surfaceCellMaterializedEulerCharacteristic =
          authoritativePhaseFrontMesh.eulerCharacteristic;
    }
    std::size_t traceSegmentCount = 0U;
    for (const geometry::SurfaceTraceResult &trace : traceNetwork.traces) {
      traceSegmentCount += trace.segments.size();
    }
    for (const geometry::SurfaceSingularitySeparatrix &separatrix :
         traceNetwork.singularSeparatrices) {
      traceSegmentCount += separatrix.trace.segments.size();
    }
    for (const geometry::SurfaceCellProposal &proposal :
         traceNetwork.proposals) {
      traceSegmentCount += proposal.sides.size();
    }
    result.diagnostics.surfaceCellTracingSeconds =
        static_cast<double>(std::chrono::duration_cast<std::chrono::microseconds>(
            Clock::now() - tracingStart)
            .count()) /
        1.0e6;
    result.diagnostics.surfaceCellTraceSegmentCount = traceSegmentCount;
    result.diagnostics.surfaceCellTraceCountAvailable = true;
    const std::uint64_t tracingOwnedBytes =
        trace_network_owned_bytes(traceNetwork);
    const std::uint64_t tracingLogicalBytes =
        trace_network_logical_bytes(traceNetwork);
    result.surfaceCellContext.tracingLogicalPayloadBytes = tracingLogicalBytes;
    result.surfaceCellContext.tracingRetainedCapacityBytes = tracingOwnedBytes;
    result.diagnostics.surfaceCellTracingLogicalPayloadBytes =
        tracingLogicalBytes;
    result.diagnostics.surfaceCellTracingRetainedCapacityBytes =
        tracingOwnedBytes;
    record_memory_ownership("tracing", "acquire", tracingLogicalBytes,
                            tracingOwnedBytes);
    result.surfaceCellContext.tracingCurrentOwnedBytes = tracingOwnedBytes;
    result.surfaceCellContext.tracingPeakOwnedBytes = tracingOwnedBytes;
    result.diagnostics.surfaceCellTracingCurrentOwnedBytes = tracingOwnedBytes;
    result.diagnostics.surfaceCellTracingPeakOwnedBytes = tracingOwnedBytes;
    result.surfaceCellContext.maxSimultaneousLiveLargeStructures = 1;
    result.diagnostics.surfaceCellMaxSimultaneousLiveLargeStructures = 1;
    const std::uint64_t tracingHash = hash_trace_network(traceNetwork);
    if (retainForExecution) {
      result.surfaceCellContext.productSnapshots.traceNetwork = traceNetwork;
      result.surfaceCellContext.hasTraceNetwork = true;
    }
    // The typed source authority has already been copied into its declared
    // stage product. Do not retain a pointer into the mutable trace product.
    // The size-target choice below needs one fact of the phase front, so it is
    // recorded before the pointer is dropped.
    const bool boundedDiskPhaseFront =
        phaseFrontProduct != nullptr &&
        !phaseFrontProduct->boundedDiskBoundaryPhases().empty();
    phaseFrontProduct = nullptr;
    const geometry::SourceTopologyRegions *retainedSourceAuthority =
        sourceTopologyRegionsProduct.has_value()
            ? &sourceTopologyRegionsProduct.value()
            : nullptr;
    const geometry::SurfaceCellNetwork &retainedTraceNetwork = traceNetwork;
    const SurfaceCellObjectIdentity tracingIdentity = make_identity(
        "tracing", tracingHash, result.diagnostics.surfaceCellTraceSegmentCount);
    mark_stage_consumed("relief", reliefIdentity,
                        SurfaceCellConsumptionKind::Partial);
    record_surface_cell_stage("tracing", reliefIdentity, tracingIdentity, true,
                              result.diagnostics.surfaceCellTracingSeconds);
    completedSurfaceCellStages.push_back("tracing");
    if (retainedTraceNetwork.phaseFront.is_rejected()) {
      if (!retainForExecution) {
        result.surfaceCellContext.productSnapshots.traceNetwork =
            geometry::SurfaceCellNetwork{};
        result.surfaceCellContext.hasTraceNetwork = false;
      }
      return fail_surface_cells(SurfaceCellFailureCode::NotProductionReady,
                                "tracing");
    }
    if (options.surfaceCells.injectFailureAfterStage == 3) {
      if (!retainForExecution) {
        result.surfaceCellContext.productSnapshots.traceNetwork =
            geometry::SurfaceCellNetwork{};
        result.surfaceCellContext.hasTraceNetwork = false;
      }
      return fail_surface_cells(SurfaceCellFailureCode::InjectedStageFailure,
                                "tracing");
    }

    const auto strandsStart = Clock::now();
    geometry::FlowRepSelectionInput flowRepInput =
        geometry::build_flow_rep_selection_input(
            meshWhole.V, meshWhole.F, targetSize.targetSize,
            retainedTraceNetwork, tracingOptions.defaultTargetSize);
    const std::uint64_t flowRepInputOwnedBytes =
        flow_rep_selection_input_owned_bytes(flowRepInput);
    record_memory_ownership("flowrep-selection", "acquire",
                            flowRepInputOwnedBytes, flowRepInputOwnedBytes);
    result.surfaceCellContext.flowRepPeakOwnedBytes = flowRepInputOwnedBytes;
    result.diagnostics.surfaceCellFlowRepPeakOwnedBytes =
        flowRepInputOwnedBytes;
    result.surfaceCellContext.maxSimultaneousLiveLargeStructures =
        std::max(result.surfaceCellContext.maxSimultaneousLiveLargeStructures,
                 2);
    result.diagnostics.surfaceCellMaxSimultaneousLiveLargeStructures =
        std::max<std::size_t>(
            result.diagnostics.surfaceCellMaxSimultaneousLiveLargeStructures,
            2U);
    if (!retainForExecution) {
      // Source labels already live in sourceSurfaceLabels. Do not retain a
      // second copy merely to keep a consumed trace-stage shell alive.
      traceNetwork = geometry::SurfaceCellNetwork{};
      result.surfaceCellContext.productSnapshots.traceNetwork = geometry::SurfaceCellNetwork{};
      record_memory_ownership("tracing", "release", 0U, 0U);
      result.surfaceCellContext.tracingRetainedCapacityBytes = 0U;
      result.diagnostics.surfaceCellTracingRetainedCapacityBytes = 0U;
      result.surfaceCellContext.hasTraceNetwork = false;
      result.surfaceCellContext.traceStorageReleasedAfterFlowRep = true;
      result.diagnostics.surfaceCellTraceStorageReleasedAfterFlowRep = true;
    }
    geometry::FlowRepSparseNetwork sparseFlowRep =
        geometry::select_sparse_flow_rep_network(
            flowRepInput.arcs, flowRepInput.coverageSamples,
            flowRepInput.cycles);
    // Selection no longer needs ownership of the dense arc vector. Transfer it
    // into endpoint completion instead of retaining two full copies of the
    // expanded trace graph.
    std::vector<geometry::FlowRepArc> flowRepArcs =
        std::move(flowRepInput.arcs);
    geometry::FlowRepEndpointCompletionResult endpointCompletion;
    if (sparseFlowRep.selectionSucceeded) {
      geometry::FlowRepEndpointCompletionOptions endpointOptions;
      // Extension is the first endpoint-resolution action. Unresolved tips
      // remain explicit patch-completion evidence until the guarded removal
      // and transition actions are implemented; they are never accepted by
      // the final complex/completion validators.
      endpointOptions.requireAllEndpointsResolved = false;
      endpointCompletion = geometry::complete_flow_rep_endpoints(
          meshWhole.V, meshWhole.F, crossFieldProduct,
          tracingOptions, std::move(flowRepArcs),
          std::move(sparseFlowRep.retainedArcIds), endpointOptions);
      result.surfaceCellContext.flowRepEndpointCompletionAttempted = true;
      result.surfaceCellContext.flowRepOpenEndpointsBeforeCompletion =
          endpointCompletion.openEndpointsBefore;
      result.surfaceCellContext.flowRepResolvedEndpoints =
          endpointCompletion.resolvedEndpoints;
      result.surfaceCellContext.flowRepUnresolvedEndpoints =
          endpointCompletion.unresolvedEndpoints;
      result.surfaceCellContext.flowRepUnresolvedRequiredEndpoints =
          endpointCompletion.unresolvedRequiredEndpoints;
      result.surfaceCellContext.flowRepEndpointCompletionAddedArcs =
          endpointCompletion.addedArcs;
      result.surfaceCellContext.flowRepEndpointTerminationCounts =
          endpointCompletion.traceTerminationCounts;
      if (retainForExecution) {
        result.surfaceCellContext.flowRepEndpointDiagnostics =
            std::move(endpointCompletion.diagnostics);
      }
      const auto *endpointFailure = endpointCompletion.rejection();
      result.surfaceCellContext.flowRepEndpointCompletionFailure =
          endpointFailure == nullptr ? std::string{} : endpointFailure->detail;
      if (endpointCompletion.is_rejected()) {
        const auto *failure = endpointFailure;
        if (failure == nullptr) {
          return fail_surface_cells(SurfaceCellFailureCode::NotProductionReady,
                                    "strands");
        }
        return fail_surface_cells(
            surface_cell_failure_from_endpoint_completion(failure->kind),
            "strands");
      }
      if (!endpointCompletion.is_produced()) {
        return fail_surface_cells(SurfaceCellFailureCode::NotProductionReady,
                                  "strands");
      }
      // A produced endpoint-completion product is the sole owner of the dense
      // network consumed by embedding. Rejected outcomes carry no network.
      auto endpointProduct = std::move(endpointCompletion).product();
      flowRepArcs = std::move(endpointProduct.arcs);
      sparseFlowRep.retainedArcIds = std::move(endpointProduct.retainedArcIds);
      sparseFlowRep.endpointTags = std::move(endpointProduct.endpointTags);
    }
    const double surfaceCellStrandsSeconds =
        static_cast<double>(std::chrono::duration_cast<std::chrono::microseconds>(
            Clock::now() - strandsStart)
            .count()) /
        1.0e6;
    const std::uint64_t flowRepCurrentOwnedBytes =
        flow_rep_arc_vector_owned_bytes(flowRepArcs) +
        sparse_flow_rep_owned_bytes(sparseFlowRep) +
        endpoint_completion_owned_bytes(endpointCompletion) +
        vector_owned_bytes(
            result.surfaceCellContext.flowRepEndpointDiagnostics) +
        static_cast<std::uint64_t>(
            result.surfaceCellContext.flowRepEndpointCompletionFailure
                .capacity());
    const std::uint64_t flowRepLogicalBytes =
        flow_rep_arc_vector_logical_bytes(flowRepArcs) +
        sparse_flow_rep_logical_bytes(sparseFlowRep) +
        endpoint_completion_logical_bytes(endpointCompletion) +
        vector_logical_bytes(
            result.surfaceCellContext.flowRepEndpointDiagnostics) +
        static_cast<std::uint64_t>(
            result.surfaceCellContext.flowRepEndpointCompletionFailure.size());
    result.surfaceCellContext.flowRepLogicalPayloadBytes = flowRepLogicalBytes;
    result.surfaceCellContext.flowRepRetainedCapacityBytes =
        flowRepCurrentOwnedBytes;
    result.diagnostics.surfaceCellFlowRepLogicalPayloadBytes =
        flowRepLogicalBytes;
    result.diagnostics.surfaceCellFlowRepRetainedCapacityBytes =
        flowRepCurrentOwnedBytes;
    record_memory_ownership("flowrep", "acquire", flowRepLogicalBytes,
                            flowRepCurrentOwnedBytes);
    result.surfaceCellContext.flowRepCurrentOwnedBytes =
        flowRepCurrentOwnedBytes;
    result.surfaceCellContext.flowRepPeakOwnedBytes =
        std::max(result.surfaceCellContext.flowRepPeakOwnedBytes,
                 flowRepCurrentOwnedBytes);
    result.diagnostics.surfaceCellFlowRepCurrentOwnedBytes =
        flowRepCurrentOwnedBytes;
    result.diagnostics.surfaceCellFlowRepPeakOwnedBytes =
        result.surfaceCellContext.flowRepPeakOwnedBytes;
    std::uint64_t strandsHash = hash_sparse_network(sparseFlowRep);
    hash_combine_u64(
        strandsHash,
        hash_flow_rep_selection_input_components(
            flowRepArcs, flowRepInput.coverageSamples, flowRepInput.cycles));
    // Coverage/cycle evidence has now been consumed by selection and hashing.
    // Release it before arrangement and completion allocate their graphs.
    flowRepInput = geometry::FlowRepSelectionInput{};
    record_memory_ownership("flowrep-selection", "release", 0U, 0U);
    result.surfaceCellContext.flowRepSelectionStorageReleasedAfterSelection =
        flowRepInput.arcs.empty() && flowRepInput.coverageSamples.empty() &&
        flowRepInput.cycles.empty();
    result.diagnostics
        .surfaceCellFlowRepSelectionStorageReleasedAfterSelection =
        result.surfaceCellContext
            .flowRepSelectionStorageReleasedAfterSelection;
    const bool flowRepSelectionSucceeded = sparseFlowRep.selectionSucceeded;
    const geometry::FlowRepSelectionFailureCode flowRepFailureCode =
        sparseFlowRep.failureCode;
    const std::size_t retainedFlowRepArcCount =
        sparseFlowRep.retainedArcIds.size();
    if (retainForExecution) {
      // Retained context is diagnostic/debug shadow only. The declared local
      // FlowRep products remain the semantic inputs to embedding.
      result.surfaceCellContext.productSnapshots.flowRepArcs = flowRepArcs;
      result.surfaceCellContext.productSnapshots.flowRepNetwork = sparseFlowRep;
      result.surfaceCellContext.hasFlowRepNetwork = true;
    }
    const SurfaceCellObjectIdentity strandsIdentity = make_identity(
        "strands", strandsHash, retainedFlowRepArcCount);
    mark_stage_consumed("tracing", tracingIdentity,
                        SurfaceCellConsumptionKind::Full);
    record_surface_cell_stage("strands", tracingIdentity, strandsIdentity,
                              flowRepSelectionSucceeded,
                              surfaceCellStrandsSeconds);
    if (!flowRepSelectionSucceeded) {
      return fail_surface_cells(
          surface_cell_failure_from_flow_rep(flowRepFailureCode), "strands");
    }
    completedSurfaceCellStages.push_back("strands");
    if (options.surfaceCells.injectFailureAfterStage == 4) {
      return fail_surface_cells(SurfaceCellFailureCode::InjectedStageFailure,
                                "strands");
    }

    const auto embeddingStart = Clock::now();
    const std::vector<geometry::FlowRepArc> &embeddingFlowRepArcs = flowRepArcs;
    const geometry::FlowRepSparseNetwork &embeddingSparseFlowRep = sparseFlowRep;
    std::vector<geometry::SurfaceArrangementArc> arrangementArcs =
        surface_arrangement_arcs_from_flow_rep(
            embeddingFlowRepArcs, embeddingSparseFlowRep, meshWhole.F,
            retainedSourceAuthority,
            hardFeatureRailEdges.empty() ? nullptr : &hardFeatureRailEdges);
    if (!retainForExecution) {
      // Arrangement arcs are a compact projection of the retained FlowRep.
      // Release the much larger dense arc graph before building the DCEL.
      std::vector<geometry::FlowRepArc>().swap(flowRepArcs);
      sparseFlowRep = geometry::FlowRepSparseNetwork{};
      endpointCompletion = geometry::FlowRepEndpointCompletionResult{};
      result.surfaceCellContext.flowRepRetainedCapacityBytes = 0U;
      result.diagnostics.surfaceCellFlowRepRetainedCapacityBytes = 0U;
      record_memory_ownership("flowrep", "release", 0U, 0U);
    }
    const double surfaceCellEmbeddingSeconds =
        static_cast<double>(std::chrono::duration_cast<std::chrono::microseconds>(
            Clock::now() - embeddingStart)
            .count()) /
        1.0e6;
    result.diagnostics.surfaceCellArrangementCellCount = arrangementArcs.size();
    result.diagnostics.surfaceCellArrangementCountAvailable = true;
    const std::uint64_t arrangementArcOwnedBytes =
        vector_owned_bytes(arrangementArcs);
    const std::uint64_t arrangementArcHash =
        hash_arrangement_arcs(arrangementArcs);
    const std::size_t arrangementArcCount = arrangementArcs.size();
    if (retainForExecution) {
      result.surfaceCellContext.productSnapshots.embeddedArrangementArcs = arrangementArcs;
      result.surfaceCellContext.hasEmbeddedArrangementArcs = true;
    }
    const SurfaceCellObjectIdentity retainedNetworkIdentity = make_identity(
        "embedded-network", arrangementArcHash, arrangementArcCount);
    mark_stage_consumed("strands", strandsIdentity,
                        SurfaceCellConsumptionKind::Full);
    record_surface_cell_stage("embedding", strandsIdentity,
                              retainedNetworkIdentity, true,
                              surfaceCellEmbeddingSeconds);
    completedSurfaceCellStages.push_back("embedding");
    if (options.surfaceCells.injectFailureAfterStage == 5) {
      return fail_surface_cells(SurfaceCellFailureCode::InjectedStageFailure,
                                "embedding");
    }

    const auto arrangementStart = Clock::now();
    geometry::SurfaceArrangementOptions arrangementOptions;
    arrangementOptions.insertBoundaryRails = authoritativeRails.empty();
    arrangementOptions.useAuthoritativeProposalCycles =
        useAuthoritativePhaseFront;
    arrangementOptions.hardFeatureEdges = hardFeatureRailEdges;
    arrangementOptions.sourceAuthority = retainedSourceAuthority;
    const std::vector<geometry::SurfaceArrangementArc> &arrangementInputArcs =
        arrangementArcs;
    geometry::SurfaceCellComplex arrangementComplex =
        geometry::build_surface_cell_complex(meshWhole.V, meshWhole.F,
                                             arrangementInputArcs,
                                             arrangementOptions);
    if (!retainForExecution) {
      std::vector<geometry::SurfaceArrangementArc>().swap(arrangementArcs);
      result.surfaceCellContext
          .embeddedArrangementStorageReleasedAfterArrangement = true;
      result.diagnostics
          .surfaceCellEmbeddedArrangementStorageReleasedAfterArrangement =
          true;
    }
    result.diagnostics.surfaceCellArrangementSeconds =
        static_cast<double>(std::chrono::duration_cast<std::chrono::microseconds>(
            Clock::now() - arrangementStart)
            .count()) /
        1.0e6;
    result.diagnostics.surfaceCellArrangementCellCount =
        arrangementComplex.cells.size();
    result.diagnostics.surfaceCellArrangementCountAvailable = true;
    const std::uint64_t arrangementOwnedBytes =
        surface_complex_owned_bytes(arrangementComplex);
    const std::uint64_t arrangementLogicalBytes =
        surface_complex_logical_bytes(arrangementComplex);
    const std::uint64_t arrangementCurrentOwnedBytes =
        arrangementOwnedBytes +
        (retainForExecution ? arrangementArcOwnedBytes : 0U);
    result.surfaceCellContext.arrangementLogicalPayloadBytes =
        arrangementLogicalBytes;
    result.surfaceCellContext.arrangementRetainedCapacityBytes =
        arrangementCurrentOwnedBytes;
    result.diagnostics.surfaceCellArrangementLogicalPayloadBytes =
        arrangementLogicalBytes;
    result.diagnostics.surfaceCellArrangementRetainedCapacityBytes =
        arrangementCurrentOwnedBytes;
    record_memory_ownership("arrangement", "acquire",
                            arrangementLogicalBytes,
                            arrangementCurrentOwnedBytes);
    result.surfaceCellContext.arrangementCurrentOwnedBytes =
        arrangementCurrentOwnedBytes;
    result.surfaceCellContext.arrangementPeakOwnedBytes = std::max(
        arrangementComplex.diagnostics.peakMemoryBytes,
        arrangementOwnedBytes + arrangementArcOwnedBytes);
    result.diagnostics.surfaceCellArrangementCurrentOwnedBytes =
        arrangementCurrentOwnedBytes;
    result.diagnostics.surfaceCellArrangementPeakOwnedBytes =
        result.surfaceCellContext.arrangementPeakOwnedBytes;
    const std::uint64_t arrangementHash = hash_surface_complex(arrangementComplex);
    if (retainForExecution) {
      // Retain a debug copy; simplification consumes the local stage product.
      result.surfaceCellContext.productSnapshots.arrangement = arrangementComplex;
      result.surfaceCellContext.hasArrangement = true;
    }
    const SurfaceCellObjectIdentity arrangementIdentity = make_identity(
        "arrangement", arrangementHash,
        result.diagnostics.surfaceCellArrangementCellCount);
    mark_stage_consumed("embedding", retainedNetworkIdentity,
                        SurfaceCellConsumptionKind::Full);
    const geometry::SurfaceArrangementDiagnostics &arrangementIncidence =
        arrangementComplex.diagnostics;
    record_surface_cell_stage("arrangement", retainedNetworkIdentity,
                              arrangementIdentity,
                              arrangementIncidence.incidenceValid,
                              result.diagnostics.surfaceCellArrangementSeconds);
    set_last_semantic_digest(
        stage_digest_surface_complex("arrangement", arrangementComplex));
    if (!arrangementIncidence.incidenceValid) {
      // Without valid incidence the arrangement publishes no cells to simplify
      // or complete; its own typed failure is the first invalid producer.
      SurfaceCellFailureLocusDiagnostics locus;
      if (arrangementIncidence.incidenceFailureNode >= 0 &&
          arrangementIncidence.incidenceFailureNode <
              static_cast<int>(arrangementComplex.nodes.size())) {
        const int face =
            arrangementComplex
                .nodes[static_cast<std::size_t>(
                    arrangementIncidence.incidenceFailureNode)]
                .sourceFace;
        if (face >= 0 && face < meshWhole.F.rows()) {
          locus.sourceFace = std::array<std::size_t, 3>{
              static_cast<std::size_t>(meshWhole.F(face, 0)),
              static_cast<std::size_t>(meshWhole.F(face, 1)),
              static_cast<std::size_t>(meshWhole.F(face, 2))};
        }
      }
      return fail_surface_cells(
          SurfaceCellFailureCode::NotProductionReady, "arrangement",
          geometry::surface_arrangement_incidence_failure_name(
              arrangementIncidence.incidenceFailure),
          locus);
    }
    completedSurfaceCellStages.push_back("arrangement");
    if (options.surfaceCells.injectFailureAfterStage == 6) {
      return fail_surface_cells(SurfaceCellFailureCode::InjectedStageFailure,
                                "arrangement");
    }

    const auto simplificationStart = Clock::now();
    const geometry::SurfaceCellComplex &arrangementForSimplification =
        arrangementComplex;
    geometry::SurfaceSimplificationCandidateSet simplificationCandidates =
        geometry::extract_surface_simplification_candidates(
            arrangementForSimplification, meshWhole.V, meshWhole.F);
    const std::uint64_t simplificationCandidateOwnedBytes =
        simplification_candidates_owned_bytes(simplificationCandidates);
    geometry::SurfaceSimplificationOptions simplificationOptions;
    // The production path currently enables only the independently validated
    // topological repair: trim optional layout-support graph bridges that
    // pinch DCEL face walks. General FlowRep removals remain available to the
    // experimental API but require separate fidelity gates before integration.
    simplificationOptions.topologyHealingOnly = true;
    simplificationOptions.retainTransactionDetails = retainForExecution;
    const int simplificationCandidateCount =
        static_cast<int>(simplificationCandidates.candidates.size());
    const int simplificationTopologyHealingCandidateCount =
        static_cast<int>(std::count_if(
            simplificationCandidates.candidates.begin(),
            simplificationCandidates.candidates.end(),
            [](const geometry::SurfaceSimplificationCandidate &candidate) {
              return candidate.topologyHealing;
            }));
    geometry::SurfaceSimplificationResult simplified;
    if (retainForExecution) {
      simplified = geometry::simplify_surface_cell_complex(
          arrangementComplex, meshWhole.V, meshWhole.F,
          simplificationCandidates.candidates, simplificationOptions);
    } else {
      simplified = geometry::simplify_surface_cell_complex(
          std::move(arrangementComplex), meshWhole.V, meshWhole.F,
          std::move(simplificationCandidates.candidates),
          simplificationOptions);
    }
    result.surfaceCellContext.simplificationCandidateCount =
        simplificationCandidateCount;
    result.surfaceCellContext.simplificationTopologyHealingCandidateCount =
        simplificationTopologyHealingCandidateCount;
    if (retainForExecution) {
      result.surfaceCellContext.simplificationTopologyHealingCandidates.clear();
      for (const geometry::SurfaceSimplificationCandidate &candidate :
           simplificationCandidates.candidates) {
        if (candidate.topologyHealing) {
          result.surfaceCellContext.simplificationTopologyHealingCandidates
              .push_back(candidate);
        }
      }
      result.surfaceCellContext.simplificationTransactions =
          std::move(simplified.transactions);
      simplificationCandidates =
          geometry::SurfaceSimplificationCandidateSet{};
    } else {
      simplificationCandidates = geometry::SurfaceSimplificationCandidateSet{};
      simplified.transactions.clear();
      simplified.transactions.shrink_to_fit();
    }
    result.surfaceCellContext.simplificationCommitted = simplified.committed;
    result.surfaceCellContext.simplificationRejected = simplified.rejected;
    result.surfaceCellContext.simplificationGeneratedCandidates =
        simplified.generatedCandidates;
    result.surfaceCellContext.simplificationDeduplicatedCandidates =
        simplified.deduplicatedCandidates;
    result.surfaceCellContext.simplificationInvalidatedCandidates =
        simplified.invalidatedCandidates;
    result.surfaceCellContext.simplificationStaleGenerationCandidates =
        simplified.staleGenerationCandidates;
    result.surfaceCellContext.simplificationFrontierGenerations =
        simplified.frontierGenerations;
    result.surfaceCellContext.simplificationPeakLiveCandidates =
        simplified.peakLiveCandidates;
    result.surfaceCellContext.simplificationEvaluatedCandidates =
        simplified.empiricalWork;
    result.surfaceCellContext.hasSimplificationDiagnostics = true;
    const std::uint64_t simplificationCurrentOwnedBytes =
        simplification_result_owned_bytes(simplified) +
        simplification_candidate_vector_owned_bytes(
            result.surfaceCellContext.simplificationTopologyHealingCandidates) +
        simplification_transaction_vector_owned_bytes(
            result.surfaceCellContext.simplificationTransactions);
    const std::uint64_t simplificationLogicalBytes =
        simplification_result_logical_bytes(simplified) +
        simplification_candidate_vector_logical_bytes(
            result.surfaceCellContext.simplificationTopologyHealingCandidates) +
        simplification_transaction_vector_logical_bytes(
            result.surfaceCellContext.simplificationTransactions);
    result.surfaceCellContext.simplificationLogicalPayloadBytes =
        simplificationLogicalBytes;
    result.surfaceCellContext.simplificationRetainedCapacityBytes =
        simplificationCurrentOwnedBytes;
    result.diagnostics.surfaceCellSimplificationLogicalPayloadBytes =
        simplificationLogicalBytes;
    result.diagnostics.surfaceCellSimplificationRetainedCapacityBytes =
        simplificationCurrentOwnedBytes;
    record_memory_ownership("simplification", "acquire",
                            simplificationLogicalBytes,
                            simplificationCurrentOwnedBytes);
    result.surfaceCellContext.simplificationCurrentOwnedBytes =
        simplificationCurrentOwnedBytes;
    result.surfaceCellContext.simplificationPeakOwnedBytes = std::max(
        simplificationCurrentOwnedBytes,
        arrangementOwnedBytes + simplificationCandidateOwnedBytes);
    result.diagnostics.surfaceCellSimplificationCurrentOwnedBytes =
        simplificationCurrentOwnedBytes;
    result.diagnostics.surfaceCellSimplificationPeakOwnedBytes =
        result.surfaceCellContext.simplificationPeakOwnedBytes;
    result.diagnostics.surfaceCellSimplificationSeconds =
        static_cast<double>(std::chrono::duration_cast<std::chrono::microseconds>(
            Clock::now() - simplificationStart)
            .count()) /
        1.0e6;
    result.diagnostics.surfaceCellSimplifiedCellCount =
        simplified.hasComplexOutput ? simplified.complex.cells.size() : 0U;
    result.diagnostics.surfaceCellSimplifiedCountAvailable = true;
    const geometry::SurfaceCellComplex &simplifiedComplexForHash =
        simplified.hasComplexOutput ? simplified.complex : arrangementComplex;
    const std::uint64_t simplificationHash =
        hash_surface_complex(simplifiedComplexForHash);
    const SurfaceCellObjectIdentity simplificationIdentity = make_identity(
        "arrangement", simplificationHash,
        result.diagnostics.surfaceCellSimplifiedCellCount);
    mark_stage_consumed("arrangement", arrangementIdentity,
                        SurfaceCellConsumptionKind::Full);
    record_surface_cell_stage("simplification", arrangementIdentity,
                              simplificationIdentity, true,
                              result.diagnostics.surfaceCellSimplificationSeconds);
    set_last_semantic_digest(stage_digest_surface_complex(
        "simplification", simplifiedComplexForHash));
    completedSurfaceCellStages.push_back("simplification");
    if (options.surfaceCells.injectFailureAfterStage == 7) {
      return fail_surface_cells(SurfaceCellFailureCode::InjectedStageFailure,
                                "simplification");
    }

    const auto completionStart = Clock::now();
    std::size_t completedQuadCount = 0U;
    Eigen::MatrixXd completedVertices(0, 3);
    Eigen::MatrixXi completedQuads(0, 4);
    std::vector<geometry::SurfacePoint> completedProvenance;
    std::vector<geometry::PureQuadVertexLineage> completedVertexLineage;
    std::vector<geometry::PureQuadFaceLineage> completedQuadLineage;
    geometry::SurfaceCellComplex completionComplex =
        retainForExecution
            ? simplifiedComplexForHash
            : (simplified.hasComplexOutput
                   ? std::move(simplified.complex)
                   : std::move(arrangementComplex));
    if (!retainForExecution) {
      // If simplification produced a replacement complex, the input
      // arrangement would otherwise remain live for the entire completion
      // stage. Its semantic hash and diagnostics are already recorded.
      arrangementComplex = geometry::SurfaceCellComplex{};
      simplified = geometry::SurfaceSimplificationResult{};
      result.surfaceCellContext.arrangementRetainedCapacityBytes = 0U;
      result.diagnostics.surfaceCellArrangementRetainedCapacityBytes = 0U;
      record_memory_ownership("arrangement", "release", 0U, 0U);
      result.surfaceCellContext.simplificationRetainedCapacityBytes = 0U;
      result.diagnostics.surfaceCellSimplificationRetainedCapacityBytes = 0U;
      record_memory_ownership("simplification", "release", 0U, 0U);
    }
    geometry::SurfaceCellComplexCompletionOptions completionOptions;
    completionOptions.descriptorOptions.singularCycles =
        crossFieldProduct.singularCycles;
    completionOptions.descriptorOptions.singularIndices =
        crossFieldProduct.singularIndices;
    completionOptions.sourceAuthority = retainedSourceAuthority;
    completionOptions.sourceHardFeatureEdges = &hardFeatureRailEdges;
    geometry::SurfaceCellComplexCompletionResult completionResult;
    if (useAuthoritativePhaseFront) {
      std::string authoritativeOwnershipFailure;
      if (retainedSourceAuthority == nullptr ||
          !geometry::pure_quad_detail::
              validate_materialized_completion_domain_ownership(
                  authoritativePhaseFrontMesh.mesh, meshWhole.F,
                  retainedSourceAuthority, &hardFeatureRailEdges,
                  authoritativeOwnershipFailure)) {
        result.diagnostics.surfaceCellFirstInvalidProducerStage =
            "completion/ownership-authority";
        result.diagnostics.surfaceCellFirstInvalidProducerReason =
            retainedSourceAuthority == nullptr
                ? "MissingSourceAuthority"
                : authoritativeOwnershipFailure;
        return fail_surface_cells(SurfaceCellFailureCode::NotProductionReady,
                                  "completion");
      }
      geometry::SurfaceCellComplexCompletionEvidence completionEvidence;
      completionEvidence.attemptedPatches =
          static_cast<int>(authoritativePhaseFrontMesh.mesh.quads.size());
      completionEvidence.failedPatches = 0;
      geometry::SurfaceCellComplexCompletionProduct completionProduct;
      completionProduct.completedPatches = {authoritativePhaseFrontMesh.mesh};
      completionProduct.assembly.success = true;
      completionProduct.assembly.mesh = authoritativePhaseFrontMesh.mesh;
      completionProduct.assembly.connectedComponents =
          authoritativePhaseFrontMesh.connectedComponents;
      completionProduct.assembly.boundaryLoopCount =
          authoritativePhaseFrontMesh.boundaryLoopCount;
      completionProduct.assembly.eulerCharacteristic =
          authoritativePhaseFrontMesh.eulerCharacteristic;
      completionResult = geometry::SurfaceCellComplexCompletionResult::produced(
          std::move(completionEvidence), std::move(completionProduct));
    } else {
      completionResult = geometry::complete_surface_cell_complex(
          std::move(completionComplex), meshWhole.V, meshWhole.F,
          completionOptions);
    }
    result.surfaceCellContext.completionOddCellsBeforeRepair =
        completionResult.parityOddCellsBefore;
    result.surfaceCellContext.completionOddCellsAfterRepair =
        completionResult.parityOddCellsAfter;
    result.surfaceCellContext.completionParitySplitEdges =
        completionResult.paritySplitEdges;
    result.surfaceCellContext.completionParityHardFeatureSplits =
        completionResult.parityHardFeatureSplits;
    result.surfaceCellContext.completionParityAlternativeCandidateBudget =
        completionResult.parityAlternativeCandidateBudget;
    result.surfaceCellContext.completionParityAlternativeCandidatesAttempted =
        completionResult.parityAlternativeCandidatesAttempted;
    result.surfaceCellContext.completionParityAlternativeVisitedStates =
        completionResult.parityAlternativeVisitedStates;
    result.surfaceCellContext.completionParityAlternativeSelectedExclusion =
        completionResult.parityAlternativeSelectedExclusion;
    result.surfaceCellContext.completionParityAlternativeStateSequenceHash =
        completionResult.parityAlternativeStateSequenceHash;
    result.surfaceCellContext.completionParityAlternativeDisposition =
        completionResult.parityAlternativeDisposition;
    result.surfaceCellContext.completionSideInfeasibleBeforeRepair =
        completionResult.sideInfeasibleCellsBefore;
    result.surfaceCellContext.completionSideInfeasibleAfterRepair =
        completionResult.sideInfeasibleCellsAfter;
    result.surfaceCellContext.completionSideInitialEquationDefect =
        completionResult.sideInitialEquationDefect;
    result.surfaceCellContext.completionSideFinalEquationDefect =
        completionResult.sideFinalEquationDefect;
    result.surfaceCellContext.completionSidePropagationPasses =
        completionResult.sidePropagationPasses;
    result.surfaceCellContext.completionSideAttemptedInsertions =
        completionResult.sideAttemptedInsertions;
    result.surfaceCellContext.completionSideInsertedVertices =
        completionResult.sideInsertedVertices;
    result.surfaceCellContext.completionSideSplitEdges =
        completionResult.sideSplitEdges;
    result.surfaceCellContext.completionSideHardFeatureSplits =
        completionResult.sideHardFeatureSplits;
    result.surfaceCellContext.completionSideRollbackEquivalent =
        completionResult.sideRollbackEquivalent;
    result.surfaceCellContext.completionSideRollbackIdentityHashBefore =
        completionResult.sideRollbackIdentityHashBefore;
    result.surfaceCellContext.completionSideRollbackIdentityHashAfter =
        completionResult.sideRollbackIdentityHashAfter;
    result.surfaceCellContext.completionSideRollbackUndoOwnedBytes =
        completionResult.sideRollbackUndoOwnedBytes;
    result.surfaceCellContext.completionAttemptedPatches =
        completionResult.attemptedPatches;
    result.surfaceCellContext.completionFailedPatches =
        completionResult.failedPatches;
    result.surfaceCellContext.completionOwnershipRepairAttempts =
        completionResult.completionOwnershipRepairAttempts;
    result.surfaceCellContext.completionTemplateInitialConflictCount =
        completionResult.completionTemplateInitialConflictCount;
    result.surfaceCellContext.completionTemplateFinalConflictCount =
        completionResult.completionTemplateFinalConflictCount;
    result.surfaceCellContext.completionTemplateConflictComponentCount =
        completionResult.completionTemplateConflictComponentCount;
    result.surfaceCellContext.completionTemplateChangedPatchCount =
        completionResult.completionTemplateChangedPatchCount;
    result.surfaceCellContext.completionTemplateAssemblyPasses =
        completionResult.completionTemplateAssemblyPasses;
    result.surfaceCellContext.completionOwnershipStructuralRepairAttempts =
        completionResult.completionOwnershipStructuralRepairAttempts;
    result.surfaceCellContext.completionOwnershipInsertedBoundaryVertices =
        completionResult.completionOwnershipInsertedBoundaryVertices;
    result.surfaceCellContext.completionOwnershipStructuralCandidateBudget =
        completionResult.completionOwnershipStructuralCandidateBudget;
    result.surfaceCellContext.completionOwnershipStructuralCandidatesConsumed =
        completionResult.completionOwnershipStructuralCandidatesConsumed;
    result.surfaceCellContext.completionOwnershipVisitedStateCount =
        completionResult.completionOwnershipVisitedStateCount;
    result.surfaceCellContext.completionOwnershipFullRecomputationPasses =
        completionResult.completionOwnershipFullRecomputationPasses;
    result.surfaceCellContext.completionOwnershipIncrementalRecomputationPasses =
        completionResult.completionOwnershipIncrementalRecomputationPasses;
    result.surfaceCellContext.completionOwnershipPreConflictCount =
        completionResult.completionOwnershipPreConflictCount;
    result.surfaceCellContext.completionOwnershipPostConflictCount =
        completionResult.completionOwnershipPostConflictCount;
    result.surfaceCellContext.completionOwnershipRetainedConflictCount =
        completionResult.completionOwnershipRetainedConflictCount;
    result.surfaceCellContext.completionOwnershipRemovedConflictCount =
        completionResult.completionOwnershipRemovedConflictCount;
    result.surfaceCellContext.completionOwnershipIntroducedConflictCount =
        completionResult.completionOwnershipIntroducedConflictCount;
    result.surfaceCellContext.completionOwnershipConflictComponentCount =
        completionResult.completionOwnershipConflictComponentCount;
    result.surfaceCellContext.completionOwnershipIndependentComponentCount =
        completionResult.completionOwnershipIndependentComponentCount;
    result.surfaceCellContext.completionOwnershipReusedPatchCompletions =
        completionResult.completionOwnershipReusedPatchCompletions;
    result.surfaceCellContext.completionOwnershipRecomputedPatchCompletions =
        completionResult.completionOwnershipRecomputedPatchCompletions;
    result.surfaceCellContext.completionOwnershipProductCacheHashMisses =
        completionResult.completionOwnershipProductCacheHashMisses;
    result.surfaceCellContext.completionOwnershipProductCacheExactMismatches =
        completionResult.completionOwnershipProductCacheExactMismatches;
    result.surfaceCellContext.completionOwnershipProductCacheMismatchVector =
        completionResult.completionOwnershipProductCacheMismatchVector;
    result.surfaceCellContext.completionParityScopeFailure =
        completionResult.firstParityScopeFailure;
    result.surfaceCellContext.hasCompletionParityScopeFailure =
        completionResult.firstParityScopeFailure.active;
    result.surfaceCellContext.completionOwnershipPreConflictInventoryHash =
        completionResult.completionOwnershipPreConflictInventoryHash;
    result.surfaceCellContext.completionOwnershipPostConflictInventoryHash =
        completionResult.completionOwnershipPostConflictInventoryHash;
    result.surfaceCellContext.completionOwnershipConflictFrontierOwnedBytes =
        completionResult.completionOwnershipConflictFrontierOwnedBytes;
    result.surfaceCellContext.completionOwnershipProductCacheOwnedBytes =
        completionResult.completionOwnershipProductCacheOwnedBytes;
    result.surfaceCellContext.completionOwnershipCurrentLiveCandidateComplexes =
        completionResult.completionOwnershipCurrentLiveCandidateComplexes;
    result.surfaceCellContext.completionOwnershipPeakLiveCandidateComplexes =
        completionResult.completionOwnershipPeakLiveCandidateComplexes;
    result.surfaceCellContext.completionOwnershipLastCandidateHalfedge =
        completionResult.completionOwnershipLastCandidateHalfedge;
    result.surfaceCellContext.completionOwnershipLastCandidateHalfedges =
        completionResult.completionOwnershipLastCandidateHalfedges;
    result.surfaceCellContext.completionOwnershipLastAffectedPatches =
        completionResult.completionOwnershipLastAffectedPatches;
    result.surfaceCellContext.completionOwnershipRouteCandidateCount =
        completionResult.completionOwnershipRouteCandidateCount;
    result.surfaceCellContext.completionOwnershipRollbackOwnedBytes =
        completionResult.completionOwnershipRollbackOwnedBytes;
    result.surfaceCellContext.completionOwnershipCandidateOwnedBytes =
        completionResult.completionOwnershipCandidateOwnedBytes;
    result.surfaceCellContext.completionOwnershipDescriptorOwnedBytes =
        completionResult.completionOwnershipDescriptorOwnedBytes;
    result.surfaceCellContext.completionOwnershipCompletedPatchOwnedBytes =
        completionResult.completionOwnershipCompletedPatchOwnedBytes;
    result.surfaceCellContext.completionOwnershipAssemblyOwnedBytes =
        completionResult.completionOwnershipAssemblyOwnedBytes;
    result.surfaceCellContext.completionOwnershipCurrentStructuralOwnedBytes =
        completionResult.completionOwnershipCurrentStructuralOwnedBytes;
    result.surfaceCellContext.completionOwnershipPeakStructuralOwnedBytes =
        completionResult.completionOwnershipPeakStructuralOwnedBytes;
    result.surfaceCellContext.completionOwnershipStructuralExhaustionReason =
        completionResult.completionOwnershipStructuralExhaustionReason;
    result.surfaceCellContext.completionLogicalPayloadBytes =
        completionResult.completionLogicalPayloadBytes;
    result.surfaceCellContext.completionRetainedCapacityBytes =
        completionResult.completionRetainedCapacityBytes;
    result.diagnostics.surfaceCellCompletionLogicalPayloadBytes =
        completionResult.completionLogicalPayloadBytes;
    result.diagnostics.surfaceCellCompletionRetainedCapacityBytes =
        completionResult.completionRetainedCapacityBytes;
    record_memory_ownership("completion", "acquire",
                            completionResult.completionLogicalPayloadBytes,
                            completionResult.completionRetainedCapacityBytes);
    result.surfaceCellContext.completionOwnershipRepairLog =
        std::move(completionResult.ownershipRepairAttempts);
    result.surfaceCellContext.firstCompletionOwnershipRejection =
        completionResult.firstCompletionOwnershipRejection;
    result.surfaceCellContext.firstCompletionEmbeddingFailure =
        completionResult.firstCompletionEmbeddingFailure;
    const auto *closedCompletionFailure = completionResult.rejection();
    result.surfaceCellContext.completionFailure =
        closedCompletionFailure == nullptr ? std::string{}
                                           : closedCompletionFailure->detail;
    result.surfaceCellContext.completionDomainIdentityAudit =
        completionResult.firstInvalidDomain;
    result.surfaceCellContext.hasCompletionDomainIdentityAudit =
        completionResult.firstInvalidDomain.failure !=
        geometry::SurfaceCellDomainIdentityFailureKind::None;
    result.diagnostics.surfaceCellCompletionOwnershipRepairAttempts =
        static_cast<std::size_t>(
            completionResult.completionOwnershipRepairAttempts);
    result.diagnostics.surfaceCellCompletionOwnershipRepairAttemptsAvailable =
        true;
    result.diagnostics
        .surfaceCellCompletionOwnershipStructuralRepairAttempts =
        static_cast<std::size_t>(
            completionResult.completionOwnershipStructuralRepairAttempts);
    result.diagnostics
        .surfaceCellCompletionOwnershipInsertedBoundaryVertices =
        static_cast<std::size_t>(
            completionResult.completionOwnershipInsertedBoundaryVertices);
    result.diagnostics.surfaceCellCompletionOwnershipStructuralCandidateBudget =
        static_cast<std::size_t>(
            completionResult.completionOwnershipStructuralCandidateBudget);
    result.diagnostics
        .surfaceCellCompletionOwnershipStructuralCandidatesConsumed =
        static_cast<std::size_t>(
            completionResult.completionOwnershipStructuralCandidatesConsumed);
    result.diagnostics.surfaceCellCompletionOwnershipVisitedStateCount =
        static_cast<std::size_t>(
            completionResult.completionOwnershipVisitedStateCount);
    result.diagnostics
        .surfaceCellCompletionOwnershipFullRecomputationPasses =
        static_cast<std::size_t>(
            completionResult.completionOwnershipFullRecomputationPasses);
    result.diagnostics
        .surfaceCellCompletionOwnershipIncrementalRecomputationPasses =
        static_cast<std::size_t>(
            completionResult.completionOwnershipIncrementalRecomputationPasses);
    result.diagnostics.surfaceCellCompletionOwnershipPreConflictCount =
        static_cast<std::size_t>(
            completionResult.completionOwnershipPreConflictCount);
    result.diagnostics.surfaceCellCompletionOwnershipPostConflictCount =
        static_cast<std::size_t>(
            completionResult.completionOwnershipPostConflictCount);
    result.diagnostics.surfaceCellCompletionOwnershipRetainedConflictCount =
        static_cast<std::size_t>(
            completionResult.completionOwnershipRetainedConflictCount);
    result.diagnostics.surfaceCellCompletionOwnershipRemovedConflictCount =
        static_cast<std::size_t>(
            completionResult.completionOwnershipRemovedConflictCount);
    result.diagnostics.surfaceCellCompletionOwnershipIntroducedConflictCount =
        static_cast<std::size_t>(
            completionResult.completionOwnershipIntroducedConflictCount);
    result.diagnostics.surfaceCellCompletionOwnershipConflictComponentCount =
        static_cast<std::size_t>(
            completionResult.completionOwnershipConflictComponentCount);
    result.diagnostics
        .surfaceCellCompletionOwnershipIndependentComponentCount =
        static_cast<std::size_t>(
            completionResult.completionOwnershipIndependentComponentCount);
    result.diagnostics.surfaceCellCompletionOwnershipReusedPatchCompletions =
        static_cast<std::size_t>(
            completionResult.completionOwnershipReusedPatchCompletions);
    result.diagnostics.surfaceCellCompletionOwnershipRecomputedPatchCompletions =
        static_cast<std::size_t>(
            completionResult.completionOwnershipRecomputedPatchCompletions);
    result.diagnostics.surfaceCellCompletionOwnershipPreConflictInventoryHash =
        completionResult.completionOwnershipPreConflictInventoryHash;
    result.diagnostics.surfaceCellCompletionOwnershipPostConflictInventoryHash =
        completionResult.completionOwnershipPostConflictInventoryHash;
    result.diagnostics.surfaceCellCompletionOwnershipConflictFrontierOwnedBytes =
        completionResult.completionOwnershipConflictFrontierOwnedBytes;
    result.diagnostics.surfaceCellCompletionOwnershipProductCacheOwnedBytes =
        completionResult.completionOwnershipProductCacheOwnedBytes;
    result.diagnostics
        .surfaceCellCompletionOwnershipCurrentLiveCandidateComplexes =
        static_cast<std::size_t>(
            completionResult.completionOwnershipCurrentLiveCandidateComplexes);
    result.diagnostics.surfaceCellCompletionOwnershipPeakLiveCandidateComplexes =
        static_cast<std::size_t>(
            completionResult.completionOwnershipPeakLiveCandidateComplexes);
    result.diagnostics.surfaceCellCompletionOwnershipLastCandidateHalfedge =
        completionResult.completionOwnershipLastCandidateHalfedge;
    result.diagnostics.surfaceCellCompletionOwnershipLastCandidateHalfedges =
        completionResult.completionOwnershipLastCandidateHalfedges;
    result.diagnostics.surfaceCellCompletionOwnershipLastAffectedPatches =
        completionResult.completionOwnershipLastAffectedPatches;
    result.diagnostics.surfaceCellCompletionOwnershipRouteCandidateCount =
        static_cast<std::size_t>(
            completionResult.completionOwnershipRouteCandidateCount);
    result.diagnostics.surfaceCellCompletionOwnershipRollbackOwnedBytes =
        completionResult.completionOwnershipRollbackOwnedBytes;
    result.diagnostics.surfaceCellCompletionOwnershipCandidateOwnedBytes =
        completionResult.completionOwnershipCandidateOwnedBytes;
    result.diagnostics.surfaceCellCompletionOwnershipDescriptorOwnedBytes =
        completionResult.completionOwnershipDescriptorOwnedBytes;
    result.diagnostics
        .surfaceCellCompletionOwnershipCompletedPatchOwnedBytes =
        completionResult.completionOwnershipCompletedPatchOwnedBytes;
    result.diagnostics.surfaceCellCompletionOwnershipAssemblyOwnedBytes =
        completionResult.completionOwnershipAssemblyOwnedBytes;
    result.diagnostics
        .surfaceCellCompletionOwnershipCurrentStructuralOwnedBytes =
        completionResult.completionOwnershipCurrentStructuralOwnedBytes;
    result.diagnostics.surfaceCellCompletionOwnershipPeakStructuralOwnedBytes =
        completionResult.completionOwnershipPeakStructuralOwnedBytes;
    result.diagnostics
        .surfaceCellCompletionOwnershipStructuralExhaustionReason =
        geometry::surface_cell_structural_repair_exhaustion_reason_name(
            completionResult.completionOwnershipStructuralExhaustionReason);
    result.diagnostics
        .surfaceCellCompletionOwnershipStructuralRepairAttemptsAvailable = true;
    result.diagnostics.surfaceCellCompletionOwnershipStructuralLedgerAvailable =
        true;
    const geometry::SurfaceCellReplacementScopeFailure &parityScopeFailure =
        completionResult.firstParityScopeFailure;
    if (parityScopeFailure.active) {
      result.diagnostics.surfaceCellCompletionParityScopeFailureAvailable = true;
      result.diagnostics.surfaceCellCompletionParityOriginalCell =
          parityScopeFailure.originalCell;
      result.diagnostics.surfaceCellCompletionParityReplacementCell =
          parityScopeFailure.replacementCell;
      result.diagnostics.surfaceCellCompletionParityHalfedge =
          parityScopeFailure.halfedge;
      result.diagnostics.surfaceCellCompletionParityTwin =
          parityScopeFailure.twin;
      result.diagnostics.surfaceCellCompletionParitySelectedComponent =
          parityScopeFailure.selectedComponent;
      result.diagnostics.surfaceCellCompletionParitySelectedSheet =
          parityScopeFailure.selectedSheet;
      result.diagnostics.surfaceCellCompletionParityAvailableComponents =
          parityScopeFailure.availableComponents;
      result.diagnostics.surfaceCellCompletionParityAvailableSheets =
          parityScopeFailure.availableSheets;
      result.diagnostics.surfaceCellCompletionParityMutationPhase =
          parityScopeFailure.mutationPhase;
    }
    const geometry::PureQuadCompletionOwnershipRejection &ownershipRejection =
        completionResult.firstCompletionOwnershipRejection;
    if (ownershipRejection.active) {
      result.diagnostics.surfaceCellCompletionOwnershipRejectionAvailable =
          true;
      result.diagnostics.surfaceCellCompletionOwnershipFailure =
          ownershipRejection.failure;
      result.diagnostics.surfaceCellCompletionOwnershipSourcePatch =
          ownershipRejection.sourcePatch;
      result.diagnostics.surfaceCellCompletionOwnershipLocalVertex =
          ownershipRejection.localVertex;
      result.diagnostics.surfaceCellCompletionOwnershipBoundaryVertex =
          ownershipRejection.boundaryVertex;
      result.diagnostics.surfaceCellCompletionOwnershipBackend =
          static_cast<int>(ownershipRejection.backend);
      result.diagnostics.surfaceCellCompletionOwnershipVariant =
          ownershipRejection.completionVariant;
      result.diagnostics.surfaceCellCompletionOwnershipStoredFace =
          ownershipRejection.storedFace;
      for (int coordinate = 0; coordinate < 3; ++coordinate) {
        result.diagnostics.surfaceCellCompletionOwnershipBarycentric[
            static_cast<std::size_t>(coordinate)] =
            ownershipRejection.barycentric(coordinate);
      }
      result.diagnostics.surfaceCellCompletionOwnershipEntityKind = 0;
      result.diagnostics.surfaceCellCompletionOwnershipSourceVertex = -1;
      result.diagnostics.surfaceCellCompletionOwnershipSourceEdge = {{-1, -1}};
      if (ownershipRejection.sourceSupport.has_value()) {
        if (const auto *vertex =
                std::get_if<authority::SourceVertexSupport>(
                    &ownershipRejection.sourceSupport.value())) {
          result.diagnostics.surfaceCellCompletionOwnershipEntityKind = 3;
          result.diagnostics.surfaceCellCompletionOwnershipSourceVertex =
              static_cast<int>(vertex->vertex.index());
        } else if (const auto *edge =
                       std::get_if<authority::SourceEdgeSupport>(
                           &ownershipRejection.sourceSupport.value())) {
          result.diagnostics.surfaceCellCompletionOwnershipEntityKind = 2;
          result.diagnostics.surfaceCellCompletionOwnershipSourceEdge = {
              {static_cast<int>(edge->edge.first().index()),
               static_cast<int>(edge->edge.second().index())}};
        } else {
          result.diagnostics.surfaceCellCompletionOwnershipEntityKind = 1;
        }
      }
      result.diagnostics.surfaceCellCompletionOwnershipCandidateFaces.clear();
      result.diagnostics.surfaceCellCompletionOwnershipCandidateFaces.reserve(
          ownershipRejection.candidateSupportedFaces.size());
      for (const authority::SourceFaceId sourceFace :
           ownershipRejection.candidateSupportedFaces) {
        result.diagnostics.surfaceCellCompletionOwnershipCandidateFaces.push_back(
            static_cast<int>(sourceFace.index()));
      }
      result.diagnostics.surfaceCellCompletionOwnershipPatchFaces =
          ownershipRejection.patchSourceFaces;
      // Raw component/sheet diagnostics are representation leaves only. The
      // ownership rejection now carries typed source support instead.
      result.diagnostics.surfaceCellCompletionOwnershipComponent = -1;
      result.diagnostics.surfaceCellCompletionOwnershipSheet = -1;
    }
    if (retainForExecution) {
      result.surfaceCellContext.simplifiedComplex = simplifiedComplexForHash;
      result.surfaceCellContext.hasSimplifiedComplex = true;
    }
    if (completionResult.is_rejected()) {
      // The typed completion failure is the terminal detail; the per-patch
      // reason stays in surfaceCellContext.completionFailure.
      return fail_surface_cells(
          SurfaceCellFailureCode::NotProductionReady, "completion",
          geometry::surface_cell_complex_completion_failure_name(
              closedCompletionFailure->kind));
    }
    if (!completionResult.is_produced()) {
      return fail_surface_cells(SurfaceCellFailureCode::NotProductionReady,
                                "completion");
    }
    auto &completionProduct = completionResult.product();
    completedPatchesProduct = completionProduct.completedPatches;
    if (retainForExecution) {
      if (completionProduct.hasPreparedComplex) {
        result.surfaceCellContext.completionComplex =
            std::move(completionProduct.preparedComplex);
        result.surfaceCellContext.hasCompletionComplex = true;
      }
      result.surfaceCellContext.patchDescriptors =
          std::move(completionProduct.descriptors.descriptors);
      result.surfaceCellContext.completionUnresolvedSingularVertices =
          std::move(completionProduct.descriptors.unresolvedSingularVertices);
      result.surfaceCellContext.hasPatchDescriptors =
          !result.surfaceCellContext.patchDescriptors.empty();
      result.surfaceCellContext.productSnapshots.completedPatches = completedPatchesProduct;
    }

    geometry::PureQuadMesh aggregateLineageMesh;
    const bool completionSucceededForRecovery = true;
    bool completionOnlyReusesSourceTrianglePairBoundaries = false;
    if (useAuthoritativePhaseFront) {
      aggregateLineageMesh = authoritativePhaseFrontMesh.mesh;
      completedPatchesProduct = {aggregateLineageMesh};
      result.surfaceCellContext.productSnapshots.completedPatches = completedPatchesProduct;
    } else {
      aggregateLineageMesh = retainForExecution
          ? completionProduct.assembly.mesh
          : std::move(completionProduct.assembly.mesh);
      completionOnlyReusesSourceTrianglePairBoundaries =
          geometry::output_is_only_paired_source_triangle_boundaries(
              aggregateLineageMesh, meshWhole.F);
    }
    if (!retainForExecution) {
      // Scalar diagnostics and the authoritative assembled mesh have been
      // extracted. Release prepared topology, descriptors, patch completions,
      // and conflict workspaces before output validation/refinalization.
      completionResult = geometry::SurfaceCellComplexCompletionResult{};
      result.surfaceCellContext.completionRetainedCapacityBytes = 0U;
      result.diagnostics.surfaceCellCompletionRetainedCapacityBytes = 0U;
      record_memory_ownership("completion", "release", 0U, 0U);
    }

    // A source-triangle pair may identify a valid source cell, but returning
    // that pair boundary as the final quad is not a remesh. Unless the caller
    // explicitly requested the proof path, prefer deterministic source-grid
    // refinement so the final output has new topology and complete lineage.
    // Pair-boundary-only output is rejected unconditionally by the lineage
    // gate below if recovery is disabled or fails.
    const bool shouldAttemptSourceGridRecovery =
        completionSucceededForRecovery &&
        completionOnlyReusesSourceTrianglePairBoundaries &&
        options.surfaceCells.allowSourceGridRecovery &&
        !options.surfaceCells.rejectPairedSourceTriangleBoundaryOutput;
    if (shouldAttemptSourceGridRecovery) {
      const FieldAlignedSourceQuadRecoveryResult recovery =
          recover_unique_field_aligned_source_quads(
              meshWhole, crossFieldProduct,
              retainedSourceAuthority,
              &hardFeatureRailEdges);
      if (recovery.success) {
        aggregateLineageMesh = recovery.mesh;
        completedPatchesProduct = {recovery.mesh};
        result.surfaceCellContext.productSnapshots.completedPatches = completedPatchesProduct;
        sourceGridRecoveryUsedProduct = true;
        result.surfaceCellContext.productSnapshots.sourceGridRecoveryUsed = true;
        completionOnlyReusesSourceTrianglePairBoundaries = false;
      }
    }

    if (!aggregateLineageMesh.quads.empty()) {
      completedVertices = aggregateLineageMesh.vertexPositions;
      completedProvenance = aggregateLineageMesh.vertexProvenance;
      completedVertexLineage = aggregateLineageMesh.vertexLineage;
      completedQuadLineage = aggregateLineageMesh.quadLineage;
      completedQuads.resize(
          static_cast<int>(aggregateLineageMesh.quads.size()), 4);
      for (int q = 0; q < completedQuads.rows(); ++q) {
        for (int c = 0; c < 4; ++c) {
          completedQuads(q, c) =
              aggregateLineageMesh.quads[static_cast<std::size_t>(q)]
                                            [static_cast<std::size_t>(c)];
        }
      }
      completedQuadCount = aggregateLineageMesh.quads.size();
    }

    result.diagnostics.surfaceCellCompletionSeconds =
        static_cast<double>(std::chrono::duration_cast<std::chrono::microseconds>(
            Clock::now() - completionStart)
            .count()) /
        1.0e6;
    result.diagnostics.surfaceCellCompletedQuadCount = completedQuadCount;
    result.diagnostics.surfaceCellCompletedQuadCountAvailable = true;
    result.diagnostics.surfaceCellProvenanceVertexCount =
        completedProvenance.size();
    result.diagnostics.surfaceCellProvenanceVertexCountAvailable = true;
    result.surfaceCellContext.completedVertices = completedVertices;
    result.surfaceCellContext.completedQuads = completedQuads;
    result.surfaceCellContext.completedProvenance = completedProvenance;
    result.surfaceCellContext.completedVertexLineage = completedVertexLineage;
    result.surfaceCellContext.completedQuadLineage = completedQuadLineage;
    // Aggregate quads may originate from different patches, so validate each
    // lineage record independently. Output made only of source-triangle pair
    // boundaries is rejected, except the authoritative phase front's own mesh:
    // its quads are cells the field constructed, which may coincide with pairs.
    const geometry::PureQuadOutputLineageValidation lineageValidation =
        geometry::validate_completed_output_lineage(
            completedVertexLineage, completedVertices.rows(),
            completedQuadLineage, completedQuads.rows(), aggregateLineageMesh,
            meshWhole.F, useAuthoritativePhaseFront);
    result.surfaceCellContext.productSnapshots.outputLineageValidation = lineageValidation;
    result.surfaceCellContext.hasCompletedPatches =
        !completedPatchesProduct.empty();
    std::uint64_t completionHash = hash_completion_mesh(
        completedVertices, completedQuads, completedProvenance);
    hash_combine_i64(
        completionHash,
        result.surfaceCellContext.completionOwnershipRepairAttempts);
    hash_combine_i64(
        completionHash,
        result.surfaceCellContext.completionTemplateInitialConflictCount);
    hash_combine_i64(
        completionHash,
        result.surfaceCellContext.completionTemplateFinalConflictCount);
    hash_combine_i64(
        completionHash,
        result.surfaceCellContext.completionTemplateConflictComponentCount);
    hash_combine_i64(
        completionHash,
        result.surfaceCellContext.completionTemplateChangedPatchCount);
    hash_combine_i64(
        completionHash,
        result.surfaceCellContext.completionTemplateAssemblyPasses);
    hash_combine_i64(
        completionHash,
        result.surfaceCellContext
            .completionOwnershipStructuralRepairAttempts);
    hash_combine_i64(
        completionHash,
        result.surfaceCellContext
            .completionOwnershipInsertedBoundaryVertices);
    hash_combine_i64(
        completionHash,
        result.surfaceCellContext
            .completionOwnershipStructuralCandidateBudget);
    hash_combine_i64(
        completionHash,
        result.surfaceCellContext
            .completionOwnershipStructuralCandidatesConsumed);
    hash_combine_i64(
        completionHash,
        result.surfaceCellContext.completionOwnershipVisitedStateCount);
    hash_combine_i64(
        completionHash,
        result.surfaceCellContext
            .completionOwnershipFullRecomputationPasses);
    hash_combine_i64(
        completionHash,
        result.surfaceCellContext
            .completionOwnershipIncrementalRecomputationPasses);
    hash_combine_i64(completionHash,
                     result.surfaceCellContext.completionOwnershipPreConflictCount);
    hash_combine_i64(completionHash,
                     result.surfaceCellContext.completionOwnershipPostConflictCount);
    hash_combine_i64(completionHash,
                     result.surfaceCellContext.completionOwnershipRetainedConflictCount);
    hash_combine_i64(completionHash,
                     result.surfaceCellContext.completionOwnershipRemovedConflictCount);
    hash_combine_i64(completionHash,
                     result.surfaceCellContext.completionOwnershipIntroducedConflictCount);
    hash_combine_i64(completionHash,
                     result.surfaceCellContext.completionOwnershipConflictComponentCount);
    hash_combine_i64(completionHash,
                     result.surfaceCellContext.completionOwnershipIndependentComponentCount);
    hash_combine_i64(completionHash,
                     result.surfaceCellContext.completionOwnershipReusedPatchCompletions);
    hash_combine_i64(completionHash,
                     result.surfaceCellContext.completionOwnershipRecomputedPatchCompletions);
    hash_combine_i64(completionHash,
        static_cast<std::int64_t>(result.surfaceCellContext
            .completionOwnershipPreConflictInventoryHash));
    hash_combine_i64(completionHash,
        static_cast<std::int64_t>(result.surfaceCellContext
            .completionOwnershipPostConflictInventoryHash));
    hash_combine_i64(completionHash,
        static_cast<std::int64_t>(result.surfaceCellContext
            .completionOwnershipConflictFrontierOwnedBytes));
    hash_combine_i64(completionHash,
        static_cast<std::int64_t>(result.surfaceCellContext
            .completionOwnershipProductCacheOwnedBytes));
    hash_combine_i64(
        completionHash,
        result.surfaceCellContext
            .completionOwnershipCurrentLiveCandidateComplexes);
    hash_combine_i64(
        completionHash,
        result.surfaceCellContext
            .completionOwnershipPeakLiveCandidateComplexes);
    hash_combine_i64(
        completionHash,
        result.surfaceCellContext.completionOwnershipLastCandidateHalfedge);
    hash_vector(completionHash,
                result.surfaceCellContext
                    .completionOwnershipLastCandidateHalfedges);
    hash_combine_i64(
        completionHash,
        result.surfaceCellContext.completionOwnershipRouteCandidateCount);
    hash_combine_i64(
        completionHash,
        static_cast<std::int64_t>(result.surfaceCellContext
                                      .completionOwnershipRollbackOwnedBytes));
    hash_combine_i64(
        completionHash,
        static_cast<std::int64_t>(result.surfaceCellContext
                                      .completionOwnershipCandidateOwnedBytes));
    hash_combine_i64(
        completionHash,
        static_cast<std::int64_t>(result.surfaceCellContext
                                      .completionOwnershipDescriptorOwnedBytes));
    hash_combine_i64(
        completionHash,
        static_cast<std::int64_t>(
            result.surfaceCellContext
                .completionOwnershipCompletedPatchOwnedBytes));
    hash_combine_i64(
        completionHash,
        static_cast<std::int64_t>(result.surfaceCellContext
                                      .completionOwnershipAssemblyOwnedBytes));
    hash_combine_i64(
        completionHash,
        static_cast<std::int64_t>(
            result.surfaceCellContext
                .completionOwnershipCurrentStructuralOwnedBytes));
    hash_combine_i64(
        completionHash,
        static_cast<std::int64_t>(result.surfaceCellContext
                                      .completionOwnershipPeakStructuralOwnedBytes));
    hash_combine_i64(
        completionHash,
        static_cast<int>(result.surfaceCellContext
                             .completionOwnershipStructuralExhaustionReason));
    hash_combine_i64(
        completionHash,
        static_cast<std::int64_t>(result.surfaceCellContext
                                      .completionOwnershipLastAffectedPatches
                                      .size()));
    for (const int patch : result.surfaceCellContext
                               .completionOwnershipLastAffectedPatches) {
      hash_combine_i64(completionHash, patch);
    }
    hash_combine_i64(
        completionHash,
        static_cast<std::int64_t>(
            result.surfaceCellContext.completionOwnershipRepairLog.size()));
    for (const geometry::SurfaceCellOwnershipRepairAttempt &attempt :
         result.surfaceCellContext.completionOwnershipRepairLog) {
      hash_combine_i64(completionHash, attempt.ordinal);
      hash_combine_i64(completionHash, static_cast<int>(attempt.action));
      hash_combine_i64(completionHash,
                       static_cast<int>(attempt.conflictClass));
      hash_combine_i64(completionHash,
                       static_cast<int>(attempt.resultingConflictClass));
      hash_combine_i64(completionHash, attempt.firstPatch);
      hash_combine_i64(completionHash, attempt.secondPatch);
      hash_combine_i64(completionHash, attempt.selectedPatch);
      hash_combine_i64(completionHash, attempt.selectedHalfedge);
      hash_vector(completionHash, attempt.selectedHalfedges);
      hash_combine_i64(
          completionHash,
          static_cast<std::int64_t>(attempt.sharedCornerIdentityHashes.size()));
      for (const std::uint64_t hash : attempt.sharedCornerIdentityHashes) {
        hash_combine_i64(completionHash, static_cast<std::int64_t>(hash));
      }
      hash_combine_i64(completionHash,
                       static_cast<std::int64_t>(attempt.routeIdentityHash));
      hash_combine_i64(completionHash, attempt.routeCandidateCount);
      hash_combine_i64(completionHash, attempt.routeIntervalCount);
      hash_combine_i64(completionHash,
                       static_cast<std::int64_t>(attempt.rollbackOwnedBytes));
      hash_combine_i64(completionHash,
                       static_cast<std::int64_t>(attempt.candidateOwnedBytes));
      hash_combine_i64(completionHash,
                       static_cast<std::int64_t>(attempt.descriptorOwnedBytes));
      hash_combine_i64(
          completionHash,
          static_cast<std::int64_t>(attempt.completedPatchOwnedBytes));
      hash_combine_i64(completionHash,
                       static_cast<std::int64_t>(attempt.assemblyOwnedBytes));
      hash_combine_i64(
          completionHash,
          static_cast<std::int64_t>(attempt.totalStructuralOwnedBytes));
      hash_combine_i64(completionHash, static_cast<int>(attempt.backend));
      hash_combine_i64(completionHash, attempt.fromVariant);
      hash_combine_i64(completionHash, attempt.toVariant);
      hash_combine_i64(completionHash, attempt.insertedVertices);
      hash_combine_i64(completionHash, attempt.splitUndirectedEdges);
      hash_combine_i64(completionHash, attempt.candidateEvaluation);
      hash_combine_i64(completionHash, attempt.structuralAttempt);
      hash_combine_i64(completionHash, attempt.fullRecomputationPass);
      hash_combine_i64(completionHash, attempt.visitedStateCount);
      hash_combine_i64(completionHash,
                       attempt.globalInsertedVerticesBefore);
      hash_combine_i64(completionHash,
                       attempt.globalInsertedVerticesAfter);
      hash_combine_i64(completionHash, attempt.liveCandidateComplexes);
      hash_combine_i64(completionHash,
                       attempt.completionSucceeded ? 1 : 0);
      hash_combine_i64(completionHash, attempt.committed ? 1 : 0);
      hash_combine_i64(completionHash, attempt.repeatedState ? 1 : 0);
      hash_combine_i64(completionHash, attempt.madeProgress ? 1 : 0);
      hash_combine_i64(completionHash,
                       attempt.introducedOwnershipClaim ? 1 : 0);
      hash_combine_i64(completionHash, attempt.preConflictCount);
      hash_combine_i64(completionHash, attempt.postConflictCount);
      hash_combine_i64(completionHash, attempt.retainedConflictCount);
      hash_combine_i64(completionHash, attempt.removedConflictCount);
      hash_combine_i64(completionHash, attempt.introducedConflictCount);
      hash_combine_i64(completionHash, attempt.reusedPatchCompletions);
      hash_combine_i64(completionHash, attempt.recomputedPatchCompletions);
      hash_combine_i64(completionHash,
                       static_cast<std::int64_t>(attempt.preConflictInventoryHash));
      hash_combine_i64(completionHash,
                       static_cast<std::int64_t>(attempt.postConflictInventoryHash));
      hash_combine_i64(completionHash, static_cast<int>(attempt.outcome));
      hash_combine_i64(
          completionHash,
          static_cast<std::int64_t>(attempt.affectedPatches.size()));
      for (const int patch : attempt.affectedPatches) {
        hash_combine_i64(completionHash, patch);
      }
      hash_combine_string(completionHash, attempt.failure);
    }
    const geometry::PureQuadCompletionOwnershipRejection &hashRejection =
        result.surfaceCellContext.firstCompletionOwnershipRejection;
    hash_combine_i64(completionHash, hashRejection.active ? 1 : 0);
    if (hashRejection.active) {
      hash_combine_string(completionHash, hashRejection.failure);
      hash_combine_i64(completionHash, hashRejection.sourcePatch);
      hash_combine_i64(completionHash, hashRejection.localVertex);
      hash_combine_i64(completionHash,
                       hashRejection.boundaryVertex ? 1 : 0);
      hash_combine_i64(completionHash,
                       static_cast<int>(hashRejection.backend));
      hash_combine_i64(completionHash, hashRejection.completionVariant);
      hash_combine_i64(completionHash, hashRejection.storedFace);
      for (int coordinate = 0; coordinate < 3; ++coordinate) {
        hash_combine_double(completionHash,
                            hashRejection.barycentric(coordinate));
      }
      hash_source_support(completionHash, hashRejection.sourceSupport);
      hash_vector(completionHash, hashRejection.candidateSupportedFaces);
      hash_vector(completionHash, hashRejection.patchSourceFaces);
    }
    const SurfaceCellObjectIdentity completionIdentity = make_identity(
        "completion", completionHash, completedQuadCount);
    mark_stage_consumed("simplification", simplificationIdentity,
                        SurfaceCellConsumptionKind::Full);
    const bool completionAccepted =
        completedQuadCount > 0U && lineageValidation.valid;
    record_surface_cell_stage("completion", simplificationIdentity,
                              completionIdentity, completionAccepted,
                              result.diagnostics.surfaceCellCompletionSeconds);
    set_last_semantic_digest(stage_digest_quad_mesh(
        "completion", completedQuads, completedVertices.rows()));
    if (!completionAccepted) {
      if (completionResult.firstParityScopeFailure.active) {
        const auto &failure = completionResult.firstParityScopeFailure;
        result.diagnostics.surfaceCellFirstInvalidProducerStage =
            "completion/parity-repair";
        result.diagnostics.surfaceCellFirstInvalidProducerReason =
            failure.mutationPhase;
        result.diagnostics.surfaceCellFirstInvalidProducerCell =
            failure.originalCell;
        result.diagnostics.surfaceCellFirstInvalidProducerHalfedge =
            failure.halfedge;
        result.diagnostics.surfaceCellFirstInvalidProducerTwin = failure.twin;
      } else if (completionResult.firstInvalidDomain.failure !=
                 geometry::SurfaceCellDomainIdentityFailureKind::None) {
        const auto &failure = completionResult.firstInvalidDomain;
        result.diagnostics.surfaceCellFirstInvalidProducerStage =
            "completion/domain-identity";
        result.diagnostics.surfaceCellFirstInvalidProducerReason =
            geometry::surface_cell_domain_identity_failure_name(
                failure.failure);
        result.diagnostics.surfaceCellFirstInvalidProducerCell = failure.cellId;
        result.diagnostics.surfaceCellFirstInvalidProducerHalfedge =
            failure.halfedgeId;
        result.diagnostics.surfaceCellFirstInvalidProducerNode = failure.nodeId;
        result.diagnostics.surfaceCellFirstInvalidProducerFace =
            failure.sourceFace;
      } else if (completionResult.firstCompletionOwnershipRejection.active) {
        const auto &failure =
            completionResult.firstCompletionOwnershipRejection;
        result.diagnostics.surfaceCellFirstInvalidProducerStage =
            "completion/ownership";
        result.diagnostics.surfaceCellFirstInvalidProducerReason =
            failure.failure;
        result.diagnostics.surfaceCellFirstInvalidProducerCell =
            failure.sourcePatch;
        result.diagnostics.surfaceCellFirstInvalidProducerVertex =
            failure.localVertex;
        result.diagnostics.surfaceCellFirstInvalidProducerFace =
            failure.storedFace;
        if (failure.sourceSupport.has_value()) {
          if (const auto *edge =
                  std::get_if<authority::SourceEdgeSupport>(
                      &failure.sourceSupport.value())) {
            result.diagnostics.surfaceCellFirstInvalidProducerEdgeFirst =
                static_cast<int>(edge->edge.first().index());
            result.diagnostics.surfaceCellFirstInvalidProducerEdgeSecond =
                static_cast<int>(edge->edge.second().index());
          }
        }
      } else if (result.diagnostics.surfaceCellFirstInvalidProducerStage.empty()) {
        // Preserve an earlier typed producer rejection. A generic completion
        // failure, especially one with an empty detail string, is later
        // evidence and must not erase the first authoritative failure.
        result.diagnostics.surfaceCellFirstInvalidProducerStage =
            "completion";
        const auto *completionFailure = completionResult.rejection();
        result.diagnostics.surfaceCellFirstInvalidProducerReason =
            completionFailure == nullptr || completionFailure->detail.empty()
                ? lineageValidation.failure
                : completionFailure->detail;
      }
      return fail_surface_cells(SurfaceCellFailureCode::NotProductionReady,
                                "completion");
    }
    completedSurfaceCellStages.push_back("completion");
    if (options.surfaceCells.injectFailureAfterStage == 8) {
      return fail_surface_cells(SurfaceCellFailureCode::InjectedStageFailure,
                                "completion");
    }

    const auto optimizationStart = Clock::now();
    if (completedVertices.rows() > 0 && completedQuads.rows() > 0) {
      // Completion is the single writer of quad orientation: its embedding
      // test rejects any quad facing away from the source. Later stages
      // validate that orientation and never rewrite it (DESIGN 3, RA-209).
      geometry::SurfaceOptimizationConstraints constraints;
      constraints.sourceVertices = meshWhole.V;
      constraints.sourceFaces = meshWhole.F;
      constraints.sourceNormals = meshWhole.faceNormals;
      constraints.sourceFieldX = faceAxisX;
      constraints.sourceFieldY = faceAxisY;
      constraints.sourceAuthority = retainedSourceAuthority;
      constraints.sourceHardFeatureEdges = hardFeatureRailEdges;
      constraints.outputQuadSourceFaces.assign(
          static_cast<std::size_t>(completedQuads.rows()), -1);
      constraints.constrainVerticesToProvenanceEntities =
          sourceGridRecoveryUsedProduct ||
          useAuthoritativePhaseFront;
      // PureQuadFaceLineage::sourcePatch is an arrangement patch identity,
      // not a source-triangle row. Leaving these entries unset makes the
      // optimizer derive each quad's exact compatible source chart from its
      // four vertex provenance records instead of projecting onto an unrelated
      // triangle that happens to share the same integer id.
      constraints.sourceVertexFaces.resize(
          static_cast<std::size_t>(meshWhole.V.rows()));
      for (int face = 0; face < meshWhole.F.rows(); ++face) {
        for (int corner = 0; corner < meshWhole.F.cols(); ++corner) {
          const int vertex = meshWhole.F(face, corner);
          if (vertex >= 0 && vertex < meshWhole.V.rows()) {
            constraints.sourceVertexFaces[static_cast<std::size_t>(vertex)]
                .push_back(face);
          }
          const int next =
              meshWhole.F(face, (corner + 1) % meshWhole.F.cols());
          if (vertex >= 0 && next >= 0 && vertex != next) {
            constraints.sourceEdgeFaces[std::minmax(vertex, next)].push_back(
                face);
          }
        }
      }
      // The uniform and periodic phase-front producers lay their lattices at
      // tracingOptions.defaultTargetSize, the mean of the per-vertex field,
      // which is also the global optimization target below. A per-vertex size
      // term would pull such a lattice toward a graded spacing it cannot take,
      // so those products keep the optimizer on the global target. Bounded-disk
      // products keep the per-vertex term: there the global target changes the
      // output only negligibly and costs extra optimizer iterations.
      const bool latticeOnGlobalTarget =
          useAuthoritativePhaseFront && !boundedDiskPhaseFront;
      if (!latticeOnGlobalTarget) {
        constraints.localTargetSize = targetSize.targetSize;
      }
      constexpr double kSourceGridRecoverySubdivisionScale = 0.5;
      double effectiveOptimizationTargetSize = tracingOptions.defaultTargetSize;
      if (sourceGridRecoveryUsedProduct) {
        const double requestedRecoveryTargetSize =
            targetSizeOptions.baseSize * kSourceGridRecoverySubdivisionScale;
        const SourceGridRecoveryTargetSizeResult recoveryTargetSize =
            make_source_grid_recovery_target_size(
                meshWhole.V, meshWhole.F, completedVertices, completedQuads,
                completedProvenance, requestedRecoveryTargetSize,
                options.surfaceCells.maxSourceGridRecoveryTargetRelaxation);
        sourceGridRecoveryTargetSizeProduct = recoveryTargetSize.targetSize;
        hasSourceGridRecoveryTargetSizeProduct =
            recoveryTargetSize.targetSize.size() == meshWhole.V.rows();
        sourceGridRecoveryTargetSizeRelaxedProduct = recoveryTargetSize.relaxed;
        sourceGridRecoveryTargetSizeMaxRelaxationRatioProduct =
            recoveryTargetSize.maxRelaxationRatio;
        result.surfaceCellContext.productSnapshots.sourceGridRecoveryTargetSize =
            sourceGridRecoveryTargetSizeProduct;
        result.surfaceCellContext.productSnapshots.hasSourceGridRecoveryTargetSize =
            hasSourceGridRecoveryTargetSizeProduct;
        result.surfaceCellContext.productSnapshots.sourceGridRecoveryTargetSizeRelaxed =
            sourceGridRecoveryTargetSizeRelaxedProduct;
        result.surfaceCellContext.productSnapshots.sourceGridRecoveryTargetSizeMaxRelaxationRatio =
            sourceGridRecoveryTargetSizeMaxRelaxationRatioProduct;
        result.diagnostics.surfaceCellSourceGridRecoveryTargetSizeRelaxed =
            recoveryTargetSize.relaxed;
        result.diagnostics
            .surfaceCellSourceGridRecoveryTargetSizeMaxRelaxationRatio =
            recoveryTargetSize.maxRelaxationRatio;
        if (recoveryTargetSize.valid) {
          constraints.localTargetSize = recoveryTargetSize.targetSize;
          effectiveOptimizationTargetSize =
              recoveryTargetSize.targetSize.mean();
        } else {
          // Preserve the requested target so an excessive or infeasible
          // topology relaxation is rejected by the normal validation stage.
          constraints.localTargetSize = Eigen::VectorXd::Constant(
              meshWhole.V.rows(), requestedRecoveryTargetSize);
          effectiveOptimizationTargetSize = requestedRecoveryTargetSize;
        }
      }
      constraints.vertexProvenance = completedProvenance;
      if (useAuthoritativePhaseFront) {
        project_surface_cell_vertex_chart_authority(
            completedVertexLineage, static_cast<int>(completedVertices.rows()),
            authoritativeRails.size(), constraints.vertexChartAuthority);
      }
      fill_surface_cell_rail_constraints(authoritativeRails, completedVertices,
                                         completedProvenance, constraints);
      if (useAuthoritativePhaseFront &&
          !project_materialized_hard_feature_rails_from_lineage(
              authoritativeRails, completedQuads, completedVertexLineage,
              constraints)) {
        result.diagnostics.surfaceCellFirstInvalidProducerStage =
            "completion/feature-authority";
        result.diagnostics.surfaceCellFirstInvalidProducerReason =
            "InvalidMaterializedHardFeatureAuthority";
        return fail_surface_cells(SurfaceCellFailureCode::NotProductionReady,
                                  "completion");
      }
      if ((sourceGridRecoveryUsedProduct ||
           useAuthoritativePhaseFront) &&
          !aggregateLineageMesh.boundaryLoops.empty()) {
        constraints.authoritativeBoundaryEdges.clear();
        constraints.authoritativeBoundaryLoops =
            aggregateLineageMesh.boundaryLoops;
        constraints.authoritativeBoundaryLoop =
            constraints.authoritativeBoundaryLoops.front();
        for (const std::vector<int> &loop :
             constraints.authoritativeBoundaryLoops) {
          for (std::size_t index = 0; index < loop.size(); ++index) {
            constraints.authoritativeBoundaryEdges.insert(std::minmax(
                loop[index], loop[(index + 1U) % loop.size()]));
          }
        }
        std::vector<std::set<int>> recoveredNeighbors(
            static_cast<std::size_t>(completedVertices.rows()));
        for (int face = 0; face < completedQuads.rows(); ++face) {
          for (int corner = 0; corner < 4; ++corner) {
            const int first = completedQuads(face, corner);
            const int second = completedQuads(face, (corner + 1) % 4);
            if (first >= 0 && second >= 0 &&
                first < completedVertices.rows() &&
                second < completedVertices.rows()) {
              recoveredNeighbors[static_cast<std::size_t>(first)].insert(second);
              recoveredNeighbors[static_cast<std::size_t>(second)].insert(first);
            }
          }
        }
        // The recovery construct explicitly owns the refined boundary
        // topology. Use those source-authoritative loops to define corner and
        // edge-point valence instead of the geometry-only angle heuristic.
        for (const int vertex : aggregateLineageMesh.boundaryVertices) {
          if (vertex >= 0 && vertex < completedVertices.rows()) {
            constraints.boundaryValenceTargets[vertex] = static_cast<int>(
                recoveredNeighbors[static_cast<std::size_t>(vertex)].size());
          }
        }
      }
      if (!geometry::source_optimization_has_complete_authority(constraints)) {
        result.diagnostics.surfaceCellFirstInvalidProducerStage =
            "optimization/source-authority";
        result.diagnostics.surfaceCellFirstInvalidProducerReason =
            "MissingSourceAuthority";
        return fail_surface_cells(SurfaceCellFailureCode::NotProductionReady,
                                  "optimization");
      }
      geometry::fill_required_singularity_valence_targets(
          meshWhole.V, meshWhole.F,
          crossFieldProduct.singularCycles,
          crossFieldProduct.singularIndices,
          completedVertices, completedProvenance, constraints);
      geometry::SurfaceOptimizationOptions optimizationOptions;
      optimizationOptions.targetSize = effectiveOptimizationTargetSize;
      optimizationOptions.maxIterations =
          std::max(0, options.surfaceCells.optimizerMaxIterations);
      optimizationOptions.maxLineSearchTrials =
          std::max(0, options.surfaceCells.optimizerMaxLineSearchTrials);
      optimizationOptions.enforceOptimizerTimeGate =
          options.surfaceCells.enforceOptimizerTimeGate;
      optimizationOptions.maxOptimizerTimeRatio =
          options.surfaceCells.maxOptimizerTimeRatio;
      geometry::SurfaceOptimizationResult completedCheckpoint;
      completedCheckpoint.vertices = completedVertices;
      completedCheckpoint.quads = completedQuads;
      completedCheckpoint.vertexProvenance = completedProvenance;
      completedCheckpoint.initialEnergy =
          geometry::evaluate_surface_optimization_energy(
              completedVertices, completedQuads, constraints,
              optimizationOptions);
      completedCheckpoint.finalEnergy = completedCheckpoint.initialEnergy;
      const geometry::SurfaceFinalValidationReport completedValidation =
          geometry::validate_source_authoritative_final_surface_mesh(
              completedCheckpoint.vertices, completedCheckpoint.quads,
              constraints, completedCheckpoint, optimizationOptions, 0.0,
              std::numeric_limits<double>::infinity());
      if (!completedValidation.accepted) {
        optimizationProduct = completedCheckpoint;
        validationProduct = completedValidation;
        result.surfaceCellContext.productSnapshots.optimizationResult = completedCheckpoint;
        result.surfaceCellContext.productSnapshots.hasOptimizationResult = true;
        result.surfaceCellContext.productSnapshots.validationResult = completedValidation;
        result.surfaceCellContext.productSnapshots.hasValidationResult = true;
        result.diagnostics.surfaceCellOptimizationIterationCount = 0U;
        result.diagnostics.surfaceCellOptimizationIterationCountAvailable =
            true;
        result.diagnostics.surfaceCellOptimizationSeconds = 0.0;
        result.diagnostics.surfaceCellValidationFailureCountAvailable = true;
        result.diagnostics.surfaceCellValidationFailures =
            surface_cell_validation_failure_count(completedValidation);
        result.diagnostics.surfaceCellFirstInvalidProducerStage =
            "completion/output-validation";
        if (!completedValidation.strictValidationIssues.empty()) {
          const validation::MeshValidationIssue &issue =
              completedValidation.strictValidationIssues.front();
          result.diagnostics.surfaceCellFirstInvalidProducerReason =
              validation::mesh_validation_failure_name(issue.code);
          result.diagnostics.surfaceCellFirstInvalidProducerFace = issue.face;
          result.diagnostics.surfaceCellFirstInvalidProducerVertex =
              issue.vertex;
          result.diagnostics.surfaceCellFirstInvalidProducerEdgeFirst =
              issue.edgeFirst;
          result.diagnostics.surfaceCellFirstInvalidProducerEdgeSecond =
              issue.edgeSecond;
          if (issue.face >= 0 &&
              issue.face < static_cast<int>(completedQuadLineage.size())) {
            result.diagnostics.surfaceCellFirstInvalidProducerCell =
                completedQuadLineage[static_cast<std::size_t>(issue.face)]
                    .sourcePatch;
          }
        } else if (!completedValidation.authoritativeFeatureRailsPassed) {
          result.diagnostics.surfaceCellFirstInvalidProducerReason =
              "MissingFeatureRail";
          result.diagnostics.surfaceCellFirstInvalidProducerValidationIssue =
              "MissingFeatureRail";
        } else {
          result.diagnostics.surfaceCellFirstInvalidProducerReason =
              "AggregateCompletionValidationFailure";
        }
        // The rejecting check is the terminal detail, as for a rejected
        // completion (CB75).
        return fail_surface_cells(
            SurfaceCellFailureCode::NotProductionReady, "completion",
            result.diagnostics.surfaceCellFirstInvalidProducerReason);
      }

      geometry::SurfaceOptimizationResult optimization =
          geometry::optimize_source_authoritative_surface_mesh(
              completedVertices, completedQuads, constraints,
              optimizationOptions);
      const auto optimizationEnd = Clock::now();
      const double optimizationSeconds =
          static_cast<double>(std::chrono::duration_cast<std::chrono::microseconds>(
              optimizationEnd - optimizationStart)
              .count()) /
          1.0e6;
      const auto validationStart = Clock::now();
      geometry::SurfaceFinalValidationReport validation =
          geometry::validate_source_authoritative_final_surface_mesh(
              optimization.vertices, optimization.quads, constraints,
              optimization, optimizationOptions, optimizationSeconds,
              std::numeric_limits<double>::infinity());
      if (!validation.accepted) {
        geometry::SurfaceOptimizationResult recovered =
            completedCheckpoint;
        recovered.rolledBackToInput = true;
        geometry::SurfaceFinalValidationReport recoveredValidation =
            completedValidation;
        if (recoveredValidation.accepted) {
          optimization = std::move(recovered);
          validation = std::move(recoveredValidation);
        }
      }
      const auto validationEnd = Clock::now();
      const double endToEndSeconds =
          static_cast<double>(std::chrono::duration_cast<std::chrono::microseconds>(
              validationEnd - pipelineStart)
              .count()) /
          1.0e6;
      validation.optimizerTimeWithinGate =
          optimizationSeconds <=
          optimizationOptions.maxOptimizerTimeRatio *
              std::max(1.0e-12, endToEndSeconds);
      result.diagnostics.surfaceCellOptimizationIterationCount =
          optimization.iterations.size();
      result.diagnostics.surfaceCellOptimizationSeconds = optimizationSeconds;
      result.diagnostics.surfaceCellOptimizationIterationCountAvailable = true;
      result.diagnostics.surfaceCellProvenanceVertexCount =
          optimization.vertexProvenance.size();
      result.diagnostics.surfaceCellProvenanceVertexCountAvailable = true;
      std::uint64_t optimizationHash = structural_hash_seed("optimization");
      hash_combine_u64(optimizationHash, completionIdentity.structuralHash);
      hash_matrix(optimizationHash, optimization.vertices);
      hash_matrix(optimizationHash, optimization.quads);
      optimizationProduct = optimization;
      result.surfaceCellContext.productSnapshots.optimizationResult = optimization;
      result.surfaceCellContext.productSnapshots.hasOptimizationResult = true;
      const SurfaceCellObjectIdentity optimizationIdentity = make_identity(
          "optimization", optimizationHash,
          static_cast<std::size_t>(optimization.quads.rows()));
      mark_stage_consumed("completion", completionIdentity,
                          SurfaceCellConsumptionKind::Full);
      record_surface_cell_stage("optimization", completionIdentity,
                                optimizationIdentity, true,
                                result.diagnostics.surfaceCellOptimizationSeconds);
      set_last_semantic_digest(stage_digest_quad_mesh(
          "optimization", optimization.quads, optimization.vertices.rows()));

      completedSurfaceCellStages.push_back("optimization");
      if (options.surfaceCells.injectFailureAfterStage == 9) {
        return fail_surface_cells(SurfaceCellFailureCode::InjectedStageFailure,
                                  "optimization");
      }
      validationProduct = validation;
      result.surfaceCellContext.productSnapshots.validationResult = validation;
      result.surfaceCellContext.productSnapshots.hasValidationResult = true;
      result.diagnostics.surfaceCellValidationSeconds =
          std::chrono::duration<double>(validationEnd - validationStart).count();
      result.diagnostics.surfaceCellValidationFailures =
          surface_cell_validation_failure_count(validation);
      result.diagnostics.surfaceCellValidationFailureCountAvailable = true;
      std::uint64_t validationHash = hash_surface_cell_validation(validation);
      hash_combine_u64(validationHash, optimizationIdentity.structuralHash);
      const SurfaceCellObjectIdentity validationIdentity = make_identity(
          "validation", validationHash,
          static_cast<std::size_t>(optimization.quads.rows()));
      mark_stage_consumed("optimization", optimizationIdentity,
                          SurfaceCellConsumptionKind::Full);
      record_surface_cell_stage("validation", optimizationIdentity,
                                validationIdentity, true,
                                result.diagnostics.surfaceCellValidationSeconds);
      set_last_semantic_digest(stage_digest_validation(validation));
      completedSurfaceCellStages.push_back("validation");
      if (options.surfaceCells.injectFailureAfterStage == 10) {
        return fail_surface_cells(SurfaceCellFailureCode::InjectedStageFailure,
                                  "validation");
      }
      if (validation.accepted) {
        result.vertices = optimization.vertices;
        result.faces = optimization.quads;
        result.degrees = Eigen::VectorXi::Constant(optimization.quads.rows(), 4);
        result.outputVertexProvenance = optimization.vertexProvenance;
        result.outputVertexLineage = completedVertexLineage;
        result.outputQuadLineage = completedQuadLineage;
        result.diagnostics.surfaceCellRemeshOccurred = true;
        result.diagnostics.surfaceCellSourceGridRecoveryUsed =
            sourceGridRecoveryUsedProduct;
        result.diagnostics.surfaceCellOutputOrigin =
            sourceGridRecoveryUsedProduct
                ? SurfaceCellOutputOrigin::SourceGridRecovery
                : SurfaceCellOutputOrigin::CompletedSurfaceCells;
        result.diagnostics.terminalFailureCode = "None";
        result.diagnostics.terminalFailureStage.clear();

        if (componentProducts != nullptr) {
          componentProducts->sourceTopologyRegions = sourceTopologyRegionsProduct;
          componentProducts->fieldTransportAtlas = fieldTransportAtlasProduct;
          componentProducts->fieldAlignedCurveNetwork = fieldAlignedNetworkProduct;
          componentProducts->surfaceCutGraph = surfaceCutGraphProduct;
          componentProducts->globalTopologyPlan = globalTopologyPlanProduct;
          componentProducts->globalConformityBaseline =
              globalConformityBaselineProduct;
          componentProducts->authoritativeRails = authoritativeRails;
          componentProducts->sourceSurfaceLabels = sourceSurfaceLabels;
          componentProducts->completedPatches = completedPatchesProduct;
          componentProducts->sourceGridRecoveryUsed =
              sourceGridRecoveryUsedProduct;
          componentProducts->sourceGridRecoveryTargetSize =
              sourceGridRecoveryTargetSizeProduct;
          componentProducts->hasSourceGridRecoveryTargetSize =
              hasSourceGridRecoveryTargetSizeProduct;
          componentProducts->sourceGridRecoveryTargetSizeRelaxed =
              sourceGridRecoveryTargetSizeRelaxedProduct;
          componentProducts->sourceGridRecoveryTargetSizeMaxRelaxationRatio =
              sourceGridRecoveryTargetSizeMaxRelaxationRatioProduct;
          componentProducts->optimizationResult = optimizationProduct;
          componentProducts->validationResult = validationProduct;
        }

        update_overall_pipeline_time();
        record_face_degree_histogram(result);
        clear_unrequested_intermediate_context();
        return std::move(result).finish_produced(RemeshProductKind::Meshed,
                                                 crossFieldAccepted);
      }
    } else {
      result.diagnostics.surfaceCellOptimizationIterationCount = 0U;
    }
    if (!result.diagnostics.surfaceCellOptimizationIterationCountAvailable) {
      result.diagnostics.surfaceCellOptimizationSeconds =
          static_cast<double>(std::chrono::duration_cast<std::chrono::microseconds>(
              Clock::now() - optimizationStart)
              .count()) /
          1.0e6;
      result.diagnostics.surfaceCellOptimizationIterationCountAvailable = true;
      const SurfaceCellObjectIdentity emptyOptimizationIdentity = make_identity(
          "optimization", structural_hash_seed("optimization"), 0U);
      mark_stage_consumed("completion", completionIdentity,
                          SurfaceCellConsumptionKind::Full);
      record_surface_cell_stage("optimization", completionIdentity,
                                emptyOptimizationIdentity, true,
                                result.diagnostics.surfaceCellOptimizationSeconds);

      completedSurfaceCellStages.push_back("optimization");
      if (options.surfaceCells.injectFailureAfterStage == 9) {
        return fail_surface_cells(SurfaceCellFailureCode::InjectedStageFailure,
                                  "optimization");
      }
    }

    if (validationProduct.has_value() &&
        !validationProduct->strictValidationIssues.empty()) {
      const validation::MeshValidationIssue &issue =
          validationProduct->strictValidationIssues.front();
      result.diagnostics.surfaceCellFirstInvalidProducerStage =
          "optimization/output-validation";
      result.diagnostics.surfaceCellFirstInvalidProducerReason =
          std::string(validation::mesh_validation_failure_name(issue.code));
      result.diagnostics.surfaceCellFirstInvalidProducerFace = issue.face;
      result.diagnostics.surfaceCellFirstInvalidProducerVertex = issue.vertex;
      result.diagnostics.surfaceCellFirstInvalidProducerEdgeFirst =
          issue.edgeFirst;
      result.diagnostics.surfaceCellFirstInvalidProducerEdgeSecond =
          issue.edgeSecond;
    } else if (result.diagnostics.surfaceCellFirstInvalidProducerStage.empty()) {
      result.diagnostics.surfaceCellFirstInvalidProducerStage = "validation";
      result.diagnostics.surfaceCellFirstInvalidProducerReason =
          "AggregateValidationFailure";
    }
    return fail_surface_cells(SurfaceCellFailureCode::NotProductionReady,
                              "validation");
  }
  const auto log_phase = [&](const char *label) {
    const auto now = Clock::now();
    const auto phaseSeconds =
        static_cast<double>(std::chrono::duration_cast<std::chrono::microseconds>(now - phaseStart)
            .count()) /
        1e+6;
    const auto totalSeconds =
        static_cast<double>(std::chrono::duration_cast<std::chrono::microseconds>(now -
                                                              pipelineStart)
            .count()) /
        1e+6;
    if (options.verbose) {
      directional::diagnostic_stdout()
          << "[Directional::pipeline::remesh_from_raw_cross_field_impl()]: "
          << label << " completed in " << phaseSeconds << " s (total "
          << totalSeconds << " s)" << std::endl;
    }
    phaseStart = now;
    return phaseSeconds;
  };
  directional::RemeshDiagnostics diagnostics;
  diagnostics.remeshBackend = remesh_backend_name(RemeshBackend::LegacyInteger);
  diagnostics.requestedBackend =
      remesh_backend_name(RemeshBackend::LegacyInteger);
  diagnostics.executedBackend = remesh_backend_name(RemeshBackend::LegacyInteger);
  diagnostics.surfaceCellFallbackPolicy =
      surface_cell_fallback_policy_name(options.surfaceCells.fallbackPolicy);

  // if (options.featureAlign) {
  //   throw std::runtime_error("featureAlign is not supported by the headless "
  //                            "Directional pipeline yet.");
  // }
  if (rawCrossField.rows() != meshWhole.F.rows() ||
      rawCrossField.cols() != 12) {
    throw std::runtime_error(
        "rawCrossField must have shape (#F, 12) for a 4-RoSy cross field.");
  }

  TriMesh workingMesh = meshWhole;
  Eigen::MatrixXd workingRawCrossField = rawCrossField;
  if (options.preconditionInputMesh) {
    report_progress(options.progress, 3, 100, "Preconditioning input mesh");
    geometry::BoundedMeshPreconditionerOptions preconditionOptions;
    preconditionOptions.enabled = true;
    preconditionOptions.targetFaceRatio = options.preconditionTargetFaceRatio;
    preconditionOptions.maxFaceRatio = options.preconditionMaxFaceRatio;
    preconditionOptions.minFaceRatio = options.preconditionMinFaceRatio;
    preconditionOptions.sharpAngleDegrees =
        options.preconditionSharpAngleDegrees;
    preconditionOptions.featureMap = options.featureMap;
    const geometry::BoundedMeshPreconditionerResult preconditioned =
        geometry::BoundedMeshPreconditioner::precondition(
            meshWhole.V, meshWhole.F, preconditionOptions);
    diagnostics.preconditioningSeconds += log_phase("input preconditioning");
    copy_adaptive_feature_diagnostics(diagnostics, preconditioned);
    diagnostics.preconditioningFlipsAccepted = preconditioned.flipsAccepted;
    diagnostics.preconditioningCollapsesAccepted =
        preconditioned.collapsesAccepted;
    diagnostics.preconditioningSplitsAccepted = preconditioned.splitsAccepted;
    diagnostics.preconditioningInputTriangleCount =
        preconditioned.inputTriangleCount;
    diagnostics.preconditioningOutputTriangleCount =
        preconditioned.outputTriangleCount;
    diagnostics.preconditioningMinAngleBefore =
        preconditioned.before.minTriangleAngleDegrees;
    diagnostics.preconditioningMinAngleAfter =
        preconditioned.after.minTriangleAngleDegrees;
    diagnostics.preconditioningAspectRatioP95Before =
        preconditioned.before.aspectRatioP95;
    diagnostics.preconditioningAspectRatioP95After =
        preconditioned.after.aspectRatioP95;
    diagnostics.preconditioningAspectRatioP99Before =
        preconditioned.before.aspectRatioP99;
    diagnostics.preconditioningAspectRatioP99After =
        preconditioned.after.aspectRatioP99;
    diagnostics.preconditioningEdgeLengthCvBefore =
        preconditioned.before.edgeLengthCoefficientOfVariation;
    diagnostics.preconditioningEdgeLengthCvAfter =
        preconditioned.after.edgeLengthCoefficientOfVariation;
    try {
      workingMesh.set_mesh(preconditioned.vertices, preconditioned.faces);
      workingRawCrossField =
          fields::CrossFieldTransfer::transfer_raw_field_nearest_face(
              meshWhole, rawCrossField, workingMesh,
              options.normalizeDirections);
      diagnostics.fieldSetupSeconds += log_phase("cross-field transfer");
    } catch (const std::exception &) {
      workingMesh = meshWhole;
      workingRawCrossField = rawCrossField;
      diagnostics.preconditioningFlipsAccepted = 0;
      diagnostics.preconditioningCollapsesAccepted = 0;
      diagnostics.preconditioningSplitsAccepted = 0;
      diagnostics.preconditioningOutputTriangleCount =
          static_cast<std::size_t>(meshWhole.F.rows());
      diagnostics.preconditioningMinAngleAfter =
          diagnostics.preconditioningMinAngleBefore;
      diagnostics.preconditioningAspectRatioP95After =
          diagnostics.preconditioningAspectRatioP95Before;
      diagnostics.preconditioningAspectRatioP99After =
          diagnostics.preconditioningAspectRatioP99Before;
      diagnostics.preconditioningEdgeLengthCvAfter =
          diagnostics.preconditioningEdgeLengthCvBefore;
      log_phase("discard invalid preconditioning output");
    }
  } else {
    diagnostics.preconditioningInputTriangleCount =
        static_cast<std::size_t>(meshWhole.F.rows());
    diagnostics.preconditioningOutputTriangleCount =
        static_cast<std::size_t>(meshWhole.F.rows());
  }

  report_progress(options.progress, 5, 100, "Initializing tangent bundle");
  PCFaceTangentBundle tangentBundle;
  tangentBundle.init(workingMesh);
  diagnostics.tangentBundleInitializationSeconds +=
      log_phase("PCFaceTangentBundle::init");

  report_progress(options.progress, 10, 100, "Preparing raw cross field");
  CartesianField rawField;
  rawField.init(tangentBundle, fieldTypeEnum::RAW_FIELD, 4);
  rawField.set_extrinsic_field(workingRawCrossField);
  diagnostics.fieldSetupSeconds +=
      log_phase("CartesianField::init + set_extrinsic_field");
  report_progress(options.progress, 15, 100, "Computing field matching");
  principal_matching(rawField);
  diagnostics.principalMatchingSeconds += log_phase("principal_matching");

  IntegrationData integration(4);
  integration.lengthRatio = options.lengthRatio;
  integration.absoluteTargetLength = options.absoluteTargetLength;
  integration.integralSeamless = options.integralSeamless;
  integration.roundSeams = options.roundSeams;
  integration.verbose = options.verbose;
  integration.solveStrategy = options.integrationSolveStrategy;
  integration.adaptiveOptions = options.adaptiveIntegration;
  integration.integerBatchOptions = options.integerBatching;
  integration.integerTransitionBasisOptions = options.integerTransitionBasis;
  integration.targetedStiffening = options.targetedStiffening;
  integration.targetedStiffening.enabled =
      options.useTargetedParametrizationStiffening &&
      options.targetedStiffening.enabled;
  integration.skipConstraintRankReduction = options.skipConstraintRankReduction;

  report_progress(options.progress, 20, 100, "Setting up integration");
  TriMesh meshCut;
  CartesianField combedField;
  setup_integration(rawField, integration, meshCut, combedField);
  diagnostics.setupIntegrationSeconds += log_phase("setup_integration");

  report_progress(options.progress, 21, 100, "Solving field integration");
  if (!options.verbose && options.progress) {
    integration.progress =
        [callback = options.progress](const std::size_t current,
                                      const std::size_t total,
                                      const std::string_view task) {
          constexpr std::size_t first = 21;
          constexpr std::size_t last = 75;
          const std::size_t safeTotal = std::max<std::size_t>(total, 1);
          const std::size_t safeCurrent =
              std::min(std::max<std::size_t>(current, 1), safeTotal);
          const std::size_t mapped =
              safeTotal == 1
                  ? last
                  : first + (safeCurrent - 1) * (last - first) /
                                (safeTotal - 1);
          report_progress(callback, mapped, 100, task);
        };
  }
  Eigen::MatrixXd cutFunctions;
  Eigen::MatrixXd cutCornerFunctions;
  if (!integrate(combedField, integration, meshCut, cutFunctions,
                 cutCornerFunctions)) {
    throw std::runtime_error(
        "Field integration failed; the mesher cannot continue.");
  }
  diagnostics.integrationTotalSeconds += log_phase("integrate");
  diagnostics.integration = integration.diagnostics;

  if (options.stopAfterIntegration) {
    RemeshResultBuilder result;
    result.rawCrossField = rawField.extField;
    result.crossFieldMatching = rawField.matching;
    result.crossFieldEffort = rawField.effort;
    result.crossFieldSingularCycles = rawField.singLocalCycles;
    result.crossFieldSingularIndices = rawField.singIndices;
    result.cutVertices = meshCut.V;
    result.cutFaces = meshCut.F;
    result.cutFunctions = cutFunctions;
    result.cutCornerFunctions = cutCornerFunctions;
    diagnostics.overallPipelineSeconds = remesh_elapsed_seconds(pipelineStart);
    diagnostics.overallPipelineTimeAvailable = true;
    result.diagnostics = diagnostics;
    report_progress(options.progress, 100, 100,
                    "Finalizing integration-only result");
    return std::move(result).finish_produced(
        RemeshProductKind::IntegrationOnly, true);
  }

  report_progress(options.progress, 80, 100, "Preparing mesher");
  MesherData mesherData;
  mesherData.verbose = options.verbose;
  mesherData.simplificationBackend =
      options.useTriFlowDcelSimplification
          ? MesherSimplificationBackend::TriFlowDCEL
          : MesherSimplificationBackend::Directional;
  mesherData.useFunctionSkeletonCleanup = options.useFunctionSkeletonCleanup;
  mesherData.useLocalPatchPrevalidation = options.useLocalPatchPrevalidation;
  mesherData.useLocalPatchQuadrangulationFallback =
      options.useLocalPatchQuadrangulationFallback;
  if (!options.verbose && options.progress) {
    mesherData.progress =
        [callback = options.progress](const std::size_t current,
                                      const std::size_t total,
                                      const std::string_view task) {
          constexpr std::size_t first = 81;
          constexpr std::size_t last = 99;
          const std::size_t safeTotal = std::max<std::size_t>(total, 1);
          const std::size_t safeCurrent =
              std::min(current, safeTotal);
          const std::size_t mapped =
              first + safeCurrent * (last - first) / safeTotal;
          report_progress(callback, mapped, 100, task);
        };
  }
  setup_mesher(meshCut, integration, mesherData);
  diagnostics.setupMesherSeconds += log_phase("setup_mesher");
  if (options.mesherDataCallback) {
    options.mesherDataCallback(mesherData);
  }

  RemeshResultBuilder result;
  result.rawCrossField = rawField.extField;
  result.crossFieldMatching = rawField.matching;
  result.crossFieldEffort = rawField.effort;
  result.crossFieldSingularCycles = rawField.singLocalCycles;
  result.crossFieldSingularIndices = rawField.singIndices;
  result.cutVertices = meshCut.V;
  result.cutFaces = meshCut.F;
  result.cutFunctions = cutFunctions;
  result.cutCornerFunctions = cutCornerFunctions;
  report_progress(options.progress, 81, 100, "Generating output mesh");
  const bool mesherSucceeded =
      mesher(workingMesh, mesherData, result.vertices, result.degrees,
             result.faces);
  diagnostics.mesherTotalSeconds += log_phase("mesher");
  diagnostics.mesher = mesherData.diagnostics;
  diagnostics.overallPipelineSeconds = remesh_elapsed_seconds(pipelineStart);
  diagnostics.overallPipelineTimeAvailable = true;
  result.diagnostics = diagnostics;
  record_face_degree_histogram(result);
  report_progress(options.progress, 100, 100, "Finalizing remesh result");
  if (!mesherSucceeded) {
    RemeshFailure failure;
    failure.kind = RemeshFailureKind::MesherRejected;
    failure.stage = "mesher";
    failure.crossFieldAccepted = true;
    return std::move(result).finish_rejected(std::move(failure));
  }
  return std::move(result).finish_produced(RemeshProductKind::Meshed, true);
}

} // namespace directional::pipeline

namespace directional::pipeline {

RemeshResult
remesh_from_raw_cross_field_impl(const TriMesh &meshWhole,
                                 const Eigen::MatrixXd &rawCrossField,
                                 const RemeshOptions &options,
                                 const fields::CrossFieldResult *authoritativeCrossField) {
  return remesh_from_raw_cross_field_impl_with_stage_products(
      meshWhole, rawCrossField, options, authoritativeCrossField, nullptr,
      nullptr,
      authoritativeCrossField == nullptr ? CrossFieldOrigin::RawRays
                                         : CrossFieldOrigin::CallerResult);
}

namespace {

RemeshResult remesh_surface_cells_from_cross_field_with_stage_products(
    const TriMesh &meshWhole, const fields::CrossFieldResult &crossField,
    const RemeshOptions &options,
    SurfaceCellComponentStageProducts *componentProducts,
    const SurfaceCellFeatureRailStage *prebuiltStage,
    const CrossFieldOrigin origin) {
  return remesh_from_raw_cross_field_impl_with_stage_products(
      meshWhole, crossField.rawField, options, &crossField, componentProducts,
      prebuiltStage, origin);
}

} // namespace

RemeshResult remesh_surface_cells_from_cross_field_impl(
    const TriMesh &meshWhole, const fields::CrossFieldResult &crossField,
    const RemeshOptions &options) {
  return remesh_surface_cells_from_cross_field_with_stage_products(
      meshWhole, crossField, options, nullptr, nullptr,
      CrossFieldOrigin::CallerResult);
}

} // namespace directional::pipeline

namespace directional::pipeline {

double derive_absolute_target_length(const Eigen::MatrixXd &vertices,
                                            const RemeshOptions &options) {
  if (options.absoluteTargetLength >= 0.0) {
    return options.absoluteTargetLength;
  }
  if (vertices.rows() == 0) {
    return 0.0;
  }
  return (vertices.colwise().maxCoeff() - vertices.colwise().minCoeff())
             .norm() *
         options.lengthRatio;
}

} // namespace directional::pipeline

namespace directional::pipeline {

fields::CrossFieldResult remap_surface_cell_cross_field_component(
    const TriMesh &sourceMesh, const geometry::FaceComponent &component,
    const TriMesh &componentMesh,
    const fields::CrossFieldResult &sourceCrossField) {
  fields::CrossFieldResult local;
  local.degree = sourceCrossField.degree;

  const Eigen::Index localFaceCount =
      static_cast<Eigen::Index>(component.originalFaces.size());
  auto copy_face_rows = [&](const Eigen::MatrixXd &source,
                            Eigen::MatrixXd &target) {
    if (source.rows() != sourceMesh.F.rows()) {
      target.resize(0, source.cols());
      return;
    }
    target.resize(localFaceCount, source.cols());
    for (Eigen::Index localFace = 0; localFace < localFaceCount; ++localFace) {
      target.row(localFace) =
          source.row(component.originalFaces[static_cast<std::size_t>(
              localFace)]);
    }
  };
  copy_face_rows(sourceCrossField.rawField, local.rawField);
  copy_face_rows(sourceCrossField.primaryDirections, local.primaryDirections);
  copy_face_rows(sourceCrossField.secondaryDirections,
                 local.secondaryDirections);

  if (sourceCrossField.confidence.rows() == sourceMesh.F.rows()) {
    local.confidence.resize(localFaceCount);
    for (Eigen::Index localFace = 0; localFace < localFaceCount; ++localFace) {
      local.confidence(localFace) =
          sourceCrossField.confidence(
              component.originalFaces[static_cast<std::size_t>(localFace)]);
    }
  }

  if (sourceCrossField.exactFaceRepresentativesComputed &&
      sourceCrossField.exactFaceRepresentatives.size() ==
          static_cast<std::size_t>(sourceMesh.F.rows())) {
    local.exactFaceRepresentatives.reserve(
        static_cast<std::size_t>(localFaceCount));
    for (Eigen::Index localFace = 0; localFace < localFaceCount; ++localFace) {
      local.exactFaceRepresentatives.push_back(
          sourceCrossField.exactFaceRepresentatives[static_cast<std::size_t>(
              component.originalFaces[static_cast<std::size_t>(localFace)])]);
    }
    local.exactFaceRepresentativesComputed = true;
  }

  std::map<int, int> localFaceByOriginal;
  for (std::size_t localFace = 0;
       localFace < component.originalFaces.size(); ++localFace) {
    localFaceByOriginal[component.originalFaces[localFace]] =
        static_cast<int>(localFace);
  }
  std::map<int, int> localVertexByOriginal;
  for (std::size_t localVertex = 0;
       localVertex < component.originalVertices.size(); ++localVertex) {
    localVertexByOriginal[component.originalVertices[localVertex]] =
        static_cast<int>(localVertex);
  }

  if (sourceCrossField.sourceBoundaryCyclesComputed) {
    struct LocalBoundaryFact {
      std::vector<authority::SourceVertexId> vertices;
      std::vector<authority::SourceEdgeTopologyKey> edges;
      int indexNumerator = 0;
    };
    std::vector<LocalBoundaryFact> localBoundaryFacts;
    bool partialBoundaryFact = false;
    for (const fields::CrossFieldSourceBoundaryCycleFact &sourceFact :
         sourceCrossField.sourceBoundaryCycles) {
      std::vector<authority::SourceVertexId> vertices;
      vertices.reserve(sourceFact.canonicalVertices.size());
      bool touchesComponent = false;
      bool complete = true;
      for (const authority::SourceVertexId sourceVertex :
           sourceFact.canonicalVertices) {
        const auto found =
            localVertexByOriginal.find(static_cast<int>(sourceVertex.index()));
        if (found == localVertexByOriginal.end()) {
          complete = false;
          continue;
        }
        touchesComponent = true;
        vertices.push_back(
            authority::SourceVertexId::from_index(
                found->second,
                static_cast<std::size_t>(componentMesh.V.rows()))
                .value());
      }
      if (!touchesComponent) continue;
      if (!complete || vertices.size() != sourceFact.canonicalVertices.size()) {
        partialBoundaryFact = true;
        break;
      }
      const auto best_rotation = [](const auto &input) {
        using Vertex = authority::SourceVertexId;
        std::vector<Vertex> best;
        for (std::size_t start = 0; start < input.size(); ++start) {
          std::vector<Vertex> candidate;
          candidate.reserve(input.size());
          for (std::size_t offset = 0; offset < input.size(); ++offset) {
            candidate.push_back(input[(start + offset) % input.size()]);
          }
          if (best.empty() || candidate < best) best = std::move(candidate);
        }
        return best;
      };
      std::vector<authority::SourceVertexId> forward = best_rotation(vertices);
      std::reverse(vertices.begin(), vertices.end());
      std::vector<authority::SourceVertexId> reverse = best_rotation(vertices);
      vertices = reverse < forward ? std::move(reverse) : std::move(forward);
      std::vector<authority::SourceEdgeTopologyKey> edges;
      edges.reserve(vertices.size());
      for (std::size_t i = 0; i < vertices.size(); ++i) {
        edges.push_back(authority::SourceEdgeTopologyKey::make(
                            vertices[i], vertices[(i + 1U) % vertices.size()])
                            .value());
      }
      localBoundaryFacts.push_back(
          LocalBoundaryFact{std::move(vertices), std::move(edges),
                            sourceFact.indexNumerator});
    }
    if (partialBoundaryFact) {
      // A partially intersected complete source boundary is not a valid
      // component projection. Leave the typed product unavailable so A1
      // rejects any carried legacy boundary aliases rather than guessing.
    } else {
      std::sort(localBoundaryFacts.begin(), localBoundaryFacts.end(),
                [](const LocalBoundaryFact &a, const LocalBoundaryFact &b) {
                  return a.vertices < b.vertices;
                });
      for (std::size_t i = 0; i < localBoundaryFacts.size(); ++i) {
        local.sourceBoundaryCycles.push_back(
            fields::CrossFieldSourceBoundaryCycleFact{
                authority::SourceBoundaryCycleId::from_index(
                    i, localBoundaryFacts.size())
                    .value(),
                std::move(localBoundaryFacts[i].vertices),
                std::move(localBoundaryFacts[i].edges),
                localBoundaryFacts[i].indexNumerator});
      }
      local.sourceBoundaryCyclesComputed = true;
    }
  }

  std::vector<int> uncovered;
  for (Eigen::Index index = 0;
       index < sourceCrossField.uncoveredFaces.size(); ++index) {
    const auto found =
        localFaceByOriginal.find(sourceCrossField.uncoveredFaces(index));
    if (found != localFaceByOriginal.end()) {
      uncovered.push_back(found->second);
    }
  }
  local.uncoveredFaces.resize(static_cast<Eigen::Index>(uncovered.size()));
  for (Eigen::Index index = 0; index < local.uncoveredFaces.size(); ++index) {
    local.uncoveredFaces(index) =
        uncovered[static_cast<std::size_t>(index)];
  }

  std::vector<int> singularCycles;
  std::vector<int> singularIndices;
  const Eigen::Index singularCount =
      std::min(sourceCrossField.singularCycles.size(),
               sourceCrossField.singularIndices.size());
  for (Eigen::Index index = 0; index < singularCount; ++index) {
    const auto found =
        localVertexByOriginal.find(sourceCrossField.singularCycles(index));
    if (found == localVertexByOriginal.end()) {
      continue;
    }
    singularCycles.push_back(found->second);
    singularIndices.push_back(sourceCrossField.singularIndices(index));
  }
  local.singularCycles.resize(
      static_cast<Eigen::Index>(singularCycles.size()));
  local.singularIndices.resize(
      static_cast<Eigen::Index>(singularIndices.size()));
  for (Eigen::Index index = 0; index < local.singularCycles.size(); ++index) {
    local.singularCycles(index) =
        singularCycles[static_cast<std::size_t>(index)];
    local.singularIndices(index) =
        singularIndices[static_cast<std::size_t>(index)];
  }

  std::map<authority::SourceEdgeTopologyKey, int> sourceEdgeByVertices;
  for (int edge = 0; edge < sourceMesh.EV.rows(); ++edge) {
    sourceEdgeByVertices[surface_cell_source_edge_key(
        sourceMesh.EV(edge, 0), sourceMesh.EV(edge, 1),
        static_cast<std::size_t>(sourceMesh.V.rows()))] = edge;
  }

  if (sourceCrossField.matching.size() == sourceMesh.EF.rows() &&
      sourceCrossField.effort.size() == sourceMesh.EF.rows()) {
    local.matching.resize(componentMesh.EF.rows());
    local.effort.resize(componentMesh.EF.rows());
    local.edgeTransitions.reserve(
        static_cast<std::size_t>(componentMesh.EF.rows()));
    for (int localEdge = 0; localEdge < componentMesh.EV.rows();
         ++localEdge) {
      const int originalVertex0 = component.originalVertices[
          static_cast<std::size_t>(componentMesh.EV(localEdge, 0))];
      const int originalVertex1 = component.originalVertices[
          static_cast<std::size_t>(componentMesh.EV(localEdge, 1))];
      const auto found = sourceEdgeByVertices.find(
          surface_cell_source_edge_key(
              originalVertex0, originalVertex1,
              static_cast<std::size_t>(sourceMesh.V.rows())));
      if (found == sourceEdgeByVertices.end()) {
        local.matching.resize(0);
        local.effort.resize(0);
        local.edgeTransitions.clear();
        break;
      }

      const int sourceEdge = found->second;
      local.matching(localEdge) = sourceCrossField.matching(sourceEdge);
      local.effort(localEdge) = sourceCrossField.effort(sourceEdge);

      fields::CrossFieldEdgeTransition transition;
      transition.sourceEdge = localEdge;
      transition.sourceVertex0 = componentMesh.EV(localEdge, 0);
      transition.sourceVertex1 = componentMesh.EV(localEdge, 1);
      transition.firstFace = componentMesh.EF(localEdge, 0);
      transition.secondFace = componentMesh.EF(localEdge, 1);
      transition.matching = local.matching(localEdge);
      transition.effort = local.effort(localEdge);
      local.edgeTransitions.push_back(transition);
    }
  }

  local.matchingComputed = sourceCrossField.matchingComputed;
  local.singularitiesComputed = sourceCrossField.singularitiesComputed;
  local.confidenceComputed = sourceCrossField.confidenceComputed;
  local.uncoveredFacePolicyApplied =
      sourceCrossField.uncoveredFacePolicyApplied;
  normalize_surface_cell_cross_field_directions(local);
  return local;
}

} // namespace directional::pipeline

namespace directional::pipeline {

geometry::SurfacePoint remap_component_surface_point(
    geometry::SurfacePoint point, const geometry::FaceComponent &component,
    const std::size_t componentIndex,
    const std::optional<authority::IsolationSheetId> typedGlobalSheet) {
  if (point.face >= 0 &&
      static_cast<std::size_t>(point.face) < component.originalFaces.size()) {
    point.face =
        component.originalFaces[static_cast<std::size_t>(point.face)];
  } else {
    point.face = -1;
  }
  // Component and sheet authority is carried by the remapped typed lineage.
  // SurfacePoint integers are legacy representation payload and stay unset.
  (void)componentIndex;
  (void)typedGlobalSheet;
  point.component = -1;
  point.sheet = -1;
  return point;
}

struct ComponentFeatureOptionRemapPlan {
  std::vector<std::set<std::pair<int, int>>> hardEdgesByComponent;
  std::vector<std::set<std::pair<int, int>>> softEdgesByComponent;
  std::size_t hardRequested = 0U;
  std::size_t hardRemapped = 0U;
  std::size_t hardUnassigned = 0U;
  std::size_t softRequested = 0U;
  std::size_t softRemapped = 0U;
  std::size_t softUnassigned = 0U;
  std::pair<int, int> firstUnassignedHard{-1, -1};
  std::pair<int, int> firstUnassignedSoft{-1, -1};
};

ComponentFeatureOptionRemapPlan make_component_feature_option_remap_plan(
    const std::vector<geometry::FaceComponent> &components,
    const std::set<std::pair<int, int>> &globalHardEdges,
    const std::set<std::pair<int, int>> &globalSoftEdges) {
  ComponentFeatureOptionRemapPlan plan;
  plan.hardEdgesByComponent.resize(components.size());
  plan.softEdgesByComponent.resize(components.size());

  std::vector<std::map<int, int>> localVertexByOriginal(components.size());
  std::vector<std::set<std::pair<int, int>>> localSourceEdges(components.size());
  for (std::size_t componentIndex = 0; componentIndex < components.size();
       ++componentIndex) {
    const geometry::FaceComponent &component = components[componentIndex];
    for (std::size_t localVertex = 0;
         localVertex < component.originalVertices.size(); ++localVertex) {
      localVertexByOriginal[componentIndex].emplace(
          component.originalVertices[localVertex],
          static_cast<int>(localVertex));
    }
    for (int face = 0; face < component.faces.rows(); ++face) {
      for (int corner = 0; corner < component.faces.cols(); ++corner) {
        const int first = component.faces(face, corner);
        const int second =
            component.faces(face, (corner + 1) % component.faces.cols());
        localSourceEdges[componentIndex].emplace(
            std::min(first, second), std::max(first, second));
      }
    }
  }

  const auto remapEdges =
      [&](const std::set<std::pair<int, int>> &globalEdges,
          std::vector<std::set<std::pair<int, int>>> &edgesByComponent,
          std::size_t &requested, std::size_t &remapped,
          std::size_t &unassigned, std::pair<int, int> &firstUnassigned) {
    std::set<std::pair<int, int>> canonicalRequests;
    for (const auto &[first, second] : globalEdges) {
      canonicalRequests.emplace(std::min(first, second),
                                std::max(first, second));
    }
    requested = canonicalRequests.size();
    for (const auto &[globalFirst, globalSecond] : canonicalRequests) {
      std::size_t owner = std::numeric_limits<std::size_t>::max();
      std::pair<int, int> localEdge{-1, -1};
      bool ambiguous = false;
      for (std::size_t componentIndex = 0; componentIndex < components.size();
           ++componentIndex) {
        const auto first =
            localVertexByOriginal[componentIndex].find(globalFirst);
        const auto second =
            localVertexByOriginal[componentIndex].find(globalSecond);
        if (first == localVertexByOriginal[componentIndex].end() ||
            second == localVertexByOriginal[componentIndex].end()) {
          continue;
        }
        const std::pair<int, int> candidate{
            std::min(first->second, second->second),
            std::max(first->second, second->second)};
        if (localSourceEdges[componentIndex].find(candidate) ==
            localSourceEdges[componentIndex].end()) {
          continue;
        }
        if (owner != std::numeric_limits<std::size_t>::max()) {
          ambiguous = true;
          break;
        }
        owner = componentIndex;
        localEdge = candidate;
      }
      if (ambiguous || owner == std::numeric_limits<std::size_t>::max()) {
        ++unassigned;
        if (firstUnassigned.first < 0) {
          firstUnassigned = {globalFirst, globalSecond};
        }
        continue;
      }
      edgesByComponent[owner].insert(localEdge);
      ++remapped;
    }
  };

  remapEdges(globalHardEdges, plan.hardEdgesByComponent, plan.hardRequested,
             plan.hardRemapped, plan.hardUnassigned,
             plan.firstUnassignedHard);
  remapEdges(globalSoftEdges, plan.softEdgesByComponent, plan.softRequested,
             plan.softRemapped, plan.softUnassigned,
             plan.firstUnassignedSoft);
  return plan;
}

void apply_component_feature_option_remap(
    const ComponentFeatureOptionRemapPlan &plan,
    const std::size_t componentIndex, RemeshOptions &options) {
  options.surfaceCells.featureMap.userHardEdges =
      plan.hardEdgesByComponent[componentIndex];
  options.surfaceCells.featureMap.userSoftEdges =
      plan.softEdgesByComponent[componentIndex];
}

void publish_component_feature_option_remap_diagnostics(
    RemeshDiagnostics &diagnostics,
    const ComponentFeatureOptionRemapPlan &plan) {
  diagnostics.surfaceCellUserHardFeatureEdgeRequestedCount =
      plan.hardRequested;
  diagnostics.surfaceCellUserHardFeatureEdgeRemappedCount =
      plan.hardRemapped;
  diagnostics.surfaceCellUserHardFeatureEdgeUnassignedCount =
      plan.hardUnassigned;
  diagnostics.surfaceCellUserSoftFeatureEdgeRequestedCount =
      plan.softRequested;
  diagnostics.surfaceCellUserSoftFeatureEdgeRemappedCount =
      plan.softRemapped;
  diagnostics.surfaceCellUserSoftFeatureEdgeUnassignedCount =
      plan.softUnassigned;
  if (plan.hardUnassigned > 0U) {
    diagnostics.surfaceCellFeatureOptionFirstIssue =
        SurfaceCellFeatureOptionRemapIssue::UnassignedHardEdge;
    diagnostics.surfaceCellFirstUnassignedFeatureEdge = {
        plan.firstUnassignedHard.first, plan.firstUnassignedHard.second};
  } else if (plan.softUnassigned > 0U) {
    diagnostics.surfaceCellFeatureOptionFirstIssue =
        SurfaceCellFeatureOptionRemapIssue::UnassignedSoftEdge;
    diagnostics.surfaceCellFirstUnassignedFeatureEdge = {
        plan.firstUnassignedSoft.first, plan.firstUnassignedSoft.second};
  }
}

} // namespace directional::pipeline

namespace directional::pipeline {

std::optional<ComponentTypedAuthorityRemapDomain>
make_component_typed_authority_remap_domain(
    const geometry::FaceComponent &component,
    const geometry::SourceTopologyRegions &sourceAuthority,
    const std::set<authority::SourceEdgeTopologyKey> &hardFeatureEdges,
    const std::size_t topologyRegionBase,
    const std::size_t isolationSheetBase,
    const std::size_t fieldChartBase) {
  const std::size_t localFaceCount =
      static_cast<std::size_t>(component.faces.rows());
  if (component.faces.cols() != 3 || localFaceCount == 0U ||
      component.originalFaces.size() != localFaceCount ||
      !sourceAuthority.matches_source_faces(
          component.faces, component.originalVertices.size())) {
    return std::nullopt;
  }

  geometry::SourceChartTransitionGraph chartGraph(
      component.faces, sourceAuthority, hardFeatureEdges);
  if (!chartGraph.available()) {
    return std::nullopt;
  }

  ComponentTypedAuthorityRemapDomain domain;
  std::vector<authority::TopologyRegionId> localRegions;
  localRegions.reserve(sourceAuthority.regions().size());
  std::vector<authority::IsolationSheetId> localSheets;
  for (const geometry::SurfaceTopologyRegion &region :
       sourceAuthority.regions()) {
    localRegions.push_back(region.id());
    for (const geometry::SourceRegionFaceAuthority &face : region.faces()) {
      localSheets.push_back(face.sheet);
      domain.localRegionSheets.emplace(region.id(), face.sheet);
    }
  }
  std::sort(localRegions.begin(), localRegions.end());
  localRegions.erase(std::unique(localRegions.begin(), localRegions.end()),
                     localRegions.end());
  std::sort(localSheets.begin(), localSheets.end());
  localSheets.erase(std::unique(localSheets.begin(), localSheets.end()),
                    localSheets.end());
  if (localRegions.empty() || localSheets.empty()) {
    return std::nullopt;
  }

  std::vector<authority::FieldChartId> localChartIds;
  localChartIds.reserve(localFaceCount);
  domain.localChartsByFace.reserve(localFaceCount);
  domain.localRegionsByFace.reserve(localFaceCount);
  domain.localSheetsByFace.reserve(localFaceCount);
  for (std::size_t localFace = 0; localFace < localFaceCount; ++localFace) {
    const auto row = authority::SourceFaceId::from_index(localFace,
                                                         localFaceCount);
    if (!row) return std::nullopt;
    const auto chart = chartGraph.chart(static_cast<int>(localFace));
    if (!chart.has_value() ||
        chart->face != sourceAuthority.topology_for_row(row.value())) {
      return std::nullopt;
    }
    domain.localChartsByFace.push_back(chart.value());
    domain.localRegionsByFace.push_back(
        sourceAuthority.region_for_row(row.value()));
    domain.localSheetsByFace.push_back(
        sourceAuthority.sheet_for_row(row.value()));
    localChartIds.push_back(chart->chart);
  }
  std::sort(localChartIds.begin(), localChartIds.end());
  localChartIds.erase(
      std::unique(localChartIds.begin(), localChartIds.end()),
      localChartIds.end());
  if (localChartIds.empty()) return std::nullopt;

  const auto checked_extent = [](const std::size_t base,
                                 const std::size_t count)
      -> std::optional<std::size_t> {
    constexpr std::size_t maxExtent =
        static_cast<std::size_t>(std::numeric_limits<int>::max()) + 1U;
    if (count == 0U || base > maxExtent || count > maxExtent - base) {
      return std::nullopt;
    }
    return base + count;
  };
  const auto regionExtent = checked_extent(topologyRegionBase,
                                           localRegions.size());
  const auto sheetExtent = checked_extent(isolationSheetBase,
                                          localSheets.size());
  const auto chartExtent = checked_extent(fieldChartBase,
                                          localChartIds.size());
  if (!regionExtent.has_value() || !sheetExtent.has_value() ||
      !chartExtent.has_value()) {
    return std::nullopt;
  }

  for (std::size_t index = 0; index < localRegions.size(); ++index) {
    const auto global = authority::TopologyRegionId::from_index(
        topologyRegionBase + index, *regionExtent);
    if (!global ||
        !domain.topologyRegions.emplace(localRegions[index], global.value())
             .second) {
      return std::nullopt;
    }
  }
  for (std::size_t index = 0; index < localSheets.size(); ++index) {
    const auto global = authority::IsolationSheetId::from_index(
        isolationSheetBase + index, *sheetExtent);
    if (!global ||
        !domain.isolationSheets.emplace(localSheets[index], global.value())
             .second) {
      return std::nullopt;
    }
  }
  for (std::size_t index = 0; index < localChartIds.size(); ++index) {
    const auto global = authority::FieldChartId::from_index(
        fieldChartBase + index, *chartExtent);
    if (!global ||
        !domain.fieldCharts.emplace(localChartIds[index], global.value())
             .second) {
      return std::nullopt;
    }
  }
  domain.nextTopologyRegion = *regionExtent;
  domain.nextIsolationSheet = *sheetExtent;
  domain.nextFieldChart = *chartExtent;
  return domain.complete()
             ? std::optional<ComponentTypedAuthorityRemapDomain>(
                   std::move(domain))
             : std::nullopt;
}

bool remap_component_typed_lineage_authority(
    geometry::PureQuadVertexLineage &lineage,
    const geometry::FaceComponent &component,
    const std::size_t globalSourceVertexCount,
    const std::size_t globalSourceFaceCount,
    const ComponentTypedAuthorityRemapDomain &domain) {
  (void)globalSourceFaceCount;
  if (lineage.sourceTopologyRegions.empty() ||
      lineage.sourceIsolationSheets.empty() || lineage.sourceCharts.empty() ||
      !lineage.sourceSupport.has_value() || !domain.complete()) {
    return false;
  }

  const auto local_face_for_chart = [&](const geometry::SourceProjectionChart &chart)
      -> std::optional<std::size_t> {
    const auto it = std::find(domain.localChartsByFace.begin(),
                              domain.localChartsByFace.end(), chart);
    return it != domain.localChartsByFace.end()
               ? std::optional<std::size_t>(static_cast<std::size_t>(
                     std::distance(domain.localChartsByFace.begin(), it)))
               : std::nullopt;
  };
  using LocalBindingSignature =
      std::tuple<authority::TopologyRegionId, authority::IsolationSheetId,
                 geometry::SourceProjectionChart>;
  std::vector<LocalBindingSignature> localBindings;
  localBindings.reserve(lineage.sourceCharts.size());
  std::set<authority::TopologyRegionId> bindingRegions;
  std::set<authority::IsolationSheetId> bindingSheets;
  for (const geometry::SourceProjectionChart &chart : lineage.sourceCharts) {
    const auto localFaceValue = local_face_for_chart(chart);
    if (!localFaceValue.has_value() ||
        domain.fieldCharts.find(chart.chart) == domain.fieldCharts.end()) {
      return false;
    }
    const std::size_t localFace = localFaceValue.value();
    const authority::TopologyRegionId region =
        domain.localRegionsByFace[localFace];
    const authority::IsolationSheetId sheet =
        domain.localSheetsByFace[localFace];
    if (domain.topologyRegions.find(region) == domain.topologyRegions.end() ||
        domain.isolationSheets.find(sheet) == domain.isolationSheets.end()) {
      return false;
    }
    localBindings.emplace_back(region, sheet, chart);
    bindingRegions.insert(region);
    bindingSheets.insert(sheet);
  }
  std::sort(localBindings.begin(), localBindings.end());
  localBindings.erase(std::unique(localBindings.begin(), localBindings.end()),
                      localBindings.end());
  const std::set<authority::TopologyRegionId> lineageRegions(
      lineage.sourceTopologyRegions.begin(), lineage.sourceTopologyRegions.end());
  const std::set<authority::IsolationSheetId> lineageSheets(
      lineage.sourceIsolationSheets.begin(), lineage.sourceIsolationSheets.end());
  if (localBindings.empty() || bindingRegions != lineageRegions ||
      bindingSheets != lineageSheets) {
    return false;
  }

  std::map<authority::SourceVertexId, int> localVertexRows;
  std::map<authority::SourceVertexId, authority::SourceVertexId>
      globalVertexByLocal;
  for (std::size_t localRow = 0;
       localRow < component.originalVertices.size(); ++localRow) {
    const auto localVertex = authority::SourceVertexId::from_index(
        localRow, component.originalVertices.size());
    const int globalRow = component.originalVertices[localRow];
    const auto globalVertex = authority::SourceVertexId::from_index(
        globalRow, globalSourceVertexCount);
    if (!localVertex || !globalVertex ||
        !localVertexRows.emplace(localVertex.value(),
                                 static_cast<int>(localRow)).second ||
        !globalVertexByLocal.emplace(localVertex.value(),
                                     globalVertex.value()).second) {
      return false;
    }
  }

  const auto support_has_chart_witness = [&]() {
    const authority::SourceSupport &support = lineage.sourceSupport.value();
    for (const geometry::SourceProjectionChart &chart : lineage.sourceCharts) {
      const auto localFaceValue = local_face_for_chart(chart);
      if (!localFaceValue.has_value()) {
        continue;
      }
      const std::size_t localFace = localFaceValue.value();
      if (localFace >= static_cast<std::size_t>(component.faces.rows())) {
        continue;
      }
      if (const auto *face =
              std::get_if<authority::SourceFaceInteriorSupport>(&support)) {
        if (face->face == chart.face) return true;
      } else if (const auto *vertex =
                     std::get_if<authority::SourceVertexSupport>(&support)) {
        const auto vertexRow = localVertexRows.find(vertex->vertex);
        if (vertexRow == localVertexRows.end()) return false;
        for (int corner = 0; corner < 3; ++corner) {
          if (component.faces(static_cast<Eigen::Index>(localFace), corner) ==
              vertexRow->second) {
            return true;
          }
        }
      } else if (const auto *edge =
                     std::get_if<authority::SourceEdgeSupport>(&support)) {
        const auto firstRow = localVertexRows.find(edge->edge.first());
        const auto secondRow = localVertexRows.find(edge->edge.second());
        if (firstRow == localVertexRows.end() ||
            secondRow == localVertexRows.end()) {
          return false;
        }
        bool firstFound = false;
        bool secondFound = false;
        for (int corner = 0; corner < 3; ++corner) {
          const int sourceVertex =
              component.faces(static_cast<Eigen::Index>(localFace), corner);
          firstFound = firstFound || sourceVertex == firstRow->second;
          secondFound = secondFound || sourceVertex == secondRow->second;
        }
        if (firstFound && secondFound) return true;
      }
    }
    return false;
  };
  if (!support_has_chart_witness()) return false;

  const auto remap_vertex = [&](const authority::SourceVertexId local)
      -> std::optional<authority::SourceVertexId> {
    const auto mapped = globalVertexByLocal.find(local);
    return mapped != globalVertexByLocal.end()
               ? std::optional<authority::SourceVertexId>(mapped->second)
               : std::nullopt;
  };
  const auto remap_face_topology =
      [&](const authority::SourceFaceTopologyKey &local)
      -> std::optional<authority::SourceFaceTopologyKey> {
    const auto &localVertices = local.vertices();
    const auto vertex0 = remap_vertex(localVertices[0]);
    const auto vertex1 = remap_vertex(localVertices[1]);
    const auto vertex2 = remap_vertex(localVertices[2]);
    if (!vertex0.has_value() || !vertex1.has_value() ||
        !vertex2.has_value()) {
      return std::nullopt;
    }
    const auto topology = authority::SourceFaceTopologyKey::make(
        {*vertex0, *vertex1, *vertex2});
    return topology
               ? std::optional<authority::SourceFaceTopologyKey>(topology.value())
               : std::nullopt;
  };

  std::set<authority::TopologyRegionId> remappedRegions;
  std::set<authority::IsolationSheetId> remappedSheets;
  std::set<geometry::SourceProjectionChart> remappedCharts;
  for (const LocalBindingSignature &binding : localBindings) {
    const auto &[localRegion, localSheet, localChart] = binding;
    const auto region = domain.topologyRegions.find(localRegion);
    const auto sheet = domain.isolationSheets.find(localSheet);
    const auto chart = domain.fieldCharts.find(localChart.chart);
    const auto face = remap_face_topology(localChart.face);
    if (region == domain.topologyRegions.end() ||
        sheet == domain.isolationSheets.end() ||
        chart == domain.fieldCharts.end() || !face.has_value()) {
      return false;
    }
    remappedRegions.insert(region->second);
    remappedSheets.insert(sheet->second);
    remappedCharts.emplace(chart->second, face.value());
  }
  lineage.sourceTopologyRegions.assign(remappedRegions.begin(),
                                       remappedRegions.end());
  lineage.sourceIsolationSheets.assign(remappedSheets.begin(),
                                       remappedSheets.end());
  lineage.sourceCharts.assign(remappedCharts.begin(), remappedCharts.end());

  std::optional<authority::SourceSupport> remappedSupport;
  if (const auto *vertex = std::get_if<authority::SourceVertexSupport>(
          &lineage.sourceSupport.value())) {
    const auto remapped = remap_vertex(vertex->vertex);
    if (!remapped.has_value()) return false;
    remappedSupport = authority::SourceVertexSupport{*remapped};
  } else if (const auto *edge = std::get_if<authority::SourceEdgeSupport>(
                 &lineage.sourceSupport.value())) {
    const auto first = remap_vertex(edge->edge.first());
    const auto second = remap_vertex(edge->edge.second());
    if (!first.has_value() || !second.has_value()) return false;
    const auto topology =
        authority::SourceEdgeTopologyKey::make(*first, *second);
    if (!topology) return false;
    remappedSupport = authority::SourceEdgeSupport{topology.value()};
  } else if (const auto *face =
                 std::get_if<authority::SourceFaceInteriorSupport>(
                     &lineage.sourceSupport.value())) {
    const auto remapped = remap_face_topology(face->face);
    if (!remapped.has_value()) return false;
    remappedSupport = authority::SourceFaceInteriorSupport{*remapped};
  }
  if (!remappedSupport.has_value()) return false;
  lineage.sourceSupport = std::move(remappedSupport);

  const auto normalize = [](auto &values) {
    std::sort(values.begin(), values.end());
    values.erase(std::unique(values.begin(), values.end()), values.end());
  };
  normalize(lineage.sourceTopologyRegions);
  normalize(lineage.sourceIsolationSheets);
  normalize(lineage.sourceCharts);
  return !lineage.sourceTopologyRegions.empty() &&
         !lineage.sourceIsolationSheets.empty() &&
         !lineage.sourceCharts.empty() && lineage.sourceSupport.has_value();
}

} // namespace directional::pipeline

namespace directional::pipeline {

void append_polygon_faces(
    Eigen::MatrixXi &targetFaces, Eigen::VectorXi &targetDegrees,
    const Eigen::MatrixXi &sourceFaces, const Eigen::VectorXi &sourceDegrees,
    const int vertexOffset) {
  if (sourceFaces.rows() == 0) {
    return;
  }
  const Eigen::Index oldRows = targetFaces.rows();
  const Eigen::Index oldColumns = targetFaces.cols();
  const Eigen::Index newColumns =
      std::max(oldColumns, sourceFaces.cols());
  if (oldRows == 0) {
    targetFaces =
        Eigen::MatrixXi::Constant(sourceFaces.rows(), newColumns, -1);
  } else {
    targetFaces.conservativeResize(oldRows + sourceFaces.rows(), newColumns);
    if (newColumns > oldColumns) {
      targetFaces.block(0, oldColumns, oldRows, newColumns - oldColumns)
          .setConstant(-1);
    }
    targetFaces.block(oldRows, 0, sourceFaces.rows(), newColumns)
        .setConstant(-1);
  }

  const Eigen::Index oldDegreeCount = targetDegrees.size();
  targetDegrees.conservativeResize(oldDegreeCount + sourceFaces.rows());
  for (Eigen::Index face = 0; face < sourceFaces.rows(); ++face) {
    const int degree =
        sourceDegrees.size() == sourceFaces.rows()
            ? sourceDegrees(face)
            : static_cast<int>(sourceFaces.cols());
    targetDegrees(oldDegreeCount + face) = degree;
    for (int corner = 0;
         corner < degree && corner < sourceFaces.cols(); ++corner) {
      const int sourceVertex = sourceFaces(face, corner);
      targetFaces(oldRows + face, corner) =
          sourceVertex >= 0 ? sourceVertex + vertexOffset : -1;
    }
  }
}

} // namespace directional::pipeline

namespace directional::pipeline {

void accumulate_surface_optimization_energy(
    geometry::SurfaceOptimizationEnergy &target,
    const geometry::SurfaceOptimizationEnergy &source) {
  target.surface += source.surface;
  target.normal += source.normal;
  target.field += source.field;
  target.orthogonality += source.orthogonality;
  target.size += source.size;
  target.valenceShape += source.valenceShape;
  target.feature += source.feature;
  target.total += source.total;
}

} // namespace directional::pipeline

namespace directional::pipeline {

void accumulate_surface_optimization_result(
    geometry::SurfaceOptimizationResult &target,
    const geometry::SurfaceOptimizationResult &source,
    const bool firstComponent) {
  if (firstComponent) {
    target.monotonicEnergy = source.monotonicEnergy;
    target.topologyHashFixed = source.topologyHashFixed;
    target.featureParametersOrdered = source.featureParametersOrdered;
    target.projectionStayedOnComponents =
        source.projectionStayedOnComponents;
    target.projectionStayedOnSheets = source.projectionStayedOnSheets;
    target.projectionHasCompleteProvenance =
        source.projectionHasCompleteProvenance;
  } else {
    target.monotonicEnergy =
        target.monotonicEnergy && source.monotonicEnergy;
    target.topologyHashFixed =
        target.topologyHashFixed && source.topologyHashFixed;
    target.featureParametersOrdered =
        target.featureParametersOrdered && source.featureParametersOrdered;
    target.projectionStayedOnComponents =
        target.projectionStayedOnComponents &&
        source.projectionStayedOnComponents;
    target.projectionStayedOnSheets =
        target.projectionStayedOnSheets && source.projectionStayedOnSheets;
    target.projectionHasCompleteProvenance =
        target.projectionHasCompleteProvenance &&
        source.projectionHasCompleteProvenance;
  }
  target.sourceTriangleProjectionUsed =
      target.sourceTriangleProjectionUsed ||
      source.sourceTriangleProjectionUsed;
  target.rolledBackToInput =
      target.rolledBackToInput || source.rolledBackToInput;
  target.directGradientUsed =
      target.directGradientUsed || source.directGradientUsed;
  target.directGradientEvaluationCount +=
      source.directGradientEvaluationCount;
  target.sourceBvhBuildCount += source.sourceBvhBuildCount;
  target.projectionQueryCount += source.projectionQueryCount;
  target.lineSearchTrialCount += source.lineSearchTrialCount;
  target.lineSearchRejectionCount += source.lineSearchRejectionCount;
  target.projectionConstraintRejectionCount +=
      source.projectionConstraintRejectionCount;
  target.orientationRejectionCount += source.orientationRejectionCount;
  target.armijoRejectionCount += source.armijoRejectionCount;
  target.hardInvariantRejectionCount +=
      source.hardInvariantRejectionCount;
  accumulate_surface_optimization_energy(target.initialEnergy,
                                         source.initialEnergy);
  accumulate_surface_optimization_energy(target.finalEnergy,
                                         source.finalEnergy);
  for (geometry::SurfaceOptimizationIteration iteration : source.iterations) {
    iteration.iteration = static_cast<int>(target.iterations.size());
    target.iterations.push_back(std::move(iteration));
  }
}

} // namespace directional::pipeline

namespace directional::pipeline {

void accumulate_surface_validation_report(
    geometry::SurfaceFinalValidationReport &target,
    const geometry::SurfaceFinalValidationReport &source,
    const bool firstComponent) {
  if (firstComponent) {
    target = source;
    return;
  }
  target.accepted = target.accepted && source.accepted;
  target.quadToSourceP95 =
      std::max(target.quadToSourceP95, source.quadToSourceP95);
  target.quadToSourceMax =
      std::max(target.quadToSourceMax, source.quadToSourceMax);
  target.sourceToOutputP95 =
      std::max(target.sourceToOutputP95, source.sourceToOutputP95);
  target.sourceToOutputMax =
      std::max(target.sourceToOutputMax, source.sourceToOutputMax);
  target.surfaceP95 = std::max(target.surfaceP95, source.surfaceP95);
  target.surfaceMax = std::max(target.surfaceMax, source.surfaceMax);
  target.normalP95Degrees =
      std::max(target.normalP95Degrees, source.normalP95Degrees);
  target.featureP95 = std::max(target.featureP95, source.featureP95);
  target.featureMax = std::max(target.featureMax, source.featureMax);
  target.featureTangentP95Degrees =
      std::max(target.featureTangentP95Degrees,
               source.featureTangentP95Degrees);
  target.fieldMedianDegrees =
      std::max(target.fieldMedianDegrees, source.fieldMedianDegrees);
  target.fieldP95Degrees =
      std::max(target.fieldP95Degrees, source.fieldP95Degrees);
  target.sizeP5 = std::min(target.sizeP5, source.sizeP5);
  target.sizeP95 = std::max(target.sizeP95, source.sizeP95);
  target.angleMinDegrees =
      std::min(target.angleMinDegrees, source.angleMinDegrees);
  target.angleMaxDegrees =
      std::max(target.angleMaxDegrees, source.angleMaxDegrees);
  target.angleP5Degrees =
      std::min(target.angleP5Degrees, source.angleP5Degrees);
  target.angleP95Degrees =
      std::max(target.angleP95Degrees, source.angleP95Degrees);
  target.warpageP95Degrees =
      std::max(target.warpageP95Degrees, source.warpageP95Degrees);
  target.warpageMaxDegrees =
      std::max(target.warpageMaxDegrees, source.warpageMaxDegrees);
  target.aspectP95 = std::max(target.aspectP95, source.aspectP95);
  target.aspectP99 = std::max(target.aspectP99, source.aspectP99);
  target.scaledJacobianMin =
      std::min(target.scaledJacobianMin, source.scaledJacobianMin);
  target.scaledJacobianP5 =
      std::min(target.scaledJacobianP5, source.scaledJacobianP5);
  target.tJunctions += source.tJunctions;
  target.nonManifold += source.nonManifold;
  target.degenerate += source.degenerate;
  target.inverted += source.inverted;
  target.selfIntersecting += source.selfIntersecting;
  target.nonConvex += source.nonConvex;
  target.boundaryValenceTargetCount += source.boundaryValenceTargetCount;
  target.boundaryValenceMismatchCount += source.boundaryValenceMismatchCount;
  target.requiredSingularityValenceTargetCount +=
      source.requiredSingularityValenceTargetCount;
  target.requiredSingularityValenceMismatchCount +=
      source.requiredSingularityValenceMismatchCount;
  target.quadToSourceSampleCount += source.quadToSourceSampleCount;
  target.sourceToOutputSampleCount += source.sourceToOutputSampleCount;
  target.topologyHashFixed =
      target.topologyHashFixed && source.topologyHashFixed;
  target.featureParametersOrdered =
      target.featureParametersOrdered && source.featureParametersOrdered;
  target.projectionStayedOnComponents =
      target.projectionStayedOnComponents &&
      source.projectionStayedOnComponents;
  target.optimizerTimeWithinGate =
      target.optimizerTimeWithinGate && source.optimizerTimeWithinGate;
  target.strictValidationUsed =
      target.strictValidationUsed && source.strictValidationUsed;
  target.authoritativeBoundaryUsed =
      target.authoritativeBoundaryUsed && source.authoritativeBoundaryUsed;
  target.authoritativeFeatureRailsUsed =
      target.authoritativeFeatureRailsUsed &&
      source.authoritativeFeatureRailsUsed;
  target.provenanceValidationUsed =
      target.provenanceValidationUsed && source.provenanceValidationUsed;
  target.sourceAuthoritativeValidationUsed =
      target.sourceAuthoritativeValidationUsed &&
      source.sourceAuthoritativeValidationUsed;
  target.spatialAccelerationUsed =
      target.spatialAccelerationUsed && source.spatialAccelerationUsed;
  target.orderedBoundaryCyclesPassed =
      target.orderedBoundaryCyclesPassed &&
      source.orderedBoundaryCyclesPassed;
  target.authoritativeFeatureRailsPassed =
      target.authoritativeFeatureRailsPassed &&
      source.authoritativeFeatureRailsPassed;
  target.localSheetCompatibilityPassed =
      target.localSheetCompatibilityPassed &&
      source.localSheetCompatibilityPassed;
  target.connectedComponentMismatchCount +=
      source.connectedComponentMismatchCount;
  target.eulerCharacteristicMismatchCount +=
      source.eulerCharacteristicMismatchCount;
  target.boundaryCycleMismatchCount += source.boundaryCycleMismatchCount;
  target.featureRailMismatchCount += source.featureRailMismatchCount;
  target.provenanceFailureCount += source.provenanceFailureCount;
  target.localSheetMismatchCount += source.localSheetMismatchCount;
  target.duplicateFaceCount += source.duplicateFaceCount;
  target.bowTieVertexCount += source.bowTieVertexCount;
}

} // namespace directional::pipeline

namespace directional::pipeline {

void append_matrix_rows(Eigen::MatrixXd &target,
                               const Eigen::MatrixXd &source) {
  if (source.rows() == 0) {
    return;
  }
  if (target.rows() == 0) {
    target = source;
    return;
  }
  const Eigen::Index oldRows = target.rows();
  target.conservativeResize(oldRows + source.rows(), source.cols());
  target.block(oldRows, 0, source.rows(), source.cols()) = source;
}

} // namespace directional::pipeline

namespace directional::pipeline {

void append_matrix_rows(Eigen::MatrixXi &target,
                               const Eigen::MatrixXi &source,
                               const int indexOffset) {
  if (source.rows() == 0) {
    return;
  }
  Eigen::MatrixXi shifted = source;
  if (indexOffset != 0) {
    shifted.array() += indexOffset;
  }
  if (target.rows() == 0) {
    target = shifted;
    return;
  }
  const Eigen::Index oldRows = target.rows();
  target.conservativeResize(oldRows + shifted.rows(), shifted.cols());
  target.block(oldRows, 0, shifted.rows(), shifted.cols()) = shifted;
}

} // namespace directional::pipeline

namespace directional::pipeline {

void append_vector(Eigen::VectorXi &target,
                          const Eigen::VectorXi &source) {
  if (source.size() == 0) {
    return;
  }
  if (target.size() == 0) {
    target = source;
    return;
  }
  const Eigen::Index oldRows = target.size();
  target.conservativeResize(oldRows + source.size());
  target.segment(oldRows, source.size()) = source;
}

} // namespace directional::pipeline

namespace directional::pipeline {

void append_vector(Eigen::VectorXd &target,
                          const Eigen::VectorXd &source) {
  if (source.size() == 0) {
    return;
  }
  if (target.size() == 0) {
    target = source;
    return;
  }
  const Eigen::Index oldRows = target.size();
  target.conservativeResize(oldRows + source.size());
  target.segment(oldRows, source.size()) = source;
}

} // namespace directional::pipeline

namespace directional::pipeline {

void accumulate_component_diagnostics(
    directional::RemeshDiagnostics &target,
    const directional::RemeshDiagnostics &source,
    const std::size_t componentIndex,
    const bool firstComponent) {
  if (target.terminalFailureCode == "None" &&
      source.terminalFailureCode != "None") {
    target.terminalFailureCode = source.terminalFailureCode;
    target.terminalFailureStage = source.terminalFailureStage;
    target.terminalFailureDetailCode = source.terminalFailureDetailCode;
    target.terminalFailureLocus = source.terminalFailureLocus;
  }
  if (source.originalSurfaceCellFailureCode != "None") {
    if (target.originalSurfaceCellFailureCode == "None") {
      target.originalSurfaceCellFailureCode =
          source.originalSurfaceCellFailureCode;
      target.originalSurfaceCellFailureStage =
          source.originalSurfaceCellFailureStage;
      target.originalSurfaceCellFailureDetailCode =
          source.originalSurfaceCellFailureDetailCode;
      target.originalSurfaceCellFailureLocus =
          source.originalSurfaceCellFailureLocus;
    } else if (target.originalSurfaceCellFailureCode !=
                   source.originalSurfaceCellFailureCode ||
               target.originalSurfaceCellFailureStage !=
                   source.originalSurfaceCellFailureStage) {
      target.originalSurfaceCellFailureCode = "Mixed";
      target.originalSurfaceCellFailureStage = "component-aggregation";
      target.originalSurfaceCellFailureDetailCode = "Mixed";
      target.originalSurfaceCellFailureLocus = {};
    }
  }
  if (target.requestedBackend == "LegacyInteger" &&
      source.requestedBackend != "LegacyInteger") {
    target.requestedBackend = source.requestedBackend;
  }
  if (target.executedBackend != source.executedBackend) {
    target.executedBackend =
        target.executedBackend.empty() ? source.executedBackend : "Mixed";
    target.remeshBackend = target.executedBackend;
  }
  if (!source.surfaceCellFallbackCause.empty()) {
    if (target.surfaceCellFallbackCause.empty()) {
      target.surfaceCellFallbackCause = source.surfaceCellFallbackCause;
    } else if (target.surfaceCellFallbackCause !=
               source.surfaceCellFallbackCause) {
      target.surfaceCellFallbackCause = "Mixed";
    }
  }
  target.surfaceCellFallbackAttempted =
      target.surfaceCellFallbackAttempted || source.surfaceCellFallbackAttempted;
  target.surfaceCellUsedLegacyFallback =
      target.surfaceCellUsedLegacyFallback || source.surfaceCellUsedLegacyFallback;
  target.surfaceCellReturnedInputMeshFallback =
      target.surfaceCellReturnedInputMeshFallback ||
      source.surfaceCellReturnedInputMeshFallback;
  target.surfaceCellRemeshOccurred =
      firstComponent ? source.surfaceCellRemeshOccurred
                     : (target.surfaceCellRemeshOccurred &&
                        source.surfaceCellRemeshOccurred);
  target.surfaceCellSourceGridRecoveryUsed =
      target.surfaceCellSourceGridRecoveryUsed ||
      source.surfaceCellSourceGridRecoveryUsed;
  target.surfaceCellSourceGridRecoveryTargetSizeRelaxed =
      target.surfaceCellSourceGridRecoveryTargetSizeRelaxed ||
      source.surfaceCellSourceGridRecoveryTargetSizeRelaxed;
  target.surfaceCellSourceGridRecoveryTargetSizeMaxRelaxationRatio =
      std::max(
          target.surfaceCellSourceGridRecoveryTargetSizeMaxRelaxationRatio,
          source.surfaceCellSourceGridRecoveryTargetSizeMaxRelaxationRatio);
  if (target.surfaceCellOutputOrigin == SurfaceCellOutputOrigin::None) {
    target.surfaceCellOutputOrigin = source.surfaceCellOutputOrigin;
  } else if (source.surfaceCellOutputOrigin != SurfaceCellOutputOrigin::None &&
             target.surfaceCellOutputOrigin != source.surfaceCellOutputOrigin) {
    target.surfaceCellOutputOrigin = SurfaceCellOutputOrigin::Mixed;
  }
  target.surfaceCellDebugArtifactsPreserved =
      target.surfaceCellDebugArtifactsPreserved ||
      source.surfaceCellDebugArtifactsPreserved;
  for (const std::string &artifact : source.surfaceCellDebugArtifacts) {
    if (componentIndex == std::numeric_limits<std::size_t>::max()) {
      target.surfaceCellDebugArtifacts.push_back(artifact);
    } else {
      target.surfaceCellDebugArtifacts.push_back(
          "component[" + std::to_string(componentIndex) + "]/" + artifact);
    }
  }
  for (const SurfaceCellStageLineage &sourceLineage :
       source.surfaceCellStageLineage) {
    SurfaceCellStageLineage lineage = sourceLineage;
    lineage.componentIndex = componentIndex;
    target.surfaceCellStageLineage.push_back(std::move(lineage));
  }

  target.surfaceCellFeatureSeconds += source.surfaceCellFeatureSeconds;
  target.surfaceCellMetricSeconds += source.surfaceCellMetricSeconds;
  target.surfaceCellReliefSeconds += source.surfaceCellReliefSeconds;
  target.surfaceCellTracingSeconds += source.surfaceCellTracingSeconds;
  target.surfaceCellArrangementSeconds += source.surfaceCellArrangementSeconds;
  target.surfaceCellSimplificationSeconds +=
      source.surfaceCellSimplificationSeconds;
  target.surfaceCellCompletionSeconds += source.surfaceCellCompletionSeconds;
  target.surfaceCellOptimizationSeconds +=
      source.surfaceCellOptimizationSeconds;
  target.surfaceCellValidationSeconds += source.surfaceCellValidationSeconds;
  target.surfaceCellTracingCurrentOwnedBytes +=
      source.surfaceCellTracingCurrentOwnedBytes;
  target.surfaceCellTracingPeakOwnedBytes +=
      source.surfaceCellTracingPeakOwnedBytes;
  target.surfaceCellFlowRepCurrentOwnedBytes +=
      source.surfaceCellFlowRepCurrentOwnedBytes;
  target.surfaceCellFlowRepPeakOwnedBytes +=
      source.surfaceCellFlowRepPeakOwnedBytes;
  target.surfaceCellArrangementCurrentOwnedBytes +=
      source.surfaceCellArrangementCurrentOwnedBytes;
  target.surfaceCellArrangementPeakOwnedBytes +=
      source.surfaceCellArrangementPeakOwnedBytes;
  target.surfaceCellSimplificationCurrentOwnedBytes +=
      source.surfaceCellSimplificationCurrentOwnedBytes;
  target.surfaceCellSimplificationPeakOwnedBytes +=
      source.surfaceCellSimplificationPeakOwnedBytes;
  target.surfaceCellTracingLogicalPayloadBytes +=
      source.surfaceCellTracingLogicalPayloadBytes;
  target.surfaceCellTracingRetainedCapacityBytes +=
      source.surfaceCellTracingRetainedCapacityBytes;
  target.surfaceCellFlowRepLogicalPayloadBytes +=
      source.surfaceCellFlowRepLogicalPayloadBytes;
  target.surfaceCellFlowRepRetainedCapacityBytes +=
      source.surfaceCellFlowRepRetainedCapacityBytes;
  target.surfaceCellArrangementLogicalPayloadBytes +=
      source.surfaceCellArrangementLogicalPayloadBytes;
  target.surfaceCellArrangementRetainedCapacityBytes +=
      source.surfaceCellArrangementRetainedCapacityBytes;
  target.surfaceCellSimplificationLogicalPayloadBytes +=
      source.surfaceCellSimplificationLogicalPayloadBytes;
  target.surfaceCellSimplificationRetainedCapacityBytes +=
      source.surfaceCellSimplificationRetainedCapacityBytes;
  target.surfaceCellCompletionLogicalPayloadBytes +=
      source.surfaceCellCompletionLogicalPayloadBytes;
  target.surfaceCellCompletionRetainedCapacityBytes +=
      source.surfaceCellCompletionRetainedCapacityBytes;
  target.surfaceCellEstimatedPeakSimultaneousOwnedBytes +=
      source.surfaceCellEstimatedPeakSimultaneousOwnedBytes;
  for (SurfaceCellMemoryOwnershipEvent event :
       source.surfaceCellMemoryOwnershipTimeline) {
    if (componentIndex != std::numeric_limits<std::size_t>::max()) {
      event.stage = "component[" + std::to_string(componentIndex) + "]/" +
                    event.stage;
    }
    target.surfaceCellMemoryOwnershipTimeline.push_back(std::move(event));
  }
  target.surfaceCellMaxSimultaneousLiveLargeStructures = std::max(
      target.surfaceCellMaxSimultaneousLiveLargeStructures,
      source.surfaceCellMaxSimultaneousLiveLargeStructures);
  target.surfaceCellTraceStorageReleasedAfterFlowRep =
      firstComponent ? source.surfaceCellTraceStorageReleasedAfterFlowRep
                     : (target.surfaceCellTraceStorageReleasedAfterFlowRep &&
                        source.surfaceCellTraceStorageReleasedAfterFlowRep);
  target.surfaceCellFlowRepSelectionStorageReleasedAfterSelection =
      firstComponent
          ? source.surfaceCellFlowRepSelectionStorageReleasedAfterSelection
          : (target.surfaceCellFlowRepSelectionStorageReleasedAfterSelection &&
             source.surfaceCellFlowRepSelectionStorageReleasedAfterSelection);
  target.surfaceCellEmbeddedArrangementStorageReleasedAfterArrangement =
      firstComponent
          ? source.surfaceCellEmbeddedArrangementStorageReleasedAfterArrangement
          : (target.surfaceCellEmbeddedArrangementStorageReleasedAfterArrangement &&
             source.surfaceCellEmbeddedArrangementStorageReleasedAfterArrangement);

  auto merge_count = [firstComponent](
                         std::size_t &targetValue, bool &targetAvailable,
                         const std::size_t sourceValue,
                         const bool sourceAvailable) {
    if (firstComponent) {
      targetAvailable = sourceAvailable;
      targetValue = sourceAvailable ? sourceValue : 0U;
      return;
    }
    if (!targetAvailable || !sourceAvailable) {
      targetAvailable = false;
      targetValue = 0U;
      return;
    }
    targetValue += sourceValue;
  };

  merge_count(target.surfaceCellValidationFailures,
              target.surfaceCellValidationFailureCountAvailable,
              source.surfaceCellValidationFailures,
              source.surfaceCellValidationFailureCountAvailable);
  merge_count(target.surfaceCellProvenanceVertexCount,
              target.surfaceCellProvenanceVertexCountAvailable,
              source.surfaceCellProvenanceVertexCount,
              source.surfaceCellProvenanceVertexCountAvailable);
  merge_count(target.surfaceCellFeatureCount,
              target.surfaceCellFeatureCountAvailable,
              source.surfaceCellFeatureCount,
              source.surfaceCellFeatureCountAvailable);
  merge_count(target.surfaceCellMetricSampleCount,
              target.surfaceCellMetricSampleCountAvailable,
              source.surfaceCellMetricSampleCount,
              source.surfaceCellMetricSampleCountAvailable);
  merge_count(target.surfaceCellReliefPatchCount,
              target.surfaceCellReliefCountAvailable,
              source.surfaceCellReliefPatchCount,
              source.surfaceCellReliefCountAvailable);
  merge_count(target.surfaceCellTraceSegmentCount,
              target.surfaceCellTraceCountAvailable,
              source.surfaceCellTraceSegmentCount,
              source.surfaceCellTraceCountAvailable);
  merge_count(target.surfaceCellArrangementCellCount,
              target.surfaceCellArrangementCountAvailable,
              source.surfaceCellArrangementCellCount,
              source.surfaceCellArrangementCountAvailable);
  merge_count(target.surfaceCellSimplifiedCellCount,
              target.surfaceCellSimplifiedCountAvailable,
              source.surfaceCellSimplifiedCellCount,
              source.surfaceCellSimplifiedCountAvailable);
  merge_count(target.surfaceCellCompletedQuadCount,
              target.surfaceCellCompletedQuadCountAvailable,
              source.surfaceCellCompletedQuadCount,
              source.surfaceCellCompletedQuadCountAvailable);
  merge_count(target.surfaceCellCompletionOwnershipRepairAttempts,
              target.surfaceCellCompletionOwnershipRepairAttemptsAvailable,
              source.surfaceCellCompletionOwnershipRepairAttempts,
              source.surfaceCellCompletionOwnershipRepairAttemptsAvailable);
  if (firstComponent) {
    target.surfaceCellCompletionOwnershipStructuralLedgerAvailable =
        source.surfaceCellCompletionOwnershipStructuralLedgerAvailable;
    target.surfaceCellCompletionOwnershipStructuralRepairAttemptsAvailable =
        source.surfaceCellCompletionOwnershipStructuralRepairAttemptsAvailable;
    target.surfaceCellCompletionOwnershipStructuralRepairAttempts =
        source.surfaceCellCompletionOwnershipStructuralRepairAttempts;
    target.surfaceCellCompletionOwnershipInsertedBoundaryVertices =
        source.surfaceCellCompletionOwnershipInsertedBoundaryVertices;
    target.surfaceCellCompletionOwnershipStructuralCandidateBudget =
        source.surfaceCellCompletionOwnershipStructuralCandidateBudget;
    target.surfaceCellCompletionOwnershipStructuralCandidatesConsumed =
        source.surfaceCellCompletionOwnershipStructuralCandidatesConsumed;
    target.surfaceCellCompletionOwnershipVisitedStateCount =
        source.surfaceCellCompletionOwnershipVisitedStateCount;
    target.surfaceCellCompletionOwnershipFullRecomputationPasses =
        source.surfaceCellCompletionOwnershipFullRecomputationPasses;
    target.surfaceCellCompletionOwnershipIncrementalRecomputationPasses =
        source.surfaceCellCompletionOwnershipIncrementalRecomputationPasses;
    target.surfaceCellCompletionOwnershipCurrentLiveCandidateComplexes =
        source.surfaceCellCompletionOwnershipCurrentLiveCandidateComplexes;
    target.surfaceCellCompletionOwnershipPeakLiveCandidateComplexes =
        source.surfaceCellCompletionOwnershipPeakLiveCandidateComplexes;
    target.surfaceCellCompletionOwnershipLastCandidateHalfedge =
        source.surfaceCellCompletionOwnershipLastCandidateHalfedge;
    target.surfaceCellCompletionOwnershipLastAffectedPatches =
        source.surfaceCellCompletionOwnershipLastAffectedPatches;
    target.surfaceCellCompletionOwnershipStructuralExhaustionReason =
        source.surfaceCellCompletionOwnershipStructuralExhaustionReason;
  } else if (target.surfaceCellCompletionOwnershipStructuralLedgerAvailable &&
             source.surfaceCellCompletionOwnershipStructuralLedgerAvailable) {
    target.surfaceCellCompletionOwnershipStructuralRepairAttempts +=
        source.surfaceCellCompletionOwnershipStructuralRepairAttempts;
    target.surfaceCellCompletionOwnershipInsertedBoundaryVertices +=
        source.surfaceCellCompletionOwnershipInsertedBoundaryVertices;
    target.surfaceCellCompletionOwnershipStructuralCandidateBudget +=
        source.surfaceCellCompletionOwnershipStructuralCandidateBudget;
    target.surfaceCellCompletionOwnershipStructuralCandidatesConsumed +=
        source.surfaceCellCompletionOwnershipStructuralCandidatesConsumed;
    target.surfaceCellCompletionOwnershipVisitedStateCount +=
        source.surfaceCellCompletionOwnershipVisitedStateCount;
    target.surfaceCellCompletionOwnershipFullRecomputationPasses +=
        source.surfaceCellCompletionOwnershipFullRecomputationPasses;
    target.surfaceCellCompletionOwnershipIncrementalRecomputationPasses +=
        source.surfaceCellCompletionOwnershipIncrementalRecomputationPasses;
    target.surfaceCellCompletionOwnershipCurrentLiveCandidateComplexes +=
        source.surfaceCellCompletionOwnershipCurrentLiveCandidateComplexes;
    target.surfaceCellCompletionOwnershipPeakLiveCandidateComplexes =
        std::max(
            target.surfaceCellCompletionOwnershipPeakLiveCandidateComplexes,
            source.surfaceCellCompletionOwnershipPeakLiveCandidateComplexes);
    if (target.surfaceCellCompletionOwnershipStructuralExhaustionReason ==
            "none" &&
        source.surfaceCellCompletionOwnershipStructuralExhaustionReason !=
            "none") {
      target.surfaceCellCompletionOwnershipStructuralExhaustionReason =
          source.surfaceCellCompletionOwnershipStructuralExhaustionReason;
      target.surfaceCellCompletionOwnershipLastCandidateHalfedge =
          source.surfaceCellCompletionOwnershipLastCandidateHalfedge;
      target.surfaceCellCompletionOwnershipLastAffectedPatches =
          source.surfaceCellCompletionOwnershipLastAffectedPatches;
    }
  } else {
    target.surfaceCellCompletionOwnershipStructuralLedgerAvailable = false;
    target.surfaceCellCompletionOwnershipStructuralRepairAttemptsAvailable =
        false;
    target.surfaceCellCompletionOwnershipStructuralRepairAttempts = 0U;
    target.surfaceCellCompletionOwnershipInsertedBoundaryVertices = 0U;
    target.surfaceCellCompletionOwnershipStructuralCandidateBudget = 0U;
    target.surfaceCellCompletionOwnershipStructuralCandidatesConsumed = 0U;
    target.surfaceCellCompletionOwnershipVisitedStateCount = 0U;
    target.surfaceCellCompletionOwnershipFullRecomputationPasses = 0U;
    target.surfaceCellCompletionOwnershipIncrementalRecomputationPasses = 0U;
    target.surfaceCellCompletionOwnershipCurrentLiveCandidateComplexes = 0U;
    target.surfaceCellCompletionOwnershipPeakLiveCandidateComplexes = 0U;
    target.surfaceCellCompletionOwnershipLastCandidateHalfedge = -1;
    target.surfaceCellCompletionOwnershipLastAffectedPatches.clear();
    target.surfaceCellCompletionOwnershipStructuralExhaustionReason = "none";
  }
  if (source.surfaceCellCompletionParityScopeFailureAvailable &&
      !target.surfaceCellCompletionParityScopeFailureAvailable) {
    target.surfaceCellCompletionParityScopeFailureAvailable = true;
    target.surfaceCellCompletionParityOriginalCell =
        source.surfaceCellCompletionParityOriginalCell;
    target.surfaceCellCompletionParityReplacementCell =
        source.surfaceCellCompletionParityReplacementCell;
    target.surfaceCellCompletionParityHalfedge =
        source.surfaceCellCompletionParityHalfedge;
    target.surfaceCellCompletionParityTwin =
        source.surfaceCellCompletionParityTwin;
    target.surfaceCellCompletionParitySelectedComponent =
        source.surfaceCellCompletionParitySelectedComponent;
    target.surfaceCellCompletionParitySelectedSheet =
        source.surfaceCellCompletionParitySelectedSheet;
    target.surfaceCellCompletionParityAvailableComponents =
        source.surfaceCellCompletionParityAvailableComponents;
    target.surfaceCellCompletionParityAvailableSheets =
        source.surfaceCellCompletionParityAvailableSheets;
    target.surfaceCellCompletionParityMutationPhase =
        source.surfaceCellCompletionParityMutationPhase;
  }
  if (!source.surfaceCellAuthoritativeProducerDisposition.empty() &&
      target.surfaceCellAuthoritativeProducerDisposition.empty()) {
    target.surfaceCellAuthoritativeProducerDisposition =
        source.surfaceCellAuthoritativeProducerDisposition;
  }
  target.surfaceCellTopologyRegionCount += source.surfaceCellTopologyRegionCount;
  target.surfaceCellInternalIsolationSeamCount +=
      source.surfaceCellInternalIsolationSeamCount;
  target.surfaceCellConsumedTopologyRegionCount +=
      source.surfaceCellConsumedTopologyRegionCount;
  target.surfaceCellConsumedInternalIsolationSeamCount +=
      source.surfaceCellConsumedInternalIsolationSeamCount;
  target.surfaceCellConsumedPeriodicHolonomyCount +=
      source.surfaceCellConsumedPeriodicHolonomyCount;
  target.surfaceCellA3CoverageObserved =
      target.surfaceCellA3CoverageObserved || source.surfaceCellA3CoverageObserved;
  target.surfaceCellA3ScheduledSpans += source.surfaceCellA3ScheduledSpans;
  target.surfaceCellA3CoveredSpans += source.surfaceCellA3CoveredSpans;
  target.surfaceCellA3PartialSpans += source.surfaceCellA3PartialSpans;
  target.surfaceCellA3UnrecordedSpans += source.surfaceCellA3UnrecordedSpans;
  target.surfaceCellA3ForeignIntervalEdges +=
      source.surfaceCellA3ForeignIntervalEdges;
  target.surfaceCellMaterializedConnectedComponentCount +=
      source.surfaceCellMaterializedConnectedComponentCount;
  target.surfaceCellMaterializedBoundaryLoopCount +=
      source.surfaceCellMaterializedBoundaryLoopCount;
  target.surfaceCellMaterializedEulerCharacteristic +=
      source.surfaceCellMaterializedEulerCharacteristic;
  target.surfaceCellTopologyRegionHashes.insert(
      target.surfaceCellTopologyRegionHashes.end(),
      source.surfaceCellTopologyRegionHashes.begin(),
      source.surfaceCellTopologyRegionHashes.end());
  target.surfaceCellTopologyRegionEulerCharacteristics.insert(
      target.surfaceCellTopologyRegionEulerCharacteristics.end(),
      source.surfaceCellTopologyRegionEulerCharacteristics.begin(),
      source.surfaceCellTopologyRegionEulerCharacteristics.end());
  target.surfaceCellTopologyRegionBoundaryLoopCounts.insert(
      target.surfaceCellTopologyRegionBoundaryLoopCounts.end(),
      source.surfaceCellTopologyRegionBoundaryLoopCounts.begin(),
      source.surfaceCellTopologyRegionBoundaryLoopCounts.end());
  target.surfaceCellTopologyRegionIsolationSheetCounts.insert(
      target.surfaceCellTopologyRegionIsolationSheetCounts.end(),
      source.surfaceCellTopologyRegionIsolationSheetCounts.begin(),
      source.surfaceCellTopologyRegionIsolationSheetCounts.end());
  target.surfaceCellBoundedDiskBoundaryPhaseCount +=
      source.surfaceCellBoundedDiskBoundaryPhaseCount;
  target.surfaceCellBoundedDiskBoundaryRunCount +=
      source.surfaceCellBoundedDiskBoundaryRunCount;
  target.surfaceCellPolygonalBoundedDiskBoundaryPhaseCount +=
      source.surfaceCellPolygonalBoundedDiskBoundaryPhaseCount;
  target.surfaceCellBoundedDiskConstructedChartCount +=
      source.surfaceCellBoundedDiskConstructedChartCount;
  target.surfaceCellBoundedDiskBoundaryPhaseHashes.insert(
      target.surfaceCellBoundedDiskBoundaryPhaseHashes.end(),
      source.surfaceCellBoundedDiskBoundaryPhaseHashes.begin(),
      source.surfaceCellBoundedDiskBoundaryPhaseHashes.end());
  if (source.surfaceCellPeriodicHolonomyAvailable) {
    target.surfaceCellPeriodicHolonomies.insert(
        target.surfaceCellPeriodicHolonomies.end(),
        source.surfaceCellPeriodicHolonomies.begin(),
        source.surfaceCellPeriodicHolonomies.end());
    target.surfaceCellPeriodicHolonomyAvailable = true;
    target.surfaceCellPeriodicHolonomyQuarterTurnRotation =
        source.surfaceCellPeriodicHolonomyQuarterTurnRotation;
    target.surfaceCellPeriodicHolonomyTranslationU =
        source.surfaceCellPeriodicHolonomyTranslationU;
    target.surfaceCellPeriodicHolonomyTranslationV =
        source.surfaceCellPeriodicHolonomyTranslationV;
    target.surfaceCellPeriodicHolonomyRouteEdgeCount =
        source.surfaceCellPeriodicHolonomyRouteEdgeCount;
    target.surfaceCellPeriodicCutEdgeCount =
        source.surfaceCellPeriodicCutEdgeCount;
  }
  if (!source.surfaceCellFirstInvalidProducerStage.empty() &&
      target.surfaceCellFirstInvalidProducerStage.empty()) {
    target.surfaceCellFirstInvalidProducerStage =
        source.surfaceCellFirstInvalidProducerStage;
    target.surfaceCellFirstInvalidProducerReason =
        source.surfaceCellFirstInvalidProducerReason;
    target.surfaceCellFirstInvalidProducerValidationIssue =
        source.surfaceCellFirstInvalidProducerValidationIssue;
    target.surfaceCellFirstInvalidProducerCell =
        source.surfaceCellFirstInvalidProducerCell;
    target.surfaceCellFirstInvalidProducerHalfedge =
        source.surfaceCellFirstInvalidProducerHalfedge;
    target.surfaceCellFirstInvalidProducerTwin =
        source.surfaceCellFirstInvalidProducerTwin;
    target.surfaceCellFirstInvalidProducerNode =
        source.surfaceCellFirstInvalidProducerNode;
    target.surfaceCellFirstInvalidProducerFace =
        source.surfaceCellFirstInvalidProducerFace;
    target.surfaceCellFirstInvalidProducerVertex =
        source.surfaceCellFirstInvalidProducerVertex;
    target.surfaceCellFirstInvalidProducerEdgeFirst =
        source.surfaceCellFirstInvalidProducerEdgeFirst;
    target.surfaceCellFirstInvalidProducerEdgeSecond =
        source.surfaceCellFirstInvalidProducerEdgeSecond;
  }
  if (source.surfaceCellCompletionOwnershipRejectionAvailable &&
      !target.surfaceCellCompletionOwnershipRejectionAvailable) {
    target.surfaceCellCompletionOwnershipRejectionAvailable = true;
    target.surfaceCellCompletionOwnershipFailure =
        source.surfaceCellCompletionOwnershipFailure;
    target.surfaceCellCompletionOwnershipSourcePatch =
        source.surfaceCellCompletionOwnershipSourcePatch;
    target.surfaceCellCompletionOwnershipLocalVertex =
        source.surfaceCellCompletionOwnershipLocalVertex;
    target.surfaceCellCompletionOwnershipBoundaryVertex =
        source.surfaceCellCompletionOwnershipBoundaryVertex;
    target.surfaceCellCompletionOwnershipBackend =
        source.surfaceCellCompletionOwnershipBackend;
    target.surfaceCellCompletionOwnershipVariant =
        source.surfaceCellCompletionOwnershipVariant;
    target.surfaceCellCompletionOwnershipStoredFace =
        source.surfaceCellCompletionOwnershipStoredFace;
    target.surfaceCellCompletionOwnershipBarycentric =
        source.surfaceCellCompletionOwnershipBarycentric;
    target.surfaceCellCompletionOwnershipEntityKind =
        source.surfaceCellCompletionOwnershipEntityKind;
    target.surfaceCellCompletionOwnershipSourceVertex =
        source.surfaceCellCompletionOwnershipSourceVertex;
    target.surfaceCellCompletionOwnershipSourceEdge =
        source.surfaceCellCompletionOwnershipSourceEdge;
    target.surfaceCellCompletionOwnershipCandidateFaces =
        source.surfaceCellCompletionOwnershipCandidateFaces;
    target.surfaceCellCompletionOwnershipPatchFaces =
        source.surfaceCellCompletionOwnershipPatchFaces;
    target.surfaceCellCompletionOwnershipComponent =
        source.surfaceCellCompletionOwnershipComponent;
    target.surfaceCellCompletionOwnershipSheet =
        source.surfaceCellCompletionOwnershipSheet;
  }
  merge_count(target.surfaceCellOptimizationIterationCount,
              target.surfaceCellOptimizationIterationCountAvailable,
              source.surfaceCellOptimizationIterationCount,
              source.surfaceCellOptimizationIterationCountAvailable);

  target.adaptiveFeatureMapSeconds += source.adaptiveFeatureMapSeconds;
  target.adaptiveFeatureHardEdgeCount += source.adaptiveFeatureHardEdgeCount;
  target.adaptiveFeatureSoftEdgeCount += source.adaptiveFeatureSoftEdgeCount;
  target.adaptiveFeatureBoundaryEdgeCount +=
      source.adaptiveFeatureBoundaryEdgeCount;
  target.adaptiveFeatureNonManifoldEdgeCount +=
      source.adaptiveFeatureNonManifoldEdgeCount;
  target.adaptiveFeatureCurveCount += source.adaptiveFeatureCurveCount;
  target.adaptiveFeatureClosedCurveCount +=
      source.adaptiveFeatureClosedCurveCount;
  target.adaptiveFeatureMaxDensity =
      std::max(target.adaptiveFeatureMaxDensity,
               source.adaptiveFeatureMaxDensity);
  target.adaptiveTargetSizeSeconds += source.adaptiveTargetSizeSeconds;
  target.adaptiveTargetSizeResolvedSurfaceError =
      std::max(target.adaptiveTargetSizeResolvedSurfaceError,
               source.adaptiveTargetSizeResolvedSurfaceError);
  if (firstComponent) {
    target.adaptiveTargetSizeMin = source.adaptiveTargetSizeMin;
    target.adaptiveTargetSizeMax = source.adaptiveTargetSizeMax;
  } else {
    target.adaptiveTargetSizeMin =
        std::min(target.adaptiveTargetSizeMin,
                 source.adaptiveTargetSizeMin);
    target.adaptiveTargetSizeMax =
        std::max(target.adaptiveTargetSizeMax,
                 source.adaptiveTargetSizeMax);
  }
  target.adaptiveTargetSizeFiniteVertexCount +=
      source.adaptiveTargetSizeFiniteVertexCount;
  target.adaptiveTargetSizeNonFiniteVertexCount +=
      source.adaptiveTargetSizeNonFiniteVertexCount;

  target.preconditioningSeconds += source.preconditioningSeconds;
  target.tangentBundleInitializationSeconds +=
      source.tangentBundleInitializationSeconds;
  target.fieldSetupSeconds += source.fieldSetupSeconds;
  target.principalMatchingSeconds += source.principalMatchingSeconds;
  target.setupIntegrationSeconds += source.setupIntegrationSeconds;
  target.integrationTotalSeconds += source.integrationTotalSeconds;
  target.setupMesherSeconds += source.setupMesherSeconds;
  target.mesherTotalSeconds += source.mesherTotalSeconds;

  target.preconditioningFlipsAccepted += source.preconditioningFlipsAccepted;
  target.preconditioningCollapsesAccepted +=
      source.preconditioningCollapsesAccepted;
  target.preconditioningSplitsAccepted += source.preconditioningSplitsAccepted;
  target.preconditioningInputTriangleCount +=
      source.preconditioningInputTriangleCount;
  target.preconditioningOutputTriangleCount +=
      source.preconditioningOutputTriangleCount;

  target.integration.totalSeconds += source.integration.totalSeconds;
  target.integration.parametrizationQualityAnalysisSeconds +=
      source.integration.parametrizationQualityAnalysisSeconds;
  target.integration.targetedStiffeningExtraSolveSeconds +=
      source.integration.targetedStiffeningExtraSolveSeconds;
  target.integration.directFactorizations += source.integration.directFactorizations;
  target.integration.roundingBatches += source.integration.roundingBatches;
  target.integration.integerIterations += source.integration.integerIterations;
  target.integration.parametrizationInitialBadFaceCount +=
      source.integration.parametrizationInitialBadFaceCount;
  target.integration.parametrizationPostStiffeningBadFaceCount +=
      source.integration.parametrizationPostStiffeningBadFaceCount;
  target.integration.parametrizationInvertedFaceCount +=
      source.integration.parametrizationInvertedFaceCount;
  target.integration.parametrizationNearDegenerateFaceCount +=
      source.integration.parametrizationNearDegenerateFaceCount;
  target.integration.targetedStiffeningPasses +=
      source.integration.targetedStiffeningPasses;
  target.integration.targetedStiffeningExtraFactorizations +=
      source.integration.targetedStiffeningExtraFactorizations;
  target.integration.maximumFreeVariables =
      std::max(target.integration.maximumFreeVariables,
               source.integration.maximumFreeVariables);
  target.integration.maximumConstraintRows =
      std::max(target.integration.maximumConstraintRows,
               source.integration.maximumConstraintRows);
  target.integration.maximumSystemRows =
      std::max(target.integration.maximumSystemRows,
               source.integration.maximumSystemRows);
  target.integration.maximumSystemNonZeros =
      std::max(target.integration.maximumSystemNonZeros,
               source.integration.maximumSystemNonZeros);

  target.mesher.totalMesherSeconds += source.mesher.totalMesherSeconds;
  target.mesher.generateArrangementSeconds +=
      source.mesher.generateArrangementSeconds;
  target.mesher.simplifyTotalSeconds += source.mesher.simplifyTotalSeconds;
  target.mesher.verticesBeforeSimplification +=
      source.mesher.verticesBeforeSimplification;
  target.mesher.facesBeforeSimplification +=
      source.mesher.facesBeforeSimplification;
  target.mesher.halfedgesBeforeSimplification +=
      source.mesher.halfedgesBeforeSimplification;
  target.mesher.verticesAfterSimplification +=
      source.mesher.verticesAfterSimplification;
  target.mesher.facesAfterSimplification +=
      source.mesher.facesAfterSimplification;
  target.mesher.halfedgesAfterSimplification +=
      source.mesher.halfedgesAfterSimplification;

  clear_unavailable_surface_cell_counts(target);
}

} // namespace directional::pipeline

namespace directional::pipeline {

void accumulate_component_diagnostics(
    directional::RemeshDiagnostics &target,
    const directional::RemeshDiagnostics &source) {
  const bool firstComponent =
      target.surfaceCellStageLineage.empty() &&
      target.surfaceCellOutputOrigin == SurfaceCellOutputOrigin::None &&
      !target.surfaceCellFeatureCountAvailable &&
      !target.surfaceCellMetricSampleCountAvailable &&
      !target.surfaceCellReliefCountAvailable;
  accumulate_component_diagnostics(
      target, source, std::numeric_limits<std::size_t>::max(), firstComponent);
}

} // namespace directional::pipeline

namespace directional::pipeline {

namespace {

struct AggregateIdentityRebuildResult {
  const char *failure = nullptr;
  int patch = -1;
  int vertex = -1;
  int face = -1;
  std::size_t boundaryCacheRebuildCount = 0U;

  [[nodiscard]] bool success() const { return failure == nullptr; }
};

AggregateIdentityRebuildResult rebuild_aggregate_output_identity_caches(
    RemeshResultBuilder &result, std::vector<geometry::PureQuadMesh> &completedPatches,
    const Eigen::MatrixXi &sourceFaces,
    const geometry::SourceTopologyRegions &sourceAuthority,
    const std::set<authority::SourceEdgeTopologyKey> *sourceHardFeatureEdges) {
  AggregateIdentityRebuildResult outcome;
  const auto fail = [&](const char *failure, const int patch = -1,
                        const int vertex = -1, const int face = -1) {
    outcome.failure = failure;
    outcome.patch = patch;
    outcome.vertex = vertex;
    outcome.face = face;
    return outcome;
  };

  if (result.outputVertexLineage.size() !=
          static_cast<std::size_t>(result.vertices.rows()) ||
      result.outputQuadLineage.size() !=
          static_cast<std::size_t>(result.faces.rows()) ||
      result.faces.cols() < 4 ||
      completedPatches.empty()) {
    return fail("AggregateIdentityInvalidAggregateExtent");
  }

  using PatchVertexKey = std::pair<int, int>;
  std::map<PatchVertexKey, geometry::PureQuadStitchIdentity>
      canonicalStitchByPatchVertex;

  // Rebuild patch-local identity through the completion-owned canonical
  // constructor first. The pipeline never interprets or preserves a cached
  // stitch kind/schema of its own.
  for (std::size_t patchIndex = 0;
       patchIndex < completedPatches.size();
       ++patchIndex) {
    geometry::PureQuadMesh &patch =
        completedPatches[patchIndex];
    if (patch.sourcePatch < 0 ||
        patch.vertexLineage.size() != patch.vertices.size() ||
        patch.vertexProvenance.size() != patch.vertices.size() ||
        patch.quadLineage.size() != patch.quads.size()) {
      return fail("AggregateIdentityInvalidPatchMetadata",
                  static_cast<int>(patchIndex));
    }
    std::map<int, std::size_t> lineageByLocalVertex;
    for (std::size_t row = 0; row < patch.vertexLineage.size(); ++row) {
      geometry::PureQuadVertexLineage &lineage = patch.vertexLineage[row];
      if (lineage.sourcePatch != patch.sourcePatch || lineage.localVertex < 0 ||
          !lineageByLocalVertex.emplace(lineage.localVertex, row).second) {
        return fail("AggregateIdentityInvalidPatchVertexLineage",
                    static_cast<int>(patchIndex), lineage.localVertex);
      }
      const geometry::PureQuadStitchIdentity stitch =
          geometry::pure_quad_detail::canonical_lineage_stitch_identity(
              patch, static_cast<int>(row));
      if (!stitch.valid()) {
        return fail("AggregateIdentityInvalidPatchStitchIdentity",
                    static_cast<int>(patchIndex), lineage.localVertex);
      }
      lineage.stitchIdentity = stitch;
      lineage.authoritativeIdentity =
          geometry::pure_quad_detail::canonical_authoritative_identity(
              lineage, sourceFaces, sourceAuthority, sourceHardFeatureEdges);
      if (!lineage.authoritativeIdentity.valid()) {
        return fail("AggregateIdentityInvalidPatchSourceAuthority",
                    static_cast<int>(patchIndex), lineage.localVertex);
      }
      if (!canonicalStitchByPatchVertex
               .emplace(PatchVertexKey{lineage.sourcePatch,
                                       lineage.localVertex},
                        lineage.stitchIdentity)
               .second) {
        return fail("AggregateIdentityInvalidPatchVertexLineage",
                    static_cast<int>(patchIndex), lineage.localVertex);
      }
      patch.vertexProvenance[row] = lineage.sourcePoint;
    }

    // boundaryNodeIdentities is a derived cache. Authoritative phase-front
    // materialization intentionally does not populate it, and stale component
    // caches are not global authority. Reinitialize the cache from the
    // remapped completion-owned lineages instead of requiring a preexisting
    // local cache with the final extent.
    if (patch.boundaryNodeIdentities.size() != patch.boundaryVertices.size()) {
      ++outcome.boundaryCacheRebuildCount;
    }
    patch.boundaryNodeIdentities.assign(patch.boundaryVertices.size(), {});
    for (std::size_t boundary = 0; boundary < patch.boundaryVertices.size();
         ++boundary) {
      const auto row =
          lineageByLocalVertex.find(patch.boundaryVertices[boundary]);
      if (row == lineageByLocalVertex.end()) {
        return fail("AggregateIdentityInvalidPatchBoundaryVertex",
                    static_cast<int>(patchIndex),
                    patch.boundaryVertices[boundary]);
      }
      patch.boundaryNodeIdentities[boundary] =
          patch.vertexLineage[row->second].stitchIdentity.canonical;
    }

    for (std::size_t quad = 0; quad < patch.quads.size(); ++quad) {
      if (patch.quads[quad].size() != 4) {
        return fail("AggregateIdentityInvalidPatchQuad",
                    static_cast<int>(patchIndex), -1,
                    static_cast<int>(quad));
      }
      std::array<geometry::PureQuadStitchIdentity, 4> stitchCycle{};
      std::array<geometry::PureQuadStitchIdentity, 4> authoritativeCycle{};
      for (int corner = 0; corner < 4; ++corner) {
        const auto row = lineageByLocalVertex.find(
            patch.quads[quad][static_cast<std::size_t>(corner)]);
        if (row == lineageByLocalVertex.end()) {
          return fail("AggregateIdentityInvalidPatchQuadVertex",
                      static_cast<int>(patchIndex),
                      patch.quads[quad][static_cast<std::size_t>(corner)],
                      static_cast<int>(quad));
        }
        const geometry::PureQuadVertexLineage &lineage =
            patch.vertexLineage[row->second];
        stitchCycle[static_cast<std::size_t>(corner)] = lineage.stitchIdentity;
        authoritativeCycle[static_cast<std::size_t>(corner)] =
            lineage.authoritativeIdentity;
      }
      patch.quadLineage[quad].canonicalStitchCycleHash =
          geometry::pure_quad_detail::canonical_stitch_cycle_hash(stitchCycle);
      patch.quadLineage[quad].canonicalAuthoritativeCycleHash =
          geometry::pure_quad_detail::canonical_stitch_cycle_hash(
              authoritativeCycle);
    }
  }

  std::vector<int> lineageByOutputVertex(
      static_cast<std::size_t>(result.vertices.rows()), -1);
  for (std::size_t row = 0; row < result.outputVertexLineage.size(); ++row) {
    geometry::PureQuadVertexLineage &lineage = result.outputVertexLineage[row];
    if (lineage.outputVertex < 0 || lineage.outputVertex >= result.vertices.rows() ||
        lineage.sourcePatch < 0 || lineage.localVertex < 0 ||
        lineageByOutputVertex[static_cast<std::size_t>(lineage.outputVertex)] >= 0) {
      return fail("AggregateIdentityInvalidOutputVertexLineage",
                  lineage.sourcePatch, lineage.outputVertex);
    }
    const auto canonical = canonicalStitchByPatchVertex.find(
        PatchVertexKey{lineage.sourcePatch, lineage.localVertex});
    if (canonical == canonicalStitchByPatchVertex.end()) {
      return fail("AggregateIdentityMissingOutputPatchVertex",
                  lineage.sourcePatch, lineage.localVertex);
    }
    lineage.stitchIdentity = canonical->second;
    lineage.authoritativeIdentity =
        geometry::pure_quad_detail::canonical_authoritative_identity(
            lineage, sourceFaces, sourceAuthority, sourceHardFeatureEdges);
    if (!lineage.authoritativeIdentity.valid()) {
      return fail("AggregateIdentityInvalidOutputSourceAuthority",
                  lineage.sourcePatch, lineage.outputVertex);
    }
    lineageByOutputVertex[static_cast<std::size_t>(lineage.outputVertex)] =
        static_cast<int>(row);
  }

  std::vector<int> lineageByOutputQuad(
      static_cast<std::size_t>(result.faces.rows()), -1);
  for (std::size_t row = 0; row < result.outputQuadLineage.size(); ++row) {
    const int outputQuad = result.outputQuadLineage[row].outputQuad;
    if (outputQuad < 0 || outputQuad >= result.faces.rows() ||
        lineageByOutputQuad[static_cast<std::size_t>(outputQuad)] >= 0) {
      return fail("AggregateIdentityInvalidOutputQuadLineage",
                  -1, -1, outputQuad);
    }
    lineageByOutputQuad[static_cast<std::size_t>(outputQuad)] =
        static_cast<int>(row);
  }

  for (int face = 0; face < result.faces.rows(); ++face) {
    if ((result.degrees.size() == result.faces.rows() &&
         result.degrees(face) != 4) ||
        lineageByOutputQuad[static_cast<std::size_t>(face)] < 0) {
      return fail("AggregateIdentityInvalidOutputQuad",
                  -1, -1, face);
    }
    std::array<geometry::PureQuadStitchIdentity, 4> stitchCycle{};
    std::array<geometry::PureQuadStitchIdentity, 4> authoritativeCycle{};
    for (int corner = 0; corner < 4; ++corner) {
      const int outputVertex = result.faces(face, corner);
      if (outputVertex < 0 || outputVertex >= result.vertices.rows()) {
        return fail("AggregateIdentityInvalidOutputVertex",
                    -1, outputVertex, face);
      }
      const int lineageRow =
          lineageByOutputVertex[static_cast<std::size_t>(outputVertex)];
      if (lineageRow < 0) {
        return fail("AggregateIdentityMissingOutputVertexLineage",
                    -1, outputVertex, face);
      }
      const geometry::PureQuadVertexLineage &lineage =
          result.outputVertexLineage[static_cast<std::size_t>(lineageRow)];
      stitchCycle[static_cast<std::size_t>(corner)] = lineage.stitchIdentity;
      authoritativeCycle[static_cast<std::size_t>(corner)] =
          lineage.authoritativeIdentity;
    }
    geometry::PureQuadFaceLineage &lineage =
        result.outputQuadLineage[static_cast<std::size_t>(
            lineageByOutputQuad[static_cast<std::size_t>(face)])];
    lineage.canonicalStitchCycleHash =
        geometry::pure_quad_detail::canonical_stitch_cycle_hash(stitchCycle);
    lineage.canonicalAuthoritativeCycleHash =
        geometry::pure_quad_detail::canonical_stitch_cycle_hash(
            authoritativeCycle);
  }
  return outcome;
}

// Refuses a source value that is not finite before any mesh or field is built. The
// code is the InputConditioner's NonFiniteInput, so the refusal reads the same on
// every route.
std::optional<RemeshFailure>
nonfinite_input_refusal(std::initializer_list<const Eigen::MatrixXd *> inputs) {
  for (const Eigen::MatrixXd *input : inputs) {
    if (!input->allFinite()) {
      RemeshFailure failure;
      failure.kind = RemeshFailureKind::InputRejected;
      failure.stage = "input/" + conditioning_failure_code_name(
                                     ConditioningFailureCode::NonFiniteInput);
      return failure;
    }
  }
  return std::nullopt;
}

} // namespace

RemeshResult remesh_surface_cell_components_from_cross_field_aggregate_impl(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const fields::CrossFieldResult &authoritativeCrossField,
    const RemeshOptions &options,
    const remesh_pipeline_detail::ComponentAggregationInputMutator
        *beforeAggregation,
    const remesh_pipeline_detail::FinalAggregateValidationAuthorityMutator
        *beforeFinalValidation,
    const CrossFieldOrigin origin) {
  using Clock = RemeshPipelineClock;
  const auto pipelineStart = Clock::now();
  if (const auto refusal = nonfinite_input_refusal(
          {&vertices, &authoritativeCrossField.rawField,
           &authoritativeCrossField.primaryDirections,
           &authoritativeCrossField.secondaryDirections})) {
    RemeshResult rejectedResult = RemeshResult::rejected(*refusal);
    set_overall_pipeline_time(rejectedResult, pipelineStart);
    return rejectedResult;
  }

  TriMesh sourceMesh;
  sourceMesh.set_mesh(vertices, faces);
  fields::CrossFieldResult sourceCrossField = authoritativeCrossField;
  normalize_surface_cell_cross_field_directions(sourceCrossField);

  RemeshOptions sequentialOptions = options;
  sequentialOptions.parallelizeComponents = false;
  const SurfaceCellFailureCode globalFieldFailure =
      validate_surface_cell_cross_field(sourceMesh, sourceCrossField,
                                        options.surfaceCells);
  if (globalFieldFailure != SurfaceCellFailureCode::None) {
    RemeshResult result = remesh_surface_cells_from_cross_field_with_stage_products(
        sourceMesh, sourceCrossField, sequentialOptions, nullptr, nullptr,
        origin);
    set_overall_pipeline_time(result, pipelineStart);
    return result;
  }

  const auto splitStart = Clock::now();
  std::vector<geometry::FaceComponent> components =
      geometry::compact_face_components(vertices, faces,
                                        &sourceCrossField.rawField);
  const double splitSeconds = remesh_elapsed_seconds(splitStart);
  if (components.size() <= 1U) {
    RemeshResult result = remesh_surface_cells_from_cross_field_with_stage_products(
        sourceMesh, sourceCrossField, sequentialOptions, nullptr, nullptr,
        origin);
    result.diagnostics.componentSplitSeconds = splitSeconds;
    result.diagnostics.componentCount =
        std::max<std::size_t>(1U, components.size());
    set_overall_pipeline_time(result, pipelineStart);
    return result;
  }

  const ComponentFeatureOptionRemapPlan featureOptionRemap =
      make_component_feature_option_remap_plan(
          components, options.surfaceCells.featureMap.userHardEdges,
          options.surfaceCells.featureMap.userSoftEdges);
  if (featureOptionRemap.hardUnassigned > 0U) {
    RemeshResultBuilder rejected;
    rejected.diagnostics.remeshBackend =
        remesh_backend_name(RemeshBackend::SurfaceCells);
    rejected.diagnostics.requestedBackend =
        remesh_backend_name(RemeshBackend::SurfaceCells);
    rejected.diagnostics.executedBackend =
        remesh_backend_name(RemeshBackend::SurfaceCells);
    rejected.diagnostics.surfaceCellFallbackPolicy =
        surface_cell_fallback_policy_name(options.surfaceCells.fallbackPolicy);
    rejected.diagnostics.componentSplitSeconds = splitSeconds;
    rejected.diagnostics.componentCount = components.size();
    publish_component_feature_option_remap_diagnostics(
        rejected.diagnostics, featureOptionRemap);
    rejected.diagnostics.terminalFailureCode =
        surface_cell_failure_code_name(SurfaceCellFailureCode::NotProductionReady);
    rejected.diagnostics.terminalFailureStage = "component-feature-remap";
    rejected.diagnostics.surfaceCellFirstInvalidProducerStage =
        "component-feature-remap";
    rejected.diagnostics.surfaceCellFirstInvalidProducerReason =
        "UnassignedUserHardFeatureEdge";
    rejected.diagnostics.surfaceCellFirstInvalidProducerEdgeFirst =
        featureOptionRemap.firstUnassignedHard.first;
    rejected.diagnostics.surfaceCellFirstInvalidProducerEdgeSecond =
        featureOptionRemap.firstUnassignedHard.second;
    set_overall_pipeline_time(rejected, pipelineStart);
    RemeshFailure failure;
    failure.kind = RemeshFailureKind::SurfaceCellRejected;
    failure.surfaceCellFailure = SurfaceCellFailureCode::NotProductionReady;
    failure.stage = "component-feature-remap";
    failure.crossFieldAccepted = true;
    return std::move(rejected).finish_rejected(std::move(failure));
  }

  const unsigned int hardwareThreads =
      std::max(1U, std::thread::hardware_concurrency());
  const std::size_t requestedThreads =
      options.maxComponentThreads > 0
          ? static_cast<std::size_t>(options.maxComponentThreads)
          : static_cast<std::size_t>(hardwareThreads);
  const std::size_t workerCount =
      std::max<std::size_t>(1U,
                            std::min(requestedThreads, components.size()));
  const double absoluteTargetLength =
      derive_absolute_target_length(vertices, options);

  struct ComponentFinalValidationAuthority {
    bool available = false;
    std::vector<geometry::SurfaceCellRail> authoritativeRails;
    std::vector<geometry::PureQuadVertexLineage> vertexLineage;
    std::vector<int> outputQuadSourceFaces;
    std::set<std::pair<int, int>> authoritativeBoundaryEdges;
    std::vector<std::vector<int>> authoritativeBoundaryLoops;
    std::vector<std::vector<int>> authoritativeFeatureRails;
    std::size_t expectedFeatureRailCount = 0U;
    bool featureRailAuthorityProvided = false;
  };

  struct ComponentRun {
    RemeshResult result;
    SurfaceCellComponentStageProducts stageProducts;
    ComponentFinalValidationAuthority finalValidationAuthority;
    double wallSeconds = 0.0;
  };

  const auto captureFinalValidationAuthority =
      [&](const geometry::FaceComponent &component, ComponentRun &run) {
        if (!run.result.is_produced() ||
            !run.stageProducts.sourceTopologyRegions.has_value() ||
            !run.stageProducts.sourceTopologyRegions->matches_source_faces(
                component.faces, component.originalVertices.size())) {
          return;
        }
        const RemeshProduct &componentProduct = run.result.product();
        if (componentProduct.outputVertexProvenance.size() !=
                static_cast<std::size_t>(componentProduct.vertices.rows()) ||
            componentProduct.outputVertexLineage.size() !=
                static_cast<std::size_t>(componentProduct.vertices.rows())) {
          return;
        }

        geometry::SurfaceOptimizationConstraints constraints;
        constraints.sourceVertices = component.vertices;
        constraints.sourceFaces = component.faces;
        constraints.sourceAuthority =
            &run.stageProducts.sourceTopologyRegions.value();
        constraints.sourceHardFeatureEdges = hard_feature_edge_keys_from_rails(
            run.stageProducts.authoritativeRails,
            component.originalVertices.size());
        constraints.vertexProvenance = componentProduct.outputVertexProvenance;
        constraints.outputQuadSourceFaces.assign(
            static_cast<std::size_t>(componentProduct.faces.rows()), -1);
        const bool chartAuthorityComplete =
            project_surface_cell_vertex_chart_authority(
                componentProduct.outputVertexLineage, static_cast<int>(componentProduct.vertices.rows()),
                run.stageProducts.authoritativeRails.size(),
                constraints.vertexChartAuthority);
        fill_surface_cell_rail_constraints(
            run.stageProducts.authoritativeRails,
            componentProduct.vertices, componentProduct.outputVertexProvenance, constraints);
        if (has_materialized_phase_front_lineage(
                componentProduct.outputVertexLineage) &&
            !project_materialized_hard_feature_rails_from_lineage(
                run.stageProducts.authoritativeRails,
                componentProduct.faces, componentProduct.outputVertexLineage,
                constraints)) {
          return;
        }

        // The component strict path may replace rail-derived boundary loops with
        // the completion-owned aggregate mesh loops. Preserve that authority
        // before the counterfactual aggregation seam can mutate component data.
        if (run.stageProducts.completedPatches.size() == 1U) {
          const geometry::PureQuadMesh &completed =
              run.stageProducts.completedPatches.front();
          if (!completed.boundaryLoops.empty() &&
              completed.vertexPositions.rows() == componentProduct.vertices.rows() &&
              completed.quads.size() ==
                  static_cast<std::size_t>(componentProduct.faces.rows())) {
            constraints.authoritativeBoundaryEdges.clear();
            constraints.authoritativeBoundaryLoops = completed.boundaryLoops;
            constraints.authoritativeBoundaryLoop =
                constraints.authoritativeBoundaryLoops.front();
            for (const std::vector<int> &loop :
                 constraints.authoritativeBoundaryLoops) {
              for (std::size_t edge = 0; edge < loop.size(); ++edge) {
                constraints.authoritativeBoundaryEdges.insert(std::minmax(
                    loop[edge], loop[(edge + 1U) % loop.size()]));
              }
            }
          }
        }

        if (!chartAuthorityComplete ||
            !geometry::source_optimization_has_complete_authority(constraints)) {
          return;
        }
        ComponentFinalValidationAuthority &authority =
            run.finalValidationAuthority;
        authority.authoritativeRails =
            run.stageProducts.authoritativeRails;
        authority.vertexLineage = componentProduct.outputVertexLineage;
        authority.outputQuadSourceFaces = constraints.outputQuadSourceFaces;
        authority.authoritativeBoundaryEdges =
            constraints.authoritativeBoundaryEdges;
        authority.authoritativeBoundaryLoops =
            constraints.authoritativeBoundaryLoops;
        authority.authoritativeFeatureRails =
            constraints.authoritativeFeatureRails;
        authority.expectedFeatureRailCount =
            constraints.requiredFeatureRailCount;
        authority.featureRailAuthorityProvided =
            constraints.featureRailAuthorityProvided;
        authority.available = true;
      };

  auto runComponent = [&](const std::size_t componentIndex) {
    const RequestDiagnosticSinkScope workerRequestSink(options.diagnosticSink);
    const auto componentStart = Clock::now();
    ComponentRun run;
    const geometry::FaceComponent &component = components[componentIndex];
    try {
      TriMesh componentMesh;
      componentMesh.set_mesh(component.vertices, component.faces);
      fields::CrossFieldResult componentCrossField =
          remap_surface_cell_cross_field_component(
              sourceMesh, component, componentMesh, sourceCrossField);

      RemeshOptions componentOptions = options;
      componentOptions.parallelizeComponents = false;
      componentOptions.progress = nullptr;
      componentOptions.mesherDataCallback = nullptr;
      componentOptions.absoluteTargetLength = absoluteTargetLength;
      apply_component_feature_option_remap(featureOptionRemap, componentIndex,
                                           componentOptions);
      if (componentOptions.surfaceCells.injectFailureComponentIndex >= 0 &&
          componentOptions.surfaceCells.injectFailureComponentIndex !=
              static_cast<int>(componentIndex)) {
        componentOptions.surfaceCells.injectFailureAfterStage = -1;
      }

      run.result = remesh_surface_cells_from_cross_field_with_stage_products(
          componentMesh, componentCrossField, componentOptions,
          &run.stageProducts, nullptr, origin);
      captureFinalValidationAuthority(component, run);
    } catch (const std::exception &) {
      RemeshResultBuilder rejected;
      rejected.diagnostics.remeshBackend =
          remesh_backend_name(RemeshBackend::SurfaceCells);
      rejected.diagnostics.requestedBackend =
          remesh_backend_name(RemeshBackend::SurfaceCells);
      rejected.diagnostics.executedBackend =
          remesh_backend_name(RemeshBackend::SurfaceCells);
      rejected.diagnostics.surfaceCellFallbackPolicy =
          surface_cell_fallback_policy_name(options.surfaceCells.fallbackPolicy);
      rejected.diagnostics.terminalFailureCode =
          surface_cell_failure_code_name(SurfaceCellFailureCode::UnsupportedInput);
      rejected.diagnostics.terminalFailureStage = "component-execution";
      rejected.diagnostics.originalSurfaceCellFailureCode =
          rejected.diagnostics.terminalFailureCode;
      rejected.diagnostics.originalSurfaceCellFailureStage =
          rejected.diagnostics.terminalFailureStage;
      rejected.diagnostics.surfaceCellOutputOrigin = SurfaceCellOutputOrigin::None;
      rejected.diagnostics.surfaceCellRemeshOccurred = false;
      set_overall_pipeline_time(rejected, componentStart);
      RemeshFailure failure;
      failure.kind = RemeshFailureKind::Exception;
      failure.surfaceCellFailure = SurfaceCellFailureCode::UnsupportedInput;
      failure.stage = "component-execution";
      failure.crossFieldAccepted = false;
      run.result = std::move(rejected).finish_rejected(std::move(failure));
    } catch (...) {
      RemeshResultBuilder rejected;
      rejected.diagnostics.remeshBackend =
          remesh_backend_name(RemeshBackend::SurfaceCells);
      rejected.diagnostics.requestedBackend =
          remesh_backend_name(RemeshBackend::SurfaceCells);
      rejected.diagnostics.executedBackend =
          remesh_backend_name(RemeshBackend::SurfaceCells);
      rejected.diagnostics.surfaceCellFallbackPolicy =
          surface_cell_fallback_policy_name(options.surfaceCells.fallbackPolicy);
      rejected.diagnostics.terminalFailureCode =
          surface_cell_failure_code_name(SurfaceCellFailureCode::UnsupportedInput);
      rejected.diagnostics.terminalFailureStage = "component-execution";
      rejected.diagnostics.originalSurfaceCellFailureCode =
          rejected.diagnostics.terminalFailureCode;
      rejected.diagnostics.originalSurfaceCellFailureStage =
          rejected.diagnostics.terminalFailureStage;
      rejected.diagnostics.surfaceCellOutputOrigin = SurfaceCellOutputOrigin::None;
      rejected.diagnostics.surfaceCellRemeshOccurred = false;
      set_overall_pipeline_time(rejected, componentStart);
      RemeshFailure failure;
      failure.kind = RemeshFailureKind::Exception;
      failure.surfaceCellFailure = SurfaceCellFailureCode::UnsupportedInput;
      failure.stage = "component-execution";
      failure.crossFieldAccepted = false;
      run.result = std::move(rejected).finish_rejected(std::move(failure));
    }
    run.wallSeconds = remesh_elapsed_seconds(componentStart);
    return run;
  };

  const auto parallelStart = Clock::now();
  std::vector<ComponentRun> runs(components.size());
  if (workerCount == 1U) {
    for (std::size_t index = 0; index < components.size(); ++index) {
      runs[index] = runComponent(index);
    }
  } else {
    std::vector<std::future<ComponentRun>> active;
    std::vector<std::size_t> activeIndices;
    for (std::size_t next = 0; next < components.size(); ++next) {
      activeIndices.push_back(next);
      active.push_back(std::async(std::launch::async, runComponent, next));
      if (active.size() == workerCount || next + 1U == components.size()) {
        for (std::size_t activeIndex = 0; activeIndex < active.size();
             ++activeIndex) {
          runs[activeIndices[activeIndex]] = active[activeIndex].get();
        }
        active.clear();
        activeIndices.clear();
      }
    }
  }
  const double parallelSeconds = remesh_elapsed_seconds(parallelStart);

  if (beforeAggregation != nullptr) {
    for (std::size_t index = 0; index < runs.size(); ++index) {
      (*beforeAggregation)(index, runs[index].result,
                           runs[index].stageProducts);
    }
  }

  const auto mergeStart = Clock::now();
  RemeshResultBuilder merged;
  merged.diagnostics.remeshBackend =
      remesh_backend_name(RemeshBackend::SurfaceCells);
  merged.diagnostics.requestedBackend =
      remesh_backend_name(RemeshBackend::SurfaceCells);
  merged.diagnostics.executedBackend.clear();
  merged.diagnostics.surfaceCellFallbackPolicy =
      surface_cell_fallback_policy_name(options.surfaceCells.fallbackPolicy);
  merged.diagnostics.componentSplitSeconds = splitSeconds;
  merged.diagnostics.componentParallelWallSeconds = parallelSeconds;
  merged.diagnostics.componentCount = components.size();
  merged.diagnostics.componentThreadsRequested = requestedThreads;
  merged.diagnostics.componentThreadsUsed = workerCount;
  merged.diagnostics.componentPeakConcurrentTasks = workerCount;
  publish_component_feature_option_remap_diagnostics(
      merged.diagnostics, featureOptionRemap);

  const auto finish_aggregate_rejection =
      [&](RemeshResultBuilder &builder, const std::string &stage) {
        RemeshFailure failure;
        failure.kind = RemeshFailureKind::ComponentRejected;
        failure.surfaceCellFailure = SurfaceCellFailureCode::NotProductionReady;
        failure.stage = stage;
        failure.crossFieldAccepted = true;
        return std::move(builder).finish_rejected(std::move(failure));
      };

  std::size_t failedComponent = std::numeric_limits<std::size_t>::max();
  for (std::size_t index = 0; index < components.size(); ++index) {
    const geometry::FaceComponent &component = components[index];
    const RemeshResult &componentResult = runs[index].result;

    ComponentRemeshDiagnostics componentDiagnostics;
    componentDiagnostics.componentIndex = index;
    componentDiagnostics.minimumOriginalFace =
        static_cast<std::size_t>(component.minimum_original_face());
    componentDiagnostics.inputFaceCount = component.originalFaces.size();
    const RemeshProduct *componentProduct =
        componentResult.is_produced() ? &componentResult.product() : nullptr;
    componentDiagnostics.outputVertexCount =
        componentProduct == nullptr
            ? 0U
            : static_cast<std::size_t>(componentProduct->vertices.rows());
    componentDiagnostics.outputFaceCount =
        componentProduct == nullptr
            ? 0U
            : static_cast<std::size_t>(componentProduct->faces.rows());
    componentDiagnostics.success = componentResult.is_produced();
    componentDiagnostics.terminalFailureCode =
        componentResult.diagnostics.terminalFailureCode;
    componentDiagnostics.terminalFailureStage =
        componentResult.diagnostics.terminalFailureStage;
    componentDiagnostics.outputOrigin = surface_cell_output_origin_name(
        componentResult.diagnostics.surfaceCellOutputOrigin);
    componentDiagnostics.wallSeconds = runs[index].wallSeconds;
    componentDiagnostics.integrationSeconds =
        componentResult.diagnostics.integrationTotalSeconds;
    componentDiagnostics.mesherSeconds =
        componentResult.diagnostics.mesherTotalSeconds;
    merged.diagnostics.components.push_back(componentDiagnostics);

    accumulate_component_diagnostics(
        merged.diagnostics, componentResult.diagnostics, index, index == 0U);
    if (componentResult.is_rejected() &&
        failedComponent == std::numeric_limits<std::size_t>::max()) {
      failedComponent = index;
    }
  }

  if (failedComponent != std::numeric_limits<std::size_t>::max()) {
    const geometry::FaceComponent &component = components[failedComponent];
    const RemeshResult &failure = runs[failedComponent].result;
    merged.vertices.resize(0, 3);
    merged.faces.resize(0, 0);
    merged.degrees.resize(0);
    merged.outputVertexProvenance.clear();
    merged.outputVertexLineage.clear();
    merged.outputQuadLineage.clear();
    merged.rawCrossField.resize(0, 0);
    merged.crossFieldMatching.resize(0);
    merged.crossFieldEffort.resize(0);
    merged.crossFieldSingularCycles.resize(0);
    merged.crossFieldSingularIndices.resize(0);
    merged.surfaceCellContext = SurfaceCellPipelineContext{};
    merged.diagnostics.failedComponentIndex = failedComponent;
    merged.diagnostics.failedComponentMinimumOriginalFace =
        static_cast<std::size_t>(component.minimum_original_face());
    merged.diagnostics.terminalFailureCode =
        failure.diagnostics.terminalFailureCode;
    merged.diagnostics.terminalFailureStage =
        failure.diagnostics.terminalFailureStage;
    merged.diagnostics.terminalFailureDetailCode =
        failure.diagnostics.terminalFailureDetailCode;
    merged.diagnostics.terminalFailureLocus =
        failure.diagnostics.terminalFailureLocus;
    merged.diagnostics.surfaceCellFirstInvalidProducerStage =
        failure.diagnostics.surfaceCellFirstInvalidProducerStage;
    merged.diagnostics.surfaceCellFirstInvalidProducerReason =
        failure.diagnostics.surfaceCellFirstInvalidProducerReason;
    merged.diagnostics.surfaceCellFirstInvalidProducerValidationIssue =
        failure.diagnostics.surfaceCellFirstInvalidProducerValidationIssue;
    merged.diagnostics.surfaceCellFinalSourceAuthorityValidationIssues =
        failure.diagnostics.surfaceCellFinalSourceAuthorityValidationIssues;
    merged.diagnostics.surfaceCellFirstInvalidProducerCell =
        failure.diagnostics.surfaceCellFirstInvalidProducerCell;
    merged.diagnostics.surfaceCellFirstInvalidProducerHalfedge =
        failure.diagnostics.surfaceCellFirstInvalidProducerHalfedge;
    merged.diagnostics.surfaceCellFirstInvalidProducerTwin =
        failure.diagnostics.surfaceCellFirstInvalidProducerTwin;
    merged.diagnostics.surfaceCellFirstInvalidProducerNode =
        failure.diagnostics.surfaceCellFirstInvalidProducerNode;
    merged.diagnostics.surfaceCellFirstInvalidProducerFace =
        failure.diagnostics.surfaceCellFirstInvalidProducerFace;
    merged.diagnostics.surfaceCellFirstInvalidProducerVertex =
        failure.diagnostics.surfaceCellFirstInvalidProducerVertex;
    merged.diagnostics.surfaceCellFirstInvalidProducerEdgeFirst =
        failure.diagnostics.surfaceCellFirstInvalidProducerEdgeFirst;
    merged.diagnostics.surfaceCellFirstInvalidProducerEdgeSecond =
        failure.diagnostics.surfaceCellFirstInvalidProducerEdgeSecond;
    merged.diagnostics.surfaceCellUniformPhaseFrontProducerDeclined =
        failure.diagnostics.surfaceCellUniformPhaseFrontProducerDeclined;
    merged.diagnostics.surfaceCellPeriodicPhaseFrontProducerDeclined =
        failure.diagnostics.surfaceCellPeriodicPhaseFrontProducerDeclined;
    merged.diagnostics.surfaceCellBoundedDiskPhaseFrontProducerDeclined =
        failure.diagnostics.surfaceCellBoundedDiskPhaseFrontProducerDeclined;
    merged.diagnostics.surfaceCellOutputOrigin =
        SurfaceCellOutputOrigin::None;
    merged.diagnostics.surfaceCellRemeshOccurred = false;
    merged.diagnostics.componentMergeSeconds =
        remesh_elapsed_seconds(mergeStart);
    set_overall_pipeline_time(merged, pipelineStart);
    return finish_aggregate_rejection(merged, "component-aggregation");
  }

  // Semantic aggregation is transactional.  The diagnostics-only `merged`
  // shell remains the rollback result until every component remap, global
  // source-authority reconstruction, derived-identity rebuild, and final
  // merged-product validation has succeeded.
  RemeshResultBuilder staged = merged;

  staged.rawCrossField = sourceCrossField.rawField;
  staged.crossFieldMatching = sourceCrossField.matching;
  staged.crossFieldEffort = sourceCrossField.effort;
  staged.crossFieldSingularCycles = sourceCrossField.singularCycles;
  staged.crossFieldSingularIndices = sourceCrossField.singularIndices;
  staged.surfaceCellContext.sourceMesh = sourceMesh;
  staged.surfaceCellContext.hasSourceMesh = true;
  staged.surfaceCellContext.productSnapshots.crossField = sourceCrossField;
  staged.surfaceCellContext.productSnapshots.hasCrossField = true;
  staged.surfaceCellContext.crossFieldHasMatching =
      sourceCrossField.matchingComputed;
  staged.surfaceCellContext.crossFieldHasSingularities =
      sourceCrossField.singularitiesComputed;

  std::size_t nextIsolationSheet = 0U;
  int patchOffset = 0;
  std::size_t railOffset = 0U;
  int curveOffset = 0;
  std::size_t nextTopologyRegion = 0U;
  std::size_t nextFieldChart = 0U;
  int frontEdgeOffset = 0;
  std::size_t occurrenceCellOffset = 0U;
  std::size_t quotientClassOffset = 0U;
  std::map<authority::PeriodicRelationId,
           std::tuple<authority::GridAutomorphism, authority::CanonicalRoute,
                      authority::CanonicalRoute>>
      aggregatePeriodicRelationValues;
  bool allHaveSourceLabels = true;
  bool allHaveAuthoritativeRails = true;
  staged.surfaceCellContext.productSnapshots.sourceSurfaceLabels.componentByFace.assign(
      static_cast<std::size_t>(faces.rows()), -1);
  staged.surfaceCellContext.productSnapshots.sourceSurfaceLabels.localSheetByFace.assign(
      static_cast<std::size_t>(faces.rows()), -1);
  const auto globalSourceEdgeFaces =
      geometry::surface_cell_tracing_detail::edge_faces(faces);
  const auto globalSourceMatchingIndices =
      geometry::surface_cell_tracing_detail::edge_matching_indices(
          globalSourceEdgeFaces);
  std::map<authority::SourceEdgeTopologyKey, authority::InteriorTransitionId>
      globalTransitionByTopology;
  bool globalTransitionAuthorityValid = true;
  for (const auto &[topology, transitionRow] : globalSourceMatchingIndices) {
    const auto transition = authority::InteriorTransitionId::from_index(
        transitionRow, globalSourceMatchingIndices.size());
    if (!transition) {
      globalTransitionAuthorityValid = false;
      continue;
    }
    globalTransitionByTopology.emplace(topology, transition.value());
  }
  bool allCompletedSurfaceCells = true;
  bool allComponentsUsedSourceGridRecovery = true;
  bool anyComponentUsedSourceGridRecovery = false;
  bool allRecoveryTargetsAvailable = true;
  bool anyRecoveryTargetRelaxed = false;
  double maximumRecoveryTargetRelaxationRatio = 1.0;
  Eigen::VectorXd mergedRecoveryTargetSize =
      Eigen::VectorXd::Zero(vertices.rows());
  std::vector<unsigned char> recoveryTargetAssigned(
      static_cast<std::size_t>(vertices.rows()), 0U);
  std::vector<unsigned char> sourceVertexReferenced(
      static_cast<std::size_t>(vertices.rows()), 0U);
  for (int sourceFace = 0; sourceFace < faces.rows(); ++sourceFace) {
    for (int corner = 0; corner < faces.cols(); ++corner) {
      const int sourceVertex = faces(sourceFace, corner);
      if (sourceVertex >= 0 && sourceVertex < vertices.rows()) {
        sourceVertexReferenced[static_cast<std::size_t>(sourceVertex)] = 1U;
      }
    }
  }
  bool allHaveOptimizationResult = true;
  bool allHaveValidationResult = true;
  bool firstOptimizationResult = true;
  bool firstValidationResult = true;
  geometry::SurfaceOptimizationResult aggregateOptimizationResult;
  aggregateOptimizationResult.topologyHash =
      structural_hash_seed("component-optimization");
  geometry::SurfaceFinalValidationReport aggregateValidationResult;

  std::vector<std::optional<authority::SourceFaceTopologyKey>>
      globalRowTopology(static_cast<std::size_t>(faces.rows()));
  std::vector<std::optional<authority::SourceComponentId>>
      globalRowComponents(static_cast<std::size_t>(faces.rows()));
  std::vector<std::optional<authority::IsolationSheetId>>
      globalRowSheets(static_cast<std::size_t>(faces.rows()));
  std::vector<geometry::SurfaceTopologyRegion> globalRegions;
  std::vector<geometry::SurfaceCellRail> aggregateAuthoritativeRails;
  std::vector<geometry::PureQuadMesh> aggregateCompletedPatches;

  std::set<std::pair<int, int>> globalValidationBoundaryEdges;
  std::vector<std::vector<int>> globalValidationBoundaryLoops;
  std::vector<std::vector<int>> globalValidationFeatureRails;
  std::vector<validation::SourceVertexChartAuthority>
      globalValidationVertexCharts;
  std::vector<int> globalValidationOutputQuadSourceFaces;
  std::set<authority::SourceEdgeTopologyKey> globalValidationHardFeatureEdges;
  std::size_t globalValidationExpectedFeatureRailCount = 0U;
  bool globalValidationFeatureRailAuthorityProvided = true;

  const auto reject_merge_authority =
      [&](const std::size_t componentIndex, const std::string &reason) {
            merged.vertices.resize(0, 3);
        merged.faces.resize(0, 0);
        merged.degrees.resize(0);
        merged.outputVertexProvenance.clear();
        merged.outputVertexLineage.clear();
        merged.outputQuadLineage.clear();
        merged.rawCrossField.resize(0, 0);
        merged.crossFieldMatching.resize(0);
        merged.crossFieldEffort.resize(0);
        merged.crossFieldSingularCycles.resize(0);
        merged.crossFieldSingularIndices.resize(0);
        merged.surfaceCellContext = SurfaceCellPipelineContext{};
        if (componentIndex < components.size()) {
          merged.diagnostics.failedComponentIndex = componentIndex;
          merged.diagnostics.failedComponentMinimumOriginalFace =
              static_cast<std::size_t>(
                  components[componentIndex].minimum_original_face());
        }
        merged.diagnostics.terminalFailureCode =
            surface_cell_failure_code_name(
                SurfaceCellFailureCode::NotProductionReady);
        merged.diagnostics.terminalFailureStage = "component-merge-authority";
        merged.diagnostics.terminalFailureDetailCode = "None";
        merged.diagnostics.terminalFailureLocus = {};
        merged.diagnostics.surfaceCellFirstInvalidProducerStage =
            "component-merge-authority";
        merged.diagnostics.surfaceCellFirstInvalidProducerReason = reason;
        merged.diagnostics.surfaceCellOutputOrigin = SurfaceCellOutputOrigin::None;
        merged.diagnostics.surfaceCellRemeshOccurred = false;
        merged.diagnostics.componentMergeSeconds =
            remesh_elapsed_seconds(mergeStart);
        set_overall_pipeline_time(merged, pipelineStart);
      };

  if (!globalTransitionAuthorityValid) {
    reject_merge_authority(components.size(),
                           "InvalidGlobalSourceTransitionAuthority");
    return finish_aggregate_rejection(merged, "component-aggregation");
  }

  for (std::size_t index = 0; index < components.size(); ++index) {
    const geometry::FaceComponent &component = components[index];
    const RemeshResult &componentResult = runs[index].result;
    const RemeshProduct &componentProduct = componentResult.product();
    const SurfaceCellComponentStageProducts &componentProducts =
        runs[index].stageProducts;
    const int vertexOffset = static_cast<int>(staged.vertices.rows());
    const int faceOffset = static_cast<int>(staged.faces.rows());

    std::map<authority::SourceVertexId, authority::SourceVertexId>
        globalSourceVertexByLocal;
    for (std::size_t localVertexRow = 0;
         localVertexRow < component.originalVertices.size(); ++localVertexRow) {
      const auto localVertex = authority::SourceVertexId::from_index(
          localVertexRow, component.originalVertices.size());
      const auto globalVertex = authority::SourceVertexId::from_index(
          component.originalVertices[localVertexRow],
          static_cast<std::size_t>(vertices.rows()));
      if (!localVertex || !globalVertex ||
          !globalSourceVertexByLocal.emplace(localVertex.value(),
                                             globalVertex.value()).second) {
        reject_merge_authority(index,
                               "InvalidTypedComponentSourceVertexRemap");
        return finish_aggregate_rejection(merged, "component-aggregation");
      }
    }
    const auto remap_source_vertex =
        [&](const authority::SourceVertexId local)
        -> std::optional<authority::SourceVertexId> {
      const auto mapped = globalSourceVertexByLocal.find(local);
      return mapped != globalSourceVertexByLocal.end()
                 ? std::optional<authority::SourceVertexId>(mapped->second)
                 : std::nullopt;
    };
    const auto remap_source_edge_topology =
        [&](const authority::SourceEdgeTopologyKey &localTopology)
        -> std::optional<authority::SourceEdgeTopologyKey> {
      const auto globalFirst = remap_source_vertex(localTopology.first());
      const auto globalSecond = remap_source_vertex(localTopology.second());
      if (!globalFirst || !globalSecond) return std::nullopt;
      const auto topology = authority::SourceEdgeTopologyKey::make(
          globalFirst.value(), globalSecond.value());
      return topology
                 ? std::optional<authority::SourceEdgeTopologyKey>(
                       topology.value())
                 : std::nullopt;
    };
    const auto remap_source_face_topology =
        [&](const authority::SourceFaceTopologyKey &localTopology)
        -> std::optional<authority::SourceFaceTopologyKey> {
      std::array<authority::SourceVertexId, 3> verticesGlobal = {
          localTopology.vertices()[0], localTopology.vertices()[1],
          localTopology.vertices()[2]};
      for (authority::SourceVertexId &vertex : verticesGlobal) {
        const auto mapped = remap_source_vertex(vertex);
        if (!mapped) return std::nullopt;
        vertex = mapped.value();
      }
      const auto topology = authority::SourceFaceTopologyKey::make(
          verticesGlobal);
      return topology
                 ? std::optional<authority::SourceFaceTopologyKey>(
                       topology.value())
                 : std::nullopt;
    };

    const auto remap_route = [&](const authority::CanonicalRoute &localRoute)
        -> std::optional<authority::CanonicalRoute> {
      if (localRoute.empty()) return authority::CanonicalRoute{};
      std::vector<authority::TransitionStep> remappedSteps;
      remappedSteps.reserve(localRoute.steps().size());
      for (const authority::TransitionStep &step :
           localRoute.oriented_steps()) {
        const auto topology = remap_source_edge_topology(step.topology());
        if (!topology) return std::nullopt;
        if (step.kind() == authority::TransitionStepKind::Boundary) {
          if (step.interior().has_value()) return std::nullopt;
          const auto remapped = authority::TransitionStep::boundary(
              topology.value(), step.transport(), step.orientation());
          if (!remapped.has_value()) return std::nullopt;
          remappedSteps.push_back(remapped.value());
          continue;
        }
        const auto globalTransition =
            globalTransitionByTopology.find(topology.value());
        if (globalTransition == globalTransitionByTopology.end()) {
          return std::nullopt;
        }
        const auto remapped = authority::TransitionStep::interior(
            topology.value(), globalTransition->second, step.transport(),
            step.orientation());
        if (!remapped) return std::nullopt;
        remappedSteps.push_back(remapped.value());
      }
      return authority::CanonicalRoute::from_observed_steps(
          std::move(remappedSteps));
    };

    int localMaximumCurve = -1;
    staged.surfaceCellContext.tracingCurrentOwnedBytes +=
        componentResult.surfaceCellContext.tracingCurrentOwnedBytes;
    staged.surfaceCellContext.tracingPeakOwnedBytes +=
        componentResult.surfaceCellContext.tracingPeakOwnedBytes;
    staged.surfaceCellContext.flowRepCurrentOwnedBytes +=
        componentResult.surfaceCellContext.flowRepCurrentOwnedBytes;
    staged.surfaceCellContext.flowRepPeakOwnedBytes +=
        componentResult.surfaceCellContext.flowRepPeakOwnedBytes;
    staged.surfaceCellContext.arrangementCurrentOwnedBytes +=
        componentResult.surfaceCellContext.arrangementCurrentOwnedBytes;
    staged.surfaceCellContext.arrangementPeakOwnedBytes +=
        componentResult.surfaceCellContext.arrangementPeakOwnedBytes;
    staged.surfaceCellContext.simplificationCurrentOwnedBytes +=
        componentResult.surfaceCellContext.simplificationCurrentOwnedBytes;
    staged.surfaceCellContext.simplificationPeakOwnedBytes +=
        componentResult.surfaceCellContext.simplificationPeakOwnedBytes;
    staged.surfaceCellContext.tracingLogicalPayloadBytes +=
        componentResult.surfaceCellContext.tracingLogicalPayloadBytes;
    staged.surfaceCellContext.tracingRetainedCapacityBytes +=
        componentResult.surfaceCellContext.tracingRetainedCapacityBytes;
    staged.surfaceCellContext.flowRepLogicalPayloadBytes +=
        componentResult.surfaceCellContext.flowRepLogicalPayloadBytes;
    staged.surfaceCellContext.flowRepRetainedCapacityBytes +=
        componentResult.surfaceCellContext.flowRepRetainedCapacityBytes;
    staged.surfaceCellContext.arrangementLogicalPayloadBytes +=
        componentResult.surfaceCellContext.arrangementLogicalPayloadBytes;
    staged.surfaceCellContext.arrangementRetainedCapacityBytes +=
        componentResult.surfaceCellContext.arrangementRetainedCapacityBytes;
    staged.surfaceCellContext.simplificationLogicalPayloadBytes +=
        componentResult.surfaceCellContext.simplificationLogicalPayloadBytes;
    staged.surfaceCellContext.simplificationRetainedCapacityBytes +=
        componentResult.surfaceCellContext.simplificationRetainedCapacityBytes;
    staged.surfaceCellContext.completionLogicalPayloadBytes +=
        componentResult.surfaceCellContext.completionLogicalPayloadBytes;
    staged.surfaceCellContext.completionRetainedCapacityBytes +=
        componentResult.surfaceCellContext.completionRetainedCapacityBytes;
    staged.surfaceCellContext.estimatedPeakSimultaneousOwnedBytes +=
        componentResult.surfaceCellContext.estimatedPeakSimultaneousOwnedBytes;
    for (SurfaceCellMemoryOwnershipEvent event :
         componentResult.surfaceCellContext.memoryOwnershipTimeline) {
      event.stage = "component[" + std::to_string(index) + "]/" + event.stage;
      staged.surfaceCellContext.memoryOwnershipTimeline.push_back(
          std::move(event));
    }
    staged.surfaceCellContext.maxSimultaneousLiveLargeStructures = std::max(
        staged.surfaceCellContext.maxSimultaneousLiveLargeStructures,
        componentResult.surfaceCellContext.maxSimultaneousLiveLargeStructures);
    if (index == 0U) {
      staged.surfaceCellContext.traceStorageReleasedAfterFlowRep =
          componentResult.surfaceCellContext.traceStorageReleasedAfterFlowRep;
      staged.surfaceCellContext
          .flowRepSelectionStorageReleasedAfterSelection =
          componentResult.surfaceCellContext
              .flowRepSelectionStorageReleasedAfterSelection;
      staged.surfaceCellContext
          .embeddedArrangementStorageReleasedAfterArrangement =
          componentResult.surfaceCellContext
              .embeddedArrangementStorageReleasedAfterArrangement;
    } else {
      staged.surfaceCellContext.traceStorageReleasedAfterFlowRep =
          staged.surfaceCellContext.traceStorageReleasedAfterFlowRep &&
          componentResult.surfaceCellContext.traceStorageReleasedAfterFlowRep;
      staged.surfaceCellContext
          .flowRepSelectionStorageReleasedAfterSelection =
          staged.surfaceCellContext
              .flowRepSelectionStorageReleasedAfterSelection &&
          componentResult.surfaceCellContext
              .flowRepSelectionStorageReleasedAfterSelection;
      staged.surfaceCellContext
          .embeddedArrangementStorageReleasedAfterArrangement =
          staged.surfaceCellContext
              .embeddedArrangementStorageReleasedAfterArrangement &&
          componentResult.surfaceCellContext
              .embeddedArrangementStorageReleasedAfterArrangement;
    }
    if (!componentProducts.sourceTopologyRegions.has_value()) {
      reject_merge_authority(
          index, "MissingTypedComponentSourceAuthorityDomain");
      return finish_aggregate_rejection(merged, "component-aggregation");
    }
    const ComponentFinalValidationAuthority &componentValidationAuthority =
        runs[index].finalValidationAuthority;
    const auto invalidCompletedPatch = std::find_if(
        componentProducts.completedPatches.begin(),
        componentProducts.completedPatches.end(),
        [](const geometry::PureQuadMesh &patch) { return patch.sourcePatch < 0; });
    if (invalidCompletedPatch != componentProducts.completedPatches.end()) {
      reject_merge_authority(index, "AggregateIdentityInvalidPatchMetadata");
      merged.diagnostics.surfaceCellFirstInvalidProducerCell = static_cast<int>(
          std::distance(componentProducts.completedPatches.begin(),
                        invalidCompletedPatch));
      return finish_aggregate_rejection(merged, "component-aggregation");
    }
    if (!componentValidationAuthority.available ||
        !same_surface_cell_rail_authority(
            componentProducts.authoritativeRails,
            componentValidationAuthority.authoritativeRails)) {
      reject_merge_authority(index, "ChangedComponentValidationAuthority");
      return finish_aggregate_rejection(merged, "component-aggregation");
    }
    const std::set<authority::SourceEdgeTopologyKey> componentHardFeatureEdges =
        hard_feature_edge_keys_from_rails(
            componentValidationAuthority.authoritativeRails,
            component.originalVertices.size());
    const auto typedAuthorityDomain = make_component_typed_authority_remap_domain(
        component,
        componentProducts.sourceTopologyRegions.value(),
        componentHardFeatureEdges, nextTopologyRegion, nextIsolationSheet,
        nextFieldChart);
    if (!typedAuthorityDomain.has_value()) {
      reject_merge_authority(
          index, "InvalidTypedComponentSourceAuthorityDomain");
      return finish_aggregate_rejection(merged, "component-aggregation");
    }

    const auto globalComponent = authority::SourceComponentId::from_index(
        static_cast<std::int64_t>(index), components.size());
    if (!globalComponent) {
      reject_merge_authority(index,
                             "InvalidGlobalSourceAuthorityComponent");
      return finish_aggregate_rejection(merged, "component-aggregation");
    }
    const geometry::SourceTopologyRegions &componentAuthority =
        componentProducts.sourceTopologyRegions.value();
    for (std::size_t localFace = 0;
         localFace < component.originalFaces.size(); ++localFace) {
      const int globalFace = component.originalFaces[localFace];
      if (globalFace < 0 || globalFace >= faces.rows()) {
        reject_merge_authority(index,
                               "InvalidGlobalSourceAuthorityFace");
        return finish_aggregate_rejection(merged, "component-aggregation");
      }
      const auto localRow = authority::SourceFaceId::from_index(
          static_cast<std::int64_t>(localFace),
          component.originalFaces.size());
      if (!localRow) {
        reject_merge_authority(index,
                               "InvalidGlobalSourceAuthorityFace");
        return finish_aggregate_rejection(merged, "component-aggregation");
      }
      const auto topology = remap_source_face_topology(
          componentAuthority.topology_for_row(localRow.value()));
      const auto mappedSheet = typedAuthorityDomain->isolationSheets.find(
          componentAuthority.sheet_for_row(localRow.value()));
      if (!topology ||
          mappedSheet == typedAuthorityDomain->isolationSheets.end() ||
          globalRowTopology[static_cast<std::size_t>(globalFace)].has_value() ||
          globalRowComponents[static_cast<std::size_t>(globalFace)].has_value() ||
          globalRowSheets[static_cast<std::size_t>(globalFace)].has_value()) {
        reject_merge_authority(index,
                               "InvalidGlobalSourceAuthorityFace");
        return finish_aggregate_rejection(merged, "component-aggregation");
      }
      globalRowTopology[static_cast<std::size_t>(globalFace)] = topology.value();
      globalRowComponents[static_cast<std::size_t>(globalFace)] =
          globalComponent.value();
      globalRowSheets[static_cast<std::size_t>(globalFace)] =
          mappedSheet->second;
    }

    for (const geometry::SurfaceTopologyRegion &localRegion :
         componentAuthority.regions()) {
      const auto mappedRegion =
          typedAuthorityDomain->topologyRegions.find(localRegion.id());
      if (mappedRegion == typedAuthorityDomain->topologyRegions.end()) {
        reject_merge_authority(index,
                               "InvalidGlobalSourceAuthorityRegion");
        return finish_aggregate_rejection(merged, "component-aggregation");
      }
      std::vector<geometry::SourceRegionFaceAuthority> regionFaces;
      regionFaces.reserve(localRegion.faces().size());
      for (const geometry::SourceRegionFaceAuthority &localFace :
           localRegion.faces()) {
        const auto topology =
            remap_source_face_topology(localFace.topology);
        const auto mappedSheet =
            typedAuthorityDomain->isolationSheets.find(localFace.sheet);
        if (!topology ||
            mappedSheet == typedAuthorityDomain->isolationSheets.end()) {
          reject_merge_authority(index,
                                 "InvalidGlobalSourceAuthorityRegion");
          return finish_aggregate_rejection(merged, "component-aggregation");
        }
        regionFaces.push_back(
            {topology.value(), mappedSheet->second});
      }
      std::sort(regionFaces.begin(), regionFaces.end(),
                [](const auto &a, const auto &b) {
                  return a.topology < b.topology;
                });

      std::vector<authority::SourceEdgeTopologyKey> boundaryEdges;
      boundaryEdges.reserve(localRegion.boundary_edges().size());
      for (const authority::SourceEdgeTopologyKey &edge :
           localRegion.boundary_edges()) {
        const auto topology = remap_source_edge_topology(edge);
        if (!topology) {
          reject_merge_authority(index,
                                 "InvalidGlobalSourceAuthorityRegion");
          return finish_aggregate_rejection(merged, "component-aggregation");
        }
        boundaryEdges.push_back(topology.value());
      }
      std::sort(boundaryEdges.begin(), boundaryEdges.end());
      boundaryEdges.erase(
          std::unique(boundaryEdges.begin(), boundaryEdges.end()),
          boundaryEdges.end());

      std::vector<authority::SourceEdgeTopologyKey> isolationSeams;
      isolationSeams.reserve(localRegion.isolation_seams().size());
      for (const authority::SourceEdgeTopologyKey &edge :
           localRegion.isolation_seams()) {
        const auto topology = remap_source_edge_topology(edge);
        if (!topology) {
          reject_merge_authority(index,
                                 "InvalidGlobalSourceAuthorityRegion");
          return finish_aggregate_rejection(merged, "component-aggregation");
        }
        isolationSeams.push_back(topology.value());
      }
      std::sort(isolationSeams.begin(), isolationSeams.end());
      isolationSeams.erase(
          std::unique(isolationSeams.begin(), isolationSeams.end()),
          isolationSeams.end());

      const auto region = geometry::SurfaceTopologyRegion::make(
          mappedRegion->second, globalComponent.value(),
          std::move(regionFaces), std::move(boundaryEdges),
          std::move(isolationSeams), localRegion.euler_characteristic(),
          localRegion.boundary_loop_count());
      if (!region) {
        reject_merge_authority(index,
                               "InvalidGlobalSourceAuthorityRegion");
        return finish_aggregate_rejection(merged, "component-aggregation");
      }
      globalRegions.push_back(region.value());
    }

    allHaveSourceLabels =
        allHaveSourceLabels &&
        componentProducts.sourceSurfaceLabels.has_value();
    if (componentProducts.sourceSurfaceLabels.has_value()) {
      for (std::size_t localFace = 0;
           localFace < component.originalFaces.size(); ++localFace) {
        const int originalFace = component.originalFaces[localFace];
        staged.surfaceCellContext.productSnapshots.sourceSurfaceLabels.componentByFace[
            static_cast<std::size_t>(originalFace)] =
            static_cast<int>(index);
        const geometry::SourceSurfaceLabels &componentLabels =
            componentProducts.sourceSurfaceLabels.value();
        if (componentLabels.localSheetByFace.size() !=
                component.originalFaces.size() ||
            componentLabels.localSheetByFace[localFace] < 0) {
          reject_merge_authority(
              index, "InvalidComponentSourceSurfaceLabels");
          return finish_aggregate_rejection(merged, "component-aggregation");
        }
        // SourceSurfaceLabels is explicitly a raw per-component tracing
        // representation. Preserve that local label; typed merged sheet
        // authority is carried separately in globalRowSheets.
        staged.surfaceCellContext.productSnapshots.sourceSurfaceLabels.localSheetByFace[
            static_cast<std::size_t>(originalFace)] =
            componentLabels.localSheetByFace[localFace];
      }
    }

    if (componentValidationAuthority.vertexLineage.size() !=
            static_cast<std::size_t>(componentProduct.vertices.rows()) ||
        componentValidationAuthority.outputQuadSourceFaces.size() !=
            static_cast<std::size_t>(componentProduct.faces.rows())) {
      reject_merge_authority(index, "ChangedComponentValidationAuthority");
      return finish_aggregate_rejection(merged, "component-aggregation");
    }
    const auto remapValidationOutputVertex = [&](const int localVertex)
        -> std::optional<int> {
      if (localVertex < 0 || localVertex >= componentProduct.vertices.rows() ||
          localVertex > std::numeric_limits<int>::max() - vertexOffset) {
        return std::nullopt;
      }
      return localVertex + vertexOffset;
    };
    for (const auto &edge :
         componentValidationAuthority.authoritativeBoundaryEdges) {
      const auto first = remapValidationOutputVertex(edge.first);
      const auto second = remapValidationOutputVertex(edge.second);
      if (!first.has_value() || !second.has_value()) {
        reject_merge_authority(index, "InvalidFinalValidationAuthorityRemap");
        return finish_aggregate_rejection(merged, "component-aggregation");
      }
      globalValidationBoundaryEdges.insert(std::minmax(*first, *second));
    }
    for (const std::vector<int> &localLoop :
         componentValidationAuthority.authoritativeBoundaryLoops) {
      std::vector<int> globalLoop;
      globalLoop.reserve(localLoop.size());
      for (const int localVertex : localLoop) {
        const auto globalVertex = remapValidationOutputVertex(localVertex);
        if (!globalVertex.has_value()) {
          reject_merge_authority(index, "InvalidFinalValidationAuthorityRemap");
          return finish_aggregate_rejection(merged, "component-aggregation");
        }
        globalLoop.push_back(*globalVertex);
      }
      globalValidationBoundaryLoops.push_back(std::move(globalLoop));
    }
    for (const std::vector<int> &localRail :
         componentValidationAuthority.authoritativeFeatureRails) {
      std::vector<int> globalRail;
      globalRail.reserve(localRail.size());
      for (const int localVertex : localRail) {
        const auto globalVertex = remapValidationOutputVertex(localVertex);
        if (!globalVertex.has_value()) {
          reject_merge_authority(index, "InvalidFinalValidationAuthorityRemap");
          return finish_aggregate_rejection(merged, "component-aggregation");
        }
        globalRail.push_back(*globalVertex);
      }
      globalValidationFeatureRails.push_back(std::move(globalRail));
    }
    if (componentValidationAuthority.expectedFeatureRailCount >
        std::numeric_limits<std::size_t>::max() -
            globalValidationExpectedFeatureRailCount) {
      reject_merge_authority(index, "InvalidFinalValidationAuthorityRemap");
      return finish_aggregate_rejection(merged, "component-aggregation");
    }
    globalValidationExpectedFeatureRailCount +=
        componentValidationAuthority.expectedFeatureRailCount;
    globalValidationFeatureRailAuthorityProvided =
        globalValidationFeatureRailAuthorityProvided &&
        componentValidationAuthority.featureRailAuthorityProvided;
    for (const int localSourceFace :
         componentValidationAuthority.outputQuadSourceFaces) {
      if (localSourceFace < 0) {
        globalValidationOutputQuadSourceFaces.push_back(-1);
        continue;
      }
      if (static_cast<std::size_t>(localSourceFace) >=
          component.originalFaces.size()) {
        reject_merge_authority(index, "InvalidFinalValidationAuthorityRemap");
        return finish_aggregate_rejection(merged, "component-aggregation");
      }
      globalValidationOutputQuadSourceFaces.push_back(
          component.originalFaces[static_cast<std::size_t>(localSourceFace)]);
    }
    for (const geometry::SurfaceCellRail &rail :
         componentValidationAuthority.authoritativeRails) {
      if (rail.kind != geometry::SurfaceCellRailKind::HardFeature) continue;
      const auto addHardFeatureEdge = [&](const int localFirst,
                                          const int localSecond) -> bool {
        if (localFirst < 0 || localSecond < 0 ||
            static_cast<std::size_t>(localFirst) >=
                component.originalVertices.size() ||
            static_cast<std::size_t>(localSecond) >=
                component.originalVertices.size()) {
          return false;
        }
        globalValidationHardFeatureEdges.insert(surface_cell_source_edge_key(
            component.originalVertices[static_cast<std::size_t>(localFirst)],
            component.originalVertices[static_cast<std::size_t>(localSecond)],
            static_cast<std::size_t>(vertices.rows())));
        return true;
      };
      for (std::size_t sourceVertex = 0;
           sourceVertex + 1U < rail.sourceVertices.size(); ++sourceVertex) {
        if (!addHardFeatureEdge(rail.sourceVertices[sourceVertex],
                                rail.sourceVertices[sourceVertex + 1U])) {
          reject_merge_authority(index, "InvalidFinalValidationAuthorityRemap");
          return finish_aggregate_rejection(merged, "component-aggregation");
        }
      }
      if (rail.closed && rail.sourceVertices.size() > 1U &&
          rail.sourceVertices.front() != rail.sourceVertices.back() &&
          !addHardFeatureEdge(rail.sourceVertices.back(),
                              rail.sourceVertices.front())) {
        reject_merge_authority(index, "InvalidFinalValidationAuthorityRemap");
        return finish_aggregate_rejection(merged, "component-aggregation");
      }
    }

    allHaveAuthoritativeRails =
        allHaveAuthoritativeRails &&
        !componentProducts.authoritativeRails.empty();
    std::map<authority::HardRailId, authority::HardRailId> railIdRemap;
    const auto allocate_rail_id = [&](const authority::HardRailId local)
        -> std::optional<authority::HardRailId> {
      const auto existing = railIdRemap.find(local);
      if (existing != railIdRemap.end()) return existing->second;
      if (railOffset > std::numeric_limits<std::size_t>::max() -
                           railIdRemap.size()) {
        return std::nullopt;
      }
      const std::size_t globalIndex = railOffset + railIdRemap.size();
      const auto global = authority::HardRailId::from_index(
          static_cast<std::int64_t>(globalIndex), globalIndex + 1U);
      if (!global || !railIdRemap.emplace(local, global.value()).second) {
        return std::nullopt;
      }
      return global.value();
    };
    for (geometry::SurfaceCellRail rail :
         componentProducts.authoritativeRails) {
      const auto remappedRail = allocate_rail_id(rail.id);
      if (!remappedRail) {
        reject_merge_authority(index,
                               "InvalidTypedComponentAuthorityRemap");
        return finish_aggregate_rejection(merged, "component-aggregation");
      }
      localMaximumCurve = std::max(localMaximumCurve, rail.curveId);
      rail.id = remappedRail.value();
      if (rail.curveId >= 0) {
        rail.curveId += curveOffset;
      }
      rail.component = static_cast<int>(index);
      for (int &sourceVertex : rail.sourceVertices) {
        if (sourceVertex >= 0 &&
            static_cast<std::size_t>(sourceVertex) <
                component.originalVertices.size()) {
          sourceVertex = component.originalVertices[
              static_cast<std::size_t>(sourceVertex)];
        } else {
          sourceVertex = -1;
        }
      }
      rail.sourceEdges.clear();
      const std::size_t intervalCount =
          rail.closed ? rail.sourceVertices.size()
                      : (rail.sourceVertices.empty() ? 0U
                                                   : rail.sourceVertices.size() - 1U);
      for (std::size_t interval = 0; interval < intervalCount; ++interval) {
        const std::size_t next = (interval + 1U) % rail.sourceVertices.size();
        const auto edge = authority::SourceEdgeTopologyKey::from_indices(
            rail.sourceVertices[interval], rail.sourceVertices[next],
            static_cast<std::size_t>(sourceMesh.V.rows()));
        if (!edge) {
          reject_merge_authority(index, "InvalidTypedRailSourceEdgeRemap");
          return finish_aggregate_rejection(merged, "component-aggregation");
        }
        rail.sourceEdges.push_back(edge.value());
      }
      for (geometry::SurfaceCellRailSample &sample : rail.samples) {
        if (sample.sourceFace >= 0 &&
            static_cast<std::size_t>(sample.sourceFace) <
                component.originalFaces.size()) {
          sample.sourceFace = component.originalFaces[
              static_cast<std::size_t>(sample.sourceFace)];
        } else {
          sample.sourceFace = -1;
        }
      }
      aggregateAuthoritativeRails.push_back(
          std::move(rail));
    }

    int localMaximumFrontEdge = -1;
    std::map<authority::OccurrenceId, authority::OccurrenceId>
        occurrenceIdRemap;
    std::map<authority::QuotientClassId, authority::QuotientClassId>
        quotientClassIdRemap;
    std::size_t localMaximumOccurrenceCell = 0U;
    bool hasOccurrenceCell = false;
    const auto remap_occurrence_id = [&](const authority::OccurrenceId local)
        -> std::optional<authority::OccurrenceId> {
      const auto existing = occurrenceIdRemap.find(local);
      if (existing != occurrenceIdRemap.end()) return existing->second;
      const std::size_t localCell = local.cell().index();
      const std::size_t globalCell = occurrenceCellOffset + localCell;
      if (globalCell < occurrenceCellOffset) return std::nullopt;
      const auto remappedCell = authority::CellId::from_index(
          static_cast<std::int64_t>(globalCell), globalCell + 1U);
      if (!remappedCell) return std::nullopt;
      const auto global = authority::OccurrenceId::from_cell_corner(
          remappedCell.value(), local.canonical_corner_role());
      if (!global || !occurrenceIdRemap.emplace(local, global.value()).second) {
        return std::nullopt;
      }
      localMaximumOccurrenceCell = std::max(localMaximumOccurrenceCell, localCell);
      hasOccurrenceCell = true;
      return global.value();
    };
    const auto remap_quotient_class_id =
        [&](const authority::QuotientClassId local)
        -> std::optional<authority::QuotientClassId> {
      const auto existing = quotientClassIdRemap.find(local);
      if (existing != quotientClassIdRemap.end()) return existing->second;
      const std::size_t globalIndex =
          quotientClassOffset + quotientClassIdRemap.size();
      if (globalIndex < quotientClassOffset) return std::nullopt;
      const auto global = authority::QuotientClassId::from_index(
          static_cast<std::int64_t>(globalIndex), globalIndex + 1U);
      if (!global ||
          !quotientClassIdRemap.emplace(local, global.value()).second) {
        return std::nullopt;
      }
      return global.value();
    };
    const auto remap_rail_id = [&](const authority::HardRailId local)
        -> std::optional<authority::HardRailId> {
      const auto existing = railIdRemap.find(local);
      return existing != railIdRemap.end()
                 ? std::optional<authority::HardRailId>(existing->second)
                 : std::nullopt;
    };

    const auto remap_projection_chart =
        [&](const geometry::SourceProjectionChart &local)
        -> std::optional<geometry::SourceProjectionChart> {
      const auto chart = typedAuthorityDomain->fieldCharts.find(local.chart);
      const auto face = remap_source_face_topology(local.face);
      if (chart == typedAuthorityDomain->fieldCharts.end() || !face) {
        return std::nullopt;
      }
      return geometry::SourceProjectionChart(chart->second, face.value());
    };
    const auto remap_chart_component_identity =
        [&](const geometry::SourceChartComponentIdentity &local)
        -> std::optional<geometry::SourceChartComponentIdentity> {
      if (!local.valid || local.members.empty()) return std::nullopt;
      geometry::SourceChartComponentIdentity global;
      global.valid = true;
      global.members.reserve(local.members.size());
      for (const auto &member : local.members) {
        const auto sheet = typedAuthorityDomain->isolationSheets.find(member.sheet);
        const auto face = remap_source_face_topology(member.face);
        if (sheet == typedAuthorityDomain->isolationSheets.end() || !face) {
          return std::nullopt;
        }
        global.members.push_back(geometry::SourceChartComponentMemberIdentity{
            globalComponent.value(), sheet->second, face.value()});
      }
      std::sort(global.members.begin(), global.members.end());
      global.members.erase(std::unique(global.members.begin(), global.members.end()),
                           global.members.end());
      return global.members.empty()
                 ? std::nullopt
                 : std::optional<geometry::SourceChartComponentIdentity>(
                       std::move(global));
    };

    const auto remap_quotient_lineage_authority =
        [&](geometry::PureQuadVertexLineage &lineage) -> bool {
          // Remap the complete ordered isolation tuples before deriving the
          // legacy region/sheet/chart projections from exact face bindings.
          for (geometry::PureQuadEquivalenceProvenance &equivalence :
               lineage.equivalences) {
            for (geometry::CornerWedgeIsolationTransition &transition :
                 equivalence.isolationTransitions) {
              const auto region =
                  typedAuthorityDomain->topologyRegions.find(transition.region);
              const auto fromSheet =
                  typedAuthorityDomain->isolationSheets.find(transition.fromSheet);
              const auto toSheet =
                  typedAuthorityDomain->isolationSheets.find(transition.toSheet);
              const auto seam = remap_source_edge_topology(transition.seam);
              if (region == typedAuthorityDomain->topologyRegions.end() ||
                  fromSheet == typedAuthorityDomain->isolationSheets.end() ||
                  toSheet == typedAuthorityDomain->isolationSheets.end() ||
                  !seam.has_value()) {
                return false;
              }
              transition.region = region->second;
              transition.seam = seam.value();
              transition.fromSheet = fromSheet->second;
              transition.toSheet = toSheet->second;
            }
          }
          if (!remap_component_typed_lineage_authority(
                  lineage, component, static_cast<std::size_t>(vertices.rows()),
                  static_cast<std::size_t>(faces.rows()),
                  typedAuthorityDomain.value())) {
            return false;
          }
          const std::optional<authority::IsolationSheetId> projectionSheet =
              lineage.sourceIsolationSheets.size() == 1U
                  ? std::optional<authority::IsolationSheetId>(
                        lineage.sourceIsolationSheets.front())
                  : std::nullopt;
          lineage.sourcePoint = remap_component_surface_point(
              lineage.sourcePoint, component, index, projectionSheet);
          lineage.featureInterval.start = remap_component_surface_point(
              lineage.featureInterval.start, component, index,
              projectionSheet);
          lineage.featureInterval.end = remap_component_surface_point(
              lineage.featureInterval.end, component, index,
              projectionSheet);
          if ((lineage.kind == geometry::PureQuadVertexLineageKind::SourceTriangle &&
               !lineage.sourcePoint.valid()) ||
              (lineage.kind ==
                   geometry::PureQuadVertexLineageKind::OrderedFeatureInterval &&
               !lineage.featureInterval.valid())) {
            return false;
          }

          if (lineage.quotientClass.has_value()) {
            const auto remapped =
                remap_quotient_class_id(lineage.quotientClass.value());
            if (!remapped) return false;
            lineage.quotientClass = remapped.value();
          }
          for (authority::OccurrenceId &occurrence :
               lineage.sourceOccurrences) {
            const auto remapped = remap_occurrence_id(occurrence);
            if (!remapped) return false;
            occurrence = remapped.value();
          }
          for (geometry::PureQuadEquivalenceProvenance &equivalence :
               lineage.equivalences) {
            if (equivalence.firstFrontEdge >= 0) {
              localMaximumFrontEdge = std::max(
                  localMaximumFrontEdge, equivalence.firstFrontEdge);
              if (equivalence.firstFrontEdge >
                  std::numeric_limits<int>::max() - frontEdgeOffset) {
                return false;
              }
              equivalence.firstFrontEdge += frontEdgeOffset;
            }
            if (equivalence.secondFrontEdge >= 0) {
              localMaximumFrontEdge = std::max(
                  localMaximumFrontEdge, equivalence.secondFrontEdge);
              if (equivalence.secondFrontEdge >
                  std::numeric_limits<int>::max() - frontEdgeOffset) {
                return false;
              }
              equivalence.secondFrontEdge += frontEdgeOffset;
            }
            if (equivalence.railId.has_value()) {
              const auto railId = remap_rail_id(equivalence.railId.value());
              if (!railId) return false;
              equivalence.railId = railId.value();
            }
            if (equivalence.periodicRelation.has_value()) {
              const auto localValue = std::tuple{
                  equivalence.action, equivalence.route, equivalence.cutRoute};
              const auto [owner, inserted] = aggregatePeriodicRelationValues.emplace(
                  equivalence.periodicRelation.value(), localValue);
              if (!inserted && owner->second != localValue) return false;
            }
            const auto remappedRoute = remap_route(equivalence.route);
            const auto remappedCutRoute = remap_route(equivalence.cutRoute);
            if (!remappedRoute || !remappedCutRoute) return false;
            equivalence.route = remappedRoute.value();
            equivalence.cutRoute = remappedCutRoute.value();
            for (authority::SourceEdgeTopologyKey &topology :
                 equivalence.isolationSeams) {
              const auto remappedTopology =
                  remap_source_edge_topology(topology);
              if (!remappedTopology) return false;
              topology = remappedTopology.value();
            }
          }
          for (geometry::SelectedRelationPathCertificate &certificate :
               lineage.selectedRelationPaths) {
            if (!certificate.sourceSupport.has_value() ||
                !lineage.sourceSupport.has_value()) {
              return false;
            }
            certificate.sourceSupport = lineage.sourceSupport;
            if (!certificate.startChart.has_value() ||
                !certificate.endChart.has_value()) {
              return false;
            }
            const auto startChart =
                remap_projection_chart(certificate.startChart.value());
            const auto endChart =
                remap_projection_chart(certificate.endChart.value());
            const auto startComponent = remap_chart_component_identity(
                certificate.startChartComponent);
            const auto endComponent = remap_chart_component_identity(
                certificate.endChartComponent);
            if (!startChart || !endChart || !startComponent || !endComponent) {
              return false;
            }
            certificate.startChart = startChart.value();
            certificate.endChart = endChart.value();
            certificate.startChartComponent = startComponent.value();
            certificate.endChartComponent = endComponent.value();
            for (geometry::SelectedRelationStep &step :
                 certificate.orderedSteps) {
              if (step.railId.has_value()) {
                const auto rail = remap_rail_id(step.railId.value());
                if (!rail) return false;
                step.railId = rail.value();
              }
              if (!step.fromChart.has_value() || !step.toChart.has_value()) {
                return false;
              }
              const auto fromChart =
                  remap_projection_chart(step.fromChart.value());
              const auto toChart =
                  remap_projection_chart(step.toChart.value());
              const auto from =
                  remap_chart_component_identity(step.fromChartComponent);
              const auto to =
                  remap_chart_component_identity(step.toChartComponent);
              if (!fromChart || !toChart || !from || !to) return false;
              step.fromChart = fromChart.value();
              step.toChart = toChart.value();
              step.fromChartComponent = from.value();
              step.toChartComponent = to.value();
            }
            if (!certificate.valid()) return false;
          }
          std::sort(lineage.equivalences.begin(),
                    lineage.equivalences.end());
          lineage.equivalences.erase(
              std::unique(lineage.equivalences.begin(),
                          lineage.equivalences.end()),
              lineage.equivalences.end());
          std::sort(lineage.selectedRelationPaths.begin(),
                    lineage.selectedRelationPaths.end());
          lineage.selectedRelationPaths.erase(
              std::unique(lineage.selectedRelationPaths.begin(),
                          lineage.selectedRelationPaths.end()),
              lineage.selectedRelationPaths.end());
          return !lineage.sourceTopologyRegions.empty() &&
                 !lineage.sourceIsolationSheets.empty() &&
                 !lineage.sourceCharts.empty() &&
                 lineage.sourceSupport.has_value();
        };

    std::vector<geometry::PureQuadVertexLineage>
        remappedValidationVertexLineage =
            componentValidationAuthority.vertexLineage;
    for (geometry::PureQuadVertexLineage &lineage :
         remappedValidationVertexLineage) {
      if (!remap_quotient_lineage_authority(lineage)) {
        reject_merge_authority(index, "InvalidFinalValidationAuthorityRemap");
        return finish_aggregate_rejection(merged, "component-aggregation");
      }
    }
    std::vector<validation::SourceVertexChartAuthority>
        remappedValidationVertexCharts;
    const std::size_t globalRailExtent = railOffset + railIdRemap.size();
    if (!project_surface_cell_vertex_chart_authority(
            remappedValidationVertexLineage, static_cast<int>(componentProduct.vertices.rows()),
            globalRailExtent, remappedValidationVertexCharts) ||
        globalValidationVertexCharts.size() !=
            static_cast<std::size_t>(vertexOffset)) {
      reject_merge_authority(index, "InvalidFinalValidationAuthorityRemap");
      return finish_aggregate_rejection(merged, "component-aggregation");
    }
    globalValidationVertexCharts.insert(
        globalValidationVertexCharts.end(),
        std::make_move_iterator(remappedValidationVertexCharts.begin()),
        std::make_move_iterator(remappedValidationVertexCharts.end()));

    int localMaximumPatch = -1;
    std::vector<geometry::PureQuadVertexLineage> remappedOutputVertexLineage;
    remappedOutputVertexLineage.reserve(
        componentProduct.outputVertexLineage.size());
    for (geometry::PureQuadVertexLineage lineage :
         componentProduct.outputVertexLineage) {
      if (lineage.outputVertex < 0 ||
          lineage.outputVertex >
              std::numeric_limits<int>::max() - vertexOffset) {
        reject_merge_authority(
          index,   "InvalidTypedComponentAuthorityRemap");
        return finish_aggregate_rejection(merged, "component-aggregation");
      }
      lineage.outputVertex += vertexOffset;
      if (lineage.sourcePatch >= 0) {
        localMaximumPatch = std::max(localMaximumPatch, lineage.sourcePatch);
        if (lineage.sourcePatch >
            std::numeric_limits<int>::max() - patchOffset) {
          reject_merge_authority(index,
                                 "InvalidTypedComponentAuthorityRemap");
          return finish_aggregate_rejection(merged, "component-aggregation");
        }
        lineage.sourcePatch += patchOffset;
      }
      if (lineage.featureInterval.railId.has_value()) {
        const auto railId = remap_rail_id(lineage.featureInterval.railId.value());
        if (!railId) {
          reject_merge_authority(
              index, "InvalidTypedComponentAuthorityRemap");
          return finish_aggregate_rejection(merged, "component-aggregation");
        }
        lineage.featureInterval.railId = railId.value();
      }
      if (lineage.featureInterval.curveId >= 0) {
        if (lineage.featureInterval.curveId >
            std::numeric_limits<int>::max() - curveOffset) {
          reject_merge_authority(
          index,     "InvalidTypedComponentAuthorityRemap");
          return finish_aggregate_rejection(merged, "component-aggregation");
        }
        lineage.featureInterval.curveId += curveOffset;
      }
      if (!remap_quotient_lineage_authority(lineage)) {
        reject_merge_authority(
          index,   "InvalidTypedComponentAuthorityRemap");
        return finish_aggregate_rejection(merged, "component-aggregation");
      }
      remappedOutputVertexLineage.push_back(std::move(lineage));
    }

    if (componentProduct.outputVertexProvenance.size() !=
        remappedOutputVertexLineage.size()) {
      reject_merge_authority(
          index, "InvalidTypedComponentAuthorityRemap");
      return finish_aggregate_rejection(merged, "component-aggregation");
    }
    std::vector<geometry::SurfacePoint> remappedOutputVertexProvenance;
    remappedOutputVertexProvenance.reserve(
        componentProduct.outputVertexProvenance.size());
    for (std::size_t vertex = 0;
         vertex < componentProduct.outputVertexProvenance.size(); ++vertex) {
      const geometry::PureQuadVertexLineage &remappedLineage =
          remappedOutputVertexLineage[vertex];
      const std::optional<authority::IsolationSheetId> projectionSheet =
          remappedLineage.sourceIsolationSheets.size() == 1U
              ? std::optional<authority::IsolationSheetId>(
                    remappedLineage.sourceIsolationSheets.front())
              : std::nullopt;
      geometry::SurfacePoint provenance = remap_component_surface_point(
          componentProduct.outputVertexProvenance[vertex], component, index,
          projectionSheet);
      if (!provenance.valid()) {
        reject_merge_authority(
          index,   "InvalidTypedComponentAuthorityRemap");
        return finish_aggregate_rejection(merged, "component-aggregation");
      }
      remappedOutputVertexProvenance.push_back(std::move(provenance));
    }

    std::vector<geometry::PureQuadFaceLineage> remappedOutputQuadLineage;
    remappedOutputQuadLineage.reserve(componentProduct.outputQuadLineage.size());
    for (geometry::PureQuadFaceLineage lineage :
         componentProduct.outputQuadLineage) {
      if (lineage.outputQuad < 0 ||
          lineage.outputQuad >
              std::numeric_limits<int>::max() - faceOffset) {
        reject_merge_authority(
          index,   "InvalidTypedComponentAuthorityRemap");
        return finish_aggregate_rejection(merged, "component-aggregation");
      }
      lineage.outputQuad += faceOffset;
      if (lineage.sourcePatch >= 0) {
        localMaximumPatch = std::max(localMaximumPatch, lineage.sourcePatch);
        if (lineage.sourcePatch >
            std::numeric_limits<int>::max() - patchOffset) {
          reject_merge_authority(
          index,     "InvalidTypedComponentAuthorityRemap");
          return finish_aggregate_rejection(merged, "component-aggregation");
        }
        lineage.sourcePatch += patchOffset;
      }
      remappedOutputQuadLineage.push_back(std::move(lineage));
    }

    std::vector<geometry::PureQuadMesh> remappedCompletedPatches;
    remappedCompletedPatches.reserve(
        componentProducts.completedPatches.size());
    for (geometry::PureQuadMesh patch :
         componentProducts.completedPatches) {
      if (patch.sourcePatch >= 0) {
        localMaximumPatch = std::max(localMaximumPatch, patch.sourcePatch);
        if (patch.sourcePatch >
            std::numeric_limits<int>::max() - patchOffset) {
          reject_merge_authority(
          index,     "InvalidTypedComponentAuthorityRemap");
          return finish_aggregate_rejection(merged, "component-aggregation");
        }
        patch.sourcePatch += patchOffset;
      }
      if (patch.vertexProvenance.size() != patch.vertexLineage.size()) {
        reject_merge_authority(
          index,   "InvalidTypedComponentAuthorityRemap");
        return finish_aggregate_rejection(merged, "component-aggregation");
      }
      for (geometry::PureQuadVertexLineage &lineage : patch.vertexLineage) {
        if (lineage.sourcePatch >= 0) {
          localMaximumPatch = std::max(localMaximumPatch, lineage.sourcePatch);
          if (lineage.sourcePatch >
              std::numeric_limits<int>::max() - patchOffset) {
            reject_merge_authority(index,
                                   "InvalidTypedComponentAuthorityRemap");
            return finish_aggregate_rejection(merged, "component-aggregation");
          }
          lineage.sourcePatch += patchOffset;
        }
        if (lineage.featureInterval.railId.has_value()) {
          const auto railId =
              remap_rail_id(lineage.featureInterval.railId.value());
          if (!railId) {
            reject_merge_authority(
                index, "InvalidTypedComponentAuthorityRemap");
            return finish_aggregate_rejection(merged, "component-aggregation");
          }
          lineage.featureInterval.railId = railId.value();
        }
        if (lineage.featureInterval.curveId >= 0) {
          if (lineage.featureInterval.curveId >
              std::numeric_limits<int>::max() - curveOffset) {
            reject_merge_authority(
          index,       "InvalidTypedComponentAuthorityRemap");
            return finish_aggregate_rejection(merged, "component-aggregation");
          }
          lineage.featureInterval.curveId += curveOffset;
        }
        if (!remap_quotient_lineage_authority(lineage)) {
          reject_merge_authority(
          index,     "InvalidTypedComponentAuthorityRemap");
          return finish_aggregate_rejection(merged, "component-aggregation");
        }
      }
      for (std::size_t vertex = 0; vertex < patch.vertexLineage.size();
           ++vertex) {
        patch.vertexProvenance[vertex] = patch.vertexLineage[vertex].sourcePoint;
      }
      for (geometry::PureQuadFaceLineage &lineage : patch.quadLineage) {
        if (lineage.sourcePatch >= 0) {
          localMaximumPatch = std::max(localMaximumPatch, lineage.sourcePatch);
          if (lineage.sourcePatch >
              std::numeric_limits<int>::max() - patchOffset) {
            reject_merge_authority(
          index,       "InvalidTypedComponentAuthorityRemap");
            return finish_aggregate_rejection(merged, "component-aggregation");
          }
          lineage.sourcePatch += patchOffset;
        }
      }
      remappedCompletedPatches.push_back(std::move(patch));
    }

    // Publish component geometry and semantic products only after every typed
    // lineage remap above has succeeded. A malformed component therefore cannot
    // leave a partially merged mesh or completion product behind.
    append_matrix_rows(staged.vertices, componentProduct.vertices);
    append_polygon_faces(staged.faces, staged.degrees, componentProduct.faces,
                         componentProduct.degrees, vertexOffset);
    staged.outputVertexProvenance.insert(
        staged.outputVertexProvenance.end(),
        std::make_move_iterator(remappedOutputVertexProvenance.begin()),
        std::make_move_iterator(remappedOutputVertexProvenance.end()));
    staged.outputVertexLineage.insert(
        staged.outputVertexLineage.end(),
        std::make_move_iterator(remappedOutputVertexLineage.begin()),
        std::make_move_iterator(remappedOutputVertexLineage.end()));
    staged.outputQuadLineage.insert(
        staged.outputQuadLineage.end(),
        std::make_move_iterator(remappedOutputQuadLineage.begin()),
        std::make_move_iterator(remappedOutputQuadLineage.end()));
    aggregateCompletedPatches.insert(
        aggregateCompletedPatches.end(),
        std::make_move_iterator(remappedCompletedPatches.begin()),
        std::make_move_iterator(remappedCompletedPatches.end()));

    for (const SurfaceCellContextProductDebug &product :
         componentResult.surfaceCellContext.debugProducts) {
      SurfaceCellContextProductDebug mergedProduct = product;
      mergedProduct.name = "component[" + std::to_string(index) + "]/" +
                           product.name;
      staged.surfaceCellContext.debugProducts.push_back(
          std::move(mergedProduct));
    }

    const SurfaceCellOutputOrigin componentOrigin =
        componentResult.diagnostics.surfaceCellOutputOrigin;
    allCompletedSurfaceCells =
        allCompletedSurfaceCells &&
        (componentOrigin == SurfaceCellOutputOrigin::CompletedSurfaceCells ||
         componentOrigin == SurfaceCellOutputOrigin::SourceGridRecovery);
    const bool componentUsedSourceGridRecovery =
        componentProducts.sourceGridRecoveryUsed;
    anyComponentUsedSourceGridRecovery =
        anyComponentUsedSourceGridRecovery || componentUsedSourceGridRecovery;
    allComponentsUsedSourceGridRecovery =
        allComponentsUsedSourceGridRecovery &&
        componentUsedSourceGridRecovery;
    if (componentUsedSourceGridRecovery) {
      const bool componentRecoveryTargetAvailable =
          componentProducts.hasSourceGridRecoveryTargetSize &&
          componentProducts.sourceGridRecoveryTargetSize.size() ==
              component.vertices.rows();
      allRecoveryTargetsAvailable =
          allRecoveryTargetsAvailable && componentRecoveryTargetAvailable;
      anyRecoveryTargetRelaxed =
          anyRecoveryTargetRelaxed ||
          componentProducts.sourceGridRecoveryTargetSizeRelaxed;
      maximumRecoveryTargetRelaxationRatio = std::max(
          maximumRecoveryTargetRelaxationRatio,
          componentProducts.sourceGridRecoveryTargetSizeMaxRelaxationRatio);
      if (componentRecoveryTargetAvailable) {
        for (std::size_t localVertex = 0;
             localVertex < component.originalVertices.size(); ++localVertex) {
          const int originalVertex = component.originalVertices[localVertex];
          if (originalVertex < 0 || originalVertex >= vertices.rows()) {
            allRecoveryTargetsAvailable = false;
            continue;
          }
          const double target = componentProducts.sourceGridRecoveryTargetSize(
                                        static_cast<Eigen::Index>(localVertex));
          const std::size_t originalIndex =
              static_cast<std::size_t>(originalVertex);
          if (recoveryTargetAssigned[originalIndex] != 0U &&
              std::abs(mergedRecoveryTargetSize(originalVertex) - target) >
                  1.0e-12 *
                      std::max({1.0,
                                std::abs(mergedRecoveryTargetSize(originalVertex)),
                                std::abs(target)})) {
            allRecoveryTargetsAvailable = false;
            continue;
          }
          mergedRecoveryTargetSize(originalVertex) = target;
          recoveryTargetAssigned[originalIndex] = 1U;
        }
      }
    } else {
      allRecoveryTargetsAvailable = false;
    }

    allHaveOptimizationResult =
        allHaveOptimizationResult &&
        componentProducts.optimizationResult.has_value();
    if (componentProducts.optimizationResult.has_value()) {
      const geometry::SurfaceOptimizationResult &componentOptimization =
          componentProducts.optimizationResult.value();
      hash_combine_u64(aggregateOptimizationResult.topologyHash,
                       componentOptimization.topologyHash);
      accumulate_surface_optimization_result(
          aggregateOptimizationResult, componentOptimization,
          firstOptimizationResult);
      firstOptimizationResult = false;
    }

    allHaveValidationResult =
        allHaveValidationResult &&
        componentProducts.validationResult.has_value();
    if (componentProducts.validationResult.has_value()) {
      accumulate_surface_validation_report(
          aggregateValidationResult,
          componentProducts.validationResult.value(),
          firstValidationResult);
      firstValidationResult = false;
    }

    nextIsolationSheet = typedAuthorityDomain->nextIsolationSheet;
    patchOffset += localMaximumPatch + 1;
    railOffset += railIdRemap.size();
    curveOffset += localMaximumCurve + 1;
    nextTopologyRegion = typedAuthorityDomain->nextTopologyRegion;
    nextFieldChart = typedAuthorityDomain->nextFieldChart;
    frontEdgeOffset += localMaximumFrontEdge + 1;
    if (hasOccurrenceCell) {
      occurrenceCellOffset += localMaximumOccurrenceCell + 1U;
    }
    quotientClassOffset += quotientClassIdRemap.size();
  }

  std::vector<authority::SourceFaceTopologyKey> publishedRowTopology;
  std::vector<authority::SourceComponentId> publishedRowComponents;
  std::vector<authority::IsolationSheetId> publishedRowSheets;
  publishedRowTopology.reserve(globalRowTopology.size());
  publishedRowComponents.reserve(globalRowComponents.size());
  publishedRowSheets.reserve(globalRowSheets.size());
  for (std::size_t row = 0; row < globalRowTopology.size(); ++row) {
    if (!globalRowTopology[row].has_value() ||
        !globalRowComponents[row].has_value() ||
        !globalRowSheets[row].has_value()) {
      reject_merge_authority(components.size(),
                             "IncompleteGlobalSourceAuthority");
      return finish_aggregate_rejection(merged, "component-aggregation");
    }
    publishedRowTopology.push_back(globalRowTopology[row].value());
    publishedRowComponents.push_back(globalRowComponents[row].value());
    publishedRowSheets.push_back(globalRowSheets[row].value());
  }
  const auto globalSourceAuthority = geometry::SourceTopologyRegions::make(
      std::move(publishedRowTopology), publishedRowComponents,
      publishedRowSheets, std::move(globalRegions));
  if (!globalSourceAuthority.has_value() ||
      !globalSourceAuthority->matches_source_faces(
          faces, static_cast<std::size_t>(vertices.rows()))) {
    reject_merge_authority(components.size(),
                           "InvalidGlobalSourceAuthority");
    return finish_aggregate_rejection(merged, "component-aggregation");
  }

  if (globalValidationVertexCharts.size() !=
          static_cast<std::size_t>(staged.vertices.rows()) ||
      globalValidationOutputQuadSourceFaces.size() !=
          static_cast<std::size_t>(staged.faces.rows()) ||
      !globalValidationFeatureRailAuthorityProvided) {
    reject_merge_authority(components.size(),
                           "InvalidFinalValidationAuthorityRemap");
    return finish_aggregate_rejection(merged, "component-aggregation");
  }
  const AggregateIdentityRebuildResult aggregateIdentityRebuild =
      rebuild_aggregate_output_identity_caches(
          staged, aggregateCompletedPatches, faces,
          globalSourceAuthority.value(), &globalValidationHardFeatureEdges);
  staged.diagnostics.surfaceCellAggregateIdentityBoundaryCacheRebuildCount =
      aggregateIdentityRebuild.boundaryCacheRebuildCount;
  if (!aggregateIdentityRebuild.success()) {
    reject_merge_authority(
        components.size(),
        aggregateIdentityRebuild.failure != nullptr
            ? aggregateIdentityRebuild.failure
            : "AggregateIdentityUnknownFailure");
    merged.diagnostics.surfaceCellAggregateIdentityBoundaryCacheRebuildCount =
        aggregateIdentityRebuild.boundaryCacheRebuildCount;
    merged.diagnostics.surfaceCellFirstInvalidProducerCell =
        aggregateIdentityRebuild.patch;
    merged.diagnostics.surfaceCellFirstInvalidProducerVertex =
        aggregateIdentityRebuild.vertex;
    merged.diagnostics.surfaceCellFirstInvalidProducerFace =
        aggregateIdentityRebuild.face;
    return finish_aggregate_rejection(merged, "component-aggregation");
  }
  staged.surfaceCellContext.productSnapshots.sourceTopologyRegions = globalSourceAuthority.value();
  staged.surfaceCellContext.productSnapshots.authoritativeRails = aggregateAuthoritativeRails;
  staged.surfaceCellContext.productSnapshots.completedPatches = aggregateCompletedPatches;

  validation::SourceAuthoritativeMeshValidatorOptions finalAuthorityOptions;
  finalAuthorityOptions.sourceVertices = &vertices;
  finalAuthorityOptions.sourceFaces = &faces;
  finalAuthorityOptions.sourceAuthority = &globalSourceAuthority.value();
  finalAuthorityOptions.vertexProvenance = &staged.outputVertexProvenance;
  finalAuthorityOptions.vertexChartAuthority =
      &globalValidationVertexCharts;
  finalAuthorityOptions.outputQuadSourceFaces =
      &globalValidationOutputQuadSourceFaces;
  finalAuthorityOptions.sourceHardFeatureEdges =
      globalValidationHardFeatureEdges;
  finalAuthorityOptions.authoritativeBoundaryEdges =
      globalValidationBoundaryEdges;
  finalAuthorityOptions.authoritativeBoundaryLoops =
      globalValidationBoundaryLoops;
  finalAuthorityOptions.authoritativeFeatureRails =
      globalValidationFeatureRails;
  finalAuthorityOptions.expectedFeatureRailCount =
      globalValidationExpectedFeatureRailCount;
  finalAuthorityOptions.requireBoundaryAuthority = true;
  finalAuthorityOptions.requireFeatureRailAuthority = true;
  finalAuthorityOptions.requireLocalSheetCompatibility = true;
  if (beforeFinalValidation != nullptr) {
    (*beforeFinalValidation)(finalAuthorityOptions);
  }
  const validation::SourceAuthoritativeMeshValidationResult
      finalAuthorityValidation =
          validation::validate_source_authoritative_surface_mesh(
              staged.vertices, staged.faces, finalAuthorityOptions);
  if (!finalAuthorityValidation.accepted) {
    reject_merge_authority(components.size(),
                           "FinalMergedSourceAuthorityValidationFailed");
    merged.diagnostics.surfaceCellFinalSourceAuthorityValidationIssues.clear();
    for (const validation::MeshValidationIssue &issue :
         finalAuthorityValidation.issues) {
      merged.diagnostics.surfaceCellFinalSourceAuthorityValidationIssues
          .emplace_back(validation::mesh_validation_failure_name(issue.code));
    }
    if (!finalAuthorityValidation.issues.empty()) {
      const validation::MeshValidationIssue *reportedIssue =
          &finalAuthorityValidation.issues.front();
      for (const validation::MeshValidationIssue &issue :
           finalAuthorityValidation.issues) {
        if (issue.code == validation::MeshValidationFailureCode::
                              MissingBoundaryAuthority ||
            issue.code == validation::MeshValidationFailureCode::
                              ChangedBoundaryLoop ||
            issue.code == validation::MeshValidationFailureCode::
                              MissingFeatureRail) {
          reportedIssue = &issue;
          break;
        }
      }
      merged.diagnostics.surfaceCellFirstInvalidProducerValidationIssue =
          std::string(
              validation::mesh_validation_failure_name(reportedIssue->code));
      merged.diagnostics.surfaceCellFirstInvalidProducerFace =
          reportedIssue->face;
      merged.diagnostics.surfaceCellFirstInvalidProducerVertex =
          reportedIssue->vertex;
      merged.diagnostics.surfaceCellFirstInvalidProducerEdgeFirst =
          reportedIssue->edgeFirst;
      merged.diagnostics.surfaceCellFirstInvalidProducerEdgeSecond =
          reportedIssue->edgeSecond;
    }
    return finish_aggregate_rejection(merged, "component-aggregation");
  }

  staged.surfaceCellContext.finalSourceAuthorityValidationResult =
      finalAuthorityValidation;
  staged.surfaceCellContext.hasFinalSourceAuthorityValidationResult = true;
  staged.surfaceCellContext.componentValidationReportsComplete =
      allCompletedSurfaceCells && allHaveValidationResult &&
      !firstValidationResult;

  staged.surfaceCellContext.productSnapshots.hasSourceSurfaceLabels =
      allHaveSourceLabels;
  staged.surfaceCellContext.productSnapshots.hasAuthoritativeRails =
      allHaveAuthoritativeRails;
  bool allReferencedRecoveryTargetsAssigned = true;
  for (std::size_t sourceVertex = 0;
       sourceVertex < sourceVertexReferenced.size(); ++sourceVertex) {
    if (sourceVertexReferenced[sourceVertex] != 0U &&
        recoveryTargetAssigned[sourceVertex] == 0U) {
      allReferencedRecoveryTargetsAssigned = false;
      break;
    }
  }
  staged.surfaceCellContext.productSnapshots.sourceGridRecoveryUsed =
      anyComponentUsedSourceGridRecovery;
  staged.surfaceCellContext.productSnapshots.sourceGridRecoveryTargetSizeRelaxed =
      anyRecoveryTargetRelaxed;
  staged.surfaceCellContext.productSnapshots
      .sourceGridRecoveryTargetSizeMaxRelaxationRatio =
      maximumRecoveryTargetRelaxationRatio;
  const bool hasAggregateRecoveryTarget =
      allCompletedSurfaceCells && allComponentsUsedSourceGridRecovery &&
      allRecoveryTargetsAvailable && allReferencedRecoveryTargetsAssigned;
  staged.surfaceCellContext.productSnapshots.hasSourceGridRecoveryTargetSize =
      hasAggregateRecoveryTarget;
  if (hasAggregateRecoveryTarget) {
    staged.surfaceCellContext.productSnapshots.sourceGridRecoveryTargetSize =
        std::move(mergedRecoveryTargetSize);
  } else {
    staged.surfaceCellContext.productSnapshots.sourceGridRecoveryTargetSize.resize(0);
  }
  staged.surfaceCellContext.completedVertices = staged.vertices;
  staged.surfaceCellContext.completedQuads =
      allCompletedSurfaceCells ? staged.faces : Eigen::MatrixXi{};
  staged.surfaceCellContext.completedProvenance =
      staged.outputVertexProvenance;
  staged.surfaceCellContext.completedVertexLineage =
      staged.outputVertexLineage;
  staged.surfaceCellContext.completedQuadLineage =
      staged.outputQuadLineage;
  staged.surfaceCellContext.hasCompletedPatches =
      allCompletedSurfaceCells && !aggregateCompletedPatches.empty();

  if (allCompletedSurfaceCells && allHaveOptimizationResult &&
      !firstOptimizationResult) {
    aggregateOptimizationResult.vertices = staged.vertices;
    aggregateOptimizationResult.quads = staged.faces;
    aggregateOptimizationResult.vertexProvenance =
        staged.outputVertexProvenance;
    staged.surfaceCellContext.productSnapshots.optimizationResult =
        std::move(aggregateOptimizationResult);
    staged.surfaceCellContext.productSnapshots.hasOptimizationResult = true;
  }
  if (allCompletedSurfaceCells && allHaveValidationResult &&
      !firstValidationResult) {
    aggregateValidationResult.strictValidationUsed =
        finalAuthorityValidation.strictValidationUsed;
    aggregateValidationResult.provenanceValidationUsed =
        finalAuthorityValidation.provenanceValidationUsed;
    aggregateValidationResult.sourceAuthoritativeValidationUsed =
        finalAuthorityValidation.sourceAuthorityUsed;
    aggregateValidationResult.spatialAccelerationUsed =
        finalAuthorityValidation.spatialAccelerationUsed;
    aggregateValidationResult.authoritativeBoundaryUsed =
        finalAuthorityValidation.boundaryAuthorityUsed;
    aggregateValidationResult.authoritativeFeatureRailsUsed =
        finalAuthorityValidation.featureRailAuthorityUsed;
    aggregateValidationResult.authoritativeFeatureRailsPassed =
        finalAuthorityValidation.featureRailsPassed;
    aggregateValidationResult.localSheetCompatibilityPassed =
        finalAuthorityValidation.localSheetCompatibilityPassed;
    aggregateValidationResult.orderedBoundaryCyclesPassed =
        finalAuthorityValidation.orderedBoundaryCyclesPassed;
    aggregateValidationResult.strictValidationIssues =
        finalAuthorityValidation.issues;
    aggregateValidationResult.accepted =
        aggregateValidationResult.accepted &&
        finalAuthorityValidation.accepted;
    staged.surfaceCellContext.productSnapshots.validationResult =
        std::move(aggregateValidationResult);
    staged.surfaceCellContext.productSnapshots.hasValidationResult = true;
  }

  staged.diagnostics.surfaceCellRemeshOccurred =
      allCompletedSurfaceCells;
  record_face_degree_histogram(staged);
  staged.diagnostics.componentMergeSeconds =
      remesh_elapsed_seconds(mergeStart);
  set_overall_pipeline_time(staged, pipelineStart);
  return std::move(staged).finish_produced(RemeshProductKind::Meshed, true);
}

} // namespace directional::pipeline

namespace directional::pipeline {

RemeshResult remesh_surface_cell_components_from_cross_field(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const fields::CrossFieldResult &authoritativeCrossField,
    const RemeshOptions &options) {
  const RequestDiagnosticSinkScope requestSink(options.diagnosticSink);
  return remesh_surface_cell_components_from_cross_field_aggregate_impl(
      vertices, faces, authoritativeCrossField, options, nullptr, nullptr,
      CrossFieldOrigin::CallerResult);
}

} // namespace directional::pipeline

namespace directional::pipeline::remesh_pipeline_detail {

RemeshResult remesh_surface_cell_components_from_cross_field_counterfactual(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const fields::CrossFieldResult &authoritativeCrossField,
    const RemeshOptions &options,
    const ComponentAggregationInputMutator &beforeAggregation) {
  const RequestDiagnosticSinkScope requestSink(options.diagnosticSink);
  return remesh_surface_cell_components_from_cross_field_aggregate_impl(
      vertices, faces, authoritativeCrossField, options, &beforeAggregation,
      nullptr, CrossFieldOrigin::CallerResult);
}

RemeshResult
remesh_surface_cell_components_from_cross_field_final_validation_counterfactual(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const fields::CrossFieldResult &authoritativeCrossField,
    const RemeshOptions &options,
    const FinalAggregateValidationAuthorityMutator &beforeFinalValidation) {
  const RequestDiagnosticSinkScope requestSink(options.diagnosticSink);
  return remesh_surface_cell_components_from_cross_field_aggregate_impl(
      vertices, faces, authoritativeCrossField, options, nullptr,
      &beforeFinalValidation, CrossFieldOrigin::CallerResult);
}

} // namespace directional::pipeline::remesh_pipeline_detail

namespace directional::pipeline {

RemeshResult remesh_components_from_raw_cross_field(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const Eigen::MatrixXd &rawCrossField, const RemeshOptions &options) {
  const RequestDiagnosticSinkScope requestSink(options.diagnosticSink);
  using Clock = RemeshPipelineClock;
  const auto pipelineStart = Clock::now();
  if (const auto refusal = nonfinite_input_refusal({&vertices, &rawCrossField})) {
    RemeshResult rejectedResult = RemeshResult::rejected(*refusal);
    set_overall_pipeline_time(rejectedResult, pipelineStart);
    return rejectedResult;
  }
  const auto splitStart = Clock::now();
  std::vector<geometry::FaceComponent> components =
      geometry::compact_face_components(vertices, faces, &rawCrossField);
  const double splitSeconds =
      static_cast<double>(std::chrono::duration_cast<std::chrono::microseconds>(Clock::now() -
                                                            splitStart)
          .count()) /
      1.0e6;

  if (components.size() <= 1U) {
    RemeshOptions sequentialOptions = options;
    sequentialOptions.parallelizeComponents = false;
    TriMesh meshWhole;
    meshWhole.set_mesh(vertices, faces);
    const fields::CrossFieldResult crossField =
        finalize_surface_cell_raw_cross_field(meshWhole, rawCrossField);
    RemeshResult result = remesh_surface_cells_from_cross_field_with_stage_products(
        meshWhole, crossField, sequentialOptions, nullptr, nullptr,
        CrossFieldOrigin::RawRays);
    set_overall_pipeline_time(result, pipelineStart);
    return result;
  }

  const ComponentFeatureOptionRemapPlan featureOptionRemap =
      make_component_feature_option_remap_plan(
          components, options.surfaceCells.featureMap.userHardEdges,
          options.surfaceCells.featureMap.userSoftEdges);
  if (featureOptionRemap.hardUnassigned > 0U) {
    RemeshResultBuilder rejected;
    rejected.diagnostics.remeshBackend = remesh_backend_name(options.backend);
    rejected.diagnostics.requestedBackend = remesh_backend_name(options.backend);
    rejected.diagnostics.executedBackend = remesh_backend_name(options.backend);
    rejected.diagnostics.surfaceCellFallbackPolicy =
        surface_cell_fallback_policy_name(options.surfaceCells.fallbackPolicy);
    rejected.diagnostics.componentSplitSeconds = splitSeconds;
    rejected.diagnostics.componentCount = components.size();
    publish_component_feature_option_remap_diagnostics(
        rejected.diagnostics, featureOptionRemap);
    rejected.diagnostics.terminalFailureCode =
        surface_cell_failure_code_name(SurfaceCellFailureCode::NotProductionReady);
    rejected.diagnostics.terminalFailureStage = "component-feature-remap";
    rejected.diagnostics.surfaceCellFirstInvalidProducerStage =
        "component-feature-remap";
    rejected.diagnostics.surfaceCellFirstInvalidProducerReason =
        "UnassignedUserHardFeatureEdge";
    rejected.diagnostics.surfaceCellFirstInvalidProducerEdgeFirst =
        featureOptionRemap.firstUnassignedHard.first;
    rejected.diagnostics.surfaceCellFirstInvalidProducerEdgeSecond =
        featureOptionRemap.firstUnassignedHard.second;
    set_overall_pipeline_time(rejected, pipelineStart);
    RemeshFailure failure;
    failure.kind = RemeshFailureKind::ComponentRejected;
    failure.surfaceCellFailure = SurfaceCellFailureCode::NotProductionReady;
    failure.stage = "component-feature-remap";
    failure.crossFieldAccepted = false;
    return std::move(rejected).finish_rejected(std::move(failure));
  }

  const unsigned int hardwareThreads =
      std::max(1U, std::thread::hardware_concurrency());
  const std::size_t requestedThreads =
      options.maxComponentThreads > 0
          ? static_cast<std::size_t>(options.maxComponentThreads)
          : static_cast<std::size_t>(hardwareThreads);
  const std::size_t workerCount =
      std::max<std::size_t>(1, std::min(requestedThreads, components.size()));
  const double absoluteTargetLength =
      derive_absolute_target_length(vertices, options);

  struct ComponentRun {
    RemeshResult result;
    bool threw = false;
    std::string error;
    double wallSeconds = 0.0;
  };

  auto runComponent = [&](const std::size_t componentIndex) {
    const RequestDiagnosticSinkScope workerRequestSink(options.diagnosticSink);
    const auto componentStart = Clock::now();
    ComponentRun run;
    try {
      const geometry::FaceComponent &component = components[componentIndex];
      TriMesh componentMesh;
      componentMesh.set_mesh(component.vertices, component.faces);
      RemeshOptions componentOptions = options;
      componentOptions.parallelizeComponents = false;
      componentOptions.progress = nullptr;
      componentOptions.mesherDataCallback = nullptr;
      componentOptions.absoluteTargetLength = absoluteTargetLength;
      apply_component_feature_option_remap(featureOptionRemap, componentIndex,
                                           componentOptions);
      const fields::CrossFieldResult crossField =
          finalize_surface_cell_raw_cross_field(componentMesh, component.rawField);
      run.result = remesh_surface_cells_from_cross_field_with_stage_products(
          componentMesh, crossField, componentOptions, nullptr, nullptr,
          CrossFieldOrigin::RawRays);
    } catch (const std::exception &exception) {
      run.threw = true;
      run.error = exception.what();
    } catch (...) {
      run.threw = true;
      run.error = "Unknown component remesh failure.";
    }
    run.wallSeconds =
        static_cast<double>(std::chrono::duration_cast<std::chrono::microseconds>(Clock::now() -
                                                              componentStart)
            .count()) /
        1.0e6;
    return run;
  };

  const auto parallelStart = Clock::now();
  std::vector<ComponentRun> runs(components.size());
  if (workerCount == 1U) {
    for (std::size_t index = 0; index < components.size(); ++index) {
      runs[index] = runComponent(index);
    }
  } else {
    std::vector<std::future<ComponentRun>> active;
    std::vector<std::size_t> activeIndices;
    for (std::size_t next = 0; next < components.size(); ++next) {
      activeIndices.push_back(next);
      active.push_back(
          std::async(std::launch::async, runComponent, next));
      if (active.size() == workerCount || next + 1 == components.size()) {
        for (std::size_t activeIndex = 0; activeIndex < active.size();
             ++activeIndex) {
          runs[activeIndices[activeIndex]] = active[activeIndex].get();
        }
        active.clear();
        activeIndices.clear();
      }
    }
  }
  const double parallelSeconds =
      static_cast<double>(std::chrono::duration_cast<std::chrono::microseconds>(Clock::now() -
                                                            parallelStart)
          .count()) /
      1.0e6;

  const auto mergeStart = Clock::now();
  RemeshResultBuilder merged;
  merged.diagnostics.remeshBackend = remesh_backend_name(options.backend);
  merged.diagnostics.requestedBackend = remesh_backend_name(options.backend);
  merged.diagnostics.executedBackend.clear();
  merged.diagnostics.surfaceCellFallbackPolicy =
      surface_cell_fallback_policy_name(options.surfaceCells.fallbackPolicy);
  merged.diagnostics.componentSplitSeconds = splitSeconds;
  merged.diagnostics.componentParallelWallSeconds = parallelSeconds;
  merged.diagnostics.componentCount = components.size();
  merged.diagnostics.componentThreadsRequested = requestedThreads;
  merged.diagnostics.componentThreadsUsed = workerCount;
  merged.diagnostics.componentPeakConcurrentTasks = workerCount;
  publish_component_feature_option_remap_diagnostics(
      merged.diagnostics, featureOptionRemap);
  bool allCrossFieldsAccepted = true;
  bool anyComponentRejected = false;

  for (std::size_t index = 0; index < components.size(); ++index) {
    const geometry::FaceComponent &component = components[index];
    directional::ComponentRemeshDiagnostics componentDiagnostics;
    componentDiagnostics.componentIndex = index;
    componentDiagnostics.minimumOriginalFace =
        static_cast<std::size_t>(component.minimum_original_face());
    componentDiagnostics.inputFaceCount = component.originalFaces.size();
    componentDiagnostics.success =
        !runs[index].threw && runs[index].result.is_produced();
    componentDiagnostics.wallSeconds = runs[index].wallSeconds;
    componentDiagnostics.integrationSeconds =
        runs[index].result.diagnostics.integrationTotalSeconds;
    componentDiagnostics.mesherSeconds =
        runs[index].result.diagnostics.mesherTotalSeconds;
    const RemeshProduct *componentProduct =
        componentDiagnostics.success ? &runs[index].result.product() : nullptr;
    componentDiagnostics.outputVertexCount =
        componentProduct == nullptr
            ? 0U
            : static_cast<std::size_t>(componentProduct->vertices.rows());
    componentDiagnostics.outputFaceCount =
        componentProduct == nullptr
            ? 0U
            : static_cast<std::size_t>(componentProduct->faces.rows());
    merged.diagnostics.components.push_back(componentDiagnostics);
    accumulate_component_diagnostics(
        merged.diagnostics, runs[index].result.diagnostics, index, index == 0U);

    if (!componentDiagnostics.success) {
      anyComponentRejected = true;
      allCrossFieldsAccepted =
          allCrossFieldsAccepted && runs[index].result.cross_field_accepted();
      merged.diagnostics.failedComponentIndex = index;
      merged.diagnostics.failedComponentMinimumOriginalFace =
          componentDiagnostics.minimumOriginalFace;
      break;
    }

    allCrossFieldsAccepted =
        allCrossFieldsAccepted && runs[index].result.cross_field_accepted();
    const int outputVertexOffset = static_cast<int>(merged.vertices.rows());
    append_matrix_rows(merged.vertices, componentProduct->vertices);
    append_matrix_rows(merged.faces, componentProduct->faces,
                       outputVertexOffset);
    append_vector(merged.degrees, componentProduct->degrees);

    const int cutVertexOffset = static_cast<int>(merged.cutVertices.rows());
    append_matrix_rows(merged.cutVertices, componentProduct->cutVertices);
    append_matrix_rows(merged.cutFaces, componentProduct->cutFaces,
                       cutVertexOffset);
    append_matrix_rows(merged.cutFunctions, componentProduct->cutFunctions);
    append_matrix_rows(merged.cutCornerFunctions,
                       componentProduct->cutCornerFunctions);
    append_matrix_rows(merged.rawCrossField, componentProduct->rawCrossField);
    append_vector(merged.crossFieldMatching,
                  componentProduct->crossFieldMatching);
    append_vector(merged.crossFieldEffort, componentProduct->crossFieldEffort);
    append_vector(merged.crossFieldSingularCycles,
                  componentProduct->crossFieldSingularCycles);
    append_vector(merged.crossFieldSingularIndices,
                  componentProduct->crossFieldSingularIndices);

  }

  merged.diagnostics.componentMergeSeconds =
      static_cast<double>(std::chrono::duration_cast<std::chrono::microseconds>(Clock::now() -
                                                            mergeStart)
          .count()) /
      1.0e6;
  clear_unavailable_surface_cell_counts(merged.diagnostics);
  set_overall_pipeline_time(merged, pipelineStart);
  if (anyComponentRejected) {
    RemeshFailure failure;
    failure.kind = RemeshFailureKind::ComponentRejected;
    failure.stage = "component-execution";
    failure.crossFieldAccepted = allCrossFieldsAccepted;
    return std::move(merged).finish_rejected(std::move(failure));
  }
  return std::move(merged).finish_produced(
      options.stopAfterIntegration ? RemeshProductKind::IntegrationOnly
                                   : RemeshProductKind::Meshed,
      allCrossFieldsAccepted);
}

} // namespace directional::pipeline

namespace directional::pipeline {

namespace {

bool surface_cells_route_requested(const RemeshOptions &options) {
  return options.backend == RemeshBackend::SurfaceCells ||
         options.surfaceCells.enabled;
}

// Exact first, bounded once (DESIGN "Exactness policy"). The exact path runs first. Only a
// refusal of that path (a typed rejection, or the input-mesh fallback it caused) runs `attempt`
// again with boundedNumericRetry set, which uses the binary64 producers. The retry's product
// passes the same final checks. If the retry is refused too, the original refusal is reported.
template <typename Attempt>
RemeshResult with_bounded_numeric_retry(const RemeshOptions &options, Attempt attempt) {
  if (!surface_cells_route_requested(options) ||
      options.surfaceCells.boundedNumericRetry) {
    return attempt(options);
  }
  RemeshResult exact = attempt(options);
  const bool exactRefused =
      exact.is_rejected() || exact.diagnostics.surfaceCellReturnedInputMeshFallback;
  if (!exactRefused) {
    exact.diagnostics.surfaceCellNumericPath = "Exact";
    return exact;
  }
  RemeshOptions retryOptions = options;
  retryOptions.surfaceCells.boundedNumericRetry = true;
  RemeshResult retried = attempt(retryOptions);
  if (retried.is_produced() && !retried.diagnostics.surfaceCellReturnedInputMeshFallback) {
    retried.diagnostics.surfaceCellNumericPath = "BoundedRetry";
    return retried;
  }
  exact.diagnostics.surfaceCellNumericPath = "ExactRefusedBoundedRetryRefused";
  return exact;
}

RemeshResult remesh_from_raw_cross_field_one_path(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const Eigen::MatrixXd &rawCrossField, const RemeshOptions &options) {
  const RequestDiagnosticSinkScope requestSink(options.diagnosticSink);
  const auto pipelineStart = RemeshPipelineClock::now();
  const bool surfaceCellsRequested =
      options.backend == RemeshBackend::SurfaceCells ||
      options.surfaceCells.enabled;

  if (const auto refusal = nonfinite_input_refusal({&vertices, &rawCrossField})) {
    RemeshResult rejectedResult = RemeshResult::rejected(*refusal);
    set_overall_pipeline_time(rejectedResult, pipelineStart);
    return rejectedResult;
  }

  std::optional<ConditionedSourceProduct> conditionedSource;
  const Eigen::MatrixXd *sourceVertices = &vertices;
  const Eigen::MatrixXi *sourceFaces = &faces;
  const Eigen::MatrixXd *sourceRawCrossField = &rawCrossField;
  if (surfaceCellsRequested) {
    RawSurfaceCellInput rawInput;
    rawInput.vertices = vertices;
    rawInput.faces = faces;
    rawInput.rawCrossField = rawCrossField;
    rawInput.decimalTextImportedToBinary64 = options.decimalTextImportedToBinary64;
    ConditioningResult conditioning = condition_surface_cell_input(
        rawInput, ConditioningPolicy::production_identity());
    if (const auto *rejected =
            std::get_if<geometry::Rejected<ConditioningFailure>>(&conditioning)) {
      RemeshFailure failure;
      failure.kind = RemeshFailureKind::SurfaceCellRejected;
      failure.surfaceCellFailure = SurfaceCellFailureCode::InputConditioningRejected;
      failure.stage = "input-conditioning/" +
                      conditioning_failure_code_name(rejected->failure.code);
      RemeshResult rejectedResult = RemeshResult::rejected(std::move(failure));
      set_overall_pipeline_time(rejectedResult, pipelineStart);
      return rejectedResult;
    }
    auto *produced =
        std::get_if<geometry::Produced<ConditionedSourceProduct>>(&conditioning);
    if (produced == nullptr) {
      throw std::logic_error(
          "InputConditioner returned no Produced/Rejected authority.");
    }
    conditionedSource = std::move(produced->product);
    sourceVertices = &conditionedSource->vertices;
    sourceFaces = &conditionedSource->faces;
    sourceRawCrossField = &conditionedSource->rawCrossField;
  }

  RemeshResult result;
  if (options.parallelizeComponents && surfaceCellsRequested) {
    TriMesh meshWhole;
    meshWhole.set_mesh(*sourceVertices, *sourceFaces);
    try {
      const fields::CrossFieldResult crossField =
          finalize_surface_cell_raw_cross_field(meshWhole, *sourceRawCrossField);
      result = remesh_surface_cell_components_from_cross_field_aggregate_impl(
          *sourceVertices, *sourceFaces, crossField, options, nullptr, nullptr,
          CrossFieldOrigin::RawRays);
    } catch (...) {
      RemeshOptions sequentialOptions = options;
      sequentialOptions.parallelizeComponents = false;
      result = remesh_from_raw_cross_field_impl(
          meshWhole, *sourceRawCrossField, sequentialOptions, nullptr);
    }
  } else if (options.parallelizeComponents) {
    result = remesh_components_from_raw_cross_field(
        vertices, faces, rawCrossField, options);
  } else {
    TriMesh meshWhole;
    meshWhole.set_mesh(*sourceVertices, *sourceFaces);
    result = remesh_from_raw_cross_field_impl(
        meshWhole, *sourceRawCrossField, options, nullptr);
  }
  set_overall_pipeline_time(result, pipelineStart);
  return result;
}

} // namespace

RemeshResult remesh_from_raw_cross_field(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const Eigen::MatrixXd &rawCrossField, const RemeshOptions &options) {
  return with_bounded_numeric_retry(
      options, [&](const RemeshOptions &attemptOptions) {
        return remesh_from_raw_cross_field_one_path(vertices, faces, rawCrossField,
                                                    attemptOptions);
      });
}

} // namespace directional::pipeline

namespace directional::pipeline {

namespace {

RemeshResult remesh_from_cross_field_result_with_stage(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const fields::CrossFieldResult &crossField, const RemeshOptions &options,
    const SurfaceCellFeatureRailStage *prebuiltStage,
    const CrossFieldOrigin origin) {
  const RequestDiagnosticSinkScope requestSink(options.diagnosticSink);
  const auto pipelineStart = RemeshPipelineClock::now();
  const bool surfaceCellsRequested =
      options.backend == RemeshBackend::SurfaceCells ||
      options.surfaceCells.enabled;
  if (!surfaceCellsRequested &&
      (crossField.degree != fields::kCrossFieldDegree ||
       crossField.rawField.rows() != faces.rows() ||
       crossField.rawField.cols() != 12)) {
    throw std::runtime_error(
        "CrossFieldResult must contain a #F-by-12 degree-4 raw field.");
  }

  if (const auto refusal = nonfinite_input_refusal(
          {&vertices, &crossField.rawField, &crossField.primaryDirections,
           &crossField.secondaryDirections})) {
    RemeshResult rejectedResult = RemeshResult::rejected(*refusal);
    set_overall_pipeline_time(rejectedResult, pipelineStart);
    return rejectedResult;
  }

  std::optional<ConditionedSourceProduct> conditionedSource;
  fields::CrossFieldResult conditionedCrossField = crossField;
  const Eigen::MatrixXd *sourceVertices = &vertices;
  const Eigen::MatrixXi *sourceFaces = &faces;
  if (surfaceCellsRequested) {
    RawSurfaceCellInput rawInput;
    rawInput.vertices = vertices;
    rawInput.faces = faces;
    rawInput.rawCrossField = crossField.rawField;
    rawInput.decimalTextImportedToBinary64 = options.decimalTextImportedToBinary64;
    ConditioningResult conditioning = condition_surface_cell_input(
        rawInput, ConditioningPolicy::production_identity());
    if (const auto *rejected =
            std::get_if<geometry::Rejected<ConditioningFailure>>(&conditioning)) {
      RemeshFailure failure;
      failure.kind = RemeshFailureKind::SurfaceCellRejected;
      failure.surfaceCellFailure = SurfaceCellFailureCode::InputConditioningRejected;
      failure.stage = "input-conditioning/" +
                      conditioning_failure_code_name(rejected->failure.code);
      RemeshResult rejectedResult = RemeshResult::rejected(std::move(failure));
      set_overall_pipeline_time(rejectedResult, pipelineStart);
      return rejectedResult;
    }
    auto *produced =
        std::get_if<geometry::Produced<ConditionedSourceProduct>>(&conditioning);
    if (produced == nullptr) {
      throw std::logic_error(
          "InputConditioner returned no Produced/Rejected authority.");
    }
    conditionedSource = std::move(produced->product);
    sourceVertices = &conditionedSource->vertices;
    sourceFaces = &conditionedSource->faces;
    conditionedCrossField.rawField = conditionedSource->rawCrossField;
  }

  RemeshResult result;
  if (surfaceCellsRequested && options.parallelizeComponents) {
    result = remesh_surface_cell_components_from_cross_field_aggregate_impl(
        *sourceVertices, *sourceFaces, conditionedCrossField, options, nullptr,
        nullptr, origin);
  } else if (surfaceCellsRequested) {
    TriMesh meshWhole;
    meshWhole.set_mesh(*sourceVertices, *sourceFaces);
    // The prebuilt stage describes the input mesh, so it is reused only when
    // conditioning returned that same mesh unchanged.
    const bool prebuiltDescribesSource =
        prebuiltStage != nullptr && *sourceVertices == vertices &&
        *sourceFaces == faces;
    result = remesh_surface_cells_from_cross_field_with_stage_products(
        meshWhole, conditionedCrossField, options, nullptr,
        prebuiltDescribesSource ? prebuiltStage : nullptr, origin);
  } else {
    result = remesh_from_raw_cross_field(vertices, faces, crossField.rawField,
                                         options);
  }

  const bool crossFieldWasAccepted = result.cross_field_accepted();
  if (result.is_produced() &&
      !result.diagnostics.surfaceCellUsedLegacyFallback &&
      crossFieldWasAccepted) {
    RemeshProduct &product = result.product();
    product.crossFieldMatching = conditionedCrossField.matching;
    product.crossFieldEffort = conditionedCrossField.effort;
    product.crossFieldSingularCycles = conditionedCrossField.singularCycles;
    product.crossFieldSingularIndices = conditionedCrossField.singularIndices;
  }
  if (surfaceCellsRequested && crossFieldWasAccepted) {
    fields::CrossFieldResult diagnosticCrossField = conditionedCrossField;
    normalize_surface_cell_cross_field_directions(diagnosticCrossField);
    // The traced field carries the representatives the strict route published. This copy is
    // taken from the caller's field, so it takes them from the traced one when it has them.
    const fields::CrossFieldResult &tracedCrossField =
        result.surfaceCellContext.productSnapshots.crossField;
    if (!diagnosticCrossField.exactFaceRepresentativesComputed &&
        tracedCrossField.exactFaceRepresentativesComputed &&
        static_cast<Eigen::Index>(tracedCrossField.exactFaceRepresentatives.size()) ==
            diagnosticCrossField.rawField.rows()) {
      diagnosticCrossField.exactFaceRepresentatives =
          tracedCrossField.exactFaceRepresentatives;
      diagnosticCrossField.exactFaceRepresentativesComputed = true;
    }
    result.surfaceCellContext.crossFieldHasMatching =
        diagnosticCrossField.matchingComputed;
    result.surfaceCellContext.crossFieldHasSingularities =
        diagnosticCrossField.singularitiesComputed;
    result.surfaceCellContext.productSnapshots.crossField =
        std::move(diagnosticCrossField);
    result.surfaceCellContext.productSnapshots.hasCrossField = true;
  }
  set_overall_pipeline_time(result, pipelineStart);
  return result;
}

} // namespace

RemeshResult
remesh_from_cross_field_result(const Eigen::MatrixXd &vertices,
                               const Eigen::MatrixXi &faces,
                               const fields::CrossFieldResult &crossField,
                               const RemeshOptions &options) {
  return remesh_from_cross_field_result_with_stage(
      vertices, faces, crossField, options, nullptr, CrossFieldOrigin::CallerResult);
}

} // namespace directional::pipeline

namespace directional::pipeline {

RemeshResult
remesh_from_cross_field(const Eigen::MatrixXd &vertices,
                        const Eigen::MatrixXi &faces,
                        const Eigen::MatrixXd &primaryDirections,
                        const Eigen::MatrixXd &secondaryDirections,
                        const RemeshOptions &options) {
  const RequestDiagnosticSinkScope requestSink(options.diagnosticSink);
  const auto pipelineStart = RemeshPipelineClock::now();
  if (const auto refusal = nonfinite_input_refusal({&vertices, &primaryDirections, &secondaryDirections})) {
    RemeshResult rejectedResult = RemeshResult::rejected(*refusal);
    set_overall_pipeline_time(rejectedResult, pipelineStart);
    return rejectedResult;
  }
  TriMesh meshWhole;
  meshWhole.set_mesh(vertices, faces);
  const Eigen::MatrixXd rawField =
      fields::make_raw_cross_field(meshWhole, primaryDirections,
                                   secondaryDirections,
                                   options.normalizeDirections);
  RemeshResult result =
      remesh_from_raw_cross_field(vertices, faces, rawField, options);
  set_overall_pipeline_time(result, pipelineStart);
  return result;
}

} // namespace directional::pipeline

namespace directional::pipeline {

RemeshResult
remesh_from_cross_field(const Eigen::MatrixXd &vertices,
                        const Eigen::MatrixXi &faces,
                        const Eigen::MatrixXd &primaryDirections,
                        const RemeshOptions &options) {
  const RequestDiagnosticSinkScope requestSink(options.diagnosticSink);
  const auto pipelineStart = RemeshPipelineClock::now();
  if (const auto refusal = nonfinite_input_refusal({&vertices, &primaryDirections})) {
    RemeshResult rejectedResult = RemeshResult::rejected(*refusal);
    set_overall_pipeline_time(rejectedResult, pipelineStart);
    return rejectedResult;
  }
  TriMesh meshWhole;
  meshWhole.set_mesh(vertices, faces);
  const Eigen::MatrixXd secondaryDirections = fields::orthogonal_complement(
      meshWhole, primaryDirections, options.normalizeDirections);
  const Eigen::MatrixXd rawField =
      fields::make_raw_cross_field(meshWhole, primaryDirections,
                                   secondaryDirections,
                                   options.normalizeDirections);
  RemeshResult result =
      remesh_from_raw_cross_field(vertices, faces, rawField, options);
  set_overall_pipeline_time(result, pipelineStart);
  return result;
}

} // namespace directional::pipeline

namespace directional::pipeline {

RemeshResult
remesh_from_mesh(const Eigen::MatrixXd &vertices,
                 const Eigen::MatrixXi &faces,
                 const RemeshOptions &options) {
  const RequestDiagnosticSinkScope requestSink(options.diagnosticSink);
  const auto pipelineStart = RemeshPipelineClock::now();
  if (const auto refusal = nonfinite_input_refusal({&vertices})) {
    RemeshResult rejectedResult = RemeshResult::rejected(*refusal);
    set_overall_pipeline_time(rejectedResult, pipelineStart);
    return rejectedResult;
  }
  TriMesh meshWhole;
  meshWhole.set_mesh(vertices, faces);
  const bool surfaceCellsRequested =
      options.backend == RemeshBackend::SurfaceCells ||
      options.surfaceCells.enabled;
  if (options.preconditionInputMesh && !surfaceCellsRequested) {
    const auto preconditionStart = std::chrono::high_resolution_clock::now();
    geometry::BoundedMeshPreconditionerOptions preconditionOptions;
    preconditionOptions.enabled = true;
    preconditionOptions.targetFaceRatio = options.preconditionTargetFaceRatio;
    preconditionOptions.maxFaceRatio = options.preconditionMaxFaceRatio;
    preconditionOptions.minFaceRatio = options.preconditionMinFaceRatio;
    preconditionOptions.sharpAngleDegrees =
        options.preconditionSharpAngleDegrees;
    preconditionOptions.featureMap = options.featureMap;
    const geometry::BoundedMeshPreconditionerResult preconditioned =
        geometry::BoundedMeshPreconditioner::precondition(
            meshWhole.V, meshWhole.F, preconditionOptions);
    const double preconditioningSeconds =
        static_cast<double>(std::chrono::duration_cast<std::chrono::microseconds>(
            std::chrono::high_resolution_clock::now() - preconditionStart)
            .count()) /
        1.0e6;
    bool appliedPreconditioning = false;
    try {
      meshWhole.set_mesh(preconditioned.vertices, preconditioned.faces);
      appliedPreconditioning = true;
    } catch (const std::exception &) {
      meshWhole.set_mesh(vertices, faces);
    }
    RemeshOptions preconditionedOptions = options;
    preconditionedOptions.preconditionInputMesh = false;

    report_progress(options.progress, 10, 110,
                    "Extracting source cross field");
    fields::CrossFieldOptions crossFieldOptions;
    crossFieldOptions.normalizeDirections = options.normalizeDirections;
    crossFieldOptions.computeMatching = true;
    const fields::CrossFieldResult crossField =
        fields::extract_cross_field(meshWhole, crossFieldOptions);
    RemeshResult result =
        remesh_from_raw_cross_field(meshWhole.V, meshWhole.F,
                                    crossField.rawField, preconditionedOptions);
    result.diagnostics.preconditioningSeconds = preconditioningSeconds;
    copy_adaptive_feature_diagnostics(result.diagnostics, preconditioned);
    result.diagnostics.preconditioningFlipsAccepted =
        appliedPreconditioning ? preconditioned.flipsAccepted : 0;
    result.diagnostics.preconditioningCollapsesAccepted =
        appliedPreconditioning ? preconditioned.collapsesAccepted : 0;
    result.diagnostics.preconditioningSplitsAccepted =
        appliedPreconditioning ? preconditioned.splitsAccepted : 0;
    result.diagnostics.preconditioningInputTriangleCount =
        preconditioned.inputTriangleCount;
    result.diagnostics.preconditioningOutputTriangleCount =
        appliedPreconditioning ? preconditioned.outputTriangleCount
                               : static_cast<std::size_t>(faces.rows());
    result.diagnostics.preconditioningMinAngleBefore =
        preconditioned.before.minTriangleAngleDegrees;
    result.diagnostics.preconditioningMinAngleAfter =
        appliedPreconditioning ? preconditioned.after.minTriangleAngleDegrees
                               : preconditioned.before.minTriangleAngleDegrees;
    result.diagnostics.preconditioningAspectRatioP95Before =
        preconditioned.before.aspectRatioP95;
    result.diagnostics.preconditioningAspectRatioP95After =
        appliedPreconditioning ? preconditioned.after.aspectRatioP95
                               : preconditioned.before.aspectRatioP95;
    result.diagnostics.preconditioningAspectRatioP99Before =
        preconditioned.before.aspectRatioP99;
    result.diagnostics.preconditioningAspectRatioP99After =
        appliedPreconditioning ? preconditioned.after.aspectRatioP99
                               : preconditioned.before.aspectRatioP99;
    result.diagnostics.preconditioningEdgeLengthCvBefore =
        preconditioned.before.edgeLengthCoefficientOfVariation;
    result.diagnostics.preconditioningEdgeLengthCvAfter =
        appliedPreconditioning
            ? preconditioned.after.edgeLengthCoefficientOfVariation
            : preconditioned.before.edgeLengthCoefficientOfVariation;
    set_overall_pipeline_time(result, pipelineStart);
    return result;
  }

  // The strict route's field is the exact chain, which needs the whole-mesh
  // rails, so the stage is built here once. The component path takes the field
  // from this same extraction but keeps building its feature map per component.
  std::optional<SurfaceCellFeatureRailStage> prebuiltStage;
  report_progress(options.progress, 10, 110, "Extracting source cross field");
  fields::CrossFieldResult crossField;
  if (surfaceCellsRequested) {
    if (!options.normalizeDirections) {
      RemeshResult rejected = reject_surface_cells_before_stages(
          meshWhole, options, SurfaceCellFailureCode::UnsupportedInput,
          "cross-field-exact", {});
      set_overall_pipeline_time(rejected, pipelineStart);
      return rejected;
    }
    prebuiltStage = build_surface_cell_feature_rail_stage(meshWhole, options);
    ExactSurfaceCellFieldOutcome exact =
        extract_exact_surface_cell_cross_field(meshWhole, *prebuiltStage);
    if (exact.refusal != SurfaceCellFailureCode::None) {
      RemeshResult rejected = reject_surface_cells_before_stages(
          meshWhole, options, exact.refusal, "cross-field-exact", exact.locus);
      set_overall_pipeline_time(rejected, pipelineStart);
      return rejected;
    }
    crossField = std::move(*exact.field);
  } else {
    fields::CrossFieldOptions crossFieldOptions;
    crossFieldOptions.normalizeDirections = options.normalizeDirections;
    crossFieldOptions.computeMatching = true;
    crossField = fields::extract_cross_field(meshWhole, crossFieldOptions);
  }

  RemeshOptions remeshOptions = options;
  remeshOptions.progress =
      [callback = options.progress](const std::size_t current,
                                    const std::size_t total,
                                    const std::string_view task) {
        const std::size_t safeTotal = std::max<std::size_t>(total, 1);
        const std::size_t safeCurrent =
            std::min(std::max<std::size_t>(current, 1), safeTotal);
        const std::size_t mapped =
            10 + safeCurrent * 100 / safeTotal;
        report_progress(callback, std::min<std::size_t>(mapped, 110), 110,
                        task);
      };
  RemeshResult result = remesh_from_cross_field_result_with_stage(
      meshWhole.V, meshWhole.F, crossField, remeshOptions,
      prebuiltStage ? &*prebuiltStage : nullptr,
      surfaceCellsRequested ? CrossFieldOrigin::ExactMeshChain
                            : CrossFieldOrigin::RawRays);
  set_overall_pipeline_time(result, pipelineStart);
  return result;
}

} // namespace directional::pipeline
