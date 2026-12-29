C = "src/geometry/RegionCornerSides.cpp"
s = open(C).read()
old = "          if (found != index.traces.end()) print_trace_geometry(*found->second);\n"
assert s.count(old) == 1
new = old + r'''          if (found != index.traces.end()) {
            const auto &traceRef = *found->second;
            const bool portKnown = traceRef.port.index() != 0 || true;
            const auto portIt = index.ports.find(traceRef.port);
            std::cerr << "CLAUDE_TRIAL_PORT_CHECK node=" << node.index() << " vertex=" << vertex->second.index()
                      << " arcFirstNode=" << arc->firstNode.index() << " arcSecondNode=" << arc->secondNode.index()
                      << " atFirstNode=" << (arc->firstNode == node ? 1 : 0) << " firstSegment=" << arc->firstSegment
                      << " onePast=" << arc->onePastLastSegment << " traceSegments=" << traceRef.segments.size()
                      << " tracePort=" << traceRef.port.index() << " portInIndex=" << (portIt != index.ports.end() ? 1 : 0)
                      << " portNode=" << (portIt != index.ports.end() ? static_cast<long long>(portIt->second->node.index()) : -1LL)
                      << " terminalSingularity=" << (traceRef.terminalSingularity.has_value() ? 1 : 0)
                      << " arrivalPort=" << (traceRef.arrivalPort.has_value() ? 1 : 0) << " portKnown=" << (portKnown ? 1 : 0) << "\n";
          }
          if (node.index() == 78U || node.index() == 77U || node.index() == 79U) {
            const GlobalTopologyNodeRotation *nodeRotation = topology.find_rotation(node);
            if (nodeRotation != nullptr) {
              for (const GlobalTopologyOrientedArc &incidence : nodeRotation->counterClockwise) {
                const GlobalTopologyArc *incident = topology.find_arc(incidence.arc);
                if (incident == nullptr) continue;
                std::cerr << "CLAUDE_TRIAL_NODE_ARC node=" << node.index() << " vertex=" << vertex->second.index()
                          << " kind=" << static_cast<int>(incident->kind)
                          << " trace=" << (incident->trace ? static_cast<long long>(incident->trace->index()) : -1LL)
                          << " first=" << incident->firstNode.index() << " second=" << incident->secondNode.index()
                          << " firstSegment=" << incident->firstSegment << " onePast=" << incident->onePastLastSegment
                          << " endsHere=" << (incident->secondNode == node ? "second" : incident->firstNode == node ? "first" : "none")
                          << "\n";
              }
            }
          }
'''
s = s.replace(old, new)
open(C, "w").write(s)
print("arc census ok")
