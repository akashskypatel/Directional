// Exact relief classification. Relief values are exact weighted sums, and every
// relief decision compares them exactly, so rounding and floating-point contraction
// cannot change a class. Expected values come from hand arithmetic in comments or
// from exact ENumber arithmetic written in the test, never from the producer.

#include <directional/geometry/ReliefTopology.h>

#include <gtest/gtest.h>

#include <cmath>
#include <limits>
#include <stdexcept>
#include <vector>

namespace {

using directional::geometry::ExactReliefOrder;
using directional::geometry::ReliefCriticalPoint;
using directional::geometry::ReliefCriticalType;
using directional::geometry::ReliefInput;
using directional::geometry::ReliefOptions;

// Feature weight 1 and every other weight 0: relief equals the salience exactly.
ReliefOptions salience_only_options() {
  ReliefOptions options;
  options.featureWeight = 1.0;
  options.curvatureWeight = 0.0;
  options.densityWeight = 0.0;
  options.thicknessWeight = 0.0;
  options.patchEnergyWeight = 0.0;
  return options;
}

ReliefInput salience_input(const Eigen::VectorXd &salience) {
  ReliefInput input;
  input.salience = salience;
  return input;
}

// Fan of two triangles around vertex 0 (v). The link of v is the path 1-2-3 (a-b-c).
//   v = (1,0,0), a = (0,0,0), b = (2,0,0), c = (3,0,0), d = (0,5,0) (isolated).
// Vertex d has the largest salience in every test, so the robust normalization
// scale is exactly 1.0 and each normalized value equals its input.
Eigen::MatrixXd fan_vertices() {
  Eigen::MatrixXd vertices(5, 3);
  vertices << 1, 0, 0,  //
      0, 0, 0,          //
      2, 0, 0,          //
      3, 0, 0,          //
      0, 5, 0;
  return vertices;
}

Eigen::MatrixXi fan_faces() {
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2,  //
      0, 2, 3;
  return faces;
}

// Salience order: v, a, b, c, d.
Eigen::VectorXd fan_salience(const double v, const double a, const double b,
                             const double c) {
  Eigen::VectorXd salience(5);
  salience << v, a, b, c, 1.0;
  return salience;
}

std::vector<ReliefCriticalPoint>
classify_with(const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
              const ReliefInput &input, const ReliefOptions &options) {
  const std::vector<ENumber> values =
      directional::geometry::compute_salience_relief(input, options);
  const ExactReliefOrder order =
      directional::geometry::build_exact_relief_order(vertices, values);
  return directional::geometry::classify_pl_critical_points(faces, order);
}

} // namespace

TEST(ReliefExactClassification, TieIsResolvedByExactPositionNotVertexIndex) {
  // Hand computation. With salience-only weights, R(v) = salience(v).
  //   R(v) = 1/2, R(a) = 1/2 (exact tie), R(b) = 3/4, R(c) = 1/4.
  // The tie is broken by exact position: a = (0,0,0) is lexicographically below
  // v = (1,0,0), so a is lower. Lower neighbours of v are {a, c}; upper is {b}.
  // The link path is a-b-c, so {a, c} has no internal edge: 2 lower components,
  // 1 upper component, so v is a saddle with multiplicity 1.
  // Vertex index is not the key: a has index 1 and v has index 0, so an index
  // tie order would make a upper and classify v as regular.
  const auto points = classify_with(
      fan_vertices(), fan_faces(),
      salience_input(fan_salience(0.5, 0.5, 0.75, 0.25)),
      salience_only_options());
  ASSERT_EQ(points.size(), 5U);
  EXPECT_EQ(points[0].type, ReliefCriticalType::Saddle);
  EXPECT_EQ(points[0].lowerComponents, 2);
  EXPECT_EQ(points[0].upperComponents, 1);
  EXPECT_EQ(points[0].multiplicity, 1);
}

TEST(ReliefExactClassification, NeighboursOnEitherSideOfTheTieKeepTheirClass) {
  // a = 1/2 + 2^-53 is exactly representable (the ulp of 1/2 is 2^-53). Then
  //   R(a) > R(v), so a is upper: lower {c} has 1 component, upper {a, b} is
  //   connected by the edge a-b, so 1 component. Regular.
  // a = 1/2 - 2^-54 is exactly representable (the ulp below 1/2 is 2^-54). Then
  //   R(a) < R(v), so a is lower: as in the tie test, a saddle.
  const double above = 0.5 + std::ldexp(1.0, -53);
  const double below = 0.5 - std::ldexp(1.0, -54);

  const auto above_points = classify_with(
      fan_vertices(), fan_faces(),
      salience_input(fan_salience(0.5, above, 0.75, 0.25)),
      salience_only_options());
  EXPECT_EQ(above_points[0].type, ReliefCriticalType::Regular);

  const auto below_points = classify_with(
      fan_vertices(), fan_faces(),
      salience_input(fan_salience(0.5, below, 0.75, 0.25)),
      salience_only_options());
  EXPECT_EQ(below_points[0].type, ReliefCriticalType::Saddle);
  EXPECT_EQ(below_points[0].lowerComponents, 2);
}

TEST(ReliefExactClassification, SubUlpReliefDifferenceOrdersTheVertices) {
  // Default weights: feature 1, curvature 1/2, density 1/2, thickness 1/4, patch 1/2.
  // Three vertices with no faces. Vertex A has salience 2^-54 and curvature 1.
  // Vertex B has salience 0 and curvature 1. Vertex C has salience 1 and curvature 0.
  // Normalization scales are exactly 1 (the maxima of the positive entries), so the
  // inputs are the normalized values. Empty density and patch inputs are zero. The
  // thickness input is empty, so its normalized value is 1 for every vertex, and
  // the constant term 1/4 is the same for all.
  //   R(A) = 2^-54 + 1/2 + 1/4 = 3/4 + 2^-54  (exact)
  //   R(B) = 1/2 + 1/4        = 3/4           (exact)
  //   R(C) = 1 + 1/4          = 5/4           (exact)
  // So R(A) - R(B) = 2^-54 exactly, and A ranks above B.
  // In double arithmetic, 2^-54 + 1/2 rounds to 1/2 and the sums of A and B are equal.
  Eigen::MatrixXd vertices(3, 3);
  vertices << 0, 0, 0,  //
      1, 0, 0,          //
      2, 0, 0;
  ReliefInput input;
  input.salience.resize(3);
  input.salience << std::ldexp(1.0, -54), 0.0, 1.0;
  input.curvature.resize(3);
  input.curvature << 1.0, 1.0, 0.0;

  const std::vector<ENumber> values =
      directional::geometry::compute_salience_relief(input, ReliefOptions{});
  ASSERT_EQ(values.size(), 3U);
  EXPECT_EQ(values[0] - values[1], ENumber(std::ldexp(1.0, -54)));
  EXPECT_EQ(values[2] - values[0], ENumber(0.5) - ENumber(std::ldexp(1.0, -54)));

  const ExactReliefOrder order =
      directional::geometry::build_exact_relief_order(vertices, values);
  EXPECT_GT(order.rank[0], order.rank[1]);
  EXPECT_GT(order.rank[2], order.rank[0]);
}

namespace {

// The old floating weighted sum (salience and curvature terms; the others are zero).
// Volatile intermediates keep the expression from being contracted or folded.
double floating_sum_unfused(const double ws, const double s, const double wk,
                            const double k) {
  volatile double first = ws * s;
  volatile double second = wk * k;
  return first + second;
}

double floating_sum_fused(const double ws, const double s, const double wk,
                          const double k) {
  return std::fma(wk, k, ws * s);
}

} // namespace

TEST(ReliefExactClassification, FusedAndUnfusedFloatingSumsDisagreeButExactClassIsFixed) {
  // Non-dyadic weights 0.3 (salience) and 0.7 (curvature) are doubles. Their products
  // with the inputs round, so fused and unfused sums can disagree.
  // Inputs (found by an exact-fraction search; the test checks the exact claims):
  //   v: s = 0.666121282756618,   k = 0.7217100042022007
  //   a: s = 0.6661212827566182,  k = 0.7217100042022006
  // Vertex b has s = k = 1 (R(b) = 1) and c has s = k = 0 (R(c) = 0). d has s = k = 1
  // and supplies the normalization maximum. The fan is the one used above.
  // Exact: R(a) - R(v) < 0, R(c) = 0 < R(v) < 1 = R(b). So a and c are lower and b is
  // upper, and v is a saddle, exactly as in the tie test.
  // Fused floats: fma(0.7, k_a, 0.3*s_a) > fma(0.7, k_v, 0.3*s_v), so the floating
  // comparison would place a above v and classify v as regular.
  const double sv = 0.666121282756618;
  const double kv = 0.7217100042022007;
  const double sa = 0.6661212827566182;
  const double ka = 0.7217100042022006;

  EXPECT_GT(floating_sum_fused(0.3, sa, 0.7, ka), floating_sum_fused(0.3, sv, 0.7, kv));
  EXPECT_LT(floating_sum_unfused(0.3, sa, 0.7, ka), floating_sum_unfused(0.3, sv, 0.7, kv));

  // Independent exact check: the test forms the exact rationals itself.
  const ENumber exactA = ENumber(0.3) * ENumber(sa) + ENumber(0.7) * ENumber(ka);
  const ENumber exactV = ENumber(0.3) * ENumber(sv) + ENumber(0.7) * ENumber(kv);
  EXPECT_LT(exactA, exactV);

  Eigen::VectorXd salience(5);
  salience << sv, sa, 1.0, 0.0, 1.0;
  Eigen::VectorXd curvature(5);
  curvature << kv, ka, 1.0, 0.0, 1.0;
  ReliefInput input;
  input.salience = salience;
  input.curvature = curvature;
  ReliefOptions options = salience_only_options();
  options.featureWeight = 0.3;
  options.curvatureWeight = 0.7;

  const auto points =
      classify_with(fan_vertices(), fan_faces(), input, options);
  EXPECT_EQ(points[0].type, ReliefCriticalType::Saddle);
  EXPECT_EQ(points[0].lowerComponents, 2);
  EXPECT_EQ(points[0].upperComponents, 1);
}

TEST(ReliefExactClassification, CoincidentPositionsWithEqualReliefRefuse) {
  // Vertices 0 and 1 share position (0,0,0) and exact relief 1/2. No exact key
  // separates them, so the order is refused.
  Eigen::MatrixXd vertices(3, 3);
  vertices << 0, 0, 0,  //
      0, 0, 0,          //
      1, 0, 0;
  const std::vector<ENumber> values =
      directional::geometry::compute_salience_relief(
          salience_input((Eigen::VectorXd(3) << 0.5, 0.5, 1.0).finished()),
          salience_only_options());
  EXPECT_THROW(directional::geometry::build_exact_relief_order(vertices, values),
               std::invalid_argument);
}

TEST(ReliefExactClassification, CoincidentPositionsWithDistinctReliefAreOrdered) {
  // Same position, relief 1/2 and 3/4. Relief decides the order, so nothing is refused.
  Eigen::MatrixXd vertices(3, 3);
  vertices << 0, 0, 0,  //
      0, 0, 0,          //
      1, 0, 0;
  const std::vector<ENumber> values =
      directional::geometry::compute_salience_relief(
          salience_input((Eigen::VectorXd(3) << 0.5, 0.75, 1.0).finished()),
          salience_only_options());
  const ExactReliefOrder order =
      directional::geometry::build_exact_relief_order(vertices, values);
  EXPECT_LT(order.rank[0], order.rank[1]);
}

TEST(ReliefExactClassification, NonFiniteOrNegativeWeightsRefuse) {
  const Eigen::VectorXd salience = (Eigen::VectorXd(2) << 0.5, 1.0).finished();
  const ReliefInput input = salience_input(salience);
  const double bad[] = {std::numeric_limits<double>::quiet_NaN(),
                        std::numeric_limits<double>::infinity(), -0.1};
  for (const double weight : bad) {
    ReliefOptions options = salience_only_options();
    options.featureWeight = weight;
    EXPECT_THROW(directional::geometry::compute_salience_relief(input, options),
                 std::invalid_argument);

    ReliefOptions thickness = salience_only_options();
    thickness.thicknessWeight = weight;
    EXPECT_THROW(directional::geometry::compute_salience_relief(input, thickness),
                 std::invalid_argument);
  }
}

TEST(ReliefExactClassification, NonFinitePersistenceThresholdRefuses) {
  const Eigen::MatrixXd vertices = fan_vertices();
  const auto values = directional::geometry::compute_salience_relief(
      salience_input(fan_salience(0.5, 0.5, 0.75, 0.25)), salience_only_options());
  const ExactReliefOrder order =
      directional::geometry::build_exact_relief_order(vertices, values);
  ReliefOptions options = salience_only_options();
  options.persistenceThreshold = std::numeric_limits<double>::quiet_NaN();
  EXPECT_THROW(directional::geometry::analyze_relief_topology(
                   vertices, fan_faces(), order, {}, options),
               std::invalid_argument);
}
