# CLAUDE_patch_sqmap_site.py (scratch, round 17 diagnosis): tag each boundary-not-homeomorphic return in
# map_region_to_unit_square with its source line (stderr only), and print k at the offset check.
import sys
path = sys.argv[1] + "/src/geometry/RegionSquareMap.cpp"
text = open(path).read()
head = "RegionSquareMapResult map_region_to_unit_square("
s = text.index(head)
e = text.find("\nRegionSquareMapResult ", s + len(head))
e = len(text) if e < 0 else e
body = text[s:e]
off_old = "if (offset != counts[k]) return refused(Reason::BoundaryNotHomeomorphic, region);"
assert body.count(off_old) == 1, body.count(off_old)
body = body.replace(off_old, "if (offset != counts[k]) return @@OFFSET@@;")
pat = "refused(Reason::BoundaryNotHomeomorphic, region)"
n = body.count(pat)
body = body.replace(pat, '(std::cerr << "CLAUDE_SQMAP_SITE line=" << __LINE__ << "\\n", ' + pat + ')')
body = body.replace("@@OFFSET@@", '(std::cerr << "CLAUDE_SQMAP_SITE line=" << __LINE__ << " k=" << k << "\\n", ' + pat + ')')
open(path, "w").write(text[:s] + body + text[e:])
print("CLAUDE_SQMAP_SITE_PATCH_OK wrapped=%d" % n)
