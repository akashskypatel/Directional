// This file is part of Directional, a library for directional field processing.
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#pragma once

#ifndef DIRECTIONAL_GEOMETRY_REGION_QUAD_SUPPORT_H
#define DIRECTIONAL_GEOMETRY_REGION_QUAD_SUPPORT_H

#include <cstddef>
#include <cstdint>
#include <optional>
#include <variant>
#include <vector>

#include <directional/authority/AuthorityIds.h>
#include <directional/authority/ExactSourcePath.h>
#include <directional/geometry/FourSidedDiscQuadrangulation.h>
#include <directional/geometry/GlobalConformityBaseline.h>
#include <directional/geometry/GlobalTopologyPlan.h>
#include <directional/geometry/RegionFillTriangulation.h>
#include <directional/geometry/RegionSquareMap.h>

namespace directional::geometry {

/** Why a region's quad vertices could not be given exact source points. */
enum class QuadVertexSupportFailureReason : std::uint8_t {
  /** The inputs are of different regions, the embedding's side counts are
   *  not the region's, or the map has a triangle that is not strictly
   *  counter-clockwise. */
  InputMismatch = 0,
  /** A quad vertex lies in no triangle image. */
  MissingLocation = 1,
  /** A quad vertex on a shared image edge or vertex reads as different
   *  source points through different triangles. */
  AmbiguousLocation = 2,
  /** A boundary quad vertex is not its A3 breakpoint's source point, or a
   *  corner quad vertex is not its corner node's point. */
  BoundaryNotConforming = 3,
  /** The exact predicate evaluations exceeded the work limit. */
  WorkLimitExceeded = 4,
};

[[nodiscard]] const char *quad_vertex_support_failure_reason_name(
    QuadVertexSupportFailureReason reason) noexcept;

struct QuadVertexSupportFailure {
  QuadVertexSupportFailureReason reason = QuadVertexSupportFailureReason::InputMismatch;
  std::optional<authority::NetworkRegionId> region;
  std::optional<std::size_t> quadVertex;

  bool operator==(const QuadVertexSupportFailure &) const = default;
};

/** The region's quads, and one canonical source point per quad vertex. */
struct RegionQuadSupport {
  authority::NetworkRegionId region;
  FourSidedDiscQuadrangulation disc;
  std::vector<authority::ExactSourcePoint> sourcePoints;

  bool operator==(const RegionQuadSupport &) const = default;
};

using RegionQuadSupportResult = std::variant<RegionQuadSupport, QuadVertexSupportFailure>;

/** Default bound on exact predicate evaluations per region. */
inline constexpr std::size_t kRegionQuadSupportWorkLimit = std::size_t{1} << 30U;

/**
 * Locates every vertex of `embedded` (the unit-square disc with the region's
 * side counts) in the image of `map`, and returns the source point that the
 * containing triangle's barycentric coordinates give in its source face,
 * canonical through canonical_exact_source_face_point. A vertex on a shared
 * image edge or vertex must give the same canonical point through every
 * triangle that contains it. Boundary vertex j of side k must equal the
 * breakpoint_source_point of the span and ordinal at index j of side k, and
 * corner k must equal corner k's node point. Naive location, every triangle
 * per vertex, each predicate counted against `workLimit`.
 */
[[nodiscard]] RegionQuadSupportResult locate_region_quad_vertices(
    const GlobalTopologyPlan &topology, const GlobalConformityBaselinePlan &baseline,
    const RegionBoundarySchedule &schedule, const RegionCornerSides &sides,
    const RegionFillTriangulation &triangulation, const RegionSquareMap &map,
    const EmbeddedFourSidedDisc &embedded,
    std::size_t workLimit = kRegionQuadSupportWorkLimit);

} // namespace directional::geometry

#endif
