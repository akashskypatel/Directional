// This file is part of Directional, a library for directional field processing.
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#pragma once

#ifndef DIRECTIONAL_AUTHORITY_SOURCE_CANONICAL_ORDER_H
#define DIRECTIONAL_AUTHORITY_SOURCE_CANONICAL_ORDER_H

#include <directional/authority/AuthorityIds.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <variant>
#include <vector>

namespace directional {
class TriMesh;
}

namespace directional::authority {

enum class SourceCanonicalOrderErrorCode : std::uint8_t {
  InvalidMesh,                ///< V is not n x 3 or F is not m x 3
  NonFiniteVertex,            ///< a coordinate is NaN or infinite; vertexRows names the row
  InvalidSourceFace,          ///< a corner is out of range or repeats; domainError and faceRows name it
  AmbiguousSourceVertexOrder, ///< distinct rows survive colour refinement; vertexRows lists them
  DuplicateSourceFace,        ///< two face rows share one sorted vertex triple; faceRows lists both
};

/** A refusal. Row lists are ascending; each field is empty when it does not apply. */
struct SourceCanonicalOrderFailure {
  SourceCanonicalOrderErrorCode code = SourceCanonicalOrderErrorCode::InvalidMesh;
  std::vector<std::size_t> vertexRows;
  std::vector<std::size_t> faceRows;
  std::optional<DomainError> domainError;
};

/** Sorted canonical vertex ranks of a face or an edge. */
using SourceFaceKey = std::array<std::size_t, 3>;
using SourceEdgeKey = std::array<std::size_t, 2>;

/**
 * Canonical order of the source vertices and faces of one mesh.
 *
 * Vertex rank is the rank of the exact binary64 coordinate triple (signed zeros
 * compare equal), refined by incident-face signatures until stable, so
 * coincident vertices with distinct topology get distinct ranks. Ranks are a
 * bijection on vertices, and no row index takes part in any comparison.
 * A face key is its sorted vertex-rank triple, an edge key its sorted rank pair,
 * and a face rank is the position of its key among all keys.
 *
 * Rows are locators only: each accessor takes a checked id and returns a value
 * that does not change under a row permutation of the input.
 */
class SourceCanonicalOrder {
public:
  [[nodiscard]] std::size_t vertex_rank(SourceVertexId vertex) const;
  [[nodiscard]] std::size_t face_rank(SourceFaceId face) const;
  [[nodiscard]] const SourceFaceKey &face_key(SourceFaceId face) const;
  [[nodiscard]] SourceEdgeKey edge_key(const SourceEdgeTopologyKey &edge) const;

  [[nodiscard]] std::size_t vertex_count() const noexcept {
    return vertexRanks_.size();
  }
  [[nodiscard]] std::size_t face_count() const noexcept {
    return faceKeys_.size();
  }

private:
  friend std::variant<SourceCanonicalOrder, SourceCanonicalOrderFailure>
  compute_source_canonical_order(const TriMesh &mesh);

  SourceCanonicalOrder(std::vector<std::size_t> vertexRanks,
                       std::vector<SourceFaceKey> faceKeys,
                       std::vector<std::size_t> faceRanks)
      : vertexRanks_(std::move(vertexRanks)), faceKeys_(std::move(faceKeys)),
        faceRanks_(std::move(faceRanks)) {}

  std::vector<std::size_t> vertexRanks_; ///< by vertex row
  std::vector<SourceFaceKey> faceKeys_;  ///< by face row
  std::vector<std::size_t> faceRanks_;   ///< by face row
};

/** Either the canonical order or the refusal that stopped it. */
using SourceCanonicalOrderResult =
    std::variant<SourceCanonicalOrder, SourceCanonicalOrderFailure>;

/**
 * Computes the canonical order once from V and F. Refuses non-finite
 * coordinates, invalid faces, two faces with one vertex triple, and any tie
 * between distinct vertex rows that refinement cannot break. Zero area is not
 * checked here.
 */
[[nodiscard]] SourceCanonicalOrderResult
compute_source_canonical_order(const TriMesh &mesh);

} // namespace directional::authority

#endif // DIRECTIONAL_AUTHORITY_SOURCE_CANONICAL_ORDER_H
