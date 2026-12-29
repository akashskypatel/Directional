H = "include/directional/geometry/AssembledQuadMeshGeometry.h"
C = "src/geometry/AssembledQuadMeshGeometry.cpp"
h = open(H).read()
if "RailBandsNotConnected" not in h:
  old_h = "  RailRecordOwnerCount = 18,\n};"
  assert h.count(old_h) == 1
  h = h.replace(old_h, """  RailRecordOwnerCount = 18,
  /** SCRATCH TRIAL (rail tree): the rails at one vertex do not join all of its bands. */
  RailBandsNotConnected = 19,
  /** SCRATCH TRIAL (rail tree): a rail closing a band cycle at a vertex does not compose to the vertex's holonomy. */
  RailCycleHolonomyMismatch = 20,
};""")
  open(H, "w").write(h)

c = open(C).read()
old_n = '''  case AssembledMeshProvenanceFailureReason::RailRecordOwnerCount:'''
assert c.count(old_n) == 1
i = c.index(old_n)
j = c.index("\n  }", i) if False else None
# add names after RailRouteRefused case
anchor = '''  case AssembledMeshProvenanceFailureReason::RailRouteRefused:
    return "rail-route-refused";'''
assert c.count(anchor) == 1
c = c.replace(anchor, anchor + '''
  case AssembledMeshProvenanceFailureReason::RailBandsNotConnected:
    return "rail-bands-not-connected";
  case AssembledMeshProvenanceFailureReason::RailCycleHolonomyMismatch:
    return "rail-cycle-holonomy-mismatch";''')

old_top = '''  using Reason = AssembledMeshProvenanceFailureReason;
  using Refusal = std::optional<std::pair<Reason, std::size_t>>;
  const auto refuse = [](const Reason reason, const std::size_t vertex) {
    return Refusal(std::make_pair(reason, vertex));'''
bi = c.index("bind_rail_seam_evidence(PureQuadMesh")
ti = c.index(old_top, bi)
c = c[:ti] + c[ti:].replace(old_top, old_top.replace("  using Refusal", "  // SCRATCH TRIAL: band spanning tree at rail vertices (CLAUDE_TRIAL_RAIL_TREE).\n  const bool railTree = std::getenv(\"CLAUDE_TRIAL_RAIL_TREE\") != nullptr;\n  using Refusal"))

old_sing = '''    for (const authority::FieldSingularityFact &singularity : atlas->singularities()) {
      if (singularity.indexNumerator != 0 &&
          (singularity.sourceVertex == rail.sourceEdge.first() ||
           singularity.sourceVertex == rail.sourceEdge.second())) {
        return refuse(Reason::RailSingularEndpoint, v0);
      }
    }'''
assert c.count(old_sing) == 1
c = c.replace(old_sing, '''    if (!railTree) {
    for (const authority::FieldSingularityFact &singularity : atlas->singularities()) {
      if (singularity.indexNumerator != 0 &&
          (singularity.sourceVertex == rail.sourceEdge.first() ||
           singularity.sourceVertex == rail.sourceEdge.second())) {
        return refuse(Reason::RailSingularEndpoint, v0);
      }
    }
    }''')

start_m = "  std::map<std::size_t, SelectedRelationPathCertificate> paths;\n"
end_m = "  for (const RailEvidence &entry : evidence) {\n    for (const std::size_t vertex : entry.vertices) {"
assert c.count(start_m) == 1 and c.count(end_m) == 1
a = c.index(start_m); b = c.index(end_m)
NEW = r'''  std::map<std::size_t, std::vector<SelectedRelationPathCertificate>> paths;
  std::size_t transportDifferences = 0U;
  for (const auto &[vertex, indices] : evidenceAt) {
    std::set<int> meets;
    for (const std::size_t f : quadsAtVertex[vertex]) meets.insert(quadBand[f]);
    if (!railTree && meets.size() > 2U) return refuse(Reason::RailVertexBandCount, vertex);
    const auto chartOf = [&](const int row) -> std::optional<SourceProjectionChart> {
      return graph.chart(row);
    };
    const auto identityOf = [&](const int row)
        -> std::optional<SourceChartComponentIdentity> {
      const auto chart = chartOf(row);
      if (!chart.has_value()) return std::nullopt;
      const int component = graph.chart_component(chart.value());
      if (component < 0) return std::nullopt;
      return graph.chart_component_identity(component);
    };
    // The rails in front-edge order (the existing selection order). The first rail
    // of the order joins two bands; a rail whose bands are already joined closes a cycle.
    std::vector<std::size_t> order = indices;
    std::stable_sort(order.begin(), order.end(), [&](const std::size_t x, const std::size_t y) {
      return std::tie(evidence[x].provenance.firstFrontEdge, evidence[x].provenance.secondFrontEdge) <
             std::tie(evidence[y].provenance.firstFrontEdge, evidence[y].provenance.secondFrontEdge);
    });
    const RailEvidence &first = evidence[order.front()];
    std::map<int, int> parentBand;
    for (const int band : meets) parentBand[band] = band;
    const auto findBand = [&](int band) {
      while (parentBand[band] != band) band = parentBand[band];
      return band;
    };
    std::map<int, SourceChartComponentIdentity> bandIdentity;
    std::vector<std::size_t> treeRails;
    std::vector<std::size_t> skippedRails;
    for (const std::size_t i : order) {
      const RailEvidence &rail = evidence[i];
      if (!railTree && (rail.lowBand != first.lowBand || rail.highBand != first.highBand)) {
        return refuse(Reason::RailVertexBandCount, vertex);
      }
      const auto low = identityOf(rail.lowRow);
      const auto high = identityOf(rail.highRow);
      if (!low.has_value() || !high.has_value()) return refuse(Reason::RailRouteRefused, vertex);
      const std::pair<int, SourceChartComponentIdentity> ends[2] = {
          {rail.lowBand, low.value()}, {rail.highBand, high.value()}};
      for (const auto &[band, identity] : ends) {
        const auto known = bandIdentity.find(band);
        if (known == bandIdentity.end()) {
          bandIdentity.emplace(band, identity);
        } else if (!(known->second == identity)) {
          return refuse(Reason::RailVertexComponentMismatch, vertex);
        }
      }
      const int joinedLow = findBand(rail.lowBand);
      const int joinedHigh = findBand(rail.highBand);
      if (joinedLow != joinedHigh) {
        parentBand[joinedLow] = joinedHigh;
        treeRails.push_back(i);
      } else {
        skippedRails.push_back(i);
      }
    }
    const int root = *meets.begin();
    for (const int band : meets) {
      if (findBand(band) != findBand(root)) return refuse(Reason::RailBandsNotConnected, vertex);
    }

    // Each band's transport from the root band along the tree, and the steps that carry it there.
    struct BandReach {
      std::vector<SelectedRelationStep> steps;
      authority::GridAutomorphism composed = authority::GridAutomorphism::identity();
    };
    std::map<int, BandReach> reach;
    reach[root] = BandReach{};
    std::vector<bool> used(treeRails.size(), false);
    for (bool progressed = true; progressed;) {
      progressed = false;
      for (std::size_t t = 0U; t < treeRails.size(); ++t) {
        if (used[t]) continue;
        const RailEvidence &rail = evidence[treeRails[t]];
        const bool fromLow = reach.count(rail.lowBand) != 0U;
        const bool fromHigh = reach.count(rail.highBand) != 0U;
        if (fromLow == fromHigh) continue;
        const bool forward = fromLow;
        const BandReach parent = reach.at(forward ? rail.lowBand : rail.highBand);
        const int child = forward ? rail.highBand : rail.lowBand;
        const auto inverse = rail.transport.checked_inverse();
        if (!forward && !inverse.has_value()) return refuse(Reason::RailTransportInvalid, vertex);
        const int fromRow = forward ? rail.lowRow : rail.highRow;
        const int toRow = forward ? rail.highRow : rail.lowRow;
        const auto fromComponent = identityOf(fromRow);
        const auto toComponent = identityOf(toRow);
        const auto fromChart = chartOf(fromRow);
        const auto toChart = chartOf(toRow);
        if (!fromComponent || !toComponent || !fromChart || !toChart) {
          return refuse(Reason::RailRouteRefused, vertex);
        }
        SelectedRelationStep step;
        step.relationKind = SelectedRelationKind::HardRail;
        step.railId = rail.provenance.railId;
        step.direction = forward ? authority::Orientation::Forward : authority::Orientation::Reverse;
        step.fromChart = fromChart;
        step.toChart = toChart;
        step.fromChartComponent = fromComponent.value();
        step.toChartComponent = toComponent.value();
        step.appliedTransport = forward ? rail.transport : inverse.value();
        const auto composed = authority::checked_compose(step.appliedTransport, parent.composed);
        if (!composed.has_value()) return refuse(Reason::RailRouteRefused, vertex);
        BandReach next{parent.steps, composed.value()};
        next.steps.push_back(step);
        reach[child] = std::move(next);
        used[t] = true;
        progressed = true;
      }
    }
    for (const int band : meets) {
      if (reach.count(band) == 0U) return refuse(Reason::RailBandsNotConnected, vertex);
    }

    // Each skipped rail closes a cycle through the tree. Around a regular vertex the
    // loop must be the identity; around a singularity its rotation must be the one its index gives.
    int indexNumerator = 0;
    for (const authority::FieldSingularityFact &singularity : atlas->singularities()) {
      if (singularity.sourceVertex.index() == vertex) indexNumerator = singularity.indexNumerator;
    }
    const int expectedRotation = ((4 - indexNumerator) % 4 + 4) % 4;
    for (const std::size_t i : skippedRails) {
      const RailEvidence &rail = evidence[i];
      if (!railTree) {
        if (rail.transport != first.transport) {
          ++transportDifferences;
          if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) {
            std::cerr << "CLAUDE_TRIAL_RAIL_TRANSPORT_DIFF vertex=" << vertex
                      << " selectedQuarter=" << static_cast<int>(first.transport.rotation.value())
                      << " selectedShift=(" << first.transport.shift.x << "," << first.transport.shift.y
                      << ") otherQuarter=" << static_cast<int>(rail.transport.rotation.value())
                      << " otherShift=(" << rail.transport.shift.x << "," << rail.transport.shift.y << ")\n";
          }
        }
        continue;
      }
      const auto forwardLoop = authority::checked_compose(rail.transport, reach.at(rail.lowBand).composed);
      const auto backInverse = reach.at(rail.highBand).composed.checked_inverse();
      if (!forwardLoop.has_value() || !backInverse.has_value()) return refuse(Reason::RailRouteRefused, vertex);
      const auto loop = authority::checked_compose(backInverse.value(), forwardLoop.value());
      if (!loop.has_value()) return refuse(Reason::RailRouteRefused, vertex);
      const bool holonomyMatches =
          loop.value().shift.x == 0 && loop.value().shift.y == 0 &&
          static_cast<int>(loop.value().rotation.value()) == expectedRotation;
      if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) {
        std::cerr << "CLAUDE_TRIAL_RAIL_CYCLE vertex=" << vertex << " index=" << indexNumerator
                  << " loopQuarter=" << static_cast<int>(loop.value().rotation.value())
                  << " loopShift=(" << loop.value().shift.x << "," << loop.value().shift.y << ")"
                  << " matches=" << (holonomyMatches ? 1 : 0) << "\n";
      }
      if (!holonomyMatches) return refuse(Reason::RailCycleHolonomyMismatch, vertex);
    }

    const auto sourceSupport = result.vertexLineage[vertex].sourceSupport;
    if (!sourceSupport.has_value()) return refuse(Reason::RailRouteRefused, vertex);
    std::vector<SelectedRelationPathCertificate> certificates;
    for (const auto &[band, reached] : reach) {
      if (band == root || reached.steps.empty()) continue;
      SelectedRelationPathCertificate certificate;
      certificate.sourceSupport = sourceSupport;
      certificate.startChartComponent = reached.steps.front().fromChartComponent;
      certificate.endChartComponent = reached.steps.back().toChartComponent;
      certificate.startChart = reached.steps.front().fromChart;
      certificate.endChart = reached.steps.back().toChart;
      certificate.orderedSteps = reached.steps;
      certificate.composedTransport = reached.composed;
      certificates.push_back(std::move(certificate));
    }
    paths.emplace(vertex, std::move(certificates));
  }
'''
c = c[:a] + NEW + c[b:]

old_push = '''  for (auto &[vertex, certificate] : paths) {
    result.vertexLineage[vertex].selectedRelationPaths.push_back(std::move(certificate));
  }'''
assert c.count(old_push) == 1
c = c.replace(old_push, '''  for (auto &[vertex, certificates] : paths) {
    for (auto &certificate : certificates) {
      result.vertexLineage[vertex].selectedRelationPaths.push_back(std::move(certificate));
    }
  }''')
open(C, "w").write(c)
print("rail tree patch ok")
