// This file is part of Directional, a library for directional field processing.
// Copyright (C) 2025 Amir Vaxman <avaxman@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#pragma once

#ifndef DIRECTIONAL_NUMERICS_EXACT_GEOMETRY_H
#define DIRECTIONAL_NUMERICS_EXACT_GEOMETRY_H

#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <deque>
#include <ostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include <Eigen/Dense>
#include <Eigen/Sparse>

#ifdef USE_GMP_ENABLED
#include <directional/numerics/ENumberGMP.h>
#else
#include <directional/numerics/ExactNumber.h>
#endif

// This header file concentrates geometric operations on vectors, segments,
// lines, and arrangement in exact rational numbers.

/**
 * @file ExactGeometry.h
 * @brief Exact two-dimensional geometry predicates and constructions.
 *
 * Provides exact vectors, segments, lines, line pencils, intersections, area computations, and helper routines used by the N-function mesher to avoid floating-point robustness failures.
 */

namespace directional {

template <size_t Size> class EVector {
public:
  EVector() : data(Size) {}

  // Other methods can be added as needed
  const ENumber &operator[](const size_t index) const { return data[index]; }

  ENumber &operator[](const size_t index) { return data[index]; }

  EVector<Size> operator+(const EVector<Size> &ev) const {
    EVector<Size> newVec;
    for (size_t i = 0; i < Size; i++)
      newVec.data[i] = data[i] + ev.data[i];

    return newVec;
  }
  EVector<Size> operator-() const {
    EVector<Size> newVec;
    for (size_t i = 0; i < Size; i++)
      newVec.data[i] = -data[i];

    return newVec;
  }
  EVector<Size> operator-(const EVector<Size> &ev) const {
    EVector<Size> newVec;
    for (size_t i = 0; i < Size; i++)
      newVec.data[i] = data[i] - ev.data[i];

    return newVec;
  }

  EVector<Size> operator*(const ENumber &s) const {
    EVector<Size> newVec;
    for (size_t i = 0; i < Size; i++)
      newVec.data[i] = data[i] * s;

    return newVec;
  }

  bool operator==(const EVector<Size> &ev) const {
    bool equal = true;
    for (size_t i = 0; i < Size; i++)
      equal = equal & (ev.data[i] == data[i]);
    return equal;
  }

  // for the sake of sorting
  bool operator<(const EVector<Size> &ev) const {
    for (size_t i = 0; i < Size; i++)
      if (data[i] != ev.data[i])
        return data[i] < ev.data[i];
    return false;
  }

  EVector(const std::initializer_list<ENumber> &args) {
    data.insert(data.end(), args.begin(), args.end());
  }

  EVector(const EVector<Size> &evec) = default;
  EVector &operator=(const EVector<Size> &evec) = default;

  Eigen::RowVectorXd to_double() const {
    Eigen::RowVectorXd doubleVec(Size);
    for (size_t i = 0; i < Size; i++)
      doubleVec(i) = static_cast<double>(data[i].to_double());
    return doubleVec;
  }

  ENumber cross(const EVector<Size> &evec) const {
    static_assert("This method only works for Size==2" && Size == 2);
    return data[0] * evec.data[1] - data[1] * evec.data[0];
  }

  ENumber max_abs() const {
    ENumber maxAbs(-1);
    for (size_t i = 0; i < Size; i++)
      if (data[i].abs() > maxAbs)
        maxAbs = data[i].abs();
    return maxAbs;
  }

  ENumber operator*(const EVector<Size> &evec) const {
    ENumber dotProd(0);
    for (size_t i = 0; i < Size; i++)
      dotProd += data[i] * evec.data[i];
    return dotProd;
  }

  template <size_t _Size>
  friend std::ostream &operator<<(std::ostream &os, const EVector<_Size> &evec);

  /*void canonicalize(){
   for (int i=0;i<Size;i++)
   data[i].canonicalize();
   }*/

  // protected:
  std::vector<ENumber> data;
};

template <size_t Size>
EVector<Size> operator*(ENumber scalar, const EVector<Size> &vec) {
  return vec * scalar; // Leverage the previous operator*
}

template <size_t Size>
std::ostream &operator<<(std::ostream &os, const EVector<Size> &evec) {
  os << "(";
  for (size_t i = 0; i < Size - 1; i++)
    os << evec[i].to_double() << ",";
  os << evec[Size - 1].to_double() << ")";
  return os;
}

typedef EVector<2> EVector2;
typedef EVector<3> EVector3;

/** @brief Exact 2D segment represented by two endpoints. */
struct Segment2 {
public:
  EVector2 source, target;
  Segment2(const EVector2 &_source, const EVector2 &_target) {
    source = _source;
    target = _target;
  }

  Segment2(const Segment2 &seg2) = default;
  Segment2 &operator=(const Segment2 &seg2) = default;

  Segment2() {}

  friend std::ostream &operator<<(std::ostream &os, const Segment2 &seg);
};

std::ostream &operator<<(std::ostream &os, const Segment2 &seg);

/** @brief Exact implicit 2D line with integer/rational coefficients. */
struct Line2 {
public:
  EVector2 point, direction;
  Line2(const EVector2 &_point, const EVector2 &_direction) {
    point = _point;
    direction = _direction;
  }

  friend std::ostream &operator<<(std::ostream &os, const Line2 &seg);

  ENumber point_param(const EVector2 &p)
      const { // if the point is not on the line, this is the parameter of the
              // orthogonally-projected point
    return (direction * (p - point)) / (direction * direction);
  }
};

std::ostream &operator<<(std::ostream &os, const Line2 &line);

/** @brief Family of parallel or related exact lines generated from a base line. */
struct LinePencil {
  int numLines;
  EVector2 direction; // the mutual direction along the line
  EVector2 p0, pVec;  // p0 is the origin of the first line. pVec is the vector
                      // between the origins of the lines (p0(I+1)-p0(I) = pvec)

  inline Line2 line(const int lineNum) const {
    return Line2(p0 + pVec * ENumber(lineNum), direction);
  }
};

ENumber squaredDistance(const EVector3 &v1, const EVector3 &v2);

// produces y = M*x
void exactSparseMult(const Eigen::SparseMatrix<int> &M,
                            const std::vector<ENumber> &x,
                            std::vector<ENumber> &y);

void exactDenseMult(const Eigen::MatrixXi &nM, const Eigen::MatrixXi &dM,
                           const std::vector<ENumber> &x,
                           std::vector<ENumber> &y);

// This assumes components is already resized to the correct |v|
// not very efficient but probably not terrible
int connectedComponents(const std::vector<std::pair<int, int>> &matches,
                               std::vector<int> &components);

int line_line_intersection(const Line2 &line1, const Line2 &line2,
                                  ENumber &t1, ENumber &t2);

// returns a generator for the grid of intersections, parameterized by p00 +
// pVec1*isoValue1 + pVec2*isoValue2, txp00 is the t(1 or 2) of the p00 point in
// each respective line dtx (1 or 2) is the dt going along each pVecx (1 or 2)
// for iso1 and iso2 in the respective line pencil ranges
// result = 2 is only acceptable if |lp2| = 1, not handling parallel full line
// pencils (shouldn't be unless the parameterization is degenerate).
/*
 * Scalar implementation of line-pencil intersection.
 *
 * Compared with the former Eigen-expression implementation, this version:
 * - computes the determinant once;
 * - computes one reciprocal and multiplies by it, avoiding six divisions;
 * - avoids temporary EVector/Eigen expressions in the hot path;
 * - uses runtime validation instead of release-disabled assertions.
 */
int linepencil_intersection(const LinePencil &lp1, const LinePencil &lp2,
                                   Eigen::Matrix<ENumber, 2, 1> &t00,
                                   Eigen::Matrix<ENumber, 2, 2> &I2dt,
                                   EInt &iso1Overlap);

/*
 * Specialized hot-path intersection between a line pencil and one line.
 * Only the first affine column is needed by triangle clipping, so this avoids
 * constructing a temporary LinePencil and avoids computing two unused values.
 */
int linepencil_single_line_intersection(
    const LinePencil &pencil, const EVector2 &linePoint,
    const EVector2 &lineDirection, ENumber &lineParameter0,
    ENumber &edgeParameter0, ENumber &lineParameterStep,
    ENumber &edgeParameterStep, EInt &overlapLine);

std::vector<std::pair<ENumber, ENumber>>
segment_segment_intersection(const Segment2 &seg1, const Segment2 &seg2);

std::vector<ENumber> line_segment_intersection(const Line2 &line,
                                                      const Segment2 &segment);

void line_triangle_intersection(const Line2 &line,
                                       const std::vector<EVector2> &triangle,
                                       bool &intEdge, bool &intFace,
                                       ENumber &inParam, ENumber &outParam);

/*
 * Intersect every line in a pencil with a CCW triangle.
 *
 * Optimizations relative to the original implementation:
 *
 * 1. The triangle is passed by const reference instead of copied.
 * 2. Dynamic Eigen matrices containing all per-line parameter pairs are
 *    eliminated.
 * 3. Per-line parameters are generated with an affine recurrence:
 *
 *      t(j + 1) = t(j) + dt
 *
 *    rather than constructing ENumber(j) and multiplying for every line.
 * 4. The triangle-edge parameter interval is known exactly to be [0, 1],
 *    because each temporary edge pencil uses the edge's source as p0 and the
 *    edge vector as its direction. Two exact point_param() divisions per edge
 *    are therefore removed.
 * 5. Output buffers are initialized in bulk and reused by callers when their
 *    capacity is retained.
 */
void linepencil_triangle_intersection(
    const LinePencil &lp, const std::vector<EVector2> &triangle,
    std::vector<bool> &intEdges, std::vector<bool> &intFaces,
    std::vector<ENumber> &inParams, std::vector<ENumber> &outParams,
    std::vector<std::vector<ENumber>> &triParams, const int triangleIndex = -1,
    const int localPencilIndex = -1, const int originalFunctionIndex = -1,
    const std::array<int, 3> *originalHalfedges = nullptr);

// according to this:
// https://math.stackexchange.com/questions/1450498/rational-ordering-of-vectors
ENumber slope_function(const EVector2 &vec);

double slope_function_double(const Eigen::RowVector2d &vec);

double signed_face_area(const std::vector<EVector2> &faceVectors);

ENumber triangle_area(const std::vector<EVector2> &tri);

void div_mod(const EInt a, const EInt b, EInt &q, EInt &r);

namespace exact_predicates {

// Exact predicates over binary64 inputs. Each finite binary64 coordinate is
// decoded to its exact dyadic value, so every sign below is the sign of the
// exact value of the stored inputs. There is no tolerance and no rounding.
using ExactPoint2 = std::array<ENumber, 2>;
using ExactPoint3 = std::array<ENumber, 3>;

/** Exact rational value of a finite binary64 number (signed zero is zero). */
inline ENumber exact_binary64(const double value) {
#ifdef USE_GMP_ENABLED
  // gmpxx converts a double with mpq_set_d, which is exact for finite values.
  return ENumber(mpq_class(value));
#else
  const std::uint64_t bits = std::bit_cast<std::uint64_t>(value);
  const bool negative = (bits >> 63U) != 0U;
  const int biased = static_cast<int>((bits >> 52U) & 0x7ffU);
  const std::uint64_t fraction = bits & ((std::uint64_t{1} << 52U) - 1U);
  const std::uint64_t mantissa =
      biased == 0 ? fraction : (fraction | (std::uint64_t{1} << 52U));
  // value = mantissa * 2^exponent
  const int exponent = (biased == 0 ? 1 : biased) - 1075;
  EInt numerator(static_cast<long long>(mantissa));
  EInt denominator(1);
  for (int k = 0; k < (exponent < 0 ? -exponent : exponent); ++k) {
    if (exponent < 0) {
      denominator = denominator * EInt(2);
    } else {
      numerator = numerator * EInt(2);
    }
  }
  if (negative) {
    numerator = -numerator;
  }
  return ENumber(numerator, denominator, true);
#endif
}

/** Sign of an exact value: -1, 0 or 1. */
inline int exact_sign(const ENumber &value) {
  const ENumber zero(EInt(0LL));
  return value < zero ? -1 : (zero < value ? 1 : 0);
}

inline ExactPoint2 exact_point(const double x, const double y) {
  return {exact_binary64(x), exact_binary64(y)};
}

inline ExactPoint3 exact_point(const Eigen::Vector3d &p) {
  return {exact_binary64(p.x()), exact_binary64(p.y()), exact_binary64(p.z())};
}

inline ExactPoint3 exact_sub(const ExactPoint3 &a, const ExactPoint3 &b) {
  return {a[0] - b[0], a[1] - b[1], a[2] - b[2]};
}

inline ExactPoint3 exact_add(const ExactPoint3 &a, const ExactPoint3 &b) {
  return {a[0] + b[0], a[1] + b[1], a[2] + b[2]};
}

inline ExactPoint3 exact_scale(const ENumber &s, const ExactPoint3 &a) {
  return {s * a[0], s * a[1], s * a[2]};
}

inline ExactPoint3 exact_cross(const ExactPoint3 &a, const ExactPoint3 &b) {
  return {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2],
          a[0] * b[1] - a[1] * b[0]};
}

inline ENumber exact_dot(const ExactPoint3 &a, const ExactPoint3 &b) {
  return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

inline bool exact_is_zero(const ExactPoint3 &a) {
  const ENumber zero(EInt(0LL));
  return a[0] == zero && a[1] == zero && a[2] == zero;
}

/** Newell-type vector area sum of consecutive cross products; for a planar
 *  polygon it is the oriented area vector. Exact. */
inline ExactPoint3 exact_polygon_normal(const std::vector<ExactPoint3> &polygon) {
  ExactPoint3 normal{ENumber(EInt(0LL)), ENumber(EInt(0LL)), ENumber(EInt(0LL))};
  for (std::size_t i = 0; i < polygon.size(); ++i) {
    normal = exact_add(
        normal, exact_cross(polygon[i], polygon[(i + 1) % polygon.size()]));
  }
  return normal;
}

/** Sign of the planar orientation of a, b, c: twice the signed area. */
inline int exact_orient2(const ExactPoint2 &a, const ExactPoint2 &b,
                         const ExactPoint2 &c) {
  const ENumber ux = b[0] - a[0];
  const ENumber uy = b[1] - a[1];
  const ENumber vx = c[0] - a[0];
  const ENumber vy = c[1] - a[1];
  return exact_sign(ux * vy - uy * vx);
}

/** Three-way order of two nonzero planar directions by counterclockwise angle
 *  from the positive x-axis, over [0, 2*pi). Returns -1 if a comes first, +1
 *  if b comes first, and 0 if a and b have the same direction. Uses only exact
 *  signs of coordinates and of the planar cross product, so it has no
 *  tolerance and no roots. The upper half-plane (y > 0, or y == 0 and x > 0)
 *  comes before the lower one. Opposite directions always lie in different
 *  half-planes, so two directions in one half-plane are equal exactly when
 *  they are collinear. A zero vector has no direction and is a precondition
 *  violation. */
inline int exact_direction_compare(const ExactPoint2 &a, const ExactPoint2 &b) {
  const auto half_plane = [](const ExactPoint2 &v) {
    const int ySign = exact_sign(v[1]);
    if (ySign != 0) {
      return ySign > 0 ? 0 : 1;
    }
    assert(exact_sign(v[0]) != 0 && "zero vector has no direction");
    return exact_sign(v[0]) > 0 ? 0 : 1;
  };
  const int halfA = half_plane(a);
  const int halfB = half_plane(b);
  if (halfA != halfB) {
    return halfA < halfB ? -1 : 1;
  }
  const ExactPoint2 origin{ENumber(EInt(0LL)), ENumber(EInt(0LL))};
  // A positive turn from a to b means b is counterclockwise of a, so a first.
  return -exact_orient2(origin, a, b);
}

/** Sign of the orientation of a, b, c seen with respect to the exact normal
 *  `normal`. Equals the planar orientation after an orthogonal projection onto
 *  the plane of `normal` for points in that plane. */
inline int exact_orient_on_normal(const ExactPoint3 &a, const ExactPoint3 &b,
                                  const ExactPoint3 &c,
                                  const ExactPoint3 &normal) {
  return exact_sign(exact_dot(
      exact_cross(exact_sub(b, a), exact_sub(c, a)), normal));
}

/** True if p lies on the closed segment ab. A degenerate segment contains
 *  only its endpoint. */
inline bool exact_point_on_closed_segment(const ExactPoint3 &p,
                                          const ExactPoint3 &a,
                                          const ExactPoint3 &b) {
  const ExactPoint3 direction = exact_sub(b, a);
  const ExactPoint3 offset = exact_sub(p, a);
  if (exact_is_zero(direction)) {
    return exact_is_zero(offset);
  }
  if (!exact_is_zero(exact_cross(direction, offset))) {
    return false;
  }
  const ENumber t = exact_dot(offset, direction);
  return exact_sign(t) >= 0 && !(exact_dot(direction, direction) < t);
}

/** True if p lies on the open segment ab (strictly between a and b). */
inline bool exact_point_on_open_segment(const ExactPoint3 &p,
                                        const ExactPoint3 &a,
                                        const ExactPoint3 &b) {
  const ExactPoint3 direction = exact_sub(b, a);
  const ExactPoint3 offset = exact_sub(p, a);
  if (exact_is_zero(direction) ||
      !exact_is_zero(exact_cross(direction, offset))) {
    return false;
  }
  const ENumber t = exact_dot(offset, direction);
  return exact_sign(t) > 0 && t < exact_dot(direction, direction);
}

/** Exact intersection of the closed segment p0p1 with a non-degenerate
 *  triangle abc whose plane the segment crosses transversally (Moller-Trumbore
 *  in exact rationals). Returns false when the segment is parallel to the
 *  plane; the caller handles a segment lying in the plane. */
inline bool exact_segment_triangle_hit(const ExactPoint3 &p0,
                                       const ExactPoint3 &p1,
                                       const ExactPoint3 &a,
                                       const ExactPoint3 &b,
                                       const ExactPoint3 &c,
                                       ExactPoint3 *hit = nullptr) {
  const ExactPoint3 direction = exact_sub(p1, p0);
  const ExactPoint3 edge1 = exact_sub(b, a);
  const ExactPoint3 edge2 = exact_sub(c, a);
  const ExactPoint3 pvec = exact_cross(direction, edge2);
  const ENumber determinant = exact_dot(edge1, pvec);
  if (exact_sign(determinant) == 0) {
    return false;
  }
  const ExactPoint3 tvec = exact_sub(p0, a);
  const ENumber u = exact_dot(tvec, pvec) / determinant;
  const ENumber zero(EInt(0LL));
  const ENumber one(EInt(1LL));
  if (u < zero || one < u) {
    return false;
  }
  const ExactPoint3 qvec = exact_cross(tvec, edge1);
  const ENumber v = exact_dot(direction, qvec) / determinant;
  if (v < zero || one < u + v) {
    return false;
  }
  const ENumber t = exact_dot(edge2, qvec) / determinant;
  if (t < zero || one < t) {
    return false;
  }
  if (hit != nullptr) {
    *hit = exact_add(p0, exact_scale(t, direction));
  }
  return true;
}

/** Parameter interval [lo, hi] within [0, 1] of the segment p0p1 that lies in
 *  the closed triangle abc, for a segment lying in the triangle's plane.
 *  Returns false when the interval is empty. Exact Liang-Barsky clipping
 *  against the three edge half-planes in the plane projection that drops the
 *  axis of largest normal component. */
inline bool exact_in_plane_segment_interval(const ExactPoint3 &p0,
                                            const ExactPoint3 &p1,
                                            const ExactPoint3 &a,
                                            const ExactPoint3 &b,
                                            const ExactPoint3 &c, ENumber &lo,
                                            ENumber &hi) {
  const ExactPoint3 normal = exact_cross(exact_sub(b, a), exact_sub(c, a));
  std::size_t drop = 2;
  ENumber best = normal[2].abs();
  for (std::size_t axis = 0; axis < 2; ++axis) {
    const ENumber magnitude = normal[axis].abs();
    if (best < magnitude) {
      best = magnitude;
      drop = axis;
    }
  }
  const auto project = [drop](const ExactPoint3 &p) {
    if (drop == 0) return ExactPoint2{p[1], p[2]};
    if (drop == 1) return ExactPoint2{p[0], p[2]};
    return ExactPoint2{p[0], p[1]};
  };
  const ExactPoint2 pa = project(a);
  const ExactPoint2 pb = project(b);
  const ExactPoint2 pc = project(c);
  const ExactPoint2 q0 = project(p0);
  const ExactPoint2 q1 = project(p1);
  // Orientation of abc in the projection: multiply each half-plane by it.
  const int orientation = exact_orient2(pa, pb, pc);
  if (orientation == 0) {
    return false;
  }
  const ENumber sign(EInt(orientation > 0 ? 1LL : -1LL));
  lo = ENumber(EInt(0LL));
  hi = ENumber(EInt(1LL));
  const std::array<std::pair<ExactPoint2, ExactPoint2>, 3> edges = {
      std::pair{pa, pb}, std::pair{pb, pc}, std::pair{pc, pa}};
  for (const auto &[u, v] : edges) {
    const ExactPoint2 ud = {v[0] - u[0], v[1] - u[1]};
    const ENumber g0 = sign * (ud[0] * (q0[1] - u[1]) - ud[1] * (q0[0] - u[0]));
    const ENumber g1 = sign * (ud[0] * (q1[1] - u[1]) - ud[1] * (q1[0] - u[0]));
    const ENumber slope = g1 - g0;
    if (exact_sign(slope) == 0) {
      if (exact_sign(g0) < 0) {
        return false;
      }
      continue;
    }
    const ENumber crossing = (ENumber(EInt(0LL)) - g0) / slope;
    if (exact_sign(slope) > 0) {
      if (lo < crossing) lo = crossing;
    } else {
      if (crossing < hi) hi = crossing;
    }
  }
  return !(hi < lo);
}

/** Exact closed triangle-triangle test. Contact counts unless every contact
 *  lies at an allowed point, or along a segment whose two endpoints are both
 *  allowed points. Allowed points are exact and compared by equality. */
inline bool exact_triangles_intersect(const std::array<ExactPoint3, 3> &first,
                                      const std::array<ExactPoint3, 3> &second,
                                      const std::vector<ExactPoint3> &allowed) {
  const auto is_allowed = [&allowed](const ExactPoint3 &point) {
    return std::any_of(allowed.begin(), allowed.end(),
                       [&point](const ExactPoint3 &candidate) {
                         return exact_is_zero(exact_sub(point, candidate));
                       });
  };
  const ExactPoint3 normalA = exact_cross(exact_sub(first[1], first[0]),
                                          exact_sub(first[2], first[0]));
  const ExactPoint3 normalB = exact_cross(exact_sub(second[1], second[0]),
                                          exact_sub(second[2], second[0]));
  if (exact_is_zero(normalA) || exact_is_zero(normalB)) {
    return false;
  }
  const bool coplanar =
      exact_is_zero(exact_cross(normalA, normalB)) &&
      exact_sign(exact_dot(normalA, exact_sub(second[0], first[0]))) == 0;
  if (!coplanar) {
    // Each edge of one triangle against the other triangle.
    for (int side = 0; side < 2; ++side) {
      const auto &source = side == 0 ? first : second;
      const auto &target = side == 0 ? second : first;
      for (std::size_t edge = 0; edge < 3; ++edge) {
        const ExactPoint3 &p0 = source[edge];
        const ExactPoint3 &p1 = source[(edge + 1) % 3];
        ExactPoint3 hit;
        if (exact_segment_triangle_hit(p0, p1, target[0], target[1],
                                       target[2], &hit)) {
          if (!is_allowed(hit)) {
            return true;
          }
          continue;
        }
        // A segment lying in the other triangle's plane meets it along an
        // interval; it is allowed only when that interval is one allowed point,
        // or runs between two allowed points.
        const ExactPoint3 targetNormal = exact_cross(
            exact_sub(target[1], target[0]), exact_sub(target[2], target[0]));
        if (exact_sign(exact_dot(targetNormal, exact_sub(p0, target[0]))) != 0 ||
            exact_sign(exact_dot(targetNormal, exact_sub(p1, target[0]))) != 0) {
          continue;
        }
        ENumber lo;
        ENumber hi;
        if (!exact_in_plane_segment_interval(p0, p1, target[0], target[1],
                                             target[2], lo, hi)) {
          continue;
        }
        const ExactPoint3 direction = exact_sub(p1, p0);
        const ExactPoint3 low = exact_add(p0, exact_scale(lo, direction));
        const ExactPoint3 high = exact_add(p0, exact_scale(hi, direction));
        if (!(lo < hi)) {
          if (!is_allowed(low)) {
            return true;
          }
        } else if (!(is_allowed(low) && is_allowed(high))) {
          return true;
        }
      }
    }
    return false;
  }
  // Coplanar: project along the dominant normal axis and test the 2D polygons.
  // Every contact point must be an allowed point, or a collinear overlap whose
  // two edges both have allowed endpoints.
  std::size_t drop = 2;
  ENumber best = normalA[2].abs();
  for (std::size_t axis = 0; axis < 2; ++axis) {
    const ENumber magnitude = normalA[axis].abs();
    if (best < magnitude) {
      best = magnitude;
      drop = axis;
    }
  }
  const auto project = [drop](const ExactPoint3 &p) {
    if (drop == 0) return ExactPoint2{p[1], p[2]};
    if (drop == 1) return ExactPoint2{p[0], p[2]};
    return ExactPoint2{p[0], p[1]};
  };
  std::array<ExactPoint2, 3> a;
  std::array<ExactPoint2, 3> b;
  for (std::size_t i = 0; i < 3; ++i) {
    a[i] = project(first[i]);
    b[i] = project(second[i]);
  }
  const auto between = [](const ENumber &x, const ENumber &p, const ENumber &q) {
    return (!(x < p) && !(q < x)) || (!(x < q) && !(p < x));
  };
  // p lies on the closed segment s0s1 (projected).
  const auto on_closed = [&between](const ExactPoint2 &p, const ExactPoint2 &s0,
                                    const ExactPoint2 &s1) {
    return exact_orient2(s0, s1, p) == 0 && between(p[0], s0[0], s1[0]) &&
           between(p[1], s0[1], s1[1]);
  };
  const auto allowed_edge = [&](const ExactPoint3 &p, const ExactPoint3 &q) {
    return is_allowed(p) && is_allowed(q);
  };
  for (std::size_t i = 0; i < 3; ++i) {
    for (std::size_t j = 0; j < 3; ++j) {
      const ExactPoint2 &a0 = a[i];
      const ExactPoint2 &a1 = a[(i + 1) % 3];
      const ExactPoint2 &b0 = b[j];
      const ExactPoint2 &b1 = b[(j + 1) % 3];
      const int o1 = exact_orient2(a0, a1, b0);
      const int o2 = exact_orient2(a0, a1, b1);
      const int o3 = exact_orient2(b0, b1, a0);
      const int o4 = exact_orient2(b0, b1, a1);
      if (o1 * o2 < 0 && o3 * o4 < 0) {
        return true;  // proper crossing: never at a vertex
      }
      if (o1 == 0 && o2 == 0) {
        // Collinear edges: positive-length overlap along the dominant direction.
        const std::size_t axis =
            (a1[0] - a0[0]).abs() < (a1[1] - a0[1]).abs() ? 1 : 0;
        const ENumber lowA = a0[axis] < a1[axis] ? a0[axis] : a1[axis];
        const ENumber highA = a0[axis] < a1[axis] ? a1[axis] : a0[axis];
        const ENumber lowB = b0[axis] < b1[axis] ? b0[axis] : b1[axis];
        const ENumber highB = b0[axis] < b1[axis] ? b1[axis] : b0[axis];
        const ENumber low = lowA < lowB ? lowB : lowA;
        const ENumber high = highA < highB ? highA : highB;
        if (low < high && !(allowed_edge(first[i], first[(i + 1) % 3]) &&
                             allowed_edge(second[j], second[(j + 1) % 3]))) {
          return true;
        }
      }
      // A vertex of one edge lying on the other closed edge is a contact point.
      if (on_closed(a0, b0, b1) && !is_allowed(first[i])) return true;
      if (on_closed(a1, b0, b1) && !is_allowed(first[(i + 1) % 3])) return true;
      if (on_closed(b0, a0, a1) && !is_allowed(second[j])) return true;
      if (on_closed(b1, a0, a1) && !is_allowed(second[(j + 1) % 3])) return true;
    }
  }
  // A vertex strictly inside the other triangle is a contact point.
  const auto strictly_inside = [](const std::array<ExactPoint2, 3> &tri,
                                  const ExactPoint2 &p) {
    const int o0 = exact_orient2(tri[0], tri[1], p);
    const int o1 = exact_orient2(tri[1], tri[2], p);
    const int o2 = exact_orient2(tri[2], tri[0], p);
    return o0 != 0 && o0 == o1 && o1 == o2;
  };
  for (std::size_t i = 0; i < 3; ++i) {
    if (strictly_inside(b, a[i]) && !is_allowed(first[i])) return true;
    if (strictly_inside(a, b[i]) && !is_allowed(second[i])) return true;
  }
  return false;
}

/**
 * Static filter for the orientation of (a, b, c, p): the sign of
 * ((b - a) x (c - a)) . (p - a), evaluated in binary64.
 *
 * Shewchuk's orient3d static filter (J. R. Shewchuk, "Adaptive Precision
 * Floating-Point Arithmetic and Fast Robust Geometric Predicates", Discrete
 * Comput. Geom. 1997): with eps = 2^-53 and o3derrboundA = (7 + 56 eps) eps,
 * the computed determinant of the rows a-p, b-p, c-p differs from its exact
 * value by at most o3derrboundA times the permanent. That determinant is the
 * negative of the orientation used here, so the signs are flipped below.
 *
 * The bound assumes normal rounding. The filter therefore accepts only
 * coordinate differences that are zero or in [2^-300, 2^200], which excludes
 * underflow and overflow in every product and term. Floating-point
 * contraction must be off (-ffp-contract=off, set for all project targets in
 * cmake/DirectionalFloatingPoint.cmake): a fused multiply-add would change the
 * rounding the bound assumes.
 *
 * Returns the sign when the bound separates it from zero, otherwise nullopt.
 */
inline std::optional<int> orient3d_static_filter(const Eigen::Vector3d &a,
                                                 const Eigen::Vector3d &b,
                                                 const Eigen::Vector3d &c,
                                                 const Eigen::Vector3d &p) {
  constexpr double eps = 0x1.0p-53;
  constexpr double errorBoundFactor = (7.0 + 56.0 * eps) * eps;
  const auto usable = [](const double difference) {
    return difference == 0.0 || (std::abs(difference) >= 0x1.0p-300 &&
                                 std::abs(difference) <= 0x1.0p200);
  };
  const Eigen::Vector3d ad = a - p;
  const Eigen::Vector3d bd = b - p;
  const Eigen::Vector3d cd = c - p;
  for (const double difference : {ad.x(), ad.y(), ad.z(), bd.x(), bd.y(),
                                  bd.z(), cd.x(), cd.y(), cd.z()}) {
    if (!usable(difference)) {
      return std::nullopt;
    }
  }
  const double bdxcdy = bd.x() * cd.y();
  const double cdxbdy = cd.x() * bd.y();
  const double cdxady = cd.x() * ad.y();
  const double adxcdy = ad.x() * cd.y();
  const double adxbdy = ad.x() * bd.y();
  const double bdxady = bd.x() * ad.y();
  const double determinant = ad.z() * (bdxcdy - cdxbdy) +
                             bd.z() * (cdxady - adxcdy) +
                             cd.z() * (adxbdy - bdxady);
  const double permanent =
      (std::abs(bdxcdy) + std::abs(cdxbdy)) * std::abs(ad.z()) +
      (std::abs(cdxady) + std::abs(adxcdy)) * std::abs(bd.z()) +
      (std::abs(adxbdy) + std::abs(bdxady)) * std::abs(cd.z());
  const double bound = errorBoundFactor * permanent;
  if (determinant > bound) {
    return -1;
  }
  if (-determinant > bound) {
    return 1;
  }
  return std::nullopt;
}

/** Exact sign of ((b - a) x (c - a)) . (p - a). */
inline int exact_orient3_sign(const ExactPoint3 &a, const ExactPoint3 &b,
                              const ExactPoint3 &c, const ExactPoint3 &p) {
  return exact_sign(exact_dot(exact_cross(exact_sub(b, a), exact_sub(c, a)),
                              exact_sub(p, a)));
}

/**
 * Exact orientation sign of four binary64 points. The static filter decides
 * when its bound allows; otherwise the exact rational value decides. Inputs
 * must be finite.
 */
inline int orient3d_sign(const Eigen::Vector3d &a, const Eigen::Vector3d &b,
                         const Eigen::Vector3d &c, const Eigen::Vector3d &p) {
  assert(a.allFinite() && b.allFinite() && c.allFinite() && p.allFinite());
  if (const std::optional<int> sign = orient3d_static_filter(a, b, c, p)) {
    return *sign;
  }
  return exact_orient3_sign(exact_point(a), exact_point(b), exact_point(c),
                            exact_point(p));
}

/**
 * Exact closed-triangle contact for binary64 vertices. Coordinate boxes are
 * compared as binary64 values, which is exact and inclusive. If all three
 * vertices of one triangle lie strictly on one side of the other's plane, the
 * triangles are disjoint. Otherwise the exact test decides, and contact at a
 * point of `allowed` is not a contact.
 */
inline bool triangles_intersect_binary64(
    const std::array<Eigen::Vector3d, 3> &first,
    const std::array<Eigen::Vector3d, 3> &second,
    const std::vector<Eigen::Vector3d> &allowed) {
  for (int axis = 0; axis < 3; ++axis) {
    double minFirst = first[0](axis);
    double maxFirst = minFirst;
    double minSecond = second[0](axis);
    double maxSecond = minSecond;
    for (std::size_t i = 1; i < 3; ++i) {
      minFirst = std::min(minFirst, first[i](axis));
      maxFirst = std::max(maxFirst, first[i](axis));
      minSecond = std::min(minSecond, second[i](axis));
      maxSecond = std::max(maxSecond, second[i](axis));
    }
    if (maxFirst < minSecond || maxSecond < minFirst) {
      return false;
    }
  }
  for (int side = 0; side < 2; ++side) {
    const auto &plane = side == 0 ? first : second;
    const auto &other = side == 0 ? second : first;
    const int s0 = orient3d_sign(plane[0], plane[1], plane[2], other[0]);
    const int s1 = orient3d_sign(plane[0], plane[1], plane[2], other[1]);
    const int s2 = orient3d_sign(plane[0], plane[1], plane[2], other[2]);
    if ((s0 > 0 && s1 > 0 && s2 > 0) || (s0 < 0 && s1 < 0 && s2 < 0)) {
      return false;
    }
  }
  std::array<ExactPoint3, 3> exactFirst;
  std::array<ExactPoint3, 3> exactSecond;
  for (std::size_t i = 0; i < 3; ++i) {
    exactFirst[i] = exact_point(first[i]);
    exactSecond[i] = exact_point(second[i]);
  }
  std::vector<ExactPoint3> exactAllowed;
  exactAllowed.reserve(allowed.size());
  for (const Eigen::Vector3d &point : allowed) {
    exactAllowed.push_back(exact_point(point));
  }
  return exact_triangles_intersect(exactFirst, exactSecond, exactAllowed);
}

} // namespace exact_predicates

} // namespace directional

#endif // DIRECTIONAL_NUMERICS_EXACT_GEOMETRY_H
