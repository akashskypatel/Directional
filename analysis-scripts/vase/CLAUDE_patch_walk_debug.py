# CLAUDE_patch_walk_debug.py (scratch, round 17 task 2 diagnosis): print the walk entries and corner facts of a region without sides.
import sys
path = sys.argv[1] + "/src/geometry/GlobalConformityBaseline.cpp"
text = open(path).read()
old = """      if (!sides[region]) {
        std::fprintf(stderr, " sides=none\\n");
        continue;
      }
"""
new = """      if (!sides[region]) {
        std::fprintf(stderr, " sides=none\\n");
        // SCRATCH DEBUG (round 17): walk entries as arcFirst/use/boundaryOrdinal, and the corner facts of the region.
        std::fprintf(stderr, "WALK_DETAIL region=%zu", region);
        for (std::size_t k = 0U; k < walks[region].size(); ++k) {
          std::fprintf(stderr, " %zu/%zu/%zu", arcOfSpan[walks[region][k]], uses[walks[region][k]],
                       walkOrdinals[region][k]);
        }
        const auto debugFacts = cornersOf.find(problem.regions[region]);
        std::fprintf(stderr, " facts=%s", debugFacts == cornersOf.end() ? "none" : "present");
        if (debugFacts != cornersOf.end()) {
          for (const BaselineRegionCorner &corner : debugFacts->second->corners) {
            std::fprintf(stderr, " c%zu:%d", corner.boundaryOrdinal, corner.quarterTurns);
          }
        }
        std::fprintf(stderr, "\\n");
        continue;
      }
"""
assert text.count(old) == 1, text.count(old)
open(path, "w").write(text.replace(old, new))
print("CLAUDE_WALK_DEBUG_PATCH_OK")
