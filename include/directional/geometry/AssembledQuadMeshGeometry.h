// This file is part of Directional, a library for directional field processing.
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#pragma once

#ifndef DIRECTIONAL_GEOMETRY_ASSEMBLED_QUAD_MESH_GEOMETRY_H
#define DIRECTIONAL_GEOMETRY_ASSEMBLED_QUAD_MESH_GEOMETRY_H

#include <cstddef>
#include <cstdint>
#include <optional>
#include <set>
#include <variant>
#include <vector>

#include <Eigen/Core>
#include <directional/authority/ExactSourcePath.h>
#include <directional/authority/FieldTransportAtlas.h>
#include <directional/geometry/CertifiedQuadComplexAssembly.h>
#include <directional/geometry/PureQuadCompletion.h>
#include <directional/geometry/SourceTopologyRegions.h>

namespace directional::geometry {

/**
 * The 3D position of an exact source point: its barycentric weights applied
 * to the source vertex coordinates, each coordinate read as the exact dyadic
 * rational its double represents, summed exactly and rounded once to the
 * nearest double (ties to even). Nothing when the point names a vertex
 * outside `sourceVertices` or the matrix is not n x 3. Deterministic.
 */
[[nodiscard]] std::optional<Eigen::Vector3d> evaluate_exact_source_point(
    const Eigen::MatrixXd &sourceVertices, const authority::ExactSourcePoint &point);

/**
 * A charge for exact rational arithmetic, consulted before each operation of
 * evaluate_exact_source_point's charged form. `operation` covers a sum,
 * difference, product or ordering comparison of u and v; `lowest_terms` a
 * fraction w put in lowest terms. Each returns false to refuse the work.
 */
class ExactArithmeticCharge {
public:
  virtual ~ExactArithmeticCharge() = default;
  [[nodiscard]] virtual bool operation(const mpq_class &u, const mpq_class &v) = 0;
  [[nodiscard]] virtual bool lowest_terms(const mpq_class &w) = 0;
};

/** Why the charged form of evaluate_exact_source_point gave no position. */
enum class ChargedEvaluationFailure {
  /** Where evaluate_exact_source_point gives nothing. */
  InputMismatch,
  /** `charge` refused an operation. */
  ChargeRefused,
};

/**
 * evaluate_exact_source_point, with its exact arithmetic charged to `charge`
 * in order: an edge point's 1 - t, then its lowest terms; for each axis and
 * weight, the weight put in lowest terms as an exact number, its product with
 * the coordinate and the running sum; then, when the sum is not a double,
 * the two rounding errors' differences and up to two comparisons of them.
 * The uncharged form is this one with a charge that never refuses, so the
 * two give the same position whenever this one gives one.
 */
[[nodiscard]] std::variant<Eigen::Vector3d, ChargedEvaluationFailure>
evaluate_exact_source_point(const Eigen::MatrixXd &sourceVertices,
                            const authority::ExactSourcePoint &point,
                            ExactArithmeticCharge &charge);

/**
 * The assembled complex as the quad mesh validate_pure_quad_completion reads:
 * vertex ids 0..n-1 in complex order, their evaluated positions, and the
 * complex's quads. Lineage and completion fields keep their defaults; the
 * validator reads none of them. Nothing when a point cannot be evaluated or
 * an id does not fit in an int.
 */
[[nodiscard]] std::optional<PureQuadMesh> assembled_quad_mesh(
    const AssembledQuadComplex &complex, const Eigen::MatrixXd &sourceVertices);

/** Why certify_region_quad_separation refused. */
enum class RegionQuadSeparationFailureReason : std::uint8_t {
  /** The mesh does not hold the supports' quads: the quad counts differ, the
   *  position matrix is not one row of three per complex vertex, an emitted
   *  quad is not its region-local quad (each corner a complex vertex with
   *  that region and local corner among its origins), a corner position is
   *  not finite, or a tested quad has three collinear corners. */
  InputMismatch = 0,
  /** A region's steps exceeded the work limit. */
  WorkLimitExceeded = 1,
  /** Two quads of one region that share no vertex have a point in common. */
  QuadsIntersect = 2,
};

[[nodiscard]] const char *region_quad_separation_failure_reason_name(
    RegionQuadSeparationFailureReason reason) noexcept;

struct RegionQuadSeparationFailure {
  RegionQuadSeparationFailureReason reason = RegionQuadSeparationFailureReason::InputMismatch;
  std::optional<authority::NetworkRegionId> region;
  /** The region-local quad refused, or the first quad of the pair. */
  std::optional<std::size_t> quad;
  /** The second quad of the pair being tested. */
  std::optional<std::size_t> otherQuad;

  bool operator==(const RegionQuadSeparationFailure &) const = default;
};

/**
 * Certifies that no two quads of one region in the emitted mesh meet unless
 * they share a vertex. `mesh` is assembled_quad_mesh's mesh of `complex`;
 * `supports` are the complex's supports in assembly order, and the complex
 * lists their quads region by region in that order, each region's in local
 * order. Every emitted quad is first bound to its local quad through the
 * complex's vertex origins.
 *
 * A quad's point set is the union of the four triangles of its two diagonal
 * splits (corners 0 1 2, 0 2 3, 0 1 3 and 1 2 3), closed, so whichever split
 * a reader triangulates is covered and a touch at one point counts. Two
 * quads that share a mesh vertex id are not tested, as in the mesh
 * validators; the id is the emitted one, so vertices the assembly identified
 * at a node or seam count as shared, and equal positions under different ids
 * do not. Quads of different regions are not tested. Every other pair whose
 * corner bounding boxes overlap is tested on the emitted doubles, read as the
 * rationals they represent, with exact orientation signs and no tolerance.
 *
 * Per region, against a fresh `workLimit`: one step per quad to bind it, then
 * one step per pair (first, second), first < second, in local order, before
 * the pair is tested. Nothing proportional to the mesh is allocated. Nothing
 * when every region is separated; otherwise the first refusal in support
 * order, naming the region and its local quads.
 */
[[nodiscard]] std::optional<RegionQuadSeparationFailure> certify_region_quad_separation(
    const PureQuadMesh &mesh, const AssembledQuadComplex &complex,
    const std::vector<RegionQuadSupport> &supports,
    std::size_t workLimit = kRegionQuadSupportWorkLimit);

/** Why assembled_mesh_source_provenance refused. */
enum class AssembledMeshProvenanceFailureReason : std::uint8_t {
  /** The source authority is not bound to the source faces and vertices, or
   *  the mesh is not assembled_quad_mesh's mesh of the complex (vertex count,
   *  id or position differs), or a complex point is not canonical. */
  InputMismatch = 0,
  /** No source face row carries the point's support. */
  MissingSourceFace = 1,
  /** The rows carrying the point's support lie in more than one topology
   *  region or isolation sheet, so no single row fixes its region and sheet. */
  AmbiguousSourceSheet = 2,
  /** The materialized ownership closure refused the written lineage: no
   *  canonical source chart is published for the point's support in its
   *  region and sheet, or the support, owner or source binding does not
   *  close. Nothing is published. */
  UnclosedSourceAuthority = 3,
  /** The vertex's stitch or authoritative identity cannot be certified: it
   *  stands for no region-local vertex, its canonical origin does not fit the
   *  identity's integers, or canonical_authoritative_identity refuses its
   *  typed authority. Nothing is published. */
  UncertifiedVertexIdentity = 4,
  /** Trial: a rail class vertex has an incident quad corner with no neighbouring source band. */
  CornerBandUnresolved = 5,
  /** Trial: the neighbouring corners of a rail class vertex name two different source bands. */
  CornerBandConflict = 6,
  /** Trial: a quad corner's source band is not among the bands of the vertex's fan. */
  CornerBandNotInFan = 7,
  /** Trial: the quad lineage needed for canonical quad ordinals is missing or repeats a key. */
  QuadLineageMissing = 8,
  /** Trial (rail evidence): rail seam edges are given but no field transport atlas is. */
  RailTransportMissing = 9,
  /** Trial (rail evidence): a rail source edge's transport is missing or not the inverse of its reverse. */
  RailTransportInvalid = 10,
  /** Trial (rail evidence): a rail source edge has a nonzero singularity at an endpoint. */
  RailSingularEndpoint = 11,
  /** Trial (rail evidence): a rail seam edge's quads, or its source faces, do not lie in two bands. */
  RailSeamBandMismatch = 12,
  /** Trial (rail evidence): an edge between two bands is not a rail seam edge. */
  RailEdgeWithoutRecord = 13,
  /** Trial (rail evidence): an arc's seam ordinals are not exactly 0..n-1 once each. */
  RailArcOrdinalGap = 14,
  /** Trial (rail evidence): a rail vertex's quads meet more than two bands, or its records name different band pairs. */
  RailVertexBandCount = 15,
  /** Trial (rail evidence): two records at one rail vertex give different component pairs. */
  RailVertexComponentMismatch = 16,
  /** Trial (rail evidence): a rail route or its selected path cannot be built or matched. */
  RailRouteRefused = 17,
  /** Trial (rail evidence): a rail record does not name two distinct owner vertices. */
  RailRecordOwnerCount = 18,
  /** SCRATCH TRIAL (rail tree): the rails at one vertex do not join all of its bands. */
  RailBandsNotConnected = 19,
  /** SCRATCH TRIAL (rail tree): a rail closing a band cycle at a vertex does not compose to the vertex's holonomy. */
  RailCycleHolonomyMismatch = 20,
};

[[nodiscard]] const char *assembled_mesh_provenance_failure_reason_name(
    AssembledMeshProvenanceFailureReason reason) noexcept;

struct AssembledMeshProvenanceFailure {
  AssembledMeshProvenanceFailureReason reason =
      AssembledMeshProvenanceFailureReason::InputMismatch;
  /** The first refused complex vertex; nothing only when the refusal is not
   *  about one vertex (the source binding, the vertex counts or the closure,
   *  which reports no vertex). */
  std::optional<std::size_t> vertex;

  bool operator==(const AssembledMeshProvenanceFailure &) const = default;
};

using AssembledMeshProvenanceResult =
    std::variant<PureQuadMesh, AssembledMeshProvenanceFailure>;

/** A seam edge that lies on a hard rail: the rail, and the one rail source
 *  edge that its mandatory arc is bound to. */
struct RailSeamEdge {
  AssembledSeamEdge seam;
  authority::HardRailId rail;
  authority::SourceEdgeTopologyKey sourceEdge;

  bool operator==(const RailSeamEdge &) const = default;
};

/**
 * `mesh`, assembled_quad_mesh's mesh of `complex`, with one source provenance
 * point and one source-triangle lineage record per vertex, read from the
 * complex's exact source points:
 * - face: the row of a face point; for an edge or vertex point, the lowest
 *   row containing it, once every row containing it has the same topology
 *   region and isolation sheet;
 * - barycentric weights in that row's corner order, each the exact weight
 *   rounded once to the nearest double; component and sheet are the row's;
 * - position: the mesh's vertex position (the exact point rounded once),
 *   unchanged; squared distance zero;
 * - lineage: the vertex as output and local vertex, SourceTriangle, the
 *   provenance point, the mesh's source patch, and the exact point's support.
 * The written mesh then goes through the single typed-authority closure,
 * pure_quad_detail::validate_materialized_completion_domain_ownership, with no
 * hard-feature edges: each lineage gets its row's topology region and
 * isolation sheet and the canonical source charts of the rows incident to
 * its support in that region and sheet. Each vertex then gets its stitch
 * identity from its canonical origin, the least (region index, local vertex)
 * among complex.vertices[v].origins: kind ArrangementBoundaryNode when the
 * vertex stands for more than one region-local vertex, GeneratedPatchInterior
 * otherwise; values {region index, local vertex}; and the lineage's topology
 * regions and isolation sheets. Origin order, output row, source patch and
 * source face rows take no part. Its authoritative identity is
 * pure_quad_detail::canonical_authoritative_identity of that lineage, with no
 * hard-feature edges. Face lineage, and so every face cycle hash, is not
 * written, and the mesh's quad lineage, backend and source patch are kept.
 * The complex is closed by construction (assemble_certified_quad_complex).
 * Refuses at the first offending vertex in complex order, then as
 * UnclosedSourceAuthority if the closure refuses, then as
 * UncertifiedVertexIdentity at the first vertex whose identity cannot be
 * certified; a refusal publishes nothing. Deterministic.
 */
[[nodiscard]] AssembledMeshProvenanceResult assembled_mesh_source_provenance(
    const PureQuadMesh &mesh, const AssembledQuadComplex &complex,
    const Eigen::MatrixXd &sourceVertices, const Eigen::MatrixXi &sourceFaces,
    const SourceTopologyRegions &sourceAuthority,
    // SCRATCH TRIAL: hard-feature edges for the ownership closure; nullptr keeps the old call.
    const std::set<authority::SourceEdgeTopologyKey> *hardFeatureEdges = nullptr,
    // SCRATCH TRIAL: rail seam edges that get one HardRail record each and the selected paths; with the
    // atlas, which gives their transports. nullptr keeps the old call.
    const std::vector<RailSeamEdge> *railSeams = nullptr,
    const authority::FieldTransportAtlas *atlas = nullptr);

/**
 * The PureQuadFaceLineage::region value that names `region`: its plan index.
 * Nothing when the index does not fit an int. face_lineage_network_region is
 * the inverse; these two are the only conversion between the two forms.
 */
[[nodiscard]] std::optional<int> face_lineage_region(authority::NetworkRegionId region) noexcept;

/**
 * The network region that the PureQuadFaceLineage::region value `region`
 * names among a plan's `regionCount` regions; nothing for a negative value or
 * one outside the plan.
 */
[[nodiscard]] std::optional<authority::NetworkRegionId> face_lineage_network_region(
    int region, std::size_t regionCount);

/** Why assembled_mesh_quad_lineage refused. */
enum class AssembledMeshQuadLineageFailureReason : std::uint8_t {
  /** The supports' quads do not number the mesh's quads, the count does not
   *  fit an int, a mesh quad is not four complex vertex ids, or a region
   *  index does not fit an int. */
  InputMismatch = 0,
  /** Two supports name the same region, so a (region, local quad) pair would
   *  be recorded twice. */
  RegionRepeated = 1,
  /** An emitted quad is not its region-local quad: some corner c is not a
   *  complex vertex with origin {region, local quad corner c}. */
  QuadOriginMismatch = 2,
};

[[nodiscard]] const char *assembled_mesh_quad_lineage_failure_reason_name(
    AssembledMeshQuadLineageFailureReason reason) noexcept;

struct AssembledMeshQuadLineageFailure {
  AssembledMeshQuadLineageFailureReason reason =
      AssembledMeshQuadLineageFailureReason::InputMismatch;
  std::optional<authority::NetworkRegionId> region;
  /** The region-local quad refused. */
  std::optional<std::size_t> quad;

  bool operator==(const AssembledMeshQuadLineageFailure &) const = default;
};

using AssembledMeshQuadLineageResult =
    std::variant<PureQuadMesh, AssembledMeshQuadLineageFailure>;

/**
 * `mesh`, assembled_quad_mesh's mesh of `complex`, as one certified region
 * assembly patch with one quad lineage record per quad. `supports` are the
 * complex's supports in assembly order, and the mesh lists their quads region
 * by region in that order, each region's in local order. Output quad o, the
 * q-th quad of support r, is bound only when every corner c of mesh.quads[o]
 * is a complex vertex whose origins include {supports[r].region,
 * supports[r].disc.quads[q][c]}, corner for corner in cyclic order.
 * Its record: outputQuad o, sourcePatch 0, operation CertifiedRegionAssembly,
 * operationLocalQuad q, region face_lineage_region(supports[r].region),
 * completionVariant 0, boundaryOnly false, and both cycle hashes 0 (no vertex
 * identity is computed here). The mesh's source patch becomes 0, the whole
 * closed complex being one patch, and its backend CertifiedRegionAssembly;
 * vertices, positions, quads and vertex lineage are unchanged. Checked in
 * order: the counts and corner ids, distinct regions, then each quad's
 * binding in support order. A refusal returns only the failure, naming the
 * region and local quad when it concerns one. Deterministic; nothing is
 * printed.
 */
[[nodiscard]] AssembledMeshQuadLineageResult assembled_mesh_quad_lineage(
    const PureQuadMesh &mesh, const AssembledQuadComplex &complex,
    const std::vector<RegionQuadSupport> &supports);

/** Why assembled_mesh_face_cycle_hashes refused. */
enum class AssembledMeshFaceCycleHashFailureReason : std::uint8_t {
  /** The quad lineage does not number the mesh's quads row for row (count or
   *  outputQuad), a quad is not four corners, or a corner is not a vertex
   *  lineage row whose output vertex is that corner. */
  InputMismatch = 0,
  /** A corner's stitch or authoritative identity is not valid, so no cycle
   *  hash of the quad would stand for certified identities. */
  UncertifiedCornerIdentity = 1,
};

[[nodiscard]] const char *assembled_mesh_face_cycle_hash_failure_reason_name(
    AssembledMeshFaceCycleHashFailureReason reason) noexcept;

struct AssembledMeshFaceCycleHashFailure {
  AssembledMeshFaceCycleHashFailureReason reason =
      AssembledMeshFaceCycleHashFailureReason::InputMismatch;
  /** The refused output quad; nothing when the quad and lineage counts differ. */
  std::optional<std::size_t> quad;
  /** The corner vertex whose identity is not valid. */
  std::optional<std::size_t> vertex;

  bool operator==(const AssembledMeshFaceCycleHashFailure &) const = default;
};

using AssembledMeshFaceCycleHashResult =
    std::variant<PureQuadMesh, AssembledMeshFaceCycleHashFailure>;

/**
 * `mesh` with both cycle hashes of every quad lineage record written from the
 * vertex identities already published on its vertex lineage. Record o's
 * corners are mesh.quads[o] in emitted order, each a vertex lineage row;
 * canonicalStitchCycleHash is pure_quad_detail::canonical_stitch_cycle_hash
 * of the corners' stitch identities and canonicalAuthoritativeCycleHash that
 * of their authoritative identities. The stored values are not read. Every
 * other field is unchanged. Checked in quad order: the counts, then for each
 * quad its row, its corner count, and each corner's row and identities in
 * corner order. A quad with a corner whose stitch or authoritative identity
 * is not valid is refused, never hashed; a refusal returns only the failure.
 * Deterministic; nothing is printed.
 */
[[nodiscard]] AssembledMeshFaceCycleHashResult assembled_mesh_face_cycle_hashes(
    const PureQuadMesh &mesh);

} // namespace directional::geometry

#endif
