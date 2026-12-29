import pathlib, shutil, sys
ROOT = pathlib.Path('/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_vase_region')
TRACING = ROOT / 'src/src/geometry/SurfaceCellTracing.cpp'
PIPE = ROOT / 'src/src/pipeline/RemeshPipeline.cpp'
BAK = ROOT / 'states/CLAUDE_r4_pre'
BAK.mkdir(parents=True, exist_ok=True)
for p in (TRACING, PIPE):
    if b'CLAUDE_R4' in p.read_bytes():
        sys.exit('ALREADY_PATCHED ' + str(p))
    shutil.copy2(p, BAK / p.name)

def once(text, old, new, label):
    n = text.count(old)
    if n != 1:
        sys.exit('ANCHOR_COUNT %d for %s' % (n, label))
    return text.replace(old, new)

HELPER_MODE = r'''// CLAUDE_R4 (scratch only; product unchanged when unset). "both" runs the thin-strip collapse and
// the short-connector join at the requested length; "join" skips the collapse and joins alone.
// Either value also turns on print-only state dumps (stderr lines CLAUDE_R4_*).
static const char *claude_r4_mode() { return std::getenv("CLAUDE_R4"); }
static bool claude_r4_join_only() {
  const char *mode = claude_r4_mode();
  return mode != nullptr && std::string_view(mode) == "join";
}

'''

ENUMERATOR = r'''// CLAUDE_R4 print-only: each thin-strip pattern of the candidate with the verdict that
// collapse_first_strip gives it (same tests in the same order; nothing is changed).
void claude_r4_enumerate_strips(const FieldAlignedCurveNetworkCandidate &candidate,
                                const TriMesh &sourceMesh, const double targetLength) {
  const auto find_trace = [&](const authority::TraceId id) {
    return std::find_if(candidate.candidateTraces.begin(),
                        candidate.candidateTraces.end(),
                        [&](const FieldAlignedCandidateTrace &trace) {
                          return trace.id == id;
                        });
  };
  for (const FieldAlignedCandidateTrace &striker : candidate.candidateTraces) {
    const auto stopA = strip_stop(sourceMesh, candidate, striker);
    if (!stopA.has_value() || stopA->stubLength >= targetLength) continue;
    const authority::SourceVertexId originA = striker.sourceVertex;
    std::vector<const FieldAlignedCandidateTrace *> partners;
    std::vector<StripStop> partnerStops;
    for (const FieldAlignedCandidateTrace &other : candidate.candidateTraces) {
      if (other.id == striker.id || other.sourceVertex != stopA->singularVertex) continue;
      const auto stopB = strip_stop(sourceMesh, candidate, other);
      if (!stopB.has_value() || stopB->singularVertex != originA ||
          stopB->stubLength >= targetLength) {
        continue;
      }
      partners.push_back(&other);
      partnerStops.push_back(*stopB);
    }
    const std::size_t strikerIndex = striker.id.index();
    std::fprintf(stderr,
                 "CLAUDE_R4_STRIP striker=%zu origin=%zu stopSingular=%zu stub=%.9g target=%.9g partners=%zu\n",
                 strikerIndex, originA.index(), stopA->singularVertex.index(),
                 stopA->stubLength, targetLength, partners.size());
    if (partners.empty()) {
      std::fprintf(stderr, "CLAUDE_R4_STRIP_VERDICT striker=%zu NO_PARTNER\n", strikerIndex);
      continue;
    }
    if (partners.size() > 1U) {
      std::fprintf(stderr, "CLAUDE_R4_STRIP_VERDICT striker=%zu PARTNER_AMBIGUOUS\n", strikerIndex);
      continue;
    }
    const FieldAlignedCandidateTrace &partner = *partners.front();
    const StripStop &stopB = partnerStops.front();
    const double separation =
        strip_separation(strip_side(sourceMesh, striker, stopA->singularVertex),
                         strip_side(sourceMesh, partner, stopB.singularVertex));
    if (!(separation < targetLength)) {
      std::fprintf(stderr,
                   "CLAUDE_R4_STRIP_VERDICT striker=%zu partner=%zu SEPARATION_FAR sep=%.9g\n",
                   strikerIndex, partner.id.index(), separation);
      continue;
    }
    const auto struckA = find_trace(stopA->struckTrace);
    const auto struckB = find_trace(stopB.struckTrace);
    const auto nodeA = strip_contact_node(candidate, striker.id);
    const auto nodeB = strip_contact_node(candidate, partner.id);
    const bool keepStriker = striker.id.index() < partner.id.index();
    const StripStop &keptStop = keepStriker ? *stopA : stopB;
    const auto singularNode = strip_singular_node(candidate, keptStop.singularVertex);
    const char *verdict = nullptr;
    if (originA == stopA->singularVertex) {
      verdict = "SINGULAR_MERGE";
    } else if (struckA == candidate.candidateTraces.end() ||
               struckB == candidate.candidateTraces.end()) {
      verdict = "STRUCK_MISSING";
    } else if (strip_trace_meets_mandatory(candidate, striker) ||
               strip_trace_meets_mandatory(candidate, partner) ||
               strip_trace_meets_mandatory(candidate, *struckA) ||
               strip_trace_meets_mandatory(candidate, *struckB)) {
      verdict = "MANDATORY_INVOLVED";
    } else if (!nodeA.has_value() || !nodeB.has_value() || *nodeA == *nodeB ||
               !strip_node_names_only(candidate, *nodeA, {striker.id, struckA->id}) ||
               !strip_node_names_only(candidate, *nodeB, {partner.id, struckB->id}) ||
               strip_node_is_mandatory(candidate, *nodeA) ||
               strip_node_is_mandatory(candidate, *nodeB)) {
      verdict = "SHARED_CONTACT_NODE";
    } else if (!singularNode.has_value()) {
      verdict = "SHARED_CONTACT_NODE_SINGULAR";
    } else {
      const authority::TraceId droppedId = keepStriker ? partner.id : striker.id;
      const authority::NetworkNodeId droppedContact = keepStriker ? *nodeB : *nodeA;
      bool struckDropped = std::any_of(
          candidate.candidateTraces.begin(), candidate.candidateTraces.end(),
          [&](const FieldAlignedCandidateTrace &trace) {
            return trace.terminalContact.has_value() &&
                   trace.terminalContact->struckTrace == droppedId;
          });
      for (const FieldAlignedNetworkEvent &event : candidate.events) {
        const bool namesDropped = std::any_of(
            event.incidences.begin(), event.incidences.end(),
            [&](const FieldAlignedNetworkEventIncidence &incidence) {
              return incidence.trace == droppedId;
            });
        if (!namesDropped || event.node == droppedContact ||
            (event.kind == FieldAlignedNetworkEventKind::SingularityPortOrigin &&
             event.node == *singularNode)) {
          continue;
        }
        struckDropped = true;
      }
      verdict = struckDropped ? "STRUCK_TRACE_DROPPED" : "APPLY";
    }
    std::fprintf(stderr, "CLAUDE_R4_STRIP_VERDICT striker=%zu partner=%zu sep=%.9g %s\n",
                 strikerIndex, partner.id.index(), separation, verdict);
  }
}

'''

COLLAPSE_LOOP_OLD = '''  while (applied) {
    if (const auto error =
            collapse_first_strip(collapsed, sourceMesh, targetLength, applied)) {
      return error;
    }
  }'''
COLLAPSE_LOOP_NEW = '''  while (applied) {
    if (claude_r4_mode() != nullptr) {
      claude_r4_enumerate_strips(collapsed, sourceMesh, targetLength);
    }
    if (const auto error =
            collapse_first_strip(collapsed, sourceMesh, targetLength, applied)) {
      if (claude_r4_mode() != nullptr) {
        std::fprintf(stderr, "CLAUDE_R4_COLLAPSE refused code=%s condition=%s\\n",
                     field_aligned_curve_network_error_code_name(error->code),
                     error->condition.has_value()
                         ? field_aligned_curve_network_error_condition_name(*error->condition)
                         : "none");
      }
      return error;
    }
    if (claude_r4_mode() != nullptr && applied) {
      std::fprintf(stderr, "CLAUDE_R4_COLLAPSE applied\\n");
    }
  }'''

JOIN_HELPERS = r'''// CLAUDE_R4 print-only: why a trace end is or is not a crossing stop. The tests follow
// crossing_stop in the same order and return the first one that fails.
static const char *claude_r4_stop_reason(const FieldAlignedCurveNetworkCandidate &candidate,
                                         const TriMesh &sourceMesh,
                                         const std::size_t traceIndex) {
  const FieldAlignedCandidateTrace &trace = candidate.candidateTraces[traceIndex];
  if (!trace.terminalContact.has_value() || trace.segments.empty()) return "no_face_contact";
  const FieldAlignedTerminalContact &contact = *trace.terminalContact;
  const authority::SourceFaceTopologyKey &face = contact.sourceFace;
  if (contact.struckTrace == trace.id || trace.segments.back().sourceFace != face) {
    return "self_or_face_mismatch";
  }
  const FieldExactRational zero = FieldExactRational::from_integer(0);
  for (const FieldExactRational &coordinate : contact.barycentric) {
    if (!(coordinate > zero)) return "on_edge_or_vertex";
  }
  for (const authority::SourceVertexId &corner : face.vertices()) {
    if (strip_vertex_is_mandatory(candidate, corner)) return "mandatory_corner";
    if (std::any_of(candidate.singularityPorts.begin(), candidate.singularityPorts.end(),
                    [&](const FieldAlignedSingularityPort &port) {
                      return port.sourceVertex == corner;
                    })) {
      return "singular_corner";
    }
  }
  const auto struck = std::find_if(
      candidate.candidateTraces.begin(), candidate.candidateTraces.end(),
      [&](const FieldAlignedCandidateTrace &other) { return other.id == contact.struckTrace; });
  if (struck == candidate.candidateTraces.end() ||
      contact.struckSegmentIndex >= struck->segments.size()) {
    return "struck_missing";
  }
  const FieldAlignedCandidateTraceSegment &chord = struck->segments[contact.struckSegmentIndex];
  if (chord.sourceFace != face) return "chord_other_face";
  std::optional<authority::FieldBoundaryPoint> exit = chord.edgeTransitEntry;
  if (!exit.has_value() && contact.struckSegmentIndex + 1U < struck->segments.size()) {
    exit = struck->segments[contact.struckSegmentIndex + 1U].entryPoint;
  }
  if (!exit.has_value()) return "chord_no_exit";
  const auto start = field_boundary_point_barycentric(face, chord.entryPoint);
  const auto end = field_boundary_point_barycentric(face, *exit);
  const auto entry = field_boundary_point_barycentric(face, trace.segments.back().entryPoint);
  if (!start.has_value() || !end.has_value() || !entry.has_value()) {
    return "boundary_point_not_in_face";
  }
  if (crossing_orientation(*start, *end, contact.barycentric) != zero) return "not_on_chord";
  if (crossing_orientation(*start, *end, *entry) == zero) return "entry_on_chord";
  if (!chord_parameter(*start, *end, contact.barycentric).has_value()) return "no_parameter";
  const auto node = strip_contact_node(candidate, trace.id);
  if (!node.has_value()) return "no_contact_node";
  if (!triangle_coincidence_terms(sourceMesh, face).has_value()) return "no_coincidence_terms";
  if (strip_node_is_mandatory(candidate, *node)) return "node_mandatory";
  if (std::any_of(candidate.singularityPorts.begin(), candidate.singularityPorts.end(),
                  [&](const FieldAlignedSingularityPort &port) { return port.node == *node; })) {
    return "node_singularity_port";
  }
  return "STOP";
}

// CLAUDE_R4 print-only: every trace end with its stop reason, every stop, and every pair of
// stops closer than the connector length in space, with the verdict the join gives the pair.
static void claude_r4_print_join_state(const FieldAlignedCurveNetworkCandidate &candidate,
                                       const TriMesh &sourceMesh,
                                       const std::vector<CrossingStop> &stops,
                                       const std::optional<double> connectorLength) {
  for (std::size_t index = 0U; index < candidate.candidateTraces.size(); ++index) {
    const FieldAlignedCandidateTrace &trace = candidate.candidateTraces[index];
    std::fprintf(stderr,
                 "CLAUDE_R4_END trace=%zu origin=%zu barrier=%d singular=%d limit=%d contact=%d reason=%s\n",
                 trace.id.index(), trace.sourceVertex.index(),
                 trace.terminalBarrier.has_value() ? 1 : 0,
                 trace.terminalSingularity.has_value() ? 1 : 0,
                 trace.terminalLimitCycle.has_value() ? 1 : 0,
                 trace.terminalContact.has_value() ? 1 : 0,
                 trace.terminalContact.has_value()
                     ? claude_r4_stop_reason(candidate, sourceMesh, index)
                     : "no_contact");
  }
  for (const CrossingStop &stop : stops) {
    const FieldAlignedCandidateTrace &trace = candidate.candidateTraces[stop.trace];
    const auto struck = std::find_if(
        candidate.candidateTraces.begin(), candidate.candidateTraces.end(),
        [&](const FieldAlignedCandidateTrace &other) { return other.id == stop.struck; });
    const long long struckOrigin =
        struck == candidate.candidateTraces.end()
            ? -1LL
            : static_cast<long long>(struck->sourceVertex.index());
    const Eigen::Vector3d p = strip_barycentric_position(sourceMesh, stop.face, stop.barycentric);
    std::fprintf(stderr,
                 "CLAUDE_R4_STOP trace=%zu origin=%zu struck=%zu struckOrigin=%lld side=%d segment=%zu face=",
                 trace.id.index(), trace.sourceVertex.index(), stop.struck.index(),
                 struckOrigin, stop.side, stop.segment);
    for (const authority::SourceVertexId &corner : stop.face.vertices()) {
      std::fprintf(stderr, "%zu,", corner.index());
    }
    std::fprintf(stderr, " pos=%.9g,%.9g,%.9g thr=%.9g\n", p.x(), p.y(), p.z(), stop.threshold);
  }
  if (!connectorLength.has_value()) return;
  const auto length = FieldExactRational::from_double_exact(*connectorLength);
  if (!length.has_value()) return;
  const FieldExactRational connectorSquared = *length * *length;
  for (std::size_t first = 0U; first < stops.size(); ++first) {
    for (std::size_t second = first + 1U; second < stops.size(); ++second) {
      const CrossingStop &a = stops[first];
      const CrossingStop &b = stops[second];
      const Eigen::Vector3d pa = strip_barycentric_position(sourceMesh, a.face, a.barycentric);
      const Eigen::Vector3d pb = strip_barycentric_position(sourceMesh, b.face, b.barycentric);
      const double distance = (pa - pb).norm();
      if (!(distance < *connectorLength)) continue;
      const bool sameFace = a.face == b.face;
      const bool sameChord = sameFace && a.struck == b.struck && a.segment == b.segment;
      const bool opposite = a.side != b.side;
      const bool between = sameChord && stop_between_on_chord(stops, a, b);
      std::optional<FieldExactRational> squared;
      if (sameFace) {
        squared = crossing_squared_distance(sourceMesh, a.face, a.barycentric, b.barycentric);
      }
      const bool coincident = squared.has_value() && crossing_stops_coincide(a, *squared);
      const bool shortConnector =
          squared.has_value() && !coincident && *squared < connectorSquared;
      const bool fold = crossing_stops_fold(candidate, a, b);
      const char *verdict =
          !sameFace ? "REFUSE_OTHER_FACE"
          : !sameChord ? "REFUSE_OTHER_CHORD"
          : !opposite ? "REFUSE_SAME_SIDE"
          : between ? "REFUSE_STOP_BETWEEN"
          : (!coincident && !shortConnector) ? "REFUSE_NOT_CLOSE_IN_FACE"
          : !fold ? "REFUSE_FOLD_GUARD"
          : coincident ? "JOIN_COINCIDENT"
          : "JOIN_SHORT";
      std::fprintf(stderr,
                   "CLAUDE_R4_PAIR traceA=%zu originA=%zu traceB=%zu originB=%zu dist3=%.9g inFace=%.9g verdict=%s\n",
                   candidate.candidateTraces[a.trace].id.index(),
                   candidate.candidateTraces[a.trace].sourceVertex.index(),
                   candidate.candidateTraces[b.trace].id.index(),
                   candidate.candidateTraces[b.trace].sourceVertex.index(), distance,
                   squared.has_value() ? std::sqrt(squared->nearest_binary64()) : -1.0,
                   verdict);
    }
  }
}

'''

JOIN_SIG_OLD = '''void field_aligned_join_crossing_stops(FieldAlignedCurveNetworkCandidate &candidate,
                                       const TriMesh &sourceMesh,
                                       const std::optional<double> connectorLength) {'''

PAIR_OLD = '    std::optional<std::pair<std::size_t, std::size_t>> pair;'
PAIR_NEW = '''    if (claude_r4_mode() != nullptr) {
      claude_r4_print_join_state(candidate, sourceMesh, stops, connectorLength);
    }
    std::optional<std::pair<std::size_t, std::size_t>> pair;'''

FOLD_OLD = '    fold_crossing_stops(candidate, stops[pair->first], stops[pair->second]);'
FOLD_NEW = '''    if (claude_r4_mode() != nullptr) {
      std::fprintf(stderr,
                   "CLAUDE_R4_FOLD kind=%s traceA=%zu originA=%zu traceB=%zu originB=%zu struck=%zu\\n",
                   connector.has_value() ? "short" : "coincident",
                   candidate.candidateTraces[stops[pair->first].trace].id.index(),
                   candidate.candidateTraces[stops[pair->first].trace].sourceVertex.index(),
                   candidate.candidateTraces[stops[pair->second].trace].id.index(),
                   candidate.candidateTraces[stops[pair->second].trace].sourceVertex.index(),
                   stops[pair->first].struck.index());
    }
    fold_crossing_stops(candidate, stops[pair->first], stops[pair->second]);'''

CANON_OLD = '''  if (stripCollapseLength.has_value()) {
    if (const auto error = field_aligned_collapse_thin_strips('''
CANON_NEW = '''  if (stripCollapseLength.has_value() && !claude_r4_join_only()) {
    if (const auto error = field_aligned_collapse_thin_strips('''

ANON_END_OLD = '} // namespace\n\nstd::optional<FieldAlignedCurveNetworkError> field_aligned_collapse_thin_strips('
ANON_END_NEW = ENUMERATOR + ANON_END_OLD

MODE_OLD = '// CLAUDE scratch switches (not product behaviour).'
MODE_NEW = HELPER_MODE + MODE_OLD

t = TRACING.read_text()
t = once(t, MODE_OLD, MODE_NEW, 'mode helper')
t = once(t, ANON_END_OLD, ANON_END_NEW, 'enumerator')
t = once(t, COLLAPSE_LOOP_OLD, COLLAPSE_LOOP_NEW, 'collapse loop')
t = once(t, CANON_OLD, CANON_NEW, 'canonical collapse gate')
t = once(t, JOIN_SIG_OLD, JOIN_HELPERS + JOIN_SIG_OLD, 'join helpers')
t = once(t, PAIR_OLD, PAIR_NEW, 'pair print')
t = once(t, FOLD_OLD, FOLD_NEW, 'fold print')
TRACING.write_text(t)

PIPE_OLD = '''componentProducts, prebuiltStage, origin, std::nullopt, false, &first);
  if (result.is_produced() || !first.closed || !first.infeasible) {'''
PIPE_NEW = '''componentProducts, prebuiltStage, origin, std::nullopt, false, &first);
  // CLAUDE_R4 (scratch only; unset = product path below). After a refused first layout, one
  // pass with both steps at the requested length, whatever the closed and infeasible tests say.
  // That pass is used when it produces with a positive balance; otherwise the first refusal stands.
  if (const char *r4Mode = std::getenv("CLAUDE_R4");
      r4Mode != nullptr && !result.is_produced()) {
    const double r4Length = derive_absolute_target_length(meshWhole.V, options);
    LayoutBalanceReceipt r4Balance;
    RemeshResult r4Pass = remesh_from_raw_cross_field_single_pass(
        meshWhole, rawCrossField, options, authoritativeCrossField,
        componentProducts, prebuiltStage, origin, r4Length, true, &r4Balance);
    std::fprintf(stderr,
                 "CLAUDE_R4_PASS mode=%s length=%.17g first_closed=%d first_infeasible=%d "
                 "pass_produced=%d pass_closed=%d pass_infeasible=%d pass_positive=%d\\n",
                 r4Mode, r4Length, first.closed ? 1 : 0, first.infeasible ? 1 : 0,
                 r4Pass.is_produced() ? 1 : 0, r4Balance.closed ? 1 : 0,
                 r4Balance.infeasible ? 1 : 0, r4Balance.positiveBalance ? 1 : 0);
    if (r4Pass.is_produced() && r4Balance.positiveBalance) return r4Pass;
    return result;
  }
  if (result.is_produced() || !first.closed || !first.infeasible) {'''
p = PIPE.read_text()
p = once(p, PIPE_OLD, PIPE_NEW, 'pipeline gate')
PIPE.write_text(p)
print('PATCH_OK')
