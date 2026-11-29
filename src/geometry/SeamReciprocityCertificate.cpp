#include <directional/geometry/SeamReciprocityCertificate.h>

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
};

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
  // How often the plan's walks use each arc.
  std::map<authority::NetworkArcId, std::size_t> walkUses;
  std::map<authority::NetworkRegionId, std::size_t> regionIndex;
  for (std::size_t r = 0U; r < regions.size(); ++r) {
    if (schedules[r].region != regions[r].id || sides[r].region != regions[r].id) {
      return refused(Reason::InputMismatch, std::nullopt, std::nullopt, regions[r].id);
    }
    regionIndex.emplace(regions[r].id, r);
    for (const auto &oriented : regions[r].boundary) ++walkUses[oriented.arc];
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
      std::set<std::size_t> counted;
      for (std::size_t t = 0U; t < regionSides.sides[k].scheduleSideCount; ++t) {
        const auto &walkSide =
            schedule.sides[(regionSides.sides[k].firstScheduleSide + t) % schedule.sides.size()];
        if (!counted.insert(walkSide.incidence.canonicalBoundaryOccurrenceOrdinal).second) {
          continue;
        }
        const auto count = to_size(walkSide.spanCount);
        if (!count || *count > *sideCount - offset) {
          return refused(Reason::InputMismatch, walkSide.span, std::nullopt, support.region);
        }
        Occurrence occurrence{{support.region, k, offset, walkSide.alongSpan},
                              walkSide.spanCount,
                              {}};
        occurrence.points.reserve(*count + 1U);
        for (std::size_t i = 0U; i <= *count; ++i) {
          const std::size_t vertex = disc.boundary[(disc.sideStarts[k] + offset + i) % boundarySize];
          if (vertex >= support.sourcePoints.size()) {
            return refused(Reason::InputMismatch, walkSide.span, std::nullopt, support.region);
          }
          occurrence.points.push_back(support.sourcePoints[vertex]);
        }
        occurrences[walkSide.span].push_back(std::move(occurrence));
        offset += *count;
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
    seams.push_back(CertifiedSeam{span, first.count, {first.where, second.where}});
  }
  return seams;
}

} // namespace directional::geometry
