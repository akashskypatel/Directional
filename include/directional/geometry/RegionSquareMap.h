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

#include <Eigen/Core>
#include <directional/authority/AuthorityIds.h>
#include <directional/geometry/FourSidedDiscQuadrangulation.h>
#include <directional/geometry/GlobalConformityBaseline.h>
#include <directional/geometry/QuadAssemblyResourceAdmission.h>
#include <directional/geometry/RegionFillTriangulation.h>

namespace directional::geometry {

/** Why a triangulated region could not be mapped onto the unit square. */
enum class RegionSquareMapFailureReason : std::uint8_t {
  /** The schedule, corner sides and triangulation are of different regions,
   *  or a triangle names a vertex outside the triangulation, or a vertex's
   *  source position cannot be evaluated from `sourceVertices`. */
  InputMismatch = 0,
  /** The region does not have four sides whose span counts add up to the
   *  side counts, or its boundary breakpoints are not in side order, or a
   *  boundary image leaves its side's order. */
  BoundaryNotHomeomorphic = 1,
  /** The weighted system for the free vertices has no unique solution. */
  SingularSystem = 2,
  /** A triangle's image is not strictly counter-clockwise; `triangle` names it. */
  ImageNotStrictlyPositive = 3,
  /** The work charged for the exact arithmetic exceeded the work limit
   *  (kRegionSquareMapWorkLimit). */
  WorkLimitExceeded = 4,
  /** The map's storage (region_square_map_resources) exceeds the resource
   *  budget; refused before anything is allocated. */
  ResourceBudgetExceeded = 5,
  /** A triangle with a free corner has collinear evaluated source positions
   *  (a zero-length edge included), so its corner angle gives no positive
   *  weight; `triangle` names it. */
  DegenerateSourceNeighbourhood = 6,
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
  /** Vertices placed by the weighted solve. */
  std::size_t freeVertices = 0U;

  bool operator==(const RegionSquareMap &) const = default;
};

using RegionSquareMapResult = std::variant<RegionSquareMap, RegionSquareMapFailure>;

/**
 * Default bound on the work charged for one region. The breakpoint index, the
 * boundary walk and the weights cost one unit per item, and the system n^2.
 * Every exact sum, difference, product or quotient of u and v in the
 * elimination, the back substitution and the certificate costs
 * (1 + |u|)(1 + |v|), charged before it runs, where |w| is the number of
 * limbs of w's numerator plus that of its denominator: GMP's rational
 * arithmetic on u and v costs at most a constant times that product, so the
 * limit bounds the cost of the exact solve however large its numbers grow.
 * It is 2^31 because the weights carry 48 bits, which raises the charges of
 * the same maps; the RegionSquareMapScaling tests pin those charges.
 */
inline constexpr std::size_t kRegionSquareMapWorkLimit = std::size_t{1} << 31U;

/**
 * Maps a triangulated region onto the unit square. Side k runs from square
 * corner k to corner k + 1, counter-clockwise from (0, 0), as in
 * embed_four_sided_disc_in_unit_square. Corners go to the square's corners;
 * breakpoint j of side k (j counted over the side's spans in walk order, n_k
 * the side's count) goes to parameter j / n_k; the m other boundary vertices
 * between breakpoints j and j + 1 go to (j + i / (m + 1)) / n_k, i = 1..m.
 * The boundary reads no source position.
 *
 * Every other vertex is a weighted average of its neighbours, solved by exact
 * rational elimination. The weights are Floater's mean-value weights of the
 * source surface: each triangle with a free corner v and other corners a and
 * b adds tan(alpha / 2) / |a - v| toward a and tan(alpha / 2) / |b - v|
 * toward b, where alpha is the triangle's corner angle at v. The positions
 * are evaluate_exact_source_point's doubles, read as exact dyadic rationals.
 * A square root of q is floor(sqrt(floor(q 4^e))) / 2^e and each added weight
 * w is floor(w 2^e) / 2^e, with e chosen so that the integer is at least
 * 2^32: both round down, and no floating-point operation enters a weight.
 * tan(alpha / 2) is |a' x b'| / (|a'| |b'| + a'.b') when a'.b' > 0 and
 * (|a'| |b'| - a'.b') / |a' x b'| otherwise (a' = a - v, b' = b - v), so
 * every rounded quantity stays strictly positive once |a' x b'| > 0, and
 * every weight is strictly positive. A triangle with a free corner and
 * |a' x b'| = 0 is refused (DegenerateSourceNeighbourhood); there is no
 * fallback to other weights.
 *
 * The result is certified: every triangle's image is strictly
 * counter-clockwise and the boundary images are strictly ordered along their
 * sides with exact corners. Strictly positive weights with this convex
 * boundary make the map an embedding (Floater 2003), and the certificate
 * checks it.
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
    const RegionFillTriangulation &triangulation, const Eigen::MatrixXd &sourceVertices,
    std::size_t workLimit = kRegionSquareMapWorkLimit,
    const QuadAssemblyResources &budget = kQuadAssemblyResourceBudget);

} // namespace directional::geometry

#endif
