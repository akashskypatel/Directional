#pragma once

#include <directional/authority/ExactTangentRays.h>
#include <directional/numerics/ENumberGMP.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <utility>
#include <variant>
#include <vector>

namespace directional {
class TriMesh;
}

namespace directional::authority {

/**
 * How the caller declares the supplied rays. The mode is never inferred from the
 * values.
 */
enum class PrescribedRayMode : std::uint8_t {
  /// The four rays claim to be an exact cross. They are checked exactly, with no tolerance.
  ExactRays,
  /// Ray 0 is the representative. Rays 1 to 3 are reconstructed as N x d, -d, -(N x d).
  SampledPrimary,
};

enum class PrescribedFieldErrorCode : std::uint8_t {
  InvalidShape,      ///< the number of ray rows differs from the number of faces
  NonFiniteInput,    ///< a supplied ray component or mesh coordinate is NaN or infinite
  DegenerateFace,    ///< the face normal is zero (collinear corners)
  ZeroRay,           ///< ExactRays: the primary ray is zero
  NonTangentRay,     ///< ExactRays: the primary ray has a component along the face normal
  ZeroProjection,    ///< SampledPrimary: the tangent projection of the primary ray is zero
  RayOrderInvalid,   ///< ExactRays: a ray is not a positive multiple of the ray it must match, or the cyclic order is reversed
  SignRuleViolated,  ///< SampledPrimary: supplied ray 1 does not point along N x d
  MagnitudeExceeded, ///< an exact value is wider than kFieldExactContinuationMagnitudeBits
};

/** A refusal. `face` names the face; it is empty only for InvalidShape. */
struct PrescribedFieldFailure {
  PrescribedFieldErrorCode code;
  std::optional<std::size_t> face;
};

/**
 * One supplied ray against the ray it is reconstructed to match. The squared sine of
 * the angle is squaredSineNumerator / squaredSineDenominator, where the numerator is
 * |u x r|^2 and the denominator is |u|^2 |r|^2. The sine alone cannot see a ray that
 * points the opposite way, so alignmentSign gives the sign of u . r. The entries are
 * reported, never compared with a threshold. A zero supplied ray gives the pair 0 / 0,
 * which means the angle is undefined.
 */
struct PrescribedRayDiscrepancy {
  FieldExactRational squaredSineNumerator;
  FieldExactRational squaredSineDenominator;
  /// +1 same direction, -1 opposite direction (sine zero), 0 perpendicular or a zero ray.
  int alignmentSign = 0;
};

/**
 * SampledPrimary only, one per face. Each supplied ray is compared with its
 * reconstruction: u0 with d, u1 with N x d, u2 with -d and u3 with -(N x d).
 */
struct PrescribedFaceDiscrepancy {
  PrescribedRayDiscrepancy primaryRay;
  PrescribedRayDiscrepancy crossRay;
  PrescribedRayDiscrepancy negatedPrimaryRay;
  PrescribedRayDiscrepancy negatedCrossRay;
};

struct PrescribedFieldImport {
  /// Exact representative d per face (ExactRays: d = u0). Same type as CrossFieldResult::exactFaceRepresentatives.
  std::vector<std::array<ENumber, 3>> exactFaceRepresentatives;
  /// The supplied rows, bit for bit. Each row is u0, u1, u2, u3 with three binary64 components each.
  std::vector<std::array<double, 12>> publishedRays;
  /// One entry per face in SampledPrimary mode; empty in ExactRays mode.
  std::vector<PrescribedFaceDiscrepancy> discrepancies;
};

class PrescribedFieldImportResult {
public:
  PrescribedFieldImportResult(PrescribedFieldImport field) : outcome_(std::move(field)) {}
  PrescribedFieldImportResult(PrescribedFieldFailure failure) : outcome_(std::move(failure)) {}

  [[nodiscard]] bool ok() const {
    return std::holds_alternative<PrescribedFieldImport>(outcome_);
  }
  [[nodiscard]] const PrescribedFieldImport &value() const {
    return std::get<PrescribedFieldImport>(outcome_);
  }
  [[nodiscard]] const PrescribedFieldFailure &failure() const {
    return std::get<PrescribedFieldFailure>(outcome_);
  }

private:
  std::variant<PrescribedFieldImport, PrescribedFieldFailure> outcome_;
};

/**
 * Imports supplied per-face rays, one row of twelve binary64 values per face
 * (u0, u1, u2, u3 with xyz each; the .rawfield layout). Every computation is exact
 * and no value is normalized, so a valid input keeps its supplied bytes. The first
 * failing face is refused with its index.
 */
[[nodiscard]] PrescribedFieldImportResult
import_prescribed_rays(const TriMesh &mesh, const std::vector<std::array<double, 12>> &rays,
                       PrescribedRayMode mode);

} // namespace directional::authority
