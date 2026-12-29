# CLAUDE_patch_side_count.py (scratch, round 17): a span occurrence shared by two boundary arcs (a chain) counts once in a
# region corner side's count, as the square map's offset check does (it counts each incidence once). Non-chain
# regions have one incidence per arc, so their counts do not change.
import sys
path = sys.argv[1] + "/src/geometry/RegionCornerSides.cpp"
text = open(path).read()
old = """      EInt count(0);
      for (std::size_t offset = 0U; offset < run; ++offset) {
        count += schedule.sides[(first + offset) % sideCount].spanCount;
      }
"""
new = """      // SCRATCH (round 17): a chain's arcs share one span occurrence; count it once, as the square map does.
      EInt count(0);
      std::set<std::size_t> counted;
      for (std::size_t offset = 0U; offset < run; ++offset) {
        const auto &side = schedule.sides[(first + offset) % sideCount];
        if (!counted.insert(side.incidence.canonicalBoundaryOccurrenceOrdinal).second) continue;
        count += side.spanCount;
      }
"""
assert text.count(old) == 1, text.count(old)
text = text.replace(old, new)
if "#include <set>" not in text:
    first_include = text.index("#include")
    text = text[:first_include] + "#include <set>\n" + text[first_include:]
open(path, "w").write(text)
print("CLAUDE_SIDE_COUNT_PATCH_OK")
