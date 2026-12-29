// This file is part of Directional, a library for directional field processing.
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#pragma once

#ifndef DIRECTIONAL_GEOMETRY_REGION_FILL_TRIANGULATION_H
#define DIRECTIONAL_GEOMETRY_REGION_FILL_TRIANGULATION_H

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <variant>
#include <vector>

#include <directional/authority/AuthorityIds.h>
#include <directional/authority/ExactSourcePath.h>
#include <directional/geometry/GlobalConformityBaseline.h>
#include <directional/geometry/GlobalTopologyPlan.h>
#include <directional/geometry/RegionFillFragments.h>

namespace directional::geometry {

/** Why a region's fill domain could not be triangulated and bound. */
enum class RegionFillTriangulationFailureReason : std::uint8_t {
  /** The region has no corner sides (none were built, or it has no corner). */
  NoCornerSides = 0,
  /** The schedules, corner sides and fragments are not of the plan's regions,
   *  in plan order. */
  InputMismatch = 1,
  /** A breakpoint of a boundary span is not readable, or lies on no ring
   *  edge or ring vertex of the region, or on more than one ring edge, or
   *  does not end up on the region's boundary. */
  BreakpointNotOnRegionBoundary = 2,
  /** Ear clipping found no strictly positive empty ear in a fragment. */
  FragmentNotTriangulable = 3,
  /** The triangles' boundary edges are not one cycle through the corners in
   *  order, or an edge is used twice in one direction. */
  BoundaryNotOneCycle = 4,
  /** An interior edge still joins two vertices of one logical side. */
  DividingEdgeOnOneSide = 5,
  /** The exact predicate evaluations exceeded the work limit. */
  WorkLimitExceeded = 6,
};

[[nodiscard]] const char *region_fill_triangulation_failure_reason_name(
    RegionFillTriangulationFailureReason reason) noexcept;

struct RegionFillTriangulationFailure {
  RegionFillTriangulationFailureReason reason =
      RegionFillTriangulationFailureReason::NoCornerSides;
  std::optional<authority::NetworkRegionId> region;

  bool operator==(const RegionFillTriangulationFailure &) const = default;
};

/** A triangle of the fill, counter-clockwise in its face's source
 *  orientation. */
struct RegionFillTriangle {
  std::array<std::size_t, 3> vertices{};
  authority::SourceFaceTopologyKey face;

  bool operator==(const RegionFillTriangle &) const = default;
};

/** One vertex of the region's boundary cycle. `side` is the logical side the
 *  vertex lies on; a corner is recorded on the side it starts and also ends
 *  the previous side. `breakpoints` lists the A3 breakpoints at the vertex. */
struct RegionFillBoundaryVertex {
  std::size_t vertex = 0U;
  std::size_t side = 0U;
  bool corner = false;
  std::vector<ConformityBreakpointId> breakpoints;
  /** Bank-aware fills only: the arc-piece dart this vertex lies on, which
   *  tells the breakpoints of a self-glued seam's two banks apart. */
  std::optional<RegionFillDart> bank;

  bool operator==(const RegionFillBoundaryVertex &) const = default;
};

/**
 * A region's fill domain as an exact triangulated disc: vertices are
 * canonical source points, triangles carry their source face, and the
 * boundary cycle runs in walk order from the start corner of side 0.
 * `midpointSplits` counts the interior edges that joined two vertices of one
 * logical side and were split at their exact midpoint.
 */
struct RegionFillTriangulation {
  authority::NetworkRegionId region;
  std::vector<authority::ExactSourcePoint> vertices;
  std::vector<RegionFillTriangle> triangles;
  std::vector<RegionFillBoundaryVertex> boundary;
  std::size_t midpointSplits = 0U;

  bool operator==(const RegionFillTriangulation &) const = default;
};

using RegionFillTriangulationResult =
    std::variant<RegionFillTriangulation, RegionFillTriangulationFailure>;

/** Default bound on exact predicate evaluations per region. */
inline constexpr std::size_t kRegionFillTriangulationWorkLimit = std::size_t{1} << 28U;

/**
 * Triangulates each region's fill fragments and binds its boundary, one
 * result per region in plan order. Every A3 breakpoint of every boundary span
 * is placed exactly once at its breakpoint_source_point, on the ring edge of
 * the region's fragment that holds it, or identified with the ring vertex it
 * coincides with. Each fragment is triangulated by exact ear clipping in its
 * face's barycentric plane, with strictly positive ears and no convexity
 * assumed. Every interior edge whose two ends lie on one logical side (a
 * corner lies on both of its sides) is then split at its exact midpoint, a
 * free interior vertex, together with its two triangles. Each predicate
 * evaluation counts against `workLimit`. Read-only; exact arithmetic only.
 */
[[nodiscard]] std::vector<RegionFillTriangulationResult> triangulate_region_fill_domains(
    const GlobalTopologyPlan &topology, const GlobalConformityBaselinePlan &baseline,
    const std::vector<RegionBoundarySchedule> &schedules,
    const RegionCornerSidesResult &cornerSides,
    const std::vector<RegionFillDomain> &domains,
    std::size_t workLimit = kRegionFillTriangulationWorkLimit);

} // namespace directional::geometry

#endif
