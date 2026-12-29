import pathlib, sys
P = pathlib.Path('/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_vase_region/src/src/geometry/SurfaceCellTracing.cpp')
t = P.read_text()
if 'CLAUDE_R4_PAIRLEN' in t:
    sys.exit('ALREADY_PATCHED5')
def once(text, old, new, label):
    n = text.count(old)
    if n != 1:
        sys.exit('ANCHOR_COUNT %d for %s' % (n, label))
    return text.replace(old, new)
t = once(t,
    '''                                       const std::optional<double> connectorLength) {
  std::optional<double> pairLength''' if False else
    '''static void claude_r4_print_join_state(const FieldAlignedCurveNetworkCandidate &candidate,
                                       const TriMesh &sourceMesh,
                                       const std::vector<CrossingStop> &stops,
                                       const std::optional<double> connectorLength) {
''',
    '''static void claude_r4_print_join_state(const FieldAlignedCurveNetworkCandidate &candidate,
                                       const TriMesh &sourceMesh,
                                       const std::vector<CrossingStop> &stops,
                                       const std::optional<double> connectorLength) {
  // CLAUDE_R4_PAIRLEN (diagnostic): the pair list of a pass without a connector length uses this length.
  std::optional<double> pairLength = connectorLength;
  if (!pairLength.has_value()) {
    if (const char *value = std::getenv("CLAUDE_R4_PAIRLEN")) pairLength = std::atof(value);
  }
''', 'print head')
t = once(t, '  if (!connectorLength.has_value()) return;\n  const auto length = FieldExactRational::from_double_exact(*connectorLength);\n  if (!length.has_value()) return;\n',
    '  if (!pairLength.has_value()) return;\n  const auto length = FieldExactRational::from_double_exact(*pairLength);\n  if (!length.has_value()) return;\n', 'pair length')
t = once(t, '      if (!(distance < *connectorLength)) continue;\n', '      if (!(distance < *pairLength)) continue;\n', 'distance test')
P.write_text(t)
print('PATCH5_OK')
