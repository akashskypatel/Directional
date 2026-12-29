#!/usr/bin/env python3
"""CLAUDE_patch_sqmap_probe.py (scratch only). Print-only probe of the exact square-map solve (CLAUDE_SQMAP_PROBE=1):
one line per solved region with free vertices, vertices, triangles and the work spent so far. Also silences the two
discarded-return warnings of the open-rim pipeline block (static_cast<void>). No behaviour change."""
ROOT = "/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_vase_region/src/src"
SQ = ROOT + "/geometry/RegionSquareMap.cpp"
PL = ROOT + "/pipeline/RemeshPipeline.cpp"

def patch(path, pairs):
    text = open(path).read()
    for old, new in pairs:
        n = text.count(old)
        assert n == 1, f"{path}: expected 1 match, found {n}: {old[:60]!r}"
        text = text.replace(old, new)
    open(path, "w").write(text)
    print("patched", path)

patch(SQ, [
("#include <array>\n#include <limits>\n",
 "#include <array>\n#include <cstdlib>\n#include <iostream>\n#include <limits>\n"),
("private:\n  std::size_t limit_ = 0U;\n  std::size_t used_ = 0U;\n};",
 "  std::size_t used() const { return used_; }  // SCRATCH PROBE\nprivate:\n  std::size_t limit_ = 0U;\n  std::size_t used_ = 0U;\n};"),
("  if (!work.spend(n * n)) return refused(Reason::WorkLimitExceeded, region);",
 "  if (std::getenv(\"CLAUDE_SQMAP_PROBE\") != nullptr) {  // SCRATCH PROBE\n"
 "    std::cerr << \"CLAUDE_SQMAP_SOLVE region=\" << region.index() << \" free=\" << n\n"
 "              << \" vertices=\" << vertexCount << \" triangles=\" << triangulation.triangles.size()\n"
 "              << \" used_before=\" << work.used() << \"\\n\";\n"
 "  }\n"
 "  if (!work.spend(n * n)) return refused(Reason::WorkLimitExceeded, region);"),
])
patch(PL, [
("        geometry::global_topology_is_chainable(*globalTopologyPlanProduct,\n                                               *fieldAlignedNetworkProduct, openRim);",
 "        static_cast<void>(geometry::global_topology_is_chainable(*globalTopologyPlanProduct,\n                                                                *fieldAlignedNetworkProduct, openRim));"),
("        geometry::global_topology_is_chainable(*globalTopologyPlanProduct,\n                                               *fieldAlignedNetworkProduct, openRimDomain);",
 "        static_cast<void>(geometry::global_topology_is_chainable(*globalTopologyPlanProduct,\n                                                                *fieldAlignedNetworkProduct, openRimDomain));"),
])
