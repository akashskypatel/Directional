#include <directional/geometry/RegionQuadMeshChain.h>
#include <cstdlib>
#include <iostream>

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <initializer_list>
#include <iostream>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <directional/geometry/FourSidedDiscQuadrangulation.h>
#include <directional/geometry/MeshComponents.h>

#include "RegionTrialSwitches.h"

namespace directional::geometry {
namespace {

using Stage = RegionQuadChainStage;

class ChainRun {
public:
  RegionQuadChainFailure refused_by_admission(const Stage stage,
                                              const StagedAdmissionRefusal &refusal) const {
    return RegionQuadChainFailure{stage, refusal, resource_admission_failure_name(refusal.failure),
                                  std::nullopt, completed_};
  }
  RegionQuadChainFailure failed(const Stage stage, const char *reason,
                                std::optional<authority::NetworkRegionId> region = {}) const {
    return RegionQuadChainFailure{stage, std::nullopt, reason, region, completed_};
  }
  void complete(const Stage stage) { completed_.push_back(stage); }

private:
  std::vector<Stage> completed_;
};

// Seam edges on hard rails. An output seam edge lies on a rail when its span is
// a network arc bound to a mandatory edge; the arc must be Mandatory and its
// source path must be exactly one source edge, the mandatory edge's own. Any
// other arc with a mandatory edge, or a missing one, is refused, typed.
enum class RailSeamFailure : std::uint8_t {
  ArcMissing,
  ArcNotMandatory,
  MandatoryEdgeMissing,
  SourcePathNotOneEdge,
  SourceEdgeMismatch,
};

const char *rail_seam_failure_name(const RailSeamFailure reason) {
  switch (reason) {
  case RailSeamFailure::ArcMissing:
    return "rail-seam-arc-missing";
  case RailSeamFailure::ArcNotMandatory:
    return "rail-seam-arc-not-mandatory";
  case RailSeamFailure::MandatoryEdgeMissing:
    return "rail-seam-mandatory-edge-missing";
  case RailSeamFailure::SourcePathNotOneEdge:
    return "rail-seam-source-path-not-one-edge";
  case RailSeamFailure::SourceEdgeMismatch:
    return "rail-seam-source-edge-mismatch";
  }
  return "rail-seam-unknown";
}

struct RailSeamScan {
  std::vector<RailSeamEdge> edges;
  std::optional<RailSeamFailure> failure;
};

RailSeamScan scan_rail_seam_edges(const GlobalTopologyPlan &topology,
                                  const FieldAlignedCurveNetwork &network,
                                  const AssembledQuadComplex &complex) {
  RailSeamScan scan;
  for (const AssembledSeamEdge &seam : complex.seamEdges) {
    const GlobalTopologyArc *arc = topology.find_arc(seam.span.network_arc());
    if (arc == nullptr) {
      scan.failure = RailSeamFailure::ArcMissing;
      return scan;
    }
    if (!arc->mandatoryEdge.has_value()) continue;
    if (arc->kind != GlobalTopologyArcKind::Mandatory) {
      scan.failure = RailSeamFailure::ArcNotMandatory;
      return scan;
    }
    const auto &mandatory = network.mandatory_edges();
    const auto found = std::find_if(mandatory.begin(), mandatory.end(),
                                    [&](const FieldAlignedMandatoryEdge &edge) {
                                      return edge.id == *arc->mandatoryEdge;
                                    });
    if (found == mandatory.end()) {
      scan.failure = RailSeamFailure::MandatoryEdgeMissing;
      return scan;
    }
    std::set<authority::SourceEdgeTopologyKey> sourceEdges;
    for (const authority::ExactSourceSupportPiece &piece : arc->sourcePath) {
      const auto *edge = std::get_if<authority::SourceEdgeSupport>(&piece.carrier);
      if (edge == nullptr) {
        scan.failure = RailSeamFailure::SourcePathNotOneEdge;
        return scan;
      }
      sourceEdges.insert(edge->edge);
    }
    if (sourceEdges.size() != 1U) {
      scan.failure = RailSeamFailure::SourcePathNotOneEdge;
      return scan;
    }
    if (*sourceEdges.begin() != found->sourceEdge) {
      scan.failure = RailSeamFailure::SourceEdgeMismatch;
      return scan;
    }
    scan.edges.push_back(RailSeamEdge{seam, found->rail, found->sourceEdge});
  }
  return scan;
}

// SCRATCH TRIAL census (CLAUDE_TRIAL_CENSUS): per rail and per arc counts, ordinal
// coverage and the records each vertex carries.
void print_rail_seam_census(const std::vector<RailSeamEdge> &rails,
                            const AssembledQuadComplex &complex) {
  std::map<std::size_t, std::size_t> perRail;
  std::map<authority::NetworkArcId, std::vector<std::size_t>> ordinalsOfArc;
  std::map<std::size_t, std::size_t> recordsOfVertex;
  std::size_t selfOwned = 0U;
  for (const RailSeamEdge &rail : rails) {
    ++perRail[rail.rail.index()];
    ordinalsOfArc[rail.seam.span.network_arc()].push_back(rail.seam.spanOrdinal);
    if (rail.seam.vertices[0] == rail.seam.vertices[1]) ++selfOwned;
    ++recordsOfVertex[rail.seam.vertices[0]];
    ++recordsOfVertex[rail.seam.vertices[1]];
  }
  std::size_t badArcs = 0U;
  for (auto &[arc, ordinals] : ordinalsOfArc) {
    (void)arc;
    std::sort(ordinals.begin(), ordinals.end());
    for (std::size_t i = 0U; i < ordinals.size(); ++i) {
      if (ordinals[i] != i) {
        ++badArcs;
        break;
      }
    }
  }
  std::map<std::size_t, std::size_t> histogram;
  for (const auto &[vertex, count] : recordsOfVertex) {
    (void)vertex;
    ++histogram[count];
  }
  std::cerr << "CLAUDE_TRIAL_CENSUS seamEdges=" << complex.seamEdges.size()
            << " railEdges=" << rails.size() << " selfOwned=" << selfOwned
            << " arcs=" << ordinalsOfArc.size() << " badOrdinalArcs=" << badArcs;
  for (const auto &[rail, count] : perRail) std::cerr << " rail" << rail << "=" << count;
  for (const auto &[count, vertices] : histogram) {
    std::cerr << " vertexRecords" << count << "=" << vertices;
  }
  std::cerr << "\n";
}

} // namespace

const char *region_quad_chain_stage_name(const RegionQuadChainStage stage) noexcept {
  switch (stage) {
  case Stage::Schedules:
    return "schedules";
  case Stage::CornerSides:
    return "corner-sides";
  case Stage::Fragments:
    return "fragments";
  case Stage::Triangulation:
    return "triangulation";
  case Stage::SquareMaps:
    return "square-maps";
  case Stage::Discs:
    return "discs";
  case Stage::QuadSupports:
    return "quad-supports";
  case Stage::Seams:
    return "seams";
  case Stage::Assembly:
    return "assembly";
  case Stage::Mesh:
    return "mesh";
  }
  return "unknown";
}

const char *region_quad_chain_outcome_kind_name(const RegionQuadChainOutcomeKind kind) noexcept {
  switch (kind) {
  case RegionQuadChainOutcomeKind::NotApplicable:
    return "not-applicable";
  case RegionQuadChainOutcomeKind::Rejected:
    return "rejected";
  }
  return "unknown";
}

RegionQuadChainOutcome classify_region_quad_chain_failure(
    const RegionQuadChainFailure &failure) noexcept {
  RegionQuadChainOutcome outcome{RegionQuadChainOutcomeKind::Rejected, failure.stage,
                                 failure.reason, failure.region, failure.admission};
  if (failure.admission.has_value() || failure.reason == nullptr) return outcome;
  const std::string_view reason(failure.reason);
  const auto declines = [&](const std::initializer_list<std::string_view> names) {
    for (const std::string_view name : names) {
      if (reason == name) return true;
    }
    return false;
  };
  bool domainDecline = false;
  switch (failure.stage) {
  case Stage::CornerSides:
    domainDecline = declines({"unsupported-arc-kind", "unsupported-contact-node",
                              "turning-not-four-quarter-turns"});
    break;
  case Stage::Triangulation:
    domainDecline = declines({"no-corner-sides"});
    break;
  case Stage::Discs:
    domainDecline = declines({"outside-construction-domain", "odd-boundary",
                              "non-positive-side", "side-beyond-size-bound"});
    break;
  default:
    break;
  }
  if (domainDecline) outcome.kind = RegionQuadChainOutcomeKind::NotApplicable;
  return outcome;
}

bool global_topology_is_closed(const GlobalTopologyPlan &topology) {
  std::map<authority::NetworkArcId, int> uses;
  for (const GlobalTopologyRegion &region : topology.regions()) {
    for (const GlobalTopologyOrientedArc &side : region.boundary) ++uses[side.arc];
  }
  return !uses.empty() && std::all_of(uses.begin(), uses.end(),
                                      [](const auto &entry) { return entry.second == 2; });
}

namespace {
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

bool baseline_balance_is_positive(const GlobalConformityBaselinePlan &baseline) {
  // The certificate lists only violated groups. A group it does not list already
  // balanced under its preferred counts, so an empty list is a solved balance.
  const auto &balances = baseline.certificate().sideBalances;
  const bool solved = std::all_of(balances.begin(), balances.end(), [](const auto &balance) {
    return balance.outcome == BaselineConformitySideBalanceOutcome::Solved;
  });
  const auto &schedule = baseline.schedule();
  return solved && !schedule.empty() &&
         std::all_of(schedule.begin(), schedule.end(),
                     [](const ConformityScheduleEntry &entry) { return entry.count > 0; });
}

bool has_infeasible_side_balance(
    const std::vector<BaselineConformitySideBalanceReceipt> &balances) {
  return std::any_of(balances.begin(), balances.end(), [](const auto &balance) {
    return balance.outcome == BaselineConformitySideBalanceOutcome::Infeasible;
  });
}

// The declared domain of the chain: a closed layout of one connected component
// whose every region has four corner sides, with a positive balance.
bool inside_region_quad_chain_domain(const GlobalTopologyPlan &topology,
                                     const FieldAlignedCurveNetwork &network,
                                     const GlobalConformityBaselinePlan &baseline) {
  if (std::getenv("CLAUDE_U2_STATS") != nullptr) {
    std::map<authority::NetworkArcId, GlobalTopologyArcKind> kindOf;
    for (const GlobalTopologyArc &arc : topology.arcs()) {
      kindOf.emplace(arc.id, arc.kind);
    }
    const std::vector<BaselineRegionCorners> chainFacts =
        region_boundary_corners(topology, network);
    std::cerr << "CLAUDE_U2 CHAIN closed=" << global_topology_is_closed(topology)
              << " balance=" << baseline_balance_is_positive(baseline) << '\n';
    for (const GlobalTopologyRegion &region : topology.regions()) {
      std::size_t mandatoryArcs = 0U;
      std::size_t traceArcs = 0U;
      std::size_t cutArcs = 0U;
      for (const GlobalTopologyOrientedArc &side : region.boundary) {
        const auto kind = kindOf.find(side.arc);
        if (kind == kindOf.end()) continue;
        if (kind->second == GlobalTopologyArcKind::Mandatory) ++mandatoryArcs;
        if (kind->second == GlobalTopologyArcKind::Trace) ++traceArcs;
        if (kind->second == GlobalTopologyArcKind::Cut) ++cutArcs;
      }
      std::size_t cornerCount = 0U;
      int turningSum = 0;
      for (const BaselineRegionCorners &facts : chainFacts) {
        if (!(facts.region == region.id)) continue;
        cornerCount = facts.corners.size();
        for (const BaselineRegionCorner &corner : facts.corners) {
          turningSum += 2 - corner.quarterTurns;
        }
      }
      std::cerr << "CLAUDE_U2 CHAIN region=" << region.id.index()
                << " walkArcs=" << region.boundary.size()
                << " mandatory=" << mandatoryArcs << " trace=" << traceArcs
                << " cut=" << cutArcs << " corners=" << cornerCount
                << " turning=" << turningSum << '\n';
    }
  }
  bool openRim = false;
  if (!global_topology_is_chainable(topology, network, openRim) ||
      !baseline_balance_is_positive(baseline)) {
    return false;
  }
  const auto &regions = topology.regions();
  std::vector<std::size_t> parent(regions.size());
  for (std::size_t r = 0U; r < parent.size(); ++r) parent[r] = r;
  const auto root = [&parent](std::size_t index) {
    while (parent[index] != index) index = parent[index];
    return index;
  };
  std::map<authority::NetworkArcId, std::size_t> firstRegionOfArc;
  for (std::size_t r = 0U; r < regions.size(); ++r) {
    for (const GlobalTopologyOrientedArc &side : regions[r].boundary) {
      const auto [found, inserted] = firstRegionOfArc.emplace(side.arc, r);
      if (!inserted) parent[root(r)] = root(found->second);
    }
  }
  std::size_t components = 0U;
  for (std::size_t r = 0U; r < parent.size(); ++r) {
    if (root(r) == r) ++components;
  }
  if (components != 1U) return false;
  // Four corners whose quarter turns sum to four, as the baseline's corner sides require.
  const std::vector<BaselineRegionCorners> facts = region_boundary_corners(topology, network);
  for (const GlobalTopologyRegion &region : regions) {
    const auto entry =
        std::find_if(facts.begin(), facts.end(), [&region](const BaselineRegionCorners &corners) {
          return corners.region == region.id;
        });
    if (entry == facts.end() || entry->corners.size() != 4U) return false;
    int turning = 0;
    for (const BaselineRegionCorner &corner : entry->corners) turning += 2 - corner.quarterTurns;
    if (turning != 4) return false;
  }
  return true;
}

RegionQuadChainResult build_region_quad_mesh(
    const Eigen::MatrixXd &sourceVertices, const Eigen::MatrixXi &sourceFaces,
    const SourceTopologyRegions &sourceAuthority, const FieldAlignedCurveNetwork &network,
    const GlobalTopologyPlan &topology, const GlobalConformityBaselinePlan &baseline,
    const QuadAssemblyResources &budget, const std::size_t separationWorkLimit,
    const std::set<authority::SourceEdgeTopologyKey> *hardFeatureEdges,
    const authority::FieldTransportAtlas *atlas) {
  ChainRun run;
  StagedResourceAdmission admission(budget);
  RegionQuadChainProducts products;

  auto schedules = build_region_boundary_schedules(topology, baseline);
  if (const auto *failure = std::get_if<RegionBoundaryScheduleFailure>(&schedules)) {
    return run.failed(Stage::Schedules, region_boundary_schedule_failure_reason_name(failure->reason),
                      failure->region);
  }
  products.schedules = std::get<std::vector<RegionBoundarySchedule>>(std::move(schedules));
  run.complete(Stage::Schedules);

  const RegionCornerSidesResult cornerSides =
      build_region_corner_sides(topology, network, products.schedules);
  if (const auto *failure = std::get_if<RegionCornerSidesFailure>(&cornerSides)) {
    return run.failed(Stage::CornerSides, region_corner_sides_failure_reason_name(failure->reason),
                      failure->region);
  }
  products.sides = std::get<std::vector<RegionCornerSides>>(cornerSides);
  run.complete(Stage::CornerSides);

  if (const auto refusal = admission.admit_fragments(
          static_cast<std::size_t>(sourceFaces.rows()), topology)) {
    return run.refused_by_admission(Stage::Fragments, *refusal);
  }
  auto fragments = build_region_fill_fragments(
      sourceFaces, static_cast<std::size_t>(sourceVertices.rows()), sourceAuthority, topology);
  if (const auto *failure = std::get_if<RegionFillFragmentsFailure>(&fragments)) {
    return run.failed(Stage::Fragments, region_fill_fragments_failure_reason_name(failure->reason),
                      failure->region);
  }
  products.domains = std::get<std::vector<RegionFillDomain>>(std::move(fragments));
  run.complete(Stage::Fragments);

  if (const auto refusal = admission.admit_triangulation(topology, baseline, products.schedules,
                                                         products.sides, products.domains)) {
    return run.refused_by_admission(Stage::Triangulation, *refusal);
  }
  for (auto &result : triangulate_region_fill_domains(topology, baseline, products.schedules,
                                                      cornerSides, products.domains)) {
    if (const auto *failure = std::get_if<RegionFillTriangulationFailure>(&result)) {
      return run.failed(Stage::Triangulation,
                        region_fill_triangulation_failure_reason_name(failure->reason),
                        failure->region);
    }
    products.triangulations.push_back(std::get<RegionFillTriangulation>(std::move(result)));
  }
  run.complete(Stage::Triangulation);

  // The region quad path embeds every disc: the quad support locates the
  // embedding's positions.
  constexpr bool embedded = true;
  if (const auto refusal =
          admission.admit_aggregate(products.sides, products.triangulations, embedded)) {
    return run.refused_by_admission(Stage::SquareMaps, *refusal);
  }
  for (std::size_t r = 0U; r < products.triangulations.size(); ++r) {
    auto map = map_region_to_unit_square(products.schedules[r], products.sides[r],
                                         products.triangulations[r], sourceVertices);
    if (const auto *failure = std::get_if<RegionSquareMapFailure>(&map)) {
      return run.failed(Stage::SquareMaps, region_square_map_failure_reason_name(failure->reason),
                        failure->region);
    }
    products.maps.push_back(std::get<RegionSquareMap>(std::move(map)));
  }
  run.complete(Stage::SquareMaps);

  for (const RegionCornerSides &sides : products.sides) {
    std::array<std::size_t, 4> counts{};
    if (sides.sides.size() != 4U) return run.failed(Stage::Discs, "input-mismatch", sides.region);
    for (std::size_t k = 0U; k < 4U; ++k) {
      const auto count = sides.sides[k].count.to_size();
      if (!count) return run.failed(Stage::Discs, "count-overflow", sides.region);
      counts[k] = *count;
    }
    auto disc = embed_four_sided_disc_in_unit_square(counts);
    if (const auto *failure = std::get_if<FourSidedDiscQuadrangulationFailure>(&disc)) {
      return run.failed(Stage::Discs, four_sided_disc_quadrangulation_failure_name(*failure),
                        sides.region);
    }
    products.discs.push_back(std::get<EmbeddedFourSidedDisc>(std::move(disc)));
  }
  run.complete(Stage::Discs);

  // SCRATCH PRINT-ONLY (CLAUDE_TRIAL_QUAD_ALL=1): keep going over the regions to report every failing one; the
  // first failure is returned after the loop, as the unmodified loop returns it.
  const bool printAllRegions = region_trial::corner_report() && std::getenv("CLAUDE_TRIAL_QUAD_ALL") != nullptr;
  std::optional<QuadVertexSupportFailure> firstLift;
  for (std::size_t r = 0U; r < products.triangulations.size(); ++r) {
    auto support = locate_region_quad_vertices(
        topology, baseline, products.schedules[r], products.sides[r], products.triangulations[r],
        products.maps[r], products.discs[r], kRegionQuadSupportWorkLimit,
        kQuadAssemblyResourceBudget, &sourceVertices, &sourceFaces);
    if (const auto *failure = std::get_if<QuadVertexSupportFailure>(&support)) {
      return run.failed(Stage::QuadSupports,
                        quad_vertex_support_failure_reason_name(failure->reason), failure->region);
    }
    // SCRATCH TRIAL: region-side faces for boundary-only quads, behind the rail switch only.
    const RegionFillTriangulation *const trialFill =
        region_trial::rail_and_cut_corner_facts() ? &products.triangulations[r] : nullptr;
    if (printAllRegions && std::getenv("CLAUDE_TRIAL_SPAN_DUMP") != nullptr) {
      for (const auto &side : products.schedules[r].sides) {
        std::cout << "CLAUDE_SIDE region=" << r << " arc=" << side.span.network_arc().index()
                  << " spanCount=" << side.spanCount.to_string() << " alongSpan=" << (side.alongSpan ? 1 : 0)
                  << " chainOrdinal=" << side.chainOrdinal << "\n";
      }
    }
    if (const auto lift = certify_region_quad_lift(std::get<RegionQuadSupport>(support),
                                                   sourceVertices, sourceFaces, sourceAuthority,
                                                   kRegionQuadSupportWorkLimit, trialFill)) {
      if (!printAllRegions) {
        return run.failed(Stage::QuadSupports, quad_vertex_support_failure_reason_name(lift->reason),
                          lift->region);
      }
      std::cout << "CLAUDE_REGION_FAIL region=" << (lift->region ? static_cast<long long>(lift->region->index()) : -1LL) << " reason="
                << quad_vertex_support_failure_reason_name(lift->reason) << "\n";
      if (!firstLift) firstLift = lift;
      continue;
    }
    products.supports.push_back(std::get<RegionQuadSupport>(std::move(support)));
  }
  if (firstLift) {
    return run.failed(Stage::QuadSupports, quad_vertex_support_failure_reason_name(firstLift->reason),
                      firstLift->region);
  }
  run.complete(Stage::QuadSupports);

  if (const auto refusal = admission.admit_seams_and_mesh(topology, products.schedules,
                                                          products.sides, products.supports)) {
    return run.refused_by_admission(Stage::Seams, *refusal);
  }
  auto seams =
      certify_seam_reciprocity(topology, products.schedules, products.sides, products.supports);
  if (const auto *failure = std::get_if<SeamReciprocityFailure>(&seams)) {
    return run.failed(Stage::Seams, seam_reciprocity_failure_reason_name(failure->reason),
                      failure->region);
  }
  products.seams = std::get<std::vector<CertifiedSeam>>(std::move(seams));
  run.complete(Stage::Seams);

  auto assembled = assemble_certified_quad_complex(topology, products.schedules, products.sides,
                                                   products.supports, products.seams);
  if (const auto *failure = std::get_if<QuadComplexAssemblyFailure>(&assembled)) {
    return run.failed(Stage::Assembly, quad_complex_assembly_failure_reason_name(failure->reason),
                      failure->region);
  }
  products.complex = std::get<AssembledQuadComplex>(std::move(assembled));
  run.complete(Stage::Assembly);
  // SCRATCH TRIAL: rail seam edges exist only behind the rail switch (hardFeatureEdges).
  std::vector<RailSeamEdge> railSeams;
  if (hardFeatureEdges != nullptr) {
    RailSeamScan scan = scan_rail_seam_edges(topology, network, products.complex);
    if (scan.failure.has_value()) {
      return run.failed(Stage::Mesh, rail_seam_failure_name(*scan.failure));
    }
    if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) {
      print_rail_seam_census(scan.edges, products.complex);
    }
    railSeams = std::move(scan.edges);
  }
  // SCRATCH TRIAL FAULT INJECTION (typed-refusal cases only; never product code, never set by the trial script).
  if (const char *mutate = std::getenv("CLAUDE_TRIAL_MUTATE"); mutate != nullptr && !railSeams.empty()) {
    const std::string kind = mutate;
    if (kind == "drop_record") {
      railSeams.pop_back();
    } else if (kind == "no_records") {
      railSeams.clear();
    } else if (kind == "one_owner") {
      railSeams.front().seam.vertices[1] = railSeams.front().seam.vertices[0];
    } else if (kind == "band") {
      railSeams.front().seam.quadSides[1].first = railSeams.front().seam.quadSides[0].first;
    } else if (kind == "ordinal_gap") {
      const auto arc = railSeams.front().seam.span.network_arc();
      for (RailSeamEdge &rail : railSeams) {
        if (rail.seam.span.network_arc() == arc) rail.seam.spanOrdinal = 0U;
      }
    }
    std::cerr << "CLAUDE_TRIAL_MUTATE applied=" << kind << " records=" << railSeams.size() << "\n";
  }

  auto mesh = assembled_quad_mesh(products.complex, sourceVertices);
  if (!mesh) return run.failed(Stage::Mesh, "mesh-unavailable");
  if (const auto separation = certify_region_quad_separation(*mesh, products.complex,
                                                             products.supports,
                                                             separationWorkLimit)) {
    return run.failed(Stage::Mesh, region_quad_separation_failure_reason_name(separation->reason),
                      separation->region);
  }
  auto quadLineageMesh = assembled_mesh_quad_lineage(*mesh, products.complex, products.supports);
  if (const auto *failure = std::get_if<AssembledMeshQuadLineageFailure>(&quadLineageMesh)) {
    return run.failed(Stage::Mesh, assembled_mesh_quad_lineage_failure_reason_name(failure->reason),
                      failure->region);
  }
  auto lineageMesh =
      assembled_mesh_source_provenance(std::get<PureQuadMesh>(quadLineageMesh), products.complex,
                                       sourceVertices, sourceFaces, sourceAuthority, hardFeatureEdges,
                                       hardFeatureEdges != nullptr ? &railSeams : nullptr, atlas);
  if (const auto *failure = std::get_if<AssembledMeshProvenanceFailure>(&lineageMesh)) {
    return run.failed(Stage::Mesh, assembled_mesh_provenance_failure_reason_name(failure->reason));
  }
  auto hashedMesh = assembled_mesh_face_cycle_hashes(std::get<PureQuadMesh>(lineageMesh));
  if (const auto *failure = std::get_if<AssembledMeshFaceCycleHashFailure>(&hashedMesh)) {
    return run.failed(Stage::Mesh,
                      assembled_mesh_face_cycle_hash_failure_reason_name(failure->reason));
  }
  products.mesh = std::get<PureQuadMesh>(std::move(hashedMesh));
  products.admitted = admission.admitted();
  return products;
}

std::optional<SurfaceCellComplexCompletionResult> region_quad_chain_completion(
    const RegionQuadChainResult &chain,
    const std::vector<authority::SourceEdgeTopologyKey> *sourceRimEdges) {
  const auto reject = [](const std::string &detail) {
    SurfaceCellComplexCompletionFailure failure;
    failure.kind = SurfaceCellComplexCompletionFailureKind::PatchCompletionRejected;
    failure.detail = "region-quad-chain/" + detail;
    return SurfaceCellComplexCompletionResult::rejected(SurfaceCellComplexCompletionEvidence{},
                                                        std::move(failure));
  };
  if (const auto *failure = std::get_if<RegionQuadChainFailure>(&chain)) {
    if (classify_region_quad_chain_failure(*failure).kind ==
        RegionQuadChainOutcomeKind::NotApplicable) {
      return std::nullopt;
    }
    const std::string reason =
        failure->reason != nullptr ? failure->reason : "admission-refused";
    return reject(std::string(region_quad_chain_stage_name(failure->stage)) + "/" + reason);
  }
  const PureQuadMesh &mesh = std::get<RegionQuadChainProducts>(chain).mesh;
  Eigen::MatrixXi triangles(static_cast<Eigen::Index>(2U * mesh.quads.size()), 3);
  for (std::size_t q = 0U; q < mesh.quads.size(); ++q) {
    const std::vector<int> &quad = mesh.quads[q];
    const auto row = static_cast<Eigen::Index>(2U * q);
    triangles.row(row) << quad[0], quad[1], quad[2];
    triangles.row(row + 1) << quad[0], quad[2], quad[3];
  }
  const std::size_t components = face_connected_components(triangles).size();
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
  }
  SurfaceCellComplexCompletionEvidence evidence;
  evidence.attemptedPatches = 1;
  evidence.failedPatches = 0;
  SurfaceCellComplexCompletionProduct product;
  product.completedPatches = {mesh};
  product.assembly.success = true;
  product.assembly.mesh = mesh;
  product.assembly.connectedComponents = 1;
  product.assembly.boundaryLoopCount = boundaryLoops;
  product.assembly.eulerCharacteristic = pure_quad_detail::mesh_euler_characteristic(mesh.quads);
  return SurfaceCellComplexCompletionResult::produced(std::move(evidence), std::move(product));
}

} // namespace directional::geometry
