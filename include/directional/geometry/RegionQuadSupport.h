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
#include <map>
#include <optional>
#include <variant>
#include <vector>

#include <Eigen/Core>
#include <directional/authority/AuthorityIds.h>
#include <directional/authority/ExactSourcePath.h>
#include <directional/geometry/FourSidedDiscQuadrangulation.h>
#include <directional/geometry/GlobalConformityBaseline.h>
#include <directional/geometry/GlobalTopologyPlan.h>
#include <directional/geometry/RegionFillTriangulation.h>
#include <directional/geometry/RegionSquareMap.h>
#include <directional/geometry/SourceTopologyRegions.h>

namespace directional::geometry {

/** Why a region's quad vertices could not be given exact source points. */
enum class QuadVertexSupportFailureReason : std::uint8_t {
  /** The inputs are of different regions, the embedding's side counts are
   *  not the region's, or the map has a triangle that is not strictly
   *  counter-clockwise; for the lift certificate, a support point or quad
   *  corner does not fit the disc, a point cannot be evaluated, or a face
   *  point's face has no source row with its vertices. */
  InputMismatch = 0,
  /** A quad vertex lies in no triangle image. */
  MissingLocation = 1,
  /** A quad vertex on a shared image edge or vertex reads as different
   *  source points through different triangles. */
  AmbiguousLocation = 2,
  /** A boundary quad vertex is not its A3 breakpoint's source point, or a
   *  corner quad vertex is not its corner node's point. */
  BoundaryNotConforming = 3,
  /** The exact predicate evaluations, or the lift certificate's quads,
   *  exceeded the work limit. */
  WorkLimitExceeded = 4,
  /** A walk side's count is not its span's scheduled count, or a logical
   *  side's span counts do not add up to the side's count; checked before
   *  any enumeration. */
  ScheduleInconsistent = 5,
  /** A quad vertex lies strictly inside two or more triangle images, even if
   *  they agree on its source point. */
  InsideSeveralImages = 6,
  /** The support's storage (region_quad_support_resources) exceeds the
   *  resource budget; refused before anything is allocated. */
  ResourceBudgetExceeded = 7,
  /** Projected along the quad's source support normal, a corner of the
   *  quad's emitted positions is not strictly counter-clockwise (flipped,
   *  reflex or degenerate), and the quad is not self-intersecting
   *  (certify_region_quad_lift). */
  LiftedQuadNotPositive = 8,
  /** Projected along the quad's source support normal, two opposite edges of
   *  the quad's emitted positions cross (certify_region_quad_lift). */
  LiftedQuadSelfIntersecting = 9,
  /** An interior quad vertex's published point (DESIGN "Coincidence within
   *  rounding") is a source vertex or edge of the region's boundary. */
  InteriorSnapOnBoundary = 10,
  /** An interior quad vertex's published point is the published point of
   *  another quad vertex. */
  InteriorSnapCoincident = 11,
};

[[nodiscard]] const char *quad_vertex_support_failure_reason_name(
    QuadVertexSupportFailureReason reason) noexcept;

struct QuadVertexSupportFailure {
  QuadVertexSupportFailureReason reason = QuadVertexSupportFailureReason::InputMismatch;
  std::optional<authority::NetworkRegionId> region;
  std::optional<std::size_t> quadVertex;
  /** The local quad a lift certificate refusal names. */
  std::optional<std::size_t> quad;

  bool operator==(const QuadVertexSupportFailure &) const = default;
};

/**
 * Publishes exact source points under DESIGN "Coincidence within rounding".
 * Each source vertex and edge has the threshold of its candidate triangles,
 * computed once from the source mesh. `publish` returns the published point of
 * a point located on a source face or edge, the candidates being that face's
 * corners and edges (or an edge point's ends and edge): (A) a candidate vertex
 * within its threshold, nearest then lowest id; otherwise (B) a candidate edge
 * whose perpendicular foot lies on it within the edge threshold, nearest then
 * lowest edge, published as the foot unless an end of that edge is within its
 * vertex threshold of the foot; otherwise (C) the point itself. Every
 * comparison is exact.
 */
class SourcePointPublisher {
public:
  SourcePointPublisher(const Eigen::MatrixXd &sourceVertices, const Eigen::MatrixXi &sourceFaces);

  [[nodiscard]] authority::ExactSourcePoint
  publish(const authority::ExactSourcePoint &point) const;

private:
  Eigen::MatrixXd vertices_;
  std::map<authority::SourceVertexId, double> vertexThreshold_;
  std::map<authority::SourceEdgeTopologyKey, double> edgeThreshold_;
};

/**
 * The first interior quad vertex, in disc order, whose published point differs
 * from its located point and either lies on the region's outline (a source
 * vertex or edge that a boundary vertex publishes onto; `boundary` lists the
 * boundary vertices) or is also the published point of another quad vertex.
 * Nothing when no snapped interior vertex is refused. `located`, `published`
 * and `interior` are indexed by quad vertex.
 */
[[nodiscard]] std::optional<QuadVertexSupportFailure> interior_snap_refusal(
    authority::NetworkRegionId region, const std::vector<authority::ExactSourcePoint> &located,
    const std::vector<authority::ExactSourcePoint> &published, const std::vector<bool> &interior,
    const std::vector<std::size_t> &boundary);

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
 * per vertex, all work charged against `workLimit`; a triangle whose image's
 * closed axis-aligned box excludes the vertex is skipped without its
 * orientations, since it cannot hold the vertex. A vertex strictly
 * inside two or more triangle images is refused; one on a shared image edge
 * or vertex is not. The schedule's counts are checked before anything is
 * enumerated. Work is charged, in order: one step per walk side of each
 * logical side in the schedule check; each triangle image's area, box and
 * edge-point corner coordinates 1 - t; for each (quad vertex, triangle)
 * pair, the box comparisons until one excludes the vertex, then the three
 * orientations and, for an image holding the vertex, its source point;
 * then one step per enumerated breakpoint, per boundary index and per search
 * comparison in the boundary check. Exact arithmetic is charged with the
 * square map's unit: (1 + |u|)(1 + |v|) per sum, difference, product,
 * quotient or ordering comparison of u and v, |w| being the limbs of w's
 * numerator plus those of its denominator, and (1 + n)(1 + d) for putting a
 * result with n numerator and d denominator limbs in lowest terms, charged
 * for each FieldExactRational result and each fraction built from a
 * numerator and a denominator. A charge that does not fit in std::size_t is
 * refused as WorkLimitExceeded.
 */
[[nodiscard]] RegionQuadSupportResult locate_region_quad_vertices(
    const GlobalTopologyPlan &topology, const GlobalConformityBaselinePlan &baseline,
    const RegionBoundarySchedule &schedule, const RegionCornerSides &sides,
    const RegionFillTriangulation &triangulation, const RegionSquareMap &map,
    const EmbeddedFourSidedDisc &embedded, const SourcePointPublisher &publisher,
    std::size_t workLimit = kRegionQuadSupportWorkLimit,
    const QuadAssemblyResources &budget = kQuadAssemblyResourceBudget);

/**
 * The lifted-quad certificate of one region's support, evaluated on the
 * positions the mesh emits. For local quad q, with corners c = 0..3 in disc
 * order (indices mod 4):
 * - p_c = evaluate_exact_source_point(sourceVertices, sourcePoints[corner c]),
 *   the double assembled_quad_mesh emits for that vertex, read as the exact
 *   rational it represents;
 * - n_q, the quad's source support normal: the sum, over the corners whose
 *   point is a face point, of that face's normal (b - a) x (c - a), where
 *   a, b, c are its corners in its source face row (row_for_topology); an
 *   edge or vertex point adds nothing;
 * - s_c = sign(((p_c - p_{c-1}) x (p_{c+1} - p_c)) . n_q), the orientation of
 *   corner c projected along n_q.
 * The arithmetic is exact, with no tolerance. The quad is certified when
 * every s_c > 0: projected along n_q it is then strictly convex and
 * counter-clockwise, so neither diagonal split folds or crosses, and it
 * agrees with the source orientation. Otherwise it is
 * LiftedQuadSelfIntersecting when its signs are two adjacent positives and
 * two adjacent negatives (exactly when two opposite projected edges cross),
 * and LiftedQuadNotPositive in every other case: a flipped, reflex or
 * degenerate corner, including n_q = 0. Parameter-domain positions are not
 * read. A quad with a face-point corner has n_q equal to the sum of its
 * face-point corners' face normals. A quad with none has n_q equal to the sum
 * of the distinct faces of `fill` (the region's triangulation) that its corners
 * lie on: a corner lies on a face when the face holds its source vertex or
 * both ends of its source edge, and every corner must lie on such a face.
 * Every such face's normal must have a positive dot product with n_q;
 * otherwise the quad is refused as LiftedQuadNotPositive, and so is a quad
 * with no face-point corner when `fill` is absent. Quads are checked in disc order, their exact arithmetic charged
 * against `workLimit` with locate_region_quad_vertices's unit: each corner's
 * evaluation (an edge point's 1 - t and its lowest terms; per axis and
 * weight, the weight's lowest terms, its product with the coordinate and
 * the running sum; rounding's two error differences and up to two
 * comparisons), each face normal taken into n_q and each corner's
 * differences, cross product and dot product with n_q. A
 * charge past the limit, or one that does not fit in std::size_t, is refused
 * as WorkLimitExceeded at that quad. Nothing proportional to the support is
 * allocated. Nothing when
 * every quad is certified; otherwise the first refusal, naming the region and
 * the local quad.
 */
[[nodiscard]] std::optional<QuadVertexSupportFailure> certify_region_quad_lift(
    const RegionQuadSupport &support, const Eigen::MatrixXd &sourceVertices,
    const Eigen::MatrixXi &sourceFaces, const SourceTopologyRegions &sourceAuthority,
    std::size_t workLimit = kRegionQuadSupportWorkLimit,
    const RegionFillTriangulation *fill = nullptr);

} // namespace directional::geometry

#endif
