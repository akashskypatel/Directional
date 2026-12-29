# CLAUDE_patch_solver_study.py: scratch-only edits to RegionSquareMap.cpp for round 17 task 1.
# Switches (all read at run time; defaults reproduce the combined copy with 48 weight bits and exact solves):
#   CLAUDE_SQMAP_WEIGHT_BITS=N          weight rounding bits (default 48; product value 32)
#   CLAUDE_SQMAP_ALWAYS_BINARY64=1      binary64 LU for every region, one exact-residual refinement step
#   CLAUDE_SQMAP_TIME=1                 per-region wall time and refusal reasons on stderr
#   CLAUDE_SQMAP_SNAP=1                 refinement statistics on stderr (residuals, correction, boundary scale)
#   CLAUDE_SQMAP_SNAP_EXACT=1           also solve exactly (unlimited budget, probe only) and print the max error
#   CLAUDE_SQMAP_SNAP_EXACT_MAXFREE=N   largest free count compared exactly (default 600)
import sys
path = sys.argv[1]
text = open(path).read()

def rep(old, new):
    global text
    count = text.count(old)
    assert count == 1, (count, old[:80])
    text = text.replace(old, new)

rep("#include <array>\n#include <cmath>\n",
    "#include <algorithm>\n#include <array>\n#include <chrono>\n#include <cmath>\n#include <optional>\n")

rep("""RegionSquareMapFailure refused(const Reason reason, const authority::NetworkRegionId region,
                               std::optional<std::size_t> triangle = std::nullopt) {
  return RegionSquareMapFailure{reason, region, triangle};
}
""", """RegionSquareMapFailure refused(const Reason reason, const authority::NetworkRegionId region,
                               std::optional<std::size_t> triangle = std::nullopt) {
  if (std::getenv("CLAUDE_SQMAP_TIME") != nullptr) {  // SCRATCH PROBE
    std::cerr << "CLAUDE_SQMAP_REFUSED region=" << region.index()
              << " reason=" << region_square_map_failure_reason_name(reason) << "\\n";
  }
  return RegionSquareMapFailure{reason, region, triangle};
}
""")

rep("constexpr long kWeightBits = 48;  // SCRATCH: combined copy uses 48 (CLAUDE_robust)\n",
"""// SCRATCH: weight bits from CLAUDE_SQMAP_WEIGHT_BITS (default 48, the combined copy's value; product 32).
long weight_bits() {
  static const long bits = [] {
    const char *value = std::getenv("CLAUDE_SQMAP_WEIGHT_BITS");
    return value != nullptr ? std::atol(value) : 48L;
  }();
  return bits;
}

// SCRATCH TIMER (CLAUDE_SQMAP_TIME=1): wall time of one region's square map, printed when the map returns.
class SquareMapTimer {
public:
  explicit SquareMapTimer(const authority::NetworkRegionId region)
      : region_(region), start_(std::chrono::steady_clock::now()),
        enabled_(std::getenv("CLAUDE_SQMAP_TIME") != nullptr) {}
  ~SquareMapTimer() {
    if (!enabled_) return;
    const double seconds =
        std::chrono::duration<double>(std::chrono::steady_clock::now() - start_).count();
    std::cerr << "CLAUDE_SQMAP_TIME region=" << region_.index() << " free=" << free_
              << " seconds=" << seconds << "\\n";
  }
  void set_free(const std::size_t free) { free_ = free; }

private:
  authority::NetworkRegionId region_;
  std::chrono::steady_clock::time_point start_;
  bool enabled_;
  std::size_t free_ = 0U;
};
""")

rep("  return kWeightBits + 1 - (bit_length(value.get_num()) - bit_length(value.get_den()));",
    "  return weight_bits() + 1 - (bit_length(value.get_num()) - bit_length(value.get_den()));")
rep("  const long e = (leading_exponent(value) + kWeightBits + 2) / 2;",
    "  const long e = (leading_exponent(value) + weight_bits() + 2) / 2;")

rep("  const authority::NetworkRegionId region = triangulation.region;\n",
    "  const authority::NetworkRegionId region = triangulation.region;\n"
    "  SquareMapTimer timer(region);\n")

rep("  const std::size_t n = freeVertices.size();\n",
    "  const std::size_t n = freeVertices.size();\n  timer.set_free(n);\n")

helpers = """
// SCRATCH ALWAYS BINARY64 (CLAUDE_SQMAP_ALWAYS_BINARY64=1): the solve runs in binary64 for every region. The LU factors
// are kept for one step of iterative refinement. The residual b - A x is exact in rationals and is rounded to binary64
// only as the correction's right-hand side. The certificate after the solve stays exact.
bool env_is_one(const char *name) {
  const char *value = std::getenv(name);
  return value != nullptr && std::string(value) == "1";
}

bool binary64_always_enabled() { return env_is_one("CLAUDE_SQMAP_ALWAYS_BINARY64"); }

std::size_t exact_compare_limit() {
  const char *value = std::getenv("CLAUDE_SQMAP_SNAP_EXACT_MAXFREE");
  return value != nullptr ? static_cast<std::size_t>(std::strtoull(value, nullptr, 10)) : 600U;
}

struct Binary64Lu {
  std::size_t n = 0U;
  std::vector<double> lu;          // unit-lower multipliers below the diagonal, U on and above it
  std::vector<std::size_t> pivot;  // row exchanged with row k at step k
};

// Dense LU with partial pivoting, whole-row exchanges (PA = LU).
bool binary64_factor(const std::vector<ENumber> &matrix, const std::size_t n, Binary64Lu &f) {
  f.n = n;
  f.lu.assign(n * n, 0.0);
  f.pivot.assign(n, 0U);
  for (std::size_t i = 0U; i < n * n; ++i) f.lu[i] = static_cast<double>(matrix[i].to_double());
  std::vector<double> &a = f.lu;
  for (std::size_t column = 0U; column < n; ++column) {
    std::size_t pivot = column;
    for (std::size_t row = column + 1U; row < n; ++row) {
      if (std::fabs(a[row * n + column]) > std::fabs(a[pivot * n + column])) pivot = row;
    }
    f.pivot[column] = pivot;
    if (a[pivot * n + column] == 0.0) return false;
    if (pivot != column) {
      for (std::size_t k = 0U; k < n; ++k) std::swap(a[pivot * n + k], a[column * n + k]);
    }
    for (std::size_t row = column + 1U; row < n; ++row) {
      const double factor = a[row * n + column] / a[column * n + column];
      a[row * n + column] = factor;
      if (factor == 0.0) continue;
      for (std::size_t k = column + 1U; k < n; ++k) a[row * n + k] -= factor * a[column * n + k];
    }
  }
  return true;
}

// Solves A x = b with the stored factors; b is overwritten by x.
void binary64_substitute(const Binary64Lu &f, std::vector<double> &b) {
  const std::size_t n = f.n;
  for (std::size_t k = 0U; k < n; ++k) std::swap(b[k], b[f.pivot[k]]);
  for (std::size_t row = 1U; row < n; ++row) {
    for (std::size_t k = 0U; k < row; ++k) b[row] -= f.lu[row * n + k] * b[k];
  }
  for (std::size_t r = n; r-- > 0U;) {
    for (std::size_t k = r + 1U; k < n; ++k) b[r] -= f.lu[r * n + k] * b[k];
    b[r] /= f.lu[r * n + r];
  }
}

// rhs - matrix * sol, exact in rationals, rounded to binary64 (mpq get_d truncates toward zero).
std::vector<double> exact_residual(const std::vector<ENumber> &matrix, const std::vector<ENumber> &rhs,
                                   const std::vector<double> &sol, const std::size_t n) {
  std::vector<mpq_class> solution(n);
  for (std::size_t k = 0U; k < n; ++k) solution[k] = mpq_class(sol[k]);
  std::vector<double> residual(n, 0.0);
  for (std::size_t row = 0U; row < n; ++row) {
    mpq_class acc = rhs[row].raw();
    for (std::size_t k = 0U; k < n; ++k) {
      const mpq_class &a = matrix[row * n + k].raw();
      if (mpq_sgn(a.get_mpq_t()) != 0) acc -= a * solution[k];
    }
    residual[row] = acc.get_d();
  }
  return residual;
}

double max_abs_entry(const std::vector<double> &v) {
  double largest = 0.0;
  for (const double e : v) largest = std::max(largest, std::fabs(e));
  return largest;
}

struct RefinedSolve {
  double residualX = 0.0, residualY = 0.0;      // max |b - A x0| before the step
  double correctionX = 0.0, correctionY = 0.0;  // max |d| of the refinement step
  double afterX = 0.0, afterY = 0.0;            // max |b - A x1| after the step (probe only)
};

// One binary64 LU, one refinement step with the exact residual, solution rounded to binary64.
std::optional<RefinedSolve> binary64_refined_solve(const std::vector<ENumber> &matrix,
                                                   const std::vector<ENumber> &rightX,
                                                   const std::vector<ENumber> &rightY,
                                                   const std::size_t n, std::vector<ENumber> &x,
                                                   std::vector<ENumber> &y) {
  Binary64Lu factors;
  if (!binary64_factor(matrix, n, factors)) return std::nullopt;
  std::vector<double> xd(n), yd(n);
  for (std::size_t i = 0U; i < n; ++i) {
    xd[i] = static_cast<double>(rightX[i].to_double());
    yd[i] = static_cast<double>(rightY[i].to_double());
  }
  binary64_substitute(factors, xd);
  binary64_substitute(factors, yd);
  RefinedSolve stats;
  std::vector<double> rx = exact_residual(matrix, rightX, xd, n);
  std::vector<double> ry = exact_residual(matrix, rightY, yd, n);
  stats.residualX = max_abs_entry(rx);
  stats.residualY = max_abs_entry(ry);
  binary64_substitute(factors, rx);
  binary64_substitute(factors, ry);
  stats.correctionX = max_abs_entry(rx);
  stats.correctionY = max_abs_entry(ry);
  for (std::size_t i = 0U; i < n; ++i) {
    xd[i] += rx[i];
    yd[i] += ry[i];
  }
  if (env_is_one("CLAUDE_SQMAP_SNAP")) {  // SCRATCH PROBE
    stats.afterX = max_abs_entry(exact_residual(matrix, rightX, xd, n));
    stats.afterY = max_abs_entry(exact_residual(matrix, rightY, yd, n));
  }
  for (std::size_t i = 0U; i < n; ++i) {
    x[i] = ENumber(xd[i]);
    y[i] = ENumber(yd[i]);
  }
  return stats;
}
"""
rep("""  for (std::size_t r = 0U; r < n; ++r) {
    x[r] = ENumber(xd[r]);
    y[r] = ENumber(yd[r]);
  }
  return true;
}
} // namespace
""", """  for (std::size_t r = 0U; r < n; ++r) {
    x[r] = ENumber(xd[r]);
    y[r] = ENumber(yd[r]);
  }
  return true;
}
""" + helpers + "} // namespace\n")

rep("""  if (const auto failure = exact_solve(matrix, rightX, rightY, x, y)) {
    if (*failure != Reason::WorkLimitExceeded || !binary64_fallback_enabled()) {""",
"""  if (binary64_always_enabled()) {  // SCRATCH ALWAYS BINARY64
    const auto stats = binary64_refined_solve(matrix, rightX, rightY, n, x, y);
    if (!stats) return refused(Reason::SingularSystem, region);
    if (env_is_one("CLAUDE_SQMAP_SNAP")) {  // SCRATCH PROBE
      double sourceBoundary = 0.0;
      double shortestEdge = std::numeric_limits<double>::infinity();
      for (std::size_t b = 0U; b < triangulation.boundary.size(); ++b) {
        const std::size_t next = (b + 1U) % triangulation.boundary.size();
        const auto p = evaluate_exact_source_point(
            sourceVertices, triangulation.vertices[triangulation.boundary[b].vertex]);
        const auto q = evaluate_exact_source_point(
            sourceVertices, triangulation.vertices[triangulation.boundary[next].vertex]);
        if (!p || !q) continue;
        const double length = (*p - *q).norm();
        sourceBoundary += length;
        shortestEdge = std::min(shortestEdge, length);
      }
      std::cerr << "CLAUDE_SQMAP_SNAP region=" << region.index() << " free=" << n
                << " residual0=" << stats->residualX << "," << stats->residualY
                << " correction=" << stats->correctionX << "," << stats->correctionY
                << " residual1=" << stats->afterX << "," << stats->afterY
                << " boundary_length=" << sourceBoundary << " shortest_edge=" << shortestEdge
                << "\\n";
      if (env_is_one("CLAUDE_SQMAP_SNAP_EXACT") && n <= exact_compare_limit()) {  // SCRATCH PROBE
        const WorkBudget saved = work;
        work = WorkBudget(std::numeric_limits<std::size_t>::max());
        std::vector<ENumber> exactX(n, zero);
        std::vector<ENumber> exactY(n, zero);
        const auto failure = exact_solve(matrix, rightX, rightY, exactX, exactY);
        work = saved;
        if (failure) {
          std::cerr << "CLAUDE_SQMAP_SNAP_EXACT region=" << region.index() << " exact-failed\\n";
        } else {
          double errorX = 0.0;
          double errorY = 0.0;
          for (std::size_t i = 0U; i < n; ++i) {
            const mpq_class dx = x[i].raw() - exactX[i].raw();
            const mpq_class dy = y[i].raw() - exactY[i].raw();
            errorX = std::max(errorX, std::fabs(dx.get_d()));
            errorY = std::max(errorY, std::fabs(dy.get_d()));
          }
          std::cerr << "CLAUDE_SQMAP_SNAP_EXACT region=" << region.index() << " free=" << n
                    << " error=" << errorX << "," << errorY << "\\n";
        }
      }
    }
  } else if (const auto failure = exact_solve(matrix, rightX, rightY, x, y)) {
    if (*failure != Reason::WorkLimitExceeded || !binary64_fallback_enabled()) {""")

open(path, 'w').write(text)
print("CLAUDE_PATCH_OK", path)
