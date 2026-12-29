base = "/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_inward_trial/"
def rd(p): return open(base + p).read()
def wr(p, t): open(base + p, "w").write(t)
def rep(t, old, new):
    assert t.count(old) == 1, (t.count(old), old[:90])
    return t.replace(old, new)

# (a) header: carried branch per walked face
h = "include/directional/geometry/SurfaceCellTracing.h"
t = rd(h)
t = rep(t, """  std::vector<std::pair<authority::SourceFaceTopologyKey, int>> sharpBranches;
};""", """  std::vector<std::pair<authority::SourceFaceTopologyKey, int>> sharpBranches;
  // Scratch trial: the field branch carried through the sector walk in each face (reader frame).
  std::vector<std::pair<authority::SourceFaceTopologyKey, int>> carried;
};""")
wr(h, t)

# (b) derive: record carried branch per walked face
c = "src/geometry/SurfaceCellTracing.cpp"
t = rd(c)
t = rep(t, """    std::vector<int> walked;
    int corner = 0;""", """    std::vector<int> walked;
    std::vector<int> walkedCarried;
    int corner = 0;""")
t = rep(t, """    for (Eigen::Index step = 0; branch.has_value() && !ended; ++step) {
      walked.push_back(face);""", """    for (Eigen::Index step = 0; branch.has_value() && !ended; ++step) {
      walked.push_back(face);
      walkedCarried.push_back(*branch);""")
t = rep(t, """          for (const int walkedFace : walked) {
            if (const auto key = faceKeyOf(walkedFace)) record.faces.push_back(*key);
          }""", """          for (const int walkedFace : walked) {
            if (const auto key = faceKeyOf(walkedFace)) record.faces.push_back(*key);
          }
          for (std::size_t i = 0U; i < walked.size(); ++i) {
            if (const auto key = faceKeyOf(walked[i])) {
              record.carried.emplace_back(*key, walkedCarried[i]);
            }
          }""")

# (c) replace the selection function
start = t.index("std::optional<FieldAlignedCurveNetworkError> trial_select_launch_slots(")
end = t.index("FieldAlignedCandidateResult canonical_field_aligned_candidate(")
new_fn = r'''std::optional<FieldAlignedCurveNetworkError> trial_select_launch_slots(
    const authority::FieldTransportAtlas &fieldTransportAtlas,
    const std::vector<const authority::FieldSingularityFact *> &singularities,
    std::set<std::pair<authority::FieldSingularityId, int>> &selected) {
  using Condition = FieldAlignedCurveNetworkErrorCondition;
  const bool census = std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr;
  const auto &sectors = geometry::trial_launch_sectors();
  // Atlas label s of a face is raw direction (gauge + s) mod 4; the raw frame is the reader frame.
  const auto readerBranchOf = [](const authority::SourceFaceTopologyKey &face,
                                 const int atlasBranch) -> std::optional<int> {
    for (const auto &entry : authority::trial_face_raw_gauges()) {
      if (entry.face == face) return (atlasBranch + entry.rawGauge) % 4;
    }
    return std::nullopt;
  };
  struct PortItem {
    authority::SourceFaceTopologyKey face;
    int branch;
  };
  struct ClassifiedPort {
    int slot;
    std::size_t sector;
    int carried;
    bool sharp;
  };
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
    // Every port of the corner: a transport class (its rays) and an edge-supported straddle (attachment).
    std::map<int, std::vector<PortItem>> ports;
    for (const auto &ray : fieldTransportAtlas.branch_topology().singularity_rays()) {
      if (ray.singularity == singularity->id) {
        ports[ray.portSlot].push_back({ray.startFace, static_cast<int>(ray.branch.value())});
      }
    }
    for (const auto &attachment :
         fieldTransportAtlas.branch_topology().singularity_port_attachments()) {
      if (attachment.singularity == singularity->id) {
        ports[attachment.localSlot].push_back(
            {attachment.startFace, static_cast<int>(attachment.branch.value())});
      }
    }
    // Carried number of a port: its reader label minus the branch the sector walk carries in its face.
    std::vector<ClassifiedPort> classified;
    for (const auto &[slot, items] : ports) {
      std::optional<std::size_t> sectorIndex;
      std::optional<int> carriedNumber;
      bool sharpItem = false;
      for (const PortItem &item : items) {
        const auto reader = readerBranchOf(item.face, item.branch);
        if (!reader) return refuse(Condition::TrialLaunchFaceUnassigned);
        std::optional<std::size_t> itemSector;
        std::optional<int> itemCarried;
        for (std::size_t k = 0U; k < own.size(); ++k) {
          for (const auto &[carriedFace, carriedBranch] : own[k]->carried) {
            if (carriedFace != item.face || itemSector) continue;
            itemSector = k;
            itemCarried = (((*reader - carriedBranch) % 4) + 4) % 4;
          }
        }
        if (!itemSector) return refuse(Condition::TrialLaunchFaceUnassigned);
        if (sectorIndex && *sectorIndex != *itemSector) {
          return refuse(Condition::TrialLaunchFaceUnassigned);
        }
        if (carriedNumber && *carriedNumber != *itemCarried) {
          if (census) {
            std::cerr << "CLAUDE_TRIAL_CARRIED_CONFLICT vertex=" << singularity->sourceVertex.index()
                      << " slot=" << slot << " first=" << *carriedNumber
                      << " other=" << *itemCarried << "\n";
          }
          return refuse(Condition::TrialLaunchSectorCountMismatch);
        }
        sectorIndex = itemSector;
        carriedNumber = itemCarried;
        const auto &sector = *own[*itemSector];
        if (std::any_of(sector.sharpBranches.begin(), sector.sharpBranches.end(),
                        [&](const auto &record) {
                          return record.first == item.face && record.second == *reader;
                        })) {
          sharpItem = true;
        }
      }
      if (!sectorIndex || !carriedNumber) return refuse(Condition::TrialLaunchFaceUnassigned);
      classified.push_back({slot, *sectorIndex, *carriedNumber, sharpItem});
    }
    for (std::size_t k = 0U; k < own.size(); ++k) {
      const geometry::TrialLaunchSector &sector = *own[k];
      if (census) {
        std::cerr << "CLAUDE_TRIAL_SECTOR_PORTS vertex=" << singularity->sourceVertex.index()
                  << " sector=" << k << " gap=" << (sector.gap ? *sector.gap : -1) << "\n";
        for (const auto &port : classified) {
          if (port.sector != k) continue;
          std::cerr << "  slot=" << port.slot << " carried=" << port.carried
                    << " sharp=" << (port.sharp ? 1 : 0) << "\n";
        }
      }
      if (!sector.gap) return refuse(Condition::TrialLaunchSectorCountMismatch);
      if (*sector.gap < 3) continue;
      // Positive test: the sector's start boundary is carried 0, its end boundary carried gap.
      // Every other port must carry 1 .. gap-1, each exactly once.
      const int quarterTurns = *sector.gap;
      std::vector<int> interiorNumbers;
      std::vector<int> interiorSlots;
      bool outOfRange = false;
      for (const auto &port : classified) {
        if (port.sector != k) continue;
        if (port.carried == 0 || port.carried == quarterTurns) continue;
        if (port.carried < 1 || port.carried > quarterTurns - 1) outOfRange = true;
        interiorNumbers.push_back(port.carried);
        interiorSlots.push_back(port.slot);
      }
      std::sort(interiorNumbers.begin(), interiorNumbers.end());
      bool exact = !outOfRange && static_cast<int>(interiorNumbers.size()) == quarterTurns - 1;
      for (std::size_t i = 0U; exact && i < interiorNumbers.size(); ++i) {
        exact = interiorNumbers[i] == static_cast<int>(i) + 1;
      }
      if (!exact) {
        if (census) {
          std::cerr << "CLAUDE_TRIAL_SELECT_MISMATCH vertex=" << singularity->sourceVertex.index()
                    << " sector=" << k << " gap=" << quarterTurns << " interiorCarried=";
          for (const int number : interiorNumbers) std::cerr << number << ' ';
          std::cerr << "\n";
        }
        return refuse(Condition::TrialLaunchSectorCountMismatch);
      }
      for (const int slot : interiorSlots) selected.emplace(singularity->id, slot);
    }
  }
  return std::nullopt;
}

'''
t = t[:start] + new_fn + t[end:]
wr(c, t)
print("PATCH OK")
