// This file is part of Directional, a library for directional field processing.
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#pragma once
#ifndef DIRECTIONAL_AUTHORITY_EXACT_SOURCE_PATH_H
#define DIRECTIONAL_AUTHORITY_EXACT_SOURCE_PATH_H

#include <algorithm>
#include <array>
#include <compare>
#include <cstddef>
#include <map>
#include <optional>
#include <utility>
#include <variant>
#include <vector>

#include <directional/authority/FieldTransportAtlas.h>
#include <directional/authority/SourceSupport.h>

namespace directional::authority {

struct ExactSourceEdgePoint {
  SourceEdgeTopologyKey edge;
  FieldExactRational parameter;
  auto operator<=>(const ExactSourceEdgePoint &) const = default;
};

struct ExactSourceFacePoint {
  SourceFaceTopologyKey face;
  std::array<FieldExactRational, 3> barycentric;
  auto operator<=>(const ExactSourceFacePoint &) const = default;
};

using ExactSourcePoint =
    std::variant<SourceVertexId, ExactSourceEdgePoint, ExactSourceFacePoint>;

struct ExactSourceSupportPiece {
  SourceSupport carrier;
  ExactSourcePoint first;
  ExactSourcePoint second;
  auto operator<=>(const ExactSourceSupportPiece &) const = default;
};

using ExactSourcePath = std::vector<ExactSourceSupportPiece>;

/** How a witness table took one binding. A repeat of the stored value reuses
 * its identity. A different value for a stored key is contradictory evidence,
 * and the table keeps its first value. */
enum class ExactWitnessBinding : std::uint8_t { Inserted, Repeated, Contradicted };

/** Bind `key` to `value` in an exact witness table. The key is the exact
 * binding, so two keys that round to the same binary64 value stay distinct. */
template <typename Key, typename Value>
[[nodiscard]] ExactWitnessBinding bind_exact_witness(std::map<Key, Value> &table,
                                                     const Key &key,
                                                     const Value &value) {
  const auto [found, inserted] = table.emplace(key, value);
  if (inserted) return ExactWitnessBinding::Inserted;
  return found->second == value ? ExactWitnessBinding::Repeated
                                : ExactWitnessBinding::Contradicted;
}

/** Why an exact support rule refused its input. */
enum class ExactSupportFailure : std::uint8_t {
  NegativeWeight,      // a face weight below zero
  AllWeightsZero,      // every face weight is zero
  WeightSumNotOne,     // nonnegative face weights whose exact sum is not one
  ParameterOutOfRange, // an edge parameter outside [0, 1]
  CornerKeyMismatch,   // corners that are not the vertices of the face key
  EndpointKeyMismatch, // endpoints that do not form an edge key
};

/** The value of an exact support rule, or the reason it refused. */
template <typename T> class ExactSupportResult {
public:
  ExactSupportResult(T value) : state_(std::move(value)) {}
  ExactSupportResult(ExactSupportFailure failure) : state_(failure) {}

  [[nodiscard]] bool has_value() const {
    return std::holds_alternative<T>(state_);
  }
  explicit operator bool() const { return has_value(); }
  [[nodiscard]] const T &value() const { return std::get<T>(state_); }
  [[nodiscard]] ExactSupportFailure failure() const {
    return std::get<ExactSupportFailure>(state_);
  }
  /** The value without its reason, for callers that only test for success. */
  [[nodiscard]] std::optional<T> to_optional() const {
    if (!has_value()) return std::nullopt;
    return value();
  }

private:
  std::variant<T, ExactSupportFailure> state_;
};

/** A canonical edge point and the orientation of its input. Input given from
 * the high endpoint is Reverse; its canonical parameter is 1 minus the input. */
struct ExactSourceEdgeResolution {
  ExactSourcePoint point;
  Orientation orientation = Orientation::Forward;
};

/** An edge point at canonical parameter `parameter`, the coefficient of
 * `edge.second()`. Endpoints are canonical by construction. */
[[nodiscard]] inline ExactSupportResult<ExactSourcePoint>
canonical_exact_source_edge_point(const SourceEdgeTopologyKey &edge,
                                  const FieldExactRational &parameter) {
  const auto zero = FieldExactRational::from_integer(0);
  const auto one = FieldExactRational::from_integer(1);
  if (parameter < zero || parameter > one) {
    return ExactSupportFailure::ParameterOutOfRange;
  }
  if (parameter == zero) return ExactSourcePoint{edge.first()};
  if (parameter == one) return ExactSourcePoint{edge.second()};
  return ExactSourcePoint{ExactSourceEdgePoint{edge, parameter}};
}

/** An edge point given from `from` toward `to`, with `parameter` the
 * coefficient of `to`. Its canonical parameter is the coefficient of the high
 * endpoint, so input from the high endpoint maps t to 1 minus the input. */
[[nodiscard]] inline ExactSupportResult<ExactSourceEdgeResolution>
canonical_exact_source_directed_edge_point(const SourceVertexId from,
                                           const SourceVertexId to,
                                           const FieldExactRational &parameter) {
  const auto zero = FieldExactRational::from_integer(0);
  const auto one = FieldExactRational::from_integer(1);
  const auto edge = SourceEdgeTopologyKey::make(from, to);
  if (!edge) return ExactSupportFailure::EndpointKeyMismatch;
  if (parameter < zero || parameter > one) {
    return ExactSupportFailure::ParameterOutOfRange;
  }
  const bool reversed = from == edge.value().second();
  const auto point = canonical_exact_source_edge_point(
      edge.value(), reversed ? one - parameter : parameter);
  if (!point) return point.failure();
  return ExactSourceEdgeResolution{
      point.value(), reversed ? Orientation::Reverse : Orientation::Forward};
}

[[nodiscard]] inline ExactSupportResult<ExactSourcePoint>
canonical_exact_source_boundary_point(const FieldBoundaryPoint &point) {
  if (!point.parameter.in_unit_interval()) {
    return ExactSupportFailure::ParameterOutOfRange;
  }
  return canonical_exact_source_edge_point(point.edge, point.parameter.value);
}

/** A face point from weights in the face key's vertex order (the key sorts its
 * vertices). Weights must be nonnegative with exact sum one. Zero count selects
 * the support: two zeros a vertex, one zero an edge, none the face interior. */
[[nodiscard]] inline ExactSupportResult<ExactSourcePoint>
canonical_exact_source_face_point(
    const SourceFaceTopologyKey &face,
    const std::array<FieldExactRational, 3> &barycentric) {
  const auto zero = FieldExactRational::from_integer(0);
  const auto one = FieldExactRational::from_integer(1);
  FieldExactRational sum = zero;
  std::size_t zeroCount = 0U;
  for (const auto &coordinate : barycentric) {
    if (coordinate < zero) return ExactSupportFailure::NegativeWeight;
    if (coordinate == zero) ++zeroCount;
    sum = sum + coordinate;
  }
  if (zeroCount == 3U) return ExactSupportFailure::AllWeightsZero;
  if (sum != one) return ExactSupportFailure::WeightSumNotOne;

  const auto &vertices = face.vertices();
  if (zeroCount == 2U) {
    for (std::size_t corner = 0U; corner < 3U; ++corner) {
      if (barycentric[corner] == one) return ExactSourcePoint{vertices[corner]};
    }
    return ExactSupportFailure::WeightSumNotOne;
  }
  if (zeroCount == 1U) {
    std::array<std::size_t, 2> nonzero{};
    std::size_t count = 0U;
    for (std::size_t corner = 0U; corner < 3U; ++corner) {
      if (barycentric[corner] != zero) nonzero[count++] = corner;
    }
    if (count != 2U) return ExactSupportFailure::WeightSumNotOne;
    const auto edge = SourceEdgeTopologyKey::make(
        vertices[nonzero[0]], vertices[nonzero[1]]);
    if (!edge) return ExactSupportFailure::CornerKeyMismatch;
    const auto second = std::find(vertices.begin(), vertices.end(),
                                  edge.value().second());
    if (second == vertices.end()) return ExactSupportFailure::CornerKeyMismatch;
    return canonical_exact_source_edge_point(
        edge.value(), barycentric[static_cast<std::size_t>(
                          std::distance(vertices.begin(), second))]);
  }
  return ExactSourcePoint{ExactSourceFacePoint{face, barycentric}};
}

/** A face point from weights given in `corners` order. Each corner's weight
 * moves to its vertex's position in the face key. `corners` must name each
 * vertex of the key exactly once. */
[[nodiscard]] inline ExactSupportResult<ExactSourcePoint>
canonical_exact_source_face_point_in_corner_order(
    const SourceFaceTopologyKey &face,
    const std::array<SourceVertexId, 3> &corners,
    const std::array<FieldExactRational, 3> &weights) {
  const auto zero = FieldExactRational::from_integer(0);
  const auto &vertices = face.vertices();
  std::array<FieldExactRational, 3> keyOrder{zero, zero, zero};
  std::array<bool, 3> placed{false, false, false};
  for (std::size_t corner = 0U; corner < 3U; ++corner) {
    const auto found = std::find(vertices.begin(), vertices.end(), corners[corner]);
    if (found == vertices.end()) return ExactSupportFailure::CornerKeyMismatch;
    const auto index = static_cast<std::size_t>(std::distance(vertices.begin(), found));
    if (placed[index]) return ExactSupportFailure::CornerKeyMismatch;
    placed[index] = true;
    keyOrder[index] = weights[corner];
  }
  return canonical_exact_source_face_point(face, keyOrder);
}

[[nodiscard]] inline bool
exact_source_point_is_canonical(const ExactSourcePoint &point) {
  const auto zero = FieldExactRational::from_integer(0);
  const auto one = FieldExactRational::from_integer(1);
  if (std::holds_alternative<SourceVertexId>(point)) return true;
  if (const auto *edge = std::get_if<ExactSourceEdgePoint>(&point)) {
    return edge->parameter > zero && edge->parameter < one;
  }
  const auto &face = std::get<ExactSourceFacePoint>(point);
  FieldExactRational sum = zero;
  for (const auto &coordinate : face.barycentric) {
    if (coordinate <= zero) return false;
    sum = sum + coordinate;
  }
  return sum == one;
}

[[nodiscard]] inline bool source_face_contains_edge(
    const SourceFaceTopologyKey &face, const SourceEdgeTopologyKey &edge) {
  const auto &vertices = face.vertices();
  return std::find(vertices.begin(), vertices.end(), edge.first()) !=
             vertices.end() &&
         std::find(vertices.begin(), vertices.end(), edge.second()) !=
             vertices.end();
}

[[nodiscard]] inline bool exact_source_support_contains_point(
    const SourceSupport &carrier, const ExactSourcePoint &point) {
  if (const auto *vertex = std::get_if<SourceVertexSupport>(&carrier)) {
    const auto *pointVertex = std::get_if<SourceVertexId>(&point);
    return pointVertex != nullptr && *pointVertex == vertex->vertex;
  }
  if (const auto *edge = std::get_if<SourceEdgeSupport>(&carrier)) {
    if (const auto *pointVertex = std::get_if<SourceVertexId>(&point)) {
      return *pointVertex == edge->edge.first() ||
             *pointVertex == edge->edge.second();
    }
    const auto *edgePoint = std::get_if<ExactSourceEdgePoint>(&point);
    return edgePoint != nullptr && edgePoint->edge == edge->edge;
  }

  const auto face = std::get<SourceFaceInteriorSupport>(carrier).face;
  if (const auto *pointVertex = std::get_if<SourceVertexId>(&point)) {
    const auto &vertices = face.vertices();
    return std::find(vertices.begin(), vertices.end(), *pointVertex) !=
           vertices.end();
  }
  if (const auto *edgePoint = std::get_if<ExactSourceEdgePoint>(&point)) {
    return source_face_contains_edge(face, edgePoint->edge);
  }
  return std::get<ExactSourceFacePoint>(point).face == face;
}

[[nodiscard]] inline bool
exact_source_path_is_canonical(const ExactSourcePath &path) {
  if (path.empty()) return false;
  std::optional<ExactSourcePoint> previous;
  for (const auto &piece : path) {
    if (!exact_source_point_is_canonical(piece.first) ||
        !exact_source_point_is_canonical(piece.second) ||
        piece.first == piece.second ||
        !exact_source_support_contains_point(piece.carrier, piece.first) ||
        !exact_source_support_contains_point(piece.carrier, piece.second) ||
        (previous.has_value() && *previous != piece.first)) {
      return false;
    }
    previous = piece.second;
  }
  return true;
}

[[nodiscard]] inline ExactSourcePath
reverse_exact_source_path(const ExactSourcePath &path) {
  ExactSourcePath reversed;
  reversed.reserve(path.size());
  for (auto it = path.rbegin(); it != path.rend(); ++it) {
    reversed.push_back(ExactSourceSupportPiece{it->carrier, it->second,
                                               it->first});
  }
  return reversed;
}

[[nodiscard]] inline ExactSourcePath exact_source_path_for_orientation(
    const ExactSourcePath &path, const Orientation orientation) {
  return orientation == Orientation::Forward ? path
                                              : reverse_exact_source_path(path);
}

/** The stretch of one closed source edge that a straight piece runs along,
 * as the parameters of its two ends measured from `edge.first()` (0) toward
 * `edge.second()` (1), in the piece's direction. */
struct ExactSourceEdgeInterval {
  SourceEdgeTopologyKey edge;
  FieldExactRational first;
  FieldExactRational second;
};

/** The edge stretch a piece runs along: an edge piece, or a face-interior
 * piece whose two ends lie on one closed edge of its face. Empty for a piece
 * that leaves every edge of its face. */
[[nodiscard]] inline std::optional<ExactSourceEdgeInterval>
exact_source_piece_edge_interval(const ExactSourceSupportPiece &piece) {
  const auto parameter_on =
      [](const SourceEdgeTopologyKey &edge,
         const ExactSourcePoint &point) -> std::optional<FieldExactRational> {
    if (const auto *vertex = std::get_if<SourceVertexId>(&point)) {
      if (*vertex == edge.first()) return FieldExactRational::from_integer(0);
      if (*vertex == edge.second()) return FieldExactRational::from_integer(1);
      return std::nullopt;
    }
    if (const auto *edgePoint = std::get_if<ExactSourceEdgePoint>(&point)) {
      if (edgePoint->edge == edge) return edgePoint->parameter;
    }
    return std::nullopt;
  };
  std::vector<SourceEdgeTopologyKey> edges;
  if (const auto *edge = std::get_if<SourceEdgeSupport>(&piece.carrier)) {
    edges.push_back(edge->edge);
  } else if (const auto *face =
                 std::get_if<SourceFaceInteriorSupport>(&piece.carrier)) {
    const auto &vertices = face->face.vertices();
    for (std::size_t corner = 0U; corner < 3U; ++corner) {
      const auto cornerEdge = SourceEdgeTopologyKey::make(
          vertices[corner], vertices[(corner + 1U) % 3U]);
      if (cornerEdge) edges.push_back(cornerEdge.value());
    }
  }
  for (const auto &edge : edges) {
    const auto first = parameter_on(edge, piece.first);
    const auto second = parameter_on(edge, piece.second);
    if (first && second && *first != *second) {
      return ExactSourceEdgeInterval{edge, *first, *second};
    }
  }
  return std::nullopt;
}

/** The source edges along which both paths run for a positive length, in
 * either direction, sorted and unique. Stretches that only touch at a point
 * are not shared, and a piece that crosses a face interior shares nothing. */
[[nodiscard]] inline std::vector<SourceEdgeTopologyKey>
exact_source_paths_shared_edges(const ExactSourcePath &a,
                                const ExactSourcePath &b) {
  std::vector<SourceEdgeTopologyKey> shared;
  for (const auto &pieceA : a) {
    const auto stretchA = exact_source_piece_edge_interval(pieceA);
    if (!stretchA) continue;
    for (const auto &pieceB : b) {
      const auto stretchB = exact_source_piece_edge_interval(pieceB);
      if (!stretchB || stretchB->edge != stretchA->edge) continue;
      const auto low = std::max(std::min(stretchA->first, stretchA->second),
                                std::min(stretchB->first, stretchB->second));
      const auto high = std::min(std::max(stretchA->first, stretchA->second),
                                 std::max(stretchB->first, stretchB->second));
      if (low < high) shared.push_back(stretchA->edge);
    }
  }
  std::sort(shared.begin(), shared.end());
  shared.erase(std::unique(shared.begin(), shared.end()), shared.end());
  return shared;
}

/** Whether `b` runs back over `a` along source edges only: every piece of
 * both runs along an edge, and `b` passes the same stretches of the same
 * edges as `a`, in the reverse order and direction, whatever their carriers
 * and piece breaks. Consecutive pieces that continue along one edge in one
 * direction count as one stretch, so a path that runs over a stretch twice
 * or turns back along an edge is not a retrace of a path that does not.
 * False when either path crosses a face interior, so a retrace through a
 * face is not recognized here. */
[[nodiscard]] inline bool
exact_source_paths_retrace_along_edges(const ExactSourcePath &a,
                                       const ExactSourcePath &b) {
  if (a.empty() || b.empty() || a.front().first != b.back().second ||
      a.back().second != b.front().first) {
    return false;
  }
  const auto stretches = [](const ExactSourcePath &path)
      -> std::optional<std::vector<ExactSourceEdgeInterval>> {
    std::vector<ExactSourceEdgeInterval> run;
    for (const auto &piece : path) {
      const auto interval = exact_source_piece_edge_interval(piece);
      if (!interval) return std::nullopt;
      if (!run.empty() && run.back().edge == interval->edge &&
          run.back().second == interval->first &&
          (run.back().first < run.back().second) ==
              (interval->first < interval->second)) {
        run.back().second = interval->second;
      } else {
        run.push_back(*interval);
      }
    }
    return run;
  };
  const auto forward = stretches(a);
  const auto backward = stretches(b);
  if (!forward || !backward || forward->size() != backward->size()) {
    return false;
  }
  for (std::size_t index = 0U; index < forward->size(); ++index) {
    const ExactSourceEdgeInterval &there = (*forward)[index];
    const ExactSourceEdgeInterval &back =
        (*backward)[backward->size() - 1U - index];
    if (there.edge != back.edge || there.first != back.second ||
        there.second != back.first) {
      return false;
    }
  }
  return true;
}

/** A trace that runs back over an earlier trace along source edges, and the
 * earlier trace it repeats. Both are positions in the list given to
 * `exact_source_retraced_traces`, and `kept < removed`. */
struct ExactSourceRetracedTrace {
  std::size_t kept = 0U;
  std::size_t removed = 0U;

  auto operator<=>(const ExactSourceRetracedTrace &) const = default;
};

/** The traces that repeat an earlier trace of `paths` backwards along source
 * edges (`exact_source_paths_retrace_along_edges`), in increasing order of
 * `removed`. Each is paired with the first earlier trace it retraces that is
 * not itself removed, so a kept trace is never removed. An empty path
 * retraces nothing. */
[[nodiscard]] inline std::vector<ExactSourceRetracedTrace>
exact_source_retraced_traces(const std::vector<ExactSourcePath> &paths) {
  std::vector<ExactSourceRetracedTrace> retraced;
  std::vector<bool> removed(paths.size(), false);
  for (std::size_t later = 1U; later < paths.size(); ++later) {
    for (std::size_t earlier = 0U; earlier < later; ++earlier) {
      if (removed[earlier] ||
          !exact_source_paths_retrace_along_edges(paths[earlier], paths[later])) {
        continue;
      }
      removed[later] = true;
      retraced.push_back(ExactSourceRetracedTrace{earlier, later});
      break;
    }
  }
  return retraced;
}

} // namespace directional::authority

#endif // DIRECTIONAL_AUTHORITY_EXACT_SOURCE_PATH_H
