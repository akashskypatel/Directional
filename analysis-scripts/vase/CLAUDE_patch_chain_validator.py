# CLAUDE_patch_chain_validator.py: scratch-only chained validation (round 17 task 2). Applies to src/ (product layout).
import sys
root = sys.argv[1]  # .../CLAUDE_vase_region/src

def patch(relpath, edits):
    path = root + "/" + relpath
    text = open(path).read()
    for old, new in edits:
        count = text.count(old)
        assert count == 1, (relpath, count, old[:100])
        text = text.replace(old, new)
    open(path, "w").write(text)
    print("CLAUDE_PATCHED", relpath)

# Header: the recorded chain stop nodes (scratch field).
patch("include/directional/geometry/GlobalConformityBaseline.h", [(
"""  std::vector<BaselineRegionCorners> regionCorners;
};

struct GlobalConformityBaselineValidationCandidate {""",
"""  std::vector<BaselineRegionCorners> regionCorners;
  /** SCRATCH (round 17 task 2): the stop nodes the chains were derived with. */
  std::vector<authority::NetworkNodeId> chainStops;
};

struct GlobalConformityBaselineValidationCandidate {""")])

# Producer: derive the stops once, record them with the chains.
patch("src/geometry/GlobalConformityBaseline.cpp", [(
"""  const auto chains =
      global_conformity_baseline_detail::derive_mandatory_chain_partition(
          topology.arcs(), topology.rotation_system(), network.mandatory_edges(),
          global_conformity_baseline_detail::derive_mandatory_chain_stop_nodes(
              network.nodes(), network.singularity_ports(),
              network.mandatory_edges(), featureCurves, fieldCornerVertices));
""",
"""  const auto chainStops = global_conformity_baseline_detail::derive_mandatory_chain_stop_nodes(
      network.nodes(), network.singularity_ports(), network.mandatory_edges(), featureCurves,
      fieldCornerVertices);
  const auto chains = global_conformity_baseline_detail::derive_mandatory_chain_partition(
      topology.arcs(), topology.rotation_system(), network.mandatory_edges(), chainStops);
"""), (
"""  GlobalConformityBaselineInput input;
  input.sourceVertices = sourceVertices;
  input.targetSize = targetSize;
""",
"""  GlobalConformityBaselineInput input;
  input.sourceVertices = sourceVertices;
  input.targetSize = targetSize;
  input.chainStops.assign(chainStops.begin(), chainStops.end());
""")])

# Validator: enabling switch, independent partition derivation, and the side balance no longer refuses chains under the switch.
VALIDATOR_ENABLE = """namespace directional::geometry {
namespace {

// SCRATCH CHAIN VALIDATION (round 17 task 2): CLAUDE_CHAIN_VALIDATE=1 lets chained inputs through the side balance and
// checks their partition against a derivation written here (CLAUDE_CHAIN_RULE=iv selects the option (iv) cut).
bool chain_validation_enabled() {
  const char *value = std::getenv("CLAUDE_CHAIN_VALIDATE");
  return value != nullptr && std::string(value) == "1";
}

bool chain_validation_option_iv() {
  const char *value = std::getenv("CLAUDE_CHAIN_RULE");
  return value != nullptr && std::string(value) == "iv";
}
"""
patch("src/geometry/GlobalConformityBaselineValidator.cpp", [
("#include <directional/geometry/GlobalConformityBaseline.h>\n",
 "#include <directional/geometry/GlobalConformityBaseline.h>\n#include <directional/geometry/AssembledQuadMeshGeometry.h>\n"),
("#include <cstdlib>\n#include <limits>\n", "#include <cmath>\n#include <cstdlib>\n#include <limits>\n#include <variant>\n"),
("namespace directional::geometry {\nnamespace {\n", VALIDATOR_ENABLE),
("    if (chained) {\n      receipt.outcome = Outcome::UnsupportedChain;",
 "    if (chained && !chain_validation_enabled()) {\n      receipt.outcome = Outcome::UnsupportedChain;"),
("} // namespace\n\nstd::optional<GlobalConformityPlanError>\nvalidate_global_conformity_baseline_candidate(\n",
"""// Independent chain partition (round 17 task 2): raw joins of Mandatory arcs at unstopped degree-2 nodes that share a
// rail, walked from their unjoined ends, then (option iv) the greedy cut. Written again here; not shared with the producer.
struct ValidatorArcGeometry {
  Eigen::Vector3d start;
  Eigen::Vector3d end;
  double length = 0.0;
  double wanted = 0.0;
};

std::optional<double> validator_wanted_at(const Eigen::VectorXd &size,
                                          const authority::ExactSourcePoint &point) {
  const auto inside = [&](const authority::SourceVertexId vertex) {
    return vertex.index() < static_cast<std::size_t>(size.size());
  };
  if (const auto *vertex = std::get_if<authority::SourceVertexId>(&point)) {
    if (!inside(*vertex)) return std::nullopt;
    return size[vertex->index()];
  }
  if (const auto *edge = std::get_if<authority::ExactSourceEdgePoint>(&point)) {
    if (!inside(edge->edge.first()) || !inside(edge->edge.second())) return std::nullopt;
    return 0.5 * (size[edge->edge.first().index()] + size[edge->edge.second().index()]);
  }
  return std::nullopt;
}

std::optional<ValidatorArcGeometry> validator_arc_geometry(
    const GlobalTopologyArc &arc, const authority::Orientation orientation,
    const GlobalConformityBaselineInput &input) {
  const auto path = authority::exact_source_path_for_orientation(arc.sourcePath, orientation);
  if (path.empty()) return std::nullopt;
  const auto &first = path.front().first;
  const auto &last = path.back().second;
  const auto start = evaluate_exact_source_point(input.sourceVertices, first);
  const auto end = evaluate_exact_source_point(input.sourceVertices, last);
  const auto wantedFirst = validator_wanted_at(input.targetSize, first);
  const auto wantedLast = validator_wanted_at(input.targetSize, last);
  if (!start || !end || !wantedFirst || !wantedLast) return std::nullopt;
  return ValidatorArcGeometry{*start, *end, (*end - *start).norm(), 0.5 * (*wantedFirst + *wantedLast)};
}

bool validator_may_join(const std::vector<ValidatorArcGeometry> &run, const ValidatorArcGeometry &next) {
  constexpr double kBend = 20.0 * 3.14159265358979323846 / 180.0;
  constexpr double kChord = 0.1;
  if (!(next.length < next.wanted)) return false;
  for (const ValidatorArcGeometry &arc : run) {
    if (!(arc.length < arc.wanted)) return false;
  }
  const Eigen::Vector3d before = run.back().end - run.back().start;
  const Eigen::Vector3d after = next.end - next.start;
  if (before.norm() == 0.0 || after.norm() == 0.0) return false;
  if (std::acos(std::clamp(before.dot(after) / (before.norm() * after.norm()), -1.0, 1.0)) > kBend) return false;
  const Eigen::Vector3d origin = run.front().start;
  const Eigen::Vector3d chord = next.end - origin;
  double deviation = 0.0;
  double wanted = next.wanted;
  for (const ValidatorArcGeometry &arc : run) {
    const Eigen::Vector3d offset = arc.end - origin;
    deviation = std::max(deviation, chord.norm() > 0.0 ? offset.cross(chord).norm() / chord.norm() : offset.norm());
    wanted += arc.wanted;
  }
  return deviation <= kChord * wanted / static_cast<double>(run.size() + 1U);
}

std::optional<std::vector<std::vector<GlobalTopologyOrientedArc>>> validator_chains(
    const GlobalTopologyPlan &topology, const FieldAlignedCurveNetwork &network,
    const GlobalConformityBaselineInput &input) {
  std::map<authority::NetworkEdgeId, authority::HardRailId> railOfEdge;
  for (const auto &edge : network.mandatory_edges()) railOfEdge.emplace(edge.id, edge.rail);
  std::map<authority::NetworkArcId, const GlobalTopologyArc *> arcs;
  std::map<authority::NetworkArcId, authority::HardRailId> railOfArc;
  for (const GlobalTopologyArc &arc : topology.arcs()) {
    arcs.emplace(arc.id, &arc);
    if (arc.kind != GlobalTopologyArcKind::Mandatory) continue;
    if (!arc.mandatoryEdge) return std::nullopt;
    const auto rail = railOfEdge.find(*arc.mandatoryEdge);
    if (rail == railOfEdge.end()) return std::nullopt;
    railOfArc.emplace(arc.id, rail->second);
  }
  const std::set<authority::NetworkNodeId> stops(input.chainStops.begin(), input.chainStops.end());
  std::map<authority::NetworkNodeId, std::pair<authority::NetworkArcId, authority::NetworkArcId>> joins;
  for (const auto &rotation : topology.rotation_system()) {
    if (stops.count(rotation.node) != 0U || rotation.counterClockwise.size() != 2U) continue;
    const authority::NetworkArcId a = rotation.counterClockwise[0].arc;
    const authority::NetworkArcId b = rotation.counterClockwise[1].arc;
    const auto ra = railOfArc.find(a);
    const auto rb = railOfArc.find(b);
    if (a != b && ra != railOfArc.end() && rb != railOfArc.end() && ra->second == rb->second) {
      joins.emplace(rotation.node, std::make_pair(a, b));
    }
  }
  std::vector<std::vector<GlobalTopologyOrientedArc>> raw;
  std::set<authority::NetworkArcId> placed;
  for (const auto &[id, arc] : arcs) {
    const bool firstJoined = joins.count(arc->firstNode) != 0U;
    const bool secondJoined = joins.count(arc->secondNode) != 0U;
    if (firstJoined && secondJoined) continue;
    if (placed.count(id) != 0U) continue;
    std::vector<GlobalTopologyOrientedArc> chain;
    authority::NetworkArcId current = id;
    authority::NetworkNodeId entry = firstJoined ? arc->secondNode : arc->firstNode;
    while (true) {
      if (!placed.insert(current).second) return std::nullopt;
      const GlobalTopologyArc *here = arcs.at(current);
      const bool forward = here->firstNode == entry;
      chain.push_back({current, forward ? authority::Orientation::Forward : authority::Orientation::Reverse});
      const authority::NetworkNodeId exit = forward ? here->secondNode : here->firstNode;
      const auto join = joins.find(exit);
      if (join == joins.end()) break;
      current = join->second.first == current ? join->second.second : join->second.first;
      entry = exit;
    }
    raw.push_back(std::move(chain));
  }
  std::vector<std::vector<GlobalTopologyOrientedArc>> chains;
  for (const auto &chain : raw) {
    if (chain.size() < 2U || !chain_validation_option_iv()) {
      if (chain.size() > 1U) chains.push_back(chain);
      continue;
    }
    std::vector<ValidatorArcGeometry> geometry;
    for (const GlobalTopologyOrientedArc &oriented : chain) {
      const GlobalTopologyArc *arc = arcs.at(oriented.arc);
      const auto g = validator_arc_geometry(*arc, oriented.orientation, input);
      if (!g) return std::nullopt;
      geometry.push_back(*g);
    }
    std::vector<GlobalTopologyOrientedArc> run{chain.front()};
    std::vector<ValidatorArcGeometry> runGeometry{geometry.front()};
    for (std::size_t k = 1U; k < chain.size(); ++k) {
      if (validator_may_join(runGeometry, geometry[k])) {
        run.push_back(chain[k]);
        runGeometry.push_back(geometry[k]);
        continue;
      }
      if (run.size() > 1U) chains.push_back(run);
      run.assign(1U, chain[k]);
      runGeometry.assign(1U, geometry[k]);
    }
    if (run.size() > 1U) chains.push_back(run);
  }
  return chains;
}

std::optional<GlobalConformityPlanError> chain_partition_error(
    const GlobalTopologyPlan &topology, const FieldAlignedCurveNetwork &network,
    const GlobalConformityBaselineInput &input) {
  const auto expected = validator_chains(topology, network, input);
  if (!expected) return validation_error("chain partition could not be derived independently");
  std::vector<std::vector<GlobalTopologyOrientedArc>> actual = input.chains;
  const auto byFirst = [](const auto &lhs, const auto &rhs) { return lhs.front().arc < rhs.front().arc; };
  std::sort(actual.begin(), actual.end(), byFirst);
  std::vector<std::vector<GlobalTopologyOrientedArc>> sorted = *expected;
  std::sort(sorted.begin(), sorted.end(), byFirst);
  if (sorted != actual) return validation_error("chain partition differs from the independent derivation");
  return std::nullopt;
}
} // namespace

std::optional<GlobalConformityPlanError>
validate_global_conformity_baseline_candidate(
"""),
("  const auto problem = rebuild_problem(topology, input);\n  if (!problem) return validation_error(\"baseline input reconstruction failed\");\n",
 "  const auto problem = rebuild_problem(topology, input);\n  if (!problem) return validation_error(\"baseline input reconstruction failed\");\n"
 "  if (network != nullptr && chain_validation_enabled()) {  // SCRATCH CHAIN VALIDATION\n"
 "    if (const auto error = chain_partition_error(topology, *network, input)) return error;\n"
 "  }\n"),
])
print("CLAUDE_CHAIN_VALIDATOR_PATCH_OK")
