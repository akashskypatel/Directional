#include <directional/geometry/GlobalConformityBaseline.h>

#include "GlobalConformityBaselineSupport.h"
#include "GlobalConformityExactSolver.h"
#include "GlobalConformityParityGraph.h"

#include "RegionTrialSwitches.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdio>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

namespace directional::geometry {
namespace {

using global_conformity_baseline_detail::MinimumTJoinWorkEvidence;
using global_conformity_baseline_detail::ParityFixedChoices;
using global_conformity_baseline_detail::ParityGraphEdge;
using global_conformity_baseline_detail::ParityGraphProblem;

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

void observe_compact_breakpoint_widths(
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
              entry.span, entry.supportPieces.size(), metricRuns.at(index),
              entry.count, ordinal);
      if (!location) {
        throw std::runtime_error("baseline metric breakpoint placement failed");
      }
      observe_bits(widths.breakpointOrdinalBits, ordinal);
      observe_bits(widths.breakpointNumeratorBits, location->localNumerator);
      observe_bits(widths.breakpointDenominatorBits, location->localDenominator);
    }
  }
}

BaselineConformityTJoinWorkReceipt make_t_join_work_receipt(
    BaselineConformityWorkPhase phase, BaselineConformityTJoinPurpose purpose,
    std::optional<ConformitySpanId> span, std::size_t fixedPrefixLength,
    const MinimumTJoinWorkEvidence &evidence) {
  return {phase,
          purpose,
          span,
          fixedPrefixLength,
          evidence.terminalCount,
          evidence.matchingNodeCount,
          evidence.matchingEdgeCount,
          evidence.matchingExecuted,
          evidence.maximumMatchingDistanceBitWidth};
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

GlobalConformityPlanError make_error(GlobalConformityPlanErrorCode code,
                                     std::string detail = {}) {
  GlobalConformityPlanError error;
  error.code = code;
  error.detail = std::move(detail);
  return error;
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

struct NormalizedBaselineProblem {
  std::vector<ConformitySpanInput> spans;
  std::vector<EInt> preferred;
  std::vector<std::vector<BaselineConformityMetricRun>> metricRuns;
  std::map<authority::NetworkArcId, BaselineConformityArcBinding> arcBindings;
  std::vector<BaselineConformityIncidence> incidences;
  std::vector<authority::NetworkRegionId> regions;
  std::vector<std::vector<std::size_t>> spanRegionEnds;
  std::vector<bool> preferredResidual;
  std::vector<BaselineConformityComponentReceipt> componentReceipts;
  ParityGraphProblem graph;
  /** True when the input chains more than one arc into a span. */
  bool chained = false;
  std::vector<BaselineRegionCorners> regionCorners;
  std::uint64_t targetMetricDigest = 0U;
  std::uint64_t normalizedProblemDigest = 0U;
};
using NormalizeResult =
    std::variant<NormalizedBaselineProblem, GlobalConformityPlanError>;

std::uint64_t normalized_digest(const GlobalTopologyPlan &topology,
                                const NormalizedBaselineProblem &problem) {
  std::uint64_t hash = kFnvOffset;
  hash_string(hash, "GlobalConformityBaselineProblem-v1");
  hash_u64(hash, topology.source_digest());
  hash_u64(hash, topology.network_digest());
  hash_u64(hash, topology.cut_graph_digest());
  hash_u64(hash, topology.semantic_digest());
  hash_u64(hash, problem.targetMetricDigest);
  hash_u64(hash, static_cast<std::uint64_t>(problem.spans.size()));
  for (std::size_t index = 0U; index < problem.spans.size(); ++index) {
    hash_span(hash, problem.spans[index], problem.preferred[index]);
  }
  hash_u64(hash, static_cast<std::uint64_t>(problem.incidences.size()));
  for (const auto &incidence : problem.incidences) hash_incidence(hash, incidence);
  // D5 (RA-219): only the arcs a chain adds are hashed, so a per-arc problem
  // keeps its digest.
  for (const auto &[arc, binding] : problem.arcBindings) {
    if (binding.chainOrdinal == 0U) continue;
    hash_id(hash, arc);
    hash_id(hash, binding.span.network_arc());
    hash_u64(hash, static_cast<std::uint64_t>(binding.chainOrdinal));
    hash_u64(hash, static_cast<std::uint64_t>(
                       static_cast<int>(binding.orientation) + 1));
  }
  return hash;
}

NormalizeResult normalize_baseline(const GlobalTopologyPlan &topology,
                                   const GlobalConformityBaselineInput &input) {
  if (input.sourceVertices.cols() != 3 || input.sourceVertices.rows() <= 0 ||
      input.targetSize.size() != input.sourceVertices.rows()) {
    return make_error(GlobalConformityPlanErrorCode::InvalidSourceBinding,
                      "baseline source/target dimensions are invalid");
  }

  NormalizedBaselineProblem out;
  out.targetMetricDigest =
      global_conformity_baseline_detail::exact_target_metric_digest(
          input.targetSize);
  if (out.targetMetricDigest == 0U) {
    return make_error(GlobalConformityPlanErrorCode::InvalidTargetMetric,
                      "baseline target metric must be finite and positive");
  }

  out.spans = input.spans;
  std::sort(out.spans.begin(), out.spans.end(),
            [](const auto &first, const auto &second) {
              return first.id < second.id;
            });
  // D5 (RA-219): a chain covers its identifying arc and the arcs after it.
  std::size_t chainedArcs = 0U;
  for (const auto &chain : input.chains) {
    if (!chain.empty()) chainedArcs += chain.size() - 1U;
  }
  out.chained = chainedArcs != 0U;
  out.regionCorners = input.regionCorners;
  if (out.spans.size() + chainedArcs != topology.arcs().size()) {
    return make_error(GlobalConformityPlanErrorCode::InvalidTopologyBinding,
                      "baseline schedules every full A2b arc exactly once");
  }

  std::map<ConformitySpanId, std::size_t> spanIndex;
  for (std::size_t index = 0U; index < out.spans.size(); ++index) {
    if (index != 0U && out.spans[index - 1U].id == out.spans[index].id) {
      auto error = make_error(GlobalConformityPlanErrorCode::DuplicateConformitySpan);
      error.span = out.spans[index].id;
      return error;
    }
    if (topology.find_arc(out.spans[index].id.network_arc()) == nullptr) {
      auto error = make_error(GlobalConformityPlanErrorCode::InvalidTopologyBinding,
                              "baseline span does not bind an A2b arc");
      error.span = out.spans[index].id;
      return error;
    }
    const auto preferred =
        global_conformity_baseline_detail::derive_preferred_count_exact(
            out.spans[index], input.sourceVertices, input.targetSize);
    auto runs =
        global_conformity_baseline_detail::derive_partition_stable_metric_runs(
            out.spans[index], input.sourceVertices, input.targetSize);
    if (!preferred || !runs) {
      auto error = make_error(GlobalConformityPlanErrorCode::DegenerateConformityPath,
                              "baseline exact preferred-count derivation failed");
      error.span = out.spans[index].id;
      return error;
    }
    out.preferred.push_back(*preferred);
    out.metricRuns.push_back(std::move(*runs));
    spanIndex.emplace(out.spans[index].id, index);
  }

  auto arcBindings = global_conformity_baseline_detail::derive_span_arc_bindings(
      topology.arcs(), topology.rotation_system(), out.spans, input.chains);
  if (!arcBindings) {
    return make_error(GlobalConformityPlanErrorCode::InvalidTopologyBinding,
                      "baseline chains do not partition the A2b arcs");
  }
  out.arcBindings = std::move(*arcBindings);

  std::vector<const GlobalTopologyRegion *> orderedRegions;
  orderedRegions.reserve(topology.regions().size());
  for (const auto &region : topology.regions()) orderedRegions.push_back(&region);
  std::sort(orderedRegions.begin(), orderedRegions.end(),
            [](const auto *first, const auto *second) {
              return first->id < second->id;
            });
  if (orderedRegions.empty()) {
    return make_error(GlobalConformityPlanErrorCode::InvalidTopologyBinding,
                      "baseline requires at least one A2b region");
  }

  std::map<authority::NetworkRegionId, std::size_t> regionIndex;
  for (std::size_t index = 0U; index < orderedRegions.size(); ++index) {
    out.regions.push_back(orderedRegions[index]->id);
    regionIndex.emplace(orderedRegions[index]->id, index);
  }

  out.spanRegionEnds.resize(out.spans.size());
  for (const auto *region : orderedRegions) {
    const auto regionIt = regionIndex.find(region->id);
    for (std::size_t ordinal = 0U; ordinal < region->boundary.size(); ++ordinal) {
      const auto &boundary = region->boundary[ordinal];
      const auto bound = out.arcBindings.find(boundary.arc);
      if (bound == out.arcBindings.end()) {
        auto error = make_error(GlobalConformityPlanErrorCode::InvalidBoundaryIncidence,
                                "A2b boundary names an unscheduled span");
        error.incidence = ConformityBoundaryIncidenceId{region->id, ordinal};
        return error;
      }
      // D5 (RA-219): a chain crosses only nodes with two incidences, so a walk
      // holds it whole and its side is read once, at the identifying arc.
      if (bound->second.chainOrdinal != 0U) continue;
      out.incidences.push_back(
          {{region->id, ordinal}, bound->second.span,
           boundary.orientation == bound->second.orientation
               ? authority::Orientation::Forward
               : authority::Orientation::Reverse});
      out.spanRegionEnds[spanIndex.at(bound->second.span)].push_back(
          regionIt->second);
    }
  }

  for (std::size_t span = 0U; span < out.spans.size(); ++span) {
    const auto degree = out.spanRegionEnds[span].size();
    if (degree == 0U || degree > 2U) {
      auto error = make_error(GlobalConformityPlanErrorCode::UnsupportedIncidenceDegree,
                              "baseline span must have one or two boundary occurrences");
      error.span = out.spans[span].id;
      return error;
    }
  }

  out.preferredResidual.assign(out.regions.size(), false);
  for (const auto &incidence : out.incidences) {
    const auto span = spanIndex.at(incidence.span);
    if (out.preferred[span] % EInt(2) == EInt(0)) continue;
    out.preferredResidual[regionIndex.at(incidence.id.region)] =
        !out.preferredResidual[regionIndex.at(incidence.id.region)];
  }

  DisjointSet components(out.regions.size());
  for (const auto &ends : out.spanRegionEnds) {
    if (ends.size() == 2U && ends[0] != ends[1]) {
      components.unite(ends[0], ends[1]);
    }
  }
  std::map<std::size_t, std::vector<std::size_t>> grouped;
  for (std::size_t region = 0U; region < out.regions.size(); ++region) {
    grouped[components.find(region)].push_back(region);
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

  std::vector<std::size_t> componentOfRegion(out.regions.size(), 0U);
  for (std::size_t component = 0U; component < groups.size(); ++component) {
    BaselineConformityComponentReceipt receipt;
    receipt.componentOrdinal = component;
    for (const auto region : groups[component]) {
      componentOfRegion[region] = component;
      receipt.regions.push_back(out.regions[region]);
    }
    out.componentReceipts.push_back(std::move(receipt));
  }

  for (std::size_t span = 0U; span < out.spans.size(); ++span) {
    if (out.spanRegionEnds[span].size() != 1U) continue;
    auto &receipt = out.componentReceipts[
        componentOfRegion[out.spanRegionEnds[span].front()]];
    receipt.hasExterior = true;
    receipt.terminalSpans.push_back(out.spans[span].id);
  }

  std::vector<std::optional<std::size_t>> exterior(groups.size());
  std::size_t vertexCount = out.regions.size();
  for (std::size_t component = 0U; component < groups.size(); ++component) {
    auto &receipt = out.componentReceipts[component];
    if (!receipt.hasExterior) continue;
    exterior[component] = vertexCount++;
    bool demand = false;
    for (const auto region : groups[component]) {
      demand = demand != out.preferredResidual[region];
    }
    receipt.exteriorDemandOdd = demand;
  }

  out.graph.vertexCount = vertexCount;
  out.graph.demand.assign(vertexCount, false);
  for (std::size_t region = 0U; region < out.regions.size(); ++region) {
    out.graph.demand[region] = out.preferredResidual[region];
  }
  for (std::size_t component = 0U; component < groups.size(); ++component) {
    if (exterior[component]) {
      out.graph.demand[*exterior[component]] =
          out.componentReceipts[component].exteriorDemandOdd;
    }
  }

  out.graph.edges.reserve(out.spans.size());
  for (std::size_t span = 0U; span < out.spans.size(); ++span) {
    const auto &ends = out.spanRegionEnds[span];
    if (ends.size() == 2U) {
      out.graph.edges.push_back({span, ends[0], ends[1]});
    } else {
      const auto component = componentOfRegion[ends.front()];
      if (!exterior[component]) {
        return make_error(GlobalConformityPlanErrorCode::ExactValidationFailed,
                          "terminal span lacks component-local exterior");
      }
      out.graph.edges.push_back({span, ends.front(), *exterior[component]});
    }
  }

  out.normalizedProblemDigest = normalized_digest(topology, out);
  return out;
}

// A periodic strip is a region whose boundary walk reads, cyclically: a run of
// rim spans, a seam run, a second run of rim spans, then the seam run reversed.
// Seam spans are self-loops of the region, traversed once in each direction;
// rim spans are not. Column k of the first rim faces column n-1-k of the
// second, the pairing the tracer reads by source ring index.
struct PeriodicStrip {
  std::size_t region = 0U;
  std::vector<std::pair<std::size_t, std::size_t>> pairs;
  // Every rim span has one boundary occurrence, so no other region shares a rim.
  bool rimsIsolated = false;
  // The four runs of the walk in walk order: rim, seam, rim, seam. Opposite
  // runs are the strip's opposite sides, so this is its four-sided layout.
  std::array<std::vector<std::size_t>, 4> sides;
};

std::vector<PeriodicStrip> find_periodic_strips(
    const NormalizedBaselineProblem &problem) {
  struct Step {
    std::size_t span = 0U;
    authority::Orientation orientation = authority::Orientation::Forward;
    bool seam = false;
  };
  std::map<ConformitySpanId, std::size_t> spanIndex;
  for (std::size_t span = 0U; span < problem.spans.size(); ++span) {
    spanIndex.emplace(problem.spans[span].id, span);
  }
  std::map<authority::NetworkRegionId, std::size_t> regionIndex;
  for (std::size_t region = 0U; region < problem.regions.size(); ++region) {
    regionIndex.emplace(problem.regions[region], region);
  }
  std::vector<std::vector<Step>> walks(problem.regions.size());
  for (const auto &incidence : problem.incidences) {
    const std::size_t region = regionIndex.at(incidence.id.region);
    const std::size_t span = spanIndex.at(incidence.span);
    const auto &ends = problem.spanRegionEnds[span];
    const bool seam =
        ends.size() == 2U && ends[0] == region && ends[1] == region;
    walks[region].push_back({span, incidence.orientation, seam});
  }

  std::vector<PeriodicStrip> strips;
  for (std::size_t region = 0U; region < walks.size(); ++region) {
    const auto &walk = walks[region];
    const std::size_t steps = walk.size();
    // Start at a step whose kind differs from its predecessor's so no run wraps.
    std::size_t start = steps;
    for (std::size_t step = 0U; step < steps && start == steps; ++step) {
      if (walk[step].seam != walk[(step + steps - 1U) % steps].seam) start = step;
    }
    if (start == steps) continue;
    // Runs as (first step, length), in walk order from `start`.
    std::vector<std::pair<std::size_t, std::size_t>> runs;
    for (std::size_t offset = 0U; offset < steps;) {
      const std::size_t first = (start + offset) % steps;
      std::size_t length = 1U;
      while (offset + length < steps &&
             walk[(start + offset + length) % steps].seam == walk[first].seam) {
        ++length;
      }
      runs.push_back({first, length});
      offset += length;
    }
    if (runs.size() != 4U) continue;
    // Read the strip from its first rim run: runs alternate, so rim, seam, rim, seam.
    if (walk[runs[0].first].seam) {
      std::rotate(runs.begin(), runs.begin() + 1, runs.end());
    }
    if (walk[runs[0].first].seam) continue;
    const auto step_at = [&](const std::size_t run,
                             const std::size_t index) -> const Step & {
      return walk[(runs[run].first + index) % steps];
    };
    const std::size_t rimLength = runs[0].second;
    const std::size_t seamLength = runs[1].second;
    if (runs[2].second != rimLength || runs[3].second != seamLength) continue;
    bool reversed = true;
    for (std::size_t index = 0U; index < seamLength && reversed; ++index) {
      const Step &out = step_at(1, seamLength - 1U - index);
      const Step &back = step_at(3, index);
      reversed = out.span == back.span && out.orientation != back.orientation;
    }
    if (!reversed) continue;

    PeriodicStrip strip;
    strip.region = region;
    strip.rimsIsolated = true;
    for (std::size_t run = 0U; run < 4U; ++run) {
      for (std::size_t index = 0U; index < runs[run].second; ++index) {
        strip.sides[run].push_back(step_at(run, index).span);
      }
    }
    for (std::size_t index = 0U; index < rimLength; ++index) {
      const std::size_t forward = step_at(0, index).span;
      const std::size_t backward = step_at(2, rimLength - 1U - index).span;
      strip.pairs.emplace_back(forward, backward);
      strip.rimsIsolated = strip.rimsIsolated &&
                           problem.spanRegionEnds[forward].size() == 1U &&
                           problem.spanRegionEnds[backward].size() == 1U;
    }
    strips.push_back(std::move(strip));
  }
  return strips;
}

// The side rule over the parity counts. An unbalanced periodic strip takes, in
// every column pair, the smaller of the two preferred counts: that is the least
// total deviation from preferred that any equal pair can have, because pairs
// share no span. Balanced strips keep their parity counts, and the parity of an
// equal-pair strip is even whatever the parity solve chose. Unbalanced strips
// whose rims other regions share are uncovered: they keep their parity counts
// and are listed instead.
struct SideRepairOutcome {
  std::vector<BaselineConformitySideRepairReceipt> receipts;
  std::vector<authority::NetworkRegionId> uncoveredSideStrips;
  // Parity deviation on the replaced rim spans, and the side rule's least
  // deviation for those pairs: the objective moves by their difference.
  EInt replacedParityDeviation;
  EInt sideDeviationBound;
};

SideRepairOutcome repair_periodic_strips(
    const NormalizedBaselineProblem &problem, std::vector<EInt> &counts) {
  SideRepairOutcome outcome;
  outcome.replacedParityDeviation = EInt(0);
  outcome.sideDeviationBound = EInt(0);
  for (const auto &strip : find_periodic_strips(problem)) {
    const bool unequal = std::any_of(
        strip.pairs.begin(), strip.pairs.end(), [&](const auto &pair) {
          return counts[pair.first] != counts[pair.second];
        });
    if (!unequal) continue;
    if (!strip.rimsIsolated) {
      outcome.uncoveredSideStrips.push_back(problem.regions[strip.region]);
      continue;
    }
    BaselineConformitySideRepairReceipt receipt{problem.regions[strip.region], {}};
    for (const auto &[forward, backward] : strip.pairs) {
      const EInt &forwardPreferred = problem.preferred[forward];
      const EInt &backwardPreferred = problem.preferred[backward];
      const EInt count = forwardPreferred < backwardPreferred ? forwardPreferred
                                                              : backwardPreferred;
      outcome.replacedParityDeviation +=
          (counts[forward] - forwardPreferred).abs() +
          (counts[backward] - backwardPreferred).abs();
      outcome.sideDeviationBound +=
          (forwardPreferred - backwardPreferred).abs();
      counts[forward] = count;
      counts[backward] = count;
      receipt.pairs.push_back({problem.spans[forward].id,
                               problem.spans[backward].id, forwardPreferred,
                               backwardPreferred, count});
    }
    outcome.receipts.push_back(std::move(receipt));
  }
  return outcome;
}

// Equal opposite sides (DESIGN.md "Structured solver"). The sides of a region are
// the maximal cyclic runs of equal boundary use along its walk, and a region with
// four runs is four-sided. A connected group of regions (joined by shared spans)
// is balanced only when one of its four-sided regions has an unequal opposite
// pair under the counts so far. Its counts then become the least total deviation
// from the preferred counts that balance every four-sided region exactly; among
// those, the least sum of squared changes; among those, the lexicographically
// least counts in ascending network arc order. Every other group keeps its counts.
// Limitation: four runs are necessary for a tensor grid, not sufficient. A region whose arcs carry
// unequal use counts, with a real corner inside a run, or glued to itself along a seam without being
// a periodic strip (a planar region with a hole, cut open), can have four runs without being a grid.
// Regions whose arcs carry one use count take their sides from their real corners instead (see
// corner_sides). The self-gluing test is not made.
using SideRuns = std::array<std::vector<std::size_t>, 4>;

// The four sides of a region from its real corners. A region with exactly four
// corners whose turnings sum to four quarter turns is a disk with four sides, each
// running from one corner to the next in walk order. `walkOrdinals[k]` is the
// boundary ordinal of walk step k; the facts name corners by boundary ordinal.
std::optional<SideRuns> corner_sides(const std::vector<std::size_t> &walk,
                                     const std::vector<std::size_t> &walkOrdinals,
                                     const BaselineRegionCorners *facts) {
  if (facts == nullptr || facts->corners.size() != 4U) return std::nullopt;
  std::vector<std::pair<std::size_t, int>> corners;
  int turning = 0;
  for (const BaselineRegionCorner &corner : facts->corners) {
    const auto found = std::find(walkOrdinals.begin(), walkOrdinals.end(),
                                 corner.boundaryOrdinal);
    if (found == walkOrdinals.end()) return std::nullopt;
    corners.emplace_back(static_cast<std::size_t>(found - walkOrdinals.begin()),
                         corner.quarterTurns);
    turning += 2 - corner.quarterTurns;
  }
  if (turning != 4) return std::nullopt;
  std::sort(corners.begin(), corners.end());
  SideRuns sides;
  for (std::size_t side = 0U; side < 4U; ++side) {
    const std::size_t first = corners[side].first;
    const std::size_t next = corners[(side + 1U) % 4U].first;
    if (first == next) return std::nullopt;
    for (std::size_t step = first; step != next; step = (step + 1U) % walk.size()) {
      sides[side].push_back(walk[step]);
    }
  }
  return sides;
}

// The four sides of a region in walk order, or nothing. A region whose arcs all
// carry one use count has no use change to read, so its sides come from its
// corners. Otherwise they are the four maximal runs of equal use, when the
// opposite runs carry equal use.
std::optional<SideRuns> region_sides(const std::vector<std::size_t> &walk,
                                     const std::vector<std::size_t> &uses,
                                     const std::vector<std::size_t> &walkOrdinals,
                                     const BaselineRegionCorners *facts) {
  const std::size_t count = walk.size();
  std::optional<std::size_t> start;
  for (std::size_t k = 0U; k < count && !start; ++k) {
    if (uses[walk[k]] != uses[walk[(k + count - 1U) % count]]) start = k;
  }
  if (!start) return corner_sides(walk, walkOrdinals, facts);
  std::vector<std::vector<std::size_t>> runs;
  std::size_t runUse = 0U;
  for (std::size_t step = 0U; step < count; ++step) {
    const std::size_t span = walk[(*start + step) % count];
    if (runs.empty() || uses[span] != runUse) {
      runs.emplace_back();
      runUse = uses[span];
    }
    runs.back().push_back(span);
  }
  if (runs.size() != 4U || uses[runs[0].front()] != uses[runs[2].front()] ||
      uses[runs[1].front()] != uses[runs[3].front()]) {
    return std::nullopt;
  }
  return SideRuns{std::move(runs[0]), std::move(runs[1]), std::move(runs[2]),
                  std::move(runs[3])};
}

using global_conformity_baseline_detail::SideBalanceSystem;
using global_conformity_baseline_detail::SideSolve;
using global_conformity_baseline_detail::SideSolveStatus;
using global_conformity_baseline_detail::solve_side_balance;

struct SideBalanceOutcome {
  std::vector<BaselineConformitySideBalanceReceipt> receipts;
  // Change of the primary deviation made by the solved groups.
  EInt deviationDelta = EInt(0);
};

SideBalanceOutcome balance_violated_side_groups(
    const NormalizedBaselineProblem &problem, std::vector<EInt> &counts) {
  using Outcome = BaselineConformitySideBalanceOutcome;
  SideBalanceOutcome outcome;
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
  // A span is named by its identifying arc (ConformitySpanId::from_network_arc).
  std::vector<std::size_t> arcOfSpan(spanCount, 0U);
  for (std::size_t span = 0U; span < spanCount; ++span) {
    arcOfSpan[span] = problem.spans[span].id.network_arc().index();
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
  std::vector<std::size_t> uses(spanCount, 0U);
  for (std::size_t span = 0U; span < spanCount; ++span) {
    uses[span] = problem.spanRegionEnds[span].size();
  }
  std::vector<std::optional<SideRuns>> sides(regionCount);
  for (std::size_t region = 0U; region < regionCount; ++region) {
    const auto facts = cornersOf.find(problem.regions[region]);
    sides[region] = region_sides(
        walks[region], uses, walkOrdinals[region],
        facts == cornersOf.end() ? nullptr : facts->second);
  }
  // A periodic strip whose rims other regions share has no use change to read
  // and, as a rule, no corner facts. Its four sides are its strip runs, which
  // the strip finder already reads as rim, seam, rim, seam.
  for (const auto &strip : find_periodic_strips(problem)) {
    if (!strip.rimsIsolated && !sides[strip.region]) sides[strip.region] = strip.sides;
  }

  // Connected groups: regions joined when they share a span.
  std::vector<std::size_t> parent(regionCount);
  std::iota(parent.begin(), parent.end(), std::size_t{0});
  const auto root = [&](std::size_t x) {
    while (parent[x] != x) {
      parent[x] = parent[parent[x]];
      x = parent[x];
    }
    return x;
  };
  std::vector<std::optional<std::size_t>> firstRegion(spanCount);
  for (std::size_t region = 0U; region < regionCount; ++region) {
    for (const std::size_t span : walks[region]) {
      if (!firstRegion[span]) {
        firstRegion[span] = region;
      } else {
        parent[root(region)] = root(*firstRegion[span]);
      }
    }
  }
  std::vector<std::vector<std::size_t>> groups;
  std::map<std::size_t, std::size_t> groupOfRoot;
  for (std::size_t region = 0U; region < regionCount; ++region) {
    const auto found = groupOfRoot.emplace(root(region), groups.size());
    if (found.second) groups.emplace_back();
    groups[found.first->second].push_back(region);
  }

  // Periodic-strip regions are looked up only once a group is violated.
  std::optional<std::set<std::size_t>> stripRegions;

  const auto side_sum = [&](std::size_t region, std::size_t side) {
    EInt total(0);
    for (const std::size_t span : (*sides[region])[side]) total += counts[span];
    return total;
  };
  // SCRATCH TRIAL (not for commit): per region, the four side sums before and after the balance, the source
  // of the sides, and whether corner-derived and run-derived sides agree when both exist. stderr only,
  // behind CLAUDE_TRIAL_CORNER_REPORT.
  const auto trial_side_sums = [&](const char *stage) {
    if (!region_trial::corner_report()) return;
    for (std::size_t region = 0U; region < regionCount; ++region) {
      if (walks[region].empty()) continue;
      const auto facts = cornersOf.find(problem.regions[region]);
      const auto fromCorners = corner_sides(walks[region], walkOrdinals[region],
                                            facts == cornersOf.end() ? nullptr : facts->second);
      bool varied = false;
      for (const std::size_t span : walks[region]) varied = varied || uses[span] != uses[walks[region][0]];
      std::fprintf(stderr, "SIDE_SUMS stage=%s region=%zu walk=%zu uses=%s corner_sides=%s", stage, region,
                   walks[region].size(), varied ? "varied" : "uniform", fromCorners ? "yes" : "no");
      if (!sides[region]) {
        std::fprintf(stderr, " sides=none\n");
        continue;
      }
      std::string text;
      for (std::size_t side = 0U; side < 4U; ++side) {
        EInt total(0);
        for (const std::size_t span : (*sides[region])[side]) total += counts[span];
        text += (side ? "," : "") + std::to_string(static_cast<long long>((*sides[region])[side].size())) +
                ":" + total.to_string();
      }
      std::fprintf(stderr, " side_len_sum=%s agree=%s\n", text.c_str(),
                   !fromCorners ? "NA" : (*fromCorners == *sides[region] ? "SAME" : "DIFF"));
    }
  };
  trial_side_sums("before");
  for (const auto &regions : groups) {
    const bool violated = std::any_of(
        regions.begin(), regions.end(), [&](std::size_t region) {
          return sides[region] &&
                 (side_sum(region, 0) != side_sum(region, 2) ||
                  side_sum(region, 1) != side_sum(region, 3));
        });
    if (!violated) continue;

    std::set<std::size_t> spanSet;
    for (const std::size_t region : regions) {
      spanSet.insert(walks[region].begin(), walks[region].end());
    }
    std::vector<std::size_t> spans(spanSet.begin(), spanSet.end());
    std::sort(spans.begin(), spans.end(), [&](std::size_t a, std::size_t b) {
      return arcOfSpan[a] < arcOfSpan[b];
    });

    BaselineConformitySideBalanceReceipt receipt;
    for (const std::size_t region : regions) {
      receipt.regions.push_back(problem.regions[region]);
      if (sides[region]) receipt.fourSidedRegions.push_back(problem.regions[region]);
    }
    for (const std::size_t span : spans) receipt.spans.push_back(problem.spans[span].id);
    EInt before(0);
    for (const std::size_t span : spans) {
      before += (counts[span] - problem.preferred[span]).abs();
    }
    receipt.deviationBefore = before;
    receipt.deviationAfter = before;
    receipt.sumOfSquaredChanges = EInt(0);

    // Isolated strips and shared strips without sides are unsupported here. A
    // shared strip with sides is solved as a sum of spans like any other region.
    if (!stripRegions) {
      stripRegions.emplace();
      for (const auto &strip : find_periodic_strips(problem)) {
        if (strip.rimsIsolated || !sides[strip.region]) stripRegions->insert(strip.region);
      }
    }
    bool stripped = false;
    for (const std::size_t region : regions) {
      stripped = stripped || stripRegions->count(region) != 0U;
    }
    if (problem.chained) {
      receipt.outcome = Outcome::UnsupportedChain;
    } else if (stripped) {
      receipt.outcome = Outcome::UnsupportedPeriodicStrip;
    } else {
      std::map<std::size_t, std::size_t> local;
      for (std::size_t i = 0U; i < spans.size(); ++i) local[spans[i]] = i;
      SideBalanceSystem system;
      system.ends.assign(spans.size(), {});
      for (const std::size_t span : spans) system.preferred.push_back(problem.preferred[span]);
      for (const std::size_t region : regions) {
        if (sides[region]) {
          const std::size_t horizontal = system.rowCount++;
          const std::size_t vertical = system.rowCount++;
          for (std::size_t side = 0U; side < 4U; ++side) {
            const std::size_t row = side % 2U == 0U ? horizontal : vertical;
            const int sign = side < 2U ? 1 : -1;
            for (const std::size_t span : (*sides[region])[side]) {
              system.ends[local.at(span)].push_back({row, sign});
            }
          }
        } else {
          const std::size_t row = system.rowCount++;
          system.evenRows.push_back(row);
          for (const std::size_t span : walks[region]) {
            system.ends[local.at(span)].push_back({row, 1});
          }
        }
      }
      const SideSolve solved = solve_side_balance(system);
      switch (solved.status) {
        case SideSolveStatus::Solved:
          for (std::size_t i = 0U; i < spans.size(); ++i) {
            counts[spans[i]] = solved.counts[i];
          }
          receipt.outcome = Outcome::Solved;
          receipt.deviationAfter = solved.deviation;
          receipt.sumOfSquaredChanges = solved.sumOfSquaredChanges;
          outcome.deviationDelta += solved.deviation - before;
          break;
        case SideSolveStatus::WorkLimit:
        case SideSolveStatus::Infeasible:
        case SideSolveStatus::Failed:
          receipt.outcome = global_conformity_baseline_detail::side_balance_outcome(solved.status);
          break;
      }
    }
    outcome.receipts.push_back(std::move(receipt));
  }
  trial_side_sums("after");
  return outcome;
}

std::uint64_t semantic_digest(
    const GlobalTopologyPlan &topology,
    const std::vector<ConformityScheduleEntry> &schedule,
    const std::vector<BaselineConformityIncidence> &incidences,
    const GlobalConformityBaselineCertificate &certificate) {
  std::uint64_t hash = kFnvOffset;
  hash_string(hash, "GlobalConformityBaselinePlan-v1");
  hash_u64(hash, topology.source_digest());
  hash_u64(hash, topology.network_digest());
  hash_u64(hash, topology.cut_graph_digest());
  hash_u64(hash, topology.semantic_digest());
  hash_u64(hash, certificate.targetMetricDigest);
  hash_u64(hash, certificate.normalizedProblemDigest);
  hash_u64(hash, static_cast<std::uint64_t>(schedule.size()));
  for (const auto &entry : schedule) {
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
  hash_u64(hash, static_cast<std::uint64_t>(incidences.size()));
  for (const auto &incidence : incidences) hash_incidence(hash, incidence);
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

} // namespace

namespace global_conformity_baseline_detail {

std::optional<std::array<std::vector<std::size_t>, 4>> four_sides_from_corners(
    const std::vector<std::size_t> &walk, const std::vector<std::size_t> &walkOrdinals,
    const BaselineRegionCorners *facts) {
  return corner_sides(walk, walkOrdinals, facts);
}

} // namespace global_conformity_baseline_detail

GlobalConformityBaselineBuildResult build_global_conformity_baseline(
    const GlobalTopologyPlan &topology,
    const GlobalConformityBaselineInput &input,
    const FieldAlignedCurveNetwork *network) {
  try {
    auto normalizedResult = normalize_baseline(topology, input);
    if (const auto *error =
            std::get_if<GlobalConformityPlanError>(&normalizedResult)) {
      return GlobalConformityBaselineBuildResult(*error);
    }
    auto problem =
        std::get<NormalizedBaselineProblem>(std::move(normalizedResult));

    GlobalConformityBaselineCertificate certificate;
    certificate.work.spanCount = problem.spans.size();
    certificate.work.parityVertexCount = problem.graph.vertexCount;
    certificate.work.parityEdgeCount = problem.graph.edges.size();

    ParityFixedChoices fixed(problem.spans.size(), -1);
    MinimumTJoinWorkEvidence initialWork;
    const auto minimum =
        global_conformity_baseline_detail::minimum_t_join_cardinality(
            problem.graph, fixed, &initialWork);
    certificate.work.tJoinInvocations.push_back(make_t_join_work_receipt(
        BaselineConformityWorkPhase::Producer,
        BaselineConformityTJoinPurpose::InitialOptimum, std::nullopt, 0U,
        initialWork));
    if (!minimum) {
      return GlobalConformityBaselineBuildResult(make_error(
          GlobalConformityPlanErrorCode::ExactMatchingFailed,
          "well-formed baseline parity graph lacked its constructive T-join"));
    }

    certificate.sourceDigest = topology.source_digest();
    certificate.networkDigest = topology.network_digest();
    certificate.cutGraphDigest = topology.cut_graph_digest();
    certificate.topologyPlanDigest = topology.semantic_digest();
    certificate.targetMetricDigest = problem.targetMetricDigest;
    certificate.normalizedProblemDigest = problem.normalizedProblemDigest;
    certificate.minimumFlipCount = *minimum;
    certificate.components = problem.componentReceipts;
    for (std::size_t region = 0U; region < problem.regions.size(); ++region) {
      if (problem.graph.demand[region]) {
        certificate.demandedVertices.push_back(
            {problem.regions[region], std::nullopt});
      }
    }
    std::size_t exteriorVertex = problem.regions.size();
    for (const auto &component : problem.componentReceipts) {
      if (!component.hasExterior) continue;
      if (problem.graph.demand[exteriorVertex]) {
        certificate.demandedVertices.push_back(
            {std::nullopt, component.componentOrdinal});
      }
      ++exteriorVertex;
    }

    std::vector<bool> selectedFlip(problem.spans.size(), false);
    for (std::size_t span = 0U; span < problem.spans.size(); ++span) {
      const bool smallerRequiresFlip = problem.preferred[span] > EInt(1);
      fixed[span] = smallerRequiresFlip ? 1 : 0;
      MinimumTJoinWorkEvidence trialWork;
      const auto trial =
          global_conformity_baseline_detail::minimum_t_join_cardinality(
              problem.graph, fixed, &trialWork);
      certificate.work.tJoinInvocations.push_back(make_t_join_work_receipt(
          BaselineConformityWorkPhase::Producer,
          BaselineConformityTJoinPurpose::TrialPrefix, problem.spans[span].id,
          span + 1U, trialWork));
      const bool keepTrial = trial && *trial == *minimum;
      if (!keepTrial) fixed[span] = smallerRequiresFlip ? 0 : 1;
      MinimumTJoinWorkEvidence selectedWork;
      const auto selected =
          global_conformity_baseline_detail::minimum_t_join_cardinality(
              problem.graph, fixed, &selectedWork);
      certificate.work.tJoinInvocations.push_back(make_t_join_work_receipt(
          BaselineConformityWorkPhase::Producer,
          BaselineConformityTJoinPurpose::SelectedPrefix, problem.spans[span].id,
          span + 1U, selectedWork));
      if (!selected || *selected != *minimum) {
        return GlobalConformityBaselineBuildResult(make_error(
            GlobalConformityPlanErrorCode::ExactMatchingFailed,
            "canonical baseline lex-prefix refinement lost the primary optimum"));
      }
      selectedFlip[span] = fixed[span] == 1;
      certificate.lexReceipts.push_back(
          {problem.spans[span].id, smallerRequiresFlip, trial.has_value(), trial,
           selectedFlip[span], *selected});
    }

    std::vector<EInt> counts(problem.spans.size());
    for (std::size_t span = 0U; span < problem.spans.size(); ++span) {
      counts[span] = !selectedFlip[span]
                         ? problem.preferred[span]
                         : (problem.preferred[span] > EInt(1)
                                ? problem.preferred[span] - EInt(1)
                                : EInt(2));
    }
    const auto sideRepairs = repair_periodic_strips(problem, counts);
    certificate.sideRepairs = sideRepairs.receipts;
    certificate.uncoveredSideStrips = sideRepairs.uncoveredSideStrips;
    const auto sideBalances = balance_violated_side_groups(problem, counts);
    certificate.sideBalances = sideBalances.receipts;

    std::vector<ConformityScheduleEntry> schedule;
    schedule.reserve(problem.spans.size());
    certificate.spanParity.reserve(problem.spans.size());
    for (std::size_t span = 0U; span < problem.spans.size(); ++span) {
      const EInt &count = counts[span];
      schedule.push_back({problem.spans[span].id, problem.preferred[span], count,
                          problem.spans[span].supportPieces});
      certificate.spanParity.push_back(
          {problem.spans[span].id,
           problem.preferred[span] % EInt(2) != EInt(0),
           selectedFlip[span]});
      if (selectedFlip[span]) {
        certificate.selectedFlips.push_back(problem.spans[span].id);
      }
      certificate.objective.primaryDeviation +=
          (count - problem.preferred[span]).abs();
      certificate.objective.canonicalCounts.push_back(count);
    }

    std::map<ConformitySpanId, std::size_t> spanIndex;
    for (std::size_t span = 0U; span < problem.spans.size(); ++span) {
      spanIndex.emplace(problem.spans[span].id, span);
    }
    certificate.regions.reserve(problem.regions.size());
    for (std::size_t region = 0U; region < problem.regions.size(); ++region) {
      EInt boundaryCount(0);
      for (const auto &incidence : problem.incidences) {
        if (incidence.id.region != problem.regions[region]) continue;
        boundaryCount += schedule[spanIndex.at(incidence.span)].count;
      }
      certificate.regions.push_back(
          {problem.regions[region], problem.preferredResidual[region],
           boundaryCount, boundaryCount % EInt(2) == EInt(0)});
    }

    // The parity optimum, less what the side rule replaced, plus what the rule
    // costs: equal to the parity optimum when no strip was repaired.
    const EInt expectedDeviation = certificate.minimumFlipCount -
                                   sideRepairs.replacedParityDeviation +
                                   sideRepairs.sideDeviationBound +
                                   sideBalances.deviationDelta;
    if (certificate.objective.primaryDeviation != expectedDeviation ||
        std::any_of(certificate.regions.begin(), certificate.regions.end(),
                    [](const auto &region) { return !region.finalParityEven; })) {
      return GlobalConformityBaselineBuildResult(make_error(
          GlobalConformityPlanErrorCode::ExactValidationFailed,
          "baseline schedule violates exact parity/objective identity"));
    }

    certificate.work.producerTJoinInvocationCount =
        certificate.work.tJoinInvocations.size();
    const auto producerInvocations = certificate.work.tJoinInvocations;
    for (auto receipt : producerInvocations) {
      receipt.phase = BaselineConformityWorkPhase::Validator;
      certificate.work.tJoinInvocations.push_back(std::move(receipt));
    }
    certificate.work.validatorTJoinInvocationCount =
        certificate.work.tJoinInvocations.size() -
        certificate.work.producerTJoinInvocationCount;
    certificate.work.aggregateTJoinInvocationCount =
        certificate.work.tJoinInvocations.size();
    certificate.work.retryResetCount = 0U;
    certificate.work.producerInitialOptimumPending = false;
    certificate.work.producerRemainingCanonicalSpanDecisions = 0U;
    certificate.work.validatorInitialOptimumPending = false;
    certificate.work.validatorRemainingCanonicalSpanDecisions = 0U;

    for (const auto &preferred : problem.preferred) {
      observe_bits(certificate.exactWidths.preferredCountBits, preferred);
    }
    for (const auto &entry : schedule) {
      observe_bits(certificate.exactWidths.scheduledCountBits, entry.count);
    }
    observe_bits(certificate.exactWidths.minimumFlipCountBits,
                 certificate.minimumFlipCount);
    for (const auto &receipt : certificate.lexReceipts) {
      if (receipt.trialMinimumFlipCount) {
        observe_bits(certificate.exactWidths.lexMinimumCountBits,
                     *receipt.trialMinimumFlipCount);
      }
      observe_bits(certificate.exactWidths.lexMinimumCountBits,
                   receipt.selectedMinimumFlipCount);
    }
    for (const auto &region : certificate.regions) {
      observe_bits(certificate.exactWidths.regionBoundaryCountBits,
                   region.finalBoundaryCount);
    }
    for (const auto &receipt : certificate.work.tJoinInvocations) {
      certificate.exactWidths.matchingDistanceBits =
          std::max(certificate.exactWidths.matchingDistanceBits,
                   receipt.maximumMatchingDistanceBitWidth);
    }
    observe_compact_breakpoint_widths(certificate.exactWidths, schedule,
                                      problem.metricRuns);
    finalize_exact_widths(certificate.exactWidths);

    const auto digest = semantic_digest(topology, schedule, problem.incidences,
                                        certificate);
    GlobalConformityBaselinePlan plan(std::move(schedule),
                                      std::move(problem.incidences),
                                      std::move(certificate), digest,
                                      std::move(problem.metricRuns),
                                      std::move(problem.arcBindings));
    const auto validated = validate_global_conformity_baseline(topology, input, plan, network);
    return validated ? GlobalConformityBaselineBuildResult(std::move(plan))
                     : validated;
  } catch (const std::exception &exception) {
    return GlobalConformityBaselineBuildResult(make_error(
        GlobalConformityPlanErrorCode::ExactValidationFailed, exception.what()));
  }
}

const ConformityScheduleEntry *GlobalConformityBaselinePlan::find_schedule(
    ConformitySpanId span) const noexcept {
  const auto found = std::lower_bound(
      schedule_.begin(), schedule_.end(), span,
      [](const auto &entry, const auto &value) { return entry.span < value; });
  return found != schedule_.end() && found->span == span ? &*found : nullptr;
}

std::optional<ConformityBreakpointLocation>
GlobalConformityBaselinePlan::breakpoint_location(
    ConformitySpanId span, const EInt &exactOrdinal) const {
  const auto *entry = find_schedule(span);
  if (entry == nullptr) return std::nullopt;
  const auto index = static_cast<std::size_t>(entry - schedule_.data());
  if (index >= metricRuns_.size()) return std::nullopt;
  return global_conformity_baseline_detail::derive_metric_breakpoint_location(
      span, entry->supportPieces.size(), metricRuns_[index], entry->count,
      exactOrdinal);
}

std::optional<std::vector<ConformityBreakpointLocation>>
GlobalConformityBaselinePlan::breakpoint_locations(ConformitySpanId span) const {
  const auto *entry = find_schedule(span);
  if (entry == nullptr) return std::nullopt;
  const auto index = static_cast<std::size_t>(entry - schedule_.data());
  if (index >= metricRuns_.size()) return std::nullopt;
  return global_conformity_baseline_detail::derive_metric_breakpoint_locations(
      span, entry->supportPieces.size(), metricRuns_[index], entry->count);
}

namespace {

// `point` in `face`'s barycentric coordinates, in the order of
// face.vertices(); nothing unless the point lies on the closed face.
std::optional<std::array<authority::FieldExactRational, 3>>
face_barycentric_of(const authority::ExactSourcePoint &point,
                    const authority::SourceFaceTopologyKey &face) {
  const auto zero = authority::FieldExactRational::from_integer(0);
  const auto one = authority::FieldExactRational::from_integer(1);
  const auto &vertices = face.vertices();
  const auto corner = [&](const authority::SourceVertexId vertex)
      -> std::optional<std::size_t> {
    const auto found = std::find(vertices.begin(), vertices.end(), vertex);
    if (found == vertices.end()) return std::nullopt;
    return static_cast<std::size_t>(std::distance(vertices.begin(), found));
  };
  std::array<authority::FieldExactRational, 3> barycentric{zero, zero, zero};
  if (const auto *vertex = std::get_if<authority::SourceVertexId>(&point)) {
    const auto index = corner(*vertex);
    if (!index) return std::nullopt;
    barycentric[*index] = one;
    return barycentric;
  }
  if (const auto *edgePoint = std::get_if<authority::ExactSourceEdgePoint>(&point)) {
    const auto first = corner(edgePoint->edge.first());
    const auto second = corner(edgePoint->edge.second());
    if (!first || !second) return std::nullopt;
    barycentric[*first] = one - edgePoint->parameter;
    barycentric[*second] = edgePoint->parameter;
    return barycentric;
  }
  const auto &facePoint = std::get<authority::ExactSourceFacePoint>(point);
  if (facePoint.face != face) return std::nullopt;
  return facePoint.barycentric;
}

// `point`'s parameter on `edge`, 0 at edge.first() and 1 at edge.second().
std::optional<authority::FieldExactRational>
edge_parameter_of(const authority::ExactSourcePoint &point,
                  const authority::SourceEdgeTopologyKey &edge) {
  if (const auto *vertex = std::get_if<authority::SourceVertexId>(&point)) {
    if (*vertex == edge.first()) return authority::FieldExactRational::from_integer(0);
    if (*vertex == edge.second()) return authority::FieldExactRational::from_integer(1);
    return std::nullopt;
  }
  const auto *edgePoint = std::get_if<authority::ExactSourceEdgePoint>(&point);
  if (edgePoint == nullptr || edgePoint->edge != edge) return std::nullopt;
  return edgePoint->parameter;
}

} // namespace

const char *breakpoint_source_point_failure_reason_name(
    const BreakpointSourcePointFailureReason reason) noexcept {
  switch (reason) {
  case BreakpointSourcePointFailureReason::SpanNotScheduled:
    return "span-not-scheduled";
  case BreakpointSourcePointFailureReason::OrdinalOutOfRange:
    return "ordinal-out-of-range";
  case BreakpointSourcePointFailureReason::SupportPieceUnreadable:
    return "support-piece-unreadable";
  }
  return "unknown";
}

BreakpointSourcePointResult
breakpoint_source_point(const std::vector<ConformitySupportPiece> &support,
                        const ConformityBreakpointLocation &location) {
  constexpr auto unreadable = BreakpointSourcePointFailureReason::SupportPieceUnreadable;
  if (location.supportPieceIndex >= support.size()) return unreadable;
  const auto fraction = authority::FieldExactRational::from_exact_fraction(
      location.localNumerator, location.localDenominator);
  const auto zero = authority::FieldExactRational::from_integer(0);
  const auto one = authority::FieldExactRational::from_integer(1);
  if (!fraction || *fraction < zero || *fraction > one) return unreadable;
  const ConformitySupportPiece &piece = support[location.supportPieceIndex];
  if (const auto *face =
          std::get_if<authority::SourceFaceInteriorSupport>(&piece.carrier)) {
    const auto first = face_barycentric_of(piece.first, face->face);
    const auto second = face_barycentric_of(piece.second, face->face);
    if (!first || !second) return unreadable;
    std::array<authority::FieldExactRational, 3> barycentric{zero, zero, zero};
    for (std::size_t corner = 0U; corner < 3U; ++corner) {
      barycentric[corner] =
          (*first)[corner] + *fraction * ((*second)[corner] - (*first)[corner]);
    }
    const auto point =
        authority::canonical_exact_source_face_point(face->face, barycentric);
    if (!point) return unreadable;
    return point.value();
  }
  if (const auto *edge = std::get_if<authority::SourceEdgeSupport>(&piece.carrier)) {
    const auto first = edge_parameter_of(piece.first, edge->edge);
    const auto second = edge_parameter_of(piece.second, edge->edge);
    if (!first || !second) return unreadable;
    const auto point = authority::canonical_exact_source_edge_point(
        edge->edge, *first + *fraction * (*second - *first));
    if (!point) return unreadable;
    return point.value();
  }
  return unreadable;
}

BreakpointSourcePointResult
breakpoint_source_point(const GlobalConformityBaselinePlan &baseline,
                        const ConformitySpanId span, const EInt &exactOrdinal) {
  const ConformityScheduleEntry *entry = baseline.find_schedule(span);
  if (entry == nullptr) return BreakpointSourcePointFailureReason::SpanNotScheduled;
  if (exactOrdinal < EInt(0) || exactOrdinal > entry->count) {
    return BreakpointSourcePointFailureReason::OrdinalOutOfRange;
  }
  const auto location = baseline.breakpoint_location(span, exactOrdinal);
  if (!location) return BreakpointSourcePointFailureReason::SupportPieceUnreadable;
  return breakpoint_source_point(entry->supportPieces, *location);
}

const BaselineConformityArcBinding *
GlobalConformityBaselinePlan::find_arc_binding(
    authority::NetworkArcId arc) const noexcept {
  const auto found = arcBindings_.find(arc);
  return found != arcBindings_.end() ? &found->second : nullptr;
}

std::optional<GlobalConformityBaselineInput>
make_chained_global_conformity_baseline_input(
    const Eigen::MatrixXd &sourceVertices, const Eigen::VectorXd &targetSize,
    const GlobalTopologyPlan &topology, const FieldAlignedCurveNetwork &network,
    const std::vector<AdaptiveFeatureCurve> &featureCurves,
    const std::vector<authority::SourceVertexId> &fieldCornerVertices) {
  const auto chains =
      global_conformity_baseline_detail::derive_mandatory_chain_partition(
          topology.arcs(), topology.rotation_system(), network.mandatory_edges(),
          global_conformity_baseline_detail::derive_mandatory_chain_stop_nodes(
              network.nodes(), network.singularity_ports(),
              network.mandatory_edges(), featureCurves, fieldCornerVertices));
  if (!chains) return std::nullopt;
  GlobalConformityBaselineInput input;
  input.sourceVertices = sourceVertices;
  input.targetSize = targetSize;
  input.spans.reserve(chains->size());
  for (const auto &chain : *chains) {
    const auto span = ConformitySpanId::from_network_arc(chain.arcs.front().arc);
    if (chain.arcs.size() == 1U) {
      input.spans.push_back(
          {span, topology.find_arc(chain.arcs.front().arc)->sourcePath});
      continue;
    }
    auto support =
        global_conformity_baseline_detail::derive_mandatory_chain_support(
            chain, topology.arcs());
    if (!support) return std::nullopt;
    input.spans.push_back({span, std::move(*support)});
    input.chains.push_back(chain.arcs);
  }
  return input;
}

GlobalConformityBaselineValidationCandidate
GlobalConformityBaselinePlan::validation_candidate() const {
  return {schedule_, incidences_, certificate_, semanticDigest_};
}

const char *region_boundary_schedule_failure_reason_name(
    RegionBoundaryScheduleFailureReason reason) noexcept {
  switch (reason) {
  case RegionBoundaryScheduleFailureReason::TopologyPlanMismatch:
    return "topology-plan-mismatch";
  case RegionBoundaryScheduleFailureReason::ArcNotScheduled:
    return "arc-not-scheduled";
  case RegionBoundaryScheduleFailureReason::IncidenceNotFound:
    return "incidence-not-found";
  }
  return "unknown";
}

RegionBoundaryScheduleResult
build_region_boundary_schedules(const GlobalTopologyPlan &topology,
                                const GlobalConformityBaselinePlan &baseline) {
  using Reason = RegionBoundaryScheduleFailureReason;
  if (baseline.topology_plan_digest() != topology.semantic_digest()) {
    return RegionBoundaryScheduleFailure{Reason::TopologyPlanMismatch,
                                         std::nullopt, std::nullopt};
  }
  std::map<ConformityBoundaryIncidenceId, const BaselineConformityIncidence *>
      incidences;
  for (const BaselineConformityIncidence &incidence : baseline.incidences()) {
    incidences.emplace(incidence.id, &incidence);
  }
  std::vector<RegionBoundarySchedule> schedules;
  schedules.reserve(topology.regions().size());
  for (const GlobalTopologyRegion &region : topology.regions()) {
    RegionBoundarySchedule schedule{region.id, {}, EInt(0)};
    std::set<std::size_t> countedIncidences;
    const std::size_t walkSize = region.boundary.size();
    for (std::size_t ordinal = 0U; ordinal < walkSize; ++ordinal) {
      const GlobalTopologyOrientedArc &oriented = region.boundary[ordinal];
      const GlobalTopologyArc *arc = topology.find_arc(oriented.arc);
      const BaselineConformityArcBinding *binding =
          arc != nullptr ? baseline.find_arc_binding(arc->id) : nullptr;
      const ConformityScheduleEntry *entry =
          binding != nullptr ? baseline.find_schedule(binding->span) : nullptr;
      if (entry == nullptr) {
        return RegionBoundaryScheduleFailure{Reason::ArcNotScheduled, region.id,
                                             ordinal};
      }
      // D5 (RA-219): the arc's path, in its chain orientation, is the slice of
      // the span's support that starts at the binding's first support piece.
      const authority::ExactSourcePath path =
          authority::exact_source_path_for_orientation(arc->sourcePath,
                                                       binding->orientation);
      const auto &support = entry->supportPieces;
      if (binding->firstSupportPiece > support.size() ||
          path.size() > support.size() - binding->firstSupportPiece ||
          !std::equal(path.begin(), path.end(),
                      support.begin() + static_cast<std::ptrdiff_t>(
                                            binding->firstSupportPiece))) {
        return RegionBoundaryScheduleFailure{Reason::ArcNotScheduled, region.id,
                                             ordinal};
      }
      // D5 (RA-220): a span's incidence is read at its identifying arc, which
      // the walk meets chainOrdinal arcs before this one when it follows the
      // chain and as many after it otherwise.
      if (binding->chainOrdinal >= walkSize) {
        return RegionBoundaryScheduleFailure{Reason::IncidenceNotFound,
                                             region.id, ordinal};
      }
      const bool alongSpan = oriented.orientation == binding->orientation;
      const ConformityBoundaryIncidenceId incidenceId{
          region.id, (alongSpan ? ordinal + walkSize - binding->chainOrdinal
                                : ordinal + binding->chainOrdinal) %
                         walkSize};
      const auto found = incidences.find(incidenceId);
      if (found == incidences.end() || found->second->span != binding->span ||
          found->second->orientation != (alongSpan
                                             ? authority::Orientation::Forward
                                             : authority::Orientation::Reverse)) {
        return RegionBoundaryScheduleFailure{Reason::IncidenceNotFound,
                                             region.id, ordinal};
      }
      if (countedIncidences
              .insert(incidenceId.canonicalBoundaryOccurrenceOrdinal)
              .second) {
        schedule.boundaryCount += entry->count;
      }
      const bool forward = oriented.orientation == authority::Orientation::Forward;
      schedule.sides.push_back(RegionBoundaryScheduleSide{
          oriented, forward ? arc->firstNode : arc->secondNode,
          forward ? arc->secondNode : arc->firstNode, binding->span,
          incidenceId, binding->chainOrdinal, alongSpan, entry->count});
    }
    schedules.push_back(std::move(schedule));
  }
  return schedules;
}

} // namespace directional::geometry
