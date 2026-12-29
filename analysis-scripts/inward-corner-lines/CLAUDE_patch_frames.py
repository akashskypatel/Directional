base = "/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_inward_trial/"
path = "src/geometry/SurfaceCellTracing.cpp"
text = open(base + path).read()
def rep(old, new):
    global text
    assert text.count(old) == 1, (text.count(old), old[:70])
    text = text.replace(old, new)

rep("""    std::vector<TrialLaunchSector> *withFaces) {
  using namespace surface_cell_tracing_detail;
""",
"""    std::vector<TrialLaunchSector> *withFaces) {
  using namespace surface_cell_tracing_detail;
  if (withFaces != nullptr && std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) {
    // Frame check: reader face axes (X, Y) must be counter-clockwise about the
    // mesh face normal for every face, so raw index 0..3 runs counter-clockwise.
    int ccwFaces = 0;
    for (Eigen::Index f = 0; f < faces.rows(); ++f) {
      const Eigen::Vector3d p0 = vertices.row(faces(f, 0)).transpose();
      const Eigen::Vector3d p1 = vertices.row(faces(f, 1)).transpose();
      const Eigen::Vector3d p2 = vertices.row(faces(f, 2)).transpose();
      const Eigen::Vector3d normal = (p1 - p0).cross(p2 - p0);
      const Eigen::Vector3d frame = faceAxisX.row(f).transpose().cross(faceAxisY.row(f).transpose());
      if (normal.dot(frame) > 0.0) {
        ++ccwFaces;
      } else {
        std::cerr << "CLAUDE_TRIAL_FRAME_EXCEPTION face=" << f << "\\n";
      }
    }
    std::cerr << "CLAUDE_TRIAL_FRAME_CHECK faces=" << faces.rows() << " ccw=" << ccwFaces << "\\n";
  }
""")

rep("""                  std::cerr << "CLAUDE_TRIAL_DIRECTION_MISMATCH corner=" << cornerIndex
                            << " other=" << otherIndex << " face=" << edgeFace << "\\n";
                }
              }
""",
"""                  std::cerr << "CLAUDE_TRIAL_DIRECTION_MISMATCH corner=" << cornerIndex
                            << " other=" << otherIndex << " face=" << edgeFace << "\\n";
                }
                if (edgeBranch) {
                  const Eigen::Vector3d edgeDir =
                      (vertices.row(otherIndex) - vertices.row(cornerIndex)).transpose().normalized();
                  const int axisIndex = *edgeBranch;
                  const Eigen::Vector3d axis =
                      axisIndex == 0 ? Eigen::Vector3d(faceAxisX.row(edgeFace).transpose())
                      : axisIndex == 1 ? Eigen::Vector3d(faceAxisY.row(edgeFace).transpose())
                      : axisIndex == 2 ? Eigen::Vector3d(-faceAxisX.row(edgeFace).transpose())
                                       : Eigen::Vector3d(-faceAxisY.row(edgeFace).transpose());
                  const double cosine = edgeDir.dot(axis);
                  std::cerr << "CLAUDE_TRIAL_SHARP_COS corner=" << cornerIndex << " face=" << edgeFace
                            << " branch=" << axisIndex << " cos=" << cosine << "\\n";
                }
              }
""")
open(base + path, "w").write(text)
print("PATCH OK")
