#include <directional/geometry/FlowRepCoverageTracker.h>
#include <directional/geometry/FlowRepStrands.h>

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

#include <gtest/gtest.h>

namespace {

using directional::geometry::FlowRepArc;
using directional::geometry::FlowRepCoverageSample;

auto test_topology_region_id(const int value) {
  const auto id = directional::authority::TopologyRegionId::from_index(
      value, static_cast<std::size_t>(value + 1));
  if (!id) {
    throw std::runtime_error("Invalid test topology-region ID.");
  }
  return id.value();
}

auto test_isolation_sheet_id(const int value) {
  const auto id = directional::authority::IsolationSheetId::from_index(
      value, static_cast<std::size_t>(value + 1));
  if (!id) {
    throw std::runtime_error("Invalid test isolation-sheet ID.");
  }
  return id.value();
}

directional::geometry::FlowRepArc arc(const int id, const double x0,
                                      const double y0, const double x1,
                                      const double y1, const int family = 0) {
  directional::geometry::FlowRepArc a;
  a.id = id;
  a.start << x0, y0, 0.0;
  a.end << x1, y1, 0.0;
  a.family = family;
  return a;
}

} // namespace

// The coverage tracker must equal the brute-force coverage maximum after every
// activation change, including rollbacks of multi-update transactions. Arc and
// sample classes (face, region) leave each sample a few compatible arcs, so
// toggling can empty a sample's candidates (infinite maximum) and refill it
// (finite maximum). The test requires both kinds of state to occur.
TEST(FlowRepCoverageTracker, MaximumMatchesBruteForceAcrossTransactions) {
  using directional::geometry::flow_rep_detail::CoverageMaxTracker;
  using directional::geometry::flow_rep_detail::build_coverage_index;
  using directional::geometry::flow_rep_detail::coverage_max_distance;

  std::uint64_t state = 0x9E3779B97F4A7C15ULL;
  const auto next = [&state]() {
    state ^= state << 13U;
    state ^= state >> 7U;
    state ^= state << 17U;
    return state;
  };
  const auto unit = [&next]() {
    return static_cast<double>(next() % 1000000U) / 1000000.0;
  };

  constexpr int arcCount = 48;
  constexpr int sampleCount = 40;
  std::vector<FlowRepArc> arcs;
  for (int id = 0; id < arcCount; ++id) {
    const double x0 = unit();
    const double y0 = unit();
    const double x1 = unit();
    const double y1 = unit();
    FlowRepArc value = arc(id, x0, y0, x1, y1, 0);
    value.sourceFace = id % 3;
    value.sourceTopologyRegion = test_topology_region_id(1 + (id / 3) % 3);
    value.sourceIsolationSheet = test_isolation_sheet_id(2);
    arcs.push_back(value);
  }
  std::vector<FlowRepCoverageSample> samples;
  for (int index = 0; index < sampleCount; ++index) {
    const double x = unit();
    const double y = unit();
    FlowRepCoverageSample sample;
    sample.position << x, y, 0.0;
    sample.sourceFace = index % 3;
    sample.sourceTopologyRegion = test_topology_region_id(1 + (index / 3) % 3);
    sample.sourceIsolationSheet = test_isolation_sheet_id(2);
    sample.targetSize = 0.2 + unit();
    samples.push_back(sample);
  }

  const auto brute = [&](const std::vector<unsigned char> &flags) {
    std::vector<int> activeIds;
    for (int id = 0; id < arcCount; ++id) {
      if (flags[static_cast<std::size_t>(id)] != 0) {
        activeIds.push_back(id);
      }
    }
    return coverage_max_distance(arcs, activeIds, samples);
  };

  std::vector<unsigned char> flags(arcCount, 0);
  for (int id = 0; id < arcCount; ++id) {
    flags[static_cast<std::size_t>(id)] = next() % 5U < 3U ? 1 : 0;
  }
  const auto index = build_coverage_index(arcs, samples);
  CoverageMaxTracker tracker(index, flags);
  int finiteStates = 0;
  int infiniteStates = 0;
  const auto check_state = [&](const std::string &label) {
    const double expected = brute(flags);
    EXPECT_EQ(expected, coverage_max_distance(index, flags)) << label;
    EXPECT_EQ(expected, tracker.maximum()) << label;
    (std::isfinite(expected) ? finiteStates : infiniteStates) += 1;
  };
  check_state("initial");
  for (int step = 0; step < 300; ++step) {
    const std::vector<unsigned char> before = flags;
    const int updates = 1 + static_cast<int>(next() % 2U);
    for (int update = 0; update < updates; ++update) {
      std::vector<int> changed;
      const int toggles = 1 + static_cast<int>(next() % 4U);
      for (int toggle = 0; toggle < toggles; ++toggle) {
        const int id = static_cast<int>(next() % arcCount);
        flags[static_cast<std::size_t>(id)] =
            flags[static_cast<std::size_t>(id)] != 0 ? 0 : 1;
        changed.push_back(id);
      }
      tracker.update(flags, changed);
      check_state("update at step " + std::to_string(step));
    }
    if (next() % 2U == 0U) {
      tracker.commit();
    } else {
      flags = before;
      tracker.rollback();
      check_state("rollback at step " + std::to_string(step));
    }
  }
  EXPECT_GT(finiteStates, 0);
  EXPECT_GT(infiniteStates, 0);
}

TEST(FlowRepCoverageTracker, MaximumIsZeroWithoutSamples) {
  using directional::geometry::flow_rep_detail::CoverageMaxTracker;
  using directional::geometry::flow_rep_detail::build_coverage_index;

  const std::vector<FlowRepArc> arcs = {arc(0, 0.0, 0.0, 1.0, 1.0, 0)};
  std::vector<unsigned char> flags = {1};
  const auto index = build_coverage_index(arcs, {});
  CoverageMaxTracker tracker(index, flags);
  EXPECT_EQ(0.0, tracker.maximum());
  flags[0] = 0;
  tracker.update(flags, {0});
  EXPECT_EQ(0.0, tracker.maximum());
}
