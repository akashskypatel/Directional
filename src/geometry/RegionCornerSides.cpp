#include <directional/geometry/GlobalConformityBaseline.h>

#include "EmbeddedGraphTopology.h"

#include <map>
#include <optional>
#include <set>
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
    for (const FieldAlignedCurveNetworkNode &node : network.nodes()) {
      rails.vertexOfNode.emplace(node.id, node.sourceVertex);
    }
    for (const FieldAlignedMandatoryEdge &edge : network.mandatory_edges()) {
      rails.railOfEdge.emplace(edge.id, edge.rail);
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
  const auto vertex = index.rails->vertexOfNode.find(node);
  if (vertex == index.rails->vertexOfNode.end()) return Reason::RailNodeIncidences;
  if (index.rails->fieldCorners.count(vertex->second) != 0U) {
    return Reason::RailNodeFieldCorner;
  }
  if (index.rails->featureVertices.count(vertex->second) != 0U) {
    return Reason::RailNodeFeatureVertex;
  }
  if (index.rails->singularVertices.count(vertex->second) != 0U) {
    return Reason::RailNodeSingularVertex;
  }
  const GlobalTopologyNodeRotation *rotation = topology.find_rotation(node);
  if (rotation == nullptr) return Reason::RailNodeIncidences;
  // Positions in the counter-clockwise rotation of the rail arcs and of the others.
  std::vector<std::size_t> railPositions;
  std::vector<authority::HardRailId> rails;
  std::vector<bool> isRail;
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
  }
  if (rails.size() != 2U) return Reason::RailNodeIncidences;
  if (rails[0] != rails[1]) return Reason::RailNodeDifferentRails;
  // The two sides of the rail pass: the non-rail arcs strictly between the two
  // rail positions, and those on the other side.
  std::size_t between = 0U;
  for (std::size_t position = railPositions[0] + 1U; position < railPositions[1]; ++position) {
    between += isRail[position] ? 0U : 1U;
  }
  const std::size_t total = isRail.size() - 2U;
  if (between > 1U || total - between > 1U) return Reason::RailNodeIncidences;
  return std::nullopt;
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
    const bool inForward = inStep.orientation == authority::Orientation::Forward;
    const bool outForward = outStep.orientation == authority::Orientation::Forward;
    int gap = 0;
    if (in.kind == GlobalTopologyArcKind::Mandatory ||
        out.kind == GlobalTopologyArcKind::Mandatory) {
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
        return failure(Reason::RailNodeIncidences);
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
    if (std::holds_alternative<RegionCornerSidesFailure>(read)) continue;
    BaselineRegionCorners facts{region.id, {}};
    for (const RegionBoundaryCorner &corner : std::get<CornerReading>(read).corners) {
      facts.corners.push_back({corner.scheduleSide, corner.quarterTurns});
    }
    result.push_back(std::move(facts));
  }
  return result;
}

} // namespace directional::geometry
