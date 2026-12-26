#include <directional/authority/ExactTangentRays.h>
#include <directional/authority/FieldExactSquareRoots.h>

#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cstdint>
#include <numeric>
#include <utility>
#include <vector>

namespace {

using directional::authority::ExactTangentRayErrorCode;
using directional::authority::ExactVector3;
using directional::authority::check_reciprocal_labels;
using directional::authority::exact_face_normal;
using directional::authority::exact_point;
using directional::authority::face_cross_rays;
using directional::authority::nearest_branch_label;
using directional::authority::project_to_face_tangent;
using directional::authority::quarter_turn_residue;
using directional::authority::ExactCandidateSource;
using directional::authority::ExactFaceCandidate;
using directional::authority::ExactHingeCandidateChange;
using directional::authority::ExactHingeEnergyTerm;
using directional::authority::ExactRailTangent;
using directional::authority::ExactTangentRayErrorCode;
using directional::authority::FieldExactRational;
using directional::authority::FieldExactSignDecision;
using directional::authority::FieldExactSquareRootTerm;
using directional::authority::certified_decrease;
using directional::authority::certified_energy_delta_sign;
using directional::authority::decide_rational_plus_square_root_sum;
using directional::authority::face_candidate_set;
using directional::authority::hinge_mismatch_term;

ExactVector3 vec(double x, double y, double z) { return *exact_point({x, y, z}); }

bool same(const ExactVector3 &a, const ExactVector3 &b) {
  return a[0] == b[0] && a[1] == b[1] && a[2] == b[2];
}

ExactVector3 integer_vector(const std::int64_t x, const std::int64_t y,
                            const std::int64_t z) {
  return {FieldExactRational::from_integer(x), FieldExactRational::from_integer(y),
          FieldExactRational::from_integer(z)};
}

FieldExactRational integer(const std::int64_t value) {
  return FieldExactRational::from_integer(value);
}

// 2^exponent by repeated doubling, so the width is exact.
FieldExactRational power_of_two(const int exponent) {
  auto power = integer(1);
  for (int step = 0; step < exponent; ++step) power = power + power;
  return power;
}

bool same_candidates(const std::vector<ExactFaceCandidate> &left,
                     const std::vector<ExactFaceCandidate> &right) {
  if (left.size() != right.size()) return false;
  for (std::size_t index = 0; index < left.size(); ++index) {
    if (left[index].source != right[index].source ||
        left[index].railId != right[index].railId ||
        !same(left[index].tangent, right[index].tangent)) {
      return false;
    }
  }
  return true;
}

// Hand-derived expectations: the term is (p + q sqrt(radicand)) / denominator.
void expect_hinge_term(const ExactHingeEnergyTerm &term, const std::int64_t p,
                       const std::int64_t q, const std::int64_t denominator,
                       const std::int64_t radicand) {
  EXPECT_TRUE(term.p == integer(p));
  EXPECT_TRUE(term.q == integer(q));
  EXPECT_TRUE(term.denominator == integer(denominator));
  EXPECT_TRUE(term.radicand == integer(radicand));
}

ExactVector3 normal_of(const std::array<double, 3> &a, const std::array<double, 3> &b,
                       const std::array<double, 3> &c) {
  return exact_face_normal(vec(a[0], a[1], a[2]), vec(b[0], b[1], b[2]),
                           vec(c[0], c[1], c[2]))
      .value();
}

} // namespace

// Flat square split by its diagonal. Both faces have N = z and the hinge is the
// diagonal e = (1,1,0). With the same representative x on both faces the
// transport across a flat hinge is the identity, so the branch label is 0.
TEST(ExactTangentRayTests, PlaneCrossRaysAndIdentityMatching) {
  const ExactVector3 nA = normal_of({0, 0, 0}, {1, 0, 0}, {1, 1, 0});
  const ExactVector3 nB = normal_of({0, 0, 0}, {1, 1, 0}, {0, 1, 0});
  EXPECT_TRUE(same(nA, vec(0, 0, 1)));
  EXPECT_TRUE(same(nB, vec(0, 0, 1)));

  const auto rays = face_cross_rays(nA, vec(1, 0, 0));
  EXPECT_TRUE(same(rays[0], vec(1, 0, 0)));
  EXPECT_TRUE(same(rays[1], vec(0, 1, 0)));
  EXPECT_TRUE(same(rays[2], vec(-1, 0, 0)));
  EXPECT_TRUE(same(rays[3], vec(0, -1, 0)));

  const ExactVector3 hinge = vec(1, 1, 0);
  const auto forward = nearest_branch_label(hinge, nA, vec(1, 0, 0), nB, vec(1, 0, 0), true);
  ASSERT_TRUE(forward.ok());
  EXPECT_EQ(forward.value(), 0);
  const auto backward = nearest_branch_label(hinge, nB, vec(1, 0, 0), nA, vec(1, 0, 0), false);
  ASSERT_TRUE(backward.ok());
  EXPECT_EQ(backward.value(), 0);
  EXPECT_TRUE(check_reciprocal_labels(forward.value(), backward.value()).ok());
}

// Two faces of a cube corner that meet at a 90 degree hinge along z.
// T2 = (v, z, x) has N = +y and representative x. T3 = (v, y, z) has N = +x and
// representative y. The rotation about z that takes N_T2 = y to N_T3 = x sends
// x to -y, which is index 2 of T3's cross (y, z, -y, -z). Label 2 and its
// reverse 2 satisfy 2 + 2 = 0 mod 4.
TEST(ExactTangentRayTests, FoldHingeMatchingFollowsHingeRotation) {
  const ExactVector3 nT2 = normal_of({0, 0, 0}, {0, 0, 1}, {1, 0, 0});
  const ExactVector3 nT3 = normal_of({0, 0, 0}, {0, 1, 0}, {0, 0, 1});
  EXPECT_TRUE(same(nT2, vec(0, 1, 0)));
  EXPECT_TRUE(same(nT3, vec(1, 0, 0)));

  const ExactVector3 hinge = vec(0, 0, 1);
  const auto forward = nearest_branch_label(hinge, nT2, vec(1, 0, 0), nT3, vec(0, 1, 0), true);
  const auto backward = nearest_branch_label(hinge, nT3, vec(0, 1, 0), nT2, vec(1, 0, 0), false);
  ASSERT_TRUE(forward.ok());
  ASSERT_TRUE(backward.ok());
  EXPECT_EQ(forward.value(), 2);
  EXPECT_EQ(backward.value(), 2);
  EXPECT_TRUE(check_reciprocal_labels(forward.value(), backward.value()).ok());
}

// Exact tie on a flat hinge e = x. For u = (1,-1,0) (angle -45 degrees) and
// w = x: D0 = u.w = 1 and D1 = -1, so |D0| = |D1| and the two maximal
// candidates are labels 0 (w, turn +45 degrees) and 3 (-N x w = -y, turn -45
// degrees). The rule takes the positive turn, label 0. Forward: sign D0 = +,
// sign D1 = -, product negative, so the even label wins with sign D0 > 0.
// Backward (fixed x, candidate u): D0 = 1 and D1 = +1, product positive. The odd
// candidate would be the forward choice, so the backward call flips it and takes
// the even candidate, sign D0 > 0, label 0.
// The expectations equal the old label-order values; the reason is now the
// positive turn, not the smaller label.
TEST(ExactTangentRayTests, ExactTieResolvedByPositiveTurn) {
  const ExactVector3 n = vec(0, 0, 1);
  const ExactVector3 hinge = vec(1, 0, 0);
  const auto forward = nearest_branch_label(hinge, n, vec(1, -1, 0), n, vec(1, 0, 0), true);
  ASSERT_TRUE(forward.ok());
  EXPECT_EQ(forward.value(), 0);

  const auto backward = nearest_branch_label(hinge, n, vec(1, 0, 0), n, vec(1, -1, 0), false);
  ASSERT_TRUE(backward.ok());
  EXPECT_EQ(backward.value(), 0);
  EXPECT_TRUE(check_reciprocal_labels(forward.value(), backward.value()).ok());
}

// Same flat hinge and the same ray u = (1,-1,0) on the first face. The second
// face keeps its cross but its representative is each of x, y, -x, -y. The
// rule must pick the +45 degree candidate, the ray x, in every gauge.
// Forward labels are then 0, 3, 2, 1 (x is label 0 of x's cross, 3 of y's
// cross {y,-x,-y,x}, 2 of -x's cross {-x,-y,x,y}, 1 of -y's cross {-y,x,y,-x}).
// Backward labels are the reciprocals -k mod 4: 0, 1, 2, 3.
TEST(ExactTangentRayTests, ExactTieChoosesSamePhysicalTurnInEveryGauge) {
  const ExactVector3 n = vec(0, 0, 1);
  const ExactVector3 hinge = vec(1, 0, 0);
  const ExactVector3 u = vec(1, -1, 0);
  const std::array<ExactVector3, 4> representatives = {vec(1, 0, 0), vec(0, 1, 0), vec(-1, 0, 0),
                                                       vec(0, -1, 0)};
  const std::array<int, 4> forwardLabels = {0, 3, 2, 1};
  const std::array<int, 4> backwardLabels = {0, 1, 2, 3};
  for (std::size_t gauge = 0; gauge < representatives.size(); ++gauge) {
    const ExactVector3 &w = representatives[gauge];
    const auto forward = nearest_branch_label(hinge, n, u, n, w, true);
    ASSERT_TRUE(forward.ok()) << "gauge " << gauge;
    EXPECT_EQ(forward.value(), forwardLabels[gauge]) << "gauge " << gauge;
    EXPECT_TRUE(same(face_cross_rays(n, w)[static_cast<std::size_t>(forward.value())], vec(1, 0, 0)))
        << "gauge " << gauge;

    const auto backward = nearest_branch_label(hinge, n, w, n, u, false);
    ASSERT_TRUE(backward.ok()) << "gauge " << gauge;
    EXPECT_EQ(backward.value(), backwardLabels[gauge]) << "gauge " << gauge;
    EXPECT_TRUE(check_reciprocal_labels(forward.value(), backward.value()).ok()) << "gauge " << gauge;
  }
}

// Cube corner v = 0 with three triangles in consistent orientation:
// T1 = (v,x,y) N=+z rep x; T2 = (v,z,x) N=+y rep x; T3 = (v,y,z) N=+x rep y.
// The positive loop around v (each face hands over across its edge v->b)
// is T1 -> T3 -> T2 -> T1 with labels 3, 2, 0: residue 1.
// The index of a valence-3 quad corner is 1/4, i.e. k = 1, which agrees with
// Poincare-Hopf over the cube's eight corners (8 * 1/4 = 2 = chi).
// The reversed loop has residue 3 = -1 mod 4.
TEST(ExactTangentRayTests, CubeCornerStarResidueMatchesCornerIndex) {
  const ExactVector3 nT1 = vec(0, 0, 1);
  const ExactVector3 nT2 = vec(0, 1, 0);
  const ExactVector3 nT3 = vec(1, 0, 0);
  const ExactVector3 rayT1 = vec(1, 0, 0);
  const ExactVector3 rayT2 = vec(1, 0, 0);
  const ExactVector3 rayT3 = vec(0, 1, 0);
  const ExactVector3 hingeXAxis = vec(1, 0, 0);
  const ExactVector3 hingeYAxis = vec(0, 1, 0);
  const ExactVector3 hingeZAxis = vec(0, 0, 1);

  const auto t1ToT3 = nearest_branch_label(hingeYAxis, nT1, rayT1, nT3, rayT3, true);
  const auto t3ToT2 = nearest_branch_label(hingeZAxis, nT3, rayT3, nT2, rayT2, true);
  const auto t2ToT1 = nearest_branch_label(hingeXAxis, nT2, rayT2, nT1, rayT1, true);
  ASSERT_TRUE(t1ToT3.ok() && t3ToT2.ok() && t2ToT1.ok());
  EXPECT_EQ(t1ToT3.value(), 3);
  EXPECT_EQ(t3ToT2.value(), 2);
  EXPECT_EQ(t2ToT1.value(), 0);
  EXPECT_EQ(quarter_turn_residue({t1ToT3.value(), t3ToT2.value(), t2ToT1.value()}), 1);

  // Reversed loop T1 -> T2 -> T3 -> T1 with labels 0, 2, 1 has residue 3.
  const auto t1ToT2 = nearest_branch_label(hingeXAxis, nT1, rayT1, nT2, rayT2, true);
  const auto t2ToT3 = nearest_branch_label(hingeZAxis, nT2, rayT2, nT3, rayT3, true);
  const auto t3ToT1 = nearest_branch_label(hingeYAxis, nT3, rayT3, nT1, rayT1, true);
  ASSERT_TRUE(t1ToT2.ok() && t2ToT3.ok() && t3ToT1.ok());
  EXPECT_EQ(quarter_turn_residue({t1ToT2.value(), t2ToT3.value(), t3ToT1.value()}), 3);

  // Row permutation: rotating the start of the positive loop keeps the residue.
  EXPECT_EQ(quarter_turn_residue({t3ToT2.value(), t2ToT1.value(), t1ToT3.value()}), 1);
}

TEST(ExactTangentRayTests, ProjectionRefusesVectorParallelToNormal) {
  const auto projected = project_to_face_tangent(vec(0, 0, 1), vec(0, 0, 5));
  ASSERT_FALSE(projected.ok());
  EXPECT_EQ(projected.error(), ExactTangentRayErrorCode::ZeroProjection);
}

TEST(ExactTangentRayTests, ProjectionOfTiltedVectorIsTangentAndUnnormalized) {
  // d = (N.N)u - (N.u)N with N = (0,0,2), u = (1,0,1): d = 4(1,0,1) - 2(0,0,2) = (4,0,0).
  const auto projected = project_to_face_tangent(vec(0, 0, 2), vec(1, 0, 1));
  ASSERT_TRUE(projected.ok());
  EXPECT_TRUE(same(projected.value(), vec(4, 0, 0)));
}

TEST(ExactTangentRayTests, CollinearFaceIsDegenerate) {
  const auto normal = exact_face_normal(vec(0, 0, 0), vec(1, 0, 0), vec(2, 0, 0));
  ASSERT_FALSE(normal.ok());
  EXPECT_EQ(normal.error(), ExactTangentRayErrorCode::DegenerateFace);
}

TEST(ExactTangentRayTests, MatchingRefusesZeroNormalAndNonTangentRay) {
  const ExactVector3 zeroNormal = vec(0, 0, 0);
  const auto degenerate = nearest_branch_label(vec(1, 0, 0), zeroNormal, vec(1, 0, 0),
                                               vec(0, 0, 1), vec(1, 0, 0), true);
  ASSERT_FALSE(degenerate.ok());
  EXPECT_EQ(degenerate.error(), ExactTangentRayErrorCode::DegenerateFace);

  const auto nonTangent = nearest_branch_label(vec(1, 0, 0), vec(0, 0, 1), vec(0, 0, 1),
                                               vec(0, 0, 1), vec(1, 0, 0), true);
  ASSERT_FALSE(nonTangent.ok());
  EXPECT_EQ(nonTangent.error(), ExactTangentRayErrorCode::NonTangentRay);
}

TEST(ExactTangentRayTests, ReciprocityCheckRefusesNonNegatedPair) {
  EXPECT_TRUE(check_reciprocal_labels(1, 3).ok());
  EXPECT_TRUE(check_reciprocal_labels(0, 0).ok());
  const auto refused = check_reciprocal_labels(1, 1);
  ASSERT_FALSE(refused.ok());
  EXPECT_EQ(refused.error(), ExactTangentRayErrorCode::NonReciprocalMatching);
}

// Right isosceles face a=(0,0,0), b=(1,0,0), c=(0,1,0) with N = z. Edge ab is
// the 90 degree turn of edge ca, so only the first of them survives. The
// median at a is the turn of edge bc, and the rail (1,0,5) projects to (1,0,0).
// The rail (0,0,3) projects to zero. Expected order: edges by sorted endpoint
// keys (ca, bc), rails by id (7), then medians by vertex key (c, b).
TEST(ExactTangentRayTests, FaceCandidatesReduceEquivalentCrossesInDeclaredOrder) {
  const std::array<ExactVector3, 3> corners{integer_vector(0, 0, 0),
                                            integer_vector(1, 0, 0),
                                            integer_vector(0, 1, 0)};
  const std::vector<ExactRailTangent> rails{{9, integer_vector(0, 0, 3)},
                                            {7, integer_vector(2, 3, 0)},
                                            {5, integer_vector(1, 0, 5)}};
  const std::vector<ExactFaceCandidate> expected{
      {ExactCandidateSource::IncidentEdge, 0U, integer_vector(0, 1, 0)},
      {ExactCandidateSource::IncidentEdge, 0U, integer_vector(1, -1, 0)},
      {ExactCandidateSource::RailTangent, 7U, integer_vector(2, 3, 0)},
      {ExactCandidateSource::Median, 0U, integer_vector(1, -2, 0)},
      {ExactCandidateSource::Median, 0U, integer_vector(2, -1, 0)},
  };
  const auto result = face_candidate_set(corners, rails);
  ASSERT_TRUE(result.ok());
  EXPECT_TRUE(same_candidates(result.value(), expected));

  // The reversed rail list gives the same candidates: rails order by id.
  const std::vector<ExactRailTangent> reversedRails(rails.rbegin(), rails.rend());
  const auto reversed = face_candidate_set(corners, reversedRails);
  ASSERT_TRUE(reversed.ok());
  EXPECT_TRUE(same_candidates(reversed.value(), expected));
}

// Every vertex order of the same triangle gives the same physical candidates.
TEST(ExactTangentRayTests, FaceCandidatesAreIndependentOfVertexOrder) {
  const std::array<ExactVector3, 3> corners{integer_vector(0, 0, 0),
                                            integer_vector(1, 0, 0),
                                            integer_vector(0, 1, 0)};
  const std::vector<ExactRailTangent> rails{{7, integer_vector(2, 3, 0)},
                                            {5, integer_vector(1, 0, 5)}};
  const auto reference = face_candidate_set(corners, rails);
  ASSERT_TRUE(reference.ok());

  std::array<int, 3> order{0, 1, 2};
  int permutations = 0;
  do {
    const std::array<ExactVector3, 3> permuted{corners[order[0]], corners[order[1]],
                                               corners[order[2]]};
    const auto result = face_candidate_set(permuted, rails);
    ASSERT_TRUE(result.ok());
    EXPECT_TRUE(same_candidates(result.value(), reference.value()));
    ++permutations;
  } while (std::next_permutation(order.begin(), order.end()));
  EXPECT_EQ(permutations, 6);
}

// Flat hinge e = x, both faces with N = z, the matched candidate u = w = (1,1,0).
// X = 1, Y = 1, Q_f = Q_g = 2, D0 = 2 and D1 = 0. So p = 4 - 1 - 1 = 2, q = -2,
// d = 4 and the energy is (2 - 2)/4 = 0.
TEST(ExactTangentRayTests, FlatHingeMatchedCandidatesHaveZeroEnergy) {
  const ExactVector3 normal = integer_vector(0, 0, 1);
  const auto term = hinge_mismatch_term(integer_vector(1, 0, 0), normal,
                                        integer_vector(1, 1, 0), normal,
                                        integer_vector(1, 1, 0), integer(1));
  ASSERT_TRUE(term.ok());
  expect_hinge_term(term.value(), 2, -2, 4, 1);
}

// Flat hinge, u = e = (1,0,0) and w = (1,1,0) at 45 degrees. X_u = 1, Y_u = 0,
// X_w = Y_w = 1, Q_f = 1, Q_g = 2. Then D0^2 = D1^2 = 1, so the energy is
// (2 - 1)/2 = 1/2 with p = 1, q = 0, d = 2. A weight 3 scales p and q only.
TEST(ExactTangentRayTests, FlatHingeFortyFiveDegreePairHasHalfEnergy) {
  const ExactVector3 normal = integer_vector(0, 0, 1);
  const auto unweighted = hinge_mismatch_term(integer_vector(1, 0, 0), normal,
                                              integer_vector(1, 0, 0), normal,
                                              integer_vector(1, 1, 0), integer(1));
  ASSERT_TRUE(unweighted.ok());
  expect_hinge_term(unweighted.value(), 1, 0, 2, 1);

  const auto weighted = hinge_mismatch_term(integer_vector(1, 0, 0), normal,
                                            integer_vector(1, 0, 0), normal,
                                            integer_vector(1, 1, 0), integer(3));
  ASSERT_TRUE(weighted.ok());
  expect_hinge_term(weighted.value(), 3, 0, 2, 1);
}

// Fold hinge e = y with N_f = z (A = 1) and N_g = (1,0,1) (B = 2). AB = 2 is not
// a square. u = (1,1,0) gives X_u = 1, Y_u = -1; w = (1,1,-1) gives X_w = 1,
// Y_w = -2. Q_f = 2, Q_g = 6, d = 12. D0 = sqrt2 + 2 and D1 = 2 - sqrt2, so D0 is
// the nearer branch. Then p = 12 - 4 - 2 = 6, q = -2 * 1 * 1 * (-1)(-2) = -4, and
// the energy is (6 - 4 sqrt2)/12 = (3 - 2 sqrt2)/6.
TEST(ExactTangentRayTests, FoldHingeTermMatchesHandDerivedTriple) {
  const ExactVector3 fNormal = integer_vector(0, 0, 1);
  const ExactVector3 gNormal = integer_vector(1, 0, 1);
  const auto term = hinge_mismatch_term(integer_vector(0, 1, 0), fNormal,
                                        integer_vector(1, 1, 0), gNormal,
                                        integer_vector(1, 1, -1), integer(1));
  ASSERT_TRUE(term.ok());
  expect_hinge_term(term.value(), 6, -4, 12, 2);

  // The radicand is the hinge's AB for any candidate pair on this hinge.
  const auto other = hinge_mismatch_term(integer_vector(0, 1, 0), fNormal,
                                         integer_vector(1, 0, 0), gNormal,
                                         integer_vector(1, 1, -1), integer(1));
  ASSERT_TRUE(other.ok());
  EXPECT_TRUE(other.value().radicand == integer(2));
}

TEST(ExactTangentRayTests, HingeTermRefusesZeroTangentAndNonTangentRay) {
  const ExactVector3 normal = integer_vector(0, 0, 1);
  const auto zeroRay = hinge_mismatch_term(integer_vector(1, 0, 0), normal,
                                           integer_vector(0, 0, 0), normal,
                                           integer_vector(1, 1, 0), integer(1));
  EXPECT_FALSE(zeroRay.ok());
  const auto tilted = hinge_mismatch_term(integer_vector(1, 0, 0), normal,
                                          integer_vector(1, 0, 1), normal,
                                          integer_vector(1, 1, 0), integer(1));
  ASSERT_FALSE(tilted.ok());
  EXPECT_EQ(tilted.error(), ExactTangentRayErrorCode::NonTangentRay);
}

// sqrt(8) - 2 sqrt(2) = 0 exactly: the square classes cancel, so the sign is
// the rational part's, including an exact Zero.
TEST(ExactTangentRayTests, CancellingRadicalsGiveTheRationalSign) {
  const std::vector<FieldExactSquareRootTerm> terms{{integer(1), integer(8)},
                                                    {integer(-2), integer(2)}};
  EXPECT_EQ(decide_rational_plus_square_root_sum(integer(0), terms).value(),
            FieldExactSignDecision::Zero);
  EXPECT_EQ(decide_rational_plus_square_root_sum(integer(1), terms).value(),
            FieldExactSignDecision::Positive);
  EXPECT_EQ(decide_rational_plus_square_root_sum(integer(-1), terms).value(),
            FieldExactSignDecision::Negative);
}

// Two distinct square classes, decided by enclosures.
// sqrt2 - sqrt3 < 0 and 1 + sqrt2 - sqrt3 = 0.6795... > 0.
TEST(ExactTangentRayTests, DistinctSquareClassesAreDecidedByEnclosure) {
  const std::vector<FieldExactSquareRootTerm> terms{{integer(1), integer(2)},
                                                    {integer(-1), integer(3)}};
  EXPECT_EQ(decide_rational_plus_square_root_sum(integer(0), terms).value(),
            FieldExactSignDecision::Negative);
  EXPECT_EQ(decide_rational_plus_square_root_sum(integer(1), terms).value(),
            FieldExactSignDecision::Positive);
}

// a = 2^2800, N = 2^1400, D = 2N - sqrt(a+1) - sqrt(a-1) is positive and at most
// 2^-4200. Both operands are 2801 bits wide, so the class check refuses. The
// enclosures stop at 4096 - 2801 = 1295 fractional bits, which cannot decide D,
// so the sign is Unresolved. The result is deterministic and is not a decrease.
TEST(ExactTangentRayTests, NearCancellationAtWidthCapIsUnresolved) {
  const FieldExactRational a = power_of_two(2800);
  const std::vector<FieldExactSquareRootTerm> terms{{integer(2), a},
                                                    {integer(-1), a + integer(1)},
                                                    {integer(-1), a - integer(1)}};
  const auto first = decide_rational_plus_square_root_sum(integer(0), terms);
  ASSERT_TRUE(first.has_value());
  EXPECT_EQ(*first, FieldExactSignDecision::Unresolved);
  EXPECT_EQ(decide_rational_plus_square_root_sum(integer(0), terms).value(), *first);
  EXPECT_FALSE(certified_decrease(*first));
}

// A radicand of 2^4096 is 4097 bits wide, which is beyond the width cap.
TEST(ExactTangentRayTests, RadicandBeyondWidthCapIsWidthExceeded) {
  const std::vector<FieldExactSquareRootTerm> terms{{integer(1), power_of_two(4096)}};
  EXPECT_EQ(decide_rational_plus_square_root_sum(integer(0), terms).value(),
            FieldExactSignDecision::WidthExceeded);
}

TEST(ExactTangentRayTests, OnlyCertifiedNegativeChangeIsADecrease) {
  EXPECT_TRUE(certified_decrease(FieldExactSignDecision::Negative));
  EXPECT_FALSE(certified_decrease(FieldExactSignDecision::Zero));
  EXPECT_FALSE(certified_decrease(FieldExactSignDecision::Positive));
  EXPECT_FALSE(certified_decrease(FieldExactSignDecision::Unresolved));
  EXPECT_FALSE(certified_decrease(FieldExactSignDecision::WidthExceeded));
}

// Unchanged candidates on a fold hinge give an exact Zero delta, and a change
// across hinges with different radicands is refused.
TEST(ExactTangentRayTests, UnchangedCandidateHasExactZeroEnergyDelta) {
  const ExactVector3 fNormal = integer_vector(0, 0, 1);
  const ExactVector3 gNormal = integer_vector(1, 0, 1);
  const auto term = hinge_mismatch_term(integer_vector(0, 1, 0), fNormal,
                                        integer_vector(1, 1, 0), gNormal,
                                        integer_vector(1, 1, -1), integer(1));
  ASSERT_TRUE(term.ok());
  const auto unchanged = certified_energy_delta_sign({{term.value(), term.value()}});
  ASSERT_TRUE(unchanged.ok());
  EXPECT_EQ(unchanged.value(), FieldExactSignDecision::Zero);

  const auto other = hinge_mismatch_term(integer_vector(1, 0, 0), integer_vector(0, 0, 1),
                                         integer_vector(0, 1, 0), integer_vector(0, 0, 1),
                                         integer_vector(1, 0, 0), integer(1));
  ASSERT_TRUE(other.ok());
  const auto mismatched =
      certified_energy_delta_sign({{term.value(), other.value()}});
  ASSERT_FALSE(mismatched.ok());
  EXPECT_EQ(mismatched.error(), ExactTangentRayErrorCode::InvalidHinge);
}
