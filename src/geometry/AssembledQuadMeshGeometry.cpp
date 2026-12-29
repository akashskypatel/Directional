#include <directional/geometry/AssembledQuadMeshGeometry.h>

#include <directional/authority/CanonicalRoute.h>
#include <directional/geometry/SurfaceCellTracing.h>

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <iterator>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace directional::geometry {
namespace {

using Rational = authority::FieldExactRational;

ENumber exact_number(const Rational &value) {
  return ENumber(value.exact_numerator(), value.exact_denominator());
}

// The double nearest to `value`, ties to even; nothing once `charge`
// refuses.
std::optional<double> round_to_nearest(const ENumber &value, ExactArithmeticCharge &charge) {
  const double toward = value.raw().get_d();
  if (ENumber(mpq_class(toward)) == value) return toward;
  const double away = std::nextafter(
      toward, value > ENumber(EInt(0)) ? std::numeric_limits<double>::infinity()
                                       : -std::numeric_limits<double>::infinity());
  const ENumber towardPoint(mpq_class{toward});
  const ENumber awayPoint(mpq_class{away});
  if (!charge.operation(value.raw(), towardPoint.raw())) return std::nullopt;
  const ENumber towardError = (value - towardPoint).abs();
  if (!charge.operation(value.raw(), awayPoint.raw())) return std::nullopt;
  const ENumber awayError = (value - awayPoint).abs();
  if (!charge.operation(towardError.raw(), awayError.raw())) return std::nullopt;
  if (towardError < awayError) return toward;
  if (!charge.operation(awayError.raw(), towardError.raw())) return std::nullopt;
  if (awayError < towardError) return away;
  return (std::bit_cast<std::uint64_t>(toward) & 1U) == 0U ? toward : away;
}

// A charge that never refuses: the uncharged evaluation.
class NoCharge final : public ExactArithmeticCharge {
public:
  bool operation(const mpq_class &, const mpq_class &) override { return true; }
  bool lowest_terms(const mpq_class &) override { return true; }
};

// The double nearest to `value`, ties to even, uncharged.
double round_to_nearest(const ENumber &value) {
  NoCharge charge;
  return *round_to_nearest(value, charge);
}

} // namespace

std::optional<Eigen::Vector3d> evaluate_exact_source_point(
    const Eigen::MatrixXd &sourceVertices, const authority::ExactSourcePoint &point) {
  NoCharge charge;
  const auto position = evaluate_exact_source_point(sourceVertices, point, charge);
  if (const auto *value = std::get_if<Eigen::Vector3d>(&position)) return *value;
  return std::nullopt;
}

std::variant<Eigen::Vector3d, ChargedEvaluationFailure>
evaluate_exact_source_point(const Eigen::MatrixXd &sourceVertices,
                            const authority::ExactSourcePoint &point,
                            ExactArithmeticCharge &charge) {
  using Failure = ChargedEvaluationFailure;
  if (sourceVertices.cols() != 3) return Failure::InputMismatch;
  std::vector<std::pair<std::size_t, Rational>> weights;
  if (const auto *vertex = std::get_if<authority::SourceVertexId>(&point)) {
    weights.push_back({vertex->index(), Rational::from_integer(1)});
  } else if (const auto *edge = std::get_if<authority::ExactSourceEdgePoint>(&point)) {
    const Rational one = Rational::from_integer(1);
    if (!charge.operation(exact_number(one).raw(), exact_number(edge->parameter).raw())) {
      return Failure::ChargeRefused;
    }
    const Rational complement = one - edge->parameter;
    if (!charge.lowest_terms(exact_number(complement).raw())) return Failure::ChargeRefused;
    weights.push_back({edge->edge.first().index(), complement});
    weights.push_back({edge->edge.second().index(), edge->parameter});
  } else {
    const auto &face = std::get<authority::ExactSourceFacePoint>(point);
    for (std::size_t k = 0U; k < 3U; ++k) {
      weights.push_back({face.face.vertices()[k].index(), face.barycentric[k]});
    }
  }
  Eigen::Vector3d position;
  for (Eigen::Index axis = 0; axis < 3; ++axis) {
    ENumber sum(EInt(0));
    for (const auto &[vertex, weight] : weights) {
      if (vertex >= static_cast<std::size_t>(sourceVertices.rows())) {
        return Failure::InputMismatch;
      }
      const double coordinate = sourceVertices(static_cast<Eigen::Index>(vertex), axis);
      if (!std::isfinite(coordinate)) return Failure::InputMismatch;
      const ENumber exactWeight = exact_number(weight);
      if (!charge.lowest_terms(exactWeight.raw())) return Failure::ChargeRefused;
      const ENumber exactCoordinate(mpq_class{coordinate});
      if (!charge.operation(exactWeight.raw(), exactCoordinate.raw())) {
        return Failure::ChargeRefused;
      }
      const ENumber term = exactWeight * exactCoordinate;
      if (!charge.operation(sum.raw(), term.raw())) return Failure::ChargeRefused;
      sum = sum + term;
    }
    const auto rounded = round_to_nearest(sum, charge);
    if (!rounded) return Failure::ChargeRefused;
    position(axis) = *rounded;
  }
  return position;
}

std::optional<PureQuadMesh> assembled_quad_mesh(const AssembledQuadComplex &complex,
                                                const Eigen::MatrixXd &sourceVertices) {
  if (complex.vertices.size() > static_cast<std::size_t>(std::numeric_limits<int>::max())) {
    return std::nullopt;
  }
  PureQuadMesh mesh;
  const auto count = static_cast<Eigen::Index>(complex.vertices.size());
  mesh.vertexPositions.resize(count, 3);
  mesh.vertices.reserve(complex.vertices.size());
  for (Eigen::Index v = 0; v < count; ++v) {
    const auto position = evaluate_exact_source_point(
        sourceVertices, complex.vertices[static_cast<std::size_t>(v)].point);
    if (!position) return std::nullopt;
    mesh.vertexPositions.row(v) = position->transpose();
    mesh.vertices.push_back(static_cast<int>(v));
  }
  mesh.quads.reserve(complex.quads.size());
  for (const auto &quad : complex.quads) {
    mesh.quads.push_back({static_cast<int>(quad[0]), static_cast<int>(quad[1]),
                          static_cast<int>(quad[2]), static_cast<int>(quad[3])});
  }
  return mesh;
}

namespace {

using ExactPoint = std::array<mpq_class, 3>;
using PlanePoint = std::array<mpq_class, 2>;
using Triangle = std::array<ExactPoint, 3>;

ExactPoint difference(const ExactPoint &a, const ExactPoint &b) {
  return {mpq_class(a[0] - b[0]), mpq_class(a[1] - b[1]), mpq_class(a[2] - b[2])};
}

ExactPoint cross(const ExactPoint &a, const ExactPoint &b) {
  return {mpq_class(a[1] * b[2] - a[2] * b[1]), mpq_class(a[2] * b[0] - a[0] * b[2]),
          mpq_class(a[0] * b[1] - a[1] * b[0])};
}

// The sign of the volume of (a, b, c, d): positive when d lies on the side of
// plane abc that (b - a) x (c - a) points to.
int orientation(const ExactPoint &a, const ExactPoint &b, const ExactPoint &c,
                const ExactPoint &d) {
  const ExactPoint normal = cross(difference(b, a), difference(c, a));
  const ExactPoint offset = difference(d, a);
  return sgn(mpq_class(normal[0] * offset[0] + normal[1] * offset[1] + normal[2] * offset[2]));
}

int orientation(const PlanePoint &a, const PlanePoint &b, const PlanePoint &c) {
  return sgn(mpq_class((b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0])));
}

// The point with coordinate `axis` dropped. On a plane whose normal is not
// orthogonal to that axis this is an affine bijection, so incidence is kept.
PlanePoint projected(const ExactPoint &point, const std::size_t axis) {
  if (axis == 0U) return {point[1], point[2]};
  if (axis == 1U) return {point[0], point[2]};
  return {point[0], point[1]};
}

bool between(const PlanePoint &point, const PlanePoint &a, const PlanePoint &b) {
  return std::min(a[0], b[0]) <= point[0] && point[0] <= std::max(a[0], b[0]) &&
         std::min(a[1], b[1]) <= point[1] && point[1] <= std::max(a[1], b[1]);
}

// Closed segments ab and cd of one plane share a point.
bool segments_meet(const PlanePoint &a, const PlanePoint &b, const PlanePoint &c,
                   const PlanePoint &d) {
  const int abc = orientation(a, b, c);
  const int abd = orientation(a, b, d);
  const int cda = orientation(c, d, a);
  const int cdb = orientation(c, d, b);
  if (abc * abd < 0 && cda * cdb < 0) return true;
  return (abc == 0 && between(c, a, b)) || (abd == 0 && between(d, a, b)) ||
         (cda == 0 && between(a, c, d)) || (cdb == 0 && between(b, c, d));
}

bool no_opposite_signs(const std::array<int, 3> &signs) {
  return (signs[0] >= 0 && signs[1] >= 0 && signs[2] >= 0) ||
         (signs[0] <= 0 && signs[1] <= 0 && signs[2] <= 0);
}

bool strictly_one_side(const std::array<int, 3> &signs) {
  return (signs[0] > 0 && signs[1] > 0 && signs[2] > 0) ||
         (signs[0] < 0 && signs[1] < 0 && signs[2] < 0);
}

// A triangle with a coordinate its normal does not vanish on.
struct PlaneTriangle {
  Triangle corners;
  std::size_t axis = 0U;
};

bool inside(const PlanePoint &point, const PlaneTriangle &triangle) {
  std::array<PlanePoint, 3> corner;
  for (std::size_t k = 0U; k < 3U; ++k) corner[k] = projected(triangle.corners[k], triangle.axis);
  return no_opposite_signs({orientation(corner[0], corner[1], point),
                            orientation(corner[1], corner[2], point),
                            orientation(corner[2], corner[0], point)});
}

// Segment pq, lying in the plane of `triangle`, meets the closed triangle.
bool coplanar_segment_meets(const ExactPoint &p, const ExactPoint &q,
                            const PlaneTriangle &triangle) {
  const PlanePoint a = projected(p, triangle.axis);
  const PlanePoint b = projected(q, triangle.axis);
  if (inside(a, triangle) || inside(b, triangle)) return true;
  for (std::size_t k = 0U; k < 3U; ++k) {
    if (segments_meet(a, b, projected(triangle.corners[k], triangle.axis),
                      projected(triangle.corners[(k + 1U) % 3U], triangle.axis))) {
      return true;
    }
  }
  return false;
}

// Segment pq, whose ends have orientations sp and sq against the plane of
// `triangle`, meets the closed triangle. When the ends are on opposite closed
// sides the segment crosses the plane once, inside the triangle exactly when
// no two of the line's orientations against the triangle's edges oppose.
bool segment_meets(const ExactPoint &p, const ExactPoint &q, const int sp, const int sq,
                   const PlaneTriangle &triangle) {
  if (sp * sq > 0) return false;
  if (sp == 0 && sq == 0) return coplanar_segment_meets(p, q, triangle);
  const Triangle &t = triangle.corners;
  return no_opposite_signs({orientation(p, q, t[0], t[1]), orientation(p, q, t[1], t[2]),
                            orientation(p, q, t[2], t[0])});
}

// The closed triangles share a point. When they are not coplanar their
// intersection lies on the line where the planes meet and is a segment or a
// point with an end on an edge of one of them, so testing the six edges is
// complete; coplanar triangles meet when an edge of one meets the other or
// one lies inside the other.
bool triangles_meet(const PlaneTriangle &first, const PlaneTriangle &second) {
  const Triangle &a = first.corners;
  const Triangle &b = second.corners;
  std::array<int, 3> sa{};
  std::array<int, 3> sb{};
  for (std::size_t k = 0U; k < 3U; ++k) sa[k] = orientation(b[0], b[1], b[2], a[k]);
  if (strictly_one_side(sa)) return false;
  for (std::size_t k = 0U; k < 3U; ++k) sb[k] = orientation(a[0], a[1], a[2], b[k]);
  if (strictly_one_side(sb)) return false;
  if (sa[0] == 0 && sa[1] == 0 && sa[2] == 0) {
    for (std::size_t k = 0U; k < 3U; ++k) {
      if (coplanar_segment_meets(a[k], a[(k + 1U) % 3U], second)) return true;
    }
    return inside(projected(b[0], first.axis), first);
  }
  for (std::size_t k = 0U; k < 3U; ++k) {
    const std::size_t next = (k + 1U) % 3U;
    if (segment_meets(a[k], a[next], sa[k], sa[next], second) ||
        segment_meets(b[k], b[next], sb[k], sb[next], first)) {
      return true;
    }
  }
  return false;
}

// The four triangles of both diagonal splits of an emitted quad; nothing when
// three of its corners are collinear.
std::optional<std::array<PlaneTriangle, 4>> split_triangles(const Eigen::MatrixXd &positions,
                                                            const std::vector<int> &quad) {
  std::array<ExactPoint, 4> corner;
  for (std::size_t c = 0U; c < 4U; ++c) {
    for (Eigen::Index axis = 0; axis < 3; ++axis) {
      corner[c][static_cast<std::size_t>(axis)] = mpq_class(positions(quad[c], axis));
    }
  }
  constexpr std::array<std::array<std::size_t, 3>, 4> kSplits{
      {{0U, 1U, 2U}, {0U, 2U, 3U}, {0U, 1U, 3U}, {1U, 2U, 3U}}};
  std::array<PlaneTriangle, 4> triangles;
  for (std::size_t t = 0U; t < 4U; ++t) {
    for (std::size_t k = 0U; k < 3U; ++k) triangles[t].corners[k] = corner[kSplits[t][k]];
    const Triangle &points = triangles[t].corners;
    const ExactPoint normal =
        cross(difference(points[1], points[0]), difference(points[2], points[0]));
    const auto axis = std::find_if(normal.begin(), normal.end(),
                                   [](const mpq_class &value) { return sgn(value) != 0; });
    if (axis == normal.end()) return std::nullopt;
    triangles[t].axis = static_cast<std::size_t>(std::distance(normal.begin(), axis));
  }
  return triangles;
}

bool shares_vertex(const std::vector<int> &a, const std::vector<int> &b) {
  return std::any_of(a.begin(), a.end(), [&](const int vertex) {
    return std::find(b.begin(), b.end(), vertex) != b.end();
  });
}

// Comparisons of doubles are exact, so disjoint boxes prove the quads apart.
bool boxes_disjoint(const Eigen::MatrixXd &positions, const std::vector<int> &a,
                    const std::vector<int> &b) {
  for (Eigen::Index axis = 0; axis < 3; ++axis) {
    const auto extent = [&](const std::vector<int> &quad) {
      double low = positions(quad[0], axis);
      double high = low;
      for (const int vertex : quad) {
        low = std::min(low, positions(vertex, axis));
        high = std::max(high, positions(vertex, axis));
      }
      return std::pair{low, high};
    };
    const auto [lowA, highA] = extent(a);
    const auto [lowB, highB] = extent(b);
    if (highA < lowB || highB < lowA) return true;
  }
  return false;
}

} // namespace

const char *region_quad_separation_failure_reason_name(
    const RegionQuadSeparationFailureReason reason) noexcept {
  switch (reason) {
  case RegionQuadSeparationFailureReason::InputMismatch:
    return "input-mismatch";
  case RegionQuadSeparationFailureReason::WorkLimitExceeded:
    return "work-limit-exceeded";
  case RegionQuadSeparationFailureReason::QuadsIntersect:
    return "quads-intersect";
  }
  return "unknown";
}

std::optional<RegionQuadSeparationFailure> certify_region_quad_separation(
    const PureQuadMesh &mesh, const AssembledQuadComplex &complex,
    const std::vector<RegionQuadSupport> &supports, const std::size_t workLimit) {
  using Reason = RegionQuadSeparationFailureReason;
  const auto refused = [](const Reason reason,
                          const std::optional<authority::NetworkRegionId> region = std::nullopt,
                          const std::optional<std::size_t> quad = std::nullopt,
                          const std::optional<std::size_t> otherQuad = std::nullopt) {
    return RegionQuadSeparationFailure{reason, region, quad, otherQuad};
  };
  const Eigen::MatrixXd &positions = mesh.vertexPositions;
  std::size_t quadCount = 0U;
  for (const RegionQuadSupport &support : supports) quadCount += support.disc.quads.size();
  if (positions.cols() != 3 ||
      positions.rows() != static_cast<Eigen::Index>(complex.vertices.size()) ||
      mesh.quads.size() != quadCount) {
    return refused(Reason::InputMismatch);
  }
  std::size_t offset = 0U;
  for (const RegionQuadSupport &support : supports) {
    const authority::NetworkRegionId region = support.region;
    const auto &local = support.disc.quads;
    std::size_t used = 0U;
    const auto spend = [&] {
      if (used >= workLimit) return false;
      ++used;
      return true;
    };
    for (std::size_t q = 0U; q < local.size(); ++q) {
      if (!spend()) return refused(Reason::WorkLimitExceeded, region, q);
      const std::vector<int> &emitted = mesh.quads[offset + q];
      if (emitted.size() != 4U) return refused(Reason::InputMismatch, region, q);
      for (std::size_t c = 0U; c < 4U; ++c) {
        const int vertex = emitted[c];
        if (vertex < 0 || vertex >= positions.rows() || !positions.row(vertex).allFinite()) {
          return refused(Reason::InputMismatch, region, q);
        }
        const auto &origins = complex.vertices[static_cast<std::size_t>(vertex)].origins;
        if (std::find(origins.begin(), origins.end(), AssembledVertexOrigin{region, local[q][c]}) ==
            origins.end()) {
          return refused(Reason::InputMismatch, region, q);
        }
      }
    }
    for (std::size_t first = 0U; first < local.size(); ++first) {
      const std::vector<int> &a = mesh.quads[offset + first];
      for (std::size_t second = first + 1U; second < local.size(); ++second) {
        if (!spend()) return refused(Reason::WorkLimitExceeded, region, first, second);
        const std::vector<int> &b = mesh.quads[offset + second];
        if (shares_vertex(a, b) || boxes_disjoint(positions, a, b)) continue;
        const auto firstTriangles = split_triangles(positions, a);
        if (!firstTriangles) return refused(Reason::InputMismatch, region, first);
        const auto secondTriangles = split_triangles(positions, b);
        if (!secondTriangles) return refused(Reason::InputMismatch, region, second);
        for (const PlaneTriangle &x : *firstTriangles) {
          for (const PlaneTriangle &y : *secondTriangles) {
            if (triangles_meet(x, y)) {
              return refused(Reason::QuadsIntersect, region, first, second);
            }
          }
        }
      }
    }
    offset += local.size();
  }
  return std::nullopt;
}

namespace {

// The stitch key of a chain vertex, from its canonical origin: the least
// (region index, local vertex) among the region-local vertices it stands
// for. Each region-local vertex is an origin of exactly one assembled vertex,
// so distinct vertices have distinct keys. The kind is ArrangementBoundaryNode
// when the vertex stands for more than one region-local vertex,
// GeneratedPatchInterior otherwise. The
// region-local index alone is not a key: regions number their vertices
// independently. Invalid when the vertex has no origin or its origin does not
// fit the key's integers.
PureQuadStitchIdentity chain_vertex_stitch_identity(const AssembledVertex &vertex,
                                                    const PureQuadVertexLineage &lineage) {
  if (vertex.origins.empty()) return {};
  const auto key = [](const AssembledVertexOrigin &origin) {
    return std::pair{origin.region.index(), origin.localVertex};
  };
  const auto canonical = std::min_element(
      vertex.origins.begin(), vertex.origins.end(),
      [&](const AssembledVertexOrigin &lhs, const AssembledVertexOrigin &rhs) {
        return key(lhs) < key(rhs);
      });
  const auto [region, localVertex] = key(*canonical);
  constexpr auto largest = static_cast<std::size_t>(std::numeric_limits<std::int64_t>::max());
  if (region > largest || localVertex > largest) return {};
  PureQuadStitchIdentity identity;
  identity.kind = vertex.origins.size() > 1U ? PureQuadStitchIdentityKind::ArrangementBoundaryNode
                                             : PureQuadStitchIdentityKind::GeneratedPatchInterior;
  identity.canonical.valid = true;
  identity.canonical.values = {static_cast<std::int64_t>(region),
                               static_cast<std::int64_t>(localVertex)};
  identity.canonical.topologyRegions = lineage.sourceTopologyRegions;
  identity.canonical.isolationSheets = lineage.sourceIsolationSheets;
  return identity;
}

} // namespace

const char *assembled_mesh_provenance_failure_reason_name(
    const AssembledMeshProvenanceFailureReason reason) noexcept {
  switch (reason) {
  case AssembledMeshProvenanceFailureReason::InputMismatch:
    return "input-mismatch";
  case AssembledMeshProvenanceFailureReason::MissingSourceFace:
    return "missing-source-face";
  case AssembledMeshProvenanceFailureReason::AmbiguousSourceSheet:
    return "ambiguous-source-sheet";
  case AssembledMeshProvenanceFailureReason::UnclosedSourceAuthority:
    return "unclosed-source-authority";
  case AssembledMeshProvenanceFailureReason::UncertifiedVertexIdentity:
    return "uncertified-vertex-identity";
  case AssembledMeshProvenanceFailureReason::RowsNotOneFan:
    return "rows-not-one-fan";
  case AssembledMeshProvenanceFailureReason::RowsAcrossComponents:
    return "rows-across-components";
  case AssembledMeshProvenanceFailureReason::PointBandLimit:
    return "point-band-limit";
  case AssembledMeshProvenanceFailureReason::CornerBandUnresolved:
    return "corner-band-unresolved";
  case AssembledMeshProvenanceFailureReason::CornerBandConflict:
    return "corner-band-conflict";
  case AssembledMeshProvenanceFailureReason::QuadLineageMissing:
    return "quad-lineage-missing";
  case AssembledMeshProvenanceFailureReason::RailRecordMissing:
    return "rail-record-missing";
  case AssembledMeshProvenanceFailureReason::RailRecordOwnerCount:
    return "rail-record-owner-count";
  case AssembledMeshProvenanceFailureReason::RailArcOrdinalGap:
    return "rail-arc-ordinal-gap";
  case AssembledMeshProvenanceFailureReason::RailBandMismatch:
    return "rail-band-mismatch";
  case AssembledMeshProvenanceFailureReason::RailTransportMissing:
    return "rail-transport-missing";
  case AssembledMeshProvenanceFailureReason::RailTransportNotReciprocal:
    return "rail-transport-not-reciprocal";
  case AssembledMeshProvenanceFailureReason::RailRouteRefused:
    return "rail-route-refused";
  }
  return "unknown";
}

namespace {

// Bands of the source faces: components of the faces joined across every
// source edge that is not a sharp edge. Sharp edges are barriers between bands.
std::vector<int> sharp_edge_bands(const Eigen::MatrixXi &faces, const std::size_t vertexCount,
                                  const std::set<authority::SourceEdgeTopologyKey> &sharpEdges) {
  std::vector<int> parent(static_cast<std::size_t>(faces.rows()));
  std::iota(parent.begin(), parent.end(), 0);
  const auto root = [&](int i) {
    while (parent[static_cast<std::size_t>(i)] != i) {
      parent[static_cast<std::size_t>(i)] =
          parent[static_cast<std::size_t>(parent[static_cast<std::size_t>(i)])];
      i = parent[static_cast<std::size_t>(i)];
    }
    return i;
  };
  std::map<authority::SourceEdgeTopologyKey, std::vector<int>> incident;
  for (int f = 0; f < faces.rows(); ++f) {
    for (int k = 0; k < 3; ++k) {
      const auto a = authority::SourceVertexId::from_index(
                         static_cast<std::int64_t>(faces(f, k)), vertexCount)
                         .value();
      const auto b = authority::SourceVertexId::from_index(
                         static_cast<std::int64_t>(faces(f, (k + 1) % 3)), vertexCount)
                         .value();
      incident[authority::SourceEdgeTopologyKey::make(a, b).value()].push_back(f);
    }
  }
  for (const auto &[key, list] : incident) {
    if (sharpEdges.count(key) != 0U) continue;
    for (std::size_t i = 1U; i < list.size(); ++i) {
      parent[static_cast<std::size_t>(root(list[i]))] = root(list[0]);
    }
  }
  std::vector<int> band(static_cast<std::size_t>(faces.rows()));
  for (int f = 0; f < faces.rows(); ++f) band[static_cast<std::size_t>(f)] = root(f);
  return band;
}

// The rows of one point must agree in region and sheet, or differ only across
// sharp edges: a pair of rows that shares an edge and differs in region or
// sheet must share a sharp edge, the rows must form one fan joined through
// shared edges, and they must lie in one component. Nothing when they pass.
std::optional<AssembledMeshProvenanceFailureReason> sharp_edge_row_refusal(
    const std::vector<int> &rows, const Eigen::MatrixXi &faces, const std::size_t vertexCount,
    const SourceTopologyRegions &sourceAuthority,
    const std::set<authority::SourceEdgeTopologyKey> &sharpEdges) {
  using Reason = AssembledMeshProvenanceFailureReason;
  const auto face_id = [&](const int row) {
    return authority::SourceFaceId::from_index(row, static_cast<std::size_t>(faces.rows())).value();
  };
  const auto differs = [&](const int a, const int b) {
    return sourceAuthority.region_for_row(face_id(a)) != sourceAuthority.region_for_row(face_id(b)) ||
           sourceAuthority.sheet_for_row(face_id(a)) != sourceAuthority.sheet_for_row(face_id(b));
  };
  bool allAgree = true;
  for (const int row : rows) allAgree = allAgree && !differs(row, rows.front());
  if (allAgree) return std::nullopt;

  const std::size_t n = rows.size();
  std::vector<std::size_t> parent(n);
  std::iota(parent.begin(), parent.end(), std::size_t{0});
  const auto root = [&](std::size_t i) {
    while (parent[i] != i) {
      parent[i] = parent[parent[i]];
      i = parent[i];
    }
    return i;
  };
  for (std::size_t i = 0U; i < n; ++i) {
    for (std::size_t j = i + 1U; j < n; ++j) {
      std::set<int> shared;
      for (int a = 0; a < 3; ++a) {
        for (int b = 0; b < 3; ++b) {
          if (faces(rows[i], a) == faces(rows[j], b)) shared.insert(faces(rows[i], a));
        }
      }
      if (shared.size() != 2U) continue;
      const auto first = authority::SourceVertexId::from_index(
          static_cast<std::int64_t>(*shared.begin()), vertexCount);
      const auto second = authority::SourceVertexId::from_index(
          static_cast<std::int64_t>(*std::next(shared.begin())), vertexCount);
      if (!first || !second) return Reason::InputMismatch;
      const auto edge = authority::SourceEdgeTopologyKey::make(first.value(), second.value());
      if (!edge) return Reason::InputMismatch;
      if (differs(rows[i], rows[j]) && sharpEdges.count(edge.value()) == 0U) {
        return Reason::AmbiguousSourceSheet;
      }
      parent[root(i)] = root(j);
    }
  }
  for (std::size_t i = 0U; i < n; ++i) {
    if (root(i) != root(0U)) return Reason::RowsNotOneFan;
  }
  for (std::size_t i = 0U; i < n; ++i) {
    if (sourceAuthority.component_for_row(face_id(rows[i])) !=
        sourceAuthority.component_for_row(face_id(rows.front()))) {
      return Reason::RowsAcrossComponents;
    }
  }
  return std::nullopt;
}

// The ordinal of each output quad: regions in ascending index, then the
// template's quad order within a region. Nothing when a quad has no lineage
// or two quads share a key.
std::optional<std::vector<std::size_t>> canonical_quad_ordinals(const PureQuadMesh &mesh) {
  const std::size_t quadCount = mesh.quads.size();
  if (mesh.quadLineage.size() != quadCount) return std::nullopt;
  for (const PureQuadFaceLineage &record : mesh.quadLineage) {
    if (record.region < 0 || record.operationLocalQuad < 0) return std::nullopt;
  }
  std::vector<std::size_t> order(quadCount);
  std::iota(order.begin(), order.end(), std::size_t{0});
  const auto key = [&](const std::size_t q) {
    return std::make_pair(mesh.quadLineage[q].region, mesh.quadLineage[q].operationLocalQuad);
  };
  std::sort(order.begin(), order.end(),
            [&](const std::size_t a, const std::size_t b) { return key(a) < key(b); });
  for (std::size_t pos = 1U; pos < quadCount; ++pos) {
    if (key(order[pos - 1U]) == key(order[pos])) return std::nullopt;
  }
  std::vector<std::size_t> ordinal(quadCount);
  for (std::size_t pos = 0U; pos < quadCount; ++pos) ordinal[order[pos]] = pos;
  return ordinal;
}

// Sharp-edge bands a point's fan may span. The only place this limit is stated.
constexpr std::size_t kSharpEdgeBandsPerPointLimit = 2U;

// The bands common to the four corners of a quad, given each vertex's bands.
std::set<int> common_quad_bands(const std::vector<int> &quad,
                                const std::vector<std::set<int>> &bandsOfVertex) {
  std::set<int> common = bandsOfVertex[static_cast<std::size_t>(quad[0])];
  for (std::size_t j = 1U; j < 4U; ++j) {
    const std::set<int> &corner = bandsOfVertex[static_cast<std::size_t>(quad[j])];
    std::set<int> next;
    std::set_intersection(common.begin(), common.end(), corner.begin(), corner.end(),
                          std::inserter(next, next.begin()));
    common = std::move(next);
  }
  return common;
}

// Occurrence bindings for each output vertex whose source rows span more than
// one region or sheet (a point shared by several regions or sheets). One
// occurrence per incident quad corner. A quad's band is the one band shared by
// its four corners' vertices; the corner's band must be a band of the point's
// fan. The point's regions, sheets and charts are those of the rows in the
// corner bands.
std::optional<std::pair<AssembledMeshProvenanceFailureReason, std::size_t>>
bind_sharp_edge_occurrences(PureQuadMesh &result, const std::vector<std::vector<int>> &pointRows,
                            const Eigen::MatrixXd &sourceVertices, const Eigen::MatrixXi &sourceFaces,
                            const SourceTopologyRegions &sourceAuthority,
                            const std::set<authority::SourceEdgeTopologyKey> &sharpEdges,
                            const SourceChartTransitionGraph &graph) {
  using Reason = AssembledMeshProvenanceFailureReason;
  using Refusal = std::optional<std::pair<Reason, std::size_t>>;
  const auto refuse = [](const Reason reason, const std::size_t vertex) {
    return Refusal(std::make_pair(reason, vertex));
  };
  const auto face_id = [&](const int row) {
    return authority::SourceFaceId::from_index(row, static_cast<std::size_t>(sourceFaces.rows()))
        .value();
  };
  const std::vector<int> band =
      sharp_edge_bands(sourceFaces, static_cast<std::size_t>(sourceVertices.rows()), sharpEdges);
  const std::size_t vertexCount = result.vertices.size();
  const std::size_t quadCount = result.quads.size();

  // Each vertex's bands, and each vertex's quad corners as (quad, corner role),
  // built once. A malformed quad is refused at the first shared vertex.
  std::vector<std::set<int>> bandsOfVertex(vertexCount);
  for (std::size_t v = 0U; v < vertexCount; ++v) {
    for (const int row : pointRows[v]) bandsOfVertex[v].insert(band[static_cast<std::size_t>(row)]);
  }
  bool wellFormed = true;
  std::vector<std::vector<std::pair<std::size_t, std::size_t>>> cornersOfVertex(vertexCount);
  for (std::size_t f = 0U; f < quadCount; ++f) {
    if (result.quads[f].size() != 4U) {
      wellFormed = false;
      continue;
    }
    for (std::size_t k = 0U; k < 4U; ++k) {
      const int corner = result.quads[f][k];
      if (corner < 0 || static_cast<std::size_t>(corner) >= vertexCount) {
        wellFormed = false;
        continue;
      }
      cornersOfVertex[static_cast<std::size_t>(corner)].push_back({f, k});
    }
  }

  std::optional<std::vector<std::size_t>> ordinal;
  for (std::size_t v = 0U; v < vertexCount; ++v) {
    const std::vector<int> &rows = pointRows[v];
    // A point is shared when its rows lie in more than one (region, sheet).
    std::set<std::pair<std::size_t, std::size_t>> regionSheets;
    for (const int row : rows) {
      regionSheets.insert({sourceAuthority.region_for_row(face_id(row)).index(),
                           sourceAuthority.sheet_for_row(face_id(row)).index()});
    }
    if (regionSheets.size() < 2U) continue;
    if (bandsOfVertex[v].size() > kSharpEdgeBandsPerPointLimit) {
      return refuse(Reason::PointBandLimit, v);
    }
    if (!wellFormed) return refuse(Reason::InputMismatch, v);

    std::vector<authority::OccurrenceId> occurrences;
    std::set<int> cornerBands;
    for (const auto &[f, k] : cornersOfVertex[v]) {
      const std::set<int> quadBands = common_quad_bands(result.quads[f], bandsOfVertex);
      if (quadBands.empty()) return refuse(Reason::CornerBandConflict, v);
      if (quadBands.size() > 1U) return refuse(Reason::CornerBandUnresolved, v);
      cornerBands.insert(*quadBands.begin());
      if (!ordinal) {
        ordinal = canonical_quad_ordinals(result);
        if (!ordinal) return refuse(Reason::QuadLineageMissing, v);
      }
      const auto cell =
          authority::CellId::from_index(static_cast<std::int64_t>((*ordinal)[f]), quadCount);
      const auto occurrence = authority::OccurrenceId::from_cell_corner(
          cell.value(), static_cast<std::int64_t>(k));
      occurrences.push_back(occurrence.value());
    }
    if (occurrences.empty()) return refuse(Reason::CornerBandUnresolved, v);
    std::sort(occurrences.begin(), occurrences.end());
    occurrences.erase(std::unique(occurrences.begin(), occurrences.end()), occurrences.end());

    std::vector<authority::TopologyRegionId> regions;
    std::vector<authority::IsolationSheetId> sheets;
    std::vector<SourceProjectionChart> charts;
    for (const int row : rows) {
      if (cornerBands.count(band[static_cast<std::size_t>(row)]) == 0U) continue;
      const auto region = sourceAuthority.region_for_row(face_id(row));
      if (std::find(regions.begin(), regions.end(), region) == regions.end()) regions.push_back(region);
      const auto sheet = sourceAuthority.sheet_for_row(face_id(row));
      if (std::find(sheets.begin(), sheets.end(), sheet) == sheets.end()) sheets.push_back(sheet);
      if (const auto chart = graph.chart(row);
          chart.has_value() && std::find(charts.begin(), charts.end(), *chart) == charts.end()) {
        charts.push_back(*chart);
      }
    }
    PureQuadVertexLineage &lineage = result.vertexLineage[v];
    lineage.sourceOccurrences = std::move(occurrences);
    lineage.sourceTopologyRegions = std::move(regions);
    lineage.sourceIsolationSheets = std::move(sheets);
    lineage.sourceCharts = std::move(charts);
  }
  return std::nullopt;
}

// One HardRail record of a rail seam edge, before it is written to its owners.
struct RailRecord {
  std::array<std::size_t, 2> vertices{};
  int lowBand = -1;
  int highBand = -1;
  int lowRow = -1;
  int highRow = -1;
  authority::GridAutomorphism transport = authority::GridAutomorphism::identity();
  PureQuadEquivalenceProvenance provenance;
};

// Rail records. A rail seam edge is an output edge on a sharp source edge: it
// writes one HardRail record, owned by its two vertices, whose route is the one
// interior step across that source edge, transported by the field atlas. Every
// output edge between two sharp-edge bands must be a rail seam edge, and each
// point that a band change meets carries one selected relation path across it.
// Nothing is written on refusal.
std::optional<std::pair<AssembledMeshProvenanceFailureReason, std::size_t>>
bind_rail_seam_evidence(PureQuadMesh &result, const std::vector<std::vector<int>> &pointRows,
                        const Eigen::MatrixXi &sourceFaces, const std::size_t sourceVertexCount,
                        const std::set<authority::SourceEdgeTopologyKey> &sharpEdges,
                        const SourceChartTransitionGraph &graph,
                        const std::vector<RailSeamEdge> &railSeams,
                        const authority::FieldTransportAtlas *atlas) {
  using Reason = AssembledMeshProvenanceFailureReason;
  using Refusal = std::optional<std::pair<Reason, std::size_t>>;
  const auto refuse = [](const Reason reason, const std::size_t vertex) {
    return Refusal(std::make_pair(reason, vertex));
  };
  if (!railSeams.empty() && atlas == nullptr) {
    return refuse(Reason::RailTransportMissing, railSeams.front().seam.vertices[0]);
  }
  const auto face_id = [&](const int row) {
    return authority::SourceFaceId::from_index(row, static_cast<std::size_t>(sourceFaces.rows()))
        .value();
  };
  const std::vector<int> band = sharp_edge_bands(sourceFaces, sourceVertexCount, sharpEdges);
  const std::size_t vertexCount = result.vertices.size();
  const std::size_t quadCount = result.quads.size();

  // Each point's bands and each quad's one band, with the quads at each point
  // and each output edge's quads.
  std::vector<std::set<int>> bandsOfVertex(vertexCount);
  for (std::size_t v = 0U; v < vertexCount; ++v) {
    for (const int row : pointRows[v]) bandsOfVertex[v].insert(band[static_cast<std::size_t>(row)]);
  }
  std::vector<int> quadBand(quadCount, -1);
  std::vector<std::vector<std::size_t>> quadsAt(vertexCount);
  std::map<std::pair<std::size_t, std::size_t>, std::vector<std::size_t>> quadsOfEdge;
  for (std::size_t f = 0U; f < quadCount; ++f) {
    const std::vector<int> &quad = result.quads[f];
    if (quad.size() != 4U) return refuse(Reason::InputMismatch, 0U);
    for (const int corner : quad) {
      if (corner < 0 || static_cast<std::size_t>(corner) >= vertexCount) {
        return refuse(Reason::InputMismatch, 0U);
      }
    }
    const auto first = static_cast<std::size_t>(quad[0]);
    const std::set<int> common = common_quad_bands(quad, bandsOfVertex);
    if (common.empty()) return refuse(Reason::CornerBandConflict, first);
    if (common.size() > 1U) return refuse(Reason::CornerBandUnresolved, first);
    quadBand[f] = *common.begin();
    for (std::size_t k = 0U; k < 4U; ++k) {
      const auto a = static_cast<std::size_t>(quad[k]);
      const auto b = static_cast<std::size_t>(quad[(k + 1U) % 4U]);
      quadsAt[a].push_back(f);
      quadsOfEdge[std::make_pair(std::min(a, b), std::max(a, b))].push_back(f);
    }
  }

  std::vector<RailRecord> records;
  std::set<std::pair<std::size_t, std::size_t>> railEdges;
  if (!railSeams.empty()) {
    const std::optional<std::vector<std::size_t>> quadOrdinal = canonical_quad_ordinals(result);
    if (!quadOrdinal) return refuse(Reason::QuadLineageMissing, railSeams.front().seam.vertices[0]);
    const auto edgeFaces = surface_cell_tracing_detail::edge_faces(sourceFaces);
    const auto matching = surface_cell_tracing_detail::edge_matching_indices(edgeFaces);
    // Each arc's rail seam edges as (span ordinal, owner), which must be 0..n-1.
    std::map<authority::NetworkArcId, std::vector<std::pair<std::size_t, std::size_t>>>
        ordinalsOfArc;
    for (const RailSeamEdge &rail : railSeams) {
      const AssembledSeamEdge &seam = rail.seam;
      const std::size_t v0 = seam.vertices[0];
      const std::size_t v1 = seam.vertices[1];
      if (v0 == v1 || v0 >= vertexCount || v1 >= vertexCount) {
        return refuse(Reason::RailRecordOwnerCount, v0);
      }
      const std::size_t quadA = seam.quadSides[0].first;
      const std::size_t quadB = seam.quadSides[1].first;
      if (quadA >= quadCount || quadB >= quadCount || seam.quadSides[0].second >= 4U ||
          seam.quadSides[1].second >= 4U) {
        return refuse(Reason::InputMismatch, v0);
      }
      if (quadBand[quadA] == quadBand[quadB]) return refuse(Reason::RailBandMismatch, v0);
      for (const auto &[quad, corner] : seam.quadSides) {
        const std::vector<int> &q = result.quads[quad];
        const auto a = static_cast<std::size_t>(q[corner]);
        const auto b = static_cast<std::size_t>(q[(corner + 1U) % 4U]);
        if (std::make_pair(std::min(a, b), std::max(a, b)) !=
            std::make_pair(std::min(v0, v1), std::max(v0, v1))) {
          return refuse(Reason::InputMismatch, v0);
        }
      }

      // The sharp source edge's two rows must lie in the two bands the quads do.
      const auto incident = edgeFaces.find(rail.sourceEdge);
      if (incident == edgeFaces.end() || incident->second[0] < 0 || incident->second[1] < 0) {
        return refuse(Reason::RailRouteRefused, v0);
      }
      const int rowFirst = incident->second[0];
      const int rowSecond = incident->second[1];
      const int bandFirst = band[static_cast<std::size_t>(rowFirst)];
      const int bandSecond = band[static_cast<std::size_t>(rowSecond)];
      const int lowBand = std::min(quadBand[quadA], quadBand[quadB]);
      const int highBand = std::max(quadBand[quadA], quadBand[quadB]);
      if (bandFirst == bandSecond || std::min(bandFirst, bandSecond) != lowBand ||
          std::max(bandFirst, bandSecond) != highBand) {
        return refuse(Reason::RailBandMismatch, v0);
      }
      const int lowRow = bandFirst == lowBand ? rowFirst : rowSecond;
      const int highRow = lowRow == rowFirst ? rowSecond : rowFirst;

      // The transition across the edge, read in the raw face axes both ways.
      const auto forward =
          atlas->transition_value(rail.sourceEdge, face_id(lowRow), face_id(highRow));
      const auto reverse =
          atlas->transition_value(rail.sourceEdge, face_id(highRow), face_id(lowRow));
      if (!forward.has_value() || !reverse.has_value()) {
        return refuse(Reason::RailTransportMissing, v0);
      }
      if (reverse->transport != forward->transport.inverse()) {
        return refuse(Reason::RailTransportNotReciprocal, v0);
      }
      const authority::GridAutomorphism transport{forward->transport,
                                                  authority::LatticeTranslation{0, 0}};
      const auto matched = matching.find(rail.sourceEdge);
      if (matched == matching.end()) return refuse(Reason::RailRouteRefused, v0);
      const auto transitionId =
          authority::InteriorTransitionId::from_index(matched->second, matching.size());
      if (!transitionId) return refuse(Reason::RailRouteRefused, v0);
      const auto step = authority::TransitionStep::interior(
          rail.sourceEdge, std::optional<authority::InteriorTransitionId>{transitionId.value()},
          transport, authority::Orientation::Forward);
      if (!step) return refuse(Reason::RailRouteRefused, v0);
      const authority::CanonicalRoute route =
          authority::CanonicalRoute::from_observed_steps({step.value()});
      const auto action = route.composed_transport();
      if (!action.has_value() || action.value() != transport) {
        return refuse(Reason::RailRouteRefused, v0);
      }

      const std::size_t frontA = 4U * (*quadOrdinal)[quadA] + seam.quadSides[0].second;
      const std::size_t frontB = 4U * (*quadOrdinal)[quadB] + seam.quadSides[1].second;
      RailRecord record;
      record.vertices = {v0, v1};
      record.lowBand = lowBand;
      record.highBand = highBand;
      record.lowRow = lowRow;
      record.highRow = highRow;
      record.transport = transport;
      record.provenance.kind = PureQuadEquivalenceKind::HardRail;
      record.provenance.firstFrontEdge = static_cast<int>(std::min(frontA, frontB));
      record.provenance.secondFrontEdge = static_cast<int>(std::max(frontA, frontB));
      record.provenance.railId = rail.rail;
      record.provenance.action = action.value();
      record.provenance.route = route;
      records.push_back(std::move(record));
      ordinalsOfArc[seam.span.network_arc()].push_back({seam.spanOrdinal, v0});
      railEdges.insert(std::make_pair(std::min(v0, v1), std::max(v0, v1)));
    }
    for (auto &entry : ordinalsOfArc) {
      auto &ordinals = entry.second;
      std::sort(ordinals.begin(), ordinals.end());
      for (std::size_t i = 0U; i < ordinals.size(); ++i) {
        if (ordinals[i].first != i) return refuse(Reason::RailArcOrdinalGap, ordinals[i].second);
      }
    }
  }

  // Every output edge between two bands is a rail seam edge.
  for (const auto &[edge, quads] : quadsOfEdge) {
    if (quads.size() == 2U && quadBand[quads[0]] != quadBand[quads[1]] &&
        railEdges.count(edge) == 0U) {
      return refuse(Reason::RailRecordMissing, edge.first);
    }
  }

  // Each point that records meet selects the first record in front-edge order
  // as its path across the band change. A point of more than the limit's bands
  // is refused first.
  std::map<std::size_t, std::vector<std::size_t>> recordsAt;
  for (std::size_t i = 0U; i < records.size(); ++i) {
    recordsAt[records[i].vertices[0]].push_back(i);
    recordsAt[records[i].vertices[1]].push_back(i);
  }
  const auto order_key = [&](const std::size_t i) {
    return std::make_pair(records[i].provenance.firstFrontEdge,
                          records[i].provenance.secondFrontEdge);
  };
  for (const auto &[vertex, indices] : recordsAt) {
    std::set<int> meets;
    for (const std::size_t f : quadsAt[vertex]) meets.insert(quadBand[f]);
    if (meets.size() > kSharpEdgeBandsPerPointLimit) return refuse(Reason::PointBandLimit, vertex);
    std::size_t selected = indices.front();
    for (const std::size_t i : indices) {
      if (order_key(i) < order_key(selected)) selected = i;
    }
    const RailRecord &chosen = records[selected];
    const int lowComponent = graph.chart_component(chosen.lowRow);
    const int highComponent = graph.chart_component(chosen.highRow);
    if (lowComponent < 0 || highComponent < 0) return refuse(Reason::RailRouteRefused, vertex);
    SelectedRelationStep step;
    step.relationKind = SelectedRelationKind::HardRail;
    step.railId = chosen.provenance.railId;
    step.direction = authority::Orientation::Forward;
    step.fromChart = graph.chart(chosen.lowRow);
    step.toChart = graph.chart(chosen.highRow);
    step.fromChartComponent = graph.chart_component_identity(lowComponent);
    step.toChartComponent = graph.chart_component_identity(highComponent);
    step.appliedTransport = chosen.transport;
    SelectedRelationPathCertificate path;
    path.sourceSupport = result.vertexLineage[vertex].sourceSupport;
    path.startChart = step.fromChart;
    path.endChart = step.toChart;
    path.startChartComponent = step.fromChartComponent;
    path.endChartComponent = step.toChartComponent;
    path.orderedSteps.push_back(step);
    path.composedTransport = chosen.transport;
    if (!path.valid()) return refuse(Reason::RailRouteRefused, vertex);
    result.vertexLineage[vertex].selectedRelationPaths.push_back(std::move(path));
  }

  for (const RailRecord &record : records) {
    for (const std::size_t vertex : record.vertices) {
      result.vertexLineage[vertex].equivalences.push_back(record.provenance);
    }
  }
  return std::nullopt;
}

}  // namespace

AssembledMeshProvenanceResult assembled_mesh_source_provenance(
    const PureQuadMesh &mesh, const AssembledQuadComplex &complex,
    const Eigen::MatrixXd &sourceVertices, const Eigen::MatrixXi &sourceFaces,
    const SourceTopologyRegions &sourceAuthority,
    const std::set<authority::SourceEdgeTopologyKey> *hardFeatureEdges,
    const std::vector<RailSeamEdge> *railSeams, const authority::FieldTransportAtlas *atlas) {
  using Reason = AssembledMeshProvenanceFailureReason;
  const auto refused = [](const Reason reason,
                          const std::optional<std::size_t> vertex = std::nullopt) {
    return AssembledMeshProvenanceResult{AssembledMeshProvenanceFailure{reason, vertex}};
  };
  const std::size_t count = complex.vertices.size();
  if (sourceVertices.cols() != 3 || sourceVertices.rows() <= 0 ||
      !sourceAuthority.matches_source_faces(
          sourceFaces, static_cast<std::size_t>(sourceVertices.rows())) ||
      mesh.vertices.size() != count ||
      mesh.vertexPositions.rows() != static_cast<Eigen::Index>(count) ||
      mesh.vertexPositions.cols() != 3) {
    return refused(Reason::InputMismatch);
  }

  // Rows containing each source vertex, ascending (the binding above keeps
  // every face index inside the source vertices).
  std::vector<std::vector<int>> rowsOfVertex(static_cast<std::size_t>(sourceVertices.rows()));
  for (int row = 0; row < sourceFaces.rows(); ++row) {
    for (int corner = 0; corner < 3; ++corner) {
      rowsOfVertex[static_cast<std::size_t>(sourceFaces(row, corner))].push_back(row);
    }
  }
  const auto face_id = [&](const int row) {
    return authority::SourceFaceId::from_index(row, static_cast<std::size_t>(sourceFaces.rows()))
        .value();
  };

  PureQuadMesh result = mesh;
  std::vector<std::vector<int>> pointRows(count);
  result.vertexProvenance.assign(count, SurfacePoint{});
  result.vertexLineage.assign(count, PureQuadVertexLineage{});
  for (std::size_t v = 0U; v < count; ++v) {
    const authority::ExactSourcePoint &point = complex.vertices[v].point;
    const Eigen::Vector3d meshPosition =
        mesh.vertexPositions.row(static_cast<Eigen::Index>(v)).transpose();
    const auto exact = evaluate_exact_source_point(sourceVertices, point);
    if (mesh.vertices[v] != static_cast<int>(v) ||
        !authority::exact_source_point_is_canonical(point) || !exact ||
        *exact != meshPosition) {
      return refused(Reason::InputMismatch, v);
    }

    // The point's exact weights by source vertex, its support, and the rows
    // that contain the support.
    std::vector<std::pair<std::size_t, Rational>> weights;
    std::optional<authority::SourceSupport> support;
    std::vector<int> rows;
    if (const auto *vertex = std::get_if<authority::SourceVertexId>(&point)) {
      weights.push_back({vertex->index(), Rational::from_integer(1)});
      support = authority::SourceVertexSupport{*vertex};
      rows = rowsOfVertex[vertex->index()];
    } else if (const auto *edge = std::get_if<authority::ExactSourceEdgePoint>(&point)) {
      weights.push_back({edge->edge.first().index(), Rational::from_integer(1) - edge->parameter});
      weights.push_back({edge->edge.second().index(), edge->parameter});
      support = authority::SourceEdgeSupport{edge->edge};
      const auto &first = rowsOfVertex[edge->edge.first().index()];
      const auto &second = rowsOfVertex[edge->edge.second().index()];
      std::set_intersection(first.begin(), first.end(), second.begin(), second.end(),
                            std::back_inserter(rows));
    } else {
      const auto &face = std::get<authority::ExactSourceFacePoint>(point);
      for (std::size_t k = 0U; k < 3U; ++k) {
        weights.push_back({face.face.vertices()[k].index(), face.barycentric[k]});
      }
      support = authority::SourceFaceInteriorSupport{face.face};
      if (const auto row = sourceAuthority.row_for_topology(face.face)) {
        rows.push_back(static_cast<int>(row->index()));
      }
    }
    if (rows.empty()) return refused(Reason::MissingSourceFace, v);
    pointRows[v] = rows;
    const authority::SourceFaceId chosen = face_id(rows.front());
    if (hardFeatureEdges == nullptr) {
      for (const int row : rows) {
        const authority::SourceFaceId other = face_id(row);
        if (sourceAuthority.region_for_row(other) != sourceAuthority.region_for_row(chosen) ||
            sourceAuthority.sheet_for_row(other) != sourceAuthority.sheet_for_row(chosen)) {
          return refused(Reason::AmbiguousSourceSheet, v);
        }
      }
    } else if (const auto rowRefusal = sharp_edge_row_refusal(
                   rows, sourceFaces, static_cast<std::size_t>(sourceVertices.rows()),
                   sourceAuthority, *hardFeatureEdges)) {
      return refused(*rowRefusal, v);
    }

    SurfacePoint provenance;
    provenance.face = rows.front();
    provenance.component = static_cast<int>(sourceAuthority.component_for_row(chosen).index());
    provenance.sheet = static_cast<int>(sourceAuthority.sheet_for_row(chosen).index());
    for (int corner = 0; corner < 3; ++corner) {
      const auto cornerVertex = static_cast<std::size_t>(sourceFaces(rows.front(), corner));
      Rational weight = Rational::from_integer(0);
      for (const auto &[weightVertex, value] : weights) {
        if (weightVertex == cornerVertex) weight = value;
      }
      provenance.barycentric(corner) = round_to_nearest(exact_number(weight));
    }
    provenance.position = meshPosition;
    provenance.squaredDistance = 0.0;
    result.vertexProvenance[v] = provenance;

    PureQuadVertexLineage &lineage = result.vertexLineage[v];
    lineage.outputVertex = static_cast<int>(v);
    lineage.kind = PureQuadVertexLineageKind::SourceTriangle;
    lineage.sourcePoint = provenance;
    lineage.sourcePatch = mesh.sourcePatch;
    lineage.localVertex = static_cast<int>(v);
    lineage.sourceSupport = support;
  }
  const std::set<authority::SourceEdgeTopologyKey> &transitionHardEdges =
      hardFeatureEdges != nullptr ? *hardFeatureEdges : empty_hard_feature_edges();
  const SourceChartTransitionGraph sourceCharts(&sourceFaces, &sourceAuthority,
                                                transitionHardEdges);
  if (hardFeatureEdges != nullptr) {
    if (const auto refusal = bind_sharp_edge_occurrences(
            result, pointRows, sourceVertices, sourceFaces, sourceAuthority, *hardFeatureEdges,
            sourceCharts)) {
      return refused(refusal->first, refusal->second);
    }
    const std::vector<RailSeamEdge> noRailSeams;
    if (const auto refusal = bind_rail_seam_evidence(
            result, pointRows, sourceFaces, static_cast<std::size_t>(sourceVertices.rows()),
            *hardFeatureEdges, sourceCharts,
            railSeams != nullptr ? *railSeams : noRailSeams, atlas)) {
      return refused(refusal->first, refusal->second);
    }
  }
  std::string closureFailure;
  if (!pure_quad_detail::validate_materialized_completion_domain_ownership(
          result, sourceFaces, &sourceAuthority, hardFeatureEdges, closureFailure)) {
    return refused(Reason::UnclosedSourceAuthority);
  }
  for (std::size_t v = 0U; v < count; ++v) {
    PureQuadVertexLineage &lineage = result.vertexLineage[v];
    lineage.stitchIdentity = chain_vertex_stitch_identity(complex.vertices[v], lineage);
    if (!lineage.stitchIdentity.valid()) return refused(Reason::UncertifiedVertexIdentity, v);
    lineage.authoritativeIdentity = pure_quad_detail::canonical_authoritative_identity(
        lineage, sourceFaces, sourceAuthority, hardFeatureEdges, &sourceCharts);
    if (!lineage.authoritativeIdentity.valid()) {
      return refused(Reason::UncertifiedVertexIdentity, v);
    }
  }
  return result;
}

std::optional<int> face_lineage_region(const authority::NetworkRegionId region) noexcept {
  if (region.index() > static_cast<std::size_t>(std::numeric_limits<int>::max())) {
    return std::nullopt;
  }
  return static_cast<int>(region.index());
}

std::optional<authority::NetworkRegionId> face_lineage_network_region(
    const int region, const std::size_t regionCount) {
  const auto id = authority::NetworkRegionId::from_index(region, regionCount);
  if (!id) return std::nullopt;
  return id.value();
}

const char *assembled_mesh_quad_lineage_failure_reason_name(
    const AssembledMeshQuadLineageFailureReason reason) noexcept {
  switch (reason) {
  case AssembledMeshQuadLineageFailureReason::InputMismatch:
    return "input-mismatch";
  case AssembledMeshQuadLineageFailureReason::RegionRepeated:
    return "region-repeated";
  case AssembledMeshQuadLineageFailureReason::QuadOriginMismatch:
    return "quad-origin-mismatch";
  }
  return "unknown";
}

AssembledMeshQuadLineageResult assembled_mesh_quad_lineage(
    const PureQuadMesh &mesh, const AssembledQuadComplex &complex,
    const std::vector<RegionQuadSupport> &supports) {
  using Reason = AssembledMeshQuadLineageFailureReason;
  const auto refused = [](const Reason reason,
                          const std::optional<authority::NetworkRegionId> region = std::nullopt,
                          const std::optional<std::size_t> quad = std::nullopt) {
    return AssembledMeshQuadLineageResult{AssembledMeshQuadLineageFailure{reason, region, quad}};
  };
  std::size_t quadCount = 0U;
  for (const RegionQuadSupport &support : supports) quadCount += support.disc.quads.size();
  if (mesh.quads.size() != quadCount ||
      quadCount > static_cast<std::size_t>(std::numeric_limits<int>::max())) {
    return refused(Reason::InputMismatch);
  }
  for (const std::vector<int> &quad : mesh.quads) {
    if (quad.size() != 4U) return refused(Reason::InputMismatch);
    for (const int vertex : quad) {
      if (vertex < 0 || static_cast<std::size_t>(vertex) >= complex.vertices.size()) {
        return refused(Reason::InputMismatch);
      }
    }
  }
  std::vector<int> lineageRegions;
  lineageRegions.reserve(supports.size());
  for (const RegionQuadSupport &support : supports) {
    const auto region = face_lineage_region(support.region);
    if (!region) return refused(Reason::InputMismatch, support.region);
    if (std::find(lineageRegions.begin(), lineageRegions.end(), *region) !=
        lineageRegions.end()) {
      return refused(Reason::RegionRepeated, support.region);
    }
    lineageRegions.push_back(*region);
  }

  std::vector<PureQuadFaceLineage> records;
  records.reserve(quadCount);
  for (std::size_t r = 0U; r < supports.size(); ++r) {
    const authority::NetworkRegionId region = supports[r].region;
    const auto &local = supports[r].disc.quads;
    for (std::size_t q = 0U; q < local.size(); ++q) {
      const std::vector<int> &emitted = mesh.quads[records.size()];
      for (std::size_t c = 0U; c < 4U; ++c) {
        const auto &origins = complex.vertices[static_cast<std::size_t>(emitted[c])].origins;
        if (std::find(origins.begin(), origins.end(), AssembledVertexOrigin{region, local[q][c]}) ==
            origins.end()) {
          return refused(Reason::QuadOriginMismatch, region, q);
        }
      }
      PureQuadFaceLineage lineage;
      lineage.outputQuad = static_cast<int>(records.size());
      lineage.sourcePatch = 0;
      lineage.operation = PureQuadCompletionBackend::CertifiedRegionAssembly;
      lineage.operationLocalQuad = static_cast<int>(q);
      lineage.region = lineageRegions[r];
      records.push_back(lineage);
    }
  }
  PureQuadMesh result = mesh;
  result.sourcePatch = 0;
  result.backend = PureQuadCompletionBackend::CertifiedRegionAssembly;
  result.quadLineage = std::move(records);
  return result;
}

const char *assembled_mesh_face_cycle_hash_failure_reason_name(
    const AssembledMeshFaceCycleHashFailureReason reason) noexcept {
  switch (reason) {
  case AssembledMeshFaceCycleHashFailureReason::InputMismatch:
    return "input-mismatch";
  case AssembledMeshFaceCycleHashFailureReason::UncertifiedCornerIdentity:
    return "uncertified-corner-identity";
  }
  return "unknown";
}

AssembledMeshFaceCycleHashResult assembled_mesh_face_cycle_hashes(const PureQuadMesh &mesh) {
  using Reason = AssembledMeshFaceCycleHashFailureReason;
  const auto refused = [](const Reason reason, const std::optional<std::size_t> quad = {},
                          const std::optional<std::size_t> vertex = {}) {
    return AssembledMeshFaceCycleHashResult{
        AssembledMeshFaceCycleHashFailure{reason, quad, vertex}};
  };
  if (mesh.quadLineage.size() != mesh.quads.size()) return refused(Reason::InputMismatch);
  PureQuadMesh result = mesh;
  for (std::size_t o = 0U; o < mesh.quads.size(); ++o) {
    const std::vector<int> &corners = mesh.quads[o];
    if (corners.size() != 4U || mesh.quadLineage[o].outputQuad != static_cast<int>(o)) {
      return refused(Reason::InputMismatch, o);
    }
    std::array<PureQuadStitchIdentity, 4> stitchCycle;
    std::array<PureQuadStitchIdentity, 4> authoritativeCycle;
    for (std::size_t c = 0U; c < 4U; ++c) {
      const int vertex = corners[c];
      if (vertex < 0 || static_cast<std::size_t>(vertex) >= mesh.vertexLineage.size()) {
        return refused(Reason::InputMismatch, o);
      }
      const PureQuadVertexLineage &lineage = mesh.vertexLineage[static_cast<std::size_t>(vertex)];
      if (lineage.outputVertex != vertex) return refused(Reason::InputMismatch, o);
      if (!lineage.stitchIdentity.valid() || !lineage.authoritativeIdentity.valid()) {
        return refused(Reason::UncertifiedCornerIdentity, o, static_cast<std::size_t>(vertex));
      }
      stitchCycle[c] = lineage.stitchIdentity;
      authoritativeCycle[c] = lineage.authoritativeIdentity;
    }
    PureQuadFaceLineage &record = result.quadLineage[o];
    record.canonicalStitchCycleHash = pure_quad_detail::canonical_stitch_cycle_hash(stitchCycle);
    record.canonicalAuthoritativeCycleHash =
        pure_quad_detail::canonical_stitch_cycle_hash(authoritativeCycle);
  }
  return result;
}

} // namespace directional::geometry
