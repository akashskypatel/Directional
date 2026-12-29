base = "/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_inward_trial/"
def rd(p): return open(base + p).read()
def wr(p, t): open(base + p, "w").write(t)
def rep(t, old, new, count=1):
    assert t.count(old) == count, (t.count(old), old[:90])
    return t.replace(old, new)

sc = "src/geometry/SurfaceCellTracing.cpp"
t = rd(sc)

# helper before field_aligned_publish_barrier_termination (census-path definition site)
t = rep(t, """std::optional<FieldAlignedCurveNetworkError>
field_aligned_publish_barrier_termination(
    FieldAlignedCurveNetworkCandidate &candidate,
    const FieldAlignedCandidateTrace &trace) {""",
"""// Scratch trial: a barrier termination exactly at an endpoint of its barrier edge ends at the
// existing network node of that endpoint (no contact node, no split of the edge).
std::optional<authority::NetworkNodeId> trial_barrier_endpoint_node(
    const FieldAlignedMandatoryEdge &mandatory,
    const FieldAlignedCandidateTrace &trace) {
  if (!authority::trial_inward_launch_enabled() || !trace.terminalPoint.has_value()) {
    return std::nullopt;
  }
  const auto zero = authority::FieldExactRational::from_integer(0);
  const auto one = authority::FieldExactRational::from_integer(1);
  if (trace.terminalPoint->parameter.value == zero) return mandatory.firstNode;
  if (trace.terminalPoint->parameter.value == one) return mandatory.secondNode;
  return std::nullopt;
}

std::optional<FieldAlignedCurveNetworkError>
field_aligned_publish_barrier_termination(
    FieldAlignedCurveNetworkCandidate &candidate,
    const FieldAlignedCandidateTrace &trace) {""")

# census-path site
t = rep(t, """  const authority::SourceFaceTopologyKey sourceFace =
      trace.segments.back().sourceFace;
  const auto terminalNode =
      field_aligned_append_contact_node(candidate, sourceFace);
  if (!terminalNode.has_value()) {
    return trace_scoped_field_aligned_error(
        FieldAlignedCurveNetworkErrorCode::InvalidNetworkEventBinding,
        trace.sourceVertex, trace.singularity, std::nullopt,
        trace.terminalBarrier, sourceFace, trace.segments.back().branch);
  }
  candidate.events.emplace_back(
      *terminalNode, FieldAlignedNetworkEventKind::FirstContact, sourceFace,
      trace.terminalBarrier,
      std::vector<FieldAlignedNetworkEventIncidence>{
          FieldAlignedNetworkEventIncidence(
              trace.id, trace.port, FieldAlignedTraceEventRole::Interior)});
  candidate.events.emplace_back(
      *terminalNode, FieldAlignedNetworkEventKind::MandatoryBarrierTermination,""",
"""  const authority::SourceFaceTopologyKey sourceFace =
      trace.segments.back().sourceFace;
  std::optional<authority::NetworkNodeId> terminalNode =
      trial_barrier_endpoint_node(*mandatory, trace);
  const bool atEndpoint = terminalNode.has_value();
  if (!atEndpoint) {
    terminalNode = field_aligned_append_contact_node(candidate, sourceFace);
  }
  if (!terminalNode.has_value()) {
    return trace_scoped_field_aligned_error(
        FieldAlignedCurveNetworkErrorCode::InvalidNetworkEventBinding,
        trace.sourceVertex, trace.singularity, std::nullopt,
        trace.terminalBarrier, sourceFace, trace.segments.back().branch);
  }
  if (!atEndpoint) {
    candidate.events.emplace_back(
        *terminalNode, FieldAlignedNetworkEventKind::FirstContact, sourceFace,
        trace.terminalBarrier,
        std::vector<FieldAlignedNetworkEventIncidence>{
            FieldAlignedNetworkEventIncidence(
                trace.id, trace.port, FieldAlignedTraceEventRole::Interior)});
  }
  candidate.events.emplace_back(
      *terminalNode, FieldAlignedNetworkEventKind::MandatoryBarrierTermination,""")

# finaliser site
t = rep(t, """      const authority::SourceFaceTopologyKey sourceFace =
          trace.segments.back().sourceFace;
      const auto terminalNode =
          field_aligned_append_contact_node(candidate, sourceFace);
      if (!terminalNode.has_value()) {
        return trace_scoped_field_aligned_error(
            FieldAlignedCurveNetworkErrorCode::InvalidNetworkEventBinding,
            trace.sourceVertex, trace.singularity, std::nullopt,
            trace.terminalBarrier, sourceFace, trace.segments.back().branch);
      }
      candidate.events.emplace_back(
          *terminalNode, FieldAlignedNetworkEventKind::FirstContact, sourceFace,
          trace.terminalBarrier,
          std::vector<FieldAlignedNetworkEventIncidence>{
              FieldAlignedNetworkEventIncidence(
                  trace.id, trace.port, FieldAlignedTraceEventRole::Interior)});
      candidate.events.emplace_back(
          *terminalNode, FieldAlignedNetworkEventKind::MandatoryBarrierTermination,""",
"""      const authority::SourceFaceTopologyKey sourceFace =
          trace.segments.back().sourceFace;
      std::optional<authority::NetworkNodeId> terminalNode =
          trial_barrier_endpoint_node(*mandatory, trace);
      const bool atEndpoint = terminalNode.has_value();
      if (!atEndpoint) {
        terminalNode = field_aligned_append_contact_node(candidate, sourceFace);
      }
      if (!terminalNode.has_value()) {
        return trace_scoped_field_aligned_error(
            FieldAlignedCurveNetworkErrorCode::InvalidNetworkEventBinding,
            trace.sourceVertex, trace.singularity, std::nullopt,
            trace.terminalBarrier, sourceFace, trace.segments.back().branch);
      }
      if (!atEndpoint) {
        candidate.events.emplace_back(
            *terminalNode, FieldAlignedNetworkEventKind::FirstContact, sourceFace,
            trace.terminalBarrier,
            std::vector<FieldAlignedNetworkEventIncidence>{
                FieldAlignedNetworkEventIncidence(
                    trace.id, trace.port, FieldAlignedTraceEventRole::Interior)});
      }
      candidate.events.emplace_back(
          *terminalNode, FieldAlignedNetworkEventKind::MandatoryBarrierTermination,""")
wr(sc, t)

# build_arcs acceptance
eg = "src/geometry/EmbeddedGraphTopology.cpp"
t = rd(eg)
t = rep(t, """    if (!trace.terminalPoint.has_value() ||
        trace.terminalPoint->edge != *trace.terminalBarrier ||
        !exact_interior_parameter(trace.terminalPoint->parameter)) {
      GlobalTopologyPlanError result =
          error(GlobalTopologyPlanErrorCode::InvalidNetworkBinding);
      result.trace = trace.id;
      result.sourceEdge = trace.terminalBarrier;
      return result;
    }
""",
"""    if (!trace.terminalPoint.has_value() ||
        trace.terminalPoint->edge != *trace.terminalBarrier) {
      GlobalTopologyPlanError result =
          error(GlobalTopologyPlanErrorCode::InvalidNetworkBinding);
      result.trace = trace.id;
      result.sourceEdge = trace.terminalBarrier;
      return result;
    }
    if (!exact_interior_parameter(trace.terminalPoint->parameter)) {
      // Scratch trial: a termination exactly at a barrier endpoint is the existing node of that
      // endpoint, with no split of the barrier edge.
      const auto zero = authority::FieldExactRational::from_integer(0);
      const auto one = authority::FieldExactRational::from_integer(1);
      const bool atFirst = trace.terminalPoint->parameter.value == zero;
      const bool atSecond = trace.terminalPoint->parameter.value == one;
      const auto barrier = std::find_if(
          network.mandatory_edges().begin(), network.mandatory_edges().end(),
          [&](const auto &edge) { return edge.sourceEdge == *trace.terminalBarrier; });
      const bool endpointMatches =
          authority::trial_inward_launch_enabled() &&
          barrier != network.mandatory_edges().end() &&
          ((atFirst && *terminalNode == barrier->firstNode) ||
           (atSecond && *terminalNode == barrier->secondNode));
      if (!endpointMatches) {
        GlobalTopologyPlanError result =
            error(GlobalTopologyPlanErrorCode::InvalidNetworkBinding);
        result.trace = trace.id;
        result.sourceEdge = trace.terminalBarrier;
        return result;
      }
      continue;
    }
""")
wr(eg, t)
print("PATCH OK")
