#pragma once

#include <array>
#include <cstddef>

namespace directional::geometry::detail {

/** Spoke counts of the pentagon-triangle layout: g[1..5] around the
 *  valence-5 hub (g[0] unused) and hg, hu, hv around the valence-3 hub. */
struct PentagonTriangleSpokes {
  std::array<std::size_t, 6> g{};
  std::size_t hg = 0U;
  std::size_t hu = 0U;
  std::size_t hv = 0U;
};

/**
 * The one spoke choice of the pentagon-triangle layout for canonical sides
 * (a, b, c, d) = (A, B, C, D), shared by the construction and its resource
 * admission. Precondition: a + b and c + d are representable and the
 * rotation fits (a >= 2, b >= 2, c + d >= a + b + 4, a + b >= |c - d| + 4).
 *
 * The family leaves x = g1, y = g4 and g5 free, with g3 = A - x, g2 = B - y,
 * hg = S - g5, hv = x + delta and hu = y - delta, where S = (C + D - A - B) / 2
 * and delta = (C - D + B - A) / 2. g5 = 1, so hg = S - 1. When x = D - B - 1
 * lies in [1, A - 1] and y = C - A - 1 lies in [1, B - 1], those are chosen:
 * then hv = hu = hg, the triangle's three blocks are hg x hg, and the long
 * spokes g2 and g3 run along most of sides B and A. Otherwise x = A - 1 and
 * y = B - 1. Both choices make every count positive on the whole domain, and
 * every value is formed without overflow under the precondition.
 */
[[nodiscard]] inline PentagonTriangleSpokes pentagon_triangle_spokes(const std::size_t a,
                                                                     const std::size_t b,
                                                                     const std::size_t c,
                                                                     const std::size_t d) {
  PentagonTriangleSpokes spokes;
  const std::size_t ab = a + b;
  spokes.hg = (c + d - ab) / 2U - 1U;
  spokes.g[5] = 1U;
  if (d >= b + 2U && d <= ab && c >= a + 2U && c <= ab) {
    spokes.g[1] = d - b - 1U;
    spokes.g[4] = c - a - 1U;
    spokes.hv = spokes.hg;
    spokes.hu = spokes.hg;
  } else {
    spokes.g[1] = a - 1U;
    spokes.g[4] = b - 1U;
    // (A + B - 2 + C - D) / 2 and (A + B - 2 - C + D) / 2, halved exactly
    // (the total is even) from a part no larger than A + B.
    const std::size_t difference = c > d ? c - d : d - c;
    const std::size_t common = (ab - 2U - difference) / 2U;
    spokes.hv = common + (c > d ? difference : 0U);
    spokes.hu = common + (d > c ? difference : 0U);
  }
  spokes.g[3] = a - spokes.g[1];
  spokes.g[2] = b - spokes.g[4];
  return spokes;
}

} // namespace directional::geometry::detail
