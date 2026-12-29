// This file is part of Directional, a library for directional field processing.
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#include <gtest/gtest.h>

#include <directional/authority/GridAutomorphism.h>

#include <cstdint>
#include <limits>

namespace directional::authority {
namespace {

constexpr std::int64_t kMin = std::numeric_limits<std::int64_t>::min();
constexpr std::int64_t kMax = std::numeric_limits<std::int64_t>::max();

// Expected values are derived by hand (E02-T13). Each comment gives the exact
// integer result, so a refusal is distinguished from a wrong value.

TEST(LatticeRange, TranslationSumAtExtremesIsExactOrRefused) {
  // (kMax - 1, 0) + (1, 0) = (kMax, 0): in range.
  const auto inRange = checked_add({kMax - 1, 0}, {1, 0});
  ASSERT_TRUE(inRange.has_value());
  EXPECT_EQ(inRange.value(), (LatticeTranslation{kMax, 0}));
  // kMin + kMax = -1: the sum is in range although both operands are extreme.
  const auto cancel = checked_add({kMin, 0}, {kMax, 0});
  ASSERT_TRUE(cancel.has_value());
  EXPECT_EQ(cancel.value(), (LatticeTranslation{-1, 0}));
  // kMax + 1 leaves the range in x. The y component is not reached.
  const auto xOverflow = checked_add({kMax, 0}, {1, 0});
  ASSERT_FALSE(xOverflow.has_value());
  EXPECT_EQ(xOverflow.failure(), LatticeRangeFailure::SumOutOfRange);
  // kMin + (-1) leaves the range in x.
  const auto xUnderflow = checked_add({kMin, 0}, {-1, 0});
  ASSERT_FALSE(xUnderflow.has_value());
  EXPECT_EQ(xUnderflow.failure(), LatticeRangeFailure::SumOutOfRange);
  // The y component is checked as well: (0, kMax) + (0, 1) is refused.
  const auto yOverflow = checked_add({0, kMax}, {0, 1});
  ASSERT_FALSE(yOverflow.has_value());
  EXPECT_EQ(yOverflow.failure(), LatticeRangeFailure::SumOutOfRange);
}

TEST(LatticeRange, TranslationDifferenceAtExtremesIsExactOrRefused) {
  // (kMin + 1) - 1 = kMin: in range.
  const auto inRange = checked_subtract({kMin + 1, 0}, {1, 0});
  ASSERT_TRUE(inRange.has_value());
  EXPECT_EQ(inRange.value(), (LatticeTranslation{kMin, 0}));
  // kMax - kMax = 0 at the extreme.
  const auto same = checked_subtract({kMax, 0}, {kMax, 0});
  ASSERT_TRUE(same.has_value());
  EXPECT_EQ(same.value(), (LatticeTranslation{0, 0}));
  // kMin - kMin = 0 also at the negative extreme.
  const auto sameLow = checked_subtract({0, kMin}, {0, kMin});
  ASSERT_TRUE(sameLow.has_value());
  EXPECT_EQ(sameLow.value(), (LatticeTranslation{0, 0}));
  // kMax - (-1) = kMax + 1 leaves the range.
  const auto highOverflow = checked_subtract({kMax, 0}, {-1, 0});
  ASSERT_FALSE(highOverflow.has_value());
  EXPECT_EQ(highOverflow.failure(), LatticeRangeFailure::DifferenceOutOfRange);
  // kMin - 1 leaves the range.
  const auto lowUnderflow = checked_subtract({kMin, 0}, {1, 0});
  ASSERT_FALSE(lowUnderflow.has_value());
  EXPECT_EQ(lowUnderflow.failure(), LatticeRangeFailure::DifferenceOutOfRange);
}

TEST(LatticeRange, NegationRefusesOnlyTheMinimumComponent) {
  // -kMax = kMin + 1: in range.
  const auto negMax = checked_negate({kMax, 0});
  ASSERT_TRUE(negMax.has_value());
  EXPECT_EQ(negMax.value(), (LatticeTranslation{kMin + 1, 0}));
  // -kMin = kMax + 1 is not representable; refused before the UB.
  const auto negMin = checked_negate({kMin, 0});
  ASSERT_FALSE(negMin.has_value());
  EXPECT_EQ(negMin.failure(), LatticeRangeFailure::NegationOutOfRange);
  const auto negMinY = checked_negate({3, kMin});
  ASSERT_FALSE(negMinY.has_value());
  EXPECT_EQ(negMinY.failure(), LatticeRangeFailure::NegationOutOfRange);
}

TEST(LatticeRange, AllQuarterTurnsOnAnOrdinaryPoint) {
  // Point (3, 5). rotate(1, (x, y)) = (-y, x) = (-5, 3).
  // rotate(2, (x, y)) = (-x, -y) = (-3, -5). rotate(3, (x, y)) = (y, -x) = (5, -3).
  const LatticeTranslation point{3, 5};
  const auto zero = checked_rotate(QuarterTurn::from_integer(0), point);
  const auto one = checked_rotate(QuarterTurn::from_integer(1), point);
  const auto two = checked_rotate(QuarterTurn::from_integer(2), point);
  const auto three = checked_rotate(QuarterTurn::from_integer(3), point);
  ASSERT_TRUE(zero.has_value() && one.has_value() && two.has_value() &&
              three.has_value());
  EXPECT_EQ(zero.value(), (LatticeTranslation{3, 5}));
  EXPECT_EQ(one.value(), (LatticeTranslation{-5, 3}));
  EXPECT_EQ(two.value(), (LatticeTranslation{-3, -5}));
  EXPECT_EQ(three.value(), (LatticeTranslation{5, -3}));
}

TEST(LatticeRange, FourQuarterTurnsReturnToTheStartPoint) {
  // (7, -4) -> (4, 7) -> (-7, 4) -> (-4, -7) -> (7, -4).
  LatticeTranslation point{7, -4};
  for (int turn = 0; turn < 4; ++turn) {
    const auto next = checked_rotate(QuarterTurn::from_integer(1), point);
    ASSERT_TRUE(next.has_value());
    point = next.value();
  }
  EXPECT_EQ(point, (LatticeTranslation{7, -4}));
}

TEST(LatticeRange, QuarterTurnsAtTheExtremesRefuseOnlyTheNegatedComponent) {
  // rotate(1, (x, y)) negates y: (kMin, 0) -> (0, kMin) is in range.
  const auto turnOne = checked_rotate(QuarterTurn::from_integer(1),
                                      LatticeTranslation{kMin, 0});
  ASSERT_TRUE(turnOne.has_value());
  EXPECT_EQ(turnOne.value(), (LatticeTranslation{0, kMin}));
  // rotate(1, (kMax, kMin)) negates y = kMin: refused.
  const auto turnOneBad = checked_rotate(QuarterTurn::from_integer(1),
                                         LatticeTranslation{kMax, kMin});
  ASSERT_FALSE(turnOneBad.has_value());
  EXPECT_EQ(turnOneBad.failure(), LatticeRangeFailure::NegationOutOfRange);
  // rotate(2, (kMin, 0)) negates x = kMin: refused.
  const auto turnTwo = checked_rotate(QuarterTurn::from_integer(2),
                                      LatticeTranslation{kMin, 0});
  ASSERT_FALSE(turnTwo.has_value());
  EXPECT_EQ(turnTwo.failure(), LatticeRangeFailure::NegationOutOfRange);
  // rotate(3, (0, kMin)) = (kMin, -0) = (kMin, 0): in range.
  const auto turnThree = checked_rotate(QuarterTurn::from_integer(3),
                                        LatticeTranslation{0, kMin});
  ASSERT_TRUE(turnThree.has_value());
  EXPECT_EQ(turnThree.value(), (LatticeTranslation{kMin, 0}));
  // rotate(3, (kMin, 0)) negates x = kMin: refused.
  const auto turnThreeBad = checked_rotate(QuarterTurn::from_integer(3),
                                           LatticeTranslation{kMin, 0});
  ASSERT_FALSE(turnThreeBad.has_value());
  EXPECT_EQ(turnThreeBad.failure(), LatticeRangeFailure::NegationOutOfRange);
}

TEST(LatticeRange, QuarterTurnArithmeticNeedsNoRangeCheck) {
  // A quarter turn is a residue mod 4, so the extreme int values reduce safely.
  // INT_MIN is divisible by 4 (residue 0). INT_MAX = 4k + 3 (residue 3).
  EXPECT_EQ(QuarterTurn::from_integer(std::numeric_limits<int>::min()).value(),
            0U);
  EXPECT_EQ(QuarterTurn::from_integer(std::numeric_limits<int>::max()).value(),
            3U);
  // 3 + 3 = 6, which is residue 2. The inverse of residue 1 is residue 3.
  EXPECT_EQ(compose(QuarterTurn::from_integer(3), QuarterTurn::from_integer(3))
                .value(),
            2U);
  EXPECT_EQ(QuarterTurn::from_integer(1).inverse().value(), 3U);
}

TEST(LatticeRange, InverseComposesToTheIdentityInBothOrders) {
  // g = (rotation 1, shift (7, -4)). Its inverse is (rotation 3, shift (4, 7)):
  // -shift = (-7, 4) and rotate(3, (-7, 4)) = (4, 7).
  const GridAutomorphism g{QuarterTurn::from_integer(1), {7, -4}};
  const auto inverse = g.checked_inverse();
  ASSERT_TRUE(inverse.has_value());
  EXPECT_EQ(inverse.value(),
            (GridAutomorphism{QuarterTurn::from_integer(3), {4, 7}}));
  const auto leftIdentity = checked_compose(g, inverse.value());
  const auto rightIdentity = checked_compose(inverse.value(), g);
  ASSERT_TRUE(leftIdentity.has_value() && rightIdentity.has_value());
  EXPECT_EQ(leftIdentity.value(), GridAutomorphism::identity());
  EXPECT_EQ(rightIdentity.value(), GridAutomorphism::identity());
}

TEST(LatticeRange, InverseRefusesAnUnrepresentableShift) {
  // The shift (kMin, 0) has no representable negation, so no inverse exists.
  const GridAutomorphism low{QuarterTurn{}, {kMin, 0}};
  const auto refused = low.checked_inverse();
  ASSERT_FALSE(refused.has_value());
  EXPECT_EQ(refused.failure(), LatticeRangeFailure::NegationOutOfRange);
  // The shift (kMax, 0) has the representable inverse (kMin + 1, 0).
  const GridAutomorphism high{QuarterTurn{}, {kMax, 0}};
  const auto inverse = high.checked_inverse();
  ASSERT_TRUE(inverse.has_value());
  EXPECT_EQ(inverse.value(),
            (GridAutomorphism{QuarterTurn{}, {kMin + 1, 0}}));
  // Rotation 1 with shift (0, kMin): the shift component kMin has no negation,
  // so the inverse is refused.
  const GridAutomorphism turned{QuarterTurn::from_integer(1), {0, kMin}};
  const auto turnedRefused = turned.checked_inverse();
  ASSERT_FALSE(turnedRefused.has_value());
  EXPECT_EQ(turnedRefused.failure(), LatticeRangeFailure::NegationOutOfRange);
}

TEST(LatticeRange, CompositionInRangeIsAssociative) {
  // a = (1, (2, -1)), b = (2, (-3, 4)), c = (3, (5, 2)).
  // b then c: rotation 2 + 3 = 1. shift = rotate(2, (5, 2)) + (-3, 4)
  //   = (-5, -2) + (-3, 4) = (-8, 2). So bc = (1, (-8, 2)).
  // a then bc: rotation 1 + 1 = 2. shift = rotate(1, (-8, 2)) + (2, -1)
  //   = (-2, -8) + (2, -1) = (0, -9). So a(bc) = (2, (0, -9)).
  // a then b: rotation 1 + 2 = 3. shift = rotate(1, (-3, 4)) + (2, -1)
  //   = (-4, -3) + (2, -1) = (-2, -4). So ab = (3, (-2, -4)).
  // ab then c: rotation 3 + 3 = 2. shift = rotate(3, (5, 2)) + (-2, -4)
  //   = (2, -5) + (-2, -4) = (0, -9). So (ab)c = (2, (0, -9)).
  const GridAutomorphism a{QuarterTurn::from_integer(1), {2, -1}};
  const GridAutomorphism b{QuarterTurn::from_integer(2), {-3, 4}};
  const GridAutomorphism c{QuarterTurn::from_integer(3), {5, 2}};
  const GridAutomorphism expected{QuarterTurn::from_integer(2), {0, -9}};

  const auto bc = checked_compose(b, c);
  ASSERT_TRUE(bc.has_value());
  const auto aBc = checked_compose(a, bc.value());
  ASSERT_TRUE(aBc.has_value());
  EXPECT_EQ(aBc.value(), expected);

  const auto ab = checked_compose(a, b);
  ASSERT_TRUE(ab.has_value());
  const auto abC = checked_compose(ab.value(), c);
  ASSERT_TRUE(abC.has_value());
  EXPECT_EQ(abC.value(), expected);
}

TEST(LatticeRange, ApplyMatchesRotationThenShiftAndRefusesOverflow) {
  // (1, (7, -4)) applied to (3, 5): rotate(1, (3, 5)) = (-5, 3), then + (7, -4)
  // = (2, -1).
  const GridAutomorphism g{QuarterTurn::from_integer(1), {7, -4}};
  const auto image = g.checked_apply({3, 5});
  ASSERT_TRUE(image.has_value());
  EXPECT_EQ(image.value(), (LatticeTranslation{2, -1}));
  // (0, kMax) rotated by 2 is (0, -kMax) = (0, kMin + 1). With shift (0, 1) the
  // sum is kMin + 2, which is in range.
  const GridAutomorphism edge{QuarterTurn::from_integer(2), {0, 1}};
  const auto nearEdge = edge.checked_apply({0, kMax});
  ASSERT_TRUE(nearEdge.has_value());
  EXPECT_EQ(nearEdge.value(), (LatticeTranslation{0, kMin + 2}));
  // Shift (0, kMax) on top of (0, kMax) rotated by 0 overflows the sum.
  const GridAutomorphism overflow{QuarterTurn{}, {0, kMax}};
  const auto refused = overflow.checked_apply({0, kMax});
  ASSERT_FALSE(refused.has_value());
  EXPECT_EQ(refused.failure(), LatticeRangeFailure::SumOutOfRange);
}

TEST(LatticeRange, ComposeRefusesTheFirstOutOfRangeStep) {
  // The right shift is rotated by the left rotation 2: rotate(2, (kMin, 0))
  // negates kMin, so the composition is refused as a negation.
  const GridAutomorphism left{QuarterTurn::from_integer(2), {0, 0}};
  const GridAutomorphism right{QuarterTurn{}, {kMin, 0}};
  const auto rotatedRefused = checked_compose(left, right);
  ASSERT_FALSE(rotatedRefused.has_value());
  EXPECT_EQ(rotatedRefused.failure(), LatticeRangeFailure::NegationOutOfRange);
  // Adding a left shift of (1, 0) to the rotated shift (kMax, 0) overflows.
  const GridAutomorphism rightMax{QuarterTurn{}, {kMax, 0}};
  const GridAutomorphism leftOne{QuarterTurn{}, {1, 0}};
  const auto sumRefused = checked_compose(leftOne, rightMax);
  ASSERT_FALSE(sumRefused.has_value());
  EXPECT_EQ(sumRefused.failure(), LatticeRangeFailure::SumOutOfRange);
}

}  // namespace
}  // namespace directional::authority
