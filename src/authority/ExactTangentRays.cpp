#include <directional/authority/ExactTangentRays.h>

#include <algorithm>
#include <cstddef>
#include <numeric>
#include <utility>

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

ExactVector3 add(const ExactVector3 &a, const ExactVector3 &b) {
  return {a[0] + b[0], a[1] + b[1], a[2] + b[2]};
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

struct HingeCoordinates {
  Rational x;             // X = u.e
  Rational y;             // Y = u.(N x e)
  Rational normalSquared; // N.N
};

HingeCoordinates hinge_coordinates(const ExactVector3 &hinge, const ExactVector3 &normal,
                                   const ExactVector3 &ray) {
  return {dot(ray, hinge), dot(ray, cross(normal, hinge)), dot(normal, normal)};
}

// Sign of D0^2 - D1^2 for the hinge-frame coordinates, where
//   D0 = Xu Xw sqrt(AB) + Yu Yw         and   D1 = -Xu Yw sqrt(A) + Yu Xw sqrt(B).
// Positive when D0 is the nearer branch (larger |cosine|).
int branch_square_order(const HingeCoordinates &f, const HingeCoordinates &g) {
  const Rational squareConstant = (f.normalSquared * f.x * f.x - f.y * f.y) *
                                  (g.normalSquared * g.x * g.x - g.y * g.y);
  const Rational squareCross = Rational::from_integer(4) * f.x * g.x * f.y * g.y;
  return sign_affine_sqrt(squareConstant, squareCross, f.normalSquared * g.normalSquared);
}

// Shape checks shared by the matching and the energy term, in declared order.
std::optional<ExactTangentRayErrorCode>
hinge_pair_error(const ExactVector3 &hinge, const ExactVector3 &fNormal,
                 const ExactVector3 &fRay, const ExactVector3 &gNormal,
                 const ExactVector3 &gRay) {
  if (is_zero_vector(hinge) || dot(hinge, fNormal) != zero() ||
      dot(hinge, gNormal) != zero()) {
    return ExactTangentRayErrorCode::InvalidHinge;
  }
  if (is_zero_vector(fNormal) || is_zero_vector(gNormal)) {
    return ExactTangentRayErrorCode::DegenerateFace;
  }
  if (is_zero_vector(fRay) || is_zero_vector(gRay)) {
    return ExactTangentRayErrorCode::ZeroProjection;
  }
  if (dot(fRay, fNormal) != zero() || dot(gRay, gNormal) != zero()) {
    return ExactTangentRayErrorCode::NonTangentRay;
  }
  return std::nullopt;
}

// Two nonzero vectors give the same cross when one is a positive multiple of the other.
bool is_positive_multiple(const ExactVector3 &a, const ExactVector3 &b) {
  return is_zero_vector(cross(a, b)) && zero() < dot(a, b);
}

// Representative sign: the first nonzero coordinate is positive. d and -d share a cross.
ExactVector3 normalize_sign(const ExactVector3 &v) {
  for (const Rational &coordinate : v) {
    if (coordinate < zero()) return negate(v);
    if (zero() < coordinate) return v;
  }
  return v;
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
  if (const auto error = hinge_pair_error(hinge, fNormal, fRay, gNormal, gRay)) {
    return {*error};
  }

  // With n = |N| and P = (X*n_f, Y), P is a positive multiple of the
  // unit-frame image of the ray, so angles are read from P. Rotating the g side
  // by +90 degrees is P -> (-Y, X*n_g). The candidate cosines are proportional
  // to D0, D1, -D0, -D1 (see branch_square_order); the nearest is the largest,
  // decided by exact sign tests.
  const HingeCoordinates f = hinge_coordinates(hinge, fNormal, fRay);
  const HingeCoordinates g = hinge_coordinates(hinge, gNormal, gRay);
  const Rational ab = f.normalSquared * g.normalSquared;
  const int squareOrder = branch_square_order(f, g);
  const int signD0 = sign_affine_sqrt(f.y * g.y, f.x * g.x, ab);
  const int signD1 = sign_two_roots(-(f.x * g.y), f.normalSquared, f.y * g.x, g.normalSquared);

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

  // Exact tie: |D0| = |D1| with both nonzero. The two maximal candidates are
  // mirror images about the first ray, so one turns positively (counterclockwise
  // about the canonical face's normal, in the frame (e, N x e)) and one negatively.
  // The positive one is chosen, so the physical turn does not depend on the
  // representative gauge. The turn is read from signs without roots, using
  // P x (R Q) = P.Q for the quarter turn R with R^2 = -1: the cross of P with the
  // candidates is D0 for label 1, -D0 for label 3, -D1 for label 0 and D1 for
  // label 2. So the odd candidate turns positively iff sign(D0) sign(D1) > 0.
  // A backward call has the canonical face as the candidate, so it takes the
  // negative turn from its fixed ray, which is the positive turn from the
  // canonical face. That names the reciprocal pair, so r_gf = -r_fg holds.
  if (signD0 == 0 || signD1 == 0) return {ExactTangentRayErrorCode::UnresolvedTie};
  const bool oddTurnsPositively = signD0 * signD1 > 0;
  if (oddTurnsPositively == forwardIsCanonical) return {signD1 > 0 ? 1 : 3};
  return {signD0 > 0 ? 0 : 2};
}

ExactTangentRayResult<std::vector<ExactFaceCandidate>>
face_candidate_set(const std::array<ExactVector3, 3> &corners,
                   const std::vector<ExactRailTangent> &rails) {
  const auto normal = exact_face_normal(corners[0], corners[1], corners[2]);
  if (!normal.ok()) return {normal.error()};
  const ExactVector3 &faceNormal = normal.value();

  // Declared order: incident edges by sorted endpoint keys, rails by id, then
  // medians 3v - (a+b+c) by the opposite vertex key. Keys are exact, so the
  // order does not depend on the row or vertex order of the source mesh.
  struct RawCandidate {
    ExactCandidateSource source;
    std::uint64_t railId;
    ExactVector3 raw;
  };
  using EdgeKey = std::pair<ExactVector3, ExactVector3>;
  std::vector<std::pair<EdgeKey, ExactVector3>> edges;
  for (std::size_t i = 0; i < 3; ++i) {
    const std::size_t j = (i + 1) % 3;
    const ExactVector3 &first = corners[i];
    const ExactVector3 &second = corners[j];
    const bool ordered = second < first;
    edges.push_back({ordered ? EdgeKey{second, first} : EdgeKey{first, second},
                     subtract(second, first)});
  }
  std::sort(edges.begin(), edges.end(),
            [](const auto &left, const auto &right) { return left.first < right.first; });

  std::vector<RawCandidate> raws;
  for (const auto &edge : edges) {
    raws.push_back({ExactCandidateSource::IncidentEdge, 0U, edge.second});
  }
  std::vector<ExactRailTangent> sortedRails = rails;
  std::stable_sort(sortedRails.begin(), sortedRails.end(),
                   [](const ExactRailTangent &left, const ExactRailTangent &right) {
                     return left.id < right.id;
                   });
  for (const auto &rail : sortedRails) {
    raws.push_back({ExactCandidateSource::RailTangent, rail.id, rail.tangent});
  }
  const ExactVector3 corner3Sum = add(corners[0], add(corners[1], corners[2]));
  std::vector<ExactVector3> vertexKeys(corners.begin(), corners.end());
  std::sort(vertexKeys.begin(), vertexKeys.end());
  for (const auto &corner : vertexKeys) {
    raws.push_back({ExactCandidateSource::Median, 0U,
                    subtract(scale(Rational::from_integer(3), corner), corner3Sum)});
  }

  // Each raw vector is projected; zero projections are skipped. Equivalent
  // crosses keep the earlier candidate.
  std::vector<ExactFaceCandidate> kept;
  for (const auto &raw : raws) {
    const auto projected = project_to_face_tangent(faceNormal, raw.raw);
    if (!projected.ok()) continue;
    const ExactVector3 &tangent = projected.value();
    const bool sameCross = std::any_of(
        kept.begin(), kept.end(), [&](const ExactFaceCandidate &candidate) {
          const auto rays = face_cross_rays(faceNormal, candidate.tangent);
          return std::any_of(rays.begin(), rays.end(), [&](const ExactVector3 &ray) {
            return is_positive_multiple(ray, tangent);
          });
        });
    if (!sameCross) kept.push_back({raw.source, raw.railId, normalize_sign(tangent)});
  }
  return {kept};
}

ExactTangentRayResult<ExactHingeEnergyTerm>
hinge_mismatch_term(const ExactVector3 &hinge, const ExactVector3 &fNormal,
                    const ExactVector3 &fTangent, const ExactVector3 &gNormal,
                    const ExactVector3 &gTangent, const Rational &weight) {
  if (const auto error = hinge_pair_error(hinge, fNormal, fTangent, gNormal, gTangent)) {
    return {*error};
  }
  // Derivation. With P_u = (X_u n_f, Y_u) and P_w as in nearest_branch_label,
  // Q_f = P_u.P_u = X_u^2 A + Y_u^2 and Q_g = X_w^2 B + Y_w^2 are rational, and
  // the cosine of the nearer matched axis is D / sqrt(Q_f Q_g) with
  //   D0^2 = X_u^2 X_w^2 AB + Y_u^2 Y_w^2 + 2 X_u X_w Y_u Y_w sqrt(AB),
  //   D1^2 = X_u^2 Y_w^2 A + Y_u^2 X_w^2 B - 2 X_u X_w Y_u Y_w sqrt(AB).
  // So min sin^2 = 1 - D^2/(Q_f Q_g) = (p + q sqrt(AB)) / (Q_f Q_g) with
  //   D0 branch: p = Q_f Q_g - Y_u^2 Y_w^2 - X_u^2 X_w^2 AB, q = -2 X_u X_w Y_u Y_w,
  //   D1 branch: p = Q_f Q_g - X_u^2 Y_w^2 A - Y_u^2 X_w^2 B, q = +2 X_u X_w Y_u Y_w.
  // The radicand is AB, which depends only on the hinge. Each term is then
  // scaled by the rational weight. The branch is the one with D^2 >= the other.
  const HingeCoordinates f = hinge_coordinates(hinge, fNormal, fTangent);
  const HingeCoordinates g = hinge_coordinates(hinge, gNormal, gTangent);
  const Rational radicand = f.normalSquared * g.normalSquared;
  const Rational quadraticNorms =
      (f.x * f.x * f.normalSquared + f.y * f.y) *
      (g.x * g.x * g.normalSquared + g.y * g.y);
  const Rational crossProduct = f.x * g.x * f.y * g.y;
  Rational p;
  Rational q;
  if (branch_square_order(f, g) >= 0) {
    p = quadraticNorms - f.y * f.y * g.y * g.y - f.x * f.x * g.x * g.x * radicand;
    q = Rational::from_integer(-2) * crossProduct;
  } else {
    p = quadraticNorms - (f.x * g.y) * (f.x * g.y) * f.normalSquared -
        (f.y * g.x) * (f.y * g.x) * g.normalSquared;
    q = Rational::from_integer(2) * crossProduct;
  }
  return {ExactHingeEnergyTerm{weight * p, weight * q, quadraticNorms, radicand}};
}

ExactTangentRayResult<FieldExactSignDecision>
certified_energy_delta_sign(const std::vector<ExactHingeCandidateChange> &changes) {
  Rational rationalPart = zero();
  std::vector<FieldExactSquareRootTerm> radicals;
  for (const auto &change : changes) {
    if (change.before.radicand != change.after.radicand) {
      return {ExactTangentRayErrorCode::InvalidHinge};
    }
    rationalPart = rationalPart + change.after.p / change.after.denominator -
                   change.before.p / change.before.denominator;
    const Rational coefficient =
        change.after.q / change.after.denominator - change.before.q / change.before.denominator;
    radicals.push_back({coefficient, change.before.radicand});
  }
  const auto decision = decide_rational_plus_square_root_sum(rationalPart, radicals);
  if (!decision.has_value()) return {ExactTangentRayErrorCode::InvalidRadicand};
  return {*decision};
}

ExactTangentRayResult<int> check_reciprocal_labels(int forwardLabel, int backwardLabel) {
  const int forward = normalized_label(forwardLabel);
  if (normalized_label(forward + backwardLabel) != 0) {
    return {ExactTangentRayErrorCode::NonReciprocalMatching};
  }
  return {forward};
}

std::vector<std::size_t>
canonical_face_order(const std::vector<std::array<ExactVector3, 3>> &faceCorners) {
  std::vector<std::array<ExactVector3, 3>> sortedKeys(faceCorners);
  for (auto &keys : sortedKeys) std::sort(keys.begin(), keys.end());
  std::vector<std::size_t> order(faceCorners.size());
  std::iota(order.begin(), order.end(), std::size_t{0});
  std::stable_sort(order.begin(), order.end(), [&](std::size_t left, std::size_t right) {
    return sortedKeys[left] < sortedKeys[right];
  });
  return order;
}

ExactVector3 canonical_edge_hinge(const ExactVector3 &first, const ExactVector3 &second) {
  return second < first ? subtract(first, second) : subtract(second, first);
}

ExactEdgeLabelResult exact_interior_edge_label(const ExactVector3 &hinge,
                                               const ExactVector3 &forwardNormal,
                                               const ExactVector3 &forwardRay,
                                               const ExactVector3 &backwardNormal,
                                               const ExactVector3 &backwardRay) {
  const auto forwardLabel =
      nearest_branch_label(hinge, forwardNormal, forwardRay, backwardNormal, backwardRay, true);
  const auto backwardLabel =
      nearest_branch_label(hinge, backwardNormal, backwardRay, forwardNormal, forwardRay, false);
  if (!forwardLabel.ok()) {
    return ExactEdgeLabelFailure{forwardLabel.error(), ExactEdgeLabelSource::ForwardRay};
  }
  if (!backwardLabel.ok()) {
    return ExactEdgeLabelFailure{backwardLabel.error(), ExactEdgeLabelSource::BackwardRay};
  }
  const auto reciprocal = check_reciprocal_labels(forwardLabel.value(), backwardLabel.value());
  if (!reciprocal.ok()) {
    return ExactEdgeLabelFailure{reciprocal.error(), ExactEdgeLabelSource::Reciprocity};
  }
  return reciprocal.value();
}

int quarter_turn_residue(const std::vector<int> &starLabels) {
  int sum = 0;
  for (const int label : starLabels) sum += normalized_label(label);
  return normalized_label(sum);
}

} // namespace directional::authority
