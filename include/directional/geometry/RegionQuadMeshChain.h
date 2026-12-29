// This file is part of Directional, a library for directional field processing.
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#pragma once

#ifndef DIRECTIONAL_GEOMETRY_REGION_QUAD_MESH_CHAIN_H
#define DIRECTIONAL_GEOMETRY_REGION_QUAD_MESH_CHAIN_H

#include <cstdint>
#include <optional>
#include <set>
#include <variant>
#include <vector>

#include <Eigen/Core>
#include <directional/geometry/AssembledQuadMeshGeometry.h>
#include <directional/geometry/CertifiedQuadComplexAssembly.h>
#include <directional/geometry/GlobalConformityBaseline.h>
#include <directional/geometry/GlobalTopologyPlan.h>
#include <directional/geometry/PatchDescriptor.h>
#include <directional/geometry/QuadAssemblyResourceAdmission.h>
#include <directional/geometry/RegionFillFragments.h>
#include <directional/geometry/RegionFillTriangulation.h>
#include <directional/geometry/RegionQuadSupport.h>
#include <directional/geometry/RegionSquareMap.h>
#include <directional/geometry/SeamReciprocityCertificate.h>
#include <directional/geometry/SourceTopologyRegions.h>

namespace directional::geometry {

/** The stages of the region quad chain, in the order they run. */
enum class RegionQuadChainStage : std::uint8_t {
  Schedules = 0,
  CornerSides = 1,
  Fragments = 2,
  Triangulation = 3,
  SquareMaps = 4,
  Discs = 5,
  QuadSupports = 6,
  Seams = 7,
  Assembly = 8,
  Mesh = 9,
};

[[nodiscard]] const char *region_quad_chain_stage_name(RegionQuadChainStage stage) noexcept;

/** Every product of a completed chain, and the resources it admitted. */
struct RegionQuadChainProducts {
  std::vector<RegionBoundarySchedule> schedules;
  std::vector<RegionCornerSides> sides;
  std::vector<RegionFillDomain> domains;
  std::vector<RegionFillTriangulation> triangulations;
  std::vector<RegionSquareMap> maps;
  std::vector<EmbeddedFourSidedDisc> discs;
  std::vector<RegionQuadSupport> supports;
  std::vector<CertifiedSeam> seams;
  AssembledQuadComplex complex;
  PureQuadMesh mesh;
  QuadAssemblyResources admitted;
};

/**
 * Why the chain stopped: the stage that did not run or did not complete;
 * when the summed admission refused it, that refusal (the stage then never
 * ran); otherwise the stage's own failure name and region. `completed` lists
 * the stages that ran to completion, in order.
 */
struct RegionQuadChainFailure {
  RegionQuadChainStage stage = RegionQuadChainStage::Schedules;
  std::optional<StagedAdmissionRefusal> admission;
  const char *reason = "";
  std::optional<authority::NetworkRegionId> region;
  std::vector<RegionQuadChainStage> completed;
};

using RegionQuadChainResult = std::variant<RegionQuadChainProducts, RegionQuadChainFailure>;

/** The closed producer outcome a chain failure maps to (DESIGN §6.5): a
 *  domain decline lets a dispatcher try the next declared producer; anything
 *  else is terminal. */
enum class RegionQuadChainOutcomeKind : std::uint8_t {
  NotApplicable = 0,
  Rejected = 1,
};

[[nodiscard]] const char *region_quad_chain_outcome_kind_name(
    RegionQuadChainOutcomeKind kind) noexcept;

/** A chain failure's outcome, keeping the failure's stage, reason, region
 *  and admission refusal. */
struct RegionQuadChainOutcome {
  RegionQuadChainOutcomeKind kind = RegionQuadChainOutcomeKind::Rejected;
  RegionQuadChainStage stage = RegionQuadChainStage::Schedules;
  const char *reason = "";
  std::optional<authority::NetworkRegionId> region;
  std::optional<StagedAdmissionRefusal> admission;
};

/**
 * Classifies a chain failure. NotApplicable exactly for the chain's domain
 * declines: at CornerSides "unsupported-arc-kind", "unsupported-contact-node"
 * and "turning-not-four-quarter-turns"; at Triangulation "no-corner-sides";
 * at Discs "outside-construction-domain", "odd-boundary", "non-positive-side"
 * and "side-beyond-size-bound". Every other failure, any admission refusal
 * (typed, with its admission stage) and any reason this list does not name
 * is Rejected; nothing unlisted becomes NotApplicable. The failure carries
 * its stage reason as the stage's failure-reason name, so the match is on
 * that name. Pure; no dispatch.
 */
[[nodiscard]] RegionQuadChainOutcome classify_region_quad_chain_failure(
    const RegionQuadChainFailure &failure) noexcept;

/**
 * Whether every arc of the plan bounds exactly two region boundary occurrences,
 * so the layout has no open boundary.
 */
[[nodiscard]] bool global_topology_is_closed(const GlobalTopologyPlan &topology);

/**
 * Whether every listed side balance solved and every scheduled span has a
 * positive count. The baseline lists only groups whose opposite sides were
 * unequal; a layout balanced under its preferred counts lists none and passes
 * this check on its counts alone.
 */
[[nodiscard]] bool baseline_balance_is_positive(const GlobalConformityBaselinePlan &baseline);

/**
 * Whether a listed side balance is a proved infeasible outcome. Only infeasibility
 * shows that the layout has no valid counts. Unsupported, work-limited, failed
 * and unlisted balances do not.
 */
[[nodiscard]] bool has_infeasible_side_balance(
    const std::vector<BaselineConformitySideBalanceReceipt> &balances);

/**
 * Whether the layout lies in the chain's declared domain: closed, one connected
 * component, every region with four corner sides, and a positive balance. The
 * pipeline offers the chain only inside this domain.
 */
[[nodiscard]] bool inside_region_quad_chain_domain(
    const GlobalTopologyPlan &topology, const FieldAlignedCurveNetwork &network,
    const GlobalConformityBaselinePlan &baseline,
    const std::optional<RailCornerFacts> &railCorners = std::nullopt);

/** The reason a rail seam scan refused: the name of the check that failed. */
struct RailSeamScanFailure {
  const char *reason = "";
};

/** The rail seam edges of a complex in seam order, or the refused check. */
using RailSeamScanResult = std::variant<std::vector<RailSeamEdge>, RailSeamScanFailure>;

/**
 * The seam edges of `complex` whose span lies on a mandatory arc of `topology`,
 * each with the hard rail and sharp source edge of that arc's mandatory edge.
 * Seam edges of cut arcs carry no rail and are left out. Refuses with the first
 * failed check: the seam's arc is missing from the plan, its mandatory edge is
 * missing from `network`, the arc's source path is not exactly one source edge,
 * or that edge differs from the mandatory edge's.
 */
[[nodiscard]] RailSeamScanResult scan_rail_seam_edges(const GlobalTopologyPlan &topology,
                                                      const FieldAlignedCurveNetwork &network,
                                                      const AssembledQuadComplex &complex);

/**
 * Builds the region quad mesh from the plan snapshots: boundary schedules and
 * corner sides from the plan, then fill fragments, triangulation, square
 * maps, embedded discs, quad supports (each region's support passing
 * certify_region_quad_lift on the positions the mesh emits before the next
 * region is located), certified seams, the assembled complex and its mesh,
 * whose regions must pass certify_region_quad_separation, each against
 * `separationWorkLimit`; a refusal is a Mesh failure with the certificate's
 * reason name and region. The published mesh then carries
 * assembled_mesh_quad_lineage's quad lineage, source patch 0 and backend
 * (its refusal is a Mesh failure with that reason name and region), and then
 * assembled_mesh_source_provenance's source provenance and vertex lineage,
 * closed to typed region, sheet and chart authority, with each vertex's stitch
 * and authoritative identity (its refusal is a Mesh failure with that reason
 * name and no region), and then assembled_mesh_face_cycle_hashes' cycle
 * hashes of every quad from those identities; its refusal is a Mesh failure
 * with that reason name and no region.
 * One StagedResourceAdmission against `budget` admits each dependent stage
 * before it allocates: the fragments before build_region_fill_fragments, the
 * triangulation from the built fragments before
 * triangulate_region_fill_domains, and the aggregate (embedded discs,
 * square maps, quad supports, assembly) from the corner sides and the built
 * triangulations before the first square map, and the seams and mesh from
 * the built quad supports before certify_seam_reciprocity. Each stage also
 * keeps its own entry admission. Nothing is printed. The pipeline calls this
 * only for a layout inside the declared domain (inside_region_quad_chain_domain).
 * With `hardFeatureEdges` (the sharp source edges), the rail seam edges are
 * scanned (scan_rail_seam_edges) and the assembled mesh carries their HardRail
 * records and selected relation paths, with transitions read from `atlas`,
 * which a layout with rail seam edges requires. Without them the sharp-edge
 * evidence is not bound, as before.
 */
[[nodiscard]] RegionQuadChainResult build_region_quad_mesh(
    const Eigen::MatrixXd &sourceVertices, const Eigen::MatrixXi &sourceFaces,
    const SourceTopologyRegions &sourceAuthority, const FieldAlignedCurveNetwork &network,
    const GlobalTopologyPlan &topology, const GlobalConformityBaselinePlan &baseline,
    const QuadAssemblyResources &budget = kQuadAssemblyResourceBudget,
    std::size_t separationWorkLimit = kRegionQuadSupportWorkLimit,
    const std::optional<RailCornerFacts> &railCorners = std::nullopt,
    const std::set<authority::SourceEdgeTopologyKey> *hardFeatureEdges = nullptr,
    const authority::FieldTransportAtlas *atlas = nullptr);

/**
 * The surface-cell completion that a chain run offers in place of ordinary
 * completion. Nothing when the chain is not applicable, so ordinary completion
 * runs. With domainIsFinal, for a layout the chain domain has already claimed
 * before any front is scheduled, a not-applicable outcome is a rejection too,
 * and ordinary completion never runs for it. A chain rejection, and a mesh that
 * is not closed and connected, is a rejected completion of kind
 * PatchCompletionRejected with detail "region-quad-chain/<stage>/<reason>". A
 * produced mesh is a one-patch completion whose assembly is that mesh.
 */
[[nodiscard]] std::optional<SurfaceCellComplexCompletionResult>
region_quad_chain_completion(const RegionQuadChainResult &chain, bool domainIsFinal = false);

} // namespace directional::geometry

#endif
