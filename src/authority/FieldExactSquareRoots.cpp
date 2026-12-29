#include <directional/authority/FieldExactSquareRoots.h>

#include <algorithm>
#include <cstddef>

namespace directional::authority {
namespace {

using Rational = FieldExactRational;

constexpr std::size_t kWidthLimitBits = kFieldExactContinuationMagnitudeBits;

// Enclosure stages start at this many fractional bits and double until the
// width cap.
constexpr std::size_t kFirstStageBits = 16U;

Rational zero() { return Rational::from_integer(0); }

int sign_of(const Rational &value) {
  if (value < zero()) return -1;
  if (zero() < value) return 1;
  return 0;
}

// A quotient, product or sum of two operands is at most the sum of their widths
// plus one bit, so this keeps each such intermediate within the width limit.
bool operands_fit(const Rational &first, const Rational &second) {
  return first.magnitude_bits() + second.magnitude_bits() < kWidthLimitBits;
}

FieldExactSignDecision decision_of_sign(const int sign) {
  if (sign < 0) return FieldExactSignDecision::Negative;
  if (sign > 0) return FieldExactSignDecision::Positive;
  return FieldExactSignDecision::Zero;
}

} // namespace

std::optional<std::vector<FieldExactSquareClass>>
collect_square_classes(const std::vector<FieldExactSquareRootTerm> &terms) {
  std::vector<FieldExactSquareClass> classes;
  for (const auto &term : terms) {
    if (term.radicand < zero()) return std::nullopt;
    if (term.radicand.is_zero()) continue;
    bool merged = false;
    for (auto &squareClass : classes) {
      if (!operands_fit(term.radicand, squareClass.representative)) {
        return std::nullopt;
      }
      const auto root =
          (term.radicand / squareClass.representative).rational_square_root();
      if (!root.has_value()) continue;
      if (!operands_fit(squareClass.coefficient, *root) ||
          !operands_fit(term.coefficient, *root)) {
        return std::nullopt;
      }
      squareClass.coefficient = squareClass.coefficient + term.coefficient * *root;
      merged = true;
      break;
    }
    if (!merged) classes.push_back({term.radicand, term.coefficient});
  }
  // Classes whose coefficients cancel exactly contribute nothing.
  std::erase_if(classes, [](const FieldExactSquareClass &squareClass) {
    return squareClass.coefficient.is_zero();
  });
  return classes;
}

std::optional<FieldExactSignDecision>
decide_rational_plus_square_root_sum(
    const Rational &rational, const std::vector<FieldExactSquareRootTerm> &terms) {
  std::size_t widestInput = rational.magnitude_bits();
  for (const auto &term : terms) {
    if (term.radicand < zero()) return std::nullopt;
    widestInput = std::max({widestInput, term.coefficient.magnitude_bits(),
                            term.radicand.magnitude_bits()});
  }
  if (widestInput >= kWidthLimitBits) return FieldExactSignDecision::WidthExceeded;

  // Distinct square classes are linearly independent over the rationals, so a
  // nonempty remainder is irrational and cannot cancel the rational part.
  std::vector<FieldExactSquareRootTerm> remaining;
  if (const auto classes = collect_square_classes(terms)) {
    if (classes->empty()) return decision_of_sign(sign_of(rational));
    for (const auto &squareClass : *classes) {
      remaining.push_back({squareClass.coefficient, squareClass.representative});
    }
  } else {
    // A class operand is too wide to collect; enclosures decide over the terms.
    remaining = terms;
  }

  // Each stage's enclosure numerators stay within the width cap.
  const std::size_t maxStageBits = kWidthLimitBits - widestInput;
  std::size_t stageBits = std::min(kFirstStageBits, maxStageBits);
  for (;;) {
    Rational lower = rational;
    Rational upper = rational;
    for (const auto &term : remaining) {
      const auto bounds = term.radicand.sqrt_bounds(stageBits);
      if (!bounds.has_value()) return std::nullopt;
      const bool negative = term.coefficient < zero();
      const Rational &low = negative ? bounds->second : bounds->first;
      const Rational &high = negative ? bounds->first : bounds->second;
      lower = lower + term.coefficient * low;
      upper = upper + term.coefficient * high;
    }
    // Exact when every radicand is a rational square: the enclosure is a point.
    if (lower == upper) return decision_of_sign(sign_of(lower));
    if (zero() < lower) return FieldExactSignDecision::Positive;
    if (upper < zero()) return FieldExactSignDecision::Negative;
    if (stageBits == maxStageBits) return FieldExactSignDecision::Unresolved;
    stageBits = std::min(2 * stageBits, maxStageBits);
  }
}

} // namespace directional::authority
