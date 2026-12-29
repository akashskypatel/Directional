import pathlib, sys
ROOT = pathlib.Path('/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_vase_region')
TRACING = ROOT / 'src/src/geometry/SurfaceCellTracing.cpp'
t = TRACING.read_text()
if 'CLAUDE_R4_POLY' in t:
    sys.exit('ALREADY_PATCHED2')

def once(text, old, new, label):
    n = text.count(old)
    if n != 1:
        sys.exit('ANCHOR_COUNT %d for %s' % (n, label))
    return text.replace(old, new)

# 1. after the trace-end loop of the join state dump, print every trace polyline with positions.
END_TAIL_OLD = '''                 trace.terminalContact.has_value()
                     ? claude_r4_stop_reason(candidate, sourceMesh, index)
                     : "no_contact");
  }
'''
END_TAIL_NEW = END_TAIL_OLD + r'''  for (const FieldAlignedCandidateTrace &trace : candidate.candidateTraces) {
    std::fprintf(stderr, "CLAUDE_R4_POLY trace=%zu origin=%zu", trace.id.index(),
                 trace.sourceVertex.index());
    for (const FieldAlignedCandidateTraceSegment &segment : trace.segments) {
      const auto bary = field_boundary_point_barycentric(segment.sourceFace, segment.entryPoint);
      if (!bary.has_value()) {
        std::fprintf(stderr, " ?");
        continue;
      }
      const Eigen::Vector3d p = strip_barycentric_position(sourceMesh, segment.sourceFace, *bary);
      std::fprintf(stderr, " %.9g,%.9g,%.9g", p.x(), p.y(), p.z());
    }
    if (trace.terminalContact.has_value()) {
      const FieldAlignedTerminalContact &contact = *trace.terminalContact;
      const Eigen::Vector3d p =
          strip_barycentric_position(sourceMesh, contact.sourceFace, contact.barycentric);
      std::fprintf(stderr, " | contact %.9g,%.9g,%.9g struck=%zu", p.x(), p.y(), p.z(),
                   contact.struckTrace.index());
    }
    if (trace.terminalBarrier.has_value()) {
      std::fprintf(stderr, " | barrier=%zu-%zu", trace.terminalBarrier->first().index(),
                   trace.terminalBarrier->second().index());
    }
    if (trace.terminalSingularity.has_value()) std::fprintf(stderr, " | singularity");
    std::fprintf(stderr, "\n");
  }
'''
t = once(t, END_TAIL_OLD, END_TAIL_NEW, 'end tail')

# 2. env-gated early exit (diagnostic only): CLAUDE_R4_EXIT=N ends the process after the Nth join-state dump.
CALL_OLD = '''    if (claude_r4_mode() != nullptr) {
      claude_r4_print_join_state(candidate, sourceMesh, stops, connectorLength);
    }
'''
CALL_NEW = '''    if (claude_r4_mode() != nullptr) {
      claude_r4_print_join_state(candidate, sourceMesh, stops, connectorLength);
      static int claudeR4Dumps = 0;
      const char *exitAfter = std::getenv("CLAUDE_R4_EXIT");
      if (exitAfter != nullptr && ++claudeR4Dumps >= std::atoi(exitAfter)) {
        std::fflush(stderr);
        std::_Exit(0);
      }
    }
'''
t = once(t, CALL_OLD, CALL_NEW, 'join call')
TRACING.write_text(t)
print('PATCH2_OK')
