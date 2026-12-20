#pragma once

#include <directional/authority/FieldTransportAtlas.h>

#include <cstdint>
#include <optional>
#include <vector>

namespace directional::authority {

/** The term coefficient * sqrt(radicand) of a sum of square roots. */
struct FieldExactSquareRootTerm {
  FieldExactRational coefficient;
  FieldExactRational radicand;
};

/**
 * The square class of a nonzero coefficient: coefficient * sqrt(representative).
 * Two radicands share a class when their ratio is the square of a rational.
 */
struct FieldExactSquareClass {
  FieldExactRational representative;
  FieldExactRational coefficient;
};

/** Certified sign of a rational plus a sum of square roots. */
enum class FieldExactSignDecision : std::uint8_t {
  Negative,
  Zero,
  Positive,
  Unresolved,    ///< undecided by enclosures refined up to the width cap
  WidthExceeded, ///< an input is already wider than the continuation width cap
};

/**
 * Collects the terms by square class, dropping classes whose coefficients
 * cancel exactly. Nullopt when a class operand would exceed the continuation
 * width cap. Radicands must be nonnegative; zero radicands contribute nothing.
 */
[[nodiscard]] std::optional<std::vector<FieldExactSquareClass>>
collect_square_classes(const std::vector<FieldExactSquareRootTerm> &terms);

/**
 * Sign of rational + sum(coefficient * sqrt(radicand)). Exact cancellation of
 * the square classes gives the sign of the rational part. Otherwise the sign
 * is read from dyadic enclosures refined up to the width cap: the largest
 * stage is kFieldExactContinuationMagnitudeBits minus the widest input, and a
 * sign still undecided at that stage is Unresolved. Nullopt for a negative
 * radicand.
 */
[[nodiscard]] std::optional<FieldExactSignDecision>
decide_rational_plus_square_root_sum(
    const FieldExactRational &rational,
    const std::vector<FieldExactSquareRootTerm> &terms);

} // namespace directional::authority
