# CLAUDE_patch_corner_debug.py (scratch, round 17 diagnosis): print corner ordinal -> arc -> node and the corner stop count.
import sys
path = sys.argv[1] + "/src/geometry/GlobalConformityBaseline.cpp"
text = open(path).read()
old = """      const GlobalTopologyOrientedArc &side = region->boundary[corner.boundaryOrdinal];
      const GlobalTopologyArc *arc = topology.find_arc(side.arc);
      if (arc == nullptr) return std::nullopt;
      nodes.insert(side.orientation == authority::Orientation::Forward ? arc->firstNode : arc->secondNode);
"""
new = """      const GlobalTopologyOrientedArc &side = region->boundary[corner.boundaryOrdinal];
      const GlobalTopologyArc *arc = topology.find_arc(side.arc);
      if (arc == nullptr) return std::nullopt;
      nodes.insert(side.orientation == authority::Orientation::Forward ? arc->firstNode : arc->secondNode);
      if (std::getenv("CLAUDE_CHAIN_RIM") != nullptr) {  // SCRATCH DEBUG (round 17)
        std::fprintf(stderr, "CORNER_NODE region=%zu ordinal=%zu arc=%zu kind=%d node=%zu\\n", facts.region.index(),
                     corner.boundaryOrdinal, side.arc.index(), static_cast<int>(arc->kind),
                     (side.orientation == authority::Orientation::Forward ? arc->firstNode : arc->secondNode).index());
      }
"""
assert text.count(old) == 1, text.count(old)
text = text.replace(old, new)
old2 = """  chainStops.insert(cornerStops->begin(), cornerStops->end());
"""
new2 = """  chainStops.insert(cornerStops->begin(), cornerStops->end());
  if (std::getenv("CLAUDE_CHAIN_RIM") != nullptr) {  // SCRATCH DEBUG (round 17)
    std::fprintf(stderr, "CHAIN_CORNER_STOPS count=%zu stops=%zu\\n", cornerStops->size(), chainStops.size());
  }
"""
assert text.count(old2) == 1, text.count(old2)
open(path, "w").write(text.replace(old2, new2))
print("CLAUDE_CORNER_DEBUG_PATCH_OK")
