// This file is part of Directional, a library for directional field processing.
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#pragma once

#ifndef DIRECTIONAL_GEOMETRY_CERTIFIED_QUAD_COMPLEX_ASSEMBLY_H
#define DIRECTIONAL_GEOMETRY_CERTIFIED_QUAD_COMPLEX_ASSEMBLY_H

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <variant>
#include <vector>

#include <directional/authority/AuthorityIds.h>
#include <directional/authority/ExactSourcePath.h>
#include <directional/geometry/GlobalConformityBaseline.h>
#include <directional/geometry/GlobalConformityPlan.h>
#include <directional/geometry/GlobalTopologyPlan.h>
#include <directional/geometry/QuadAssemblyResourceAdmission.h>
#include <directional/geometry/RegionQuadSupport.h>
#include <directional/geometry/SeamReciprocityCertificate.h>

namespace directional::geometry {

/** Why the regions' quads could not be assembled into one closed complex. */
enum class QuadComplexAssemblyFailureReason : std::uint8_t {
  /** The schedules, corner sides, supports and seams do not fit the plan's
   *  regions, or a seam names an occurrence no region has. */
  InputMismatch = 0,
  /** Region-local vertices identified by a seam pair or a walk node have
   *  different source points. */
  IdentifiedPointsDiffer = 1,
  /** An edge is not in exactly two quads, or a quad repeats a vertex. */
  OpenOrNonManifoldEdge = 2,
  /** An edge's two quads run it in the same direction. */
  InconsistentOrientation = 3,
  /** The quads form more than one connected component. */
  Disconnected = 4,
  /** The assembly steps exceeded the work limit. */
  WorkLimitExceeded = 5,
  /** A region-local vertex is in no global vertex or in more than one, or a
   *  global vertex names it twice or names a vertex no support has. */
  OriginNotExactlyOnce = 6,
  /** The assembly's storage (quad_complex_assembly_resources over the
   *  supports' totals) exceeds the resource budget; refused before anything
   *  is allocated. */
  ResourceBudgetExceeded = 7,
};

[[nodiscard]] const char *quad_complex_assembly_failure_reason_name(
    QuadComplexAssemblyFailureReason reason) noexcept;

struct QuadComplexAssemblyFailure {
  QuadComplexAssemblyFailureReason reason = QuadComplexAssemblyFailureReason::InputMismatch;
  std::optional<authority::NetworkRegionId> region;
  std::optional<std::size_t> localVertex;

  bool operator==(const QuadComplexAssemblyFailure &) const = default;
};

/** A region-local vertex that a global vertex stands for. */
struct AssembledVertexOrigin {
  authority::NetworkRegionId region;
  std::size_t localVertex = 0U;

  bool operator==(const AssembledVertexOrigin &) const = default;
};

struct AssembledVertex {
  authority::ExactSourcePoint point;
  std::vector<AssembledVertexOrigin> origins;

  bool operator==(const AssembledVertex &) const = default;
};

/** One output edge on a certified seam: the span it lies on and its ordinal
 *  along the span's own direction (0..count-1), the edge's two global
 *  vertices in ascending order, and the two quads that meet on it, each as
 *  (quad index, corner c) with the edge running from corner c to corner c+1
 *  of that quad, sorted. */
struct AssembledSeamEdge {
  ConformitySpanId span;
  std::size_t spanOrdinal = 0U;
  std::array<std::size_t, 2> vertices{};
  std::array<std::pair<std::size_t, std::size_t>, 2> quadSides{};
  bool operator==(const AssembledSeamEdge &) const = default;
};

/** One closed quad complex: global vertices with exact points and
 *  provenance, and quads in the regions' common orientation. Seam edges
 *  list every edge of a certified span, in seam order then span ordinal. */
struct AssembledQuadComplex {
  std::vector<AssembledVertex> vertices;
  std::vector<std::array<std::size_t, 4>> quads;
  std::vector<AssembledSeamEdge> seamEdges;

  bool operator==(const AssembledQuadComplex &) const = default;
};

using QuadComplexAssemblyResult =
    std::variant<AssembledQuadComplex, QuadComplexAssemblyFailure>;

/**
 * Checks the complex's origin inventory against the supports: every local
 * vertex of every support is an origin of exactly one global vertex, exactly
 * once, and no origin names a region or local vertex the supports lack.
 * Nothing when the inventory is exact; otherwise an OriginNotExactlyOnce
 * failure naming the first offending origin.
 */
[[nodiscard]] std::optional<QuadComplexAssemblyFailure> audit_assembled_vertex_origins(
    const std::vector<RegionQuadSupport> &supports, const AssembledQuadComplex &complex);

/** Default bound on assembly steps. */
inline constexpr std::size_t kQuadComplexAssemblyWorkLimit = std::size_t{1} << 30U;

/**
 * Assembles every region's quads into one closed complex. Region-local
 * boundary vertices are identified only by certified equivalences: a span's
 * ends and every corner by the plan walk node they sit on (all regions at a
 * node share one vertex), and a certified seam's interior ordinals by its
 * pairing (walk index i of one occurrence with n - i of the other). A span's
 * occurrence in a region is read with the side-index convention of
 * locate_region_quad_vertices. Equal points are never merged on their own,
 * and interior vertices are never merged. Every identified class must have
 * one source point. The result must be closed and manifold (every edge in
 * exactly two quads, run in opposite directions), connected, and have an exact
 * origin inventory (audit_assembled_vertex_origins). `supports`
 * holds one support per region in plan order; each step counts against
 * `workLimit`.
 */
[[nodiscard]] QuadComplexAssemblyResult assemble_certified_quad_complex(
    const GlobalTopologyPlan &topology, const std::vector<RegionBoundarySchedule> &schedules,
    const std::vector<RegionCornerSides> &sides,
    const std::vector<RegionQuadSupport> &supports, const std::vector<CertifiedSeam> &seams,
    std::size_t workLimit = kQuadComplexAssemblyWorkLimit,
    const QuadAssemblyResources &budget = kQuadAssemblyResourceBudget);

} // namespace directional::geometry

#endif
