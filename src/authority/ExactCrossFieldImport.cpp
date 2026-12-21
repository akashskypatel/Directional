#include <directional/authority/ExactCrossFieldImport.h>

#include <directional/authority/FieldTransportAtlas.h>
#include <directional/core/CartesianField.h>
#include <directional/core/TriMesh.h>
#include <directional/fields/PCFaceTangentBundle.h>

#include <cstddef>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace directional::authority {
namespace {

using Rational = FieldExactRational;

bool is_zero_vector(const ExactVector3 &v) {
  return v[0].is_zero() && v[1].is_zero() && v[2].is_zero();
}

ExactVector3 cross(const ExactVector3 &a, const ExactVector3 &b) {
  return {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]};
}

std::array<ENumber, 3> to_enumber(const ExactVector3 &v) {
  return {ENumber(v[0].exact_numerator(), v[0].exact_denominator(), true),
          ENumber(v[1].exact_numerator(), v[1].exact_denominator(), true),
          ENumber(v[2].exact_numerator(), v[2].exact_denominator(), true)};
}

/**
 * Nearest binary64 value of coefficient * sqrt(radicand), radicand > 0. The root
 * is enclosed by FieldExactRational::sqrt_bounds at precision 2^-bits; the value
 * is returned once both enclosure ends round to the same binary64 value.
 */
std::optional<double> round_coefficient_times_root(const Rational &coefficient,
                                                   const Rational &radicand) {
  for (std::size_t bits = 64; bits <= 4096; bits *= 2) {
    const auto root = radicand.sqrt_bounds(bits);
    if (!root) return std::nullopt;
    const double low = (coefficient * root->first).nearest_binary64();
    const double high = (coefficient * root->second).nearest_binary64();
    if (low == high) return low;
  }
  return std::nullopt;
}

std::optional<ExactVector3> exact_corner(const TriMesh &mesh, const int vertex) {
  return exact_point({mesh.V(vertex, 0), mesh.V(vertex, 1), mesh.V(vertex, 2)});
}

ExactCrossImportResult refuse(const ExactCrossImportErrorCode code) {
  return ExactCrossImportResult(
      ExactCrossImportFailure{code, std::nullopt, std::nullopt});
}

ExactCrossImportResult refuse_edge(const std::size_t edge) {
  return ExactCrossImportResult(ExactCrossImportFailure{
      ExactCrossImportErrorCode::ExactImportDisagreement, edge, std::nullopt});
}

ExactCrossImportResult refuse_vertex(const std::size_t vertex) {
  return ExactCrossImportResult(ExactCrossImportFailure{
      ExactCrossImportErrorCode::ExactImportDisagreement, std::nullopt, vertex});
}

} // namespace

std::optional<std::array<double, 3>> round_unit_vector(const ExactVector3 &v) {
  if (is_zero_vector(v)) return std::nullopt;
  const Rational normSquared = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
  std::array<double, 3> unit{};
  for (std::size_t i = 0; i < 3; ++i) {
    // v_i / sqrt(|v|^2) = (v_i / |v|^2) * sqrt(|v|^2)
    const auto component = round_coefficient_times_root(v[i] / normSquared, normSquared);
    if (!component) return std::nullopt;
    unit[i] = *component;
  }
  return unit;
}

ExactCrossImportResult import_exact_cross_field(const TriMesh &mesh,
                                                const ExactSweptCrossField &field,
                                                const ExactVertexIndexNumerators &indices) {
  const auto faceCount = static_cast<std::size_t>(mesh.F.rows());
  const auto edgeCount = static_cast<std::size_t>(mesh.EV.rows());
  const auto vertexCount = static_cast<std::size_t>(mesh.V.rows());
  if (field.faceRays.size() != faceCount || field.edgeLabels.size() != edgeCount ||
      field.edgeLabelForwardFaces.size() != edgeCount || indices.size() != vertexCount) {
    return refuse(ExactCrossImportErrorCode::InvalidField);
  }
  for (std::size_t e = 0; e < edgeCount; ++e) {
    const int label = field.edgeLabels[e];
    if (label == kNoEdgeMatchingLabel) continue;
    if (label < 0 || label > 3 || field.edgeLabelForwardFaces[e] < 0) {
      return refuse(ExactCrossImportErrorCode::InvalidField);
    }
  }

  // Exact representatives, and their binary64 unit directions in the raw layout
  // [d, N x d, -d, -(N x d)] of the four branches.
  std::vector<std::array<ENumber, 3>> representatives;
  representatives.reserve(faceCount);
  Eigen::MatrixXd rawDirections(static_cast<Eigen::Index>(faceCount), 12);
  for (std::size_t f = 0; f < faceCount; ++f) {
    const ExactVector3 &d = field.faceRays[f];
    const auto a = exact_corner(mesh, mesh.F(f, 0));
    const auto b = exact_corner(mesh, mesh.F(f, 1));
    const auto c = exact_corner(mesh, mesh.F(f, 2));
    if (!a || !b || !c) return refuse(ExactCrossImportErrorCode::InvalidField);
    const auto normal = exact_face_normal(*a, *b, *c);
    if (!normal.ok() || is_zero_vector(d)) return refuse(ExactCrossImportErrorCode::InvalidField);
    const ExactVector3 perpendicular = cross(normal.value(), d);
    const auto primary = round_unit_vector(d);
    const auto secondary = round_unit_vector(perpendicular);
    if (!primary || !secondary) return refuse(ExactCrossImportErrorCode::RoundingUnresolved);
    const auto row = static_cast<Eigen::Index>(f);
    for (Eigen::Index k = 0; k < 3; ++k) {
      rawDirections(row, k) = (*primary)[static_cast<std::size_t>(k)];
      rawDirections(row, 3 + k) = (*secondary)[static_cast<std::size_t>(k)];
      rawDirections(row, 6 + k) = -(*primary)[static_cast<std::size_t>(k)];
      rawDirections(row, 9 + k) = -(*secondary)[static_cast<std::size_t>(k)];
    }
    representatives.push_back(to_enumber(d));
  }

  // The binary64 import path: the rounded directions become an extrinsic field,
  // then principal matching and singularity extraction as for any imported field.
  fields::CrossFieldResult result;
  try {
    PCFaceTangentBundle bundle;
    bundle.init(mesh);
    CartesianField imported;
    imported.init(bundle, fieldTypeEnum::RAW_FIELD, fields::kCrossFieldDegree);
    imported.set_extrinsic_field(rawDirections);
    result = fields::finalize_cross_field_result(imported, false, true);
  } catch (const std::runtime_error &) {
    return refuse(ExactCrossImportErrorCode::ImportPathRefused);
  }
  if (!result.matchingComputed || !result.singularitiesComputed ||
      result.matching.size() != static_cast<Eigen::Index>(edgeCount) ||
      result.singularCycles.size() != result.singularIndices.size()) {
    return refuse(ExactCrossImportErrorCode::ImportPathRefused);
  }

  // Matching: the exact label counts branches from the lower-rank face of the
  // edge (edgeLabelForwardFaces). The import counts from EF(e, 0), so the label
  // is negated when the lower-rank face is EF(e, 1) (reciprocity, Z/4).
  for (std::size_t e = 0; e < edgeCount; ++e) {
    const int label = field.edgeLabels[e];
    if (label == kNoEdgeMatchingLabel) continue;
    const bool forwardIsFirst = field.edgeLabelForwardFaces[e] == mesh.EF(e, 0);
    const int expected = ((forwardIsFirst ? label : -label) % 4 + 4) % 4;
    const int actual = ((result.matching(static_cast<Eigen::Index>(e)) % 4) + 4) % 4;
    if (expected != actual) return refuse_edge(e);
  }

  // Singularities: the import lists each singular vertex with its numerator. The
  // exact field defines a numerator only at interior vertices; a boundary vertex
  // is not compared (the import's boundary turning there is not a cone index).
  std::vector<int> importedIndex(vertexCount, 0);
  std::vector<bool> listed(vertexCount, false);
  for (Eigen::Index i = 0; i < result.singularCycles.size(); ++i) {
    const int vertex = result.singularCycles(i);
    if (vertex < 0 || static_cast<std::size_t>(vertex) >= vertexCount) {
      return refuse(ExactCrossImportErrorCode::ImportPathRefused);
    }
    const auto index = static_cast<std::size_t>(vertex);
    if (listed[index]) return refuse_vertex(index);
    listed[index] = true;
    importedIndex[index] = result.singularIndices(i);
  }
  for (std::size_t v = 0; v < vertexCount; ++v) {
    if (!indices[v].has_value()) continue;
    if (importedIndex[v] != *indices[v]) return refuse_vertex(v);
  }

  result.exactFaceRepresentatives = std::move(representatives);
  result.exactFaceRepresentativesComputed = true;
  return ExactCrossImportResult(std::move(result));
}

} // namespace directional::authority
