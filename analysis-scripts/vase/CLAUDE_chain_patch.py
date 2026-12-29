#!/usr/bin/env python3
"""CLAUDE_chain_patch.py (scratch only). Applies the chained-rim experiment edits to the combined copy with anchor
checks: every anchor must occur exactly once or nothing is written. Print-only lines are gated by existing switches."""
import sys
root = '/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_vase_region/src/src/'
def patch(path, edits):
    text = open(root + path).read()
    for old, new in edits:
        n = text.count(old)
        if n != 1:
            sys.exit(f'ANCHOR COUNT {n} in {path}: {old[:70]!r}')
        text = text.replace(old, new)
    return text
A = 'geometry/GlobalConformityBaseline.cpp'
B = 'pipeline/RemeshPipeline.cpp'
C = 'geometry/GlobalConformityBaselineValidator.cpp'
a = patch(A, [
 ('bool r2_corner_sides_enabled() {\n  const char *value = std::getenv("CLAUDE_BOUNDED_R2");\n  return value != nullptr && std::string(value) == "1";\n}\n',
  'bool r2_corner_sides_enabled() {\n  const char *value = std::getenv("CLAUDE_BOUNDED_R2");\n  return value != nullptr && std::string(value) == "1";\n}\n\n'
  '// Scratch chain experiment (CLAUDE_CHAIN_BALANCE=1): solve a chained group instead of declining it. Counts only.\n'
  'bool chain_balance_experiment_enabled() {\n  const char *value = std::getenv("CLAUDE_CHAIN_BALANCE");\n  return value != nullptr && std::string(value) == "1";\n}\n'),
 ('    if (problem.chained) {', '    if (problem.chained && !chain_balance_experiment_enabled()) {'),
 ('          receipt.outcome = global_conformity_baseline_detail::side_balance_outcome(solved.status);\n          break;\n      }\n    }\n    outcome.receipts.push_back(std::move(receipt));',
  '          receipt.outcome = global_conformity_baseline_detail::side_balance_outcome(solved.status);\n          break;\n      }\n    }\n'
  '    if (region_trial::corner_report()) {\n'
  '      std::fprintf(stderr, "PROBE_RECEIPT outcome=%d regions=%zu four_sided=%zu spans=%zu dev_before=%s dev_after=%s\\n",\n'
  '                   static_cast<int>(receipt.outcome), receipt.regions.size(), receipt.fourSidedRegions.size(),\n'
  '                   receipt.spans.size(), receipt.deviationBefore.to_string().c_str(),\n'
  '                   receipt.deviationAfter.to_string().c_str());\n'
  '      for (const std::size_t span : spans) {\n'
  '        std::fprintf(stderr, "PROBE_SPAN first=%zu pref=%s count=%s\\n", problem.spans[span].id.network_arc().index(),\n'
  '                     problem.preferred[span].to_string().c_str(), counts[span].to_string().c_str());\n'
  '      }\n    }\n    outcome.receipts.push_back(std::move(receipt));'),
 ('    input.chains.push_back(chain.arcs);',
  '    if (std::getenv("CLAUDE_CHAIN_RIM") != nullptr) {\n'
  '      std::fprintf(stderr, "CHAIN_ARCS n=%zu ids=", chain.arcs.size());\n'
  '      for (const auto &oriented : chain.arcs) std::fprintf(stderr, "%zu,", oriented.arc.index());\n'
  '      std::fprintf(stderr, "\\n");\n    }\n    input.chains.push_back(chain.arcs);'),
])
b = patch(B, [
 ('    if (options.surfaceCells.chainRimSchedules) {',
  '    if (options.surfaceCells.chainRimSchedules || std::getenv("CLAUDE_CHAIN_RIM") != nullptr) {'),
 ('      rimStops.erase(std::unique(rimStops.begin(), rimStops.end()),\n                     rimStops.end());\n',
  '      rimStops.erase(std::unique(rimStops.begin(), rimStops.end()),\n                     rimStops.end());\n'
  '      if (std::getenv("CLAUDE_CHAIN_RIM") != nullptr) {\n'
  '        std::fprintf(stderr, "CHAIN_STOPS count=%zu vertices=", rimStops.size());\n'
  '        for (const auto &vertex : rimStops) std::fprintf(stderr, "%zu,", vertex.index());\n'
  '        std::fprintf(stderr, "\\n");\n      }\n'),
])
c = patch(C, [
 ('#include <array>\n', '#include <array>\n#include <cstdlib>\n'),
 ('// The sides of one region, derived independently of the producer. A region whose',
  '// Scratch R2 (approved in scratch): corner sides on the validator\'s own path. Exactly four corners whose turnings\n'
  '// sum to four quarter turns; each side runs from one corner up to the next in walk order.\n'
  'std::optional<std::array<std::vector<std::size_t>, 4>> validator_corner_sides(\n'
  '    const std::vector<std::size_t> &walk, const std::vector<std::size_t> &walkOrdinals,\n'
  '    const BaselineRegionCorners *facts) {\n'
  '  const std::size_t length = walk.size();\n'
  '  if (facts == nullptr || facts->corners.size() != 4U) return std::nullopt;\n'
  '  std::vector<std::pair<std::size_t, int>> corners;\n  int turning = 0;\n'
  '  for (const BaselineRegionCorner &corner : facts->corners) {\n'
  '    const auto found = std::find(walkOrdinals.begin(), walkOrdinals.end(), corner.boundaryOrdinal);\n'
  '    if (found == walkOrdinals.end()) return std::nullopt;\n'
  '    corners.emplace_back(static_cast<std::size_t>(found - walkOrdinals.begin()), corner.quarterTurns);\n'
  '    turning += 2 - corner.quarterTurns;\n  }\n'
  '  if (turning != 4) return std::nullopt;\n  std::sort(corners.begin(), corners.end());\n'
  '  std::array<std::vector<std::size_t>, 4> sides;\n'
  '  for (std::size_t side = 0U; side < 4U; ++side) {\n'
  '    const std::size_t next = corners[(side + 1U) % 4U].first;\n'
  '    if (corners[side].first == next) return std::nullopt;\n'
  '    for (std::size_t step = corners[side].first; step != next; step = (step + 1U) % length) {\n'
  '      sides[side].push_back(walk[step]);\n    }\n  }\n  return sides;\n}\n\n'
  '// Scratch R2 switch, read on the validator\'s own path (same variable as the producer).\n'
  'bool validator_bounded_r2_enabled() {\n  const char *value = std::getenv("CLAUDE_BOUNDED_R2");\n'
  '  return value != nullptr && std::string(value) == "1";\n}\n\n'
  '// The sides of one region, derived independently of the producer. A region whose'),
 ('  if (runs.size() != 4U) return std::nullopt;\n  if (use[runs[0][0]] != use[runs[2][0]] || use[runs[1][0]] != use[runs[3][0]]) {\n    return std::nullopt;\n  }\n',
  '  if (runs.size() != 4U || use[runs[0][0]] != use[runs[2][0]] || use[runs[1][0]] != use[runs[3][0]]) {\n'
  '    // Scratch R2: a region whose trace sides share one use count has no four use runs.\n'
  '    if (validator_bounded_r2_enabled()) return validator_corner_sides(walk, walkOrdinals, facts);\n'
  '    return std::nullopt;\n  }\n'),
])
for path, text in ((A, a), (B, b), (C, c)):
    open(root + path, 'w').write(text)
print('patched:', A, B, C)
