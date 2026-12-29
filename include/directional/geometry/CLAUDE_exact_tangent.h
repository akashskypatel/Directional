#pragma once

// Scratch prototype (behind CLAUDE_EXACT_TANGENT=1). Exact side tests for the
// tangency decisions of SurfaceArrangement.cpp. No tolerance is applied.

#include <directional/numerics/ExactGeometry.h>

namespace directional::geometry::surface_arrangement_detail {

/** Exact sign of the inward component of a halfedge displacement across the
 *  source edge low-high of a face whose third vertex is `third`. The vector
 *  N x e, with e = high - low and N = e x (third - low), is a positive multiple
 *  of the in-face normal of the edge. Returns +1 when the displacement enters
 *  the face, 0 when it is tangent to the edge, -1 when it leaves the face. */
inline int source_edge_inward_exact_sign(
    const exact_predicates::ExactPoint3 &displacement,
    const exact_predicates::ExactPoint3 &low,
    const exact_predicates::ExactPoint3 &high,
    const exact_predicates::ExactPoint3 &third) {
  using namespace exact_predicates;
  const ExactPoint3 edge = exact_sub(high, low);
  const ExactPoint3 normal = exact_cross(edge, exact_sub(third, low));
  const ExactPoint3 inward = exact_cross(normal, edge);
  return exact_sign(exact_dot(displacement, inward));
}

/** Closed corner wedge at a source vertex. `startCoefficient` and
 *  `endCoefficient` are the barycentric coefficients of a point along the
 *  corner's start edge (vertex to next vertex) and end edge (vertex to the
 *  vertex after next). The closed wedge is exactly the set where both are
 *  nonnegative, so both sides are inside. */
inline bool vertex_wedge_contains_exact(const double startCoefficient,
                                        const double endCoefficient) {
  using namespace exact_predicates;
  return exact_sign(exact_binary64(startCoefficient)) >= 0 &&
         exact_sign(exact_binary64(endCoefficient)) >= 0;
}

/** Closed face: all three barycentric coefficients of the point are nonnegative
 *  exactly. A point outside by any exact amount is not contained. */
inline bool closed_face_contains_exact(const double a, const double b,
                                       const double c) {
  using namespace exact_predicates;
  return exact_sign(exact_binary64(a)) >= 0 &&
         exact_sign(exact_binary64(b)) >= 0 &&
         exact_sign(exact_binary64(c)) >= 0;
}

} // namespace directional::geometry::surface_arrangement_detail
