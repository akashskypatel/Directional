// This file is part of Directional, a library for directional field processing.
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#include <gtest/gtest.h>

#include <directional/authority/AuthorityIds.h>
#include <directional/authority/ExactSourcePath.h>
#include <directional/authority/FieldTransportAtlas.h>

#include <cstdint>
#include <limits>

namespace directional::authority {
namespace {

// Expected values are derived by hand from the source rule in DESIGN.md:
// the face key orders its vertices as 3 < 7 < 11, so key position 0 is vertex
// 3, position 1 is vertex 7 and position 2 is vertex 11.

SourceVertexId vertex(const std::int64_t index) {
  return SourceVertexId::from_index(index, 32U).value();
}

SourceFaceTopologyKey face_3_7_11() {
  return SourceFaceTopologyKey::make({vertex(3), vertex(7), vertex(11)}).value();
}

SourceEdgeTopologyKey edge(const std::int64_t first, const std::int64_t second) {
  return SourceEdgeTopologyKey::make(vertex(first), vertex(second)).value();
}

FieldExactRational ratio(const std::int64_t numerator,
                         const std::int64_t denominator) {
  return FieldExactRational::from_ratio(numerator, denominator).value();
}

TEST(ExactSourceSupport, ExactZeroSetsSelectEachVertex) {
  const auto face = face_3_7_11();
  // Two zero weights: the vertex carrying weight one.
  const auto atFirst = canonical_exact_source_face_point(
      face, {ratio(1, 1), ratio(0, 1), ratio(0, 1)});
  ASSERT_TRUE(atFirst.has_value());
  EXPECT_EQ(atFirst.value(), (ExactSourcePoint{vertex(3)}));

  const auto atSecond = canonical_exact_source_face_point(
      face, {ratio(0, 1), ratio(1, 1), ratio(0, 1)});
  ASSERT_TRUE(atSecond.has_value());
  EXPECT_EQ(atSecond.value(), (ExactSourcePoint{vertex(7)}));

  const auto atThird = canonical_exact_source_face_point(
      face, {ratio(0, 1), ratio(0, 1), ratio(1, 1)});
  ASSERT_TRUE(atThird.has_value());
  EXPECT_EQ(atThird.value(), (ExactSourcePoint{vertex(11)}));
}

TEST(ExactSourceSupport, OneExactZeroSelectsEachEdgeAtTheHighEndpointCoefficient) {
  const auto face = face_3_7_11();
  // (1/2, 1/2, 0) lies on edge {3, 7}; the high endpoint is 7 with weight 1/2.
  const auto onThreeSeven = canonical_exact_source_face_point(
      face, {ratio(1, 2), ratio(1, 2), ratio(0, 1)});
  ASSERT_TRUE(onThreeSeven.has_value());
  EXPECT_EQ(onThreeSeven.value(),
            (ExactSourcePoint{ExactSourceEdgePoint{edge(3, 7), ratio(1, 2)}}));

  // (1/4, 0, 3/4) lies on edge {3, 11}; the high endpoint 11 has weight 3/4.
  const auto onThreeEleven = canonical_exact_source_face_point(
      face, {ratio(1, 4), ratio(0, 1), ratio(3, 4)});
  ASSERT_TRUE(onThreeEleven.has_value());
  EXPECT_EQ(onThreeEleven.value(),
            (ExactSourcePoint{ExactSourceEdgePoint{edge(3, 11), ratio(3, 4)}}));

  // (0, 2/5, 3/5) lies on edge {7, 11}; the high endpoint 11 has weight 3/5.
  const auto onSevenEleven = canonical_exact_source_face_point(
      face, {ratio(0, 1), ratio(2, 5), ratio(3, 5)});
  ASSERT_TRUE(onSevenEleven.has_value());
  EXPECT_EQ(onSevenEleven.value(),
            (ExactSourcePoint{ExactSourceEdgePoint{edge(7, 11), ratio(3, 5)}}));
}

TEST(ExactSourceSupport, PositiveWeightsSelectTheFaceInterior) {
  const auto face = face_3_7_11();
  const auto interior = canonical_exact_source_face_point(
      face, {ratio(1, 5), ratio(2, 5), ratio(2, 5)});
  ASSERT_TRUE(interior.has_value());
  EXPECT_EQ(interior.value(),
            (ExactSourcePoint{ExactSourceFacePoint{
                face, {ratio(1, 5), ratio(2, 5), ratio(2, 5)}}}));
}

TEST(ExactSourceSupport, TenToTheMinusNineFromAnEdgeStaysInTheFace) {
  const auto face = face_3_7_11();
  // The weight on vertex 3 is 10^-9, so the point is 10^-9 from the edge
  // {7, 11}. The other weights are 1/4 and 3/4 - 10^-9, and the sum is
  // 10^-9 + 1/4 + (3/4 - 10^-9) = 1 exactly.
  const std::array<FieldExactRational, 3> weights{
      ratio(1, 1000000000), ratio(1, 4), ratio(2999999996, 4000000000)};
  const auto point = canonical_exact_source_face_point(face, weights);
  ASSERT_TRUE(point.has_value());
  EXPECT_TRUE(std::holds_alternative<ExactSourceFacePoint>(point.value()));
  EXPECT_EQ(point.value(),
            (ExactSourcePoint{ExactSourceFacePoint{face, weights}}));
}

TEST(ExactSourceSupport, EdgePointsGiveTheSameCanonicalEdgeInEitherOrder) {
  // The point p = (3/4)V3 + (1/4)V7 on edge {3, 7}, with t = 1/4 as the
  // coefficient of the high endpoint 7.
  const auto fromLow = canonical_exact_source_directed_edge_point(
      vertex(3), vertex(7), ratio(1, 4));
  ASSERT_TRUE(fromLow.has_value());
  EXPECT_EQ(fromLow.value().point,
            (ExactSourcePoint{ExactSourceEdgePoint{edge(3, 7), ratio(1, 4)}}));
  EXPECT_EQ(fromLow.value().orientation, Orientation::Forward);

  // The same point from 7 toward 3: its coefficient of 3 is 3/4, so the input
  // parameter is 3/4 and the canonical t is 1 - 3/4 = 1/4.
  const auto fromHigh = canonical_exact_source_directed_edge_point(
      vertex(7), vertex(3), ratio(3, 4));
  ASSERT_TRUE(fromHigh.has_value());
  EXPECT_EQ(fromHigh.value().point,
            (ExactSourcePoint{ExactSourceEdgePoint{edge(3, 7), ratio(1, 4)}}));
  EXPECT_EQ(fromHigh.value().orientation, Orientation::Reverse);
}

TEST(ExactSourceSupport, EdgeEndpointsAreTheVertexSupportsAtZeroAndOne) {
  const auto low = canonical_exact_source_edge_point(edge(3, 7), ratio(0, 1));
  ASSERT_TRUE(low.has_value());
  EXPECT_EQ(low.value(), (ExactSourcePoint{vertex(3)}));

  const auto high = canonical_exact_source_edge_point(edge(3, 7), ratio(1, 1));
  ASSERT_TRUE(high.has_value());
  EXPECT_EQ(high.value(), (ExactSourcePoint{vertex(7)}));
}

TEST(ExactSourceSupport, BoundaryPointsUseTheSameRule) {
  const auto interior = canonical_exact_source_boundary_point(
      FieldBoundaryPoint{edge(3, 7), ExactUnitParameter{ratio(3, 4)}});
  ASSERT_TRUE(interior.has_value());
  EXPECT_EQ(interior.value(),
            (ExactSourcePoint{ExactSourceEdgePoint{edge(3, 7), ratio(3, 4)}}));

  const auto outside = canonical_exact_source_boundary_point(
      FieldBoundaryPoint{edge(3, 7), ExactUnitParameter{ratio(5, 4)}});
  ASSERT_FALSE(outside.has_value());
  EXPECT_EQ(outside.failure(), ExactSupportFailure::ParameterOutOfRange);
}

TEST(ExactSourceSupport, NegativeFaceWeightRefuses) {
  // Sum is one, so only the negative weight can refuse.
  const auto result = canonical_exact_source_face_point(
      face_3_7_11(), {ratio(-1, 4), ratio(5, 4), ratio(0, 1)});
  ASSERT_FALSE(result.has_value());
  EXPECT_EQ(result.failure(), ExactSupportFailure::NegativeWeight);
}

TEST(ExactSourceSupport, FaceWeightsNotSummingToOneRefuse) {
  // 1/2 + 1/2 + 1/2 = 3/2.
  const auto above = canonical_exact_source_face_point(
      face_3_7_11(), {ratio(1, 2), ratio(1, 2), ratio(1, 2)});
  ASSERT_FALSE(above.has_value());
  EXPECT_EQ(above.failure(), ExactSupportFailure::WeightSumNotOne);

  // 1/4 + 1/4 + 1/4 = 3/4.
  const auto below = canonical_exact_source_face_point(
      face_3_7_11(), {ratio(1, 4), ratio(1, 4), ratio(1, 4)});
  ASSERT_FALSE(below.has_value());
  EXPECT_EQ(below.failure(), ExactSupportFailure::WeightSumNotOne);
}

TEST(ExactSourceSupport, AllZeroWeightsRefuse) {
  const auto result = canonical_exact_source_face_point(
      face_3_7_11(), {ratio(0, 1), ratio(0, 1), ratio(0, 1)});
  ASSERT_FALSE(result.has_value());
  EXPECT_EQ(result.failure(), ExactSupportFailure::AllWeightsZero);
}

TEST(ExactSourceSupport, EdgeParameterOutsideTheUnitIntervalRefuses) {
  const auto above = canonical_exact_source_edge_point(edge(3, 7), ratio(3, 2));
  ASSERT_FALSE(above.has_value());
  EXPECT_EQ(above.failure(), ExactSupportFailure::ParameterOutOfRange);

  const auto below = canonical_exact_source_directed_edge_point(
      vertex(3), vertex(7), ratio(-1, 4));
  ASSERT_FALSE(below.has_value());
  EXPECT_EQ(below.failure(), ExactSupportFailure::ParameterOutOfRange);
}

TEST(ExactSourceSupport, DegenerateDirectedEdgeRefuses) {
  const auto result =
      canonical_exact_source_directed_edge_point(vertex(3), vertex(3), ratio(1, 2));
  ASSERT_FALSE(result.has_value());
  EXPECT_EQ(result.failure(), ExactSupportFailure::EndpointKeyMismatch);
}

TEST(ExactSourceSupport, NaNNeverReachesTheRuleBecauseItIsNotAnExactValue) {
  // Exact weights come from from_double_exact, which refuses NaN and infinity.
  EXPECT_FALSE(FieldExactRational::from_double_exact(
                   std::numeric_limits<double>::quiet_NaN())
                   .has_value());
  EXPECT_FALSE(FieldExactRational::from_double_exact(
                   std::numeric_limits<double>::infinity())
                   .has_value());
}

TEST(ExactSourceSupport, CornerOrderWeightsMoveToTheFaceKeyOrder) {
  // Corners (11, 3, 7) carry weights (1/5, 2/5, 2/5). In key order that is
  // (vertex 3, vertex 7, vertex 11) with weights (2/5, 2/5, 1/5).
  const auto placed = canonical_exact_source_face_point_in_corner_order(
      face_3_7_11(), {vertex(11), vertex(3), vertex(7)},
      {ratio(1, 5), ratio(2, 5), ratio(2, 5)});
  ASSERT_TRUE(placed.has_value());
  EXPECT_EQ(placed.value(),
            (ExactSourcePoint{ExactSourceFacePoint{
                face_3_7_11(), {ratio(2, 5), ratio(2, 5), ratio(1, 5)}}}));

  // A zero at a corner moves with it: corner 11 with weight 1 is vertex 11.
  const auto corner = canonical_exact_source_face_point_in_corner_order(
      face_3_7_11(), {vertex(11), vertex(3), vertex(7)},
      {ratio(1, 1), ratio(0, 1), ratio(0, 1)});
  ASSERT_TRUE(corner.has_value());
  EXPECT_EQ(corner.value(), (ExactSourcePoint{vertex(11)}));
}

TEST(ExactSourceSupport, CornerOrderRefusesCornersThatAreNotTheFaceKey) {
  const auto repeated = canonical_exact_source_face_point_in_corner_order(
      face_3_7_11(), {vertex(3), vertex(3), vertex(7)},
      {ratio(1, 4), ratio(1, 4), ratio(1, 2)});
  ASSERT_FALSE(repeated.has_value());
  EXPECT_EQ(repeated.failure(), ExactSupportFailure::CornerKeyMismatch);

  const auto foreign = canonical_exact_source_face_point_in_corner_order(
      face_3_7_11(), {vertex(3), vertex(7), vertex(5)},
      {ratio(1, 4), ratio(1, 4), ratio(1, 2)});
  ASSERT_FALSE(foreign.has_value());
  EXPECT_EQ(foreign.failure(), ExactSupportFailure::CornerKeyMismatch);
}

// One binary64 step above zero is 2^-1074. The third weight is that step and
// the first two sum to 1 - 2^-1074, so the sum is exactly one. The point is off
// the edge {3, 7} by one step and stays in the face interior with exact weights.
TEST(ExactSourceSupport, OneBinary64StepOffAnEdgeStaysInTheFaceWithExactWeights) {
  const auto face = face_3_7_11();
  const auto step = FieldExactRational::from_double_exact(
      std::numeric_limits<double>::denorm_min());
  ASSERT_TRUE(step.has_value());
  const auto half = ratio(1, 2);
  const std::array<FieldExactRational, 3> weights{half, half - step.value(),
                                                  step.value()};
  const auto point = canonical_exact_source_face_point(face, weights);
  ASSERT_TRUE(point.has_value());
  EXPECT_EQ(point.value(), (ExactSourcePoint{ExactSourceFacePoint{face, weights}}));
}

// The weight on vertex 3 is one binary64 step, which binary64 arithmetic would
// round away. The zero on vertex 11 is exact, so the point lies on the edge
// {3, 7} and resolves to that edge at its exact parameter 1 - 2^-1074, not to
// vertex 7.
TEST(ExactSourceSupport, ExactZeroOnAnEdgeResolvesToTheEdgeNotItsEndpoint) {
  const auto face = face_3_7_11();
  const auto step = FieldExactRational::from_double_exact(
      std::numeric_limits<double>::denorm_min());
  ASSERT_TRUE(step.has_value());
  const auto highWeight = FieldExactRational::from_integer(1) - step.value();
  const std::array<FieldExactRational, 3> weights{step.value(), highWeight,
                                                  ratio(0, 1)};
  const auto point = canonical_exact_source_face_point(face, weights);
  ASSERT_TRUE(point.has_value());
  EXPECT_EQ(point.value(),
            (ExactSourcePoint{ExactSourceEdgePoint{edge(3, 7), highWeight}}));
}

} // namespace
} // namespace directional::authority
