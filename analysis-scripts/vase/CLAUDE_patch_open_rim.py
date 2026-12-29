#!/usr/bin/env python3
"""CLAUDE_patch_open_rim.py (scratch only). Applies the open-rim chain change to the combined copy with exact-match
asserts: plan (a) gate (source Boundary rail arcs used once), plan (c) rim check, plan (e) loop count, and the pipeline
order (open-rim chain only after ordinary completion refuses). The closed path and the default (switch off) are unchanged."""
import sys
ROOT = "/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_vase_region/src"
H = ROOT + "/include/directional/geometry/RegionQuadMeshChain.h"
C = ROOT + "/src/geometry/RegionQuadMeshChain.cpp"
P = ROOT + "/src/pipeline/RemeshPipeline.cpp"

def patch(path, pairs):
    text = open(path).read()
    for old, new in pairs:
        n = text.count(old)
        assert n == 1, f"{path}: expected 1 match, found {n}: {old[:70]!r}"
        text = text.replace(old, new)
    open(path, "w").write(text)
    print("patched", path, len(pairs))

patch(H, [
("[[nodiscard]] bool global_topology_is_closed(const GlobalTopologyPlan &topology);",
"""[[nodiscard]] bool global_topology_is_closed(const GlobalTopologyPlan &topology);
// SCRATCH OPEN RIM (CLAUDE_OPEN_RIM_CHAIN=1): every arc used twice, or used once as a Mandatory arc on a source
// Boundary rail (openRim is then true). See RegionQuadMeshChain.cpp.
[[nodiscard]] bool global_topology_is_chainable(const GlobalTopologyPlan &topology,
                                                const FieldAlignedCurveNetwork &network,
                                                bool &openRim);
// SCRATCH OPEN RIM: the source edges of the Boundary rails, in network order.
[[nodiscard]] std::vector<authority::SourceEdgeTopologyKey> source_rim_edges(
    const FieldAlignedCurveNetwork &network);"""),
("region_quad_chain_completion(const RegionQuadChainResult &chain);",
"""region_quad_chain_completion(
    const RegionQuadChainResult &chain,
    const std::vector<authority::SourceEdgeTopologyKey> *sourceRimEdges = nullptr);"""),
])

patch(C, [
("bool baseline_balance_is_positive(const GlobalConformityBaselinePlan &baseline) {",
"""namespace {
// SCRATCH OPEN RIM: switch CLAUDE_OPEN_RIM_CHAIN exactly "1".
bool open_rim_switch_on() {
  const char *value = std::getenv("CLAUDE_OPEN_RIM_CHAIN");
  return value != nullptr && std::string(value) == "1";
}

// A Mandatory arc whose network edge is a Boundary rail: a source boundary edge (its barrier is SourceBoundary).
bool arc_is_source_rim(const GlobalTopologyArc &arc, const FieldAlignedCurveNetwork &network) {
  if (arc.kind != GlobalTopologyArcKind::Mandatory || !arc.mandatoryEdge) return false;
  for (const FieldAlignedMandatoryEdge &edge : network.mandatory_edges()) {
    if (edge.id == *arc.mandatoryEdge) return edge.kind == SurfaceCellRailKind::Boundary;
  }
  return false;
}

// An exact point lies on a source edge when it is one of its vertices or an edge point of that edge.
bool point_on_rim_edge(const authority::ExactSourcePoint &point,
                       const authority::SourceEdgeTopologyKey &edge) {
  if (const auto *vertex = std::get_if<authority::SourceVertexId>(&point)) {
    return *vertex == edge.first() || *vertex == edge.second();
  }
  if (const auto *inside = std::get_if<authority::ExactSourceEdgePoint>(&point)) {
    return inside->edge == edge;
  }
  return false;
}

// Every boundary edge lies on one source rim edge (both ends on it), and every rim edge has one.
bool boundary_is_source_rim(const std::set<std::pair<int, int>> &boundary,
                            const std::vector<AssembledVertex> &vertices,
                            const std::vector<authority::SourceEdgeTopologyKey> &rim) {
  std::vector<std::size_t> covered(rim.size(), 0U);
  for (const auto &[a, b] : boundary) {
    if (a < 0 || b < 0 || static_cast<std::size_t>(a) >= vertices.size() ||
        static_cast<std::size_t>(b) >= vertices.size()) {
      return false;
    }
    const authority::ExactSourcePoint &pa = vertices[static_cast<std::size_t>(a)].point;
    const authority::ExactSourcePoint &pb = vertices[static_cast<std::size_t>(b)].point;
    bool found = false;
    for (std::size_t k = 0U; k < rim.size() && !found; ++k) {
      if (point_on_rim_edge(pa, rim[k]) && point_on_rim_edge(pb, rim[k])) {
        ++covered[k];
        found = true;
      }
    }
    if (!found) return false;
  }
  return std::all_of(covered.begin(), covered.end(), [](std::size_t n) { return n > 0U; });
}

// Loops of a boundary in which every vertex has exactly two boundary edges; -1 otherwise.
int boundary_loop_count(const std::set<std::pair<int, int>> &boundary) {
  std::map<int, std::vector<int>> adjacency;
  for (const auto &[a, b] : boundary) {
    adjacency[a].push_back(b);
    adjacency[b].push_back(a);
  }
  for (const auto &entry : adjacency) {
    if (entry.second.size() != 2U) return -1;
  }
  std::set<int> seen;
  int loops = 0;
  for (const auto &entry : adjacency) {
    if (!seen.insert(entry.first).second) continue;
    ++loops;
    std::vector<int> stack{entry.first};
    while (!stack.empty()) {
      const int v = stack.back();
      stack.pop_back();
      for (const int w : adjacency[v]) {
        if (seen.insert(w).second) stack.push_back(w);
      }
    }
  }
  return loops;
}
} // namespace

bool global_topology_is_chainable(const GlobalTopologyPlan &topology,
                                  const FieldAlignedCurveNetwork &network, bool &openRim) {
  openRim = false;
  std::map<authority::NetworkArcId, int> uses;
  for (const GlobalTopologyRegion &region : topology.regions()) {
    for (const GlobalTopologyOrientedArc &side : region.boundary) ++uses[side.arc];
  }
  if (uses.empty()) return false;
  for (const auto &[arcId, count] : uses) {
    if (count == 2) continue;
    const GlobalTopologyArc *arc = topology.find_arc(arcId);
    if (count == 1 && open_rim_switch_on() && arc != nullptr && arc_is_source_rim(*arc, network)) {
      openRim = true;
      continue;
    }
    return false;
  }
  return true;
}

std::vector<authority::SourceEdgeTopologyKey> source_rim_edges(
    const FieldAlignedCurveNetwork &network) {
  std::vector<authority::SourceEdgeTopologyKey> rim;
  for (const FieldAlignedMandatoryEdge &edge : network.mandatory_edges()) {
    if (edge.kind == SurfaceCellRailKind::Boundary) rim.push_back(edge.sourceEdge);
  }
  return rim;
}

bool baseline_balance_is_positive(const GlobalConformityBaselinePlan &baseline) {"""),
("  if (!global_topology_is_closed(topology) || !baseline_balance_is_positive(baseline)) {",
"""  bool openRim = false;
  if (!global_topology_is_chainable(topology, network, openRim) ||
      !baseline_balance_is_positive(baseline)) {"""),
("std::optional<SurfaceCellComplexCompletionResult> region_quad_chain_completion(\n    const RegionQuadChainResult &chain) {",
"std::optional<SurfaceCellComplexCompletionResult> region_quad_chain_completion(\n    const RegionQuadChainResult &chain,\n    const std::vector<authority::SourceEdgeTopologyKey> *sourceRimEdges) {"),
("""  const std::size_t components = face_connected_components(triangles).size();
  if (components != 1U || !pure_quad_detail::boundary_edges(mesh.quads).empty()) {
    return reject("mesh/not-closed-single-component");
  }""",
"""  const std::size_t components = face_connected_components(triangles).size();
  if (components != 1U) return reject("mesh/not-closed-single-component");
  // SCRATCH OPEN RIM: a boundary is accepted only as the source rim, and it is counted as loops.
  const std::set<std::pair<int, int>> boundary = pure_quad_detail::boundary_edges(mesh.quads);
  int boundaryLoops = 0;
  if (!boundary.empty()) {
    if (sourceRimEdges == nullptr) return reject("mesh/not-closed-single-component");
    if (!boundary_is_source_rim(boundary, std::get<RegionQuadChainProducts>(chain).complex.vertices,
                                *sourceRimEdges)) {
      return reject("mesh/boundary-not-source-rim");
    }
    boundaryLoops = boundary_loop_count(boundary);
    if (boundaryLoops < 1) return reject("mesh/boundary-not-simple-loops");
  }"""),
("  product.assembly.boundaryLoopCount = 0;", "  product.assembly.boundaryLoopCount = boundaryLoops;"),
])

text = open(P).read()
start_marker = "      // The region quad chain is offered before ordinary completion, and only\n"
end_marker = ("        completionResult = geometry::complete_surface_cell_complex(\n"
              "            std::move(completionComplex), meshWhole.V, meshWhole.F,\n"
              "            completionOptions);\n      }\n")
assert text.count(start_marker) == 1, text.count(start_marker)
s = text.index(start_marker)
e = text.index(end_marker, s) + len(end_marker)
assert text.count(end_marker) == 1
new_block = """      // The region quad chain is offered before ordinary completion inside its closed domain. Under
      // CLAUDE_OPEN_RIM_CHAIN=1 an open-rim domain is offered only after ordinary completion refuses,
      // so the shapes that ordinary completion produces keep their output (SCRATCH OPEN RIM).
      const auto runRegionQuadChain = [&]() {
        // SCRATCH TRIAL: hard-feature edges reach the provenance closure only behind the rail switch.
        const bool trialRailEdges = geometry::region_trial::rail_and_cut_corner_facts();
        bool openRim = false;
        geometry::global_topology_is_chainable(*globalTopologyPlanProduct,
                                               *fieldAlignedNetworkProduct, openRim);
        const std::vector<authority::SourceEdgeTopologyKey> sourceRim =
            openRim ? geometry::source_rim_edges(*fieldAlignedNetworkProduct)
                    : std::vector<authority::SourceEdgeTopologyKey>{};
        return geometry::region_quad_chain_completion(
            geometry::build_region_quad_mesh(
                meshWhole.V, meshWhole.F, *sourceTopologyRegionsProduct,
                *fieldAlignedNetworkProduct, *globalTopologyPlanProduct,
                *globalConformityBaselineProduct, geometry::kQuadAssemblyResourceBudget,
                geometry::kRegionQuadSupportWorkLimit,
                trialRailEdges ? &hardFeatureRailEdges : nullptr,
                trialRailEdges && fieldTransportAtlasProduct ? &*fieldTransportAtlasProduct
                                                             : nullptr),
            openRim ? &sourceRim : nullptr);
      };
      std::optional<geometry::SurfaceCellComplexCompletionResult> chainCompletion;
      const bool chainDomain =
          sourceTopologyRegionsProduct && fieldAlignedNetworkProduct &&
          globalTopologyPlanProduct && globalConformityBaselineProduct &&
          geometry::inside_region_quad_chain_domain(
              *globalTopologyPlanProduct, *fieldAlignedNetworkProduct,
              *globalConformityBaselineProduct);
      bool openRimDomain = false;
      if (chainDomain) {
        geometry::global_topology_is_chainable(*globalTopologyPlanProduct,
                                               *fieldAlignedNetworkProduct, openRimDomain);
      }
      if (chainDomain && !openRimDomain) chainCompletion = runRegionQuadChain();
      if (chainCompletion) {
        if (chainCompletion->is_produced()) {
          result.diagnostics.surfaceCellAuthoritativeProducerDisposition =
              "region-quad-chain";
          completionProvenanceIsExact = true;
        }
        completionResult = std::move(*chainCompletion);
      } else {
        completionResult = geometry::complete_surface_cell_complex(
            std::move(completionComplex), meshWhole.V, meshWhole.F,
            completionOptions);
        if (chainDomain && openRimDomain && !completionResult.is_produced()) {
          chainCompletion = runRegionQuadChain();
          if (chainCompletion) {
            if (chainCompletion->is_produced()) {
              result.diagnostics.surfaceCellAuthoritativeProducerDisposition =
                  "region-quad-chain";
              completionProvenanceIsExact = true;
            }
            completionResult = std::move(*chainCompletion);
          }
        }
      }
"""
text = text[:s] + new_block + text[e:]
open(P, "w").write(text)
print("patched", P, "block replaced")
