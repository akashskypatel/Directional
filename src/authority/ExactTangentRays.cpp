#include <directional/authority/ExactTangentRays.h>

namespace directional::authority {
namespace {

using Rational = FieldExactRational;

Rational zero() { return Rational::from_integer(0); }

bool is_zero_vector(const ExactVector3 &v) {
  return v[0] == zero() && v[1] == zero() && v[2] == zero();
}

Rational dot(const ExactVector3 &a, const ExactVector3 &b) {
  return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

ExactVector3 cross(const ExactVector3 &a, const ExactVector3 &b) {
  return {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2],
          a[0] * b[1] - a[1] * b[0]};
}

ExactVector3 negate(const ExactVector3 &v) { return {-v[0], -v[1], -v[2]}; }

ExactVector3 scale(const Rational &s, const ExactVector3 &v) {
  return {s * v[0], s * v[1], s * v[2]};
}

ExactVector3 subtract(const ExactVector3 &a, const ExactVector3 &b) {
  return {a[0] - b[0], a[1] - b[1], a[2] - b[2]};
}

int sign_of(const Rational &value) {
  if (value < zero()) return -1;
  if (zero() < value) return 1;
  return 0;
}

/** Sign of c + k*sqrt(q) for rational c, k and q > 0, by exact squaring. */
int sign_affine_sqrt(const Rational &c, const Rational &k, const Rational &q) {
  const int signC = sign_of(c);
  const int signK = sign_of(k);
  if (signK == 0) return signC;
  if (signC == 0 || signC == signK) return signK;
  // Opposite signs: the sign follows whichever of |c| and |k|*sqrt(q) is larger.
  const int magnitudeOrder = sign_of(c * c - k * k * q);
  if (magnitudeOrder > 0) return signC;
  if (magnitudeOrder < 0) return signK;
  return 0;
}

/** Sign of a*sqrt(qa) + b*sqrt(qb) for rational a, b and qa, qb > 0. */
int sign_two_roots(const Rational &a, const Rational &qa, const Rational &b,
                   const Rational &qb) {
  const int signA = sign_of(a);
  const int signB = sign_of(b);
  if (signA == 0) return signB;
  if (signB == 0 || signA == signB) return signA;
  const int magnitudeOrder = sign_of(a * a * qa - b * b * qb);
  if (magnitudeOrder > 0) return signA;
  if (magnitudeOrder < 0) return signB;
  return 0;
}

int normalized_label(int label) { return ((label % 4) + 4) % 4; }

} // namespace

std::optional<ExactVector3>
exact_point(const std::array<double, 3> &coordinates) {
  ExactVector3 point{};
  for (std::size_t axis = 0; axis < 3; ++axis) {
    auto value = Rational::from_double_exact(coordinates[axis]);
    if (!value) return std::nullopt;
    point[axis] = *value;
  }
  return point;
}

ExactTangentRayResult<ExactVector3>
exact_face_normal(const ExactVector3 &a, const ExactVector3 &b, const ExactVector3 &c) {
  const ExactVector3 normal = cross(subtract(b, a), subtract(c, a));
  if (is_zero_vector(normal)) {
    return {ExactTangentRayErrorCode::DegenerateFace};
  }
  return {normal};
}

ExactTangentRayResult<ExactVector3>
project_to_face_tangent(const ExactVector3 &faceNormal, const ExactVector3 &raw) {
  const Rational normalSquared = dot(faceNormal, faceNormal);
  if (normalSquared == zero()) return {ExactTangentRayErrorCode::DegenerateFace};
  const ExactVector3 tangent =
      subtract(scale(normalSquared, raw), scale(dot(faceNormal, raw), faceNormal));
  if (is_zero_vector(tangent)) return {ExactTangentRayErrorCode::ZeroProjection};
  return {tangent};
}

std::array<ExactVector3, 4> face_cross_rays(const ExactVector3 &faceNormal,
                                            const ExactVector3 &tangent) {
  const ExactVector3 quarterTurn = cross(faceNormal, tangent);
  return {tangent, quarterTurn, negate(tangent), negate(quarterTurn)};
}

ExactTangentRayResult<int>
nearest_branch_label(const ExactVector3 &hinge, const ExactVector3 &fNormal,
                     const ExactVector3 &fRay, const ExactVector3 &gNormal,
                     const ExactVector3 &gRay, bool forwardIsCanonical) {
  if (is_zero_vector(hinge) || dot(hinge, fNormal) != zero() ||
      dot(hinge, gNormal) != zero()) {
    return {ExactTangentRayErrorCode::InvalidHinge};
  }
  if (is_zero_vector(fNormal) || is_zero_vector(gNormal)) {
    return {ExactTangentRayErrorCode::DegenerateFace};
  }
  if (is_zero_vector(fRay) || is_zero_vector(gRay)) {
    return {ExactTangentRayErrorCode::ZeroProjection};
  }
  if (dot(fRay, fNormal) != zero() || dot(gRay, gNormal) != zero()) {
    return {ExactTangentRayErrorCode::NonTangentRay};
  }

  // Hinge-frame coordinates. With n = |N| and P = (X*n_f, Y), P is a positive
  // multiple of the unit-frame image of the ray, so angles are read from P.
  // Rotating the g side by +90 degrees is P -> (-Y, X*n_g).
  //   D0 = P_u . P_w          = X_u X_w sqrt(AB) + Y_u Y_w
  //   D1 = P_u . rot(P_w)     = -X_u Y_w sqrt(A) + Y_u X_w sqrt(B)
  // The four candidate cosines are proportional to D0, D1, -D0, -D1.
  // The nearest candidate is the largest of these, decided by exact sign tests.
  const Rational xu = dot(fRay, hinge);
  const Rational yu = dot(fRay, cross(fNormal, hinge));
  const Rational xw = dot(gRay, hinge);
  const Rational yw = dot(gRay, cross(gNormal, hinge));
  const Rational a = dot(fNormal, fNormal);
  const Rational b = dot(gNormal, gNormal);
  const Rational ab = a * b;

  // sign(D0^2 - D1^2): the cross term carries sqrt(AB) only.
  const Rational squareConstant = (a * xu * xu - yu * yu) * (b * xw * xw - yw * yw);
  const Rational squareCross = Rational::from_integer(4) * xu * xw * yu * yw;
  const int squareOrder = sign_affine_sqrt(squareConstant, squareCross, ab);
  const int signD0 = sign_affine_sqrt(yu * yw, xu * xw, ab);
  const int signD1 = sign_two_roots(-(xu * yw), a, yu * xw, b);

  const auto labelFromSign = [](int sign, int positiveLabel, int negativeLabel) {
    return sign > 0 ? positiveLabel : negativeLabel;
  };

  if (squareOrder > 0) {
    if (signD0 == 0) return {ExactTangentRayErrorCode::UnresolvedTie};
    return {labelFromSign(signD0, 0, 2)};
  }
  if (squareOrder < 0) {
    if (signD1 == 0) return {ExactTangentRayErrorCode::UnresolvedTie};
    return {labelFromSign(signD1, 1, 3)};
  }

  // Exact tie: |D0| = |D1| with both nonzero, so one candidate from {0,2} and
  // one from {1,3} attain the maximum. The smaller canonical label wins; the
  // backward call maps labels through negation so both name the same pair.
  if (signD0 == 0 || signD1 == 0) return {ExactTangentRayErrorCode::UnresolvedTie};
  const int tiedEven = labelFromSign(signD0, 0, 2);
  const int tiedOdd = labelFromSign(signD1, 1, 3);
  const auto canonicalKey = [forwardIsCanonical](int label) {
    return forwardIsCanonical ? label : normalized_label(-label);
  };
  return {canonicalKey(tiedEven) < canonicalKey(tiedOdd) ? tiedEven : tiedOdd};
}

ExactTangentRayResult<int> check_reciprocal_labels(int forwardLabel, int backwardLabel) {
  const int forward = normalized_label(forwardLabel);
  if (normalized_label(forward + backwardLabel) != 0) {
    return {ExactTangentRayErrorCode::NonReciprocalMatching};
  }
  return {forward};
}

int quarter_turn_residue(const std::vector<int> &starLabels) {
  int sum = 0;
  for (const int label : starLabels) sum += normalized_label(label);
  return normalized_label(sum);
}

} // namespace directional::authority
