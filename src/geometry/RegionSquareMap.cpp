#include <directional/geometry/RegionSquareMap.h>

#include <directional/geometry/AssembledQuadMeshGeometry.h>

#include <array>
#include <limits>
#include <map>
#include <set>
#include <utility>

namespace directional::geometry {
namespace {

using Reason = RegionSquareMapFailureReason;

// Work charged for exact arithmetic, refused once the limit is passed.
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

// Limbs of a rational's numerator and denominator together: the operand size
// GMP's rational arithmetic reads.
std::size_t limbs(const ENumber &value) {
  return mpz_size(value.raw().get_num_mpz_t()) + mpz_size(value.raw().get_den_mpz_t());
}

// Work charged for one exact sum, difference, product or quotient of u and v.
// GMP canonicalizes a rational result with gcds, exact divisions and products
// whose operands are the numerators and denominators of u and v or quotients
// of them, and each costs at most a constant times the product of its
// operands' limb counts (schoolbook products, Lehmer gcds; GMP's
// subquadratic algorithms cost less), so (1 + |u|)(1 + |v|) bounds the
// operation's cost, its fixed overhead included, up to a constant.
std::size_t operation_charge(const ENumber &u, const ENumber &v) {
  return (1U + limbs(u)) * (1U + limbs(v));
}

// a - b, a * b and a / b, each charged before it runs; empty once the budget
// refuses.
std::optional<ENumber> charged_difference(WorkBudget &work, const ENumber &a, const ENumber &b) {
  if (!work.spend(operation_charge(a, b))) return std::nullopt;
  return a - b;
}

std::optional<ENumber> charged_product(WorkBudget &work, const ENumber &a, const ENumber &b) {
  if (!work.spend(operation_charge(a, b))) return std::nullopt;
  return a * b;
}

std::optional<ENumber> charged_quotient(WorkBudget &work, const ENumber &a, const ENumber &b) {
  if (!work.spend(operation_charge(a, b))) return std::nullopt;
  return a / b;
}

// target - a * b, the product and the difference each charged; false once the
// budget refuses.
bool subtract_charged_product(WorkBudget &work, ENumber &target, const ENumber &a,
                              const ENumber &b) {
  const auto product = charged_product(work, a, b);
  if (!product) return false;
  const auto difference = charged_difference(work, target, *product);
  if (!difference) return false;
  target = *difference;
  return true;
}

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

// (b.x - a.x)(c.y - a.y) - (b.y - a.y)(c.x - a.x), each operation charged;
// empty once the budget refuses.
std::optional<ENumber> charged_orientation(WorkBudget &work, const FourSidedDiscPoint &a,
                                           const FourSidedDiscPoint &b,
                                           const FourSidedDiscPoint &c) {
  const auto abx = charged_difference(work, b.x, a.x);
  if (!abx) return std::nullopt;
  const auto acy = charged_difference(work, c.y, a.y);
  if (!acy) return std::nullopt;
  const auto aby = charged_difference(work, b.y, a.y);
  if (!aby) return std::nullopt;
  const auto acx = charged_difference(work, c.x, a.x);
  if (!acx) return std::nullopt;
  const auto first = charged_product(work, *abx, *acy);
  if (!first) return std::nullopt;
  const auto second = charged_product(work, *aby, *acx);
  if (!second) return std::nullopt;
  return charged_difference(work, *first, *second);
}

RegionSquareMapFailure refused(const Reason reason, const authority::NetworkRegionId region,
                               std::optional<std::size_t> triangle = std::nullopt) {
  return RegionSquareMapFailure{reason, region, triangle};
}

// Leading bits kept in each rounded square root and weight: each weight is
// within a relative error of 2^-(kWeightBits - 3) of the exact mean-value weight
// of the evaluated positions, and short enough that the exact solve and the quad
// support's exact location stay small.
constexpr long kWeightBits = 48;

long bit_length(const mpz_class &value) {
  return static_cast<long>(mpz_sizeinbase(value.get_mpz_t(), 2));
}

// value * 2^exponent, exactly.
mpq_class scaled(const mpq_class &value, const long exponent) {
  mpq_class result;
  if (exponent >= 0) {
    mpq_mul_2exp(result.get_mpq_t(), value.get_mpq_t(), static_cast<mp_bitcnt_t>(exponent));
  } else {
    mpq_div_2exp(result.get_mpq_t(), value.get_mpq_t(), static_cast<mp_bitcnt_t>(-exponent));
  }
  return result;
}

// For value > 0, an exponent e with value * 2^e >= 2^kWeightBits.
long leading_exponent(const mpq_class &value) {
  return kWeightBits + 1 - (bit_length(value.get_num()) - bit_length(value.get_den()));
}

// floor(value * 2^e) / 2^e, e = leading_exponent(value): at least 2^-e *
// 2^kWeightBits, so positive for value > 0.
mpq_class round_down(const mpq_class &value) {
  const long e = leading_exponent(value);
  const mpq_class wide = scaled(value, e);
  return scaled(mpq_class(mpz_class(wide.get_num() / wide.get_den())), -e);
}

// floor(sqrt(value * 4^e)) / 2^e with value * 4^e >= 4^kWeightBits: an exact
// integer square root, at least 2^-e * 2^kWeightBits, so positive for
// value > 0.
mpq_class square_root_down(const mpq_class &value) {
  const long e = (leading_exponent(value) + kWeightBits + 2) / 2;
  const mpq_class wide = scaled(value, 2 * e);
  return scaled(mpq_class(sqrt(mpz_class(wide.get_num() / wide.get_den()))), -e);
}

std::array<mpq_class, 3> minus(const Eigen::Vector3d &a, const Eigen::Vector3d &b) {
  return {mpq_class(a.x()) - mpq_class(b.x()), mpq_class(a.y()) - mpq_class(b.y()),
          mpq_class(a.z()) - mpq_class(b.z())};
}

mpq_class dot(const std::array<mpq_class, 3> &a, const std::array<mpq_class, 3> &b) {
  return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

std::array<mpq_class, 3> cross(const std::array<mpq_class, 3> &a,
                               const std::array<mpq_class, 3> &b) {
  return {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]};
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
  case Reason::DegenerateSourceNeighbourhood:
    return "degenerate-source-neighbourhood";
  }
  return "unknown";
}

RegionSquareMapResult map_region_to_unit_square(const RegionBoundarySchedule &schedule,
                                                const RegionCornerSides &sides,
                                                const RegionFillTriangulation &triangulation,
                                                const Eigen::MatrixXd &sourceVertices,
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

  // Breakpoint (span, ordinal) -> (side, index along the side). A self-glued
  // span has one entry per bank; its dart tells them apart.
  struct BreakpointSlot {
    std::size_t side = 0U;
    EInt index;
    std::optional<RegionFillDart> bank;
  };
  std::array<EInt, 4> counts;
  std::multimap<std::pair<ConformitySpanId, EInt>, BreakpointSlot> indexOf;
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
                        BreakpointSlot{k,
                                       offset + (side.alongSpan ? ordinal
                                                                : side.spanCount - ordinal),
                                       RegionFillDart{side.arc.arc, side.arc.orientation}});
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
      const auto range = indexOf.equal_range({id.span, id.exactOrdinal});
      for (auto found = range.first; found != range.second; ++found) {
        if (found->second.side != side) continue;
        if (vertex.bank && found->second.bank != vertex.bank) continue;
        at = found->second.index;
      }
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

  // Interior: each free vertex is the mean-value average of its neighbours.
  std::vector<std::size_t> freeIndex(vertexCount, std::numeric_limits<std::size_t>::max());
  std::vector<std::size_t> freeVertices;
  for (std::size_t v = 0U; v < vertexCount; ++v) {
    if (positions[v]) continue;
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
  const auto is_free = [&](const std::size_t v) {
    return freeIndex[v] != std::numeric_limits<std::size_t>::max();
  };
  for (std::size_t t = 0U; t < triangulation.triangles.size(); ++t) {
    const auto &v = triangulation.triangles[t].vertices;
    for (const std::size_t corner : v) {
      if (corner >= vertexCount) return refused(Reason::InputMismatch, region);
    }
    if (!work.spend()) return refused(Reason::WorkLimitExceeded, region);
    if (!is_free(v[0]) && !is_free(v[1]) && !is_free(v[2])) continue;
    std::array<Eigen::Vector3d, 3> space;
    for (std::size_t k = 0U; k < 3U; ++k) {
      const auto position =
          evaluate_exact_source_point(sourceVertices, triangulation.vertices[v[k]]);
      if (!position) return refused(Reason::InputMismatch, region);
      space[k] = *position;
    }
    const auto normal = cross(minus(space[1], space[0]), minus(space[2], space[0]));
    const mpq_class twiceAreaSquared = dot(normal, normal);
    if (twiceAreaSquared == 0) return refused(Reason::DegenerateSourceNeighbourhood, region, t);
    const mpq_class twiceArea = square_root_down(twiceAreaSquared);
    for (std::size_t k = 0U; k < 3U; ++k) {
      if (!is_free(v[k])) continue;
      const std::size_t row = freeIndex[v[k]];
      const auto toA = minus(space[(k + 1U) % 3U], space[k]);
      const auto toB = minus(space[(k + 2U) % 3U], space[k]);
      const mpq_class lengthSquaredA = dot(toA, toA);
      const mpq_class lengthSquaredB = dot(toB, toB);
      const mpq_class lengthProduct = square_root_down(lengthSquaredA * lengthSquaredB);
      const mpq_class inner = dot(toA, toB);
      const mpq_class halfTangent = inner > 0 ? mpq_class(twiceArea / (lengthProduct + inner))
                                              : mpq_class((lengthProduct - inner) / twiceArea);
      for (const auto &[u, lengthSquared] :
           {std::pair{v[(k + 1U) % 3U], lengthSquaredA},
            std::pair{v[(k + 2U) % 3U], lengthSquaredB}}) {
        const ENumber weight(round_down(halfTangent / square_root_down(lengthSquared)));
        matrix[row * n + row] = matrix[row * n + row] + weight;
        if (is_free(u)) {
          matrix[row * n + freeIndex[u]] = matrix[row * n + freeIndex[u]] - weight;
        } else {
          rightX[row] = rightX[row] + weight * positions[u]->x;
          rightY[row] = rightY[row] + weight * positions[u]->y;
        }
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
      const auto factor =
          charged_quotient(work, matrix[row * n + column], matrix[column * n + column]);
      if (!factor) return refused(Reason::WorkLimitExceeded, region);
      for (std::size_t k = column; k < n; ++k) {
        if (!subtract_charged_product(work, matrix[row * n + k], *factor,
                                      matrix[column * n + k])) {
          return refused(Reason::WorkLimitExceeded, region);
        }
      }
      if (!subtract_charged_product(work, rightX[row], *factor, rightX[column]) ||
          !subtract_charged_product(work, rightY[row], *factor, rightY[column])) {
        return refused(Reason::WorkLimitExceeded, region);
      }
    }
  }
  std::vector<ENumber> x(n, zero);
  std::vector<ENumber> y(n, zero);
  for (std::size_t r = n; r-- > 0U;) {
    ENumber sumX = rightX[r];
    ENumber sumY = rightY[r];
    for (std::size_t k = r + 1U; k < n; ++k) {
      if (!subtract_charged_product(work, sumX, matrix[r * n + k], x[k]) ||
          !subtract_charged_product(work, sumY, matrix[r * n + k], y[k])) {
        return refused(Reason::WorkLimitExceeded, region);
      }
    }
    const auto solvedX = charged_quotient(work, sumX, matrix[r * n + r]);
    if (!solvedX) return refused(Reason::WorkLimitExceeded, region);
    x[r] = *solvedX;
    const auto solvedY = charged_quotient(work, sumY, matrix[r * n + r]);
    if (!solvedY) return refused(Reason::WorkLimitExceeded, region);
    y[r] = *solvedY;
  }
  for (std::size_t row = 0U; row < n; ++row) {
    positions[freeVertices[row]] = FourSidedDiscPoint{x[row], y[row]};
  }

  // Certificate: strictly counter-clockwise images, ordered boundary.
  RegionSquareMap result{region, {}, n};
  result.positions.reserve(vertexCount);
  for (const auto &position : positions) result.positions.push_back(*position);
  for (std::size_t t = 0U; t < triangulation.triangles.size(); ++t) {
    const auto &v = triangulation.triangles[t].vertices;
    const auto image = charged_orientation(work, result.positions[v[0]], result.positions[v[1]],
                                           result.positions[v[2]]);
    if (!image) return refused(Reason::WorkLimitExceeded, region);
    if (!(*image > zero)) return refused(Reason::ImageNotStrictlyPositive, region, t);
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
