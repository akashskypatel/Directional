import sys
S = "/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_inward_trial/"

def patch(path, old, new):
    with open(S + path) as f:
        text = f.read()
    n = text.count(old)
    if n != 1:
        sys.exit("ANCHOR COUNT %d in %s: %r" % (n, path, old[:80]))
    with open(S + path, "w") as f:
        f.write(text.replace(old, new))
    print("patched", path)

# (1) full network error object at the pipeline receive point
patch("src/pipeline/RemeshPipeline.cpp",
'''        std::cerr << "CLAUDE_TRIAL_NETWORK_ERROR code="
                  << geometry::field_aligned_curve_network_error_code_name(error.code)
                  << " condition="
                  << (error.condition.has_value()
                          ? geometry::field_aligned_curve_network_error_condition_name(*error.condition)
                          : "none")
                  << "\\n";
''',
'''        const auto vtx = [](const authority::SourceVertexId v) {
          return std::to_string(v.index());
        };
        const auto opt_vtx = [&](const std::optional<authority::SourceVertexId> &v) {
          return v ? vtx(*v) : std::string("none");
        };
        const auto opt_branch = [](const std::optional<authority::FieldBranch> &b) {
          return b ? std::to_string(b->value()) : std::string("none");
        };
        const std::string edgeText =
            error.sourceEdge ? vtx(error.sourceEdge->first()) + "-" +
                                   vtx(error.sourceEdge->second())
                             : std::string("none");
        const std::string faceText =
            error.sourceFace ? vtx(error.sourceFace->vertices()[0]) + "," +
                                   vtx(error.sourceFace->vertices()[1]) + "," +
                                   vtx(error.sourceFace->vertices()[2])
                             : std::string("none");
        std::cerr << "CLAUDE_TRIAL_NETWORK_ERROR code="
                  << geometry::field_aligned_curve_network_error_code_name(error.code)
                  << " condition="
                  << (error.condition.has_value()
                          ? geometry::field_aligned_curve_network_error_condition_name(*error.condition)
                          : "none")
                  << " sourceVertex=" << opt_vtx(error.sourceVertex)
                  << " sourceEdge=" << edgeText
                  << " sourceFace=" << faceText
                  << " singularity="
                  << (error.singularity ? std::to_string(error.singularity->index()) : std::string("none"))
                  << " branch=" << opt_branch(error.branch)
                  << " relatedBranch=" << opt_branch(error.relatedBranch)
                  << " seedVertex=" << opt_vtx(error.traceSeedVertex)
                  << " seedSingularity="
                  << (error.traceSeedSingularity ? std::to_string(error.traceSeedSingularity->index()) : std::string("none"))
                  << " traceSteps="
                  << (error.traceSteps ? std::to_string(*error.traceSteps) : std::string("none"))
                  << "\\n";
''')

# (2) condition 17: name the kept trace and the struck trace
patch("src/geometry/SurfaceCellTracing.cpp",
'''    if (deleted.count(trace.id) == 0U && trace.terminalContact &&
        deleted.count(trace.terminalContact->struckTrace) != 0U) {
      return rejection(Condition::CoTraceDeletionKeptTraceEndsOnDeletedTrace,''',
'''    if (deleted.count(trace.id) == 0U && trace.terminalContact &&
        deleted.count(trace.terminalContact->struckTrace) != 0U) {
      if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) {
        const auto struck = trace_for(trace.terminalContact->struckTrace);
        const auto claim = claimants.find(struck->port);
        std::cerr << "CLAUDE_TRIAL_CO17 kept=" << trace.id.index()
                  << " keptSource=" << trace.sourceVertex.index()
                  << " keptPort=" << trace.port.index()
                  << " keptSingularity=" << trace.singularity.index()
                  << " struck=" << struck->id.index()
                  << " struckSource=" << struck->sourceVertex.index()
                  << " struckPort=" << struck->port.index()
                  << " struckSingularity=" << struck->singularity.index()
                  << " struckClaimedBy="
                  << (claim == claimants.end() ? std::string("none")
                                               : std::to_string(claim->second.index()))
                  << "\\n";
      }
      return rejection(Condition::CoTraceDeletionKeptTraceEndsOnDeletedTrace,''')

# (3) barrier termination print: add the port and singularity of the trace
patch("src/geometry/SurfaceCellTracing.cpp",
'''              << " mandatoryEdges=" << candidate.mandatoryEdges.size() << "\\n";''',
'''              << " mandatoryEdges=" << candidate.mandatoryEdges.size()
              << " port=" << trace.port.index()
              << " singularity=" << trace.singularity.index() << "\\n";''')

# (4) one line per absorbed launch attachment
patch("src/geometry/SurfaceCellTracing.cpp",
'''      for (const auto &attachment :
           fieldTransportAtlas.branch_topology().singularity_port_attachments()) {
        if (attachment.singularity != singularity->id) continue;
        candidate.singularityPorts.emplace_back(''',
'''      for (const auto &attachment :
           fieldTransportAtlas.branch_topology().singularity_port_attachments()) {
        if (attachment.singularity != singularity->id) continue;
        if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) {
          std::cerr << "CLAUDE_TRIAL_LAUNCH singularity=" << singularity->id.index()
                    << " sourceVertex=" << singularity->sourceVertex.index()
                    << " localSlot=" << attachment.localSlot
                    << " branch=" << attachment.branch.value()
                    << " carrier=" << attachment.firstOutgoingCarrier.first().index()
                    << "-" << attachment.firstOutgoingCarrier.second().index()
                    << " nextPort=" << portIndex << "\\n";
        }
        candidate.singularityPorts.emplace_back(''')
