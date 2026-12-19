// This file is part of Directional, a library for directional field processing.
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#pragma once

#ifndef DIRECTIONAL_AUTHORITY_GRID_AUTOMORPHISM_H
#define DIRECTIONAL_AUTHORITY_GRID_AUTOMORPHISM_H

#include <compare>
#include <cstdint>
#include <limits>
#include <utility>
#include <variant>

namespace directional::authority {

class QuarterTurn {
public:
  constexpr QuarterTurn() noexcept = default;

  [[nodiscard]] static constexpr QuarterTurn from_integer(int value) noexcept {
    const int normalized = ((value % 4) + 4) % 4;
    return QuarterTurn(static_cast<std::uint8_t>(normalized));
  }

  [[nodiscard]] constexpr std::uint8_t value() const noexcept { return value_; }

  [[nodiscard]] constexpr QuarterTurn inverse() const noexcept {
    return from_integer(-static_cast<int>(value_));
  }

  [[nodiscard]] friend constexpr QuarterTurn
  compose(QuarterTurn left, QuarterTurn right) noexcept {
    return from_integer(static_cast<int>(left.value_) +
                        static_cast<int>(right.value_));
  }

  auto operator<=>(const QuarterTurn &) const = default;

private:
  explicit constexpr QuarterTurn(std::uint8_t value) noexcept : value_(value) {}

  std::uint8_t value_ = 0;
};

// Reason a lattice operation refused before a signed 64-bit component would
// overflow. Each value names the component step that left the range.
enum class LatticeRangeFailure : std::uint8_t {
  SumOutOfRange,
  DifferenceOutOfRange,
  NegationOutOfRange,
};

// The value of a checked lattice operation, or the range failure that stopped it.
template <typename T> class LatticeResult {
public:
  constexpr explicit LatticeResult(T value) noexcept
      : state_(std::in_place_index<0>, value) {}
  constexpr explicit LatticeResult(LatticeRangeFailure failure) noexcept
      : state_(std::in_place_index<1>, failure) {}

  [[nodiscard]] constexpr bool has_value() const noexcept {
    return state_.index() == 0U;
  }
  [[nodiscard]] constexpr explicit operator bool() const noexcept {
    return has_value();
  }
  [[nodiscard]] constexpr const T &value() const & {
    return std::get<0>(state_);
  }
  // A temporary result yields its value by copy, so the value never dangles.
  [[nodiscard]] constexpr T value() && { return std::get<0>(std::move(state_)); }
  [[nodiscard]] constexpr LatticeRangeFailure failure() const {
    return std::get<1>(state_);
  }

private:
  std::variant<T, LatticeRangeFailure> state_;
};

// Each component is checked against the signed 64-bit limits with comparisons
// that cannot overflow. The comparisons are portable and constexpr, unlike
// __builtin_*_overflow.
namespace detail {

[[nodiscard]] constexpr LatticeResult<std::int64_t>
checked_component_sum(std::int64_t left, std::int64_t right) noexcept {
  constexpr std::int64_t low = std::numeric_limits<std::int64_t>::min();
  constexpr std::int64_t high = std::numeric_limits<std::int64_t>::max();
  if ((right > 0 && left > high - right) || (right < 0 && left < low - right)) {
    return LatticeResult<std::int64_t>(LatticeRangeFailure::SumOutOfRange);
  }
  return LatticeResult<std::int64_t>(left + right);
}

[[nodiscard]] constexpr LatticeResult<std::int64_t>
checked_component_difference(std::int64_t left, std::int64_t right) noexcept {
  constexpr std::int64_t low = std::numeric_limits<std::int64_t>::min();
  constexpr std::int64_t high = std::numeric_limits<std::int64_t>::max();
  if ((right < 0 && left > high + right) || (right > 0 && left < low + right)) {
    return LatticeResult<std::int64_t>(
        LatticeRangeFailure::DifferenceOutOfRange);
  }
  return LatticeResult<std::int64_t>(left - right);
}

[[nodiscard]] constexpr LatticeResult<std::int64_t>
checked_component_negation(std::int64_t value) noexcept {
  if (value == std::numeric_limits<std::int64_t>::min()) {
    return LatticeResult<std::int64_t>(LatticeRangeFailure::NegationOutOfRange);
  }
  return LatticeResult<std::int64_t>(-value);
}

} // namespace detail

struct LatticeTranslation {
  std::int64_t x = 0;
  std::int64_t y = 0;

  auto operator<=>(const LatticeTranslation &) const = default;
};

[[nodiscard]] constexpr LatticeResult<LatticeTranslation>
checked_add(LatticeTranslation left, LatticeTranslation right) noexcept {
  const auto x = detail::checked_component_sum(left.x, right.x);
  if (!x) return LatticeResult<LatticeTranslation>(x.failure());
  const auto y = detail::checked_component_sum(left.y, right.y);
  if (!y) return LatticeResult<LatticeTranslation>(y.failure());
  return LatticeResult<LatticeTranslation>(LatticeTranslation{x.value(), y.value()});
}

[[nodiscard]] constexpr LatticeResult<LatticeTranslation>
checked_subtract(LatticeTranslation left, LatticeTranslation right) noexcept {
  const auto x = detail::checked_component_difference(left.x, right.x);
  if (!x) return LatticeResult<LatticeTranslation>(x.failure());
  const auto y = detail::checked_component_difference(left.y, right.y);
  if (!y) return LatticeResult<LatticeTranslation>(y.failure());
  return LatticeResult<LatticeTranslation>(LatticeTranslation{x.value(), y.value()});
}

[[nodiscard]] constexpr LatticeResult<LatticeTranslation>
checked_negate(LatticeTranslation value) noexcept {
  const auto x = detail::checked_component_negation(value.x);
  if (!x) return LatticeResult<LatticeTranslation>(x.failure());
  const auto y = detail::checked_component_negation(value.y);
  if (!y) return LatticeResult<LatticeTranslation>(y.failure());
  return LatticeResult<LatticeTranslation>(LatticeTranslation{x.value(), y.value()});
}

// The sum of both components, refused when the sum leaves the signed 64-bit
// range. A caller that needs only the sign of x + y uses this total.
[[nodiscard]] constexpr LatticeResult<std::int64_t>
checked_component_total(LatticeTranslation value) noexcept {
  return detail::checked_component_sum(value.x, value.y);
}

// Rotates a lattice point by a quarter turn. Only the components that are
// negated by the turn can refuse.
[[nodiscard]] constexpr LatticeResult<LatticeTranslation>
checked_rotate(QuarterTurn rotation, LatticeTranslation value) noexcept {
  switch (rotation.value()) {
  case 0:
    return LatticeResult<LatticeTranslation>(value);
  case 1: {
    const auto y = detail::checked_component_negation(value.y);
    if (!y) return LatticeResult<LatticeTranslation>(y.failure());
    return LatticeResult<LatticeTranslation>(LatticeTranslation{y.value(), value.x});
  }
  case 2:
    return checked_negate(value);
  default: {
    const auto x = detail::checked_component_negation(value.x);
    if (!x) return LatticeResult<LatticeTranslation>(x.failure());
    return LatticeResult<LatticeTranslation>(LatticeTranslation{value.y, x.value()});
  }
  }
}

struct GridAutomorphism {
  QuarterTurn rotation;
  LatticeTranslation shift;

  [[nodiscard]] static constexpr GridAutomorphism identity() noexcept {
    return {QuarterTurn{}, {0, 0}};
  }

  // Applies the rotation, then the shift.
  [[nodiscard]] constexpr LatticeResult<LatticeTranslation>
  checked_apply(LatticeTranslation value) const noexcept {
    const auto rotated = checked_rotate(rotation, value);
    if (!rotated) return LatticeResult<LatticeTranslation>(rotated.failure());
    return checked_add(rotated.value(), shift);
  }

  [[nodiscard]] constexpr LatticeResult<GridAutomorphism>
  checked_inverse() const noexcept {
    const QuarterTurn inverseRotation = rotation.inverse();
    const auto negatedShift = checked_negate(shift);
    if (!negatedShift) {
      return LatticeResult<GridAutomorphism>(negatedShift.failure());
    }
    const auto inverseShift =
        checked_rotate(inverseRotation, negatedShift.value());
    if (!inverseShift) {
      return LatticeResult<GridAutomorphism>(inverseShift.failure());
    }
    return LatticeResult<GridAutomorphism>(
        GridAutomorphism{inverseRotation, inverseShift.value()});
  }

  auto operator<=>(const GridAutomorphism &) const = default;
};

// checked_compose(left, right) applies right first, then left.
[[nodiscard]] constexpr LatticeResult<GridAutomorphism>
checked_compose(const GridAutomorphism &left,
                const GridAutomorphism &right) noexcept {
  const auto rotatedShift = checked_rotate(left.rotation, right.shift);
  if (!rotatedShift) {
    return LatticeResult<GridAutomorphism>(rotatedShift.failure());
  }
  const auto shift = checked_add(rotatedShift.value(), left.shift);
  if (!shift) return LatticeResult<GridAutomorphism>(shift.failure());
  return LatticeResult<GridAutomorphism>(GridAutomorphism{
      compose(left.rotation, right.rotation), shift.value()});
}

} // namespace directional::authority

#endif // DIRECTIONAL_AUTHORITY_GRID_AUTOMORPHISM_H
