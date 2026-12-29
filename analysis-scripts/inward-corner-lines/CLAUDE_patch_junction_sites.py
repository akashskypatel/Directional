import sys
path = sys.argv[1]
src = open(path).read()
start = src.index("junction_sector_gap(const CornerIndex &index")
end = src.index("// The corners of one walk and the turning", start)
body = src[start:end]
def pr(site):
    return ('if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) std::cerr << "CLAUDE_TRIAL_RAILNODE site=%s node=" << node.index() << "\\n";\n' % site)
reps = [
 ("  if (vertex == index.rails->vertexOfNode.end()) return Reason::RailNodeIncidences;\n",
  "  if (vertex == index.rails->vertexOfNode.end()) {\n    " + pr("junctionNoVertex").rstrip() + "\n    return Reason::RailNodeIncidences;\n  }\n"),
 ("  if (rotation == nullptr) return Reason::RailNodeIncidences;\n",
  "  if (rotation == nullptr) {\n    " + pr("junctionNoRotation").rstrip() + "\n    return Reason::RailNodeIncidences;\n  }\n"),
 ("    if (arc == nullptr || arc->kind != GlobalTopologyArcKind::Mandatory) {\n      return Reason::RailNodeIncidences;",
  "    if (arc == nullptr || arc->kind != GlobalTopologyArcKind::Mandatory) {\n      " + pr("junctionMixedArc").rstrip() + "\n      return Reason::RailNodeIncidences;"),
 ("      !in.mandatoryEdge || !out.mandatoryEdge) {\n    return Reason::RailNodeIncidences;",
  "      !in.mandatoryEdge || !out.mandatoryEdge) {\n    " + pr("junctionInOut").rstrip() + "\n    return Reason::RailNodeIncidences;"),
 ("      outEdge->second == outEdge->second) {", "XX"),
]
for old, new in reps[:4]:
    n = body.count(old)
    assert n == 1, (old[:60], n)
    body = body.replace(old, new)
old = "      outEdge == index.rails->sourceEdgeOfEdge.end()) {\n    return Reason::RailNodeIncidences;"
assert body.count(old) == 1, body.count(old)
body = body.replace(old, "      outEdge == index.rails->sourceEdgeOfEdge.end()) {\n    " + pr("junctionNoSourceEdge").rstrip() + "\n    return Reason::RailNodeIncidences;")
src = src[:start] + body + src[end:]
open(path, "w").write(src)
print("patched junction sites")
