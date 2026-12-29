p = "src/geometry/SurfaceCellTracing.cpp"
s = open(p).read()
old = '''  for (const FieldAlignedCandidateTrace &trace : candidate.candidateTraces) {
    if (!trace.terminalSingularity || trace.segments.empty()) continue;
    const FieldAlignedSingularityPort *start = nullptr;'''
new = '''  for (const FieldAlignedCandidateTrace &trace : candidate.candidateTraces) {
    if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) {
      std::cerr << "CLAUDE_TRIAL_ALL_TRACE trace=" << trace.id.index() << " segments=" << trace.segments.size()
                << " terminalSingularity=" << (trace.terminalSingularity ? 1 : 0);
      for (const FieldAlignedSingularityPort &port : candidate.singularityPorts) {
        if (port.id == trace.port) std::cerr << " startVertex=" << port.sourceVertex.index();
      }
      for (const auto &segment : trace.segments) {
        std::cerr << " face=";
        for (const auto vertex : segment.sourceFace.vertices()) std::cerr << vertex.index() << ",";
        std::cerr << "b" << segment.branch.value();
      }
      std::cerr << "\\n";
    }
    if (!trace.terminalSingularity || trace.segments.empty()) continue;
    const FieldAlignedSingularityPort *start = nullptr;'''
assert s.count(old) == 1, s.count(old)
s = s.replace(old, new)
open(p, "w").write(s)
print("ok")
