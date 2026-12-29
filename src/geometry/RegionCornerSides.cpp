#include <directional/geometry/GlobalConformityBaseline.h>

#include "EmbeddedGraphTopology.h"
#include "RegionTrialSwitches.h"

#include <algorithm>
#include <cstdint>
#include <map>
#include <set>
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
// SCRATCH R2 switch (CLAUDE_BOUNDED_R2 exactly "1"): a trace end at a rail node that passes straight through.
bool bounded_r2_enabled() {
  const char *value = std::getenv("CLAUDE_BOUNDED_R2");
  return value != nullptr && std::string(value) == "1";
}

std::variant<int, RegionCornerSidesFailureReason> trial_rail_cut_gap(
    const CornerIndex &index, const GlobalTopologyPlan &topology,
    const GlobalTopologyArc &in, const authority::Orientation inOrientation,
    const GlobalTopologyArc &out, const authority::Orientation outOrientation,
    const authority::NetworkNodeId node) {
  using Reason = RegionCornerSidesFailureReason;
  std::string &why = region_trial::last_refusal();
  why.clear();
  const std::string at = "node " + std::to_string(node.index());
  // R2 (scratch): one trace end and one rail end at a node; the rotation shape is checked at the end.
  const bool railTrace =
      (in.kind == GlobalTopologyArcKind::Trace && out.kind == GlobalTopologyArcKind::Mandatory) ||
      (in.kind == GlobalTopologyArcKind::Mandatory && out.kind == GlobalTopologyArcKind::Trace);
  if ((in.kind == GlobalTopologyArcKind::Trace || out.kind == GlobalTopologyArcKind::Trace) &&
      !(railTrace && bounded_r2_enabled())) {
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
  if (railTrace) {
    int traceEnds = 0;
    bool shapeOk = ccw.size() == 3U;
    std::vector<authority::HardRailId> rails;
    for (const GlobalTopologyOrientedArc &end : ccw) {
      const GlobalTopologyArc *endArc = topology.find_arc(end.arc);
      if (endArc == nullptr) {
        shapeOk = false;
      } else if (endArc->kind == GlobalTopologyArcKind::Trace) {
        ++traceEnds;
      } else if (endArc->kind == GlobalTopologyArcKind::Mandatory && endArc->mandatoryEdge &&
                 index.railOfEdge.count(*endArc->mandatoryEdge) != 0U) {
        rails.push_back(index.railOfEdge.at(*endArc->mandatoryEdge));
      } else {
        shapeOk = false;
      }
    }
    if (!shapeOk || traceEnds != 1 || rails.size() != 2U || rails[0] != rails[1]) {
      why = "R2_SHAPE: " + at + rot;
      return Reason::UnsupportedContactNode;
    }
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
      // SCRATCH (round 17): a chain's arcs share one span occurrence; count it once, as the square map does.
      EInt count(0);
      std::set<std::size_t> counted;
      for (std::size_t offset = 0U; offset < run; ++offset) {
        const auto &side = schedule.sides[(first + offset) % sideCount];
        if (!counted.insert(side.incidence.canonicalBoundaryOccurrenceOrdinal).second) continue;
        count += side.spanCount;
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


// SCRATCH PROBE (CLAUDE_PROBE_R=1; print only, not for commit). For every region of the plan: the walk with arc
// kinds, rails and spans; each walk node with its rotation, trace-end count, port and singular facts, and the corner
// gap the planned rules give: R1 trace-trace as the product reads it; R2 one trace end on a rim or rail node gives
// gap 1, two or more refuse; R3 same-rail pass-through gives gap 2; R4 ports or a singular vertex on a rail node
// refuse. Then the corners, the turning sum, the side sums before and after the balance, the balance receipts, and
// the loops formed by the once-used arcs.
std::string region_probe_report(const GlobalTopologyPlan &topology,
                                const FieldAlignedCurveNetwork &network,
                                const GlobalConformityBaselinePlan &baseline) {
  std::ostringstream out;
  if (embedded_graph_topology_detail::network_binding_digest(network) != topology.network_digest()) {
    out << "PROBE network-mismatch\n";
    return out.str();
  }
  const CornerIndex index = make_corner_index(network);
  const auto letter = [](const GlobalTopologyArcKind kind) {
    return kind == GlobalTopologyArcKind::Mandatory ? 'M' : kind == GlobalTopologyArcKind::Trace ? 'T' : 'C';
  };
  const std::vector<std::int64_t> &singular = region_trial::singular_source_vertices();
  const auto isSingular = [&singular](const std::int64_t vertex) {
    return std::binary_search(singular.begin(), singular.end(), vertex);
  };

  std::map<authority::NetworkArcId, int> uses;
  for (const GlobalTopologyRegion &region : topology.regions()) {
    for (const GlobalTopologyOrientedArc &side : region.boundary) ++uses[side.arc];
  }
  std::map<authority::NetworkNodeId, std::vector<authority::NetworkNodeId>> adjacency;
  std::size_t onceUsed = 0U;
  std::size_t onceMandatory = 0U;
  for (const auto &[arcId, count] : uses) {
    if (count != 1) continue;
    const GlobalTopologyArc *arc = topology.find_arc(arcId);
    if (arc == nullptr) continue;
    ++onceUsed;
    if (arc->kind == GlobalTopologyArcKind::Mandatory) ++onceMandatory;
    adjacency[arc->firstNode].push_back(arc->secondNode);
    adjacency[arc->secondNode].push_back(arc->firstNode);
  }
  bool degreeTwo = true;
  for (const auto &entry : adjacency) {
    if (entry.second.size() != 2U) degreeTwo = false;
  }
  std::size_t loops = 0U;
  std::set<authority::NetworkNodeId> seen;
  for (const auto &entry : adjacency) {
    if (!seen.insert(entry.first).second) continue;
    ++loops;
    std::vector<authority::NetworkNodeId> stack{entry.first};
    while (!stack.empty()) {
      const authority::NetworkNodeId current = stack.back();
      stack.pop_back();
      for (const authority::NetworkNodeId neighbour : adjacency[current]) {
        if (seen.insert(neighbour).second) stack.push_back(neighbour);
      }
    }
  }
  out << "PROBE once_used_arcs=" << onceUsed << " once_used_mandatory=" << onceMandatory
      << " rim_nodes=" << adjacency.size() << " degree_two=" << (degreeTwo ? 1 : 0)
      << " loops=" << loops << "\n";

  for (const BaselineConformitySideBalanceReceipt &balance : baseline.certificate().sideBalances) {
    out << "PROBE balance outcome=" << static_cast<int>(balance.outcome) << " regions=";
    for (const authority::NetworkRegionId &r : balance.regions) out << r.index() << ",";
    out << " four_sided=";
    for (const authority::NetworkRegionId &r : balance.fourSidedRegions) out << r.index() << ",";
    out << " spans=" << balance.spans.size() << " dev_before=" << balance.deviationBefore.to_string()
        << " dev_after=" << balance.deviationAfter.to_string() << "\n";
  }

  std::map<std::size_t, const ConformityScheduleEntry *> entryOfArc;
  for (const ConformityScheduleEntry &entry : baseline.schedule()) {
    entryOfArc.emplace(entry.span.network_arc().index(), &entry);
  }
  const auto schedules = build_region_boundary_schedules(topology, baseline);
  const auto *scheduleList = std::get_if<std::vector<RegionBoundarySchedule>>(&schedules);
  if (scheduleList == nullptr) out << "PROBE schedule-failure\n";
  std::map<std::size_t, const RegionBoundarySchedule *> scheduleOf;
  if (scheduleList != nullptr) {
    for (const RegionBoundarySchedule &schedule : *scheduleList) scheduleOf.emplace(schedule.region.index(), &schedule);
  }

  for (const GlobalTopologyRegion &region : topology.regions()) {
    const std::size_t regionIndex = region.id.index();
    std::vector<CornerWalkStep> walk;
    std::string kinds;
    std::string rails;
    bool bound = true;
    for (const GlobalTopologyOrientedArc &side : region.boundary) {
      const GlobalTopologyArc *arc = topology.find_arc(side.arc);
      if (arc == nullptr) {
        bound = false;
        break;
      }
      kinds += letter(arc->kind);
      const auto rail = arc->mandatoryEdge ? index.railOfEdge.find(*arc->mandatoryEdge) : index.railOfEdge.end();
      rails += (rail != index.railOfEdge.end() ? std::to_string(rail->second.index()) : std::string("-")) + ",";
      walk.push_back({arc, side.orientation,
                      side.orientation == authority::Orientation::Forward ? arc->firstNode : arc->secondNode});
    }
    const GlobalTopologyRegionDiscCertificate *certificate = topology.find_region_certificate(region.id);
    out << "PROBE region=" << regionIndex << " sides=" << walk.size() << " bound=" << (bound ? 1 : 0)
        << " arcs=" << kinds << " rails=" << rails << " interior_singularity_free="
        << ((certificate != nullptr && certificate->interiorSingularityFree) ? 1 : 0) << "\n";
    if (!bound) continue;

    std::vector<std::size_t> cornerSides;
    int turning = 0;
    std::vector<std::string> refusals;
    for (std::size_t i = 0U; i < walk.size(); ++i) {
      const std::size_t incoming = (i + walk.size() - 1U) % walk.size();
      const CornerWalkStep &inStep = walk[incoming];
      const CornerWalkStep &outStep = walk[i];
      const GlobalTopologyArc &in = *inStep.arc;
      const GlobalTopologyArc &outArc = *outStep.arc;
      const authority::NetworkNodeId node = outStep.startNode;
      const GlobalTopologyNodeRotation *rotation = topology.find_rotation(node);
      int tEnds = 0;
      int mEnds = 0;
      int cEnds = 0;
      std::string rot = "[";
      bool haveIn = false;
      bool haveOut = false;
      std::size_t inAt = 0U;
      std::size_t outAt = 0U;
      if (rotation != nullptr) {
        const auto &ccw = rotation->counterClockwise;
        for (std::size_t k = 0U; k < ccw.size(); ++k) {
          const GlobalTopologyArc *a = topology.find_arc(ccw[k].arc);
          const char c = a != nullptr ? letter(a->kind) : '?';
          if (c == 'T') {
            ++tEnds;
          } else if (c == 'M') {
            ++mEnds;
          } else {
            ++cEnds;
          }
          rot += (k ? " " : "") + std::to_string(ccw[k].arc.index()) + c +
                 (ccw[k].orientation == authority::Orientation::Forward ? "+" : "-");
          if (ccw[k].arc == in.id && ccw[k].orientation == authority::reverse_orientation(inStep.orientation)) {
            inAt = k;
            haveIn = true;
          }
          if (ccw[k].arc == outArc.id && ccw[k].orientation == outStep.orientation) {
            outAt = k;
            haveOut = true;
          }
        }
      }
      rot += "]";
      const bool adjacent = rotation != nullptr && haveIn && haveOut && rotation->counterClockwise.size() > 0U &&
                            inAt == (outAt + 1U) % rotation->counterClockwise.size();
      const auto vertexIt = index.vertexOfNode.find(node);
      const std::int64_t vertex = vertexIt != index.vertexOfNode.end() ? vertexIt->second : -1;
      const bool singularVertex = vertex >= 0 && isSingular(vertex);
      const auto valence = index.portCountByNode.find(node);
      const int ports = valence != index.portCountByNode.end() ? valence->second : 0;
      const bool inT = in.kind == GlobalTopologyArcKind::Trace;
      const bool outT = outArc.kind == GlobalTopologyArcKind::Trace;
      int gap = -1;
      std::string rule;
      if (!adjacent) {
        rule = "NOT_ADJACENT";
      } else if (inT && outT) {
        const bool inForward = inStep.orientation == authority::Orientation::Forward;
        const bool outForward = outStep.orientation == authority::Orientation::Forward;
        if (*in.trace == *outArc.trace && in.id != outArc.id && inForward == outForward &&
            (inForward ? follows_on_trace(in, outArc) : follows_on_trace(outArc, in))) {
          gap = 2;
          rule = "R1_follow";
        } else if (ports > 0) {
          const FieldAlignedSingularityPort *from = corner_port_at(index, outArc, outForward, node);
          const FieldAlignedSingularityPort *to = corner_port_at(index, in, !inForward, node);
          if (from == nullptr || to == nullptr) {
            rule = "R1_PORT_NOT_FOUND";
          } else {
            const int sectors = ports;
            gap = ((to->ordinal - from->ordinal) % sectors + sectors) % sectors;
            if (gap == 0) gap = sectors;
            rule = "R1_port";
          }
        } else if ((tEnds + mEnds + cEnds == 3 || tEnds + mEnds + cEnds == 4) && *in.trace != *outArc.trace) {
          gap = 1;
          rule = "R1_contact";
        } else {
          rule = "R1_CONTACT_REFUSE";
        }
      } else if (inT != outT) {
        if (ports > 0) {
          rule = "R4_PORT_REFUSE";
        } else if (singularVertex) {
          rule = "R4_SINGULAR_REFUSE";
        } else if (tEnds == 1) {
          gap = 1;
          rule = "R2_k1";
        } else {
          rule = "R2_k" + std::to_string(tEnds) + "_REFUSE";
        }
      } else {
        const bool sameRail = in.mandatoryEdge && outArc.mandatoryEdge &&
                              index.railOfEdge.count(*in.mandatoryEdge) != 0U &&
                              index.railOfEdge.count(*outArc.mandatoryEdge) != 0U &&
                              index.railOfEdge.at(*in.mandatoryEdge) == index.railOfEdge.at(*outArc.mandatoryEdge);
        if (ports > 0 || singularVertex) {
          rule = "R4_RAIL_NODE_REFUSE";
        } else if (in.kind != GlobalTopologyArcKind::Mandatory || outArc.kind != GlobalTopologyArcKind::Mandatory) {
          rule = "CUT_NOT_PROBED";
        } else if (!sameRail) {
          rule = "R4_RAIL_MISMATCH";
        } else if (tEnds != 0) {
          rule = "R3_REFUSE_TRACE_ON_SIDE";
        } else {
          gap = 2;
          rule = "R3_straight";
        }
      }
      if (gap >= 0) {
        turning += 2 - gap;
        if (gap != 2) cornerSides.push_back(i);
      } else {
        refusals.push_back(std::to_string(i) + ":" + rule);
      }
      out << "PROBE  node side=" << i << " node=" << node.index() << " vertex=" << vertex
          << " singular=" << (singularVertex ? 1 : 0) << " in=" << letter(in.kind) << in.id.index()
          << " out=" << letter(outArc.kind) << outArc.id.index() << " ports=" << ports << " tEnds=" << tEnds
          << " mEnds=" << mEnds << " cEnds=" << cEnds << " adjacent=" << (adjacent ? 1 : 0)
          << " gap=" << gap << " rule=" << rule << " rot=" << rot << "\n";
    }
    const bool fourSided = refusals.empty() && cornerSides.size() == 4U && turning == 4;
    out << "PROBE region=" << regionIndex << " corners=" << cornerSides.size() << " turning=" << turning
        << " refusals=" << refusals.size() << " four_sided=" << (fourSided ? 1 : 0) << "\n";
    const auto sched = scheduleOf.find(regionIndex);
    if (!refusals.empty() || cornerSides.empty() || sched == scheduleOf.end()) continue;
    std::vector<std::string> runs;
    for (std::size_t k = 0U; k < cornerSides.size(); ++k) {
      const std::size_t first = cornerSides[k];
      const std::size_t next = cornerSides[(k + 1U) % cornerSides.size()];
      const std::size_t run = next > first ? next - first : next + walk.size() - first;
      EInt before(0);
      EInt after(0);
      bool missing = false;
      for (std::size_t offset = 0U; offset < run; ++offset) {
        const RegionBoundarySchedule &schedule = *sched->second;
        const auto entry = entryOfArc.find(schedule.sides[(first + offset) % walk.size()].span.network_arc().index());
        if (entry == entryOfArc.end()) {
          missing = true;
          continue;
        }
        const GlobalTopologyArc *runArc = topology.find_arc(schedule.sides[(first + offset) % walk.size()].arc.arc);
        const auto vertexOf = [&index](const authority::NetworkNodeId node) -> std::int64_t {
          const auto found = index.vertexOfNode.find(node);
          return found != index.vertexOfNode.end() ? found->second : -1;
        };
        if (runArc != nullptr) {
          out << "PROBE  arc region=" << regionIndex << " run=" << k << " arc=" << runArc->id.index()
              << " kind=" << letter(runArc->kind) << " pref=" << entry->second->preferredCount.to_string()
              << " count=" << entry->second->count.to_string() << " first=" << runArc->firstNode.index() << ":"
              << vertexOf(runArc->firstNode) << " second=" << runArc->secondNode.index() << ":"
              << vertexOf(runArc->secondNode) << "\n";
        }
        before += entry->second->preferredCount;
        after += entry->second->count;
      }
      out << "PROBE  run side=" << k << " first=" << first << " len=" << run << " before=" << before.to_string()
          << " after=" << after.to_string() << (missing ? " missing-span" : "") << "\n";
    }
  }
  for (const auto &[node, ports] : index.portCountByNode) {
    const auto vertexIt = index.vertexOfNode.find(node);
    const std::int64_t vertex = vertexIt != index.vertexOfNode.end() ? vertexIt->second : -1;
    out << "PROBE port_node node=" << node.index() << " ports=" << ports << " vertex=" << vertex
        << " singular=" << ((vertex >= 0 && isSingular(vertex)) ? 1 : 0) << "\n";
  }
  return out.str();
}

} // namespace directional::geometry
