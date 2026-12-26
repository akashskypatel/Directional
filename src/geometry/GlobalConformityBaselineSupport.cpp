#include "GlobalConformityBaselineSupport.h"

#include <algorithm>
#include <array>
#include <map>
#include <set>
#include <string>

namespace directional::geometry::global_conformity_baseline_detail {
namespace {

using authority::FieldExactRational;
using VertexWeights = std::map<std::size_t, FieldExactRational>;

constexpr std::uint64_t kFnvOffset = 1469598103934665603ULL;
constexpr std::uint64_t kFnvPrime = 1099511628211ULL;

void hash_byte(std::uint64_t &hash, std::uint8_t value) {
  hash ^= value;
  hash *= kFnvPrime;
}

void hash_u64(std::uint64_t &hash, std::uint64_t value) {
  for (unsigned shift = 0; shift < 64U; shift += 8U) {
    hash_byte(hash, static_cast<std::uint8_t>((value >> shift) & 0xffU));
  }
}

void hash_string(std::uint64_t &hash, const std::string &value) {
  hash_u64(hash, static_cast<std::uint64_t>(value.size()));
  for (const unsigned char byte : value) hash_byte(hash, byte);
}

void hash_eint(std::uint64_t &hash, const EInt &value) {
  hash_string(hash, value.to_string());
}

void hash_exact(std::uint64_t &hash, const FieldExactRational &value) {
  hash_eint(hash, value.exact_numerator());
  hash_eint(hash, value.exact_denominator());
}

FieldExactRational exact_integer(long long value) {
  return *FieldExactRational::from_exact_fraction(EInt(value), EInt(1));
}

FieldExactRational exact_ratio(const EInt &numerator, const EInt &denominator) {
  return *FieldExactRational::from_exact_fraction(numerator, denominator);
}

void add_weight(VertexWeights &weights, std::size_t vertex,
                const FieldExactRational &weight) {
  const auto [it, inserted] = weights.emplace(vertex, weight);
  if (!inserted) it->second = it->second + weight;
}

std::optional<VertexWeights> point_weights(const ConformitySourcePoint &point,
                                           std::size_t vertexCount) {
  if (!authority::exact_source_point_is_canonical(point)) return std::nullopt;
  const auto zero = exact_integer(0);
  const auto one = exact_integer(1);
  VertexWeights weights;
  if (const auto *vertex = std::get_if<authority::SourceVertexId>(&point)) {
    if (vertex->index() >= vertexCount) return std::nullopt;
    weights.emplace(vertex->index(), one);
    return weights;
  }
  if (const auto *edge = std::get_if<ConformityEdgePoint>(&point)) {
    if (edge->edge.first().index() >= vertexCount ||
        edge->edge.second().index() >= vertexCount || edge->parameter < zero ||
        edge->parameter > one) {
      return std::nullopt;
    }
    add_weight(weights, edge->edge.first().index(), one - edge->parameter);
    add_weight(weights, edge->edge.second().index(), edge->parameter);
    return weights;
  }
  const auto &face = std::get<ConformityFacePoint>(point);
  FieldExactRational sum = zero;
  for (std::size_t corner = 0U; corner < 3U; ++corner) {
    if (face.face.vertices()[corner].index() >= vertexCount ||
        face.barycentric[corner] < zero) {
      return std::nullopt;
    }
    sum = sum + face.barycentric[corner];
    add_weight(weights, face.face.vertices()[corner].index(),
               face.barycentric[corner]);
  }
  return sum == one ? std::optional<VertexWeights>(weights) : std::nullopt;
}

bool carrier_contains(const authority::SourceSupport &carrier,
                      const VertexWeights &weights) {
  std::set<std::size_t> allowed;
  if (const auto *vertex = std::get_if<authority::SourceVertexSupport>(&carrier)) {
    allowed.insert(vertex->vertex.index());
  } else if (const auto *edge =
                 std::get_if<authority::SourceEdgeSupport>(&carrier)) {
    allowed.insert(edge->edge.first().index());
    allowed.insert(edge->edge.second().index());
  } else {
    for (const auto faceVertex :
         std::get<authority::SourceFaceInteriorSupport>(carrier).face.vertices()) {
      allowed.insert(faceVertex.index());
    }
  }
  for (const auto &[vertex, weight] : weights) {
    if (weight != exact_integer(0) && !allowed.contains(vertex)) return false;
  }
  return true;
}

std::optional<std::array<FieldExactRational, 3>> exact_position(
    const VertexWeights &weights, const Eigen::MatrixXd &vertices) {
  std::array<FieldExactRational, 3> position{
      exact_integer(0), exact_integer(0), exact_integer(0)};
  for (const auto &[vertex, weight] : weights) {
    if (vertex >= static_cast<std::size_t>(vertices.rows())) return std::nullopt;
    for (int axis = 0; axis < 3; ++axis) {
      const auto coordinate =
          FieldExactRational::from_double_exact(vertices(
              static_cast<Eigen::Index>(vertex), axis));
      if (!coordinate) return std::nullopt;
      position[static_cast<std::size_t>(axis)] =
          position[static_cast<std::size_t>(axis)] + weight * *coordinate;
    }
  }
  return position;
}

// D7 density rho = 1/h, interpolated from exact vertex reciprocals so that it
// is affine on every source simplex (RA-216).
std::optional<FieldExactRational>
exact_reciprocal_target(const VertexWeights &weights,
                        const Eigen::VectorXd &target) {
  FieldExactRational value = exact_integer(0);
  for (const auto &[vertex, weight] : weights) {
    if (vertex >= static_cast<std::size_t>(target.size())) return std::nullopt;
    const auto exact =
        FieldExactRational::from_double_exact(target(static_cast<Eigen::Index>(vertex)));
    if (!exact || *exact <= exact_integer(0)) return std::nullopt;
    value = value + weight / *exact;
  }
  return value;
}

// Each straight run contributes the floor of its exact metric length at this
// many fractional bits; the D7 count rounds their sum once (RA-216).
constexpr std::size_t kPartitionStableMetricFractionalBits = 64U;

EInt exact_power(EInt base, std::size_t exponent) {
  EInt result(1);
  while (exponent != 0U) {
    if ((exponent & 1U) != 0U) result *= base;
    exponent >>= 1U;
    if (exponent != 0U) base *= base;
  }
  return result;
}

EInt integer_sqrt_floor(const EInt &value) {
  if (value <= EInt(0)) return EInt(0);
  EInt guess = exact_power(EInt(2), (value.magnitude_bits() + 1U) / 2U);
  while (true) {
    const EInt next = (guess + value / guess) / EInt(2);
    if (next >= guess) return guess;
    guess = next;
  }
}

// floor(2^64 * metric) for a run's exact squared metric: its D7 count share.
EInt scaled_metric_floor(const FieldExactRational &squared, const EInt &scale) {
  return integer_sqrt_floor(squared.exact_numerator() * scale * scale /
                            squared.exact_denominator());
}

// ceil(2^64 * metric): the run's breakpoint weight, at least 1 for every
// positive-length run, so no run is erased and reversal stays exact (RA-217).
EInt scaled_metric_ceiling(const FieldExactRational &squared, const EInt &scale) {
  const EInt scaledSquare = squared.exact_numerator() * scale * scale;
  EInt ceiling = scaledSquare / squared.exact_denominator();
  if (ceiling * squared.exact_denominator() != scaledSquare) ceiling += EInt(1);
  return integer_sqrt_floor(ceiling - EInt(1)) + EInt(1);
}

} // namespace

EInt exact_from_size(std::size_t value) {
  EInt out(0);
  for (int bit = static_cast<int>(sizeof(std::size_t) * 8U) - 1; bit >= 0;
       --bit) {
    out *= EInt(2);
    if (((value >> static_cast<unsigned>(bit)) & std::size_t{1}) != 0U) {
      out += EInt(1);
    }
  }
  return out;
}

std::optional<EInt> derive_preferred_count_exact(
    const ConformitySpanInput &span, const Eigen::MatrixXd &sourceVertices,
    const Eigen::VectorXd &targetSize) {
  return derive_partition_stable_preferred_count_exact(span, sourceVertices,
                                                       targetSize);
}

std::optional<std::vector<BaselineConformityMetricRun>>
derive_partition_stable_metric_runs(const ConformitySpanInput &span,
                                    const Eigen::MatrixXd &sourceVertices,
                                    const Eigen::VectorXd &targetSize) {
  if (span.supportPieces.empty()) return std::nullopt;
  const auto zero = exact_integer(0);
  const auto half = exact_ratio(EInt(1), EInt(2));
  // A run is a maximal sequence of consecutive pieces along one direction u.
  // rho is affine on each piece, so a piece d contributes exactly
  // (d.u) * (rho0 + rho1) / 2 / |u|, and the run's squared metric is rational.
  std::vector<BaselineConformityMetricRun> runs;
  std::array<FieldExactRational, 3> direction{zero, zero, zero};
  FieldExactRational directionSquared = zero;
  FieldExactRational runMeasure = zero;
  std::vector<FieldExactRational> runAlong;
  const auto close_run = [&](std::size_t endPiece) {
    if (runAlong.empty()) return;
    BaselineConformityMetricRun run;
    run.firstPiece = endPiece - runAlong.size();
    FieldExactRational length = zero;
    for (const auto &along : runAlong) length = length + along;
    FieldExactRational start = zero;
    for (const auto &along : runAlong) {
      run.pieceStarts.push_back(start / length);
      start = start + along;
    }
    run.squaredMetric = runMeasure * runMeasure / directionSquared;
    runs.push_back(std::move(run));
    runAlong.clear();
  };
  std::optional<ConformitySourcePoint> previous;
  for (std::size_t index = 0U; index < span.supportPieces.size(); ++index) {
    const auto &piece = span.supportPieces[index];
    if (previous && *previous != piece.first) return std::nullopt;
    const auto first =
        point_weights(piece.first, static_cast<std::size_t>(sourceVertices.rows()));
    const auto second =
        point_weights(piece.second, static_cast<std::size_t>(sourceVertices.rows()));
    if (!first || !second || piece.first == piece.second ||
        !carrier_contains(piece.carrier, *first) ||
        !carrier_contains(piece.carrier, *second)) {
      return std::nullopt;
    }
    const auto p0 = exact_position(*first, sourceVertices);
    const auto p1 = exact_position(*second, sourceVertices);
    const auto rho0 = exact_reciprocal_target(*first, targetSize);
    const auto rho1 = exact_reciprocal_target(*second, targetSize);
    if (!p0 || !p1 || !rho0 || !rho1) return std::nullopt;

    std::array<FieldExactRational, 3> delta{zero, zero, zero};
    FieldExactRational deltaSquared = zero;
    FieldExactRational along = zero;
    for (std::size_t axis = 0U; axis < 3U; ++axis) {
      delta[axis] = (*p1)[axis] - (*p0)[axis];
      deltaSquared = deltaSquared + delta[axis] * delta[axis];
      along = along + delta[axis] * direction[axis];
    }
    if (deltaSquared == zero) return std::nullopt;
    // Same direction iff Cauchy-Schwarz holds with equality and d.u > 0.
    if (!(along > zero && along * along == deltaSquared * directionSquared)) {
      close_run(index);
      direction = delta;
      directionSquared = deltaSquared;
      runMeasure = zero;
      along = deltaSquared;
    }
    runMeasure = runMeasure + along * (*rho0 + *rho1) * half;
    runAlong.push_back(along);
    previous = piece.second;
  }
  close_run(span.supportPieces.size());
  return runs;
}

std::optional<EInt> derive_partition_stable_preferred_count_exact(
    const ConformitySpanInput &span, const Eigen::MatrixXd &sourceVertices,
    const Eigen::VectorXd &targetSize) {
  const auto runs =
      derive_partition_stable_metric_runs(span, sourceVertices, targetSize);
  if (!runs) return std::nullopt;
  const EInt scale = exact_power(EInt(2), kPartitionStableMetricFractionalBits);
  EInt scaledTotal(0);
  for (const auto &run : *runs) {
    scaledTotal += scaled_metric_floor(run.squaredMetric, scale);
  }

  EInt nearest = scaledTotal / scale;
  if (EInt(2) * (scaledTotal - nearest * scale) > scale) nearest += EInt(1);
  if (nearest < EInt(1)) nearest = EInt(1);
  return nearest;
}

std::optional<ConformityBreakpointLocation> derive_metric_breakpoint_location(
    ConformitySpanId span, std::size_t pieceCount,
    const std::vector<BaselineConformityMetricRun> &runs, const EInt &count,
    const EInt &ordinal) {
  const EInt zero(0);
  const EInt one(1);
  if (pieceCount == 0U || runs.empty() || count < one || ordinal < zero ||
      ordinal > count) {
    return std::nullopt;
  }
  // The runs must tile the pieces in order, each run's piece starts rising
  // strictly from 0 and staying below 1.
  const auto exactZero = exact_integer(0);
  const auto exactOne = exact_integer(1);
  std::size_t nextPiece = 0U;
  for (const auto &run : runs) {
    const auto &starts = run.pieceStarts;
    if (run.firstPiece != nextPiece || starts.empty() ||
        starts.size() > pieceCount - nextPiece || starts.front() != exactZero ||
        !(starts.back() < exactOne) || !(run.squaredMetric > exactZero) ||
        std::adjacent_find(starts.begin(), starts.end(),
                           [](const auto &a, const auto &b) { return !(a < b); }) !=
            starts.end()) {
      return std::nullopt;
    }
    nextPiece += starts.size();
  }
  if (nextPiece != pieceCount) return std::nullopt;

  const ConformityBreakpointId id{span, ordinal};
  if (ordinal == zero) {
    return ConformityBreakpointLocation{id, 0U, zero, one, true, false};
  }
  if (ordinal == count) {
    return ConformityBreakpointLocation{id, pieceCount - 1U, one, one, false, true};
  }
  if (pieceCount == 1U) {
    return ConformityBreakpointLocation{id, 0U, ordinal, count, false, false};
  }

  // Run r owns the ordinals with C_r <= ordinal * W / count < C_r + W_r, where
  // W_r is the run's weight and W, C_r are the total and prefix weights. Within
  // the run, t = (ordinal * W - count * C_r) / (count * W_r) is linear in length.
  const EInt scale = exact_power(EInt(2), kPartitionStableMetricFractionalBits);
  std::vector<EInt> weights;
  EInt total(0);
  for (const auto &run : runs) {
    weights.push_back(scaled_metric_ceiling(run.squaredMetric, scale));
    total += weights.back();
  }
  const EInt target = ordinal * total;
  EInt prefix(0);
  for (std::size_t r = 0U; r < runs.size(); ++r) {
    if (target < count * (prefix + weights[r])) {
      const auto t = exact_ratio(target - count * prefix, count * weights[r]);
      const auto &starts = runs[r].pieceStarts;
      const auto piece = static_cast<std::size_t>(
          std::upper_bound(starts.begin(), starts.end(), t) - starts.begin() - 1);
      const auto end = piece + 1U < starts.size() ? starts[piece + 1U] : exactOne;
      const auto local = (t - starts[piece]) / (end - starts[piece]);
      return ConformityBreakpointLocation{id, runs[r].firstPiece + piece,
                                          local.exact_numerator(),
                                          local.exact_denominator(), false, false};
    }
    prefix += weights[r];
  }
  return std::nullopt;
}

std::optional<std::vector<ConformityBreakpointLocation>>
derive_metric_breakpoint_locations(
    ConformitySpanId span, std::size_t pieceCount,
    const std::vector<BaselineConformityMetricRun> &runs, const EInt &count) {
  const EInt zero(0);
  // Ordinal 0 checks the span and its runs as every ordinal would.
  auto first =
      derive_metric_breakpoint_location(span, pieceCount, runs, count, zero);
  if (!first) return std::nullopt;
  std::vector<ConformityBreakpointLocation> locations;
  locations.push_back(std::move(*first));
  const EInt scale = exact_power(EInt(2), kPartitionStableMetricFractionalBits);
  std::vector<EInt> weights;
  EInt total(0);
  if (pieceCount > 1U) {
    for (const auto &run : runs) {
      weights.push_back(scaled_metric_ceiling(run.squaredMetric, scale));
      total += weights.back();
    }
  }
  const auto exactOne = exact_integer(1);
  std::size_t r = 0U;
  EInt prefix(0);
  for (EInt ordinal(1); ordinal <= count; ordinal += EInt(1)) {
    const ConformityBreakpointId id{span, ordinal};
    if (ordinal == count) {
      locations.push_back(ConformityBreakpointLocation{
          id, pieceCount - 1U, EInt(1), EInt(1), false, true});
      continue;
    }
    if (pieceCount == 1U) {
      locations.push_back(
          ConformityBreakpointLocation{id, 0U, ordinal, count, false, false});
      continue;
    }
    // The owning run never moves back as the ordinal rises.
    const EInt target = ordinal * total;
    while (r < runs.size() && !(target < count * (prefix + weights[r]))) {
      prefix += weights[r];
      ++r;
    }
    if (r == runs.size()) return std::nullopt;
    const auto t = exact_ratio(target - count * prefix, count * weights[r]);
    const auto &starts = runs[r].pieceStarts;
    const auto piece = static_cast<std::size_t>(
        std::upper_bound(starts.begin(), starts.end(), t) - starts.begin() - 1);
    const auto end = piece + 1U < starts.size() ? starts[piece + 1U] : exactOne;
    const auto local = (t - starts[piece]) / (end - starts[piece]);
    locations.push_back(ConformityBreakpointLocation{
        id, runs[r].firstPiece + piece, local.exact_numerator(),
        local.exact_denominator(), false, false});
  }
  return locations;
}

std::optional<std::vector<BaselineMandatoryChain>>
derive_mandatory_chain_partition(
    const std::vector<GlobalTopologyArc> &arcs,
    const std::vector<GlobalTopologyNodeRotation> &rotations,
    const std::vector<FieldAlignedMandatoryEdge> &mandatoryEdges,
    const std::set<authority::NetworkNodeId> &stopNodes) {
  using authority::NetworkArcId;
  using authority::NetworkNodeId;
  using authority::Orientation;
  std::map<authority::NetworkEdgeId, authority::HardRailId> railOfEdge;
  for (const auto &edge : mandatoryEdges) {
    if (!railOfEdge.emplace(edge.id, edge.rail).second) return std::nullopt;
  }
  std::map<NetworkArcId, const GlobalTopologyArc *> arcById;
  std::map<NetworkArcId, authority::HardRailId> railOfArc;
  for (const auto &arc : arcs) {
    if (!arcById.emplace(arc.id, &arc).second) return std::nullopt;
    if (arc.kind != GlobalTopologyArcKind::Mandatory) continue;
    if (!arc.mandatoryEdge) return std::nullopt;
    const auto rail = railOfEdge.find(*arc.mandatoryEdge);
    if (rail == railOfEdge.end()) return std::nullopt;
    railOfArc.emplace(arc.id, rail->second);
  }

  // The two arcs that continue through each pass-through node.
  std::map<NetworkNodeId, std::array<NetworkArcId, 2>> joins;
  std::set<NetworkNodeId> rotationNodes;
  std::set<GlobalTopologyOrientedArc> incidences;
  for (const auto &rotation : rotations) {
    if (!rotationNodes.insert(rotation.node).second) return std::nullopt;
    for (const auto &incidence : rotation.counterClockwise) {
      const auto found = arcById.find(incidence.arc);
      if (found == arcById.end() || !incidences.insert(incidence).second) {
        return std::nullopt;
      }
      const auto end = incidence.orientation == Orientation::Forward
                           ? found->second->firstNode
                           : found->second->secondNode;
      if (end != rotation.node) return std::nullopt;
    }
    if (stopNodes.count(rotation.node) != 0U ||
        rotation.counterClockwise.size() != 2U) {
      continue;
    }
    const auto first = rotation.counterClockwise[0].arc;
    const auto second = rotation.counterClockwise[1].arc;
    const auto firstRail = railOfArc.find(first);
    const auto secondRail = railOfArc.find(second);
    if (first != second && firstRail != railOfArc.end() &&
        secondRail != railOfArc.end() && firstRail->second == secondRail->second) {
      joins.emplace(rotation.node, std::array<NetworkArcId, 2>{first, second});
    }
  }

  // Every arc end has exactly one rotation incidence, so a join names every
  // arc that ends at its node.
  if (incidences.size() != 2U * arcById.size()) return std::nullopt;

  std::vector<BaselineMandatoryChain> chains;
  std::set<NetworkArcId> placed;
  // Each path is walked from its lower-id end arc; arcs with both ends joined
  // are path interiors or lie on a join cycle.
  for (const auto &[id, arc] : arcById) {
    const bool joinedFirst = joins.count(arc->firstNode) != 0U;
    const bool joinedSecond = joins.count(arc->secondNode) != 0U;
    if (placed.count(id) != 0U || (joinedFirst && joinedSecond)) continue;
    BaselineMandatoryChain chain;
    NetworkArcId current = id;
    NetworkNodeId entry = joinedFirst ? arc->secondNode : arc->firstNode;
    while (true) {
      if (!placed.insert(current).second) return std::nullopt;
      const auto *currentArc = arcById.at(current);
      const bool forward = currentArc->firstNode == entry;
      chain.arcs.push_back(
          {current, forward ? Orientation::Forward : Orientation::Reverse});
      const auto exit = forward ? currentArc->secondNode : currentArc->firstNode;
      const auto join = joins.find(exit);
      if (join == joins.end()) break;
      current = join->second[0] == current ? join->second[1] : join->second[0];
      entry = exit;
    }
    chains.push_back(std::move(chain));
  }
  for (const auto &[id, arc] : arcById) {
    (void)arc;
    if (placed.insert(id).second) {
      chains.push_back(BaselineMandatoryChain{{{id, Orientation::Forward}}});
    }
  }
  std::sort(chains.begin(), chains.end(), [](const auto &lhs, const auto &rhs) {
    return lhs.arcs.front().arc < rhs.arcs.front().arc;
  });
  return chains;
}

std::optional<std::vector<ConformitySupportPiece>>
derive_mandatory_chain_support(const BaselineMandatoryChain &chain,
                               const std::vector<GlobalTopologyArc> &arcs) {
  std::vector<ConformitySupportPiece> support;
  for (const auto &oriented : chain.arcs) {
    const auto arc = std::lower_bound(
        arcs.begin(), arcs.end(), oriented.arc,
        [](const auto &candidate, const authority::NetworkArcId id) {
          return candidate.id < id;
        });
    if (arc == arcs.end() || arc->id != oriented.arc) return std::nullopt;
    const auto path = authority::exact_source_path_for_orientation(
        arc->sourcePath, oriented.orientation);
    support.insert(support.end(), path.begin(), path.end());
  }
  if (!authority::exact_source_path_is_canonical(support)) return std::nullopt;
  return support;
}

std::set<authority::NetworkNodeId> derive_mandatory_chain_stop_nodes(
    const std::vector<FieldAlignedCurveNetworkNode> &nodes,
    const std::vector<FieldAlignedSingularityPort> &ports,
    const std::vector<FieldAlignedMandatoryEdge> &mandatoryEdges,
    const std::vector<AdaptiveFeatureCurve> &curves,
    const std::vector<authority::SourceVertexId> &fieldCornerVertices) {
  std::set<authority::NetworkNodeId> stops;
  for (const auto &port : ports) stops.insert(port.node);
  for (const auto &edge : mandatoryEdges) {
    if (edge.kind != SurfaceCellRailKind::HardFeature) continue;
    stops.insert(edge.firstNode);
    stops.insert(edge.secondNode);
  }
  std::set<std::int64_t> stopVertices;
  for (const auto &curve : curves) {
    stopVertices.insert(curve.corners.begin(), curve.corners.end());
    stopVertices.insert(curve.junctions.begin(), curve.junctions.end());
  }
  for (const auto vertex : fieldCornerVertices) {
    stopVertices.insert(static_cast<std::int64_t>(vertex.index()));
  }
  for (const auto &node : nodes) {
    if (stopVertices.count(
            static_cast<std::int64_t>(node.sourceVertex.index())) != 0U) {
      stops.insert(node.id);
    }
  }
  return stops;
}

std::optional<std::map<authority::NetworkArcId, BaselineConformityArcBinding>>
derive_span_arc_bindings(
    const std::vector<GlobalTopologyArc> &arcs,
    const std::vector<GlobalTopologyNodeRotation> &rotations,
    const std::vector<ConformitySpanInput> &spans,
    const std::vector<std::vector<GlobalTopologyOrientedArc>> &chains) {
  std::map<authority::NetworkArcId, const GlobalTopologyArc *> arcById;
  for (const auto &arc : arcs) {
    if (!arcById.emplace(arc.id, &arc).second) return std::nullopt;
  }
  std::map<authority::NetworkNodeId, std::size_t> incidenceCount;
  for (const auto &rotation : rotations) {
    if (!incidenceCount
             .emplace(rotation.node, rotation.counterClockwise.size())
             .second) {
      return std::nullopt;
    }
  }
  std::map<authority::NetworkArcId, BaselineConformityArcBinding> bindings;
  for (const auto &chain : chains) {
    if (chain.size() < 2U) return std::nullopt;
    const auto span = ConformitySpanId::from_network_arc(chain.front().arc);
    std::optional<authority::NetworkNodeId> exit;
    std::size_t firstSupportPiece = 0U;
    for (std::size_t ordinal = 0U; ordinal < chain.size(); ++ordinal) {
      const auto known = arcById.find(chain[ordinal].arc);
      if (known == arcById.end() ||
          known->second->kind != GlobalTopologyArcKind::Mandatory) {
        return std::nullopt;
      }
      const auto *arc = known->second;
      const bool forward =
          chain[ordinal].orientation == authority::Orientation::Forward;
      const auto entry = forward ? arc->firstNode : arc->secondNode;
      if (exit) {
        const auto count = incidenceCount.find(entry);
        if (entry != *exit || count == incidenceCount.end() ||
            count->second != 2U) {
          return std::nullopt;
        }
      }
      exit = forward ? arc->secondNode : arc->firstNode;
      if (!bindings
               .emplace(arc->id,
                        BaselineConformityArcBinding{span, ordinal,
                                                     chain[ordinal].orientation,
                                                     firstSupportPiece})
               .second) {
        return std::nullopt;
      }
      firstSupportPiece += arc->sourcePath.size();
    }
  }
  std::size_t ledChains = 0U;
  std::set<authority::NetworkArcId> scheduled;
  for (const auto &span : spans) {
    const auto arc = span.id.network_arc();
    if (!scheduled.insert(arc).second) return std::nullopt;
    const auto found = bindings.find(arc);
    if (found != bindings.end()) {
      // A span on a chained arc must lead that chain.
      if (found->second.chainOrdinal != 0U) return std::nullopt;
      ++ledChains;
    } else if (arcById.count(arc) == 0U) {
      return std::nullopt;
    } else {
      bindings.emplace(arc, BaselineConformityArcBinding{span.id});
    }
  }
  if (ledChains != chains.size() || bindings.size() != arcs.size()) {
    return std::nullopt;
  }
  return bindings;
}

std::uint64_t exact_target_metric_digest(const Eigen::VectorXd &targetSize) {
  std::uint64_t hash = kFnvOffset;
  hash_u64(hash, static_cast<std::uint64_t>(targetSize.size()));
  for (Eigen::Index index = 0; index < targetSize.size(); ++index) {
    const auto exact = FieldExactRational::from_double_exact(targetSize(index));
    if (!exact || *exact <= exact_integer(0)) return 0U;
    hash_exact(hash, *exact);
  }
  return hash;
}

constexpr std::size_t kSideBalanceMaxRefinementRounds = 4096U;
constexpr std::size_t kSideBalanceMaxMatchingNodes = 8192U;

namespace {
EInt absolute_deviation(const std::vector<EInt> &counts,
                        const std::vector<EInt> &preferred) {
  EInt total(0);
  for (std::size_t i = 0U; i < counts.size(); ++i) {
    total += (counts[i] - preferred[i]).abs();
  }
  return total;
}

EInt sum_of_squared_changes(const std::vector<EInt> &counts,
                            const std::vector<EInt> &preferred) {
  EInt total(0);
  for (std::size_t i = 0U; i < counts.size(); ++i) {
    const EInt change = counts[i] - preferred[i];
    total += change * change;
  }
  return total;
}

// Solves the side system once: least total deviation, then least sum of squared changes, then
// the lexicographically least counts in ascending span order. No per-span cap. The work limits can
// still stop the solve, which then reports WorkLimit.
SideSolve solve_side_system(const SideBalanceSystem &system) {
  using global_conformity_detail::SolverSpan;
  const std::size_t n = system.preferred.size();
  std::vector<SolverSpan> spans;
  spans.reserve(n + system.evenRows.size());
  for (std::size_t i = 0U; i < n; ++i) {
    SolverSpan span;
    span.semanticIndex = i;
    span.ends = system.ends[i];
    span.preferred = system.preferred[i];
    spans.push_back(std::move(span));
  }
  for (const std::size_t row : system.evenRows) {
    SolverSpan aux;
    aux.semanticIndex = spans.size();
    aux.ends = {{row, -1}, {row, -1}};
    aux.preferred = EInt(0);
    aux.semantic = false;
    spans.push_back(std::move(aux));
  }
  const global_conformity_detail::ExactScheduleLimits limits{
      kSideBalanceMaxRefinementRounds, kSideBalanceMaxMatchingNodes};
  const auto solved = global_conformity_detail::solve_exact_schedule(
      system.rowCount, spans, limits,
      global_conformity_detail::ExactScheduleObjective::DeviationSquaresThenLex);
  SideSolve out;
  if (solved.workLimitReached) {
    out.status = SideSolveStatus::WorkLimit;
    return out;
  }
  if (!solved.success) {
    out.status = solved.infeasibility ? SideSolveStatus::Infeasible
                                      : SideSolveStatus::Failed;
    return out;
  }
  // Verified reduction: every row balances exactly and every span keeps a count
  // of at least one, checked on the returned schedule itself.
  if (solved.counts.size() != spans.size()) {
    out.status = SideSolveStatus::Failed;
    return out;
  }
  std::vector<EInt> balance(system.rowCount, EInt(0));
  for (std::size_t i = 0U; i < spans.size(); ++i) {
    for (const auto &end : spans[i].ends) {
      balance[end.row] += EInt(end.sign) * solved.counts[i];
    }
  }
  if (std::any_of(balance.begin(), balance.end(),
                  [](const EInt &value) { return value != EInt(0); }) ||
      std::any_of(solved.counts.begin(), solved.counts.begin() + static_cast<std::ptrdiff_t>(n),
                  [](const EInt &value) { return value < EInt(1); })) {
    out.status = SideSolveStatus::Failed;
    return out;
  }
  out.status = SideSolveStatus::Solved;
  out.counts.assign(solved.counts.begin(),
                    solved.counts.begin() + static_cast<std::ptrdiff_t>(n));
  out.deviation = absolute_deviation(out.counts, system.preferred);
  out.sumOfSquaredChanges = sum_of_squared_changes(out.counts, system.preferred);
  return out;
}

} // namespace

// The side balance of a violated group: one exact solve with the squared objective (least total
// deviation, then least sum of squared changes, then lexicographically least counts). No per-span
// cap and no bisection: a cap the solver cannot satisfy would otherwise be read as no schedule.
// Groups above kSideBalanceMaxSpans are refused before the solve.
SideSolve solve_side_balance(const SideBalanceSystem &system) {
  if (system.preferred.size() > kSideBalanceMaxSpans) {
    SideSolve out;
    out.status = SideSolveStatus::WorkLimit;
    return out;
  }
  return solve_side_system(system);
}

} // namespace directional::geometry::global_conformity_baseline_detail
