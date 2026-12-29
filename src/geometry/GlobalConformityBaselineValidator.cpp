#include <directional/geometry/GlobalConformityBaseline.h>
#include <directional/geometry/AssembledQuadMeshGeometry.h>

#include "GlobalConformityBaselineSupport.h"
#include "GlobalConformityParityGraph.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <limits>
#include <variant>
#include <map>
#include <numeric>
#include <queue>
#include <optional>
#include <set>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

namespace directional::geometry {
namespace {

// SCRATCH CHAIN VALIDATION (round 17 task 2): CLAUDE_CHAIN_VALIDATE=1 lets chained inputs through the side balance and
// checks their partition against a derivation written here (CLAUDE_CHAIN_RULE=iv selects the option (iv) cut).
bool chain_validation_enabled() {
  const char *value = std::getenv("CLAUDE_CHAIN_VALIDATE");
  return value != nullptr && std::string(value) == "1";
}

bool chain_validation_option_iv() {
  const char *value = std::getenv("CLAUDE_CHAIN_RULE");
  return value != nullptr && std::string(value) == "iv";
}

using global_conformity_baseline_detail::MinimumTJoinWorkEvidence;
using global_conformity_baseline_detail::ParityFixedChoices;
using global_conformity_baseline_detail::ParityGraphProblem;

constexpr std::uint64_t kFnvOffset = 1469598103934665603ULL;
constexpr std::uint64_t kFnvPrime = 1099511628211ULL;

GlobalConformityPlanError validation_error(std::string detail) {
  return {GlobalConformityPlanErrorCode::ExactValidationFailed, std::nullopt,
          std::nullopt, std::move(detail)};
}

// Corner facts agree when they hold the same corners, in the same order, for the
// same regions, as region_boundary_corners returns them.
bool same_region_corners(const std::vector<BaselineRegionCorners> &expected,
                         const std::vector<BaselineRegionCorners> &facts) {
  if (expected.size() != facts.size()) return false;
  for (std::size_t r = 0U; r < expected.size(); ++r) {
    if (expected[r].region != facts[r].region ||
        expected[r].corners.size() != facts[r].corners.size()) {
      return false;
    }
    for (std::size_t c = 0U; c < expected[r].corners.size(); ++c) {
      const BaselineRegionCorner &want = expected[r].corners[c];
      const BaselineRegionCorner &have = facts[r].corners[c];
      if (want.boundaryOrdinal != have.boundaryOrdinal ||
          want.quarterTurns != have.quarterTurns) {
        return false;
      }
    }
  }
  return true;
}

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
template <class Id> void hash_id(std::uint64_t &hash, Id id) {
  hash_u64(hash, static_cast<std::uint64_t>(Id::domain()));
  hash_u64(hash, static_cast<std::uint64_t>(id.index()));
}
void hash_exact(std::uint64_t &hash,
                const authority::FieldExactRational &value) {
  hash_eint(hash, value.exact_numerator());
  hash_eint(hash, value.exact_denominator());
}
void hash_point(std::uint64_t &hash, const ConformitySourcePoint &point) {
  hash_u64(hash, static_cast<std::uint64_t>(point.index()));
  if (const auto *vertex = std::get_if<authority::SourceVertexId>(&point)) {
    hash_id(hash, *vertex);
  } else if (const auto *edge = std::get_if<ConformityEdgePoint>(&point)) {
    hash_id(hash, edge->edge.first());
    hash_id(hash, edge->edge.second());
    hash_exact(hash, edge->parameter);
  } else {
    const auto &face = std::get<ConformityFacePoint>(point);
    for (const auto faceVertex : face.face.vertices()) hash_id(hash, faceVertex);
    for (const auto &coordinate : face.barycentric) hash_exact(hash, coordinate);
  }
}
void hash_support(std::uint64_t &hash,
                  const authority::SourceSupport &support) {
  hash_u64(hash, static_cast<std::uint64_t>(support.index()));
  if (const auto *vertex =
          std::get_if<authority::SourceVertexSupport>(&support)) {
    hash_id(hash, vertex->vertex);
  } else if (const auto *edge =
                 std::get_if<authority::SourceEdgeSupport>(&support)) {
    hash_id(hash, edge->edge.first());
    hash_id(hash, edge->edge.second());
  } else {
    for (const auto faceVertex :
         std::get<authority::SourceFaceInteriorSupport>(support).face.vertices()) {
      hash_id(hash, faceVertex);
    }
  }
}
void hash_span(std::uint64_t &hash, const ConformitySpanInput &span,
               const EInt &preferred) {
  hash_id(hash, span.id.network_arc());
  hash_eint(hash, preferred);
  hash_u64(hash, static_cast<std::uint64_t>(span.supportPieces.size()));
  for (const auto &piece : span.supportPieces) {
    hash_support(hash, piece.carrier);
    hash_point(hash, piece.first);
    hash_point(hash, piece.second);
  }
}
void hash_incidence(std::uint64_t &hash,
                    const BaselineConformityIncidence &incidence) {
  hash_id(hash, incidence.id.region);
  hash_u64(hash, static_cast<std::uint64_t>(
                     incidence.id.canonicalBoundaryOccurrenceOrdinal));
  hash_id(hash, incidence.span.network_arc());
  hash_u64(hash, static_cast<std::uint64_t>(
                     static_cast<int>(incidence.orientation) + 1));
}

void observe_bits(std::size_t &maximum, const EInt &value) {
  maximum = std::max(maximum, value.magnitude_bits());
}

void finalize_exact_widths(BaselineConformityExactWidthReceipt &widths) {
  widths.overallMaximumBits = std::max(
      {widths.preferredCountBits, widths.scheduledCountBits,
       widths.minimumFlipCountBits, widths.lexMinimumCountBits,
       widths.regionBoundaryCountBits, widths.matchingDistanceBits,
       widths.breakpointOrdinalBits, widths.breakpointNumeratorBits,
       widths.breakpointDenominatorBits});
}

bool independently_observe_compact_breakpoint_widths(
    BaselineConformityExactWidthReceipt &widths,
    const std::vector<ConformityScheduleEntry> &schedule,
    const std::vector<std::vector<BaselineConformityMetricRun>> &metricRuns) {
  const EInt zero(0);
  const EInt one(1);
  for (std::size_t index = 0U; index < schedule.size(); ++index) {
    const auto &entry = schedule[index];
    observe_bits(widths.breakpointOrdinalBits, zero);
    observe_bits(widths.breakpointOrdinalBits, entry.count);
    observe_bits(widths.breakpointNumeratorBits, zero);
    observe_bits(widths.breakpointNumeratorBits, one);
    observe_bits(widths.breakpointDenominatorBits, one);
    if (entry.count <= one || entry.supportPieces.empty()) continue;

    for (const EInt &ordinal : {one, entry.count - one}) {
      const auto location =
          global_conformity_baseline_detail::derive_metric_breakpoint_location(
              entry.span, entry.supportPieces.size(), metricRuns[index],
              entry.count, ordinal);
      if (!location) return false;
      observe_bits(widths.breakpointOrdinalBits, ordinal);
      observe_bits(widths.breakpointNumeratorBits, location->localNumerator);
      observe_bits(widths.breakpointDenominatorBits, location->localDenominator);
    }
  }
  return true;
}

std::optional<MinimumTJoinWorkEvidence> independently_derive_t_join_work(
    const ParityGraphProblem &problem, const ParityFixedChoices &fixed) {
  if (problem.vertexCount == 0U || problem.demand.size() != problem.vertexCount) {
    return std::nullopt;
  }
  std::size_t spanCount = 0U;
  for (const auto &edge : problem.edges) {
    if (edge.firstVertex >= problem.vertexCount ||
        edge.secondVertex >= problem.vertexCount) {
      return std::nullopt;
    }
    spanCount = std::max(spanCount, edge.spanIndex + 1U);
  }
  if (fixed.size() != spanCount) return std::nullopt;

  std::vector<bool> remainingDemand = problem.demand;
  std::vector<std::vector<std::size_t>> adjacency(problem.vertexCount);
  for (const auto &edge : problem.edges) {
    const auto choice = fixed[edge.spanIndex];
    if (choice < -1 || choice > 1) return std::nullopt;
    if (choice == 1) {
      if (edge.firstVertex != edge.secondVertex) {
        remainingDemand[edge.firstVertex] = !remainingDemand[edge.firstVertex];
        remainingDemand[edge.secondVertex] = !remainingDemand[edge.secondVertex];
      }
      continue;
    }
    if (choice == 0 || edge.firstVertex == edge.secondVertex) continue;
    adjacency[edge.firstVertex].push_back(edge.secondVertex);
    adjacency[edge.secondVertex].push_back(edge.firstVertex);
  }

  std::vector<std::size_t> terminals;
  for (std::size_t vertex = 0U; vertex < problem.vertexCount; ++vertex) {
    if (remainingDemand[vertex]) terminals.push_back(vertex);
  }
  if ((terminals.size() & 1U) != 0U) return std::nullopt;

  MinimumTJoinWorkEvidence evidence;
  evidence.terminalCount = terminals.size();
  evidence.matchingNodeCount = terminals.size();
  evidence.matchingExecuted = !terminals.empty();
  if (terminals.empty()) return evidence;

  constexpr std::size_t kUnreached = std::numeric_limits<std::size_t>::max();
  for (std::size_t sourceOrdinal = 0U; sourceOrdinal < terminals.size();
       ++sourceOrdinal) {
    std::vector<std::size_t> distance(problem.vertexCount, kUnreached);
    std::queue<std::size_t> queue;
    distance[terminals[sourceOrdinal]] = 0U;
    queue.push(terminals[sourceOrdinal]);
    while (!queue.empty()) {
      const auto current = queue.front();
      queue.pop();
      for (const auto next : adjacency[current]) {
        if (distance[next] != kUnreached) continue;
        distance[next] = distance[current] + 1U;
        queue.push(next);
      }
    }
    for (std::size_t targetOrdinal = sourceOrdinal + 1U;
         targetOrdinal < terminals.size(); ++targetOrdinal) {
      const auto d = distance[terminals[targetOrdinal]];
      if (d == kUnreached) continue;
      if (d >= problem.vertexCount) return std::nullopt;
      ++evidence.matchingEdgeCount;
      const EInt exactDistance =
          global_conformity_baseline_detail::exact_from_size(d);
      evidence.maximumMatchingDistanceBitWidth =
          std::max(evidence.maximumMatchingDistanceBitWidth,
                   exactDistance.magnitude_bits());
    }
  }
  return evidence;
}

bool same_work_evidence(const MinimumTJoinWorkEvidence &first,
                        const MinimumTJoinWorkEvidence &second) {
  return first.terminalCount == second.terminalCount &&
         first.matchingNodeCount == second.matchingNodeCount &&
         first.matchingEdgeCount == second.matchingEdgeCount &&
         first.matchingExecuted == second.matchingExecuted &&
         first.maximumMatchingDistanceBitWidth ==
             second.maximumMatchingDistanceBitWidth;
}

std::size_t maximum_matching_edge_count(std::size_t terminalCount) {
  if (terminalCount < 2U) return 0U;
  return terminalCount % 2U == 0U
             ? (terminalCount / 2U) * (terminalCount - 1U)
             : terminalCount * ((terminalCount - 1U) / 2U);
}

bool receipt_matches(
    const BaselineConformityTJoinWorkReceipt &receipt,
    BaselineConformityWorkPhase phase, BaselineConformityTJoinPurpose purpose,
    std::optional<ConformitySpanId> span, std::size_t fixedPrefixLength,
    const MinimumTJoinWorkEvidence &evidence) {
  return receipt.phase == phase && receipt.purpose == purpose &&
         receipt.span == span &&
         receipt.fixedPrefixLength == fixedPrefixLength &&
         receipt.terminalCount == evidence.terminalCount &&
         receipt.matchingNodeCount == evidence.matchingNodeCount &&
         receipt.matchingEdgeCount == evidence.matchingEdgeCount &&
         receipt.matchingExecuted == evidence.matchingExecuted &&
         receipt.maximumMatchingDistanceBitWidth ==
             evidence.maximumMatchingDistanceBitWidth &&
         receipt.matchingEdgeCount <=
             maximum_matching_edge_count(receipt.terminalCount);
}

void hash_work_receipt(std::uint64_t &hash,
                       const BaselineConformityWorkReceipt &work) {
  hash_u64(hash, work.spanCount);
  hash_u64(hash, work.parityVertexCount);
  hash_u64(hash, work.parityEdgeCount);
  hash_u64(hash, work.producerTJoinInvocationCount);
  hash_u64(hash, work.validatorTJoinInvocationCount);
  hash_u64(hash, work.aggregateTJoinInvocationCount);
  hash_u64(hash, static_cast<std::uint64_t>(work.tJoinInvocations.size()));
  for (const auto &receipt : work.tJoinInvocations) {
    hash_u64(hash, static_cast<std::uint64_t>(receipt.phase));
    hash_u64(hash, static_cast<std::uint64_t>(receipt.purpose));
    hash_u64(hash, receipt.span.has_value());
    if (receipt.span) hash_id(hash, receipt.span->network_arc());
    hash_u64(hash, receipt.fixedPrefixLength);
    hash_u64(hash, receipt.terminalCount);
    hash_u64(hash, receipt.matchingNodeCount);
    hash_u64(hash, receipt.matchingEdgeCount);
    hash_u64(hash, receipt.matchingExecuted);
    hash_u64(hash, receipt.maximumMatchingDistanceBitWidth);
  }
  hash_u64(hash, work.retryResetCount);
  hash_u64(hash, work.producerInitialOptimumPending);
  hash_u64(hash, work.producerRemainingCanonicalSpanDecisions);
  hash_u64(hash, work.validatorInitialOptimumPending);
  hash_u64(hash, work.validatorRemainingCanonicalSpanDecisions);
}

void hash_exact_widths(std::uint64_t &hash,
                       const BaselineConformityExactWidthReceipt &widths) {
  hash_u64(hash, widths.preferredCountBits);
  hash_u64(hash, widths.scheduledCountBits);
  hash_u64(hash, widths.minimumFlipCountBits);
  hash_u64(hash, widths.lexMinimumCountBits);
  hash_u64(hash, widths.regionBoundaryCountBits);
  hash_u64(hash, widths.matchingDistanceBits);
  hash_u64(hash, widths.breakpointOrdinalBits);
  hash_u64(hash, widths.breakpointNumeratorBits);
  hash_u64(hash, widths.breakpointDenominatorBits);
  hash_u64(hash, widths.overallMaximumBits);
}

struct DisjointSet {
  explicit DisjointSet(std::size_t count) : parent(count) {
    std::iota(parent.begin(), parent.end(), std::size_t{0});
  }
  std::size_t find(std::size_t value) {
    if (parent[value] != value) parent[value] = find(parent[value]);
    return parent[value];
  }
  void unite(std::size_t first, std::size_t second) {
    first = find(first);
    second = find(second);
    if (first == second) return;
    if (first > second) std::swap(first, second);
    parent[second] = first;
  }
  std::vector<std::size_t> parent;
};

struct IndependentProblem {
  std::vector<ConformitySpanInput> spans;
  std::vector<EInt> preferred;
  std::vector<std::vector<BaselineConformityMetricRun>> metricRuns;
  std::vector<BaselineConformityIncidence> incidences;
  std::vector<authority::NetworkRegionId> regions;
  std::vector<std::vector<std::size_t>> spanEnds;
  std::vector<bool> residual;
  std::vector<BaselineConformityComponentReceipt> components;
  ParityGraphProblem graph;
  std::uint64_t metricDigest = 0U;
  std::uint64_t normalizedDigest = 0U;
  std::vector<BaselineRegionCorners> regionCorners;
};

std::optional<IndependentProblem> rebuild_problem(
    const GlobalTopologyPlan &topology,
    const GlobalConformityBaselineInput &input) {
  if (input.sourceVertices.cols() != 3 || input.sourceVertices.rows() <= 0 ||
      input.targetSize.size() != input.sourceVertices.rows()) {
    return std::nullopt;
  }
  IndependentProblem out;
  out.metricDigest =
      global_conformity_baseline_detail::exact_target_metric_digest(input.targetSize);
  if (out.metricDigest == 0U) return std::nullopt;

  out.spans = input.spans;
  out.regionCorners = input.regionCorners;
  std::sort(out.spans.begin(), out.spans.end(),
            [](const auto &first, const auto &second) {
              return first.id < second.id;
            });
  std::size_t chainedArcs = 0U;
  for (const auto &chain : input.chains) {
    if (!chain.empty()) chainedArcs += chain.size() - 1U;
  }
  if (out.spans.size() + chainedArcs != topology.arcs().size()) {
    return std::nullopt;
  }

  std::map<ConformitySpanId, std::size_t> spanIndex;
  for (std::size_t span = 0U; span < out.spans.size(); ++span) {
    if ((span != 0U && out.spans[span - 1U].id == out.spans[span].id) ||
        topology.find_arc(out.spans[span].id.network_arc()) == nullptr) {
      return std::nullopt;
    }
    const auto preferred =
        global_conformity_baseline_detail::derive_preferred_count_exact(
            out.spans[span], input.sourceVertices, input.targetSize);
    auto runs =
        global_conformity_baseline_detail::derive_partition_stable_metric_runs(
            out.spans[span], input.sourceVertices, input.targetSize);
    if (!preferred || !runs) return std::nullopt;
    out.preferred.push_back(*preferred);
    out.metricRuns.push_back(std::move(*runs));
    spanIndex.emplace(out.spans[span].id, span);
  }

  const auto arcBindings =
      global_conformity_baseline_detail::derive_span_arc_bindings(
          topology.arcs(), topology.rotation_system(), out.spans, input.chains);
  if (!arcBindings) return std::nullopt;

  std::vector<const GlobalTopologyRegion *> regions;
  for (const auto &region : topology.regions()) regions.push_back(&region);
  std::sort(regions.begin(), regions.end(), [](const auto *first, const auto *second) {
    return first->id < second->id;
  });
  if (regions.empty()) return std::nullopt;
  std::map<authority::NetworkRegionId, std::size_t> regionIndex;
  for (std::size_t region = 0U; region < regions.size(); ++region) {
    out.regions.push_back(regions[region]->id);
    regionIndex.emplace(regions[region]->id, region);
  }

  out.spanEnds.resize(out.spans.size());
  for (const auto *region : regions) {
    for (std::size_t ordinal = 0U; ordinal < region->boundary.size(); ++ordinal) {
      const auto &boundary = region->boundary[ordinal];
      const auto bound = arcBindings->find(boundary.arc);
      if (bound == arcBindings->end()) return std::nullopt;
      // D5 (RA-219): a chain's side is read once, at its identifying arc.
      if (bound->second.chainOrdinal != 0U) continue;
      out.incidences.push_back(
          {{region->id, ordinal}, bound->second.span,
           boundary.orientation == bound->second.orientation
               ? authority::Orientation::Forward
               : authority::Orientation::Reverse});
      out.spanEnds[spanIndex.at(bound->second.span)].push_back(
          regionIndex.at(region->id));
    }
  }
  for (const auto &ends : out.spanEnds) {
    if (ends.empty() || ends.size() > 2U) return std::nullopt;
  }

  out.residual.assign(out.regions.size(), false);
  for (const auto &incidence : out.incidences) {
    const auto span = spanIndex.at(incidence.span);
    if (out.preferred[span] % EInt(2) != EInt(0)) {
      const auto region = regionIndex.at(incidence.id.region);
      out.residual[region] = !out.residual[region];
    }
  }

  DisjointSet dsu(out.regions.size());
  for (const auto &ends : out.spanEnds) {
    if (ends.size() == 2U && ends[0] != ends[1]) dsu.unite(ends[0], ends[1]);
  }
  std::map<std::size_t, std::vector<std::size_t>> grouped;
  for (std::size_t region = 0U; region < out.regions.size(); ++region) {
    grouped[dsu.find(region)].push_back(region);
  }
  std::vector<std::vector<std::size_t>> groups;
  for (auto &[root, members] : grouped) {
    (void)root;
    std::sort(members.begin(), members.end());
    groups.push_back(std::move(members));
  }
  std::sort(groups.begin(), groups.end(), [](const auto &first, const auto &second) {
    return first.front() < second.front();
  });

  std::vector<std::size_t> componentOf(out.regions.size(), 0U);
  for (std::size_t component = 0U; component < groups.size(); ++component) {
    BaselineConformityComponentReceipt receipt;
    receipt.componentOrdinal = component;
    for (const auto region : groups[component]) {
      componentOf[region] = component;
      receipt.regions.push_back(out.regions[region]);
    }
    out.components.push_back(std::move(receipt));
  }
  for (std::size_t span = 0U; span < out.spanEnds.size(); ++span) {
    if (out.spanEnds[span].size() == 1U) {
      auto &component = out.components[componentOf[out.spanEnds[span][0]]];
      component.hasExterior = true;
      component.terminalSpans.push_back(out.spans[span].id);
    }
  }

  std::vector<std::optional<std::size_t>> exterior(groups.size());
  std::size_t vertexCount = out.regions.size();
  for (std::size_t component = 0U; component < groups.size(); ++component) {
    if (!out.components[component].hasExterior) continue;
    exterior[component] = vertexCount++;
    bool demand = false;
    for (const auto region : groups[component]) demand = demand != out.residual[region];
    out.components[component].exteriorDemandOdd = demand;
  }

  out.graph.vertexCount = vertexCount;
  out.graph.demand.assign(vertexCount, false);
  for (std::size_t region = 0U; region < out.regions.size(); ++region) {
    out.graph.demand[region] = out.residual[region];
  }
  for (std::size_t component = 0U; component < groups.size(); ++component) {
    if (exterior[component]) {
      out.graph.demand[*exterior[component]] =
          out.components[component].exteriorDemandOdd;
    }
  }
  for (std::size_t span = 0U; span < out.spanEnds.size(); ++span) {
    const auto &ends = out.spanEnds[span];
    if (ends.size() == 2U) {
      out.graph.edges.push_back({span, ends[0], ends[1]});
    } else {
      const auto component = componentOf[ends[0]];
      if (!exterior[component]) return std::nullopt;
      out.graph.edges.push_back({span, ends[0], *exterior[component]});
    }
  }

  std::uint64_t hash = kFnvOffset;
  hash_string(hash, "GlobalConformityBaselineProblem-v1");
  hash_u64(hash, topology.source_digest());
  hash_u64(hash, topology.network_digest());
  hash_u64(hash, topology.cut_graph_digest());
  hash_u64(hash, topology.semantic_digest());
  hash_u64(hash, out.metricDigest);
  hash_u64(hash, static_cast<std::uint64_t>(out.spans.size()));
  for (std::size_t span = 0U; span < out.spans.size(); ++span) {
    hash_span(hash, out.spans[span], out.preferred[span]);
  }
  hash_u64(hash, static_cast<std::uint64_t>(out.incidences.size()));
  for (const auto &incidence : out.incidences) hash_incidence(hash, incidence);
  for (const auto &[arc, binding] : *arcBindings) {
    if (binding.chainOrdinal == 0U) continue;
    hash_id(hash, arc);
    hash_id(hash, binding.span.network_arc());
    hash_u64(hash, static_cast<std::uint64_t>(binding.chainOrdinal));
    hash_u64(hash, static_cast<std::uint64_t>(
                       static_cast<int>(binding.orientation) + 1));
  }
  out.normalizedDigest = hash;
  return out;
}

std::uint64_t independent_semantic_digest(
    const GlobalTopologyPlan &topology,
    const GlobalConformityBaselineValidationCandidate &candidate) {
  const auto &certificate = candidate.certificate;
  std::uint64_t hash = kFnvOffset;
  hash_string(hash, "GlobalConformityBaselinePlan-v1");
  hash_u64(hash, topology.source_digest());
  hash_u64(hash, topology.network_digest());
  hash_u64(hash, topology.cut_graph_digest());
  hash_u64(hash, topology.semantic_digest());
  hash_u64(hash, certificate.targetMetricDigest);
  hash_u64(hash, certificate.normalizedProblemDigest);
  hash_u64(hash, static_cast<std::uint64_t>(candidate.schedule.size()));
  for (const auto &entry : candidate.schedule) {
    hash_id(hash, entry.span.network_arc());
    hash_eint(hash, entry.preferredCount);
    hash_eint(hash, entry.count);
    hash_u64(hash, static_cast<std::uint64_t>(entry.supportPieces.size()));
    for (const auto &piece : entry.supportPieces) {
      hash_support(hash, piece.carrier);
      hash_point(hash, piece.first);
      hash_point(hash, piece.second);
    }
  }
  hash_u64(hash, static_cast<std::uint64_t>(candidate.incidences.size()));
  for (const auto &incidence : candidate.incidences) hash_incidence(hash, incidence);
  hash_eint(hash, certificate.minimumFlipCount);
  hash_u64(hash, static_cast<std::uint64_t>(certificate.spanParity.size()));
  for (const auto &receipt : certificate.spanParity) {
    hash_id(hash, receipt.span.network_arc());
    hash_u64(hash, receipt.preferredOdd);
    hash_u64(hash, receipt.selectedFlip);
  }
  hash_u64(hash, static_cast<std::uint64_t>(certificate.regions.size()));
  for (const auto &receipt : certificate.regions) {
    hash_id(hash, receipt.region);
    hash_u64(hash, receipt.preferredResidualOdd);
    hash_eint(hash, receipt.finalBoundaryCount);
    hash_u64(hash, receipt.finalParityEven);
  }
  hash_u64(hash, static_cast<std::uint64_t>(certificate.components.size()));
  for (const auto &component : certificate.components) {
    hash_u64(hash, component.componentOrdinal);
    hash_u64(hash, static_cast<std::uint64_t>(component.regions.size()));
    for (const auto region : component.regions) hash_id(hash, region);
    hash_u64(hash, static_cast<std::uint64_t>(component.terminalSpans.size()));
    for (const auto span : component.terminalSpans) hash_id(hash, span.network_arc());
    hash_u64(hash, component.hasExterior);
    hash_u64(hash, component.exteriorDemandOdd);
  }
  hash_u64(hash, static_cast<std::uint64_t>(certificate.demandedVertices.size()));
  for (const auto &demand : certificate.demandedVertices) {
    hash_u64(hash, demand.region.has_value());
    if (demand.region) hash_id(hash, *demand.region);
    hash_u64(hash, demand.exteriorComponentOrdinal.has_value());
    if (demand.exteriorComponentOrdinal) {
      hash_u64(hash, *demand.exteriorComponentOrdinal);
    }
  }
  hash_u64(hash, static_cast<std::uint64_t>(certificate.selectedFlips.size()));
  for (const auto span : certificate.selectedFlips) hash_id(hash, span.network_arc());
  hash_u64(hash, static_cast<std::uint64_t>(certificate.lexReceipts.size()));
  for (const auto &receipt : certificate.lexReceipts) {
    hash_id(hash, receipt.span.network_arc());
    hash_u64(hash, receipt.smallerCountRequiresFlip);
    hash_u64(hash, receipt.trialFeasible);
    hash_u64(hash, receipt.trialMinimumFlipCount.has_value());
    if (receipt.trialMinimumFlipCount) hash_eint(hash, *receipt.trialMinimumFlipCount);
    hash_u64(hash, receipt.selectedFlip);
    hash_eint(hash, receipt.selectedMinimumFlipCount);
  }
  hash_eint(hash, certificate.objective.primaryDeviation);
  hash_u64(hash, static_cast<std::uint64_t>(
                     certificate.objective.canonicalCounts.size()));
  for (const auto &count : certificate.objective.canonicalCounts) hash_eint(hash, count);
  hash_work_receipt(hash, certificate.work);
  hash_exact_widths(hash, certificate.exactWidths);
  // Hashed only when present, so a plan without side repairs keeps its digest.
  if (!certificate.sideRepairs.empty()) {
    hash_string(hash, "side-repairs");
    hash_u64(hash, static_cast<std::uint64_t>(certificate.sideRepairs.size()));
    for (const auto &repair : certificate.sideRepairs) {
      hash_id(hash, repair.region);
      hash_u64(hash, static_cast<std::uint64_t>(repair.pairs.size()));
      for (const auto &pair : repair.pairs) {
        hash_id(hash, pair.first.network_arc());
        hash_id(hash, pair.second.network_arc());
        hash_eint(hash, pair.firstPreferred);
        hash_eint(hash, pair.secondPreferred);
        hash_eint(hash, pair.count);
      }
    }
  }
  // Hashed only when present, so a plan without uncovered strips keeps its digest.
  if (!certificate.uncoveredSideStrips.empty()) {
    hash_string(hash, "uncovered-side-strips");
    hash_u64(hash, static_cast<std::uint64_t>(certificate.uncoveredSideStrips.size()));
    for (const auto &region : certificate.uncoveredSideStrips) hash_id(hash, region);
  }
  // Hashed only when present, so a plan without side balances keeps its digest.
  if (!certificate.sideBalances.empty()) {
    hash_string(hash, "side-balances");
    hash_u64(hash, static_cast<std::uint64_t>(certificate.sideBalances.size()));
    for (const auto &balance : certificate.sideBalances) {
      hash_u64(hash, static_cast<std::uint64_t>(balance.regions.size()));
      for (const auto &region : balance.regions) hash_id(hash, region);
      hash_u64(hash, static_cast<std::uint64_t>(balance.fourSidedRegions.size()));
      for (const auto &region : balance.fourSidedRegions) hash_id(hash, region);
      hash_u64(hash, static_cast<std::uint64_t>(balance.spans.size()));
      for (const auto &span : balance.spans) hash_id(hash, span.network_arc());
      hash_u64(hash, static_cast<std::uint64_t>(balance.outcome));
      hash_eint(hash, balance.deviationBefore);
      hash_eint(hash, balance.deviationAfter);
      hash_eint(hash, balance.sumOfSquaredChanges);
    }
  }
  return hash;
}

// Re-derives the periodic strips from the rebuilt incidences. A strip's walk has
// four runs: rim, seam, rim, and the seam reversed. Seam spans have both
// occurrences in the region; the rims' column k pairs with column n-1-k.
struct IndependentStrip {
  std::size_t region = 0U;
  std::vector<std::pair<std::size_t, std::size_t>> pairs;
  bool rimsIsolated = false;
  // The four runs in walk order (rim, seam, rim, seam), read by this code only.
  std::array<std::vector<std::size_t>, 4> sides;
};

std::vector<IndependentStrip> independent_periodic_strips(
    const IndependentProblem &problem) {
  std::map<ConformitySpanId, std::size_t> spanOf;
  for (std::size_t span = 0U; span < problem.spans.size(); ++span) {
    spanOf.emplace(problem.spans[span].id, span);
  }
  struct WalkStep {
    std::size_t span;
    authority::Orientation orientation;
    bool seam;
  };
  std::map<authority::NetworkRegionId, std::size_t> regionOf;
  for (std::size_t region = 0U; region < problem.regions.size(); ++region) {
    regionOf.emplace(problem.regions[region], region);
  }
  std::vector<std::vector<WalkStep>> walks(problem.regions.size());
  for (const auto &incidence : problem.incidences) {
    const std::size_t region = regionOf.at(incidence.id.region);
    const std::size_t span = spanOf.at(incidence.span);
    const auto &ends = problem.spanEnds[span];
    walks[region].push_back({span, incidence.orientation,
                             ends.size() == 2U && ends[0] == region && ends[1] == region});
  }
  std::vector<IndependentStrip> strips;
  for (std::size_t region = 0U; region < walks.size(); ++region) {
    const auto &walk = walks[region];
    const std::size_t count = walk.size();
    std::vector<std::size_t> boundaries;
    for (std::size_t step = 0U; step < count; ++step) {
      if (walk[step].seam != walk[(step + count - 1U) % count].seam) {
        boundaries.push_back(step);
      }
    }
    if (boundaries.size() != 4U) continue;
    // Read the strip from its first rim run: runs alternate, so rim, seam, rim, seam.
    if (walk[boundaries[0]].seam) {
      std::rotate(boundaries.begin(), boundaries.begin() + 1, boundaries.end());
    }
    if (walk[boundaries[0]].seam) continue;
    const auto runLength = [&](const std::size_t run) {
      return (boundaries[(run + 1U) % 4U] + count - boundaries[run]) % count;
    };
    const auto at = [&](const std::size_t run, const std::size_t index) {
      return walk[(boundaries[run] + index) % count];
    };
    const std::size_t rimLength = runLength(0U);
    const std::size_t seamLength = runLength(1U);
    if (runLength(2U) != rimLength || runLength(3U) != seamLength) continue;
    bool reversed = true;
    for (std::size_t index = 0U; index < seamLength; ++index) {
      const WalkStep out = at(1U, seamLength - 1U - index);
      const WalkStep back = at(3U, index);
      reversed = reversed && out.span == back.span &&
                 out.orientation != back.orientation;
    }
    if (!reversed) continue;

    IndependentStrip strip;
    strip.region = region;
    strip.rimsIsolated = true;
    for (std::size_t run = 0U; run < 4U; ++run) {
      for (std::size_t index = 0U; index < runLength(run); ++index) {
        strip.sides[run].push_back(at(run, index).span);
      }
    }
    for (std::size_t index = 0U; index < rimLength; ++index) {
      const std::size_t column = at(0U, index).span;
      const std::size_t mate = at(2U, rimLength - 1U - index).span;
      strip.pairs.emplace_back(column, mate);
      strip.rimsIsolated = strip.rimsIsolated &&
                           problem.spanEnds[column].size() == 1U &&
                           problem.spanEnds[mate].size() == 1U;
    }
    strips.push_back(std::move(strip));
  }
  return strips;
}

// Independent re-derivation of the side balance. The sides, groups and rows are
// read from the rebuilt walks by this code only. The solve is shared with the
// producer and is a labelled comparison: it re-derives the schedule the producer
// must have chosen for the rows derived here.
struct IndependentSideBalance {
  std::vector<BaselineConformitySideBalanceReceipt> receipts;
  EInt deviationDelta = EInt(0);
};

// Scratch R2 (approved in scratch): corner sides on the validator's own path. Exactly four corners whose turnings
// sum to four quarter turns; each side runs from one corner up to the next in walk order.
std::optional<std::array<std::vector<std::size_t>, 4>> validator_corner_sides(
    const std::vector<std::size_t> &walk, const std::vector<std::size_t> &walkOrdinals,
    const BaselineRegionCorners *facts) {
  const std::size_t length = walk.size();
  if (facts == nullptr || facts->corners.size() != 4U) return std::nullopt;
  std::vector<std::pair<std::size_t, int>> corners;
  int turning = 0;
  for (const BaselineRegionCorner &corner : facts->corners) {
    // SCRATCH (round 17): first walk ordinal at or after the corner, cyclic (see producer).
    if (walkOrdinals.empty()) return std::nullopt;
    auto found = std::lower_bound(walkOrdinals.begin(), walkOrdinals.end(), corner.boundaryOrdinal);
    if (found == walkOrdinals.end()) found = walkOrdinals.begin();
    corners.emplace_back(static_cast<std::size_t>(found - walkOrdinals.begin()), corner.quarterTurns);
    turning += 2 - corner.quarterTurns;
  }
  if (turning != 4) return std::nullopt;
  std::sort(corners.begin(), corners.end());
  std::array<std::vector<std::size_t>, 4> sides;
  for (std::size_t side = 0U; side < 4U; ++side) {
    const std::size_t next = corners[(side + 1U) % 4U].first;
    if (corners[side].first == next) return std::nullopt;
    for (std::size_t step = corners[side].first; step != next; step = (step + 1U) % length) {
      sides[side].push_back(walk[step]);
    }
  }
  return sides;
}

// Scratch R2 switch, read on the validator's own path (same variable as the producer).
bool validator_bounded_r2_enabled() {
  const char *value = std::getenv("CLAUDE_BOUNDED_R2");
  return value != nullptr && std::string(value) == "1";
}

// The sides of one region, derived independently of the producer. A region whose
// arcs carry one use count takes its sides from its corners: exactly four corners
// whose turnings sum to four quarter turns, each side running from one corner up
// to the next in walk order. Otherwise the sides are the four maximal runs of
// equal use, when the opposite runs carry equal use.
std::optional<std::array<std::vector<std::size_t>, 4>> independent_side_runs(
    const std::vector<std::size_t> &walk, const std::vector<std::size_t> &use,
    const std::vector<std::size_t> &walkOrdinals,
    const BaselineRegionCorners *facts) {
  const std::size_t length = walk.size();
  std::size_t first = length;
  for (std::size_t k = 0U; k < length; ++k) {
    const std::size_t previous = (k + length - 1U) % length;
    if (use[walk[k]] != use[walk[previous]]) {
      first = k;
      break;
    }
  }
  if (first == length) {
    if (facts == nullptr || facts->corners.size() != 4U) return std::nullopt;
    std::vector<std::pair<std::size_t, int>> corners;
    int turning = 0;
    for (const BaselineRegionCorner &corner : facts->corners) {
      // SCRATCH (round 17): first walk ordinal at or after the corner, cyclic (see producer).
      if (walkOrdinals.empty()) return std::nullopt;
      auto found = std::lower_bound(walkOrdinals.begin(), walkOrdinals.end(), corner.boundaryOrdinal);
      if (found == walkOrdinals.end()) found = walkOrdinals.begin();
      corners.emplace_back(static_cast<std::size_t>(found - walkOrdinals.begin()),
                           corner.quarterTurns);
      turning += 2 - corner.quarterTurns;
    }
    if (turning != 4) return std::nullopt;
    std::sort(corners.begin(), corners.end());
    std::array<std::vector<std::size_t>, 4> sides;
    for (std::size_t side = 0U; side < 4U; ++side) {
      const std::size_t next = corners[(side + 1U) % 4U].first;
      if (corners[side].first == next) return std::nullopt;
      for (std::size_t step = corners[side].first; step != next;
           step = (step + 1U) % length) {
        sides[side].push_back(walk[step]);
      }
    }
    return sides;
  }
  std::vector<std::vector<std::size_t>> runs(1);
  std::size_t currentUse = use[walk[first]];
  for (std::size_t step = 0U; step < length; ++step) {
    const std::size_t span = walk[(first + step) % length];
    if (use[span] != currentUse) {
      runs.emplace_back();
      currentUse = use[span];
    }
    runs.back().push_back(span);
  }
  if (runs.size() != 4U || use[runs[0][0]] != use[runs[2][0]] || use[runs[1][0]] != use[runs[3][0]]) {
    // Scratch R2: a region whose trace sides share one use count has no four use runs.
    if (validator_bounded_r2_enabled()) return validator_corner_sides(walk, walkOrdinals, facts);
    return std::nullopt;
  }
  return std::array<std::vector<std::size_t>, 4>{runs[0], runs[1], runs[2], runs[3]};
}

IndependentSideBalance independent_side_balance(
    const IndependentProblem &problem,
    const std::vector<IndependentStrip> &strips, bool chained,
    std::vector<EInt> &counts) {
  using Outcome = BaselineConformitySideBalanceOutcome;
  using global_conformity_baseline_detail::SideBalanceSystem;
  using global_conformity_baseline_detail::SideSolve;
  using global_conformity_baseline_detail::SideSolveStatus;
  IndependentSideBalance out;
  const std::size_t regionCount = problem.regions.size();
  const std::size_t spanCount = problem.spans.size();
  std::map<authority::NetworkRegionId, std::size_t> regionOf;
  for (std::size_t region = 0U; region < regionCount; ++region) {
    regionOf.emplace(problem.regions[region], region);
  }
  std::map<ConformitySpanId, std::size_t> spanOf;
  for (std::size_t span = 0U; span < spanCount; ++span) {
    spanOf.emplace(problem.spans[span].id, span);
  }
  std::vector<std::vector<std::size_t>> walks(regionCount);
  std::vector<std::vector<std::size_t>> walkOrdinals(regionCount);
  for (const auto &incidence : problem.incidences) {
    const std::size_t region = regionOf.at(incidence.id.region);
    walks[region].push_back(spanOf.at(incidence.span));
    walkOrdinals[region].push_back(incidence.id.canonicalBoundaryOccurrenceOrdinal);
  }
  std::map<authority::NetworkRegionId, const BaselineRegionCorners *> cornersOf;
  for (const auto &facts : problem.regionCorners) cornersOf.emplace(facts.region, &facts);
  std::vector<std::size_t> use(spanCount, 0U);
  for (std::size_t span = 0U; span < spanCount; ++span) {
    use[span] = problem.spanEnds[span].size();
  }
  std::vector<std::optional<std::array<std::vector<std::size_t>, 4>>> sides(regionCount);
  for (std::size_t region = 0U; region < regionCount; ++region) {
    const auto facts = cornersOf.find(problem.regions[region]);
    sides[region] = independent_side_runs(
        walks[region], use, walkOrdinals[region],
        facts == cornersOf.end() ? nullptr : facts->second);
  }
  // A shared-rim strip with no sides from its uses or corners takes its strip runs,
  // as the producer does. Read here from the strips this code derived.
  for (const auto &strip : strips) {
    if (!strip.rimsIsolated && !sides[strip.region]) sides[strip.region] = strip.sides;
  }

  std::vector<std::size_t> owner(regionCount);
  std::iota(owner.begin(), owner.end(), std::size_t{0});
  const auto find_owner = [&](std::size_t region) {
    while (owner[region] != region) region = owner[region];
    return region;
  };
  std::vector<std::optional<std::size_t>> firstUser(spanCount);
  for (std::size_t region = 0U; region < regionCount; ++region) {
    for (const std::size_t span : walks[region]) {
      if (!firstUser[span]) {
        firstUser[span] = region;
      } else {
        const std::size_t a = find_owner(region);
        const std::size_t b = find_owner(*firstUser[span]);
        if (a != b) owner[std::max(a, b)] = std::min(a, b);
      }
    }
  }
  // The owner of a group is its smallest region, so groups come in region order.
  std::map<std::size_t, std::vector<std::size_t>> groupsByOwner;
  for (std::size_t region = 0U; region < regionCount; ++region) {
    groupsByOwner[find_owner(region)].push_back(region);
  }

  std::set<std::size_t> stripRegions;
  for (const auto &strip : strips) {
    if (strip.rimsIsolated || !sides[strip.region]) stripRegions.insert(strip.region);
  }
  const auto side_total = [&](std::size_t region, std::size_t side) {
    EInt total(0);
    for (const std::size_t span : (*sides[region])[side]) total += counts[span];
    return total;
  };
  for (const auto &group : groupsByOwner) {
    const std::vector<std::size_t> &regions = group.second;
    const bool violated = std::any_of(regions.begin(), regions.end(), [&](std::size_t region) {
      return sides[region] &&
             (side_total(region, 0) != side_total(region, 2) ||
              side_total(region, 1) != side_total(region, 3));
    });
    if (!violated) continue;

    std::set<std::size_t> spanSet;
    for (const std::size_t region : regions) {
      spanSet.insert(walks[region].begin(), walks[region].end());
    }
    std::vector<std::size_t> spans(spanSet.begin(), spanSet.end());
    std::sort(spans.begin(), spans.end(), [&](std::size_t a, std::size_t b) {
      return problem.spans[a].id.network_arc().index() <
             problem.spans[b].id.network_arc().index();
    });

    BaselineConformitySideBalanceReceipt receipt;
    for (const std::size_t region : regions) {
      receipt.regions.push_back(problem.regions[region]);
      if (sides[region]) receipt.fourSidedRegions.push_back(problem.regions[region]);
    }
    for (const std::size_t span : spans) receipt.spans.push_back(problem.spans[span].id);
    EInt before(0);
    for (const std::size_t span : spans) before += (counts[span] - problem.preferred[span]).abs();
    receipt.deviationBefore = before;
    receipt.deviationAfter = before;
    receipt.sumOfSquaredChanges = EInt(0);

    bool stripOwned = false;
    for (const std::size_t region : regions) stripOwned = stripOwned || stripRegions.count(region) != 0U;
    if (chained && !chain_validation_enabled()) {
      receipt.outcome = Outcome::UnsupportedChain;
    } else if (stripOwned) {
      receipt.outcome = Outcome::UnsupportedPeriodicStrip;
    } else {
      std::map<std::size_t, std::size_t> localOf;
      for (std::size_t i = 0U; i < spans.size(); ++i) localOf[spans[i]] = i;
      SideBalanceSystem system;
      system.ends.assign(spans.size(), {});
      for (const std::size_t span : spans) system.preferred.push_back(problem.preferred[span]);
      for (const std::size_t region : regions) {
        if (sides[region]) {
          const std::size_t across = system.rowCount++;
          const std::size_t along = system.rowCount++;
          const auto &runs = *sides[region];
          const std::array<std::size_t, 4> rowOfRun{across, along, across, along};
          const std::array<int, 4> signOfRun{1, 1, -1, -1};
          for (std::size_t run = 0U; run < 4U; ++run) {
            for (const std::size_t span : runs[run]) {
              system.ends[localOf.at(span)].push_back({rowOfRun[run], signOfRun[run]});
            }
          }
        } else {
          const std::size_t row = system.rowCount++;
          system.evenRows.push_back(row);
          for (const std::size_t span : walks[region]) {
            system.ends[localOf.at(span)].push_back({row, 1});
          }
        }
      }
      const SideSolve solved = global_conformity_baseline_detail::solve_side_balance(system);
      switch (solved.status) {
        case SideSolveStatus::Solved:
          for (std::size_t i = 0U; i < spans.size(); ++i) counts[spans[i]] = solved.counts[i];
          receipt.outcome = Outcome::Solved;
          receipt.deviationAfter = solved.deviation;
          receipt.sumOfSquaredChanges = solved.sumOfSquaredChanges;
          out.deviationDelta += solved.deviation - before;
          break;
        case SideSolveStatus::WorkLimit:
        case SideSolveStatus::Infeasible:
        case SideSolveStatus::Failed:
          receipt.outcome = global_conformity_baseline_detail::side_balance_outcome(solved.status);
          break;
      }
    }
    out.receipts.push_back(std::move(receipt));
  }
  return out;
}

// Independent chain partition (round 17 task 2): raw joins of Mandatory arcs at unstopped degree-2 nodes that share a
// rail, walked from their unjoined ends, then (option iv) the greedy cut. Written again here; not shared with the producer.
struct ValidatorArcGeometry {
  Eigen::Vector3d start;
  Eigen::Vector3d end;
  double length = 0.0;
  double wanted = 0.0;
};

std::optional<double> validator_wanted_at(const Eigen::VectorXd &size,
                                          const authority::ExactSourcePoint &point) {
  const auto inside = [&](const authority::SourceVertexId vertex) {
    return vertex.index() < static_cast<std::size_t>(size.size());
  };
  if (const auto *vertex = std::get_if<authority::SourceVertexId>(&point)) {
    if (!inside(*vertex)) return std::nullopt;
    return size[vertex->index()];
  }
  if (const auto *edge = std::get_if<authority::ExactSourceEdgePoint>(&point)) {
    if (!inside(edge->edge.first()) || !inside(edge->edge.second())) return std::nullopt;
    return 0.5 * (size[edge->edge.first().index()] + size[edge->edge.second().index()]);
  }
  return std::nullopt;
}

std::optional<ValidatorArcGeometry> validator_arc_geometry(
    const GlobalTopologyArc &arc, const authority::Orientation orientation,
    const GlobalConformityBaselineInput &input) {
  const auto path = authority::exact_source_path_for_orientation(arc.sourcePath, orientation);
  if (path.empty()) return std::nullopt;
  const auto &first = path.front().first;
  const auto &last = path.back().second;
  const auto start = evaluate_exact_source_point(input.sourceVertices, first);
  const auto end = evaluate_exact_source_point(input.sourceVertices, last);
  const auto wantedFirst = validator_wanted_at(input.targetSize, first);
  const auto wantedLast = validator_wanted_at(input.targetSize, last);
  if (!start || !end || !wantedFirst || !wantedLast) return std::nullopt;
  return ValidatorArcGeometry{*start, *end, (*end - *start).norm(), 0.5 * (*wantedFirst + *wantedLast)};
}

// SCRATCH (round 17): bend limit from CLAUDE_CHAIN_BEND_DEG (default 20 degrees), in radians (independent copy).
double validator_bend_limit() {
  const char *value = std::getenv("CLAUDE_CHAIN_BEND_DEG");
  return (value != nullptr ? std::atof(value) : 20.0) * 3.14159265358979323846 / 180.0;
}

// SCRATCH (round 17): the rim-loop guard (CLAUDE_CHAIN_GUARD=1), written again for the validator.
bool validator_guard_enabled() {
  const char *value = std::getenv("CLAUDE_CHAIN_GUARD");
  return value != nullptr && value[0] == '1' && value[1] == '\0';
}

double validator_quad_edges(const std::vector<ValidatorArcGeometry> &run) {
  double length = 0.0;
  double wanted = 0.0;
  for (const ValidatorArcGeometry &arc : run) {
    length += arc.length;
    wanted += arc.wanted;
  }
  return std::max(1.0, std::round(length / (wanted / static_cast<double>(run.size()))));
}

bool validator_may_join(const std::vector<ValidatorArcGeometry> &run, const ValidatorArcGeometry &next) {
  const double kBend = validator_bend_limit();
  constexpr double kChord = 0.1;
  if (!(next.length < next.wanted)) return false;
  for (const ValidatorArcGeometry &arc : run) {
    if (!(arc.length < arc.wanted)) return false;
  }
  const Eigen::Vector3d before = run.back().end - run.back().start;
  const Eigen::Vector3d after = next.end - next.start;
  if (before.norm() == 0.0 || after.norm() == 0.0) return false;
  if (std::acos(std::clamp(before.dot(after) / (before.norm() * after.norm()), -1.0, 1.0)) > kBend) return false;
  const Eigen::Vector3d origin = run.front().start;
  const Eigen::Vector3d chord = next.end - origin;
  double deviation = 0.0;
  double wanted = next.wanted;
  for (const ValidatorArcGeometry &arc : run) {
    const Eigen::Vector3d offset = arc.end - origin;
    deviation = std::max(deviation, chord.norm() > 0.0 ? offset.cross(chord).norm() / chord.norm() : offset.norm());
    wanted += arc.wanted;
  }
  return deviation <= kChord * wanted / static_cast<double>(run.size() + 1U);
}

std::optional<std::vector<std::vector<GlobalTopologyOrientedArc>>> validator_chains(
    const GlobalTopologyPlan &topology, const FieldAlignedCurveNetwork &network,
    const GlobalConformityBaselineInput &input) {
  std::map<authority::NetworkEdgeId, authority::HardRailId> railOfEdge;
  for (const auto &edge : network.mandatory_edges()) railOfEdge.emplace(edge.id, edge.rail);
  std::map<authority::NetworkArcId, const GlobalTopologyArc *> arcs;
  std::map<authority::NetworkArcId, authority::HardRailId> railOfArc;
  for (const GlobalTopologyArc &arc : topology.arcs()) {
    arcs.emplace(arc.id, &arc);
    if (arc.kind != GlobalTopologyArcKind::Mandatory) continue;
    if (!arc.mandatoryEdge) return std::nullopt;
    const auto rail = railOfEdge.find(*arc.mandatoryEdge);
    if (rail == railOfEdge.end()) return std::nullopt;
    railOfArc.emplace(arc.id, rail->second);
  }
  const std::set<authority::NetworkNodeId> stops(input.chainStops.begin(), input.chainStops.end());
  std::map<authority::NetworkNodeId, std::pair<authority::NetworkArcId, authority::NetworkArcId>> joins;
  for (const auto &rotation : topology.rotation_system()) {
    if (stops.count(rotation.node) != 0U || rotation.counterClockwise.size() != 2U) continue;
    const authority::NetworkArcId a = rotation.counterClockwise[0].arc;
    const authority::NetworkArcId b = rotation.counterClockwise[1].arc;
    const auto ra = railOfArc.find(a);
    const auto rb = railOfArc.find(b);
    if (a != b && ra != railOfArc.end() && rb != railOfArc.end() && ra->second == rb->second) {
      joins.emplace(rotation.node, std::make_pair(a, b));
    }
  }
  std::vector<std::vector<GlobalTopologyOrientedArc>> raw;
  std::set<authority::NetworkArcId> placed;
  for (const auto &[id, arc] : arcs) {
    const bool firstJoined = joins.count(arc->firstNode) != 0U;
    const bool secondJoined = joins.count(arc->secondNode) != 0U;
    if (firstJoined && secondJoined) continue;
    if (placed.count(id) != 0U) continue;
    std::vector<GlobalTopologyOrientedArc> chain;
    authority::NetworkArcId current = id;
    authority::NetworkNodeId entry = firstJoined ? arc->secondNode : arc->firstNode;
    while (true) {
      if (!placed.insert(current).second) return std::nullopt;
      const GlobalTopologyArc *here = arcs.at(current);
      const bool forward = here->firstNode == entry;
      chain.push_back({current, forward ? authority::Orientation::Forward : authority::Orientation::Reverse});
      const authority::NetworkNodeId exit = forward ? here->secondNode : here->firstNode;
      const auto join = joins.find(exit);
      if (join == joins.end()) break;
      current = join->second.first == current ? join->second.second : join->second.first;
      entry = exit;
    }
    raw.push_back(std::move(chain));
  }
  std::vector<std::vector<GlobalTopologyOrientedArc>> chains;
  if (!chain_validation_option_iv()) {
    for (const auto &chain : raw) {
      if (chain.size() > 1U) chains.push_back(chain);
    }
    return chains;
  }
  struct ValidatorPiece {
    std::vector<GlobalTopologyOrientedArc> arcs;
    double quadEdges = 0.0;
  };
  const std::size_t count = raw.size();
  std::vector<bool> rim(count, false);
  std::vector<std::vector<ValidatorArcGeometry>> geometryOf(count);
  std::vector<std::vector<ValidatorPiece>> piecesOf(count);
  for (std::size_t r = 0U; r < count; ++r) {
    const auto &chain = raw[r];
    std::vector<ValidatorArcGeometry> geometry;
    bool mandatory = true;
    for (const GlobalTopologyOrientedArc &oriented : chain) {
      const GlobalTopologyArc *arc = arcs.at(oriented.arc);
      if (arc->kind != GlobalTopologyArcKind::Mandatory) mandatory = false;
      const auto g = validator_arc_geometry(*arc, oriented.orientation, input);
      if (!g) {
        if (chain.size() >= 2U) return std::nullopt;
        mandatory = false;
        break;
      }
      geometry.push_back(*g);
    }
    if (!mandatory) {
      if (chain.size() > 1U) return std::nullopt;
      continue;
    }
    rim[r] = true;
    geometryOf[r] = geometry;
    if (chain.size() < 2U) {
      piecesOf[r].push_back({chain, validator_quad_edges(geometry)});
      continue;
    }
    std::vector<GlobalTopologyOrientedArc> run{chain.front()};
    std::vector<ValidatorArcGeometry> runGeometry{geometry.front()};
    for (std::size_t k = 1U; k < chain.size(); ++k) {
      if (validator_may_join(runGeometry, geometry[k])) {
        run.push_back(chain[k]);
        runGeometry.push_back(geometry[k]);
        continue;
      }
      piecesOf[r].push_back({run, validator_quad_edges(runGeometry)});
      run.assign(1U, chain[k]);
      runGeometry.assign(1U, geometry[k]);
    }
    piecesOf[r].push_back({run, validator_quad_edges(runGeometry)});
  }
  std::vector<bool> keep(count, true);
  if (validator_guard_enabled()) {
    std::vector<std::size_t> parent(count);
    for (std::size_t r = 0U; r < count; ++r) parent[r] = r;
    const auto root = [&parent](std::size_t r) {
      while (parent[r] != r) r = parent[r] = parent[parent[r]];
      return r;
    };
    std::map<authority::NetworkNodeId, std::size_t> endOf;
    const auto attach = [&](const authority::NetworkNodeId node, const std::size_t r) {
      const auto [found, fresh] = endOf.emplace(node, r);
      if (!fresh) parent[root(r)] = root(found->second);
    };
    for (std::size_t r = 0U; r < count; ++r) {
      if (!rim[r]) continue;
      const GlobalTopologyOrientedArc &front = raw[r].front();
      const GlobalTopologyOrientedArc &back = raw[r].back();
      const GlobalTopologyArc *first = arcs.at(front.arc);
      const GlobalTopologyArc *last = arcs.at(back.arc);
      attach(front.orientation == authority::Orientation::Forward ? first->firstNode : first->secondNode, r);
      attach(back.orientation == authority::Orientation::Forward ? last->secondNode : last->firstNode, r);
    }
    std::vector<std::size_t> rootOf(count);
    for (std::size_t r = 0U; r < count; ++r) rootOf[r] = root(r);
    std::map<std::size_t, std::pair<double, double>> totals;
    for (std::size_t r = 0U; r < count; ++r) {
      if (!rim[r]) continue;
      auto &total = totals[rootOf[r]];
      for (const ValidatorPiece &piece : piecesOf[r]) total.first += piece.quadEdges;
      for (const ValidatorArcGeometry &g : geometryOf[r]) total.second += validator_quad_edges({g});
    }
    std::set<std::size_t> exact;
    for (const auto &[rootId, total] : totals) {
      if (total.first < 4.0) exact.insert(rootId);
    }
    for (std::size_t r = 0U; r < count; ++r) {
      if (rim[r] && exact.count(rootOf[r]) != 0U) keep[r] = false;
    }
  }
  for (std::size_t r = 0U; r < count; ++r) {
    if (!rim[r] || !keep[r]) continue;
    for (const ValidatorPiece &piece : piecesOf[r]) {
      if (piece.arcs.size() > 1U) chains.push_back(piece.arcs);
    }
  }
  return chains;
}

// SCRATCH (round 17): every region corner of the input names a side whose entry node is a recorded chain stop.
std::optional<GlobalConformityPlanError> chain_corner_stop_error(const GlobalTopologyPlan &topology,
                                                                 const GlobalConformityBaselineInput &input) {
  const std::set<authority::NetworkNodeId> stops(input.chainStops.begin(), input.chainStops.end());
  for (const BaselineRegionCorners &facts : input.regionCorners) {
    const auto region = std::find_if(topology.regions().begin(), topology.regions().end(),
                                     [&](const GlobalTopologyRegion &candidate) {
                                       return candidate.id == facts.region;
                                     });
    if (region == topology.regions().end()) return validation_error("region corner names an unknown region");
    for (const BaselineRegionCorner &corner : facts.corners) {
      if (corner.boundaryOrdinal >= region->boundary.size()) {
        return validation_error("region corner ordinal is out of the boundary");
      }
      const GlobalTopologyOrientedArc &side = region->boundary[corner.boundaryOrdinal];
      const GlobalTopologyArc *arc = topology.find_arc(side.arc);
      if (arc == nullptr) return validation_error("region corner side is not a topology arc");
      const auto node = side.orientation == authority::Orientation::Forward ? arc->firstNode : arc->secondNode;
      if (stops.count(node) == 0U) return validation_error("region corner is not a chain stop");
    }
  }
  return std::nullopt;
}

std::optional<GlobalConformityPlanError> chain_partition_error(
    const GlobalTopologyPlan &topology, const FieldAlignedCurveNetwork &network,
    const GlobalConformityBaselineInput &input) {
  if (const auto error = chain_corner_stop_error(topology, input)) return error;
  const auto expected = validator_chains(topology, network, input);
  if (!expected) return validation_error("chain partition could not be derived independently");
  std::vector<std::vector<GlobalTopologyOrientedArc>> actual = input.chains;
  const auto byFirst = [](const auto &lhs, const auto &rhs) { return lhs.front().arc < rhs.front().arc; };
  std::sort(actual.begin(), actual.end(), byFirst);
  std::vector<std::vector<GlobalTopologyOrientedArc>> sorted = *expected;
  std::sort(sorted.begin(), sorted.end(), byFirst);
  if (sorted != actual) return validation_error("chain partition differs from the independent derivation");
  return std::nullopt;
}
} // namespace

std::optional<GlobalConformityPlanError>
validate_global_conformity_baseline_candidate(
    const GlobalTopologyPlan &topology,
    const GlobalConformityBaselineInput &input,
    const GlobalConformityBaselineValidationCandidate &candidate,
    const FieldAlignedCurveNetwork *network) {
  // The side balance takes each region's sides from its corners. The validator
  // recomputes those corners from the network, so the builder's facts are checked
  // rather than trusted; without a network they cannot be checked and are refused.
  if (network != nullptr) {
    if (!same_region_corners(region_boundary_corners(topology, *network),
                             input.regionCorners)) {
      return validation_error("region corner facts disagree with the network");
    }
  } else if (!input.regionCorners.empty()) {
    return validation_error("region corner facts have no network to check them");
  }
  const auto problem = rebuild_problem(topology, input);
  if (!problem) return validation_error("baseline input reconstruction failed");
  if (network != nullptr && chain_validation_enabled() && !input.chainStops.empty()) {  // SCRATCH CHAIN VALIDATION (chained route only)
    if (const auto error = chain_partition_error(topology, *network, input)) return error;
  }
  const auto &certificate = candidate.certificate;

  if (certificate.sourceDigest != topology.source_digest() ||
      certificate.networkDigest != topology.network_digest() ||
      certificate.cutGraphDigest != topology.cut_graph_digest() ||
      certificate.topologyPlanDigest != topology.semantic_digest() ||
      certificate.targetMetricDigest != problem->metricDigest ||
      certificate.normalizedProblemDigest != problem->normalizedDigest) {
    return validation_error("baseline binding/metric/problem digest mismatch");
  }
  if (candidate.incidences != problem->incidences) {
    return validation_error("baseline incidence sequence is not exact A2b authority");
  }
  if (candidate.schedule.size() != problem->spans.size()) {
    return validation_error("baseline schedule cardinality mismatch");
  }

  std::map<ConformitySpanId, std::size_t> spanIndex;
  for (std::size_t span = 0U; span < problem->spans.size(); ++span) {
    spanIndex.emplace(problem->spans[span].id, span);
    const auto &entry = candidate.schedule[span];
    if (entry.span != problem->spans[span].id ||
        entry.preferredCount != problem->preferred[span] ||
        entry.supportPieces != problem->spans[span].supportPieces ||
        entry.count < EInt(1)) {
      return validation_error("baseline schedule span/support/preference mismatch");
    }
  }

  if (certificate.components != problem->components) {
    return validation_error("baseline component-local exterior certificate mismatch");
  }
  std::vector<BaselineConformityDemandVertex> demandedVertices;
  for (std::size_t region = 0U; region < problem->regions.size(); ++region) {
    if (problem->graph.demand[region]) {
      demandedVertices.push_back({problem->regions[region], std::nullopt});
    }
  }
  std::size_t exteriorVertex = problem->regions.size();
  for (const auto &component : problem->components) {
    if (!component.hasExterior) continue;
    if (problem->graph.demand[exteriorVertex]) {
      demandedVertices.push_back({std::nullopt, component.componentOrdinal});
    }
    ++exteriorVertex;
  }
  if (certificate.demandedVertices != demandedVertices) {
    return validation_error("baseline exact demanded-vertex set T mismatch");
  }
  if (certificate.spanParity.size() != problem->spans.size() ||
      certificate.lexReceipts.size() != problem->spans.size()) {
    return validation_error("baseline span/lex certificate cardinality mismatch");
  }

  const std::size_t spanCount = problem->spans.size();
  if (spanCount > (std::numeric_limits<std::size_t>::max() - 1U) / 2U) {
    return validation_error("baseline work invocation count overflow");
  }
  const std::size_t invocationsPerPhase = 1U + 2U * spanCount;
  if (invocationsPerPhase >
      std::numeric_limits<std::size_t>::max() / 2U) {
    return validation_error("baseline aggregate work invocation count overflow");
  }
  const std::size_t aggregateInvocations = 2U * invocationsPerPhase;
  const auto &work = certificate.work;
  if (work.spanCount != spanCount ||
      work.parityVertexCount != problem->graph.vertexCount ||
      work.parityEdgeCount != problem->graph.edges.size() ||
      work.producerTJoinInvocationCount != invocationsPerPhase ||
      work.validatorTJoinInvocationCount != invocationsPerPhase ||
      work.aggregateTJoinInvocationCount != aggregateInvocations ||
      work.tJoinInvocations.size() != aggregateInvocations ||
      work.retryResetCount != 0U || work.producerInitialOptimumPending ||
      work.producerRemainingCanonicalSpanDecisions != 0U ||
      work.validatorInitialOptimumPending ||
      work.validatorRemainingCanonicalSpanDecisions != 0U) {
    return validation_error("baseline production work receipt cardinality/progress mismatch");
  }

  BaselineConformityExactWidthReceipt independentWidths;
  for (const auto &preferred : problem->preferred) {
    observe_bits(independentWidths.preferredCountBits, preferred);
  }
  for (const auto &entry : candidate.schedule) {
    observe_bits(independentWidths.scheduledCountBits, entry.count);
  }
  if (!independently_observe_compact_breakpoint_widths(
          independentWidths, candidate.schedule, problem->metricRuns)) {
    return validation_error("baseline metric breakpoint placement failed");
  }

  ParityFixedChoices fixed(problem->spans.size(), -1);
  const auto independentInitial =
      independently_derive_t_join_work(problem->graph, fixed);
  if (!independentInitial ||
      !receipt_matches(work.tJoinInvocations[0U],
                       BaselineConformityWorkPhase::Producer,
                       BaselineConformityTJoinPurpose::InitialOptimum,
                       std::nullopt, 0U, *independentInitial) ||
      !receipt_matches(work.tJoinInvocations[invocationsPerPhase],
                       BaselineConformityWorkPhase::Validator,
                       BaselineConformityTJoinPurpose::InitialOptimum,
                       std::nullopt, 0U, *independentInitial)) {
    return validation_error("baseline initial T-join work receipt mismatch");
  }
  MinimumTJoinWorkEvidence actualInitial;
  const auto minimum =
      global_conformity_baseline_detail::minimum_t_join_cardinality(
          problem->graph, fixed, &actualInitial);
  if (!same_work_evidence(actualInitial, *independentInitial)) {
    return validation_error("baseline validator initial T-join dimensions disagree with independent reconstruction");
  }
  independentWidths.matchingDistanceBits =
      std::max(independentWidths.matchingDistanceBits,
               independentInitial->maximumMatchingDistanceBitWidth);
  if (!minimum || certificate.minimumFlipCount != *minimum) {
    return validation_error("baseline minimum T-join cardinality mismatch");
  }
  observe_bits(independentWidths.minimumFlipCountBits, *minimum);

  std::vector<bool> selected(problem->spans.size(), false);
  std::vector<ConformitySpanId> selectedFlips;
  std::vector<EInt> parityCounts(problem->spans.size());
  for (std::size_t span = 0U; span < problem->spans.size(); ++span) {
    const bool preferredOdd = problem->preferred[span] % EInt(2) != EInt(0);
    const auto &parity = certificate.spanParity[span];
    if (parity.span != problem->spans[span].id ||
        parity.preferredOdd != preferredOdd) {
      return validation_error("baseline preferred parity receipt mismatch");
    }

    const bool desiredFlip = problem->preferred[span] > EInt(1);
    fixed[span] = desiredFlip ? 1 : 0;
    const auto independentTrial =
        independently_derive_t_join_work(problem->graph, fixed);
    const std::size_t trialIndex = 1U + 2U * span;
    if (!independentTrial ||
        !receipt_matches(work.tJoinInvocations[trialIndex],
                         BaselineConformityWorkPhase::Producer,
                         BaselineConformityTJoinPurpose::TrialPrefix,
                         problem->spans[span].id, span + 1U,
                         *independentTrial) ||
        !receipt_matches(work.tJoinInvocations[invocationsPerPhase + trialIndex],
                         BaselineConformityWorkPhase::Validator,
                         BaselineConformityTJoinPurpose::TrialPrefix,
                         problem->spans[span].id, span + 1U,
                         *independentTrial)) {
      return validation_error("baseline trial T-join work receipt mismatch");
    }
    MinimumTJoinWorkEvidence actualTrial;
    const auto trial =
        global_conformity_baseline_detail::minimum_t_join_cardinality(
            problem->graph, fixed, &actualTrial);
    if (!same_work_evidence(actualTrial, *independentTrial)) {
      return validation_error("baseline validator trial T-join dimensions disagree with independent reconstruction");
    }
    independentWidths.matchingDistanceBits =
        std::max(independentWidths.matchingDistanceBits,
                 independentTrial->maximumMatchingDistanceBitWidth);
    if (trial) observe_bits(independentWidths.lexMinimumCountBits, *trial);

    const bool keepTrial = trial && *trial == *minimum;
    if (!keepTrial) fixed[span] = desiredFlip ? 0 : 1;
    const auto independentSelected =
        independently_derive_t_join_work(problem->graph, fixed);
    const std::size_t selectedIndex = trialIndex + 1U;
    if (!independentSelected ||
        !receipt_matches(work.tJoinInvocations[selectedIndex],
                         BaselineConformityWorkPhase::Producer,
                         BaselineConformityTJoinPurpose::SelectedPrefix,
                         problem->spans[span].id, span + 1U,
                         *independentSelected) ||
        !receipt_matches(work.tJoinInvocations[invocationsPerPhase + selectedIndex],
                         BaselineConformityWorkPhase::Validator,
                         BaselineConformityTJoinPurpose::SelectedPrefix,
                         problem->spans[span].id, span + 1U,
                         *independentSelected)) {
      return validation_error("baseline selected T-join work receipt mismatch");
    }
    MinimumTJoinWorkEvidence actualSelected;
    const auto selectedMinimum =
        global_conformity_baseline_detail::minimum_t_join_cardinality(
            problem->graph, fixed, &actualSelected);
    if (!same_work_evidence(actualSelected, *independentSelected)) {
      return validation_error("baseline validator selected T-join dimensions disagree with independent reconstruction");
    }
    independentWidths.matchingDistanceBits =
        std::max(independentWidths.matchingDistanceBits,
                 independentSelected->maximumMatchingDistanceBitWidth);
    if (!selectedMinimum || *selectedMinimum != *minimum) {
      return validation_error("baseline lex-prefix replay lost primary optimum");
    }
    observe_bits(independentWidths.lexMinimumCountBits, *selectedMinimum);
    selected[span] = fixed[span] == 1;

    const auto &receipt = certificate.lexReceipts[span];
    if (receipt.span != problem->spans[span].id ||
        receipt.smallerCountRequiresFlip != desiredFlip ||
        receipt.trialFeasible != trial.has_value() ||
        receipt.trialMinimumFlipCount != trial ||
        receipt.selectedFlip != selected[span] ||
        receipt.selectedMinimumFlipCount != *selectedMinimum ||
        parity.selectedFlip != selected[span]) {
      return validation_error("baseline canonical lex-prefix receipt mismatch");
    }
    if (selected[span]) selectedFlips.push_back(problem->spans[span].id);

    parityCounts[span] = !selected[span]
                             ? problem->preferred[span]
                             : (problem->preferred[span] > EInt(1)
                                    ? problem->preferred[span] - EInt(1)
                                    : EInt(2));
  }
  if (certificate.selectedFlips != selectedFlips) {
    return validation_error("baseline selected flip set mismatch");
  }

  // The side rule over the parity counts, from the independently re-derived
  // strips. An unequal strip with isolated rims takes the smaller preferred count
  // in each pair. An unequal strip with shared rims is uncovered: the rule does
  // not cover it, so its counts stay the parity mapping's.
  const auto strips = independent_periodic_strips(*problem);
  const auto unequal_in_parity = [&](const IndependentStrip &strip) {
    return std::any_of(strip.pairs.begin(), strip.pairs.end(),
                       [&](const auto &pair) {
                         return parityCounts[pair.first] != parityCounts[pair.second];
                       });
  };
  for (const auto &strip : strips) {
    if (!strip.rimsIsolated && unequal_in_parity(strip)) continue;
    for (const auto &pair : strip.pairs) {
      if (candidate.schedule[pair.first].count !=
          candidate.schedule[pair.second].count) {
        return validation_error("baseline side equality is broken");
      }
    }
  }
  std::vector<EInt> expectedCounts = parityCounts;
  EInt replacedParityDeviation(0);
  EInt sideDeviationBound(0);
  std::vector<BaselineConformitySideRepairReceipt> expectedRepairs;
  std::vector<authority::NetworkRegionId> expectedUncovered;
  for (const auto &strip : strips) {
    if (!unequal_in_parity(strip)) continue;
    if (!strip.rimsIsolated) {
      expectedUncovered.push_back(problem->regions[strip.region]);
      continue;
    }
    BaselineConformitySideRepairReceipt receipt{problem->regions[strip.region], {}};
    for (const auto &pair : strip.pairs) {
      const EInt &firstPreferred = problem->preferred[pair.first];
      const EInt &secondPreferred = problem->preferred[pair.second];
      const EInt count =
          firstPreferred < secondPreferred ? firstPreferred : secondPreferred;
      replacedParityDeviation +=
          (parityCounts[pair.first] - firstPreferred).abs() +
          (parityCounts[pair.second] - secondPreferred).abs();
      sideDeviationBound += (firstPreferred - secondPreferred).abs();
      expectedCounts[pair.first] = count;
      expectedCounts[pair.second] = count;
      receipt.pairs.push_back({problem->spans[pair.first].id,
                               problem->spans[pair.second].id, firstPreferred,
                               secondPreferred, count});
    }
    expectedRepairs.push_back(std::move(receipt));
  }
  if (certificate.uncoveredSideStrips != expectedUncovered) {
    return validation_error("baseline uncovered periodic strip record mismatch");
  }
  if (certificate.sideRepairs != expectedRepairs) {
    return validation_error("baseline side-repair receipt mismatch");
  }
  const bool chained = std::any_of(
      input.chains.begin(), input.chains.end(),
      [](const auto &chain) { return chain.size() > 1U; });
  const IndependentSideBalance sideBalance =
      independent_side_balance(*problem, strips, chained, expectedCounts);
  if (certificate.sideBalances != sideBalance.receipts) {
    return validation_error("baseline side balance receipt mismatch");
  }
  for (std::size_t span = 0U; span < problem->spans.size(); ++span) {
    if (candidate.schedule[span].count != expectedCounts[span]) {
      return validation_error("baseline schedule counts differ from the parity mapping and side rule");
    }
  }

  BaselineConformityObjectiveValue objective;
  std::vector<BaselineConformityRegionReceipt> regionReceipts;
  for (std::size_t span = 0U; span < problem->spans.size(); ++span) {
    const auto &count = candidate.schedule[span].count;
    objective.primaryDeviation += (count - problem->preferred[span]).abs();
    objective.canonicalCounts.push_back(count);
  }
  const EInt expectedDeviation =
      *minimum - replacedParityDeviation + sideDeviationBound +
      sideBalance.deviationDelta;
  if (objective.primaryDeviation != expectedDeviation ||
      objective != certificate.objective) {
    return validation_error("baseline exact L1/lex objective mismatch");
  }

  for (std::size_t region = 0U; region < problem->regions.size(); ++region) {
    EInt boundary(0);
    for (const auto &incidence : problem->incidences) {
      if (incidence.id.region != problem->regions[region]) continue;
      boundary += candidate.schedule[spanIndex.at(incidence.span)].count;
    }
    regionReceipts.push_back({problem->regions[region], problem->residual[region],
                              boundary, boundary % EInt(2) == EInt(0)});
    observe_bits(independentWidths.regionBoundaryCountBits, boundary);
    if (boundary % EInt(2) != EInt(0)) {
      return validation_error("baseline region boundary parity is odd");
    }
  }
  if (certificate.regions != regionReceipts) {
    return validation_error("baseline independent region parity receipt mismatch");
  }

  finalize_exact_widths(independentWidths);
  if (certificate.exactWidths != independentWidths) {
    return validation_error("baseline exact magnitude-width receipt mismatch");
  }

  if (candidate.semanticDigest != independent_semantic_digest(topology, candidate)) {
    return validation_error("baseline semantic digest mismatch");
  }
  return std::nullopt;
}

GlobalConformityBaselineBuildResult validate_global_conformity_baseline(
    const GlobalTopologyPlan &topology,
    const GlobalConformityBaselineInput &input,
    const GlobalConformityBaselinePlan &plan,
    const FieldAlignedCurveNetwork *network) {
  if (const auto error = validate_global_conformity_baseline_candidate(
          topology, input, plan.validation_candidate(), network)) {
    return GlobalConformityBaselineBuildResult(*error);
  }

  for (const auto &entry : plan.schedule()) {
    const auto first = plan.breakpoint_location(entry.span, EInt(0));
    const auto last = plan.breakpoint_location(entry.span, entry.count);
    if (!first || !last || !first->firstEndpoint || first->lastEndpoint ||
        first->localNumerator != EInt(0) || first->localDenominator != EInt(1) ||
        !last->lastEndpoint || last->firstEndpoint ||
        last->supportPieceIndex + 1U != entry.supportPieces.size() ||
        last->localNumerator != EInt(1) || last->localDenominator != EInt(1)) {
      return GlobalConformityBaselineBuildResult(
          validation_error("baseline compact breakpoint endpoint mismatch"));
    }
    if (entry.count > EInt(1)) {
      // Interior breakpoints are the D7b placement of the span's runs,
      // re-derived from the input rather than read from the plan.
      const EInt one(1);
      const auto runs =
          global_conformity_baseline_detail::derive_partition_stable_metric_runs(
              {entry.span, entry.supportPieces}, input.sourceVertices,
              input.targetSize);
      for (const EInt &ordinal : {one, entry.count - one}) {
        const auto stored = plan.breakpoint_location(entry.span, ordinal);
        const auto derived =
            runs ? global_conformity_baseline_detail::derive_metric_breakpoint_location(
                       entry.span, entry.supportPieces.size(), *runs,
                       entry.count, ordinal)
                 : std::nullopt;
        if (!stored || !derived || !(stored->id == derived->id) ||
            stored->supportPieceIndex != derived->supportPieceIndex ||
            stored->localNumerator != derived->localNumerator ||
            stored->localDenominator != derived->localDenominator ||
            stored->firstEndpoint || stored->lastEndpoint) {
          return GlobalConformityBaselineBuildResult(
              validation_error("baseline compact exact-ordinal breakpoint mismatch"));
        }
      }
    }
  }
  return GlobalConformityBaselineBuildResult(plan);
}

} // namespace directional::geometry
