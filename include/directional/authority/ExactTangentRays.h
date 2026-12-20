#pragma once

#include <directional/authority/FieldTransportAtlas.h>

#include <array>
#include <cstdint>
#include <optional>
#include <variant>
#include <vector>

namespace directional::authority {

/**
 * Exact tangent-ray algebra for the factorization-free cross-field proposal.
 *
 * Vectors are exact rationals over the dyadic coordinates of the source mesh.
 * Nothing here takes a square root or uses floating point: where a comparison
 * involves the face-area factors |N| it is decided by exact sign tests on
 * squares (see nearest_branch_label).
 */
using ExactVector3 = std::array<FieldExactRational, 3>;

enum class ExactTangentRayErrorCode : std::uint8_t {
  ZeroProjection,        ///< raw vector is parallel to the face normal
  DegenerateFace,        ///< face normal is zero (collinear vertices)
  InvalidHinge,          ///< shared edge is zero or not tangent to both faces
  NonTangentRay,         ///< representative ray is not tangent to its face
  NonReciprocalMatching, ///< backward matching is not the negated forward matching
  UnresolvedTie,         ///< tie that the declared order cannot resolve (internal invariant)
};

template <class T> struct ExactTangentRayResult {
  std::variant<T, ExactTangentRayErrorCode> outcome;

  [[nodiscard]] bool ok() const { return std::holds_alternative<T>(outcome); }
  [[nodiscard]] const T &value() const { return std::get<T>(outcome); }
  [[nodiscard]] ExactTangentRayErrorCode error() const {
    return std::get<ExactTangentRayErrorCode>(outcome);
  }
};

/** Exact point from three finite binary64 coordinates (dyadic, hence exact). */
[[nodiscard]] std::optional<ExactVector3>
exact_point(const std::array<double, 3> &coordinates);

/** N = (b-a) x (c-a) for an oriented triangle; zero normal is DegenerateFace. */
[[nodiscard]] ExactTangentRayResult<ExactVector3>
exact_face_normal(const ExactVector3 &a, const ExactVector3 &b, const ExactVector3 &c);

/**
 * Tangent representative d = (N.N)u - (N.u)N of a raw vector u (no
 * normalization). Zero projection and zero normal are refused.
 */
[[nodiscard]] ExactTangentRayResult<ExactVector3>
project_to_face_tangent(const ExactVector3 &faceNormal, const ExactVector3 &raw);

/** The four rays d, N x d, -d, -(N x d) of the cross of a face. Index 0 is d. */
[[nodiscard]] std::array<ExactVector3, 4>
face_cross_rays(const ExactVector3 &faceNormal, const ExactVector3 &tangent);

/**
 * Branch label j in {0,1,2,3} of the cross of face g nearest to the ray
 * face_cross_rays(fN, fRay)[0], measured in the hinge frame of the shared
 * edge `hinge`. The label pairs face_cross_rays(fN,fRay)[i] with
 * face_cross_rays(gN,gRay)[(i+j) mod 4].
 *
 * `forwardIsCanonical` selects the direction of the directed adjacency that
 * the tie order refers to. Exact ties are broken toward the smallest label in
 * that canonical direction, so the backward call (flag false) names the same
 * physical pair as the forward call with the opposite sign.
 */
[[nodiscard]] ExactTangentRayResult<int>
nearest_branch_label(const ExactVector3 &hinge, const ExactVector3 &fNormal,
                     const ExactVector3 &fRay, const ExactVector3 &gNormal,
                     const ExactVector3 &gRay, bool forwardIsCanonical);

/** Checks r_gf == -r_fg in Z/4 for a reciprocal pair of matchings. */
[[nodiscard]] ExactTangentRayResult<int> check_reciprocal_labels(int forwardLabel,
                                                                 int backwardLabel);

/**
 * Quarter-turn residue of a positively oriented star: the sum of its matching
 * labels mod 4. This is k mod 4 for the vertex index k/4 (DESIGN "Index budget").
 * The integer lift k is not determined by the labels alone.
 */
[[nodiscard]] int quarter_turn_residue(const std::vector<int> &starLabels);

} // namespace directional::authority
