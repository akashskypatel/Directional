#include <directional/numerics/CertifiedSignFilter.h>
#include <directional/numerics/ExactGeometry.h>

#include <Eigen/Core>

#include <cmath>
#include <cstddef>
#include <random>
#include <vector>

#include <gtest/gtest.h>

namespace {

using directional::numerics::certified_sign::CrossCycleSum;
using directional::numerics::certified_sign::certified_dot_sign;

CrossCycleSum sum_of(const std::vector<Eigen::Vector3d> &cycle) {
  CrossCycleSum sum;
  sum.add_cycle(cycle.data(), cycle.size());
  return sum;
}

// Sign of dot(N(a), N(b)) over the rationals, where N is the Newell sum.
int exact_dot_sign(const std::vector<Eigen::Vector3d> &a,
                   const std::vector<Eigen::Vector3d> &b) {
  namespace ep = directional::exact_predicates;
  const auto normal = [](const std::vector<Eigen::Vector3d> &cycle) {
    std::vector<ep::ExactPoint3> points;
    for (const Eigen::Vector3d &point : cycle) {
      points.push_back(ep::exact_point(point));
    }
    return ep::exact_polygon_normal(points);
  };
  return ep::exact_sign(ep::exact_dot(normal(a), normal(b)));
}

// Naive binary64 sign of dot(N(a), N(b)), for comparison only.
int naive_dot_sign(const std::vector<Eigen::Vector3d> &a,
                   const std::vector<Eigen::Vector3d> &b) {
  Eigen::Vector3d na = Eigen::Vector3d::Zero();
  Eigen::Vector3d nb = Eigen::Vector3d::Zero();
  for (std::size_t i = 0; i < a.size(); ++i) {
    na += a[i].cross(a[(i + 1U) % a.size()]);
  }
  for (std::size_t i = 0; i < b.size(); ++i) {
    nb += b[i].cross(b[(i + 1U) % b.size()]);
  }
  const double dot = na.x() * nb.x() + na.y() * nb.y() + na.z() * nb.z();
  return (dot > 0.0) - (dot < 0.0);
}

} // namespace

// Two triangles whose Newell normals are nearly orthogonal. The binary64
// evaluation of the dot product has the wrong sign (+2.08e-17 against an
// exact value that is negative), so the filter must leave the sign undecided.
// A bound that was too small would certify +1 here and fail the test.
TEST(CertifiedSignFilter, NearDegenerateWrongBinary64SignFallsBackToExact) {
  const std::vector<Eigen::Vector3d> a = {
      {0x1.0000000000000p-59, -0x1.0000000000000p-2, -0x1.8000000000000p-1},
      {0x1.0000000000000p-1, -0x1.8000000000001p-1, 0x1.0000000000002p-2},
      {0x1.0000000000000p-2, -0x1.0000000000000p-1, -0x1.0000000000000p-2}};
  const std::vector<Eigen::Vector3d> b = {
      {-0x1.0000000000000p-38, 0x1.0000000000000p-2, 0x1.8000000000000p-1},
      {0x1.8000000000080p-1, -0x1.0000000000000p-2, -0x1.0000000000080p-1},
      {0x1.0000000000000p-1, 0x1.7fffffffff800p-1, -0x1.0000000000000p-2}};
  ASSERT_EQ(naive_dot_sign(a, b), 1);
  EXPECT_EQ(exact_dot_sign(a, b), -1);
  EXPECT_EQ(certified_dot_sign(sum_of(a), sum_of(b)), 0);
}

// Random near-degenerate cycles on a coarse grid with tiny perturbations. Every
// sign the filter certifies must equal the exact sign, and the test must
// exercise both the certified and the undecided branches.
TEST(CertifiedSignFilter, CertifiedSignsMatchExactRationalSigns) {
  std::mt19937 generator(20261223U);
  std::uniform_int_distribution<int> grid(-3, 3);
  std::uniform_int_distribution<int> exponent(30, 60);
  std::uniform_int_distribution<int> offset(-2, 2);
  std::uniform_int_distribution<int> sides(3, 4);
  std::uniform_int_distribution<int> coin(0, 9);
  const auto point = [&]() {
    const double scale = std::ldexp(1.0, -exponent(generator));
    Eigen::Vector3d p;
    for (int k = 0; k < 3; ++k) {
      p(k) = grid(generator) / 4.0;
      if (coin(generator) < 7) {
        p(k) += scale * offset(generator);
      }
    }
    return p;
  };
  std::size_t certified = 0;
  std::size_t undecided = 0;
  for (int trial = 0; trial < 20000; ++trial) {
    std::vector<Eigen::Vector3d> a;
    std::vector<Eigen::Vector3d> b;
    for (int k = sides(generator); k > 0; --k) {
      a.push_back(point());
    }
    for (int k = sides(generator); k > 0; --k) {
      b.push_back(point());
    }
    const int filtered = certified_dot_sign(sum_of(a), sum_of(b));
    if (filtered == 0) {
      ++undecided;
      continue;
    }
    ++certified;
    EXPECT_EQ(filtered, exact_dot_sign(a, b)) << "trial " << trial;
  }
  EXPECT_GT(certified, 0U);
  EXPECT_GT(undecided, 0U);
}

// Coordinates outside the usable range, and non-finite ones, are never
// certified, however separated the binary64 value looks.
TEST(CertifiedSignFilter, OutOfRangeCoordinatesAreUndecided) {
  const std::vector<Eigen::Vector3d> unit = {
      {1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 0.0, 1.0}};
  const std::vector<Eigen::Vector3d> tiny = {
      {1.0e-200, 0.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 0.0, 1.0}};
  const std::vector<Eigen::Vector3d> huge = {
      {1.0e200, 0.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 0.0, 1.0}};
  const std::vector<Eigen::Vector3d> nan = {
      {std::nan(""), 0.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 0.0, 1.0}};
  EXPECT_NE(certified_dot_sign(sum_of(unit), sum_of(unit)), 0);
  EXPECT_EQ(certified_dot_sign(sum_of(tiny), sum_of(unit)), 0);
  EXPECT_EQ(certified_dot_sign(sum_of(huge), sum_of(unit)), 0);
  EXPECT_EQ(certified_dot_sign(sum_of(nan), sum_of(unit)), 0);
  EXPECT_EQ(certified_dot_sign(CrossCycleSum{}, sum_of(unit)), 0);
}
