import sys
base = "/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_inward_trial/"
def patch(path, old, new):
    text = open(base + path).read()
    assert text.count(old) == 1, (path, text.count(old), old[:80])
    open(base + path, "w").write(text.replace(old, new))

# 1. header: trial-only per-face raw gauge store
patch("include/directional/authority/FieldTransportAtlas.h",
"""inline bool trial_inward_launch_enabled() {
  const char *value = std::getenv("CLAUDE_TRIAL_INWARD_LAUNCH");
  return value != nullptr && value[0] == '1' && value[1] == '\\0';
}
""",
"""inline bool trial_inward_launch_enabled() {
  const char *value = std::getenv("CLAUDE_TRIAL_INWARD_LAUNCH");
  return value != nullptr && value[0] == '1' && value[1] == '\\0';
}

// Scratch trial (not product): the atlas label s of a face is the raw direction
// (gauge + s) mod 4, where the raw frame is {primary, secondary, -primary,
// -secondary} = the reader's face-axis frame (0=+X, 1=+Y, 2=-X, 3=-Y).
struct TrialFaceRawGauge {
  SourceFaceTopologyKey face;
  int rawGauge;
};

inline std::vector<TrialFaceRawGauge> &trial_face_raw_gauges() {
  static std::vector<TrialFaceRawGauge> gauges;
  return gauges;
}
""")

# 2. atlas: fill the store where rawGaugeByRow is built
patch("src/authority/FieldTransportAtlas.cpp",
"""  std::vector<int> rawGaugeByRow(faceExtent, 0);
  for (std::size_t row = 0; row < faceExtent; ++row) {""",
"""  std::vector<int> rawGaugeByRow(faceExtent, 0);
  trial_face_raw_gauges().clear();
  for (std::size_t row = 0; row < faceExtent; ++row) {""")
patch("src/authority/FieldTransportAtlas.cpp",
"""    rawGaugeByRow[row] = built->rawGauge;
    builtFramesByRow.push_back(*built);""",
"""    rawGaugeByRow[row] = built->rawGauge;
    trial_face_raw_gauges().push_back({rowTopology[row], built->rawGauge});
    builtFramesByRow.push_back(*built);""")

# 3. selection: convert the atlas label to the reader label before the sharp test
patch("src/geometry/SurfaceCellTracing.cpp",
"""      const auto &sector = *own[*sectorIndex];
      const bool sharp = std::any_of(rays.begin(), rays.end(), [&](const auto &ray) {
        return std::any_of(sector.sharpBranches.begin(), sector.sharpBranches.end(),
                           [&](const auto &record) {
                             return record.first == ray.startFace &&
                                    record.second == static_cast<int>(ray.branch.value());
                           });
      });""",
"""      const auto &sector = *own[*sectorIndex];
      const auto readerBranchOf = [](const authority::FieldSingularityRay &ray)
          -> std::optional<int> {
        for (const auto &entry : authority::trial_face_raw_gauges()) {
          if (entry.face == ray.startFace) {
            return (static_cast<int>(ray.branch.value()) + entry.rawGauge) % 4;
          }
        }
        return std::nullopt;
      };
      for (const auto &ray : rays) {
        if (!readerBranchOf(ray)) return refuse(Condition::TrialLaunchFaceUnassigned);
      }
      const bool sharp = std::any_of(rays.begin(), rays.end(), [&](const auto &ray) {
        const int readerBranch = *readerBranchOf(ray);
        return std::any_of(sector.sharpBranches.begin(), sector.sharpBranches.end(),
                           [&](const auto &record) {
                             return record.first == ray.startFace &&
                                    record.second == readerBranch;
                           });
      });""")

# 4. derive: sharp branch read directly from the corner vertex, with canonical+2 cross-check
patch("src/geometry/SurfaceCellTracing.cpp",
"""          for (const auto &boundary : {startEdge, fanEdge}) {
            for (const int edgeFace : edgeFaces.at(boundary)) {
              if (edgeFace < 0) continue;
              const auto edgeBranch = exact_boundary_edge_field_branch(
                  vertices, faces, faceAxisX, faceAxisY, edgeFace,
                  static_cast<int>(boundary.first().index()),
                  static_cast<int>(boundary.second().index()));
              const auto key = faceKeyOf(edgeFace);
              if (edgeBranch && key) record.sharpBranches.emplace_back(*key, *edgeBranch);
            }
          }""",
"""          const bool censusFrames = std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr;
          for (const auto &boundary : {startEdge, fanEdge}) {
            const bool cornerIsFirst = boundary.first().index() == vertexId.index();
            const int cornerIndex = static_cast<int>(vertexId.index());
            const int otherIndex = static_cast<int>(
                cornerIsFirst ? boundary.second().index() : boundary.first().index());
            for (const int edgeFace : edgeFaces.at(boundary)) {
              if (edgeFace < 0) continue;
              const auto edgeBranch = exact_boundary_edge_field_branch(
                  vertices, faces, faceAxisX, faceAxisY, edgeFace, cornerIndex, otherIndex);
              if (censusFrames) {
                const auto canonical = exact_boundary_edge_field_branch(
                    vertices, faces, faceAxisX, faceAxisY, edgeFace,
                    static_cast<int>(boundary.first().index()),
                    static_cast<int>(boundary.second().index()));
                if (!edgeBranch || !canonical ||
                    *edgeBranch != (cornerIsFirst ? *canonical : (*canonical + 2) % 4)) {
                  std::cerr << "CLAUDE_TRIAL_DIRECTION_MISMATCH corner=" << cornerIndex
                            << " other=" << otherIndex << " face=" << edgeFace << "\\n";
                }
              }
              const auto key = faceKeyOf(edgeFace);
              if (edgeBranch && key) record.sharpBranches.emplace_back(*key, *edgeBranch);
            }
          }""")
print("PATCH OK")
