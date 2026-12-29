#ifndef DIRECTIONAL_IO_MESH_READ_CHECKS_H
#define DIRECTIONAL_IO_MESH_READ_CHECKS_H

#include <Eigen/Dense>

#include <algorithm>
#include <cmath>
#include <limits>

namespace directional {
namespace detail {

// Refusal criterion for input meshes, derived from the computation it protects.
//
// TriMesh::set_mesh fits a quadric to each vertex's neighbours (Curvature.cpp,
// shape_operator). The least-squares columns are quadratic in the edge projections,
// so their squared norms are fourth powers of edge lengths, summed over the edges at a
// vertex. The arithmetic is finite and normal exactly when those fourth powers are.
// The criterion refuses a mesh when any of the following holds:
//   - a coordinate is not finite;
//   - a triangle has coincident or collinear corners, so it has no normal;
//   - the fourth power of the longest edge, times the face count (an upper bound on
//     the edges at any vertex), overflows; or
//   - the fourth power of the shortest nonzero edge is below the smallest normal double.
// Only edge lengths enter, so a single small coordinate on a unit-scale mesh is accepted.

inline bool has_representable_edge_scale(const Eigen::MatrixXd& V, const Eigen::MatrixXi& F) {
  double longest = 0.0;
  double shortest = std::numeric_limits<double>::infinity();
  for (Eigen::Index f = 0; f < F.rows(); ++f) {
    for (int c = 0; c < 3; ++c) {
      const double length = (V.row(F(f, (c + 1) % 3)) - V.row(F(f, c))).norm();
      longest = std::max(longest, length);
      if (length > 0.0)
        shortest = std::min(shortest, length);
    }
  }
  if (!(shortest < std::numeric_limits<double>::infinity()))
    return false;
  const double fourthPowerLimit =
      std::numeric_limits<double>::max() / (3.0 * static_cast<double>(F.rows()));
  return std::pow(longest, 4) <= fourthPowerLimit &&
         std::pow(shortest, 4) >= std::numeric_limits<double>::min();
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
