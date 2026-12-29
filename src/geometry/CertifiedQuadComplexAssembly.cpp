#include <directional/geometry/CertifiedQuadComplexAssembly.h>

#include <algorithm>
#include <iterator>
#include <limits>
#include <map>
#include <set>
#include <string>
#include <utility>

namespace directional::geometry {
namespace {

using Reason = QuadComplexAssemblyFailureReason;

class WorkBudget {
public:
  explicit WorkBudget(const std::size_t limit) : limit_(limit) {}
  [[nodiscard]] bool spend() {
    if (used_ >= limit_) return false;
    ++used_;
    return true;
  }

private:
  std::size_t limit_ = 0U;
  std::size_t used_ = 0U;
};

QuadComplexAssemblyFailure refused(const Reason reason,
                                   std::optional<authority::NetworkRegionId> region = std::nullopt,
                                   std::optional<std::size_t> localVertex = std::nullopt) {
  return QuadComplexAssemblyFailure{reason, region, localVertex};
}

std::optional<std::size_t> to_size(const EInt &value) {
  if (value < EInt(0)) return std::nullopt;
  const std::string text = value.to_string();
  if (text.size() > 18U) return std::nullopt;
  return static_cast<std::size_t>(std::stoull(text));
}

// One span occurrence on a region's boundary, by the side-index convention of
// locate_region_quad_vertices.
struct SpanOccurrence {
  ConformitySpanId span;
  std::size_t side = 0U;
  std::size_t start = 0U;
  std::size_t count = 0U;
  bool alongSpan = true;
  authority::NetworkNodeId startNode;
  authority::NetworkNodeId endNode;
};

class Partition {
public:
  explicit Partition(const std::size_t size) : parent_(size) {
    for (std::size_t k = 0U; k < size; ++k) parent_[k] = k;
  }
  std::size_t find(std::size_t key) {
    std::size_t root = key;
    while (parent_[root] != root) root = parent_[root];
    while (parent_[key] != root) {
      const std::size_t next = parent_[key];
      parent_[key] = root;
      key = next;
    }
    return root;
  }
  void unite(const std::size_t a, const std::size_t b) {
    const std::size_t ra = find(a);
    const std::size_t rb = find(b);
    if (ra != rb) parent_[std::max(ra, rb)] = std::min(ra, rb);
  }

private:
  std::vector<std::size_t> parent_;
};

} // namespace

const char *quad_complex_assembly_failure_reason_name(
    const QuadComplexAssemblyFailureReason reason) noexcept {
  switch (reason) {
  case Reason::InputMismatch:
    return "input-mismatch";
  case Reason::IdentifiedPointsDiffer:
    return "identified-points-differ";
  case Reason::OpenOrNonManifoldEdge:
    return "open-or-non-manifold-edge";
  case Reason::InconsistentOrientation:
    return "inconsistent-orientation";
  case Reason::Disconnected:
    return "disconnected";
  case Reason::WorkLimitExceeded:
    return "work-limit-exceeded";
  case Reason::OriginNotExactlyOnce:
    return "origin-not-exactly-once";
  case Reason::ResourceBudgetExceeded:
    return "resource-budget-exceeded";
  }
  return "unknown";
}

std::optional<QuadComplexAssemblyFailure> audit_assembled_vertex_origins(
    const std::vector<RegionQuadSupport> &supports, const AssembledQuadComplex &complex) {
  std::map<authority::NetworkRegionId, std::vector<bool>> seen;
  for (const RegionQuadSupport &support : supports) {
    if (!seen.emplace(support.region, std::vector<bool>(support.disc.vertexCount, false)).second) {
      return refused(Reason::OriginNotExactlyOnce, support.region);
    }
  }
  for (const AssembledVertex &vertex : complex.vertices) {
    for (const AssembledVertexOrigin &origin : vertex.origins) {
      const auto found = seen.find(origin.region);
      if (found == seen.end() || origin.localVertex >= found->second.size() ||
          found->second[origin.localVertex]) {
        return refused(Reason::OriginNotExactlyOnce, origin.region, origin.localVertex);
      }
      found->second[origin.localVertex] = true;
    }
  }
  for (const auto &[region, marks] : seen) {
    const auto missing = std::find(marks.begin(), marks.end(), false);
    if (missing != marks.end()) {
      return refused(Reason::OriginNotExactlyOnce, region,
                     static_cast<std::size_t>(std::distance(marks.begin(), missing)));
    }
  }
  return std::nullopt;
}

QuadComplexAssemblyResult assemble_certified_quad_complex(
    const GlobalTopologyPlan &topology, const std::vector<RegionBoundarySchedule> &schedules,
    const std::vector<RegionCornerSides> &sides,
    const std::vector<RegionQuadSupport> &supports, const std::vector<CertifiedSeam> &seams,
    const std::size_t workLimit, const QuadAssemblyResources &budget) {
  const auto &regions = topology.regions();
  if (schedules.size() != regions.size() || sides.size() != regions.size() ||
      supports.size() != regions.size() || regions.empty()) {
    return refused(Reason::InputMismatch);
  }
  {
    ResourceAdmissionResult totals = QuadAssemblyResources{};
    for (const RegionQuadSupport &support : supports) {
      totals = add_resources(totals, QuadAssemblyResources{support.disc.vertexCount,
                                                           support.disc.quads.size(), 0U, 0U});
    }
    const auto *total = std::get_if<QuadAssemblyResources>(&totals);
    if (total == nullptr ||
        admit_resources(quad_complex_assembly_resources(total->vertices, total->quads), budget)) {
      return refused(Reason::ResourceBudgetExceeded);
    }
  }
  WorkBudget work(workLimit);

  // Region-local vertex (r, q) has key offset[r] + q.
  std::vector<std::size_t> offset(regions.size() + 1U, 0U);
  for (std::size_t r = 0U; r < regions.size(); ++r) {
    const auto &support = supports[r];
    if (schedules[r].region != regions[r].id || sides[r].region != regions[r].id ||
        support.region != regions[r].id ||
        support.sourcePoints.size() != support.disc.vertexCount ||
        support.disc.vertexCount > std::numeric_limits<std::size_t>::max() - offset[r]) {
      return refused(Reason::InputMismatch, regions[r].id);
    }
    offset[r + 1U] = offset[r] + support.disc.vertexCount;
  }
  Partition partition(offset.back());

  // Every region's span occurrences; their ends join their walk nodes.
  std::vector<std::vector<SpanOccurrence>> occurrences(regions.size());
  // Each occurrence's last edge, from its node before its end node: recorded
  // by the end-node step that is charged for the occurrence anyway.
  std::vector<std::vector<std::pair<std::size_t, std::size_t>>> closingEdge(regions.size());
  std::map<authority::NetworkNodeId, std::size_t> nodeKey;
  const auto boundary_key = [&](const std::size_t r, const SpanOccurrence &occurrence,
                                const std::size_t i) {
    const auto &disc = supports[r].disc;
    return offset[r] +
           disc.boundary[(disc.sideStarts[occurrence.side] + occurrence.start + i) %
                         disc.boundary.size()];
  };
  for (std::size_t r = 0U; r < regions.size(); ++r) {
    const auto &schedule = schedules[r];
    const auto &regionSides = sides[r];
    const auto &disc = supports[r].disc;
    if (regionSides.sides.size() != 4U || schedule.sides.empty() || disc.boundary.empty()) {
      return refused(Reason::InputMismatch, regions[r].id);
    }
    for (const std::size_t vertex : disc.boundary) {
      if (vertex >= disc.vertexCount) return refused(Reason::InputMismatch, regions[r].id);
    }
    for (std::size_t k = 0U; k < 4U; ++k) {
      const std::size_t end = k == 3U ? disc.boundary.size() : disc.sideStarts[k + 1U];
      const auto sideCount = to_size(regionSides.sides[k].count);
      if (end < disc.sideStarts[k] || !sideCount || end - disc.sideStarts[k] != *sideCount) {
        return refused(Reason::InputMismatch, regions[r].id);
      }
      std::size_t at = 0U;
      std::map<std::size_t, std::size_t> byIncidence;
      for (std::size_t t = 0U; t < regionSides.sides[k].scheduleSideCount; ++t) {
        if (!work.spend()) return refused(Reason::WorkLimitExceeded, regions[r].id);
        const auto &walkSide =
            schedule.sides[(regionSides.sides[k].firstScheduleSide + t) % schedule.sides.size()];
        const std::size_t incidence = walkSide.incidence.canonicalBoundaryOccurrenceOrdinal;
        const auto known = byIncidence.find(incidence);
        if (known != byIncidence.end()) {
          occurrences[r][known->second].endNode = walkSide.endNode;
          continue;
        }
        const auto count = to_size(walkSide.spanCount);
        if (!count || *count == 0U || *count > *sideCount - at) {
          return refused(Reason::InputMismatch, regions[r].id);
        }
        byIncidence.emplace(incidence, occurrences[r].size());
        occurrences[r].push_back(SpanOccurrence{walkSide.span, k, at, *count, walkSide.alongSpan,
                                                walkSide.startNode, walkSide.endNode});
        at += *count;
      }
      if (at != *sideCount) return refused(Reason::InputMismatch, regions[r].id);
    }
    for (const SpanOccurrence &occurrence : occurrences[r]) {
      for (const auto &[node, i] :
           {std::pair{occurrence.startNode, std::size_t{0}},
            std::pair{occurrence.endNode, occurrence.count}}) {
        if (!work.spend()) return refused(Reason::WorkLimitExceeded, regions[r].id);
        const std::size_t key = boundary_key(r, occurrence, i);
        const auto [found, inserted] = nodeKey.emplace(node, key);
        if (!inserted) partition.unite(key, found->second);
      }
      closingEdge[r].push_back({boundary_key(r, occurrence, occurrence.count - 1U),
                                boundary_key(r, occurrence, occurrence.count)});
    }
  }

  // Certified seams join their interior ordinals.
  struct SeamPlacement {
    ConformitySpanId span;
    std::size_t region;
    SpanOccurrence occurrence;
    std::size_t count;
    // The seam's edges in ordinal order, as boundary-key pairs of its occurrence.
    std::vector<std::pair<std::size_t, std::size_t>> edgeKeys;
  };
  std::vector<SeamPlacement> placements;
  std::map<authority::NetworkRegionId, std::size_t> regionIndex;
  std::vector<std::map<std::pair<std::size_t, std::size_t>, std::size_t>> occurrenceAt(
      regions.size());
  for (std::size_t r = 0U; r < regions.size(); ++r) {
    regionIndex.emplace(regions[r].id, r);
    for (std::size_t i = 0U; i < occurrences[r].size(); ++i) {
      occurrenceAt[r].emplace(std::pair{occurrences[r][i].side, occurrences[r][i].start}, i);
    }
  }
  for (const CertifiedSeam &seam : seams) {
    std::array<std::pair<std::size_t, const SpanOccurrence *>, 2> ends{};
    std::array<std::size_t, 2> occurrenceIndex{};
    for (std::size_t o = 0U; o < 2U; ++o) {
      const auto &named = seam.occurrences[o];
      const auto r = regionIndex.find(named.region);
      if (r == regionIndex.end()) return refused(Reason::InputMismatch, named.region);
      // A region's occurrences have distinct (side, start), so the lookup
      // finds the only candidate without enumerating the others.
      const auto found = occurrenceAt[r->second].find({named.side, named.startIndex});
      if (found == occurrenceAt[r->second].end()) {
        return refused(Reason::InputMismatch, named.region);
      }
      const SpanOccurrence &match = occurrences[r->second][found->second];
      if (!(match.span == seam.span) || match.alongSpan != named.alongSpan ||
          EInt(static_cast<long long>(match.count)) != seam.count) {
        return refused(Reason::InputMismatch, named.region);
      }
      ends[o] = {r->second, &match};
      occurrenceIndex[o] = found->second;
    }
    const std::size_t n = ends[0].second->count;
    std::vector<std::pair<std::size_t, std::size_t>> edgeKeys;
    edgeKeys.reserve(n);
    for (std::size_t i = 1U; i < n; ++i) {
      if (!work.spend()) return refused(Reason::WorkLimitExceeded);
      partition.unite(boundary_key(ends[0].first, *ends[0].second, i),
                      boundary_key(ends[1].first, *ends[1].second, n - i));
      // This step closes the edge before ordinal i.
      edgeKeys.push_back({boundary_key(ends[0].first, *ends[0].second, i - 1U),
                          boundary_key(ends[0].first, *ends[0].second, i)});
    }
    // The occurrence's end step, already charged, closes the last edge.
    edgeKeys.push_back(closingEdge[ends[0].first][occurrenceIndex[0]]);
    placements.push_back(
        SeamPlacement{seam.span, ends[0].first, *ends[0].second, n, std::move(edgeKeys)});
  }

  // One global vertex per class, which must have one source point.
  AssembledQuadComplex complex;
  std::map<std::size_t, std::size_t> globalOf;
  std::vector<std::size_t> globalOfKey(offset.back(), 0U);
  for (std::size_t r = 0U; r < regions.size(); ++r) {
    for (std::size_t q = 0U; q < supports[r].disc.vertexCount; ++q) {
      if (!work.spend()) return refused(Reason::WorkLimitExceeded, regions[r].id, q);
      const std::size_t key = offset[r] + q;
      const auto &point = supports[r].sourcePoints[q];
      const auto [found, inserted] = globalOf.emplace(partition.find(key), complex.vertices.size());
      if (inserted) {
        complex.vertices.push_back(AssembledVertex{point, {}});
      } else if (complex.vertices[found->second].point != point) {
        return refused(Reason::IdentifiedPointsDiffer, regions[r].id, q);
      }
      complex.vertices[found->second].origins.push_back({regions[r].id, q});
      globalOfKey[key] = found->second;
    }
  }

  // Quads, closed and consistently oriented.
  std::map<std::pair<std::size_t, std::size_t>, std::vector<std::pair<std::size_t, std::size_t>>>
      edges;
  // The directed quad sides on each undirected edge: (quad index, corner).
  std::map<std::pair<std::size_t, std::size_t>, std::vector<std::pair<std::size_t, std::size_t>>>
      sidesOf;
  for (std::size_t r = 0U; r < regions.size(); ++r) {
    for (const auto &quad : supports[r].disc.quads) {
      std::array<std::size_t, 4> global{};
      for (std::size_t c = 0U; c < 4U; ++c) {
        if (quad[c] >= supports[r].disc.vertexCount) {
          return refused(Reason::InputMismatch, regions[r].id);
        }
        global[c] = globalOfKey[offset[r] + quad[c]];
      }
      if (std::set<std::size_t>(global.begin(), global.end()).size() != 4U) {
        return refused(Reason::OpenOrNonManifoldEdge, regions[r].id);
      }
      for (std::size_t c = 0U; c < 4U; ++c) {
        if (!work.spend()) return refused(Reason::WorkLimitExceeded, regions[r].id);
        const std::size_t from = global[c];
        const std::size_t to = global[(c + 1U) % 4U];
        edges[std::minmax(from, to)].push_back({from, to});
        sidesOf[std::minmax(from, to)].push_back({complex.quads.size(), c});
      }
      complex.quads.push_back(global);
    }
  }
  for (const auto &[edge, uses] : edges) {
    (void)edge;
    if (uses.size() != 2U) return refused(Reason::OpenOrNonManifoldEdge);
    if (uses[0] == uses[1]) return refused(Reason::InconsistentOrientation);
  }

  // One connected component over all vertices.
  Partition components(complex.vertices.size());
  std::vector<bool> used(complex.vertices.size(), false);
  for (const auto &quad : complex.quads) {
    for (std::size_t c = 0U; c < 4U; ++c) {
      used[quad[c]] = true;
      components.unite(quad[c], quad[(c + 1U) % 4U]);
    }
  }
  for (std::size_t v = 0U; v < complex.vertices.size(); ++v) {
    if (!used[v] || components.find(v) != components.find(0U)) {
      return refused(Reason::Disconnected);
    }
  }
  // Seam edges, from the edge keys recorded by the charged steps above. Each
  // edge's vertices and its two quads are looked up once, with no further charge.
  for (const SeamPlacement &placement : placements) {
    const std::size_t n = placement.count;
    for (std::size_t i = 0U; i < n; ++i) {
      const auto [keyA, keyB] = placement.edgeKeys[i];
      const std::size_t a = globalOfKey[keyA];
      const std::size_t b = globalOfKey[keyB];
      const auto found = sidesOf.find(std::minmax(a, b));
      if (a == b || found == sidesOf.end() || found->second.size() != 2U) {
        return refused(Reason::InputMismatch, regions[placement.region].id);
      }
      std::array<std::pair<std::size_t, std::size_t>, 2> quadSides{found->second[0],
                                                                   found->second[1]};
      std::sort(quadSides.begin(), quadSides.end());
      complex.seamEdges.push_back(AssembledSeamEdge{
          placement.span, placement.occurrence.alongSpan ? i : n - 1U - i,
          std::array<std::size_t, 2>{std::min(a, b), std::max(a, b)}, quadSides});
    }
  }
  if (const auto failure = audit_assembled_vertex_origins(supports, complex)) return *failure;
  return complex;
}

} // namespace directional::geometry
