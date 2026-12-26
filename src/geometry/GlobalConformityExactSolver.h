#pragma once
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <string>
#include <vector>
#include <directional/geometry/GlobalConformityPlan.h>
namespace directional::geometry::global_conformity_detail {
struct SolverIncidenceEnd { std::size_t row=0U; int sign=1; };
struct SolverSpan { std::size_t semanticIndex=0U; std::vector<SolverIncidenceEnd> ends; EInt preferred,lower,upper,lexWeight; bool semantic=true; };
enum class ExactScheduleInfeasibilityKind : std::uint8_t { BalanceCut=0,PositivityCut=1,ParityCut=2 };
struct ExactScheduleInfeasibility {
  ExactScheduleInfeasibilityKind kind=ExactScheduleInfeasibilityKind::BalanceCut;
  std::vector<std::size_t> rowOrdinals;
  std::size_t doubleCoverNodeCount=0U;
  std::vector<std::size_t> reachableDoubleCoverNodes;
  EInt requiredFlow,achievedFlow,cutCapacity;
};
struct ExactScheduleSolveResult {
  bool success=false;
  /** A work limit stopped the solve; no schedule is returned. */
  bool workLimitReached=false;
  std::vector<EInt> counts;
  ConformityObjectiveValue objective;
  GlobalConformityWorkLedger ledger;
  ConformityTerminalRefinementWitness terminalWitness;
  std::optional<ExactScheduleInfeasibility> infeasibility;
  EInt h,u,q,l;
  std::string failure;
};
/** Work limits of the exact solve. Reaching one is a typed outcome, never a schedule. */
struct ExactScheduleLimits {
  std::size_t maxRefinementRounds=std::numeric_limits<std::size_t>::max();
  std::size_t maxMatchingNodes=std::numeric_limits<std::size_t>::max();
};
/** Objective of an exact solve. DeviationThenLex: least total |count - preferred|, then the lexicographically
 *  least counts in ascending span order. DeviationSquaresThenLex: least total |count - preferred|, then least
 *  sum of squared (count - preferred), then the same lexicographic minimum. The squared key spreads a change
 *  over spans: at equal total deviation, 2+2 (sum of squares 8) loses to 2+1+1 (sum 6). */
enum class ExactScheduleObjective : std::uint8_t { DeviationThenLex = 0, DeviationSquaresThenLex = 1 };
[[nodiscard]] ExactScheduleSolveResult solve_exact_schedule(std::size_t,std::vector<SolverSpan>,const ExactScheduleLimits&limits={},ExactScheduleObjective objective=ExactScheduleObjective::DeviationThenLex);
[[nodiscard]] ConformityObjectiveValue evaluate_objective(const std::vector<SolverSpan>&,const std::vector<EInt>&,const EInt&,const EInt&);
}
