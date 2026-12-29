# CLAUDE_patch_option_iv.py: scratch-only option (iv) rim chain rule (CLAUDE_CHAIN_RULE=iv) in GlobalConformityBaseline.cpp.
import sys
path = sys.argv[1]
text = open(path).read()

def rep(old, new):
    global text
    count = text.count(old)
    assert count == 1, (count, old[:90])
    text = text.replace(old, new)

rep("#include <cstdlib>\n#include <map>\n",
    "#include <cmath>\n#include <cstdlib>\n#include <map>\n#include <variant>\n")
rep("#include <directional/geometry/GlobalConformityBaseline.h>\n",
    "#include <directional/geometry/GlobalConformityBaseline.h>\n#include <directional/geometry/AssembledQuadMeshGeometry.h>\n")

helpers = r'''namespace {
// SCRATCH OPTION (iv), CLAUDE_CHAIN_RULE=iv (round 17 task 2; trial, not approved). Each raw join path (the arcs the
// product joins at non-stop degree-2 nodes) is cut greedily into chains. An arc joins the running chain only when every
// arc of the chain and the arc itself is shorter than its local wanted size (the mean target at its two ends), the bend
// at the join is at most 20 degrees, and every rim vertex of the extended chain lies within 0.1 of the local wanted size
// from the chord (mean wanted size over the chain).
bool option_iv_enabled() {
  const char *value = std::getenv("CLAUDE_CHAIN_RULE");
  return value != nullptr && std::string(value) == "iv";
}

bool option_iv_trace_enabled() { return std::getenv("CLAUDE_CHAIN_RULE_TRACE") != nullptr; }

constexpr double kOptionIvBendLimit = 20.0 * 3.14159265358979323846 / 180.0;
constexpr double kOptionIvChordFraction = 0.1;

struct OptionIvArc {
  Eigen::Vector3d start;
  Eigen::Vector3d end;
  double length = 0.0;
  double wanted = 0.0;
};

std::optional<double> option_iv_wanted(const Eigen::VectorXd &targetSize,
                                       const authority::ExactSourcePoint &point) {
  const auto valid = [&](const authority::SourceVertexId vertex) {
    return vertex.index() < static_cast<std::size_t>(targetSize.size());
  };
  if (const auto *vertex = std::get_if<authority::SourceVertexId>(&point)) {
    if (!valid(*vertex)) return std::nullopt;
    return targetSize[vertex->index()];
  }
  if (const auto *edge = std::get_if<authority::ExactSourceEdgePoint>(&point)) {
    if (!valid(edge->edge.first()) || !valid(edge->edge.second())) return std::nullopt;
    return 0.5 * (targetSize[edge->edge.first().index()] + targetSize[edge->edge.second().index()]);
  }
  return std::nullopt;
}

std::optional<OptionIvArc> option_iv_arc(const GlobalTopologyArc &arc,
                                         const authority::Orientation orientation,
                                         const Eigen::MatrixXd &sourceVertices,
                                         const Eigen::VectorXd &targetSize) {
  const auto path = authority::exact_source_path_for_orientation(arc.sourcePath, orientation);
  if (path.empty()) return std::nullopt;
  const authority::ExactSourcePoint &first = path.front().first;
  const authority::ExactSourcePoint &last = path.back().second;
  const auto start = evaluate_exact_source_point(sourceVertices, first);
  const auto end = evaluate_exact_source_point(sourceVertices, last);
  const auto wantedFirst = option_iv_wanted(targetSize, first);
  const auto wantedLast = option_iv_wanted(targetSize, last);
  if (!start || !end || !wantedFirst || !wantedLast) return std::nullopt;
  return OptionIvArc{*start, *end, (*end - *start).norm(), 0.5 * (*wantedFirst + *wantedLast)};
}

// True when `next` may extend the run: short arcs only, bend at most the limit, chord deviation within the fraction.
bool option_iv_joins(const std::vector<OptionIvArc> &run, const OptionIvArc &next) {
  if (!(next.length < next.wanted)) return false;
  for (const OptionIvArc &arc : run) {
    if (!(arc.length < arc.wanted)) return false;
  }
  const Eigen::Vector3d bendFrom = run.back().end - run.back().start;
  const Eigen::Vector3d bendTo = next.end - next.start;
  if (bendFrom.norm() == 0.0 || bendTo.norm() == 0.0) return false;
  const double cosine =
      std::clamp(bendFrom.dot(bendTo) / (bendFrom.norm() * bendTo.norm()), -1.0, 1.0);
  if (std::acos(cosine) > kOptionIvBendLimit) return false;
  const Eigen::Vector3d origin = run.front().start;
  const Eigen::Vector3d chord = next.end - origin;
  const double chordLength = chord.norm();
  double deviation = 0.0;
  double wanted = next.wanted;
  for (const OptionIvArc &arc : run) {
    const Eigen::Vector3d offset = arc.end - origin;
    deviation = std::max(deviation, chordLength > 0.0 ? offset.cross(chord).norm() / chordLength : offset.norm());
    wanted += arc.wanted;
  }
  wanted /= static_cast<double>(run.size() + 1U);
  return deviation <= kOptionIvChordFraction * wanted;
}

void option_iv_trace_run(const std::vector<OptionIvArc> &run) {
  if (!option_iv_trace_enabled()) return;
  double length = 0.0;
  double wanted = 0.0;
  for (const OptionIvArc &arc : run) {
    length += arc.length;
    wanted += arc.wanted;
  }
  std::fprintf(stderr, "IVRUN n=%zu length=%.9g wanted_mean=%.9g length_over_wanted=%.6g\n", run.size(), length,
               wanted / static_cast<double>(run.size()), length / wanted);
}

std::optional<std::vector<global_conformity_baseline_detail::BaselineMandatoryChain>> option_iv_cut(
    const std::vector<global_conformity_baseline_detail::BaselineMandatoryChain> &raw,
    const std::vector<GlobalTopologyArc> &arcs, const Eigen::MatrixXd &sourceVertices,
    const Eigen::VectorXd &targetSize) {
  std::map<authority::NetworkArcId, const GlobalTopologyArc *> byId;
  for (const GlobalTopologyArc &arc : arcs) byId[arc.id] = &arc;
  std::vector<global_conformity_baseline_detail::BaselineMandatoryChain> cut;
  for (const auto &chain : raw) {
    std::vector<OptionIvArc> geometry;
    for (const GlobalTopologyOrientedArc &oriented : chain.arcs) {
      const auto found = byId.find(oriented.arc);
      if (found == byId.end()) return std::nullopt;
      const auto arcGeometry =
          option_iv_arc(*found->second, oriented.orientation, sourceVertices, targetSize);
      if (!arcGeometry) return std::nullopt;
      geometry.push_back(*arcGeometry);
    }
    global_conformity_baseline_detail::BaselineMandatoryChain current;
    std::vector<OptionIvArc> run;
    current.arcs.push_back(chain.arcs.front());
    run.push_back(geometry.front());
    for (std::size_t k = 1U; k < chain.arcs.size(); ++k) {
      if (option_iv_joins(run, geometry[k])) {
        current.arcs.push_back(chain.arcs[k]);
        run.push_back(geometry[k]);
        continue;
      }
      option_iv_trace_run(run);
      cut.push_back(std::move(current));
      current = global_conformity_baseline_detail::BaselineMandatoryChain{};
      current.arcs.push_back(chain.arcs[k]);
      run.assign(1U, geometry[k]);
    }
    option_iv_trace_run(run);
    cut.push_back(std::move(current));
  }
  return cut;
}
} // namespace

'''
rep("std::optional<GlobalConformityBaselineInput>\nmake_chained_global_conformity_baseline_input(\n",
    helpers + "std::optional<GlobalConformityBaselineInput>\nmake_chained_global_conformity_baseline_input(\n")

rep("""  if (!chains) return std::nullopt;
  GlobalConformityBaselineInput input;
""", """  if (!chains) return std::nullopt;
  std::vector<global_conformity_baseline_detail::BaselineMandatoryChain> ruleChains = *chains;
  if (option_iv_enabled()) {  // SCRATCH OPTION (iv)
    auto cut = option_iv_cut(*chains, topology.arcs(), sourceVertices, targetSize);
    if (!cut) return std::nullopt;
    ruleChains = std::move(*cut);
  }
  GlobalConformityBaselineInput input;
""")
rep("  for (const auto &chain : *chains) {\n", "  for (const auto &chain : ruleChains) {\n")
open(path, "w").write(text)
print("CLAUDE_OPTION_IV_PATCH_OK")
