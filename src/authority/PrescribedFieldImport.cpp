#include <directional/authority/PrescribedFieldImport.h>

#include <directional/authority/FieldTransportAtlas.h>
#include <directional/core/TriMesh.h>

#include <bit>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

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

/** The four supplied rays against a representative d, its cross N x d, and their negatives. */
std::optional<PrescribedFaceDiscrepancy> face_discrepancy(const ExactVector3 &representative,
                                                          const ExactVector3 &reconstructed,
                                                          const std::array<ExactVector3, 4> &rays) {
  const auto primaryRay = compare_ray(rays[0], representative);
  const auto crossRay = compare_ray(rays[1], reconstructed);
  const auto negatedPrimaryRay = compare_ray(rays[2], negate(representative));
  const auto negatedCrossRay = compare_ray(rays[3], negate(reconstructed));
  if (!primaryRay || !crossRay || !negatedPrimaryRay || !negatedCrossRay) return std::nullopt;
  return PrescribedFaceDiscrepancy{*primaryRay, *crossRay, *negatedPrimaryRay, *negatedCrossRay};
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

  const auto discrepancy = face_discrepancy(representative, reconstructed, rays);
  if (!discrepancy) return PrescribedFieldErrorCode::MagnitudeExceeded;
  return FaceImport{representative, *discrepancy};
}

/** The four supplied rays, exact; nullopt if a value is not finite. */
std::optional<std::array<ExactVector3, 4>> exact_rays_of(const std::array<double, 12> &row) {
  std::array<ExactVector3, 4> rays{};
  for (std::size_t ray = 0; ray < 4; ++ray) {
    const auto point = exact_point({row[3 * ray], row[3 * ray + 1], row[3 * ray + 2]});
    if (!point) return std::nullopt;
    rays[ray] = *point;
  }
  return rays;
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
  const auto rays = exact_rays_of(row);
  if (!rays) return PrescribedFieldErrorCode::NonFiniteInput;

  const auto normal = exact_face_normal(corners[0], corners[1], corners[2]);
  if (!normal.ok()) return PrescribedFieldErrorCode::DegenerateFace;
  if (!within_magnitude(normal.value())) return PrescribedFieldErrorCode::MagnitudeExceeded;

  return mode == PrescribedRayMode::ExactRays ? import_exact_face(normal.value(), *rays)
                                              : import_sampled_face(normal.value(), *rays);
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
  field.mode = mode;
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

namespace prescribed_field_import_detail {

/**
 * Poincare-Hopf on each closed connected component (one with no boundary edge): the index
 * sum over its vertices must equal 4 (V - E + F) of that component. Open components are not
 * checked. A refusal names the component's smallest vertex row.
 */
std::optional<PrescribedRecordFailure>
check_closed_components(const TriMesh &mesh, const ExactVertexIndexNumerators &indices) {
  const auto vertexCount = static_cast<std::size_t>(mesh.V.rows());
  const auto edgeCount = static_cast<std::size_t>(mesh.EV.rows());
  const auto faceCount = static_cast<std::size_t>(mesh.F.rows());

  std::vector<std::size_t> parent(vertexCount);
  for (std::size_t v = 0; v < vertexCount; ++v) parent[v] = v;
  const auto root = [&parent](std::size_t v) {
    while (parent[v] != v) {
      parent[v] = parent[parent[v]];
      v = parent[v];
    }
    return v;
  };
  std::vector<bool> used(vertexCount, false);
  for (std::size_t e = 0; e < edgeCount; ++e) {
    const auto row = static_cast<Eigen::Index>(e);
    const auto a = static_cast<std::size_t>(mesh.EV(row, 0));
    const auto b = static_cast<std::size_t>(mesh.EV(row, 1));
    used[a] = true;
    used[b] = true;
    parent[root(a)] = root(b);
  }

  // Counts and sums are stored at each component's root.
  std::vector<std::int64_t> vertexTotal(vertexCount, 0);
  std::vector<std::int64_t> edgeTotal(vertexCount, 0);
  std::vector<std::int64_t> faceTotal(vertexCount, 0);
  std::vector<std::int64_t> indexTotal(vertexCount, 0);
  std::vector<bool> open(vertexCount, false);
  std::vector<bool> unindexed(vertexCount, false);
  std::vector<std::size_t> smallest(vertexCount, vertexCount);
  for (std::size_t e = 0; e < edgeCount; ++e) {
    const auto row = static_cast<Eigen::Index>(e);
    const std::size_t r = root(static_cast<std::size_t>(mesh.EV(row, 0)));
    ++edgeTotal[r];
    if (mesh.EF(row, 1) < 0) open[r] = true;
  }
  for (std::size_t f = 0; f < faceCount; ++f) {
    ++faceTotal[root(static_cast<std::size_t>(mesh.F(static_cast<Eigen::Index>(f), 0)))];
  }
  for (std::size_t v = 0; v < vertexCount; ++v) {
    if (!used[v]) continue;
    const std::size_t r = root(v);
    ++vertexTotal[r];
    if (smallest[r] == vertexCount) smallest[r] = v;
    if (indices[v]) {
      indexTotal[r] += *indices[v];
    } else {
      unindexed[r] = true;
    }
  }

  for (std::size_t r = 0; r < vertexCount; ++r) {
    if (edgeTotal[r] == 0 || open[r]) continue;
    PrescribedRecordFailure failure{};
    failure.code = PrescribedRecordErrorCode::IndexRefused;
    failure.vertex = smallest[r];
    if (unindexed[r]) {
      failure.indexCode = ExactCrossIndexErrorCode::NotClosedSurface;
      return failure;
    }
    const std::int64_t chi = vertexTotal[r] - edgeTotal[r] + faceTotal[r];
    if (indexTotal[r] != 4 * chi) {
      failure.indexCode = ExactCrossIndexErrorCode::IndexSumMismatch;
      return failure;
    }
  }
  return std::nullopt;
}

} // namespace prescribed_field_import_detail

namespace {

PrescribedRecordResult record_refusal(const PrescribedRecordErrorCode code) {
  PrescribedRecordFailure failure{};
  failure.code = code;
  return failure;
}

PrescribedRecordResult record_refusal(const PrescribedRecordErrorCode code,
                                      const std::size_t edge) {
  PrescribedRecordFailure failure{};
  failure.code = code;
  failure.edge = edge;
  return failure;
}

PrescribedRecordResult record_refusal(const PrescribedRecordErrorCode code,
                                      const std::size_t edge,
                                      const ExactEdgeLabelFailure &labelFailure,
                                      const std::size_t face) {
  PrescribedRecordFailure failure{};
  failure.code = code;
  failure.face = face;
  failure.edge = edge;
  failure.tangentRayCode = labelFailure.code;
  return failure;
}

} // namespace

PrescribedRecordResult
import_prescribed_records(const TriMesh &mesh, const std::vector<ExactVector3> &faceRepresentatives,
                          const std::optional<std::vector<PrescribedEdgeMatching>> &matchings,
                          const std::optional<std::vector<PrescribedVertexIndex>> &singularities) {
  const auto faceCount = static_cast<std::size_t>(mesh.F.rows());
  const auto edgeCount = static_cast<std::size_t>(mesh.EV.rows());
  const auto vertexCount = static_cast<std::size_t>(mesh.V.rows());
  if (faceRepresentatives.size() != faceCount) {
    return record_refusal(PrescribedRecordErrorCode::InvalidShape);
  }

  std::vector<ExactVector3> vertexPoints(vertexCount);
  for (std::size_t v = 0; v < vertexCount; ++v) {
    const auto row = static_cast<Eigen::Index>(v);
    const auto point = exact_point({mesh.V(row, 0), mesh.V(row, 1), mesh.V(row, 2)});
    if (!point) {
      PrescribedRecordFailure failure{};
      failure.code = PrescribedRecordErrorCode::NonFiniteVertex;
      failure.vertex = v;
      return failure;
    }
    vertexPoints[v] = *point;
  }

  std::vector<std::array<ExactVector3, 3>> corners(faceCount);
  std::vector<ExactVector3> normals(faceCount);
  for (std::size_t f = 0; f < faceCount; ++f) {
    const auto row = static_cast<Eigen::Index>(f);
    for (std::size_t k = 0; k < 3; ++k) {
      corners[f][k] = vertexPoints[static_cast<std::size_t>(mesh.F(row, static_cast<Eigen::Index>(k)))];
    }
    const auto normal = exact_face_normal(corners[f][0], corners[f][1], corners[f][2]);
    if (!normal.ok()) {
      PrescribedRecordFailure failure{};
      failure.code = PrescribedRecordErrorCode::TangentRayRefused;
      failure.face = f;
      failure.tangentRayCode = normal.error();
      return failure;
    }
    normals[f] = normal.value();
  }
  const std::vector<std::size_t> faceOrder = canonical_face_order(corners);
  std::vector<std::size_t> rank(faceCount);
  for (std::size_t position = 0; position < faceCount; ++position) {
    rank[faceOrder[position]] = position;
  }

  // Supplied matchings: one record per interior edge, none for a boundary edge.
  std::vector<const PrescribedEdgeMatching *> recordOfEdge(edgeCount, nullptr);
  if (matchings) {
    for (const PrescribedEdgeMatching &record : *matchings) {
      const bool interior = record.edge < edgeCount &&
                            mesh.EF(static_cast<Eigen::Index>(record.edge), 1) >= 0;
      if (!interior) return record_refusal(PrescribedRecordErrorCode::UnexpectedMatchingRecord, record.edge);
      if (recordOfEdge[record.edge]) {
        return record_refusal(PrescribedRecordErrorCode::DuplicateMatchingRecord, record.edge);
      }
      recordOfEdge[record.edge] = &record;
    }
  }

  // Interior edges in row order: exact canonical label, then the supplied record, if any.
  ExactSweptCrossField field;
  field.faceRays = faceRepresentatives;
  field.edgeLabels.assign(edgeCount, kNoEdgeMatchingLabel);
  field.edgeLabelForwardFaces.assign(edgeCount, -1);
  for (std::size_t e = 0; e < edgeCount; ++e) {
    const auto row = static_cast<Eigen::Index>(e);
    if (mesh.EF(row, 1) < 0) continue;
    const auto first = static_cast<std::size_t>(mesh.EF(row, 0));
    const auto second = static_cast<std::size_t>(mesh.EF(row, 1));
    const std::size_t forward = rank[first] < rank[second] ? first : second;
    const std::size_t backward = forward == first ? second : first;
    const ExactVector3 hinge =
        canonical_edge_hinge(vertexPoints[static_cast<std::size_t>(mesh.EV(row, 0))],
                             vertexPoints[static_cast<std::size_t>(mesh.EV(row, 1))]);
    const auto exact = exact_interior_edge_label(hinge, normals[forward],
                                                 faceRepresentatives[forward], normals[backward],
                                                 faceRepresentatives[backward]);
    if (!exact.ok()) {
      const std::size_t refusedFace =
          exact.failure().source == ExactEdgeLabelSource::BackwardRay ? backward : forward;
      return record_refusal(PrescribedRecordErrorCode::TangentRayRefused, e, exact.failure(),
                            refusedFace);
    }
    const int label = exact.value();
    if (matchings) {
      const PrescribedEdgeMatching *record = recordOfEdge[e];
      if (record == nullptr) return record_refusal(PrescribedRecordErrorCode::MissingMatchingRecord, e);
      if (record->firstFace != first || record->secondFace != second) {
        return record_refusal(PrescribedRecordErrorCode::MatchingFaceMismatch, e);
      }
      if (record->label < 0 || record->label > 3) {
        return record_refusal(PrescribedRecordErrorCode::InvalidMatchingLabel, e);
      }
      // The record is relative to EF(e,0); the exact label is relative to the forward face.
      const int relativeToForward = forward == first ? record->label : (4 - record->label) % 4;
      if (relativeToForward != label) {
        return record_refusal(PrescribedRecordErrorCode::PrescribedMatchingMismatch, e);
      }
    }
    field.edgeLabels[e] = label;
    field.edgeLabelForwardFaces[e] = static_cast<int>(forward);
  }

  const auto indexed = exact_vertex_index_numerators(mesh, field);
  if (!indexed.ok()) {
    PrescribedRecordFailure failure{};
    failure.code = PrescribedRecordErrorCode::IndexRefused;
    failure.face = indexed.failure().face;
    failure.vertex = indexed.failure().vertex;
    failure.indexCode = indexed.failure().code;
    return failure;
  }
  const ExactVertexIndexNumerators &exactIndices = indexed.value();

  if (singularities) {
    std::vector<const PrescribedVertexIndex *> recordOfVertex(vertexCount, nullptr);
    for (const PrescribedVertexIndex &record : *singularities) {
      if (record.vertex >= vertexCount || !exactIndices[record.vertex]) {
        PrescribedRecordFailure failure{};
        failure.code = PrescribedRecordErrorCode::UnexpectedSingularityRecord;
        failure.vertex = record.vertex;
        return failure;
      }
      if (recordOfVertex[record.vertex]) {
        PrescribedRecordFailure failure{};
        failure.code = PrescribedRecordErrorCode::DuplicateSingularityRecord;
        failure.vertex = record.vertex;
        return failure;
      }
      recordOfVertex[record.vertex] = &record;
    }
    for (std::size_t v = 0; v < vertexCount; ++v) {
      if (!exactIndices[v]) continue;
      const int supplied = recordOfVertex[v] ? recordOfVertex[v]->numerator : 0;
      if (supplied != *exactIndices[v]) {
        PrescribedRecordFailure failure{};
        failure.code = PrescribedRecordErrorCode::PrescribedSingularityMismatch;
        failure.vertex = v;
        return failure;
      }
    }
  }

  if (const auto failure = prescribed_field_import_detail::check_closed_components(mesh, exactIndices)) {
    return *failure;
  }

  PrescribedRecordImport record;
  record.edgeLabels = field.edgeLabels;
  record.edgeLabelForwardFaces = field.edgeLabelForwardFaces;
  record.matchingProvenance =
      matchings ? FieldRecordProvenance::Prescribed : FieldRecordProvenance::Generated;
  record.vertexIndices = exactIndices;
  record.singularityProvenance =
      singularities ? FieldRecordProvenance::Prescribed : FieldRecordProvenance::Generated;
  return record;
}

namespace {

std::optional<ExactVector3> exact_from_enumber(const std::array<ENumber, 3> &value) {
  ExactVector3 out;
  for (std::size_t k = 0; k < 3; ++k) {
    const auto component =
        FieldExactRational::from_exact_fraction(enumber_num(value[k]), enumber_den(value[k]));
    if (!component) return std::nullopt;
    out[k] = *component;
  }
  return out;
}

std::optional<ExactVector3> exact_normal_of_face(const TriMesh &mesh, const std::size_t face) {
  std::array<ExactVector3, 3> corners{};
  for (std::size_t k = 0; k < 3; ++k) {
    const auto vertex = static_cast<Eigen::Index>(
        mesh.F(static_cast<Eigen::Index>(face), static_cast<Eigen::Index>(k)));
    const auto point = exact_point({mesh.V(vertex, 0), mesh.V(vertex, 1), mesh.V(vertex, 2)});
    if (!point) return std::nullopt;
    corners[k] = *point;
  }
  const auto normal = exact_face_normal(corners[0], corners[1], corners[2]);
  if (!normal.ok()) return std::nullopt;
  return normal.value();
}

/** Bit-exact match of the supplied rows with the raw field of a result. */
bool rays_match_raw_field(const std::vector<std::array<double, 12>> &rays,
                          const Eigen::MatrixXd &rawField) {
  for (std::size_t f = 0; f < rays.size(); ++f) {
    for (std::size_t k = 0; k < 12; ++k) {
      const auto value = rawField(static_cast<Eigen::Index>(f), static_cast<Eigen::Index>(k));
      if (std::bit_cast<std::uint64_t>(rays[f][k]) != std::bit_cast<std::uint64_t>(value)) {
        return false;
      }
    }
  }
  return true;
}

StrictCrossFieldFailure strict_failure(const StrictCrossFieldErrorCode code) {
  StrictCrossFieldFailure failure{};
  failure.code = code;
  return failure;
}

} // namespace

StrictCrossFieldResult import_strict_cross_field(const TriMesh &mesh,
                                                 const std::vector<std::array<double, 12>> &rays,
                                                 const fields::CrossFieldResult *supplied) {
  const auto faceCount = static_cast<std::size_t>(mesh.F.rows());
  const auto edgeCount = static_cast<std::size_t>(mesh.EV.rows());

  if (supplied != nullptr) {
    if (!supplied->matchingComputed || supplied->matching.size() == 0) {
      return strict_failure(StrictCrossFieldErrorCode::MissingMatching);
    }
    if (!supplied->singularitiesComputed) {
      return strict_failure(StrictCrossFieldErrorCode::MissingSingularities);
    }
    if (static_cast<std::size_t>(supplied->matching.size()) != edgeCount ||
        supplied->singularCycles.size() != supplied->singularIndices.size() ||
        rays.size() != faceCount || supplied->rawField.rows() != static_cast<Eigen::Index>(faceCount) ||
        supplied->rawField.cols() != 12 || !rays_match_raw_field(rays, supplied->rawField)) {
      return strict_failure(StrictCrossFieldErrorCode::InvalidResultShape);
    }
  }

  const auto fieldImport = import_prescribed_rays(mesh, rays, PrescribedRayMode::SampledPrimary);
  if (!fieldImport.ok()) {
    StrictCrossFieldFailure failure = strict_failure(StrictCrossFieldErrorCode::InvalidRays);
    failure.face = fieldImport.failure().face;
    failure.field = fieldImport.failure();
    return failure;
  }
  StrictCrossFieldImport imported;
  imported.field = fieldImport.value();

  if (supplied != nullptr && supplied->exactFaceRepresentativesComputed) {
    if (supplied->exactFaceRepresentatives.size() != faceCount) {
      return strict_failure(StrictCrossFieldErrorCode::InvalidResultShape);
    }
    imported.field.exactFaceRepresentatives = supplied->exactFaceRepresentatives;
  }

  // Every representative, supplied or derived, must be exactly nonzero and tangent to its face.
  // With hand-set representatives the discrepancy report is recomputed against each one and its
  // cross, so a representative that contradicts its rays is visible in the report.
  const bool handSet = supplied != nullptr && supplied->exactFaceRepresentativesComputed;
  std::vector<ExactVector3> representatives(faceCount);
  for (std::size_t f = 0; f < faceCount; ++f) {
    const auto representative = exact_from_enumber(imported.field.exactFaceRepresentatives[f]);
    const auto normal = exact_normal_of_face(mesh, f);
    if (!representative || !normal || is_zero_vector(*representative) ||
        !dot(*normal, *representative).is_zero()) {
      StrictCrossFieldFailure failure = strict_failure(StrictCrossFieldErrorCode::RepresentativeRefused);
      failure.face = f;
      return failure;
    }
    representatives[f] = *representative;
    if (handSet) {
      const auto rays4 = exact_rays_of(rays[f]);
      const auto discrepancy =
          rays4 ? face_discrepancy(*representative, cross(*normal, *representative), *rays4)
                : std::nullopt;
      if (!discrepancy) {
        StrictCrossFieldFailure failure = strict_failure(StrictCrossFieldErrorCode::RepresentativeRefused);
        failure.face = f;
        return failure;
      }
      imported.field.discrepancies[f] = *discrepancy;
    }
  }

  std::optional<std::vector<PrescribedEdgeMatching>> matchings;
  std::optional<std::vector<PrescribedVertexIndex>> singularities;
  if (supplied != nullptr) {
    std::vector<PrescribedEdgeMatching> edgeRecords;
    for (std::size_t e = 0; e < edgeCount; ++e) {
      const auto row = static_cast<Eigen::Index>(e);
      if (mesh.EF(row, 1) < 0) continue;
      const int label = ((supplied->matching(row) % 4) + 4) % 4;
      edgeRecords.push_back({e, static_cast<std::size_t>(mesh.EF(row, 0)),
                             static_cast<std::size_t>(mesh.EF(row, 1)), label});
    }
    matchings = std::move(edgeRecords);
    std::vector<PrescribedVertexIndex> vertexRecords;
    for (Eigen::Index i = 0; i < supplied->singularCycles.size(); ++i) {
      vertexRecords.push_back({static_cast<std::size_t>(supplied->singularCycles(i)),
                               static_cast<int>(supplied->singularIndices(i))});
    }
    singularities = std::move(vertexRecords);
  }

  const auto records = import_prescribed_records(mesh, representatives, matchings, singularities);
  if (!records.ok()) {
    StrictCrossFieldFailure failure = strict_failure(StrictCrossFieldErrorCode::InvalidRecords);
    failure.record = records.failure();
    return failure;
  }
  imported.records = records.value();
  return imported;
}

std::optional<ExactRepresentativeRefusal>
check_exact_face_representatives(const TriMesh &mesh, const fields::CrossFieldResult &field) {
  if (!field.exactFaceRepresentativesComputed) {
    return ExactRepresentativeRefusal{"RepresentativesAbsent", std::nullopt};
  }
  const auto faceCount = static_cast<std::size_t>(mesh.F.rows());
  if (field.exactFaceRepresentatives.size() != faceCount) {
    return ExactRepresentativeRefusal{"RepresentativeCountMismatch", std::nullopt};
  }
  for (std::size_t f = 0; f < faceCount; ++f) {
    const auto representative = exact_from_enumber(field.exactFaceRepresentatives[f]);
    const auto normal = exact_normal_of_face(mesh, f);
    if (!representative || !normal || is_zero_vector(*representative) ||
        !dot(*normal, *representative).is_zero()) {
      return ExactRepresentativeRefusal{"RepresentativeRefused", f};
    }
  }
  return std::nullopt;
}

void apply_strict_cross_field_import(const TriMesh &mesh, const StrictCrossFieldImport &imported,
                                     fields::CrossFieldResult &result) {
  const auto edgeCount = static_cast<std::size_t>(mesh.EV.rows());
  const auto &records = imported.records;
  if (static_cast<std::size_t>(result.matching.size()) != edgeCount) {
    result.matching = Eigen::VectorXi::Zero(static_cast<Eigen::Index>(edgeCount));
  }
  for (std::size_t e = 0; e < edgeCount; ++e) {
    const int label = records.edgeLabels[e];
    if (label == kNoEdgeMatchingLabel) continue;
    result.matching(static_cast<Eigen::Index>(e)) = first_face_matching_label(
        label, records.edgeLabelForwardFaces[e] == mesh.EF(static_cast<int>(e), 0));
  }
  for (auto &transition : result.edgeTransitions) {
    transition.matching = result.matching(static_cast<Eigen::Index>(transition.sourceEdge));
  }
  result.matchingComputed = true;

  std::vector<int> cycles;
  std::vector<int> indices;
  for (std::size_t v = 0; v < records.vertexIndices.size(); ++v) {
    const auto &numerator = records.vertexIndices[v];
    if (!numerator || *numerator == 0) continue;
    cycles.push_back(static_cast<int>(v));
    indices.push_back(*numerator);
  }
  result.singularCycles = Eigen::Map<const Eigen::VectorXi>(cycles.data(), static_cast<Eigen::Index>(cycles.size()));
  result.singularIndices = Eigen::Map<const Eigen::VectorXi>(indices.data(), static_cast<Eigen::Index>(indices.size()));
  result.singularitiesComputed = true;
}

} // namespace directional::authority
