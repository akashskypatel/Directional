// This file is part of Directional, a library for directional field processing.
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#pragma once

#ifndef DIRECTIONAL_GEOMETRY_QUAD_ASSEMBLY_RESOURCE_ADMISSION_H
#define DIRECTIONAL_GEOMETRY_QUAD_ASSEMBLY_RESOURCE_ADMISSION_H

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <variant>
#include <vector>

namespace directional::geometry {

class GlobalConformityBaselinePlan;
class GlobalTopologyPlan;
struct RegionBoundarySchedule;
struct RegionCornerSides;
struct RegionFillDomain;
struct RegionFillTriangulation;
struct RegionQuadSupport;

/**
 * Element storage of the region quad stages, counted before anything is
 * allocated. vertices counts per-vertex records (disc vertices, triangulation
 * positions, assembly keys, global vertices and their origins); quads counts
 * quad records and, in the assembly, their four directed edge uses; triangles
 * counts per-triangle records; exactNumbers counts exact rationals held at
 * once (positions, the square map's dense system, barycentric weights and
 * source point coordinates). Integer bookkeeping proportional to a region's
 * boundary is charged to each stage's work limit instead.
 */
struct QuadAssemblyResources {
  std::size_t vertices = 0U;
  std::size_t quads = 0U;
  std::size_t triangles = 0U;
  std::size_t exactNumbers = 0U;

  bool operator==(const QuadAssemblyResources &) const = default;
};

/**
 * Default budget for one assembly: 2^24 vertex, quad and triangle records and
 * 2^26 exact rationals (each at least one GMP rational, two integers). The
 * prescribed sphere needs about 10^4 to 10^5 of each.
 */
inline constexpr QuadAssemblyResources kQuadAssemblyResourceBudget{
    std::size_t{1} << 24U, std::size_t{1} << 24U, std::size_t{1} << 24U, std::size_t{1} << 26U};

enum class ResourceAdmissionFailure : std::uint8_t {
  /** A count does not fit in std::size_t. */
  CountOverflow = 0,
  /** A count exceeds its budget. */
  BudgetExceeded = 1,
  /** The corner sides and triangulations do not describe the same regions. */
  InputMismatch = 2,
};

[[nodiscard]] const char *resource_admission_failure_name(ResourceAdmissionFailure failure) noexcept;

using ResourceAdmissionResult = std::variant<QuadAssemblyResources, ResourceAdmissionFailure>;

/**
 * What quadrangulate_four_sided_disc (and, when `embedded`, the embedding's
 * two exact coordinates per vertex) builds for these side counts, from the
 * construction family alone: a w x h grid has w h quads; the pentagon-
 * triangle layout of rotation (A, B, C, D), with the construction's spokes
 * g1..g5 and hg, hu, hv, has g1 g2 + g2 g3 + g3 g4 + g4 g5 + g5 g1 pentagon
 * quads and hg hu + hu hv + hv hg triangle quads; and a disc with boundary length P
 * has quads + P / 2 + 1 vertices. Side counts the construction refuses before
 * allocating (a zero side, an odd total, or outside its domain) need nothing.
 * Every operation is checked.
 */
[[nodiscard]] ResourceAdmissionResult four_sided_disc_resources(
    const std::array<std::size_t, 4> &sideCounts, bool embedded);

/** What map_region_to_unit_square holds for a triangulation with these
 *  counts: its positions and dense system over the free vertices. */
[[nodiscard]] ResourceAdmissionResult region_square_map_resources(std::size_t vertexCount,
                                                                  std::size_t boundaryCount,
                                                                  std::size_t triangleCount);

/** What locate_region_quad_vertices holds: the disc it returns, one source
 *  point per disc vertex and each triangle's mapped area and weights. */
[[nodiscard]] ResourceAdmissionResult region_quad_support_resources(
    std::size_t discVertexCount, std::size_t discQuadCount, std::size_t triangleCount);

/** What assemble_certified_quad_complex holds for supports with these local
 *  vertex and quad totals. */
[[nodiscard]] ResourceAdmissionResult quad_complex_assembly_resources(std::size_t localVertexCount,
                                                                      std::size_t quadCount);

/** The checked sum of two demands. */
[[nodiscard]] ResourceAdmissionResult add_resources(const ResourceAdmissionResult &first,
                                                    const ResourceAdmissionResult &second);

/** Nothing when `demand` fits within `budget` in every count; otherwise its
 *  failure, or BudgetExceeded. */
[[nodiscard]] std::optional<ResourceAdmissionFailure> admit_resources(
    const ResourceAdmissionResult &demand, const QuadAssemblyResources &budget);

/**
 * The one aggregate admission for a whole assembly, before any stage runs:
 * every region's quadrangulation and embedding (from its corner side counts),
 * square map and quad support (from its triangulation and that disc), and the
 * assembly of all of them, summed with checked arithmetic and compared with
 * `budget`. `sides` and `triangulations` are in the same region order. Returns
 * the aggregate demand when it is admitted. `embedded` says whether the
 * discs are built with their positions: the region quad path embeds every
 * disc (embed_four_sided_disc_in_unit_square), because the quad support
 * locates the embedding's positions; for discs that are only quadrangulated
 * it is false.
 */
[[nodiscard]] ResourceAdmissionResult admit_region_quad_assembly(
    const std::vector<RegionCornerSides> &sides,
    const std::vector<RegionFillTriangulation> &triangulations,
    const QuadAssemblyResources &budget = kQuadAssemblyResourceBudget, bool embedded = true);

/**
 * The counts build_region_fill_fragments' storage is bounded by, all known
 * before it runs: source face rows; the plan's arc path pieces, regions,
 * region walk darts and region-listed source faces; the most path pieces
 * inside any one source face; and the most distinct arc points on any one
 * source edge.
 */
struct RegionFragmentShape {
  std::size_t sourceFaces = 0U;
  std::size_t pathPieces = 0U;
  std::size_t regions = 0U;
  std::size_t walkDarts = 0U;
  std::size_t listedFaces = 0U;
  std::size_t largestFacePieces = 0U;
  std::size_t largestEdgePoints = 0U;

  bool operator==(const RegionFragmentShape &) const = default;
};

using RegionFragmentShapeResult = std::variant<RegionFragmentShape, ResourceAdmissionFailure>;

/** The fragment shape of a plan; CountOverflow when a sum does not fit.
 *  Reading the two largest counts sorts up to 3P keys copied from the plan. */
[[nodiscard]] RegionFragmentShapeResult region_fragment_shape(std::size_t sourceFaceCount,
                                                              const GlobalTopologyPlan &topology);

/**
 * A sound upper bound on what build_region_fill_fragments holds, from the
 * shape alone. With P path pieces and F source faces: edge points number at
 * most 2P and each source edge borders at most two faces (build_source_index
 * refuses more), so the face graphs have at most E = 5P + 3F edges and
 * D = 2E darts in all, and the published rings hold at most D vertices. One
 * face's graph, with at most p pieces and q points per edge, has at most
 * 3 + 2p + 3q points and p + 3 + 3q edges; its working storage is freed
 * before the next face, so only the largest is added. Every count is
 * checked.
 */
[[nodiscard]] ResourceAdmissionResult region_fragment_resources(const RegionFragmentShape &shape);

/** The fragment stage's admission, before build_region_fill_fragments runs.
 *  Returns the demand when it is admitted. */
[[nodiscard]] ResourceAdmissionResult admit_region_fragments(
    std::size_t sourceFaceCount, const GlobalTopologyPlan &topology,
    const QuadAssemblyResources &budget = kQuadAssemblyResourceBudget);

/**
 * One region's counts that triangulate_region_fill_domains' storage is
 * bounded by, read from the built fragments and the schedules: its ring
 * vertices, their points' exact rationals, the ears its rings clip into
 * (the sum of max(n - 2, 0) over its rings of n vertices), its fragments,
 * the breakpoints its schedule enumerates (each walk side's baseline span
 * count plus one) and its corners.
 */
struct RegionTriangulationShape {
  std::size_t ringVertices = 0U;
  std::size_t ringRationals = 0U;
  std::size_t ringEars = 0U;
  std::size_t fragments = 0U;
  std::size_t breakpoints = 0U;
  std::size_t corners = 0U;

  bool operator==(const RegionTriangulationShape &) const = default;
};

using RegionTriangulationShapeResult =
    std::variant<std::vector<RegionTriangulationShape>, ResourceAdmissionFailure>;

/** The triangulation shapes, one per plan region. InputMismatch when the
 *  schedules, corner sides or domains are not one per plan region in plan
 *  order, or a walk side's span has no baseline schedule entry;
 *  CountOverflow when a count does not fit. */
[[nodiscard]] RegionTriangulationShapeResult region_triangulation_shapes(
    const GlobalTopologyPlan &topology, const GlobalConformityBaselinePlan &baseline,
    const std::vector<RegionBoundarySchedule> &schedules,
    const std::vector<RegionCornerSides> &sides, const std::vector<RegionFillDomain> &domains);

/**
 * A sound upper bound on what triangulate_region_fill_domains holds. Per
 * region with ring vertices n, breakpoints b and ring ears e: each placed
 * breakpoint adds at most one ring vertex and one ear, so the rings hold at
 * most n + b vertices and clip into at most T0 = e + b triangles. A midpoint
 * split removes one interior edge whose ends are boundary vertices and adds
 * only edges at its new interior midpoint, so it creates no further split;
 * the splits number at most the initial interior edges, floor(3 T0 / 2),
 * each adding one vertex and two triangles. The results of all regions are
 * summed; each region's working storage is freed before the next, so only
 * the largest is added. Every count is checked.
 */
[[nodiscard]] ResourceAdmissionResult region_triangulation_resources(
    const std::vector<RegionTriangulationShape> &shapes);

/** The triangulation stage's admission, before triangulate_region_fill_domains
 *  runs on the built fragments. Returns the demand when it is admitted.
 *
 *  One global budget: a caller admits the fragment stage, then the
 *  triangulation stage, then admit_region_quad_assembly, each against the
 *  budget left after the demands already admitted (equivalently,
 *  admit_resources of their add_resources sum against the one budget). */
[[nodiscard]] ResourceAdmissionResult admit_region_triangulation(
    const GlobalTopologyPlan &topology, const GlobalConformityBaselinePlan &baseline,
    const std::vector<RegionBoundarySchedule> &schedules,
    const std::vector<RegionCornerSides> &sides, const std::vector<RegionFillDomain> &domains,
    const QuadAssemblyResources &budget = kQuadAssemblyResourceBudget);

/** The stage a staged admission admits. */
enum class ResourceAdmissionStage : std::uint8_t {
  /** build_region_fill_fragments, admitted from the plan before it runs. */
  Fragments = 0,
  /** triangulate_region_fill_domains, admitted from the built fragments. */
  Triangulation = 1,
  /** The discs, square maps, quad supports and assembly, admitted from the
   *  corner sides and the built triangulations. */
  Aggregate = 2,
  /** certify_seam_reciprocity and the mesh conversion, admitted from the
   *  schedules, corner sides and built quad supports. */
  SeamsAndMesh = 3,
};

[[nodiscard]] const char *resource_admission_stage_name(ResourceAdmissionStage stage) noexcept;

/** A staged admission's typed refusal: the stage and why. */
struct StagedAdmissionRefusal {
  ResourceAdmissionStage stage = ResourceAdmissionStage::Fragments;
  ResourceAdmissionFailure failure = ResourceAdmissionFailure::InputMismatch;

  bool operator==(const StagedAdmissionRefusal &) const = default;
};

/** What region_fragment_shape itself holds while it reads the plan: up to P
 *  copied face keys and 2P copied edge points (one parameter each). */
[[nodiscard]] ResourceAdmissionResult region_fragment_admission_scratch(
    const RegionFragmentShape &shape);

/** What region_triangulation_shapes itself holds: one shape per region. */
[[nodiscard]] ResourceAdmissionResult region_triangulation_admission_scratch(
    std::size_t regionCount);

/**
 * The counts certify_seam_reciprocity's and assembled_quad_mesh's storage is
 * bounded by, read from inputs built before either runs: the plan's walk
 * darts and regions, the schedules' walk sides, the corner sides' schedule
 * side runs and side counts, and the quad supports' local vertices and quads.
 */
struct SeamMeshShape {
  std::size_t walkDarts = 0U;
  std::size_t regions = 0U;
  std::size_t scheduleSides = 0U;
  std::size_t sideRuns = 0U;
  std::size_t sideCounts = 0U;
  std::size_t localVertices = 0U;
  std::size_t quads = 0U;

  bool operator==(const SeamMeshShape &) const = default;
};

using SeamMeshShapeResult = std::variant<SeamMeshShape, ResourceAdmissionFailure>;

/** The seam and mesh shape. InputMismatch when the schedules or corner sides
 *  are not one per plan region; CountOverflow when a count does not fit. */
[[nodiscard]] SeamMeshShapeResult region_seam_mesh_shape(
    const GlobalTopologyPlan &topology, const std::vector<RegionBoundarySchedule> &schedules,
    const std::vector<RegionCornerSides> &sides, const std::vector<RegionQuadSupport> &supports);

/**
 * A sound upper bound on what certify_seam_reciprocity and
 * assembled_quad_mesh hold. With W walk darts, R regions, Z schedule walk
 * sides, O schedule side runs (each run creates at most one occurrence or one
 * arc entry) and C side counts: an occurrence of span count n holds n + 1
 * points, and a side's occurrences cover its count, so the points number at
 * most C + O. The mesh holds one position row and one id per global vertex,
 * at most the supports' L local vertices, and one quad per complex quad, the
 * supports' Q quads. Every count is checked.
 */
[[nodiscard]] ResourceAdmissionResult seam_mesh_resources(const SeamMeshShape &shape);

/**
 * The summed admission of the region quad stages against one budget. Each
 * stage is admitted in order, immediately before it allocates: fragments
 * from the plan, triangulation from the built fragments, then the aggregate
 * (discs, square maps, quad supports, assembly) from the corner sides and the
 * built triangulations with the actual `embedded` flag, then the seams and
 * mesh from the built quad supports. A stage is admitted
 * when everything admitted so far, plus its demand, plus the admission's own
 * scratch, fits in the budget, summed with checked exact arithmetic. A
 * refusal names its stage and leaves the admitted total unchanged; a stage
 * asked for out of order is refused as InputMismatch.
 */
class StagedResourceAdmission {
public:
  explicit StagedResourceAdmission(
      const QuadAssemblyResources &budget = kQuadAssemblyResourceBudget) noexcept
      : budget_(budget) {}

  [[nodiscard]] std::optional<StagedAdmissionRefusal> admit_fragments(
      std::size_t sourceFaceCount, const GlobalTopologyPlan &topology);

  [[nodiscard]] std::optional<StagedAdmissionRefusal> admit_triangulation(
      const GlobalTopologyPlan &topology, const GlobalConformityBaselinePlan &baseline,
      const std::vector<RegionBoundarySchedule> &schedules,
      const std::vector<RegionCornerSides> &sides, const std::vector<RegionFillDomain> &domains);

  [[nodiscard]] std::optional<StagedAdmissionRefusal> admit_aggregate(
      const std::vector<RegionCornerSides> &sides,
      const std::vector<RegionFillTriangulation> &triangulations, bool embedded);

  [[nodiscard]] std::optional<StagedAdmissionRefusal> admit_seams_and_mesh(
      const GlobalTopologyPlan &topology, const std::vector<RegionBoundarySchedule> &schedules,
      const std::vector<RegionCornerSides> &sides, const std::vector<RegionQuadSupport> &supports);

  /** Everything admitted so far, scratch included. */
  [[nodiscard]] const QuadAssemblyResources &admitted() const noexcept { return admitted_; }
  /** How many stages have been admitted, in order. */
  [[nodiscard]] std::size_t admitted_stages() const noexcept { return admittedStages_; }

private:
  std::optional<StagedAdmissionRefusal> admit(ResourceAdmissionStage stage,
                                              const ResourceAdmissionResult &demand);

  QuadAssemblyResources budget_;
  QuadAssemblyResources admitted_;
  std::size_t admittedStages_ = 0U;
};

} // namespace directional::geometry

#endif
