# CLAUDE_patch_loop_guard.py (scratch, round 17): option (iv) bend limit from CLAUDE_CHAIN_BEND_DEG (default 20) and the
# rim-loop guard (CLAUDE_CHAIN_GUARD=1). Producer and validator are written separately (no shared code).
import sys
root = sys.argv[1] + "/src/geometry/"

def replace_once(text, old, new):
    assert text.count(old) == 1, (old[:60], text.count(old))
    return text.replace(old, new)

def replace_range(text, start_marker, end_marker, new):
    assert text.count(start_marker) == 1, (start_marker[:60], text.count(start_marker))
    s = text.index(start_marker)
    e = text.index(end_marker, s)
    return text[:s] + new + text[e:]

prod_path = root + "GlobalConformityBaseline.cpp"
prod = open(prod_path).read()
prod = replace_once(prod,
    "constexpr double kOptionIvBendLimit = 20.0 * 3.14159265358979323846 / 180.0;\n",
    r'''// SCRATCH (round 17): bend limit from CLAUDE_CHAIN_BEND_DEG (default 20 degrees), in radians.
double option_iv_bend_limit() {
  const char *value = std::getenv("CLAUDE_CHAIN_BEND_DEG");
  return (value != nullptr ? std::atof(value) : 20.0) * 3.14159265358979323846 / 180.0;
}

// SCRATCH (round 17): the rim-loop guard is on only when CLAUDE_CHAIN_GUARD is exactly "1".
bool option_iv_guard_enabled() {
  const char *value = std::getenv("CLAUDE_CHAIN_GUARD");
  return value != nullptr && value[0] == '1' && value[1] == '\0';
}
''')
prod = replace_once(prod,
    "  if (std::acos(cosine) > kOptionIvBendLimit) return false;\n",
    "  if (std::acos(cosine) > option_iv_bend_limit()) return false;\n")
prod = replace_range(prod,
    "std::optional<std::vector<global_conformity_baseline_detail::BaselineMandatoryChain>> option_iv_cut(",
    "// SCRATCH (round 17): the node at which each region corner sits",
    r'''// SCRATCH (round 17): quad edges of a run, its length over the mean wanted size rounded, at least one.
double option_iv_quad_edges(const std::vector<OptionIvArc> &run) {
  double length = 0.0;
  double wanted = 0.0;
  for (const OptionIvArc &arc : run) {
    length += arc.length;
    wanted += arc.wanted;
  }
  return std::max(1.0, std::round(length / (wanted / static_cast<double>(run.size()))));
}

struct OptionIvPiece {
  global_conformity_baseline_detail::BaselineMandatoryChain chain;
  double quadEdges = 0.0;
};

// SCRATCH (round 17): raw chains of Mandatory arcs (rim) are cut greedily; with CLAUDE_CHAIN_GUARD=1 every rim loop
// (rim chains joined through shared end nodes) keeps its cut only if the cut keeps at least four quad edges, else
// its arcs stay exact, one piece per arc. Trace singletons pass through unchanged.
std::optional<std::vector<global_conformity_baseline_detail::BaselineMandatoryChain>> option_iv_cut(
    const std::vector<global_conformity_baseline_detail::BaselineMandatoryChain> &raw,
    const std::vector<GlobalTopologyArc> &arcs, const Eigen::MatrixXd &sourceVertices,
    const Eigen::VectorXd &targetSize) {
  std::map<authority::NetworkArcId, const GlobalTopologyArc *> byId;
  for (const GlobalTopologyArc &arc : arcs) byId[arc.id] = &arc;
  const std::size_t count = raw.size();
  std::vector<bool> rim(count, false);
  std::vector<std::vector<OptionIvArc>> geometryOf(count);
  std::vector<std::vector<OptionIvPiece>> piecesOf(count);
  for (std::size_t r = 0U; r < count; ++r) {
    const auto &chain = raw[r];
    std::vector<OptionIvArc> geometry;
    bool mandatory = true;
    for (const GlobalTopologyOrientedArc &oriented : chain.arcs) {
      const auto found = byId.find(oriented.arc);
      if (found == byId.end()) return std::nullopt;
      if (found->second->kind != GlobalTopologyArcKind::Mandatory) mandatory = false;
      const auto arcGeometry =
          option_iv_arc(*found->second, oriented.orientation, sourceVertices, targetSize);
      if (!arcGeometry) {
        if (chain.arcs.size() >= 2U) return std::nullopt;
        mandatory = false;  // a single trace arc may end on a face: it passes through unchanged
        break;
      }
      geometry.push_back(*arcGeometry);
    }
    if (!mandatory) {
      piecesOf[r].push_back({chain, 0.0});
      continue;
    }
    rim[r] = true;
    geometryOf[r] = geometry;
    if (chain.arcs.size() < 2U) {
      piecesOf[r].push_back({chain, option_iv_quad_edges(geometry)});
      continue;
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
      piecesOf[r].push_back({current, option_iv_quad_edges(run)});
      current = global_conformity_baseline_detail::BaselineMandatoryChain{};
      current.arcs.push_back(chain.arcs[k]);
      run.assign(1U, geometry[k]);
    }
    option_iv_trace_run(run);
    piecesOf[r].push_back({current, option_iv_quad_edges(run)});
  }
  if (option_iv_guard_enabled()) {
    std::vector<std::size_t> parent(count);
    for (std::size_t r = 0U; r < count; ++r) parent[r] = r;
    const auto root = [&parent](std::size_t r) {
      while (parent[r] != r) r = parent[r] = parent[parent[r]];
      return r;
    };
    std::map<authority::NetworkNodeId, std::size_t> endOf;
    const auto attach = [&](const authority::NetworkNodeId node, const std::size_t r) {
      const auto [found, fresh] = endOf.emplace(node, r);
      if (!fresh) parent[root(r)] = root(found->second);
    };
    for (std::size_t r = 0U; r < count; ++r) {
      if (!rim[r]) continue;
      const GlobalTopologyOrientedArc &front = raw[r].arcs.front();
      const GlobalTopologyOrientedArc &back = raw[r].arcs.back();
      const GlobalTopologyArc *first = byId.at(front.arc);
      const GlobalTopologyArc *last = byId.at(back.arc);
      attach(front.orientation == authority::Orientation::Forward ? first->firstNode : first->secondNode, r);
      attach(back.orientation == authority::Orientation::Forward ? last->secondNode : last->firstNode, r);
    }
    std::vector<std::size_t> rootOf(count);
    for (std::size_t r = 0U; r < count; ++r) rootOf[r] = root(r);
    std::map<std::size_t, std::pair<double, double>> totals;  // root -> (cut quad edges, exact quad edges)
    for (std::size_t r = 0U; r < count; ++r) {
      if (!rim[r]) continue;
      auto &total = totals[rootOf[r]];
      for (const OptionIvPiece &piece : piecesOf[r]) total.first += piece.quadEdges;
      for (const OptionIvArc &arc : geometryOf[r]) total.second += option_iv_quad_edges({arc});
    }
    std::set<std::size_t> exact;
    for (const auto &[rootId, total] : totals) {
      const bool keepCut = total.first >= 4.0;
      if (option_iv_trace_enabled()) {
        std::fprintf(stderr, "IVGUARD cut=%g exact=%g action=%s\n", total.first, total.second,
                     keepCut ? "cut" : "exact");
      }
      if (!keepCut) exact.insert(rootId);
    }
    for (std::size_t r = 0U; r < count; ++r) {
      if (!rim[r] || exact.count(rootOf[r]) == 0U) continue;
      piecesOf[r].clear();
      for (std::size_t k = 0U; k < raw[r].arcs.size(); ++k) {
        global_conformity_baseline_detail::BaselineMandatoryChain single;
        single.arcs.push_back(raw[r].arcs[k]);
        piecesOf[r].push_back({single, option_iv_quad_edges({geometryOf[r][k]})});
      }
    }
  }
  std::vector<global_conformity_baseline_detail::BaselineMandatoryChain> cut;
  for (std::size_t r = 0U; r < count; ++r) {
    for (const OptionIvPiece &piece : piecesOf[r]) cut.push_back(piece.chain);
  }
  return cut;
}
''')
open(prod_path, "w").write(prod)

val_path = root + "GlobalConformityBaselineValidator.cpp"
val = open(val_path).read()
val = replace_once(val,
    "  constexpr double kBend = 20.0 * 3.14159265358979323846 / 180.0;\n",
    "  const double kBend = validator_bend_limit();\n")
val = replace_once(val,
    "bool validator_may_join(const std::vector<ValidatorArcGeometry> &run, const ValidatorArcGeometry &next) {\n",
    r'''// SCRATCH (round 17): bend limit from CLAUDE_CHAIN_BEND_DEG (default 20 degrees), in radians (independent copy).
double validator_bend_limit() {
  const char *value = std::getenv("CLAUDE_CHAIN_BEND_DEG");
  return (value != nullptr ? std::atof(value) : 20.0) * 3.14159265358979323846 / 180.0;
}

// SCRATCH (round 17): the rim-loop guard (CLAUDE_CHAIN_GUARD=1), written again for the validator.
bool validator_guard_enabled() {
  const char *value = std::getenv("CLAUDE_CHAIN_GUARD");
  return value != nullptr && value[0] == '1' && value[1] == '\0';
}

double validator_quad_edges(const std::vector<ValidatorArcGeometry> &run) {
  double length = 0.0;
  double wanted = 0.0;
  for (const ValidatorArcGeometry &arc : run) {
    length += arc.length;
    wanted += arc.wanted;
  }
  return std::max(1.0, std::round(length / (wanted / static_cast<double>(run.size()))));
}

bool validator_may_join(const std::vector<ValidatorArcGeometry> &run, const ValidatorArcGeometry &next) {
''')
val = replace_range(val,
    "std::optional<std::vector<std::vector<GlobalTopologyOrientedArc>>> validator_chains(",
    "// SCRATCH (round 17): every region corner of the input names",
    r'''std::optional<std::vector<std::vector<GlobalTopologyOrientedArc>>> validator_chains(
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
  if (!chain_validation_option_iv()) {
    for (const auto &chain : raw) {
      if (chain.size() > 1U) chains.push_back(chain);
    }
    return chains;
  }
  struct ValidatorPiece {
    std::vector<GlobalTopologyOrientedArc> arcs;
    double quadEdges = 0.0;
  };
  const std::size_t count = raw.size();
  std::vector<bool> rim(count, false);
  std::vector<std::vector<ValidatorArcGeometry>> geometryOf(count);
  std::vector<std::vector<ValidatorPiece>> piecesOf(count);
  for (std::size_t r = 0U; r < count; ++r) {
    const auto &chain = raw[r];
    std::vector<ValidatorArcGeometry> geometry;
    bool mandatory = true;
    for (const GlobalTopologyOrientedArc &oriented : chain) {
      const GlobalTopologyArc *arc = arcs.at(oriented.arc);
      if (arc->kind != GlobalTopologyArcKind::Mandatory) mandatory = false;
      const auto g = validator_arc_geometry(*arc, oriented.orientation, input);
      if (!g) {
        if (chain.size() >= 2U) return std::nullopt;
        mandatory = false;
        break;
      }
      geometry.push_back(*g);
    }
    if (!mandatory) {
      if (chain.size() > 1U) return std::nullopt;
      continue;
    }
    rim[r] = true;
    geometryOf[r] = geometry;
    if (chain.size() < 2U) {
      piecesOf[r].push_back({chain, validator_quad_edges(geometry)});
      continue;
    }
    std::vector<GlobalTopologyOrientedArc> run{chain.front()};
    std::vector<ValidatorArcGeometry> runGeometry{geometry.front()};
    for (std::size_t k = 1U; k < chain.size(); ++k) {
      if (validator_may_join(runGeometry, geometry[k])) {
        run.push_back(chain[k]);
        runGeometry.push_back(geometry[k]);
        continue;
      }
      piecesOf[r].push_back({run, validator_quad_edges(runGeometry)});
      run.assign(1U, chain[k]);
      runGeometry.assign(1U, geometry[k]);
    }
    piecesOf[r].push_back({run, validator_quad_edges(runGeometry)});
  }
  std::vector<bool> keep(count, true);
  if (validator_guard_enabled()) {
    std::vector<std::size_t> parent(count);
    for (std::size_t r = 0U; r < count; ++r) parent[r] = r;
    const auto root = [&parent](std::size_t r) {
      while (parent[r] != r) r = parent[r] = parent[parent[r]];
      return r;
    };
    std::map<authority::NetworkNodeId, std::size_t> endOf;
    const auto attach = [&](const authority::NetworkNodeId node, const std::size_t r) {
      const auto [found, fresh] = endOf.emplace(node, r);
      if (!fresh) parent[root(r)] = root(found->second);
    };
    for (std::size_t r = 0U; r < count; ++r) {
      if (!rim[r]) continue;
      const GlobalTopologyOrientedArc &front = raw[r].front();
      const GlobalTopologyOrientedArc &back = raw[r].back();
      const GlobalTopologyArc *first = arcs.at(front.arc);
      const GlobalTopologyArc *last = arcs.at(back.arc);
      attach(front.orientation == authority::Orientation::Forward ? first->firstNode : first->secondNode, r);
      attach(back.orientation == authority::Orientation::Forward ? last->secondNode : last->firstNode, r);
    }
    std::vector<std::size_t> rootOf(count);
    for (std::size_t r = 0U; r < count; ++r) rootOf[r] = root(r);
    std::map<std::size_t, std::pair<double, double>> totals;
    for (std::size_t r = 0U; r < count; ++r) {
      if (!rim[r]) continue;
      auto &total = totals[rootOf[r]];
      for (const ValidatorPiece &piece : piecesOf[r]) total.first += piece.quadEdges;
      for (const ValidatorArcGeometry &g : geometryOf[r]) total.second += validator_quad_edges({g});
    }
    std::set<std::size_t> exact;
    for (const auto &[rootId, total] : totals) {
      if (total.first < 4.0) exact.insert(rootId);
    }
    for (std::size_t r = 0U; r < count; ++r) {
      if (rim[r] && exact.count(rootOf[r]) != 0U) keep[r] = false;
    }
  }
  for (std::size_t r = 0U; r < count; ++r) {
    if (!rim[r] || !keep[r]) continue;
    for (const ValidatorPiece &piece : piecesOf[r]) {
      if (piece.arcs.size() > 1U) chains.push_back(piece.arcs);
    }
  }
  return chains;
}

''')
open(val_path, "w").write(val)
print("CLAUDE_LOOP_GUARD_PATCH_OK")
