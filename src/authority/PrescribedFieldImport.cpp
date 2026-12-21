#include <directional/authority/PrescribedFieldImport.h>

#include <directional/authority/FieldTransportAtlas.h>
#include <directional/core/TriMesh.h>

#include <cstddef>
#include <utility>

namespace directional::authority {
namespace {

using Rational = FieldExactRational;

ExactVector3 cross(const ExactVector3 &a, const ExactVector3 &b) {
  return {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]};
}

Rational dot(const ExactVector3 &a, const ExactVector3 &b) {
  return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

bool is_zero_vector(const ExactVector3 &v) {
  return v[0].is_zero() && v[1].is_zero() && v[2].is_zero();
}

bool within_magnitude(const Rational &value) {
  return value.magnitude_bits() <= kFieldExactContinuationMagnitudeBits;
}

bool within_magnitude(const ExactVector3 &v) {
  return within_magnitude(v[0]) && within_magnitude(v[1]) && within_magnitude(v[2]);
}

std::array<ENumber, 3> to_enumber(const ExactVector3 &v) {
  return {ENumber(v[0].exact_numerator(), v[0].exact_denominator(), true),
          ENumber(v[1].exact_numerator(), v[1].exact_denominator(), true),
          ENumber(v[2].exact_numerator(), v[2].exact_denominator(), true)};
}

ExactVector3 negate(const ExactVector3 &v) { return {-v[0], -v[1], -v[2]}; }

/** Exact comparison of a supplied ray with its reconstruction; nullopt if a value is too wide. */
std::optional<PrescribedRayDiscrepancy> compare_ray(const ExactVector3 &supplied,
                                                    const ExactVector3 &reconstructed) {
  const ExactVector3 residual = cross(supplied, reconstructed);
  const Rational suppliedSquared = dot(supplied, supplied);
  const Rational reconstructedSquared = dot(reconstructed, reconstructed);
  const Rational alignment = dot(supplied, reconstructed);
  const Rational squaredSineNumerator = dot(residual, residual);
  const Rational squaredSineDenominator = suppliedSquared * reconstructedSquared;
  if (!within_magnitude(residual) || !within_magnitude(suppliedSquared) ||
      !within_magnitude(reconstructedSquared) || !within_magnitude(alignment) ||
      !within_magnitude(squaredSineNumerator) || !within_magnitude(squaredSineDenominator)) {
    return std::nullopt;
  }
  const int alignmentSign = alignment > Rational() ? 1 : (alignment < Rational() ? -1 : 0);
  return PrescribedRayDiscrepancy{squaredSineNumerator, squaredSineDenominator, alignmentSign};
}

struct FaceImport {
  ExactVector3 representative;
  std::optional<PrescribedFaceDiscrepancy> discrepancy;
};

using FaceOutcome = std::variant<FaceImport, PrescribedFieldErrorCode>;

/** ExactRays: the four rays must be d, N x d, -d, -(N x d) up to positive scale, with d = u0. */
FaceOutcome import_exact_face(const ExactVector3 &normal, const std::array<ExactVector3, 4> &rays) {
  const ExactVector3 &primary = rays[0];
  if (is_zero_vector(primary)) return PrescribedFieldErrorCode::ZeroRay;
  if (!dot(normal, primary).is_zero()) return PrescribedFieldErrorCode::NonTangentRay;

  // Nonzero: N is nonzero and u0 is tangent and nonzero, so N x u0 is nonzero.
  const ExactVector3 second = cross(normal, primary);
  if (!within_magnitude(second)) return PrescribedFieldErrorCode::MagnitudeExceeded;

  // u2 = -mu u0 with mu > 0.
  if (!is_zero_vector(cross(rays[2], primary)) || !(dot(rays[2], primary) < Rational())) {
    return PrescribedFieldErrorCode::RayOrderInvalid;
  }
  // u1 = lambda (N x u0) with lambda > 0.
  if (!is_zero_vector(cross(rays[1], second)) || !(dot(rays[1], second) > Rational())) {
    return PrescribedFieldErrorCode::RayOrderInvalid;
  }
  // u3 = -lambda' (N x u0) with lambda' > 0.
  if (!is_zero_vector(cross(rays[3], second)) || !(dot(rays[3], second) < Rational())) {
    return PrescribedFieldErrorCode::RayOrderInvalid;
  }
  return FaceImport{primary, std::nullopt};
}

/**
 * SampledPrimary: d is the exact projection of u0. Only the sign of u1 is refused; all four
 * supplied rays are compared with their reconstructions and reported.
 */
FaceOutcome import_sampled_face(const ExactVector3 &normal, const std::array<ExactVector3, 4> &rays) {
  const auto tangent = project_to_face_tangent(normal, rays[0]);
  if (!tangent.ok()) return PrescribedFieldErrorCode::ZeroProjection;
  const ExactVector3 &representative = tangent.value();
  if (!within_magnitude(representative)) return PrescribedFieldErrorCode::MagnitudeExceeded;

  const ExactVector3 reconstructed = cross(normal, representative);
  if (!within_magnitude(reconstructed)) return PrescribedFieldErrorCode::MagnitudeExceeded;
  if (!(dot(rays[1], reconstructed) > Rational())) {
    return PrescribedFieldErrorCode::SignRuleViolated;
  }

  const auto primaryRay = compare_ray(rays[0], representative);
  const auto crossRay = compare_ray(rays[1], reconstructed);
  const auto negatedPrimaryRay = compare_ray(rays[2], negate(representative));
  const auto negatedCrossRay = compare_ray(rays[3], negate(reconstructed));
  if (!primaryRay || !crossRay || !negatedPrimaryRay || !negatedCrossRay) {
    return PrescribedFieldErrorCode::MagnitudeExceeded;
  }
  return FaceImport{representative,
                    PrescribedFaceDiscrepancy{*primaryRay, *crossRay, *negatedPrimaryRay,
                                              *negatedCrossRay}};
}

FaceOutcome import_face(const TriMesh &mesh, const std::size_t face,
                        const std::array<double, 12> &row, const PrescribedRayMode mode) {
  std::array<ExactVector3, 3> corners{};
  for (std::size_t corner = 0; corner < 3; ++corner) {
    const auto vertex = mesh.F(static_cast<Eigen::Index>(face), static_cast<Eigen::Index>(corner));
    const auto point = exact_point({mesh.V(vertex, 0), mesh.V(vertex, 1), mesh.V(vertex, 2)});
    if (!point) return PrescribedFieldErrorCode::NonFiniteInput;
    corners[corner] = *point;
  }
  std::array<ExactVector3, 4> rays{};
  for (std::size_t ray = 0; ray < 4; ++ray) {
    const auto point = exact_point({row[3 * ray], row[3 * ray + 1], row[3 * ray + 2]});
    if (!point) return PrescribedFieldErrorCode::NonFiniteInput;
    rays[ray] = *point;
  }

  const auto normal = exact_face_normal(corners[0], corners[1], corners[2]);
  if (!normal.ok()) return PrescribedFieldErrorCode::DegenerateFace;
  if (!within_magnitude(normal.value())) return PrescribedFieldErrorCode::MagnitudeExceeded;

  return mode == PrescribedRayMode::ExactRays ? import_exact_face(normal.value(), rays)
                                              : import_sampled_face(normal.value(), rays);
}

PrescribedFieldImportResult refuse(const PrescribedFieldErrorCode code,
                                   const std::optional<std::size_t> face = std::nullopt) {
  return PrescribedFieldImportResult(PrescribedFieldFailure{code, face});
}

} // namespace

PrescribedFieldImportResult import_prescribed_rays(const TriMesh &mesh,
                                                   const std::vector<std::array<double, 12>> &rays,
                                                   const PrescribedRayMode mode) {
  const auto faceCount = static_cast<std::size_t>(mesh.F.rows());
  if (rays.size() != faceCount) return refuse(PrescribedFieldErrorCode::InvalidShape);

  PrescribedFieldImport field;
  field.publishedRays = rays;
  field.exactFaceRepresentatives.reserve(faceCount);
  for (std::size_t face = 0; face < faceCount; ++face) {
    const FaceOutcome outcome = import_face(mesh, face, rays[face], mode);
    if (const auto *code = std::get_if<PrescribedFieldErrorCode>(&outcome)) {
      return refuse(*code, face);
    }
    const auto &imported = std::get<FaceImport>(outcome);
    field.exactFaceRepresentatives.push_back(to_enumber(imported.representative));
    if (imported.discrepancy) field.discrepancies.push_back(*imported.discrepancy);
  }
  return PrescribedFieldImportResult(std::move(field));
}

} // namespace directional::authority
