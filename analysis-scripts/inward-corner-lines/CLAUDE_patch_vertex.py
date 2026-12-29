base = "/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_inward_trial/"
sc = base + "src/geometry/SurfaceCellTracing.cpp"
eg = base + "src/geometry/EmbeddedGraphTopology.cpp"

# 1. finaliser helper: the vertex comes from the point's own edge and parameter
t = open(sc).read()
start = t.index("std::optional<authority::NetworkNodeId> trial_barrier_endpoint_node(")
end = t.index("std::optional<FieldAlignedCurveNetworkError>\nfield_aligned_publish_barrier_termination(")
new_helper = '''std::optional<authority::NetworkNodeId> trial_barrier_endpoint_node(
    const FieldAlignedMandatoryEdge &mandatory,
    const FieldAlignedCandidateTrace &trace) {
  if (!authority::trial_inward_launch_enabled() || !trace.terminalPoint.has_value() ||
      !trace.terminalBarrier.has_value()) {
    return std::nullopt;
  }
  const auto zero = authority::FieldExactRational::from_integer(0);
  const auto one = authority::FieldExactRational::from_integer(1);
  const auto &point = *trace.terminalPoint;
  std::optional<authority::SourceVertexId> vertex;
  if (point.parameter.value == zero) vertex = point.edge.first();
  if (point.parameter.value == one) vertex = point.edge.second();
  if (!vertex.has_value()) return std::nullopt;
  if (*vertex == trace.terminalBarrier->first()) return mandatory.firstNode;
  if (*vertex == trace.terminalBarrier->second()) return mandatory.secondNode;
  return std::nullopt;
}

'''
t = t[:start] + new_helper + t[end:]
open(sc, "w").write(t)

# 2. build_arcs: accept a vertex termination on the point's own edge, matched to the barrier endpoint node
t = open(eg).read()
start = t.index("    if (!trace.terminalPoint.has_value() ||\n        trace.terminalPoint->edge != *trace.terminalBarrier) {")
end_anchor = "      continue;\n    }\n"
end = t.index(end_anchor, start) + len(end_anchor)
new_block = '''    if (!trace.terminalPoint.has_value()) {
      GlobalTopologyPlanError result =
          error(GlobalTopologyPlanErrorCode::InvalidNetworkBinding);
      result.trace = trace.id;
      result.sourceEdge = trace.terminalBarrier;
      return result;
    }
    if (exact_interior_parameter(trace.terminalPoint->parameter)) {
      if (trace.terminalPoint->edge != *trace.terminalBarrier) {
        GlobalTopologyPlanError result =
            error(GlobalTopologyPlanErrorCode::InvalidNetworkBinding);
        result.trace = trace.id;
        result.sourceEdge = trace.terminalBarrier;
        return result;
      }
    } else {
      // Scratch trial: a termination exactly at a vertex of its barrier ends at the existing
      // node of that vertex; the barrier edge is not split.
      const auto zero = authority::FieldExactRational::from_integer(0);
      const auto one = authority::FieldExactRational::from_integer(1);
      std::optional<authority::SourceVertexId> vertex;
      if (trace.terminalPoint->parameter.value == zero) {
        vertex = trace.terminalPoint->edge.first();
      }
      if (trace.terminalPoint->parameter.value == one) {
        vertex = trace.terminalPoint->edge.second();
      }
      const auto barrier = std::find_if(
          network.mandatory_edges().begin(), network.mandatory_edges().end(),
          [&](const auto &edge) { return edge.sourceEdge == *trace.terminalBarrier; });
      std::optional<authority::NetworkNodeId> endpoint;
      if (authority::trial_inward_launch_enabled() && vertex.has_value() &&
          barrier != network.mandatory_edges().end()) {
        if (*vertex == trace.terminalBarrier->first()) endpoint = barrier->firstNode;
        if (*vertex == trace.terminalBarrier->second()) endpoint = barrier->secondNode;
      }
      if (!endpoint.has_value() || *endpoint != *terminalNode) {
        if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) {
          std::cerr << "CLAUDE_TRIAL_TERMINAL site=endpoint trace=" << trace.id.index()
                    << " vertex=" << (vertex.has_value() ? static_cast<long>(vertex->index()) : -1L)
                    << " endpoint=" << (endpoint.has_value() ? static_cast<long>(endpoint->index()) : -1L)
                    << " terminalNode=" << terminalNode->index() << "\\n";
        }
        GlobalTopologyPlanError result =
            error(GlobalTopologyPlanErrorCode::InvalidNetworkBinding);
        result.trace = trace.id;
        result.sourceEdge = trace.terminalBarrier;
        return result;
      }
      continue;
    }
'''
t = t[:start] + new_block + t[end:]
open(eg, "w").write(t)
print("PATCH OK")
