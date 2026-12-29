#include <directional/geometry/AssembledQuadMeshGeometry.h>

#include <directional/authority/CanonicalRoute.h>
#include <directional/geometry/SurfaceCellTracing.h>

#include "RegionTrialSwitches.h"

#include <algorithm>
#include <iostream>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <iterator>
#include <limits>
#include <map>
#include <numeric>
#include <iomanip>
#include <sstream>
#include <set>
#include <string>
#include <tuple>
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
  case AssembledMeshProvenanceFailureReason::CornerBandUnresolved:
    return "corner-band-unresolved";
  case AssembledMeshProvenanceFailureReason::CornerBandConflict:
    return "corner-band-conflict";
  case AssembledMeshProvenanceFailureReason::CornerBandNotInFan:
    return "corner-band-not-in-fan";
  case AssembledMeshProvenanceFailureReason::QuadLineageMissing:
    return "quad-lineage-missing";
  case AssembledMeshProvenanceFailureReason::RailTransportMissing:
    return "rail-transport-missing";
  case AssembledMeshProvenanceFailureReason::RailTransportInvalid:
    return "rail-transport-invalid";
  case AssembledMeshProvenanceFailureReason::RailSingularEndpoint:
    return "rail-singular-endpoint";
  case AssembledMeshProvenanceFailureReason::RailSeamBandMismatch:
    return "rail-seam-band-mismatch";
  case AssembledMeshProvenanceFailureReason::RailEdgeWithoutRecord:
    return "rail-edge-without-record";
  case AssembledMeshProvenanceFailureReason::RailArcOrdinalGap:
    return "rail-arc-ordinal-gap";
  case AssembledMeshProvenanceFailureReason::RailVertexBandCount:
    return "rail-vertex-band-count";
  case AssembledMeshProvenanceFailureReason::RailVertexComponentMismatch:
    return "rail-vertex-component-mismatch";
  case AssembledMeshProvenanceFailureReason::RailRouteRefused:
    return "rail-route-refused";
  case AssembledMeshProvenanceFailureReason::RailBandsNotConnected:
    return "rail-bands-not-connected";
  case AssembledMeshProvenanceFailureReason::RailCycleHolonomyMismatch:
    return "rail-cycle-holonomy-mismatch";
  case AssembledMeshProvenanceFailureReason::RailRecordOwnerCount:
    return "rail-record-owner-count";
  }
  return "unknown";
}

namespace {
// Trial rule (scratch, active only when a hard-edge set is passed): the rows
// of one point may differ in region or sheet only across a hard edge. Two
// rows are adjacent when they share exactly two source vertices, i.e. a
// source edge. Adjacent rows across a non-hard edge must agree, and all rows
// must form one connected fan in one component.
bool rows_differ_only_across_hard_edges(
    const std::vector<int> &rows, const Eigen::MatrixXi &sourceFaces,
    const std::size_t sourceVertexCount, const SourceTopologyRegions &sourceAuthority,
    const std::set<authority::SourceEdgeTopologyKey> &hardFeatureEdges) {
  const auto face_id = [&](const int row) {
    return authority::SourceFaceId::from_index(row, static_cast<std::size_t>(sourceFaces.rows()))
        .value();
  };
  // Rows that all agree in region and sheet are accepted as before, whatever their fan.
  bool allAgree = true;
  for (const int row : rows) {
    if (sourceAuthority.region_for_row(face_id(row)) !=
            sourceAuthority.region_for_row(face_id(rows.front())) ||
        sourceAuthority.sheet_for_row(face_id(row)) !=
            sourceAuthority.sheet_for_row(face_id(rows.front()))) {
      allAgree = false;
    }
  }
  if (allAgree) return true;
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
          if (sourceFaces(rows[i], a) == sourceFaces(rows[j], b)) {
            shared.insert(sourceFaces(rows[i], a));
          }
        }
      }
      if (shared.size() != 2U) continue;
      const auto first = authority::SourceVertexId::from_index(
          static_cast<std::int64_t>(*shared.begin()), sourceVertexCount);
      const auto second = authority::SourceVertexId::from_index(
          static_cast<std::int64_t>(*std::next(shared.begin())), sourceVertexCount);
      if (!first || !second) return false;
      const auto edge = authority::SourceEdgeTopologyKey::make(first.value(), second.value());
      if (!edge) return false;
      const authority::SourceFaceId fi = face_id(rows[i]);
      const authority::SourceFaceId fj = face_id(rows[j]);
      const bool differs = sourceAuthority.region_for_row(fi) != sourceAuthority.region_for_row(fj) ||
                           sourceAuthority.sheet_for_row(fi) != sourceAuthority.sheet_for_row(fj);
      if (differs && hardFeatureEdges.count(edge.value()) == 0U) return false;
      parent[root(i)] = root(j);
    }
  }
  for (std::size_t i = 0U; i < n; ++i) {
    if (root(i) != root(0U)) return false;
    if (sourceAuthority.component_for_row(face_id(rows[i])) !=
        sourceAuthority.component_for_row(face_id(rows[0U]))) {
      return false;
    }
  }
  return true;
}

// Trial (scratch): the hard-edge bands of the source faces. Faces are joined across every source edge
// that is not hard, so each band is one component between rails (DESIGN: hard rails are barriers).
std::vector<int> hard_bands(const Eigen::MatrixXi &faces, const std::size_t vertexCount,
                            const std::set<authority::SourceEdgeTopologyKey> &hardFeatureEdges) {
  std::vector<int> parent(static_cast<std::size_t>(faces.rows()));
  std::iota(parent.begin(), parent.end(), 0);
  const auto root = [&](int i) {
    while (parent[static_cast<std::size_t>(i)] != i) {
      parent[static_cast<std::size_t>(i)] = parent[static_cast<std::size_t>(parent[static_cast<std::size_t>(i)])];
      i = parent[static_cast<std::size_t>(i)];
    }
    return i;
  };
  std::map<authority::SourceEdgeTopologyKey, std::vector<int>> incident;
  for (int f = 0; f < faces.rows(); ++f) {
    for (int k = 0; k < 3; ++k) {
      const auto a = authority::SourceVertexId::from_index(faces(f, k), vertexCount).value();
      const auto b = authority::SourceVertexId::from_index(faces(f, (k + 1) % 3), vertexCount).value();
      incident[authority::SourceEdgeTopologyKey::make(a, b).value()].push_back(f);
    }
  }
  for (const auto &[key, list] : incident) {
    if (hardFeatureEdges.count(key) != 0U) continue;
    for (std::size_t i = 1U; i < list.size(); ++i) {
      parent[static_cast<std::size_t>(root(list[i]))] = root(list[0]);
    }
  }
  std::vector<int> band(static_cast<std::size_t>(faces.rows()));
  for (int f = 0; f < faces.rows(); ++f) band[static_cast<std::size_t>(f)] = root(f);
  return band;
}

// Trial (scratch): the canonical ordinal of each output quad: regions in ascending index, then the
// template's quad order within a region. Dense over 0 .. quadCount - 1 when the keys are unique.
std::optional<std::vector<std::size_t>> canonical_quad_ordinals(const PureQuadMesh &mesh) {
  const std::size_t quadCount = mesh.quads.size();
  if (mesh.quadLineage.size() != quadCount) return std::nullopt;
  std::vector<std::size_t> order(quadCount);
  std::iota(order.begin(), order.end(), std::size_t{0});
  for (const PureQuadFaceLineage &record : mesh.quadLineage) {
    if (record.region < 0 || record.operationLocalQuad < 0) return std::nullopt;
  }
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

// Trial (scratch): occurrence bindings for each output vertex whose source rows span more than one
// region (a rail class). One occurrence per incident quad corner. A corner's source band is the band
// of its neighbouring corners (the one that lies in a single band), and must be a band of the
// vertex's fan. Regions, sheets and charts are the union over the corners' bands within the fan.
// The representative row is never used.
std::optional<std::pair<AssembledMeshProvenanceFailureReason, std::size_t>>
bind_rail_class_occurrences(PureQuadMesh &result, const std::vector<std::vector<int>> &pointRows,
                            const Eigen::MatrixXd &sourceVertices, const Eigen::MatrixXi &sourceFaces,
                            const SourceTopologyRegions &sourceAuthority,
                            const std::set<authority::SourceEdgeTopologyKey> &hardFeatureEdges,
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
      hard_bands(sourceFaces, static_cast<std::size_t>(sourceVertices.rows()), hardFeatureEdges);
  const std::size_t quadCount = result.quads.size();
  std::optional<std::vector<std::size_t>> ordinal;
  for (std::size_t v = 0U; v < result.vertices.size(); ++v) {
    const std::vector<int> &rows = pointRows[v];
    if (rows.empty()) continue;
    std::set<std::size_t> regionIndices;
    for (const int row : rows) {
      regionIndices.insert(sourceAuthority.region_for_row(face_id(row)).index());
    }
    if (regionIndices.size() < 2U) continue;
    std::set<int> fanBands;
    for (const int row : rows) fanBands.insert(band[static_cast<std::size_t>(row)]);

    // A quad's band is the one band shared by all four of its corners' rows.
    // A corner of a rail vertex lies in two bands, so a corner's own neighbours
    // may not determine its band; the quad's four corners do.
    const auto vertex_bands = [&](const int vertex) {
      std::set<int> bandsOfVertex;
      for (const int row : pointRows[static_cast<std::size_t>(vertex)]) {
        bandsOfVertex.insert(band[static_cast<std::size_t>(row)]);
      }
      return bandsOfVertex;
    };
    std::vector<authority::OccurrenceId> occurrences;
    std::set<int> cornerBands;
    for (std::size_t f = 0U; f < quadCount; ++f) {
      if (result.quads[f].size() != 4U) return refuse(Reason::InputMismatch, v);
      for (std::size_t k = 0U; k < 4U; ++k) {
        if (result.quads[f][k] != static_cast<int>(v)) continue;
        std::set<int> quadBands = vertex_bands(result.quads[f][0]);
        for (std::size_t j = 1U; j < 4U; ++j) {
          const std::set<int> cornerSet = vertex_bands(result.quads[f][j]);
          std::set<int> common;
          std::set_intersection(quadBands.begin(), quadBands.end(), cornerSet.begin(),
                                cornerSet.end(), std::inserter(common, common.begin()));
          quadBands = std::move(common);
        }
        if (quadBands.empty()) return refuse(Reason::CornerBandConflict, v);
        if (quadBands.size() > 1U) return refuse(Reason::CornerBandUnresolved, v);
        const int cornerBand = *quadBands.begin();
        if (fanBands.count(cornerBand) == 0U) return refuse(Reason::CornerBandNotInFan, v);
        cornerBands.insert(cornerBand);
        if (!ordinal) {
          ordinal = canonical_quad_ordinals(result);
          if (!ordinal) return refuse(Reason::QuadLineageMissing, v);
        }
        const auto cell = authority::CellId::from_index(
            static_cast<std::int64_t>((*ordinal)[f]), quadCount);
        const auto occurrence = authority::OccurrenceId::from_cell_corner(cell.value(),
                                                                          static_cast<std::int64_t>(k));
        occurrences.push_back(occurrence.value());
      }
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
      if (const auto chart = graph.chart(row); chart.has_value() &&
          std::find(charts.begin(), charts.end(), *chart) == charts.end()) {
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
// Trial (rail evidence). One HardRail record per rail seam edge, owned by its two
// vertices, with the source edge's single Interior step; one selected relation
// path per rail vertex, on the record with the smallest (first, second) key.
// Transports come from the field transport atlas, read from the lower band's
// face to the higher band's face. Refusals are typed and checked before anything
// is written to a vertex.
struct RailEvidence {
  std::array<std::size_t, 2> vertices{};
  PureQuadEquivalenceProvenance provenance;
  int lowBand = 0;
  int highBand = 0;
  int lowRow = 0;
  int highRow = 0;
  authority::GridAutomorphism transport;
  std::size_t arcOrdinal = 0U;
  // SCRATCH TRIAL: the source edge the rail lies on (its ends give the source vertex of the rail vertex).
  std::optional<authority::SourceEdgeTopologyKey> sourceEdge;
};

// SCRATCH TRIAL (source fan census): the holonomy of the atlas's RAW-axis transitions (transition_value, stored for
// every interior edge, sharp ones included) around one source vertex. The faces are walked in their orientation: from
// the face holding the directed edge v->p to the face holding v->q, across the edge {v,q}. The sum is taken in the
// walk direction, so every vertex has the same rotational sense.
struct TrialFanSum {
  int sum = 0;
  std::size_t faces = 0U;
  bool closed = false;
  bool allPresent = true;
};

TrialFanSum trial_source_fan_sum(const authority::FieldTransportAtlas &atlas, const Eigen::MatrixXi &sourceFaces,
                                 const std::size_t vertexCount, const std::size_t sv, const bool print) {
  TrialFanSum out;
  std::map<std::pair<std::size_t, std::size_t>, std::size_t> rowOfDirected;
  std::optional<std::size_t> anyRow;
  std::size_t p0 = 0U;
  for (int r = 0; r < sourceFaces.rows(); ++r) {
    const std::array<std::size_t, 3> f{static_cast<std::size_t>(sourceFaces(r, 0)),
                                       static_cast<std::size_t>(sourceFaces(r, 1)),
                                       static_cast<std::size_t>(sourceFaces(r, 2))};
    for (std::size_t k = 0U; k < 3U; ++k) {
      rowOfDirected[{f[k], f[(k + 1U) % 3U]}] = static_cast<std::size_t>(r);
      if (f[k] == sv && !anyRow) {
        anyRow = static_cast<std::size_t>(r);
        p0 = f[(k + 1U) % 3U];
      }
    }
  }
  if (!anyRow) return out;
  std::size_t p = p0;
  std::size_t steps = 0U;
  do {
    const auto cur = rowOfDirected.find({sv, p});
    if (cur == rowOfDirected.end()) {
      out.allPresent = false;
      return out;
    }
    const std::size_t curRow = cur->second;
    const std::array<std::size_t, 3> f{static_cast<std::size_t>(sourceFaces(static_cast<int>(curRow), 0)),
                                       static_cast<std::size_t>(sourceFaces(static_cast<int>(curRow), 1)),
                                       static_cast<std::size_t>(sourceFaces(static_cast<int>(curRow), 2))};
    std::size_t q = f[0];
    for (const std::size_t v : f) {
      if (v != sv && v != p) q = v;
    }
    const auto nxt = rowOfDirected.find({sv, q});
    if (nxt == rowOfDirected.end()) {
      out.allPresent = false;
      return out;
    }
    const auto edge = authority::SourceEdgeTopologyKey::from_indices(
        static_cast<std::int64_t>(sv), static_cast<std::int64_t>(q), vertexCount);
    if (!edge) {
      out.allPresent = false;
      return out;
    }
    const auto fromFace = authority::SourceFaceId::from_index(
        static_cast<std::int64_t>(curRow), static_cast<std::size_t>(sourceFaces.rows()));
    const auto toFace = authority::SourceFaceId::from_index(
        static_cast<std::int64_t>(nxt->second), static_cast<std::size_t>(sourceFaces.rows()));
    const auto value = (fromFace && toFace) ? atlas.transition_value(edge.value(), fromFace.value(), toFace.value())
                                            : std::nullopt;
    std::string text = "none";
    if (value) {
      out.sum += static_cast<int>(value->transport.value());
      text = std::to_string(static_cast<int>(value->transport.value()));
    } else {
      out.allPresent = false;
    }
    if (print) {
      std::cerr << "CLAUDE_TRIAL_SOURCE_FAN step=" << steps << " face=" << f[0] << "," << f[1] << "," << f[2]
                << " row=" << curRow << " next=" << nxt->second << " edge=" << sv << "-" << q
                << " raw_transition=" << text << "\n";
    }
    ++out.faces;
    ++steps;
    p = q;
  } while (p != p0 && steps <= static_cast<std::size_t>(sourceFaces.rows()));
  out.closed = p == p0;
  out.sum = ((out.sum % 4) + 4) % 4;
  return out;
}

// SCRATCH TRIAL (CLAUDE_TRIAL_SOURCE_FAN_ALL): every source vertex's raw-axis fan sum against (4 - index) mod 4.
void trial_fan_census(const authority::FieldTransportAtlas &atlas, const Eigen::MatrixXi &sourceFaces,
                      const std::size_t vertexCount) {
  std::size_t agreePlus = 0U;
  std::size_t agreeMinus = 0U;
  std::size_t total = 0U;
  for (std::size_t sv = 0U; sv < vertexCount; ++sv) {
    int index = 0;
    for (const authority::FieldSingularityFact &singularity : atlas.singularities()) {
      if (singularity.sourceVertex.index() == sv) index = singularity.indexNumerator;
    }
    const int expected = ((4 - index) % 4 + 4) % 4;
    const int negated = (4 - expected) % 4;
    const TrialFanSum fan = trial_source_fan_sum(atlas, sourceFaces, vertexCount, sv, false);
    ++total;
    if (fan.closed && fan.allPresent && fan.sum == expected) ++agreePlus;
    if (fan.closed && fan.allPresent && fan.sum == negated) ++agreeMinus;
    std::cerr << "CLAUDE_TRIAL_FAN_CENSUS sv=" << sv << " index=" << index << " expected=" << expected
              << " sum=" << fan.sum << " faces=" << fan.faces << " closed=" << (fan.closed ? 1 : 0)
              << " allPresent=" << (fan.allPresent ? 1 : 0) << "\n";
  }
  std::cerr << "CLAUDE_TRIAL_FAN_CENSUS_SUMMARY vertices=" << total << " sameSignAsExpected=" << agreePlus
            << " oppositeSign=" << agreeMinus << "\n";
}

std::optional<std::pair<AssembledMeshProvenanceFailureReason, std::size_t>>
bind_rail_seam_evidence(PureQuadMesh &result, const std::vector<std::vector<int>> &pointRows,
                        const Eigen::MatrixXi &sourceFaces, const std::size_t sourceVertexCount,
                        const std::set<authority::SourceEdgeTopologyKey> &hardFeatureEdges,
                        const SourceChartTransitionGraph &graph,
                        const std::vector<RailSeamEdge> &railSeams,
                        const authority::FieldTransportAtlas *atlas) {
  using Reason = AssembledMeshProvenanceFailureReason;
  // SCRATCH TRIAL: band spanning tree at rail vertices (CLAUDE_TRIAL_RAIL_TREE).
  if (atlas != nullptr && std::getenv("CLAUDE_TRIAL_SOURCE_FAN_ALL") != nullptr) {
    trial_fan_census(*atlas, sourceFaces, sourceVertexCount);
  }
  const bool railTree = std::getenv("CLAUDE_TRIAL_RAIL_TREE") != nullptr;
  using Refusal = std::optional<std::pair<Reason, std::size_t>>;
  const auto refuse = [](const Reason reason, const std::size_t vertex) {
    return Refusal(std::make_pair(reason, vertex));
  };
  if (railSeams.empty()) return std::nullopt;
  if (atlas == nullptr) return refuse(Reason::RailTransportMissing, 0U);
  const std::vector<int> rowBand =
      hard_bands(sourceFaces, sourceVertexCount, hardFeatureEdges);
  const auto face_id = [&](const int row) {
    return authority::SourceFaceId::from_index(row, static_cast<std::size_t>(sourceFaces.rows()))
        .value();
  };
  const auto vertex_bands = [&](const std::size_t vertex) {
    std::set<int> bands;
    for (const int row : pointRows[vertex]) bands.insert(rowBand[static_cast<std::size_t>(row)]);
    return bands;
  };
  const std::optional<std::vector<std::size_t>> quadOrdinal = canonical_quad_ordinals(result);
  if (!quadOrdinal) return refuse(Reason::QuadLineageMissing, 0U);

  // Each quad's band: the one band shared by its four corners.
  std::vector<int> quadBand(result.quads.size(), -1);
  std::map<std::size_t, std::vector<std::size_t>> quadsAtVertex;
  for (std::size_t f = 0U; f < result.quads.size(); ++f) {
    if (result.quads[f].size() != 4U) return refuse(Reason::InputMismatch, f);
    std::set<int> common = vertex_bands(static_cast<std::size_t>(result.quads[f][0]));
    for (std::size_t j = 1U; j < 4U; ++j) {
      const std::set<int> corner = vertex_bands(static_cast<std::size_t>(result.quads[f][j]));
      std::set<int> next;
      std::set_intersection(common.begin(), common.end(), corner.begin(), corner.end(),
                            std::inserter(next, next.begin()));
      common = std::move(next);
    }
    if (common.empty()) return refuse(Reason::CornerBandConflict, f);
    if (common.size() > 1U) return refuse(Reason::CornerBandUnresolved, f);
    quadBand[f] = *common.begin();
    for (const int corner : result.quads[f]) {
      quadsAtVertex[static_cast<std::size_t>(corner)].push_back(f);
    }
  }

  const auto edgeFaces = surface_cell_tracing_detail::edge_faces(sourceFaces);
  const auto matching = surface_cell_tracing_detail::edge_matching_indices(edgeFaces);
  std::vector<RailEvidence> evidence;
  evidence.reserve(railSeams.size());
  std::map<authority::NetworkArcId, std::vector<std::size_t>> ordinalsOfArc;
  std::set<std::pair<std::size_t, std::size_t>> railEdges;
  for (const RailSeamEdge &rail : railSeams) {
    const AssembledSeamEdge &seam = rail.seam;
    const std::size_t v0 = seam.vertices[0];
    const std::size_t v1 = seam.vertices[1];
    if (v0 == v1) return refuse(Reason::RailRecordOwnerCount, v0);
    const std::size_t quadA = seam.quadSides[0].first;
    const std::size_t quadB = seam.quadSides[1].first;
    if (quadA >= result.quads.size() || quadB >= result.quads.size() || quadBand[quadA] == quadBand[quadB]) {
      return refuse(Reason::RailSeamBandMismatch, v0);
    }
    const auto incident = edgeFaces.find(rail.sourceEdge);
    if (incident == edgeFaces.end() || incident->second[0] < 0 || incident->second[1] < 0) {
      return refuse(Reason::RailRouteRefused, v0);
    }
    const int rowFirst = incident->second[0];
    const int rowSecond = incident->second[1];
    const int lowBand = std::min(quadBand[quadA], quadBand[quadB]);
    const int highBand = std::max(quadBand[quadA], quadBand[quadB]);
    if (std::min(rowBand[static_cast<std::size_t>(rowFirst)], rowBand[static_cast<std::size_t>(rowSecond)]) != lowBand ||
        std::max(rowBand[static_cast<std::size_t>(rowFirst)], rowBand[static_cast<std::size_t>(rowSecond)]) != highBand ||
        rowBand[static_cast<std::size_t>(rowFirst)] == rowBand[static_cast<std::size_t>(rowSecond)]) {
      return refuse(Reason::RailSeamBandMismatch, v0);
    }
    const int lowRow = rowBand[static_cast<std::size_t>(rowFirst)] == lowBand ? rowFirst : rowSecond;
    const int highRow = lowRow == rowFirst ? rowSecond : rowFirst;
    if (!railTree) {
    for (const authority::FieldSingularityFact &singularity : atlas->singularities()) {
      if (singularity.indexNumerator != 0 &&
          (singularity.sourceVertex == rail.sourceEdge.first() ||
           singularity.sourceVertex == rail.sourceEdge.second())) {
        return refuse(Reason::RailSingularEndpoint, v0);
      }
    }
    }
    const auto forward = atlas->transition_value(rail.sourceEdge, face_id(lowRow), face_id(highRow));
    const auto reverse = atlas->transition_value(rail.sourceEdge, face_id(highRow), face_id(lowRow));
    if (!forward.has_value() || !reverse.has_value() ||
        reverse->transport != forward->transport.inverse()) {
      return refuse(Reason::RailTransportInvalid, v0);
    }
    const authority::GridAutomorphism transport{forward->transport, authority::LatticeTranslation{0, 0}};
    const auto transitionId = authority::InteriorTransitionId::from_index(
        matching.at(rail.sourceEdge), matching.size());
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
    RailEvidence entry;
    entry.vertices = {v0, v1};
    entry.provenance.kind = PureQuadEquivalenceKind::HardRail;
    entry.provenance.firstFrontEdge = static_cast<int>(std::min(frontA, frontB));
    entry.provenance.secondFrontEdge = static_cast<int>(std::max(frontA, frontB));
    entry.provenance.railId = rail.rail;
    entry.provenance.action = action.value();
    entry.provenance.route = route;
    entry.lowBand = lowBand;
    entry.highBand = highBand;
    entry.lowRow = lowRow;
    entry.highRow = highRow;
    entry.transport = transport;
    entry.arcOrdinal = seam.spanOrdinal;
    entry.sourceEdge = rail.sourceEdge;
    ordinalsOfArc[seam.span.network_arc()].push_back(seam.spanOrdinal);
    railEdges.insert({std::min(v0, v1), std::max(v0, v1)});
    evidence.push_back(std::move(entry));
  }

  // Every edge between two bands is a rail seam edge, and every arc's
  // ordinals are exactly 0..n-1, each once.
  std::map<std::pair<std::size_t, std::size_t>, std::vector<std::size_t>> quadsOfEdge;
  for (std::size_t f = 0U; f < result.quads.size(); ++f) {
    for (std::size_t c = 0U; c < 4U; ++c) {
      const auto a = static_cast<std::size_t>(result.quads[f][c]);
      const auto b = static_cast<std::size_t>(result.quads[f][(c + 1U) % 4U]);
      quadsOfEdge[std::minmax(a, b)].push_back(f);
    }
  }
  for (const auto &[edge, quads] : quadsOfEdge) {
    if (quads.size() == 2U && quadBand[quads[0]] != quadBand[quads[1]] &&
        railEdges.count(edge) == 0U) {
      return refuse(Reason::RailEdgeWithoutRecord, edge.first);
    }
  }
  for (auto &[arc, ordinals] : ordinalsOfArc) {
    (void)arc;
    std::sort(ordinals.begin(), ordinals.end());
    for (std::size_t i = 0U; i < ordinals.size(); ++i) {
      if (ordinals[i] != i) return refuse(Reason::RailArcOrdinalGap, 0U);
    }
  }

  // Records go to both owners. Each vertex's band count, component pair and
  // selected path are checked before any record is written.
  std::map<std::size_t, std::vector<std::size_t>> evidenceAt;
  for (std::size_t i = 0U; i < evidence.size(); ++i) {
    evidenceAt[evidence[i].vertices[0]].push_back(i);
    evidenceAt[evidence[i].vertices[1]].push_back(i);
  }
  std::map<std::size_t, std::vector<SelectedRelationPathCertificate>> paths;
  std::size_t transportDifferences = 0U;
  for (const auto &[vertex, indices] : evidenceAt) {
    std::set<int> meets;
    for (const std::size_t f : quadsAtVertex[vertex]) meets.insert(quadBand[f]);
    if (!railTree && meets.size() > 2U) return refuse(Reason::RailVertexBandCount, vertex);
    const auto chartOf = [&](const int row) -> std::optional<SourceProjectionChart> {
      return graph.chart(row);
    };
    const auto identityOf = [&](const int row)
        -> std::optional<SourceChartComponentIdentity> {
      const auto chart = chartOf(row);
      if (!chart.has_value()) return std::nullopt;
      const int component = graph.chart_component(chart.value());
      if (component < 0) return std::nullopt;
      return graph.chart_component_identity(component);
    };
    // The rails in front-edge order (the existing selection order). The first rail
    // of the order joins two bands; a rail whose bands are already joined closes a cycle.
    std::vector<std::size_t> order = indices;
    std::stable_sort(order.begin(), order.end(), [&](const std::size_t x, const std::size_t y) {
      return std::tie(evidence[x].provenance.firstFrontEdge, evidence[x].provenance.secondFrontEdge) <
             std::tie(evidence[y].provenance.firstFrontEdge, evidence[y].provenance.secondFrontEdge);
    });
    const RailEvidence &first = evidence[order.front()];
    std::map<int, int> parentBand;
    for (const int band : meets) parentBand[band] = band;
    const auto findBand = [&](int band) {
      while (parentBand[band] != band) band = parentBand[band];
      return band;
    };
    std::map<int, SourceChartComponentIdentity> bandIdentity;
    std::vector<std::size_t> treeRails;
    std::vector<std::size_t> skippedRails;
    for (const std::size_t i : order) {
      const RailEvidence &rail = evidence[i];
      if (!railTree && (rail.lowBand != first.lowBand || rail.highBand != first.highBand)) {
        return refuse(Reason::RailVertexBandCount, vertex);
      }
      const auto low = identityOf(rail.lowRow);
      const auto high = identityOf(rail.highRow);
      if (!low.has_value() || !high.has_value()) return refuse(Reason::RailRouteRefused, vertex);
      const std::pair<int, SourceChartComponentIdentity> ends[2] = {
          {rail.lowBand, low.value()}, {rail.highBand, high.value()}};
      for (const auto &[band, identity] : ends) {
        const auto known = bandIdentity.find(band);
        if (known == bandIdentity.end()) {
          bandIdentity.emplace(band, identity);
        } else if (!(known->second == identity)) {
          return refuse(Reason::RailVertexComponentMismatch, vertex);
        }
      }
      const int joinedLow = findBand(rail.lowBand);
      const int joinedHigh = findBand(rail.highBand);
      if (joinedLow != joinedHigh) {
        parentBand[joinedLow] = joinedHigh;
        treeRails.push_back(i);
      } else {
        skippedRails.push_back(i);
      }
    }
    const int root = *meets.begin();
    for (const int band : meets) {
      if (findBand(band) != findBand(root)) return refuse(Reason::RailBandsNotConnected, vertex);
    }

    // Each band's transport from the root band along the tree, and the steps that carry it there.
    struct BandReach {
      std::vector<SelectedRelationStep> steps;
      authority::GridAutomorphism composed = authority::GridAutomorphism::identity();
    };
    std::map<int, BandReach> reach;
    reach[root] = BandReach{};
    std::vector<bool> used(treeRails.size(), false);
    for (bool progressed = true; progressed;) {
      progressed = false;
      for (std::size_t t = 0U; t < treeRails.size(); ++t) {
        if (used[t]) continue;
        const RailEvidence &rail = evidence[treeRails[t]];
        const bool fromLow = reach.count(rail.lowBand) != 0U;
        const bool fromHigh = reach.count(rail.highBand) != 0U;
        if (fromLow == fromHigh) continue;
        const bool forward = fromLow;
        const BandReach parent = reach.at(forward ? rail.lowBand : rail.highBand);
        const int child = forward ? rail.highBand : rail.lowBand;
        const auto inverse = rail.transport.checked_inverse();
        if (!forward && !inverse.has_value()) return refuse(Reason::RailTransportInvalid, vertex);
        const int fromRow = forward ? rail.lowRow : rail.highRow;
        const int toRow = forward ? rail.highRow : rail.lowRow;
        const auto fromComponent = identityOf(fromRow);
        const auto toComponent = identityOf(toRow);
        const auto fromChart = chartOf(fromRow);
        const auto toChart = chartOf(toRow);
        if (!fromComponent || !toComponent || !fromChart || !toChart) {
          return refuse(Reason::RailRouteRefused, vertex);
        }
        SelectedRelationStep step;
        step.relationKind = SelectedRelationKind::HardRail;
        step.railId = rail.provenance.railId;
        step.direction = forward ? authority::Orientation::Forward : authority::Orientation::Reverse;
        step.fromChart = fromChart;
        step.toChart = toChart;
        step.fromChartComponent = fromComponent.value();
        step.toChartComponent = toComponent.value();
        step.appliedTransport = forward ? rail.transport : inverse.value();
        const auto composed = authority::checked_compose(step.appliedTransport, parent.composed);
        if (!composed.has_value()) return refuse(Reason::RailRouteRefused, vertex);
        BandReach next{parent.steps, composed.value()};
        next.steps.push_back(step);
        reach[child] = std::move(next);
        used[t] = true;
        progressed = true;
      }
    }
    for (const int band : meets) {
      if (reach.count(band) == 0U) return refuse(Reason::RailBandsNotConnected, vertex);
    }

    // Each skipped rail closes a cycle through the tree. Around a regular vertex the
    // loop must be the identity; around a singularity its rotation must be the one its index gives.
    // The source vertex of this rail vertex is the end shared by all its rails' source edges.
    std::optional<authority::SourceVertexId> sourceVertex;
    // All rails on one source edge: the rail vertex is an interior point of that edge, not a source vertex.
    const bool onOneEdge = !indices.empty() && evidence[indices.front()].sourceEdge.has_value() &&
                           std::all_of(indices.begin(), indices.end(), [&](const std::size_t i) {
                             return evidence[i].sourceEdge == evidence[indices.front()].sourceEdge;
                           });
    if (!indices.empty() && !onOneEdge && evidence[indices.front()].sourceEdge.has_value()) {
      const authority::SourceEdgeTopologyKey firstEdge = evidence[indices.front()].sourceEdge.value();
      for (const authority::SourceVertexId candidate : {firstEdge.first(), firstEdge.second()}) {
        const bool onAll = std::all_of(indices.begin(), indices.end(), [&](const std::size_t i) {
          const auto &edge = evidence[i].sourceEdge;
          return edge.has_value() && (edge->first() == candidate || edge->second() == candidate);
        });
        if (onAll) sourceVertex = candidate;
      }
    }
    for (const std::size_t i : skippedRails) {
      const RailEvidence &rail = evidence[i];
      if (!railTree) {
        if (rail.transport != first.transport) {
          ++transportDifferences;
          if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) {
            std::cerr << "CLAUDE_TRIAL_RAIL_TRANSPORT_DIFF vertex=" << vertex
                      << " selectedQuarter=" << static_cast<int>(first.transport.rotation.value())
                      << " selectedShift=(" << first.transport.shift.x << "," << first.transport.shift.y
                      << ") otherQuarter=" << static_cast<int>(rail.transport.rotation.value())
                      << " otherShift=(" << rail.transport.shift.x << "," << rail.transport.shift.y << ")\n";
          }
        }
        continue;
      }
    }

    // SCRATCH TRIAL (rail tree): the fan of quads around the rail vertex, walked once. Its holonomy is the
    // composition of the transports across its band changes. A regular vertex needs the identity; a
    // singularity needs a quarter-turn rotation of its index, with either sign (the walk direction fixes it).
    if (railTree && !quadsAtVertex[vertex].empty()) {
      const std::size_t start = quadsAtVertex[vertex].front();
      std::size_t current = start;
      std::optional<std::size_t> entered;
      authority::GridAutomorphism holonomy = authority::GridAutomorphism::identity();
      bool closed = false;
      for (std::size_t steps = 0U; steps <= quadsAtVertex[vertex].size() && !closed; ++steps) {
        const auto &quad = result.quads[current];
        std::size_t position = 0U;
        while (position < 4U && static_cast<std::size_t>(quad[position]) != vertex) ++position;
        if (position == 4U) return refuse(Reason::RailRouteRefused, vertex);
        const std::size_t nextVertex = static_cast<std::size_t>(quad[(position + 1U) % 4U]);
        const std::size_t prevVertex = static_cast<std::size_t>(quad[(position + 3U) % 4U]);
        const std::size_t exitVertex = (entered.has_value() && *entered == nextVertex) ? prevVertex : nextVertex;
        const auto key = std::minmax(vertex, exitVertex);
        const auto found = quadsOfEdge.find(key);
        if (found == quadsOfEdge.end() || found->second.size() != 2U) return refuse(Reason::RailRouteRefused, vertex);
        const std::size_t following = found->second[0] == current ? found->second[1] : found->second[0];
        if (quadBand[following] != quadBand[current]) {
          const auto record = std::find_if(evidence.begin(), evidence.end(), [&](const RailEvidence &rail) {
            return std::minmax(rail.vertices[0], rail.vertices[1]) == key;
          });
          if (record == evidence.end()) return refuse(Reason::RailEdgeWithoutRecord, vertex);
          const bool forwardCross = record->lowBand == quadBand[current];
          const auto inverse = record->transport.checked_inverse();
          if (!forwardCross && !inverse.has_value()) return refuse(Reason::RailTransportInvalid, vertex);
          const auto applied = forwardCross ? record->transport : inverse.value();
          const auto composed = authority::checked_compose(applied, holonomy);
          if (!composed.has_value()) return refuse(Reason::RailRouteRefused, vertex);
          holonomy = composed.value();
        }
        entered = exitVertex;
        current = following;
        closed = current == start;
      }
      if (!closed) return refuse(Reason::RailRouteRefused, vertex);
      int fanIndex = 0;
      if (sourceVertex.has_value()) {
        for (const authority::FieldSingularityFact &singularity : atlas->singularities()) {
          if (singularity.sourceVertex == sourceVertex.value()) fanIndex = singularity.indexNumerator;
        }
      }
      // The fan of a singularity of index k has 4 - k quads, so its holonomy is (4 - k) mod 4.
      const int expectedRotation = ((4 - fanIndex) % 4 + 4) % 4;
      const int rotation = static_cast<int>(holonomy.rotation.value());
      bool fanMatches = holonomy.shift.x == 0 && holonomy.shift.y == 0 && rotation == expectedRotation;
      // SCRATCH TRIAL (full source fan): at a source vertex the test is the source fan closure over ALL edges (raw
      // axes, ordinary and sharp; census sign: sum == index mod 4). The output band part above is then printed only.
      if (sourceVertex) {
        const TrialFanSum sourceFan =
            trial_source_fan_sum(*atlas, sourceFaces, sourceVertexCount, sourceVertex->index(), false);
        fanMatches = sourceFan.closed && sourceFan.allPresent && sourceFan.sum == ((fanIndex % 4) + 4) % 4;
      }
      if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) {
        std::cerr << "CLAUDE_TRIAL_RAIL_FAN vertex=" << vertex << " index=" << fanIndex
                  << " quads=" << quadsAtVertex[vertex].size() << " holonomyQuarter=" << rotation
                  << " shift=(" << holonomy.shift.x << "," << holonomy.shift.y << ") matches="
                  << (fanMatches ? 1 : 0) << "\n";
      }
      if (sourceVertex && std::getenv("CLAUDE_TRIAL_SOURCE_FAN_VERTEX") != nullptr &&
          std::strtoul(std::getenv("CLAUDE_TRIAL_SOURCE_FAN_VERTEX"), nullptr, 10) == sourceVertex->index()) {
        trial_source_fan_sum(*atlas, sourceFaces, sourceVertexCount, sourceVertex->index(), true);
      }
      if (!fanMatches && std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) {
        std::cerr << "CLAUDE_TRIAL_FAN_DIAG vertex=" << vertex << " sourceVertex="
                  << (sourceVertex ? static_cast<long long>(sourceVertex->index()) : -1LL) << " rails=";
        for (const std::size_t i : indices) {
          const auto &edge = evidence[i].sourceEdge;
          std::cerr << "[" << (edge ? static_cast<long long>(edge->first().index()) : -1LL) << "-"
                    << (edge ? static_cast<long long>(edge->second().index()) : -1LL) << " band="
                    << evidence[i].lowBand << " q=" << static_cast<int>(evidence[i].transport.rotation.value())
                    << "] ";
        }
        std::cerr << " quads=";
        for (const std::size_t q : quadsAtVertex[vertex]) {
          std::cerr << "(";
          for (const auto corner : result.quads[q]) std::cerr << corner << ",";
          std::cerr << "b" << quadBand[q] << ")";
        }
        std::cerr << "\n";
      }
      if (!fanMatches) return refuse(Reason::RailCycleHolonomyMismatch, vertex);
    }

    const auto sourceSupport = result.vertexLineage[vertex].sourceSupport;
    if (!sourceSupport.has_value()) return refuse(Reason::RailRouteRefused, vertex);
    std::vector<SelectedRelationPathCertificate> certificates;
    for (const auto &[band, reached] : reach) {
      if (band == root || reached.steps.empty()) continue;
      SelectedRelationPathCertificate certificate;
      certificate.sourceSupport = sourceSupport;
      certificate.startChartComponent = reached.steps.front().fromChartComponent;
      certificate.endChartComponent = reached.steps.back().toChartComponent;
      certificate.startChart = reached.steps.front().fromChart;
      certificate.endChart = reached.steps.back().toChart;
      certificate.orderedSteps = reached.steps;
      certificate.composedTransport = reached.composed;
      certificates.push_back(std::move(certificate));
    }
    paths.emplace(vertex, std::move(certificates));
  }
  for (const RailEvidence &entry : evidence) {
    for (const std::size_t vertex : entry.vertices) {
      result.vertexLineage[vertex].equivalences.push_back(entry.provenance);
    }
  }
  for (auto &[vertex, certificates] : paths) {
    for (auto &certificate : certificates) {
      result.vertexLineage[vertex].selectedRelationPaths.push_back(std::move(certificate));
    }
  }
  if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) {
    std::cerr << "CLAUDE_TRIAL_RAIL_EVIDENCE records=" << evidence.size()
              << " vertices=" << evidenceAt.size() << " paths=" << paths.size()
              << " transportDifferences=" << transportDifferences << "\n";
  }
  return std::nullopt;
}

// SCRATCH TRIAL (closure diagnostic, not product): exact geometry of one refused support point.
void print_support_diagnostic(const std::size_t row, const SurfacePoint &p,
                              const PureQuadVertexLineage &lin, const SurfacePointSourceSupport &s,
                              const Eigen::MatrixXd &sourceVertices, const Eigen::MatrixXi &sourceFaces,
                              const double resolverTolerance) {
  const Eigen::Vector3d a = sourceVertices.row(sourceFaces(p.face, 0)).transpose();
  const Eigen::Vector3d b = sourceVertices.row(sourceFaces(p.face, 1)).transpose();
  const Eigen::Vector3d c = sourceVertices.row(sourceFaces(p.face, 2)).transpose();
  const Eigen::Vector3d corners[3] = {a, b, c};
  const double area2 = (b - a).cross(c - a).norm();
  const Eigen::Vector3d position = p.barycentric(0) * a + p.barycentric(1) * b + p.barycentric(2) * c;
  // Distance from the point to the edge opposite each corner, and the resolver tolerance as a length there.
  double dist[3], tolLen[3];
  for (int k = 0; k < 3; ++k) {
    const Eigen::Vector3d &u = corners[(k + 1) % 3];
    const Eigen::Vector3d &v = corners[(k + 2) % 3];
    const double altitude = area2 / (v - u).norm();
    dist[k] = p.barycentric(k) * altitude;
    tolLen[k] = resolverTolerance * altitude;
  }
  // The resolver's support edge: corners with barycentric weight above its tolerance.
  std::vector<int> support;
  for (int k = 0; k < 3; ++k) {
    if (p.barycentric(k) > resolverTolerance) support.push_back(k);
  }
  std::ostringstream line;
  line << std::setprecision(10);
  line << "CLAUDE_TRIAL_SUPPORT_DIAG v=" << row << " lineageKind="
       << (lin.sourceSupport.has_value() ? static_cast<int>(authority::support_kind(*lin.sourceSupport)) : -1)
       << " resolverKind=" << surface_point_source_support_kind_name(s) << " w=("
       << p.barycentric(0) << "," << p.barycentric(1) << "," << p.barycentric(2) << ")"
       << " distOpposite=(" << dist[0] << "," << dist[1] << "," << dist[2] << ")"
       << " tolLength=(" << tolLen[0] << "," << tolLen[1] << "," << tolLen[2] << ")"
       << " supportCorners=" << support.size();
  if (support.size() == 2U) {
    const int i = support[0];
    const int j = support[1];
    const Eigen::Vector3d &u = corners[i];
    const Eigen::Vector3d &v = corners[j];
    const Eigen::Vector3d seg = v - u;
    const double t = std::clamp((position - u).dot(seg) / seg.squaredNorm(), 0.0, 1.0);
    const double dEdge = (position - (u + t * seg)).norm();
    const int vi = sourceFaces(p.face, i);
    const int vj = sourceFaces(p.face, j);
    std::vector<std::array<Eigen::Vector3d, 3>> fan;
    for (Eigen::Index f = 0; f < sourceFaces.rows(); ++f) {
      bool hasI = false;
      bool hasJ = false;
      for (int q = 0; q < 3; ++q) {
        hasI = hasI || sourceFaces(f, q) == vi;
        hasJ = hasJ || sourceFaces(f, q) == vj;
      }
      if (!(hasI && hasJ)) continue;
      fan.push_back({Eigen::Vector3d(sourceVertices.row(sourceFaces(f, 0)).transpose()),
                     Eigen::Vector3d(sourceVertices.row(sourceFaces(f, 1)).transpose()),
                     Eigen::Vector3d(sourceVertices.row(sourceFaces(f, 2)).transpose())});
    }
    const double norm = std::max(sourceVertices.row(vi).norm(), sourceVertices.row(vj).norm());
    const double tf = surface_cell_tracing_detail::coincidence_feature_threshold(fan, norm);
    line << " edgeLen=" << seg.norm() << " dEdgeSegment=" << dEdge << " t_f=" << tf
         << " dEdgeOverTf=" << (tf > 0.0 ? dEdge / tf : -1.0) << " fanSize=" << fan.size();
  }
  std::cerr << line.str() << "\n";
}

} // namespace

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
    } else if (!rows_differ_only_across_hard_edges(rows, sourceFaces,
                                                   static_cast<std::size_t>(sourceVertices.rows()),
                                                   sourceAuthority, *hardFeatureEdges)) {
      return refused(Reason::AmbiguousSourceSheet, v);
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
    if (const auto refusal = bind_rail_class_occurrences(
            result, pointRows, sourceVertices, sourceFaces, sourceAuthority, *hardFeatureEdges,
            sourceCharts)) {
      return refused(refusal->first, refusal->second);
    }
    if (railSeams != nullptr) {
      if (const auto refusal = bind_rail_seam_evidence(
              result, pointRows, sourceFaces, static_cast<std::size_t>(sourceVertices.rows()),
              *hardFeatureEdges, sourceCharts, *railSeams, atlas)) {
        return refused(refusal->first, refusal->second);
      }
    }
  }
  // SCRATCH TRIAL (census, not product): every vertex with a small nonzero corner weight, on passing and failing runs.
  if (region_trial::corner_report()) {
    const SurfacePointSourceSupportResolver censusResolver(&sourceFaces);
    for (std::size_t row = 0U; row < result.vertices.size(); ++row) {
      const SurfacePoint &p = result.vertexProvenance[row];
      bool small = false;
      for (int c = 0; c < 3; ++c) small = small || (p.barycentric(c) > 0.0 && p.barycentric(c) < 1.0e-6);
      if (small) {
        print_support_diagnostic(row, p, result.vertexLineage[row], censusResolver.resolve(p), sourceVertices,
                                 sourceFaces, censusResolver.barycentric_tolerance());
      }
    }
  }
  std::string closureFailure;
  if (!pure_quad_detail::validate_materialized_completion_domain_ownership(
          result, sourceFaces, &sourceAuthority, hardFeatureEdges, closureFailure)) {
    // Scratch diagnostic only (CLAUDE_TRIAL_CORNER_REPORT): the validator's own text.
    if (region_trial::corner_report()) {
      std::cerr << "CLAUDE_TRIAL_CLOSURE_FAILURE " << closureFailure << "\n";
      const SurfacePointSourceSupportResolver resolver(&sourceFaces);
      for (std::size_t row = 0U; row < result.vertices.size(); ++row) {
        const SurfacePoint &p = result.vertexProvenance[row];
        const PureQuadVertexLineage &lin = result.vertexLineage[row];
        const SurfacePointSourceSupport s = resolver.resolve(p);
        const bool lineageOk = lin.sourceSupport.has_value() && lin.sourceSupport == s.identity;
        if (lineageOk && s.valid()) continue;
        print_support_diagnostic(row, p, lin, s, sourceVertices, sourceFaces, resolver.barycentric_tolerance());
        std::cerr << "CLAUDE_TRIAL_SUPPORT_MISMATCH v=" << row << " complexPoint="
                  << complex.vertices[row].point.index() << " face=" << p.face
                  << " bary=(" << p.barycentric(0) << "," << p.barycentric(1) << ","
                  << p.barycentric(2) << ") resolvedValid=" << s.valid() << " resolvedKind="
                  << surface_point_source_support_kind_name(s) << " resolverFailure="
                  << static_cast<int>(s.failure) << " lineageSupport="
                  << (lin.sourceSupport.has_value() ? "set" : "none") << " sameIdentity="
                  << (lin.sourceSupport == s.identity) << " incident=" << s.incidentFaces.size()
                  << "\n";
      }
    }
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
