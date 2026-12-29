# CLAUDE_patch_cut_singletons.py (scratch, round 17 task 2): singleton raw partitions are not joined and need no arc geometry.
import sys
path = sys.argv[1] + "/src/geometry/GlobalConformityBaseline.cpp"
text = open(path).read()
old = """  std::vector<global_conformity_baseline_detail::BaselineMandatoryChain> cut;
  for (const auto &chain : raw) {
    std::vector<OptionIvArc> geometry;
"""
new = """  std::vector<global_conformity_baseline_detail::BaselineMandatoryChain> cut;
  for (const auto &chain : raw) {
    if (chain.arcs.size() < 2U) {  // a single arc is never joined, so it needs no geometry (trace arcs may have face ends)
      cut.push_back(chain);
      continue;
    }
    std::vector<OptionIvArc> geometry;
"""
assert text.count(old) == 1, text.count(old)
open(path, "w").write(text.replace(old, new))
print("CLAUDE_CUT_SINGLETON_PATCH_OK")
