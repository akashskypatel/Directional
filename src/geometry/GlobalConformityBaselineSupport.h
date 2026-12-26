#pragma once

#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <set>
#include <vector>

#include <Eigen/Core>
#include "GlobalConformityExactSolver.h"
#include <directional/geometry/AdaptiveFeatureMap.h>
#include <directional/geometry/GlobalConformityBaseline.h>
#include <directional/geometry/GlobalConformityPlan.h>

namespace directional::geometry::global_conformity_baseline_detail {

[[nodiscard]] std::optional<EInt> derive_preferred_count_exact(
    const ConformitySpanInput &span, const Eigen::MatrixXd &sourceVertices,
    const Eigen::VectorXd &targetSize);

// D7 preferred count (RA-216): the rounded integral of rho = 1/h along the
// span's physical path, independent of how the path is split into pieces.
// It is the scheduler's objective: derive_preferred_count_exact delegates here.
[[nodiscard]] std::optional<EInt> derive_partition_stable_preferred_count_exact(
    const ConformitySpanInput &span, const Eigen::MatrixXd &sourceVertices,
    const Eigen::VectorXd &targetSize);

// D7 runs (RA-217): the maximal straight runs that the D7 count integrates
// over. The count and breakpoint placement are both derived from them.
[[nodiscard]] std::optional<std::vector<BaselineConformityMetricRun>>
derive_partition_stable_metric_runs(const ConformitySpanInput &span,
                                    const Eigen::MatrixXd &sourceVertices,
                                    const Eigen::VectorXd &targetSize);

// D7b breakpoint `ordinal` of `count` (RA-217): runs share the ordinals by
// metric and each run spaces its share linearly in length. A single-piece
// span keeps the unreduced fraction (ordinal, count).
[[nodiscard]] std::optional<ConformityBreakpointLocation>
derive_metric_breakpoint_location(
    ConformitySpanId span, std::size_t pieceCount,
    const std::vector<BaselineConformityMetricRun> &runs, const EInt &count,
    const EInt &ordinal);

// O37: every breakpoint 0..count of the span, equal to calling
// derive_metric_breakpoint_location for each ordinal, with the run weights
// computed once.
[[nodiscard]] std::optional<std::vector<ConformityBreakpointLocation>>
derive_metric_breakpoint_locations(
    ConformitySpanId span, std::size_t pieceCount,
    const std::vector<BaselineConformityMetricRun> &runs, const EInt &count);

// D5 maximal Mandatory chain (RA-218): consecutive oriented A2b arcs, each
// starting at the node where the previous one ends.
struct BaselineMandatoryChain {
  std::vector<GlobalTopologyOrientedArc> arcs;
  bool operator==(const BaselineMandatoryChain &) const = default;
};

// D5 partition (RA-218): every A2b arc in exactly one chain. Two Mandatory
// arcs join at a node outside stopNodes whose rotation holds exactly those two
// arcs, when their network edges lie on one hard rail. Other arcs, and the arcs
// of a join cycle with no stop, stay single. A chain reads from its lower-id
// end; chains are ordered by first arc.
[[nodiscard]] std::optional<std::vector<BaselineMandatoryChain>>
derive_mandatory_chain_partition(
    const std::vector<GlobalTopologyArc> &arcs,
    const std::vector<GlobalTopologyNodeRotation> &rotations,
    const std::vector<FieldAlignedMandatoryEdge> &mandatoryEdges,
    const std::set<authority::NetworkNodeId> &stopNodes);

// D5 chain support (RA-218): the arcs' exact paths in chain orientation.
// `arcs` is sorted by id, as A2b publishes it.
[[nodiscard]] std::optional<std::vector<ConformitySupportPiece>>
derive_mandatory_chain_support(const BaselineMandatoryChain &chain,
                               const std::vector<GlobalTopologyArc> &arcs);

// D5 stop nodes (RA-219): the nodes where a chain ends whatever their
// rotation. They are the singularity-port nodes, the nodes on a corner or
// junction vertex of an upstream feature curve, the nodes on a boundary field
// corner (RA-224), and both ends of every hard-feature edge, so only
// source-boundary rails join.
[[nodiscard]] std::set<authority::NetworkNodeId>
derive_mandatory_chain_stop_nodes(
    const std::vector<FieldAlignedCurveNetworkNode> &nodes,
    const std::vector<FieldAlignedSingularityPort> &ports,
    const std::vector<FieldAlignedMandatoryEdge> &mandatoryEdges,
    const std::vector<AdaptiveFeatureCurve> &curves,
    const std::vector<authority::SourceVertexId> &fieldCornerVertices = {});

// D5 arc bindings (RA-219): the span that schedules each A2b arc. A span
// without a chain covers only its identifying arc. Returns nothing unless the
// spans and chains cover every A2b arc exactly once, each chain is led by a
// span's identifying arc, and each chain is a path of Mandatory arcs through
// nodes with exactly two incidences. Rails and stops are the caller's.
[[nodiscard]] std::optional<
    std::map<authority::NetworkArcId, BaselineConformityArcBinding>>
derive_span_arc_bindings(
    const std::vector<GlobalTopologyArc> &arcs,
    const std::vector<GlobalTopologyNodeRotation> &rotations,
    const std::vector<ConformitySpanInput> &spans,
    const std::vector<std::vector<GlobalTopologyOrientedArc>> &chains);

[[nodiscard]] std::uint64_t
exact_target_metric_digest(const Eigen::VectorXd &targetSize);

[[nodiscard]] EInt exact_from_size(std::size_t value);

/** One connected group's exact side system over its local spans: rows are the side
 *  rows of its four-sided regions and one even-total row per other region. */
struct SideBalanceSystem {
  std::size_t rowCount = 0U;
  std::vector<EInt> preferred;
  std::vector<std::vector<global_conformity_detail::SolverIncidenceEnd>> ends;
  std::vector<std::size_t> evenRows;
};

enum class SideSolveStatus : std::uint8_t { Solved, Infeasible, WorkLimit, Failed };

struct SideSolve {
  SideSolveStatus status = SideSolveStatus::Failed;
  std::vector<EInt> counts;
  EInt deviation;
  EInt sumOfSquaredChanges;
};

// Groups above this many spans are refused as WorkLimit before any solve. Measured on the
// development machine, the slowest synthetic family takes about 2 s at this size.
inline constexpr std::size_t kSideBalanceMaxSpans = 300U;

// Receipt outcome of a side solve. A failed solve is an internal fault, not an infeasible balance.
inline BaselineConformitySideBalanceOutcome side_balance_outcome(SideSolveStatus status) {
  switch (status) {
    case SideSolveStatus::Solved:
      return BaselineConformitySideBalanceOutcome::Solved;
    case SideSolveStatus::Infeasible:
      return BaselineConformitySideBalanceOutcome::Infeasible;
    case SideSolveStatus::WorkLimit:
      return BaselineConformitySideBalanceOutcome::WorkLimit;
    case SideSolveStatus::Failed:
      return BaselineConformitySideBalanceOutcome::SolverFailure;
  }
  return BaselineConformitySideBalanceOutcome::SolverFailure;
}

/** The least total deviation, then the least sum of squared changes, then the lexicographically least
 *  counts in ascending span order: one exact solve with the squared objective. */
SideSolve solve_side_balance(const SideBalanceSystem &system);

} // namespace directional::geometry::global_conformity_baseline_detail
