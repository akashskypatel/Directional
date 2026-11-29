// This file is part of Directional, a library for directional field processing.
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#pragma once

#ifndef DIRECTIONAL_GEOMETRY_REGION_SQUARE_MAP_H
#define DIRECTIONAL_GEOMETRY_REGION_SQUARE_MAP_H

#include <cstddef>
#include <cstdint>
#include <optional>
#include <variant>
#include <vector>

#include <directional/authority/AuthorityIds.h>
#include <directional/geometry/FourSidedDiscQuadrangulation.h>
#include <directional/geometry/GlobalConformityBaseline.h>
#include <directional/geometry/QuadAssemblyResourceAdmission.h>
#include <directional/geometry/RegionFillTriangulation.h>

namespace directional::geometry {

/** Why a triangulated region could not be mapped onto the unit square. */
enum class RegionSquareMapFailureReason : std::uint8_t {
  /** The schedule, corner sides and triangulation are of different regions. */
  InputMismatch = 0,
  /** The region does not have four sides whose span counts add up to the
   *  side counts, or its boundary breakpoints are not in side order, or a
   *  boundary image leaves its side's order. */
  BoundaryNotHomeomorphic = 1,
  /** The uniform-weight system for the free vertices has no unique solution. */
  SingularSystem = 2,
  /** A triangle's image is not strictly counter-clockwise; `triangle` names it. */
  ImageNotStrictlyPositive = 3,
  /** The exact arithmetic operations exceeded the work limit. */
  WorkLimitExceeded = 4,
  /** The map's storage (region_square_map_resources) exceeds the resource
   *  budget; refused before anything is allocated. */
  ResourceBudgetExceeded = 5,
};

[[nodiscard]] const char *region_square_map_failure_reason_name(
    RegionSquareMapFailureReason reason) noexcept;

struct RegionSquareMapFailure {
  RegionSquareMapFailureReason reason = RegionSquareMapFailureReason::InputMismatch;
  std::optional<authority::NetworkRegionId> region;
  std::optional<std::size_t> triangle;

  bool operator==(const RegionSquareMapFailure &) const = default;
};

/** One exact unit-square position per triangulation vertex. */
struct RegionSquareMap {
  authority::NetworkRegionId region;
  std::vector<FourSidedDiscPoint> positions;
  /** Vertices placed by the uniform-weight solve. */
  std::size_t freeVertices = 0U;

  bool operator==(const RegionSquareMap &) const = default;
};

using RegionSquareMapResult = std::variant<RegionSquareMap, RegionSquareMapFailure>;

/** Default bound on exact arithmetic operations per region. */
inline constexpr std::size_t kRegionSquareMapWorkLimit = std::size_t{1} << 30U;

/**
 * Maps a triangulated region onto the unit square. Side k runs from square
 * corner k to corner k + 1, counter-clockwise from (0, 0), as in
 * embed_four_sided_disc_in_unit_square. Corners go to the square's corners;
 * breakpoint j of side k (j counted over the side's spans in walk order, n_k
 * the side's count) goes to parameter j / n_k; the m other boundary vertices
 * between breakpoints j and j + 1 go to (j + i / (m + 1)) / n_k, i = 1..m.
 * Every other vertex is the uniform average of its neighbours, solved by
 * exact rational elimination. The result is certified: every triangle's image
 * is strictly counter-clockwise and the boundary images are strictly ordered
 * along their sides with exact corners.
 *
 * Why the certificate makes the map an embedding: the boundary cycle goes
 * once around the square's boundary in counter-clockwise order. For a point
 * of the open square off every image edge, the number of triangle images
 * covering it, counted with orientation, equals the winding number of the
 * boundary image around it, which is 1. Every image is strictly positive, so
 * each such point is covered by exactly one triangle image, and no image
 * reaches outside the square, where the winding number is 0.
 */
[[nodiscard]] RegionSquareMapResult map_region_to_unit_square(
    const RegionBoundarySchedule &schedule, const RegionCornerSides &sides,
    const RegionFillTriangulation &triangulation,
    std::size_t workLimit = kRegionSquareMapWorkLimit,
    const QuadAssemblyResources &budget = kQuadAssemblyResourceBudget);

} // namespace directional::geometry

#endif
