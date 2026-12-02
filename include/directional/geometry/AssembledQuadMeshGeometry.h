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
#include <variant>

#include <Eigen/Core>
#include <directional/authority/ExactSourcePath.h>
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
 * The assembled complex as the quad mesh validate_pure_quad_completion reads:
 * vertex ids 0..n-1 in complex order, their evaluated positions, and the
 * complex's quads. Lineage and completion fields keep their defaults; the
 * validator reads none of them. Nothing when a point cannot be evaluated or
 * an id does not fit in an int.
 */
[[nodiscard]] std::optional<PureQuadMesh> assembled_quad_mesh(
    const AssembledQuadComplex &complex, const Eigen::MatrixXd &sourceVertices);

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
};

[[nodiscard]] const char *assembled_mesh_provenance_failure_reason_name(
    AssembledMeshProvenanceFailureReason reason) noexcept;

struct AssembledMeshProvenanceFailure {
  AssembledMeshProvenanceFailureReason reason =
      AssembledMeshProvenanceFailureReason::InputMismatch;
  /** The first refused complex vertex; nothing only when the refusal is not
   *  about one vertex (the source binding or the vertex counts). */
  std::optional<std::size_t> vertex;

  bool operator==(const AssembledMeshProvenanceFailure &) const = default;
};

using AssembledMeshProvenanceResult =
    std::variant<PureQuadMesh, AssembledMeshProvenanceFailure>;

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
 * Lineage region, sheet and chart lists stay empty for the ownership closure
 * (pure_quad_detail::validate_materialized_completion_domain_ownership) to
 * derive; face lineage is not written; hard-feature edges are not read. The
 * complex is closed by construction (assemble_certified_quad_complex).
 * Refuses at the first offending vertex in complex order. Deterministic.
 */
[[nodiscard]] AssembledMeshProvenanceResult assembled_mesh_source_provenance(
    const PureQuadMesh &mesh, const AssembledQuadComplex &complex,
    const Eigen::MatrixXd &sourceVertices, const Eigen::MatrixXi &sourceFaces,
    const SourceTopologyRegions &sourceAuthority);

} // namespace directional::geometry

#endif
