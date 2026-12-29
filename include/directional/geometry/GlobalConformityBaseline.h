// This file is part of Directional, a library for directional field processing.
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#pragma once
#ifndef DIRECTIONAL_GEOMETRY_GLOBAL_CONFORMITY_BASELINE_H
#define DIRECTIONAL_GEOMETRY_GLOBAL_CONFORMITY_BASELINE_H

#include <array>
#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <set>
#include <utility>
#include <variant>
#include <vector>

#include <Eigen/Core>
#include <directional/geometry/GlobalConformityPlan.h>

namespace directional::geometry {

class FieldAlignedCurveNetwork;
struct AdaptiveFeatureCurve;

/** Family/sign-free occurrence of one A2b span in one region boundary walk. */
struct BaselineConformityIncidence {
  ConformityBoundaryIncidenceId id;
  ConformitySpanId span;
  authority::Orientation orientation = authority::Orientation::Forward;

  auto operator<=>(const BaselineConformityIncidence &) const = default;
};

struct BaselineConformitySpanParityReceipt {
  ConformitySpanId span;
  bool preferredOdd = false;
  bool selectedFlip = false;

  bool operator==(const BaselineConformitySpanParityReceipt &) const = default;
};

struct BaselineConformityRegionReceipt {
  authority::NetworkRegionId region;
  bool preferredResidualOdd = false;
  EInt finalBoundaryCount;
  bool finalParityEven = false;

  bool operator==(const BaselineConformityRegionReceipt &) const = default;
};

struct BaselineConformityComponentReceipt {
  std::size_t componentOrdinal = 0U;
  std::vector<authority::NetworkRegionId> regions;
  std::vector<ConformitySpanId> terminalSpans;
  bool hasExterior = false;
  bool exteriorDemandOdd = false;

  bool operator==(const BaselineConformityComponentReceipt &) const = default;
};

struct BaselineConformityDemandVertex {
  std::optional<authority::NetworkRegionId> region;
  std::optional<std::size_t> exteriorComponentOrdinal;

  bool operator==(const BaselineConformityDemandVertex &) const = default;
};

struct BaselineConformityLexReceipt {
  ConformitySpanId span;
  bool smallerCountRequiresFlip = false;
  bool trialFeasible = false;
  std::optional<EInt> trialMinimumFlipCount;
  bool selectedFlip = false;
  EInt selectedMinimumFlipCount;

  bool operator==(const BaselineConformityLexReceipt &) const = default;
};

struct BaselineConformityObjectiveValue {
  EInt primaryDeviation;
  std::vector<EInt> canonicalCounts;

  bool operator==(const BaselineConformityObjectiveValue &) const = default;
};

/** One column pair of a periodic strip, with the count the side rule gave both
 *  of its rim spans. */
struct BaselineConformitySideRepairPair {
  ConformitySpanId first;
  ConformitySpanId second;
  EInt firstPreferred;
  EInt secondPreferred;
  EInt count;

  bool operator==(const BaselineConformitySideRepairPair &) const = default;
};

/** A periodic strip whose parity counts left a column pair unequal, so its
 *  rim counts follow the side rule (see GlobalConformityBaselineCertificate). */
struct BaselineConformitySideRepairReceipt {
  authority::NetworkRegionId region;
  std::vector<BaselineConformitySideRepairPair> pairs;

  bool operator==(const BaselineConformitySideRepairReceipt &) const = default;
};

/** Outcome of the side balance for one connected group of regions. */
enum class BaselineConformitySideBalanceOutcome : std::uint8_t {
  /** The least-deviation balance was found; the group's counts are its counts. */
  Solved,
  /** The schedule uses chains, which the side balance does not cover. */
  UnsupportedChain,
  /** The group holds a periodic-strip region, whose counts the strip rule owns. */
  UnsupportedPeriodicStrip,
  /** No schedule balances the group's sides exactly; the counts are kept. */
  Infeasible,
  /** A solver work limit was reached before a schedule; the counts are kept. */
  WorkLimit,
  /** The exact solver failed internally, not as an infeasible balance; the counts are kept. */
  SolverFailure,
};

/** A connected group of regions with an unequal opposite pair of sides under the
 *  counts before the side balance (see GlobalConformityBaselineCertificate). */
struct BaselineConformitySideBalanceReceipt {
  std::vector<authority::NetworkRegionId> regions;
  std::vector<authority::NetworkRegionId> fourSidedRegions;
  /** Spans of the group, in ascending network arc order. */
  std::vector<ConformitySpanId> spans;
  BaselineConformitySideBalanceOutcome outcome =
      BaselineConformitySideBalanceOutcome::Solved;
  /** Sum of |count - preferred| over the group's spans before and after the balance. */
  EInt deviationBefore;
  EInt deviationAfter;
  /** Sum of (count - preferred)^2 over the spans of a solved group; zero otherwise. */
  EInt sumOfSquaredChanges;

  bool operator==(const BaselineConformitySideBalanceReceipt &) const = default;
};

enum class BaselineConformityWorkPhase : std::uint8_t { Producer, Validator };

enum class BaselineConformityTJoinPurpose : std::uint8_t {
  InitialOptimum,
  TrialPrefix,
  SelectedPrefix
};

struct BaselineConformityTJoinWorkReceipt {
  BaselineConformityWorkPhase phase = BaselineConformityWorkPhase::Producer;
  BaselineConformityTJoinPurpose purpose =
      BaselineConformityTJoinPurpose::InitialOptimum;
  std::optional<ConformitySpanId> span;
  std::size_t fixedPrefixLength = 0U;
  std::size_t terminalCount = 0U;
  std::size_t matchingNodeCount = 0U;
  std::size_t matchingEdgeCount = 0U;
  bool matchingExecuted = false;
  std::size_t maximumMatchingDistanceBitWidth = 0U;

  bool operator==(const BaselineConformityTJoinWorkReceipt &) const = default;
};

struct BaselineConformityWorkReceipt {
  std::size_t spanCount = 0U;
  std::size_t parityVertexCount = 0U;
  std::size_t parityEdgeCount = 0U;
  std::size_t producerTJoinInvocationCount = 0U;
  std::size_t validatorTJoinInvocationCount = 0U;
  std::size_t aggregateTJoinInvocationCount = 0U;
  std::vector<BaselineConformityTJoinWorkReceipt> tJoinInvocations;
  std::size_t retryResetCount = 0U;
  bool producerInitialOptimumPending = false;
  std::size_t producerRemainingCanonicalSpanDecisions = 0U;
  bool validatorInitialOptimumPending = false;
  std::size_t validatorRemainingCanonicalSpanDecisions = 0U;

  bool operator==(const BaselineConformityWorkReceipt &) const = default;
};

struct BaselineConformityExactWidthReceipt {
  std::size_t preferredCountBits = 0U;
  std::size_t scheduledCountBits = 0U;
  std::size_t minimumFlipCountBits = 0U;
  std::size_t lexMinimumCountBits = 0U;
  std::size_t regionBoundaryCountBits = 0U;
  std::size_t matchingDistanceBits = 0U;
  std::size_t breakpointOrdinalBits = 0U;
  std::size_t breakpointNumeratorBits = 0U;
  std::size_t breakpointDenominatorBits = 0U;
  std::size_t overallMaximumBits = 0U;

  bool operator==(const BaselineConformityExactWidthReceipt &) const = default;
};

/**
 * One maximal straight run of a span's support, as the D7 count integrates it.
 * Breakpoints are shared across runs by metric and spaced linearly in length
 * within a run (RA-217).
 */
struct BaselineConformityMetricRun {
  std::size_t firstPiece = 0U;
  /** Fraction of the run's length at which each of its pieces starts. */
  std::vector<authority::FieldExactRational> pieceStarts;
  /** Exact square of the run's integral of 1/h. */
  authority::FieldExactRational squaredMetric;

  bool operator==(const BaselineConformityMetricRun &) const = default;
};

/** Exact §17.7 certificate for the family/sign-free production baseline. */
struct GlobalConformityBaselineCertificate {
  std::vector<BaselineConformitySpanParityReceipt> spanParity;
  std::vector<BaselineConformityRegionReceipt> regions;
  std::vector<BaselineConformityComponentReceipt> components;
  std::vector<BaselineConformityDemandVertex> demandedVertices;
  std::vector<ConformitySpanId> selectedFlips;
  std::vector<BaselineConformityLexReceipt> lexReceipts;
  EInt minimumFlipCount;
  BaselineConformityObjectiveValue objective;
  /** Periodic strips whose rims the parity counts left unequal, in region
   *  order. Their rim counts are the side rule's (each pair takes the smaller
   *  of its preferred counts), not the parity mapping's; the parity receipts
   *  above still describe the parity solve the rule replaced. Strips already
   *  balanced by parity are not listed. Unequal strips whose rims other regions
   *  share are not repaired; they are listed in uncoveredSideStrips instead. */
  std::vector<BaselineConformitySideRepairReceipt> sideRepairs;
  /** Periodic strips whose parity counts are unequal and whose rims are shared
   *  with other regions, in region order. The pair rule does not repair them,
   *  so their counts stay the parity mapping's until the side balance, which
   *  solves their group as a sum of spans when the group is violated. Strips
   *  with isolated rims and strips balanced by parity are not listed. */
  std::vector<authority::NetworkRegionId> uncoveredSideStrips;
  /** Connected groups of regions with an unequal opposite pair of sides under the
   *  counts after the periodic-strip rule, in region order. A solved group's counts
   *  are the least total deviation from preferred that balance every four-sided
   *  region exactly, then the least sum of squared changes, then the
   *  lexicographically least counts in ascending network arc order. Other groups
   *  keep their counts and are listed with their outcome. */
  std::vector<BaselineConformitySideBalanceReceipt> sideBalances;
  BaselineConformityWorkReceipt work;
  BaselineConformityExactWidthReceipt exactWidths;
  std::uint64_t sourceDigest = 0U;
  std::uint64_t networkDigest = 0U;
  std::uint64_t cutGraphDigest = 0U;
  std::uint64_t topologyPlanDigest = 0U;
  std::uint64_t targetMetricDigest = 0U;
  std::uint64_t normalizedProblemDigest = 0U;

  bool operator==(const GlobalConformityBaselineCertificate &) const = default;
};

/** D5 binding of one A2b arc to the span that schedules it (RA-219). */
struct BaselineConformityArcBinding {
  ConformitySpanId span;
  /** Ordinal of the arc in the span's chain; the identifying arc is 0. */
  std::size_t chainOrdinal = 0U;
  /** Orientation of the arc along the span's chain. */
  authority::Orientation orientation = authority::Orientation::Forward;
  /** Source-path pieces of the chain's arcs before this one. */
  std::size_t firstSupportPiece = 0U;

  bool operator==(const BaselineConformityArcBinding &) const = default;
};

/**
 * Source vertices at which a rail or rim node is not straight, so the rail
 * reading refuses there. A node is straight when its vertex is in none of the
 * three sets: the field corners of the boundary-following field branch (on
 * each side of every rim and hard-feature edge), the feature corners and
 * junctions of the feature curves, and the singular vertices of the field
 * transport atlas (including those a barrier absorbs and no port carries).
 * Computed once by the pipeline from the field, the feature map and the atlas.
 */
/** SCRATCH TRIAL: one wedge at a boundary vertex: the counter-clockwise wedge from side edge `from`
 *  to side edge `to`, with the region's interior gap in quarter turns (nothing when not whole). */
struct RailSectorFact {
  authority::SourceVertexId vertex;
  authority::SourceEdgeTopologyKey from;
  authority::SourceEdgeTopologyKey to;
  std::optional<int> quarterTurns;

  auto operator<=>(const RailSectorFact &) const = default;
};

struct RailCornerFacts {
  std::vector<authority::SourceVertexId> fieldCornerVertices;
  std::vector<authority::SourceVertexId> featureVertices;
  std::vector<authority::SourceVertexId> singularVertices;
  /** SCRATCH TRIAL: wedge facts for junctions of three or more mandatory arcs. Filled only behind
   *  CLAUDE_TRIAL_JUNCTION_SECTORS. */
  std::vector<RailSectorFact> sectors;

  auto operator<=>(const RailCornerFacts &) const = default;
};

/** A corner of a region boundary: the boundary ordinal of the arc that leaves
 *  it, and its interior angle in quarter turns (two is straight, never a corner). */
struct BaselineRegionCorner {
  std::size_t boundaryOrdinal = 0U;
  int quarterTurns = 0;

  bool operator==(const BaselineRegionCorner &) const = default;
};

/** The corners of one region boundary, in boundary order. */
struct BaselineRegionCorners {
  authority::NetworkRegionId region;
  std::vector<BaselineRegionCorner> corners;

  bool operator==(const BaselineRegionCorners &) const = default;
};

/**
 * Baseline A3 input. Boundary incidences are intentionally not caller supplied:
 * they are rebuilt from GlobalTopologyPlan region boundary walks so family/sign
 * cannot enter baseline validity through an optional compatibility field.
 */
struct GlobalConformityBaselineInput {
  Eigen::MatrixXd sourceVertices;
  Eigen::VectorXd targetSize;
  std::vector<ConformitySpanInput> spans;
  /**
   * D5 chains (RA-219): the A2b arcs each multi-arc span covers, in order, with
   * the identifying arc first. A span without a chain covers only its
   * identifying arc.
   */
  std::vector<std::vector<GlobalTopologyOrientedArc>> chains;
  /**
   * Corners of the region boundaries (see region_boundary_corners). The side
   * balance takes a region's four sides from these corners when its arcs all
   * carry one use count; without them such a region has no sides. Validation
   * recomputes them from the network it is given and rejects any difference.
   */
  std::vector<BaselineRegionCorners> regionCorners;
  /** The rail facts that region_boundary_corners reads the corners with. Absent,
   *  a region whose walk meets a rail or rim node has no corners. Validation
   *  recomputes the corners with these facts. */
  std::optional<RailCornerFacts> railCorners;
};

struct GlobalConformityBaselineValidationCandidate {
  std::vector<ConformityScheduleEntry> schedule;
  std::vector<BaselineConformityIncidence> incidences;
  GlobalConformityBaselineCertificate certificate;
  std::uint64_t semanticDigest = 0U;
};

class GlobalConformityBaselineBuildResult;

class GlobalConformityBaselinePlan {
public:
  [[nodiscard]] const std::vector<ConformityScheduleEntry> &schedule() const noexcept {
    return schedule_;
  }
  [[nodiscard]] const std::vector<BaselineConformityIncidence> &incidences() const noexcept {
    return incidences_;
  }
  [[nodiscard]] const GlobalConformityBaselineCertificate &certificate() const noexcept {
    return certificate_;
  }
  [[nodiscard]] std::uint64_t source_digest() const noexcept {
    return certificate_.sourceDigest;
  }
  [[nodiscard]] std::uint64_t network_digest() const noexcept {
    return certificate_.networkDigest;
  }
  [[nodiscard]] std::uint64_t cut_graph_digest() const noexcept {
    return certificate_.cutGraphDigest;
  }
  [[nodiscard]] std::uint64_t topology_plan_digest() const noexcept {
    return certificate_.topologyPlanDigest;
  }
  [[nodiscard]] std::uint64_t target_metric_digest() const noexcept {
    return certificate_.targetMetricDigest;
  }
  [[nodiscard]] std::uint64_t normalized_problem_digest() const noexcept {
    return certificate_.normalizedProblemDigest;
  }
  [[nodiscard]] std::uint64_t semantic_digest() const noexcept {
    return semanticDigest_;
  }
  [[nodiscard]] const ConformityScheduleEntry *
  find_schedule(ConformitySpanId span) const noexcept;
  [[nodiscard]] std::optional<ConformityBreakpointLocation>
  breakpoint_location(ConformitySpanId span, const EInt &exactOrdinal) const;
  /** O37: the span's breakpoints 0..count in one pass, each equal to
   *  breakpoint_location for its ordinal. */
  [[nodiscard]] std::optional<std::vector<ConformityBreakpointLocation>>
  breakpoint_locations(ConformitySpanId span) const;
  [[nodiscard]] const BaselineConformityArcBinding *
  find_arc_binding(authority::NetworkArcId arc) const noexcept;
  [[nodiscard]] GlobalConformityBaselineValidationCandidate
  validation_candidate() const;

private:
  friend GlobalConformityBaselineBuildResult build_global_conformity_baseline(
      const GlobalTopologyPlan &, const GlobalConformityBaselineInput &,
      const FieldAlignedCurveNetwork *);

  GlobalConformityBaselinePlan(
      std::vector<ConformityScheduleEntry> schedule,
      std::vector<BaselineConformityIncidence> incidences,
      GlobalConformityBaselineCertificate certificate,
      std::uint64_t semanticDigest,
      std::vector<std::vector<BaselineConformityMetricRun>> metricRuns,
      std::map<authority::NetworkArcId, BaselineConformityArcBinding> arcBindings)
      : schedule_(std::move(schedule)), incidences_(std::move(incidences)),
        certificate_(std::move(certificate)), semanticDigest_(semanticDigest),
        metricRuns_(std::move(metricRuns)),
        arcBindings_(std::move(arcBindings)) {}

  std::vector<ConformityScheduleEntry> schedule_;
  std::vector<BaselineConformityIncidence> incidences_;
  GlobalConformityBaselineCertificate certificate_;
  std::uint64_t semanticDigest_ = 0U;
  /** D7 runs of each schedule entry, in schedule order (RA-217). */
  std::vector<std::vector<BaselineConformityMetricRun>> metricRuns_;
  /** D5 span of every A2b arc (RA-219). */
  std::map<authority::NetworkArcId, BaselineConformityArcBinding> arcBindings_;
};

class GlobalConformityBaselineBuildResult {
public:
  explicit GlobalConformityBaselineBuildResult(GlobalConformityBaselinePlan plan)
      : state_(std::move(plan)) {}
  explicit GlobalConformityBaselineBuildResult(GlobalConformityPlanError error)
      : state_(std::move(error)) {}

  [[nodiscard]] bool has_value() const noexcept {
    return std::holds_alternative<GlobalConformityBaselinePlan>(state_);
  }
  [[nodiscard]] explicit operator bool() const noexcept { return has_value(); }
  [[nodiscard]] const GlobalConformityBaselinePlan &value() const {
    return std::get<GlobalConformityBaselinePlan>(state_);
  }
  [[nodiscard]] GlobalConformityBaselinePlan &value() {
    return std::get<GlobalConformityBaselinePlan>(state_);
  }
  [[nodiscard]] const GlobalConformityPlanError &error() const {
    return std::get<GlobalConformityPlanError>(state_);
  }

private:
  std::variant<GlobalConformityBaselinePlan, GlobalConformityPlanError> state_;
};

/**
 * Builds the baseline of `topology`. `network` is the network the topology was
 * planned from. It is required whenever the input carries corner facts, which
 * validation recomputes from it.
 */
[[nodiscard]] GlobalConformityBaselineBuildResult
build_global_conformity_baseline(const GlobalTopologyPlan &topology,
                                 const GlobalConformityBaselineInput &input,
                                 const FieldAlignedCurveNetwork *network = nullptr);

/** Why an A3 breakpoint could not be read as an exact source point. */
enum class BreakpointSourcePointFailureReason : std::uint8_t {
  /** The span has no schedule entry. */
  SpanNotScheduled = 0,
  /** The ordinal lies outside 0..count. */
  OrdinalOutOfRange = 1,
  /** The location names no support piece, its local fraction lies outside
   *  [0, 1], the piece is neither a face nor an edge piece, or an end of the
   *  piece does not lie on its carrier. */
  SupportPieceUnreadable = 2,
};

[[nodiscard]] const char *breakpoint_source_point_failure_reason_name(
    BreakpointSourcePointFailureReason reason) noexcept;

using BreakpointSourcePointResult =
    std::variant<authority::ExactSourcePoint, BreakpointSourcePointFailureReason>;

/**
 * The exact source point of a breakpoint located on `support`, the span's
 * support pieces in chain order: the point at the location's local fraction t
 * of its piece. On a face piece the face-barycentric coordinates move from
 * the piece's first end to its second at fraction t, which is exact because a
 * piece is straight in its face's barycentric coordinates; on an edge piece
 * the edge parameter does. The point is canonical: a vertex or edge point
 * when it lies on the face boundary.
 */
[[nodiscard]] BreakpointSourcePointResult
breakpoint_source_point(const std::vector<ConformitySupportPiece> &support,
                        const ConformityBreakpointLocation &location);

/** breakpoint_source_point of `baseline`'s breakpoint `exactOrdinal` of
 *  `span`, located by breakpoint_location. */
[[nodiscard]] BreakpointSourcePointResult
breakpoint_source_point(const GlobalConformityBaselinePlan &baseline,
                        ConformitySpanId span, const EInt &exactOrdinal);

/** D5 A3 input over an A2b plan (RA-220): one span per arc, with each arc's
 *  support copied verbatim, except that the source-boundary arcs of one rail
 *  between stops form one chained span. Boundary field-corner source vertices
 *  also stop chains. Nothing when the plan and network differ. */
[[nodiscard]] std::optional<GlobalConformityBaselineInput>
make_chained_global_conformity_baseline_input(
    const Eigen::MatrixXd &sourceVertices, const Eigen::VectorXd &targetSize,
    const GlobalTopologyPlan &topology, const FieldAlignedCurveNetwork &network,
    const std::vector<AdaptiveFeatureCurve> &featureCurves,
    const std::vector<authority::SourceVertexId> &fieldCornerVertices = {});

/**
 * The corners of every region whose boundary walk turns without a domain
 * decline, read as RegionCornerSides reads them. A region whose walk meets a
 * mandatory or cut arc has no entry unless `railCorners` is given, which lets
 * a rail or rim node read as straight or as a corner (see RailCornerFacts). A
 * region whose ports cannot be read has no entry. The network must be the one
 * the plan was built from; otherwise the result is empty.
 */
[[nodiscard]] std::vector<BaselineRegionCorners> region_boundary_corners(
    const GlobalTopologyPlan &topology, const FieldAlignedCurveNetwork &network,
    const std::optional<RailCornerFacts> &railCorners = std::nullopt);

namespace global_conformity_baseline_detail {

/**
 * The four sides of a region boundary walk read from its real corners, in walk
 * order: the rule that a region whose arcs carry one use count follows. The facts
 * must name exactly four corners whose turnings sum to four quarter turns, each
 * side running from one corner to the next. `walkOrdinals[k]` is the boundary
 * ordinal of walk step k. Nothing otherwise.
 */
[[nodiscard]] std::optional<std::array<std::vector<std::size_t>, 4>>
four_sides_from_corners(const std::vector<std::size_t> &walk,
                        const std::vector<std::size_t> &walkOrdinals,
                        const BaselineRegionCorners *facts);

} // namespace global_conformity_baseline_detail

/**
 * Whether `candidate` is a valid baseline of `topology` for `input`. The corner
 * facts of the input must equal region_boundary_corners of `network`; without a
 * network the input must carry no corner facts.
 */
[[nodiscard]] std::optional<GlobalConformityPlanError>
validate_global_conformity_baseline_candidate(
    const GlobalTopologyPlan &topology,
    const GlobalConformityBaselineInput &input,
    const GlobalConformityBaselineValidationCandidate &candidate,
    const FieldAlignedCurveNetwork *network = nullptr);

[[nodiscard]] GlobalConformityBaselineBuildResult
validate_global_conformity_baseline(const GlobalTopologyPlan &topology,
                                    const GlobalConformityBaselineInput &input,
                                    const GlobalConformityBaselinePlan &plan,
                                    const FieldAlignedCurveNetwork *network = nullptr);

/** Why a region's boundary walk could not be bound to the A3 plan. */
enum class RegionBoundaryScheduleFailureReason : std::uint8_t {
  /** The A3 plan was built for a different A2b plan. */
  TopologyPlanMismatch = 0,
  /** No A3 span has the arc's path as the support slice its binding names. */
  ArcNotScheduled = 1,
  /** No A3 incidence carries this walk occurrence with the arc's span and
   *  orientation. */
  IncidenceNotFound = 2,
};

[[nodiscard]] const char *region_boundary_schedule_failure_reason_name(
    RegionBoundaryScheduleFailureReason reason) noexcept;

/** One occurrence of an A2b arc in a region's boundary walk, bound to the A3
 *  span that schedules it. */
struct RegionBoundaryScheduleSide {
  GlobalTopologyOrientedArc arc;
  /** The walk enters the arc at startNode and leaves it at endNode. */
  authority::NetworkNodeId startNode;
  authority::NetworkNodeId endNode;
  ConformitySpanId span;
  ConformityBoundaryIncidenceId incidence;
  /** Position of the arc in its span's chain; 0 for a single-arc span. */
  std::size_t chainOrdinal = 0U;
  /** True when the walk runs in the span's chain direction. */
  bool alongSpan = true;
  EInt spanCount;
};

/** The A3 boundary schedule of one A2b region, in the region's walk order.
 *  boundaryCount adds each incidence's span count once. */
struct RegionBoundarySchedule {
  authority::NetworkRegionId region;
  std::vector<RegionBoundaryScheduleSide> sides;
  EInt boundaryCount;
};

struct RegionBoundaryScheduleFailure {
  RegionBoundaryScheduleFailureReason reason =
      RegionBoundaryScheduleFailureReason::TopologyPlanMismatch;
  std::optional<authority::NetworkRegionId> region;
  std::optional<std::size_t> boundaryOrdinal;
};

using RegionBoundaryScheduleResult =
    std::variant<std::vector<RegionBoundarySchedule>,
                 RegionBoundaryScheduleFailure>;

/**
 * The input A4 consumes per region: every region of the A2b plan, in plan
 * order, with each walk occurrence bound to its A3 span, incidence and count,
 * or the first occurrence that cannot be bound. Read-only over both plans.
 * An arc shared by two regions binds to the same span from both walks
 * (DESIGN §7.4).
 */
[[nodiscard]] RegionBoundaryScheduleResult
build_region_boundary_schedules(const GlobalTopologyPlan &topology,
                                const GlobalConformityBaselinePlan &baseline);

/** Why a region's boundary corners could not be read from the field. */
enum class RegionCornerSidesFailureReason : std::uint8_t {
  /** A schedule names a region or arc the A2b plan does not have. */
  TopologyPlanMismatch = 0,
  /** The A2a network is not the one the A2b plan was built from. */
  NetworkMismatch = 1,
  /** A walk node joins a mandatory or cut arc. */
  UnsupportedArcKind = 2,
  /** A walk node that is not a singularity port node joins two trace arcs
   *  that neither continue one trace nor meet at a three-arc T-node. */
  UnsupportedContactNode = 3,
  /** At a singularity port node an arc end is neither its trace's departure
   *  from a port of that node nor its arrival at one. */
  PortNotFound = 4,
  /** A region certified free of interior singularities does not turn by
   *  exactly four quarter turns: the sum of (2 - gap) over its walk nodes. */
  TurningNotFourQuarterTurns = 5,
  /** A rail or rim node joins a mandatory arc and does not have exactly two
   *  mandatory arcs of one rail and one trace or cut arc. */
  RailNodeIncidences = 6,
  /** A rail or rim node where the two mandatory arcs belong to different rails. */
  RailNodeDifferentRails = 7,
  /** A rail or rim node whose vertex is a field corner (RailCornerFacts). */
  RailNodeFieldCorner = 8,
  /** A rail or rim node whose vertex is a feature corner or junction. */
  RailNodeFeatureVertex = 9,
  /** A rail or rim node whose vertex is singular. */
  RailNodeSingularVertex = 10,
  /** A walk node where two cut arcs meet and the node has other than exactly
   *  those two incidences (three or more cuts, or any other arc). */
  CutJunctionIncidences = 11,
  /** A cut junction whose source vertex the two cut edges do not share exactly once. */
  CutJunctionVertexUnknown = 12,
  /** A cut junction whose source vertex is singular. */
  CutJunctionSingularVertex = 13,
  /** A cut junction whose source vertex is a field corner. */
  CutJunctionFieldCorner = 14,
  /** A cut junction whose source vertex is a feature corner or junction. */
  CutJunctionFeatureVertex = 15,
  /** SCRATCH TRIAL: a junction of three or more mandatory arcs whose sector facts name no wedge
   *  between the two arcs (RailCornerFacts::sectors). */
  RailNodeSectorMissing = 16,
  /** SCRATCH TRIAL: a junction of three or more mandatory arcs whose sector is not a whole number
   *  of quarter turns in the field. */
  RailNodeSectorNotWhole = 17,
  /** SCRATCH TRIAL: a junction with launch lines where a line has no launch number (no port, or a port
   *  without TrialLaunchNumber). */
  MixedCornerLineNumberMissing = 18,
  /** SCRATCH TRIAL: a launch line whose number names another sector than the one it lies in. */
  MixedCornerLineSectorMismatch = 19,
  /** SCRATCH TRIAL: a launch line whose number is not strictly between 0 and the sector's quarter turns. */
  MixedCornerLineNumberOutOfRange = 20,
  /** SCRATCH TRIAL: two launch lines of one sector with the same number. */
  MixedCornerLineNumberDuplicate = 21,
};

[[nodiscard]] const char *region_corner_sides_failure_reason_name(
    RegionCornerSidesFailureReason reason) noexcept;

/** A walk node where the region's boundary turns: its interior gap is not two
 *  field quarter turns. */
struct RegionBoundaryCorner {
  authority::NetworkNodeId node;
  /** The schedule side the walk leaves this node along. */
  std::size_t scheduleSide = 0U;
  /** Interior angle at the node in field quarter turns. */
  int quarterTurns = 0;
};

/** The schedule sides between two consecutive corners. */
struct RegionCornerSide {
  /** First schedule side; the run continues cyclically for sideCount sides. */
  std::size_t firstScheduleSide = 0U;
  std::size_t scheduleSideCount = 0U;
  /** Sum of the run's span counts. */
  EInt count;
};

/** The corners of one region's boundary and the sides they delimit. Corners
 *  follow the schedule's walk order starting at the corner with the lowest
 *  schedule side; sides[k] runs from corners[k] to the next corner. A region
 *  without corners has no sides. */
struct RegionCornerSides {
  authority::NetworkRegionId region;
  std::vector<RegionBoundaryCorner> corners;
  std::vector<RegionCornerSide> sides;
};

struct RegionCornerSidesFailure {
  RegionCornerSidesFailureReason reason =
      RegionCornerSidesFailureReason::TopologyPlanMismatch;
  std::optional<authority::NetworkRegionId> region;
  /** The schedule side leaving the failing node. */
  std::optional<std::size_t> scheduleSide;
};

using RegionCornerSidesResult =
    std::variant<std::vector<RegionCornerSides>, RegionCornerSidesFailure>;

/**
 * The field turning at every walk node of every region schedule, in field
 * quarter turns, from the walk's incoming arc to its outgoing arc on the
 * region's side: 2 where one trace continues through the node; 1 at a
 * three-arc T-node between two traces; at a singularity port node, the number
 * of port sectors swept counter-clockwise from the outgoing arc's port to the
 * incoming arc's port (the region lies counter-clockwise of its outgoing arc
 * in the plan's rotation system). Corners are the nodes whose gap is not 2.
 * Every other node is a typed failure, as is a region certified free of
 * interior singularities whose sum of (2 - gap) is not 4. Read-only over the
 * schedules, the plan and the network.
 */
[[nodiscard]] RegionCornerSidesResult
build_region_corner_sides(const GlobalTopologyPlan &topology,
                          const FieldAlignedCurveNetwork &network,
                          const std::vector<RegionBoundarySchedule> &schedules,
                          const std::optional<RailCornerFacts> &railCorners = std::nullopt);

} // namespace directional::geometry

#endif
