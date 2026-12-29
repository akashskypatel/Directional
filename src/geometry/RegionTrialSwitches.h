// SCRATCH TRIAL ONLY (CLAUDE_region_trial). Never committed. Environment switches for the region-route
// trial; every switch is off unless its variable is exactly "1".
#pragma once

#include <cstdint>
#include <cstdlib>
#include <string>
#include <vector>

namespace directional::geometry::region_trial {

// Sorted source-vertex ids with a nonzero field index (CrossFieldResult::singularIndices). Set by the
// pipeline before the baseline is read, only when the trial corner switch is on. A rail node on one of
// these has no port, so its corner gap is not known and the trial refuses it.
inline std::vector<std::int64_t> &singular_source_vertices() {
  static std::vector<std::int64_t> vertices;
  return vertices;
}

// SCRATCH TRIAL: the reason text of the last rail/cut corner refusal (see trial_rail_cut_gap).
inline std::string &last_refusal() {
  static std::string text;
  return text;
}

inline bool switch_on(const char *name) {
  const char *value = std::getenv(name);
  return value != nullptr && value[0] == '1' && value[1] == '\0';
}

// Stub for DESIGN question Q1: offer the region chain even when the phase front was Rejected.
inline bool offer_chain_on_rejected_phase_front() {
  static const bool on = switch_on("CLAUDE_TRIAL_OFFER_CHAIN_ON_REJECTED");
  return on;
}

// Stub for DESIGN question Q2: corner facts for regions whose walk meets Mandatory or Cut arcs.
inline bool rail_and_cut_corner_facts() {
  static const bool on = switch_on("CLAUDE_TRIAL_RAIL_CORNER_FACTS");
  return on;
}

// Scratch diagnostics: per-region arc kinds, corner count and turning sum on stderr.
inline bool corner_report() {
  static const bool on = switch_on("CLAUDE_TRIAL_CORNER_REPORT");
  return on;
}

} // namespace directional::geometry::region_trial

namespace directional::geometry {
class GlobalTopologyPlan;
class FieldAlignedCurveNetwork;
class GlobalConformityBaselinePlan;
// SCRATCH TRIAL: defined in RegionCornerSides.cpp.
std::string region_corner_trial_report(const GlobalTopologyPlan &topology,
                                       const FieldAlignedCurveNetwork &network);
// SCRATCH PROBE: defined in RegionCornerSides.cpp.
std::string region_probe_report(const GlobalTopologyPlan &topology,
                                const FieldAlignedCurveNetwork &network,
                                const GlobalConformityBaselinePlan &baseline);
} // namespace directional::geometry
