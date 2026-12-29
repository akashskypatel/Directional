import sys
S = "/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_inward_trial/"

def patch(path, old, new):
    p = S + path
    t = open(p).read()
    n = t.count(old)
    if n != 1:
        sys.exit("ANCHOR COUNT %d in %s: %r" % (n, path, old[:100]))
    open(p, "w").write(t.replace(old, new))
    print("ok", path, old.strip().splitlines()[0][:60])

H = "include/directional/geometry/SurfaceCellTracing.h"
patch(H, "derive_boundary_field_sector_quarter_turns(\n    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,\n    const Eigen::MatrixXd &faceAxisX, const Eigen::MatrixXd &faceAxisY,\n    const authority::FieldTransportAtlas *fieldTransportAtlas = nullptr,\n    const std::set<authority::SourceEdgeTopologyKey> &hardFeatureEdges = {});",
"derive_boundary_field_sector_quarter_turns(\n    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,\n    const Eigen::MatrixXd &faceAxisX, const Eigen::MatrixXd &faceAxisY,\n    const authority::FieldTransportAtlas *fieldTransportAtlas = nullptr,\n    const std::set<authority::SourceEdgeTopologyKey> &hardFeatureEdges = {},\n    std::vector<TrialLaunchSector> *withFaces = nullptr);")

C = "src/geometry/SurfaceCellTracing.cpp"
patch(C, '    return "CoTraceDeletionKeptTraceEndsOnDeletedTrace";\n',
'''    return "CoTraceDeletionKeptTraceEndsOnDeletedTrace";
  case FieldAlignedCurveNetworkErrorCondition::TrialLaunchSectorCountMismatch:
    return "TrialLaunchSectorCountMismatch";
  case FieldAlignedCurveNetworkErrorCondition::TrialLaunchFaceUnassigned:
    return "TrialLaunchFaceUnassigned";
''')
patch(C, "SurfaceCellTracingOverlay make_surface_cell_tracing_overlay(",
'''namespace {
std::vector<TrialLaunchSector> &trial_launch_sector_storage() {
  static std::vector<TrialLaunchSector> storage;
  return storage;
}
} // namespace

void set_trial_launch_sectors(std::vector<TrialLaunchSector> sectors) {
  trial_launch_sector_storage() = std::move(sectors);
}

const std::vector<TrialLaunchSector> &trial_launch_sectors() {
  return trial_launch_sector_storage();
}

SurfaceCellTracingOverlay make_surface_cell_tracing_overlay(''')
patch(C, "    const std::set<authority::SourceEdgeTopologyKey> &hardFeatureEdges) {\n  using namespace surface_cell_tracing_detail;\n  using Sector = ",
"    const std::set<authority::SourceEdgeTopologyKey> &hardFeatureEdges,\n    std::vector<TrialLaunchSector> *withFaces) {\n  using namespace surface_cell_tracing_detail;\n  using Sector = ")
patch(C, "  std::vector<Sector> sectors;\n  for (const auto &[startEdge, sideFace] : sides) {\n    int face = sideFace;\n",
"  std::vector<Sector> sectors;\n  for (const auto &[startEdge, sideFace] : sides) {\n    int face = sideFace;\n    std::vector<int> walked;\n")
patch(C, "    for (Eigen::Index step = 0; branch.has_value() && !ended; ++step) {\n",
"    for (Eigen::Index step = 0; branch.has_value() && !ended; ++step) {\n      walked.push_back(face);\n")
patch(C, "        sectors.emplace_back(vertexId, fanEdge, startEdge, gap);\n        ended = true;\n",
'''        sectors.emplace_back(vertexId, fanEdge, startEdge, gap);
        if (withFaces != nullptr) {
          TrialLaunchSector record{vertexId, gap, {}};
          for (const int walkedFace : walked) {
            std::array<authority::SourceVertexId, 3> corners{};
            for (int k = 0; k < 3; ++k) {
              corners[k] = authority::SourceVertexId::from_index(
                  faces(walkedFace, k), vertexExtent).value();
            }
            const auto key = authority::SourceFaceTopologyKey::make(corners);
            if (key) record.faces.push_back(key.value());
          }
          withFaces->push_back(std::move(record));
        }
        ended = true;
''')

SEL = '''// Scratch (CLAUDE_TRIAL_INWARD_LAUNCH): one launch per interior direction of each sector with
// three or more quarter turns. A direction on a mesh edge at its corner is named by that edge,
// whichever face reports it; any other direction is named by its port. Of duplicates the
// lowest canonical face is kept. Exact comparison only.
std::optional<FieldAlignedCurveNetworkError> trial_select_launch_slots(
    const authority::FieldTransportAtlas &fieldTransportAtlas,
    const std::vector<const authority::FieldSingularityFact *> &singularities,
    std::set<std::pair<authority::FieldSingularityId, int>> &selected) {
  using Condition = FieldAlignedCurveNetworkErrorCondition;
  struct Port {
    int slot = 0;
    authority::SourceFaceTopologyKey face;
    std::optional<authority::SourceEdgeTopologyKey> edge;
  };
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
    std::map<int, Port> ports;
    for (const auto &ray : fieldTransportAtlas.branch_topology().singularity_rays()) {
      if (ray.singularity != singularity->id) continue;
      auto found = ports.find(ray.portSlot);
      if (found == ports.end()) {
        Port port;
        port.slot = ray.portSlot;
        port.face = ray.startFace;
        found = ports.emplace(ray.portSlot, port).first;
      }
      if (ray.startFace < found->second.face) found->second.face = ray.startFace;
      if (ray.alongRadialEdge && !found->second.edge) found->second.edge = ray.alongRadialEdge;
    }
    // Identity: (sector, edge) when on a mesh edge, else (sector, port). Lowest face wins.
    using Identity = std::tuple<std::size_t, int, std::size_t, std::size_t>;
    std::map<Identity, Port> identities;
    for (const auto &[slot, port] : ports) {
      (void)slot;
      std::optional<std::size_t> sectorIndex;
      for (std::size_t k = 0U; k < own.size(); ++k) {
        if (std::find(own[k]->faces.begin(), own[k]->faces.end(), port.face) !=
            own[k]->faces.end()) {
          if (sectorIndex) return refuse(Condition::TrialLaunchFaceUnassigned);
          sectorIndex = k;
        }
      }
      if (!sectorIndex) return refuse(Condition::TrialLaunchFaceUnassigned);
      const Identity identity =
          port.edge ? Identity{*sectorIndex, 0, port.edge->first().index(),
                               port.edge->second().index()}
                    : Identity{*sectorIndex, 1, static_cast<std::size_t>(port.slot), 0U};
      const auto existing = identities.find(identity);
      if (existing == identities.end() || port.face < existing->second.face) {
        identities[identity] = port;
      }
    }
    for (std::size_t k = 0U; k < own.size(); ++k) {
      const geometry::TrialLaunchSector &sector = *own[k];
      if (!sector.gap) return refuse(Condition::TrialLaunchSectorCountMismatch);
      if (*sector.gap < 3) continue;
      std::vector<int> representatives;
      for (const auto &[identity, port] : identities) {
        if (std::get<0>(identity) == k) representatives.push_back(port.slot);
      }
      if (static_cast<int>(representatives.size()) != *sector.gap - 1) {
        return refuse(Condition::TrialLaunchSectorCountMismatch);
      }
      for (const int slot : representatives) selected.emplace(singularity->id, slot);
    }
  }
  return std::nullopt;
}

'''
patch(C, "FieldAlignedCandidateResult canonical_field_aligned_candidate(\n", SEL + "FieldAlignedCandidateResult canonical_field_aligned_candidate(\n")
patch(C, "  candidate.singularityPorts.reserve(totalPortCount);\n",
'''  std::set<std::pair<authority::FieldSingularityId, int>> trialSelected;
  if (authority::trial_inward_launch_enabled()) {
    if (const auto selectionError =
            trial_select_launch_slots(fieldTransportAtlas, singularities, trialSelected)) {
      return *selectionError;
    }
  }
  candidate.singularityPorts.reserve(totalPortCount);
''')
patch(C, "        if (attachment.singularity != singularity->id) continue;\n        if (std::getenv(\"CLAUDE_TRIAL_CENSUS\") != nullptr) {\n          std::cerr << \"CLAUDE_TRIAL_LAUNCH",
"        if (attachment.singularity != singularity->id) continue;\n        if (!trialSelected.count({singularity->id, attachment.localSlot})) continue;\n        if (std::getenv(\"CLAUDE_TRIAL_CENSUS\") != nullptr) {\n          std::cerr << \"CLAUDE_TRIAL_LAUNCH")

R = "src/pipeline/RemeshPipeline.cpp"
patch(R, "    auto fieldAlignedBuild =\n        stripCollapseLength.has_value()\n",
'''    if (authority::trial_inward_launch_enabled()) {
      std::vector<geometry::TrialLaunchSector> launchSectors;
      const auto sectorTuples = geometry::derive_boundary_field_sector_quarter_turns(
          meshWhole.V, meshWhole.F, faceAxisX, faceAxisY,
          &*fieldTransportAtlasProduct, hardFeatureRailEdges, &launchSectors);
      (void)sectorTuples;
      geometry::set_trial_launch_sectors(std::move(launchSectors));
    }
    auto fieldAlignedBuild =
        stripCollapseLength.has_value()
''')
