#include <directional/geometry/RegionQuadSupport.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <set>
#include <utility>
#include <variant>

#include <directional/geometry/AssembledQuadMeshGeometry.h>

namespace directional::geometry {
namespace {

using Point = authority::ExactSourcePoint;
using Rational = authority::FieldExactRational;
using Barycentric = std::array<Rational, 3>;
using Reason = QuadVertexSupportFailureReason;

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

// Exact arithmetic charged with the square map's unit, the charge spent
// before the work it pays for; false, with nothing spent, once the budget
// refuses or a charge does not fit in std::size_t. A sum, difference,
// product, quotient or ordering comparison of u and v costs
// (1 + |u|)(1 + |v|), |w| being the limbs of w's numerator plus those of its
// denominator. Putting w in lowest terms costs (1 + n)(1 + d) for its
// numerator's n and denominator's d limbs; it is charged for every ENumber
// built from a numerator and a denominator and every FieldExactRational
// result, which are put in lowest terms again. Sign tests, comparisons with
// zero and equality tests cost nothing. It is evaluate_exact_source_point's
// charge as well, so the certificate evaluates through that function.
class ArithmeticWork final : public ExactArithmeticCharge {
public:
  explicit ArithmeticWork(WorkBudget &budget) : budget_(budget) {}
  [[nodiscard]] bool operation(const mpq_class &u, const mpq_class &v) override {
    const auto first = limbs(u);
    const auto second = limbs(v);
    return first && second && spend_product(*first, *second);
  }
  [[nodiscard]] bool lowest_terms(const mpq_class &w) override {
    return spend_product(mpz_size(w.get_num_mpz_t()), mpz_size(w.get_den_mpz_t()));
  }

private:
  static constexpr std::size_t kMax = std::numeric_limits<std::size_t>::max();
  static std::optional<std::size_t> limbs(const mpq_class &w) {
    const std::size_t numerator = mpz_size(w.get_num_mpz_t());
    const std::size_t denominator = mpz_size(w.get_den_mpz_t());
    if (numerator > kMax - denominator) return std::nullopt;
    return numerator + denominator;
  }
  // Spends (1 + a)(1 + b).
  [[nodiscard]] bool spend_product(const std::size_t a, const std::size_t b) {
    if (a == kMax || b == kMax || a + 1U > kMax / (b + 1U)) return false;
    return budget_.spend((a + 1U) * (b + 1U));
  }
  WorkBudget &budget_;
};

QuadVertexSupportFailure refused(const Reason reason, const authority::NetworkRegionId region,
                                 std::optional<std::size_t> quadVertex = std::nullopt) {
  return QuadVertexSupportFailure{reason, region, quadVertex, std::nullopt};
}

mpq_class rational_value(const Rational &value) {
  return mpq_class(value.exact_numerator().raw(), value.exact_denominator().raw());
}

// (b.x - a.x)(c.y - a.y) - (b.y - a.y)(c.x - a.x), each of its seven
// operations charged; nothing once the budget refuses.
std::optional<ENumber> charged_orientation(ArithmeticWork &work, const FourSidedDiscPoint &a,
                                           const FourSidedDiscPoint &b,
                                           const FourSidedDiscPoint &c) {
  const auto difference = [&](const ENumber &u, const ENumber &v) -> std::optional<ENumber> {
    if (!work.operation(u.raw(), v.raw())) return std::nullopt;
    return u - v;
  };
  const auto product = [&](const std::optional<ENumber> &u,
                           const std::optional<ENumber> &v) -> std::optional<ENumber> {
    if (!u || !v || !work.operation(u->raw(), v->raw())) return std::nullopt;
    return *u * *v;
  };
  const auto bxax = difference(b.x, a.x);
  const auto cyay = bxax ? difference(c.y, a.y) : std::nullopt;
  const auto first = product(bxax, cyay);
  const auto byay = first ? difference(b.y, a.y) : std::nullopt;
  const auto cxax = byay ? difference(c.x, a.x) : std::nullopt;
  const auto second = product(byay, cxax);
  if (!first || !second) return std::nullopt;
  return difference(*first, *second);
}

// u < v, charged; nothing once the budget refuses.
std::optional<bool> charged_less(ArithmeticWork &work, const ENumber &u, const ENumber &v) {
  if (!work.operation(u.raw(), v.raw())) return std::nullopt;
  return u < v;
}

// `point` in `face`'s barycentric coordinates, in face.vertices() order.
std::optional<Barycentric> face_barycentric(const authority::SourceFaceTopologyKey &face,
                                            const Point &point) {
  const Rational zero = Rational::from_integer(0);
  const Rational one = Rational::from_integer(1);
  const auto &vertices = face.vertices();
  const auto at = [&](const authority::SourceVertexId vertex) -> std::optional<std::size_t> {
    const auto found = std::find(vertices.begin(), vertices.end(), vertex);
    if (found == vertices.end()) return std::nullopt;
    return static_cast<std::size_t>(std::distance(vertices.begin(), found));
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
  if (facePoint.face != face) return std::nullopt;
  return facePoint.barycentric;
}

std::optional<Rational> exact_rational(const ENumber &value) {
  return Rational::from_exact_fraction(value.num(), value.den());
}

using Vector = std::array<mpq_class, 3>;

Vector exact_vector(const Eigen::Vector3d &value) {
  return {mpq_class(value.x()), mpq_class(value.y()), mpq_class(value.z())};
}

// u - v, u + v and u * v, each charged; nothing once the budget refuses.
std::optional<mpq_class> charged_difference(ArithmeticWork &work, const mpq_class &u,
                                            const mpq_class &v) {
  if (!work.operation(u, v)) return std::nullopt;
  return mpq_class(u - v);
}

std::optional<mpq_class> charged_sum(ArithmeticWork &work, const mpq_class &u,
                                     const mpq_class &v) {
  if (!work.operation(u, v)) return std::nullopt;
  return mpq_class(u + v);
}

std::optional<mpq_class> charged_product(ArithmeticWork &work, const mpq_class &u,
                                         const mpq_class &v) {
  if (!work.operation(u, v)) return std::nullopt;
  return mpq_class(u * v);
}

std::optional<Vector> charged_minus(ArithmeticWork &work, const Vector &a, const Vector &b) {
  Vector result;
  for (std::size_t k = 0U; k < 3U; ++k) {
    const auto difference = charged_difference(work, a[k], b[k]);
    if (!difference) return std::nullopt;
    result[k] = *difference;
  }
  return result;
}

std::optional<Vector> charged_cross(ArithmeticWork &work, const Vector &a, const Vector &b) {
  Vector result;
  for (std::size_t k = 0U; k < 3U; ++k) {
    const std::size_t i = (k + 1U) % 3U;
    const std::size_t j = (k + 2U) % 3U;
    const auto first = charged_product(work, a[i], b[j]);
    const auto second = first ? charged_product(work, a[j], b[i]) : std::nullopt;
    const auto difference = second ? charged_difference(work, *first, *second) : std::nullopt;
    if (!difference) return std::nullopt;
    result[k] = *difference;
  }
  return result;
}

// The sign of a . b, its three products and two sums charged; nothing once
// the budget refuses.
std::optional<int> charged_dot_sign(ArithmeticWork &work, const Vector &a, const Vector &b) {
  const auto x = charged_product(work, a[0], b[0]);
  const auto y = x ? charged_product(work, a[1], b[1]) : std::nullopt;
  const auto xy = y ? charged_sum(work, *x, *y) : std::nullopt;
  const auto z = xy ? charged_product(work, a[2], b[2]) : std::nullopt;
  const auto value = z ? charged_sum(work, *xy, *z) : std::nullopt;
  if (!value) return std::nullopt;
  return sgn(*value);
}

// The normal (b - a) x (c - a) of `face`, with a, b, c its corners in its
// source face row, its two differences and cross product charged;
// InputMismatch when the face has no row with its vertices or a corner is
// not finite.
std::variant<Vector, Reason> source_face_normal(ArithmeticWork &work,
                                                const authority::SourceFaceTopologyKey &face,
                                                const Eigen::MatrixXd &sourceVertices,
                                                const Eigen::MatrixXi &sourceFaces,
                                                const SourceTopologyRegions &sourceAuthority) {
  const auto row = sourceAuthority.row_for_topology(face);
  if (!row || sourceFaces.cols() != 3 || sourceVertices.cols() != 3 ||
      row->index() >= static_cast<std::size_t>(sourceFaces.rows())) {
    return Reason::InputMismatch;
  }
  std::array<Vector, 3> corner;
  std::array<std::size_t, 3> vertices{};
  for (Eigen::Index k = 0; k < 3; ++k) {
    const int vertex = sourceFaces(static_cast<Eigen::Index>(row->index()), k);
    if (vertex < 0 || vertex >= sourceVertices.rows()) return Reason::InputMismatch;
    const Eigen::Vector3d position = sourceVertices.row(vertex).transpose();
    if (!position.allFinite()) return Reason::InputMismatch;
    vertices[static_cast<std::size_t>(k)] = static_cast<std::size_t>(vertex);
    corner[static_cast<std::size_t>(k)] = exact_vector(position);
  }
  std::sort(vertices.begin(), vertices.end());
  for (std::size_t k = 0U; k < 3U; ++k) {
    if (vertices[k] != face.vertices()[k].index()) return Reason::InputMismatch;
  }
  const auto first = charged_minus(work, corner[1], corner[0]);
  const auto second = first ? charged_minus(work, corner[2], corner[0]) : std::nullopt;
  const auto normal = second ? charged_cross(work, *first, *second) : std::nullopt;
  if (!normal) return Reason::WorkLimitExceeded;
  return *normal;
}

} // namespace

const char *quad_vertex_support_failure_reason_name(
    const QuadVertexSupportFailureReason reason) noexcept {
  switch (reason) {
  case Reason::InputMismatch:
    return "input-mismatch";
  case Reason::MissingLocation:
    return "missing-location";
  case Reason::AmbiguousLocation:
    return "ambiguous-location";
  case Reason::BoundaryNotConforming:
    return "boundary-not-conforming";
  case Reason::WorkLimitExceeded:
    return "work-limit-exceeded";
  case Reason::ScheduleInconsistent:
    return "schedule-inconsistent";
  case Reason::InsideSeveralImages:
    return "inside-several-images";
  case Reason::ResourceBudgetExceeded:
    return "resource-budget-exceeded";
  case Reason::LiftedQuadNotPositive:
    return "lifted-quad-not-positive";
  case Reason::LiftedQuadSelfIntersecting:
    return "lifted-quad-self-intersecting";
  }
  return "unknown";
}

RegionQuadSupportResult locate_region_quad_vertices(
    const GlobalTopologyPlan &topology, const GlobalConformityBaselinePlan &baseline,
    const RegionBoundarySchedule &schedule, const RegionCornerSides &sides,
    const RegionFillTriangulation &triangulation, const RegionSquareMap &map,
    const EmbeddedFourSidedDisc &embedded, const std::size_t workLimit,
    const QuadAssemblyResources &budget) {
  const authority::NetworkRegionId region = triangulation.region;
  const auto &disc = embedded.disc;
  if (schedule.region != region || sides.region != region || map.region != region ||
      sides.corners.size() != 4U || sides.sides.size() != 4U || schedule.sides.empty() ||
      map.positions.size() != triangulation.vertices.size() ||
      embedded.positions.size() != disc.vertexCount) {
    return refused(Reason::InputMismatch, region);
  }
  if (admit_resources(region_quad_support_resources(disc.vertexCount, disc.quads.size(),
                                                    triangulation.triangles.size()),
                      budget)) {
    return refused(Reason::ResourceBudgetExceeded, region);
  }
  for (std::size_t k = 0U; k < 4U; ++k) {
    const std::size_t end = k == 3U ? disc.boundary.size() : disc.sideStarts[k + 1U];
    if (end < disc.sideStarts[k] ||
        EInt(static_cast<long long>(end - disc.sideStarts[k])) != sides.sides[k].count) {
      return refused(Reason::InputMismatch, region);
    }
  }
  WorkBudget work(workLimit);
  ArithmeticWork arithmetic(work);
  const ENumber zero(EInt(0));

  // The schedule, checked before anything is enumerated: every walk side's
  // count is its span's scheduled count, and each logical side's spans, each
  // counted once per incidence, add up to the side's count.
  for (std::size_t k = 0U; k < 4U; ++k) {
    EInt offset(0);
    std::set<std::size_t> counted;
    for (std::size_t t = 0U; t < sides.sides[k].scheduleSideCount; ++t) {
      if (!work.spend()) return refused(Reason::WorkLimitExceeded, region);
      const auto &walkSide =
          schedule.sides[(sides.sides[k].firstScheduleSide + t) % schedule.sides.size()];
      const ConformityScheduleEntry *entry = baseline.find_schedule(walkSide.span);
      if (entry == nullptr || !(walkSide.spanCount > EInt(0)) ||
          walkSide.spanCount != entry->count) {
        return refused(Reason::ScheduleInconsistent, region);
      }
      if (counted.insert(walkSide.incidence.canonicalBoundaryOccurrenceOrdinal).second) {
        offset += walkSide.spanCount;
      }
    }
    if (offset != sides.sides[k].count) return refused(Reason::ScheduleInconsistent, region);
  }

  // Each triangle's image area, its corners in its source face, and its closed
  // axis-aligned image box as the vertices whose map positions bound it, so the
  // box holds no exact number of its own.
  struct MappedTriangle {
    ENumber area;
    std::array<Barycentric, 3> corners;
    std::size_t minX, maxX, minY, maxY;
  };
  std::vector<MappedTriangle> mapped;
  mapped.reserve(triangulation.triangles.size());
  const mpq_class one(1);
  for (const RegionFillTriangle &triangle : triangulation.triangles) {
    const auto &v = triangle.vertices;
    for (const std::size_t vertex : v) {
      if (vertex >= triangulation.vertices.size()) return refused(Reason::InputMismatch, region);
    }
    const auto area = charged_orientation(arithmetic, map.positions[v[0]], map.positions[v[1]],
                                          map.positions[v[2]]);
    if (!area) return refused(Reason::WorkLimitExceeded, region);
    MappedTriangle entry{*area, {}, v[0], v[0], v[0], v[0]};
    if (!(entry.area > zero)) return refused(Reason::InputMismatch, region);
    for (std::size_t k = 1U; k < 3U; ++k) {
      const FourSidedDiscPoint &corner = map.positions[v[k]];
      const auto belowX = charged_less(arithmetic, corner.x, map.positions[entry.minX].x);
      if (!belowX) return refused(Reason::WorkLimitExceeded, region);
      if (*belowX) entry.minX = v[k];
      const auto aboveX = charged_less(arithmetic, map.positions[entry.maxX].x, corner.x);
      if (!aboveX) return refused(Reason::WorkLimitExceeded, region);
      if (*aboveX) entry.maxX = v[k];
      const auto belowY = charged_less(arithmetic, corner.y, map.positions[entry.minY].y);
      if (!belowY) return refused(Reason::WorkLimitExceeded, region);
      if (*belowY) entry.minY = v[k];
      const auto aboveY = charged_less(arithmetic, map.positions[entry.maxY].y, corner.y);
      if (!aboveY) return refused(Reason::WorkLimitExceeded, region);
      if (*aboveY) entry.maxY = v[k];
    }
    for (std::size_t k = 0U; k < 3U; ++k) {
      // An edge point's first coordinate is 1 - t, a FieldExactRational.
      const Point &vertex = triangulation.vertices[v[k]];
      const auto *edgePoint = std::get_if<authority::ExactSourceEdgePoint>(&vertex);
      if (edgePoint != nullptr) {
        const mpq_class parameter = rational_value(edgePoint->parameter);
        if (!arithmetic.operation(one, parameter) ||
            !arithmetic.lowest_terms(mpq_class(one - parameter))) {
          return refused(Reason::WorkLimitExceeded, region);
        }
      }
      const auto barycentric = face_barycentric(triangle.face, vertex);
      if (!barycentric) return refused(Reason::InputMismatch, region);
      entry.corners[k] = *barycentric;
    }
    mapped.push_back(std::move(entry));
  }

  // Locate every quad vertex in every triangle image that holds it.
  RegionQuadSupport result{region, disc, {}};
  result.sourcePoints.reserve(disc.vertexCount);
  for (std::size_t q = 0U; q < disc.vertexCount; ++q) {
    const FourSidedDiscPoint &p = embedded.positions[q];
    std::optional<Point> located;
    std::size_t strictlyInside = 0U;
    for (std::size_t t = 0U; t < triangulation.triangles.size(); ++t) {
      // A strictly positive image holds only points of its closed box: a point
      // outside it has a negative weight, so the pair is discarded either way.
      // The box's four comparisons are charged in order until one excludes p.
      const MappedTriangle &image = mapped[t];
      bool outside = false;
      for (const auto &[u, w] : {std::pair{&p.x, &map.positions[image.minX].x},
                                 std::pair{&map.positions[image.maxX].x, &p.x},
                                 std::pair{&p.y, &map.positions[image.minY].y},
                                 std::pair{&map.positions[image.maxY].y, &p.y}}) {
        const auto less = charged_less(arithmetic, *u, *w);
        if (!less) return refused(Reason::WorkLimitExceeded, region, q);
        if (*less) {
          outside = true;
          break;
        }
      }
      if (outside) continue;
      const auto &v = triangulation.triangles[t].vertices;
      const auto &a = map.positions[v[0]];
      const auto &b = map.positions[v[1]];
      const auto &c = map.positions[v[2]];
      std::array<ENumber, 3> weights{zero, zero, zero};
      const std::array<std::array<const FourSidedDiscPoint *, 3>, 3> triples{
          {{&p, &b, &c}, {&a, &p, &c}, {&a, &b, &p}}};
      for (std::size_t k = 0U; k < 3U; ++k) {
        const auto weight =
            charged_orientation(arithmetic, *triples[k][0], *triples[k][1], *triples[k][2]);
        if (!weight) return refused(Reason::WorkLimitExceeded, region, q);
        weights[k] = *weight;
      }
      if (weights[0] < zero || weights[1] < zero || weights[2] < zero) continue;
      if (weights[0] > zero && weights[1] > zero && weights[2] > zero) ++strictlyInside;
      Barycentric source{Rational::from_integer(0), Rational::from_integer(0),
                         Rational::from_integer(0)};
      for (std::size_t k = 0U; k < 3U; ++k) {
        // The quotient is put in lowest terms as an ENumber and again as a
        // FieldExactRational.
        if (!arithmetic.operation(weights[k].raw(), mapped[t].area.raw())) {
          return refused(Reason::WorkLimitExceeded, region, q);
        }
        const ENumber quotient = weights[k] / mapped[t].area;
        if (!arithmetic.lowest_terms(quotient.raw()) || !arithmetic.lowest_terms(quotient.raw())) {
          return refused(Reason::WorkLimitExceeded, region, q);
        }
        const auto lambda = exact_rational(quotient);
        if (!lambda) return refused(Reason::InputMismatch, region, q);
        const mpq_class lambdaValue = rational_value(*lambda);
        for (std::size_t corner = 0U; corner < 3U; ++corner) {
          if (!arithmetic.operation(lambdaValue, rational_value(mapped[t].corners[k][corner]))) {
            return refused(Reason::WorkLimitExceeded, region, q);
          }
          const Rational term = *lambda * mapped[t].corners[k][corner];
          const mpq_class termValue = rational_value(term);
          if (!arithmetic.lowest_terms(termValue) ||
              !arithmetic.operation(rational_value(source[corner]), termValue)) {
            return refused(Reason::WorkLimitExceeded, region, q);
          }
          source[corner] = source[corner] + term;
          if (!arithmetic.lowest_terms(rational_value(source[corner]))) {
            return refused(Reason::WorkLimitExceeded, region, q);
          }
        }
      }
      // canonical_exact_source_face_point adds the coordinates up, each sum
      // a FieldExactRational.
      mpq_class total(0);
      for (const Rational &coordinate : source) {
        const mpq_class value = rational_value(coordinate);
        if (!arithmetic.operation(total, value)) {
          return refused(Reason::WorkLimitExceeded, region, q);
        }
        total += value;
        if (!arithmetic.lowest_terms(total)) return refused(Reason::WorkLimitExceeded, region, q);
      }
      const auto point = authority::canonical_exact_source_face_point(
          triangulation.triangles[t].face, source);
      if (!point) return refused(Reason::InputMismatch, region, q);
      if (located && *located != point.value()) return refused(Reason::AmbiguousLocation, region, q);
      located = point.value();
    }
    if (!located) return refused(Reason::MissingLocation, region, q);
    // Images of an embedding never overlap: a point strictly inside one
    // triangle image lies in no other, whatever the points agree on.
    if (strictlyInside >= 2U) return refused(Reason::InsideSeveralImages, region, q);
    result.sourcePoints.push_back(std::move(*located));
  }

  // Boundary conformity: corners and every breakpoint, exactly.
  for (std::size_t k = 0U; k < 4U; ++k) {
    const auto &cornerSide = schedule.sides[sides.corners[k].scheduleSide % schedule.sides.size()];
    const GlobalTopologyArc *arc = topology.find_arc(cornerSide.arc.arc);
    if (arc == nullptr || arc->sourcePath.empty()) return refused(Reason::InputMismatch, region);
    const Point cornerPoint = cornerSide.arc.orientation == authority::Orientation::Forward
                                  ? arc->sourcePath.front().first
                                  : arc->sourcePath.back().second;
    const std::size_t cornerVertex = disc.boundary[disc.sideStarts[k]];
    if (result.sourcePoints[cornerVertex] != cornerPoint) {
      return refused(Reason::BoundaryNotConforming, region, cornerVertex);
    }
    // Index j of side k -> one (span, ordinal) whose breakpoint sits there.
    EInt offset(0);
    std::set<std::size_t> counted;
    std::vector<std::pair<EInt, std::pair<ConformitySpanId, EInt>>> indexed;
    for (std::size_t t = 0U; t < sides.sides[k].scheduleSideCount; ++t) {
      const auto &walkSide =
          schedule.sides[(sides.sides[k].firstScheduleSide + t) % schedule.sides.size()];
      if (!counted.insert(walkSide.incidence.canonicalBoundaryOccurrenceOrdinal).second) continue;
      for (EInt ordinal(0); ordinal <= walkSide.spanCount; ordinal += EInt(1)) {
        if (!work.spend()) return refused(Reason::WorkLimitExceeded, region);
        indexed.push_back({offset + (walkSide.alongSpan ? ordinal : walkSide.spanCount - ordinal),
                           {walkSide.span, ordinal}});
      }
      offset += walkSide.spanCount;
    }
    const std::size_t first = disc.sideStarts[k];
    const std::size_t end = k == 3U ? disc.boundary.size() : disc.sideStarts[k + 1U];
    for (std::size_t j = 1U; j < end - first; ++j) {
      if (!work.spend()) return refused(Reason::WorkLimitExceeded, region);
      const EInt index(static_cast<long long>(j));
      auto found = indexed.begin();
      for (; found != indexed.end(); ++found) {
        if (!work.spend()) return refused(Reason::WorkLimitExceeded, region);
        if (found->first == index) break;
      }
      const std::size_t vertex = disc.boundary[first + j];
      if (found == indexed.end()) return refused(Reason::BoundaryNotConforming, region, vertex);
      const auto expected =
          breakpoint_source_point(baseline, found->second.first, found->second.second);
      const auto *point = std::get_if<Point>(&expected);
      if (point == nullptr || *point != result.sourcePoints[vertex]) {
        return refused(Reason::BoundaryNotConforming, region, vertex);
      }
    }
  }
  return result;
}

std::optional<QuadVertexSupportFailure> certify_region_quad_lift(
    const RegionQuadSupport &support, const Eigen::MatrixXd &sourceVertices,
    const Eigen::MatrixXi &sourceFaces, const SourceTopologyRegions &sourceAuthority,
    const std::size_t workLimit, const RegionFillTriangulation *fill) {
  const authority::NetworkRegionId region = support.region;
  const auto &disc = support.disc;
  const auto refused_at = [&](const Reason reason, const std::size_t quad) {
    QuadVertexSupportFailure failure = refused(reason, region);
    failure.quad = quad;
    return failure;
  };
  if (support.sourcePoints.size() != disc.vertexCount) {
    return refused(Reason::InputMismatch, region);
  }
  WorkBudget budget(workLimit);
  ArithmeticWork work(budget);
  const mpq_class zero(0);
  // A corner on the region's outline touches a fill triangle when the triangle's face contains the corner's
  // source vertex or both ends of its source edge.
  const auto add_distinct = [](std::vector<authority::SourceFaceTopologyKey> &faces,
                               const authority::SourceFaceTopologyKey &face) {
    if (std::find(faces.begin(), faces.end(), face) == faces.end()) faces.push_back(face);
  };
  const auto face_has = [](const authority::SourceFaceTopologyKey &face,
                           const authority::SourceVertexId &vertex) {
    for (const authority::SourceVertexId &w : face.vertices()) {
      if (w == vertex) return true;
    }
    return false;
  };
  const auto touches_point = [&](const authority::SourceFaceTopologyKey &face, const Point &point) {
    if (const auto *vertex = std::get_if<authority::SourceVertexId>(&point)) {
      return face_has(face, *vertex);
    }
    if (const auto *edge = std::get_if<authority::ExactSourceEdgePoint>(&point)) {
      return face_has(face, edge->edge.first()) && face_has(face, edge->edge.second());
    }
    return false;
  };
  for (std::size_t q = 0U; q < disc.quads.size(); ++q) {
    std::array<Vector, 4> corner;
    // A quad with a face-point corner takes its reference from those corners' face normals, as it always
    // has. A quad with none takes it from the distinct region faces its corners lie on, and every such
    // face must agree with it.
    Vector normal{zero, zero, zero};
    bool faceCorner = false;
    for (std::size_t c = 0U; c < 4U; ++c) {
      const std::size_t vertex = disc.quads[q][c];
      if (vertex >= disc.vertexCount) return refused_at(Reason::InputMismatch, q);
      const Point &point = support.sourcePoints[vertex];
      const auto position = evaluate_exact_source_point(sourceVertices, point, work);
      if (const auto *failure = std::get_if<ChargedEvaluationFailure>(&position)) {
        return refused_at(*failure == ChargedEvaluationFailure::ChargeRefused
                              ? Reason::WorkLimitExceeded
                              : Reason::InputMismatch,
                          q);
      }
      corner[c] = exact_vector(std::get<Eigen::Vector3d>(position));
      if (const auto *facePoint = std::get_if<authority::ExactSourceFacePoint>(&point)) {
        faceCorner = true;
        const auto faceNormal = source_face_normal(work, facePoint->face, sourceVertices,
                                                   sourceFaces, sourceAuthority);
        if (const auto *reason = std::get_if<Reason>(&faceNormal)) return refused_at(*reason, q);
        for (std::size_t k = 0U; k < 3U; ++k) {
          const auto sum = charged_sum(work, normal[k], std::get<Vector>(faceNormal)[k]);
          if (!sum) return refused_at(Reason::WorkLimitExceeded, q);
          normal[k] = *sum;
        }
      }
    }
    if (!faceCorner) {
      if (fill == nullptr) return refused_at(Reason::LiftedQuadNotPositive, q);
      std::vector<authority::SourceFaceTopologyKey> faces;
      for (std::size_t c = 0U; c < 4U; ++c) {
        const Point &point = support.sourcePoints[disc.quads[q][c]];
        bool touched = false;
        for (const RegionFillTriangle &triangle : fill->triangles) {
          if (!touches_point(triangle.face, point)) continue;
          touched = true;
          add_distinct(faces, triangle.face);
        }
        if (!touched) return refused_at(Reason::LiftedQuadNotPositive, q);
      }
      std::vector<Vector> regionNormals;
      for (const auto &face : faces) {
        const auto faceNormal = source_face_normal(work, face, sourceVertices, sourceFaces,
                                                   sourceAuthority);
        if (const auto *reason = std::get_if<Reason>(&faceNormal)) return refused_at(*reason, q);
        for (std::size_t k = 0U; k < 3U; ++k) {
          const auto sum = charged_sum(work, normal[k], std::get<Vector>(faceNormal)[k]);
          if (!sum) return refused_at(Reason::WorkLimitExceeded, q);
          normal[k] = *sum;
        }
        regionNormals.push_back(std::get<Vector>(faceNormal));
      }
      if (normal[0] == zero && normal[1] == zero && normal[2] == zero) {
        return refused_at(Reason::LiftedQuadNotPositive, q);
      }
      for (const Vector &faceNormal : regionNormals) {
        const auto dot = charged_dot_sign(work, faceNormal, normal);
        if (!dot) return refused_at(Reason::WorkLimitExceeded, q);
        if (*dot <= 0) return refused_at(Reason::LiftedQuadNotPositive, q);
      }
    }
    std::array<int, 4> sign{};
    for (std::size_t c = 0U; c < 4U; ++c) {
      const Vector &previous = corner[(c + 3U) % 4U];
      const Vector &next = corner[(c + 1U) % 4U];
      const auto in = charged_minus(work, corner[c], previous);
      const auto out = in ? charged_minus(work, next, corner[c]) : std::nullopt;
      const auto turn = out ? charged_cross(work, *in, *out) : std::nullopt;
      const auto value = turn ? charged_dot_sign(work, *turn, normal) : std::nullopt;
      if (!value) return refused_at(Reason::WorkLimitExceeded, q);
      sign[c] = *value;
    }
    if (std::all_of(sign.begin(), sign.end(), [](const int s) { return s > 0; })) continue;
    const bool nonzero = std::none_of(sign.begin(), sign.end(), [](const int s) { return s == 0; });
    const bool crossing =
        nonzero && ((sign[0] == sign[1] && sign[2] == sign[3] && sign[0] != sign[2]) ||
                    (sign[1] == sign[2] && sign[3] == sign[0] && sign[1] != sign[3]));
    return refused_at(crossing ? Reason::LiftedQuadSelfIntersecting : Reason::LiftedQuadNotPositive,
                      q);
  }
  return std::nullopt;
}

} // namespace directional::geometry
