#pragma once

#include <directional/authority/ExactCrossIndex.h>
#include <directional/authority/ExactCrossSweep.h>
#include <directional/fields/CrossField.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <utility>
#include <variant>

namespace directional {
class TriMesh;
}

namespace directional::authority {

enum class ExactCrossImportErrorCode : std::uint8_t {
  InvalidField,            ///< sizes do not match the mesh, a ray is zero, or a label is outside Z/4
  RoundingUnresolved,      ///< a unit component did not round to one binary64 value at the precision limit
  ImportPathRefused,       ///< the binary64 import path did not publish matching or singularities
  ExactImportDisagreement, ///< the import path's matching or singularities differ from the exact field
};

/** A refusal. The optional fields name the edge or vertex of a disagreement. */
struct ExactCrossImportFailure {
  ExactCrossImportErrorCode code;
  std::optional<std::size_t> edge;   ///< edge row, for a matching disagreement
  std::optional<std::size_t> vertex; ///< vertex row, for an index disagreement
};

class ExactCrossImportResult {
public:
  ExactCrossImportResult(fields::CrossFieldResult field) : outcome_(std::move(field)) {}
  ExactCrossImportResult(ExactCrossImportFailure failure) : outcome_(std::move(failure)) {}

  [[nodiscard]] bool ok() const {
    return std::holds_alternative<fields::CrossFieldResult>(outcome_);
  }
  [[nodiscard]] const fields::CrossFieldResult &value() const {
    return std::get<fields::CrossFieldResult>(outcome_);
  }
  [[nodiscard]] const ExactCrossImportFailure &failure() const {
    return std::get<ExactCrossImportFailure>(outcome_);
  }

private:
  std::variant<fields::CrossFieldResult, ExactCrossImportFailure> outcome_;
};

/**
 * Nearest binary64 value to each component of the unit vector v / |v|, from
 * certified enclosures of sqrt(v.v) (no floating square root). Refines until
 * both enclosure ends round to the same value; nullopt at the precision limit.
 */
[[nodiscard]] std::optional<std::array<double, 3>>
round_unit_vector(const ExactVector3 &v);

/**
 * Converts a swept exact cross field into a CrossFieldResult. The exact
 * representatives are the authority: the binary64 directions are their
 * correctly rounded unit vectors, which go through the existing import path
 * (principal matching and singularity extraction). The import's matching must
 * equal the exact edge labels in EF order, and its singularities must equal the
 * exact index numerators per vertex; any disagreement is refused, not overridden.
 * Boundary edges and boundary vertices are not compared: the exact field defines
 * no label or index there.
 *
 * With combDirections, the imported field is combed by the existing combing
 * code, as the strict route combs its field. Each carrier is then the exact
 * branch named by the face's quarter turn, and the matching is checked in the
 * combed gauge. The default imports the uncombed field.
 */
[[nodiscard]] ExactCrossImportResult
import_exact_cross_field(const TriMesh &mesh, const ExactSweptCrossField &field,
                         const ExactVertexIndexNumerators &indices,
                         bool combDirections = false);

} // namespace directional::authority
