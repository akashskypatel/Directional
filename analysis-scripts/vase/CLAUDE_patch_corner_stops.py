# CLAUDE_patch_corner_stops.py (scratch, round 17 task 2 fix): every region corner is a chain stop.
# Producer: stops = existing stops plus the node at each region corner (entry node of the corner's boundary side).
# Validator: derives the same corner nodes from its topology and input facts and checks that each is a recorded stop.
import sys
root = sys.argv[1]

def patch(relpath, edits):
    path = root + "/" + relpath
    text = open(path).read()
    for old, new in edits:
        assert text.count(old) == 1, (relpath, text.count(old), old[:90])
        text = text.replace(old, new)
    open(path, "w").write(text)
    print("CLAUDE_PATCHED", relpath)

patch("src/geometry/GlobalConformityBaseline.cpp", [
("""} // namespace

std::optional<GlobalConformityBaselineInput>
make_chained_global_conformity_baseline_input(
""",
"""// SCRATCH (round 17): the node at which each region corner sits, the entry node of the boundary side that carries it. A
// chain may not pass through such a node, so every region corner ends a chain. Nullopt when a corner names no side.
std::optional<std::set<authority::NetworkNodeId>> region_corner_stop_nodes(
    const GlobalTopologyPlan &topology, const FieldAlignedCurveNetwork &network) {
  std::set<authority::NetworkNodeId> nodes;
  for (const BaselineRegionCorners &facts : region_boundary_corners(topology, network)) {
    const auto region = std::find_if(topology.regions().begin(), topology.regions().end(),
                                     [&](const GlobalTopologyRegion &candidate) {
                                       return candidate.id == facts.region;
                                     });
    if (region == topology.regions().end()) return std::nullopt;
    for (const BaselineRegionCorner &corner : facts.corners) {
      if (corner.boundaryOrdinal >= region->boundary.size()) return std::nullopt;
      const GlobalTopologyOrientedArc &side = region->boundary[corner.boundaryOrdinal];
      const GlobalTopologyArc *arc = topology.find_arc(side.arc);
      if (arc == nullptr) return std::nullopt;
      nodes.insert(side.orientation == authority::Orientation::Forward ? arc->firstNode : arc->secondNode);
    }
  }
  return nodes;
}
} // namespace

std::optional<GlobalConformityBaselineInput>
make_chained_global_conformity_baseline_input(
"""),
("""  const auto chainStops = global_conformity_baseline_detail::derive_mandatory_chain_stop_nodes(
      network.nodes(), network.singularity_ports(), network.mandatory_edges(), featureCurves,
      fieldCornerVertices);
""",
"""  auto chainStops = global_conformity_baseline_detail::derive_mandatory_chain_stop_nodes(
      network.nodes(), network.singularity_ports(), network.mandatory_edges(), featureCurves,
      fieldCornerVertices);
  const auto cornerStops = region_corner_stop_nodes(topology, network);  // SCRATCH (round 17)
  if (!cornerStops) return std::nullopt;
  chainStops.insert(cornerStops->begin(), cornerStops->end());
"""),
])

patch("src/geometry/GlobalConformityBaselineValidator.cpp", [
("""std::optional<GlobalConformityPlanError> chain_partition_error(
    const GlobalTopologyPlan &topology, const FieldAlignedCurveNetwork &network,
    const GlobalConformityBaselineInput &input) {
""",
"""// SCRATCH (round 17): every region corner of the input names a side whose entry node is a recorded chain stop.
std::optional<GlobalConformityPlanError> chain_corner_stop_error(const GlobalTopologyPlan &topology,
                                                                 const GlobalConformityBaselineInput &input) {
  const std::set<authority::NetworkNodeId> stops(input.chainStops.begin(), input.chainStops.end());
  for (const BaselineRegionCorners &facts : input.regionCorners) {
    const auto region = std::find_if(topology.regions().begin(), topology.regions().end(),
                                     [&](const GlobalTopologyRegion &candidate) {
                                       return candidate.id == facts.region;
                                     });
    if (region == topology.regions().end()) return validation_error("region corner names an unknown region");
    for (const BaselineRegionCorner &corner : facts.corners) {
      if (corner.boundaryOrdinal >= region->boundary.size()) {
        return validation_error("region corner ordinal is out of the boundary");
      }
      const GlobalTopologyOrientedArc &side = region->boundary[corner.boundaryOrdinal];
      const GlobalTopologyArc *arc = topology.find_arc(side.arc);
      if (arc == nullptr) return validation_error("region corner side is not a topology arc");
      const auto node = side.orientation == authority::Orientation::Forward ? arc->firstNode : arc->secondNode;
      if (stops.count(node) == 0U) return validation_error("region corner is not a chain stop");
    }
  }
  return std::nullopt;
}

std::optional<GlobalConformityPlanError> chain_partition_error(
    const GlobalTopologyPlan &topology, const FieldAlignedCurveNetwork &network,
    const GlobalConformityBaselineInput &input) {
  if (const auto error = chain_corner_stop_error(topology, input)) return error;
"""),
])
print("CLAUDE_CORNER_STOPS_PATCH_OK")
