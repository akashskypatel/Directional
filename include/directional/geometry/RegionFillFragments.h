// This file is part of Directional, a library for directional field processing.
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#pragma once

#ifndef DIRECTIONAL_GEOMETRY_REGION_FILL_FRAGMENTS_H
#define DIRECTIONAL_GEOMETRY_REGION_FILL_FRAGMENTS_H

#include <array>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <variant>
#include <vector>

#include <Eigen/Core>
#include <directional/authority/AuthorityIds.h>
#include <directional/authority/ExactSourcePath.h>
#include <directional/geometry/GlobalTopologyPlan.h>
#include <directional/geometry/SourceTopologyRegions.h>

namespace directional::geometry {

/** Why the plan's regions could not be read as exact fragment polygons. */
enum class RegionFillFragmentsFailureReason : std::uint8_t {
  /** The source faces and authority do not form a source index. */
  SourceIndexUnavailable = 0,
  /** An end of an arc's piece does not lie on the piece's face or edge. */
  PiecePointNotOnCarrier = 1,
  /** Inside a source face two arc pieces cross, overlap or repeat, or two
   *  pieces leave one point in the same direction. */
  FaceGraphNotPlanar = 2,
  /** The pieces and edge intervals inside a source face do not form one
   *  connected graph. */
  FaceGraphDisconnected = 3,
  /** A face-local fragment boundary visits a point twice. */
  FragmentNotSimple = 4,
  /** A fragment's pieces belong to different regions or to no region walk,
   *  or a fragment without pieces lies in a face that is not listed by
   *  exactly one region. */
  FragmentRegionAmbiguous = 5,
  /** A fragment's region does not list the fragment's source face. */
  FragmentNotListedByRegion = 6,
  /** A region lists a source face in which it has no fragment. */
  RegionFaceWithoutFragment = 7,
  /** An arc piece on a source edge is not covered in full by the edge
   *  intervals of a face, or its edge belongs to no indexed face. Its darts
   *  cannot be assigned, so it is refused instead of joined as interior. */
  ArcPieceNotCovered = 8,
  /** Two arc pieces cover one interval of a source edge. */
  ArcPieceOverlap = 9,
};

[[nodiscard]] const char *region_fill_fragments_failure_reason_name(
    RegionFillFragmentsFailureReason reason) noexcept;

struct RegionFillFragmentsFailure {
  RegionFillFragmentsFailureReason reason =
      RegionFillFragmentsFailureReason::SourceIndexUnavailable;
  std::optional<authority::SourceFaceTopologyKey> sourceFace;
  std::optional<authority::NetworkRegionId> region;

  auto operator<=>(const RegionFillFragmentsFailure &) const = default;
};

/** One fragment vertex: its exact source point and its barycentric
 *  coordinates in the fragment face's oriented corner order. */
struct RegionFillVertex {
  authority::ExactSourcePoint point;
  std::array<authority::FieldExactRational, 3> barycentric;

  auto operator<=>(const RegionFillVertex &) const = default;
};

/** An oriented arc piece on a fragment's boundary: the region-walk dart
 *  (arc, orientation) that the piece belongs to. Each dart belongs to one
 *  region walk, so it identifies one boundary occurrence in the plan. */
struct RegionFillDart {
  authority::NetworkArcId arc;
  authority::Orientation orientation = authority::Orientation::Forward;

  auto operator<=>(const RegionFillDart &) const = default;
};

/** The part of one source face that one region covers, as a closed ring of
 *  exact points, counter-clockwise in the face's source orientation. Ring
 *  vertices are face corners, points where an arc meets a face edge, and
 *  arc piece ends inside the face. */
struct RegionFillFragment {
  authority::SourceFaceTopologyKey face;
  /** The face's corners in source orientation (its source face row). */
  std::array<authority::SourceVertexId, 3> corners;
  std::vector<RegionFillVertex> ring;
  /** ringDarts[i] is the arc-piece dart of the ring edge from ring[i] to
   *  ring[i+1], or nullopt when that edge is interior to the region. */
  std::vector<std::optional<RegionFillDart>> ringDarts;

  auto operator<=>(const RegionFillFragment &) const = default;
};

/** Every fragment of one A2b region, ordered by source face. */
struct RegionFillDomain {
  authority::NetworkRegionId region;
  std::vector<RegionFillFragment> fragments;

  auto operator<=>(const RegionFillDomain &) const = default;
};

using RegionFillFragmentsResult =
    std::variant<std::vector<RegionFillDomain>, RegionFillFragmentsFailure>;

/**
 * The exact fragment polygons of every region of `topology`, in plan region
 * order. In each source face the arc pieces that cross it and the face edge
 * intervals between consecutive arc points form a planar graph in the face's
 * barycentric coordinates; every bounded face of that graph is a fragment.
 * A fragment bounded by an arc piece belongs to the region whose walk runs
 * the piece with the fragment on its left; a fragment of a face no piece
 * crosses belongs to the one region that lists the face. Read-only; exact
 * rational arithmetic only.
 */
[[nodiscard]] RegionFillFragmentsResult build_region_fill_fragments(
    const Eigen::MatrixXi &sourceFaces, std::size_t sourceVertexCount,
    const SourceTopologyRegions &sourceAuthority,
    const GlobalTopologyPlan &topology);

} // namespace directional::geometry

#endif
