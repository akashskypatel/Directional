#pragma once

#include <directional/authority/ExactCrossIndex.h>
#include <directional/authority/ExactTangentRays.h>
#include <directional/fields/CrossField.h>
#include <directional/numerics/ENumberGMP.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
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
  /// The mode the rays were imported in; the strict entry always uses SampledPrimary.
  PrescribedRayMode mode;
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

/// Whether a matching or singularity record was supplied or generated from the representatives.
enum class FieldRecordProvenance : std::uint8_t {
  Prescribed, ///< supplied by the caller and equal to the exact value
  Generated,  ///< absent from the input; computed exactly from the representatives
};

/**
 * One supplied matching of an interior edge, as a Z/4 label. Ray i of firstFace pairs with
 * ray (i + label) mod 4 of secondFace. firstFace and secondFace must be EF(edge,0) and
 * EF(edge,1) in that order; the inverse matching is implied by reciprocity.
 */
struct PrescribedEdgeMatching {
  std::size_t edge;
  std::size_t firstFace;
  std::size_t secondFace;
  int label;
};

/** One supplied singularity: the index numerator k of an interior vertex (index k / 4). */
struct PrescribedVertexIndex {
  std::size_t vertex;
  int numerator;
};

enum class PrescribedRecordErrorCode : std::uint8_t {
  InvalidShape,                  ///< the number of representatives differs from the number of faces
  NonFiniteVertex,               ///< a mesh coordinate is NaN or infinite
  TangentRayRefused,             ///< an exact face normal or label refused; tangentRayCode names it
  MissingMatchingRecord,         ///< an interior edge has no supplied matching
  DuplicateMatchingRecord,       ///< an interior edge has two supplied matchings
  UnexpectedMatchingRecord,      ///< a supplied matching names a boundary or out-of-range edge
  MatchingFaceMismatch,          ///< firstFace and secondFace are not EF(edge,0) and EF(edge,1)
  InvalidMatchingLabel,          ///< a supplied label is outside 0..3
  PrescribedMatchingMismatch,    ///< a supplied label differs from the exact label of the edge
  DuplicateSingularityRecord,    ///< a vertex has two supplied indices
  UnexpectedSingularityRecord,   ///< a supplied index names an out-of-range or boundary vertex
  PrescribedSingularityMismatch, ///< an interior vertex's index (0 when unlisted) differs from the exact index
  IndexRefused,                  ///< exact index numerators or Poincare-Hopf refused; indexCode names it
};

/** A refusal. Each field names the affected row when one applies. */
struct PrescribedRecordFailure {
  PrescribedRecordErrorCode code;
  std::optional<std::size_t> face;
  std::optional<std::size_t> edge;
  std::optional<std::size_t> vertex;
  std::optional<ExactTangentRayErrorCode> tangentRayCode;
  std::optional<ExactCrossIndexErrorCode> indexCode;
};

struct PrescribedRecordImport {
  /// Per edge row: the Z/4 label in the canonical forward direction (as ExactSweptCrossField::edgeLabels),
  /// kNoEdgeMatchingLabel on a boundary edge.
  std::vector<int> edgeLabels;
  /// Per edge row: the forward face of the canonical direction, -1 on a boundary edge.
  std::vector<int> edgeLabelForwardFaces;
  FieldRecordProvenance matchingProvenance = FieldRecordProvenance::Generated;
  /// Per vertex row: the index numerator, nullopt on a boundary vertex.
  ExactVertexIndexNumerators vertexIndices;
  FieldRecordProvenance singularityProvenance = FieldRecordProvenance::Generated;
};

class PrescribedRecordResult {
public:
  PrescribedRecordResult(PrescribedRecordImport record) : outcome_(std::move(record)) {}
  PrescribedRecordResult(PrescribedRecordFailure failure) : outcome_(std::move(failure)) {}

  [[nodiscard]] bool ok() const { return std::holds_alternative<PrescribedRecordImport>(outcome_); }
  [[nodiscard]] const PrescribedRecordImport &value() const {
    return std::get<PrescribedRecordImport>(outcome_);
  }
  [[nodiscard]] const PrescribedRecordFailure &failure() const {
    return std::get<PrescribedRecordFailure>(outcome_);
  }

private:
  std::variant<PrescribedRecordImport, PrescribedRecordFailure> outcome_;
};

/**
 * Checks supplied matchings and singularities against the exact values of the face
 * representatives (one exact tangent ray d per face), or generates them exactly when the
 * input record is absent. A supplied record is preserved only if it equals the exact value;
 * nothing is overwritten. An interior vertex's index is 0 unless listed. Poincare-Hopf is
 * checked on each closed component (see prescribed_field_import_detail). Each refusal names its
 * edge or vertex.
 */
[[nodiscard]] PrescribedRecordResult
import_prescribed_records(const TriMesh &mesh, const std::vector<ExactVector3> &faceRepresentatives,
                          const std::optional<std::vector<PrescribedEdgeMatching>> &matchings,
                          const std::optional<std::vector<PrescribedVertexIndex>> &singularities);

namespace prescribed_field_import_detail {

/**
 * Poincare-Hopf per closed connected component, exposed for tests. Each component with no
 * boundary edge must have an index sum of 4 (V - E + F) over its vertices; open components are
 * skipped. A refusal names the smallest vertex row of the first failing component. Any closed
 * component with an unindexed vertex is refused as NotClosedSurface.
 */
std::optional<PrescribedRecordFailure>
check_closed_components(const TriMesh &mesh, const ExactVertexIndexNumerators &indices);

} // namespace prescribed_field_import_detail

enum class StrictCrossFieldErrorCode : std::uint8_t {
  MissingMatching,       ///< the result has no computed matching (the pipeline's MissingMatching)
  MissingSingularities,  ///< the result has no computed singularities (the pipeline's MissingSingularities)
  InvalidResultShape,    ///< a result array, or the supplied rays, do not match the mesh
  RepresentativeRefused, ///< a hand-set representative is zero, not tangent, or too wide to compare; face names it
  InvalidRays,           ///< the ray import refused; field names it
  InvalidRecords,        ///< the record import refused; record names it
};

/** A refusal. Exactly one of field and record is set for InvalidRays and InvalidRecords. */
struct StrictCrossFieldFailure {
  StrictCrossFieldErrorCode code;
  std::optional<std::size_t> face;
  std::optional<PrescribedFieldFailure> field;
  std::optional<PrescribedRecordFailure> record;
};

struct StrictCrossFieldImport {
  /// Representatives (CrossFieldResult::exactFaceRepresentatives type), published rays, discrepancies.
  PrescribedFieldImport field;
  /// Edge labels, index numerators and their provenance.
  PrescribedRecordImport records;
};

class StrictCrossFieldResult {
public:
  StrictCrossFieldResult(StrictCrossFieldImport import) : outcome_(std::move(import)) {}
  StrictCrossFieldResult(StrictCrossFieldFailure failure) : outcome_(std::move(failure)) {}

  [[nodiscard]] bool ok() const {
    return std::holds_alternative<StrictCrossFieldImport>(outcome_);
  }
  [[nodiscard]] const StrictCrossFieldImport &value() const {
    return std::get<StrictCrossFieldImport>(outcome_);
  }
  [[nodiscard]] const StrictCrossFieldFailure &failure() const {
    return std::get<StrictCrossFieldFailure>(outcome_);
  }

private:
  std::variant<StrictCrossFieldImport, StrictCrossFieldFailure> outcome_;
};

/**
 * The one strict entry for a cross field on a triangle mesh.
 *
 * Raw route (supplied == nullptr): the rays are imported in SampledPrimary mode and the
 * matching and singularities are generated exactly from the representatives.
 *
 * Result route (supplied != nullptr): rays must be the rows of supplied->rawField. The
 * supplied matching and singularities are checked as Prescribed (preserved or refused, never
 * generated), and a missing matching or singularity record is refused with the same codes as
 * the pipeline's validation. When supplied->exactFaceRepresentativesComputed is set, the
 * representatives are hand-set: each must be nonzero, exactly tangent to its face, and is then
 * used as given. Otherwise the representatives are the exact projections of the rays.
 *
 * The published rays are the supplied bytes. The discrepancy report compares them with the
 * exact projection of ray 0, or, with hand-set representatives, with each representative and
 * its cross N x d. The sign rule on the supplied rays always uses the projection of ray 0.
 * Poincare-Hopf is checked on each closed component; open components are not checked.
 */
[[nodiscard]] StrictCrossFieldResult
import_strict_cross_field(const TriMesh &mesh, const std::vector<std::array<double, 12>> &rays,
                          const fields::CrossFieldResult *supplied);

/**
 * Writes the exact matching (EF(edge,0) convention, also in edgeTransitions) and singularities
 * (interior vertices with a nonzero exact numerator) of an imported strict cross field into a
 * CrossFieldResult. The representatives, the published rays and the boundary matching values are
 * left as they are; the representatives remain in the StrictCrossFieldImport.
 */
void apply_strict_cross_field_import(const TriMesh &mesh, const StrictCrossFieldImport &imported,
                                     fields::CrossFieldResult &result);

/** The first representative of a cross field that the strict trace must not use. */
struct ExactRepresentativeRefusal {
  /// RepresentativesAbsent, RepresentativeCountMismatch, or RepresentativeRefused.
  std::string code;
  /// The refused face for RepresentativeRefused; empty otherwise.
  std::optional<std::size_t> face;
};

/**
 * Trust check on the exact representatives a strict trace reads. They must be present, one per
 * face, and each exactly nonzero and tangent to its face (its dot with the exact face normal is
 * zero). Returns the first refusal, or nullopt when every representative passes.
 */
[[nodiscard]] std::optional<ExactRepresentativeRefusal>
check_exact_face_representatives(const TriMesh &mesh, const fields::CrossFieldResult &field);

} // namespace directional::authority
