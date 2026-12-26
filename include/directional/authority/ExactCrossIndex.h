#pragma once

#include <directional/authority/ExactCrossSweep.h>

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

enum class ExactCrossIndexErrorCode : std::uint8_t {
  InvalidField,         ///< ray or label count does not match the mesh, a ray is zero or not tangent, or a label is outside Z/4
  InvalidVertex,        ///< a vertex coordinate is not finite
  TangentRayRefused,    ///< an exact tangent-ray primitive refused; tangentRayCode names it
  UnresolvedSign,       ///< a certified sign of a square-root expression is undecided
  IndexResidueMismatch, ///< k mod 4 differs from the quarter-turn residue of the star's labels
  NotClosedSurface,     ///< the Poincare-Hopf sum needs a closed mesh with an index on every vertex
  IndexSumMismatch,     ///< the vertex index sum differs from 4 chi
};

/** A refusal. Each field names the affected row when one applies. */
struct ExactCrossIndexFailure {
  ExactCrossIndexErrorCode code;
  std::optional<ExactTangentRayErrorCode> tangentRayCode;
  std::optional<std::size_t> vertex; ///< vertex row
  std::optional<std::size_t> face;   ///< face row
  std::optional<std::int64_t> indexSum;      ///< IndexSumMismatch: the observed sum of k(v)
  std::optional<std::int64_t> requiredIndexSum; ///< IndexSumMismatch: 4 chi
};

/**
 * Per-vertex index numerators k(v), with index k(v)/4. nullopt for a boundary
 * vertex, whose index is not defined here.
 */
using ExactVertexIndexNumerators = std::vector<std::optional<int>>;

class ExactVertexIndexResult {
public:
  ExactVertexIndexResult(ExactVertexIndexNumerators numerators)
      : outcome_(std::move(numerators)) {}
  ExactVertexIndexResult(ExactCrossIndexFailure failure) : outcome_(std::move(failure)) {}

  [[nodiscard]] bool ok() const {
    return std::holds_alternative<ExactVertexIndexNumerators>(outcome_);
  }
  [[nodiscard]] const ExactVertexIndexNumerators &value() const {
    return std::get<ExactVertexIndexNumerators>(outcome_);
  }
  [[nodiscard]] const ExactCrossIndexFailure &failure() const {
    return std::get<ExactCrossIndexFailure>(outcome_);
  }

private:
  std::variant<ExactVertexIndexNumerators, ExactCrossIndexFailure> outcome_;
};

/**
 * Exact integer index numerator k(v) of every interior vertex of a swept exact
 * cross field, by the lift rule in docs/ARCHITECTURE.md ("Exact tangent-ray
 * matching and index"). Uses only the mesh and the face representatives; the
 * edge labels are checked against k(v) mod 4 through the star residue.
 */
[[nodiscard]] ExactVertexIndexResult
exact_vertex_index_numerators(const TriMesh &mesh, const ExactSweptCrossField &field);

/**
 * Poincare-Hopf check of a closed mesh: the sum of all vertex index numerators
 * must equal 4 chi = 4 (V - E + F). Returns nullopt when the check passes.
 */
[[nodiscard]] std::optional<ExactCrossIndexFailure>
check_poincare_hopf_index_sum(const TriMesh &mesh, const ExactVertexIndexNumerators &numerators);

} // namespace directional::authority
