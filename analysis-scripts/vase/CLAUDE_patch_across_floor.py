#!/usr/bin/env python3
# CLAUDE_patch_across_floor.py (scratch, round 17). Adds the across-floor trial behind CLAUDE_TRIAL_ACROSS_FLOOR=1 to the
# scratch balance (GlobalConformityBaseline.cpp). Exact-match anchors, each required to occur exactly once.
import sys
path = "/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_vase_region/src/src/geometry/GlobalConformityBaseline.cpp"
text = open(path).read()
anchor_fn = ('bool chain_balance_experiment_enabled() {\n'
             '  const char *value = std::getenv("CLAUDE_CHAIN_BALANCE");\n'
             '  return value != nullptr && std::string(value) == "1";\n'
             '}\n')
anchor_solve = '      const SideSolve solved = solve_side_balance(system);\n'
assert text.count(anchor_fn) == 1, "function anchor count %d" % text.count(anchor_fn)
assert text.count(anchor_solve) == 1, "solve anchor count %d" % text.count(anchor_solve)
new_fn = anchor_fn + (
    '\n'
    '// SCRATCH TRIAL (round 17, not a product rule): CLAUDE_TRIAL_ACROSS_FLOOR=1 enables the across-floor experiment.\n'
    'bool across_floor_trial_enabled() {\n'
    '  const char *value = std::getenv("CLAUDE_TRIAL_ACROSS_FLOOR");\n'
    '  return value != nullptr && std::string(value) == "1";\n'
    '}\n')
new_solve = (
    '      if (across_floor_trial_enabled()) {\n'
    '        // SCRATCH TRIAL (round 17). In a four-sided region whose one opposite pair has a single division on each side\n'
    '        // while the other pair has at least four on each side, each single-division side starts the solve at two\n'
    '        // divisions. Only the solve vector changes; the receipt keeps the field counts.\n'
    '        for (const std::size_t region : regions) {\n'
    '          if (!sides[region]) continue;\n'
    '          auto side_sum = [&](std::size_t side) {\n'
    '            EInt total(0);\n'
    '            for (const std::size_t span : (*sides[region])[side]) total += system.preferred[local.at(span)];\n'
    '            return total;\n'
    '          };\n'
    '          auto floor_short_pair = [&](std::size_t s0, std::size_t s1, std::size_t l0, std::size_t l1) {\n'
    '            if (side_sum(s0) != EInt(1) || side_sum(s1) != EInt(1)) return;\n'
    '            if (side_sum(l0) < EInt(4) || side_sum(l1) < EInt(4)) return;\n'
    '            for (const std::size_t side : {s0, s1}) {\n'
    '              for (const std::size_t span : (*sides[region])[side]) {\n'
    '                auto &value = system.preferred[local.at(span)];\n'
    '                if (value == EInt(1)) {\n'
    '                  value = EInt(2);\n'
    '                  if (region_trial::corner_report()) {\n'
    '                    std::fprintf(stderr, "CLAUDE_ACROSS_FLOOR region=%zu arc=%zu\\n", region,\n'
    '                                 problem.spans[span].id.network_arc().index());\n'
    '                  }\n'
    '                }\n'
    '              }\n'
    '            }\n'
    '          };\n'
    '          floor_short_pair(0U, 2U, 1U, 3U);\n'
    '          floor_short_pair(1U, 3U, 0U, 2U);\n'
    '        }\n'
    '      }\n' + anchor_solve)
text = text.replace(anchor_fn, new_fn, 1).replace(anchor_solve, new_solve, 1)
open(path, "w").write(text)
print("CLAUDE_PATCH_OK across_floor")
