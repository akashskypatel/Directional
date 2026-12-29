import re
H = "include/directional/geometry/SurfaceCellTracing.h"
C = "src/geometry/SurfaceCellTracing.cpp"
R = "src/geometry/RegionCornerSides.cpp"
h = open(H).read()
m = re.search(r'trial_number_in_sector\(\s*std::size_t vertex, const authority::SourceFaceTopologyKey &face,\s*(?:const )?int atlasBranch\)', h)
assert m, "header decl"
h = h[:m.start()] + m.group(0)[:-1] + ", std::string *reason = nullptr)" + h[m.end():]
open(H, "w").write(h)

c = open(C).read()
start = c.index("std::optional<TrialLaunchNumber> trial_number_in_sector(")
end = c.index("namespace {\nstd::vector<TrialLaunchSector> &trial_launch_sector_storage()")
new = '''std::optional<TrialLaunchNumber> trial_number_in_sector(
    std::size_t vertex, const authority::SourceFaceTopologyKey &face, const int atlasBranch,
    std::string *reason) {
  const auto fail = [&](const char *why) {
    if (reason != nullptr) *reason = why;
    return std::optional<TrialLaunchNumber>{};
  };
  std::optional<int> readerBranch;
  for (const auto &entry : authority::trial_face_raw_gauges()) {
    if (entry.face == face) readerBranch = (atlasBranch + entry.rawGauge) % 4;
  }
  if (!readerBranch) return fail("face-has-no-gauge");
  bool sectorAtVertex = false;
  for (const geometry::TrialLaunchSector &sector : geometry::trial_launch_sectors()) {
    if (sector.vertex.index() != vertex || !sector.gap) continue;
    sectorAtVertex = true;
    for (const auto &[carriedFace, carriedBranch] : sector.carried) {
      if (carriedFace != face) continue;
      const int quarterTurns = *sector.gap;
      const int raw = ((*readerBranch - carriedBranch) % 4 + 4) % 4;
      const int turn = ((2 - quarterTurns) % 4 + 4) % 4;
      const int fromEnd = ((raw - turn) % 4 + 4) % 4;
      if (fromEnd < 1 || fromEnd > quarterTurns - 1) return fail("number-not-interior-to-sector");
      return TrialLaunchNumber{sector.fromEdge, sector.toEdge, fromEnd};
    }
  }
  return fail(sectorAtVertex ? "face-not-carried-by-sector-at-vertex" : "no-sector-with-gap-at-vertex");
}

'''
c = c[:start] + new + c[end:]
open(C, "w").write(c)

r = open(R).read()
old_sig = '''std::optional<TrialLaunchNumber> arrival_line_number(const CornerIndex &index,
                                                     const GlobalTopologyArc &arc,
                                                     const authority::NetworkNodeId node) {
  if (!index.rails || !arc.trace || arc.secondNode != node) return std::nullopt;
  const auto vertex = index.rails->vertexOfNode.find(node);
  const auto trace = index.traces.find(*arc.trace);
  if (vertex == index.rails->vertexOfNode.end() || trace == index.traces.end()) return std::nullopt;
  const auto &segments = trace->second->segments;
  if (segments.empty() || arc.onePastLastSegment != segments.size()) return std::nullopt;
  const auto &last = segments.back();
  return geometry::trial_number_in_sector(vertex->second.index(), last.sourceFace,
                                          (static_cast<int>(last.branch.value()) + 2) % 4);
}'''
new_sig = '''std::optional<TrialLaunchNumber> arrival_line_number(const CornerIndex &index,
                                                     const GlobalTopologyArc &arc,
                                                     const authority::NetworkNodeId node,
                                                     std::string *why) {
  const auto fail = [&](const char *reason) {
    if (why != nullptr) *why = reason;
    return std::optional<TrialLaunchNumber>{};
  };
  if (!index.rails || !arc.trace) return fail("no-rails-or-trace");
  if (arc.secondNode != node) return fail("line-does-not-end-at-node");
  const auto vertex = index.rails->vertexOfNode.find(node);
  const auto trace = index.traces.find(*arc.trace);
  if (vertex == index.rails->vertexOfNode.end() || trace == index.traces.end()) return fail("no-vertex-or-trace");
  const auto &segments = trace->second->segments;
  if (segments.empty() || arc.onePastLastSegment != segments.size()) return fail("segments-do-not-cover-arc");
  const auto &last = segments.back();
  return geometry::trial_number_in_sector(vertex->second.index(), last.sourceFace,
                                          (static_cast<int>(last.branch.value()) + 2) % 4, why);
}'''
assert r.count(old_sig) == 1, "sig"
r = r.replace(old_sig, new_sig)
old_call = "      if (!entry.number) entry.number = arrival_line_number(index, *arc, node);\n"
assert r.count(old_call) == 1, "call"
r = r.replace(old_call, "      std::string why;\n      if (!entry.number) entry.number = arrival_line_number(index, *arc, node, &why);\n")
old_print = '''                    << " portLaunch=" << (port != nullptr && port->trialLaunch.has_value() ? 1 : 0) << "\\n";
        }'''
assert r.count(old_print) == 1, "print"
new_print = '''                    << " portLaunch=" << (port != nullptr && port->trialLaunch.has_value() ? 1 : 0)
                    << " reason=" << why;
          if (found != index.traces.end() && !found->second->segments.empty()) {
            const auto &lastSegment = found->second->segments.back();
            std::cerr << " lastFace=";
            for (const auto faceVertex : lastSegment.sourceFace.vertices()) std::cerr << faceVertex.index() << ",";
            std::cerr << " lastBranch=" << static_cast<int>(lastSegment.branch.value());
          }
          std::cerr << "\\n";
          for (const geometry::TrialLaunchSector &sector : geometry::trial_launch_sectors()) {
            if (sector.vertex.index() != vertex->second.index()) continue;
            std::cerr << "CLAUDE_TRIAL_MIXED_MISSING_SECTOR node=" << node.index() << " gap="
                      << (sector.gap ? *sector.gap : -1) << " from=" << sector.fromEdge.first << "-"
                      << sector.fromEdge.second << " to=" << sector.toEdge.first << "-" << sector.toEdge.second
                      << " faces=";
            for (const auto &sectorFace : sector.faces) {
              for (const auto faceVertex : sectorFace.vertices()) std::cerr << faceVertex.index() << ",";
              std::cerr << ";";
            }
            std::cerr << " carried=";
            for (const auto &[carriedFace, carriedBranch] : sector.carried) {
              for (const auto faceVertex : carriedFace.vertices()) std::cerr << faceVertex.index() << ",";
              std::cerr << "b" << carriedBranch << ";";
            }
            std::cerr << "\\n";
          }
        }'''
r = r.replace(old_print, new_print)
r = r.replace("#include <optional>\n#include <set>\n", "#include <optional>\n#include <set>\n#include <string>\n", 1)
open(R, "w").write(r)
print("reason patch ok")
