#!/usr/bin/env python3
"""CLAUDE_patch_sqmap_binary64.py (scratch only). Square map: when the exact elimination of a region's interior solve
refuses on the work budget and CLAUDE_SQMAP_BINARY64=1, the solve restarts in binary64 from the same assembled matrix,
the work budget is restored to its value before the solve, and the solution is taken as exact dyadic rationals (so the
exact orientation certificate that follows still checks every image). Default (switch off): the same exact solve and
the same refusals as before (the elimination now runs on copies)."""
P = "/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_vase_region/src/src/geometry/RegionSquareMap.cpp"
text = open(P).read()

helpers = '''namespace {
// SCRATCH BINARY64 FALLBACK: switch CLAUDE_SQMAP_BINARY64 exactly "1".
bool binary64_fallback_enabled() {
  const char *value = std::getenv("CLAUDE_SQMAP_BINARY64");
  return value != nullptr && std::string(value) == "1";
}

// Dense LU with partial pivoting on the assembled system, in binary64. The matrix and right-hand sides are converted
// once (the weights are dyadic with kWeightBits, so their conversion is exact). The solution comes back as ENumber
// values built from doubles, i.e. exact dyadic rationals of at most 53 significant bits.
bool binary64_solve(const std::vector<ENumber> &matrix, const std::vector<ENumber> &rightX,
                    const std::vector<ENumber> &rightY, const std::size_t n,
                    std::vector<ENumber> &x, std::vector<ENumber> &y) {
  std::vector<double> a(n * n), bx(n), by(n), xd(n), yd(n);
  for (std::size_t i = 0U; i < n * n; ++i) a[i] = static_cast<double>(matrix[i].to_double());
  for (std::size_t i = 0U; i < n; ++i) {
    bx[i] = static_cast<double>(rightX[i].to_double());
    by[i] = static_cast<double>(rightY[i].to_double());
  }
  for (std::size_t column = 0U; column < n; ++column) {
    std::size_t pivot = column;
    for (std::size_t row = column + 1U; row < n; ++row) {
      if (std::fabs(a[row * n + column]) > std::fabs(a[pivot * n + column])) pivot = row;
    }
    if (a[pivot * n + column] == 0.0) return false;
    if (pivot != column) {
      for (std::size_t k = 0U; k < n; ++k) std::swap(a[pivot * n + k], a[column * n + k]);
      std::swap(bx[pivot], bx[column]);
      std::swap(by[pivot], by[column]);
    }
    for (std::size_t row = column + 1U; row < n; ++row) {
      const double factor = a[row * n + column] / a[column * n + column];
      if (factor == 0.0) continue;
      for (std::size_t k = column; k < n; ++k) a[row * n + k] -= factor * a[column * n + k];
      bx[row] -= factor * bx[column];
      by[row] -= factor * by[column];
    }
  }
  for (std::size_t r = n; r-- > 0U;) {
    double sx = bx[r];
    double sy = by[r];
    for (std::size_t k = r + 1U; k < n; ++k) {
      sx -= a[r * n + k] * xd[k];
      sy -= a[r * n + k] * yd[k];
    }
    xd[r] = sx / a[r * n + r];
    yd[r] = sy / a[r * n + r];
  }
  for (std::size_t r = 0U; r < n; ++r) {
    x[r] = ENumber(xd[r]);
    y[r] = ENumber(yd[r]);
  }
  return true;
}
} // namespace

RegionSquareMapResult map_region_to_unit_square('''
anchor = "RegionSquareMapResult map_region_to_unit_square("
assert text.count(anchor) == 1, text.count(anchor)
text = text.replace(anchor, helpers, 1)

start_marker = "  for (std::size_t column = 0U; column < n; ++column) {\n    std::size_t pivot = column;\n"
end_marker = ("  for (std::size_t row = 0U; row < n; ++row) {\n"
              "    positions[freeVertices[row]] = FourSidedDiscPoint{x[row], y[row]};\n  }\n")
assert text.count(end_marker) == 1, text.count(end_marker)
alloc = text.index("  std::vector<ENumber> matrix(n * n, zero);")
s = text.index(start_marker, alloc)
e = text.index(end_marker, s) + len(end_marker)
new_solve = '''  // SCRATCH BINARY64 FALLBACK: the exact elimination runs on copies under the budget. When the budget refuses it and
  // CLAUDE_SQMAP_BINARY64=1, the solve restarts in binary64 from the same assembled matrix with the budget restored.
  const auto exact_solve = [&](std::vector<ENumber> matrix, std::vector<ENumber> rightX,
                               std::vector<ENumber> rightY, std::vector<ENumber> &x,
                               std::vector<ENumber> &y) -> std::optional<Reason> {
    for (std::size_t column = 0U; column < n; ++column) {
      std::size_t pivot = column;
      while (pivot < n && matrix[pivot * n + column] == zero) ++pivot;
      if (pivot == n) return Reason::SingularSystem;
      if (pivot != column) {
        for (std::size_t k = 0U; k < n; ++k) {
          std::swap(matrix[pivot * n + k], matrix[column * n + k]);
        }
        std::swap(rightX[pivot], rightX[column]);
        std::swap(rightY[pivot], rightY[column]);
      }
      for (std::size_t row = column + 1U; row < n; ++row) {
        if (matrix[row * n + column] == zero) continue;
        const auto factor =
            charged_quotient(work, matrix[row * n + column], matrix[column * n + column]);
        if (!factor) return Reason::WorkLimitExceeded;
        for (std::size_t k = column; k < n; ++k) {
          if (!subtract_charged_product(work, matrix[row * n + k], *factor,
                                        matrix[column * n + k])) {
            return Reason::WorkLimitExceeded;
          }
        }
        if (!subtract_charged_product(work, rightX[row], *factor, rightX[column]) ||
            !subtract_charged_product(work, rightY[row], *factor, rightY[column])) {
          return Reason::WorkLimitExceeded;
        }
      }
    }
    for (std::size_t r = n; r-- > 0U;) {
      ENumber sumX = rightX[r];
      ENumber sumY = rightY[r];
      for (std::size_t k = r + 1U; k < n; ++k) {
        if (!subtract_charged_product(work, sumX, matrix[r * n + k], x[k]) ||
            !subtract_charged_product(work, sumY, matrix[r * n + k], y[k])) {
          return Reason::WorkLimitExceeded;
        }
      }
      const auto solvedX = charged_quotient(work, sumX, matrix[r * n + r]);
      if (!solvedX) return Reason::WorkLimitExceeded;
      x[r] = *solvedX;
      const auto solvedY = charged_quotient(work, sumY, matrix[r * n + r]);
      if (!solvedY) return Reason::WorkLimitExceeded;
      y[r] = *solvedY;
    }
    return std::nullopt;
  };
  std::vector<ENumber> x(n, zero);
  std::vector<ENumber> y(n, zero);
  const WorkBudget workBeforeSolve = work;
  if (const auto failure = exact_solve(matrix, rightX, rightY, x, y)) {
    if (*failure != Reason::WorkLimitExceeded || !binary64_fallback_enabled()) {
      return refused(*failure, region);
    }
    work = workBeforeSolve;
    if (!binary64_solve(matrix, rightX, rightY, n, x, y)) return refused(Reason::SingularSystem, region);
    if (std::getenv("CLAUDE_SQMAP_PROBE") != nullptr) {  // SCRATCH PROBE
      std::cerr << "CLAUDE_SQMAP_BINARY64 region=" << region.index() << " free=" << n << "\\n";
    }
  }
  for (std::size_t row = 0U; row < n; ++row) {
    positions[freeVertices[row]] = FourSidedDiscPoint{x[row], y[row]};
  }
'''
text = text[:s] + new_solve + text[e:]
# includes for std::fabs and std::string
inc_anchor = "#include <cstdlib>\n#include <iostream>\n"
assert text.count(inc_anchor) == 1
text = text.replace(inc_anchor, "#include <cmath>\n#include <cstdlib>\n#include <iostream>\n#include <string>\n", 1)
open(P, "w").write(text)
print("binary64 fallback patched")
