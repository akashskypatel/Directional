#include <directional/geometry/SurfaceCellTracing.h>

#include <Eigen/Core>
#include <gtest/gtest.h>

#include <limits>

namespace {

using directional::geometry::surface_cell_tracing_detail::barycentric_derivative;

// Runs barycentric_derivative on the single face (a, b, c) with the given direction.
bool derivative_of(const Eigen::RowVector3d &a, const Eigen::RowVector3d &b,
                   const Eigen::RowVector3d &c,
                   const Eigen::RowVector3d &direction,
                   Eigen::RowVector3d &dbary) {
  Eigen::MatrixXd vertices(3, 3);
  vertices << a, b, c;
  Eigen::MatrixXi faces(1, 3);
  faces << 0, 1, 2;
  return barycentric_derivative(vertices, faces, 0, direction, dbary);
}

} // namespace

// Unit right triangle (0,0,0), (1,0,0), (0,1,0): normal N = (0,0,1).
// d = (1,0,0) = 1 * (b - a) + 0 * (c - a), so the derivative is (-1, 1, 0).
TEST(ExactBarycentricDerivative, UnitRightTriangleDerivativeIsExact) {
  Eigen::RowVector3d dbary;
  ASSERT_TRUE(derivative_of({0, 0, 0}, {1, 0, 0}, {0, 1, 0}, {1, 0, 0}, dbary));
  EXPECT_EQ(dbary[0], -1.0);
  EXPECT_EQ(dbary[1], 1.0);
  EXPECT_EQ(dbary[2], 0.0);
}

// d = (0,1,0) = 0 * (b - a) + 1 * (c - a): the derivative is (-1, 0, 1).
TEST(ExactBarycentricDerivative, SecondCoordinateFollowsCrossFormula) {
  Eigen::RowVector3d dbary;
  ASSERT_TRUE(derivative_of({0, 0, 0}, {1, 0, 0}, {0, 1, 0}, {0, 1, 0}, dbary));
  EXPECT_EQ(dbary[0], -1.0);
  EXPECT_EQ(dbary[1], 0.0);
  EXPECT_EQ(dbary[2], 1.0);
}

// The normal component of d is projected out: d = (1,0,5) has in-plane part (1,0,0).
TEST(ExactBarycentricDerivative, NormalComponentOfDirectionIsProjectedOut) {
  Eigen::RowVector3d dbary;
  ASSERT_TRUE(derivative_of({0, 0, 0}, {1, 0, 0}, {0, 1, 0}, {1, 0, 5}, dbary));
  EXPECT_EQ(dbary[0], -1.0);
  EXPECT_EQ(dbary[1], 1.0);
  EXPECT_EQ(dbary[2], 0.0);
}

// A direction along the face normal has no in-plane part: the derivative is zero, which is refused.
TEST(ExactBarycentricDerivative, NormalOnlyDirectionIsRefused) {
  Eigen::RowVector3d dbary;
  EXPECT_FALSE(derivative_of({0, 0, 0}, {1, 0, 0}, {0, 1, 0}, {0, 0, 1}, dbary));
}

// Triangle (0,0,0), (3,0,0), (0,3,0), d = (5,0,0): the derivative is (-5/3, 5/3, 0).
// 5/3 is not a dyadic; IEEE division rounds it to nearest, the value published by nearest_binary64.
TEST(ExactBarycentricDerivative, NonDyadicDerivativeIsNearestBinary64) {
  Eigen::RowVector3d dbary;
  ASSERT_TRUE(derivative_of({0, 0, 0}, {3, 0, 0}, {0, 3, 0}, {5, 0, 0}, dbary));
  EXPECT_EQ(dbary[0], -5.0 / 3.0);
  EXPECT_EQ(dbary[1], 5.0 / 3.0);
  EXPECT_EQ(dbary[2], 0.0);
}

// Sliver (0,0,0), (1,0,0), (1, 3/1024, 0) with d = (0,1,0). Exact: x = -1/e, y = 1/e with
// e = 3/1024, so the derivative is (0, -1024/3, 1024/3). The LDLT normal equations of this
// triangle round to -0x1.555555554f8ep+8 instead of the nearest value -0x1.5555555555555p+8.
TEST(ExactBarycentricDerivative, SliverDerivativeIsNearestBinary64OfExactValue) {
  Eigen::RowVector3d dbary;
  ASSERT_TRUE(derivative_of({0, 0, 0}, {1, 0, 0}, {1, 3.0 / 1024.0, 0},
                            {0, 1, 0}, dbary));
  EXPECT_EQ(dbary[0], 0.0);
  EXPECT_EQ(dbary[1], -1024.0 / 3.0);
  EXPECT_EQ(dbary[2], 1024.0 / 3.0);
}

// Degenerate face: b - a and c - a are parallel, so N = 0 and no barycentric derivative exists.
TEST(ExactBarycentricDerivative, DegenerateFaceIsRefusedForEveryDirection) {
  Eigen::RowVector3d dbary;
  EXPECT_FALSE(derivative_of({0, 0, 0}, {1, 0, 0}, {2, 0, 0}, {1, 0, 0}, dbary));
  EXPECT_FALSE(derivative_of({0, 0, 0}, {1, 0, 0}, {2, 0, 0}, {0, 1, 0}, dbary));
}

TEST(ExactBarycentricDerivative, NonFiniteDirectionIsRefused) {
  Eigen::RowVector3d dbary;
  const double nan = std::numeric_limits<double>::quiet_NaN();
  EXPECT_FALSE(derivative_of({0, 0, 0}, {1, 0, 0}, {0, 1, 0}, {nan, 0, 0}, dbary));
}
