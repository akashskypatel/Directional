#include <directional/geometry/RegionSquareMap.h>

#include <array>
#include <limits>
#include <map>
#include <set>
#include <utility>

namespace directional::geometry {
namespace {

using Reason = RegionSquareMapFailureReason;

// Exact arithmetic operations, refused once the limit is passed.
class WorkBudget {
public:
  explicit WorkBudget(const std::size_t limit) : limit_(limit) {}
  [[nodiscard]] bool spend(const std::size_t amount = 1U) {
    if (amount > limit_ - used_) return false;
    used_ += amount;
    return true;
  }

private:
  std::size_t limit_ = 0U;
  std::size_t used_ = 0U;
};

ENumber number(const EInt &value) { return ENumber(value); }

FourSidedDiscPoint square_corner(const std::size_t k) {
  return {ENumber(EInt(k == 1U || k == 2U ? 1 : 0)), ENumber(EInt(k >= 2U ? 1 : 0))};
}

// Parameter t along side k, from corner k to corner k + 1.
FourSidedDiscPoint on_side(const std::size_t k, const ENumber &t) {
  const FourSidedDiscPoint from = square_corner(k);
  const FourSidedDiscPoint to = square_corner((k + 1U) % 4U);
  return {from.x + t * (to.x - from.x), from.y + t * (to.y - from.y)};
}

// The parameter of a point along side k, and whether it lies on that side.
std::optional<ENumber> side_parameter(const std::size_t k, const FourSidedDiscPoint &p) {
  const ENumber zero(EInt(0));
  const ENumber one(EInt(1));
  switch (k) {
  case 0U:
    if (p.y != zero) return std::nullopt;
    return p.x;
  case 1U:
    if (p.x != one) return std::nullopt;
    return p.y;
  case 2U:
    if (p.y != one) return std::nullopt;
    return one - p.x;
  default:
    if (p.x != zero) return std::nullopt;
    return one - p.y;
  }
}

ENumber orientation(const FourSidedDiscPoint &a, const FourSidedDiscPoint &b,
                    const FourSidedDiscPoint &c) {
  return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

RegionSquareMapFailure refused(const Reason reason, const authority::NetworkRegionId region,
                               std::optional<std::size_t> triangle = std::nullopt) {
  return RegionSquareMapFailure{reason, region, triangle};
}

} // namespace

const char *region_square_map_failure_reason_name(
    const RegionSquareMapFailureReason reason) noexcept {
  switch (reason) {
  case Reason::InputMismatch:
    return "input-mismatch";
  case Reason::BoundaryNotHomeomorphic:
    return "boundary-not-homeomorphic";
  case Reason::SingularSystem:
    return "singular-system";
  case Reason::ImageNotStrictlyPositive:
    return "image-not-strictly-positive";
  case Reason::WorkLimitExceeded:
    return "work-limit-exceeded";
  case Reason::ResourceBudgetExceeded:
    return "resource-budget-exceeded";
  }
  return "unknown";
}

RegionSquareMapResult map_region_to_unit_square(const RegionBoundarySchedule &schedule,
                                                const RegionCornerSides &sides,
                                                const RegionFillTriangulation &triangulation,
                                                const std::size_t workLimit,
                                                const QuadAssemblyResources &budget) {
  const authority::NetworkRegionId region = triangulation.region;
  if (schedule.region != region || sides.region != region) {
    return refused(Reason::InputMismatch, region);
  }
  if (sides.corners.size() != 4U || sides.sides.size() != 4U || schedule.sides.empty() ||
      triangulation.boundary.empty()) {
    return refused(Reason::BoundaryNotHomeomorphic, region);
  }
  if (admit_resources(region_square_map_resources(triangulation.vertices.size(),
                                                  triangulation.boundary.size(),
                                                  triangulation.triangles.size()),
                      budget)) {
    return refused(Reason::ResourceBudgetExceeded, region);
  }
  WorkBudget work(workLimit);
  const ENumber zero(EInt(0));
  const ENumber one(EInt(1));

  // Breakpoint (span, ordinal) -> (side, index along the side).
  std::array<EInt, 4> counts;
  std::map<std::pair<ConformitySpanId, EInt>, std::pair<std::size_t, EInt>> indexOf;
  for (std::size_t k = 0U; k < 4U; ++k) {
    counts[k] = sides.sides[k].count;
    if (!(counts[k] > EInt(0))) return refused(Reason::BoundaryNotHomeomorphic, region);
    EInt offset(0);
    std::set<std::size_t> counted;
    for (std::size_t t = 0U; t < sides.sides[k].scheduleSideCount; ++t) {
      const auto &side =
          schedule.sides[(sides.sides[k].firstScheduleSide + t) % schedule.sides.size()];
      if (!counted.insert(side.incidence.canonicalBoundaryOccurrenceOrdinal).second) continue;
      for (EInt ordinal(0); ordinal <= side.spanCount; ordinal += EInt(1)) {
        if (!work.spend()) return refused(Reason::WorkLimitExceeded, region);
        indexOf.emplace(std::pair{side.span, ordinal},
                        std::pair{k, offset + (side.alongSpan ? ordinal
                                                              : side.spanCount - ordinal)});
      }
      offset += side.spanCount;
    }
    if (offset != counts[k]) return refused(Reason::BoundaryNotHomeomorphic, region);
  }

  // Boundary positions (each side from its start corner to the next).
  const std::size_t vertexCount = triangulation.vertices.size();
  std::vector<std::optional<FourSidedDiscPoint>> positions(vertexCount);
  std::vector<std::size_t> pending;
  std::size_t side = 0U;
  EInt last(0);
  const auto place_up_to = [&](const EInt &next) {
    if (next != last + EInt(1)) return false;
    const ENumber between(EInt(static_cast<long long>(pending.size() + 1U)));
    for (std::size_t i = 0U; i < pending.size(); ++i) {
      const ENumber step(EInt(static_cast<long long>(i + 1U)));
      positions[pending[i]] = on_side(side, (number(last) + step / between) / number(counts[side]));
    }
    pending.clear();
    last = next;
    return true;
  };
  for (std::size_t index = 0U; index < triangulation.boundary.size(); ++index) {
    if (!work.spend()) return refused(Reason::WorkLimitExceeded, region);
    const RegionFillBoundaryVertex &vertex = triangulation.boundary[index];
    if (vertex.vertex >= vertexCount || positions[vertex.vertex]) {
      return refused(Reason::BoundaryNotHomeomorphic, region);
    }
    if (vertex.side != side) {
      if (!vertex.corner || vertex.side != side + 1U || !place_up_to(counts[side])) {
        return refused(Reason::BoundaryNotHomeomorphic, region);
      }
      side = vertex.side;
      last = EInt(0);
      positions[vertex.vertex] = square_corner(side);
      continue;
    }
    if (vertex.corner) {
      if (index != 0U || side != 0U) return refused(Reason::BoundaryNotHomeomorphic, region);
      positions[vertex.vertex] = square_corner(0U);
      continue;
    }
    std::optional<EInt> at;
    for (const ConformityBreakpointId &id : vertex.breakpoints) {
      const auto found = indexOf.find({id.span, id.exactOrdinal});
      if (found != indexOf.end() && found->second.first == side) at = found->second.second;
    }
    if (!at) {
      if (!vertex.breakpoints.empty()) return refused(Reason::BoundaryNotHomeomorphic, region);
      pending.push_back(vertex.vertex);
      continue;
    }
    if (!place_up_to(*at)) return refused(Reason::BoundaryNotHomeomorphic, region);
    positions[vertex.vertex] = on_side(side, number(*at) / number(counts[side]));
  }
  if (side != 3U || !place_up_to(counts[3])) {
    return refused(Reason::BoundaryNotHomeomorphic, region);
  }

  // Interior: each free vertex is the average of its neighbours.
  std::vector<std::set<std::size_t>> neighbours(vertexCount);
  for (const RegionFillTriangle &triangle : triangulation.triangles) {
    for (std::size_t k = 0U; k < 3U; ++k) {
      const std::size_t u = triangle.vertices[k];
      const std::size_t v = triangle.vertices[(k + 1U) % 3U];
      if (u >= vertexCount || v >= vertexCount) return refused(Reason::InputMismatch, region);
      neighbours[u].insert(v);
      neighbours[v].insert(u);
    }
  }
  std::vector<std::size_t> freeIndex(vertexCount, std::numeric_limits<std::size_t>::max());
  std::vector<std::size_t> freeVertices;
  for (std::size_t v = 0U; v < vertexCount; ++v) {
    if (positions[v]) continue;
    if (neighbours[v].empty()) return refused(Reason::SingularSystem, region);
    freeIndex[v] = freeVertices.size();
    freeVertices.push_back(v);
  }
  const std::size_t n = freeVertices.size();
  if (n != 0U && n > std::numeric_limits<std::size_t>::max() / n) {
    return refused(Reason::WorkLimitExceeded, region);
  }
  if (!work.spend(n * n)) return refused(Reason::WorkLimitExceeded, region);
  std::vector<ENumber> matrix(n * n, zero);
  std::vector<ENumber> rightX(n, zero);
  std::vector<ENumber> rightY(n, zero);
  for (std::size_t row = 0U; row < n; ++row) {
    const std::size_t v = freeVertices[row];
    matrix[row * n + row] = ENumber(EInt(static_cast<long long>(neighbours[v].size())));
    for (const std::size_t u : neighbours[v]) {
      if (freeIndex[u] != std::numeric_limits<std::size_t>::max()) {
        matrix[row * n + freeIndex[u]] = matrix[row * n + freeIndex[u]] - one;
      } else {
        rightX[row] = rightX[row] + positions[u]->x;
        rightY[row] = rightY[row] + positions[u]->y;
      }
    }
  }
  for (std::size_t column = 0U; column < n; ++column) {
    std::size_t pivot = column;
    while (pivot < n && matrix[pivot * n + column] == zero) ++pivot;
    if (pivot == n) return refused(Reason::SingularSystem, region);
    if (pivot != column) {
      for (std::size_t k = 0U; k < n; ++k) {
        std::swap(matrix[pivot * n + k], matrix[column * n + k]);
      }
      std::swap(rightX[pivot], rightX[column]);
      std::swap(rightY[pivot], rightY[column]);
    }
    for (std::size_t row = column + 1U; row < n; ++row) {
      if (matrix[row * n + column] == zero) continue;
      if (!work.spend(n - column + 2U)) return refused(Reason::WorkLimitExceeded, region);
      const ENumber factor = matrix[row * n + column] / matrix[column * n + column];
      for (std::size_t k = column; k < n; ++k) {
        matrix[row * n + k] = matrix[row * n + k] - factor * matrix[column * n + k];
      }
      rightX[row] = rightX[row] - factor * rightX[column];
      rightY[row] = rightY[row] - factor * rightY[column];
    }
  }
  std::vector<ENumber> x(n, zero);
  std::vector<ENumber> y(n, zero);
  for (std::size_t r = n; r-- > 0U;) {
    if (!work.spend(n - r + 1U)) return refused(Reason::WorkLimitExceeded, region);
    ENumber sumX = rightX[r];
    ENumber sumY = rightY[r];
    for (std::size_t k = r + 1U; k < n; ++k) {
      sumX = sumX - matrix[r * n + k] * x[k];
      sumY = sumY - matrix[r * n + k] * y[k];
    }
    x[r] = sumX / matrix[r * n + r];
    y[r] = sumY / matrix[r * n + r];
  }
  for (std::size_t row = 0U; row < n; ++row) {
    positions[freeVertices[row]] = FourSidedDiscPoint{x[row], y[row]};
  }

  // Certificate: strictly counter-clockwise images, ordered boundary.
  RegionSquareMap result{region, {}, n};
  result.positions.reserve(vertexCount);
  for (const auto &position : positions) result.positions.push_back(*position);
  for (std::size_t t = 0U; t < triangulation.triangles.size(); ++t) {
    if (!work.spend()) return refused(Reason::WorkLimitExceeded, region);
    const auto &v = triangulation.triangles[t].vertices;
    if (!(orientation(result.positions[v[0]], result.positions[v[1]], result.positions[v[2]]) >
          zero)) {
      return refused(Reason::ImageNotStrictlyPositive, region, t);
    }
  }
  std::optional<ENumber> previous;
  std::size_t previousSide = 0U;
  for (const RegionFillBoundaryVertex &vertex : triangulation.boundary) {
    const FourSidedDiscPoint &p = result.positions[vertex.vertex];
    if (vertex.corner && !(p == square_corner(vertex.side))) {
      return refused(Reason::BoundaryNotHomeomorphic, region);
    }
    const auto t = side_parameter(vertex.side, p);
    if (!t || *t < zero || !(*t < one)) return refused(Reason::BoundaryNotHomeomorphic, region);
    if (previous && previousSide == vertex.side && !(*previous < *t)) {
      return refused(Reason::BoundaryNotHomeomorphic, region);
    }
    previous = t;
    previousSide = vertex.side;
  }
  return result;
}

} // namespace directional::geometry
