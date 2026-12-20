#include <directional/authority/ExactTangentRays.h>

#include <gtest/gtest.h>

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

ExactVector3 vec(double x, double y, double z) { return *exact_point({x, y, z}); }

bool same(const ExactVector3 &a, const ExactVector3 &b) {
  return a[0] == b[0] && a[1] == b[1] && a[2] == b[2];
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

// Exact tie on a flat hinge e = x. For u = (1,-1,0) and w = (1,0,0) the
// unfolded cosines are equal: D0 = 1 for w, and D1 = -1 for the rotated ray
// N x w = y, so |D0| = |D1| = 1 and the candidates are labels 0 and 3. The
// canonical order picks label 0. Picking label 3 would violate the declared
// order.
TEST(ExactTangentRayTests, ExactTieResolvedByCanonicalLabel) {
  const ExactVector3 n = vec(0, 0, 1);
  const ExactVector3 hinge = vec(1, 0, 0);
  const auto forward = nearest_branch_label(hinge, n, vec(1, -1, 0), n, vec(1, 0, 0), true);
  ASSERT_TRUE(forward.ok());
  EXPECT_EQ(forward.value(), 0);

  // The backward call names the same physical pair: the tie set is {0,1}
  // in its own labels, and the canonical key picks 0 again.
  const auto backward = nearest_branch_label(hinge, n, vec(1, 0, 0), n, vec(1, -1, 0), false);
  ASSERT_TRUE(backward.ok());
  EXPECT_EQ(backward.value(), 0);
  EXPECT_TRUE(check_reciprocal_labels(forward.value(), backward.value()).ok());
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
