#include <cstddef>
#include <cstdlib>
#include <iostream>
// This file is part of Directional, a library for directional field processing.
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#include <directional/geometry/GlobalTopologyPlan.h>

#include "SourceFaceComponentPartition.h"
#include "CertifiedSourceFaceOwnerConsistency.h"
#include "EmbeddedGraphTopology.h"
#include "ArcFaceVisits.h"
#include "RegionCornerOwnership.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <queue>
#include <set>
#include <string>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>
#include <variant>

namespace directional::geometry::global_topology_plan_detail {
namespace {

constexpr std::uint64_t kFnvOffset = 1469598103934665603ULL;
constexpr std::uint64_t kFnvPrime = 1099511628211ULL;
constexpr std::size_t kFragmentFailureEvidenceLimit = 8U;
constexpr std::size_t kFragmentFaceEvidenceLimit = 4096U;
constexpr std::size_t kFragmentOwnerCensusEvidenceLimit = 64U;
constexpr std::size_t kUncutComponentSeedEvidenceLimit = 64U;

void hash_consume(std::uint64_t &hash, const std::uint64_t value) noexcept {
  hash ^= value;
  hash *= kFnvPrime;
}

template <typename Id>
void hash_id(std::uint64_t &hash, const Id id) noexcept {
  hash_consume(hash, static_cast<std::uint64_t>(Id::domain()));
  hash_consume(hash, id.index());
}

void hash_edge(std::uint64_t &hash,
               const authority::SourceEdgeTopologyKey &edge) noexcept {
  hash_id(hash, edge.first());
  hash_id(hash, edge.second());
}

void hash_face(std::uint64_t &hash,
               const authority::SourceFaceTopologyKey &face) noexcept {
  for (const authority::SourceVertexId vertex : face.vertices()) {
    hash_id(hash, vertex);
  }
}

void hash_exact(std::uint64_t &hash,
                const authority::FieldExactRational &value) noexcept {
  const auto consume_string = [&](const std::string &text) {
    hash_consume(hash, static_cast<std::uint64_t>(text.size()));
    for (const unsigned char byte : text) hash_consume(hash, byte);
  };
  consume_string(value.exact_numerator().to_string());
  consume_string(value.exact_denominator().to_string());
}

void hash_source_support(std::uint64_t &hash,
                         const authority::SourceSupport &support) noexcept {
  hash_consume(hash, static_cast<std::uint64_t>(support.index()));
  if (const auto *vertex =
          std::get_if<authority::SourceVertexSupport>(&support)) {
    hash_id(hash, vertex->vertex);
  } else if (const auto *edge =
                 std::get_if<authority::SourceEdgeSupport>(&support)) {
    hash_edge(hash, edge->edge);
  } else {
    hash_face(hash,
              std::get<authority::SourceFaceInteriorSupport>(support).face);
  }
}

void hash_exact_source_point(
    std::uint64_t &hash, const authority::ExactSourcePoint &point) noexcept {
  hash_consume(hash, static_cast<std::uint64_t>(point.index()));
  if (const auto *vertex = std::get_if<authority::SourceVertexId>(&point)) {
    hash_id(hash, *vertex);
  } else if (const auto *edge =
                 std::get_if<authority::ExactSourceEdgePoint>(&point)) {
    hash_edge(hash, edge->edge);
    hash_exact(hash, edge->parameter);
  } else {
    const auto &face = std::get<authority::ExactSourceFacePoint>(point);
    hash_face(hash, face.face);
    for (const auto &coordinate : face.barycentric) {
      hash_exact(hash, coordinate);
    }
  }
}

void hash_exact_source_path(
    std::uint64_t &hash, const authority::ExactSourcePath &path) noexcept {
  hash_consume(hash, static_cast<std::uint64_t>(path.size()));
  for (const auto &piece : path) {
    hash_source_support(hash, piece.carrier);
    hash_exact_source_point(hash, piece.first);
    hash_exact_source_point(hash, piece.second);
  }
}

template <typename Id>
Id make_id(const std::size_t index, const std::size_t extent) {
  return Id::from_index(static_cast<std::int64_t>(index), extent).value();
}

GlobalTopologyPlanError error(const GlobalTopologyPlanErrorCode code,
                              const unsigned int claudeLine = __builtin_LINE()) {
  GlobalTopologyPlanError result;
  result.code = code;
  if (std::getenv("CLAUDE_ERRSITE") != nullptr) {
    std::cerr << "CLAUDE_ERRSITE file=GlobalTopologyPlan line=" << claudeLine
              << " code=" << static_cast<int>(code) << '\n';
  }
  return result;
}

GlobalTopologyPlanError rotation_error(
    const RotationSystemInconsistencyReason reason) {
  if (std::getenv("CLAUDE_ERRSITE") != nullptr) {
    std::cerr << "CLAUDE_ERRSITE rotation reason="
              << static_cast<int>(reason) << '\n';
  }
  GlobalTopologyPlanError result =
      error(GlobalTopologyPlanErrorCode::RotationSystemInconsistent);
  result.rotationSystemInconsistencyReason = reason;
  return result;
}

using FragmentExactPoint = std::array<authority::FieldExactRational, 3>;

struct FragmentLocalTraceChord {
  TraceCutFaceFragmentIncidenceDiagnostic incidence;
  std::optional<FragmentExactPoint> first;
  std::optional<FragmentExactPoint> second;
};

struct FragmentLocalArrangement {
  std::optional<std::size_t> fragmentCount;
  bool chordsCrossInside = false;
  bool evaluated = true;
};

[[nodiscard]] std::optional<FragmentExactPoint> boundary_point_barycentric(
    const embedded_graph_topology_detail::SourceFaceRecord &face,
    const authority::FieldBoundaryPoint &point) {
  std::optional<std::size_t> firstCorner;
  std::optional<std::size_t> secondCorner;
  for (std::size_t corner = 0U; corner < face.vertices.size(); ++corner) {
    if (face.vertices[corner] == point.edge.first()) firstCorner = corner;
    if (face.vertices[corner] == point.edge.second()) secondCorner = corner;
  }
  if (!firstCorner.has_value() || !secondCorner.has_value() ||
      !point.parameter.in_unit_interval()) {
    return std::nullopt;
  }
  const auto zero = authority::FieldExactRational::from_integer(0);
  const auto one = authority::FieldExactRational::from_integer(1);
  FragmentExactPoint result{zero, zero, zero};
  result[*firstCorner] = one - point.parameter.value;
  result[*secondCorner] = point.parameter.value;
  return result;
}

[[nodiscard]] std::optional<FragmentExactPoint> source_vertex_barycentric(
    const embedded_graph_topology_detail::SourceFaceRecord &face,
    const authority::SourceVertexId vertex) {
  const auto zero = authority::FieldExactRational::from_integer(0);
  const auto one = authority::FieldExactRational::from_integer(1);
  FragmentExactPoint result{zero, zero, zero};
  for (std::size_t corner = 0U; corner < face.vertices.size(); ++corner) {
    if (face.vertices[corner] == vertex) {
      result[corner] = one;
      return result;
    }
  }
  return std::nullopt;
}

[[nodiscard]] std::optional<FragmentExactPoint> trace_segment_exit_barycentric(
    const embedded_graph_topology_detail::SourceFaceRecord &face,
    const FieldAlignedCandidateTrace &trace, const std::size_t segmentIndex) {
  if (segmentIndex >= trace.segments.size()) return std::nullopt;
  const auto &segment = trace.segments[segmentIndex];
  if (segment.edgeTransitExit.has_value()) {
    return boundary_point_barycentric(face, *segment.edgeTransitExit);
  }
  if (segmentIndex + 1U < trace.segments.size()) {
    const auto support = trace.segments[segmentIndex + 1U].entryPoint.source_support();
    if (support.has_value()) {
      if (const auto *vertex =
              std::get_if<authority::SourceVertexSupport>(&*support)) {
        if (const auto point = source_vertex_barycentric(face, vertex->vertex);
            point.has_value()) {
          return point;
        }
      }
    }
  }
  if (trace.terminalContact.has_value() &&
      trace.terminalContact->sourceFace == segment.sourceFace) {
    return trace.terminalContact->barycentric;
  }
  if (trace.terminalPoint.has_value()) {
    return boundary_point_barycentric(face, *trace.terminalPoint);
  }
  return std::nullopt;
}

[[nodiscard]] bool point_strictly_inside_face(
    const FragmentExactPoint &point) {
  const auto zero = authority::FieldExactRational::from_integer(0);
  return point[0] > zero && point[1] > zero && point[2] > zero;
}

[[nodiscard]] FragmentLocalArrangement local_fragment_arrangement(
    const std::vector<FragmentLocalTraceChord> &chords) {
  using ContactKind =
      surface_cell_tracing_detail::FieldAlignedSegmentContactKind;
  FragmentLocalArrangement result;
  std::size_t fragmentCount = 1U;

  // Insert each exact boundary-to-boundary chord into the local triangle.
  // A new chord creates one region plus one for every distinct pre-existing
  // interior crossing it traverses. Collinear/unevaluated contacts make only
  // this observational census unavailable; they never alter product control.
  for (std::size_t chordIndex = 0U; chordIndex < chords.size(); ++chordIndex) {
    const auto &chord = chords[chordIndex];
    if (!chord.first.has_value() || !chord.second.has_value() ||
        *chord.first == *chord.second) {
      result.evaluated = false;
      return result;
    }
    std::set<FragmentExactPoint> interiorCrossings;
    for (std::size_t prior = 0U; prior < chordIndex; ++prior) {
      if (!chords[prior].first.has_value() ||
          !chords[prior].second.has_value()) {
        result.evaluated = false;
        return result;
      }
      const auto contact =
          surface_cell_tracing_detail::classify_field_aligned_barycentric_contact(
              *chord.first, *chord.second, *chords[prior].first,
              *chords[prior].second);
      if (contact.kind == ContactKind::CollinearOverlap ||
          contact.kind == ContactKind::Unevaluated) {
        result.evaluated = false;
        return result;
      }
      if (contact.kind == ContactKind::ProperCrossing &&
          contact.barycentric.has_value() &&
          point_strictly_inside_face(*contact.barycentric)) {
        interiorCrossings.insert(*contact.barycentric);
        result.chordsCrossInside = true;
      }
    }
    fragmentCount += 1U + interiorCrossings.size();
  }
  result.fragmentCount = fragmentCount;
  return result;
}

[[nodiscard]] bool is_terminal_slit(
    const FieldAlignedCandidateTrace &trace,
    const std::size_t segmentIndex) noexcept {
  return !trace.terminalBarrier.has_value() &&
         segmentIndex + 1U == trace.segments.size();
}

[[nodiscard]] std::optional<authority::SourceSupport> trace_segment_exit_support(
    const FieldAlignedCandidateTrace &trace, const std::size_t segmentIndex) {
  if (segmentIndex >= trace.segments.size()) return std::nullopt;
  const auto &segment = trace.segments[segmentIndex];
  if (segment.edgeTransitExit.has_value()) {
    return segment.edgeTransitExit->source_support();
  }
  if (segmentIndex + 1U == trace.segments.size() &&
      trace.terminalPoint.has_value()) {
    return trace.terminalPoint->source_support();
  }
  return std::nullopt;
}

struct CarrierlessCornerBinding {
  std::size_t sourceCorner = 0U;
  authority::SourceVertexId boundCorner;
  TraceCornerBindingProvenance provenance =
      TraceCornerBindingProvenance::SegmentEntrySupport;
};

[[nodiscard]] std::optional<CarrierlessCornerBinding>
resolve_carrierless_corner_binding(
    const embedded_graph_topology_detail::SourceFaceRecord &face,
    const FieldAlignedCandidateTrace &trace,
    const std::size_t segmentIndex,
    const FieldAlignedCandidateTraceSegment &segment) {
  const auto entrySupport = segment.entryPoint.source_support();
  if (!entrySupport.has_value()) return std::nullopt;
  const auto *entryVertex =
      std::get_if<authority::SourceVertexSupport>(&*entrySupport);
  if (entryVertex == nullptr) return std::nullopt;

  const bool firstSegment = segmentIndex == 0U;
  if (firstSegment && entryVertex->vertex != trace.sourceVertex) {
    return std::nullopt;
  }

  std::optional<std::size_t> sourceCorner;
  for (std::size_t corner = 0U; corner < face.vertices.size(); ++corner) {
    if (face.vertices[corner] == entryVertex->vertex) {
      sourceCorner = corner;
      break;
    }
  }
  if (!sourceCorner.has_value()) return std::nullopt;

  return CarrierlessCornerBinding{
      *sourceCorner, entryVertex->vertex,
      firstSegment ? TraceCornerBindingProvenance::TraceOrigin
                   : TraceCornerBindingProvenance::SegmentEntrySupport};
}

// CLAUDE_FIX_P prototype (scratch only). A carrierless segment that leaves its
// source corner along an incident edge and stops strictly inside that edge runs
// along a side of its face. The arc-face visit classifier already records such
// a visit as edge-only with the face-side orbit; an edge-only visit cuts no
// interior and adds no fragment count, so no chord evidence is needed for it.
[[nodiscard]] bool claude_fix_port_enabled() {
  const char *value = std::getenv("CLAUDE_FIX_P");
  return value != nullptr && value[0] == '1' && value[1] == '\0';
}

// Exit point of a segment for the port admission. A port slide that leaves an
// incident edge at an interior point usually has no edgeTransitExit; the next
// segment then enters the outgoing carrier at that point.
[[nodiscard]] std::optional<FragmentExactPoint> claude_port_exit_barycentric(
    const embedded_graph_topology_detail::SourceFaceRecord &face,
    const FieldAlignedCandidateTrace &trace, const std::size_t segmentIndex) {
  const auto &segment = trace.segments[segmentIndex];
  if (!segment.edgeTransitExit.has_value() &&
      segmentIndex + 1U < trace.segments.size() &&
      trace.segments[segmentIndex + 1U].entryPoint.edge == segment.outgoingCarrier) {
    return boundary_point_barycentric(face, trace.segments[segmentIndex + 1U].entryPoint);
  }
  return trace_segment_exit_barycentric(face, trace, segmentIndex);
}

[[nodiscard]] bool claude_port_incident_exit_admitted(
    const embedded_graph_topology_detail::SourceFaceRecord &face,
    const FieldAlignedCandidateTrace &trace, const std::size_t segmentIndex,
    const std::size_t firstSegment,
    const std::vector<detail::ArcFaceVisit> &visits,
    const std::optional<CarrierlessCornerBinding> &binding,
    const std::optional<std::size_t> &outgoing) {
  if (!claude_fix_port_enabled() || !binding.has_value() ||
      !outgoing.has_value()) {
    return false;
  }
  const std::size_t corner = binding->sourceCorner;
  if (*outgoing != corner && *outgoing != (corner + 2U) % 3U) return false;
  const std::size_t visit = segmentIndex - firstSegment;
  const bool edgeOnly = visit < visits.size() && !visits[visit].cut.has_value() &&
                        visits[visit].edgeSideOrbit.has_value();
  const auto exitPoint = claude_port_exit_barycentric(face, trace, segmentIndex);
  const std::size_t third = (*outgoing + 2U) % 3U;
  // Edge o joins corners o and o+1, and the binding corner is one of them. The
  // other one is the far end of a run from the binding corner along the edge.
  const std::size_t farCorner =
      corner == *outgoing ? (*outgoing + 1U) % 3U : *outgoing;
  const bool onEdge =
      edgeOnly && exitPoint.has_value() && (*exitPoint)[third].is_zero();
  bool admitted = false;
  if (onEdge) {
    const auto &weights = *exitPoint;
    // An interior stop: strictly between the binding corner and the far end.
    const bool stopInside =
        !weights[corner].is_zero() && !weights[farCorner].is_zero();
    // A run to the far end, continued by a segment that enters at that vertex.
    bool arrivalContinued = false;
    if (!stopInside && weights[corner].is_zero() &&
        !weights[farCorner].is_zero() &&
        segmentIndex + 1U < trace.segments.size()) {
      const auto nextSupport =
          trace.segments[segmentIndex + 1U].entryPoint.source_support();
      const auto *nextVertex =
          nextSupport.has_value()
              ? std::get_if<authority::SourceVertexSupport>(&*nextSupport)
              : nullptr;
      arrivalContinued = nextVertex != nullptr &&
                         nextVertex->vertex == face.vertices[farCorner];
    }
    admitted = stopInside || arrivalContinued;
  }
  if (std::getenv("CLAUDE_REASON_SITE") != nullptr) {
    std::cerr << "CLAUDE_PORT_INCIDENT trace=" << trace.id.index()
              << " segment=" << segmentIndex << " corner=" << corner
              << " outgoingLocal=" << *outgoing << " edgeOnly=" << edgeOnly
              << " exitKnown=" << exitPoint.has_value();
    if (exitPoint.has_value()) {
      std::cerr << " exitZeroMask="
                << (*exitPoint)[0].is_zero() << (*exitPoint)[1].is_zero()
                << (*exitPoint)[2].is_zero();
    }
    std::cerr << " admitted=" << admitted << '\n';
  }
  return admitted;
}

void annotate_trace_segment_incidence(
    GlobalTopologyPlanError &failure, const GlobalTopologyArc &arc,
    const FieldAlignedCandidateTrace &trace, const std::size_t segmentIndex,
    const FieldAlignedCandidateTraceSegment &segment,
    const std::optional<CarrierlessCornerBinding> &binding = std::nullopt) {
  // Segment indices always traverse the candidate trace in its forward
  // direction, independently of which face-walk side owns a resulting orbit.
  failure.arc = arc.id;
  failure.trace = trace.id;
  failure.singularity = trace.singularity;
  failure.sourceVertex = trace.sourceVertex;
  failure.traceSourcePort = trace.port;
  failure.traceSegmentOrientation = authority::Orientation::Forward;
  failure.traceFirstSegment = arc.firstSegment;
  failure.traceOnePastLastSegment = arc.onePastLastSegment;
  failure.traceSegmentIndex = segmentIndex;
  failure.traceSegmentIsFirst = segmentIndex == 0U;
  failure.traceIncomingCarrier = segment.incomingCarrier;
  failure.traceOutgoingCarrier = segment.outgoingCarrier;
  failure.traceEntrySupport = segment.entryPoint.source_support();
  failure.traceExitSupport = trace_segment_exit_support(trace, segmentIndex);
  if (binding.has_value()) {
    failure.traceBoundCorner = binding->boundCorner;
    failure.traceBoundCornerProvenance = binding->provenance;
  }
}

// Actual embedded-graph arc/rotation/orbit construction is owned by
// EmbeddedGraphTopology.cpp and consumed here as the single pre-region authority.
using namespace embedded_graph_topology_detail;
std::optional<std::size_t> region_orbit(
    const GlobalTopologyRegion &region, const FaceWalkResult &walk) {
  std::optional<std::size_t> result;
  for (std::size_t orbit = 0U; orbit < walk.orbits.size(); ++orbit) {
    if (walk.orbits[orbit] != region.boundary) continue;
    if (result.has_value()) return std::nullopt;
    result = orbit;
  }
  return result;
}

std::vector<std::size_t> mandatory_arc_indices(
    const std::vector<GlobalTopologyArc> &arcs,
    const authority::NetworkEdgeId edge) {
  std::vector<std::size_t> result;
  for (std::size_t index = 0U; index < arcs.size(); ++index) {
    if (arcs[index].kind == GlobalTopologyArcKind::Mandatory &&
        arcs[index].mandatoryEdge == edge) {
      result.push_back(index);
    }
  }
  return result;
}

using FragmentCornerBuildResult =
    std::variant<FragmentCornerIncidence, GlobalTopologyPlanError>;

// FaceCutPartitionReason is a by-value public mirror of the private
// detail::FaceCutPartitionFailure; the corner reader converts by cast.
static_assert(static_cast<int>(FaceCutPartitionReason::MalformedBoundaryPosition) ==
              static_cast<int>(detail::FaceCutPartitionFailure::MalformedBoundaryPosition));
static_assert(static_cast<int>(FaceCutPartitionReason::CutAlongOneEdge) ==
              static_cast<int>(detail::FaceCutPartitionFailure::CutAlongOneEdge));
static_assert(static_cast<int>(FaceCutPartitionReason::NoBoundaryEndpoint) ==
              static_cast<int>(detail::FaceCutPartitionFailure::NoBoundaryEndpoint));
static_assert(static_cast<int>(FaceCutPartitionReason::UnorderedSharedEndpoint) ==
              static_cast<int>(detail::FaceCutPartitionFailure::UnorderedSharedEndpoint));
static_assert(static_cast<int>(FaceCutPartitionReason::CrossingCuts) ==
              static_cast<int>(detail::FaceCutPartitionFailure::CrossingCuts));
static_assert(static_cast<int>(FaceCutPartitionReason::InconsistentSideOrbits) ==
              static_cast<int>(detail::FaceCutPartitionFailure::InconsistentSideOrbits));

FragmentCornerBuildResult build_fragment_corner_incidence(
    const SourceTopologyIndex &topology,
    const FieldAlignedCurveNetwork &network,
    const std::vector<GlobalTopologyArc> &arcs,
    const std::map<authority::NetworkArcId, std::vector<detail::ArcFaceVisit>>
        &arcVisits,
    const std::map<authority::SourceFaceTopologyKey, std::set<std::size_t>>
        &fragmentOrbits) {
  // The region reader classified every exact arc visit once. This reader
  // consumes that immutable classification; it must never revisit whole
  // trace segments to infer face-cut geometry.
  std::map<authority::SourceFaceTopologyKey, std::vector<detail::FaceCutPiece>>
      cutsByFace;
  for (const GlobalTopologyArc &arc : arcs) {
    if (arc.kind != GlobalTopologyArcKind::Trace) continue;
    if (!arc.trace.has_value()) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
      failure.arc = arc.id;
      return failure;
    }
    const auto *trace = find_trace(network, *arc.trace);
    if (trace == nullptr || arc.firstSegment >= arc.onePastLastSegment ||
        arc.onePastLastSegment > trace->segments.size()) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
      failure.arc = arc.id;
      return failure;
    }
    const auto port = std::find_if(
        network.singularity_ports().begin(), network.singularity_ports().end(),
        [&](const auto &candidate) { return candidate.id == trace->port; });
    if (port == network.singularity_ports().end() || port->ordinal < 0 ||
        port->sourceVertex != trace->sourceVertex) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::InvalidNetworkBinding);
      failure.arc = arc.id;
      failure.singularity = trace->singularity;
      return failure;
    }
    const auto found = arcVisits.find(arc.id);
    if (found == arcVisits.end()) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
      failure.arc = arc.id;
      return failure;
    }
    for (const auto &visit : found->second) {
      if (!visit.cut.has_value()) continue;
      if (is_terminal_slit(*trace, arc.firstSegment + visit.visit) &&
          visit.cut->forwardOrbit == visit.cut->reverseOrbit) continue;
      cutsByFace[visit.face].push_back(*visit.cut);
    }
  }

  FragmentCornerIncidence result;
  for (const auto &[faceKey, cuts] : cutsByFace) {
    const auto faceIt = topology.faces.find(faceKey);
    if (faceIt == topology.faces.end()) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
      failure.sourceFace = faceKey;
      return failure;
    }
    const auto partition = detail::partition_face_corners(cuts);
    if (const auto *reason =
            std::get_if<detail::FaceCutPartitionFailure>(&partition)) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::SourceFaceCutPartitionFailed);
      failure.sourceFace = faceKey;
      failure.faceCutPartitionReason = static_cast<FaceCutPartitionReason>(*reason);
      return failure;
    }
    auto &owners = result[faceKey];
    // Every counted side orbit is a key, including an owner of an interior
    // strip that contains no source corner.
    for (const auto &cut : cuts) {
      owners.try_emplace(cut.forwardOrbit);
      owners.try_emplace(cut.reverseOrbit);
    }
    const auto &corners = std::get<detail::FaceCornerOrbits>(partition);
    for (std::size_t corner = 0U; corner < 3U; ++corner) {
      for (const std::size_t orbit : corners[corner]) {
        const auto owner = owners.find(orbit);
        if (owner == owners.end()) {
          GlobalTopologyPlanError failure =
              error(GlobalTopologyPlanErrorCode::SourceFaceCutOrbitNotOwned);
          failure.sourceFace = faceKey;
          return failure;
        }
        owner->second.insert(faceIt->second.vertices[corner]);
      }
    }
    const auto fragment = fragmentOrbits.find(faceKey);
    if (fragment != fragmentOrbits.end()) {
      for (const std::size_t orbit : fragment->second) {
        if (owners.count(orbit) == 0U) {
          GlobalTopologyPlanError failure =
              error(GlobalTopologyPlanErrorCode::SourceFaceCutOrbitNotOwned);
          failure.sourceFace = faceKey;
          return failure;
        }
      }
    }
  }
  // Faces with no counted interior cut must remain unkeyed.
  return result;
}

struct RegionDraft {
  std::size_t orbit = 0U;
  std::vector<GlobalTopologyOrientedArc> boundary;
};

struct RegionFrontierEvidence {
  detail::SourceFaceComponentPartition partition;
  detail::CertifiedSourceFaceOwnerConsistency ownerConsistency;
  std::size_t unlabeledFaceCount = 0U;
};

struct RegionFrontierComponentSelection {
  std::vector<std::size_t> components;
  std::optional<RegionFrontierLocatorKind> locator;
  std::optional<bool> locatorSurvivedGuard;
  std::optional<bool> failureSourceFaceInPartition;
  std::optional<std::size_t> failureRegionSourceFaceCount;
  std::optional<std::size_t> failureRegionSourceFacesInPartitionCount;
};

struct RegionBuildSuccess {
  std::vector<GlobalTopologyRegion> regions;
  RegionFrontierEvidence frontier;
  // The same exact per-arc classification is passed to the corner reader.
  std::map<authority::NetworkArcId, std::vector<detail::ArcFaceVisit>> arcVisits;
  std::map<authority::SourceFaceTopologyKey, std::set<std::size_t>> fragmentOrbits;
};

[[nodiscard]] bool contains_all_faces(
    const std::vector<authority::SourceFaceTopologyKey> &container,
    const std::vector<authority::SourceFaceTopologyKey> &contained) {
  return std::includes(container.begin(), container.end(), contained.begin(),
                       contained.end());
}

[[nodiscard]] const SurfaceCutGraphUncutComponentCensus *
find_corresponding_uncut_component_census(
    const SurfaceCutGraphCellularityCertificate &certificate,
    const std::vector<authority::SourceFaceTopologyKey> &planFaces) {
  const SurfaceCutGraphUncutComponentCensus *bestSubset = nullptr;
  for (const auto &candidate : certificate.uncutComponentCensuses) {
    if (candidate.faces == planFaces) return &candidate;
    if (!contains_all_faces(candidate.faces, planFaces)) continue;
    if (bestSubset == nullptr ||
        std::make_pair(candidate.faces.size(), candidate.component) <
            std::make_pair(bestSubset->faces.size(), bestSubset->component)) {
      bestSubset = &candidate;
    }
  }
  return bestSubset;
}

[[nodiscard]] UncutComponentPartitionIdentity
plan_uncut_component_partition_identity() {
  UncutComponentPartitionIdentity identity;
  identity.domainRule = UncutComponentPartitionDomainRule::EmptyFragmentOrbits;
  identity.barriers.cutGraphCutEdges = true;
  identity.barriers.networkMandatoryEdges = true;
  identity.barriers.nonTerminalTraceCarrierEdges = true;
  return identity;
}

[[nodiscard]] RegionFrontierSubjectDomainRelation
region_frontier_subject_domain_relation(
    const GlobalTopologyPlanError &failure,
    const RegionFrontierEvidence &frontier,
    const std::vector<GlobalTopologyRegion> *regions) {
  if (failure.region.has_value()) {
    if (regions == nullptr) {
      return RegionFrontierSubjectDomainRelation::Unresolved;
    }
    const auto region = std::find_if(
        regions->begin(), regions->end(), [&](const auto &candidate) {
          return candidate.id == *failure.region;
        });
    if (region == regions->end() || region->sourceFaces.empty()) {
      return RegionFrontierSubjectDomainRelation::Unresolved;
    }
    std::size_t insideCount = 0U;
    for (const auto &face : region->sourceFaces) {
      insideCount += frontier.partition.componentByFace.count(face);
    }
    if (insideCount == 0U) {
      return RegionFrontierSubjectDomainRelation::Outside;
    }
    if (insideCount == region->sourceFaces.size()) {
      return RegionFrontierSubjectDomainRelation::Inside;
    }
    return RegionFrontierSubjectDomainRelation::Partial;
  }

  if (failure.uncutFaceComponent.has_value()) {
    const std::size_t component = *failure.uncutFaceComponent;
    if (component >= frontier.partition.components.size() ||
        frontier.partition.components[component].empty()) {
      return RegionFrontierSubjectDomainRelation::Unresolved;
    }
    return RegionFrontierSubjectDomainRelation::Inside;
  }

  if (failure.sourceFace.has_value()) {
    return frontier.partition.componentByFace.count(*failure.sourceFace) != 0U
               ? RegionFrontierSubjectDomainRelation::Inside
               : RegionFrontierSubjectDomainRelation::Outside;
  }

  return RegionFrontierSubjectDomainRelation::Unresolved;
}

[[nodiscard]] RegionFrontierComponentSelection region_frontier_components(
    const GlobalTopologyPlanError &failure,
    const RegionFrontierEvidence &frontier,
    const std::vector<GlobalTopologyRegion> *regions = nullptr) {
  RegionFrontierComponentSelection selection;
  std::set<std::size_t> components;
  const auto add_component = [&](const std::size_t component) {
    if (component >= frontier.ownerConsistency.components.size()) return false;
    components.insert(component);
    return true;
  };
  const auto note_locator = [&](const RegionFrontierLocatorKind locator,
                                const bool survivedGuard) {
    if (selection.locator.has_value()) return;
    selection.locator = locator;
    selection.locatorSurvivedGuard = survivedGuard;
  };

  // Frontier evidence belongs to the region-construction/certification state,
  // not to whichever typed failure happened to terminate that state. Consume
  // every available locator so retiring or advancing one failure code cannot
  // silence the census (DEFN-R4.4). The first available locator candidate is
  // published separately so CB47 can measure whether it survives the existing
  // guard and why the census is
  // empty without changing any ownership or census rule.
  if (failure.uncutFaceComponent.has_value()) {
    note_locator(RegionFrontierLocatorKind::UncutFaceComponent,
                 add_component(*failure.uncutFaceComponent));
  }

  if (failure.sourceFace.has_value()) {
    const auto component =
        frontier.partition.componentByFace.find(*failure.sourceFace);
    selection.failureSourceFaceInPartition =
        component != frontier.partition.componentByFace.end();
    if (component != frontier.partition.componentByFace.end()) {
      const bool survived = add_component(component->second);
      note_locator(RegionFrontierLocatorKind::SourceFace, survived);
    }
  }

  if (regions != nullptr && failure.region.has_value()) {
    const auto region = std::find_if(
        regions->begin(), regions->end(), [&](const auto &candidate) {
          return candidate.id == *failure.region;
        });
    if (region != regions->end()) {
      selection.failureRegionSourceFaceCount = region->sourceFaces.size();
      std::size_t facesInPartition = 0U;
      bool resolved = false;
      bool survived = false;
      for (const auto &face : region->sourceFaces) {
        const auto found = frontier.partition.componentByFace.find(face);
        if (found == frontier.partition.componentByFace.end()) continue;
        ++facesInPartition;
        resolved = true;
        survived = add_component(found->second) || survived;
      }
      selection.failureRegionSourceFacesInPartitionCount = facesInPartition;
      if (resolved)
        note_locator(RegionFrontierLocatorKind::RegionSweep, survived);
    }
  }

  if (components.empty() && frontier.partition.components.size() == 1U) {
    const bool survived = add_component(0U);
    note_locator(RegionFrontierLocatorKind::SingleComponentFallback, survived);
  }
  selection.components.assign(components.begin(), components.end());
  return selection;
}

RegionFrontierEvidenceDiagnostic make_region_frontier_evidence_diagnostic(
    const RegionFrontierEvidence &frontier,
    const SurfaceCutGraphCellularityCertificate &certificate) {
  RegionFrontierEvidenceDiagnostic diagnostic;
  diagnostic.published = true;
  diagnostic.unlabeledFaceCount = frontier.unlabeledFaceCount;
  diagnostic.partitionComponentCount = frontier.partition.components.size();
  diagnostic.ownerConsistencyRowCount =
      frontier.ownerConsistency.components.size();

  // Part XII makes this vector the producer-owned P_U census. The same rows
  // are published on both failure and successful-plan paths so observation
  // cannot drift by terminal outcome.
  const UncutComponentPartitionIdentity planPartitionIdentity =
      plan_uncut_component_partition_identity();
  diagnostic.components.reserve(frontier.ownerConsistency.components.size());
  for (std::size_t component = 0U;
       component < frontier.ownerConsistency.components.size(); ++component) {
    const auto &row = frontier.ownerConsistency.components[component];
    RegionFrontierComponentEvidenceDiagnostic evidence;
    evidence.component = component;
    evidence.faces = row.faces;
    evidence.partitionIdentity = planPartitionIdentity;
    evidence.faceSetDigest = detail::source_face_set_digest(row.faces);

    const auto *census =
        find_corresponding_uncut_component_census(certificate, row.faces);
    if (census != nullptr) {
      evidence.censusCorrespondence =
          census->faces == row.faces
              ? RegionFrontierCensusCorrespondence::Exact
              : RegionFrontierCensusCorrespondence::Superset;
      evidence.censusComponent = census->component;
      evidence.censusPartitionIdentity = census->partitionIdentity;
      evidence.censusFaceSetDigest = census->faceSetDigest;
      evidence.componentSubsetOfCensusComponent =
          contains_all_faces(census->faces, row.faces);
      evidence.interiorArcIncidenceCensusPublished =
          census->interiorArcIncidenceCensusPublished;
      evidence.interiorArcIncidenceCount = census->interiorArcIncidenceCount;
      evidence.interiorArcIncidences = census->interiorArcIncidences;
      evidence.interiorArcIncidencesTruncated =
          census->interiorArcIncidencesTruncated;
      for (auto &arc : evidence.interiorArcIncidences) {
        for (auto &crossedFace : arc.crossedFaces) {
          const auto planComponent =
              frontier.partition.componentByFace.find(crossedFace.sourceFace);
          if (planComponent != frontier.partition.componentByFace.end()) {
            crossedFace.planComponent = planComponent->second;
          }
        }
      }
    }
    diagnostic.components.push_back(std::move(evidence));
  }
  diagnostic.componentCount = diagnostic.components.size();
  diagnostic.componentsTruncated = false;
  return diagnostic;
}

void annotate_region_frontier_evidence(
    GlobalTopologyPlanError &failure, const RegionFrontierFailureStage stage,
    const RegionFrontierEvidence &frontier,
    const SurfaceCutGraphCellularityCertificate &certificate,
    const std::vector<GlobalTopologyRegion> *regions = nullptr) {
  failure.regionFrontierFailureStage = stage;
  failure.regionFrontierSubjectDomainRelation =
      region_frontier_subject_domain_relation(failure, frontier, regions);

  const RegionFrontierEvidenceDiagnostic diagnostic =
      make_region_frontier_evidence_diagnostic(frontier, certificate);
  failure.regionFrontierUnlabeledFaceCount = diagnostic.unlabeledFaceCount;
  failure.regionFrontierPartitionComponentCount =
      diagnostic.partitionComponentCount;
  failure.regionFrontierOwnerConsistencyRowCount =
      diagnostic.ownerConsistencyRowCount;
  failure.regionFrontierComponents = diagnostic.components;
  failure.regionFrontierComponentCount = diagnostic.componentCount;
  failure.regionFrontierComponentsTruncated = diagnostic.componentsTruncated;

  const RegionFrontierComponentSelection selection =
      region_frontier_components(failure, frontier, regions);
  failure.regionFrontierLocator = selection.locator;
  failure.regionFrontierLocatorSurvivedGuard = selection.locatorSurvivedGuard;
  failure.regionFrontierFailureSourceFaceInPartition =
      selection.failureSourceFaceInPartition;
  failure.regionFrontierFailureRegionSourceFaceCount =
      selection.failureRegionSourceFaceCount;
  failure.regionFrontierFailureRegionSourceFacesInPartitionCount =
      selection.failureRegionSourceFacesInPartitionCount;
}

void annotate_uncut_face_component_seed_evidence(
    GlobalTopologyPlanError &failure, const RegionFrontierEvidence &frontier,
    const SurfaceCutGraphCellularityCertificate &certificate) {
  annotate_region_frontier_evidence(
      failure, RegionFrontierFailureStage::UncutComponent, frontier,
      certificate);
  if (!failure.uncutFaceComponent.has_value() ||
      *failure.uncutFaceComponent >= frontier.ownerConsistency.components.size()) {
    return;
  }
  const std::size_t component = *failure.uncutFaceComponent;
  const auto &row = frontier.ownerConsistency.components[component];

  failure.uncutFaceComponentSeedCount = row.ownerMultiplicity.size();
  failure.uncutFaceComponentSeedState =
      row.ownerMultiplicity.empty()
          ? UncutFaceComponentSeedState::None
          : row.ownerMultiplicity.size() == 1U
                ? UncutFaceComponentSeedState::Unique
                : UncutFaceComponentSeedState::Multiple;
  failure.uncutFaceComponentFaceCount = row.faces.size();
  failure.uncutFaceComponentFaces = row.faces;
  failure.uncutFaceComponentFacesTruncated = false;
  failure.uncutFaceComponentPartitionIdentity =
      plan_uncut_component_partition_identity();
  failure.uncutFaceComponentFaceSetDigest =
      detail::source_face_set_digest(row.faces);

  const auto *census =
      find_corresponding_uncut_component_census(certificate, row.faces);
  if (census != nullptr) {
    failure.uncutComponentCensusComponent = census->component;
    failure.uncutComponentCensusPartitionIdentity = census->partitionIdentity;
    failure.uncutComponentCensusFaceSetDigest = census->faceSetDigest;
    failure.uncutComponentCensusMatchesFailingComponent =
        census->faces == row.faces;
    failure.uncutFaceComponentSubsetOfCensusComponent =
        contains_all_faces(census->faces, row.faces);
  }

  const std::set<authority::SourceFaceTopologyKey> failingPlanFaces(
      row.faces.begin(), row.faces.end());
  std::map<authority::NetworkArcId,
           SurfaceCutGraphUncutComponentArcIncidenceCensus>
      failingArcRows;
  for (const auto &certifierCensus : certificate.uncutComponentCensuses) {
    for (const auto &certifierArc : certifierCensus.interiorArcIncidences) {
      SurfaceCutGraphUncutComponentArcIncidenceCensus enriched = certifierArc;
      bool meetsFailingComponent = false;
      for (auto &crossedFace : enriched.crossedFaces) {
        const auto planComponent =
            frontier.partition.componentByFace.find(crossedFace.sourceFace);
        if (planComponent != frontier.partition.componentByFace.end()) {
          crossedFace.planComponent = planComponent->second;
        }
        if (failingPlanFaces.count(crossedFace.sourceFace) != 0U) {
          meetsFailingComponent = true;
        }
      }
      if (meetsFailingComponent) {
        failingArcRows.insert_or_assign(enriched.arc, std::move(enriched));
      }
    }
  }
  failure.uncutFaceComponentInteriorArcCensusPublished = true;
  failure.uncutFaceComponentInteriorArcIncidences.clear();
  failure.uncutFaceComponentInteriorArcIncidences.reserve(
      failingArcRows.size());
  for (auto &[arcId, arcRow] : failingArcRows) {
    (void)arcId;
    failure.uncutFaceComponentInteriorArcIncidences.push_back(
        std::move(arcRow));
  }
  failure.uncutFaceComponentInteriorArcCount =
      failure.uncutFaceComponentInteriorArcIncidences.size();
  failure.uncutFaceComponentInteriorArcIncidencesTruncated = false;

  failure.uncutFaceComponentCertifiedFaceObservationCount =
      row.ownerObservations.size();
  failure.uncutFaceComponentCertifiedFaceObservations.clear();
  failure.uncutFaceComponentCertifiedFaceObservations.reserve(
      row.ownerObservations.size());
  for (const auto &[sourceFace, certifiedFace] : row.ownerObservations) {
    failure.uncutFaceComponentCertifiedFaceObservations.push_back(
        UncutFaceComponentCertifiedFaceObservationDiagnostic{sourceFace,
                                                               certifiedFace});
  }
  failure.uncutFaceComponentCertifiedFaceObservationsTruncated = false;

  std::set<authority::SourceFaceTopologyKey> observedFaces;
  for (const auto &[sourceFace, certifiedFace] : row.ownerObservations) {
    (void)certifiedFace;
    observedFaces.insert(sourceFace);
  }
  failure.uncutFaceComponentCertifiedFaceUnavailableCount =
      row.faces.size() > observedFaces.size()
          ? row.faces.size() - observedFaces.size()
          : 0U;
  failure.uncutFaceComponentCertifiedFaceDistinctCount =
      row.ownerMultiplicity.size();
  failure.uncutFaceComponentCertifiedFaceMultiset.clear();
  for (const auto &[owner, multiplicity] : row.ownerMultiplicity) {
    if (failure.uncutFaceComponentCertifiedFaceMultiset.size() >=
        kUncutComponentSeedEvidenceLimit) {
      break;
    }
    failure.uncutFaceComponentCertifiedFaceMultiset.push_back(
        UncutFaceComponentCertifiedFaceMultiplicityDiagnostic{owner,
                                                               multiplicity});
  }
  failure.uncutFaceComponentCertifiedFaceMultisetTruncated =
      row.ownerMultiplicity.size() >
      failure.uncutFaceComponentCertifiedFaceMultiset.size();
}

using RegionBuildResult =
    std::variant<RegionBuildSuccess, GlobalTopologyPlanError>;

// CLAUDE_U1: scratch-only diagnostic helpers (env-gated, no behaviour change).
template <typename FaceMap>
std::string claude_u1_face_text(const FaceMap &faces,
                                const authority::SourceFaceTopologyKey &key) {
  const auto found = faces.find(key);
  if (found == faces.end()) return "?";
  return "[" + std::to_string(found->second.vertices[0].index()) + "," +
         std::to_string(found->second.vertices[1].index()) + "," +
         std::to_string(found->second.vertices[2].index()) + "]";
}

std::string claude_u1_edge_text(const authority::SourceEdgeTopologyKey &edge) {
  return std::to_string(edge.first().index()) + "-" +
         std::to_string(edge.second().index());
}

RegionBuildResult build_regions(
    const SourceTopologyIndex &topology,
    const SourceTopologyRegions &sourceAuthority,
    const FieldAlignedCurveNetwork &network,
    const SurfaceCutGraph &cutGraph,
    const std::vector<GlobalTopologyArc> &arcs,
    const FaceWalkResult &walk,
    TraceFragmentOwnerEvidenceDiagnostic *ownerEvidence) {
  (void)sourceAuthority;

  const auto exteriorBuild =
      exterior_boundary_orbits(topology, network, arcs, walk);
  if (const auto *failure =
          std::get_if<GlobalTopologyPlanError>(&exteriorBuild)) {
    return *failure;
  }
  std::set<std::size_t> exteriorOrbits =
      std::get<std::set<std::size_t>>(exteriorBuild);
  std::set<authority::SourceEdgeTopologyKey> mandatoryEdges;
  const std::set<authority::SourceEdgeTopologyKey> cutEdges(
      cutGraph.cut_edges().begin(), cutGraph.cut_edges().end());
  std::map<authority::SourceFaceTopologyKey, std::set<std::size_t>>
      fragmentOrbits;
  std::map<authority::SourceFaceTopologyKey, std::size_t> tracePieceCount;
  std::map<authority::NetworkArcId, std::vector<detail::ArcFaceVisit>> arcVisits;
  std::set<authority::SourceEdgeTopologyKey> traceTouchedEdges;
  std::map<std::pair<authority::SourceFaceTopologyKey,
                     authority::SourceEdgeTopologyKey>,
           std::set<std::size_t>>
      edgeOrbitEvidence;
  std::map<authority::SourceFaceTopologyKey,
           std::vector<FragmentLocalTraceChord>>
      localTraceChords;

  const auto add_fragment_orbit = [&](const authority::SourceFaceTopologyKey &face,
                                      const std::size_t orbit) {
    if (exteriorOrbits.count(orbit) == 0U) {
      fragmentOrbits[face].insert(orbit);
    }
  };

  // Mandatory source edges carry an exact interior-side dart. Boundary edges
  // additionally identify the exterior orbit. This is oriented network
  // evidence, not source-component or traversal-order authority.
  for (const auto &mandatory : network.mandatory_edges()) {
    mandatoryEdges.insert(mandatory.sourceEdge);
    const auto arcIndices = mandatory_arc_indices(arcs, mandatory.id);
    if (arcIndices.empty()) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::MandatoryEdgeNotOnAnyRegionBoundary);
      failure.networkEdge = mandatory.id;
      failure.sourceEdge = mandatory.sourceEdge;
      return failure;
    }
    const auto incident = topology.incidentFaces.find(mandatory.sourceEdge);
    if (incident == topology.incidentFaces.end() || incident->second.empty()) {
      return error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
    }
    for (const std::size_t arcIndex : arcIndices) {
      const GlobalTopologyArc &arc = arcs[arcIndex];
      for (const auto &faceKey : incident->second) {
        const auto face = topology.faces.find(faceKey);
        if (face == topology.faces.end()) {
          return error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
        }
        const bool forward =
            face_orients_edge_forward(face->second, mandatory.sourceEdge);
        const std::size_t interiorDart =
            2U * arc.id.index() + (forward ? 0U : 1U);
        if (interiorDart >= walk.orbitByDart.size()) {
          return rotation_error(RotationSystemInconsistencyReason::MandatoryBoundaryInteriorDartOutOfRange);
        }
        const std::size_t interiorOrbit = walk.orbitByDart[interiorDart];
        fragmentOrbits[faceKey].insert(interiorOrbit);
        edgeOrbitEvidence[std::make_pair(faceKey, mandatory.sourceEdge)]
            .insert(interiorOrbit);
      }
    }
  }

  // A2a' cuts are arrangement chords carried by selected source edges. A
  // trace-crossed cut edge owns one Cut sub-arc per consecutive exact point
  // pair, so every sub-arc contributes its two interior-side darts. build_arcs
  // emits those sub-arcs in canonical cutEdge.first() -> cutEdge.second()
  // order; the source-face orientation below therefore selects the same side
  // of every sub-arc with the unchanged dart formula.
  for (const auto &cutEdge : cutGraph.cut_edges()) {
    const auto incident = topology.incidentFaces.find(cutEdge);
    if (incident == topology.incidentFaces.end() || incident->second.size() != 2U) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::InvalidCutGraphBinding);
      failure.sourceEdge = cutEdge;
      return failure;
    }
    std::vector<std::size_t> arcIndices;
    for (std::size_t index = 0U; index < arcs.size(); ++index) {
      if (arcs[index].kind == GlobalTopologyArcKind::Cut &&
          arcs[index].cutEdge == cutEdge) {
        arcIndices.push_back(index);
      }
    }
    if (arcIndices.empty()) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::InvalidCutGraphBinding);
      failure.sourceEdge = cutEdge;
      return failure;
    }
    for (const std::size_t arcIndex : arcIndices) {
      const GlobalTopologyArc &arc = arcs[arcIndex];
      for (const auto &faceKey : incident->second) {
        const auto face = topology.faces.find(faceKey);
        if (face == topology.faces.end()) {
          return error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
        }
        const bool forward = face_orients_edge_forward(face->second, cutEdge);
        const std::size_t interiorDart =
            2U * arc.id.index() + (forward ? 0U : 1U);
        if (interiorDart >= walk.orbitByDart.size()) {
          return rotation_error(RotationSystemInconsistencyReason::CutBoundaryInteriorDartOutOfRange);
        }
        const std::size_t interiorOrbit = walk.orbitByDart[interiorDart];
        fragmentOrbits[faceKey].insert(interiorOrbit);
        edgeOrbitEvidence[std::make_pair(faceKey, cutEdge)].insert(interiorOrbit);
      }
    }
  }

  std::vector<RegionDraft> drafts;
  for (std::size_t orbit = 0U; orbit < walk.orbits.size(); ++orbit) {
    if (exteriorOrbits.count(orbit) != 0U) continue;
    drafts.push_back(RegionDraft{orbit, walk.orbits[orbit]});
  }
  if (drafts.empty()) {
    GlobalTopologyPlanError failure =
        error(GlobalTopologyPlanErrorCode::EmbeddedGraphHasNoInteriorFace);
    failure.arc = walk.orbits.front().front().arc;
    return failure;
  }
  std::sort(drafts.begin(), drafts.end(), [](const RegionDraft &lhs,
                                             const RegionDraft &rhs) {
    return lhs.boundary < rhs.boundary;
  });
  std::map<std::size_t, std::size_t> draftByOrbit;
  for (std::size_t index = 0U; index < drafts.size(); ++index) {
    draftByOrbit.emplace(drafts[index].orbit, index);
  }

  // A trace segment is a topological chord of its source face. The two darts
  // of its graph arc are the two sides of that chord, and orbitByDart is the
  // sole owner label for those two fragments. Multiple chords in one face are
  // consistent exactly when their distinct dart orbits produce k+1 fragments.
  for (const auto &arc : arcs) {
    if (arc.kind != GlobalTopologyArcKind::Trace) continue;
    if (!arc.trace.has_value()) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
      failure.arc = arc.id;
      return failure;
    }
    const auto *trace = find_trace(network, *arc.trace);
    if (trace == nullptr || arc.firstSegment >= arc.onePastLastSegment ||
        arc.onePastLastSegment > trace->segments.size()) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
      failure.arc = arc.id;
      return failure;
    }
    const std::size_t forwardDart =
        dart_index(GlobalTopologyOrientedArc{arc.id,
                                             authority::Orientation::Forward});
    const std::size_t reverseDart =
        dart_index(GlobalTopologyOrientedArc{arc.id,
                                             authority::Orientation::Reverse});
    if (forwardDart >= walk.orbitByDart.size() ||
        reverseDart >= walk.orbitByDart.size()) {
      return rotation_error(forwardDart >= walk.orbitByDart.size() ? RotationSystemInconsistencyReason::TraceBoundaryForwardDartOutOfRange : RotationSystemInconsistencyReason::TraceBoundaryReverseDartOutOfRange);
    }
    const std::size_t forwardOrbit = walk.orbitByDart[forwardDart];
    const std::size_t reverseOrbit = walk.orbitByDart[reverseDart];
    const bool separatesCertifiedFaces = forwardOrbit != reverseOrbit;

    // Region and corner readers must use one classification of exact arc
    // pieces. Reject mismatched visit-to-segment bindings before publishing
    // any ownership facts for this arc.
    if (arc.sourceFaces.size() != arc.onePastLastSegment - arc.firstSegment) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
      failure.arc = arc.id;
      return failure;
    }
    for (std::size_t visit = 0U; visit < arc.sourceFaces.size(); ++visit) {
      if (arc.sourceFaces[visit] !=
          trace->segments[arc.firstSegment + visit].sourceFace) {
        GlobalTopologyPlanError failure =
            error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
        failure.arc = arc.id;
        failure.sourceFace = arc.sourceFaces[visit];
        return failure;
      }
    }
    const auto visitResult = detail::arc_face_visits(
        topology.faces, arc.sourceFaces, arc.sourcePieceCounts,
        arc.sourcePath, forwardOrbit, reverseOrbit);
    if (const auto *visitFailure =
            std::get_if<detail::ArcFaceVisitFailure>(&visitResult)) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
      failure.arc = arc.id;
      // The adapter's failure variant is not indexed. Unknown faces can be
      // attributed here; other errors retain exact arc-level ownership.
      if (*visitFailure == detail::ArcFaceVisitFailure::UnknownFace) {
        for (const auto &face : arc.sourceFaces) {
          if (topology.faces.count(face) == 0U) {
            failure.sourceFace = face;
            break;
          }
        }
      }
      return failure;
    }
    const auto &visits = std::get<std::vector<detail::ArcFaceVisit>>(visitResult);
    if (std::getenv("CLAUDE_U1") != nullptr) {
      for (const auto &visit : visits) {
        const std::size_t segmentIndex = arc.firstSegment + visit.visit;
        const auto &seg = trace->segments[segmentIndex];
        std::string line =
            "CLAUDE_U1 VISIT arc=" + std::to_string(arc.id.index()) +
            " seg=" + std::to_string(segmentIndex) +
            " face=" + claude_u1_face_text(topology.faces, visit.face) +
            " term=" + std::to_string(is_terminal_slit(*trace, segmentIndex) ? 1 : 0) +
            " sep=" + std::to_string(separatesCertifiedFaces ? 1 : 0) +
            " segIn=" + (seg.incomingCarrier.has_value()
                             ? claude_u1_edge_text(*seg.incomingCarrier)
                             : std::string("-")) +
            " segOut=" + claude_u1_edge_text(seg.outgoingCarrier);
        if (visit.cut.has_value()) {
          const auto &cut = *visit.cut;
          const auto faceFound = topology.faces.find(visit.face);
          const auto position_text = [&](const auto &position) -> std::string {
            if (!position.has_value()) return std::string("-");
            std::string edgeName = "?";
            if (faceFound != topology.faces.end() && position->edge < 3U) {
              edgeName = claude_u1_edge_text(faceFound->second.edges[position->edge]);
            }
            return std::to_string(position->edge) + ":" + edgeName + ":" +
                   position->offset.numerator_string() + "/" +
                   position->offset.denominator_string();
          };
          line += " kind=chord fwd=" + std::to_string(cut.forwardOrbit) +
                  " rev=" + std::to_string(cut.reverseOrbit) +
                  " entry=" + position_text(cut.entry) +
                  " exit=" + position_text(cut.exit);
          line += std::string(" nodeIn=") +
                  (cut.entry.has_value() ? std::string("B")
                   : segmentIndex == arc.firstSegment
                       ? std::to_string(arc.firstNode.index())
                       : std::string("MIDDLE")) +
                  " nodeOut=" +
                  (cut.exit.has_value() ? std::string("B")
                   : segmentIndex + 1U == arc.onePastLastSegment
                       ? std::to_string(arc.secondNode.index())
                       : std::string("MIDDLE"));
        } else {
          line += " kind=edge side=" + std::to_string(*visit.edgeSideOrbit);
        }
        std::cerr << line << '\n';
      }
    }
    for (const auto &visit : visits) {
      if (visit.cut.has_value()) {
        const std::size_t segmentIndex = arc.firstSegment + visit.visit;
        if (is_terminal_slit(*trace, segmentIndex) &&
            !separatesCertifiedFaces) continue;
        ++tracePieceCount[visit.face];
        add_fragment_orbit(visit.face, forwardOrbit);
        add_fragment_orbit(visit.face, reverseOrbit);
      } else {
        add_fragment_orbit(visit.face, *visit.edgeSideOrbit);
      }
    }
    if (!arcVisits.emplace(arc.id, visits).second) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
      failure.arc = arc.id;
      return failure;
    }

    for (std::size_t segmentIndex = arc.firstSegment;
         segmentIndex < arc.onePastLastSegment; ++segmentIndex) {
      const auto &segment = trace->segments[segmentIndex];
      const auto faceIt = topology.faces.find(segment.sourceFace);
      if (faceIt == topology.faces.end()) {
        GlobalTopologyPlanError failure =
            error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
        failure.arc = arc.id;
        failure.sourceFace = segment.sourceFace;
        return failure;
      }
      if (is_terminal_slit(*trace, segmentIndex) &&
          !separatesCertifiedFaces) {
        // No source-face chord was materialized: the retained outgoing carrier
        // is a hypothetical continuation only. A face with k real trace chords
        // has exactly k+1 fragments, so a non-separating terminal slit
        // contributes zero to k, touches no source edge, and publishes no orbit
        // evidence.
        continue;
      }
      traceTouchedEdges.insert(segment.outgoingCarrier);
      if (segment.incomingCarrier.has_value()) {
        traceTouchedEdges.insert(*segment.incomingCarrier);
      }
      if (ownerEvidence != nullptr) {
        const auto first = boundary_point_barycentric(faceIt->second,
                                                      segment.entryPoint);
        const auto second = trace_segment_exit_barycentric(
            faceIt->second, *trace, segmentIndex);
        if (first.has_value() && second.has_value()) {
          localTraceChords[segment.sourceFace].push_back(FragmentLocalTraceChord{
              TraceCutFaceFragmentIncidenceDiagnostic{
                  trace->id, arc.id, segmentIndex,
                  authority::Orientation::Forward, segment.incomingCarrier,
                  segment.outgoingCarrier, forwardOrbit, reverseOrbit,
                  exteriorOrbits.count(forwardOrbit) != 0U,
                  exteriorOrbits.count(reverseOrbit) != 0U},
              first, second});
        } else {
          // Retain an explicit unevaluated marker for this face. The local
          // arrangement is evidence-only in CB21 and cannot reject input.
          localTraceChords[segment.sourceFace].push_back(FragmentLocalTraceChord{
              TraceCutFaceFragmentIncidenceDiagnostic{
                  trace->id, arc.id, segmentIndex,
                  authority::Orientation::Forward, segment.incomingCarrier,
                  segment.outgoingCarrier, forwardOrbit, reverseOrbit,
                  exteriorOrbits.count(forwardOrbit) != 0U,
                  exteriorOrbits.count(reverseOrbit) != 0U},
              std::nullopt, std::nullopt});
        }
      }

      // On a triangle, a chord between two carriers leaves the third edge
      // wholly on exactly one oriented side. Record that exact side so an
      // otherwise-uncut neighboring face can inherit the same graph-face orbit
      // without a flood fill or traversal-order choice.
      if (segment.incomingCarrier.has_value()) {
        const auto incoming =
            local_edge_index(faceIt->second, *segment.incomingCarrier);
        const auto outgoing =
            local_edge_index(faceIt->second, segment.outgoingCarrier);
        if (!incoming.has_value() || !outgoing.has_value() ||
            *incoming == *outgoing) {
          GlobalTopologyPlanError failure =
              error(GlobalTopologyPlanErrorCode::RegionTraceSegmentCarriersCoincide);
          failure.sourceFace = segment.sourceFace;
          return failure;
        }
        const std::size_t turn = (*outgoing + 3U - *incoming) % 3U;
        if (turn != 1U && turn != 2U) {
          GlobalTopologyPlanError failure =
              error(GlobalTopologyPlanErrorCode::RegionTraceSegmentTurnNotAdmissible);
          failure.sourceFace = segment.sourceFace;
          return failure;
        }
        std::size_t third = 0U;
        while (third == *incoming || third == *outgoing) ++third;
        const std::size_t sideOrbit = turn == 1U ? forwardOrbit : reverseOrbit;
        if (exteriorOrbits.count(sideOrbit) == 0U) {
          edgeOrbitEvidence[
              std::make_pair(segment.sourceFace, faceIt->second.edges[third])]
              .insert(sideOrbit);
        }
      } else {
        const auto binding = resolve_carrierless_corner_binding(
            faceIt->second, *trace, segmentIndex, segment);
        const auto outgoing =
            local_edge_index(faceIt->second, segment.outgoingCarrier);
        if (!binding.has_value() || !outgoing.has_value() ||
            *outgoing != (binding->sourceCorner + 1U) % 3U) {
          if (claude_port_incident_exit_admitted(
                  faceIt->second, *trace, segmentIndex, arc.firstSegment,
                  visits, binding, outgoing)) {
            if (std::getenv("CLAUDE_REASON_SITE") != nullptr) {
              std::cerr << "CLAUDE_PORT_ADMIT trace=" << trace->id.index()
                        << " segment=" << segmentIndex
                        << " corner=" << binding->sourceCorner
                        << " outgoingLocal=" << *outgoing << '\n';
            }
            continue;
          }
          GlobalTopologyPlanError failure =
              error(GlobalTopologyPlanErrorCode::RegionTraceSourcePortCarrierNotAdmissible);
          if (std::getenv("CLAUDE_REASON_SITE") != nullptr) {
            std::cerr << "CLAUDE_PORT_CARRIER trace=" << trace->id.index()
                      << " segment=" << segmentIndex << " segments=" << trace->segments.size()
                      << " arcFirst=" << arc.firstSegment << " arcEnd=" << arc.onePastLastSegment
                      << " face=[" << faceIt->second.vertices[0].index() << ","
                      << faceIt->second.vertices[1].index() << ","
                      << faceIt->second.vertices[2].index() << "]"
                      << " bindingCorner=" << (binding.has_value() ? static_cast<long long>(binding->sourceCorner) : -1LL)
                      << " outgoingLocal=" << (outgoing.has_value() ? static_cast<long long>(*outgoing) : -1LL)
                      << " outgoingEdge=" << segment.outgoingCarrier.first().index() << "-"
                      << segment.outgoingCarrier.second().index() << '\n';
          }
          failure.sourceFace = segment.sourceFace;
          annotate_trace_segment_incidence(failure, arc, *trace, segmentIndex,
                                           segment, binding);
          return failure;
        }
        const auto forwardEdge =
            faceIt->second.edges[(binding->sourceCorner + 2U) % 3U];
        const auto reverseEdge = faceIt->second.edges[binding->sourceCorner];
        if (exteriorOrbits.count(forwardOrbit) == 0U) {
          edgeOrbitEvidence[std::make_pair(segment.sourceFace, forwardEdge)]
              .insert(forwardOrbit);
        }
        if (exteriorOrbits.count(reverseOrbit) == 0U) {
          edgeOrbitEvidence[std::make_pair(segment.sourceFace, reverseEdge)]
              .insert(reverseOrbit);
        }
      }
    }
  }

  if (ownerEvidence != nullptr) {
    ownerEvidence->totalOrbitCount = walk.orbits.size();
    ownerEvidence->exteriorOrbitCount = exteriorOrbits.size();
    ownerEvidence->nonExteriorOrbitCount =
        walk.orbits.size() >= exteriorOrbits.size()
            ? walk.orbits.size() - exteriorOrbits.size()
            : 0U;
    ownerEvidence->arcCount = arcs.size();
    for (const auto &arc : arcs) {
      if (ownerEvidence->arcs.size() >= kFragmentOwnerCensusEvidenceLimit)
        break;
      const std::size_t forwardDart = dart_index(GlobalTopologyOrientedArc{
          arc.id, authority::Orientation::Forward});
      const std::size_t reverseDart = dart_index(GlobalTopologyOrientedArc{
          arc.id, authority::Orientation::Reverse});
      if (forwardDart >= walk.orbitByDart.size() ||
          reverseDart >= walk.orbitByDart.size()) {
        continue;
      }
      const std::size_t forwardOrbit = walk.orbitByDart[forwardDart];
      const std::size_t reverseOrbit = walk.orbitByDart[reverseDart];
      ownerEvidence->arcs.push_back(TraceArcOwnerCensusDiagnostic{
          arc.id, arc.trace, forwardOrbit, reverseOrbit,
          forwardOrbit == reverseOrbit});
    }
    ownerEvidence->arcsTruncated = ownerEvidence->arcCount > ownerEvidence->arcs.size();

    ownerEvidence->traceCount = network.candidate_traces().size();
    for (const auto &trace : network.candidate_traces()) {
      if (ownerEvidence->traces.size() >= kFragmentOwnerCensusEvidenceLimit)
        break;
      const bool terminalSlit = !trace.segments.empty() &&
          is_terminal_slit(trace, trace.segments.size() - 1U);
      ownerEvidence->traces.push_back(
          TraceTerminalSlitCensusDiagnostic{trace.id, terminalSlit});
    }
    ownerEvidence->tracesTruncated =
        ownerEvidence->traceCount > ownerEvidence->traces.size();
  }

  // Validate every directly cut face before extending single-fragment interiors.
  // A face with k real trace chords has k+1 fragments. Only a non-separating
  // terminal slit is not a chord and contributes zero to k. A face with no
  // real chord has one.
  for (const auto &[faceKey, record] : topology.faces) {
    (void)record;
    const auto found = fragmentOrbits.find(faceKey);
    if (found == fragmentOrbits.end() || found->second.empty()) continue;
    const std::size_t expected = tracePieceCount[faceKey] + 1U;
    if (ownerEvidence != nullptr) {
      const auto chordIt = localTraceChords.find(faceKey);
      const std::vector<FragmentLocalTraceChord> emptyChords;
      const auto &chords = chordIt == localTraceChords.end()
                               ? emptyChords
                               : chordIt->second;
      FragmentLocalArrangement arrangement;
      arrangement = local_fragment_arrangement(chords);
      TraceCutFaceFragmentOwnerEvidenceDiagnostic row{
          .sourceFace = faceKey, .localFragmentCount = {}, .sharedOwnerChords = {}};
      row.localFragmentCount = arrangement.fragmentCount;
      row.ownerCount = found->second.size();
      row.expectedFragmentCount = expected;
      row.ownerDeficit = expected > found->second.size()
                             ? expected - found->second.size()
                             : 0U;
      row.traceChordCount = tracePieceCount[faceKey];
      row.chordsCrossInside = arrangement.chordsCrossInside;
      row.localArrangementEvaluated = arrangement.evaluated;
      for (const auto &chord : chords) {
        if (chord.incidence.forwardOrbit != chord.incidence.reverseOrbit)
          continue;
        ++row.sharedOwnerChordCount;
        if (row.sharedOwnerChords.size() < kFragmentFailureEvidenceLimit) {
          row.sharedOwnerChords.push_back(chord.incidence);
        }
      }
      row.sharedOwnerChordsTruncated =
          row.sharedOwnerChordCount > row.sharedOwnerChords.size();
      ++ownerEvidence->faceCount;
      if (ownerEvidence->faces.size() < kFragmentFaceEvidenceLimit) {
        ownerEvidence->faces.push_back(std::move(row));
      }
      ownerEvidence->facesTruncated =
          ownerEvidence->faceCount > ownerEvidence->faces.size();
    }
    if (found->second.size() > expected) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::TraceCutFaceFragmentCountMismatch);
      failure.sourceFace = faceKey;
      failure.fragmentOrbitCount = found->second.size();
      failure.tracePieceCount = tracePieceCount[faceKey];
      failure.expectedFragmentCount = expected;

      // Retain only bounded, exact evidence for the failing face. This repeats
      // the already-completed trace/orbit read without mutating any count,
      // orbit, region, or control-flow decision. Segment indices traverse the
      // candidate trace in its Forward orientation.
      for (const auto &arc : arcs) {
        if (arc.kind != GlobalTopologyArcKind::Trace || !arc.trace.has_value())
          continue;
        const auto *trace = find_trace(network, *arc.trace);
        if (trace == nullptr) continue;
        const std::size_t forwardDart = dart_index(GlobalTopologyOrientedArc{
            arc.id, authority::Orientation::Forward});
        const std::size_t reverseDart = dart_index(GlobalTopologyOrientedArc{
            arc.id, authority::Orientation::Reverse});
        if (forwardDart >= walk.orbitByDart.size() ||
            reverseDart >= walk.orbitByDart.size())
          continue;
        const std::size_t forwardOrbit = walk.orbitByDart[forwardDart];
        const std::size_t reverseOrbit = walk.orbitByDart[reverseDart];
        for (std::size_t segmentIndex = arc.firstSegment;
             segmentIndex < arc.onePastLastSegment; ++segmentIndex) {
          const auto &segment = trace->segments[segmentIndex];
          const bool terminalSlit = is_terminal_slit(*trace, segmentIndex);
          if (segment.sourceFace != faceKey ||
              (terminalSlit && forwardOrbit == reverseOrbit))
            continue;
          ++failure.fragmentIncidenceCount;
          if (failure.fragmentIncidences.size() >=
              kFragmentFailureEvidenceLimit)
            continue;
          failure.fragmentIncidences.push_back(
              TraceCutFaceFragmentIncidenceDiagnostic{
                  trace->id, arc.id, segmentIndex,
                  authority::Orientation::Forward, segment.incomingCarrier,
                  segment.outgoingCarrier, forwardOrbit, reverseOrbit,
                  exteriorOrbits.count(forwardOrbit) != 0U,
                  exteriorOrbits.count(reverseOrbit) != 0U});
        }
      }
      failure.fragmentIncidencesTruncated =
          failure.fragmentIncidenceCount > failure.fragmentIncidences.size();

      for (const auto &edge : record.edges) {
        TraceCutFaceEdgeOrbitEvidenceDiagnostic row{edge, {}, 0U, false};
        const auto evidence =
            edgeOrbitEvidence.find(std::make_pair(faceKey, edge));
        if (evidence != edgeOrbitEvidence.end()) {
          row.totalOrbitCount = evidence->second.size();
          for (const std::size_t orbit : evidence->second) {
            if (row.orbitIds.size() >= kFragmentFailureEvidenceLimit) break;
            row.orbitIds.push_back(orbit);
          }
          row.truncated = row.totalOrbitCount > row.orbitIds.size();
        }
        failure.fragmentEdgeOrbitEvidence.push_back(std::move(row));
      }

      return failure;
    }
  }

  // Source-face ownership is certified by SurfaceCutGraph. GlobalTopologyPlan
  // consumes that total map directly; it does not reconstruct ownership from
  // component seeds. The component partition remains only as a consistency
  // guard that verifies one certified owner per uncut component.
  std::vector<authority::SourceFaceTopologyKey> unlabeledFaces;
  for (const auto &[faceKey, record] : topology.faces) {
    (void)record;
    const auto found = fragmentOrbits.find(faceKey);
    if (found != fragmentOrbits.end() && !found->second.empty()) continue;
    unlabeledFaces.push_back(faceKey);
  }

  std::set<authority::SourceEdgeTopologyKey> componentBarriers = mandatoryEdges;
  componentBarriers.insert(traceTouchedEdges.begin(), traceTouchedEdges.end());
  componentBarriers.insert(cutEdges.begin(), cutEdges.end());
  const auto componentPartition = detail::build_source_face_component_partition(
      unlabeledFaces, topology.incidentFaces, componentBarriers);
  const auto ownerConsistency = detail::check_certified_source_face_owner_consistency(
      componentPartition, cutGraph.certificate());

  if (ownerEvidence != nullptr) {
    ownerEvidence->componentCount = ownerConsistency.components.size();
    for (const auto &component : ownerConsistency.components) {
      if (ownerEvidence->components.size() >=
          kFragmentOwnerCensusEvidenceLimit) {
        break;
      }
      UncutFaceComponentSeedCensusDiagnostic row;
      row.component = component.component;
      row.faceCount = component.faces.size();
      row.seedCount = component.ownerMultiplicity.size();
      row.seedState = row.seedCount == 0U
                          ? UncutFaceComponentSeedState::None
                          : row.seedCount == 1U
                                ? UncutFaceComponentSeedState::Unique
                                : UncutFaceComponentSeedState::Multiple;
      row.seedOrbitCount = component.ownerMultiplicity.size();
      for (const auto &[owner, count] : component.ownerMultiplicity) {
        (void)count;
        if (row.seedOrbitIds.size() >= kUncutComponentSeedEvidenceLimit) break;
        row.seedOrbitIds.push_back(owner);
      }
      row.seedOrbitsTruncated = row.seedOrbitCount > row.seedOrbitIds.size();
      ownerEvidence->components.push_back(std::move(row));
    }
    ownerEvidence->componentsTruncated =
        ownerEvidence->componentCount > ownerEvidence->components.size();
  }

  const RegionFrontierEvidence frontier{componentPartition, ownerConsistency,
                                        unlabeledFaces.size()};
  const auto annotate_frontier = [&](GlobalTopologyPlanError failure) {
    annotate_region_frontier_evidence(
        failure, RegionFrontierFailureStage::RegionConstruction, frontier,
        cutGraph.certificate());
    return failure;
  };

  if (!ownerConsistency.consistent()) {
    const std::size_t component = *ownerConsistency.firstConflictComponent;
    const auto &row = ownerConsistency.components[component];
    GlobalTopologyPlanError failure =
        error(GlobalTopologyPlanErrorCode::UncutFaceComponentOrbitSeedNotUnique);
    failure.sourceFace = row.invalidFace.has_value()
                             ? *row.invalidFace
                             : row.faces.front();
    failure.sourceFaceLocusKind =
        UncutFaceSourceFaceLocusKind::FirstUnlabeledFaceInIterationOrder;
    failure.uncutFaceComponent = component;
    annotate_uncut_face_component_seed_evidence(
        failure, frontier, cutGraph.certificate());
    return failure;
  }

  for (const auto &face : unlabeledFaces) {
    const auto *owner = cutGraph.certificate().find_source_face_owner(face);
    if (owner == nullptr || owner->trace_crossed() ||
        !owner->established() || owner->certifiedFaceOrbits.size() != 1U) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::SourceFaceFragmentOrbitMissing);
      failure.sourceFace = face;
      return annotate_frontier(std::move(failure));
    }
    fragmentOrbits[face].insert(owner->certifiedFaceOrbits.front());
  }

  std::vector<std::vector<authority::SourceFaceTopologyKey>> owned(drafts.size());
  for (const auto &[faceKey, record] : topology.faces) {
    (void)record;
    const auto fragments = fragmentOrbits.find(faceKey);
    if (fragments == fragmentOrbits.end() || fragments->second.empty()) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::SourceFaceFragmentOrbitMissing);
      failure.sourceFace = faceKey;
      return annotate_frontier(std::move(failure));
    }
    for (const std::size_t orbit : fragments->second) {
      const auto draft = draftByOrbit.find(orbit);
      if (draft == draftByOrbit.end()) {
        GlobalTopologyPlanError failure =
            error(GlobalTopologyPlanErrorCode::SourceFaceFragmentOrbitHasNoRegionDraft);
        failure.sourceFace = faceKey;
        return annotate_frontier(std::move(failure));
      }
      owned[draft->second].push_back(faceKey);
    }
  }

  std::vector<GlobalTopologyRegion> regions;
  regions.reserve(drafts.size());
  for (std::size_t index = 0U; index < drafts.size(); ++index) {
    std::sort(owned[index].begin(), owned[index].end());
    owned[index].erase(std::unique(owned[index].begin(), owned[index].end()),
                       owned[index].end());
    if (owned[index].empty()) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::RegionElectedCutComponentEmpty);
      failure.region = make_id<authority::NetworkRegionId>(index, drafts.size());
      return annotate_frontier(std::move(failure));
    }
    regions.push_back(GlobalTopologyRegion{
        make_id<authority::NetworkRegionId>(index, drafts.size()),
        std::move(drafts[index].boundary), std::move(owned[index])});
  }
  return RegionBuildSuccess{std::move(regions), frontier,
                            std::move(arcVisits),
                            std::move(fragmentOrbits)};
}

std::pair<authority::NetworkNodeId, authority::NetworkNodeId>
oriented_arc_nodes(const GlobalTopologyArc &arc,
                   const authority::Orientation orientation) {
  return orientation == authority::Orientation::Forward
             ? std::make_pair(arc.firstNode, arc.secondNode)
             : std::make_pair(arc.secondNode, arc.firstNode);
}

std::optional<GlobalTopologyPlanError> validate_single_boundary_walk(
    const GlobalTopologyRegion &region,
    const std::map<authority::NetworkArcId, const GlobalTopologyArc *> &arcById,
    const RegionBoundaryProvenance provenance,
    bool *closedBeforeEndObserved = nullptr) {
  if (closedBeforeEndObserved != nullptr) *closedBeforeEndObserved = false;
  if (region.boundary.empty()) {
    GlobalTopologyPlanError failure =
        error(GlobalTopologyPlanErrorCode::RegionBoundaryNotSingleWalk);
    failure.region = region.id;
    failure.regionBoundaryWalkReason = RegionBoundaryWalkReason::WalkNotClosed;
    return failure;
  }
  const auto firstArc = arcById.find(region.boundary.front().arc);
  if (firstArc == arcById.end()) {
    GlobalTopologyPlanError failure =
        error(GlobalTopologyPlanErrorCode::RegionBoundaryArcNotOwnedByNetwork);
    failure.region = region.id;
    failure.arc = region.boundary.front().arc;
    return failure;
  }
  const auto firstNodes =
      oriented_arc_nodes(*firstArc->second, region.boundary.front().orientation);
  const authority::NetworkNodeId start = firstNodes.first;
  authority::NetworkNodeId current = firstNodes.second;
  for (std::size_t index = 1U; index < region.boundary.size(); ++index) {
    const auto nextArc = arcById.find(region.boundary[index].arc);
    if (nextArc == arcById.end()) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::RegionBoundaryArcNotOwnedByNetwork);
      failure.region = region.id;
      failure.arc = region.boundary[index].arc;
      return failure;
    }
    const auto next =
        oriented_arc_nodes(*nextArc->second, region.boundary[index].orientation);
    if (current == start) {
      if (closedBeforeEndObserved != nullptr) {
        *closedBeforeEndObserved = true;
      }
      if (provenance == RegionBoundaryProvenance::Unguaranteed) {
        GlobalTopologyPlanError failure =
            error(GlobalTopologyPlanErrorCode::RegionBoundaryNotSingleWalk);
        failure.region = region.id;
        failure.arc = region.boundary[index].arc;
        failure.regionBoundaryWalkReason =
            RegionBoundaryWalkReason::ClosedBeforeEnd;
        return failure;
      }
    }
    if (next.first != current) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::RegionBoundaryNotSingleWalk);
      failure.region = region.id;
      failure.arc = region.boundary[index].arc;
      failure.regionBoundaryWalkReason = RegionBoundaryWalkReason::ArcChainBroken;
      return failure;
    }
    current = next.second;
  }
  if (current != start) {
    GlobalTopologyPlanError failure =
        error(GlobalTopologyPlanErrorCode::RegionBoundaryNotSingleWalk);
    failure.region = region.id;
    failure.arc = region.boundary.front().arc;
    failure.regionBoundaryWalkReason = RegionBoundaryWalkReason::WalkNotClosed;
    return failure;
  }
  return std::nullopt;
}

using RegionCertificateBuildResult =
    std::variant<GlobalTopologyRegionDiscCertificate, GlobalTopologyPlanError>;

// ---------------------------------------------------------------------------
// CLAUDE_FIX_U2 (scratch only). A source face split into several fragments is
// owned by several regions, so a mesh-boundary arc cannot be checked against
// every owning walk. Each boundary sub-edge is instead carried by the one
// region that owns the perimeter piece touching it. Enabled by CLAUDE_FIX_U2.
// CLAUDE_U2_FAULT=kind:arc[:v0,v1,v2] injects one test fault (test only).
// ---------------------------------------------------------------------------
bool claude_u2_enabled() { return std::getenv("CLAUDE_FIX_U2") != nullptr; }

struct ClaudeU2Position {
  std::size_t edge = 0U;
  authority::FieldExactRational offset;
  std::size_t before = 0U;
  std::size_t after = 0U;
};

// Sorts one face's perimeter events by exact position, merges equal positions
// (they must agree) and checks that the orbit labels chain around the boundary.
bool claude_u2_group_perimeter(std::vector<ClaudeU2Position> &events) {
  std::sort(events.begin(), events.end(),
            [](const ClaudeU2Position &lhs, const ClaudeU2Position &rhs) {
              if (lhs.edge != rhs.edge) return lhs.edge < rhs.edge;
              return lhs.offset < rhs.offset;
            });
  std::vector<ClaudeU2Position> grouped;
  for (const auto &event : events) {
    if (!grouped.empty() && grouped.back().edge == event.edge &&
        grouped.back().offset == event.offset) {
      if (grouped.back().before != event.before ||
          grouped.back().after != event.after) {
        return false;
      }
      continue;
    }
    grouped.push_back(event);
  }
  events = std::move(grouped);
  for (std::size_t i = 0U; i < events.size(); ++i) {
    const auto &previous = events[(i + events.size() - 1U) % events.size()];
    if (events[i].before != previous.after) return false;
  }
  return true;
}

// Orbit of the perimeter piece that starts at (edge, offset) of grouped,
// non-empty events: the piece after the event at that position, otherwise the
// piece after the last event before it (cyclically).
std::size_t claude_u2_orbit_from(const std::vector<ClaudeU2Position> &events,
                                 const std::size_t edge,
                                 const authority::FieldExactRational &offset) {
  const ClaudeU2Position *previous = nullptr;
  for (const auto &event : events) {
    if (event.edge == edge && event.offset == offset) return event.after;
    if (event.edge < edge || (event.edge == edge && event.offset < offset)) {
      previous = &event;
    }
  }
  return (previous != nullptr ? previous : &events.back())->after;
}

struct ClaudeU2Stats {
  std::size_t splitFaces = 0U;
  std::size_t boundaryPieces = 0U;
  std::size_t twoArcEdges = 0U;
};

// Piece-aware carriage check. For every mesh-boundary source edge of every face,
// the mandatory arcs on that edge (one per sub-edge) must each be carried exactly
// once, by the walk of the region that owns the perimeter piece next to that
// sub-edge; every piece's region must own the piece's face. Whatever cannot be
// determined from exact positions is refused, never skipped.
std::optional<GlobalTopologyPlanError> claude_u2_carriage_failure(
    const SourceTopologyIndex &topology,
    const FieldAlignedCurveNetwork &network,
    const std::vector<GlobalTopologyArc> &arcs, const FaceWalkResult &walk,
    const std::vector<GlobalTopologyRegion> &regionsInput,
    const std::vector<GlobalTopologyRegion> &regions,
    const std::map<authority::NetworkArcId, std::vector<detail::ArcFaceVisit>>
        &arcVisits,
    const std::map<authority::SourceFaceTopologyKey, std::set<std::size_t>>
        &fragmentOrbits,
    const std::map<authority::NetworkNodeId, NodeLocus> &nodeLoci) {
  const auto fail = [&topology](const GlobalTopologyPlanErrorCode code,
                                const authority::SourceFaceTopologyKey &face,
                                const authority::SourceEdgeTopologyKey *edge,
                                const unsigned int line) {
    GlobalTopologyPlanError failure = error(code, line);
    failure.sourceFace = face;
    if (edge != nullptr) failure.sourceEdge = *edge;
    if (std::getenv("CLAUDE_U2_STATS") != nullptr) {
      std::cerr << "CLAUDE_U2 REFUSE line=" << line
                << " code=" << static_cast<int>(code) << " face="
                << claude_u1_face_text(topology.faces, face) << " edge="
                << (edge != nullptr ? claude_u1_edge_text(*edge) : std::string("-"))
                << '\n';
    }
    return failure;
  };
  const auto contains = [](const std::vector<authority::SourceFaceTopologyKey> &faces,
                           const authority::SourceFaceTopologyKey &face) {
    return std::find(faces.begin(), faces.end(), face) != faces.end();
  };
  // A piece (walk orbit) belongs to the region whose walk is that orbit's boundary.
  std::map<std::size_t, std::size_t> regionByOrbit;
  for (std::size_t index = 0U; index < regionsInput.size(); ++index) {
    if (const auto orbit = region_orbit(regionsInput[index], walk);
        orbit.has_value()) {
      regionByOrbit.emplace(*orbit, index);
    }
  }
  std::map<authority::NetworkArcId, std::vector<std::size_t>> carriers;
  for (std::size_t index = 0U; index < regions.size(); ++index) {
    for (const auto &oriented : regions[index].boundary) {
      carriers[oriented.arc].push_back(index);
    }
  }
  std::map<authority::NetworkArcId, const GlobalTopologyArc *> arcById;
  for (const auto &arc : arcs) arcById.emplace(arc.id, &arc);
  std::map<authority::SourceFaceTopologyKey, std::vector<ClaudeU2Position>>
      perimeters;
  for (const auto &entry : arcVisits) {
    for (const auto &visit : entry.second) {
      if (!visit.cut.has_value()) continue;
      const auto &cut = *visit.cut;
      if (cut.entry.has_value()) {
        perimeters[visit.face].push_back(ClaudeU2Position{
            cut.entry->edge, cut.entry->offset, cut.forwardOrbit,
            cut.reverseOrbit});
      }
      if (cut.exit.has_value()) {
        perimeters[visit.face].push_back(ClaudeU2Position{
            cut.exit->edge, cut.exit->offset, cut.reverseOrbit,
            cut.forwardOrbit});
      }
    }
  }

  ClaudeU2Stats stats;
  for (const auto &[faceKey, record] : topology.faces) {
    const auto fragments = fragmentOrbits.find(faceKey);
    if (fragments == fragmentOrbits.end() || fragments->second.empty()) {
      return fail(GlobalTopologyPlanErrorCode::BoundaryTouchingPieceUndetermined, faceKey, nullptr, __LINE__);
    }
    if (fragments->second.size() > 1U) ++stats.splitFaces;
    auto &positions = perimeters[faceKey];
    if (!claude_u2_group_perimeter(positions)) {
      return fail(GlobalTopologyPlanErrorCode::BoundaryTouchingPieceUndetermined, faceKey, nullptr, __LINE__);
    }
    for (const auto &position : positions) {
      if (fragments->second.count(position.before) == 0U ||
          fragments->second.count(position.after) == 0U) {
        return fail(GlobalTopologyPlanErrorCode::BoundaryTouchingPieceUndetermined, faceKey, nullptr, __LINE__);
      }
    }
    for (const std::size_t orbit : fragments->second) {
      const auto owner = regionByOrbit.find(orbit);
      if (owner == regionByOrbit.end() ||
          !contains(regionsInput[owner->second].sourceFaces, faceKey)) {
        return fail(GlobalTopologyPlanErrorCode::BoundaryArcCarriageViolation, faceKey, nullptr, __LINE__);
      }
    }
    for (std::size_t k = 0U; k < 3U; ++k) {
      const auto &sourceEdge = record.edges[k];
      const auto incident = topology.incidentFaces.find(sourceEdge);
      if (incident == topology.incidentFaces.end() ||
          incident->second.size() != 1U) {
        continue;
      }
      const auto mandatory = std::find_if(
          network.mandatory_edges().begin(), network.mandatory_edges().end(),
          [&](const auto &candidate) {
            return candidate.sourceEdge == sourceEdge;
          });
      if (mandatory == network.mandatory_edges().end()) {
        return fail(GlobalTopologyPlanErrorCode::BoundaryArcCarriageViolation, faceKey, &sourceEdge, __LINE__);
      }
      std::vector<authority::NetworkArcId> onEdge;
      for (const auto &arc : arcs) {
        if (arc.kind == GlobalTopologyArcKind::Mandatory &&
            arc.mandatoryEdge.has_value() &&
            *arc.mandatoryEdge == mandatory->id) {
          onEdge.push_back(arc.id);
        }
      }
      if (onEdge.empty()) {
        return fail(GlobalTopologyPlanErrorCode::BoundaryArcCarriageViolation, faceKey, &sourceEdge, __LINE__);
      }
      // Trace nodes inside the edge are the distinct interior offsets of its events.
      std::vector<authority::FieldExactRational> interior;
      for (const auto &position : positions) {
        if (position.edge == k && !position.offset.is_zero()) {
          interior.push_back(position.offset);
        }
      }
      if (onEdge.size() > 2U || onEdge.size() != interior.size() + 1U) {
        return fail(GlobalTopologyPlanErrorCode::BoundaryTouchingPieceUndetermined, faceKey, &sourceEdge, __LINE__);
      }
      std::vector<std::pair<authority::NetworkArcId, std::size_t>> pieces;
      if (positions.empty()) {
        if (fragments->second.size() != 1U) {
          return fail(GlobalTopologyPlanErrorCode::BoundaryTouchingPieceUndetermined, faceKey, &sourceEdge, __LINE__);
        }
        pieces.emplace_back(onEdge.front(), *fragments->second.begin());
      } else {
        const std::size_t cornerOrbit = claude_u2_orbit_from(
            positions, k, authority::FieldExactRational::from_integer(0));
        if (onEdge.size() == 1U) {
          pieces.emplace_back(onEdge.front(), cornerOrbit);
        } else {
          // Two arcs meet at one trace node inside the edge. The arc that
          // reaches corner k owns the first sub-edge, the one reaching corner
          // k + 1 owns the second. Corners are the source-vertex loci.
          std::optional<authority::NetworkArcId> atCorner;
          std::optional<authority::NetworkArcId> atNextCorner;
          for (const auto arcId : onEdge) {
            const GlobalTopologyArc *arc = arcById.at(arcId);
            for (const auto node : {arc->firstNode, arc->secondNode}) {
              const auto locus = nodeLoci.find(node);
              if (locus == nodeLoci.end() || !locus->second.vertex.has_value()) {
                continue;
              }
              if (*locus->second.vertex == record.vertices[k]) atCorner = arcId;
              if (*locus->second.vertex == record.vertices[(k + 1U) % 3U]) {
                atNextCorner = arcId;
              }
            }
          }
          if (!atCorner.has_value() || !atNextCorner.has_value() ||
              *atCorner == *atNextCorner) {
            return fail(GlobalTopologyPlanErrorCode::BoundaryTouchingPieceUndetermined, faceKey, &sourceEdge, __LINE__);
          }
          pieces.emplace_back(*atCorner, cornerOrbit);
          pieces.emplace_back(*atNextCorner,
                              claude_u2_orbit_from(positions, k, interior.front()));
          ++stats.twoArcEdges;
        }
      }
      for (const auto &[arcId, orbit] : pieces) {
        ++stats.boundaryPieces;
        const auto owner = regionByOrbit.find(orbit);
        if (owner == regionByOrbit.end()) {
          return fail(GlobalTopologyPlanErrorCode::BoundaryTouchingPieceUndetermined, faceKey, &sourceEdge, __LINE__);
        }
        const auto &ownerRegion = regionsInput[owner->second];
        if (!contains(ownerRegion.sourceFaces, faceKey)) {
          return fail(GlobalTopologyPlanErrorCode::BoundaryArcCarriageViolation, faceKey, &sourceEdge, __LINE__);
        }
        const auto carried = carriers.find(arcId);
        if (carried == carriers.end() ||
            carried->second != std::vector<std::size_t>{owner->second}) {
          GlobalTopologyPlanError failure =
              fail(GlobalTopologyPlanErrorCode::BoundaryArcCarriageViolation, faceKey, &sourceEdge, __LINE__);
          if (std::getenv("CLAUDE_U2_STATS") != nullptr) {
            std::cerr << "CLAUDE_U2 CARRIAGE arc=" << arcId.index()
                      << " owner=" << owner->second << " carriers=";
            if (carried != carriers.end()) {
              for (const std::size_t holder : carried->second) {
                std::cerr << holder << ",";
              }
            }
            std::cerr << " networkEdge=" << mandatory->id.index() << '\n';
          }
          failure.arc = arcId;
          failure.region = ownerRegion.id;
          failure.networkEdge = mandatory->id;
          return failure;
        }
      }
    }
  }
  if (std::getenv("CLAUDE_U2_STATS") != nullptr) {
    std::cerr << "CLAUDE_U2 STATS splitFaces=" << stats.splitFaces
              << " boundaryPieces=" << stats.boundaryPieces
              << " twoArcEdges=" << stats.twoArcEdges << '\n';
  }
  return std::nullopt;
}

// Test-only fault (CLAUDE_U2_FAULT=kind:arc[:v0,v1,v2]). drop removes the arc from
// its walk, double repeats it there, move appends it to the next region's walk,
// swap exchanges fwd/rev of the arc's visit in the named face, owners exchanges
// the walks of the two regions owning the named face's first two pieces.
bool claude_u2_inject_fault(
    const SourceTopologyIndex &topology,
    const std::map<authority::SourceFaceTopologyKey, std::set<std::size_t>>
        &fragmentOrbits,
    const std::vector<GlobalTopologyRegion> &regionsInput,
    const FaceWalkResult &walk,
    const std::map<authority::NetworkArcId, std::vector<detail::ArcFaceVisit>>
        &arcVisitsInput,
    std::vector<GlobalTopologyRegion> &regionsOut,
    std::map<authority::NetworkArcId, std::vector<detail::ArcFaceVisit>>
        &arcVisitsOut) {
  const char *environment = std::getenv("CLAUDE_U2_FAULT");
  if (environment == nullptr) return false;
  const std::string spec(environment);
  const auto firstColon = spec.find(':');
  const auto secondColon = spec.find(':', firstColon + 1U);
  const std::string kind = spec.substr(0U, firstColon);
  const std::size_t arcIndex = std::stoul(
      spec.substr(firstColon + 1U, secondColon - firstColon - 1U));
  std::vector<std::size_t> wanted;
  if (secondColon != std::string::npos) {
    std::size_t position = secondColon + 1U;
    while (position < spec.size()) {
      const auto comma = spec.find(',', position);
      wanted.push_back(std::stoul(spec.substr(
          position, comma == std::string::npos ? std::string::npos
                                               : comma - position)));
      if (comma == std::string::npos) break;
      position = comma + 1U;
    }
  }
  const auto faceMatches = [&](const authority::SourceFaceTopologyKey &key) {
    const auto found = topology.faces.find(key);
    if (found == topology.faces.end() || wanted.size() != 3U) return false;
    for (std::size_t i = 0U; i < 3U; ++i) {
      if (static_cast<std::size_t>(found->second.vertices[i].index()) !=
          wanted[i]) {
        return false;
      }
    }
    return true;
  };
  regionsOut = regionsInput;
  arcVisitsOut = arcVisitsInput;
  std::size_t carrier = regionsOut.size();
  std::size_t slot = 0U;
  for (std::size_t r = 0U; r < regionsOut.size() && carrier == regionsOut.size();
       ++r) {
    for (std::size_t i = 0U; i < regionsOut[r].boundary.size(); ++i) {
      if (regionsOut[r].boundary[i].arc.index() == arcIndex) {
        carrier = r;
        slot = i;
        break;
      }
    }
  }
  bool applied = false;
  if ((kind == "drop" || kind == "double" || kind == "move") &&
      carrier != regionsOut.size()) {
    const GlobalTopologyOrientedArc entry = regionsOut[carrier].boundary[slot];
    if (kind != "double") {
      regionsOut[carrier].boundary.erase(
          regionsOut[carrier].boundary.begin() +
          static_cast<std::ptrdiff_t>(slot));
    }
    if (kind == "double") regionsOut[carrier].boundary.push_back(entry);
    if (kind == "move") {
      regionsOut[(carrier + 1U) % regionsOut.size()].boundary.push_back(entry);
    }
    applied = true;
  }
  if (kind == "swap") {
    for (auto &entry : arcVisitsOut) {
      if (entry.first.index() != arcIndex) continue;
      for (auto &visit : entry.second) {
        if (visit.cut.has_value() && faceMatches(visit.face)) {
          std::swap(visit.cut->forwardOrbit, visit.cut->reverseOrbit);
          applied = true;
          break;
        }
      }
      if (applied) break;
    }
  }
  if (kind == "owners") {
    for (const auto &face : topology.faces) {
      if (!faceMatches(face.first)) continue;
      const auto found = fragmentOrbits.find(face.first);
      if (found == fragmentOrbits.end() || found->second.size() < 2U) break;
      std::vector<std::size_t> owners;
      for (const std::size_t orbit : found->second) {
        if (owners.size() == 2U) break;
        for (std::size_t r = 0U; r < regionsInput.size(); ++r) {
          if (region_orbit(regionsInput[r], walk) == orbit) {
            owners.push_back(r);
            break;
          }
        }
      }
      if (owners.size() == 2U) {
        std::swap(regionsOut[owners[0]].boundary, regionsOut[owners[1]].boundary);
        applied = true;
      }
      break;
    }
  }
  std::cerr << "CLAUDE_U2 FAULT " << (applied ? "applied" : "not applied") << ": "
            << spec << '\n';
  return true;
}

RegionCertificateBuildResult build_region_certificate(
    const SourceTopologyIndex &topology,
    const FieldAlignedCurveNetwork &network,
    const SurfaceCutGraph &cutGraph,
    const GlobalTopologyRegion &region, const std::size_t owningOrbit,
    const std::map<authority::NetworkArcId, const GlobalTopologyArc *> &arcById,
    const std::map<authority::NetworkNodeId, NodeLocus> &nodeLoci,
    std::vector<authority::FieldSingularityId> boundarySingularities,
    const FragmentCornerIncidence &fragmentCorners,
    const std::set<authority::SourceVertexId> &candidateVertices,
    const std::set<authority::SourceFaceTopologyKey> &piecewiseFaces) {
  GlobalTopologyRegionDiscCertificate certificate(region.id);
  const SurfaceCutGraphFaceCertificate *actualEmbeddedFace = nullptr;
  std::size_t matchingFaceCertificateCount = 0U;
  for (const auto &faceCertificate : cutGraph.certificate().faces) {
    if (faceCertificate.orbit != owningOrbit) continue;
    ++matchingFaceCertificateCount;
    actualEmbeddedFace = &faceCertificate;
  }
  if (matchingFaceCertificateCount != 1U || actualEmbeddedFace == nullptr ||
      actualEmbeddedFace->boundaryWalkCount != 1U ||
      actualEmbeddedFace->boundaryArcCount != region.boundary.size() ||
      !actualEmbeddedFace->proves_disc_topology()) {
    GlobalTopologyPlanError failure =
        error(GlobalTopologyPlanErrorCode::InvalidRegionCertificateBinding);
    failure.region = region.id;
    return failure;
  }
  certificate.actualEmbeddedFace = *actualEmbeddedFace;

  certificate.boundarySingularities = std::move(boundarySingularities);
  certificate.interiorSingularityFree = true;

  std::set<authority::SourceVertexId> boundaryVertices;
  std::set<authority::NetworkEdgeId> boundaryMandatoryEdges;
  std::set<authority::TraceId> boundaryTraces;
  for (const auto incidence : region.boundary) {
    const auto found = arcById.find(incidence.arc);
    if (found == arcById.end()) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::RegionBoundaryArcNotOwnedByNetwork);
      failure.region = region.id;
      failure.arc = incidence.arc;
      return failure;
    }
    if (found->second->mandatoryEdge.has_value()) {
      boundaryMandatoryEdges.insert(*found->second->mandatoryEdge);
      const auto *mandatory =
          find_mandatory(network, *found->second->mandatoryEdge);
      if (mandatory == nullptr) {
        GlobalTopologyPlanError failure =
            error(GlobalTopologyPlanErrorCode::InvalidNetworkBinding);
        failure.region = region.id;
        failure.arc = incidence.arc;
        return failure;
      }
      const auto addSourceEndpoint = [&](
          const authority::NetworkNodeId node) {
        if (node == mandatory->firstNode) {
          boundaryVertices.insert(mandatory->sourceEdge.first());
        }
        if (node == mandatory->secondNode) {
          boundaryVertices.insert(mandatory->sourceEdge.second());
        }
      };
      addSourceEndpoint(found->second->firstNode);
      addSourceEndpoint(found->second->secondNode);
    }
    if (found->second->cutEdge.has_value()) {
      for (const authority::NetworkNodeId node :
           {found->second->firstNode, found->second->secondNode}) {
        const auto locus = nodeLoci.find(node);
        if (locus == nodeLoci.end()) {
          GlobalTopologyPlanError failure =
              error(GlobalTopologyPlanErrorCode::InvalidCutGraphBinding);
          failure.region = region.id;
          failure.arc = incidence.arc;
          failure.sourceEdge = found->second->cutEdge;
          return failure;
        }
        if (locus->second.vertex.has_value()) {
          boundaryVertices.insert(*locus->second.vertex);
        }
      }
    }
    if (found->second->trace.has_value()) {
      boundaryTraces.insert(*found->second->trace);
    }
  }
  for (const auto &trace : network.candidate_traces()) {
    if (boundaryTraces.count(trace.id) == 0U) continue;
    const auto port = std::find_if(
        network.singularity_ports().begin(), network.singularity_ports().end(),
        [&](const auto &candidate) { return candidate.id == trace.port; });
    if (port == network.singularity_ports().end()) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::InvalidNetworkBinding);
      failure.region = region.id;
      failure.singularity = trace.singularity;
      return failure;
    }
    boundaryVertices.insert(port->sourceVertex);
  }

  // A fragment that reaches the source mesh boundary must expose that same
  // mandatory parent edge on the region walk. This prevents the independent
  // mesh-boundary V_int exclusion below from masking an incomplete walk.
  for (const auto &faceKey : region.sourceFaces) {
    const auto face = topology.faces.find(faceKey);
    if (face == topology.faces.end()) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
      failure.region = region.id;
      failure.sourceFace = faceKey;
      return failure;
    }
    if (piecewiseFaces.count(faceKey) != 0U) continue;
    for (const auto &sourceEdge : face->second.edges) {
      const auto incident = topology.incidentFaces.find(sourceEdge);
      if (incident == topology.incidentFaces.end() ||
          incident->second.size() != 1U) {
        continue;
      }
      const auto mandatory = std::find_if(
          network.mandatory_edges().begin(), network.mandatory_edges().end(),
          [&](const auto &candidate) {
            return candidate.sourceEdge == sourceEdge;
          });
      if (mandatory == network.mandatory_edges().end() ||
          boundaryMandatoryEdges.count(mandatory->id) == 0U) {
        if (std::getenv("CLAUDE_REASON_SITE") != nullptr) {
          std::cerr << "CLAUDE_BOUNDARY_WALK face=[" << face->second.vertices[0].index()
                    << "," << face->second.vertices[1].index() << ","
                    << face->second.vertices[2].index() << "] edge="
                    << sourceEdge.first().index() << "-" << sourceEdge.second().index()
                    << " incident=" << incident->second.size()
                    << " mandatoryFound=" << (mandatory != network.mandatory_edges().end())
                    << " boundaryMandatory="
                    << (mandatory != network.mandatory_edges().end() &&
                        boundaryMandatoryEdges.count(mandatory->id) != 0U)
                    << " regionFaces=" << region.sourceFaces.size() << '\n';
        }
        GlobalTopologyPlanError failure = error(
            GlobalTopologyPlanErrorCode::RegionOwnedBoundaryEdgeMissingFromWalk);
        failure.region = region.id;
        failure.sourceFace = faceKey;
        failure.sourceEdge = sourceEdge;
        if (mandatory != network.mandatory_edges().end()) {
          failure.networkEdge = mandatory->id;
        }
        return failure;
      }
    }
  }

  std::set<authority::SourceVertexId> meshBoundaryVertices;
  for (const auto &[sourceEdge, incident] : topology.incidentFaces) {
    if (incident.size() != 1U) continue;
    meshBoundaryVertices.insert(sourceEdge.first());
    meshBoundaryVertices.insert(sourceEdge.second());
  }

  for (const auto &faceKey : region.sourceFaces) {
    if (topology.faces.find(faceKey) == topology.faces.end()) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
      failure.region = region.id;
      failure.sourceFace = faceKey;
      return failure;
    }
  }

  for (const authority::SourceVertexId vertex : candidateVertices) {
    if (meshBoundaryVertices.count(vertex) != 0U ||
        boundaryVertices.count(vertex) != 0U) {
      continue;
    }
    const auto incident = topology.incidentFacesByVertex.find(vertex);
    if (incident == topology.incidentFacesByVertex.end() ||
        incident->second.empty()) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
      failure.region = region.id;
      failure.sourceVertex = vertex;
      return failure;
    }

    for (const auto &incidentFace : incident->second) {
      const auto cutFace = fragmentCorners.find(incidentFace);
      if (cutFace == fragmentCorners.end()) continue;

      bool hasCornerOwner = false;
      for (const auto &orbitCorners : cutFace->second) {
        if (orbitCorners.second.count(vertex) != 0U) hasCornerOwner = true;
      }
      if (!hasCornerOwner) {
        GlobalTopologyPlanError failure =
            error(GlobalTopologyPlanErrorCode::RegionInteriorVertexCornerOwnerMissing);
        failure.region = region.id;
        failure.sourceFace = incidentFace;
        failure.sourceVertex = vertex;
        return failure;
      }
    }
  }

  return certificate;
}

using RegionCertificatesBuildResult =
    std::variant<std::vector<GlobalTopologyRegionDiscCertificate>,
                 GlobalTopologyPlanError>;

// A validation candidate can claim the union of the complete partition. Its
// exterior arc census is exact, but the union is not an individual region.
// Retain the interior-singularity diagnostic for this invalid claim only.
bool claims_complete_partition_union(
    const GlobalTopologyRegion &region,
    const std::vector<GlobalTopologyRegion> &partition) {
  std::set<authority::SourceFaceTopologyKey> faces;
  std::map<authority::NetworkArcId, std::size_t> arcCounts;
  for (const auto &part : partition) {
    faces.insert(part.sourceFaces.begin(), part.sourceFaces.end());
    for (const auto &incidence : part.boundary) ++arcCounts[incidence.arc];
  }
  if (region.sourceFaces.size() != faces.size() ||
      !std::equal(region.sourceFaces.begin(), region.sourceFaces.end(),
                  faces.begin())) return false;
  std::set<authority::NetworkArcId> exterior;
  for (const auto &[arc, count] : arcCounts) {
    if (count == 1U) exterior.insert(arc);
    else if (count != 2U) return false;
  }
  std::set<authority::NetworkArcId> boundary;
  for (const auto &incidence : region.boundary) {
    if (!boundary.insert(incidence.arc).second) return false;
  }
  return boundary == exterior;
}

RegionCertificatesBuildResult build_region_certificates(
    const SourceTopologyIndex &topology,
    const FieldAlignedCurveNetwork &network,
    const SurfaceCutGraph &cutGraph,
    const CutNodeBindings &cutNodes,
    const std::vector<GlobalTopologyArc> &arcs,
    const FaceWalkResult &walk,
    const std::vector<GlobalTopologyRegion> &regionsInput,
    const std::map<authority::NetworkArcId, std::vector<detail::ArcFaceVisit>>
        &arcVisitsInput,
    const std::map<authority::SourceFaceTopologyKey, std::set<std::size_t>>
        &fragmentOrbits,
    const std::vector<GlobalTopologyRegion> *validationPartition = nullptr) {
  std::vector<GlobalTopologyRegion> faultedRegions;
  std::map<authority::NetworkArcId, std::vector<detail::ArcFaceVisit>>
      faultedVisits;
  const bool faulted = claude_u2_inject_fault(
      topology, fragmentOrbits, regionsInput, walk, arcVisitsInput,
      faultedRegions, faultedVisits);
  const auto &regions = faulted ? faultedRegions : regionsInput;
  const auto &arcVisits = faulted ? faultedVisits : arcVisitsInput;
  if (std::getenv("CLAUDE_U2_OLDSET") != nullptr) {
    std::map<authority::NetworkArcId, std::optional<authority::NetworkEdgeId>>
        mandatoryOfArc;
    for (const auto &arc : arcs) mandatoryOfArc.emplace(arc.id, arc.mandatoryEdge);
    std::size_t oldFirings = 0U;
    for (std::size_t index = 0U; index < regions.size(); ++index) {
      std::set<authority::NetworkEdgeId> carried;
      for (const auto &oriented : regions[index].boundary) {
        const auto found = mandatoryOfArc.find(oriented.arc);
        if (found != mandatoryOfArc.end() && found->second.has_value()) {
          carried.insert(*found->second);
        }
      }
      for (const auto &faceKey : regions[index].sourceFaces) {
        const auto face = topology.faces.find(faceKey);
        if (face == topology.faces.end()) continue;
        for (const auto &sourceEdge : face->second.edges) {
          const auto incident = topology.incidentFaces.find(sourceEdge);
          if (incident == topology.incidentFaces.end() ||
              incident->second.size() != 1U) {
            continue;
          }
          const auto mandatory = std::find_if(
              network.mandatory_edges().begin(),
              network.mandatory_edges().end(), [&](const auto &candidate) {
                return candidate.sourceEdge == sourceEdge;
              });
          if (mandatory == network.mandatory_edges().end() ||
              carried.count(mandatory->id) == 0U) {
            ++oldFirings;
            std::cerr << "CLAUDE_U2 OLDFIRE r=" << index << " face="
                      << claude_u1_face_text(topology.faces, faceKey)
                      << " edge=" << claude_u1_edge_text(sourceEdge) << '\n';
          }
        }
      }
    }
    std::cerr << "CLAUDE_U2 OLDFIRE_TOTAL " << oldFirings << '\n';
  }
  const NodeLocusResult locusBuild = build_node_loci(network, cutNodes);
  if (const auto *failure = std::get_if<GlobalTopologyPlanError>(&locusBuild)) {
    return *failure;
  }
  const auto &nodeLoci =
      std::get<std::map<authority::NetworkNodeId, NodeLocus>>(locusBuild);
  std::map<authority::NetworkArcId, const GlobalTopologyArc *> arcById;
  for (const auto &arc : arcs) {
    if (!arcById.emplace(arc.id, &arc).second) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::RegionBoundaryArcNotOwnedByNetwork);
      failure.arc = arc.id;
      return failure;
    }
  }
  const FragmentCornerBuildResult cornerBuild =
      build_fragment_corner_incidence(topology, network, arcs, arcVisits, fragmentOrbits);
  if (const auto *failure =
          std::get_if<GlobalTopologyPlanError>(&cornerBuild)) {
    return *failure;
  }
  const auto &fragmentCorners =
      std::get<FragmentCornerIncidence>(cornerBuild);
  std::vector<GlobalTopologyRegionDiscCertificate> certificates;
  certificates.reserve(regions.size());
  if (std::getenv("CLAUDE_U1") != nullptr) {
    for (const auto &[faceKey, record] : topology.faces) {
      std::string line = "CLAUDE_U1 FACEDEF face=" +
                         claude_u1_face_text(topology.faces, faceKey);
      for (std::size_t k = 0U; k < 3U; ++k) {
        line += " e" + std::to_string(k) + "=" + claude_u1_edge_text(record.edges[k]);
      }
      std::cerr << line << '\n';
    }
    for (const auto &[faceKey, orbits] : fragmentOrbits) {
      std::string line = "CLAUDE_U1 FRAG face=" +
                         claude_u1_face_text(topology.faces, faceKey) + " orbits=";
      for (const std::size_t orbit : orbits) line += std::to_string(orbit) + ",";
      std::cerr << line << '\n';
    }
    for (const auto &mandatory : network.mandatory_edges()) {
      std::cerr << "CLAUDE_U1 MANDATORY edge=" << claude_u1_edge_text(mandatory.sourceEdge)
                << '\n';
    }
    for (const auto &arc : arcs) {
      if (arc.kind == GlobalTopologyArcKind::Cut && arc.cutEdge.has_value()) {
        std::cerr << "CLAUDE_U1 CUTARC arc=" << arc.id.index()
                  << " edge=" << claude_u1_edge_text(*arc.cutEdge) << '\n';
      }
    }
    for (const auto &arc : arcs) {
      if (arc.kind == GlobalTopologyArcKind::Mandatory && arc.mandatoryEdge.has_value()) {
        std::string edgeName = "?";
        for (const auto &mandatory : network.mandatory_edges()) {
          const bool same = !(mandatory.id < *arc.mandatoryEdge) &&
                            !(*arc.mandatoryEdge < mandatory.id);
          if (same) edgeName = claude_u1_edge_text(mandatory.sourceEdge);
        }
        std::cerr << "CLAUDE_U1 MANDARC arc=" << arc.id.index() << " edge=" << edgeName << '\n';
      }
    }
    for (std::size_t r = 0U; r < regions.size(); ++r) {
      const auto regionOrbit = region_orbit(regions[r], walk);
      std::cerr << "CLAUDE_U1 REGION r=" << r << " orbit="
                << (regionOrbit.has_value() ? std::to_string(*regionOrbit) : std::string("-"))
                << " faces=" << regions[r].sourceFaces.size()
                << " boundary=" << regions[r].boundary.size() << '\n';
      for (const auto &oriented : regions[r].boundary) {
        std::cerr << "CLAUDE_U1 RBOUND r=" << r << " arc=" << oriented.arc.index()
                  << " orient="
                  << (oriented.orientation == authority::Orientation::Forward ? "F" : "R")
                  << '\n';
      }
      for (const auto &faceKey : regions[r].sourceFaces) {
        std::cerr << "CLAUDE_U1 OWNED r=" << r << " face="
                  << claude_u1_face_text(topology.faces, faceKey) << '\n';
      }
    }
  }
  if (std::getenv("CLAUDE_U2_STATS") != nullptr) {
    for (std::size_t index = 0U; index < regions.size(); ++index) {
      const auto orbit = region_orbit(regions[index], walk);
      std::cerr << "CLAUDE_U2 REGIONDISC r=" << index << " orbit="
                << (orbit.has_value() ? std::to_string(*orbit) : std::string("-"))
                << " walkLen=" << regions[index].boundary.size();
      for (const auto &faceCertificate : cutGraph.certificate().faces) {
        if (orbit.has_value() && faceCertificate.orbit == *orbit) {
          std::cerr << " proves=" << faceCertificate.proves_disc_topology()
                    << " walks=" << faceCertificate.boundaryWalkCount
                    << " arcs=" << faceCertificate.boundaryArcCount;
        }
      }
      std::cerr << '\n';
    }
  }
  std::set<authority::SourceFaceTopologyKey> piecewiseFaces;
  if (claude_u2_enabled()) {
    for (const auto &[faceKey, orbits] : fragmentOrbits) {
      if (orbits.size() > 1U) piecewiseFaces.insert(faceKey);
    }
    if (const auto failure = claude_u2_carriage_failure(
            topology, network, arcs, walk, regionsInput, regions,
            arcVisits, fragmentOrbits, nodeLoci);
        failure.has_value()) {
      return *failure;
    }
  }
  for (const auto &region : regions) {
    const auto orbit = region_orbit(region, walk);
    const RegionBoundaryProvenance boundaryProvenance =
        orbit.has_value() ? RegionBoundaryProvenance::FaceWalkOrbit
                          : RegionBoundaryProvenance::Unguaranteed;
    bool closedBeforeEndObserved = false;
    if (const auto failure = validate_single_boundary_walk(
            region, arcById, boundaryProvenance, &closedBeforeEndObserved);
        failure.has_value()) {
      return *failure;
    }
    const auto annotate_boundary_walk_evidence =
        [&](GlobalTopologyPlanError failure) {
          if (closedBeforeEndObserved &&
              !failure.regionBoundaryWalkReason.has_value()) {
            failure.regionBoundaryWalkReason =
                RegionBoundaryWalkReason::ClosedBeforeEnd;
          }
          return failure;
        };
    if (validationPartition != nullptr && regions.size() == 1U &&
        validationPartition->size() > 1U &&
        claims_complete_partition_union(region, *validationPartition)) {
      std::set<authority::SourceVertexId> unionVertices;
      for (const auto &part : *validationPartition) {
        const auto partOrbit = region_orbit(part, walk);
        if (!partOrbit.has_value()) {
          GlobalTopologyPlanError failure = rotation_error(
              RotationSystemInconsistencyReason::RegionOrbitMissing);
          failure.region = part.id;
          return annotate_boundary_walk_evidence(std::move(failure));
        }
        const auto corners = region_corner_vertices(
            topology, part, *partOrbit, fragmentCorners);
        if (const auto *failure = std::get_if<GlobalTopologyPlanError>(&corners)) {
          return annotate_boundary_walk_evidence(*failure);
        }
        const auto &vertices =
            std::get<std::set<authority::SourceVertexId>>(corners);
        unionVertices.insert(vertices.begin(), vertices.end());
      }
      const auto singularities = validate_region_interior_singularities(
          network.singularity_ports(), region, arcById, unionVertices);
      if (const auto *failure = std::get_if<GlobalTopologyPlanError>(&singularities)) {
        return annotate_boundary_walk_evidence(*failure);
      }
      // The complete partition union is not a valid individual orbit, even
      // when it contains no interior singularity.
      GlobalTopologyPlanError failure =
          rotation_error(RotationSystemInconsistencyReason::RegionOrbitMissing);
      failure.region = region.id;
      return annotate_boundary_walk_evidence(std::move(failure));
    }
    if (!orbit.has_value()) {
      GlobalTopologyPlanError failure =
          rotation_error(RotationSystemInconsistencyReason::RegionOrbitMissing);
      failure.region = region.id;
      return annotate_boundary_walk_evidence(std::move(failure));
    }
    const auto corners = region_corner_vertices(topology, region, *orbit,
                                                fragmentCorners);
    if (const auto *failure = std::get_if<GlobalTopologyPlanError>(&corners)) {
      return annotate_boundary_walk_evidence(*failure);
    }
    const auto &candidateVertices =
        std::get<std::set<authority::SourceVertexId>>(corners);
    const auto singularities = validate_region_interior_singularities(
        network.singularity_ports(), region, arcById, candidateVertices);
    if (const auto *failure = std::get_if<GlobalTopologyPlanError>(&singularities)) {
      return annotate_boundary_walk_evidence(*failure);
    }
    const auto built = build_region_certificate(
        topology, network, cutGraph, region, *orbit, arcById, nodeLoci,
        std::get<std::vector<authority::FieldSingularityId>>(singularities),
        fragmentCorners, candidateVertices, piecewiseFaces);
    if (const auto *failure = std::get_if<GlobalTopologyPlanError>(&built)) {
      return annotate_boundary_walk_evidence(*failure);
    }
    certificates.push_back(std::get<GlobalTopologyRegionDiscCertificate>(built));
  }
  return certificates;
}

void canonicalize_candidate(GlobalTopologyPlanCandidate &candidate) {
  std::sort(candidate.arcs.begin(), candidate.arcs.end(), [](const auto &lhs,
                                                             const auto &rhs) {
    return lhs.id < rhs.id;
  });
  for (auto &rotation : candidate.rotations) {
    canonicalize_cycle(rotation.counterClockwise);
  }
  std::sort(candidate.rotations.begin(), candidate.rotations.end(),
            [](const auto &lhs, const auto &rhs) { return lhs.node < rhs.node; });
  for (auto &region : candidate.regions) {
    canonicalize_cycle(region.boundary);
    std::sort(region.sourceFaces.begin(), region.sourceFaces.end());
  }
  std::sort(candidate.regions.begin(), candidate.regions.end(),
            [](const auto &lhs, const auto &rhs) { return lhs.id < rhs.id; });
  for (auto &certificate : candidate.regionCertificates) {
    std::sort(certificate.boundarySingularities.begin(),
              certificate.boundarySingularities.end());
    certificate.boundarySingularities.erase(
        std::unique(certificate.boundarySingularities.begin(),
                    certificate.boundarySingularities.end()),
        certificate.boundarySingularities.end());
  }
  std::sort(candidate.regionCertificates.begin(), candidate.regionCertificates.end(),
            [](const auto &lhs, const auto &rhs) { return lhs.region < rhs.region; });
}

std::uint64_t candidate_semantic_digest(
    const GlobalTopologyPlanCandidate &candidate,
    const FieldAlignedCurveNetwork &network) noexcept {
  std::uint64_t hash = kFnvOffset;
  hash_consume(hash, candidate.sourceDigest);
  // cutGraphDigest and network.semantic_digest() are semantic identities.
  // Exact network/atlas provenance lives in candidate.networkDigest, while
  // exact cut-graph provenance remains on SurfaceCutGraph::provenance_digest().
  hash_consume(hash, candidate.cutGraphDigest);
  hash_consume(hash, network.semantic_digest());
  hash_consume(hash, candidate.arcs.size());
  for (const auto &arc : candidate.arcs) {
    hash_id(hash, arc.id);
    hash_consume(hash, static_cast<std::uint64_t>(arc.kind));
    hash_id(hash, arc.firstNode);
    hash_id(hash, arc.secondNode);
    hash_consume(hash, arc.mandatoryEdge.has_value());
    if (arc.mandatoryEdge.has_value()) hash_id(hash, *arc.mandatoryEdge);
    hash_consume(hash, arc.trace.has_value());
    if (arc.trace.has_value()) hash_id(hash, *arc.trace);
    hash_consume(hash, arc.cutEdge.has_value());
    if (arc.cutEdge.has_value()) hash_edge(hash, *arc.cutEdge);
    hash_consume(hash, arc.firstSegment);
    hash_consume(hash, arc.onePastLastSegment);
    hash_consume(hash, arc.sourceFaces.size());
    for (const auto &face : arc.sourceFaces) hash_face(hash, face);
    hash_exact_source_path(hash, arc.sourcePath);
  }
  hash_consume(hash, candidate.rotations.size());
  for (const auto &rotation : candidate.rotations) {
    hash_id(hash, rotation.node);
    hash_consume(hash, rotation.counterClockwise.size());
    for (const auto incidence : rotation.counterClockwise) {
      hash_id(hash, incidence.arc);
      hash_consume(hash, static_cast<std::uint64_t>(incidence.orientation));
    }
  }
  hash_consume(hash, candidate.regions.size());
  for (const auto &region : candidate.regions) {
    hash_id(hash, region.id);
    hash_consume(hash, region.boundary.size());
    for (const auto incidence : region.boundary) {
      hash_id(hash, incidence.arc);
      hash_consume(hash, static_cast<std::uint64_t>(incidence.orientation));
    }
    hash_consume(hash, region.sourceFaces.size());
    for (const auto &face : region.sourceFaces) hash_face(hash, face);
  }
  hash_consume(hash, candidate.regionCertificates.size());
  for (const auto &certificate : candidate.regionCertificates) {
    hash_id(hash, certificate.region);
    hash_consume(hash, certificate.actualEmbeddedFace.orbit);
    hash_consume(hash, certificate.actualEmbeddedFace.boundaryWalkCount);
    hash_consume(hash, certificate.actualEmbeddedFace.boundaryArcCount);
    hash_consume(hash, certificate.actualEmbeddedFace.discTopologyEstablished);
    hash_consume(hash,
                 certificate.actualEmbeddedFace.boundaryAnchorArc.has_value());
    if (certificate.actualEmbeddedFace.boundaryAnchorArc.has_value())
      hash_id(hash, *certificate.actualEmbeddedFace.boundaryAnchorArc);
    hash_consume(hash, static_cast<std::uint64_t>(
                           certificate.actualEmbeddedFace.boundaryAnchorOrientation));
    hash_consume(hash, certificate.interiorSingularityFree);
    hash_consume(hash, certificate.boundarySingularities.size());
    for (const auto singularity : certificate.boundarySingularities) {
      hash_id(hash, singularity);
    }
  }
  return hash;
}

using CandidateBuildResult =
    std::variant<GlobalTopologyPlanCandidate, GlobalTopologyPlanError>;

CandidateBuildResult canonical_candidate(
    const Eigen::MatrixXi &sourceFaces, const std::size_t sourceVertexCount,
    const SourceTopologyRegions &sourceAuthority,
    const FieldAlignedCurveNetwork &network,
    const SurfaceCutGraph &cutGraph) {
  if (network.source_digest() == 0U) {
    return error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
  }
  if (!cutGraph.certificate().proves_embedded_cellularity() ||
      cutGraph.source_digest() != network.source_digest() ||
      cutGraph.network_digest() != network.semantic_digest()) {
    return error(GlobalTopologyPlanErrorCode::InvalidCutGraphBinding);
  }

  const auto embeddedBuild = build_embedded_graph_topology(
      sourceFaces, sourceVertexCount, sourceAuthority, network,
      cutGraph.cut_edges());
  if (const auto *failure =
          std::get_if<GlobalTopologyPlanError>(&embeddedBuild)) {
    return *failure;
  }
  const auto &embedded = std::get<EmbeddedGraphTopology>(embeddedBuild);

  TraceFragmentOwnerEvidenceDiagnostic ownerEvidence;
  const auto has_owner_deficit = [&]() {
    return std::any_of(ownerEvidence.faces.begin(), ownerEvidence.faces.end(),
                       [](const auto &face) { return face.ownerDeficit != 0U; });
  };
  const auto annotate_owner_evidence = [&](GlobalTopologyPlanError failure) {
    const auto &census = cutGraph.certificate();
    failure.embeddedGraphEulerCensusComplete = true;
    failure.embeddedGraphNodeCount = census.vertexCount;
    failure.embeddedGraphArcCount = census.edgeCount;
    failure.embeddedGraphFaceWalkOrbitCount = census.totalOrbitCount;
    failure.embeddedGraphComponentCount = census.graphComponentCount;
    failure.embeddedGraphSourceEulerCharacteristic =
        census.sourceEulerCharacteristic;
    failure.embeddedGraphEulerResidual =
        static_cast<std::int64_t>(census.vertexCount) -
        static_cast<std::int64_t>(census.edgeCount) +
        static_cast<std::int64_t>(census.totalOrbitCount) -
        static_cast<std::int64_t>(census.sourceEulerCharacteristic);
    // The high-side mismatch keeps the byte-identical CB20 failure envelope.
    // Low-side evidence is observational and follows only later failures.
    if (failure.code !=
            GlobalTopologyPlanErrorCode::TraceCutFaceFragmentCountMismatch &&
        (has_owner_deficit() ||
         failure.code ==
             GlobalTopologyPlanErrorCode::UncutFaceComponentOrbitSeedNotUnique ||
         failure.code ==
             GlobalTopologyPlanErrorCode::RegionSourceFaceOwningFragmentMissing)) {
      failure.fragmentOwnerEvidence = ownerEvidence;
    }
    return failure;
  };
  const RegionBuildResult regionBuild = build_regions(
      embedded.sourceTopology, sourceAuthority, network, cutGraph,
      embedded.arcs, embedded.faceWalk, &ownerEvidence);
  if (const auto *failure = std::get_if<GlobalTopologyPlanError>(&regionBuild)) {
    return annotate_owner_evidence(*failure);
  }

  const auto &regionSuccess = std::get<RegionBuildSuccess>(regionBuild);
  GlobalTopologyPlanCandidate candidate;
  candidate.arcs = embedded.arcs;
  candidate.rotations = embedded.rotations;
  candidate.regions = regionSuccess.regions;
  const RegionCertificatesBuildResult certificateBuild =
      build_region_certificates(
          embedded.sourceTopology, network, cutGraph, embedded.cutNodes,
          candidate.arcs, embedded.faceWalk, candidate.regions,
          regionSuccess.arcVisits,
          regionSuccess.fragmentOrbits);
  if (const auto *failure =
          std::get_if<GlobalTopologyPlanError>(&certificateBuild)) {
    GlobalTopologyPlanError annotated = *failure;
    annotate_region_frontier_evidence(
        annotated, RegionFrontierFailureStage::RegionCertification,
        regionSuccess.frontier, cutGraph.certificate(), &candidate.regions);
    return annotate_owner_evidence(std::move(annotated));
  }
  candidate.regionCertificates =
      std::get<std::vector<GlobalTopologyRegionDiscCertificate>>(certificateBuild);
  candidate.sourceDigest = network.source_digest();
  candidate.networkDigest = network_binding_digest(network);
  candidate.cutGraphDigest = cutGraph.semantic_digest();
  candidate.regionFrontierEvidence = make_region_frontier_evidence_diagnostic(
      regionSuccess.frontier, cutGraph.certificate());
  candidate.fragmentOwnerEvidence = std::move(ownerEvidence);
  canonicalize_candidate(candidate);
  return candidate;
}

std::optional<GlobalTopologyPlanError> validate_candidate_structure(
    const Eigen::MatrixXi &sourceFaces, const std::size_t sourceVertexCount,
    const SourceTopologyRegions &sourceAuthority,
    const FieldAlignedCurveNetwork &network,
    const SurfaceCutGraph &cutGraph,
    GlobalTopologyPlanCandidate &candidate) {
  const auto topology =
      build_source_index(sourceFaces, sourceVertexCount, sourceAuthority);
  if (!topology.has_value() || candidate.sourceDigest != network.source_digest()) {
    return error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
  }
  if (candidate.networkDigest != network_binding_digest(network)) {
    return error(GlobalTopologyPlanErrorCode::InvalidNetworkBinding);
  }
  if (candidate.cutGraphDigest != cutGraph.semantic_digest() ||
      !cutGraph.certificate().proves_cellularity()) {
    return error(GlobalTopologyPlanErrorCode::InvalidCutGraphBinding);
  }
  canonicalize_candidate(candidate);

  std::map<authority::NetworkArcId, const GlobalTopologyArc *> arcById;
  for (const auto &arc : candidate.arcs) {
    if (!arcById.emplace(arc.id, &arc).second) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::RegionBoundaryArcNotOwnedByNetwork);
      failure.arc = arc.id;
      return failure;
    }
    if (!authority::exact_source_path_is_canonical(arc.sourcePath)) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
      failure.arc = arc.id;
      return failure;
    }
    if (arc.kind == GlobalTopologyArcKind::Trace) {
      const auto binding = source_piece_binding_failure(
          arc.sourceFaces, arc.sourcePieceCounts, arc.sourcePath);
      if (binding.has_value()) {
        GlobalTopologyPlanError failure =
            error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
        failure.arc = arc.id;
        if (binding->segment.has_value()) {
          failure.sourceFace = arc.sourceFaces[*binding->segment];
        }
        return failure;
      }
    } else {
      if (arc.sourcePath.size() != 1U || !arc.sourcePieceCounts.empty()) {
        GlobalTopologyPlanError failure =
            error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
        failure.arc = arc.id;
        return failure;
      }
      const auto *edgeSupport = std::get_if<authority::SourceEdgeSupport>(
          &arc.sourcePath.front().carrier);
      if (edgeSupport == nullptr) {
        GlobalTopologyPlanError failure =
            error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
        failure.arc = arc.id;
        return failure;
      }
      if (arc.kind == GlobalTopologyArcKind::Cut) {
        if (!arc.cutEdge.has_value() || edgeSupport->edge != *arc.cutEdge) {
          GlobalTopologyPlanError failure =
              error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
          failure.arc = arc.id;
          failure.sourceEdge = arc.cutEdge;
          return failure;
        }
      } else {
        if (!arc.mandatoryEdge.has_value()) {
          GlobalTopologyPlanError failure =
              error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
          failure.arc = arc.id;
          return failure;
        }
        const auto mandatory = std::find_if(
            network.mandatory_edges().begin(), network.mandatory_edges().end(),
            [&](const FieldAlignedMandatoryEdge &edge) {
              return edge.id == *arc.mandatoryEdge;
            });
        if (mandatory == network.mandatory_edges().end() ||
            edgeSupport->edge != mandatory->sourceEdge) {
          GlobalTopologyPlanError failure =
              error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
          failure.arc = arc.id;
          if (mandatory != network.mandatory_edges().end()) {
            failure.sourceEdge = mandatory->sourceEdge;
          }
          return failure;
        }
      }
    }
  }
  for (const auto &region : candidate.regions) {
    if (region.sourceFaces.empty()) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::RegionCoversNoSourceFace);
      failure.region = region.id;
      return failure;
    }
    for (const auto incidence : region.boundary) {
      if (arcById.count(incidence.arc) == 0U) {
        GlobalTopologyPlanError failure = error(
            GlobalTopologyPlanErrorCode::RegionBoundaryArcNotOwnedByNetwork);
        failure.region = region.id;
        failure.arc = incidence.arc;
        return failure;
      }
    }
  }

  // sourceFaces is the public support key for one fragment in this region;
  // the owning orbit is implicit in the region boundary. A crossed source face
  // therefore appears in more than one region by design. Structural validation
  // checks total source support here, then the canonical reconstruction below
  // proves the exact (SourceFaceTopologyKey, orbit) fragment assignment.
  std::set<authority::SourceFaceTopologyKey> coveredFaces;
  for (const auto &region : candidate.regions) {
    for (const auto &face : region.sourceFaces) {
      if (topology->faces.count(face) == 0U) {
        GlobalTopologyPlanError failure =
            error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
        failure.sourceFace = face;
        return failure;
      }
      coveredFaces.insert(face);
    }
  }
  for (const auto &[face, record] : topology->faces) {
    (void)record;
    if (coveredFaces.count(face) == 0U) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::RegionSourceFaceUnowned);
      failure.sourceFace = face;
      return failure;
    }
  }

  const CandidateBuildResult canonical = canonical_candidate(
      sourceFaces, sourceVertexCount, sourceAuthority, network, cutGraph);
  if (const auto *failure = std::get_if<GlobalTopologyPlanError>(&canonical)) {
    return *failure;
  }
  GlobalTopologyPlanCandidate wanted =
      std::get<GlobalTopologyPlanCandidate>(canonical);
  canonicalize_candidate(wanted);

  bool canonicalRegionBoundaries =
      candidate.regions.size() == wanted.regions.size();
  if (canonicalRegionBoundaries) {
    for (std::size_t index = 0U; index < candidate.regions.size(); ++index) {
      if (candidate.regions[index].id != wanted.regions[index].id ||
          candidate.regions[index].boundary != wanted.regions[index].boundary) {
        canonicalRegionBoundaries = false;
        break;
      }
    }
  }
  if (canonicalRegionBoundaries) {
    for (std::size_t index = 0U; index < candidate.regions.size(); ++index) {
      // Exact canonical fragment ownership is part of the immutable construction
      // contract. The region identifies the orbit, so each sourceFaces element is
      // one (SourceFaceTopologyKey, orbit) fragment key.
      if (candidate.regions[index].sourceFaces !=
          wanted.regions[index].sourceFaces) {
        for (const auto &face : wanted.regions[index].sourceFaces) {
          if (!std::binary_search(candidate.regions[index].sourceFaces.begin(),
                                  candidate.regions[index].sourceFaces.end(),
                                  face)) {
            GlobalTopologyPlanError failure =
                error(GlobalTopologyPlanErrorCode::RegionSourceFaceUnowned);
            failure.sourceFace = face;
            failure.region = wanted.regions[index].id;
            return failure;
          }
        }
        for (const auto &face : candidate.regions[index].sourceFaces) {
          if (!std::binary_search(wanted.regions[index].sourceFaces.begin(),
                                  wanted.regions[index].sourceFaces.end(),
                                  face)) {
            GlobalTopologyPlanError failure = error(
                GlobalTopologyPlanErrorCode::RegionSourceFaceMultiplyOwned);
            failure.sourceFace = face;
            failure.region = candidate.regions[index].id;
            return failure;
          }
        }
        const auto duplicate = std::adjacent_find(
            candidate.regions[index].sourceFaces.begin(),
            candidate.regions[index].sourceFaces.end());
        if (duplicate != candidate.regions[index].sourceFaces.end()) {
          GlobalTopologyPlanError failure = error(
              GlobalTopologyPlanErrorCode::RegionSourceFaceMultiplyOwned);
          failure.sourceFace = *duplicate;
          failure.region = candidate.regions[index].id;
          return failure;
        }
        return error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
      }
    }
  }

  const auto validationCutNodes =
      build_cut_node_bindings(network, cutGraph.cut_edges());
  if (const auto *failure =
          std::get_if<GlobalTopologyPlanError>(&validationCutNodes)) {
    return *failure;
  }
  const auto validationFaceWalk =
      walk_graph_faces(candidate.arcs, candidate.rotations);
  if (const auto *failure =
          std::get_if<GlobalTopologyPlanError>(&validationFaceWalk)) {
    return *failure;
  }
  // Validation reconstructs the same exact visit and fragment ownership
  // evidence for the supplied candidate before checking certificates.
  const auto validationRegions = build_regions(
      *topology, sourceAuthority, network, cutGraph, candidate.arcs,
      std::get<FaceWalkResult>(validationFaceWalk), nullptr);
  if (const auto *failure =
          std::get_if<GlobalTopologyPlanError>(&validationRegions)) {
    return *failure;
  }
  const auto &validationEvidence =
      std::get<RegionBuildSuccess>(validationRegions);
  const RegionCertificatesBuildResult certificateBuild =
      build_region_certificates(
          *topology, network, cutGraph,
          std::get<CutNodeBindings>(validationCutNodes), candidate.arcs,
          std::get<FaceWalkResult>(validationFaceWalk), candidate.regions,
          validationEvidence.arcVisits,
          validationEvidence.fragmentOrbits, &validationEvidence.regions);
  if (const auto *failure =
          std::get_if<GlobalTopologyPlanError>(&certificateBuild)) {
    return *failure;
  }
  auto expectedCertificates =
      std::get<std::vector<GlobalTopologyRegionDiscCertificate>>(certificateBuild);
  std::sort(expectedCertificates.begin(), expectedCertificates.end(),
            [](const auto &lhs, const auto &rhs) { return lhs.region < rhs.region; });
  if (candidate.regionCertificates.size() != expectedCertificates.size()) {
    GlobalTopologyPlanError failure =
        error(GlobalTopologyPlanErrorCode::InvalidRegionCertificateBinding);
    if (!candidate.regionCertificates.empty()) {
      failure.region = candidate.regionCertificates.front().region;
    } else if (!candidate.regions.empty()) {
      failure.region = candidate.regions.front().id;
    }
    return failure;
  }
  for (std::size_t index = 0U; index < expectedCertificates.size(); ++index) {
    if (candidate.regionCertificates[index] != expectedCertificates[index]) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::InvalidRegionCertificateBinding);
      failure.region = expectedCertificates[index].region;
      return failure;
    }
  }

  for (const auto &mandatory : network.mandatory_edges()) {
    std::vector<authority::NetworkArcId> pieces;
    for (const auto &candidateArc : candidate.arcs) {
      if (candidateArc.kind == GlobalTopologyArcKind::Mandatory &&
          candidateArc.mandatoryEdge == mandatory.id) {
        pieces.push_back(candidateArc.id);
      }
    }
    if (pieces.empty()) {
      GlobalTopologyPlanError failure = error(
          GlobalTopologyPlanErrorCode::MandatoryEdgeNotOnAnyRegionBoundary);
      failure.networkEdge = mandatory.id;
      failure.sourceEdge = mandatory.sourceEdge;
      return failure;
    }
    for (const authority::NetworkArcId piece : pieces) {
      const bool represented = std::any_of(
          candidate.regions.begin(), candidate.regions.end(),
          [&](const auto &region) {
            return std::any_of(region.boundary.begin(), region.boundary.end(),
                               [&](const auto incidence) {
                                 return incidence.arc == piece;
                               });
          });
      if (!represented) {
        GlobalTopologyPlanError failure = error(
            GlobalTopologyPlanErrorCode::MandatoryEdgeNotOnAnyRegionBoundary);
        failure.networkEdge = mandatory.id;
        failure.sourceEdge = mandatory.sourceEdge;
        failure.arc = piece;
        return failure;
      }
    }
  }

  if (candidate.arcs != wanted.arcs) {
    GlobalTopologyPlanError failure =
        error(GlobalTopologyPlanErrorCode::RegionBoundaryArcNotOwnedByNetwork);
    if (!candidate.arcs.empty()) failure.arc = candidate.arcs.front().id;
    return failure;
  }
  if (candidate.rotations != wanted.rotations) {
    GlobalTopologyPlanError failure =
        rotation_error(RotationSystemInconsistencyReason::CandidateRotationSystemMismatch);
    if (!candidate.rotations.empty()) {
      failure.arc = candidate.rotations.front().counterClockwise.empty()
                        ? std::optional<authority::NetworkArcId>{}
                        : std::optional<authority::NetworkArcId>{
                              candidate.rotations.front().counterClockwise.front().arc};
    }
    return failure;
  }
  if (candidate.regions.size() != wanted.regions.size()) {
    return error(GlobalTopologyPlanErrorCode::RegionBoundaryNotSingleWalk);
  }
  for (std::size_t index = 0U; index < candidate.regions.size(); ++index) {
    if (candidate.regions[index].id != wanted.regions[index].id ||
        candidate.regions[index].boundary != wanted.regions[index].boundary) {
      GlobalTopologyPlanError failure =
          error(GlobalTopologyPlanErrorCode::RegionBoundaryNotSingleWalk);
      failure.region = candidate.regions[index].id;
      if (!candidate.regions[index].boundary.empty()) {
        failure.arc = candidate.regions[index].boundary.front().arc;
      }
      return failure;
    }
    // Exact canonical fragment ownership is part of the immutable construction
    // contract. The region identifies the orbit, so each sourceFaces element is
    // one (SourceFaceTopologyKey, orbit) fragment key.
    if (candidate.regions[index].sourceFaces !=
        wanted.regions[index].sourceFaces) {
      for (const auto &face : wanted.regions[index].sourceFaces) {
        if (!std::binary_search(candidate.regions[index].sourceFaces.begin(),
                                candidate.regions[index].sourceFaces.end(),
                                face)) {
          GlobalTopologyPlanError failure =
              error(GlobalTopologyPlanErrorCode::RegionSourceFaceUnowned);
          failure.sourceFace = face;
          failure.region = wanted.regions[index].id;
          return failure;
        }
      }
      for (const auto &face : candidate.regions[index].sourceFaces) {
        if (!std::binary_search(wanted.regions[index].sourceFaces.begin(),
                                wanted.regions[index].sourceFaces.end(),
                                face)) {
          GlobalTopologyPlanError failure = error(
              GlobalTopologyPlanErrorCode::RegionSourceFaceMultiplyOwned);
          failure.sourceFace = face;
          failure.region = candidate.regions[index].id;
          return failure;
        }
      }
      const auto duplicate = std::adjacent_find(
          candidate.regions[index].sourceFaces.begin(),
          candidate.regions[index].sourceFaces.end());
      if (duplicate != candidate.regions[index].sourceFaces.end()) {
        GlobalTopologyPlanError failure = error(
            GlobalTopologyPlanErrorCode::RegionSourceFaceMultiplyOwned);
        failure.sourceFace = *duplicate;
        failure.region = candidate.regions[index].id;
        return failure;
      }
      return error(GlobalTopologyPlanErrorCode::InvalidSourceBinding);
    }
  }
  return std::nullopt;
}

} // namespace
} // namespace directional::geometry::global_topology_plan_detail

namespace directional::geometry {

GlobalTopologyPlanBuildResult GlobalTopologyPlan::make(
    const Eigen::MatrixXi &sourceFaces, const std::size_t sourceVertexCount,
    const SourceTopologyRegions &sourceAuthority,
    const FieldAlignedCurveNetwork &network,
    const SurfaceCutGraph &cutGraph) {
  const auto canonical = global_topology_plan_detail::canonical_candidate(
      sourceFaces, sourceVertexCount, sourceAuthority, network, cutGraph);
  if (const auto *failure =
          std::get_if<GlobalTopologyPlanError>(&canonical)) {
    return GlobalTopologyPlanBuildResult(*failure);
  }
  return make_from_candidate(
      sourceFaces, sourceVertexCount, sourceAuthority, network, cutGraph,
      std::get<GlobalTopologyPlanCandidate>(canonical));
}

GlobalTopologyPlanBuildResult GlobalTopologyPlan::make_from_candidate(
    const Eigen::MatrixXi &sourceFaces, const std::size_t sourceVertexCount,
    const SourceTopologyRegions &sourceAuthority,
    const FieldAlignedCurveNetwork &network, const SurfaceCutGraph &cutGraph,
    GlobalTopologyPlanCandidate candidate) {
  if (const auto failure =
          global_topology_plan_detail::validate_candidate_structure(
              sourceFaces, sourceVertexCount, sourceAuthority, network, cutGraph,
              candidate);
      failure.has_value()) {
    return GlobalTopologyPlanBuildResult(*failure);
  }
  const std::uint64_t semanticDigest =
      global_topology_plan_detail::candidate_semantic_digest(candidate, network);
  return GlobalTopologyPlanBuildResult(GlobalTopologyPlan(
      std::move(candidate.arcs), std::move(candidate.rotations),
      std::move(candidate.regions), std::move(candidate.regionCertificates),
      candidate.sourceDigest, candidate.networkDigest, candidate.cutGraphDigest,
      semanticDigest, std::move(candidate.regionFrontierEvidence),
      std::move(candidate.fragmentOwnerEvidence)));
}

const GlobalTopologyArc *
GlobalTopologyPlan::find_arc(const authority::NetworkArcId arc) const noexcept {
  const auto found = std::lower_bound(
      arcs_.begin(), arcs_.end(), arc,
      [](const GlobalTopologyArc &candidate, const authority::NetworkArcId id) {
        return candidate.id < id;
      });
  return found != arcs_.end() && found->id == arc ? &*found : nullptr;
}

const GlobalTopologyNodeRotation *GlobalTopologyPlan::find_rotation(
    const authority::NetworkNodeId node) const noexcept {
  const auto found = std::lower_bound(
      rotations_.begin(), rotations_.end(), node,
      [](const GlobalTopologyNodeRotation &candidate,
         const authority::NetworkNodeId id) { return candidate.node < id; });
  return found != rotations_.end() && found->node == node ? &*found : nullptr;
}

const GlobalTopologyRegionDiscCertificate *
GlobalTopologyPlan::find_region_certificate(
    const authority::NetworkRegionId region) const noexcept {
  const auto found = std::lower_bound(
      regionCertificates_.begin(), regionCertificates_.end(), region,
      [](const GlobalTopologyRegionDiscCertificate &candidate,
         const authority::NetworkRegionId id) { return candidate.region < id; });
  return found != regionCertificates_.end() && found->region == region
             ? &*found
             : nullptr;
}

GlobalTopologyPlanCandidate GlobalTopologyPlan::validation_candidate() const {
  return GlobalTopologyPlanCandidate{arcs_, rotations_, regions_,
                                     regionCertificates_, sourceDigest_,
                                     networkDigest_, cutGraphDigest_,
                                     regionFrontierEvidence_,
                                     fragmentOwnerEvidence_};
}

const char *global_topology_plan_error_code_name(
    const GlobalTopologyPlanErrorCode code) noexcept {
  switch (code) {
  case GlobalTopologyPlanErrorCode::RegionBoundaryNotSingleWalk:
    return "RegionBoundaryNotSingleWalk";
  case GlobalTopologyPlanErrorCode::RegionInteriorDisconnected:
    return "RegionInteriorDisconnected";
  case GlobalTopologyPlanErrorCode::RegionEulerCharacteristicNotOne:
    return "RegionEulerCharacteristicNotOne";
  case GlobalTopologyPlanErrorCode::RegionContainsInteriorSingularity:
    return "RegionContainsInteriorSingularity";
  case GlobalTopologyPlanErrorCode::RegionCoversNoSourceFace:
    return "RegionCoversNoSourceFace";
  case GlobalTopologyPlanErrorCode::RegionSourceFaceUnowned:
    return "RegionSourceFaceUnowned";
  case GlobalTopologyPlanErrorCode::RegionSourceFaceMultiplyOwned:
    return "RegionSourceFaceMultiplyOwned";
  case GlobalTopologyPlanErrorCode::RegionBoundaryArcNotOwnedByNetwork:
    return "RegionBoundaryArcNotOwnedByNetwork";
  case GlobalTopologyPlanErrorCode::MandatoryEdgeNotOnAnyRegionBoundary:
    return "MandatoryEdgeNotOnAnyRegionBoundary";
  case GlobalTopologyPlanErrorCode::RotationSystemInconsistent:
    return "RotationSystemInconsistent";
  case GlobalTopologyPlanErrorCode::InvalidNetworkBinding:
    return "InvalidNetworkBinding";
  case GlobalTopologyPlanErrorCode::InvalidSourceBinding:
    return "InvalidSourceBinding";
  case GlobalTopologyPlanErrorCode::InvalidRegionCertificateBinding:
    return "InvalidRegionCertificateBinding";
  case GlobalTopologyPlanErrorCode::EmbeddedGraphHasNoInteriorFace:
    return "EmbeddedGraphHasNoInteriorFace";
  case GlobalTopologyPlanErrorCode::RegionCutComponentCountDeficit:
    return "RegionCutComponentCountDeficit";
  case GlobalTopologyPlanErrorCode::TraceArcDoesNotSeparateItsSides:
    return "TraceArcDoesNotSeparateItsSides";
  case GlobalTopologyPlanErrorCode::SourceFaceCarriesMultipleTraceCuts:
    return "SourceFaceCarriesMultipleTraceCuts";
  case GlobalTopologyPlanErrorCode::TraceSegmentCarriersCoincide:
    return "TraceSegmentCarriersCoincide";
  case GlobalTopologyPlanErrorCode::TraceSegmentTurnNotAdmissible:
    return "TraceSegmentTurnNotAdmissible";
  case GlobalTopologyPlanErrorCode::TraceSegmentCarriersShareMultipleCorners:
    return "TraceSegmentCarriersShareMultipleCorners";
  case GlobalTopologyPlanErrorCode::TraceSegmentCarriersShareNoCorner:
    return "TraceSegmentCarriersShareNoCorner";
  case GlobalTopologyPlanErrorCode::SourcePortFaceAlreadyCarriesTraceChord:
    return "SourcePortFaceAlreadyCarriesTraceChord";
  case GlobalTopologyPlanErrorCode::TraceSourcePortCarrierNotAdmissible:
    return "TraceSourcePortCarrierNotAdmissible";
  case GlobalTopologyPlanErrorCode::SourceFaceCarriesTraceChordAndRays:
    return "SourceFaceCarriesTraceChordAndRays";
  case GlobalTopologyPlanErrorCode::RegionTraceSegmentCarriersCoincide:
    return "RegionTraceSegmentCarriersCoincide";
  case GlobalTopologyPlanErrorCode::RegionTraceSegmentTurnNotAdmissible:
    return "RegionTraceSegmentTurnNotAdmissible";
  case GlobalTopologyPlanErrorCode::RegionTraceSourcePortCarrierNotAdmissible:
    return "RegionTraceSourcePortCarrierNotAdmissible";
  case GlobalTopologyPlanErrorCode::TraceCutFaceFragmentCountMismatch:
    return "TraceCutFaceFragmentCountMismatch";
  case GlobalTopologyPlanErrorCode::UncutFaceComponentOrbitSeedNotUnique:
    return "UncutFaceComponentOrbitSeedNotUnique";
  case GlobalTopologyPlanErrorCode::SourceFaceFragmentOrbitMissing:
    return "SourceFaceFragmentOrbitMissing";
  case GlobalTopologyPlanErrorCode::SourceFaceFragmentOrbitHasNoRegionDraft:
    return "SourceFaceFragmentOrbitHasNoRegionDraft";
  case GlobalTopologyPlanErrorCode::RegionSourceFaceOwningFragmentMissing:
    return "RegionSourceFaceOwningFragmentMissing";
  case GlobalTopologyPlanErrorCode::RegionInteriorVertexCornerOwnerMissing:
    return "RegionInteriorVertexCornerOwnerMissing";
  case GlobalTopologyPlanErrorCode::RegionBoundaryEvidenceMissing:
    return "RegionBoundaryEvidenceMissing";
  case GlobalTopologyPlanErrorCode::RegionElectedCutComponentEmpty:
    return "RegionElectedCutComponentEmpty";
  case GlobalTopologyPlanErrorCode::RegionFragmentPinchedAtVertex:
    return "RegionFragmentPinchedAtVertex";
  case GlobalTopologyPlanErrorCode::MandatoryEdgeTerminalOrderUnresolved:
    return "MandatoryEdgeTerminalOrderUnresolved";
  case GlobalTopologyPlanErrorCode::RegionOwnedBoundaryEdgeMissingFromWalk:
    return "RegionOwnedBoundaryEdgeMissingFromWalk";
  case GlobalTopologyPlanErrorCode::SourceFaceCutPartitionFailed:
    return "SourceFaceCutPartitionFailed";
  case GlobalTopologyPlanErrorCode::SourceFaceCutOrbitNotOwned:
    return "SourceFaceCutOrbitNotOwned";
  case GlobalTopologyPlanErrorCode::BoundaryTouchingPieceUndetermined:
    return "BoundaryTouchingPieceUndetermined";
  case GlobalTopologyPlanErrorCode::BoundaryArcCarriageViolation:
    return "BoundaryArcCarriageViolation";
  case GlobalTopologyPlanErrorCode::InvalidCutGraphBinding:
    return "InvalidCutGraphBinding";
  }
  return "Unknown";
}

const char *uncut_face_component_seed_state_name(
    const UncutFaceComponentSeedState state) noexcept {
  switch (state) {
  case UncutFaceComponentSeedState::None:
    return "None";
  case UncutFaceComponentSeedState::Unique:
    return "Unique";
  case UncutFaceComponentSeedState::Multiple:
    return "Multiple";
  }
  return "Unknown";
}

const char *region_boundary_walk_reason_name(
    const RegionBoundaryWalkReason reason) noexcept {
  switch (reason) {
  case RegionBoundaryWalkReason::ArcChainBroken:
    return "ArcChainBroken";
  case RegionBoundaryWalkReason::ClosedBeforeEnd:
    return "ClosedBeforeEnd";
  case RegionBoundaryWalkReason::WalkNotClosed:
    return "WalkNotClosed";
  }
  return "Unknown";
}

const char *region_boundary_provenance_name(
    const RegionBoundaryProvenance provenance) noexcept {
  switch (provenance) {
  case RegionBoundaryProvenance::Unguaranteed:
    return "Unguaranteed";
  case RegionBoundaryProvenance::FaceWalkOrbit:
    return "FaceWalkOrbit";
  }
  return "Unknown";
}

const char *region_frontier_failure_stage_name(
    const RegionFrontierFailureStage stage) noexcept {
  switch (stage) {
  case RegionFrontierFailureStage::UncutComponent:
    return "UncutComponent";
  case RegionFrontierFailureStage::RegionConstruction:
    return "RegionConstruction";
  case RegionFrontierFailureStage::RegionCertification:
    return "RegionCertification";
  }
  return "Unknown";
}

const char *region_frontier_subject_domain_relation_name(
    const RegionFrontierSubjectDomainRelation relation) noexcept {
  switch (relation) {
  case RegionFrontierSubjectDomainRelation::Inside:
    return "Inside";
  case RegionFrontierSubjectDomainRelation::Outside:
    return "Outside";
  case RegionFrontierSubjectDomainRelation::Partial:
    return "Partial";
  case RegionFrontierSubjectDomainRelation::Unresolved:
    return "Unresolved";
  }
  return "Unknown";
}

const char *region_frontier_census_correspondence_name(
    const RegionFrontierCensusCorrespondence correspondence) noexcept {
  switch (correspondence) {
  case RegionFrontierCensusCorrespondence::None:
    return "None";
  case RegionFrontierCensusCorrespondence::Exact:
    return "Exact";
  case RegionFrontierCensusCorrespondence::Superset:
    return "Superset";
  }
  return "Unknown";
}

const char *region_frontier_locator_kind_name(
    const RegionFrontierLocatorKind kind) noexcept {
  switch (kind) {
  case RegionFrontierLocatorKind::UncutFaceComponent:
    return "uncutFaceComponent";
  case RegionFrontierLocatorKind::SourceFace:
    return "sourceFace";
  case RegionFrontierLocatorKind::RegionSweep:
    return "regionSweep";
  case RegionFrontierLocatorKind::SingleComponentFallback:
    return "singleComponentFallback";
  }
  return "unknown";
}

const char *uncut_face_component_barrier_class_name(
    const UncutFaceComponentBarrierClass barrierClass) noexcept {
  switch (barrierClass) {
  case UncutFaceComponentBarrierClass::None:
    return "none";
  case UncutFaceComponentBarrierClass::Mandatory:
    return "mandatory";
  case UncutFaceComponentBarrierClass::Cut:
    return "cut";
  case UncutFaceComponentBarrierClass::TraceTouched:
    return "traceTouched";
  }
  return "unknown";
}

const char *uncut_face_component_no_seed_reason_name(
    const UncutFaceComponentNoSeedReason reason) noexcept {
  switch (reason) {
  case UncutFaceComponentNoSeedReason::IncidentFaceCountNotTwo:
    return "incidentFaceCountNotTwo";
  case UncutFaceComponentNoSeedReason::Barrier:
    return "barrier";
  case UncutFaceComponentNoSeedReason::OtherSideUnlabeled:
    return "otherSideUnlabeled";
  case UncutFaceComponentNoSeedReason::LabeledFaceHasNoOwner:
    return "labeledFaceHasNoOwner";
  case UncutFaceComponentNoSeedReason::EdgeOrbitEvidenceMissing:
    return "edgeOrbitEvidenceMissing";
  case UncutFaceComponentNoSeedReason::EdgeOrbitEvidenceNotUnique:
    return "edgeOrbitEvidenceNotUnique";
  }
  return "unknown";
}

const char *uncut_face_component_seed_rule_name(
    const UncutFaceComponentSeedRule rule) noexcept {
  switch (rule) {
  case UncutFaceComponentSeedRule::SingleFaceOwner:
    return "singleFaceOwner";
  case UncutFaceComponentSeedRule::EdgeOrbitEvidence:
    return "edgeOrbitEvidence";
  }
  return "unknown";
}

const char *uncut_face_source_face_locus_kind_name(
    const UncutFaceSourceFaceLocusKind kind) noexcept {
  switch (kind) {
  case UncutFaceSourceFaceLocusKind::FirstUnlabeledFaceInIterationOrder:
    return "FirstUnlabeledFaceInIterationOrder";
  }
  return "Unknown";
}

const char *rotation_system_inconsistency_reason_name(
    const RotationSystemInconsistencyReason reason) noexcept {
  switch (reason) {
  case RotationSystemInconsistencyReason::TraceEventPositionInvalid:
    return "TraceEventPositionInvalid";
  case RotationSystemInconsistencyReason::TraceEventPositionNodeConflict:
    return "TraceEventPositionNodeConflict";
  case RotationSystemInconsistencyReason::EventNodeLocusMissing:
    return "EventNodeLocusMissing";
  case RotationSystemInconsistencyReason::EventLocusMissingSourceEdge:
    return "EventLocusMissingSourceEdge";
  case RotationSystemInconsistencyReason::EventLocusSourceEdgeConflict:
    return "EventLocusSourceEdgeConflict";
  case RotationSystemInconsistencyReason::VertexTraceFaceMissingFromFan:
    return "VertexTraceFaceMissingFromFan";
  case RotationSystemInconsistencyReason::VertexTracePortOrdinalInvalid:
    return "VertexTracePortOrdinalInvalid";
  case RotationSystemInconsistencyReason::EdgeTraceFaceSideInvalid:
    return "EdgeTraceFaceSideInvalid";
  case RotationSystemInconsistencyReason::EdgeTraceSecondaryRankInvalid:
    return "EdgeTraceSecondaryRankInvalid";
  case RotationSystemInconsistencyReason::ArcTraceOriginPortMissing:
    return "ArcTraceOriginPortMissing";
  case RotationSystemInconsistencyReason::ArcTraceSegmentsEmpty:
    return "ArcTraceSegmentsEmpty";
  case RotationSystemInconsistencyReason::ArcTraceTerminalEventMissing:
    return "ArcTraceTerminalEventMissing";
  case RotationSystemInconsistencyReason::ArcTraceTerminalCutPositionMismatch:
    return "ArcTraceTerminalCutPositionMismatch";
  case RotationSystemInconsistencyReason::NodeLocusRegistrationMissing:
    return "NodeLocusRegistrationMissing";
  case RotationSystemInconsistencyReason::NodeLocusSourceVertexConflict:
    return "NodeLocusSourceVertexConflict";
  case RotationSystemInconsistencyReason::RotationNodeOutgoingIncidenceEmpty:
    return "RotationNodeOutgoingIncidenceEmpty";
  case RotationSystemInconsistencyReason::RotationNodeLocusMissing:
    return "RotationNodeLocusMissing";
  case RotationSystemInconsistencyReason::RotationVertexFanSlotsUnavailable:
    return "RotationVertexFanSlotsUnavailable";
  case RotationSystemInconsistencyReason::RotationVertexArcBindingMissing:
    return "RotationVertexArcBindingMissing";
  case RotationSystemInconsistencyReason::RotationVertexMandatoryArcMissingNetworkEdge:
    return "RotationVertexMandatoryArcMissingNetworkEdge";
  case RotationSystemInconsistencyReason::RotationVertexMandatoryNetworkEdgeMissing:
    return "RotationVertexMandatoryNetworkEdgeMissing";
  case RotationSystemInconsistencyReason::RotationVertexSourceEdgeMissingFromFan:
    return "RotationVertexSourceEdgeMissingFromFan";
  case RotationSystemInconsistencyReason::RotationVertexTraceBindingMissing:
    return "RotationVertexTraceBindingMissing";
  case RotationSystemInconsistencyReason::RotationVertexTraceMissing:
    return "RotationVertexTraceMissing";
  case RotationSystemInconsistencyReason::RotationVertexTraceRayFaceUnavailable:
    return "RotationVertexTraceRayFaceUnavailable";
  case RotationSystemInconsistencyReason::RotationEdgeIncidentFacesMissing:
    return "RotationEdgeIncidentFacesMissing";
  case RotationSystemInconsistencyReason::RotationEdgeIncidentFacesEmpty:
    return "RotationEdgeIncidentFacesEmpty";
  case RotationSystemInconsistencyReason::RotationEdgeSourceFaceMissing:
    return "RotationEdgeSourceFaceMissing";
  case RotationSystemInconsistencyReason::RotationEdgeRayCountInvalid:
    return "RotationEdgeRayCountInvalid";
  case RotationSystemInconsistencyReason::RotationEdgeRayValenceInvalid:
    return "RotationEdgeRayValenceInvalid";
  case RotationSystemInconsistencyReason::RotationEdgeArcBindingMissing:
    return "RotationEdgeArcBindingMissing";
  case RotationSystemInconsistencyReason::RotationEdgeNonTraceArcRequiresTwoRays:
    return "RotationEdgeNonTraceArcRequiresTwoRays";
  case RotationSystemInconsistencyReason::RotationEdgeMandatoryArcMissingNetworkEdge:
    return "RotationEdgeMandatoryArcMissingNetworkEdge";
  case RotationSystemInconsistencyReason::RotationEdgeCutArcLocusMismatch:
    return "RotationEdgeCutArcLocusMismatch";
  case RotationSystemInconsistencyReason::RotationEdgeRayEndpointDirectionUnavailable:
    return "RotationEdgeRayEndpointDirectionUnavailable";
  case RotationSystemInconsistencyReason::RotationEdgeTraceBindingMissing:
    return "RotationEdgeTraceBindingMissing";
  case RotationSystemInconsistencyReason::RotationEdgeTraceMissing:
    return "RotationEdgeTraceMissing";
  case RotationSystemInconsistencyReason::RotationNodeLocusUnsupported:
    return "RotationNodeLocusUnsupported";
  case RotationSystemInconsistencyReason::RotationRayOrderKeyCollision:
    return "RotationRayOrderKeyCollision";
  case RotationSystemInconsistencyReason::FaceWalkArcSetEmpty:
    return "FaceWalkArcSetEmpty";
  case RotationSystemInconsistencyReason::FaceWalkNodeRotationEmpty:
    return "FaceWalkNodeRotationEmpty";
  case RotationSystemInconsistencyReason::FaceWalkRotationDartOutOfRange:
    return "FaceWalkRotationDartOutOfRange";
  case RotationSystemInconsistencyReason::FaceWalkSuccessorAlreadyAssigned:
    return "FaceWalkSuccessorAlreadyAssigned";
  case RotationSystemInconsistencyReason::FaceWalkIncidenceCountInvalid:
    return "FaceWalkIncidenceCountInvalid";
  case RotationSystemInconsistencyReason::FaceWalkSuccessorMissing:
    return "FaceWalkSuccessorMissing";
  case RotationSystemInconsistencyReason::FaceWalkCurrentDartOutOfRange:
    return "FaceWalkCurrentDartOutOfRange";
  case RotationSystemInconsistencyReason::FaceWalkOrbitReenteredAtDifferentStart:
    return "FaceWalkOrbitReenteredAtDifferentStart";
  case RotationSystemInconsistencyReason::FaceWalkCycleDidNotCloseWithinDartBudget:
    return "FaceWalkCycleDidNotCloseWithinDartBudget";
  case RotationSystemInconsistencyReason::FaceWalkBoundaryEmpty:
    return "FaceWalkBoundaryEmpty";
  case RotationSystemInconsistencyReason::ExteriorBoundaryDartOutOfRange:
    return "ExteriorBoundaryDartOutOfRange";
  case RotationSystemInconsistencyReason::FragmentCornerForwardDartOutOfRange:
    return "FragmentCornerForwardDartOutOfRange";
  case RotationSystemInconsistencyReason::FragmentCornerReverseDartOutOfRange:
    return "FragmentCornerReverseDartOutOfRange";
  case RotationSystemInconsistencyReason::FragmentCornerSourceCornerMismatch:
    return "FragmentCornerSourceCornerMismatch";
  case RotationSystemInconsistencyReason::FragmentCornerRayOrdinalDuplicate:
    return "FragmentCornerRayOrdinalDuplicate";
  case RotationSystemInconsistencyReason::FragmentCornerOrbitChainMismatch:
    return "FragmentCornerOrbitChainMismatch";
  case RotationSystemInconsistencyReason::MandatoryBoundaryInteriorDartOutOfRange:
    return "MandatoryBoundaryInteriorDartOutOfRange";
  case RotationSystemInconsistencyReason::CutBoundaryInteriorDartOutOfRange:
    return "CutBoundaryInteriorDartOutOfRange";
  case RotationSystemInconsistencyReason::TraceBoundaryForwardDartOutOfRange:
    return "TraceBoundaryForwardDartOutOfRange";
  case RotationSystemInconsistencyReason::TraceBoundaryReverseDartOutOfRange:
    return "TraceBoundaryReverseDartOutOfRange";
  case RotationSystemInconsistencyReason::RegionFragmentIncomingDartOutOfRange:
    return "RegionFragmentIncomingDartOutOfRange";
  case RotationSystemInconsistencyReason::RegionOrbitMissing:
    return "RegionOrbitMissing";
  case RotationSystemInconsistencyReason::CandidateRotationSystemMismatch:
    return "CandidateRotationSystemMismatch";
  case RotationSystemInconsistencyReason::RotationVertexTraceRaysExactlyCoincident:
    return "RotationVertexTraceRaysExactlyCoincident";
  case RotationSystemInconsistencyReason::VertexTraceSecondaryParameterUnavailable:
    return "VertexTraceSecondaryParameterUnavailable";
  case RotationSystemInconsistencyReason::FaceContactBindingInvalid:
    return "FaceContactBindingInvalid";
  case RotationSystemInconsistencyReason::FaceContactRayDirectionCollision:
    return "FaceContactRayDirectionCollision";
  case RotationSystemInconsistencyReason::FaceContactRayUnsupported:
    return "FaceContactRayUnsupported";
  case RotationSystemInconsistencyReason::RotationTraceRaysAlongSharedEdge:
    return "RotationTraceRaysAlongSharedEdge";
  }
  return "Unknown";
}

const char *vertex_trace_secondary_parameter_failure_reason_name(
    const VertexTraceSecondaryParameterFailureReason reason) noexcept {
  switch (reason) {
  case VertexTraceSecondaryParameterFailureReason::TraceRayFaceUnavailable:
    return "TraceRayFaceUnavailable";
  case VertexTraceSecondaryParameterFailureReason::SourceFaceRecordUnavailable:
    return "SourceFaceRecordUnavailable";
  case VertexTraceSecondaryParameterFailureReason::LocusCornerUnavailable:
    return "LocusCornerUnavailable";
  case VertexTraceSecondaryParameterFailureReason::SecondPointUnavailable:
    return "SecondPointUnavailable";
  case VertexTraceSecondaryParameterFailureReason::InvalidDenominator:
    return "InvalidDenominator";
  }
  return "Unknown";
}

const char *edge_trace_secondary_rank_failure_reason_name(
    const EdgeTraceSecondaryRankFailureReason reason) noexcept {
  switch (reason) {
  case EdgeTraceSecondaryRankFailureReason::TraceRayFaceUnavailable:
    return "TraceRayFaceUnavailable";
  case EdgeTraceSecondaryRankFailureReason::SourceFaceRecordUnavailable:
    return "SourceFaceRecordUnavailable";
  case EdgeTraceSecondaryRankFailureReason::ContactEdgeUnavailable:
    return "ContactEdgeUnavailable";
  case EdgeTraceSecondaryRankFailureReason::OppositeCarrierNotInFace:
    return "OppositeCarrierNotInFace";
  case EdgeTraceSecondaryRankFailureReason::CoincidentLocalEdgeIndex:
    return "CoincidentLocalEdgeIndex";
  case EdgeTraceSecondaryRankFailureReason::SourceVertexFallbackUnbound:
    return "SourceVertexFallbackUnbound";
  case EdgeTraceSecondaryRankFailureReason::FirstPieceNotLeavingLocusIntoFace:
    return "FirstPieceNotLeavingLocusIntoFace";
  case EdgeTraceSecondaryRankFailureReason::RayRunsAlongLocusEdge:
    return "RayRunsAlongLocusEdge";
  }
  return "Unknown";
}

const char *trace_event_position_failure_reason_name(
    const TraceEventPositionFailureReason reason) noexcept {
  switch (reason) {
  case TraceEventPositionFailureReason::NoCarrierMatch:
    return "NoCarrierMatch";
  case TraceEventPositionFailureReason::AmbiguousCarrierMatch:
    return "AmbiguousCarrierMatch";
  }
  return "Unknown";
}

const char *trace_event_position_pass_name(
    const TraceEventPositionPass pass) noexcept {
  switch (pass) {
  case TraceEventPositionPass::FaceRestricted:
    return "FaceRestricted";
  case TraceEventPositionPass::WideningFallback:
    return "WideningFallback";
  case TraceEventPositionPass::SourceEdgeUnavailable:
    return "SourceEdgeUnavailable";
  }
  return "Unknown";
}

const char *trace_event_position_carrier_role_name(
    const TraceEventPositionCarrierRole role) noexcept {
  switch (role) {
  case TraceEventPositionCarrierRole::Incoming:
    return "Incoming";
  case TraceEventPositionCarrierRole::Outgoing:
    return "Outgoing";
  }
  return "Unknown";
}

const char *trace_corner_binding_provenance_name(
    const TraceCornerBindingProvenance provenance) noexcept {
  switch (provenance) {
  case TraceCornerBindingProvenance::TraceOrigin:
    return "TraceOrigin";
  case TraceCornerBindingProvenance::SegmentEntrySupport:
    return "SegmentEntrySupport";
  }
  return "Unknown";
}

std::uint64_t global_topology_plan_hash(
    const GlobalTopologyPlan &plan) noexcept {
  return plan.semantic_digest();
}

} // namespace directional::geometry
