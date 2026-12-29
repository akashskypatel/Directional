// This file is part of Directional, a library for directional field processing.
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#pragma once

#ifndef DIRECTIONAL_GEOMETRY_SEAM_RECIPROCITY_CERTIFICATE_H
#define DIRECTIONAL_GEOMETRY_SEAM_RECIPROCITY_CERTIFICATE_H

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <variant>
#include <vector>

#include <directional/authority/AuthorityIds.h>
#include <directional/geometry/GlobalConformityBaseline.h>
#include <directional/geometry/GlobalTopologyPlan.h>
#include <directional/geometry/RegionQuadSupport.h>

namespace directional::geometry {

/** Why the regions' quad supports do not meet reciprocally along a span. */
enum class SeamReciprocityFailureReason : std::uint8_t {
  /** The schedules, corner sides and supports do not fit the plan's regions,
   *  or a span's ordinals do not fit inside one logical side. */
  InputMismatch = 0,
  /** A span the plan's walks use twice has fewer than two occurrences. */
  MissingReciprocalOccurrence = 1,
  /** A span has more occurrences than the plan's walks use it. */
  DuplicateOccurrence = 2,
  /** A shared span's two occurrences run the same way along it. */
  OrientationNotOpposite = 3,
  /** A shared span's two occurrences have different counts. */
  CountMismatch = 4,
  /** The two regions give different source points for one ordinal. */
  SeamPointMismatch = 5,
  /** An arc the plan's walks use twice is named by no schedule, or no
   *  certified seam consumes it. */
  MissingExpectedSeam = 6,
  /** A schedule or a certified seam takes an arc for a region or walk
   *  orientation that the plan's walks do not use it with. */
  WrongOwner = 7,
  /** A logical side's spans add up to fewer breakpoints than the side's
   *  scheduled count. */
  UnderConsumedSide = 8,
};

[[nodiscard]] const char *seam_reciprocity_failure_reason_name(
    SeamReciprocityFailureReason reason) noexcept;

struct SeamReciprocityFailure {
  SeamReciprocityFailureReason reason = SeamReciprocityFailureReason::InputMismatch;
  std::optional<ConformitySpanId> span;
  std::optional<EInt> ordinal;
  std::optional<authority::NetworkRegionId> region;

  bool operator==(const SeamReciprocityFailure &) const = default;
};

/** One region's occurrence of a span: its logical side, the side index at
 *  which its walk enters the span, and whether the walk runs along the span's
 *  chain direction. */
struct SeamOccurrence {
  authority::NetworkRegionId region;
  std::size_t side = 0U;
  std::size_t startIndex = 0U;
  bool alongSpan = true;

  bool operator==(const SeamOccurrence &) const = default;
};

/** A span shared by two regions whose supports meet on it point for point. */
struct CertifiedSeam {
  ConformitySpanId span;
  EInt count;
  std::array<SeamOccurrence, 2> occurrences;

  bool operator==(const CertifiedSeam &) const = default;
};

using SeamReciprocityResult =
    std::variant<std::vector<CertifiedSeam>, SeamReciprocityFailure>;

/**
 * Certifies, for every span that the plan's region walks use twice, that the
 * regions' quad supports meet on it reciprocally: exactly two occurrences,
 * opposite orientations, equal counts, and source points equal in reversed
 * walk order (walk index i of one against n - i of the other, both ends
 * included). Spans used once may occur at most once. A span's occurrence in a
 * region is read with the side-index convention of locate_region_quad_vertices:
 * the side's spans in walk order, each counted once per incidence, breakpoint
 * ordinal o at side index start + o along the span and start + n - o against
 * it. `supports` holds one support per region; schedules and corner sides are
 * in plan region order. Read-only; one certified seam per shared span, in span
 * order.
 *
 * Consumption is checked against an inventory read from the plan's walks
 * alone: every arc two walk occurrences use is an expected seam whose owners
 * are those (region, orientation) occurrences. Every schedule side must name
 * an arc occurrence of its region's walk; every expected arc must be named by
 * some schedule and consumed by exactly one certified seam whose two
 * occurrences are its owners; and every logical side's spans must consume the
 * side's scheduled count exactly.
 */
[[nodiscard]] SeamReciprocityResult certify_seam_reciprocity(
    const GlobalTopologyPlan &topology, const std::vector<RegionBoundarySchedule> &schedules,
    const std::vector<RegionCornerSides> &sides,
    const std::vector<RegionQuadSupport> &supports);

} // namespace directional::geometry

#endif
