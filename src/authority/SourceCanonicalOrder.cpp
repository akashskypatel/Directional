// This file is part of Directional, a library for directional field processing.
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#include <directional/authority/SourceCanonicalOrder.h>

#include <directional/core/TriMesh.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <numeric>
#include <utility>
#include <vector>

namespace directional::authority {
namespace {

using Colour = std::size_t;
using Coordinates = std::array<double, 3>;
// Colour of a vertex, then the sorted colour pairs of its incident faces.
using Signature = std::pair<Colour, std::vector<std::pair<Colour, Colour>>>;

SourceCanonicalOrderFailure refusal(SourceCanonicalOrderErrorCode code) {
  SourceCanonicalOrderFailure failure;
  failure.code = code;
  return failure;
}

} // namespace

std::size_t SourceCanonicalOrder::vertex_rank(SourceVertexId vertex) const {
  return vertexRanks_.at(vertex.index());
}

std::size_t SourceCanonicalOrder::face_rank(SourceFaceId face) const {
  return faceRanks_.at(face.index());
}

const SourceFaceKey &SourceCanonicalOrder::face_key(SourceFaceId face) const {
  return faceKeys_.at(face.index());
}

SourceEdgeKey
SourceCanonicalOrder::edge_key(const SourceEdgeTopologyKey &edge) const {
  std::size_t a = vertex_rank(edge.first());
  std::size_t b = vertex_rank(edge.second());
  if (b < a) {
    std::swap(a, b);
  }
  return {a, b};
}

std::variant<SourceCanonicalOrder, SourceCanonicalOrderFailure>
compute_source_canonical_order(const TriMesh &mesh) {
  if (mesh.V.cols() != 3 || mesh.F.cols() != 3) {
    return refusal(SourceCanonicalOrderErrorCode::InvalidMesh);
  }
  const auto vertexCount = static_cast<std::size_t>(mesh.V.rows());
  const auto faceCount = static_cast<std::size_t>(mesh.F.rows());

  std::vector<Coordinates> points(vertexCount);
  for (std::size_t v = 0; v < vertexCount; ++v) {
    for (int k = 0; k < 3; ++k) {
      points[v][k] = mesh.V(static_cast<int>(v), k);
      if (!std::isfinite(points[v][k])) {
        auto failure = refusal(SourceCanonicalOrderErrorCode::NonFiniteVertex);
        failure.vertexRows = {v};
        return failure;
      }
    }
  }

  // Corners are checked through the same typed ids and key as the rest of the
  // authority layer, which refuse out-of-range and repeated corners.
  std::vector<std::array<std::size_t, 3>> corners(faceCount);
  for (std::size_t f = 0; f < faceCount; ++f) {
    std::vector<SourceVertexId> ids;
    for (std::size_t c = 0; c < 3; ++c) {
      const auto id = SourceVertexId::from_index(
          mesh.F(static_cast<int>(f), static_cast<int>(c)), vertexCount);
      if (!id) {
        auto failure = refusal(SourceCanonicalOrderErrorCode::InvalidSourceFace);
        failure.faceRows = {f};
        failure.domainError = id.error();
        return failure;
      }
      ids.push_back(id.value());
      corners[f][c] = id.value().index();
    }
    const auto key = SourceFaceTopologyKey::make({ids[0], ids[1], ids[2]});
    if (!key) {
      auto failure = refusal(SourceCanonicalOrderErrorCode::InvalidSourceFace);
      failure.faceRows = {f};
      failure.domainError = key.error();
      return failure;
    }
  }

  std::vector<std::vector<std::pair<std::size_t, std::size_t>>> incident(
      vertexCount);
  for (std::size_t f = 0; f < faceCount; ++f) {
    for (std::size_t c = 0; c < 3; ++c) {
      incident[corners[f][c]].emplace_back(f, c);
    }
  }

  // Initial colours: rank of the exact coordinate triple among distinct triples.
  std::vector<std::size_t> byCoordinates(vertexCount);
  std::iota(byCoordinates.begin(), byCoordinates.end(), std::size_t{0});
  std::sort(byCoordinates.begin(), byCoordinates.end(),
            [&](std::size_t a, std::size_t b) { return points[a] < points[b]; });
  std::vector<Colour> colour(vertexCount, 0);
  Colour classCount = 0;
  for (std::size_t i = 0; i < vertexCount; ++i) {
    const std::size_t v = byCoordinates[i];
    if (i == 0 || !(points[byCoordinates[i - 1]] == points[v])) {
      ++classCount;
    }
    colour[v] = classCount - 1;
  }

  // Refinement: a class splits when its incident faces see different colour
  // pairs. The old colour leads each signature, so colours keep their order and
  // the result depends only on coordinates and topology.
  while (classCount < vertexCount) {
    std::vector<Signature> signatures(vertexCount);
    for (std::size_t v = 0; v < vertexCount; ++v) {
      signatures[v].first = colour[v];
      for (const auto [f, c] : incident[v]) {
        const Colour a = colour[corners[f][(c + 1) % 3]];
        const Colour b = colour[corners[f][(c + 2) % 3]];
        signatures[v].second.emplace_back(std::min(a, b), std::max(a, b));
      }
      std::sort(signatures[v].second.begin(), signatures[v].second.end());
    }
    std::vector<std::size_t> order(vertexCount);
    std::iota(order.begin(), order.end(), std::size_t{0});
    std::sort(order.begin(), order.end(), [&](std::size_t a, std::size_t b) {
      return signatures[a] < signatures[b];
    });
    std::vector<Colour> refined(vertexCount, 0);
    Colour refinedCount = 0;
    for (std::size_t i = 0; i < vertexCount; ++i) {
      const std::size_t v = order[i];
      if (i == 0 || !(signatures[order[i - 1]] == signatures[v])) {
        ++refinedCount;
      }
      refined[v] = refinedCount - 1;
    }
    if (refinedCount == classCount) {
      break;
    }
    colour = std::move(refined);
    classCount = refinedCount;
  }

  if (classCount < vertexCount) {
    // The smallest unbroken class, chosen by colour and not by row.
    std::vector<std::size_t> multiplicity(classCount, 0);
    for (const Colour c : colour) {
      ++multiplicity[c];
    }
    const auto tied = std::find_if(multiplicity.begin(), multiplicity.end(),
                                   [](std::size_t m) { return m > 1; });
    auto failure = refusal(SourceCanonicalOrderErrorCode::AmbiguousSourceVertexOrder);
    const auto tiedColour = static_cast<Colour>(tied - multiplicity.begin());
    for (std::size_t v = 0; v < vertexCount; ++v) {
      if (colour[v] == tiedColour) {
        failure.vertexRows.push_back(v);
      }
    }
    return failure;
  }

  std::vector<SourceFaceKey> faceKeys(faceCount);
  for (std::size_t f = 0; f < faceCount; ++f) {
    SourceFaceKey key{colour[corners[f][0]], colour[corners[f][1]],
                      colour[corners[f][2]]};
    std::sort(key.begin(), key.end());
    faceKeys[f] = key;
  }

  std::vector<std::size_t> byKey(faceCount);
  std::iota(byKey.begin(), byKey.end(), std::size_t{0});
  std::sort(byKey.begin(), byKey.end(), [&](std::size_t a, std::size_t b) {
    return faceKeys[a] < faceKeys[b];
  });
  for (std::size_t i = 1; i < faceCount; ++i) {
    const std::size_t a = byKey[i - 1];
    const std::size_t b = byKey[i];
    if (faceKeys[a] == faceKeys[b]) {
      auto failure = refusal(SourceCanonicalOrderErrorCode::DuplicateSourceFace);
      failure.faceRows = {std::min(a, b), std::max(a, b)};
      return failure;
    }
  }
  std::vector<std::size_t> faceRanks(faceCount, 0);
  for (std::size_t i = 0; i < faceCount; ++i) {
    faceRanks[byKey[i]] = i;
  }

  return SourceCanonicalOrder(std::move(colour), std::move(faceKeys),
                              std::move(faceRanks));
}

} // namespace directional::authority
