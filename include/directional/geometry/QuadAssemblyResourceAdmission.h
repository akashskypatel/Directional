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
struct RegionFillTriangulation;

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
 * triangle layout of rotation (A, B, C, D) has 2 (A + B) - 3 pentagon quads
 * and hg hu + hu hv + hv hg triangle quads; and a disc with boundary length P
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
 * the aggregate demand when it is admitted. It assumes embedded discs: the
 * quad support locates the embedding's positions, so the region quad path
 * builds every disc with embed_four_sided_disc_in_unit_square; for a disc
 * that is only quadrangulated the demand is an upper bound.
 */
[[nodiscard]] ResourceAdmissionResult admit_region_quad_assembly(
    const std::vector<RegionCornerSides> &sides,
    const std::vector<RegionFillTriangulation> &triangulations,
    const QuadAssemblyResources &budget = kQuadAssemblyResourceBudget);

/**
 * The counts the fill stages' storage is bounded by, all known before
 * build_region_fill_fragments runs: source face rows; the plan's arc path
 * pieces, regions, region walk darts and region-listed source faces; the
 * breakpoints the schedules enumerate (each walk side's span count plus one,
 * read from the baseline's schedule entry); and the corner sides' corners.
 */
struct RegionFillShape {
  std::size_t sourceFaces = 0U;
  std::size_t pathPieces = 0U;
  std::size_t regions = 0U;
  std::size_t walkDarts = 0U;
  std::size_t listedFaces = 0U;
  std::size_t breakpoints = 0U;
  std::size_t corners = 0U;

  bool operator==(const RegionFillShape &) const = default;
};

using RegionFillShapeResult = std::variant<RegionFillShape, ResourceAdmissionFailure>;

/** The fill shape of a plan. InputMismatch when the schedules or corner sides
 *  are not one per plan region in plan order, or a walk side's span has no
 *  baseline schedule entry; CountOverflow when a count does not fit. */
[[nodiscard]] RegionFillShapeResult region_fill_shape(
    std::size_t sourceFaceCount, const GlobalTopologyPlan &topology,
    const GlobalConformityBaselinePlan &baseline,
    const std::vector<RegionBoundarySchedule> &schedules,
    const std::vector<RegionCornerSides> &sides);

/**
 * A sound upper bound on what build_region_fill_fragments and
 * triangulate_region_fill_domains hold together, from the shape alone. With
 * P path pieces, F source faces and B breakpoints: a face's graph has at most
 * its pieces plus, per face edge, one interval more than the edge's points;
 * edge points number at most 2P and each edge borders at most two faces
 * (build_source_index refuses more), so all faces have at most E = 5P + 3F
 * edges, D = 2E darts and L = 3F + 6P local points, and fragment rings hold at
 * most D vertices. Breakpoint insertion adds at most B ring vertices (R = D +
 * B); ear clipping makes at most R triangles (T); every midpoint split
 * removes one dividing interior edge and creates none, so there are at most
 * 2T splits, each adding one vertex and two triangles. Every count is checked.
 */
[[nodiscard]] ResourceAdmissionResult region_fill_resources(const RegionFillShape &shape);

/** The fill stages' admission, before build_region_fill_fragments runs:
 *  region_fill_resources of region_fill_shape, compared with `budget`.
 *  Returns the demand when it is admitted. */
[[nodiscard]] ResourceAdmissionResult admit_region_fill(
    std::size_t sourceFaceCount, const GlobalTopologyPlan &topology,
    const GlobalConformityBaselinePlan &baseline,
    const std::vector<RegionBoundarySchedule> &schedules,
    const std::vector<RegionCornerSides> &sides,
    const QuadAssemblyResources &budget = kQuadAssemblyResourceBudget);

} // namespace directional::geometry

#endif
