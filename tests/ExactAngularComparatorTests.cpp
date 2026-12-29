#include <directional/numerics/ExactGeometry.h>

#include <gtest/gtest.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <random>
#include <vector>

namespace {

using directional::exact_predicates::exact_direction_compare;
using directional::exact_predicates::exact_point;
using directional::exact_predicates::ExactPoint2;

int compare(const double ax, const double ay, const double bx,
            const double by) {
  return exact_direction_compare(exact_point(ax, ay), exact_point(bx, by));
}

struct Direction {
  double x;
  double y;
};

int compare(const Direction &a, const Direction &b) {
  return compare(a.x, a.y, b.x, b.y);
}

// Eight directions at 45 degree steps, in counterclockwise order from +x.
const std::vector<Direction> kAxesAndQuadrants = {
    {1, 0}, {1, 1}, {0, 1}, {-1, 1}, {-1, 0}, {-1, -1}, {0, -1}, {1, -1}};

// A fixed set with exact ties, near ties one binary64 step apart, opposite
// directions, and magnitudes from subnormal-adjacent to near overflow.
std::vector<Direction> fixed_set() {
  const double huge = std::numeric_limits<double>::max();
  const double tiny = std::numeric_limits<double>::min();
  const double big200 = 2e200;
  return {
      {1, 0},
      {2, 0},
      {1, 1e-16},
      {1, 2e-16},
      {1, 1},
      {2, 2},
      {-1e-16, 1},
      {0, 1},
      {-1, 1},
      {-1, 0},
      {-1, -2},
      {-3, -6},
      {1, 2},
      {3, 6},
      {0, -1},
      {1, -1},
      {1, -1e-300},
      {huge, tiny},
      {tiny, huge},
      {1e200, big200},
      {1e200, std::nextafter(big200, std::numeric_limits<double>::infinity())},
      {1 + std::ldexp(1.0, -52), 1},
      {1, 1 - std::ldexp(1.0, -53)},
  };
}

} // namespace

// Quadrants and axes come out in counterclockwise order from +x.
TEST(ExactAngularComparator,
     QuadrantsAndAxesOrderCounterclockwiseFromPositiveX) {
  for (std::size_t i = 0; i < kAxesAndQuadrants.size(); ++i) {
    for (std::size_t j = 0; j < kAxesAndQuadrants.size(); ++j) {
      const int expected = i == j ? 0 : (i < j ? -1 : 1);
      EXPECT_EQ(compare(kAxesAndQuadrants[i], kAxesAndQuadrants[j]), expected)
          << "i=" << i << " j=" << j;
    }
  }
}

// Same direction at different magnitudes is exactly equal. Scaling by a power
// of two is exact in binary64, so each pair below is exactly collinear.
TEST(ExactAngularComparator, ExactCollinearSameDirectionIsEqual) {
  EXPECT_EQ(compare(1, 2, 3, 6), 0);
  EXPECT_EQ(compare(-1, -2, -3, -6), 0);
  EXPECT_EQ(compare(1, 3, std::ldexp(1.0, -40), std::ldexp(3.0, -40)), 0);
  EXPECT_EQ(compare(3, 1e-300, std::ldexp(3.0, 100), std::ldexp(1e-300, 100)),
            0);
  EXPECT_EQ(compare(1, 0, 7, 0), 0);
  EXPECT_EQ(compare(0, -1, 0, -5), 0);
}

// A direction and its negation are never equal. They sit in different
// half-planes, so the order is decided by the half-plane, not by the cross.
TEST(ExactAngularComparator, OppositeDirectionsDiffer) {
  EXPECT_EQ(compare(1, 0, -1, 0), -1);
  EXPECT_EQ(compare(-1, 0, 1, 0), 1);
  EXPECT_EQ(compare(0, 1, 0, -1), -1);
  EXPECT_EQ(compare(3, 4, -6, -8), -1);
  EXPECT_EQ(compare(1, 1e-300, -1, -1e-300), -1);
  EXPECT_EQ(compare(-1, -1e-300, 1, 1e-300), 1);
}

// Directions one binary64 step apart in angle are ordered, not merged. A
// comparator that uses a tolerance of 1e-10 would call all of these equal.
TEST(ExactAngularComparator, DirectionsOneBinary64StepApartAreOrdered) {
  EXPECT_EQ(compare(1, 0, 1, 1e-16), -1);
  EXPECT_EQ(compare(1, 1e-16, 1, 0), 1);
  EXPECT_EQ(compare(1, 1e-16, 1, 2e-16), -1);
  EXPECT_EQ(compare(1, 2e-16, 1, 1e-16), 1);
  // Near the +y axis: (-1e-16, 1) is slightly past 90 degrees.
  EXPECT_EQ(compare(-1e-16, 1, 0, 1), 1);
  EXPECT_EQ(compare(0, 1, -1e-16, 1), -1);
  // Near the -x axis from the lower side: (-1, -1e-16) is slightly past 180.
  EXPECT_EQ(compare(-1, -1e-16, -1, 0), 1);
  EXPECT_EQ(compare(-1, 0, -1, -1e-16), -1);
}

// Huge and tiny magnitudes are ordered exactly. The products below overflow or
// underflow in binary64, so a binary64 cross product would give the wrong sign
// or NaN.
TEST(ExactAngularComparator, HugeAndTinyMagnitudesAreOrderedExactly) {
  const double huge = std::numeric_limits<double>::max();
  const double tiny = std::numeric_limits<double>::min();
  EXPECT_EQ(compare(1e300, 1e-300, 1e-300, 1e300), -1);
  EXPECT_EQ(compare(huge, tiny, tiny, huge), -1);
  EXPECT_EQ(compare(huge, 0, huge, tiny), -1);
  EXPECT_EQ(compare(huge, huge, tiny, tiny), 0);

  const double y = 2e200;
  const double yUp = std::nextafter(y, std::numeric_limits<double>::infinity());
  EXPECT_EQ(compare(1e200, y, 1e200, yUp), -1);
  EXPECT_EQ(compare(1e200, yUp, 1e200, y), 1);
}

// Exact ties and distinct directions do not depend on the order of the input.
// For the fixed set, check the strict weak order axioms on every triple.
TEST(ExactAngularComparator, FixedSetIsAStrictWeakOrder) {
  const std::vector<Direction> set = fixed_set();
  const std::size_t n = set.size();
  for (std::size_t i = 0; i < n; ++i) {
    EXPECT_EQ(compare(set[i], set[i]), 0) << "irreflexive i=" << i;
    for (std::size_t j = 0; j < n; ++j) {
      EXPECT_EQ(compare(set[i], set[j]), -compare(set[j], set[i]))
          << "antisymmetric i=" << i << " j=" << j;
      for (std::size_t k = 0; k < n; ++k) {
        const int ij = compare(set[i], set[j]);
        const int jk = compare(set[j], set[k]);
        if (ij < 0 && jk < 0) {
          EXPECT_LT(compare(set[i], set[k]), 0)
              << "transitive i=" << i << " j=" << j << " k=" << k;
        }
        if (ij == 0 && jk == 0) {
          EXPECT_EQ(compare(set[i], set[k]), 0)
              << "transitive equivalence i=" << i << " j=" << j << " k=" << k;
        }
      }
    }
  }
}

// Sorting any permutation of the fixed set gives the same sequence of direction
// classes. Adjacent elements never decrease, and equal directions occupy the
// same positions.
TEST(ExactAngularComparator, SortIsIndependentOfInputPermutation) {
  const std::vector<Direction> set = fixed_set();
  const auto less = [](const Direction &a, const Direction &b) {
    return compare(a, b) < 0;
  };
  std::vector<Direction> reference = set;
  std::sort(reference.begin(), reference.end(), less);
  for (std::size_t i = 1; i < reference.size(); ++i) {
    EXPECT_LE(compare(reference[i - 1], reference[i]), 0);
  }

  std::mt19937 generator(20261221U);
  for (int trial = 0; trial < 50; ++trial) {
    std::vector<Direction> shuffled = set;
    std::shuffle(shuffled.begin(), shuffled.end(), generator);
    std::sort(shuffled.begin(), shuffled.end(), less);
    ASSERT_EQ(shuffled.size(), reference.size());
    for (std::size_t i = 0; i < reference.size(); ++i) {
      EXPECT_EQ(compare(shuffled[i], reference[i]), 0)
          << "trial=" << trial << " position=" << i;
    }
  }
}
