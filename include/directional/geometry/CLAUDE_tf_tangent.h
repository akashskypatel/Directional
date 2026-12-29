#pragma once

// Scratch prototype (behind CLAUDE_TF_TANGENT=1). Tolerance-classified tangency and containment for
// SurfaceArrangement.cpp. The tolerance of a source edge is the shared coincidence threshold t_f of
// DESIGN "Coincidence within rounding", evaluated over the source faces that contain the edge. Every
// decision is exact on the stored barycentric coefficients and the exact face corners: the threshold
// enters as an exact square and no rounded comparison is made.

#include <directional/numerics/ExactGeometry.h>

#include <Eigen/Core>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdlib>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace directional::geometry::surface_cell_tracing_detail {
// Defined in SurfaceCellTracing.cpp: the shared coincidence threshold over candidate triangles.
double coincidence_feature_threshold(
    const std::vector<std::array<Eigen::Vector3d, 3>> &candidates,
    double featureNorm);
} // namespace directional::geometry::surface_cell_tracing_detail

namespace directional::geometry::surface_arrangement_detail {

/** Scratch switch. Only the value "1" enables the tolerance rule. */
inline bool tf_tangent_switch_on() {
  static const bool on = [] {
    const char *value = std::getenv("CLAUDE_TF_TANGENT");
    return value != nullptr && std::string(value) == "1";
  }();
  return on;
}

/** Coincidence threshold of every source edge, keyed by its sorted vertex pair. An edge's candidates are
 *  all source faces that contain it, with featureNorm zero (chart-only decisions, DESIGN). */
class TfEdgeThresholds {
public:
  static TfEdgeThresholds build(const Eigen::MatrixXd &vertices,
                                const Eigen::MatrixXi &faces) {
    std::map<std::pair<int, int>, std::vector<std::array<Eigen::Vector3d, 3>>>
        candidates;
    for (int face = 0; face < faces.rows(); ++face) {
      std::array<Eigen::Vector3d, 3> corners;
      for (int corner = 0; corner < 3; ++corner) {
        corners[static_cast<std::size_t>(corner)] =
            vertices.row(faces(face, corner)).transpose();
      }
      for (int corner = 0; corner < 3; ++corner) {
        candidates[edge_key(faces(face, (corner + 1) % 3),
                            faces(face, (corner + 2) % 3))]
            .push_back(corners);
      }
    }
    TfEdgeThresholds table;
    for (const auto &[key, faceList] : candidates) {
      table.values_[key] =
          surface_cell_tracing_detail::coincidence_feature_threshold(faceList,
                                                                     0.0);
    }
    return table;
  }

  double of(const int a, const int b) const {
    return values_.at(edge_key(a, b));
  }

private:
  static std::pair<int, int> edge_key(const int a, const int b) {
    return {std::min(a, b), std::max(a, b)};
  }
  std::map<std::pair<int, int>, double> values_;
};

/** Exact data of one source face. Corner j is opposite the edge whose threshold is threshold[j]. */
struct TfFace {
  std::array<exact_predicates::ExactPoint3, 3> corners;
  ENumber normalSquared;
  std::array<ENumber, 3> edgeSquared;
  std::array<double, 3> threshold{};
};

inline TfFace make_tf_face(const Eigen::MatrixXd &vertices,
                           const Eigen::MatrixXi &faces, const int face,
                           const TfEdgeThresholds &thresholds) {
  using namespace exact_predicates;
  TfFace out;
  for (int corner = 0; corner < 3; ++corner) {
    const Eigen::RowVector3d position = vertices.row(faces(face, corner));
    out.corners[static_cast<std::size_t>(corner)] =
        exact_point(position.transpose());
  }
  const ExactPoint3 normal =
      exact_cross(exact_sub(out.corners[1], out.corners[0]),
                  exact_sub(out.corners[2], out.corners[0]));
  out.normalSquared = exact_dot(normal, normal);
  for (int j = 0; j < 3; ++j) {
    const ExactPoint3 edge = exact_sub(out.corners[(j + 2) % 3],
                                       out.corners[(j + 1) % 3]);
    out.edgeSquared[static_cast<std::size_t>(j)] = exact_dot(edge, edge);
    out.threshold[static_cast<std::size_t>(j)] =
        thresholds.of(faces(face, (j + 1) % 3), faces(face, (j + 2) % 3));
  }
  return out;
}

/** Side of a to-point relative to the edge opposite corner j, from its barycentric coefficient. The signed
 *  distance to that edge line is lambda * h_j with h_j = |N| / |e_j|. Returns 0 when |lambda| h_j <= t,
 *  which is |lambda|^2 |N|^2 <= t^2 |e_j|^2 in exact arithmetic; otherwise -1 outside or +1 inside. */
inline int tf_side(const TfFace &face, const int j, const double lambda) {
  using namespace exact_predicates;
  const ENumber value = exact_binary64(lambda);
  const ENumber limit = exact_binary64(face.threshold[static_cast<std::size_t>(j)]);
  if (exact_sign(value * value * face.normalSquared -
                 limit * limit * face.edgeSquared[static_cast<std::size_t>(j)]) <= 0) {
    return 0;
  }
  return exact_sign(value) > 0 ? 1 : -1;
}

/** Closed face with tolerance: no barycentric coefficient is beyond its edge's threshold. */
inline bool tf_contains(const TfFace &face, const std::array<double, 3> &lambda) {
  for (int j = 0; j < 3; ++j) {
    if (tf_side(face, j, lambda[static_cast<std::size_t>(j)]) < 0) return false;
  }
  return true;
}

struct TfEdgeDecision {
  bool accepted = false;
  bool tangent = false;
};

/** A to-point of a chart face, against the source edge opposite corner thirdLocal. */
inline TfEdgeDecision tf_edge_decision(const TfFace &face, const int thirdLocal,
                                       const std::array<double, 3> &lambda) {
  if (!tf_contains(face, lambda)) return {};
  return {true, tf_side(face, thirdLocal,
                        lambda[static_cast<std::size_t>(thirdLocal)]) == 0};
}

struct TfWedgeDecision {
  bool accepted = false;
  bool startTangent = false;
  bool endTangent = false;
};

/** A to-point against the corner wedge at `corner`. The start side is the edge opposite corner+2 (lambda of
 *  corner+2) and the end side is the edge opposite corner+1. Both tangent is the apex: refused. */
inline TfWedgeDecision tf_wedge_decision(const TfFace &face, const int corner,
                                         const std::array<double, 3> &lambda) {
  if (!tf_contains(face, lambda)) return {};
  const bool startTangent =
      tf_side(face, (corner + 2) % 3,
              lambda[static_cast<std::size_t>((corner + 2) % 3)]) == 0;
  const bool endTangent =
      tf_side(face, (corner + 1) % 3,
              lambda[static_cast<std::size_t>((corner + 1) % 3)]) == 0;
  if (startTangent && endTangent) return {};
  return {true, startTangent, endTangent};
}

/** Exact direction key of an edge halfedge, in the frame of source_edge_exact_direction but without its
 *  relative clamp. A tangent halfedge has zero inward component. `consistent` is false when a
 *  non-tangent displacement is not strictly inward, because its key and its parameter would disagree. */
inline exact_predicates::ExactPoint2 tf_edge_exact_direction(
    const exact_predicates::ExactPoint3 &displacement,
    const exact_predicates::ExactPoint3 &low,
    const exact_predicates::ExactPoint3 &high,
    const exact_predicates::ExactPoint3 &third, const bool lowToHigh,
    const bool tangent, bool &consistent) {
  using namespace exact_predicates;
  const ExactPoint3 edge = exact_sub(high, low);
  const ExactPoint3 normal = exact_cross(edge, exact_sub(third, low));
  const ExactPoint3 inward = exact_cross(normal, edge);
  const ENumber zero(EInt(0LL));
  const ENumber x = exact_dot(displacement, edge);
  ENumber y = exact_dot(displacement, inward);
  if (tangent) {
    y = zero;
  } else {
    consistent = exact_sign(y) > 0;
  }
  if (!lowToHigh) {
    y = zero - y;
  }
  return {x, y};
}

} // namespace directional::geometry::surface_arrangement_detail
