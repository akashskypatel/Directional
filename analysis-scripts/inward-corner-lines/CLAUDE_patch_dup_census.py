import sys
p = "src/geometry/RegionFillFragments.cpp"
s = open(p).read()
old = '''        if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) {
          std::cerr << "CLAUDE_TRIAL_FACE_SEG ordered="'''
new = '''        if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) {
          const auto describe = [](const Point &point) -> std::string {
            if (const auto *vertex = std::get_if<authority::SourceVertexId>(&point)) {
              return "V" + std::to_string(vertex->index());
            }
            if (const auto *edgePoint = std::get_if<authority::ExactSourceEdgePoint>(&point)) {
              return "E" + std::to_string(edgePoint->edge.first().index()) + "-" +
                     std::to_string(edgePoint->edge.second().index());
            }
            return "F";
          };
          std::cerr << "CLAUDE_TRIAL_FACE_DUP_SEG face=";
          for (const auto &vertex : face.vertices) std::cerr << vertex.index() << ",";
          std::cerr << " from=" << describe(points[ordered[k - 1U].second].key)
                    << " to=" << describe(points[ordered[k].second].key);
          const auto lo = std::min(ordered[k - 1U].second, ordered[k].second);
          const auto hi = std::max(ordered[k - 1U].second, ordered[k].second);
          for (const auto &existing : edges) {
            if (std::minmax(existing.first, existing.second) != std::make_pair(lo, hi)) continue;
            std::cerr << " existingArc=";
            if (existing.arc) std::cerr << static_cast<long long>(existing.arc->index());
            else std::cerr << "none";
            std::cerr << " existingPoints=" << describe(points[existing.first].key) << "-"
                      << describe(points[existing.second].key)
                      << " existingSegDart=" << (existing.segmentDart ? 1 : 0);
          }
          std::cerr << "\\n";
          std::cerr << "CLAUDE_TRIAL_FACE_SEG ordered="'''
assert s.count(old) == 1, s.count(old)
s = s.replace(old, new)
s = s.replace("#include <set>\n", "#include <set>\n#include <string>\n", 1)
open(p, "w").write(s)
print("ok")
