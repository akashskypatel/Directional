#include <directional/geometry/GlobalConformityBaseline.h>

#include "EmbeddedGraphTopology.h"
#include "RegionTrialSwitches.h"

#include <algorithm>
#include <cstdint>
#include <map>
#include <optional>
#include <sstream>
#include <string>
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

// The network facts the reading needs, indexed once per network.
struct CornerIndex {
  std::map<authority::TraceId, const FieldAlignedCandidateTrace *> traces;
  std::map<authority::SingularityPortId, const FieldAlignedSingularityPort *>
      ports;
  std::map<authority::NetworkNodeId, int> portCountByNode;
  // SCRATCH TRIAL: rail of each Mandatory network edge, and the source vertex of each node.
  std::map<authority::NetworkEdgeId, authority::HardRailId> railOfEdge;
  std::map<authority::NetworkNodeId, std::int64_t> vertexOfNode;
};

CornerIndex make_corner_index(const FieldAlignedCurveNetwork &network) {
  CornerIndex index;
  for (const FieldAlignedCandidateTrace &trace : network.candidate_traces()) {
    index.traces.emplace(trace.id, &trace);
  }
  for (const FieldAlignedSingularityPort &port : network.singularity_ports()) {
    index.ports.emplace(port.id, &port);
    ++index.portCountByNode[port.node];
  }
  for (const FieldAlignedMandatoryEdge &edge : network.mandatory_edges()) {
    index.railOfEdge.emplace(edge.id, edge.rail);
  }
  for (const FieldAlignedCurveNetworkNode &node : network.nodes()) {
    index.vertexOfNode.emplace(node.id, static_cast<std::int64_t>(node.sourceVertex.index()));
  }
  return index;
}

// SCRATCH TRIAL (CLAUDE_region_trial, not for commit). Corner gap at a walk node whose two
// arcs are not both Trace. Exact from topology: the region's wedge runs counter-clockwise from the
// outgoing incidence to the incoming one, so a corner needs the incoming incidence to be the next
// one in the rotation. Same-kind pass-through is straight (gap 2) on one rail or through a
// two-incidence cut node. A change of kind is one quarter turn (gap 1). That gap 1 is a STUB:
// rails and cuts carry no field direction, so the quarter turn at a rail-cut node is assumed, not
// derived. Anything else (trace mixed with rail or cut, singular node, missing rotation, wedge that
// holds another incidence, different rails) is refused with an existing reason name.
std::string trial_kind_letter(const GlobalTopologyArcKind kind) {
  return kind == GlobalTopologyArcKind::Mandatory ? "M" : kind == GlobalTopologyArcKind::Trace ? "T" : "C";
}

// SCRATCH TRIAL diagnostic: the rotation as "[arc:+|-, ...]" in ccw order.
std::string trial_rotation_text(const std::vector<GlobalTopologyOrientedArc> &ccw) {
  std::string text = "[";
  for (std::size_t k = 0U; k < ccw.size(); ++k) {
    text += (k ? ", " : "") + std::to_string(ccw[k].arc.index()) +
            (ccw[k].orientation == authority::Orientation::Forward ? "+" : "-");
  }
  return text + "]";
}

// SCRATCH TRIAL: each refusal sets last_refusal() to "CATEGORY: values". Categories: TRACE_MIXED, PORT_NODE,
// LOOKUP (node not in network.nodes(), so no source vertex), SINGULAR (field singularity vertex), NO_ROTATION,
// INCIDENCE_MISSING, NOT_ADJACENT, RAIL_MISMATCH, CUT_VALENCE (cut-cut pass-through at a node of size != 2).
std::variant<int, RegionCornerSidesFailureReason> trial_rail_cut_gap(
    const CornerIndex &index, const GlobalTopologyPlan &topology,
    const GlobalTopologyArc &in, const authority::Orientation inOrientation,
    const GlobalTopologyArc &out, const authority::Orientation outOrientation,
    const authority::NetworkNodeId node) {
  using Reason = RegionCornerSidesFailureReason;
  std::string &why = region_trial::last_refusal();
  why.clear();
  const std::string at = "node " + std::to_string(node.index());
  if (in.kind == GlobalTopologyArcKind::Trace || out.kind == GlobalTopologyArcKind::Trace) {
    why = "TRACE_MIXED: " + at + " in=" + trial_kind_letter(in.kind) + " out=" + trial_kind_letter(out.kind);
    return Reason::UnsupportedArcKind;
  }
  if (index.portCountByNode.count(node) != 0U) {
    why = "PORT_NODE: " + at + " has " + std::to_string(index.portCountByNode.at(node)) + " singularity ports";
    return Reason::UnsupportedContactNode;
  }
  // The node's source vertex: from the network when the node is a network node; otherwise a cut-graph
  // node, whose source vertex is the one endpoint shared by its two cut edges (if there is exactly one).
  std::optional<std::int64_t> sourceVertex;
  const auto found = index.vertexOfNode.find(node);
  if (found != index.vertexOfNode.end()) {
    sourceVertex = found->second;
  } else if (in.cutEdge && out.cutEdge) {
    std::vector<std::int64_t> shared;
    for (const std::int64_t a : {static_cast<std::int64_t>(in.cutEdge->first().index()),
                                 static_cast<std::int64_t>(in.cutEdge->second().index())}) {
      for (const std::int64_t b : {static_cast<std::int64_t>(out.cutEdge->first().index()),
                                   static_cast<std::int64_t>(out.cutEdge->second().index())}) {
        if (a == b && std::find(shared.begin(), shared.end(), a) == shared.end()) shared.push_back(a);
      }
    }
    if (shared.size() == 1U) sourceVertex = shared.front();
  }
  if (!sourceVertex) {
    why = "LOOKUP: " + at + " is not a network node and its cut edges share no single vertex (in=" +
          trial_kind_letter(in.kind) + " out=" + trial_kind_letter(out.kind) + ")";
    if (in.cutEdge && out.cutEdge) {
      why += " in_edge=" + std::to_string(in.cutEdge->first().index()) + "-" +
             std::to_string(in.cutEdge->second().index()) + " out_edge=" +
             std::to_string(out.cutEdge->first().index()) + "-" + std::to_string(out.cutEdge->second().index());
    }
    return Reason::UnsupportedContactNode;
  }
  if (std::binary_search(region_trial::singular_source_vertices().begin(),
                         region_trial::singular_source_vertices().end(), *sourceVertex)) {
    why = "SINGULAR: " + at + " is field-singular vertex " + std::to_string(*sourceVertex) + " with no port";
    return Reason::UnsupportedContactNode;
  }
  const GlobalTopologyNodeRotation *rotation = topology.find_rotation(node);
  if (rotation == nullptr || rotation->counterClockwise.empty()) {
    why = "NO_ROTATION: " + at;
    return Reason::UnsupportedContactNode;
  }
  const auto &ccw = rotation->counterClockwise;
  // A walk leaving along `out` at this node is the arc end named by (out, its orientation). A walk
  // arriving along `in` names the same arc end with the opposite orientation.
  const auto position = [&ccw](const GlobalTopologyOrientedArc &target) -> std::optional<std::size_t> {
    for (std::size_t k = 0U; k < ccw.size(); ++k) {
      if (ccw[k].arc == target.arc && ccw[k].orientation == target.orientation) return k;
    }
    return std::nullopt;
  };
  const auto outAt = position({out.id, outOrientation});
  const auto inAt = position({in.id, authority::reverse_orientation(inOrientation)});
  const std::string rot = " rotation=" + trial_rotation_text(ccw) + " size=" + std::to_string(ccw.size()) +
                          " out=" + std::to_string(out.id.index()) + "/" + trial_kind_letter(out.kind) +
                          " in=" + std::to_string(in.id.index()) + "/" + trial_kind_letter(in.kind);
  if (!outAt || !inAt) {
    why = "INCIDENCE_MISSING: " + at + rot;
    return Reason::UnsupportedContactNode;
  }
  if (*inAt != (*outAt + 1U) % ccw.size()) {
    why = "NOT_ADJACENT: " + at + " out@" + std::to_string(*outAt) + " in@" + std::to_string(*inAt) + rot;
    return Reason::UnsupportedContactNode;
  }
  if (in.kind == out.kind) {
    if (in.kind == GlobalTopologyArcKind::Mandatory) {
      if (!in.mandatoryEdge || !out.mandatoryEdge) {
        why = "RAIL_MISMATCH: " + at + " edge missing" + rot;
        return Reason::UnsupportedContactNode;
      }
      const auto railIn = index.railOfEdge.find(*in.mandatoryEdge);
      const auto railOut = index.railOfEdge.find(*out.mandatoryEdge);
      if (railIn == index.railOfEdge.end() || railOut == index.railOfEdge.end() ||
          railIn->second != railOut->second) {
        why = "RAIL_MISMATCH: " + at + " joins different rails or unknown rails" + rot;
        return Reason::UnsupportedContactNode;
      }
      return 2;
    }
    if (ccw.size() == 2U) return 2;
    why = "CUT_VALENCE: " + at + " cut-cut pass-through needs size 2" + rot;
    return Reason::UnsupportedContactNode;
  }
  return 1;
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
    if (in.kind != GlobalTopologyArcKind::Trace ||
        out.kind != GlobalTopologyArcKind::Trace || !in.trace.has_value() ||
        !out.trace.has_value()) {
      // SCRATCH TRIAL: rail and cut corners behind CLAUDE_TRIAL_RAIL_CORNER_FACTS.
      if (!region_trial::rail_and_cut_corner_facts()) return failure(Reason::UnsupportedArcKind);
      const auto rail = trial_rail_cut_gap(index, topology, in, inStep.orientation, out,
                                           outStep.orientation, node);
      if (const auto *refused = std::get_if<Reason>(&rail)) return failure(*refused);
      const int railGap = std::get<int>(rail);
      reading.turning += 2 - railGap;
      if (railGap != 2) reading.corners.push_back({node, outgoing, railGap});
      continue;
    }
    const bool inForward = inStep.orientation == authority::Orientation::Forward;
    const bool outForward = outStep.orientation == authority::Orientation::Forward;
    int gap = 0;
    const auto valence = index.portCountByNode.find(node);
    if (*in.trace == *out.trace && in.id != out.id && inForward == outForward &&
        (inForward ? follows_on_trace(in, out) : follows_on_trace(out, in))) {
      gap = 2;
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
    reading.turning += 2 - gap;
    if (gap != 2) reading.corners.push_back({node, outgoing, gap});
  }
  return reading;
}

} // namespace

RegionCornerSidesResult
build_region_corner_sides(const GlobalTopologyPlan &topology,
                          const FieldAlignedCurveNetwork &network,
                          const std::vector<RegionBoundarySchedule> &schedules) {
  using Reason = RegionCornerSidesFailureReason;
  if (embedded_graph_topology_detail::network_binding_digest(network) !=
      topology.network_digest()) {
    return RegionCornerSidesFailure{Reason::NetworkMismatch, std::nullopt,
                                    std::nullopt};
  }
  const CornerIndex index = make_corner_index(network);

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
    result.push_back(std::move(region));
  }
  return result;
}

std::vector<BaselineRegionCorners> region_boundary_corners(
    const GlobalTopologyPlan &topology, const FieldAlignedCurveNetwork &network) {
  std::vector<BaselineRegionCorners> result;
  if (embedded_graph_topology_detail::network_binding_digest(network) !=
      topology.network_digest()) {
    return result;
  }
  const CornerIndex index = make_corner_index(network);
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
    if (std::holds_alternative<RegionCornerSidesFailure>(read)) continue;
    BaselineRegionCorners facts{region.id, {}};
    for (const RegionBoundaryCorner &corner : std::get<CornerReading>(read).corners) {
      facts.corners.push_back({corner.scheduleSide, corner.quarterTurns});
    }
    result.push_back(std::move(facts));
  }
  return result;
}


// SCRATCH TRIAL (not for commit): one line per region of the plan with its arc kinds, its corners
// (kinds of the arcs in and out, singular flag, quarter turns) and its turning sum, or the refusal.
std::string region_corner_trial_report(const GlobalTopologyPlan &topology,
                                       const FieldAlignedCurveNetwork &network) {
  std::ostringstream out;
  if (embedded_graph_topology_detail::network_binding_digest(network) != topology.network_digest()) {
    out << "REGION_CORNERS network-mismatch\n";
    return out.str();
  }
  const CornerIndex index = make_corner_index(network);
  const auto kindLetter = [](const GlobalTopologyArcKind kind) {
    return kind == GlobalTopologyArcKind::Mandatory ? 'M'
           : kind == GlobalTopologyArcKind::Trace   ? 'T'
                                                    : 'C';
  };
  for (const GlobalTopologyRegion &region : topology.regions()) {
    std::vector<CornerWalkStep> walk;
    std::string kinds;
    bool bound = true;
    for (const GlobalTopologyOrientedArc &side : region.boundary) {
      const GlobalTopologyArc *arc = topology.find_arc(side.arc);
      if (arc == nullptr) {
        bound = false;
        break;
      }
      kinds += kindLetter(arc->kind);
      walk.push_back({arc, side.orientation,
                      side.orientation == authority::Orientation::Forward ? arc->firstNode
                                                                          : arc->secondNode});
    }
    out << "REGION_CORNERS region=" << region.id.index() << " sides=" << walk.size();
    if (!bound) {
      out << " unbound\n";
      continue;
    }
    out << " arcs=" << kinds;
    const auto read = read_region_corners(index, topology, walk, region.id);
    if (const auto *failure = std::get_if<RegionCornerSidesFailure>(&read)) {
      out << " refused=" << region_corner_sides_failure_reason_name(failure->reason)
          << " at_side=" << (failure->scheduleSide ? *failure->scheduleSide : 0U) << " why=" << region_trial::last_refusal()
          << "\n";
      continue;
    }
    const CornerReading &reading = std::get<CornerReading>(read);
    out << " corners=" << reading.corners.size() << " turning=" << reading.turning << "\n";
    for (const RegionBoundaryCorner &corner : reading.corners) {
      const std::size_t inSide = (corner.scheduleSide + walk.size() - 1U) % walk.size();
      const auto vertex = index.vertexOfNode.find(corner.node);
      const bool singular = vertex != index.vertexOfNode.end() &&
                            std::binary_search(region_trial::singular_source_vertices().begin(),
                                               region_trial::singular_source_vertices().end(),
                                               vertex->second);
      out << "  corner side=" << corner.scheduleSide << " in=" << kindLetter(walk[inSide].arc->kind)
          << " out=" << kindLetter(walk[corner.scheduleSide].arc->kind)
          << " quarter_turns=" << corner.quarterTurns << " singular_vertex=" << (singular ? 1 : 0)
          << "\n";
    }
  }
  return out.str();
}

} // namespace directional::geometry
