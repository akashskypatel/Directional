# CLAUDE_patch_sqmap_detail.py (scratch, round 17 diagnosis): print every counted schedule side of the offset check and
# the offset and count at the mismatch (stderr only, under CLAUDE_SQMAP_TIME).
import sys
path = sys.argv[1] + "/src/geometry/RegionSquareMap.cpp"
text = open(path).read()
old_counted = "      if (!counted.insert(side.incidence.canonicalBoundaryOccurrenceOrdinal).second) continue;\n"
assert text.count(old_counted) == 1, text.count(old_counted)
new_counted = old_counted + (
    '      if (std::getenv("CLAUDE_SQMAP_TIME") != nullptr) {  // SCRATCH DETAIL\n'
    '        std::cerr << "CLAUDE_SQMAP_SIDE region=" << region.index() << " k=" << k << " t=" << t\n'
    '                  << " ordinal=" << side.incidence.canonicalBoundaryOccurrenceOrdinal\n'
    '                  << " span=" << side.span.index() << " spanCount=" << side.spanCount\n'
    '                  << " alongSpan=" << side.alongSpan << "\\n";\n'
    '      }\n')
text = text.replace(old_counted, new_counted)
old_site = '" k=" << k << "\\n", refused(Reason::BoundaryNotHomeomorphic, region));'
assert text.count(old_site) == 1, text.count(old_site)
text = text.replace(old_site, '" k=" << k << " offset=" << offset << " count=" << counts[k] << "\\n", refused(Reason::BoundaryNotHomeomorphic, region));')
open(path, "w").write(text)
print("CLAUDE_SQMAP_DETAIL_PATCH_OK")
