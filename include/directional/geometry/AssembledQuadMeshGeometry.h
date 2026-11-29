// This file is part of Directional, a library for directional field processing.
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#pragma once

#ifndef DIRECTIONAL_GEOMETRY_ASSEMBLED_QUAD_MESH_GEOMETRY_H
#define DIRECTIONAL_GEOMETRY_ASSEMBLED_QUAD_MESH_GEOMETRY_H

#include <optional>

#include <Eigen/Core>
#include <directional/authority/ExactSourcePath.h>
#include <directional/geometry/CertifiedQuadComplexAssembly.h>
#include <directional/geometry/PureQuadCompletion.h>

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

} // namespace directional::geometry

#endif
