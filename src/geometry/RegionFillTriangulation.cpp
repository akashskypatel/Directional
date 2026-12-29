#include <directional/geometry/RegionFillTriangulation.h>

#include "RegionTrialSwitches.h"

#include <algorithm>
#include <cstdio>
#include <map>
#include <set>
#include <string>
#include <utility>

namespace directional::geometry {
namespace {

using Point = authority::ExactSourcePoint;

// SCRATCH TRIAL diagnostic (stderr, CLAUDE_TRIAL_CORNER_REPORT only): which breakpoint refusal site fired.
std::string trial_point_text(const Point &point) {
  if (const auto *vertex = std::get_if<authority::SourceVertexId>(&point)) {
    return "vertex=" + std::to_string(vertex->index());
  }
  if (std::get_if<authority::ExactSourceEdgePoint>(&point) != nullptr) return "edge-point";
  return "face-point";
}
void trial_breakpoint_refusal(const int site, const authority::NetworkRegionId region,
                              const std::string &detail) {
  if (region_trial::corner_report()) {
    std::fprintf(stderr, "BREAKPOINT_REFUSAL site=%d region=%zu %s\n", site, region.index(), detail.c_str());
  }
}
using Rational = authority::FieldExactRational;
using Barycentric = std::array<Rational, 3>;
using Corners = std::array<authority::SourceVertexId, 3>;
using Reason = RegionFillTriangulationFailureReason;

// Exact predicate evaluations, refused once the limit is passed.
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

// `point` in the barycentric coordinates of the face with oriented corners.
std::optional<Barycentric> barycentric_in(const Corners &corners, const Point &point) {
  const Rational zero = Rational::from_integer(0);
  const Rational one = Rational::from_integer(1);
  const auto at = [&](const authority::SourceVertexId vertex) -> std::optional<std::size_t> {
    const auto found = std::find(corners.begin(), corners.end(), vertex);
    if (found == corners.end()) return std::nullopt;
    return static_cast<std::size_t>(std::distance(corners.begin(), found));
  };
  Barycentric barycentric{zero, zero, zero};
  if (const auto *vertex = std::get_if<authority::SourceVertexId>(&point)) {
    const auto k = at(*vertex);
    if (!k) return std::nullopt;
    barycentric[*k] = one;
    return barycentric;
  }
  if (const auto *edgePoint = std::get_if<authority::ExactSourceEdgePoint>(&point)) {
    const auto first = at(edgePoint->edge.first());
    const auto second = at(edgePoint->edge.second());
    if (!first || !second) return std::nullopt;
    barycentric[*first] = one - edgePoint->parameter;
    barycentric[*second] = edgePoint->parameter;
    return barycentric;
  }
  const auto &facePoint = std::get<authority::ExactSourceFacePoint>(point);
  for (std::size_t k = 0U; k < 3U; ++k) {
    const auto row = at(facePoint.face.vertices()[k]);
    if (!row) return std::nullopt;
    barycentric[*row] = facePoint.barycentric[k];
  }
  return barycentric;
}

// Twice the signed area of (a, b, c) in the face plane (b1, b2).
Rational orientation(const Barycentric &a, const Barycentric &b, const Barycentric &c) {
  return (b[1] - a[1]) * (c[2] - a[2]) - (b[2] - a[2]) * (c[1] - a[1]);
}

// True when `r` lies strictly between p and q on the segment pq.
bool strictly_between(const Barycentric &p, const Barycentric &q, const Barycentric &r) {
  const Rational zero = Rational::from_integer(0);
  const Rational one = Rational::from_integer(1);
  std::optional<Rational> s;
  for (std::size_t k = 0U; k < 3U; ++k) {
    if (q[k] != p[k]) {
      s = (r[k] - p[k]) / (q[k] - p[k]);
      break;
    }
  }
  if (!s || !(*s > zero) || !(*s < one)) return false;
  for (std::size_t k = 0U; k < 3U; ++k) {
    if (r[k] != p[k] + *s * (q[k] - p[k])) return false;
  }
  return true;
}

struct Fragment {
  authority::SourceFaceTopologyKey face;
  Corners corners;
  std::vector<Point> ring;
  std::vector<Barycentric> coordinates;
};

struct Triangle {
  std::array<std::size_t, 3> vertices{};
  authority::SourceFaceTopologyKey face;
  Corners corners;
};

RegionFillTriangulationFailure refused(const Reason reason,
                                       const authority::NetworkRegionId region) {
  return RegionFillTriangulationFailure{reason, region};
}

// The first point of a walk side, read from its arc.
std::optional<Point> side_start_point(const GlobalTopologyPlan &topology,
                                      const RegionBoundaryScheduleSide &side) {
  const GlobalTopologyArc *arc = topology.find_arc(side.arc.arc);
  if (arc == nullptr || arc->sourcePath.empty()) return std::nullopt;
  return side.arc.orientation == authority::Orientation::Forward
             ? arc->sourcePath.front().first
             : arc->sourcePath.back().second;
}

// Ear clipping of one simple counter-clockwise ring: strictly positive ears
// with no other ring vertex in the closed ear.
std::variant<std::vector<std::array<std::size_t, 3>>, Reason>
clip_ears(const std::vector<Barycentric> &coordinates, WorkBudget &work) {
  const Rational zero = Rational::from_integer(0);
  std::vector<std::size_t> polygon(coordinates.size());
  for (std::size_t k = 0U; k < polygon.size(); ++k) polygon[k] = k;
  std::vector<std::array<std::size_t, 3>> ears;
  while (polygon.size() > 3U) {
    bool clipped = false;
    const std::size_t m = polygon.size();
    for (std::size_t i = 0U; i < m && !clipped; ++i) {
      const std::size_t a = polygon[(i + m - 1U) % m];
      const std::size_t b = polygon[i];
      const std::size_t c = polygon[(i + 1U) % m];
      if (!work.spend()) return Reason::WorkLimitExceeded;
      if (!(orientation(coordinates[a], coordinates[b], coordinates[c]) > zero)) continue;
      bool empty = true;
      for (const std::size_t p : polygon) {
        if (p == a || p == b || p == c) continue;
        if (!work.spend()) return Reason::WorkLimitExceeded;
        if (orientation(coordinates[a], coordinates[b], coordinates[p]) >= zero &&
            orientation(coordinates[b], coordinates[c], coordinates[p]) >= zero &&
            orientation(coordinates[c], coordinates[a], coordinates[p]) >= zero) {
          empty = false;
          break;
        }
      }
      if (!empty) continue;
      ears.push_back({a, b, c});
      polygon.erase(polygon.begin() + static_cast<std::ptrdiff_t>(i));
      clipped = true;
    }
    if (!clipped) return Reason::FragmentNotTriangulable;
  }
  if (polygon.size() != 3U ||
      !(orientation(coordinates[polygon[0]], coordinates[polygon[1]],
                    coordinates[polygon[2]]) > zero)) {
    return Reason::FragmentNotTriangulable;
  }
  ears.push_back({polygon[0], polygon[1], polygon[2]});
  return ears;
}

RegionFillTriangulationResult triangulate_region(
    const GlobalTopologyPlan &topology, const GlobalConformityBaselinePlan &baseline,
    const RegionBoundarySchedule &schedule, const RegionCornerSides &sides,
    const RegionFillDomain &domain, WorkBudget &work) {
  const authority::NetworkRegionId region = domain.region;
  const Rational zero = Rational::from_integer(0);
  if (sides.corners.empty()) return refused(Reason::NoCornerSides, region);

  std::vector<Fragment> fragments;
  fragments.reserve(domain.fragments.size());
  for (const RegionFillFragment &source : domain.fragments) {
    Fragment fragment{source.face, source.corners, {}, {}};
    for (const RegionFillVertex &vertex : source.ring) {
      fragment.ring.push_back(vertex.point);
      fragment.coordinates.push_back(vertex.barycentric);
    }
    fragments.push_back(std::move(fragment));
  }

  // Breakpoints: each placed once, on the one ring edge that holds it, or
  // identified with the ring vertex it coincides with.
  std::map<Point, std::vector<ConformityBreakpointId>> breakpointsAt;
  for (const RegionBoundaryScheduleSide &side : schedule.sides) {
    const ConformityScheduleEntry *entry = baseline.find_schedule(side.span);
    if (entry == nullptr) {
      trial_breakpoint_refusal(1, region, "no schedule entry for span_arc=" + std::to_string(side.span.network_arc().index()));
      return refused(Reason::BreakpointNotOnRegionBoundary, region);
    }
    for (EInt ordinal(0); ordinal <= entry->count; ordinal += EInt(1)) {
      const auto located = breakpoint_source_point(baseline, side.span, ordinal);
      const auto *point = std::get_if<Point>(&located);
      if (point == nullptr) {
        trial_breakpoint_refusal(2, region, "span_arc=" + std::to_string(side.span.network_arc().index()) +
                                                " ordinal=" + ordinal.to_string() + " not located on a source point");
        return refused(Reason::BreakpointNotOnRegionBoundary, region);
      }
      auto &ids = breakpointsAt[*point];
      const ConformityBreakpointId id{side.span, ordinal};
      if (std::find(ids.begin(), ids.end(), id) != ids.end()) continue;
      ids.push_back(id);
      bool onVertex = false;
      for (const Fragment &fragment : fragments) {
        if (std::find(fragment.ring.begin(), fragment.ring.end(), *point) !=
            fragment.ring.end()) {
          onVertex = true;
          break;
        }
      }
      if (onVertex) continue;
      std::optional<std::pair<std::size_t, std::size_t>> holder;
      std::optional<Barycentric> holderCoordinates;
      for (std::size_t f = 0U; f < fragments.size(); ++f) {
        const auto coordinates = barycentric_in(fragments[f].corners, *point);
        if (!coordinates) continue;
        const auto &ring = fragments[f].coordinates;
        for (std::size_t k = 0U; k < ring.size(); ++k) {
          if (!work.spend()) return refused(Reason::WorkLimitExceeded, region);
          if (!strictly_between(ring[k], ring[(k + 1U) % ring.size()], *coordinates)) continue;
          if (holder) {
            trial_breakpoint_refusal(3, region, "span_arc=" + std::to_string(side.span.network_arc().index()) +
                                                    " ordinal=" + ordinal.to_string() + " " + trial_point_text(*point) +
                                                    " lies on two fragment ring edges");
            return refused(Reason::BreakpointNotOnRegionBoundary, region);
          }
          holder = std::pair{f, k};
          holderCoordinates = coordinates;
        }
      }
      if (!holder) {
        trial_breakpoint_refusal(4, region, "span_arc=" + std::to_string(side.span.network_arc().index()) +
                                                " ordinal=" + ordinal.to_string() + " " + trial_point_text(*point) +
                                                " lies on no fragment ring edge");
        return refused(Reason::BreakpointNotOnRegionBoundary, region);
      }
      Fragment &fragment = fragments[holder->first];
      const auto at = static_cast<std::ptrdiff_t>(holder->second + 1U);
      fragment.ring.insert(fragment.ring.begin() + at, *point);
      fragment.coordinates.insert(fragment.coordinates.begin() + at, *holderCoordinates);
    }
  }

  // Ear clipping per fragment, with one vertex per distinct source point.
  RegionFillTriangulation result{region, {}, {}, {}, 0U};
  std::map<Point, std::size_t> vertexOf;
  const auto vertex_id = [&](const Point &point) {
    const auto [found, inserted] = vertexOf.emplace(point, result.vertices.size());
    if (inserted) result.vertices.push_back(point);
    return found->second;
  };
  std::vector<Triangle> triangles;
  for (const Fragment &fragment : fragments) {
    auto ears = clip_ears(fragment.coordinates, work);
    if (const auto *reason = std::get_if<Reason>(&ears)) return refused(*reason, region);
    for (const auto &ear : std::get<std::vector<std::array<std::size_t, 3>>>(ears)) {
      triangles.push_back(Triangle{{vertex_id(fragment.ring[ear[0]]),
                                    vertex_id(fragment.ring[ear[1]]),
                                    vertex_id(fragment.ring[ear[2]])},
                                   fragment.face, fragment.corners});
    }
  }

  // The boundary: directed edges whose reverse is not used.
  std::map<std::pair<std::size_t, std::size_t>, std::size_t> directed;
  for (std::size_t t = 0U; t < triangles.size(); ++t) {
    for (std::size_t k = 0U; k < 3U; ++k) {
      const std::pair edge{triangles[t].vertices[k], triangles[t].vertices[(k + 1U) % 3U]};
      if (!directed.emplace(edge, t).second) {
        return refused(Reason::BoundaryNotOneCycle, region);
      }
    }
  }
  std::map<std::size_t, std::size_t> nextOnBoundary;
  for (const auto &[edge, triangle] : directed) {
    (void)triangle;
    if (directed.count({edge.second, edge.first}) != 0U) continue;
    if (!nextOnBoundary.emplace(edge.first, edge.second).second) {
      return refused(Reason::BoundaryNotOneCycle, region);
    }
  }
  std::vector<std::size_t> cornerVertices;
  for (const RegionBoundaryCorner &corner : sides.corners) {
    if (corner.scheduleSide >= schedule.sides.size()) {
      return refused(Reason::InputMismatch, region);
    }
    const auto point = side_start_point(topology, schedule.sides[corner.scheduleSide]);
    const auto found = point ? vertexOf.find(*point) : vertexOf.end();
    if (found == vertexOf.end()) return refused(Reason::BoundaryNotOneCycle, region);
    cornerVertices.push_back(found->second);
  }
  std::size_t side = 0U;
  std::size_t current = cornerVertices.front();
  std::map<std::size_t, std::size_t> boundaryIndex;
  do {
    const bool corner =
        side + 1U < cornerVertices.size() && current == cornerVertices[side + 1U];
    if (corner) ++side;
    const bool atCorner = current == cornerVertices[side];
    const auto ids = breakpointsAt.find(result.vertices[current]);
    if (!boundaryIndex.emplace(current, result.boundary.size()).second) {
      return refused(Reason::BoundaryNotOneCycle, region);
    }
    result.boundary.push_back(RegionFillBoundaryVertex{
        current, side, atCorner,
        ids != breakpointsAt.end() ? ids->second : std::vector<ConformityBreakpointId>{},
        std::nullopt});
    const auto next = nextOnBoundary.find(current);
    if (next == nextOnBoundary.end()) return refused(Reason::BoundaryNotOneCycle, region);
    current = next->second;
  } while (current != cornerVertices.front());
  if (side + 1U != cornerVertices.size() || result.boundary.size() != nextOnBoundary.size()) {
    return refused(Reason::BoundaryNotOneCycle, region);
  }
  for (const auto &[point, ids] : breakpointsAt) {
    (void)ids;
    const auto found = vertexOf.find(point);
    if (found == vertexOf.end() || boundaryIndex.count(found->second) == 0U) {
      trial_breakpoint_refusal(5, region, trial_point_text(point) + " is not a region boundary vertex");
      return refused(Reason::BreakpointNotOnRegionBoundary, region);
    }
  }

  // Logical sides of a boundary vertex: its own, and the previous one at a
  // corner.
  const std::size_t sideCount = cornerVertices.size();
  const auto shares_side = [&](const std::size_t u, const std::size_t v) {
    const auto first = boundaryIndex.find(u);
    const auto second = boundaryIndex.find(v);
    if (first == boundaryIndex.end() || second == boundaryIndex.end()) return false;
    const auto &a = result.boundary[first->second];
    const auto &b = result.boundary[second->second];
    const auto previous = [&](const RegionFillBoundaryVertex &vertex) {
      return (vertex.side + sideCount - 1U) % sideCount;
    };
    return a.side == b.side || (a.corner && previous(a) == b.side) ||
           (b.corner && previous(b) == a.side) ||
           (a.corner && b.corner && previous(a) == previous(b));
  };
  const auto find_dividing_edge = [&]() -> std::optional<std::pair<std::size_t, std::size_t>> {
    for (const Triangle &triangle : triangles) {
      for (std::size_t k = 0U; k < 3U; ++k) {
        const std::size_t u = triangle.vertices[k];
        const std::size_t v = triangle.vertices[(k + 1U) % 3U];
        if (!work.spend()) return std::pair{u, u};
        if (u < v && directed.count({v, u}) != 0U && shares_side(u, v)) return std::pair{u, v};
      }
    }
    return std::nullopt;
  };
  for (auto edge = find_dividing_edge(); edge; edge = find_dividing_edge()) {
    const auto [u, v] = *edge;
    if (u == v) return refused(Reason::WorkLimitExceeded, region);
    // Rotates triangle t so that its first two vertices are (from, to).
    const auto split_side = [&](const std::size_t from, const std::size_t to,
                                const std::size_t m) {
      const std::size_t t = directed.at({from, to});
      Triangle triangle = triangles[t];
      std::size_t k = 0U;
      while (triangle.vertices[k] != from) ++k;
      const std::size_t w = triangle.vertices[(k + 2U) % 3U];
      for (std::size_t e = 0U; e < 3U; ++e) {
        directed.erase({triangle.vertices[e], triangle.vertices[(e + 1U) % 3U]});
      }
      triangles[t] = Triangle{{from, m, w}, triangle.face, triangle.corners};
      triangles.push_back(Triangle{{m, to, w}, triangle.face, triangle.corners});
      for (const std::size_t index : {t, triangles.size() - 1U}) {
        for (std::size_t e = 0U; e < 3U; ++e) {
          directed[{triangles[index].vertices[e], triangles[index].vertices[(e + 1U) % 3U]}] =
              index;
        }
      }
    };
    const Triangle &host = triangles[directed.at({u, v})];
    const auto first = barycentric_in(host.corners, result.vertices[u]);
    const auto second = barycentric_in(host.corners, result.vertices[v]);
    if (!first || !second) return refused(Reason::DividingEdgeOnOneSide, region);
    const Rational half = *Rational::from_exact_fraction(EInt(1), EInt(2));
    Barycentric midpoint{zero, zero, zero};
    for (std::size_t k = 0U; k < 3U; ++k) {
      midpoint[k] = ((*first)[k] + (*second)[k]) * half;
    }
    const auto point = authority::canonical_exact_source_face_point_in_corner_order(
        host.face, host.corners, midpoint);
    if (!point || vertexOf.count(point.value()) != 0U) {
      return refused(Reason::DividingEdgeOnOneSide, region);
    }
    const std::size_t m = vertex_id(point.value());
    split_side(u, v, m);
    split_side(v, u, m);
    ++result.midpointSplits;
  }
  // Every split removes one such edge and adds none, so none can remain;
  // checked rather than assumed.
  for (const auto &[edge, triangle] : directed) {
    (void)triangle;
    if (directed.count({edge.second, edge.first}) != 0U && shares_side(edge.first, edge.second)) {
      return refused(Reason::DividingEdgeOnOneSide, region);
    }
  }

  result.triangles.reserve(triangles.size());
  for (const Triangle &triangle : triangles) {
    result.triangles.push_back(RegionFillTriangle{triangle.vertices, triangle.face});
  }
  return result;
}

// SCRATCH TRIAL (rail/cut switch): a region whose walk uses one arc twice,
// i.e. both banks of a self-glued seam. Its boundary is cut into one copy per
// bank: ring vertices are joined only across interior ring edges, so the two
// banks' copies of one source point stay distinct. Breakpoints go on the ring
// edge of their own bank (the walk side's dart), never by position alone. The
// seam certificate glues the banks later. Regions without a repeated arc keep
// triangulate_region unchanged.
bool region_repeats_an_arc(const GlobalTopologyRegion &region) {
  std::set<authority::NetworkArcId> arcs;
  for (const GlobalTopologyOrientedArc &side : region.boundary) {
    if (!arcs.insert(side.arc).second) return true;
  }
  return false;
}

struct BankFragment {
  authority::SourceFaceTopologyKey face;
  Corners corners;
  std::vector<Point> ring;
  std::vector<Barycentric> coordinates;
  std::vector<std::optional<RegionFillDart>> darts;
  std::vector<std::vector<ConformityBreakpointId>> ids;
};

RegionFillTriangulationResult triangulate_region_by_bank(
    const GlobalTopologyPlan &topology, const GlobalConformityBaselinePlan &baseline,
    const RegionBoundarySchedule &schedule, const RegionCornerSides &sides,
    const RegionFillDomain &domain, WorkBudget &work) {
  const authority::NetworkRegionId region = domain.region;
  const Rational zero = Rational::from_integer(0);
  if (sides.corners.empty()) return refused(Reason::NoCornerSides, region);

  std::vector<BankFragment> fragments;
  fragments.reserve(domain.fragments.size());
  for (const RegionFillFragment &source : domain.fragments) {
    if (source.ringDarts.size() != source.ring.size()) {
      return refused(Reason::InputMismatch, region);
    }
    BankFragment fragment{source.face, source.corners, {}, {}, source.ringDarts, {}};
    for (const RegionFillVertex &vertex : source.ring) {
      fragment.ring.push_back(vertex.point);
      fragment.coordinates.push_back(vertex.barycentric);
    }
    fragment.ids.resize(fragment.ring.size());
    fragments.push_back(std::move(fragment));
  }

  // Breakpoints: each placed once, on its own bank's ring edge, or identified
  // with the bank's ring vertex it coincides with.
  for (const RegionBoundaryScheduleSide &side : schedule.sides) {
    const RegionFillDart bank{side.arc.arc, side.arc.orientation};
    const ConformityScheduleEntry *entry = baseline.find_schedule(side.span);
    if (entry == nullptr) {
      trial_breakpoint_refusal(1, region, "no schedule entry for span_arc=" + std::to_string(side.span.network_arc().index()));
      return refused(Reason::BreakpointNotOnRegionBoundary, region);
    }
    for (EInt ordinal(0); ordinal <= entry->count; ordinal += EInt(1)) {
      const auto located = breakpoint_source_point(baseline, side.span, ordinal);
      const auto *point = std::get_if<Point>(&located);
      if (point == nullptr) {
        trial_breakpoint_refusal(2, region, "span_arc=" + std::to_string(side.span.network_arc().index()) +
                                                " ordinal=" + ordinal.to_string() + " not located on a source point");
        return refused(Reason::BreakpointNotOnRegionBoundary, region);
      }
      const ConformityBreakpointId id{side.span, ordinal};
      bool onBank = false;
      for (BankFragment &fragment : fragments) {
        const std::size_t count = fragment.ring.size();
        for (std::size_t i = 0U; i < count && !onBank; ++i) {
          if (fragment.ring[i] != *point) continue;
          const bool adjacent = fragment.darts[i] == bank ||
                                fragment.darts[(i + count - 1U) % count] == bank;
          if (!adjacent) continue;
          auto &ids = fragment.ids[i];
          if (std::find(ids.begin(), ids.end(), id) == ids.end()) ids.push_back(id);
          onBank = true;
        }
      }
      if (onBank) continue;
      std::optional<std::pair<std::size_t, std::size_t>> holder;
      std::optional<Barycentric> holderCoordinates;
      for (std::size_t f = 0U; f < fragments.size(); ++f) {
        const auto coordinates = barycentric_in(fragments[f].corners, *point);
        if (!coordinates) continue;
        const auto &ring = fragments[f].coordinates;
        for (std::size_t k = 0U; k < ring.size(); ++k) {
          if (fragments[f].darts[k] != bank) continue;
          if (!work.spend()) return refused(Reason::WorkLimitExceeded, region);
          if (!strictly_between(ring[k], ring[(k + 1U) % ring.size()], *coordinates)) continue;
          if (holder) {
            trial_breakpoint_refusal(3, region, "span_arc=" + std::to_string(side.span.network_arc().index()) +
                                                    " ordinal=" + ordinal.to_string() + " " + trial_point_text(*point) +
                                                    " lies on two bank ring edges");
            return refused(Reason::BreakpointNotOnRegionBoundary, region);
          }
          holder = std::pair{f, k};
          holderCoordinates = coordinates;
        }
      }
      if (!holder) {
        trial_breakpoint_refusal(4, region, "span_arc=" + std::to_string(side.span.network_arc().index()) +
                                                " ordinal=" + ordinal.to_string() + " " + trial_point_text(*point) +
                                                " lies on no bank ring edge");
        return refused(Reason::BreakpointNotOnRegionBoundary, region);
      }
      BankFragment &fragment = fragments[holder->first];
      const auto at = static_cast<std::ptrdiff_t>(holder->second + 1U);
      fragment.ring.insert(fragment.ring.begin() + at, *point);
      fragment.coordinates.insert(fragment.coordinates.begin() + at, *holderCoordinates);
      fragment.darts.insert(fragment.darts.begin() + at, bank);
      fragment.ids.insert(fragment.ids.begin() + at, std::vector<ConformityBreakpointId>{id});
    }
  }

  // Copies of ring vertices: one per fragment ring position. Copies are joined
  // only across an interior ring edge shared with another fragment, so a bank
  // arc piece separates the copies on its two sides.
  std::vector<std::size_t> base(fragments.size() + 1U, 0U);
  for (std::size_t f = 0U; f < fragments.size(); ++f) {
    base[f + 1U] = base[f] + fragments[f].ring.size();
  }
  std::vector<std::size_t> parent(base.back());
  for (std::size_t c = 0U; c < parent.size(); ++c) parent[c] = c;
  const auto root_of = [&parent](std::size_t c) {
    while (parent[c] != c) {
      parent[c] = parent[parent[c]];
      c = parent[c];
    }
    return c;
  };
  using Segment = std::pair<Point, Point>;
  std::map<Segment, std::pair<std::size_t, std::size_t>> interior;
  for (std::size_t f = 0U; f < fragments.size(); ++f) {
    const std::size_t count = fragments[f].ring.size();
    for (std::size_t i = 0U; i < count; ++i) {
      if (fragments[f].darts[i]) continue;
      const std::size_t next = (i + 1U) % count;
      interior.emplace(Segment{fragments[f].ring[i], fragments[f].ring[next]},
                       std::pair{base[f] + i, base[f] + next});
    }
  }
  for (const auto &[segment, copies] : interior) {
    const auto partner = interior.find(Segment{segment.second, segment.first});
    if (partner == interior.end()) continue;
    parent[root_of(copies.first)] = root_of(partner->second.second);
    parent[root_of(copies.second)] = root_of(partner->second.first);
  }

  RegionFillTriangulation result{region, {}, {}, {}, 0U};
  std::map<std::size_t, std::size_t> vertexOfRoot;
  std::vector<std::size_t> vertexOfCopy(base.back(), 0U);
  for (std::size_t f = 0U; f < fragments.size(); ++f) {
    for (std::size_t i = 0U; i < fragments[f].ring.size(); ++i) {
      const std::size_t root = root_of(base[f] + i);
      const auto [found, inserted] = vertexOfRoot.emplace(root, result.vertices.size());
      if (inserted) result.vertices.push_back(fragments[f].ring[i]);
      vertexOfCopy[base[f] + i] = found->second;
    }
  }
  std::vector<std::vector<ConformityBreakpointId>> idsOf(result.vertices.size());
  for (std::size_t f = 0U; f < fragments.size(); ++f) {
    for (std::size_t i = 0U; i < fragments[f].ring.size(); ++i) {
      auto &list = idsOf[vertexOfCopy[base[f] + i]];
      for (const ConformityBreakpointId &id : fragments[f].ids[i]) {
        if (std::find(list.begin(), list.end(), id) == list.end()) list.push_back(id);
      }
    }
  }

  // Ear clipping per fragment, then the bank of every directed ring edge.
  std::vector<Triangle> triangles;
  std::map<std::pair<std::size_t, std::size_t>, RegionFillDart> dartOfEdge;
  for (std::size_t f = 0U; f < fragments.size(); ++f) {
    auto ears = clip_ears(fragments[f].coordinates, work);
    if (const auto *reason = std::get_if<Reason>(&ears)) return refused(*reason, region);
    for (const auto &ear : std::get<std::vector<std::array<std::size_t, 3>>>(ears)) {
      triangles.push_back(Triangle{{vertexOfCopy[base[f] + ear[0]], vertexOfCopy[base[f] + ear[1]],
                                    vertexOfCopy[base[f] + ear[2]]},
                                   fragments[f].face, fragments[f].corners});
    }
    const std::size_t count = fragments[f].ring.size();
    for (std::size_t i = 0U; i < count; ++i) {
      if (!fragments[f].darts[i]) continue;
      dartOfEdge.insert_or_assign({vertexOfCopy[base[f] + i], vertexOfCopy[base[f] + (i + 1U) % count]},
                                  *fragments[f].darts[i]);
    }
  }

  // The boundary: directed edges whose reverse is not used.
  std::map<std::pair<std::size_t, std::size_t>, std::size_t> directed;
  for (std::size_t t = 0U; t < triangles.size(); ++t) {
    for (std::size_t k = 0U; k < 3U; ++k) {
      const std::pair edge{triangles[t].vertices[k], triangles[t].vertices[(k + 1U) % 3U]};
      if (!directed.emplace(edge, t).second) {
        return refused(Reason::BoundaryNotOneCycle, region);
      }
    }
  }
  std::map<std::size_t, std::size_t> nextOnBoundary;
  for (const auto &[edge, triangle] : directed) {
    (void)triangle;
    if (directed.count({edge.second, edge.first}) != 0U) continue;
    if (!nextOnBoundary.emplace(edge.first, edge.second).second) {
      return refused(Reason::BoundaryNotOneCycle, region);
    }
  }
  // Each corner is the first copy of its side's bank, and must be the walk's start point.
  std::vector<std::size_t> cornerVertices;
  for (const RegionBoundaryCorner &corner : sides.corners) {
    if (corner.scheduleSide >= schedule.sides.size()) {
      return refused(Reason::InputMismatch, region);
    }
    const RegionBoundaryScheduleSide &walk = schedule.sides[corner.scheduleSide];
    const RegionFillDart bank{walk.arc.arc, walk.arc.orientation};
    std::optional<std::size_t> found;
    for (std::size_t f = 0U; f < fragments.size(); ++f) {
      const std::size_t count = fragments[f].ring.size();
      for (std::size_t i = 0U; i < count; ++i) {
        if (fragments[f].darts[i] != bank || fragments[f].darts[(i + count - 1U) % count] == bank) continue;
        if (found) return refused(Reason::BoundaryNotOneCycle, region);
        found = vertexOfCopy[base[f] + i];
      }
    }
    const auto point = side_start_point(topology, walk);
    if (!found || !point || *point != result.vertices[*found]) {
      return refused(Reason::BoundaryNotOneCycle, region);
    }
    cornerVertices.push_back(*found);
  }
  std::size_t side = 0U;
  std::size_t current = cornerVertices.front();
  std::map<std::size_t, std::size_t> boundaryIndex;
  do {
    const bool corner =
        side + 1U < cornerVertices.size() && current == cornerVertices[side + 1U];
    if (corner) ++side;
    const bool atCorner = current == cornerVertices[side];
    if (!boundaryIndex.emplace(current, result.boundary.size()).second) {
      return refused(Reason::BoundaryNotOneCycle, region);
    }
    const auto next = nextOnBoundary.find(current);
    if (next == nextOnBoundary.end()) return refused(Reason::BoundaryNotOneCycle, region);
    std::optional<RegionFillDart> bank;
    if (const auto found = dartOfEdge.find({current, next->second}); found != dartOfEdge.end()) {
      bank = found->second;
    }
    result.boundary.push_back(RegionFillBoundaryVertex{current, side, atCorner, idsOf[current], bank});
    // SCRATCH TRIAL diagnostic (corner-report switch only): the boundary copies in walk order.
    if (region_trial::corner_report()) {
      std::fprintf(stderr, "BANK_WALK region=%zu pos=%zu vertex=%zu side=%zu corner=%d dart=%s\n",
                   region.index(), result.boundary.size() - 1U, current, side, atCorner ? 1 : 0,
                   bank ? (std::to_string(bank->arc.index()) +
                           (bank->orientation == authority::Orientation::Forward ? "+" : "-"))
                              .c_str()
                        : "none");
    }
    current = next->second;
  } while (current != cornerVertices.front());
  if (side + 1U != cornerVertices.size() || result.boundary.size() != nextOnBoundary.size()) {
    return refused(Reason::BoundaryNotOneCycle, region);
  }
  for (std::size_t v = 0U; v < idsOf.size(); ++v) {
    if (!idsOf[v].empty() && boundaryIndex.count(v) == 0U) {
      trial_breakpoint_refusal(5, region, trial_point_text(result.vertices[v]) + " is not a region boundary vertex");
      return refused(Reason::BreakpointNotOnRegionBoundary, region);
    }
  }

  // Logical sides of a boundary vertex: its own, and the previous one at a corner.
  const std::size_t sideCount = cornerVertices.size();
  const auto shares_side = [&](const std::size_t u, const std::size_t v) {
    const auto first = boundaryIndex.find(u);
    const auto second = boundaryIndex.find(v);
    if (first == boundaryIndex.end() || second == boundaryIndex.end()) return false;
    const auto &a = result.boundary[first->second];
    const auto &b = result.boundary[second->second];
    const auto previous = [&](const RegionFillBoundaryVertex &vertex) {
      return (vertex.side + sideCount - 1U) % sideCount;
    };
    return a.side == b.side || (a.corner && previous(a) == b.side) ||
           (b.corner && previous(b) == a.side) ||
           (a.corner && b.corner && previous(a) == previous(b));
  };
  std::map<Point, std::size_t> vertexOfPoint;
  for (std::size_t v = 0U; v < result.vertices.size(); ++v) {
    vertexOfPoint.emplace(result.vertices[v], v);
  }
  const auto find_dividing_edge = [&]() -> std::optional<std::pair<std::size_t, std::size_t>> {
    for (const Triangle &triangle : triangles) {
      for (std::size_t k = 0U; k < 3U; ++k) {
        const std::size_t u = triangle.vertices[k];
        const std::size_t v = triangle.vertices[(k + 1U) % 3U];
        if (!work.spend()) return std::pair{u, u};
        if (u < v && directed.count({v, u}) != 0U && shares_side(u, v)) return std::pair{u, v};
      }
    }
    return std::nullopt;
  };
  for (auto edge = find_dividing_edge(); edge; edge = find_dividing_edge()) {
    const auto [u, v] = *edge;
    if (u == v) return refused(Reason::WorkLimitExceeded, region);
    const auto split_side = [&](const std::size_t from, const std::size_t to, const std::size_t m) {
      const std::size_t t = directed.at({from, to});
      Triangle triangle = triangles[t];
      std::size_t k = 0U;
      while (triangle.vertices[k] != from) ++k;
      const std::size_t w = triangle.vertices[(k + 2U) % 3U];
      for (std::size_t e = 0U; e < 3U; ++e) {
        directed.erase({triangle.vertices[e], triangle.vertices[(e + 1U) % 3U]});
      }
      triangles[t] = Triangle{{from, m, w}, triangle.face, triangle.corners};
      triangles.push_back(Triangle{{m, to, w}, triangle.face, triangle.corners});
      for (const std::size_t index : {t, triangles.size() - 1U}) {
        for (std::size_t e = 0U; e < 3U; ++e) {
          directed[{triangles[index].vertices[e], triangles[index].vertices[(e + 1U) % 3U]}] = index;
        }
      }
    };
    const Triangle &host = triangles[directed.at({u, v})];
    const auto first = barycentric_in(host.corners, result.vertices[u]);
    const auto second = barycentric_in(host.corners, result.vertices[v]);
    if (!first || !second) return refused(Reason::DividingEdgeOnOneSide, region);
    const Rational half = *Rational::from_exact_fraction(EInt(1), EInt(2));
    Barycentric midpoint{zero, zero, zero};
    for (std::size_t k = 0U; k < 3U; ++k) {
      midpoint[k] = ((*first)[k] + (*second)[k]) * half;
    }
    const auto point = authority::canonical_exact_source_face_point_in_corner_order(
        host.face, host.corners, midpoint);
    if (!point || vertexOfPoint.count(point.value()) != 0U) {
      return refused(Reason::DividingEdgeOnOneSide, region);
    }
    const std::size_t m = result.vertices.size();
    result.vertices.push_back(point.value());
    idsOf.emplace_back();
    vertexOfPoint.emplace(point.value(), m);
    split_side(u, v, m);
    split_side(v, u, m);
    ++result.midpointSplits;
  }
  for (const auto &[edge, triangle] : directed) {
    (void)triangle;
    if (directed.count({edge.second, edge.first}) != 0U && shares_side(edge.first, edge.second)) {
      return refused(Reason::DividingEdgeOnOneSide, region);
    }
  }

  result.triangles.reserve(triangles.size());
  for (const Triangle &triangle : triangles) {
    result.triangles.push_back(RegionFillTriangle{triangle.vertices, triangle.face});
  }
  return result;
}

} // namespace

const char *region_fill_triangulation_failure_reason_name(
    const RegionFillTriangulationFailureReason reason) noexcept {
  switch (reason) {
  case Reason::NoCornerSides:
    return "no-corner-sides";
  case Reason::InputMismatch:
    return "input-mismatch";
  case Reason::BreakpointNotOnRegionBoundary:
    return "breakpoint-not-on-region-boundary";
  case Reason::FragmentNotTriangulable:
    return "fragment-not-triangulable";
  case Reason::BoundaryNotOneCycle:
    return "boundary-not-one-cycle";
  case Reason::DividingEdgeOnOneSide:
    return "dividing-edge-on-one-side";
  case Reason::WorkLimitExceeded:
    return "work-limit-exceeded";
  }
  return "unknown";
}

std::vector<RegionFillTriangulationResult> triangulate_region_fill_domains(
    const GlobalTopologyPlan &topology, const GlobalConformityBaselinePlan &baseline,
    const std::vector<RegionBoundarySchedule> &schedules,
    const RegionCornerSidesResult &cornerSides,
    const std::vector<RegionFillDomain> &domains, const std::size_t workLimit) {
  const auto &regions = topology.regions();
  std::vector<RegionFillTriangulationResult> results;
  results.reserve(regions.size());
  const auto *sides = std::get_if<std::vector<RegionCornerSides>>(&cornerSides);
  for (std::size_t r = 0U; r < regions.size(); ++r) {
    const authority::NetworkRegionId region = regions[r].id;
    if (sides == nullptr) {
      results.emplace_back(refused(Reason::NoCornerSides, region));
      continue;
    }
    if (schedules.size() != regions.size() || sides->size() != regions.size() ||
        domains.size() != regions.size() || schedules[r].region != region ||
        (*sides)[r].region != region || domains[r].region != region) {
      results.emplace_back(refused(Reason::InputMismatch, region));
      continue;
    }
    WorkBudget work(workLimit);
    const bool byBank = region_trial::rail_and_cut_corner_facts() && region_repeats_an_arc(regions[r]);
    results.push_back(
        byBank ? triangulate_region_by_bank(topology, baseline, schedules[r], (*sides)[r], domains[r], work)
               : triangulate_region(topology, baseline, schedules[r], (*sides)[r], domains[r], work));
  }
  return results;
}

} // namespace directional::geometry
