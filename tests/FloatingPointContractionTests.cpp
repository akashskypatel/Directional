// Exact-tie witness for the floating-point contraction policy (E02-T01).
//
// With a = d = 2^27 + 1 and b = c = 2^27 - 1 the exact predicate a*d - b*c is zero:
// both products equal 2^54 - 1 exactly. Each product rounds to 2^54 (ties to even),
// so separate evaluation keeps the tie. A fused evaluation keeps the exact product
// and leaves the rounding error of b*c, which is -1.
//
// The project policy (-ffp-contract=off, /fp:precise) must keep the tie. If
// contraction returns, the first test fails.

#include <gtest/gtest.h>

#include <cmath>

namespace {

// Volatile inputs keep the compiler from folding the predicate at compile time.
volatile double kA = 134217729.0;  // 2^27 + 1
volatile double kB = 134217727.0;  // 2^27 - 1
volatile double kC = 134217729.0;  // 2^27 + 1
volatile double kD = 134217727.0;  // 2^27 - 1

// On x86-64 the baseline has no FMA instructions, so a plain build could not
// contract this expression. The target attribute enables FMA for this function
// only, so contraction can change it on Linux. On arm64 FMA is always available.
#if defined(__x86_64__) && (defined(__GNUC__) || defined(__clang__))
__attribute__((target("fma")))
#endif
double exact_tie_predicate(double a, double b, double c, double d) {
  return a * d - b * c;
}

}  // namespace

TEST(FloatingPointContraction, ExactTieStaysZeroUnderProjectPolicy) {
  const double a = kA;
  const double b = kB;
  const double c = kC;
  const double d = kD;
  EXPECT_EQ(exact_tie_predicate(a, b, c, d), 0.0);
}

TEST(FloatingPointContraction, FusedEvaluationOfTheSameInputsBreaksTheTie) {
  // This checks the witness itself, not the policy. It fails if the inputs stop
  // producing a fused-versus-separate difference, so the tie test above would prove nothing.
  const double a = kA;
  const double b = kB;
  const double c = kC;
  const double d = kD;
  EXPECT_EQ(b * c, 18014398509481984.0);  // 2^54: each product rounds up to a power of two
  EXPECT_EQ(std::fma(a, d, -(b * c)), -1.0);
}
