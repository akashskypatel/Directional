// This file is part of Directional, a library for directional field processing.
// Copyright (C) 2025 Amir Vaxman <avaxman@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#pragma once

#ifndef DIRECTIONAL_NUMERICS_ENUMBER_GMP_HEADER_FILE
#define DIRECTIONAL_NUMERICS_ENUMBER_GMP_HEADER_FILE

#include <gmpxx.h>

#include <cstddef>
#include <limits>
#include <optional>
#include <string>

// This is a wrapper around GMP that allows to seemlessly use the ENumber and
// EInt (big integer) number types when GMP is installed.

/**
 * @file ENumberGMP.h
 * @brief Exact rational number backend using GMP.
 *
 * Wraps GMP integer and rational operations behind the EInt and ENumber types used by exact geometry. This header is selected when the GMP backend is enabled.
 */

namespace numerics_gmp_detail {
// Exact conversion of a long long, with no cast through signed long.
inline mpz_class from_long_long(const long long v) {
  const unsigned long long magnitude =
      v < 0 ? 0ULL - static_cast<unsigned long long>(v) : static_cast<unsigned long long>(v);
  mpz_class result;
  mpz_import(result.get_mpz_t(), 1, -1, sizeof magnitude, 0, 0, &magnitude);
  if (v < 0) mpz_neg(result.get_mpz_t(), result.get_mpz_t());
  return result;
}
} // namespace numerics_gmp_detail

/** @brief RAII wrapper around mpz_class-style integer operations used by ENumber. */
class EInt {
public:
  mpz_class value;

  EInt() : value(0) {}
  // Exact for every long long: the magnitude is imported as one unsigned long
  // long word, so the width of signed long (32 bits on LLP64) is never used.
  EInt(long long v) : value(numerics_gmp_detail::from_long_long(v)) {}
  EInt(const mpz_class &v) : value(v) {}
  EInt(const EInt &other) = default;

  EInt &operator=(const EInt &other) = default;

  EInt abs() const { return EInt(::abs(value)); }

  /// Number of GMP limbs in the stored magnitude; a deterministic size measure.
  [[nodiscard]] std::size_t limb_count() const noexcept {
    return mpz_size(value.get_mpz_t());
  }

  /**
   * @brief Deterministic bit-width measure of the stored magnitude.
   *
   * Backend-independent size unit shared with the fallback BigInteger backend,
   * so a magnitude policy expressed in bits means the same thing in either
   * build. It is never a numeric value.
   */
  [[nodiscard]] std::size_t magnitude_bits() const noexcept {
    return mpz_sgn(value.get_mpz_t()) == 0
               ? 0U
               : mpz_sizeinbase(value.get_mpz_t(), 2);
  }

  // The value as a long long; exact whenever it fits, which callers require.
  long long convert() const {
    if (magnitude_bits() > 64U) return value.get_si(); // out of contract
    unsigned long long magnitude = 0U;
    if (mpz_sgn(value.get_mpz_t()) != 0) {
      mpz_export(&magnitude, nullptr, -1, sizeof magnitude, 0, 0, value.get_mpz_t());
    }
    return value < 0 ? static_cast<long long>(0ULL - magnitude)
                     : static_cast<long long>(magnitude);
  }

  /// The value as a std::size_t, or nothing when it is negative or exceeds the
  /// largest std::size_t. Exact on every platform, unlike a cast through
  /// unsigned long, which is 32 bits on LLP64.
  [[nodiscard]] std::optional<std::size_t> to_size() const {
    if (value < 0 || magnitude_bits() > std::numeric_limits<std::size_t>::digits) {
      return std::nullopt;
    }
    std::size_t result = 0U;
    if (mpz_sgn(value.get_mpz_t()) != 0) {
      mpz_export(&result, nullptr, -1, sizeof result, 0, 0, value.get_mpz_t());
    }
    return result;
  }

  std::string to_string() const { return value.get_str(); }

  EInt operator+(const EInt &other) const { return EInt(value + other.value); }
  EInt operator-(const EInt &other) const { return EInt(value - other.value); }
  EInt operator-() const { return EInt(-value); }
  EInt operator*(const EInt &other) const { return EInt(value * other.value); }
  EInt operator/(const EInt &other) const { return EInt(value / other.value); }
  EInt operator%(const EInt &other) const { return EInt(value % other.value); }

  EInt &operator+=(const EInt &other) {
    value += other.value;
    return *this;
  }
  EInt &operator-=(const EInt &other) {
    value -= other.value;
    return *this;
  }
  EInt &operator*=(const EInt &other) {
    value *= other.value;
    return *this;
  }
  EInt &operator/=(const EInt &other) {
    value /= other.value;
    return *this;
  }

  bool operator==(const EInt &other) const { return value == other.value; }
  bool operator!=(const EInt &other) const { return value != other.value; }
  bool operator<(const EInt &other) const { return value < other.value; }
  bool operator<=(const EInt &other) const { return value <= other.value; }
  bool operator>(const EInt &other) const { return value > other.value; }
  bool operator>=(const EInt &other) const { return value >= other.value; }

  friend std::ostream &operator<<(std::ostream &os, const EInt &ei) {
    os << ei.value;
    return os;
  }

  const mpz_class &raw() const { return value; }
};

EInt gcd(EInt a, EInt b);



/** @brief Exact rational number implemented with GMP-backed numerator and denominator. */
class ENumber {
public:
  mpq_class value;

  ENumber() : value(0) {}
  ENumber(double x, [[maybe_unused]] double tol = 1e-9) : value(x) {}

  ENumber(const EInt &_num, const EInt &_den, bool simplify = true) {
    value = mpq_class(_num.value, _den.value);
    if (simplify)
      value.canonicalize();
  }

  ENumber(const EInt &_num) : value(mpq_class(_num.value)) {}
  ENumber(const mpq_class &val) : value(val) {}

  ENumber(const ENumber &other) = default;
  ENumber &operator=(const ENumber &other) = default;

  ENumber operator+(const ENumber &b) const { return ENumber(value + b.value); }
  ENumber operator-(const ENumber &b) const { return ENumber(value - b.value); }
  ENumber operator-() const { return ENumber(-value); }
  ENumber operator*(const ENumber &b) const { return ENumber(value * b.value); }
  ENumber operator/(const ENumber &b) const { return ENumber(value / b.value); }

  ENumber &operator+=(const ENumber &b) {
    value += b.value;
    return *this;
  }
  ENumber &operator/=(const ENumber &b) {
    value /= b.value;
    return *this;
  }

  bool operator==(const ENumber &b) const { return value == b.value; }
  bool operator!=(const ENumber &b) const { return value != b.value; }
  bool operator<(const ENumber &b) const { return value < b.value; }
  bool operator<=(const ENumber &b) const { return value <= b.value; }
  bool operator>(const ENumber &b) const { return value > b.value; }
  bool operator>=(const ENumber &b) const { return value >= b.value; }

  ENumber abs() const { return ENumber(::abs(value)); }

  long double to_double([[maybe_unused]] int maxDigits = 12) const { return value.get_d(); }

  EInt num() const { return EInt(value.get_num()); }
  EInt den() const { return EInt(value.get_den()); }

  const mpq_class &raw() const { return value; }
};

EInt enumber_num(const ENumber &value);

EInt enumber_den(const ENumber &value);

#endif // DIRECTIONAL_NUMERICS_ENUMBER_GMP_HEADER_FILE
