#include <directional/geometry/AdaptiveFeatureMap.h>

namespace directional::geometry::adaptive_feature_detail {

double radians_to_degrees(const double radians) {
  return radians * 180.0 / pi;
}

// Rounding bound, in degrees, of one crease angle, to first order. A stored
// coordinate has an error of at most u |x| per component, u = eps / 2. Moving a
// vertex by d moves the normal of a face by about |d| / h, where h is the
// altitude of the face from that vertex. With |d| at most sqrt(3) u M per
// vertex, M the largest coordinate magnitude of the face, the three vertices
// move a face normal by at most 3 sqrt(3) u M / h, with h the smallest altitude.
// The edge vectors, the cross product and the normalization add at most
// 8 u L / h, with L the longest edge: the product of the two edge vectors at a
// corner is at most L^2 and the cross product has length h L. So a face normal
// moves by at most 8 (M + L) u / h. A crease adds its two faces, since the angle
// between two directions changes by at most the sum of their changes. The dot
// product and acos add about 9 u / sin(angle), at most 13 u at the sharp-tail
// thresholds of 45 and 60 degrees. Only the crease's own faces enter, so the
// bound follows the local magnitude and the local triangle shape.
double crease_angle_rounding_degrees(const Eigen::MatrixXd &vertices,
                                     const Eigen::MatrixXi &faces,
                                     const std::vector<int> &incidentFaces) {
  const double unitRoundoff = 0.5 * std::numeric_limits<double>::epsilon();
  double radians = 13.0 * unitRoundoff;
  for (const int face : incidentFaces) {
    const Eigen::RowVector3d a = row3(vertices, faces(face, 0));
    const Eigen::RowVector3d b = row3(vertices, faces(face, 1));
    const Eigen::RowVector3d c = row3(vertices, faces(face, 2));
    const double twiceArea = cross3(b - a, c - a).norm();
    const double longestEdge =
        std::max({(b - a).norm(), (c - b).norm(), (a - c).norm()});
    if (!(twiceArea > 0.0 && longestEdge > 0.0)) {
      return angle_tie_ceiling_degrees;
    }
    const double magnitude = std::max({a.cwiseAbs().maxCoeff(),
                                       b.cwiseAbs().maxCoeff(),
                                       c.cwiseAbs().maxCoeff()});
    const double altitude = twiceArea / longestEdge;
    radians += 8.0 * (magnitude + longestEdge) * unitRoundoff / altitude;
  }
  return std::min(angle_tie_ceiling_degrees, radians_to_degrees(radians));
}

double crease_angle_tie_degrees(const std::vector<double> &roundingDegrees) {
  if (roundingDegrees.empty()) {
    return angle_tie_tolerance_degrees;
  }
  return std::clamp(percentile(roundingDegrees, 0.5),
                    angle_tie_tolerance_degrees, angle_tie_ceiling_degrees);
}

} // namespace directional::geometry::adaptive_feature_detail

namespace directional::geometry::adaptive_feature_detail {

double degrees_to_radians(const double degrees) {
  return degrees * pi / 180.0;
}

} // namespace directional::geometry::adaptive_feature_detail

namespace directional::geometry::adaptive_feature_detail {

double smoothstep(const double value, const double low,
                         const double high) {
  if (high <= low) {
    return value >= high ? 1.0 : 0.0;
  }
  const double t = std::clamp((value - low) / (high - low), 0.0, 1.0);
  return t * t * (3.0 - 2.0 * t);
}

} // namespace directional::geometry::adaptive_feature_detail

namespace directional::geometry::adaptive_feature_detail {

Eigen::RowVector3d row3(const Eigen::MatrixXd &vertices,
                               const int vertex) {
  return {vertices(vertex, 0), vertices(vertex, 1), vertices(vertex, 2)};
}

} // namespace directional::geometry::adaptive_feature_detail

namespace directional::geometry::adaptive_feature_detail {

Eigen::RowVector3d cross3(const Eigen::RowVector3d &a,
                                 const Eigen::RowVector3d &b) {
  return {a.y() * b.z() - a.z() * b.y(), a.z() * b.x() - a.x() * b.z(),
          a.x() * b.y() - a.y() * b.x()};
}

} // namespace directional::geometry::adaptive_feature_detail

namespace directional::geometry::adaptive_feature_detail {

Eigen::RowVector3d face_normal(const Eigen::MatrixXd &vertices,
                                      const Eigen::MatrixXi &faces,
                                      const int face) {
  const Eigen::RowVector3d a = row3(vertices, faces(face, 0));
  const Eigen::RowVector3d b = row3(vertices, faces(face, 1));
  const Eigen::RowVector3d c = row3(vertices, faces(face, 2));
  Eigen::RowVector3d normal = cross3(b - a, c - a);
  const double norm = normal.norm();
  if (norm > 0.0) {
    normal /= norm;
  }
  return normal;
}

} // namespace directional::geometry::adaptive_feature_detail

namespace directional::geometry::adaptive_feature_detail {

std::uint64_t edge_hash(const std::pair<int, int> &edge) {
  std::uint64_t hash = 1469598103934665603ULL;
  hash ^= static_cast<std::uint64_t>(edge.first);
  hash *= 1099511628211ULL;
  hash ^= static_cast<std::uint64_t>(edge.second);
  hash *= 1099511628211ULL;
  return hash;
}

} // namespace directional::geometry::adaptive_feature_detail

namespace directional::geometry::adaptive_feature_detail {

double percentile(std::vector<double> values, const double q) {
  if (values.empty()) {
    return 0.0;
  }
  std::sort(values.begin(), values.end());
  const std::size_t index = static_cast<std::size_t>(std::round(
      std::clamp(q, 0.0, 1.0) * static_cast<double>(values.size() - 1)));
  return values[index];
}

} // namespace directional::geometry::adaptive_feature_detail

namespace directional::geometry::adaptive_feature_detail {

std::vector<double>
quantile_values_for_component(const std::vector<double> &values,
                              const std::vector<std::pair<int, int>> &keys,
                              const AdaptiveFeatureMapOptions &options) {
  if (values.size() <= options.exactQuantileEdgeLimit ||
      options.sampledQuantileEdgeCount == 0 ||
      values.size() <= options.sampledQuantileEdgeCount) {
    return values;
  }

  std::vector<std::size_t> order(values.size());
  std::iota(order.begin(), order.end(), 0U);
  std::sort(order.begin(), order.end(), [&](const std::size_t a,
                                            const std::size_t b) {
    const std::uint64_t hashA = edge_hash(keys[a]);
    const std::uint64_t hashB = edge_hash(keys[b]);
    if (hashA != hashB) {
      return hashA < hashB;
    }
    return keys[a] < keys[b];
  });

  std::vector<double> sampled;
  sampled.reserve(options.sampledQuantileEdgeCount);
  for (std::size_t i = 0; i < options.sampledQuantileEdgeCount; ++i) {
    sampled.push_back(values[order[i]]);
  }
  return sampled;
}

} // namespace directional::geometry::adaptive_feature_detail
