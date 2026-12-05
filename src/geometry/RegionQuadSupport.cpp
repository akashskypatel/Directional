#include <directional/geometry/RegionQuadSupport.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <set>
#include <utility>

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
  [[nodiscard]] bool spend() {
    if (used_ >= limit_) return false;
    ++used_;
    return true;
  }

private:
  std::size_t limit_ = 0U;
  std::size_t used_ = 0U;
};

QuadVertexSupportFailure refused(const Reason reason, const authority::NetworkRegionId region,
                                 std::optional<std::size_t> quadVertex = std::nullopt) {
  return QuadVertexSupportFailure{reason, region, quadVertex, std::nullopt};
}

ENumber orientation(const FourSidedDiscPoint &a, const FourSidedDiscPoint &b,
                    const FourSidedDiscPoint &c) {
  return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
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

Vector minus(const Vector &a, const Vector &b) {
  return {mpq_class(a[0] - b[0]), mpq_class(a[1] - b[1]), mpq_class(a[2] - b[2])};
}

Vector cross(const Vector &a, const Vector &b) {
  return {mpq_class(a[1] * b[2] - a[2] * b[1]), mpq_class(a[2] * b[0] - a[0] * b[2]),
          mpq_class(a[0] * b[1] - a[1] * b[0])};
}

int dot_sign(const Vector &a, const Vector &b) {
  const mpq_class value = a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
  return sgn(value);
}

// The normal (b - a) x (c - a) of `face`, with a, b, c its corners in its
// source face row; nothing when the face has no row with its vertices or a
// corner is not finite.
std::optional<Vector> source_face_normal(const authority::SourceFaceTopologyKey &face,
                                         const Eigen::MatrixXd &sourceVertices,
                                         const Eigen::MatrixXi &sourceFaces,
                                         const SourceTopologyRegions &sourceAuthority) {
  const auto row = sourceAuthority.row_for_topology(face);
  if (!row || sourceFaces.cols() != 3 || sourceVertices.cols() != 3 ||
      row->index() >= static_cast<std::size_t>(sourceFaces.rows())) {
    return std::nullopt;
  }
  std::array<Vector, 3> corner;
  std::array<std::size_t, 3> vertices{};
  for (Eigen::Index k = 0; k < 3; ++k) {
    const int vertex = sourceFaces(static_cast<Eigen::Index>(row->index()), k);
    if (vertex < 0 || vertex >= sourceVertices.rows()) return std::nullopt;
    const Eigen::Vector3d position = sourceVertices.row(vertex).transpose();
    if (!position.allFinite()) return std::nullopt;
    vertices[static_cast<std::size_t>(k)] = static_cast<std::size_t>(vertex);
    corner[static_cast<std::size_t>(k)] = exact_vector(position);
  }
  std::sort(vertices.begin(), vertices.end());
  for (std::size_t k = 0U; k < 3U; ++k) {
    if (vertices[k] != face.vertices()[k].index()) return std::nullopt;
  }
  return cross(minus(corner[1], corner[0]), minus(corner[2], corner[0]));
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
  for (const RegionFillTriangle &triangle : triangulation.triangles) {
    if (!work.spend()) return refused(Reason::WorkLimitExceeded, region);
    const auto &v = triangle.vertices;
    for (const std::size_t vertex : v) {
      if (vertex >= triangulation.vertices.size()) return refused(Reason::InputMismatch, region);
    }
    MappedTriangle entry{orientation(map.positions[v[0]], map.positions[v[1]],
                                     map.positions[v[2]]),
                         {},
                         v[0],
                         v[0],
                         v[0],
                         v[0]};
    if (!(entry.area > zero)) return refused(Reason::InputMismatch, region);
    for (std::size_t k = 1U; k < 3U; ++k) {
      const FourSidedDiscPoint &corner = map.positions[v[k]];
      if (corner.x < map.positions[entry.minX].x) entry.minX = v[k];
      if (map.positions[entry.maxX].x < corner.x) entry.maxX = v[k];
      if (corner.y < map.positions[entry.minY].y) entry.minY = v[k];
      if (map.positions[entry.maxY].y < corner.y) entry.maxY = v[k];
    }
    for (std::size_t k = 0U; k < 3U; ++k) {
      const auto barycentric = face_barycentric(triangle.face, triangulation.vertices[v[k]]);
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
      if (!work.spend()) return refused(Reason::WorkLimitExceeded, region, q);
      // A strictly positive image holds only points of its closed box: a point
      // outside it has a negative weight, so the pair is discarded either way.
      const MappedTriangle &image = mapped[t];
      if (p.x < map.positions[image.minX].x || map.positions[image.maxX].x < p.x ||
          p.y < map.positions[image.minY].y || map.positions[image.maxY].y < p.y) {
        continue;
      }
      const auto &v = triangulation.triangles[t].vertices;
      const auto &a = map.positions[v[0]];
      const auto &b = map.positions[v[1]];
      const auto &c = map.positions[v[2]];
      const std::array<ENumber, 3> weights{orientation(p, b, c), orientation(a, p, c),
                                           orientation(a, b, p)};
      if (weights[0] < zero || weights[1] < zero || weights[2] < zero) continue;
      if (weights[0] > zero && weights[1] > zero && weights[2] > zero) ++strictlyInside;
      Barycentric source{Rational::from_integer(0), Rational::from_integer(0),
                         Rational::from_integer(0)};
      for (std::size_t k = 0U; k < 3U; ++k) {
        const auto lambda = exact_rational(weights[k] / mapped[t].area);
        if (!lambda) return refused(Reason::InputMismatch, region, q);
        for (std::size_t corner = 0U; corner < 3U; ++corner) {
          source[corner] = source[corner] + *lambda * mapped[t].corners[k][corner];
        }
      }
      const auto point = authority::canonical_exact_source_face_point(
          triangulation.triangles[t].face, source);
      if (!point) return refused(Reason::InputMismatch, region, q);
      if (located && *located != *point) return refused(Reason::AmbiguousLocation, region, q);
      located = *point;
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
    const std::size_t workLimit) {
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
  WorkBudget work(workLimit);
  const mpq_class zero(0);
  for (std::size_t q = 0U; q < disc.quads.size(); ++q) {
    if (!work.spend()) return refused_at(Reason::WorkLimitExceeded, q);
    std::array<Vector, 4> corner;
    Vector normal{zero, zero, zero};
    for (std::size_t c = 0U; c < 4U; ++c) {
      const std::size_t vertex = disc.quads[q][c];
      if (vertex >= disc.vertexCount) return refused_at(Reason::InputMismatch, q);
      const Point &point = support.sourcePoints[vertex];
      const auto position = evaluate_exact_source_point(sourceVertices, point);
      if (!position) return refused_at(Reason::InputMismatch, q);
      corner[c] = exact_vector(*position);
      if (const auto *facePoint = std::get_if<authority::ExactSourceFacePoint>(&point)) {
        const auto faceNormal =
            source_face_normal(facePoint->face, sourceVertices, sourceFaces, sourceAuthority);
        if (!faceNormal) return refused_at(Reason::InputMismatch, q);
        for (std::size_t k = 0U; k < 3U; ++k) normal[k] += (*faceNormal)[k];
      }
    }
    std::array<int, 4> sign{};
    for (std::size_t c = 0U; c < 4U; ++c) {
      const Vector &previous = corner[(c + 3U) % 4U];
      const Vector &next = corner[(c + 1U) % 4U];
      sign[c] = dot_sign(cross(minus(corner[c], previous), minus(next, corner[c])), normal);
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
