#include <directional/geometry/GlobalConformityBaseline.h>

#include "EmbeddedGraphTopology.h"
#include "RegionTrialSwitches.h"

#include <algorithm>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <cstdlib>
#include <iostream>
#include <tuple>
#include <variant>
#include <vector>

// The A4 corner reading of a region boundary walk. A corner is a walk node where
// the boundary turns: its interior angle is not two field quarter turns. The
// reading uses only the walk, the network's singularity ports and the plan's
// rotations, so the schedules (which add side counts) and the baseline inputs
// (which key corners by boundary ordinal) share it. It is kept out of
// GlobalConformityBaseline.cpp, whose parity binder stays free of arc kinds.

namespace directional::geometry {

const char *region_corner_sides_failure_reason_name(
    RegionCornerSidesFailureReason reason) noexcept {
  switch (reason) {
  case RegionCornerSidesFailureReason::TopologyPlanMismatch:
    return "topology-plan-mismatch";
  case RegionCornerSidesFailureReason::NetworkMismatch:
    return "network-mismatch";
  case RegionCornerSidesFailureReason::UnsupportedArcKind:
    return "unsupported-arc-kind";
  case RegionCornerSidesFailureReason::UnsupportedContactNode:
    return "unsupported-contact-node";
  case RegionCornerSidesFailureReason::PortNotFound:
    return "port-not-found";
  case RegionCornerSidesFailureReason::TurningNotFourQuarterTurns:
    return "turning-not-four-quarter-turns";
  case RegionCornerSidesFailureReason::RailNodeIncidences:
    return "rail-node-incidences";
  case RegionCornerSidesFailureReason::RailNodeDifferentRails:
    return "rail-node-different-rails";
  case RegionCornerSidesFailureReason::RailNodeFieldCorner:
    return "rail-node-field-corner";
  case RegionCornerSidesFailureReason::RailNodeFeatureVertex:
    return "rail-node-feature-vertex";
  case RegionCornerSidesFailureReason::RailNodeSingularVertex:
    return "rail-node-singular-vertex";
  case RegionCornerSidesFailureReason::CutJunctionIncidences:
    return "cut-junction-incidences";
  case RegionCornerSidesFailureReason::CutJunctionVertexUnknown:
    return "cut-junction-vertex-unknown";
  case RegionCornerSidesFailureReason::CutJunctionSingularVertex:
    return "cut-junction-singular-vertex";
  case RegionCornerSidesFailureReason::CutJunctionFieldCorner:
    return "cut-junction-field-corner";
  case RegionCornerSidesFailureReason::CutJunctionFeatureVertex:
    return "cut-junction-feature-vertex";
  case RegionCornerSidesFailureReason::RailNodeSectorMissing:
    return "rail-node-sector-missing";
  case RegionCornerSidesFailureReason::RailNodeSectorNotWhole:
    return "rail-node-sector-not-whole";
  case RegionCornerSidesFailureReason::MixedCornerLineNumberMissing:
    return "mixed-corner-line-number-missing";
  case RegionCornerSidesFailureReason::MixedCornerLineSectorMismatch:
    return "mixed-corner-line-sector-mismatch";
  case RegionCornerSidesFailureReason::MixedCornerLineNumberOutOfRange:
    return "mixed-corner-line-number-out-of-range";
  case RegionCornerSidesFailureReason::MixedCornerLineNumberDuplicate:
    return "mixed-corner-line-number-duplicate";
  }
  return "unknown";
}

namespace {

// One step of a boundary walk: the arc, its direction, and the node the walk
// leaves the arc from when it runs forward (the walk enters at its startNode).
struct CornerWalkStep {
  const GlobalTopologyArc *arc = nullptr;
  authority::Orientation orientation = authority::Orientation::Forward;
  authority::NetworkNodeId startNode;
};

// The rail facts of RailCornerFacts, keyed by the network's own ids.
struct RailNodeIndex {
  std::set<authority::SourceVertexId> fieldCorners;
  std::set<authority::SourceVertexId> featureVertices;
  std::set<authority::SourceVertexId> singularVertices;
  std::map<authority::NetworkNodeId, authority::SourceVertexId> vertexOfNode;
  std::map<authority::NetworkEdgeId, authority::HardRailId> railOfEdge;
  // SCRATCH TRIAL: the mesh edge of each mandatory edge, and the wedge facts by (vertex, from, to).
  std::map<authority::NetworkEdgeId, authority::SourceEdgeTopologyKey> sourceEdgeOfEdge;
  std::map<std::tuple<authority::SourceVertexId, authority::SourceEdgeTopologyKey,
                      authority::SourceEdgeTopologyKey>,
           std::optional<int>>
      sectors;
};

// The network facts the reading needs, indexed once per network.
struct CornerIndex {
  std::map<authority::TraceId, const FieldAlignedCandidateTrace *> traces;
  std::map<authority::SingularityPortId, const FieldAlignedSingularityPort *>
      ports;
  std::map<authority::NetworkNodeId, int> portCountByNode;
  // Absent without RailCornerFacts: a mandatory arc at a walk node is refused.
  std::optional<RailNodeIndex> rails;
};

CornerIndex make_corner_index(const FieldAlignedCurveNetwork &network,
                              const std::optional<RailCornerFacts> &railCorners) {
  CornerIndex index;
  for (const FieldAlignedCandidateTrace &trace : network.candidate_traces()) {
    index.traces.emplace(trace.id, &trace);
  }
  for (const FieldAlignedSingularityPort &port : network.singularity_ports()) {
    index.ports.emplace(port.id, &port);
    ++index.portCountByNode[port.node];
  }
  if (railCorners) {
    RailNodeIndex rails;
    rails.fieldCorners.insert(railCorners->fieldCornerVertices.begin(),
                              railCorners->fieldCornerVertices.end());
    rails.featureVertices.insert(railCorners->featureVertices.begin(),
                                 railCorners->featureVertices.end());
    rails.singularVertices.insert(railCorners->singularVertices.begin(),
                                  railCorners->singularVertices.end());
    if (std::getenv("CLAUDE_TRIAL_CORNER_NODES") != nullptr) {
      // SCRATCH TRIAL: a corner node is the node of a port or of a mandatory-edge end. Contact nodes
      // (a trace stopping on a sharp edge) carry a face vertex as provenance only; they get no vertex.
      for (const FieldAlignedSingularityPort &port : network.singularity_ports()) {
        rails.vertexOfNode.emplace(port.node, port.sourceVertex);
      }
      for (const FieldAlignedMandatoryEdge &edge : network.mandatory_edges()) {
        rails.vertexOfNode.emplace(edge.firstNode, edge.sourceEdge.first());
        rails.vertexOfNode.emplace(edge.secondNode, edge.sourceEdge.second());
      }
      if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) {
        std::size_t contacts = 0U;
        for (const FieldAlignedCurveNetworkNode &node : network.nodes()) {
          if (rails.vertexOfNode.count(node.id) == 0U) {
            ++contacts;
            std::cerr << "CLAUDE_TRIAL_CONTACT_NODE node=" << node.id.index() << " provenanceVertex=" << node.sourceVertex.index() << "\n";
          }
        }
        std::cerr << "CLAUDE_TRIAL_CORNER_NODES nodes=" << network.nodes().size() << " unlabelled=" << contacts << "\n";
      }
    } else {
      for (const FieldAlignedCurveNetworkNode &node : network.nodes()) {
        rails.vertexOfNode.emplace(node.id, node.sourceVertex);
      }
    }
    for (const FieldAlignedMandatoryEdge &edge : network.mandatory_edges()) {
      rails.railOfEdge.emplace(edge.id, edge.rail);
      rails.sourceEdgeOfEdge.emplace(edge.id, edge.sourceEdge);
    }
    for (const RailSectorFact &sector : railCorners->sectors) {
      rails.sectors.emplace(std::make_tuple(sector.vertex, sector.from, sector.to),
                            sector.quarterTurns);
    }
    index.rails = std::move(rails);
  }
  return index;
}

// A cut junction: a walk node where two cut arcs meet and nothing else does. It is
// straight, canonically. At a regular interior vertex the field gives four
// quarter turns around the point, and the two sides of the cut get g and 4 - g
// with g a positive integer. Nothing fixes g: a cut is a chosen path, and any
// path between its ends that crosses no feature or singularity is equivalent.
// The turning sum does not depend on g, since (2 - g) + (2 - (4 - g)) = 0, so
// the choice moves turning between two regions only when the banks lie in two
// regions. g = 2 is the choice that adds no corner: a normalisation of our own cut.
// Its source vertex is the one endpoint its two cut edges share; a network node
// reads its own vertex.
std::optional<RegionCornerSidesFailureReason> cut_junction_refusal(
    const CornerIndex &index, const GlobalTopologyPlan &topology,
    const authority::NetworkNodeId node,
    const std::optional<authority::SourceVertexId> &networkVertex) {
  using Reason = RegionCornerSidesFailureReason;
  // Without facts every cut arc at a walk node is refused, as before.
  if (!index.rails) return Reason::UnsupportedArcKind;
  const GlobalTopologyNodeRotation *rotation = topology.find_rotation(node);
  if (rotation == nullptr || rotation->counterClockwise.size() != 2U) {
    return Reason::CutJunctionIncidences;
  }
  std::vector<const GlobalTopologyArc *> arcs;
  for (const GlobalTopologyOrientedArc &incidence : rotation->counterClockwise) {
    const GlobalTopologyArc *arc = topology.find_arc(incidence.arc);
    if (arc == nullptr || arc->kind != GlobalTopologyArcKind::Cut) {
      return Reason::CutJunctionIncidences;
    }
    arcs.push_back(arc);
  }
  std::optional<authority::SourceVertexId> vertex = networkVertex;
  if (!vertex && arcs[0]->cutEdge && arcs[1]->cutEdge) {
    const std::array<authority::SourceVertexId, 2> first{arcs[0]->cutEdge->first(),
                                                         arcs[0]->cutEdge->second()};
    int shared = 0;
    for (const authority::SourceVertexId candidate :
         {arcs[1]->cutEdge->first(), arcs[1]->cutEdge->second()}) {
      if (candidate == first[0] || candidate == first[1]) {
        vertex = candidate;
        ++shared;
      }
    }
    if (shared != 1) vertex.reset();
  }
  if (!vertex) return Reason::CutJunctionVertexUnknown;
  if (index.rails->singularVertices.count(*vertex) != 0U) {
    return Reason::CutJunctionSingularVertex;
  }
  if (index.rails->fieldCorners.count(*vertex) != 0U) return Reason::CutJunctionFieldCorner;
  if (index.rails->featureVertices.count(*vertex) != 0U) {
    return Reason::CutJunctionFeatureVertex;
  }
  return std::nullopt;
}

// The reason a rail or rim node cannot be read, or nothing when its vertex is
// straight: in none of the three sets, with exactly two mandatory arcs of one
// rail at the node, and at most one trace or cut arc on each of the two sides
// between them (the rotation order says which side is which).
std::optional<RegionCornerSidesFailureReason> rail_node_refusal(
    const CornerIndex &index, const GlobalTopologyPlan &topology,
    const authority::NetworkNodeId node) {
  using Reason = RegionCornerSidesFailureReason;
  // Without facts every mandatory arc is refused, as before the rail reading.
  if (!index.rails) return Reason::UnsupportedArcKind;
  // SCRATCH TRIAL (CLAUDE_TRIAL_CORNER_NODES): a node with no corner vertex is a contact on a sharp
  // edge. It is in none of the three sets by construction; its two mandatory arcs must be the two
  // pieces of one source edge (checked below).
  const bool trialContact = std::getenv("CLAUDE_TRIAL_CORNER_NODES") != nullptr &&
                            index.rails->vertexOfNode.count(node) == 0U;
  const auto vertex = index.rails->vertexOfNode.find(node);
  if (!trialContact && vertex == index.rails->vertexOfNode.end()) {
    if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) std::cerr << "CLAUDE_TRIAL_RAILNODE site=noVertex node=" << node.index() << "\n";
    return Reason::RailNodeIncidences;
  }
  if (!trialContact && index.rails->fieldCorners.count(vertex->second) != 0U) {
    return Reason::RailNodeFieldCorner;
  }
  if (!trialContact && index.rails->featureVertices.count(vertex->second) != 0U) {
    return Reason::RailNodeFeatureVertex;
  }
  if (!trialContact && index.rails->singularVertices.count(vertex->second) != 0U) {
    return Reason::RailNodeSingularVertex;
  }
  const long long vertexIndex = trialContact ? -1LL : static_cast<long long>(vertex->second.index());
  const GlobalTopologyNodeRotation *rotation = topology.find_rotation(node);
  if (rotation == nullptr) {
    if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) std::cerr << "CLAUDE_TRIAL_RAILNODE site=noRotation node=" << node.index() << " vertex=" << vertexIndex << "\n";
    return Reason::RailNodeIncidences;
  }
  // Positions in the counter-clockwise rotation of the rail arcs and of the others.
  std::vector<std::size_t> railPositions;
  std::vector<authority::HardRailId> rails;
  std::vector<bool> isRail;
  std::vector<authority::SourceEdgeTopologyKey> sourceEdges;
  for (const GlobalTopologyOrientedArc &incidence : rotation->counterClockwise) {
    const GlobalTopologyArc *arc = topology.find_arc(incidence.arc);
    if (arc == nullptr) return Reason::RailNodeIncidences;
    const bool mandatory = arc->kind == GlobalTopologyArcKind::Mandatory;
    isRail.push_back(mandatory);
    if (!mandatory) continue;
    if (!arc->mandatoryEdge) return Reason::RailNodeIncidences;
    const auto rail = index.rails->railOfEdge.find(*arc->mandatoryEdge);
    if (rail == index.rails->railOfEdge.end()) return Reason::RailNodeIncidences;
    railPositions.push_back(isRail.size() - 1U);
    rails.push_back(rail->second);
    if (trialContact) {
      const auto sourceEdge = index.rails->sourceEdgeOfEdge.find(*arc->mandatoryEdge);
      if (sourceEdge == index.rails->sourceEdgeOfEdge.end()) return Reason::RailNodeIncidences;
      sourceEdges.push_back(sourceEdge->second);
    }
  }
  if (rails.size() != 2U) {
    if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) std::cerr << "CLAUDE_TRIAL_RAILNODE site=mandatoryCount node=" << node.index() << " vertex=" << vertexIndex << " mandatory=" << rails.size() << " arcs=" << isRail.size() << "\n";
    return Reason::RailNodeIncidences;
  }
  if (rails[0] != rails[1]) return Reason::RailNodeDifferentRails;
  if (trialContact && sourceEdges[0] != sourceEdges[1]) return Reason::RailNodeDifferentRails;
  // The two sides of the rail pass: the non-rail arcs strictly between the two
  // rail positions, and those on the other side.
  std::size_t between = 0U;
  for (std::size_t position = railPositions[0] + 1U; position < railPositions[1]; ++position) {
    between += isRail[position] ? 0U : 1U;
  }
  const std::size_t total = isRail.size() - 2U;
  if (between > 1U || total - between > 1U) {
    if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) std::cerr << "CLAUDE_TRIAL_RAILNODE site=sideCount node=" << node.index() << " vertex=" << vertexIndex << " between=" << between << " other=" << (total - between) << "\n";
    return Reason::RailNodeIncidences;
  }
  return std::nullopt;
}

// SCRATCH TRIAL: the number of mandatory incidences of a node, or nothing when it has no rotation.
std::optional<std::size_t> mandatory_incidence_count(const GlobalTopologyPlan &topology,
                                                     const authority::NetworkNodeId node) {
  const GlobalTopologyNodeRotation *rotation = topology.find_rotation(node);
  if (rotation == nullptr) return std::nullopt;
  std::size_t count = 0U;
  for (const GlobalTopologyOrientedArc &incidence : rotation->counterClockwise) {
    const GlobalTopologyArc *arc = topology.find_arc(incidence.arc);
    if (arc != nullptr && arc->kind == GlobalTopologyArcKind::Mandatory) ++count;
  }
  return count;
}

// SCRATCH TRIAL: the corner gap of a walk node that joins three or more mandatory arcs and nothing
// else. The gap is the field's quarter-turn count of the wedge the region lies in (RailCornerFacts::sectors),
// so a singular, feature or field-corner vertex is read by its wedges, not refused by its set.
std::variant<int, RegionCornerSidesFailureReason>
junction_sector_gap(const CornerIndex &index, const GlobalTopologyPlan &topology,
                    const authority::NetworkNodeId node, const GlobalTopologyArc &in,
                    const GlobalTopologyArc &out) {
  using Reason = RegionCornerSidesFailureReason;
  if (!index.rails) return Reason::UnsupportedArcKind;
  const auto vertex = index.rails->vertexOfNode.find(node);
  if (vertex == index.rails->vertexOfNode.end()) {
    if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) std::cerr << "CLAUDE_TRIAL_RAILNODE site=junctionNoVertex node=" << node.index() << "\n";
    return Reason::RailNodeIncidences;
  }
  const GlobalTopologyNodeRotation *rotation = topology.find_rotation(node);
  if (rotation == nullptr) {
    if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) std::cerr << "CLAUDE_TRIAL_RAILNODE site=junctionNoRotation node=" << node.index() << "\n";
    return Reason::RailNodeIncidences;
  }
  for (const GlobalTopologyOrientedArc &incidence : rotation->counterClockwise) {
    const GlobalTopologyArc *arc = topology.find_arc(incidence.arc);
    if (arc == nullptr || arc->kind != GlobalTopologyArcKind::Mandatory) {
      if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) std::cerr << "CLAUDE_TRIAL_RAILNODE site=junctionMixedArc node=" << node.index() << "\n";
      return Reason::RailNodeIncidences;
    }
  }
  if (in.kind != GlobalTopologyArcKind::Mandatory || out.kind != GlobalTopologyArcKind::Mandatory ||
      !in.mandatoryEdge || !out.mandatoryEdge) {
    if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) std::cerr << "CLAUDE_TRIAL_RAILNODE site=junctionInOut node=" << node.index() << "\n";
    return Reason::RailNodeIncidences;
  }
  const auto inEdge = index.rails->sourceEdgeOfEdge.find(*in.mandatoryEdge);
  const auto outEdge = index.rails->sourceEdgeOfEdge.find(*out.mandatoryEdge);
  if (inEdge == index.rails->sourceEdgeOfEdge.end() ||
      outEdge == index.rails->sourceEdgeOfEdge.end()) {
    if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) std::cerr << "CLAUDE_TRIAL_RAILNODE site=junctionNoSourceEdge node=" << node.index() << "\n";
    return Reason::RailNodeIncidences;
  }
  // The region lies counter-clockwise of the outgoing edge, up to the incoming one.
  const auto sector = index.rails->sectors.find(
      std::make_tuple(vertex->second, outEdge->second, inEdge->second));
  if (sector == index.rails->sectors.end()) return Reason::RailNodeSectorMissing;
  if (!sector->second.has_value()) return Reason::RailNodeSectorNotWhole;
  return *sector->second;
}

// The corners of one walk and the turning they make: the sum of (2 - gap) over
// every walk node. Each corner's scheduleSide is the walk index of the step
// that leaves its node.
struct CornerReading {
  std::vector<RegionBoundaryCorner> corners;
  int turning = 0;
};

// The port an arc end occupies at `node`: its trace's own port where the end is
// the trace's departure, its arrival port where it is the trace's singular
// arrival.
const FieldAlignedSingularityPort *corner_port_at(
    const CornerIndex &index, const GlobalTopologyArc &arc, const bool atFirstNode,
    const authority::NetworkNodeId node) {
  const auto trace = index.traces.find(*arc.trace);
  if (trace == index.traces.end()) return nullptr;
  std::optional<authority::SingularityPortId> id;
  if (atFirstNode && arc.firstSegment == 0U) {
    id = trace->second->port;
  } else if (!atFirstNode &&
             arc.onePastLastSegment == trace->second->segments.size() &&
             trace->second->terminalSingularity.has_value()) {
    id = trace->second->arrivalPort;
  }
  if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) {
    const auto portKey = trace->second->port;
    const auto portFound = index.ports.find(portKey);
    std::cerr << "CLAUDE_TRIAL_PORT_LOOKUP trace=" << arc.trace->index() << " node=" << node.index()
              << " atFirstNode=" << (atFirstNode ? 1 : 0) << " firstSegment=" << arc.firstSegment
              << " onePast=" << arc.onePastLastSegment << " segments=" << trace->second->segments.size()
              << " tracePort=" << portKey.index()
              << " portInIndex=" << (portFound != index.ports.end() ? 1 : 0)
              << " portNode=" << (portFound != index.ports.end() ? static_cast<long long>(portFound->second->node.index()) : -1LL)
              << " arrivalPort=" << (trace->second->arrivalPort.has_value() ? 1 : 0)
              << " terminalSingularity=" << (trace->second->terminalSingularity.has_value() ? 1 : 0)
              << " portVertex=" << (portFound != index.ports.end() ? static_cast<long long>(portFound->second->sourceVertex.index()) : -1LL)
              << " portNodeVertex=" << (portFound != index.ports.end() && index.rails->vertexOfNode.count(portFound->second->node) ? static_cast<long long>(index.rails->vertexOfNode.at(portFound->second->node).index()) : -1LL)
              << " lookupNodeVertex=" << (index.rails->vertexOfNode.count(node) ? static_cast<long long>(index.rails->vertexOfNode.at(node).index()) : -1LL)
              << "\n";
  }
  if (!id.has_value()) return nullptr;
  const auto port = index.ports.find(*id);
  return port != index.ports.end() && port->second->node == node
             ? port->second
             : nullptr;
}

// Consecutive pieces of one trace: the next piece starts in the segment the
// previous one ends in (a cut inside it) or at the following segment.
bool follows_on_trace(const GlobalTopologyArc &previous,
                      const GlobalTopologyArc &next) {
  return next.firstSegment <= previous.onePastLastSegment &&
         next.firstSegment + 1U >= previous.onePastLastSegment;
}

// SCRATCH TRIAL: the number of a line that ends at this node: its last segment's face with the branch
// reversed (+2), counted in this corner's sector that holds that face. Nothing when the line does not end
// here, or its face lies in no sector of this corner.
// SCRATCH TRIAL census: every point and carrier of one trace, printed for the missing-number refusal.
void print_trace_geometry(const FieldAlignedCandidateTrace &trace) {
  const auto edgeText = [](const authority::SourceEdgeTopologyKey &edge) {
    return std::to_string(edge.first().index()) + "-" + std::to_string(edge.second().index());
  };
  const auto pointText = [&](const authority::FieldBoundaryPoint &point) {
    return edgeText(point.edge) + "@" + std::to_string(static_cast<double>(point.parameter.value.to_double()));
  };
  std::cerr << "CLAUDE_TRIAL_TRACE_GEOMETRY trace=" << trace.id.index() << " start=" << trace.sourceVertex.index()
            << " segments=" << trace.segments.size() << "\n";
  for (std::size_t s = 0U; s < trace.segments.size(); ++s) {
    const auto &segment = trace.segments[s];
    std::cerr << "  seg=" << s << " face=";
    for (const auto vertex : segment.sourceFace.vertices()) std::cerr << vertex.index() << ",";
    std::cerr << " branch=" << static_cast<int>(segment.branch.value()) << " entry=" << pointText(segment.entryPoint)
              << " in=" << (segment.incomingCarrier ? edgeText(*segment.incomingCarrier) : std::string("none"))
              << " out=" << edgeText(segment.outgoingCarrier);
    if (segment.edgeTransitEntry.has_value()) std::cerr << " slideStart=" << pointText(*segment.edgeTransitEntry);
    if (segment.edgeTransitExit.has_value()) std::cerr << " slideEnd=" << pointText(*segment.edgeTransitExit);
    std::cerr << "\n";
  }
  if (trace.terminalPoint.has_value()) std::cerr << "  terminalPoint=" << pointText(*trace.terminalPoint) << "\n";
  if (trace.terminalBarrier.has_value()) std::cerr << "  terminalBarrier=" << edgeText(*trace.terminalBarrier) << "\n";
  if (trace.terminalSingularity.has_value()) {
    std::cerr << "  terminalSingularity=" << trace.terminalSingularity->index() << "\n";
  }
  if (trace.terminalContact.has_value()) {
    std::cerr << "  terminalContact face=";
    for (const auto vertex : trace.terminalContact->sourceFace.vertices()) std::cerr << vertex.index() << ",";
    std::cerr << "\n";
  }
}

std::optional<TrialLaunchNumber> arrival_line_number(const CornerIndex &index,
                                                     const GlobalTopologyArc &arc,
                                                     const authority::NetworkNodeId node,
                                                     std::string *why) {
  const auto fail = [&](const char *reason) {
    if (why != nullptr) *why = reason;
    return std::optional<TrialLaunchNumber>{};
  };
  if (!index.rails || !arc.trace) return fail("no-rails-or-trace");
  if (arc.secondNode != node) return fail("line-does-not-end-at-node");
  const auto vertex = index.rails->vertexOfNode.find(node);
  const auto trace = index.traces.find(*arc.trace);
  if (vertex == index.rails->vertexOfNode.end() || trace == index.traces.end()) return fail("no-vertex-or-trace");
  const auto &segments = trace->second->segments;
  if (segments.empty() || arc.onePastLastSegment != segments.size()) return fail("segments-do-not-cover-arc");
  const auto &last = segments.back();
  return geometry::trial_number_in_sector(vertex->second.index(), last.sourceFace,
                                          (static_cast<int>(last.branch.value()) + 2) % 4, why);
}

// SCRATCH TRIAL: a walk node of three or more sharp edges that also carries launch lines. The sharp
// edges cut the rotation into sectors; a sector runs counter-clockwise from its `from` edge (number
// 0) to its `to` edge (number G, the field's quarter turns of the sector). A line inside it has the
// number published where the launch was selected (TrialLaunchNumber, counted from `from`), so the
// quarter turns between two neighbouring arcs are differences of these numbers. A node with no line
// reads its wedge exactly as junction_sector_gap does.
std::variant<int, RegionCornerSidesFailureReason>
mixed_junction_gap(const CornerIndex &index, const GlobalTopologyPlan &topology,
                   const authority::NetworkNodeId node, const GlobalTopologyArc &in,
                   const GlobalTopologyArc &out) {
  using Reason = RegionCornerSidesFailureReason;
  if (!index.rails) return Reason::UnsupportedArcKind;
  const GlobalTopologyNodeRotation *rotation = topology.find_rotation(node);
  if (rotation == nullptr) return Reason::RailNodeIncidences;
  const bool anyLine = std::any_of(
      rotation->counterClockwise.begin(), rotation->counterClockwise.end(),
      [&](const GlobalTopologyOrientedArc &incidence) {
        const GlobalTopologyArc *arc = topology.find_arc(incidence.arc);
        return arc != nullptr && arc->kind != GlobalTopologyArcKind::Mandatory;
      });
  if (!anyLine) return junction_sector_gap(index, topology, node, in, out);
  const auto vertex = index.rails->vertexOfNode.find(node);
  if (vertex == index.rails->vertexOfNode.end()) return Reason::RailNodeIncidences;

  struct RotationArc {
    const GlobalTopologyArc *arc = nullptr;
    std::optional<authority::SourceEdgeTopologyKey> sharpEdge;
    std::optional<TrialLaunchNumber> number;
  };
  std::vector<RotationArc> arcs;
  for (const GlobalTopologyOrientedArc &incidence : rotation->counterClockwise) {
    const GlobalTopologyArc *arc = topology.find_arc(incidence.arc);
    if (arc == nullptr) return Reason::RailNodeIncidences;
    RotationArc entry{arc, std::nullopt, std::nullopt};
    if (arc->kind == GlobalTopologyArcKind::Mandatory) {
      if (!arc->mandatoryEdge) return Reason::RailNodeIncidences;
      const auto edge = index.rails->sourceEdgeOfEdge.find(*arc->mandatoryEdge);
      if (edge == index.rails->sourceEdgeOfEdge.end()) return Reason::RailNodeIncidences;
      entry.sharpEdge = edge->second;
    } else if (arc->kind == GlobalTopologyArcKind::Trace) {
      const FieldAlignedSingularityPort *port =
          corner_port_at(index, *arc, arc->firstNode == node, node);
      entry.number = port != nullptr ? port->trialLaunch : std::nullopt;
      std::string why;
      if (!entry.number) entry.number = arrival_line_number(index, *arc, node, &why);
      if (!entry.number) {
        if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) {
          const auto found = index.traces.find(*arc->trace);
          std::cerr << "CLAUDE_TRIAL_MIXED_MISSING node=" << node.index() << " vertex="
                    << vertex->second.index() << " trace=" << arc->trace->index() << " first=" << arc->firstNode.index()
                    << " second=" << arc->secondNode.index() << " firstSegment=" << arc->firstSegment
                    << " onePast=" << arc->onePastLastSegment << " segments="
                    << (found == index.traces.end() ? 0U : found->second->segments.size())
                    << " portFound=" << (port != nullptr ? 1 : 0)
                    << " portLaunch=" << (port != nullptr && port->trialLaunch.has_value() ? 1 : 0)
                    << " reason=" << why;
          if (found != index.traces.end() && !found->second->segments.empty()) {
            const auto &lastSegment = found->second->segments.back();
            std::cerr << " lastFace=";
            for (const auto faceVertex : lastSegment.sourceFace.vertices()) std::cerr << faceVertex.index() << ",";
            std::cerr << " lastBranch=" << static_cast<int>(lastSegment.branch.value());
          }
          std::cerr << "\n";
          if (found != index.traces.end()) print_trace_geometry(*found->second);
          for (const geometry::TrialLaunchSector &sector : geometry::trial_launch_sectors()) {
            if (sector.vertex.index() != vertex->second.index()) continue;
            std::cerr << "CLAUDE_TRIAL_MIXED_MISSING_SECTOR node=" << node.index() << " gap="
                      << (sector.gap ? *sector.gap : -1) << " from=" << sector.fromEdge.first << "-"
                      << sector.fromEdge.second << " to=" << sector.toEdge.first << "-" << sector.toEdge.second
                      << " faces=";
            for (const auto &sectorFace : sector.faces) {
              for (const auto faceVertex : sectorFace.vertices()) std::cerr << faceVertex.index() << ",";
              std::cerr << ";";
            }
            std::cerr << " carried=";
            for (const auto &[carriedFace, carriedBranch] : sector.carried) {
              for (const auto faceVertex : carriedFace.vertices()) std::cerr << faceVertex.index() << ",";
              std::cerr << "b" << carriedBranch << ";";
            }
            std::cerr << "\n";
          }
        }
        return Reason::MixedCornerLineNumberMissing;
      }
    } else {
      return Reason::UnsupportedArcKind;
    }
    arcs.push_back(entry);
  }
  const auto position = [&](const GlobalTopologyArc &target) -> std::optional<std::size_t> {
    for (std::size_t q = 0U; q < arcs.size(); ++q) {
      if (arcs[q].arc == &target) return q;
    }
    return std::nullopt;
  };
  const std::size_t count = arcs.size();
  const auto outPosition = position(out);
  const auto inPosition = position(in);
  if (!outPosition || !inPosition || (*outPosition + 1U) % count != *inPosition) {
    return Reason::RailNodeIncidences;
  }
  // The wedge out -> in lies in the sector from the nearest sharp edge at or before out to the
  // nearest sharp edge at or after in; no sharp edge lies strictly between out and in.
  const auto isSharp = [&](const std::size_t q) { return arcs[q].sharpEdge.has_value(); };
  if (std::none_of(arcs.begin(), arcs.end(),
                   [](const RotationArc &entry) { return entry.sharpEdge.has_value(); })) {
    return Reason::RailNodeIncidences;
  }
  std::size_t start = *outPosition;
  while (!isSharp(start)) start = (start + count - 1U) % count;
  std::size_t stop = *inPosition;
  while (!isSharp(stop)) stop = (stop + 1U) % count;
  if (start == stop) return Reason::RailNodeIncidences;
  const auto sector = index.rails->sectors.find(
      std::make_tuple(vertex->second, *arcs[start].sharpEdge, *arcs[stop].sharpEdge));
  if (sector == index.rails->sectors.end()) return Reason::RailNodeSectorMissing;
  if (!sector->second.has_value()) return Reason::RailNodeSectorNotWhole;
  const int quarterTurns = *sector->second;
  const auto pairOf = [](const authority::SourceEdgeTopologyKey &edge) {
    return std::make_pair(edge.first().index(), edge.second().index());
  };
  // Every launch line strictly inside the sector: its number must name this sector, lie strictly
  // between its sharp edges, and differ from every other line of the sector.
  std::vector<int> seen;
  for (std::size_t q = (start + 1U) % count; q != stop; q = (q + 1U) % count) {
    const TrialLaunchNumber &number = *arcs[q].number;
    if (number.fromEdge != pairOf(*arcs[start].sharpEdge) ||
        number.toEdge != pairOf(*arcs[stop].sharpEdge)) {
      return Reason::MixedCornerLineSectorMismatch;
    }
    if (number.quarterTurns < 1 || number.quarterTurns > quarterTurns - 1) {
      return Reason::MixedCornerLineNumberOutOfRange;
    }
    if (std::find(seen.begin(), seen.end(), number.quarterTurns) != seen.end()) {
      return Reason::MixedCornerLineNumberDuplicate;
    }
    seen.push_back(number.quarterTurns);
  }
  // Numbers around the sector: 0 at its from edge, the line numbers, quarterTurns at its to edge.
  const auto numberOf = [&](const std::size_t q) {
    if (isSharp(q)) return q == start ? 0 : quarterTurns;
    return arcs[q].number->quarterTurns;
  };
  const int gap = numberOf(*inPosition) - numberOf(*outPosition);
  if (gap <= 0) return Reason::RailNodeIncidences;
  return gap;
}

// SCRATCH TRIAL: a node of two sharp edges at a field corner that also carries a line. The rail reading
// refuses field corners, so such a node is read by its sectors (mixed_junction_gap).
bool field_corner_with_line(const CornerIndex &index, const GlobalTopologyPlan &topology,
                            const authority::NetworkNodeId node) {
  if (!index.rails) return false;
  const auto vertex = index.rails->vertexOfNode.find(node);
  if (vertex == index.rails->vertexOfNode.end() ||
      index.rails->fieldCorners.count(vertex->second) == 0U) {
    return false;
  }
  const GlobalTopologyNodeRotation *rotation = topology.find_rotation(node);
  if (rotation == nullptr) return false;
  for (const GlobalTopologyOrientedArc &incidence : rotation->counterClockwise) {
    const GlobalTopologyArc *arc = topology.find_arc(incidence.arc);
    if (arc != nullptr && arc->kind == GlobalTopologyArcKind::Trace) return true;
  }
  return false;
}

std::variant<CornerReading, RegionCornerSidesFailure> read_region_corners(
    const CornerIndex &index, const GlobalTopologyPlan &topology,
    const std::vector<CornerWalkStep> &walk,
    const authority::NetworkRegionId region) {
  using Reason = RegionCornerSidesFailureReason;
  CornerReading reading;
  const std::size_t sideCount = walk.size();
  for (std::size_t outgoing = 0U; outgoing < sideCount; ++outgoing) {
    const std::size_t incoming = (outgoing + sideCount - 1U) % sideCount;
    const CornerWalkStep &inStep = walk[incoming];
    const CornerWalkStep &outStep = walk[outgoing];
    const GlobalTopologyArc &in = *inStep.arc;
    const GlobalTopologyArc &out = *outStep.arc;
    const authority::NetworkNodeId node = outStep.startNode;
    const auto failure = [&](const Reason reason) {
      return RegionCornerSidesFailure{reason, region, outgoing};
    };
    const bool inForward = inStep.orientation == authority::Orientation::Forward;
    const bool outForward = outStep.orientation == authority::Orientation::Forward;
    int gap = 0;
    if (in.kind == GlobalTopologyArcKind::Mandatory ||
        out.kind == GlobalTopologyArcKind::Mandatory) {
      const std::size_t mandatory = mandatory_incidence_count(topology, node).value_or(0U);
      if (region_trial::junction_sector_corners() &&
          (mandatory >= 3U || (mandatory == 2U && field_corner_with_line(index, topology, node)))) {
        // SCRATCH TRIAL: a junction of three or more rails reads its wedge from the field.
        const auto junction = mixed_junction_gap(index, topology, node, in, out);
        if (const auto *refusal = std::get_if<Reason>(&junction)) return failure(*refusal);
        gap = std::get<int>(junction);
      } else {
        // A rail or rim node. Its vertex is straight, so the rail side without
        // an arc is two quarter turns and the side with the one trace or cut arc
        // splits into one and one: a corner on each walk pair that meets that arc.
        if (const auto refusal = rail_node_refusal(index, topology, node)) {
          return failure(*refusal);
        }
        const bool inRail = in.kind == GlobalTopologyArcKind::Mandatory;
        const bool outRail = out.kind == GlobalTopologyArcKind::Mandatory;
        if (inRail && outRail) {
          gap = 2;
        } else if (inRail != outRail) {
          gap = 1;
        } else {
          if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) std::cerr << "CLAUDE_TRIAL_RAILNODE site=walkNoRail node=" << node.index() << " inKind=" << static_cast<int>(in.kind) << " outKind=" << static_cast<int>(out.kind) << "\n";
          return failure(Reason::RailNodeIncidences);
        }
      }
    } else if (in.kind == GlobalTopologyArcKind::Cut &&
               out.kind == GlobalTopologyArcKind::Cut) {
      // A cut junction is straight (see cut_junction_refusal).
      std::optional<authority::SourceVertexId> networkVertex;
      if (index.rails) {
        const auto found = index.rails->vertexOfNode.find(node);
        if (found != index.rails->vertexOfNode.end()) networkVertex = found->second;
      }
      if (const auto refusal = cut_junction_refusal(index, topology, node, networkVertex)) {
        return failure(*refusal);
      }
      gap = 2;
    } else if (in.kind != GlobalTopologyArcKind::Trace ||
               out.kind != GlobalTopologyArcKind::Trace || !in.trace.has_value() ||
               !out.trace.has_value()) {
      return failure(Reason::UnsupportedArcKind);
    } else {
      const auto valence = index.portCountByNode.find(node);
      if (*in.trace == *out.trace && in.id != out.id && inForward == outForward &&
          (inForward ? follows_on_trace(in, out) : follows_on_trace(out, in))) {
        gap = 2;
      } else if (region_trial::junction_sector_corners() &&
                 mandatory_incidence_count(topology, node).value_or(0U) >= 3U) {
        // SCRATCH TRIAL: a line pair inside one wedge of a corner with three or more sharp edges reads its
        // quarter turns from the arcs' numbers and the sectors, not from port ordinals (which are local slots
        // for trial launches).
        const auto junction = mixed_junction_gap(index, topology, node, in, out);
        if (const auto *refusal = std::get_if<Reason>(&junction)) return failure(*refusal);
        gap = std::get<int>(junction);
      } else if (valence != index.portCountByNode.end()) {
        // The walk leaves the outgoing arc at its first node when it runs
        // forward, and reaches the incoming arc's first node when it runs
        // reversed. The region lies counter-clockwise of the outgoing arc and
        // port ordinals grow counter-clockwise.
        const FieldAlignedSingularityPort *from = corner_port_at(index, out, outForward, node);
        const FieldAlignedSingularityPort *to = corner_port_at(index, in, !inForward, node);
        if (from == nullptr || to == nullptr) {
          return failure(Reason::PortNotFound);
        }
        const int sectors = valence->second;
        gap = ((to->ordinal - from->ordinal) % sectors + sectors) % sectors;
        if (gap == 0) gap = sectors;
      } else {
        // A contact node has three arcs (one stop on a chord) or four (two stops on one
        // chord from opposite sides, merged into a crossing). Consecutive arcs of a
        // crossing belong to different traces, so each sector is one corner.
        const GlobalTopologyNodeRotation *rotation = topology.find_rotation(node);
        if (rotation == nullptr ||
            (rotation->counterClockwise.size() != 3U &&
             rotation->counterClockwise.size() != 4U) ||
            *in.trace == *out.trace) {
          return failure(Reason::UnsupportedContactNode);
        }
        gap = 1;
      }
    }
    if (const char *watch = std::getenv("CLAUDE_TRIAL_WALK")) {
      if (std::strtoul(watch, nullptr, 10) == region.index()) {
        std::cerr << "CLAUDE_TRIAL_WALK region=" << region.index() << " step=" << outgoing << " node=" << node.index()
                  << " inKind=" << static_cast<int>(in.kind) << " inTrace=" << (in.trace ? static_cast<long long>(in.trace->index()) : -1LL)
                  << " outKind=" << static_cast<int>(out.kind) << " outTrace=" << (out.trace ? static_cast<long long>(out.trace->index()) : -1LL)
                  << " gap=" << gap << " inArc=" << in.id.index() << " outArc=" << out.id.index() << "\n";
      }
    }
    reading.turning += 2 - gap;
    if (gap != 2) reading.corners.push_back({node, outgoing, gap});
  }
  return reading;
}

} // namespace

RegionCornerSidesResult
build_region_corner_sides(const GlobalTopologyPlan &topology,
                          const FieldAlignedCurveNetwork &network,
                          const std::vector<RegionBoundarySchedule> &schedules,
                          const std::optional<RailCornerFacts> &railCorners) {
  using Reason = RegionCornerSidesFailureReason;
  if (embedded_graph_topology_detail::network_binding_digest(network) !=
      topology.network_digest()) {
    return RegionCornerSidesFailure{Reason::NetworkMismatch, std::nullopt,
                                    std::nullopt};
  }
  const CornerIndex index = make_corner_index(network, railCorners);

  std::vector<RegionCornerSides> result;
  result.reserve(schedules.size());
  for (const RegionBoundarySchedule &schedule : schedules) {
    const GlobalTopologyRegionDiscCertificate *certificate =
        topology.find_region_certificate(schedule.region);
    if (certificate == nullptr) {
      return RegionCornerSidesFailure{Reason::TopologyPlanMismatch,
                                      schedule.region, std::nullopt};
    }
    std::vector<CornerWalkStep> walk;
    walk.reserve(schedule.sides.size());
    for (const RegionBoundaryScheduleSide &side : schedule.sides) {
      const GlobalTopologyArc *arc = topology.find_arc(side.arc.arc);
      if (arc == nullptr) {
        return RegionCornerSidesFailure{Reason::TopologyPlanMismatch,
                                        schedule.region, walk.size()};
      }
      walk.push_back({arc, side.arc.orientation, side.startNode});
    }
    const std::size_t sideCount = walk.size();
    const auto read = read_region_corners(index, topology, walk, schedule.region);
    if (const auto *failure = std::get_if<RegionCornerSidesFailure>(&read)) {
      return *failure;
    }
    const CornerReading &reading = std::get<CornerReading>(read);
    if (certificate->interiorSingularityFree && reading.turning != 4) {
      return RegionCornerSidesFailure{Reason::TurningNotFourQuarterTurns,
                                      schedule.region, std::nullopt};
    }
    RegionCornerSides region{schedule.region, reading.corners, {}};
    for (std::size_t corner = 0U; corner < region.corners.size(); ++corner) {
      const std::size_t first = region.corners[corner].scheduleSide;
      const std::size_t next =
          region.corners[(corner + 1U) % region.corners.size()].scheduleSide;
      const std::size_t run =
          next > first ? next - first : next + sideCount - first;
      EInt count(0);
      for (std::size_t offset = 0U; offset < run; ++offset) {
        count += schedule.sides[(first + offset) % sideCount].spanCount;
      }
      region.sides.push_back({first, run, count});
    }
    if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) {
      std::cerr << "CLAUDE_TRIAL_DIVISIONS region=" << region.region.index() << " sides=";
      for (const RegionCornerSide &side : region.sides) {
        std::cerr << "[" << side.count << "] ";
      }
      std::cerr << "\n";
    }
    result.push_back(std::move(region));
  }
  return result;
}

std::vector<BaselineRegionCorners> region_boundary_corners(
    const GlobalTopologyPlan &topology, const FieldAlignedCurveNetwork &network,
    const std::optional<RailCornerFacts> &railCorners) {
  std::vector<BaselineRegionCorners> result;
  if (embedded_graph_topology_detail::network_binding_digest(network) !=
      topology.network_digest()) {
    return result;
  }
  const CornerIndex index = make_corner_index(network, railCorners);
  for (const GlobalTopologyRegion &region : topology.regions()) {
    std::vector<CornerWalkStep> walk;
    walk.reserve(region.boundary.size());
    bool bound = true;
    for (const GlobalTopologyOrientedArc &side : region.boundary) {
      const GlobalTopologyArc *arc = topology.find_arc(side.arc);
      if (arc == nullptr) {
        bound = false;
        break;
      }
      walk.push_back({arc, side.orientation,
                      side.orientation == authority::Orientation::Forward
                          ? arc->firstNode
                          : arc->secondNode});
    }
    if (!bound) continue;
    const auto read = read_region_corners(index, topology, walk, region.id);
    if (const auto *failed = std::get_if<RegionCornerSidesFailure>(&read)) {
      if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) {
        std::cerr << "CLAUDE_TRIAL_DOMAIN readFailed region=" << region.id.index() << " reason="
                  << region_corner_sides_failure_reason_name(failed->reason) << "\n";
      }
      continue;
    }
    if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) {
      const CornerReading &reading = std::get<CornerReading>(read);
      std::cerr << "CLAUDE_TRIAL_CORNERS region=" << region.id.index() << " count=" << reading.corners.size()
                << " turning=" << reading.turning << " quarterTurns=";
      for (const RegionBoundaryCorner &corner : reading.corners) {
        std::cerr << corner.quarterTurns << "@" << corner.scheduleSide << " ";
      }
      std::cerr << "\n";
    }
    BaselineRegionCorners facts{region.id, {}};
    for (const RegionBoundaryCorner &corner : std::get<CornerReading>(read).corners) {
      facts.corners.push_back({corner.scheduleSide, corner.quarterTurns});
    }
    result.push_back(std::move(facts));
  }
  return result;
}

} // namespace directional::geometry
