#ifndef DIRECTIONAL_IO_MESH_READ_CHECKS_H
#define DIRECTIONAL_IO_MESH_READ_CHECKS_H

#include <Eigen/Dense>

#include <cmath>

namespace directional {
namespace detail {

// TriMesh forms products of coordinate differences for normals and curvature. On a
// four-vertex probe, curvature became non-finite at scale 1e80 and at 1e-200, and was
// finite at 1e70 and 1e-150. Readers therefore accept a coordinate only if it is zero
// or its magnitude is in [1e-50, 1e50]. The window is a margin measured on one mesh,
// not a proof for every mesh.
inline constexpr double kMinAbsCoordinate = 1e-50;
inline constexpr double kMaxAbsCoordinate = 1e50;

inline bool has_bounded_coordinates(const Eigen::RowVector3d& vertex) {
  for (int c = 0; c < 3; ++c) {
    const double magnitude = std::abs(vertex(c));
    if (magnitude != 0.0 && !(magnitude >= kMinAbsCoordinate && magnitude <= kMaxAbsCoordinate))
      return false;
  }
  return true;
}

// A triangle whose corners coincide or are collinear has no normal, and TriMesh then
// computes non-finite curvature for it. Readers refuse such triangles.
inline bool has_zero_area_triangle(const Eigen::MatrixXd& V, const Eigen::MatrixXi& F) {
  for (Eigen::Index f = 0; f < F.rows(); ++f) {
    const Eigen::RowVector3d corner = V.row(F(f, 0));
    const Eigen::RowVector3d e1 = V.row(F(f, 1)) - corner;
    const Eigen::RowVector3d e2 = V.row(F(f, 2)) - corner;
    if (e1.cross(e2).squaredNorm() == 0.0)
      return true;
  }
  return false;
}

} // namespace detail
} // namespace directional

#endif
