// This file is part of Directional, a library for directional field processing.
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#include <directional/geometry/SurfaceCutGraph.h>

#include "EmbeddedGraphTopology.h"
#include "ArcFaceVisits.h"
#include "CertifiedOwnerConflictCensus.h"
#include "SourceFaceComponentPartition.h"
#include "UncutComponentCertificateCensus.h"
#include "ThirdEdgeSideOwner.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <map>
#include <numeric>
#include <set>
#include <tuple>
#include <utility>

// CLAUDE_FIX_P prototype (scratch only): switch for the edge-only side owner.
namespace {
bool claude_fix_port_enabled() {
  const char *value = std::getenv("CLAUDE_FIX_P");
  return value != nullptr && value[0] == '1' && value[1] == '\0';
}
} // namespace

namespace directional::geometry {
namespace {

using embedded_graph_topology_detail::EmbeddedGraphTopology;
using embedded_graph_topology_detail::SourceTopologyIndex;

constexpr std::uint64_t kFnvOffset = 1469598103934665603ULL;
constexpr std::uint64_t kFnvPrime = 1099511628211ULL;

void hash_consume(std::uint64_t &hash, const std::uint64_t value) noexcept {
  hash ^= value;
  hash *= kFnvPrime;
}

template <typename Id> void hash_id(std::uint64_t &hash, const Id id) noexcept {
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
  for (const auto vertex : face.vertices()) hash_id(hash, vertex);
}

void hash_owner_status_and_conflicts(
    std::uint64_t &hash,
    const SurfaceCutGraphCellularityCertificate &certificate) noexcept {
  const bool hasNonDefaultStatus = std::any_of(
      certificate.sourceFaceOwners.begin(), certificate.sourceFaceOwners.end(),
      [](const auto &owner) {
        return owner.status !=
               SurfaceCutGraphSourceFaceOwnershipStatus::Established;
      });
  if (!hasNonDefaultStatus &&
      certificate.certifiedOwnerConflictCensus.empty()) {
    return;
  }

  // Keep the digest of previously fully-established certificates stable.
  constexpr std::uint64_t kOwnershipDiagnosticMarker =
      0x434232384f574e52ULL; // "CB28OWNR"
  hash_consume(hash, kOwnershipDiagnosticMarker);
  hash_consume(hash, certificate.certifiedOwnerConflictCensusPublished ? 1U
                                                                      : 0U);
  for (const auto &owner : certificate.sourceFaceOwners) {
    hash_consume(hash, static_cast<std::uint64_t>(owner.status));
  }
  hash_consume(hash, certificate.certifiedOwnerConflictCensus.size());
  for (const auto &row : certificate.certifiedOwnerConflictCensus) {
    hash_edge(hash, row.sourceEdge);
    hash_face(hash, row.firstFace);
    hash_consume(hash, row.firstOwner);
    hash_face(hash, row.secondFace);
    hash_consume(hash, row.secondOwner);
    hash_consume(hash, static_cast<std::uint64_t>(row.barrierClass));
  }
}

SurfaceCutGraphError cut_error(const SurfaceCutGraphErrorCode code,
                               const unsigned int claudeLine = __builtin_LINE()) {
  if (std::getenv("CLAUDE_ERRSITE") != nullptr) {
    std::fprintf(stderr, "CLAUDE_ERRSITE file=SurfaceCutGraph line=%u code=%d\n",
                 claudeLine, static_cast<int>(code));
  }
  SurfaceCutGraphError result;
  result.code = code;
  return result;
}

SurfaceCutGraphError topology_error(const GlobalTopologyPlanError &error) {
  SurfaceCutGraphError result;
  result.originatingTopologyError = error.code;
  switch (error.code) {
  case GlobalTopologyPlanErrorCode::InvalidSourceBinding:
    result.code = SurfaceCutGraphErrorCode::InvalidSourceBinding;
    break;
  case GlobalTopologyPlanErrorCode::InvalidNetworkBinding:
  case GlobalTopologyPlanErrorCode::InvalidCutGraphBinding:
    result.code = SurfaceCutGraphErrorCode::InvalidNetworkBinding;
    break;
  default:
    result.code = SurfaceCutGraphErrorCode::CellularityNotEstablished;
    break;
  }
  result.sourceVertex = error.sourceVertex;
  result.sourceEdge = error.sourceEdge;
  result.sourceFace = error.sourceFace;
  result.singularity = error.singularity;
  result.secondSourceFace = error.secondSourceFace;
  result.originatingRotationSystemInconsistencyReason =
      error.rotationSystemInconsistencyReason;
  result.vertexTraceSecondaryParameterFailureReason =
      error.vertexTraceSecondaryParameterFailureReason;
  result.edgeTraceSecondaryRankFailureReason =
      error.edgeTraceSecondaryRankFailureReason;
  result.rotationTraceOrientation = error.rotationTraceOrientation;
  result.traceFirstSegment = error.traceFirstSegment;
  result.traceOnePastLastSegment = error.traceOnePastLastSegment;
  result.traceIncomingCarrier = error.traceIncomingCarrier;
  result.traceOutgoingCarrier = error.traceOutgoingCarrier;
  result.traceSegmentOrientation = error.traceSegmentOrientation;
  result.traceSegmentIndex = error.traceSegmentIndex;
  result.traceSegmentIsFirst = error.traceSegmentIsFirst;
  result.traceSourcePort = error.traceSourcePort;
  result.traceBoundCorner = error.traceBoundCorner;
  result.traceBoundCornerProvenance = error.traceBoundCornerProvenance;
  result.traceEntrySupport = error.traceEntrySupport;
  result.traceExitSupport = error.traceExitSupport;
  result.edgeTraceContactIndex = error.edgeTraceContactIndex;
  result.edgeTraceOtherCarrier = error.edgeTraceOtherCarrier;
  result.edgeTraceFaceCorners = error.edgeTraceFaceCorners;
  result.arc = error.arc;
  result.secondArc = error.secondArc;
  result.trace = error.trace;
  result.secondTrace = error.secondTrace;
  result.rotationPreviousRay = error.rotationPreviousRay;
  result.rotationCurrentRay = error.rotationCurrentRay;
  result.rotationFanCensus = error.rotationFanCensus;
  result.traceEventIndex = error.traceEventIndex;
  result.traceEventPositionFailureReason =
      error.traceEventPositionFailureReason;
  result.traceEventPositionPass = error.traceEventPositionPass;
  result.embeddedGraphEulerCensusComplete =
      error.embeddedGraphEulerCensusComplete;
  result.embeddedGraphNodeCount = error.embeddedGraphNodeCount;
  result.embeddedGraphArcCount = error.embeddedGraphArcCount;
  result.embeddedGraphFaceWalkOrbitCount =
      error.embeddedGraphFaceWalkOrbitCount;
  result.embeddedGraphComponentCount = error.embeddedGraphComponentCount;
  result.embeddedGraphSourceEulerCharacteristic =
      error.embeddedGraphSourceEulerCharacteristic;
  result.embeddedGraphEulerResidual = error.embeddedGraphEulerResidual;
  result.traceEventPositionCandidates.reserve(
      error.traceEventPositionCandidates.size());
  for (const TraceEventPositionCandidate &candidate :
       error.traceEventPositionCandidates) {
    result.traceEventPositionCandidates.push_back(
        SurfaceCutGraphTraceEventPositionCandidate{
            candidate.position, candidate.segmentIndex, candidate.carrier,
            candidate.carrierRole});
  }
  return result;
}

std::int64_t source_euler_characteristic(
    const SourceTopologyIndex &topology) {
  std::set<authority::SourceVertexId> vertices;
  for (const auto &[faceKey, face] : topology.faces) {
    (void)faceKey;
    vertices.insert(face.vertices.begin(), face.vertices.end());
  }
  return static_cast<std::int64_t>(vertices.size()) -
         static_cast<std::int64_t>(topology.incidentFaces.size()) +
         static_cast<std::int64_t>(topology.faces.size());
}

std::size_t diagnostic_graph_component_count(
    const std::size_t nodeCount,
    const std::vector<GlobalTopologyArc> &arcs) {
  if (nodeCount == 0U) return 0U;
  std::vector<std::size_t> parent(nodeCount);
  std::iota(parent.begin(), parent.end(), 0U);
  const auto root = [&](const auto &self, std::size_t value) -> std::size_t {
    return parent[value] == value ? value : self(self, parent[value]);
  };
  const auto unite = [&](std::size_t first, std::size_t second) {
    first = root(root, first);
    second = root(root, second);
    if (first == second) return;
    if (first < second) parent[second] = first;
    else parent[first] = second;
  };
  for (const auto &arc : arcs) unite(arc.firstNode.index(), arc.secondNode.index());
  std::set<std::size_t> roots;
  for (std::size_t node = 0U; node < nodeCount; ++node)
    roots.insert(root(root, node));
  return roots.size();
}

void annotate_failure_euler_census(
    SurfaceCutGraphError &failure, const SourceTopologyIndex &topology,
    const FieldAlignedCurveNetwork &network,
    const std::vector<authority::SourceEdgeTopologyKey> &cutEdges) {
  using namespace embedded_graph_topology_detail;
  failure.embeddedGraphSourceEulerCharacteristic =
      source_euler_characteristic(topology);
  const auto cutNodeBuild = build_cut_node_bindings(network, cutEdges);
  if (std::holds_alternative<GlobalTopologyPlanError>(cutNodeBuild)) return;
  const auto &cutNodes = std::get<CutNodeBindings>(cutNodeBuild);
  failure.embeddedGraphNodeCount = cutNodes.combinedNodeExtent;
  const auto arcBuild = build_arcs(network, cutEdges, cutNodes);
  if (std::holds_alternative<GlobalTopologyPlanError>(arcBuild)) return;
  const auto &arcs = std::get<std::vector<GlobalTopologyArc>>(arcBuild);
  failure.embeddedGraphArcCount = arcs.size();
  failure.embeddedGraphComponentCount =
      diagnostic_graph_component_count(cutNodes.combinedNodeExtent, arcs);
  const auto rotationBuild = build_rotation_system(topology, network, cutNodes, arcs);
  if (std::holds_alternative<GlobalTopologyPlanError>(rotationBuild)) return;
  const auto &rotations =
      std::get<std::vector<GlobalTopologyNodeRotation>>(rotationBuild);
  const auto faceWalkBuild = walk_graph_faces(arcs, rotations);
  if (std::holds_alternative<GlobalTopologyPlanError>(faceWalkBuild)) return;
  const auto &faceWalk = std::get<FaceWalkResult>(faceWalkBuild);
  failure.embeddedGraphFaceWalkOrbitCount = faceWalk.orbits.size();
  failure.embeddedGraphEulerResidual =
      static_cast<std::int64_t>(cutNodes.combinedNodeExtent) -
      static_cast<std::int64_t>(arcs.size()) +
      static_cast<std::int64_t>(faceWalk.orbits.size()) -
      *failure.embeddedGraphSourceEulerCharacteristic;
  failure.embeddedGraphEulerCensusComplete = true;
}

bool exact_interior_parameter(const authority::ExactUnitParameter &parameter) {
  const auto zero = authority::FieldExactRational::from_integer(0);
  const auto one = authority::FieldExactRational::from_integer(1);
  return parameter.value > zero && parameter.value < one;
}

using TraceCrossingResult =
    std::variant<std::set<authority::SourceEdgeTopologyKey>, SurfaceCutGraphError>;

TraceCrossingResult trace_crossed_source_edges(
    const SourceTopologyIndex &topology,
    const FieldAlignedCurveNetwork &network) {
  std::set<authority::SourceEdgeTopologyKey> crossed;
  const auto validate_and_record = [&](
      const authority::FieldBoundaryPoint &point,
      const authority::SourceEdgeTopologyKey &expected,
      const authority::TraceId trace) -> std::optional<SurfaceCutGraphError> {
    if (point.edge != expected || topology.incidentFaces.count(expected) == 0U) {
      auto failure = cut_error(SurfaceCutGraphErrorCode::InvalidNetworkBinding);
      failure.sourceEdge = expected;
      return failure;
    }
    if (exact_interior_parameter(point.parameter)) crossed.insert(expected);
    (void)trace;
    return std::nullopt;
  };

  for (const auto &trace : network.candidate_traces()) {
    for (const auto &segment : trace.segments) {
      if (segment.incomingCarrier.has_value()) {
        if (const auto failure = validate_and_record(
                segment.entryPoint, *segment.incomingCarrier, trace.id);
            failure.has_value()) return *failure;
      }
      if (segment.edgeTransitExit.has_value()) {
        if (const auto failure = validate_and_record(
                *segment.edgeTransitExit, segment.outgoingCarrier, trace.id);
            failure.has_value()) return *failure;
      }
    }
    if (trace.terminalPoint.has_value()) {
      if (topology.incidentFaces.count(trace.terminalPoint->edge) == 0U) {
        auto failure = cut_error(SurfaceCutGraphErrorCode::InvalidNetworkBinding);
        failure.sourceEdge = trace.terminalPoint->edge;
        return failure;
      }
      if (exact_interior_parameter(trace.terminalPoint->parameter))
        crossed.insert(trace.terminalPoint->edge);
    }
  }
  return crossed;
}

// Source edges a trace slides along. A cut arc is split only at segment entry
// points (build_cut_node_bindings), never at a slide start, so a cut on one of
// these edges would overlap the slide piece. They are never cut candidates.
std::set<authority::SourceEdgeTopologyKey> trace_slide_carrier_source_edges(
    const FieldAlignedCurveNetwork &network) {
  std::set<authority::SourceEdgeTopologyKey> carriers;
  for (const auto &trace : network.candidate_traces()) {
    for (const auto &segment : trace.segments) {
      if (segment.edgeTransitEntry.has_value() ||
          segment.edgeTransitExit.has_value()) {
        carriers.insert(segment.outgoingCarrier);
      }
    }
  }
  return carriers;
}

std::set<authority::SourceEdgeTopologyKey> mandatory_source_edges(
    const FieldAlignedCurveNetwork &network) {
  std::set<authority::SourceEdgeTopologyKey> result;
  for (const auto &edge : network.mandatory_edges()) result.insert(edge.sourceEdge);
  return result;
}

std::vector<SurfaceCutCandidateEvidence> classify_cut_candidates(
    const SourceTopologyIndex &topology,
    const std::set<authority::SourceEdgeTopologyKey> &mandatory,
    const std::set<authority::SourceEdgeTopologyKey> &traceCrossed,
    const std::set<authority::SourceEdgeTopologyKey> &slideCarriers,
    const std::set<authority::SourceEdgeTopologyKey> &selected) {
  std::vector<SurfaceCutCandidateEvidence> result;
  result.reserve(topology.incidentFaces.size());
  for (const auto &[edge, incident] : topology.incidentFaces) {
    (void)incident;
    SurfaceCutCandidateClass classification = SurfaceCutCandidateClass::Admissible;
    if (mandatory.count(edge) != 0U)
      classification = SurfaceCutCandidateClass::MandatoryAlreadyPresent;
    else if (slideCarriers.count(edge) != 0U)
      classification = SurfaceCutCandidateClass::TraceSlideCarrier;
    else if (traceCrossed.count(edge) != 0U)
      classification = SurfaceCutCandidateClass::TraceInteriorCrossing;
    result.push_back({edge, classification, selected.count(edge) != 0U});
  }
  return result;
}

std::vector<std::vector<authority::SourceFaceTopologyKey>> proposal_components(
    const SourceTopologyIndex &topology,
    const std::set<authority::SourceEdgeTopologyKey> &barriers) {
  std::vector<authority::SourceFaceTopologyKey> faces;
  faces.reserve(topology.faces.size());
  for (const auto &[key, record] : topology.faces) { (void)record; faces.push_back(key); }
  return detail::build_source_face_component_partition(
             std::move(faces), topology.incidentFaces, barriers).components;
}

struct ProposalCornerKey {
  authority::SourceFaceTopologyKey face;
  authority::SourceVertexId vertex;
  auto operator<=>(const ProposalCornerKey &) const = default;
};

std::optional<bool> proposal_component_is_disc(
    const SourceTopologyIndex &topology,
    const std::vector<authority::SourceFaceTopologyKey> &component,
    const std::set<authority::SourceEdgeTopologyKey> &barriers) {
  if (component.empty()) return std::nullopt;
  const std::set<authority::SourceFaceTopologyKey> members(component.begin(), component.end());
  std::vector<ProposalCornerKey> corners;
  std::map<ProposalCornerKey, std::size_t> cornerIndex;
  for (const auto &faceKey : component) {
    const auto face = topology.faces.find(faceKey);
    if (face == topology.faces.end()) return std::nullopt;
    for (const auto vertex : face->second.vertices) {
      ProposalCornerKey key{faceKey, vertex}; cornerIndex.emplace(key, corners.size()); corners.push_back(key);
    }
  }
  std::vector<std::size_t> parent(corners.size()); std::iota(parent.begin(), parent.end(), 0U);
  const auto root=[&](const auto &self,std::size_t v)->std::size_t{return parent[v]==v?v:self(self,parent[v]);};
  const auto unite=[&](std::size_t a,std::size_t b){a=root(root,a);b=root(root,b);if(a==b)return;if(a<b)parent[b]=a;else parent[a]=b;};
  std::size_t gluedEdges=0U;
  for (const auto &[edge, incident] : topology.incidentFaces) {
    if (incident.size()!=2U || barriers.count(edge)!=0U || members.count(incident[0])==0U || members.count(incident[1])==0U) continue;
    ++gluedEdges;
    for (const auto vertex : {edge.first(), edge.second()})
      unite(cornerIndex.at({incident[0],vertex}), cornerIndex.at({incident[1],vertex}));
  }
  std::set<std::size_t> vertices;
  for(std::size_t i=0;i<corners.size();++i) vertices.insert(root(root,i));
  const std::size_t faceCount=component.size();
  const std::size_t edgeCount=3U*faceCount-gluedEdges;
  const int chi=static_cast<int>(vertices.size())-static_cast<int>(edgeCount)+static_cast<int>(faceCount);
  std::map<std::size_t,std::set<std::size_t>> boundaryAdjacency;
  for (const auto &faceKey : component) {
    const auto &face=topology.faces.at(faceKey);
    for (const auto &edge : face.edges) {
      const auto incident=topology.incidentFaces.find(edge); if(incident==topology.incidentFaces.end()) return std::nullopt;
      const bool glued=incident->second.size()==2U && barriers.count(edge)==0U && members.count(incident->second[0])!=0U && members.count(incident->second[1])!=0U;
      if(glued) continue;
      const auto first=root(root,cornerIndex.at({faceKey,edge.first()}));
      const auto second=root(root,cornerIndex.at({faceKey,edge.second()}));
      if(first==second) return false;
      boundaryAdjacency[first].insert(second); boundaryAdjacency[second].insert(first);
    }
  }
  if(boundaryAdjacency.empty()) return false;
  for(const auto &[vertex,adjacent]:boundaryAdjacency){(void)vertex;if(adjacent.size()!=2U)return false;}
  std::set<std::size_t> visited; std::size_t boundaryLoops=0U;
  for(const auto &[seed,adjacent]:boundaryAdjacency){(void)adjacent;if(visited.count(seed))continue;++boundaryLoops;std::vector<std::size_t> stack{seed};while(!stack.empty()){auto current=stack.back();stack.pop_back();if(!visited.insert(current).second)continue;for(auto next:boundaryAdjacency.at(current))if(!visited.count(next))stack.push_back(next);}}
  return chi==1 && boundaryLoops==1U;
}

std::optional<std::set<authority::SourceEdgeTopologyKey>> proposal_tree_cotree_cut_edges(
    const SourceTopologyIndex &topology,
    const std::vector<authority::SourceFaceTopologyKey> &component,
    const std::set<authority::SourceEdgeTopologyKey> &barriers) {
  if(component.empty()) return std::nullopt;
  std::map<authority::SourceFaceTopologyKey,std::size_t> faceIndex;
  for(std::size_t i=0;i<component.size();++i) faceIndex.emplace(component[i],i);
  std::vector<std::size_t> parent(component.size()); std::iota(parent.begin(),parent.end(),0U);
  const auto root=[&](const auto &self,std::size_t v)->std::size_t{return parent[v]==v?v:self(self,parent[v]);};
  const auto unite=[&](std::size_t a,std::size_t b){a=root(root,a);b=root(root,b);if(a==b)return false;if(a<b)parent[b]=a;else parent[a]=b;return true;};
  std::set<authority::SourceEdgeTopologyKey> cuts; std::size_t dualTreeEdges=0U;
  for(const auto &[edge,incident]:topology.incidentFaces){if(incident.size()!=2U||barriers.count(edge))continue;auto first=faceIndex.find(incident[0]);auto second=faceIndex.find(incident[1]);if(first==faceIndex.end()||second==faceIndex.end())continue;if(unite(first->second,second->second))++dualTreeEdges;else cuts.insert(edge);}
  if(dualTreeEdges+1U!=component.size()) return std::nullopt;
  return cuts;
}

using CertificateResult = std::variant<SurfaceCutGraphCellularityCertificate, SurfaceCutGraphError>;

struct OwnershipBuild {
  std::vector<SurfaceCutGraphSourceFaceOwnership> owners;
  std::vector<SurfaceCutGraphCertifiedOwnerConflict> conflicts;
  bool conflictCensusPublished = false;
  std::vector<SurfaceCutGraphUncutComponentCensus> uncutComponentCensuses;
  bool uncutComponentCensusPublished = false;
};

using OwnershipBuildResult =
    std::variant<OwnershipBuild, SurfaceCutGraphError>;

OwnershipBuildResult build_source_face_ownership(
    const EmbeddedGraphTopology &embedded,
    const FieldAlignedCurveNetwork &network,
    const std::vector<authority::SourceEdgeTopologyKey> &cutEdges,
    const std::set<std::size_t> &certificateFaceOrbits) {
  using namespace embedded_graph_topology_detail;
  using SourceFace = authority::SourceFaceTopologyKey;
  using SourceEdge = authority::SourceEdgeTopologyKey;
  using BarrierClass = SurfaceCutGraphCertifiedOwnerConflictBarrierClass;

  std::map<SourceFace, std::set<std::size_t>> directOwners;
  std::map<std::pair<SourceFace, SourceEdge>, std::set<std::size_t>>
      directOwnersByEdgeSide;
  std::map<SourceFace, std::vector<SurfaceCutGraphTraceFragmentSideOwner>>
      traceSides;
  std::map<std::pair<SourceFace, SourceEdge>,
           std::vector<detail::ThirdEdgeChordCandidate>>
      thirdEdgeChords;
  // Trace-crossed faces holding a segment that site C cannot order against
  // the third edge's chords.
  std::set<SourceFace> unorderedSegmentFaces;
  std::set<SourceFace> traceCutFaces;
  std::map<authority::NetworkArcId,
           std::map<SourceFace, SurfaceCutGraphTraceCutExclusionReason>>
      traceCutExclusionReasons;
  std::set<SourceEdge> barriers(cutEdges.begin(), cutEdges.end());

  // The classification map is derived independently from the actual barrier
  // set. That makes a census row capable of distinguishing a genuinely
  // non-barrier disagreement from an edge that should have been inserted as a
  // barrier but was omitted by construction.
  std::map<SourceEdge, BarrierClass> expectedBarrierClasses;
  const auto record_barrier_class = [&](const SourceEdge &edge,
                                        const BarrierClass classification) {
    const auto found = expectedBarrierClasses.find(edge);
    if (found == expectedBarrierClasses.end() ||
        static_cast<std::uint8_t>(classification) >
            static_cast<std::uint8_t>(found->second)) {
      expectedBarrierClasses[edge] = classification;
    }
  };
  for (const SourceEdge &edge : cutEdges)
    record_barrier_class(edge, BarrierClass::CutEdge);
  for (const SourceEdge &edge : mandatory_source_edges(network))
    record_barrier_class(edge, BarrierClass::MandatoryEdge);
  for (const auto &trace : network.candidate_traces()) {
    for (std::size_t segmentIndex = 0U; segmentIndex < trace.segments.size();
         ++segmentIndex) {
      const bool terminalSlit = !trace.terminalBarrier.has_value() &&
                                segmentIndex + 1U == trace.segments.size();
      if (terminalSlit) continue;
      const auto &segment = trace.segments[segmentIndex];
      record_barrier_class(segment.outgoingCarrier,
                           BarrierClass::TraceOutgoingCarrier);
      if (segment.incomingCarrier.has_value()) {
        record_barrier_class(*segment.incomingCarrier,
                             BarrierClass::TraceIncomingCarrier);
      }
    }
  }

  const auto add_owner = [&](const SourceFace &face,
                             const std::optional<SourceEdge> &edge,
                             const std::size_t orbit) {
    if (certificateFaceOrbits.count(orbit) == 0U) return;
    directOwners[face].insert(orbit);
    if (edge.has_value()) {
      directOwnersByEdgeSide[{face, *edge}].insert(orbit);
    }
  };

  for (const GlobalTopologyArc &arc : embedded.arcs) {
    std::optional<SourceEdge> graphSourceEdge;
    if (arc.kind == GlobalTopologyArcKind::Mandatory &&
        arc.mandatoryEdge.has_value()) {
      const auto *mandatory = find_mandatory(network, *arc.mandatoryEdge);
      if (mandatory != nullptr) graphSourceEdge = mandatory->sourceEdge;
    } else if (arc.kind == GlobalTopologyArcKind::Cut &&
               arc.cutEdge.has_value()) {
      graphSourceEdge = arc.cutEdge;
    }

    if (graphSourceEdge.has_value()) {
      barriers.insert(*graphSourceEdge);
      const auto incident =
          embedded.sourceTopology.incidentFaces.find(*graphSourceEdge);
      if (incident == embedded.sourceTopology.incidentFaces.end()) continue;
      for (const SourceFace &faceKey : incident->second) {
        const auto face = embedded.sourceTopology.faces.find(faceKey);
        if (face == embedded.sourceTopology.faces.end()) continue;
        const bool forward =
            face_orients_edge_forward(face->second, *graphSourceEdge);
        const std::size_t interiorDart =
            2U * arc.id.index() + (forward ? 0U : 1U);
        if (interiorDart >= embedded.faceWalk.orbitByDart.size()) continue;
        add_owner(faceKey, graphSourceEdge,
                  embedded.faceWalk.orbitByDart[interiorDart]);
      }
      continue;
    }

    if (arc.kind != GlobalTopologyArcKind::Trace || !arc.trace.has_value())
      continue;
    auto &arcExclusionReasons = traceCutExclusionReasons[arc.id];
    const auto *trace = find_trace(network, *arc.trace);
    if (trace == nullptr) {
      for (const SourceFace &sourceFace : arc.sourceFaces) {
        arcExclusionReasons[sourceFace] =
            SurfaceCutGraphTraceCutExclusionReason::TraceNotFound;
      }
      continue;
    }
    if (arc.firstSegment >= arc.onePastLastSegment ||
        arc.onePastLastSegment > trace->segments.size()) {
      for (const SourceFace &sourceFace : arc.sourceFaces) {
        arcExclusionReasons[sourceFace] =
            SurfaceCutGraphTraceCutExclusionReason::SegmentRangeInvalid;
      }
      continue;
    }
    const std::size_t forwardDart = dart_index(
        GlobalTopologyOrientedArc{arc.id, authority::Orientation::Forward});
    const std::size_t reverseDart = dart_index(
        GlobalTopologyOrientedArc{arc.id, authority::Orientation::Reverse});
    if (forwardDart >= embedded.faceWalk.orbitByDart.size() ||
        reverseDart >= embedded.faceWalk.orbitByDart.size()) {
      for (const SourceFace &sourceFace : arc.sourceFaces) {
        arcExclusionReasons[sourceFace] =
            SurfaceCutGraphTraceCutExclusionReason::DartOutOfRange;
      }
      continue;
    }
    const std::size_t forwardOrbit =
        embedded.faceWalk.orbitByDart[forwardDart];
    const std::size_t reverseOrbit =
        embedded.faceWalk.orbitByDart[reverseDart];
    const bool separatesCertifiedFaces = forwardOrbit != reverseOrbit;
    // CLAUDE_FIX_P prototype: this arc's visit classification, used for the
    // edge-only side owner and for the census.
    std::optional<std::vector<detail::ArcFaceVisit>> claudeVisitRows;
    if (claude_fix_port_enabled() || std::getenv("CLAUDE_PORT_CENSUS") != nullptr) {
      auto claudeVisits = detail::arc_face_visits(
          embedded.sourceTopology.faces, arc.sourceFaces,
          arc.sourcePieceCounts, arc.sourcePath, forwardOrbit, reverseOrbit);
      if (auto *rows = std::get_if<std::vector<detail::ArcFaceVisit>>(&claudeVisits)) {
        claudeVisitRows = std::move(*rows);
      }
    }

    for (std::size_t segmentIndex = arc.firstSegment;
         segmentIndex < arc.onePastLastSegment; ++segmentIndex) {
      const auto &segment = trace->segments[segmentIndex];
      const bool terminalSlit = !trace->terminalBarrier.has_value() &&
                                segmentIndex + 1U == trace->segments.size();
      // The existing path below already inserts every non-terminal segment's
      // crossed face and carrier edges.  Reuse it for a terminal segment only
      // when this arc's two darts prove that the arc separates certified
      // faces; equal-orbit arcs retain the terminal-slit exclusion unchanged.
      if (terminalSlit && !separatesCertifiedFaces) {
        if (traceCutFaces.count(segment.sourceFace) == 0U) {
          arcExclusionReasons[segment.sourceFace] =
              SurfaceCutGraphTraceCutExclusionReason::TerminalSlit;
        }
        continue;
      }
      const auto faceIt =
          embedded.sourceTopology.faces.find(segment.sourceFace);
      if (faceIt == embedded.sourceTopology.faces.end()) {
        if (traceCutFaces.count(segment.sourceFace) == 0U) {
          arcExclusionReasons[segment.sourceFace] =
              SurfaceCutGraphTraceCutExclusionReason::FaceNotFound;
        }
        continue;
      }

      traceCutFaces.insert(segment.sourceFace);
      arcExclusionReasons.erase(segment.sourceFace);
      barriers.insert(segment.outgoingCarrier);
      if (segment.incomingCarrier.has_value())
        barriers.insert(*segment.incomingCarrier);

      // CLAUDE_FIX_P: a carrierless edge-only visit owns only its face side.
      std::optional<std::pair<authority::Orientation, std::size_t>> claudeEdgeSide;
      if (claude_fix_port_enabled() && claudeVisitRows.has_value() &&
          !segment.incomingCarrier.has_value()) {
        const std::size_t visit = segmentIndex - arc.firstSegment;
        if (visit < claudeVisitRows->size() &&
            !(*claudeVisitRows)[visit].cut.has_value() &&
            (*claudeVisitRows)[visit].edgeSideOrbit.has_value()) {
          const std::size_t orbit = *(*claudeVisitRows)[visit].edgeSideOrbit;
          claudeEdgeSide = std::make_pair(
              orbit == forwardOrbit ? authority::Orientation::Forward
                                    : authority::Orientation::Reverse,
              orbit);
        }
      }
      std::vector<std::pair<authority::Orientation, std::size_t>> claudeSides{
          {authority::Orientation::Forward, forwardOrbit},
          {authority::Orientation::Reverse, reverseOrbit}};
      if (claudeEdgeSide.has_value()) claudeSides = {*claudeEdgeSide};
      for (const auto &[orientation, orbit] : claudeSides) {
        add_owner(segment.sourceFace, std::nullopt, orbit);
        if (certificateFaceOrbits.count(orbit) != 0U) {
          traceSides[segment.sourceFace].push_back(
              SurfaceCutGraphTraceFragmentSideOwner{
                  trace->id, segmentIndex, orientation, orbit});
        }
      }

      if (segment.incomingCarrier.has_value()) {
        const auto incoming =
            local_edge_index(faceIt->second, *segment.incomingCarrier);
        const auto outgoing =
            local_edge_index(faceIt->second, segment.outgoingCarrier);
        if (!incoming.has_value() || !outgoing.has_value() ||
            *incoming == *outgoing) {
          unorderedSegmentFaces.insert(segment.sourceFace);
          continue;
        }
        const std::size_t turn = (*outgoing + 3U - *incoming) % 3U;
        if (turn != 1U && turn != 2U) continue;
        std::size_t third = 0U;
        while (third == *incoming || third == *outgoing) ++third;
        const std::size_t thirdEdgeOrbit =
            turn == 1U ? forwardOrbit : reverseOrbit;
        add_owner(segment.sourceFace, faceIt->second.edges[third],
                  thirdEdgeOrbit);
        const auto &record = faceIt->second;
        const SourceEdge &firstCarrier = record.edges[(third + 1U) % 3U];
        const SourceEdge &secondCarrier = record.edges[(third + 2U) % 3U];
        const authority::SourceVertexId apex =
            record.vertices[(third + 2U) % 3U];
        detail::ThirdEdgeChordCandidate chord{thirdEdgeOrbit, std::nullopt,
                                              std::nullopt};
        const auto place = [&](const authority::FieldBoundaryPoint &point) {
          if (point.edge == firstCarrier) {
            chord.firstCarrierApexDistance =
                detail::carrier_apex_distance(point, apex);
          } else if (point.edge == secondCarrier) {
            chord.secondCarrierApexDistance =
                detail::carrier_apex_distance(point, apex);
          }
        };
        if (segment.entryPoint.edge == *segment.incomingCarrier)
          place(segment.entryPoint);
        if (!segment.edgeTransitEntry.has_value() &&
            segmentIndex + 1U < trace->segments.size() &&
            trace->segments[segmentIndex + 1U].entryPoint.edge ==
                segment.outgoingCarrier) {
          place(trace->segments[segmentIndex + 1U].entryPoint);
        }
        thirdEdgeChords[{segment.sourceFace, record.edges[third]}].push_back(
            std::move(chord));
        continue;
      }

      unorderedSegmentFaces.insert(segment.sourceFace);
      const auto entrySupport = segment.entryPoint.source_support();
      if (!entrySupport.has_value()) continue;
      const auto *entryVertex =
          std::get_if<authority::SourceVertexSupport>(&*entrySupport);
      if (entryVertex == nullptr) continue;
      std::optional<std::size_t> sourceCorner;
      for (std::size_t corner = 0U;
           corner < faceIt->second.vertices.size(); ++corner) {
        if (faceIt->second.vertices[corner] == entryVertex->vertex) {
          sourceCorner = corner;
          break;
        }
      }
      const auto outgoing =
          local_edge_index(faceIt->second, segment.outgoingCarrier);
      if (std::getenv("CLAUDE_PORT_CENSUS") != nullptr) {
        const std::size_t visit = segmentIndex - arc.firstSegment;
        const bool edgeOnly =
            claudeVisitRows.has_value() && visit < claudeVisitRows->size() &&
            !(*claudeVisitRows)[visit].cut.has_value() &&
            (*claudeVisitRows)[visit].edgeSideOrbit.has_value();
        std::fprintf(stderr,
                     "CLAUDE_PORT_CENSUS trace=%lld segment=%zu corner=%lld "
                     "outgoingLocal=%lld edgeOnly=%d\n",
                     static_cast<long long>(trace->id.index()), segmentIndex,
                     sourceCorner.has_value()
                         ? static_cast<long long>(*sourceCorner) : -1LL,
                     outgoing.has_value()
                         ? static_cast<long long>(*outgoing) : -1LL,
                     edgeOnly ? 1 : 0);
      }
      if (!sourceCorner.has_value() || !outgoing.has_value() ||
          *outgoing != (*sourceCorner + 1U) % 3U) {
        continue;
      }
      add_owner(segment.sourceFace,
                faceIt->second.edges[(*sourceCorner + 2U) % 3U],
                forwardOrbit);
      add_owner(segment.sourceFace, faceIt->second.edges[*sourceCorner],
                reverseOrbit);
    }
    for (const SourceFace &sourceFace : arc.sourceFaces) {
      if (traceCutFaces.count(sourceFace) == 0U &&
          arcExclusionReasons.count(sourceFace) == 0U) {
        arcExclusionReasons[sourceFace] =
            SurfaceCutGraphTraceCutExclusionReason::Other;
      }
    }
  }

  std::vector<SourceFace> uncutFaces;
  uncutFaces.reserve(embedded.sourceTopology.faces.size());
  for (const auto &[faceKey, record] : embedded.sourceTopology.faces) {
    (void)record;
    if (traceCutFaces.count(faceKey) == 0U) uncutFaces.push_back(faceKey);
  }
  const auto partition = detail::build_source_face_component_partition(
      uncutFaces, embedded.sourceTopology.incidentFaces, barriers);

  const auto vertexTransitCensus =
      detail::build_uncut_component_vertex_transit_census(
          network.candidate_traces(),
          embedded.sourceTopology.incidentFacesByVertex,
          embedded.sourceTopology.incidentFaces, partition, barriers);

  std::vector<SurfaceCutGraphUncutComponentCensus> componentCensuses;
  componentCensuses.reserve(partition.components.size());

  // Restore the pre-CB27 seed sources without treating the heuristic as
  // certified ownership. A unique seed can be propagated; disagreement is
  // published as Conflicting and no winner is selected.
  for (std::size_t component = 0U; component < partition.components.size();
       ++component) {
    const auto &faces = partition.components[component];
    const std::set<SourceFace> componentFaces(faces.begin(), faces.end());
    std::set<std::size_t> owners;

    SurfaceCutGraphUncutComponentCensus census;
    census.component = component;
    census.faces = faces;
    census.partitionIdentity.domainRule =
        UncutComponentPartitionDomainRule::NotTraceCut;
    census.partitionIdentity.barriers.cutGraphCutEdges = true;
    census.partitionIdentity.barriers.embeddedMandatoryArcSourceEdges = true;
    census.partitionIdentity.barriers.embeddedCutArcSourceEdges = true;
    census.partitionIdentity.barriers.nonTerminalTraceCarrierEdges = true;
    census.faceSetDigest = detail::source_face_set_digest(faces);
    census.boundaryCensusPublished = true;
    census.interiorArcIncidenceCensusPublished = true;
    census.vertexTransitCensusPublished = true;

    for (const SourceFace &face : faces) {
      const auto direct = directOwners.find(face);
      if (direct == directOwners.end()) continue;
      for (const std::size_t orbit : direct->second) {
        owners.insert(orbit);
        census.seedOrbitMultiset.push_back(orbit);
      }
    }

    for (const auto &[edge, incident] : embedded.sourceTopology.incidentFaces) {
      std::vector<SourceFace> componentSides;
      for (const SourceFace &face : incident) {
        if (componentFaces.count(face) != 0U) componentSides.push_back(face);
      }
      if (componentSides.empty() ||
          (incident.size() == 2U && componentSides.size() == 2U)) {
        continue;
      }

      for (const SourceFace &componentFace : componentSides) {
        SurfaceCutGraphUncutComponentBoundaryEdgeCensus boundary{.sourceEdge = edge,
                                                                  .componentFace = componentFace,
                                                                  .oppositeFace = {},
                                                                  .sideOwnerOrbits = {},
                                                                  .thirdEdgeChordOrbits = {},
                                                                  .thirdEdgeChordSideOwner = {}};
        boundary.barrierPresent = barriers.count(edge) != 0U;
        const auto barrierClass = expectedBarrierClasses.find(edge);
        if (barrierClass != expectedBarrierClasses.end())
          boundary.barrierClass = barrierClass->second;

        if (incident.size() == 2U) {
          const SourceFace &other =
              incident[0] == componentFace ? incident[1] : incident[0];
          boundary.oppositeFace = other;
          boundary.oppositeFaceTraceCut = traceCutFaces.count(other) != 0U;
          const auto edgeOwner = directOwnersByEdgeSide.find({other, edge});
          boundary.sideOwnerExists =
              edgeOwner != directOwnersByEdgeSide.end() &&
              !edgeOwner->second.empty();
          if (edgeOwner != directOwnersByEdgeSide.end()) {
            boundary.sideOwnerOrbits.assign(edgeOwner->second.begin(),
                                            edgeOwner->second.end());
          }
          boundary.oppositeFaceHasUnorderedSegment =
              unorderedSegmentFaces.count(other) != 0U;
          const auto chords = thirdEdgeChords.find({other, edge});
          if (chords != thirdEdgeChords.end()) {
            for (const auto &chord : chords->second)
              boundary.thirdEdgeChordOrbits.push_back(chord.thirdEdgeOrbit);
            const auto selected = detail::third_edge_side_owner(chords->second);
            if (selected.size() == 1U)
              boundary.thirdEdgeChordSideOwner = *selected.begin();
          }

          if (!boundary.barrierPresent && boundary.oppositeFaceTraceCut) {
            std::optional<std::size_t> seed;
            SurfaceCutGraphUncutComponentSeedRule rule =
                SurfaceCutGraphUncutComponentSeedRule::SingleFaceOwner;
            const auto faceOwner = directOwners.find(other);
            if (faceOwner != directOwners.end() &&
                faceOwner->second.size() == 1U) {
              seed = *faceOwner->second.begin();
            } else if (edgeOwner != directOwnersByEdgeSide.end() &&
                       edgeOwner->second.size() == 1U) {
              seed = *edgeOwner->second.begin();
              rule = SurfaceCutGraphUncutComponentSeedRule::EdgeSideOwner;
            } else if (edgeOwner != directOwnersByEdgeSide.end() &&
                       chords != thirdEdgeChords.end()) {
              seed = detail::nearest_chord_edge_side_seed(
                  edgeOwner->second, chords->second,
                  boundary.oppositeFaceHasUnorderedSegment);
              rule = SurfaceCutGraphUncutComponentSeedRule::
                  NearestThirdEdgeChord;
            }
            if (seed.has_value()) {
              owners.insert(*seed);
              census.seedOrbitMultiset.push_back(*seed);
              census.seedAttributions.push_back(
                  SurfaceCutGraphUncutComponentSeedAttribution{
                      edge, componentFace, other, *seed, rule});
            }
          }
        }
        census.boundaryEdges.push_back(std::move(boundary));
      }
    }

    for (const GlobalTopologyArc &arc : embedded.arcs) {
      if (arc.kind != GlobalTopologyArcKind::Trace) continue;
      const bool meetsComponentInterior = std::any_of(
          arc.sourceFaces.begin(), arc.sourceFaces.end(),
          [&](const SourceFace &face) {
            return componentFaces.count(face) != 0U;
          });
      if (!meetsComponentInterior) continue;
      const std::size_t forwardDart = dart_index(
          GlobalTopologyOrientedArc{arc.id, authority::Orientation::Forward});
      const std::size_t reverseDart = dart_index(
          GlobalTopologyOrientedArc{arc.id, authority::Orientation::Reverse});
      SurfaceCutGraphUncutComponentArcIncidenceCensus arcRow{
          .arc = arc.id,
          .kind = SurfaceCutGraphUncutComponentArcKind::Trace,
          .forwardOrbit = embedded.faceWalk.orbitByDart[forwardDart],
          .reverseOrbit = embedded.faceWalk.orbitByDart[reverseDart],
          .crossedFaces = {}};
      std::vector<SourceFace> crossedFaces = arc.sourceFaces;
      std::sort(crossedFaces.begin(), crossedFaces.end());
      crossedFaces.erase(std::unique(crossedFaces.begin(), crossedFaces.end()),
                         crossedFaces.end());
      arcRow.crossedFaceCount = crossedFaces.size();
      arcRow.crossedFaces.reserve(crossedFaces.size());
      const auto reasons = traceCutExclusionReasons.find(arc.id);
      for (const SourceFace &sourceFace : crossedFaces) {
        SurfaceCutGraphUncutComponentArcFaceCensus faceRow{
            .sourceFace = sourceFace, .certifierComponent = {}, .planComponent = {}, .notTraceCutReason = {}};
        const auto certifierComponent = partition.componentByFace.find(sourceFace);
        if (certifierComponent != partition.componentByFace.end()) {
          faceRow.certifierComponent = certifierComponent->second;
        }
        if (traceCutFaces.count(sourceFace) == 0U) {
          if (reasons != traceCutExclusionReasons.end()) {
            const auto reason = reasons->second.find(sourceFace);
            if (reason != reasons->second.end()) {
              faceRow.notTraceCutReason = reason->second;
            }
          }
          if (!faceRow.notTraceCutReason.has_value()) {
            faceRow.notTraceCutReason =
                SurfaceCutGraphTraceCutExclusionReason::Other;
          }
        }
        arcRow.crossedFaces.push_back(std::move(faceRow));
      }
      arcRow.crossedFacesTruncated = false;
      census.interiorArcIncidences.push_back(std::move(arcRow));
    }

    census.vertexTransits = vertexTransitCensus[component];
    census.boundaryEdgeCount = census.boundaryEdges.size();
    census.interiorArcIncidenceCount = census.interiorArcIncidences.size();
    census.vertexTransitCount = census.vertexTransits.size();
    census.seedAttributionCount = census.seedAttributions.size();
    census.seedOrbits.assign(owners.begin(), owners.end());
    census.ownershipStatus =
        owners.empty()
            ? SurfaceCutGraphSourceFaceOwnershipStatus::Unavailable
            : owners.size() == 1U
                  ? SurfaceCutGraphSourceFaceOwnershipStatus::Established
                  : SurfaceCutGraphSourceFaceOwnershipStatus::Conflicting;

    if (!owners.empty()) {
      for (const SourceFace &face : faces) directOwners[face] = owners;
    }
    componentCensuses.push_back(std::move(census));
  }

  OwnershipBuild build;
  build.owners.reserve(embedded.sourceTopology.faces.size());
  for (const auto &[faceKey, record] : embedded.sourceTopology.faces) {
    (void)record;
    SurfaceCutGraphSourceFaceOwnership owner{
        .sourceFace = faceKey, .certifiedFaceOrbits = {}, .traceFragmentSides = {}};
    const auto found = directOwners.find(faceKey);
    if (found == directOwners.end() || found->second.empty()) {
      owner.status = SurfaceCutGraphSourceFaceOwnershipStatus::Unavailable;
    } else {
      owner.certifiedFaceOrbits.assign(found->second.begin(),
                                       found->second.end());
      for (const std::size_t orbit : owner.certifiedFaceOrbits) {
        if (certificateFaceOrbits.count(orbit) == 0U) {
          SurfaceCutGraphError failure =
              cut_error(
                  SurfaceCutGraphErrorCode::SourceFaceOwnershipNotEstablished);
          failure.sourceFace = faceKey;
          return failure;
        }
      }
      if (traceCutFaces.count(faceKey) != 0U ||
          owner.certifiedFaceOrbits.size() == 1U) {
        owner.status = SurfaceCutGraphSourceFaceOwnershipStatus::Established;
      } else {
        owner.status = SurfaceCutGraphSourceFaceOwnershipStatus::Conflicting;
      }
    }

    const auto sides = traceSides.find(faceKey);
    if (sides != traceSides.end()) owner.traceFragmentSides = sides->second;
    std::sort(owner.traceFragmentSides.begin(),
              owner.traceFragmentSides.end());
    owner.traceFragmentSides.erase(
        std::unique(owner.traceFragmentSides.begin(),
                    owner.traceFragmentSides.end()),
        owner.traceFragmentSides.end());
    build.owners.push_back(std::move(owner));
  }

  build.conflicts = detail::build_certified_owner_conflict_census(
      embedded.sourceTopology.incidentFaces, build.owners, barriers,
      expectedBarrierClasses);
  build.conflictCensusPublished = true;
  build.uncutComponentCensuses = std::move(componentCensuses);
  build.uncutComponentCensusPublished = true;
  return build;
}

CertificateResult certify_actual_embedded_topology(
    const EmbeddedGraphTopology &embedded,
    const FieldAlignedCurveNetwork &network,
    const std::vector<authority::SourceEdgeTopologyKey> &cutEdges,
    const std::vector<SurfaceCutCandidateEvidence> &cutCandidates) {
  using namespace embedded_graph_topology_detail;
  const auto exteriorBuild=exterior_boundary_orbits(embedded.sourceTopology,network,embedded.arcs,embedded.faceWalk);
  if(const auto *failure=std::get_if<GlobalTopologyPlanError>(&exteriorBuild)) return topology_error(*failure);
  const auto &exterior=std::get<std::set<std::size_t>>(exteriorBuild);
  const auto boundaryLoops=source_boundary_loop_count(embedded.sourceTopology);
  if(!boundaryLoops.has_value()) return cut_error(SurfaceCutGraphErrorCode::NonManifoldSource);
  std::set<authority::SourceVertexId> sourceVertices; std::set<authority::SourceComponentId> sourceComponents;
  for(const auto &[faceKey,face]:embedded.sourceTopology.faces){(void)faceKey;sourceComponents.insert(face.component);sourceVertices.insert(face.vertices.begin(),face.vertices.end());}
  const std::size_t graphComponents=actual_graph_component_count(embedded), sourceComponentCount=sourceComponents.size(), totalOrbits=embedded.faceWalk.orbits.size();
  if(exterior.size()>totalOrbits) return cut_error(SurfaceCutGraphErrorCode::CellularityNotEstablished);
  const std::size_t countedFaces=totalOrbits-exterior.size();
  const int correction=graphComponents>=sourceComponentCount?static_cast<int>(graphComponents-sourceComponentCount):0;
  const int sourceEuler=static_cast<int>(sourceVertices.size())-static_cast<int>(embedded.sourceTopology.incidentFaces.size())+static_cast<int>(embedded.sourceTopology.faces.size());
  const int graphEuler=static_cast<int>(embedded.cutNodes.combinedNodeExtent)-static_cast<int>(embedded.arcs.size())+static_cast<int>(countedFaces)-correction;
  const bool discEmbeddingEstablished=graphComponents==sourceComponentCount && exterior.size()==*boundaryLoops && graphEuler==sourceEuler;
  SurfaceCutGraphCellularityCertificate certificate;
  certificate.vertexCount=embedded.cutNodes.combinedNodeExtent; certificate.edgeCount=embedded.arcs.size(); certificate.totalOrbitCount=totalOrbits; certificate.excludedBoundaryOrbitCount=exterior.size(); certificate.sourceBoundaryLoopCount=*boundaryLoops; certificate.faceCount=countedFaces; certificate.graphComponentCount=graphComponents; certificate.sourceComponentCount=sourceComponentCount; certificate.disconnectedComponentCorrection=correction; certificate.eulerCharacteristic=graphEuler; certificate.sourceEulerCharacteristic=sourceEuler; certificate.cutCandidates=cutCandidates;
  certificate.faces.reserve(countedFaces);
  for (std::size_t orbit = 0U; orbit < totalOrbits; ++orbit) {
    if (exterior.count(orbit) != 0U) continue;
    const auto &boundary = embedded.faceWalk.orbits[orbit];
    if (boundary.empty())
      return cut_error(SurfaceCutGraphErrorCode::CellularityNotEstablished);
    const auto anchor = *std::min_element(
        boundary.begin(), boundary.end(), [](const auto lhs, const auto rhs) {
          return std::tie(lhs.arc, lhs.orientation) <
                 std::tie(rhs.arc, rhs.orientation);
        });
    certificate.faces.push_back(
        {orbit, 1U, boundary.size(), discEmbeddingEstablished, anchor.arc,
         anchor.orientation});
  }
  certificate.sourceFaceCount = embedded.sourceTopology.faces.size();
  if (discEmbeddingEstablished) {
    std::set<std::size_t> certificateFaceOrbits;
    for (const auto &face : certificate.faces) certificateFaceOrbits.insert(face.orbit);
    const auto ownershipBuild = build_source_face_ownership(
        embedded, network, cutEdges, certificateFaceOrbits);
    if (const auto *failure =
            std::get_if<SurfaceCutGraphError>(&ownershipBuild))
      return *failure;
    const auto &ownership = std::get<OwnershipBuild>(ownershipBuild);
    certificate.sourceFaceOwners = ownership.owners;
    certificate.certifiedOwnerConflictCensusPublished =
        ownership.conflictCensusPublished;
    certificate.certifiedOwnerConflictCensus = ownership.conflicts;
    certificate.uncutComponentCensusPublished =
        ownership.uncutComponentCensusPublished;
    certificate.uncutComponentCensuses = ownership.uncutComponentCensuses;
  }
  return certificate;
}

std::uint64_t candidate_hash(const SurfaceCutGraphCandidate &candidate) noexcept {
  std::uint64_t hash=kFnvOffset; hash_consume(hash,candidate.sourceDigest);hash_consume(hash,candidate.atlasDigest);hash_consume(hash,candidate.networkDigest);hash_consume(hash,candidate.cutEdges.size());for(const auto &edge:candidate.cutEdges)hash_edge(hash,edge);
  const auto &c=candidate.certificate; hash_consume(hash,static_cast<std::uint64_t>(c.complex));hash_consume(hash,c.vertexCount);hash_consume(hash,c.edgeCount);hash_consume(hash,c.totalOrbitCount);hash_consume(hash,c.excludedBoundaryOrbitCount);hash_consume(hash,c.sourceBoundaryLoopCount);hash_consume(hash,c.faceCount);hash_consume(hash,c.graphComponentCount);hash_consume(hash,c.sourceComponentCount);hash_consume(hash,static_cast<std::uint64_t>(static_cast<std::int64_t>(c.disconnectedComponentCorrection)));hash_consume(hash,static_cast<std::uint64_t>(static_cast<std::int64_t>(c.eulerCharacteristic)));hash_consume(hash,static_cast<std::uint64_t>(static_cast<std::int64_t>(c.sourceEulerCharacteristic)));hash_consume(hash,c.saturationUsed?1U:0U);if(c.saturationLocus.has_value()){for(const auto vertex:c.saturationLocus->vertices())hash_id(hash,vertex);}else{hash_consume(hash,0U);}hash_consume(hash,c.saturationPromotedEdgeCount);hash_consume(hash,c.faces.size());for(const auto &face:c.faces){hash_consume(hash,face.orbit);hash_consume(hash,face.boundaryWalkCount);hash_consume(hash,face.boundaryArcCount);hash_consume(hash,face.discTopologyEstablished?1U:0U);hash_consume(hash,face.boundaryAnchorArc.has_value()?1U:0U);if(face.boundaryAnchorArc.has_value())hash_id(hash,*face.boundaryAnchorArc);hash_consume(hash,static_cast<std::uint64_t>(face.boundaryAnchorOrientation));}hash_consume(hash,c.sourceFaceCount);hash_consume(hash,c.sourceFaceOwners.size());for(const auto &owner:c.sourceFaceOwners){hash_face(hash,owner.sourceFace);hash_consume(hash,owner.certifiedFaceOrbits.size());for(const auto orbit:owner.certifiedFaceOrbits)hash_consume(hash,orbit);hash_consume(hash,owner.traceFragmentSides.size());for(const auto &side:owner.traceFragmentSides){hash_id(hash,side.trace);hash_consume(hash,side.segmentIndex);hash_consume(hash,static_cast<std::uint64_t>(side.orientation));hash_consume(hash,side.orbit);}}hash_consume(hash,c.cutCandidates.size());for(const auto &e:c.cutCandidates){hash_edge(hash,e.sourceEdge);hash_consume(hash,static_cast<std::uint64_t>(e.classification));hash_consume(hash,e.selected?1U:0U);}hash_owner_status_and_conflicts(hash, c);return hash;
}


std::uint64_t candidate_semantic_hash(
    const SurfaceCutGraphCandidate &candidate,
    const std::uint64_t networkSemanticDigest) noexcept {
  std::uint64_t hash = kFnvOffset;
  hash_consume(hash, candidate.sourceDigest);
  hash_consume(hash, networkSemanticDigest);
  hash_consume(hash, candidate.cutEdges.size());
  for (const auto &edge : candidate.cutEdges) hash_edge(hash, edge);

  const auto &certificate = candidate.certificate;
  hash_consume(hash, static_cast<std::uint64_t>(certificate.complex));
  hash_consume(hash, certificate.vertexCount);
  hash_consume(hash, certificate.edgeCount);
  hash_consume(hash, certificate.totalOrbitCount);
  hash_consume(hash, certificate.excludedBoundaryOrbitCount);
  hash_consume(hash, certificate.sourceBoundaryLoopCount);
  hash_consume(hash, certificate.faceCount);
  hash_consume(hash, certificate.graphComponentCount);
  hash_consume(hash, certificate.sourceComponentCount);
  hash_consume(hash, static_cast<std::uint64_t>(static_cast<std::int64_t>(
                         certificate.disconnectedComponentCorrection)));
  hash_consume(hash, static_cast<std::uint64_t>(
                         static_cast<std::int64_t>(certificate.eulerCharacteristic)));
  hash_consume(hash, static_cast<std::uint64_t>(static_cast<std::int64_t>(
                         certificate.sourceEulerCharacteristic)));
  hash_consume(hash, certificate.faces.size());
  for (const auto &face : certificate.faces) {
    // The orbit ordinal is producer-local enumeration. The boundary anchor is
    // the independently re-derivable content identity for this face walk.
    hash_consume(hash, face.orbit);
    hash_consume(hash, face.boundaryWalkCount);
    hash_consume(hash, face.boundaryArcCount);
    hash_consume(hash, face.discTopologyEstablished ? 1U : 0U);
    hash_consume(hash, face.boundaryAnchorArc.has_value() ? 1U : 0U);
    if (face.boundaryAnchorArc.has_value()) hash_id(hash, *face.boundaryAnchorArc);
    hash_consume(hash,
                 static_cast<std::uint64_t>(face.boundaryAnchorOrientation));
  }
  hash_consume(hash, certificate.sourceFaceCount);
  hash_consume(hash, certificate.sourceFaceOwners.size());
  for (const auto &owner : certificate.sourceFaceOwners) {
    hash_face(hash, owner.sourceFace);
    hash_consume(hash, owner.certifiedFaceOrbits.size());
    for (const auto orbit : owner.certifiedFaceOrbits) hash_consume(hash, orbit);
    hash_consume(hash, owner.traceFragmentSides.size());
    for (const auto &side : owner.traceFragmentSides) {
      hash_id(hash, side.trace);
      hash_consume(hash, side.segmentIndex);
      hash_consume(hash, static_cast<std::uint64_t>(side.orientation));
      hash_consume(hash, side.orbit);
    }
  }
  hash_consume(hash, certificate.cutCandidates.size());
  for (const auto &evidence : certificate.cutCandidates) {
    hash_edge(hash, evidence.sourceEdge);
    hash_consume(hash, static_cast<std::uint64_t>(evidence.classification));
    hash_consume(hash, evidence.selected ? 1U : 0U);
  }
  hash_owner_status_and_conflicts(hash, certificate);
  return hash;
}

using CandidateResult=std::variant<SurfaceCutGraphCandidate,SurfaceCutGraphError>;
thread_local surface_cut_graph_test_detail::S4ExecutionDiagnostics
    g_lastS4ExecutionDiagnostics;


// CLAUDE_bounded_trace cut-stage diagnostics (scratch only). Output goes to stderr and only when
// the environment variable CLAUDE_BOUNDED_CUTDIAG is 1.
using embedded_graph_topology_detail::SourceTopologyIndex;

bool claude_cut_diag_enabled() {
  const char *value = std::getenv("CLAUDE_BOUNDED_CUTDIAG");
  return value != nullptr && value[0] == '1';
}

bool claude_s4_enabled() {
  const char *value = std::getenv("CLAUDE_BOUNDED_NO_S4");
  return !(value != nullptr && value[0] == '1');
}

void claude_emit(const std::string &line) {
  std::fputs(line.c_str(), stderr);
  std::fputc('\n', stderr);
}

std::string claude_edge_text(const authority::SourceEdgeTopologyKey &edge) {
  return std::to_string(edge.first().index()) + "-" + std::to_string(edge.second().index());
}

std::string claude_face_text(const authority::SourceFaceTopologyKey &face) {
  const auto vertices = face.vertices();
  return std::to_string(vertices[0].index()) + "," + std::to_string(vertices[1].index()) + "," +
         std::to_string(vertices[2].index());
}

std::string claude_ids_text(const std::set<std::size_t> &ids) {
  if (ids.empty()) return "-";
  std::string text;
  for (const std::size_t id : ids) {
    if (!text.empty()) text += ",";
    text += std::to_string(id);
  }
  return text;
}

using ClaudeEdgeIds = std::map<authority::SourceEdgeTopologyKey, std::set<std::size_t>>;

struct ClaudeEdgeTraceMaps {
  ClaudeEdgeIds crossed;  // the same points trace_crossed_source_edges reads
  ClaudeEdgeIds slid;     // outgoing carriers of slide segments
  ClaudeEdgeIds ended;    // terminal barriers
};

ClaudeEdgeTraceMaps claude_edge_trace_maps(const FieldAlignedCurveNetwork &network) {
  ClaudeEdgeTraceMaps maps;
  for (const auto &trace : network.candidate_traces()) {
    const std::size_t id = trace.id.index();
    for (const auto &segment : trace.segments) {
      if (segment.incomingCarrier.has_value() &&
          exact_interior_parameter(segment.entryPoint.parameter))
        maps.crossed[*segment.incomingCarrier].insert(id);
      if (segment.edgeTransitExit.has_value() &&
          exact_interior_parameter(segment.edgeTransitExit->parameter))
        maps.crossed[segment.outgoingCarrier].insert(id);
      if (segment.edgeTransitEntry.has_value() || segment.edgeTransitExit.has_value())
        maps.slid[segment.outgoingCarrier].insert(id);
    }
    if (trace.terminalPoint.has_value() &&
        exact_interior_parameter(trace.terminalPoint->parameter))
      maps.crossed[trace.terminalPoint->edge].insert(id);
    if (trace.terminalBarrier.has_value()) maps.ended[*trace.terminalBarrier].insert(id);
  }
  return maps;
}

std::string claude_lookup(const ClaudeEdgeIds &ids, const authority::SourceEdgeTopologyKey &edge) {
  const auto found = ids.find(edge);
  return found == ids.end() ? std::string("-") : claude_ids_text(found->second);
}

void claude_dump_traces(const FieldAlignedCurveNetwork &network) {
  for (const auto &trace : network.candidate_traces()) {
    std::string end = "open";
    if (trace.terminalSingularity.has_value())
      end = "singularity=" + std::to_string(trace.terminalSingularity->index());
    else if (trace.terminalContact.has_value())
      end = "contact";
    else if (trace.terminalLimitCycle.has_value())
      end = "limitCycle";
    else if (trace.terminalBarrier.has_value())
      end = "barrier=" + claude_edge_text(*trace.terminalBarrier);
    else if (trace.terminalPoint.has_value())
      end = "edgePoint=" + claude_edge_text(trace.terminalPoint->edge);
    claude_emit("CLAUDE_CUT trace id=" + std::to_string(trace.id.index()) +
                " singularity=" + std::to_string(trace.singularity.index()) +
                " sourceVertex=" + std::to_string(trace.sourceVertex.index()) +
                " segments=" + std::to_string(trace.segments.size()) + " end=" + end);
    for (std::size_t k = 0; k < trace.segments.size(); ++k) {
      const auto &segment = trace.segments[k];
      const std::string incoming = segment.incomingCarrier.has_value()
                                       ? claude_edge_text(*segment.incomingCarrier)
                                       : std::string("-");
      claude_emit("CLAUDE_CUT segment trace=" + std::to_string(trace.id.index()) +
                  " k=" + std::to_string(k) + " face=" + claude_face_text(segment.sourceFace) +
                  " in=" + incoming + " out=" + claude_edge_text(segment.outgoingCarrier) +
                  " slideEntry=" + (segment.edgeTransitEntry.has_value() ? "1" : "0") +
                  " slideExit=" + (segment.edgeTransitExit.has_value() ? "1" : "0"));
    }
  }
}

void claude_dump_components(
    const SourceTopologyIndex &topology,
    const std::vector<std::vector<authority::SourceFaceTopologyKey>> &components,
    const std::set<authority::SourceEdgeTopologyKey> &barriers,
    const std::set<authority::SourceEdgeTopologyKey> &mandatory,
    const std::set<authority::SourceEdgeTopologyKey> &traceCrossed,
    const std::set<authority::SourceEdgeTopologyKey> &slideCarriers,
    const std::set<authority::SourceEdgeTopologyKey> &cuts,
    const std::set<authority::SourceEdgeTopologyKey> &candidates,
    const ClaudeEdgeTraceMaps &maps) {
  for (std::size_t c = 0; c < components.size(); ++c) {
    const auto &component = components[c];
    const auto disc = proposal_component_is_disc(topology, component, barriers);
    const bool isDisc = disc.has_value() && *disc;
    claude_emit("CLAUDE_CUT component index=" + std::to_string(c) +
                " faces=" + std::to_string(component.size()) + " disc=" + (isDisc ? "1" : "0"));
    if (isDisc) continue;
    const std::set<authority::SourceFaceTopologyKey> members(component.begin(), component.end());
    for (const auto &face : component)
      claude_emit("CLAUDE_CUT face comp=" + std::to_string(c) + " v=" + claude_face_text(face));
    std::set<authority::SourceEdgeTopologyKey> edges;
    for (const auto &face : component) {
      const auto found = topology.faces.find(face);
      if (found == topology.faces.end()) continue;
      for (const auto &edge : found->second.edges) edges.insert(edge);
    }
    for (const auto &edge : edges) {
      std::size_t incidentCount = 0U;
      std::size_t inside = 0U;
      const auto incidentIt = topology.incidentFaces.find(edge);
      if (incidentIt != topology.incidentFaces.end()) {
        incidentCount = incidentIt->second.size();
        for (const auto &incidentFace : incidentIt->second)
          if (members.count(incidentFace) != 0U) ++inside;
      }
      claude_emit("CLAUDE_CUT edge comp=" + std::to_string(c) + " e=" + claude_edge_text(edge) +
                  " incident=" + std::to_string(incidentCount) +
                  " inside=" + std::to_string(inside) +
                  " m=" + (mandatory.count(edge) != 0U ? "1" : "0") +
                  " t=" + (traceCrossed.count(edge) != 0U ? "1" : "0") +
                  " c=" + (cuts.count(edge) != 0U ? "1" : "0") +
                  " s=" + (slideCarriers.count(edge) != 0U ? "1" : "0") +
                  " cand=" + (candidates.count(edge) != 0U ? "1" : "0") +
                  " crossedBy=" + claude_lookup(maps.crossed, edge) +
                  " slidBy=" + claude_lookup(maps.slid, edge) +
                  " endOf=" + claude_lookup(maps.ended, edge));
    }
  }
}

void claude_dump_refusal(
    const char *site, const std::size_t iteration, const SourceTopologyIndex &topology,
    const FieldAlignedCurveNetwork &network,
    const std::set<authority::SourceEdgeTopologyKey> &mandatory,
    const std::set<authority::SourceEdgeTopologyKey> &traceCrossed,
    const std::set<authority::SourceEdgeTopologyKey> &slideCarriers,
    const std::set<authority::SourceEdgeTopologyKey> &cuts,
    const std::set<authority::SourceEdgeTopologyKey> &barriers,
    const std::vector<std::vector<authority::SourceFaceTopologyKey>> &components,
    const std::vector<authority::SourceEdgeTopologyKey> &saturationEdges) {
  if (!claude_cut_diag_enabled()) return;
  const std::set<authority::SourceEdgeTopologyKey> candidates(saturationEdges.begin(),
                                                              saturationEdges.end());
  claude_emit(std::string("CLAUDE_CUT refusal site=") + site +
              " iteration=" + std::to_string(iteration) +
              " faces=" + std::to_string(topology.faces.size()) +
              " edges=" + std::to_string(topology.incidentFaces.size()) +
              " mandatory=" + std::to_string(mandatory.size()) +
              " traceCrossed=" + std::to_string(traceCrossed.size()) +
              " slideCarriers=" + std::to_string(slideCarriers.size()) +
              " cuts=" + std::to_string(cuts.size()) +
              " barriers=" + std::to_string(barriers.size()) +
              " components=" + std::to_string(components.size()) +
              " saturationCandidates=" + std::to_string(saturationEdges.size()));
  const ClaudeEdgeTraceMaps maps = claude_edge_trace_maps(network);
  claude_dump_components(topology, components, barriers, mandatory, traceCrossed, slideCarriers,
                         cuts, candidates, maps);
  claude_dump_traces(network);
}

void claude_iteration_line(const std::size_t iteration, const std::size_t cutCount,
                           const SurfaceCutGraphCellularityCertificate &certificate) {
  if (!claude_cut_diag_enabled()) return;
  claude_emit("CLAUDE_CUT iteration=" + std::to_string(iteration) +
              " cuts=" + std::to_string(cutCount) +
              " proves=" + (certificate.proves_embedded_cellularity() ? "1" : "0") +
              " eulerGraph=" + std::to_string(static_cast<long long>(certificate.eulerCharacteristic)) +
              " eulerSource=" + std::to_string(static_cast<long long>(certificate.sourceEulerCharacteristic)) +
              " graphComponents=" + std::to_string(static_cast<long long>(certificate.graphComponentCount)) +
              " sourceComponents=" + std::to_string(static_cast<long long>(certificate.sourceComponentCount)) +
              " excludedBoundaryOrbits=" + std::to_string(static_cast<long long>(certificate.excludedBoundaryOrbitCount)) +
              " sourceBoundaryLoops=" + std::to_string(static_cast<long long>(certificate.sourceBoundaryLoopCount)) +
              " totalOrbits=" + std::to_string(static_cast<long long>(certificate.totalOrbitCount)) +
              " countedFaces=" + std::to_string(static_cast<long long>(certificate.faceCount)) +
              " correction=" + std::to_string(static_cast<long long>(certificate.disconnectedComponentCorrection)));
}

void claude_iteration_early(const std::size_t iteration, const std::size_t cutCount) {
  if (!claude_cut_diag_enabled()) return;
  claude_emit("CLAUDE_CUT iteration=" + std::to_string(iteration) +
              " earlyRejected=1 cuts=" + std::to_string(cutCount));
}


void claude_invariant_line(
    const std::size_t iteration, const std::size_t cutCount,
    const embedded_graph_topology_detail::FixedCandidateTopologyInvariant &invariant,
    const embedded_graph_topology_detail::EmbeddedGraphTopology &embedded) {
  if (!claude_cut_diag_enabled()) return;
  claude_emit("CLAUDE_CUT invariant iteration=" + std::to_string(iteration) +
              " cuts=" + std::to_string(cutCount) +
              " rejects=" + (invariant.rejects ? "1" : "0") +
              " V=" + std::to_string(invariant.vertexCount) +
              " E=" + std::to_string(invariant.edgeCount) +
              " k=" + std::to_string(invariant.graphComponentCount) +
              " c=" + std::to_string(invariant.sourceComponentCount) +
              " b1=" + std::to_string(static_cast<long long>(invariant.firstBetti)) +
              " required=" + std::to_string(static_cast<long long>(invariant.requiredFaceCount)) +
              " observed=" + std::to_string(invariant.observedComplementComponentCount) +
              " chi=" + std::to_string(invariant.sourceEulerCharacteristic));
  const std::size_t nodeCount = embedded.cutNodes.combinedNodeExtent;
  std::vector<std::size_t> parent(nodeCount);
  std::iota(parent.begin(), parent.end(), 0U);
  const auto root = [&](const auto &self, std::size_t v) -> std::size_t {
    return parent[v] == v ? v : self(self, parent[v]);
  };
  for (const auto &arc : embedded.arcs) {
    const std::size_t a = root(root, arc.firstNode.index());
    const std::size_t b = root(root, arc.secondNode.index());
    if (a != b) parent[std::max(a, b)] = std::min(a, b);
  }
  struct Group {
    std::size_t arcs = 0U, mandatory = 0U, trace = 0U, cut = 0U;
    std::set<std::size_t> traces;
  };
  std::map<std::size_t, Group> groups;
  for (const auto &arc : embedded.arcs) {
    Group &group = groups[root(root, arc.firstNode.index())];
    ++group.arcs;
    if (arc.kind == GlobalTopologyArcKind::Mandatory) ++group.mandatory;
    else if (arc.kind == GlobalTopologyArcKind::Trace) ++group.trace;
    else ++group.cut;
    if (arc.trace.has_value()) group.traces.insert(arc.trace->index());
  }
  std::size_t index = 0U;
  for (const auto &entry : groups) {
    std::string traceIds;
    for (const auto traceId : entry.second.traces)
      traceIds += (traceIds.empty() ? "" : ",") + std::to_string(traceId);
    claude_emit("CLAUDE_CUT graphcomp iteration=" + std::to_string(iteration) +
                " index=" + std::to_string(index++) +
                " arcs=" + std::to_string(entry.second.arcs) +
                " mandatory=" + std::to_string(entry.second.mandatory) +
                " trace=" + std::to_string(entry.second.trace) +
                " cut=" + std::to_string(entry.second.cut) +
                " traceIds=" + traceIds);
  }
}

void claude_proposal_line(const std::size_t iteration, const std::size_t cutCount,
                          const std::size_t componentCount, const std::size_t nonDiscCount,
                          const bool added) {
  if (!claude_cut_diag_enabled()) return;
  claude_emit("CLAUDE_CUT proposal iteration=" + std::to_string(iteration) +
              " cuts=" + std::to_string(cutCount) +
              " barrierComponents=" + std::to_string(componentCount) +
              " nonDisc=" + std::to_string(nonDiscCount) +
              " added=" + (added ? "1" : "0"));
}

void claude_saturation_line(const std::size_t iteration, const std::size_t nonDiscFaceCount,
                            const std::size_t candidateCount) {
  if (!claude_cut_diag_enabled()) return;
  claude_emit("CLAUDE_CUT saturation iteration=" + std::to_string(iteration) +
              " nonDiscFaces=" + std::to_string(nonDiscFaceCount) +
              " candidates=" + std::to_string(candidateCount));
}


void claude_face_line(const std::size_t iteration,
                      const SurfaceCutGraphCellularityCertificate &certificate,
                      const embedded_graph_topology_detail::EmbeddedGraphTopology &embedded) {
  if (!claude_cut_diag_enabled()) return;
  std::size_t discFaces = 0U, walkNotOne = 0U, notEstablished = 0U, arcZero = 0U;
  std::size_t mandatoryAnchors = 0U, cutAnchors = 0U, traceAnchors = 0U, noAnchor = 0U;
  std::size_t printed = 0U;
  for (const auto &face : certificate.faces) {
    if (face.proves_disc_topology()) { ++discFaces; continue; }
    if (face.boundaryWalkCount != 1U) ++walkNotOne;
    if (!face.discTopologyEstablished) ++notEstablished;
    if (face.boundaryArcCount == 0U) ++arcZero;
    std::string anchor = "none";
    if (face.boundaryAnchorArc.has_value()) {
      ++traceAnchors;
      anchor = "arc" + std::to_string(face.boundaryAnchorArc->index());
      for (const auto &arc : embedded.arcs) {
        if (arc.id.index() != face.boundaryAnchorArc->index()) continue;
        if (arc.kind == GlobalTopologyArcKind::Mandatory) { anchor += ":M"; --traceAnchors; ++mandatoryAnchors; }
        else if (arc.kind == GlobalTopologyArcKind::Trace)
          anchor += ":T" + std::to_string(arc.trace.has_value() ? arc.trace->index() : 999999U);
        else { anchor += ":C"; --traceAnchors; ++cutAnchors; }
        break;
      }
    } else {
      ++noAnchor;
    }
    if (printed < 40U) {
      ++printed;
      claude_emit("CLAUDE_CUT badface iteration=" + std::to_string(iteration) +
                  " orbit=" + std::to_string(face.orbit) +
                  " walks=" + std::to_string(face.boundaryWalkCount) +
                  " arcs=" + std::to_string(face.boundaryArcCount) +
                  " disc=" + (face.discTopologyEstablished ? "1" : "0") +
                  " anchor=" + anchor);
    }
  }
  claude_emit("CLAUDE_CUT facesummary iteration=" + std::to_string(iteration) +
              " total=" + std::to_string(certificate.faces.size()) +
              " discFaces=" + std::to_string(discFaces) +
              " walkNotOne=" + std::to_string(walkNotOne) +
              " notEstablished=" + std::to_string(notEstablished) +
              " arcZero=" + std::to_string(arcZero) +
              " anchorTraceOrOther=" + std::to_string(traceAnchors) +
              " anchorMandatory=" + std::to_string(mandatoryAnchors) +
              " anchorCut=" + std::to_string(cutAnchors) +
              " noAnchor=" + std::to_string(noAnchor) +
              " V=" + std::to_string(certificate.vertexCount) +
              " E=" + std::to_string(certificate.edgeCount) +
              " totalOrbits=" + std::to_string(certificate.totalOrbitCount) +
              " excluded=" + std::to_string(certificate.excludedBoundaryOrbitCount) +
              " faceCount=" + std::to_string(certificate.faceCount));
}

CandidateResult canonical_candidate(
    const Eigen::MatrixXi &sourceFaces, const std::size_t sourceVertexCount,
    const SourceTopologyRegions &sourceAuthority,
    const authority::FieldTransportAtlas &fieldTransportAtlas,
    const FieldAlignedCurveNetwork &network, const bool enableS4,
    surface_cut_graph_test_detail::S4ExecutionDiagnostics *diagnostics) {
  using namespace embedded_graph_topology_detail;
  const auto topology=build_source_index(sourceFaces,sourceVertexCount,sourceAuthority); if(!topology.has_value())return cut_error(SurfaceCutGraphErrorCode::InvalidSourceBinding);
  if(!fieldTransportAtlas.matches_source_faces(sourceFaces,sourceAuthority,sourceVertexCount)||!fieldTransportAtlas.quadrangulability().established())return cut_error(SurfaceCutGraphErrorCode::InvalidAtlasBinding);
  if(network.source_digest()!=fieldTransportAtlas.quadrangulability().source_digest()||network.atlas_digest()!=authority::field_transport_atlas_hash(fieldTransportAtlas))return cut_error(SurfaceCutGraphErrorCode::InvalidNetworkBinding);
  if(network.nodes().empty()&&network.mandatory_edges().empty()&&network.candidate_traces().empty()){
    const auto boundaryLoops=source_boundary_loop_count(*topology);
    if(!boundaryLoops.has_value())return cut_error(SurfaceCutGraphErrorCode::NonManifoldSource);
    if(*boundaryLoops==0U&&!topology->faces.empty()){auto failure=cut_error(SurfaceCutGraphErrorCode::EmptyNetworkOnClosedSurface);failure.sourceFace=topology->faces.begin()->first;return failure;}
  }
  const auto mandatory=mandatory_source_edges(network); for(const auto &edge:mandatory)if(topology->incidentFaces.count(edge)==0U){auto failure=cut_error(SurfaceCutGraphErrorCode::InvalidNetworkBinding);failure.sourceEdge=edge;return failure;}
  const auto crossedBuild=trace_crossed_source_edges(*topology,network);if(const auto *failure=std::get_if<SurfaceCutGraphError>(&crossedBuild))return *failure;const auto &traceCrossed=std::get<std::set<authority::SourceEdgeTopologyKey>>(crossedBuild);const auto slideCarriers=trace_slide_carrier_source_edges(network);
  // Arcs no pruning may remove: mandatory, trace-crossed, slide carriers, and
  // every carrier or terminal edge of a candidate trace.
  std::set<authority::SourceEdgeTopologyKey> fixedArcs = mandatory;
  fixedArcs.insert(traceCrossed.begin(), traceCrossed.end());
  fixedArcs.insert(slideCarriers.begin(), slideCarriers.end());
  for (const auto &trace : network.candidate_traces()) {
    for (const auto &segment : trace.segments) {
      if (segment.incomingCarrier.has_value()) fixedArcs.insert(*segment.incomingCarrier);
      fixedArcs.insert(segment.outgoingCarrier);
    }
    if (trace.terminalPoint.has_value()) fixedArcs.insert(trace.terminalPoint->edge);
  }
  std::set<authority::SourceEdgeTopologyKey> cuts;
  bool saturationUsed=false;std::optional<authority::SourceFaceTopologyKey> saturationLocus;std::size_t saturationPromotedEdgeCount=0U;
  std::size_t certificationAttemptIndex = 0U;
  while (true) {
    const auto evidence =
        classify_cut_candidates(*topology, mandatory, traceCrossed, slideCarriers, cuts);
    const std::vector<authority::SourceEdgeTopologyKey> cutVector(cuts.begin(),
                                                                  cuts.end());
    const auto embeddedBuild = build_embedded_graph_topology(
        sourceFaces, sourceVertexCount, sourceAuthority, network, cutVector);
    if (const auto *failure =
            std::get_if<GlobalTopologyPlanError>(&embeddedBuild)) {
      auto result = topology_error(*failure);
      annotate_failure_euler_census(result, *topology, network, cutVector);
      result.cutCandidates = evidence;
      result.certificationAttemptIndex = certificationAttemptIndex;
      result.certificationCutEdgeCount = cuts.size();
      return result;
    }
    const auto &embedded = std::get<EmbeddedGraphTopology>(embeddedBuild);

    bool earlyRejected = false;
    if (enableS4) {
      const auto invariant = fixed_candidate_topology_invariant(embedded);
      if (invariant.has_value()) {
        claude_invariant_line(certificationAttemptIndex, cuts.size(), *invariant, embedded);
        if (diagnostics != nullptr) ++diagnostics->candidateEvaluations;
        if (invariant->rejects) {
          earlyRejected = true;
          claude_iteration_early(certificationAttemptIndex, cuts.size());
          if (diagnostics != nullptr) {
            ++diagnostics->earlyRejectedCandidates;
            ++diagnostics->bypassedFinalCertificationAttempts;
          }
        }
      }
    }

    if (!earlyRejected) {
      if (diagnostics != nullptr) ++diagnostics->fullCertificationAttempts;
      const auto certificateBuild = certify_actual_embedded_topology(
          embedded, network, cutVector, evidence);
      if (const auto *failure =
              std::get_if<SurfaceCutGraphError>(&certificateBuild)) {
        auto result = *failure;
        annotate_failure_euler_census(result, *topology, network, cutVector);
        result.cutCandidates = evidence;
        result.certificationAttemptIndex = certificationAttemptIndex;
        result.certificationCutEdgeCount = cuts.size();
        return result;
      }
      auto certificate =
          std::get<SurfaceCutGraphCellularityCertificate>(certificateBuild);
      claude_iteration_line(certificationAttemptIndex, cuts.size(), certificate);
      claude_face_line(certificationAttemptIndex, certificate, embedded);
      if (certificate.proves_embedded_cellularity()) {
        certificate.saturationUsed = saturationUsed;
        certificate.saturationLocus = saturationLocus;
        certificate.saturationPromotedEdgeCount = saturationPromotedEdgeCount;
        std::vector<authority::SourceEdgeTopologyKey> publishedCuts = cutVector;
        const auto prunedCuts =
            surface_cut_graph_detail::prune_dead_end_cut_arcs(cuts, fixedArcs);
        if (prunedCuts.size() != cuts.size()) {
          const std::vector<authority::SourceEdgeTopologyKey> prunedVector(
              prunedCuts.begin(), prunedCuts.end());
          const auto prunedEvidence = classify_cut_candidates(
              *topology, mandatory, traceCrossed, slideCarriers, prunedCuts);
          const auto prunedBuild = build_embedded_graph_topology(
              sourceFaces, sourceVertexCount, sourceAuthority, network,
              prunedVector);
          if (const auto *prunedEmbedded =
                  std::get_if<EmbeddedGraphTopology>(&prunedBuild)) {
            const auto prunedCertificateBuild = certify_actual_embedded_topology(
                *prunedEmbedded, network, prunedVector, prunedEvidence);
            if (const auto *prunedCertificate =
                    std::get_if<SurfaceCutGraphCellularityCertificate>(
                        &prunedCertificateBuild);
                prunedCertificate != nullptr &&
                prunedCertificate->proves_embedded_cellularity()) {
              publishedCuts = prunedVector;
              certificate = *prunedCertificate;
              certificate.saturationUsed = saturationUsed;
              certificate.saturationLocus = saturationLocus;
              certificate.saturationPromotedEdgeCount = saturationPromotedEdgeCount;
            }
          }
        }
        SurfaceCutGraphCandidate result;
        result.cutEdges = publishedCuts;
        result.certificate = std::move(certificate);
        result.sourceDigest = network.source_digest();
        result.atlasDigest = network.atlas_digest();
        result.networkDigest = network.semantic_digest();
        return result;
      }
    }

    ++certificationAttemptIndex;
    std::set<authority::SourceEdgeTopologyKey> barriers=mandatory;barriers.insert(traceCrossed.begin(),traceCrossed.end());barriers.insert(cuts.begin(),cuts.end());const auto components=proposal_components(*topology,barriers);bool added=false;std::optional<authority::SourceFaceTopologyKey> blockedLocus;std::vector<std::vector<authority::SourceFaceTopologyKey>> nonDiscComponents;
    for(const auto &component:components){const auto disc=proposal_component_is_disc(*topology,component,barriers);if(!disc.has_value())return cut_error(SurfaceCutGraphErrorCode::NonManifoldSource);if(*disc)continue;nonDiscComponents.push_back(component);if(!component.empty()&&!blockedLocus.has_value())blockedLocus=component.front();const auto proposed=proposal_tree_cotree_cut_edges(*topology,component,barriers);if(!proposed.has_value())continue;for(const auto &edge:*proposed){if(mandatory.count(edge)||slideCarriers.count(edge))continue;added=cuts.insert(edge).second||added;}}
    claude_proposal_line(certificationAttemptIndex,cuts.size(),components.size(),nonDiscComponents.size(),added);
    if(added)continue;

    // The source-face barrier partition is only a conservative proposal
    // heuristic. If it cannot propose progress, saturate the offending
    // components with every remaining source edge that is not already a graph
    // arc. This includes exact trace-crossed edges under Amendment 14, but not
    // slide carriers, which a trace arc already partly covers. The subsequent
    // actual-complex certificate, not this heuristic, is authority.
    std::set<authority::SourceFaceTopologyKey> nonDiscFaces;
    for(const auto &component:nonDiscComponents)nonDiscFaces.insert(component.begin(),component.end());
    std::vector<authority::SourceEdgeTopologyKey> saturationEdges;
    for(const auto &[edge,incident]:topology->incidentFaces){
      if(mandatory.count(edge)||cuts.count(edge)||slideCarriers.count(edge))continue;
      const bool touches=nonDiscFaces.empty()||std::any_of(incident.begin(),incident.end(),[&](const auto face){return nonDiscFaces.count(face)!=0U;});
      if(touches)saturationEdges.push_back(edge);
    }
    claude_saturation_line(certificationAttemptIndex,nonDiscFaces.size(),saturationEdges.size());
    if(!blockedLocus.has_value()&&!topology->faces.empty())blockedLocus=topology->faces.begin()->first;
    if(saturationEdges.empty()){claude_dump_refusal("saturation-empty",certificationAttemptIndex,*topology,network,mandatory,traceCrossed,slideCarriers,cuts,barriers,components,saturationEdges);auto failure=cut_error(SurfaceCutGraphErrorCode::CutSearchExhaustedBeforeCellularity);failure.sourceFace=blockedLocus;failure.nonDiscComponentCount=nonDiscComponents.size();failure.remainingAdmissibleEdgeCount=0U;failure.cutCandidates=evidence;return failure;}
    saturationUsed=true;if(!saturationLocus.has_value())saturationLocus=blockedLocus;std::size_t promoted=0U;for(const auto &edge:saturationEdges)promoted+=cuts.insert(edge).second?1U:0U;saturationPromotedEdgeCount+=promoted;
    if(promoted==0U){claude_dump_refusal("promoted-zero",certificationAttemptIndex,*topology,network,mandatory,traceCrossed,slideCarriers,cuts,barriers,components,saturationEdges);auto failure=cut_error(SurfaceCutGraphErrorCode::CutSearchExhaustedBeforeCellularity);failure.sourceFace=blockedLocus;failure.nonDiscComponentCount=nonDiscComponents.size();failure.remainingAdmissibleEdgeCount=saturationEdges.size();failure.cutCandidates=evidence;return failure;}
  }
}
} // namespace

bool SurfaceCutGraphCellularityCertificate::proves_embedded_cellularity()
    const noexcept {
  return complex == SurfaceCutGraphComplexKind::ActualEmbeddedGraph &&
         faceCount != 0U && totalOrbitCount >= excludedBoundaryOrbitCount &&
         sourceBoundaryLoopCount == excludedBoundaryOrbitCount &&
         graphComponentCount == sourceComponentCount &&
         eulerCharacteristic == sourceEulerCharacteristic && !faces.empty() &&
         std::all_of(faces.begin(), faces.end(), [](const auto &face) {
           return face.proves_disc_topology();
         });
}

bool SurfaceCutGraphCellularityCertificate::proves_cellularity() const noexcept {
  if (!proves_embedded_cellularity()) return false;
  if (sourceFaceCount == 0U || sourceFaceOwners.size() != sourceFaceCount)
    return false;
  std::set<std::size_t> certifiedFaceOrbits;
  for (const auto &face : faces) certifiedFaceOrbits.insert(face.orbit);
  std::optional<authority::SourceFaceTopologyKey> previousFace;
  for (const auto &owner : sourceFaceOwners) {
    if (previousFace.has_value() && !(*previousFace < owner.sourceFace))
      return false;
    previousFace = owner.sourceFace;
    if (!owner.established() || owner.certifiedFaceOrbits.empty()) return false;
    if (!owner.trace_crossed() && owner.certifiedFaceOrbits.size() != 1U)
      return false;
    for (const auto orbit : owner.certifiedFaceOrbits) {
      if (certifiedFaceOrbits.count(orbit) == 0U) return false;
    }
    for (const auto &side : owner.traceFragmentSides) {
      if (certifiedFaceOrbits.count(side.orbit) == 0U ||
          !std::binary_search(owner.certifiedFaceOrbits.begin(),
                              owner.certifiedFaceOrbits.end(), side.orbit)) {
        return false;
      }
    }
  }
  return true;
}

const SurfaceCutGraphSourceFaceOwnership *
SurfaceCutGraphCellularityCertificate::find_source_face_owner(
    const authority::SourceFaceTopologyKey &sourceFace) const noexcept {
  const auto found = std::lower_bound(
      sourceFaceOwners.begin(), sourceFaceOwners.end(), sourceFace,
      [](const SurfaceCutGraphSourceFaceOwnership &candidate,
         const authority::SourceFaceTopologyKey &key) {
        return candidate.sourceFace < key;
      });
  return found != sourceFaceOwners.end() && found->sourceFace == sourceFace
             ? &*found
             : nullptr;
}

namespace surface_cut_graph_test_detail {

S4ExecutionDiagnostics last_s4_execution_diagnostics() noexcept {
  return g_lastS4ExecutionDiagnostics;
}

CandidateResult canonical_candidate_without_s4_for_test(
    const Eigen::MatrixXi &sourceFaces, const std::size_t sourceVertexCount,
    const SourceTopologyRegions &sourceAuthority,
    const authority::FieldTransportAtlas &fieldTransportAtlas,
    const FieldAlignedCurveNetwork &network,
    S4ExecutionDiagnostics *diagnostics) {
  if (diagnostics != nullptr) *diagnostics = S4ExecutionDiagnostics{};
  return canonical_candidate(sourceFaces, sourceVertexCount, sourceAuthority,
                             fieldTransportAtlas, network, false, diagnostics);
}

} // namespace surface_cut_graph_test_detail

namespace surface_cut_graph_detail {

std::set<authority::SourceEdgeTopologyKey> prune_dead_end_cut_arcs(
    const std::set<authority::SourceEdgeTopologyKey> &cutSet,
    const std::set<authority::SourceEdgeTopologyKey> &fixedArcs) {
  std::set<authority::SourceEdgeTopologyKey> kept = cutSet;
  bool changed = true;
  while (changed) {
    changed = false;
    std::map<authority::SourceVertexId, std::size_t> degree;
    for (const auto &arc : fixedArcs) {
      ++degree[arc.first()];
      ++degree[arc.second()];
    }
    for (const auto &arc : kept) {
      if (fixedArcs.count(arc) != 0U) continue;
      ++degree[arc.first()];
      ++degree[arc.second()];
    }
    for (auto it = kept.begin(); it != kept.end();) {
      if (fixedArcs.count(*it) == 0U &&
          (degree[it->first()] == 1U || degree[it->second()] == 1U)) {
        const auto doomed = *it;
        it = kept.erase(it);
        --degree[doomed.first()];
        --degree[doomed.second()];
        changed = true;
      } else {
        ++it;
      }
    }
  }
  return kept;
}

} // namespace surface_cut_graph_detail

SurfaceCutGraphBuildResult SurfaceCutGraph::make(
    const Eigen::MatrixXi &sourceFaces, const std::size_t sourceVertexCount,
    const SourceTopologyRegions &sourceAuthority,
    const authority::FieldTransportAtlas &fieldTransportAtlas,
    const FieldAlignedCurveNetwork &network) {
  g_lastS4ExecutionDiagnostics =
      surface_cut_graph_test_detail::S4ExecutionDiagnostics{};
  const auto candidate = canonical_candidate(
      sourceFaces, sourceVertexCount, sourceAuthority, fieldTransportAtlas,
      network, claude_s4_enabled(), &g_lastS4ExecutionDiagnostics);
  if (const auto *failure = std::get_if<SurfaceCutGraphError>(&candidate))
    return SurfaceCutGraphBuildResult(*failure);
  const auto &value = std::get<SurfaceCutGraphCandidate>(candidate);
  return SurfaceCutGraphBuildResult(SurfaceCutGraph(
      value.cutEdges, value.certificate, value.sourceDigest, value.atlasDigest,
      value.networkDigest,
      candidate_semantic_hash(value, network.semantic_digest()),
      candidate_hash(value)));
}

SurfaceCutGraphBuildResult SurfaceCutGraph::make_from_candidate(
    const Eigen::MatrixXi &sourceFaces, const std::size_t sourceVertexCount,
    const SourceTopologyRegions &sourceAuthority,
    const authority::FieldTransportAtlas &fieldTransportAtlas,
    const FieldAlignedCurveNetwork &network, SurfaceCutGraphCandidate candidate) {
  const auto canonical = canonical_candidate(
      sourceFaces, sourceVertexCount, sourceAuthority, fieldTransportAtlas,
      network, claude_s4_enabled(), nullptr);
  if (const auto *failure = std::get_if<SurfaceCutGraphError>(&canonical))
    return SurfaceCutGraphBuildResult(*failure);
  auto wanted = std::get<SurfaceCutGraphCandidate>(canonical);
  std::sort(candidate.cutEdges.begin(), candidate.cutEdges.end());
  candidate.cutEdges.erase(
      std::unique(candidate.cutEdges.begin(), candidate.cutEdges.end()),
      candidate.cutEdges.end());
  if (candidate != wanted)
    return SurfaceCutGraphBuildResult(cut_error(
        candidate.sourceDigest != wanted.sourceDigest
            ? SurfaceCutGraphErrorCode::InvalidSourceBinding
            : candidate.atlasDigest != wanted.atlasDigest
                  ? SurfaceCutGraphErrorCode::InvalidAtlasBinding
                  : candidate.networkDigest != wanted.networkDigest
                        ? SurfaceCutGraphErrorCode::InvalidNetworkBinding
                        : SurfaceCutGraphErrorCode::CellularityNotEstablished));
  return SurfaceCutGraphBuildResult(SurfaceCutGraph(
      wanted.cutEdges, wanted.certificate, wanted.sourceDigest,
      wanted.atlasDigest, wanted.networkDigest,
      candidate_semantic_hash(wanted, network.semantic_digest()),
      candidate_hash(wanted)));
}

const char *surface_cut_graph_error_code_name(const SurfaceCutGraphErrorCode code) noexcept {switch(code){case SurfaceCutGraphErrorCode::InvalidSourceBinding:return "InvalidSourceBinding";case SurfaceCutGraphErrorCode::InvalidAtlasBinding:return "InvalidAtlasBinding";case SurfaceCutGraphErrorCode::InvalidNetworkBinding:return "InvalidNetworkBinding";case SurfaceCutGraphErrorCode::NonManifoldSource:return "NonManifoldSource";case SurfaceCutGraphErrorCode::CellularityNotEstablished:return "CellularityNotEstablished";case SurfaceCutGraphErrorCode::CutSearchExhaustedBeforeCellularity:return "CutSearchExhaustedBeforeCellularity";case SurfaceCutGraphErrorCode::EmptyNetworkOnClosedSurface:return "EmptyNetworkOnClosedSurface";case SurfaceCutGraphErrorCode::SourceFaceOwnershipNotEstablished:return "SourceFaceOwnershipNotEstablished";}return "Unknown";}
const char *surface_cut_candidate_class_name(const SurfaceCutCandidateClass c) noexcept {switch(c){case SurfaceCutCandidateClass::Admissible:return "Admissible";case SurfaceCutCandidateClass::MandatoryAlreadyPresent:return "MandatoryAlreadyPresent";case SurfaceCutCandidateClass::TraceInteriorCrossing:return "TraceInteriorCrossing";case SurfaceCutCandidateClass::TraceSlideCarrier:return "TraceSlideCarrier";}return "Unknown";}
const char *surface_cut_graph_complex_kind_name(const SurfaceCutGraphComplexKind kind) noexcept {switch(kind){case SurfaceCutGraphComplexKind::ActualEmbeddedGraph:return "actualEmbeddedGraph";}return "Unknown";}
const char *surface_cut_graph_source_face_ownership_status_name(
    const SurfaceCutGraphSourceFaceOwnershipStatus status) noexcept {
  switch (status) {
  case SurfaceCutGraphSourceFaceOwnershipStatus::Established:
    return "Established";
  case SurfaceCutGraphSourceFaceOwnershipStatus::Unavailable:
    return "Unavailable";
  case SurfaceCutGraphSourceFaceOwnershipStatus::Conflicting:
    return "Conflicting";
  }
  return "Unknown";
}
const char *surface_cut_graph_certified_owner_conflict_barrier_class_name(
    const SurfaceCutGraphCertifiedOwnerConflictBarrierClass barrierClass) noexcept {
  switch (barrierClass) {
  case SurfaceCutGraphCertifiedOwnerConflictBarrierClass::None:
    return "none";
  case SurfaceCutGraphCertifiedOwnerConflictBarrierClass::TraceOutgoingCarrier:
    return "traceOutgoingCarrier";
  case SurfaceCutGraphCertifiedOwnerConflictBarrierClass::TraceIncomingCarrier:
    return "traceIncomingCarrier";
  case SurfaceCutGraphCertifiedOwnerConflictBarrierClass::MandatoryEdge:
    return "mandatoryEdge";
  case SurfaceCutGraphCertifiedOwnerConflictBarrierClass::CutEdge:
    return "cutEdge";
  }
  return "unknown";
}

const char *uncut_component_partition_domain_rule_name(
    const UncutComponentPartitionDomainRule rule) noexcept {
  switch (rule) {
  case UncutComponentPartitionDomainRule::NotTraceCut:
    return "NotTraceCut";
  case UncutComponentPartitionDomainRule::EmptyFragmentOrbits:
    return "EmptyFragmentOrbits";
  }
  return "Unknown";
}

const char *surface_cut_graph_uncut_component_arc_kind_name(
    const SurfaceCutGraphUncutComponentArcKind kind) noexcept {
  switch (kind) {
  case SurfaceCutGraphUncutComponentArcKind::Mandatory:
    return "Mandatory";
  case SurfaceCutGraphUncutComponentArcKind::Trace:
    return "Trace";
  case SurfaceCutGraphUncutComponentArcKind::Cut:
    return "Cut";
  }
  return "Unknown";
}

const char *surface_cut_graph_uncut_component_seed_rule_name(
    const SurfaceCutGraphUncutComponentSeedRule rule) noexcept {
  switch (rule) {
  case SurfaceCutGraphUncutComponentSeedRule::SingleFaceOwner:
    return "SingleFaceOwner";
  case SurfaceCutGraphUncutComponentSeedRule::EdgeSideOwner:
    return "EdgeSideOwner";
  case SurfaceCutGraphUncutComponentSeedRule::NearestThirdEdgeChord:
    return "NearestThirdEdgeChord";
  }
  return "Unknown";
}

const char *surface_cut_graph_trace_cut_exclusion_reason_name(
    const SurfaceCutGraphTraceCutExclusionReason reason) noexcept {
  switch (reason) {
  case SurfaceCutGraphTraceCutExclusionReason::TerminalSlit:
    return "TerminalSlit";
  case SurfaceCutGraphTraceCutExclusionReason::SegmentRangeInvalid:
    return "SegmentRangeInvalid";
  case SurfaceCutGraphTraceCutExclusionReason::TraceNotFound:
    return "TraceNotFound";
  case SurfaceCutGraphTraceCutExclusionReason::DartOutOfRange:
    return "DartOutOfRange";
  case SurfaceCutGraphTraceCutExclusionReason::FaceNotFound:
    return "FaceNotFound";
  case SurfaceCutGraphTraceCutExclusionReason::Other:
    return "Other";
  }
  return "Unknown";
}
std::uint64_t surface_cut_graph_hash(const SurfaceCutGraph &graph) noexcept {return graph.provenance_digest();}

} // namespace directional::geometry
