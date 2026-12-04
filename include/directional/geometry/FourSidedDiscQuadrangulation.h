// This file is part of Directional, a library for directional field processing.
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#pragma once

#ifndef DIRECTIONAL_GEOMETRY_FOUR_SIDED_DISC_QUADRANGULATION_H
#define DIRECTIONAL_GEOMETRY_FOUR_SIDED_DISC_QUADRANGULATION_H

#include <array>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <variant>
#include <vector>

#include <directional/geometry/QuadAssemblyResourceAdmission.h>
#include <directional/numerics/ENumberGMP.h>

namespace directional::geometry {

/** Why a four-corner disc could not be quadrangulated. */
enum class FourSidedDiscQuadrangulationFailure : std::uint8_t {
  /** The side counts add up to an odd number of boundary edges. */
  OddBoundary = 0,
  /** A side has no edge. */
  NonPositiveSide = 1,
  /** A side exceeds kFourSidedDiscMaxSideCount. */
  SideBeyondSizeBound = 2,
  /** The side counts lie outside the domain of the construction family
   *  (see quadrangulate_four_sided_disc). */
  OutsideConstructionDomain = 3,
  /** The disc (with its positions, when embedded) exceeds the resource
   *  budget; refused before anything is allocated. */
  ResourceBudgetExceeded = 4,
};

[[nodiscard]] const char *four_sided_disc_quadrangulation_failure_name(
    FourSidedDiscQuadrangulationFailure failure) noexcept;

/** Largest side count accepted, so every vertex count fits in std::size_t. */
inline constexpr std::size_t kFourSidedDiscMaxSideCount = std::size_t{1} << 16U;

/** An interior vertex whose valence is not 4. */
struct FourSidedDiscIrregularVertex {
  std::size_t vertex = 0U;
  int valence = 0;

  auto operator<=>(const FourSidedDiscIrregularVertex &) const = default;
};

/**
 * A combinatorial pure-quad disc. Vertices are 0 .. vertexCount - 1. The
 * boundary cycle starts at the corner where side 0 begins and runs in walk
 * order; side k is boundary[sideStarts[k]] .. boundary[sideStarts[k+1]]
 * (cyclically), so sideStarts[k] is the sum of the earlier side counts. Every
 * quad lists its vertices in the boundary's orientation: each boundary edge
 * (boundary[i], boundary[i + 1]) appears in its quad in that direction.
 * Corners have valence 2, every other boundary vertex valence 3, and interior
 * vertices valence 4 except irregularVertices (valence 3 or 5, sorted by id).
 */
struct FourSidedDiscQuadrangulation {
  std::size_t vertexCount = 0U;
  std::vector<std::array<std::size_t, 4>> quads;
  std::vector<std::size_t> boundary;
  std::array<std::size_t, 4> sideStarts{};
  std::vector<FourSidedDiscIrregularVertex> irregularVertices;

  auto operator<=>(const FourSidedDiscQuadrangulation &) const = default;
};

using FourSidedDiscQuadrangulationResult =
    std::variant<FourSidedDiscQuadrangulation, FourSidedDiscQuadrangulationFailure>;

/**
 * Quadrangulates the four-corner disc whose sides, in walk order, have
 * sideCounts[0..3] edges, with a regular boundary and the fewest interior
 * irregular vertices the family needs. Deterministic; no geometry.
 *
 * Domain: an even total and either equal opposite sides (the grid, no
 * irregular vertex) or a rotation (A, B, C, D) of the side counts with
 *   A >= 2, B >= 2, C + D >= A + B + 4 and A + B >= |C - D| + 4
 * (one valence-3 and one valence-5 vertex). The family's derivation is in
 * FourSidedDiscQuadrangulation.cpp. Admitted against `budget` through
 * four_sided_disc_resources before anything is allocated.
 */
[[nodiscard]] FourSidedDiscQuadrangulationResult
quadrangulate_four_sided_disc(const std::array<std::size_t, 4> &sideCounts,
                              const QuadAssemblyResources &budget = kQuadAssemblyResourceBudget);

/** An exact point of the plane. */
struct FourSidedDiscPoint {
  ENumber x;
  ENumber y;

  bool operator==(const FourSidedDiscPoint &) const = default;
};

/** A quadrangulated disc with one exact planar position per vertex. */
struct EmbeddedFourSidedDisc {
  FourSidedDiscQuadrangulation disc;
  std::vector<FourSidedDiscPoint> positions;

  bool operator==(const EmbeddedFourSidedDisc &) const = default;
};

using EmbeddedFourSidedDiscResult =
    std::variant<EmbeddedFourSidedDisc, FourSidedDiscQuadrangulationFailure>;

/**
 * quadrangulate_four_sided_disc's disc, unchanged, embedded in the unit square
 * with exact rational positions and no solve. Side k runs from square corner k
 * to corner k + 1, counter-clockwise from (0, 0), and its j-th boundary vertex
 * sits at parameter j / n_k. A grid is placed bilinearly at (i / a, j / b).
 * In the pentagon-triangle layout the glued side is the straight chord between
 * its two boundary ends; the valence-5 hub sits where the lines through its
 * spoke ends 1, 3 and 2, 4 cross and the valence-3 hub at the centroid of its
 * spoke ends, every spoke and side piece is divided evenly, and each block is
 * filled bilinearly from its four corners. Each fan polygon is strictly convex
 * and every spoke end lies strictly inside one of its sides, so each hub lies
 * strictly inside the polygon of its spoke ends, every block quadrilateral is
 * strictly convex and every cell is a strictly convex counter-clockwise quad.
 * Fails exactly when quadrangulate_four_sided_disc fails, with its failure,
 * except that the admission also counts the positions.
 */
[[nodiscard]] EmbeddedFourSidedDiscResult
embed_four_sided_disc_in_unit_square(const std::array<std::size_t, 4> &sideCounts,
                                     const QuadAssemblyResources &budget = kQuadAssemblyResourceBudget);

/** Why a planar quad disc is not an embedding into the unit square. */
enum class PlanarQuadDiscFailureReason : std::uint8_t {
  /** Side starts out of order, or a vertex id without a position. */
  MalformedInput = 0,
  /** A boundary vertex is not at its evenly spaced point of its side. */
  BoundaryPositionMismatch = 1,
  /** A quad is not strictly convex and counter-clockwise. */
  CellNotStrictlyConvex = 2,
  /** The quads' signed areas do not add up to the square's area. */
  AreaMismatch = 3,
};

[[nodiscard]] const char *planar_quad_disc_failure_reason_name(
    PlanarQuadDiscFailureReason reason) noexcept;

struct PlanarQuadDiscFailure {
  PlanarQuadDiscFailureReason reason = PlanarQuadDiscFailureReason::MalformedInput;
  std::optional<std::size_t> quad;
  std::optional<std::size_t> boundaryIndex;

  auto operator<=>(const PlanarQuadDiscFailure &) const = default;
};

/**
 * Checks exactly, independently of any construction, that `positions` embed a
 * quad disc in the unit square: side k (boundary[sideStarts[k]] up to the next
 * side start) lies evenly spaced from square corner k to corner k + 1, every
 * quad is strictly convex and counter-clockwise, and the quads' signed areas
 * sum to 1. For a consistently oriented quad disc whose boundary is
 * `boundary`, this gives global injectivity: at a point off the image of the
 * edges, the number of covering cells counted with orientation equals the
 * winding number of the boundary's image, which is 1 inside the square and 0
 * outside; every cell counts +1, so each point inside is covered once and no
 * point outside. The area sum is the integrated form of the same count and
 * rejects cells that do not tile the square. The disc topology itself is not
 * checked here.
 */
[[nodiscard]] std::optional<PlanarQuadDiscFailure>
verify_planar_quad_disc_in_unit_square(
    const std::vector<std::array<std::size_t, 4>> &quads,
    const std::vector<std::size_t> &boundary,
    const std::array<std::size_t, 4> &sideStarts,
    const std::vector<FourSidedDiscPoint> &positions);

} // namespace directional::geometry

#endif
