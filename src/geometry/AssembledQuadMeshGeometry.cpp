#include <directional/geometry/AssembledQuadMeshGeometry.h>

#include <bit>
#include <cmath>
#include <cstdint>
#include <limits>
#include <utility>
#include <vector>

namespace directional::geometry {
namespace {

using Rational = authority::FieldExactRational;

ENumber exact_number(const Rational &value) {
  return ENumber(value.exact_numerator(), value.exact_denominator());
}

// The double nearest to `value`, ties to even.
double round_to_nearest(const ENumber &value) {
  const double toward = value.raw().get_d();
  if (ENumber(mpq_class(toward)) == value) return toward;
  const double away = std::nextafter(
      toward, value > ENumber(EInt(0)) ? std::numeric_limits<double>::infinity()
                                       : -std::numeric_limits<double>::infinity());
  const ENumber towardError = (value - ENumber(mpq_class(toward))).abs();
  const ENumber awayError = (value - ENumber(mpq_class(away))).abs();
  if (towardError < awayError) return toward;
  if (awayError < towardError) return away;
  return (std::bit_cast<std::uint64_t>(toward) & 1U) == 0U ? toward : away;
}

} // namespace

std::optional<Eigen::Vector3d> evaluate_exact_source_point(
    const Eigen::MatrixXd &sourceVertices, const authority::ExactSourcePoint &point) {
  if (sourceVertices.cols() != 3) return std::nullopt;
  std::vector<std::pair<std::size_t, Rational>> weights;
  if (const auto *vertex = std::get_if<authority::SourceVertexId>(&point)) {
    weights.push_back({vertex->index(), Rational::from_integer(1)});
  } else if (const auto *edge = std::get_if<authority::ExactSourceEdgePoint>(&point)) {
    weights.push_back({edge->edge.first().index(),
                       Rational::from_integer(1) - edge->parameter});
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
      if (vertex >= static_cast<std::size_t>(sourceVertices.rows())) return std::nullopt;
      const double coordinate = sourceVertices(static_cast<Eigen::Index>(vertex), axis);
      if (!std::isfinite(coordinate)) return std::nullopt;
      sum = sum + exact_number(weight) * ENumber(mpq_class(coordinate));
    }
    position(axis) = round_to_nearest(sum);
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

} // namespace directional::geometry
