#pragma once

#include <directional/authority/FieldExactSquareRoots.h>
#include <directional/authority/FieldTransportAtlas.h>

#include <array>
#include <cstddef>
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
  InvalidRadicand,       ///< a hinge radicand is negative, so no square root sign is defined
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

/** Rail tangent with a source-independent id that orders candidates. */
struct ExactRailTangent {
  std::uint64_t id;
  ExactVector3 tangent;
};

enum class ExactCandidateSource : std::uint8_t { IncidentEdge, RailTangent, Median };

/** A candidate tangent. Its sign is normalized (first nonzero coordinate positive). */
struct ExactFaceCandidate {
  ExactCandidateSource source;
  std::uint64_t railId; ///< rail candidates only; zero otherwise
  ExactVector3 tangent;
};

/**
 * Finite candidate set of a triangle face with corners a, b, c: the three
 * incident edge directions, the given rail tangents, and the three medians
 * 3v - (a+b+c). Each raw vector is projected to the face tangent plane and
 * zero projections are skipped. Candidates with the same cross (one is a
 * positive multiple of a ray of the other's cross) are reduced to the first
 * in the order: edges by sorted endpoint keys, then rails by id, then medians
 * by opposite vertex key. The result depends only on the physical face.
 */
[[nodiscard]] ExactTangentRayResult<std::vector<ExactFaceCandidate>>
face_candidate_set(const std::array<ExactVector3, 3> &corners,
                   const std::vector<ExactRailTangent> &rails);

/**
 * Exact weighted squared-sine term of one regular hinge for a pair of
 * candidates: weight * min over matched axes of sin^2, which equals
 * weight * (1 - D^2 / (Q_f Q_g)) for the nearer branch D. The term is
 * (p + q*sqrt(radicand)) / denominator with rationals p, q, denominator and
 * radicand = A*B, A = N_f.N_f, B = N_g.N_g. The radicand depends only on the
 * hinge; the candidates change p, q and the denominator. See the derivation
 * in ExactTangentRays.cpp.
 */
struct ExactHingeEnergyTerm {
  FieldExactRational p;
  FieldExactRational q;
  FieldExactRational denominator;
  FieldExactRational radicand;
};

[[nodiscard]] ExactTangentRayResult<ExactHingeEnergyTerm>
hinge_mismatch_term(const ExactVector3 &hinge, const ExactVector3 &fNormal,
                    const ExactVector3 &fTangent, const ExactVector3 &gNormal,
                    const ExactVector3 &gTangent, const FieldExactRational &weight);

/** One hinge whose term changes when one face's candidate changes. */
struct ExactHingeCandidateChange {
  ExactHingeEnergyTerm before;
  ExactHingeEnergyTerm after;
};

/**
 * Certified sign of the energy change sum_h (after_h - before_h). Each change
 * is R_h + c_h sqrt(radicand_h); the rational parts sum to R and the radicals
 * are decided by decide_rational_plus_square_root_sum. Unresolved and
 * WidthExceeded are not decreases.
 */
[[nodiscard]] ExactTangentRayResult<FieldExactSignDecision>
certified_energy_delta_sign(const std::vector<ExactHingeCandidateChange> &changes);

/** Only a certified negative change is a decrease. Unresolved is not. */
[[nodiscard]] constexpr bool certified_decrease(const FieldExactSignDecision decision) {
  return decision == FieldExactSignDecision::Negative;
}

/** Checks r_gf == -r_fg in Z/4 for a reciprocal pair of matchings. */
[[nodiscard]] ExactTangentRayResult<int> check_reciprocal_labels(int forwardLabel,
                                                                 int backwardLabel);

/** Face rows in the canonical order: sorted by their sorted exact corners (stable). */
[[nodiscard]] std::vector<std::size_t>
canonical_face_order(const std::vector<std::array<ExactVector3, 3>> &faceCorners);

/** Canonical hinge vector of an edge: the difference of its endpoints, from the lower exact endpoint. */
[[nodiscard]] ExactVector3 canonical_edge_hinge(const ExactVector3 &first,
                                                const ExactVector3 &second);

/** The call of an interior edge's matching that refused. */
enum class ExactEdgeLabelSource : std::uint8_t {
  ForwardRay,  ///< nearest branch of the forward face
  BackwardRay, ///< nearest branch of the backward face
  Reciprocity, ///< the two labels do not reciprocate
};

struct ExactEdgeLabelFailure {
  ExactTangentRayErrorCode code;
  ExactEdgeLabelSource source;
};

class ExactEdgeLabelResult {
public:
  ExactEdgeLabelResult(int forwardLabel) : outcome_(forwardLabel) {}
  ExactEdgeLabelResult(ExactEdgeLabelFailure failure) : outcome_(failure) {}

  [[nodiscard]] bool ok() const { return std::holds_alternative<int>(outcome_); }
  [[nodiscard]] int value() const { return std::get<int>(outcome_); }
  [[nodiscard]] const ExactEdgeLabelFailure &failure() const {
    return std::get<ExactEdgeLabelFailure>(outcome_);
  }

private:
  std::variant<int, ExactEdgeLabelFailure> outcome_;
};

/**
 * Z/4 matching label of an interior edge in the canonical direction: the nearest
 * branch of the forward face, checked for reciprocity against the backward face's
 * nearest branch. The caller names the forward face (the lower canonical rank).
 */
[[nodiscard]] ExactEdgeLabelResult
exact_interior_edge_label(const ExactVector3 &hinge, const ExactVector3 &forwardNormal,
                          const ExactVector3 &forwardRay, const ExactVector3 &backwardNormal,
                          const ExactVector3 &backwardRay);

/**
 * Quarter-turn residue of a positively oriented star: the sum of its matching
 * labels mod 4. This is k mod 4 for the vertex index k/4 (DESIGN "Index budget").
 * The integer lift k is not determined by the labels alone.
 */
[[nodiscard]] int quarter_turn_residue(const std::vector<int> &starLabels);

} // namespace directional::authority
