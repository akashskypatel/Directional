# CLAUDE_patch_single_print.py (scratch only, round 17 task 2): print mandatory singleton spans so rim divisions can be summed.
import sys
path = sys.argv[1] + "/src/geometry/GlobalConformityBaseline.cpp"
text = open(path).read()
old = """    if (chain.arcs.size() == 1U) {
      input.spans.push_back(
          {span, topology.find_arc(chain.arcs.front().arc)->sourcePath});
      continue;
    }
"""
new = """    if (chain.arcs.size() == 1U) {
      if (std::getenv("CLAUDE_CHAIN_RIM") != nullptr &&
          topology.find_arc(chain.arcs.front().arc)->kind == GlobalTopologyArcKind::Mandatory) {
        std::fprintf(stderr, "CHAIN_SINGLE first=%zu\\n", chain.arcs.front().arc.index());
      }
      input.spans.push_back(
          {span, topology.find_arc(chain.arcs.front().arc)->sourcePath});
      continue;
    }
"""
assert text.count(old) == 1, text.count(old)
open(path, "w").write(text.replace(old, new))
print("CLAUDE_SINGLE_PRINT_OK")
