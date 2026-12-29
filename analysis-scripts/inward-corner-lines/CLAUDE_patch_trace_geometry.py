C = "src/geometry/RegionCornerSides.cpp"
c = open(C).read()
anchor = "std::optional<TrialLaunchNumber> arrival_line_number(const CornerIndex &index,"
assert c.count(anchor) == 1
helper = r'''// SCRATCH TRIAL census: every point and carrier of one trace, printed for the missing-number refusal.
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

'''
c = c.replace(anchor, helper + anchor, 1)
old = '''          std::cerr << "\\n";
          for (const geometry::TrialLaunchSector &sector : geometry::trial_launch_sectors()) {'''
assert c.count(old) == 1, c.count(old)
c = c.replace(old, '''          std::cerr << "\\n";
          if (found != index.traces.end()) print_trace_geometry(*found->second);
          for (const geometry::TrialLaunchSector &sector : geometry::trial_launch_sectors()) {''')
open(C, "w").write(c)
print("trace geometry patch ok")
