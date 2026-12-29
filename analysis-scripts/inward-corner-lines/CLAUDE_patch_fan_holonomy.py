C = "src/geometry/AssembledQuadMeshGeometry.cpp"
s = open(C).read()
a = s.index("      const auto forwardLoop = authority::checked_compose(rail.transport, reach.at(rail.lowBand).composed);")
end_marker = "      if (!holonomyMatches) return refuse(Reason::RailCycleHolonomyMismatch, vertex);\n    }\n"
b = s.index(end_marker, a) + len(end_marker)
s = s[:a] + "    }\n" + s[b:]

fan = r'''    // SCRATCH TRIAL (rail tree): the fan of quads around the rail vertex, walked once. Its holonomy is the
    // composition of the transports across its band changes. A regular vertex needs the identity; a
    // singularity needs a quarter-turn rotation of its index, with either sign (the walk direction fixes it).
    if (railTree && !quadsAtVertex[vertex].empty()) {
      const std::size_t start = quadsAtVertex[vertex].front();
      std::size_t current = start;
      std::optional<std::size_t> entered;
      authority::GridAutomorphism holonomy = authority::GridAutomorphism::identity();
      bool closed = false;
      for (std::size_t steps = 0U; steps <= quadsAtVertex[vertex].size() && !closed; ++steps) {
        const auto &quad = result.quads[current];
        std::size_t position = 0U;
        while (position < 4U && static_cast<std::size_t>(quad[position]) != vertex) ++position;
        if (position == 4U) return refuse(Reason::RailRouteRefused, vertex);
        const std::size_t nextVertex = static_cast<std::size_t>(quad[(position + 1U) % 4U]);
        const std::size_t prevVertex = static_cast<std::size_t>(quad[(position + 3U) % 4U]);
        const std::size_t exitVertex = (entered.has_value() && *entered == nextVertex) ? prevVertex : nextVertex;
        const auto key = std::minmax(vertex, exitVertex);
        const auto found = quadsOfEdge.find(key);
        if (found == quadsOfEdge.end() || found->second.size() != 2U) return refuse(Reason::RailRouteRefused, vertex);
        const std::size_t following = found->second[0] == current ? found->second[1] : found->second[0];
        if (quadBand[following] != quadBand[current]) {
          const auto record = std::find_if(evidence.begin(), evidence.end(), [&](const RailEvidence &rail) {
            return std::minmax(rail.vertices[0], rail.vertices[1]) == key;
          });
          if (record == evidence.end()) return refuse(Reason::RailEdgeWithoutRecord, vertex);
          const bool forwardCross = record->lowBand == quadBand[current];
          const auto inverse = record->transport.checked_inverse();
          if (!forwardCross && !inverse.has_value()) return refuse(Reason::RailTransportInvalid, vertex);
          const auto applied = forwardCross ? record->transport : inverse.value();
          const auto composed = authority::checked_compose(applied, holonomy);
          if (!composed.has_value()) return refuse(Reason::RailRouteRefused, vertex);
          holonomy = composed.value();
        }
        entered = exitVertex;
        current = following;
        closed = current == start;
      }
      if (!closed) return refuse(Reason::RailRouteRefused, vertex);
      int fanIndex = 0;
      if (sourceVertex.has_value()) {
        for (const authority::FieldSingularityFact &singularity : atlas->singularities()) {
          if (singularity.sourceVertex == sourceVertex.value()) fanIndex = singularity.indexNumerator;
        }
      }
      const int plusRotation = ((fanIndex % 4) + 4) % 4;
      const int minusRotation = ((-fanIndex % 4) + 4) % 4;
      const int rotation = static_cast<int>(holonomy.rotation.value());
      const bool fanMatches = holonomy.shift.x == 0 && holonomy.shift.y == 0 &&
                              (fanIndex == 0 ? rotation == 0 : (rotation == plusRotation || rotation == minusRotation));
      if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) {
        std::cerr << "CLAUDE_TRIAL_RAIL_FAN vertex=" << vertex << " index=" << fanIndex
                  << " quads=" << quadsAtVertex[vertex].size() << " holonomyQuarter=" << rotation
                  << " shift=(" << holonomy.shift.x << "," << holonomy.shift.y << ") matches="
                  << (fanMatches ? 1 : 0) << "\n";
      }
      if (!fanMatches) return refuse(Reason::RailCycleHolonomyMismatch, vertex);
    }

'''
anchor = "    const auto sourceSupport = result.vertexLineage[vertex].sourceSupport;\n    if (!sourceSupport.has_value()) return refuse(Reason::RailRouteRefused, vertex);\n    std::vector<SelectedRelationPathCertificate> certificates;"
assert s.count(anchor) == 1, s.count(anchor)
s = s.replace(anchor, fan + anchor)
open(C, "w").write(s)
print("fan patch ok")
