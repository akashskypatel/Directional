#include <directional/geometry/SeamReciprocityCertificate.h>

#include <algorithm>
#include <map>
#include <set>
#include <string>
#include <utility>

namespace directional::geometry {
namespace {

using Reason = SeamReciprocityFailureReason;

SeamReciprocityFailure refused(const Reason reason,
                               std::optional<ConformitySpanId> span = std::nullopt,
                               std::optional<EInt> ordinal = std::nullopt,
                               std::optional<authority::NetworkRegionId> region = std::nullopt) {
  return SeamReciprocityFailure{reason, span, std::move(ordinal), region};
}

// A non-negative exact count that fits in std::size_t.
std::optional<std::size_t> to_size(const EInt &value) {
  if (value < EInt(0)) return std::nullopt;
  const std::string text = value.to_string();
  if (text.size() > 18U) return std::nullopt;
  return static_cast<std::size_t>(std::stoull(text));
}

struct Occurrence {
  SeamOccurrence where;
  EInt count;
  /** Source points in walk order, walk index 0..count. */
  std::vector<authority::ExactSourcePoint> points;
  /** The walk's arc occurrences the occurrence consumes. */
  std::vector<GlobalTopologyOrientedArc> arcs;
};

/** A region walk's use of an arc. */
using ArcOwner = std::pair<authority::NetworkRegionId, authority::Orientation>;

// The first owner in `named` that `expected` does not have, counted with
// multiplicity; nothing when every named owner is expected.
std::optional<ArcOwner> first_unexpected_owner(const std::vector<ArcOwner> &named,
                                               std::vector<ArcOwner> expected) {
  for (const ArcOwner &owner : named) {
    const auto found = std::find(expected.begin(), expected.end(), owner);
    if (found == expected.end()) return owner;
    expected.erase(found);
  }
  return std::nullopt;
}

} // namespace

const char *seam_reciprocity_failure_reason_name(
    const SeamReciprocityFailureReason reason) noexcept {
  switch (reason) {
  case Reason::InputMismatch:
    return "input-mismatch";
  case Reason::MissingReciprocalOccurrence:
    return "missing-reciprocal-occurrence";
  case Reason::DuplicateOccurrence:
    return "duplicate-occurrence";
  case Reason::OrientationNotOpposite:
    return "orientation-not-opposite";
  case Reason::CountMismatch:
    return "count-mismatch";
  case Reason::SeamPointMismatch:
    return "seam-point-mismatch";
  case Reason::MissingExpectedSeam:
    return "missing-expected-seam";
  case Reason::WrongOwner:
    return "wrong-owner";
  case Reason::UnderConsumedSide:
    return "under-consumed-side";
  }
  return "unknown";
}

SeamReciprocityResult certify_seam_reciprocity(
    const GlobalTopologyPlan &topology, const std::vector<RegionBoundarySchedule> &schedules,
    const std::vector<RegionCornerSides> &sides,
    const std::vector<RegionQuadSupport> &supports) {
  const auto &regions = topology.regions();
  if (schedules.size() != regions.size() || sides.size() != regions.size()) {
    return refused(Reason::InputMismatch);
  }
  // How often the plan's walks use each arc, and by which owners.
  std::map<authority::NetworkArcId, std::size_t> walkUses;
  std::map<authority::NetworkArcId, std::vector<ArcOwner>> walkOwners;
  std::map<authority::NetworkRegionId, std::size_t> regionIndex;
  for (std::size_t r = 0U; r < regions.size(); ++r) {
    if (schedules[r].region != regions[r].id || sides[r].region != regions[r].id) {
      return refused(Reason::InputMismatch, std::nullopt, std::nullopt, regions[r].id);
    }
    regionIndex.emplace(regions[r].id, r);
    for (const auto &oriented : regions[r].boundary) {
      ++walkUses[oriented.arc];
      walkOwners[oriented.arc].push_back({regions[r].id, oriented.orientation});
    }
  }

  // The schedules name only their walks' arc occurrences, and every expected
  // seam at least once.
  std::map<authority::NetworkArcId, std::vector<ArcOwner>> scheduledOwners;
  for (std::size_t r = 0U; r < regions.size(); ++r) {
    for (const auto &walkSide : schedules[r].sides) {
      scheduledOwners[walkSide.arc.arc].push_back({regions[r].id, walkSide.arc.orientation});
    }
  }
  for (const auto &[arc, named] : scheduledOwners) {
    const auto expected = walkOwners.find(arc);
    const auto unexpected = first_unexpected_owner(
        named, expected != walkOwners.end() ? expected->second : std::vector<ArcOwner>{});
    if (unexpected) return refused(Reason::WrongOwner, std::nullopt, std::nullopt, unexpected->first);
  }
  for (const auto &[arc, owners] : walkOwners) {
    if (owners.size() == 2U && scheduledOwners.count(arc) == 0U) {
      return refused(Reason::MissingExpectedSeam, std::nullopt, std::nullopt, owners.front().first);
    }
  }

  // Every occurrence each support gives, by span.
  std::map<ConformitySpanId, std::vector<Occurrence>> occurrences;
  std::set<authority::NetworkRegionId> supported;
  for (const RegionQuadSupport &support : supports) {
    const auto found = regionIndex.find(support.region);
    if (found == regionIndex.end() || !supported.insert(support.region).second) {
      return refused(Reason::InputMismatch, std::nullopt, std::nullopt, support.region);
    }
    const auto &schedule = schedules[found->second];
    const auto &regionSides = sides[found->second];
    const auto &disc = support.disc;
    const std::size_t boundarySize = disc.boundary.size();
    if (regionSides.sides.size() != 4U || schedule.sides.empty() || boundarySize == 0U ||
        support.sourcePoints.size() != disc.vertexCount) {
      return refused(Reason::InputMismatch, std::nullopt, std::nullopt, support.region);
    }
    for (std::size_t k = 0U; k < 4U; ++k) {
      const std::size_t end = k == 3U ? boundarySize : disc.sideStarts[k + 1U];
      const auto sideCount = to_size(regionSides.sides[k].count);
      if (end < disc.sideStarts[k] || !sideCount || end - disc.sideStarts[k] != *sideCount) {
        return refused(Reason::InputMismatch, std::nullopt, std::nullopt, support.region);
      }
      std::size_t offset = 0U;
      std::map<std::size_t, std::pair<ConformitySpanId, std::size_t>> counted;
      for (std::size_t t = 0U; t < regionSides.sides[k].scheduleSideCount; ++t) {
        const auto &walkSide =
            schedule.sides[(regionSides.sides[k].firstScheduleSide + t) % schedule.sides.size()];
        const auto known = counted.find(walkSide.incidence.canonicalBoundaryOccurrenceOrdinal);
        if (known != counted.end()) {
          occurrences[known->second.first][known->second.second].arcs.push_back(walkSide.arc);
          continue;
        }
        const auto count = to_size(walkSide.spanCount);
        if (!count || *count > *sideCount - offset) {
          return refused(Reason::InputMismatch, walkSide.span, std::nullopt, support.region);
        }
        Occurrence occurrence{{support.region, k, offset, walkSide.alongSpan},
                              walkSide.spanCount,
                              {},
                              {walkSide.arc}};
        occurrence.points.reserve(*count + 1U);
        for (std::size_t i = 0U; i <= *count; ++i) {
          const std::size_t vertex = disc.boundary[(disc.sideStarts[k] + offset + i) % boundarySize];
          if (vertex >= support.sourcePoints.size()) {
            return refused(Reason::InputMismatch, walkSide.span, std::nullopt, support.region);
          }
          occurrence.points.push_back(support.sourcePoints[vertex]);
        }
        counted.emplace(walkSide.incidence.canonicalBoundaryOccurrenceOrdinal,
                        std::pair{walkSide.span, occurrences[walkSide.span].size()});
        occurrences[walkSide.span].push_back(std::move(occurrence));
        offset += *count;
      }
      if (offset != *sideCount) {
        return refused(Reason::UnderConsumedSide, std::nullopt, std::nullopt, support.region);
      }
    }
  }

  // Every span the schedules name, against the number of walk uses.
  std::set<ConformitySpanId> spans;
  for (const auto &schedule : schedules) {
    for (const auto &walkSide : schedule.sides) spans.insert(walkSide.span);
  }
  for (const auto &[span, found] : occurrences) {
    (void)found;
    if (spans.count(span) == 0U) return refused(Reason::InputMismatch, span);
  }
  std::vector<CertifiedSeam> seams;
  // The arc occurrences each certified seam consumes, by owner.
  std::map<authority::NetworkArcId, std::vector<std::pair<std::size_t, ArcOwner>>> consumed;
  for (const ConformitySpanId &span : spans) {
    const auto uses = walkUses.find(span.network_arc());
    const std::size_t allowed = uses != walkUses.end() ? uses->second : 0U;
    const auto found = occurrences.find(span);
    const std::size_t present = found != occurrences.end() ? found->second.size() : 0U;
    if (present > allowed) return refused(Reason::DuplicateOccurrence, span);
    if (allowed != 2U) continue;
    if (present < 2U) return refused(Reason::MissingReciprocalOccurrence, span);
    const Occurrence &first = found->second[0];
    const Occurrence &second = found->second[1];
    if (first.where.alongSpan == second.where.alongSpan) {
      return refused(Reason::OrientationNotOpposite, span);
    }
    if (first.count != second.count || first.points.size() != second.points.size()) {
      return refused(Reason::CountMismatch, span);
    }
    const std::size_t n = first.points.size() - 1U;
    for (std::size_t i = 0U; i <= n; ++i) {
      if (first.points[i] != second.points[n - i]) {
        const auto index = EInt(static_cast<long long>(i));
        return refused(Reason::SeamPointMismatch, span,
                       first.where.alongSpan ? index : first.count - index);
      }
    }
    for (const Occurrence *occurrence : {&first, &second}) {
      for (const GlobalTopologyOrientedArc &oriented : occurrence->arcs) {
        consumed[oriented.arc].push_back(
            {seams.size(), {occurrence->where.region, oriented.orientation}});
      }
    }
    seams.push_back(CertifiedSeam{span, first.count, {first.where, second.where}});
  }

  // Every expected seam is consumed exactly once, by one seam whose two
  // occurrences are its owners; no seam consumes any other arc.
  for (const auto &[arc, uses] : consumed) {
    const auto owners = walkOwners.find(arc);
    std::vector<ArcOwner> by;
    for (const auto &use : uses) by.push_back(use.second);
    if (owners == walkOwners.end() || owners->second.size() != 2U || uses.size() != 2U ||
        uses[0].first != uses[1].first || first_unexpected_owner(by, owners->second)) {
      return refused(Reason::WrongOwner, seams[uses.front().first].span, std::nullopt,
                     uses.front().second.first);
    }
  }
  for (const auto &[arc, owners] : walkOwners) {
    if (owners.size() == 2U && consumed.count(arc) == 0U) {
      return refused(Reason::MissingExpectedSeam, std::nullopt, std::nullopt, owners.front().first);
    }
  }
  return seams;
}

} // namespace directional::geometry
