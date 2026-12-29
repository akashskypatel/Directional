import sys
S = "/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_inward_trial/"
H = S + "include/directional/geometry/SurfaceCellTracing.h"
C = S + "src/geometry/SurfaceCellTracing.cpp"

def rd(p): return open(p).read()
def wr(p, t): open(p, "w").write(t)

h = rd(H)
old = "  std::vector<authority::SourceFaceTopologyKey> faces;\n};"
assert h.count(old) == 1, h.count(old)
h = h.replace(old, "  std::vector<authority::SourceFaceTopologyKey> faces;\n  // Exact branch the reader assigns to each sharp edge of the sector, in each face on either side.\n  std::vector<std::pair<authority::SourceFaceTopologyKey, int>> sharpBranches;\n};")
wr(H, h)

t = rd(C)
# (1) sector records: faces plus sharp-edge branches
start = t.index("        if (withFaces != nullptr) {\n          TrialLaunchSector record{vertexId, gap, {}};")
end_marker = "          withFaces->push_back(std::move(record));\n        }\n"
end = t.index(end_marker, start) + len(end_marker)
new_block = '''        if (withFaces != nullptr) {
          const auto faceKeyOf = [&](const int f) {
            const std::array<authority::SourceVertexId, 3> corners{
                authority::SourceVertexId::from_index(faces(f, 0), vertexExtent).value(),
                authority::SourceVertexId::from_index(faces(f, 1), vertexExtent).value(),
                authority::SourceVertexId::from_index(faces(f, 2), vertexExtent).value()};
            const auto key = authority::SourceFaceTopologyKey::make(corners);
            return key ? std::optional<authority::SourceFaceTopologyKey>(key.value())
                       : std::nullopt;
          };
          TrialLaunchSector record{vertexId, gap, {}, {}};
          for (const int walkedFace : walked) {
            if (const auto key = faceKeyOf(walkedFace)) record.faces.push_back(*key);
          }
          for (const auto &boundary : {startEdge, fanEdge}) {
            for (const int edgeFace : edgeFaces.at(boundary)) {
              if (edgeFace < 0) continue;
              const auto edgeBranch = exact_boundary_edge_field_branch(
                  vertices, faces, faceAxisX, faceAxisY, edgeFace,
                  static_cast<int>(boundary.first().index()),
                  static_cast<int>(boundary.second().index()));
              const auto key = faceKeyOf(edgeFace);
              if (edgeBranch && key) record.sharpBranches.emplace_back(*key, *edgeBranch);
            }
          }
          withFaces->push_back(std::move(record));
        }
'''
t = t[:start] + new_block + t[end:]

# (2) launch selection: sharp-edge directions are named exactly; interior ones counted
s0 = t.index("// Scratch (CLAUDE_TRIAL_INWARD_LAUNCH): one launch per interior direction")
s1 = t.index("FieldAlignedCandidateResult canonical_field_aligned_candidate(\n")
SEL = '''// Scratch (CLAUDE_TRIAL_INWARD_LAUNCH): a sector with s >= 3 quarter turns launches its s - 1
// interior directions. A port is a sharp-edge direction when one of its rays lies in a face of
// the sector's sharp edge with exactly the branch the reader assigns to that edge there; every
// other port of the sector is interior. The count is asserted; a miss refuses, with every port
// printed under CLAUDE_TRIAL_CENSUS.
std::optional<FieldAlignedCurveNetworkError> trial_select_launch_slots(
    const authority::FieldTransportAtlas &fieldTransportAtlas,
    const std::vector<const authority::FieldSingularityFact *> &singularities,
    std::set<std::pair<authority::FieldSingularityId, int>> &selected) {
  using Condition = FieldAlignedCurveNetworkErrorCondition;
  const bool census = std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr;
  const auto &sectors = geometry::trial_launch_sectors();
  for (const authority::FieldSingularityFact *singularity : singularities) {
    if (singularity->portPolicy !=
        authority::FieldSingularityFact::PortPolicy::BarrierAbsorbed) {
      continue;
    }
    const auto refuse = [&](const Condition condition) {
      auto error = field_aligned_error(
          FieldAlignedCurveNetworkErrorCode::InvalidSingularityBinding,
          singularity->sourceVertex, std::nullopt, std::nullopt, singularity->id);
      error.condition = condition;
      return std::optional<FieldAlignedCurveNetworkError>(error);
    };
    std::vector<const geometry::TrialLaunchSector *> own;
    for (const geometry::TrialLaunchSector &sector : sectors) {
      if (sector.vertex == singularity->sourceVertex) own.push_back(&sector);
    }
    std::map<int, std::vector<authority::FieldSingularityRay>> ports;
    for (const auto &ray : fieldTransportAtlas.branch_topology().singularity_rays()) {
      if (ray.singularity == singularity->id) ports[ray.portSlot].push_back(ray);
    }
    // Each port (a transport class) lies in exactly one sector of its corner.
    std::vector<std::vector<int>> portsBySector(own.size());
    std::vector<std::vector<bool>> sharpBySector(own.size());
    for (const auto &[slot, rays] : ports) {
      std::optional<std::size_t> sectorIndex;
      for (std::size_t k = 0U; k < own.size(); ++k) {
        const bool inSector = std::any_of(rays.begin(), rays.end(), [&](const auto &ray) {
          return std::find(own[k]->faces.begin(), own[k]->faces.end(), ray.startFace) !=
                 own[k]->faces.end();
        });
        if (!inSector) continue;
        if (sectorIndex) return refuse(Condition::TrialLaunchFaceUnassigned);
        sectorIndex = k;
      }
      if (!sectorIndex) return refuse(Condition::TrialLaunchFaceUnassigned);
      const auto &sector = *own[*sectorIndex];
      const bool sharp = std::any_of(rays.begin(), rays.end(), [&](const auto &ray) {
        return std::any_of(sector.sharpBranches.begin(), sector.sharpBranches.end(),
                           [&](const auto &record) {
                             return record.first == ray.startFace &&
                                    record.second == static_cast<int>(ray.branch.value());
                           });
      });
      portsBySector[*sectorIndex].push_back(slot);
      sharpBySector[*sectorIndex].push_back(sharp);
    }
    for (std::size_t k = 0U; k < own.size(); ++k) {
      const geometry::TrialLaunchSector &sector = *own[k];
      if (census) {
        std::cerr << "CLAUDE_TRIAL_SECTOR_PORTS vertex=" << singularity->sourceVertex.index()
                  << " sector=" << k << " gap=" << (sector.gap ? *sector.gap : -1)
                  << " ports=" << portsBySector[k].size() << "\\n";
        for (std::size_t j = 0U; j < portsBySector[k].size(); ++j) {
          const auto &rays = ports[portsBySector[k][j]];
          std::cerr << "  slot=" << portsBySector[k][j] << " sharp=" << (sharpBySector[k][j] ? 1 : 0)
                    << " rays=" << rays.size() << " branch=" << static_cast<int>(rays.front().branch.value())
                    << " face=" << rays.front().startFace.vertices()[0].index() << ","
                    << rays.front().startFace.vertices()[1].index() << ","
                    << rays.front().startFace.vertices()[2].index() << "\\n";
        }
      }
      if (!sector.gap) return refuse(Condition::TrialLaunchSectorCountMismatch);
      if (*sector.gap < 3) continue;
      std::vector<int> interior;
      for (std::size_t j = 0U; j < portsBySector[k].size(); ++j) {
        if (!sharpBySector[k][j]) interior.push_back(portsBySector[k][j]);
      }
      if (static_cast<int>(interior.size()) != *sector.gap - 1) {
        if (census) {
          std::cerr << "CLAUDE_TRIAL_SELECT_MISMATCH vertex=" << singularity->sourceVertex.index()
                    << " sector=" << k << " gap=" << *sector.gap
                    << " interior=" << interior.size() << "\\n";
        }
        return refuse(Condition::TrialLaunchSectorCountMismatch);
      }
      for (const int slot : interior) selected.emplace(singularity->id, slot);
    }
  }
  return std::nullopt;
}

'''
t = t[:s0] + SEL + t[s1:]
wr(C, t)
print("patched exact sharp selection")
