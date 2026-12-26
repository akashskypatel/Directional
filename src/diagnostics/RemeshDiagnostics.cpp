#include <directional/diagnostics/RemeshDiagnostics.h>

#include <atomic>

namespace directional {

namespace {

std::atomic<std::uint64_t>
    floatingSolveCounts[static_cast<std::size_t>(FloatingSolveSite::count)];

} // namespace

void record_floating_solve(const FloatingSolveSite site) {
  floatingSolveCounts[static_cast<std::size_t>(site)].fetch_add(
      1, std::memory_order_relaxed);
}

std::uint64_t floating_solve_count(const FloatingSolveSite site) {
  return floatingSolveCounts[static_cast<std::size_t>(site)].load(
      std::memory_order_relaxed);
}

FloatingSolveCountScope::FloatingSolveCountScope() {
  for (std::size_t index = 0; index < start_.size(); ++index) {
    start_[index] =
        floating_solve_count(static_cast<FloatingSolveSite>(index));
  }
}

std::uint64_t
FloatingSolveCountScope::count(const FloatingSolveSite site) const {
  const auto index = static_cast<std::size_t>(site);
  return floating_solve_count(site) - start_[index];
}

std::uint64_t FloatingSolveCountScope::total() const {
  std::uint64_t sum = 0;
  for (std::size_t index = 0; index < start_.size(); ++index) {
    sum += count(static_cast<FloatingSolveSite>(index));
  }
  return sum;
}

const char *surface_cell_output_origin_name(
    const SurfaceCellOutputOrigin origin) {
  switch (origin) {
  case SurfaceCellOutputOrigin::None:
    return "None";
  case SurfaceCellOutputOrigin::CompletedSurfaceCells:
    return "CompletedSurfaceCells";
  case SurfaceCellOutputOrigin::SourceGridRecovery:
    return "SourceGridRecovery";
  case SurfaceCellOutputOrigin::LegacyFallback:
    return "LegacyFallback";
  case SurfaceCellOutputOrigin::InputMeshFallback:
    return "InputMeshFallback";
  case SurfaceCellOutputOrigin::Mixed:
    return "Mixed";
  }
  return "None";
}

} // namespace directional

namespace directional {

const char *surface_cell_consumption_kind_name(
    const SurfaceCellConsumptionKind kind) {
  switch (kind) {
  case SurfaceCellConsumptionKind::None:
    return "None";
  case SurfaceCellConsumptionKind::Full:
    return "Full";
  case SurfaceCellConsumptionKind::Partial:
    return "Partial";
  case SurfaceCellConsumptionKind::Discontinuous:
    return "Discontinuous";
  }
  return "None";
}

} // namespace directional
