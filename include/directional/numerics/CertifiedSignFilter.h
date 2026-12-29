#ifndef DIRECTIONAL_NUMERICS_CERTIFIED_SIGN_FILTER_H
#define DIRECTIONAL_NUMERICS_CERTIFIED_SIGN_FILTER_H

#include <Eigen/Core>

#include <cmath>
#include <cstddef>

namespace directional::numerics::certified_sign {

// Certified binary64 filter for the sign of a dot product of two Newell-type
// sums of cross products. Each sum is a closed-cycle vector area
//     N = sum over cycles of sum_i v_i x v_{i+1},
// whose exact real value is what exact_predicates computes with rationals.
// The filter returns the sign of the exact value only when the binary64
// evaluation is provably separated from zero by its error bound; otherwise it
// returns 0 and the caller must evaluate the exact rational value.
//
// Error model. Let u = 2^-53 and gamma_m = m u / (1 - m u). Write the
// components of one sum as a dot product of length m = 2 * (number of cross
// terms), with the minus signs absorbed into the factors. Higham's dot-product
// bound (Accuracy and Stability of Numerical Algorithms, 2nd ed., Thm 3.1)
// gives, for any evaluation order,
//     |N_hat_k - N_k| <= gamma_m * A_k,   A_k = sum of |product| in component k.
// For two sums N and M with binary64 values x, y and bounds e, f (so that
// |X - x| <= e and |Y - y| <= f per component), the dot product satisfies
//     |XY - xy| <= |x| f + e |y| + e f,
// and the binary64 evaluation of sum_k x_k y_k adds at most gamma_3 sum_k |x_k y_k|.
// The total bound T is compared with twice its computed value, which absorbs
// the O(m u) relative rounding of computing T itself.
//
// Range. Every coordinate must be zero or lie in [2^-100, 2^100]. Then each
// nonzero product of two coordinates lies in [2^-200, 2^200], and so each
// nonzero rounded product is a multiple of 2^-252 (its ulp). Partial sums of
// such products are multiples of 2^-252 as well, so every nonzero intermediate
// value of the cross sums, the dot product and the bound has magnitude at least
// 2^-608 and at most 2^424 (for at most kMaxProducts products). All are normal
// binary64 numbers, so the rounding model holds with no underflow or overflow,
// including in the bound itself.
//
// Floating-point contraction must be off (-ffp-contract=off, set for all
// project targets in cmake/DirectionalFloatingPoint.cmake), since a fused
// multiply-add would change the rounding that the bound assumes.

namespace detail {

inline constexpr double kUnitRoundoff = 0x1.0p-53;
inline constexpr std::size_t kMaxProducts = 4096;

inline double gamma_bound(const std::size_t products) {
  const double mu = static_cast<double>(products) * kUnitRoundoff;
  return mu / (1.0 - mu);
}

inline bool usable_coordinate(const double value) {
  return value == 0.0 ||
         (std::abs(value) >= 0x1.0p-100 && std::abs(value) <= 0x1.0p100);
}

inline bool usable_point(const Eigen::Vector3d &point) {
  return usable_coordinate(point.x()) && usable_coordinate(point.y()) &&
         usable_coordinate(point.z());
}

} // namespace detail

/** Newell-type sum of cross products over closed vertex cycles, evaluated in
 *  binary64, with the quantities the error bound needs. */
struct CrossCycleSum {
  /** binary64 evaluation of the sum. */
  Eigen::Vector3d value = Eigen::Vector3d::Zero();
  /** Sum of the absolute values of the products in each component. */
  Eigen::Vector3d magnitude = Eigen::Vector3d::Zero();
  /** Number of products summed into each component (two per cross term). */
  std::size_t products = 0;
  /** False when some coordinate is outside the usable range. The sum then
   *  must not be used for certification. */
  bool usable = true;

  /** Adds the cycle v[0] -> v[1] -> ... -> v[count - 1] -> v[0]. */
  void add_cycle(const Eigen::Vector3d *v, const std::size_t count) {
    if (count < 2U) {
      return;
    }
    for (std::size_t i = 0; i < count; ++i) {
      if (!detail::usable_point(v[i])) {
        usable = false;
      }
    }
    if (!usable) {
      return;
    }
    for (std::size_t i = 0; i < count; ++i) {
      const Eigen::Vector3d &p = v[i];
      const Eigen::Vector3d &q = v[(i + 1U) % count];
      value.x() += p.y() * q.z() - p.z() * q.y();
      value.y() += p.z() * q.x() - p.x() * q.z();
      value.z() += p.x() * q.y() - p.y() * q.x();
      magnitude.x() += std::abs(p.y() * q.z()) + std::abs(p.z() * q.y());
      magnitude.y() += std::abs(p.z() * q.x()) + std::abs(p.x() * q.z());
      magnitude.z() += std::abs(p.x() * q.y()) + std::abs(p.y() * q.x());
      products += 2U;
    }
    if (products > detail::kMaxProducts) {
      usable = false;
    }
  }
};

/** Sign (-1, +1) of dot(a, b) when the bound certifies it, otherwise 0. A
 *  return of 0 means "undecided", never "zero": the exact value decides. */
inline int certified_dot_sign(const CrossCycleSum &a, const CrossCycleSum &b) {
  if (!a.usable || !b.usable || a.products == 0U || b.products == 0U) {
    return 0;
  }
  const double gammaA = detail::gamma_bound(a.products);
  const double gammaB = detail::gamma_bound(b.products);
  const double gammaDot = detail::gamma_bound(3U);
  double dot = 0.0;
  double bound = 0.0;
  for (int k = 0; k < 3; ++k) {
    const double x = a.value(k);
    const double y = b.value(k);
    const double errorA = gammaA * a.magnitude(k);
    const double errorB = gammaB * b.magnitude(k);
    bound += std::abs(x) * errorB + errorA * std::abs(y) + errorA * errorB +
             gammaDot * std::abs(x) * std::abs(y);
    dot += x * y;
  }
  if (std::abs(dot) > 2.0 * bound) {
    return dot > 0.0 ? 1 : -1;
  }
  return 0;
}

} // namespace directional::numerics::certified_sign

#endif // DIRECTIONAL_NUMERICS_CERTIFIED_SIGN_FILTER_H
