#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <iostream>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <stdexcept>
#include <utility>
#include <vector>

#include <Eigen/Core>

#include <directional/authority/FieldTransportAtlas.h>
#include <directional/core/TriMesh.h>
#include <directional/fields/CrossField.h>
#include <directional/geometry/GlobalConformityPlan.h>
#include <directional/geometry/GlobalTopologyPlan.h>
#include <directional/geometry/SurfaceCellTracing.h>
#include <directional/geometry/SourceTopologyRegions.h>
#include <directional/geometry/SurfaceCutGraph.h>

#include "../src/geometry/GlobalConformityExactSolver.h"
#include "../src/geometry/GlobalConformityExactWeight.h"

namespace {

using directional::TriMesh;
using directional::authority::FieldExactRational;
using directional::authority::HardRailId;
using directional::authority::SourceEdgeTopologyKey;
using directional::authority::SourceFaceTopologyKey;
using directional::geometry::SourceTopologyRegions;
using directional::authority::SourceVertexId;
using directional::fields::CrossFieldEdgeTransition;
using directional::fields::CrossFieldResult;
using directional::geometry::ConformityFamily;
using directional::geometry::ConformityIncidence;
using directional::geometry::ConformityRefinementEvidence;
using directional::geometry::ConformitySign;
using directional::geometry::ConformitySpanId;
using directional::geometry::ConformitySpanInput;
using directional::geometry::ConformitySupportPiece;
using directional::geometry::FieldAlignedCurveNetwork;
using directional::geometry::GlobalConformityInput;
using directional::geometry::GlobalConformityKnownFeasibleInput;
using directional::geometry::GlobalConformityPlan;
using directional::geometry::GlobalTopologyPlan;
using directional::geometry::SurfaceCellRail;
using directional::geometry::SurfaceCellRailKind;
using directional::geometry::SurfaceCellTracingOptions;
using directional::geometry::global_conformity_detail::ExactWeight;
using directional::geometry::global_conformity_detail::SolverIncidenceEnd;
using directional::geometry::global_conformity_detail::SolverSpan;
using directional::geometry::global_conformity_detail::ExactScheduleObjective;

EInt exact_power(EInt base, std::size_t exponent) {
  EInt result(1);
  while (exponent != 0U) {
    if ((exponent & 1U) != 0U) result *= base;
    exponent >>= 1U;
    if (exponent != 0U) base *= base;
  }
  return result;
}

TriMesh make_square_mesh() {
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0,
              1.0, 0.0, 0.0,
              1.0, 1.0, 0.0,
              0.0, 1.0, 0.0;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2,
           0, 2, 3;
  TriMesh mesh;
  mesh.set_mesh(vertices, faces);
  return mesh;
}



// Test-authority seed only: zero matching/effort is not an admissibility claim.
// Downstream semantic-success fixtures must establish atlas/topology authority
// explicitly; direct non-flat uses are construction seeds or negative subjects.
CrossFieldResult make_zero_transport_field(const TriMesh &mesh) {
  CrossFieldResult field;
  field.degree = directional::fields::kCrossFieldDegree;
  field.matching = Eigen::VectorXi::Zero(mesh.EV.rows());
  field.effort = Eigen::VectorXd::Zero(mesh.EV.rows());
  field.matchingComputed = true;
  field.singularitiesComputed = true;
  field.singularCycles.resize(0);
  field.singularIndices.resize(0);
  field.primaryDirections.resize(mesh.F.rows(), 3);
  field.secondaryDirections.resize(mesh.F.rows(), 3);
  for (int face = 0; face < mesh.F.rows(); ++face) {
    field.primaryDirections.row(face) = Eigen::RowVector3d::UnitX();
    field.secondaryDirections.row(face) = Eigen::RowVector3d::UnitY();
  }
  for (int edge = 0; edge < mesh.EV.rows(); ++edge) {
    field.edgeTransitions.push_back(CrossFieldEdgeTransition{
        edge, mesh.EV(edge, 0), mesh.EV(edge, 1), mesh.EF(edge, 0),
        mesh.EF(edge, 1), 0, 0.0});
  }
  return field;
}

directional::authority::FieldTransportAtlasBuildResult
zero_transport_atlas_for_semantic_success(
    const TriMesh &mesh, const SourceTopologyRegions &sourceAuthority) {
  auto atlas = directional::authority::FieldTransportAtlas::make(
      mesh, sourceAuthority, {}, make_zero_transport_field(mesh));
  if (!atlas) {
    throw std::runtime_error(
        std::string("make_zero_transport_field semantic-success precondition failed: ") +
        directional::authority::field_atlas_build_error_code_name(
            atlas.error().code));
  }
  return atlas;
}

std::optional<SourceTopologyRegions> make_source_authority(const TriMesh &mesh) {
  SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  return directional::geometry::surface_cell_tracing_detail::
      build_source_topology_regions(mesh.F, options);
}

std::vector<SurfaceCellRail> rails_from_atlas(
    const directional::authority::FieldTransportAtlas &atlas) {
  std::vector<SurfaceCellRail> rails;
  for (const auto &barrier : atlas.nontraversable_edges()) {
    if (barrier.kind !=
            directional::authority::FieldTransportBarrierKind::SourceBoundary &&
        barrier.kind !=
            directional::authority::FieldTransportBarrierKind::HardFeature) {
      continue;
    }
    SurfaceCellRail rail(HardRailId::from_index(
                             static_cast<std::int64_t>(rails.size()),
                             atlas.nontraversable_edges().size())
                             .value());
    rail.kind = barrier.kind ==
                        directional::authority::FieldTransportBarrierKind::HardFeature
                    ? SurfaceCellRailKind::HardFeature
                    : SurfaceCellRailKind::Boundary;
    rail.component = 777;
    rail.sourceVertices = {
        static_cast<int>(barrier.sourceEdge.first().index()),
        static_cast<int>(barrier.sourceEdge.second().index())};
    rail.sourceEdges = {barrier.sourceEdge};
    rails.push_back(std::move(rail));
  }
  return rails;
}

struct SquareTopologyFixture {
  TriMesh mesh;
  GlobalTopologyPlan topology;
};

SquareTopologyFixture make_square_topology_fixture() {
  TriMesh mesh = make_square_mesh();
  const auto sourceAuthority = make_source_authority(mesh);
  if (!sourceAuthority) throw std::runtime_error("source authority fixture failed");
  auto atlas =
      zero_transport_atlas_for_semantic_success(mesh, *sourceAuthority);
  const auto rails = rails_from_atlas(atlas.value());
  auto network = FieldAlignedCurveNetwork::make(
      mesh, *sourceAuthority, atlas.value(), rails);
  if (!network) throw std::runtime_error("network fixture failed");
  auto cutGraph = directional::geometry::SurfaceCutGraph::make(
      mesh.F, static_cast<std::size_t>(mesh.V.rows()), mesh.V, *sourceAuthority,
      atlas.value(), network.value());
  if (!cutGraph) throw std::runtime_error("cut graph fixture failed");
  auto topology = GlobalTopologyPlan::make(
      mesh.F, static_cast<std::size_t>(mesh.V.rows()), *sourceAuthority,
      network.value(), cutGraph.value());
  if (!topology) throw std::runtime_error("topology fixture failed");
  return {std::move(mesh), std::move(topology.value())};
}

FieldExactRational half() {
  return *FieldExactRational::from_ratio(1, 2);
}

GlobalConformityKnownFeasibleInput make_known_feasible_input(
    const SquareTopologyFixture &fixture, bool twoPieces = true) {
  GlobalConformityKnownFeasibleInput input;
  input.sourceVertices = fixture.mesh.V;
  input.targetSize = Eigen::VectorXd::Ones(fixture.mesh.V.rows());

  for (const auto &arc : fixture.topology.arcs()) {
    SourceFaceTopologyKey face = !arc.sourceFaces.empty()
                                     ? arc.sourceFaces.front()
                                     : SourceFaceTopologyKey::make(
                                           std::array<SourceVertexId, 3>{
                                               SourceVertexId::from_index(0, 4).value(),
                                               SourceVertexId::from_index(1, 4).value(),
                                               SourceVertexId::from_index(2, 4).value()})
                                           .value();
    const auto first = face.vertices()[0];
    const auto second = face.vertices()[1];
    const auto supportEdge = SourceEdgeTopologyKey::make(first, second).value();
    const directional::geometry::ConformityEdgePoint midpoint{supportEdge, half()};
    ConformitySpanInput span{ConformitySpanId::from_network_arc(arc.id), {}};
    if (twoPieces) {
      span.supportPieces.push_back(
          {directional::authority::SourceEdgeSupport{supportEdge}, first, midpoint});
      span.supportPieces.push_back(
          {directional::authority::SourceEdgeSupport{supportEdge}, midpoint, second});
    } else {
      span.supportPieces.push_back(
          {directional::authority::SourceEdgeSupport{supportEdge}, first, second});
    }
    input.spans.push_back(std::move(span));
  }

  for (const auto &region : fixture.topology.regions()) {
    for (std::size_t ordinal = 0; ordinal < region.boundary.size(); ++ordinal) {
      const auto &boundary = region.boundary[ordinal];
      input.incidences.push_back({
          {region.id, ordinal}, ConformitySpanId::from_network_arc(boundary.arc),
          ConformityFamily::U,
          (ordinal & 1U) == 0U ? ConformitySign::Positive
                              : ConformitySign::Negative,
          boundary.orientation});
    }
  }
  return input;
}

std::vector<SolverSpan> two_row_equal_counts_problem(EInt firstPreferred,
                                                     EInt secondPreferred) {
  return {
      {0U, {{0U, +1}, {1U, -1}}, std::move(firstPreferred), EInt(1), EInt(1), EInt(0), true},
      {1U, {{0U, -1}, {1U, +1}}, std::move(secondPreferred), EInt(1), EInt(1), EInt(0), true},
  };
}

std::vector<SolverSpan> same_row_bidirected_problem() {
  return {
      {0U, {{0U, +1}, {0U, +1}}, EInt(2), EInt(1), EInt(1), EInt(0), true},
      {1U, {{0U, -1}, {0U, -1}}, EInt(4), EInt(1), EInt(1), EInt(0), true},
  };
}

std::vector<EInt> tiny_exhaustive_equal_counts_oracle(
    const EInt &firstPreferred, const EInt &secondPreferred) {
  static constexpr int kMax = 8;
  bool haveBest = false;
  EInt bestPrimary;
  int best = 0;
  for (int x = 1; x <= kMax; ++x) {
    const EInt exactX(x);
    const EInt primary =
        (exactX - firstPreferred).abs() + (exactX - secondPreferred).abs();
    if (!haveBest || primary < bestPrimary ||
        (primary == bestPrimary && x < best)) {
      haveBest = true;
      bestPrimary = primary;
      best = x;
    }
  }
  return {EInt(best), EInt(best)};
}


GlobalConformityInput make_cp2_input(
    const GlobalConformityKnownFeasibleInput &input) {
  return {input.sourceVertices, input.targetSize, input.spans, input.incidences};
}

std::vector<SolverSpan> multi_coordinate_bidirected_problem() {
  return {
      {0U, {{0U, +1}, {0U, +1}}, EInt(1), EInt(1), EInt(1), EInt(0), true},
      {1U, {{0U, -1}, {0U, -1}}, EInt(1), EInt(1), EInt(1), EInt(0), true},
      {2U, {{0U, +1}, {1U, -1}}, EInt(1), EInt(1), EInt(1), EInt(0), true},
      {3U, {{1U, +1}}, EInt(1), EInt(1), EInt(1), EInt(0), true},
  };
}

bool contains_bidirected_coefficient_magnitude_two(
    const std::vector<SolverSpan> &spans) {
  for (const auto &span : spans) {
    std::map<std::size_t, int> coefficients;
    for (const auto &end : span.ends) coefficients[end.row] += end.sign;
    for (const auto &[row, coefficient] : coefficients) {
      (void)row;
      if (coefficient == 2 || coefficient == -2) return true;
    }
  }
  return false;
}

std::vector<SolverSpan> magnitude_one_bidirected_twin(
    std::vector<SolverSpan> spans) {
  for (auto &span : spans) {
    std::set<std::pair<std::size_t, int>> seen;
    std::vector<SolverIncidenceEnd> unique;
    for (const auto &end : span.ends) {
      if (seen.emplace(end.row, end.sign).second) unique.push_back(end);
    }
    span.ends = std::move(unique);
  }
  return spans;
}

std::vector<EInt> tiny_exhaustive_count_vector_oracle(
    const std::vector<SolverSpan> &spans, std::size_t rows) {
  if (spans.empty() || spans.size() > 6U) {
    throw std::runtime_error("tiny exhaustive oracle requires 1..6 spans");
  }
  std::vector<EInt> current(spans.size(), EInt(1));
  std::vector<EInt> best;
  EInt bestPrimary;
  bool haveBest = false;
  const auto visit = [&](const auto &self, std::size_t index) -> void {
    if (index != spans.size()) {
      for (int count = 1; count <= 8; ++count) {
        current[index] = EInt(count);
        self(self, index + 1U);
      }
      return;
    }
    std::vector<EInt> balance(rows, EInt(0));
    for (std::size_t span = 0; span < spans.size(); ++span) {
      for (const auto &end : spans[span].ends) {
        balance[end.row] += EInt(end.sign) * current[span];
      }
    }
    if (std::any_of(balance.begin(), balance.end(),
                    [](const EInt &value) { return value != EInt(0); })) {
      return;
    }
    EInt primary(0);
    for (std::size_t span = 0; span < spans.size(); ++span) {
      primary += (current[span] - spans[span].preferred).abs();
    }
    if (!haveBest || primary < bestPrimary ||
        (primary == bestPrimary && current < best)) {
      haveBest = true;
      bestPrimary = primary;
      best = current;
    }
  };
  visit(visit, 0U);
  if (!haveBest) throw std::runtime_error("tiny exhaustive oracle found no feasible vector");
  return best;
}

GlobalConformityInput make_infeasible_cp2_input(
    const SquareTopologyFixture &fixture) {
  auto input = make_cp2_input(make_known_feasible_input(fixture, false));
  for (auto &incidence : input.incidences) {
    incidence.family = ConformityFamily::U;
    incidence.sign = ConformitySign::Positive;
  }
  return input;
}

GlobalConformityInput make_mixed_cp2_input(
    const SquareTopologyFixture &fixture) {
  auto input = make_cp2_input(make_known_feasible_input(fixture, false));
  if (input.incidences.size() != 4U) {
    throw std::runtime_error("square CP2 fixture must expose four boundary incidences");
  }
  input.incidences[0].family = ConformityFamily::U;
  input.incidences[0].sign = ConformitySign::Positive;
  input.incidences[1].family = ConformityFamily::U;
  input.incidences[1].sign = ConformitySign::Negative;
  input.incidences[2].family = ConformityFamily::V;
  input.incidences[2].sign = ConformitySign::Positive;
  input.incidences[3].family = ConformityFamily::V;
  input.incidences[3].sign = ConformitySign::Positive;
  return input;
}

// A span of the exhaustive reference: one end marks a rim span, whose outer-row end the solver adds.
struct SmallSpan {
  long long preferred;
  std::vector<std::pair<std::size_t, int>> ends;
};

std::vector<SolverSpan> to_solver_spans(const std::vector<SmallSpan> &problem) {
  std::vector<SolverSpan> spans;
  for (std::size_t i = 0U; i < problem.size(); ++i) {
    SolverSpan span;
    span.semanticIndex = i;
    span.preferred = EInt(problem[i].preferred);
    for (const auto &[row, sign] : problem[i].ends) span.ends.push_back({row, sign});
    spans.push_back(std::move(span));
  }
  return spans;
}

// Exhaustive reference over the exact solve's admissible domain: every count vector with each count in
// [1, U], U = 2 D + E^2 2^V (D total preferred, E spans, V rows), that balances every row and whose rim
// counts sum to an even number (the outer row). Returns the least total deviation, then the least sum of
// squared changes, then the lexicographically least counts.
struct ExhaustiveSquaresOptimum {
  bool feasible = false;
  std::vector<long long> counts;
};

ExhaustiveSquaresOptimum exhaustive_squares_optimum(const std::vector<SmallSpan> &problem,
                                                    std::size_t rows) {
  long long preferredTotal = 0;
  bool hasRim = false;
  for (const auto &span : problem) {
    preferredTotal += span.preferred;
    hasRim = hasRim || span.ends.size() == 1U;
  }
  const long long spanCount = static_cast<long long>(problem.size());
  const long long upper =
      2 * preferredTotal + spanCount * spanCount * (1LL << rows);
  ExhaustiveSquaresOptimum best;
  std::vector<long long> counts(problem.size(), 1);
  long long bestDeviation = 0;
  long long bestSquares = 0;
  const auto visit = [&](const auto &self, std::size_t index) -> void {
    if (index != problem.size()) {
      for (long long count = 1; count <= upper; ++count) {
        counts[index] = count;
        self(self, index + 1U);
      }
      return;
    }
    std::array<long long, 2> balance{0, 0};
    long long rimSum = 0;
    for (std::size_t i = 0U; i < problem.size(); ++i) {
      for (const auto &[row, sign] : problem[i].ends) balance[row] += sign * counts[i];
      if (problem[i].ends.size() == 1U) rimSum += counts[i];
    }
    if (balance[0] != 0 || balance[1] != 0 || (hasRim && rimSum % 2 != 0)) return;
    long long deviation = 0;
    long long squares = 0;
    for (std::size_t i = 0U; i < problem.size(); ++i) {
      const long long change = counts[i] - problem[i].preferred;
      deviation += change < 0 ? -change : change;
      squares += change * change;
    }
    if (!best.feasible || deviation < bestDeviation ||
        (deviation == bestDeviation &&
         (squares < bestSquares || (squares == bestSquares && counts < best.counts)))) {
      best.feasible = true;
      best.counts = counts;
      bestDeviation = deviation;
      bestSquares = squares;
    }
  };
  visit(visit, 0U);
  return best;
}

}  // namespace

TEST(GlobalConformityPlan,
     MultiPieceCompactOrdinalsAndReverseIncidenceSymmetry) {
  const auto fixture = make_square_topology_fixture();
  const auto input = make_known_feasible_input(fixture, true);
  const auto built = GlobalConformityPlan::make_known_feasible(fixture.topology, input);
  ASSERT_TRUE(built) << directional::geometry::global_conformity_plan_error_code_name(
      built.error().code);
  const auto &plan = built.value();
  ASSERT_EQ(fixture.topology.arcs().size(), plan.schedule().size());
  for (const auto &entry : plan.schedule()) {
    ASSERT_EQ(2U, entry.supportPieces.size());
    const auto first = plan.breakpoint_location(entry.span, EInt(0));
    const auto last = plan.breakpoint_location(entry.span, entry.count);
    ASSERT_TRUE(first);
    ASSERT_TRUE(last);
    EXPECT_TRUE(first->firstEndpoint);
    EXPECT_TRUE(last->lastEndpoint);
    EXPECT_LE(plan.validation_candidate().schedule.size(), fixture.topology.arcs().size());
    if (entry.count > EInt(1)) {
      const auto forward = plan.breakpoint_location(entry.span, EInt(1));
      const auto reverse = plan.breakpoint_location(entry.span, entry.count - EInt(1));
      ASSERT_TRUE(forward);
      ASSERT_TRUE(reverse);
      EXPECT_EQ(EInt(1), forward->id.exactOrdinal);
      EXPECT_EQ(entry.count - EInt(1), reverse->id.exactOrdinal);
    }
  }
}

TEST(GlobalConformityExactSolver,
     PreservesSameRowBidirectedMultiplicityPositivityAndParity) {
  auto result = directional::geometry::global_conformity_detail::solve_exact_schedule(
      1U, same_row_bidirected_problem());
  ASSERT_TRUE(result.success) << result.failure;
  ASSERT_EQ(2U, result.counts.size());
  EXPECT_EQ(result.counts[0], result.counts[1]);
  EXPECT_GE(result.counts[0], EInt(1));
  EXPECT_EQ(EInt(0), (EInt(2) * result.counts[0] - EInt(2) * result.counts[1]));
  EXPECT_EQ(EInt(0), (EInt(2) * result.counts[0]) % EInt(2));
  EXPECT_EQ(2, result.ledger.refinementM);
  EXPECT_TRUE(result.ledger.terminalExactNonImprovementValidated);
  EXPECT_GE(result.ledger.terminalRefinementCostChange, EInt(0));
}

TEST(GlobalConformityPlan,
     ExactBinary64IngressCanonicalizesSignedZeroAndSubnormal) {
  const auto positiveZero = FieldExactRational::from_double_exact(+0.0);
  const auto negativeZero = FieldExactRational::from_double_exact(-0.0);
  const auto subnormal = FieldExactRational::from_double_exact(
      std::numeric_limits<double>::denorm_min());
  ASSERT_TRUE(positiveZero);
  ASSERT_TRUE(negativeZero);
  ASSERT_TRUE(subnormal);
  EXPECT_EQ(*positiveZero, *negativeZero);
  EXPECT_EQ(EInt(0), negativeZero->exact_numerator());
  EXPECT_EQ(EInt(1), negativeZero->exact_denominator());
  EXPECT_EQ(EInt(1), subnormal->exact_numerator());
  EXPECT_GT(subnormal->exact_denominator().magnitude_bits(), 1000U);
  EXPECT_FALSE(FieldExactRational::from_double_exact(
      std::numeric_limits<double>::infinity()));
}

TEST(GlobalConformityExactSolver,
     HugeExactCapRadixAndLexObjectiveNeverNarrow) {
  const EInt huge = exact_power(EInt(2), 130U) + EInt(3);
  auto spans = two_row_equal_counts_problem(huge, huge);
  auto result = directional::geometry::global_conformity_detail::solve_exact_schedule(
      2U, spans);
  ASSERT_TRUE(result.success) << result.failure;
  EXPECT_GT(result.u.magnitude_bits(), 64U);
  EXPECT_GT(result.q.magnitude_bits(), 64U);
  EXPECT_GT(result.l.magnitude_bits(), 128U);
  EXPECT_GT(result.ledger.maximumTargetBitWidth, 64U);
  EXPECT_GT(result.ledger.maximumCapacityBitWidth, 64U);
  EXPECT_EQ(0U, result.ledger.retryResetCount);

  ExactWeight exact(huge * huge);
  EXPECT_TRUE(exact.finite());
  EXPECT_EQ(huge * huge, exact.exact());
  EXPECT_GT(exact.exact().magnitude_bits(), 128U);
}

TEST(GlobalConformityExactSolver,
     FixedM2RefinementMatchesSeparateTinyExhaustiveOracle) {
  const EInt firstPreferred(3), secondPreferred(1);
  const auto expected =
      tiny_exhaustive_equal_counts_oracle(firstPreferred, secondPreferred);
  auto result = directional::geometry::global_conformity_detail::solve_exact_schedule(
      2U, two_row_equal_counts_problem(firstPreferred, secondPreferred));
  ASSERT_TRUE(result.success) << result.failure;
  EXPECT_EQ(expected, result.counts);
  EXPECT_EQ(2, result.ledger.refinementM);
  EXPECT_EQ(result.ledger.refinementCount, result.ledger.refinements.size());
  for (const auto &step : result.ledger.refinements) {
    EXPECT_LT(step.after.scalarValue, step.before.scalarValue);
  }
  EXPECT_TRUE(result.ledger.terminalExactNonImprovementValidated);
  EXPECT_GE(result.ledger.terminalRefinementCostChange, EInt(0));
}

TEST(GlobalConformityExactSolver,
     GenuinelyBidirectedLoopPermutationAndReversalAreDeterministic) {
  auto baseline = directional::geometry::global_conformity_detail::solve_exact_schedule(
      1U, same_row_bidirected_problem());
  ASSERT_TRUE(baseline.success) << baseline.failure;

  auto permuted = same_row_bidirected_problem();
  std::reverse(permuted.begin(), permuted.end());
  std::swap(permuted[0].semanticIndex, permuted[1].semanticIndex);
  for (auto &span : permuted) {
    std::reverse(span.ends.begin(), span.ends.end());
  }
  auto reordered = directional::geometry::global_conformity_detail::solve_exact_schedule(
      1U, std::move(permuted));
  ASSERT_TRUE(reordered.success) << reordered.failure;
  EXPECT_EQ(baseline.objective.primaryDeviation,
            reordered.objective.primaryDeviation);
  EXPECT_EQ(baseline.ledger.retryResetCount, reordered.ledger.retryResetCount);
}

TEST(GlobalConformityExactSolver,
     SquaredObjectiveSpreadsChangeWhereDeviationThenLexConcentratesIt) {
  // Preferred (3, 3, 1, 1), two forward and two backward rim ends on one row, so the signed change must
  // total -4. Counts (1, 1, 1, 1) and (2, 2, 2, 2) both reach total deviation 4, with sums of squared
  // changes 8 and 4. Hand derivation: a sum of squares of 4 needs four changes of magnitude one, and the
  // row then forces (-1, -1, +1, +1), so (2, 2, 2, 2) is the unique squared optimum.
  const std::vector<SmallSpan> problem = {
      {3, {{0U, +1}}}, {3, {{0U, +1}}}, {1, {{0U, -1}}}, {1, {{0U, -1}}}};
  const auto spans = to_solver_spans(problem);
  const auto squared = directional::geometry::global_conformity_detail::solve_exact_schedule(
      1U, spans, {}, ExactScheduleObjective::DeviationSquaresThenLex);
  ASSERT_TRUE(squared.success) << squared.failure;
  ASSERT_EQ(4U, squared.counts.size());
  for (std::size_t i = 0U; i < 4U; ++i) EXPECT_EQ(squared.counts[i], EInt(2)) << "span " << i;

  // The default key picks a different schedule here, so this case separates the two keys.
  const auto plain = directional::geometry::global_conformity_detail::solve_exact_schedule(
      1U, spans);
  ASSERT_TRUE(plain.success) << plain.failure;
  for (std::size_t i = 0U; i < 4U; ++i) EXPECT_EQ(plain.counts[i], EInt(1)) << "span " << i;
}

TEST(GlobalConformityExactSolver,
     SquaredObjectiveMatchesExhaustiveEnumerationOnSmallSignedInstances) {
  std::uint64_t state = 0x2545F4914F6CDD1DULL;
  const auto draw = [&state](std::uint64_t bound) {
    state = state * 6364136223846793005ULL + 1442695040888963407ULL;
    return static_cast<std::size_t>((state >> 33U) % bound);
  };
  std::size_t feasibleTrials = 0U;
  std::size_t infeasibleTrials = 0U;
  for (std::size_t trial = 0U; trial < 150U; ++trial) {
    const std::size_t rows = 1U + draw(2U);
    const std::size_t spanCount = 1U + draw(3U);
    std::vector<SmallSpan> problem;
    for (std::size_t i = 0U; i < spanCount; ++i) {
      SmallSpan span;
      span.preferred = static_cast<long long>(1U + draw(3U));
      const std::size_t endCount = 1U + draw(2U);
      for (std::size_t e = 0U; e < endCount; ++e) {
        span.ends.push_back({draw(rows), draw(2U) == 0U ? +1 : -1});
      }
      problem.push_back(std::move(span));
    }
    const auto expected = exhaustive_squares_optimum(problem, rows);
    const auto result = directional::geometry::global_conformity_detail::solve_exact_schedule(
        rows, to_solver_spans(problem), {}, ExactScheduleObjective::DeviationSquaresThenLex);
    if (!expected.feasible) {
      ++infeasibleTrials;
      EXPECT_FALSE(result.success) << "trial " << trial;
      EXPECT_TRUE(result.infeasibility.has_value())
          << "trial " << trial << ": " << result.failure;
      continue;
    }
    ++feasibleTrials;
    ASSERT_TRUE(result.success) << "trial " << trial << ": " << result.failure;
    ASSERT_EQ(spanCount, result.counts.size());
    for (std::size_t i = 0U; i < spanCount; ++i) {
      EXPECT_EQ(result.counts[i], EInt(expected.counts[i]))
          << "trial " << trial << " span " << i;
    }
  }
  EXPECT_GT(feasibleTrials, 0U);
  EXPECT_GT(infeasibleTrials, 0U);
}

TEST(GlobalConformityExactSolver, SquaredKeyNeverTradesTotalDeviationForSmallerSquares) {
  // One row. Preferred (3, 1, 3): spans 0 and 2 are rim spans that add to the row, and span 1 takes two
  // units from it. Hand derivation: the least total deviation is 2, reached only by (3, 3, 3), whose sum of
  // squared changes is 4. The schedule (2, 2, 2) has sum of squares 3 but total deviation 3, so a key that
  // adds deviation and squares together would choose it.
  const std::vector<SmallSpan> problem = {
      {3, {{0U, +1}}}, {1, {{0U, -1}, {0U, -1}}}, {3, {{0U, +1}}}};
  const auto result = directional::geometry::global_conformity_detail::solve_exact_schedule(
      1U, to_solver_spans(problem), {}, ExactScheduleObjective::DeviationSquaresThenLex);
  ASSERT_TRUE(result.success) << result.failure;
  ASSERT_EQ(3U, result.counts.size());
  for (std::size_t i = 0U; i < 3U; ++i) EXPECT_EQ(result.counts[i], EInt(3)) << "span " << i;
  const auto expected = exhaustive_squares_optimum(problem, 1U);
  ASSERT_TRUE(expected.feasible);
  EXPECT_EQ(expected.counts, (std::vector<long long>{3, 3, 3}));
}

TEST(GlobalConformityPlan, IndependentValidatorRejectsTamperMatrix) {
  const auto fixture = make_square_topology_fixture();
  const auto input = make_known_feasible_input(fixture, false);
  const auto built = GlobalConformityPlan::make_known_feasible(fixture.topology, input);
  ASSERT_TRUE(built) << directional::geometry::global_conformity_plan_error_code_name(
      built.error().code);
  const auto &plan = built.value();

  auto candidate = plan.validation_candidate();
  ASSERT_FALSE(directional::geometry::validate_global_conformity_candidate(
      fixture.topology, input, candidate));

  auto badCount = candidate;
  badCount.schedule.front().count = EInt(0);
  EXPECT_TRUE(directional::geometry::validate_global_conformity_candidate(
      fixture.topology, input, badCount));

  auto badBinding = candidate;
  badBinding.topologyPlanDigest ^= 1U;
  EXPECT_TRUE(directional::geometry::validate_global_conformity_candidate(
      fixture.topology, input, badBinding));

  auto badObjective = candidate;
  badObjective.objective.scalarValue += EInt(1);
  EXPECT_TRUE(directional::geometry::validate_global_conformity_candidate(
      fixture.topology, input, badObjective));

  auto badCap = candidate;
  badCap.finiteCapU += EInt(1);
  EXPECT_TRUE(directional::geometry::validate_global_conformity_candidate(
      fixture.topology, input, badCap));

  auto badRadix = candidate;
  badRadix.radixQ += EInt(1);
  EXPECT_TRUE(directional::geometry::validate_global_conformity_candidate(
      fixture.topology, input, badRadix));

  auto badLedger = candidate;
  badLedger.workLedger.refinementM = 3;
  EXPECT_TRUE(directional::geometry::validate_global_conformity_candidate(
      fixture.topology, input, badLedger));

  auto badIncidence = candidate;
  ASSERT_FALSE(badIncidence.incidences.empty());
  badIncidence.incidences.pop_back();
  EXPECT_TRUE(directional::geometry::validate_global_conformity_candidate(
      fixture.topology, input, badIncidence));

  auto badParity = candidate;
  ASSERT_GE(badParity.incidences.size(), 2U);
  badParity.incidences.front().sign =
      badParity.incidences.front().sign == ConformitySign::Positive
          ? ConformitySign::Negative
          : ConformitySign::Positive;
  EXPECT_TRUE(directional::geometry::validate_global_conformity_candidate(
      fixture.topology, input, badParity));
}

TEST(GlobalConformityExactSolver,
     ExactValuesExceedLibSatsumaAndBlossomScalarWidths) {
  static_assert(std::numeric_limits<ExactWeight>::is_exact);
  static_assert(std::numeric_limits<ExactWeight>::is_integer);
  const EInt beyondSigned64 = exact_power(EInt(2), 191U) + EInt(17);
  ExactWeight a(beyondSigned64);
  ExactWeight b(beyondSigned64 + EInt(1));
  EXPECT_LT(a, b);
  EXPECT_EQ(EInt(2) * beyondSigned64, (a + a).exact());
  EXPECT_GT((a + a).exact().magnitude_bits(), 64U);
}


TEST(GlobalConformityExactSolver,
     MultiCoordinateBidirectedM2MatchesExhaustiveOracle) {
  const auto spans = multi_coordinate_bidirected_problem();
  const auto coordinateCount = spans.size();
  const bool containsMagnitudeTwo =
      contains_bidirected_coefficient_magnitude_two(spans);
  const auto magnitudeOneTwin = magnitude_one_bidirected_twin(spans);
  const auto expected = tiny_exhaustive_count_vector_oracle(spans, 2U);
  const auto twinExpected =
      tiny_exhaustive_count_vector_oracle(magnitudeOneTwin, 2U);
  const bool magnitudeTwoLoadBearing = expected != twinExpected;

  ASSERT_EQ(4U, coordinateCount);
  ASSERT_TRUE(containsMagnitudeTwo);
  ASSERT_TRUE(magnitudeTwoLoadBearing);
  for (const auto &count : expected) EXPECT_LT(count, EInt(8));
  for (const auto &count : twinExpected) EXPECT_LT(count, EInt(8));

  auto result = directional::geometry::global_conformity_detail::solve_exact_schedule(
      2U, spans);
  ASSERT_TRUE(result.success) << result.failure;
  EXPECT_EQ(expected, result.counts);
  EXPECT_EQ(2, result.ledger.refinementM);
  EXPECT_TRUE(result.ledger.terminalExactNonImprovementValidated);
  EXPECT_GE(result.ledger.terminalRefinementCostChange, EInt(0));

  std::cout << "M4_CP2_ORACLE_RECEIPT coordinateCount=" << coordinateCount
            << "; containsBidirectedCoefficientMagnitude2="
            << (containsMagnitudeTwo ? "true" : "false")
            << "; magnitude2LoadBearing="
            << (magnitudeTwoLoadBearing ? "true" : "false") << '\n';
}

TEST(GlobalConformityCertificate,
     CarriesBindingPositivityParityObjectiveAndTerminalWitness) {
  const auto fixture = make_square_topology_fixture();
  const auto input = make_cp2_input(make_known_feasible_input(fixture, false));
  const auto built = directional::geometry::build_global_conformity_outcome(
      fixture.topology, input);
  ASSERT_TRUE(built) << directional::geometry::global_conformity_plan_error_code_name(
      built.error().code);
  const auto &outcome = built.value();
  ASSERT_TRUE(outcome.feasiblePlan);
  ASSERT_FALSE(outcome.scheduledComponents.empty());
  EXPECT_TRUE(outcome.infeasibleSubsets.empty());
  for (const auto &certificate : outcome.scheduledComponents) {
    EXPECT_EQ(outcome.sourceDigest, certificate.sourceDigest);
    EXPECT_EQ(outcome.normalizedProblemDigest, certificate.normalizedProblemDigest);
    EXPECT_EQ(certificate.schedule.size(), certificate.objective.canonicalCounts.size());
    for (const auto &entry : certificate.schedule) EXPECT_GE(entry.count, EInt(1));
    for (const auto &row : certificate.rows) {
      EXPECT_EQ(EInt(0), row.signedBalance);
      EXPECT_TRUE(row.parityEven);
      EXPECT_EQ(EInt(0), row.unsignedBoundaryCount % EInt(2));
    }
    EXPECT_EQ(2, certificate.terminalWitness.refinementM);
    EXPECT_EQ(certificate.workLedger.terminalRefinementCostChange,
              certificate.terminalWitness.semanticCostChange);
    EXPECT_GE(certificate.terminalWitness.semanticCostChange, EInt(0));
    EXPECT_TRUE(certificate.theoremEvidence.perfectMatchingOptimalityCertified);
  }
  EXPECT_FALSE(directional::geometry::validate_global_conformity_outcome(
      fixture.topology, input, outcome));
}

TEST(GlobalConformityCertificate,
     IndependentVerifierRejectsTerminalWitnessTamper) {
  const auto fixture = make_square_topology_fixture();
  const auto input = make_cp2_input(make_known_feasible_input(fixture, false));
  const auto built = directional::geometry::build_global_conformity_outcome(
      fixture.topology, input);
  ASSERT_TRUE(built);
  ASSERT_FALSE(built.value().scheduledComponents.empty());

  const auto reject = [&](auto mutate) {
    auto tampered = built.value();
    mutate(tampered.scheduledComponents.front());
    EXPECT_TRUE(directional::geometry::validate_global_conformity_outcome(
        fixture.topology, input, tampered));
  };
  reject([](auto &certificate) { certificate.sourceDigest ^= 1U; });
  reject([](auto &certificate) { certificate.objective.scalarValue += EInt(1); });
  reject([](auto &certificate) {
    ASSERT_FALSE(certificate.rows.empty());
    certificate.rows.front().parityEven = false;
  });
  reject([](auto &certificate) {
    certificate.terminalWitness.matchingDualValue += EInt(1);
  });
  reject([](auto &certificate) {
    certificate.terminalWitness.terminalProblemDigest ^= 1U;
  });
  reject([](auto &certificate) {
    ASSERT_FALSE(certificate.schedule.empty());
    certificate.schedule.front().count += EInt(1);
  });
  reject([](auto &certificate) {
    certificate.theoremEvidence.perfectMatchingOptimalityCertified = false;
  });
  reject([](auto &certificate) { certificate.workLedger.refinementM = 3; });
}

TEST(GlobalConformityCertificate,
     IndependentVerifierRejectsWorkLedgerBoundHistoryAndAssuranceTamper) {
  const auto fixture = make_square_topology_fixture();
  const auto input = make_cp2_input(make_known_feasible_input(fixture, false));
  const auto built = directional::geometry::build_global_conformity_outcome(
      fixture.topology, input);
  ASSERT_TRUE(built);
  ASSERT_FALSE(built.value().scheduledComponents.empty());

  const auto rejectLedger = [&](auto mutate) {
    auto tampered = built.value();
    auto &certificate = tampered.scheduledComponents.front();
    mutate(certificate);
    const auto error = directional::geometry::validate_global_conformity_outcome(
        fixture.topology, input, tampered);
    ASSERT_TRUE(error);
    EXPECT_NE(std::string::npos, error->detail.find("WorkLedger")) << error->detail;
  };

  rejectLedger([](auto &c) { c.workLedger.algorithmIdentity += "-tampered"; });
  rejectLedger([](auto &c) { c.workLedger.assuranceClass += "-tampered"; });
  rejectLedger([](auto &c) { c.workLedger.matchingPrimitiveIdentity += "-tampered"; });
  rejectLedger([](auto &c) { c.workLedger.matchingPrimitiveRevision += "-tampered"; });
  rejectLedger([](auto &c) { ++c.workLedger.initializerNodeCount; });
  rejectLedger([](auto &c) { ++c.workLedger.initializerArcCount; });
  rejectLedger([](auto &c) { c.workLedger.initializerExactFeasibilityValidated = false; });
  rejectLedger([](auto &c) { ++c.workLedger.hBitWidth; });
  rejectLedger([](auto &c) { ++c.workLedger.uBitWidth; });
  rejectLedger([](auto &c) { ++c.workLedger.qBitWidth; });
  rejectLedger([](auto &c) { ++c.workLedger.lBitWidth; });
  rejectLedger([](auto &c) { ++c.workLedger.maximumTargetBitWidth; });
  rejectLedger([](auto &c) { ++c.workLedger.maximumCountBitWidth; });
  rejectLedger([](auto &c) { ++c.workLedger.maximumCapacityBitWidth; });
  rejectLedger([](auto &c) { ++c.workLedger.maximumCostBitWidth; });
  rejectLedger([](auto &c) { ++c.workLedger.maximumObservedExactIntegerBitWidth; });
  rejectLedger([](auto &c) { ++c.workLedger.refinementCount; });
  rejectLedger([](auto &c) { ++c.workLedger.peakMatchingNodeCount; });
  rejectLedger([](auto &c) { ++c.workLedger.peakMatchingEdgeCount; });
  rejectLedger([](auto &c) { c.workLedger.terminalExactNonImprovementValidated = false; });
  rejectLedger([](auto &c) { c.workLedger.retryResetCount = 1U; });

  rejectLedger([](auto &c) {
    ConformityRefinementEvidence step;
    step.before = c.objective;
    step.after = c.objective;
    step.after.scalarValue += EInt(1);
    step.biMcfEdgeCount = c.terminalWitness.biMcfEdgeCount;
    step.bMatchingNodeCount = c.terminalWitness.bMatchingNodeCount;
    step.bMatchingEdgeCount = c.terminalWitness.bMatchingEdgeCount;
    step.wpmNodeCount = c.terminalWitness.wpmNodeCount;
    step.wpmEdgeCount = c.terminalWitness.wpmEdges.size();
    c.workLedger.refinements.push_back(std::move(step));
    c.workLedger.refinementCount = c.workLedger.refinements.size();
  });
  rejectLedger([](auto &c) {
    ConformityRefinementEvidence step;
    step.before = c.objective;
    step.after = c.objective;
    step.biMcfEdgeCount = c.terminalWitness.biMcfEdgeCount + 1U;
    step.bMatchingNodeCount = c.terminalWitness.bMatchingNodeCount;
    step.bMatchingEdgeCount = c.terminalWitness.bMatchingEdgeCount;
    step.wpmNodeCount = c.terminalWitness.wpmNodeCount;
    step.wpmEdgeCount = c.terminalWitness.wpmEdges.size();
    c.workLedger.refinements.push_back(std::move(step));
    c.workLedger.refinementCount = c.workLedger.refinements.size();
  });
}

TEST(GlobalConformityOutcome,
     SemanticDigestBindsFullCP2Outcome) {
  const auto fixture = make_square_topology_fixture();
  const auto input = make_cp2_input(make_known_feasible_input(fixture, true));
  const auto baseline = directional::geometry::build_global_conformity_outcome(
      fixture.topology, input);
  ASSERT_TRUE(baseline);
  ASSERT_NE(0U, baseline.value().semanticDigest);
  EXPECT_FALSE(directional::geometry::validate_global_conformity_outcome(
      fixture.topology, input, baseline.value()));

  auto reorderedInput = input;
  std::reverse(reorderedInput.spans.begin(), reorderedInput.spans.end());
  std::reverse(reorderedInput.incidences.begin(), reorderedInput.incidences.end());
  const auto reordered = directional::geometry::build_global_conformity_outcome(
      fixture.topology, reorderedInput);
  ASSERT_TRUE(reordered);
  EXPECT_EQ(baseline.value().semanticDigest, reordered.value().semanticDigest);

  const auto onePieceInput =
      make_cp2_input(make_known_feasible_input(fixture, false));
  const auto onePiece = directional::geometry::build_global_conformity_outcome(
      fixture.topology, onePieceInput);
  ASSERT_TRUE(onePiece);
  EXPECT_EQ(baseline.value().normalizedProblemDigest,
            onePiece.value().normalizedProblemDigest);
  EXPECT_NE(baseline.value().semanticDigest, onePiece.value().semanticDigest);

  auto badDigest = baseline.value();
  badDigest.semanticDigest ^= 1U;
  const auto digestError = directional::geometry::validate_global_conformity_outcome(
      fixture.topology, input, badDigest);
  ASSERT_TRUE(digestError);
  EXPECT_NE(std::string::npos, digestError->detail.find("semantic digest"));

  auto badCertificate = baseline.value();
  ASSERT_FALSE(badCertificate.scheduledComponents.empty());
  badCertificate.scheduledComponents.front().workLedger.assuranceClass += "-tampered";
  EXPECT_TRUE(directional::geometry::validate_global_conformity_outcome(
      fixture.topology, input, badCertificate));

  const auto infeasibleInput = make_infeasible_cp2_input(fixture);
  const auto infeasible = directional::geometry::build_global_conformity_outcome(
      fixture.topology, infeasibleInput);
  ASSERT_TRUE(infeasible);
  ASSERT_NE(0U, infeasible.value().semanticDigest);
  ASSERT_FALSE(infeasible.value().infeasibleSubsets.empty());
  auto reorderedInfeasibleInput = infeasibleInput;
  std::reverse(reorderedInfeasibleInput.spans.begin(),
               reorderedInfeasibleInput.spans.end());
  std::reverse(reorderedInfeasibleInput.incidences.begin(),
               reorderedInfeasibleInput.incidences.end());
  const auto reorderedInfeasible =
      directional::geometry::build_global_conformity_outcome(
          fixture.topology, reorderedInfeasibleInput);
  ASSERT_TRUE(reorderedInfeasible);
  EXPECT_EQ(infeasible.value().semanticDigest,
            reorderedInfeasible.value().semanticDigest);

  auto badSubset = infeasible.value();
  badSubset.infeasibleSubsets.front().witness.cutCapacity += EInt(1);
  EXPECT_TRUE(directional::geometry::validate_global_conformity_outcome(
      fixture.topology, infeasibleInput, badSubset));
}

TEST(GlobalConformityOutcome,
     FeasibleCP2PathPreservesCP1ScheduleExactly) {
  const auto fixture = make_square_topology_fixture();
  const auto known = make_known_feasible_input(fixture, true);
  const auto cp1 = GlobalConformityPlan::make_known_feasible(fixture.topology, known);
  ASSERT_TRUE(cp1);
  const auto input = make_cp2_input(known);
  const auto cp2 = directional::geometry::build_global_conformity_outcome(
      fixture.topology, input);
  ASSERT_TRUE(cp2);
  ASSERT_TRUE(cp2.value().feasiblePlan);
  const auto &legacy = cp1.value().schedule();
  const auto &preserved = cp2.value().feasiblePlan->schedule();
  ASSERT_EQ(legacy.size(), preserved.size());
  for (std::size_t index = 0; index < legacy.size(); ++index) {
    EXPECT_EQ(legacy[index].span, preserved[index].span);
    EXPECT_EQ(legacy[index].preferredCount, preserved[index].preferredCount);
    EXPECT_EQ(legacy[index].count, preserved[index].count);
    EXPECT_EQ(legacy[index].supportPieces, preserved[index].supportPieces);
  }
  EXPECT_EQ(cp1.value().semantic_digest(),
            cp2.value().feasiblePlan->semantic_digest());
}

TEST(GlobalConformityOutcome,
     InfeasibleComponentReturnsTypedSubsetInsteadOfFatalError) {
  const auto fixture = make_square_topology_fixture();
  const auto input = make_infeasible_cp2_input(fixture);
  const auto built = directional::geometry::build_global_conformity_outcome(
      fixture.topology, input);
  ASSERT_TRUE(built) << directional::geometry::global_conformity_plan_error_code_name(
      built.error().code);
  const auto &outcome = built.value();
  EXPECT_FALSE(outcome.feasiblePlan);
  EXPECT_TRUE(outcome.scheduledComponents.empty());
  ASSERT_EQ(1U, outcome.infeasibleSubsets.size());
  const auto &subset = outcome.infeasibleSubsets.front();
  EXPECT_EQ(directional::geometry::ConformityInfeasibilityReason::PositivityCut,
            subset.reason);
  EXPECT_LT(subset.witness.cutCapacity, subset.witness.requiredFlow);
  EXPECT_FALSE(directional::geometry::validate_global_conformity_outcome(
      fixture.topology, input, outcome));
}

TEST(GlobalConformityOutcome,
     InfeasibleSubsetIsCanonicalAndVerifierRejectsWitnessTamper) {
  const auto fixture = make_square_topology_fixture();
  auto input = make_infeasible_cp2_input(fixture);
  const auto baseline = directional::geometry::build_global_conformity_outcome(
      fixture.topology, input);
  ASSERT_TRUE(baseline);
  ASSERT_EQ(1U, baseline.value().infeasibleSubsets.size());
  std::reverse(input.spans.begin(), input.spans.end());
  std::reverse(input.incidences.begin(), input.incidences.end());
  const auto reordered = directional::geometry::build_global_conformity_outcome(
      fixture.topology, input);
  ASSERT_TRUE(reordered);
  ASSERT_EQ(1U, reordered.value().infeasibleSubsets.size());
  EXPECT_EQ(baseline.value().normalizedProblemDigest,
            reordered.value().normalizedProblemDigest);
  EXPECT_EQ(baseline.value().infeasibleSubsets.front().spans,
            reordered.value().infeasibleSubsets.front().spans);
  EXPECT_EQ(baseline.value().infeasibleSubsets.front().incidenceIds,
            reordered.value().infeasibleSubsets.front().incidenceIds);
  EXPECT_EQ(baseline.value().infeasibleSubsets.front().reason,
            reordered.value().infeasibleSubsets.front().reason);

  const auto reject = [&](auto mutate) {
    auto tampered = reordered.value();
    mutate(tampered.infeasibleSubsets.front());
    EXPECT_TRUE(directional::geometry::validate_global_conformity_outcome(
        fixture.topology, input, tampered));
  };
  reject([](auto &subset) { subset.witness.cutCapacity += EInt(1); });
  reject([](auto &subset) {
    subset.reason = directional::geometry::ConformityInfeasibilityReason::BalanceCut;
  });
  reject([](auto &subset) { subset.targetMetricDigest ^= 1U; });
  reject([](auto &subset) {
    ASSERT_FALSE(subset.incidenceIds.empty());
    subset.incidenceIds.pop_back();
  });
}

TEST(GlobalConformityOutcome,
     MixedComponentsCoverEveryIncidenceExactlyOnce) {
  const auto fixture = make_square_topology_fixture();
  const auto input = make_mixed_cp2_input(fixture);
  const auto built = directional::geometry::build_global_conformity_outcome(
      fixture.topology, input);
  ASSERT_TRUE(built) << directional::geometry::global_conformity_plan_error_code_name(
      built.error().code);
  const auto &outcome = built.value();
  EXPECT_FALSE(outcome.feasiblePlan);
  ASSERT_EQ(1U, outcome.scheduledComponents.size());
  ASSERT_EQ(1U, outcome.infeasibleSubsets.size());
  std::set<directional::geometry::ConformityBoundaryIncidenceId> covered;
  for (const auto &certificate : outcome.scheduledComponents) {
    for (const auto &id : certificate.incidenceIds) EXPECT_TRUE(covered.insert(id).second);
  }
  for (const auto &subset : outcome.infeasibleSubsets) {
    for (const auto &id : subset.incidenceIds) EXPECT_TRUE(covered.insert(id).second);
  }
  EXPECT_EQ(input.incidences.size(), covered.size());
  EXPECT_FALSE(directional::geometry::validate_global_conformity_outcome(
      fixture.topology, input, outcome));
}
