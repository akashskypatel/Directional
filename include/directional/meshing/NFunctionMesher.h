// This file is part of Directional, a library for directional field processing.
// Copyright (C) 2025 Amir Vaxman <avaxman@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#pragma once

#ifndef DIRECTIONAL_MESHING_N_FUNCTION_MESHER
#define DIRECTIONAL_MESHING_N_FUNCTION_MESHER

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <iostream>
#include <limits>
#include <queue>
#include <set>
#include <stdexcept>
#include <unordered_map>
#include <utility>
#include <vector>

#include <Eigen/Dense>
#include <Eigen/Sparse>

#include <directional/util/DiagnosticSink.h>
#include <directional/core/DCEL.h>
#include <directional/core/TriMesh.h>
#include <directional/meshing/FunctionSkeletonBuilder.h>
#include <directional/meshing/FunctionSkeletonSimplifier.h>
#include <directional/meshing/LocalPatchValidator.h>
#include <directional/meshing/MesherData.h>
#include <directional/meshing/PatchQuadrangulator.h>
#include <directional/meshing/SetupMesher.h>
#include <directional/meshing/TriFlowSimplificationDCEL.h>
#include <directional/numerics/ExactGeometry.h>


/**
 * @file NFunctionMesher.h
 * @brief Mesher implementation for integrated N-functions.
 *
 * Defines the data structures and algorithms used to convert an integrated N-function into explicit polygonal output by constructing and simplifying per-triangle segment arrangements.
 */

namespace directional {

/*
 * A local triangle arrangement that cannot be a valid tiling of its triangle.
 * A line pencil that lies on a triangle side is not subdivided along that
 * side, so the bounded faces fail to cover the triangle. The mesher refuses
 * the input rather than producing a mesh with holes.
 */
class LocalArrangementRefusal : public std::runtime_error {
public:
  using std::runtime_error::runtime_error;
};

/**
 * @brief Converts an integrated N-function into explicit mesh geometry.
 *
 * The mesher traces integer isolines inside each triangle, builds exact segment
 * arrangements, simplifies redundant geometry, and emits a polygonal mesh with
 * vertex degrees and source mappings.
 */
class NFunctionMesher {
public:
  const TriMesh &origMesh;
  MesherData &mData;

  /** @brief Metadata attached to an exact arrangement segment. */
  struct SegmentData {
    bool isFunction = false;
    int origNFunctionIndex = -1;
    int localPencilIndex = -1;
    int lineInPencil = -1;
    int origHalfedge = -1;
    std::set<ENumber> intParams;

    SegmentData()
        : isFunction(false), origNFunctionIndex(-1), localPencilIndex(-1),
          lineInPencil(-1), origHalfedge(-1), intParams() {}
  };

  /** @brief Payload stored on function-DCEL vertices. */
  struct VData {
    Eigen::RowVector3d coords;
    EVector3 eCoords;
  };

  typedef DCEL<VData, SegmentData, bool, bool> FunctionDCEL;
  FunctionDCEL genDcel;

  // halfedge quantities
  Eigen::MatrixXd NFunction;
  std::vector<std::vector<ENumber>> exactNFunction;

  // mesh generation functions found in generate_mesh.h
  void
  arrange_on_triangle(const std::vector<EVector2> &triangle,
                      const std::vector<std::pair<int, bool>> &triangleData,
                      const std::vector<LinePencil> &linePencils,
                      const std::vector<int> &linePencilData,
                      std::vector<EVector2> &V, FunctionDCEL &triDcel,
                      const int triangleIndex);

  void segment_arrangement(
      const std::vector<Segment2> &segments,
      const std::vector<SegmentData> &data,
      const Eigen::Matrix<ENumber, Eigen::Dynamic, 2> &I2dts,
      const Eigen::Matrix<ENumber, Eigen::Dynamic, 1> &t00s,
      const std::vector<std::uint8_t> &pencilPairHasPointIntersections,
      std::vector<EVector2> &V, FunctionDCEL &triDcel);

  /*
   * Total order of nonzero directions by exact counterclockwise angle in
   * (0, 2 pi], returned as direction indices. Two equal directions have no
   * order and raise LocalArrangementRefusal.
   */
  static std::vector<int>
  ccw_direction_order(const std::vector<EVector2> &directions);

  /** @brief Exact identity of a face component for the prune order. */
  struct ComponentPruneKey {
    std::size_t faceCount = 0;
    /** Distinct exact vertex coordinates of the component, ascending. */
    std::vector<EVector3> vertices;
  };

  /*
   * Total order of components: larger face count first, then the ascending
   * exact vertex list. Two components with equal face count and equal vertex
   * lists have no order and raise LocalArrangementRefusal.
   */
  static std::vector<std::size_t>
  component_prune_order(const std::vector<ComponentPruneKey> &keys);

  /*
   * Refuses with LocalArrangementRefusal unless every bounded face has positive
   * twice area and the faces tile the triangle exactly.
   */
  static void require_bounded_faces_tile_triangle(
      const std::vector<EVector2> &triangle, const std::vector<EVector2> &V,
      const FunctionDCEL &triDcel);

  void generate_mesh(const unsigned long Resolution = 10000000UL);

  std::vector<int> TransVertices;
  std::vector<int> InStrip;
  std::vector<std::set<int>> VertexChains;

  void TestUnmatchedTwins();

  /** @brief Pair of matched point ids used during seam and band matching. */
  struct PointPair {
    int Index1, Index2;
    ENumber Distance;

    PointPair(int i1, int i2, const EVector3 &d) : Index1(i1), Index2(i2) {
      Distance = d.max_abs();
    }
    ~PointPair() {}
  };

  static constexpr std::size_t kVertexMatchWarnPairs = 100'000;
  static constexpr std::size_t kVertexMatchGreedyPairLimit = 250'000;
  static constexpr std::size_t kVertexMatchMaxDpCells = 20'000'000;
  static constexpr std::size_t kVertexMatchInitialBand = 64;
  static constexpr std::size_t kVertexMatchMaxBand = 4096;

  static bool exact_point_equal(const EVector3 &a, const EVector3 &b) {
    return (a - b).max_abs() == ENumber(0);
  }

  static double vertex_match_cost(const EVector3 &a, const EVector3 &b) {
    return static_cast<double>((a - b).max_abs().to_double());
  }

  /** @brief Lightweight accessor that exposes a vertex coordinate set through a uniform interface. */
  class VertexCoordinateView {
  public:
    VertexCoordinateView(const FunctionDCEL &dcel,
                         const std::vector<int> &vertexIndices)
        : dcel_(&dcel), vertexIndices_(&vertexIndices) {}

    std::size_t size() const noexcept { return vertexIndices_->size(); }

    bool empty() const noexcept { return vertexIndices_->empty(); }

    const EVector3 &operator[](const std::size_t index) const {
      const int vertex = (*vertexIndices_)[index];

      return dcel_->vertices[vertex].data.eCoords;
    }

    int vertex_index(const std::size_t index) const {
      return (*vertexIndices_)[index];
    }

  private:
    const FunctionDCEL *dcel_;
    const std::vector<int> *vertexIndices_;
  };

  template <typename PointSet1, typename PointSet2>
  std::vector<std::pair<int, int>>
  FindVertexMatchGreedyExact(const bool verbose, const PointSet1 &Set1,
                             const PointSet2 &Set2) {
    using Clock = std::chrono::steady_clock;
    const auto startTime = Clock::now();
    const std::size_t pointCount = Set1.size();
    const std::size_t candidatePairCount = pointCount * pointCount;

    if (candidatePairCount >= kVertexMatchWarnPairs) {
      directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                   "FindVertexMatchGreedyExact()]: generating "
                << candidatePairCount << " exact candidate pairs from "
                << pointCount << " x " << pointCount << " boundary vertices"
                << std::endl;
    }

    /*
     * Total order of candidate pairs: exact distance, then the exact point of
     * the first set, then the exact point of the second set. A pair is named
     * by its points, never by its positions in the input sets.
     */
    struct PairPrecedes {
      const PointSet1 &set1;
      const PointSet2 &set2;

      bool operator()(const PointPair &left, const PointPair &right) const {
        if (left.Distance < right.Distance)
          return true;
        if (right.Distance < left.Distance)
          return false;
        if (set1[left.Index1] < set1[right.Index1])
          return true;
        if (set1[right.Index1] < set1[left.Index1])
          return false;
        return set2[left.Index2] < set2[right.Index2];
      }
    };

    /*
     * Two coincident points within one set would give two candidate pairs the
     * same key, and the set would silently keep only one of them.
     */
    for (std::size_t i = 0; i < pointCount; ++i) {
      for (std::size_t j = i + 1; j < pointCount; ++j) {
        if (exact_point_equal(Set1[i], Set1[j]) ||
            exact_point_equal(Set2[i], Set2[j])) {
          throw LocalArrangementRefusal(
              "FindVertexMatchGreedyExact(): a point set contains two "
              "coincident points, so the pair order is not defined");
        }
      }
    }

    std::set<PointPair, PairPrecedes> PairSet(PairPrecedes{Set1, Set2});
    for (std::size_t i = 0; i < pointCount; ++i) {
      for (std::size_t j = 0; j < pointCount; ++j) {
        PairSet.insert(PointPair(static_cast<int>(i), static_cast<int>(j),
                                 Set1[i] - Set2[j]));
      }

      if (verbose && pointCount >= 1000) {
        const std::size_t step = std::max<std::size_t>(1, pointCount / 10);
        if (i == 0 || i + 1 == pointCount || (i + 1) % step == 0) {
          directional::diagnostic_stdout() << "[Directional::NFunctionMesher::"
                       "FindVertexMatchGreedyExact()]: candidate rows "
                    << (i + 1) << "/" << pointCount << std::endl;
        }
      }
    }

    std::vector<bool> Set1Connect(pointCount, false);
    std::vector<bool> Set2Connect(pointCount, false);
    std::vector<std::pair<int, int>> Result;
    Result.reserve(pointCount);

    Result.emplace_back(0, 0);
    Set1Connect[0] = true;
    Set2Connect[0] = true;

    if (pointCount > 1) {
      const int last = static_cast<int>(pointCount - 1);
      Result.emplace_back(last, last);
      Set1Connect[last] = true;
      Set2Connect[last] = true;
    }

    std::size_t processed = 0;
    const std::size_t progressStep =
        std::max<std::size_t>(1, candidatePairCount / 10);

    for (const PointPair &currentPair : PairSet) {
      ++processed;
      if (verbose && candidatePairCount >= kVertexMatchWarnPairs &&
          (processed == 1 || processed == candidatePairCount ||
           processed % progressStep == 0)) {
        directional::diagnostic_stdout() << "[Directional::NFunctionMesher::"
                     "FindVertexMatchGreedyExact()]: candidates "
                  << processed << "/" << candidatePairCount << std::endl;
      }

      if (Set1Connect[currentPair.Index1] && Set2Connect[currentPair.Index2])
        continue;

      bool foundConflict = false;
      for (const auto &match : Result) {
        const bool crossesForward = match.first > currentPair.Index1 &&
                                    match.second < currentPair.Index2;
        const bool crossesBackward = match.first < currentPair.Index1 &&
                                     match.second > currentPair.Index2;
        if (crossesForward || crossesBackward) {
          foundConflict = true;
          break;
        }
      }

      if (foundConflict)
        continue;

      Result.emplace_back(currentPair.Index1, currentPair.Index2);
      Set1Connect[currentPair.Index1] = true;
      Set2Connect[currentPair.Index2] = true;
    }

    if (verbose) {
      const double seconds =
          static_cast<double>(
              std::chrono::duration_cast<std::chrono::microseconds>(
                  Clock::now() - startTime)
                  .count()) /
          1e6;
      directional::diagnostic_stdout() << "[Directional::NFunctionMesher::"
                   "FindVertexMatchGreedyExact()]: completed in "
                << seconds << " s" << std::endl;
    }

    return Result;
  }

  /** @brief Result buffers for band-limited point matching. */
  struct BandedMatchResult {
    bool success = false;
    bool touchedBandBoundary = false;
    std::size_t visitedCells = 0;
    std::vector<std::pair<int, int>> matches;
  };

  template <typename PointSet1, typename PointSet2>
  BandedMatchResult
  FindVertexMatchBanded(const bool verbose, const PointSet1 &Set1,
                        const PointSet2 &Set2, const std::size_t band) {
    using Clock = std::chrono::steady_clock;
    const auto startTime = Clock::now();
    const std::size_t n = Set1.size();
    const double infinity = std::numeric_limits<double>::infinity();

    BandedMatchResult output;
    if (n == 0) {
      output.success = true;
      return output;
    }

    /** @brief Predecessor row used by dynamic-programming band matching. */
  struct PredRow {
      std::size_t begin = 0;
      std::vector<std::uint8_t> direction;
    };

    // 1 = diagonal, 2 = up, 3 = left, 4 = start.
    std::vector<PredRow> predecessors(n);
    std::vector<double> previousCosts;
    std::size_t previousBegin = 0;

    const std::size_t rowWidth = std::min<std::size_t>(n, 2 * band + 1);
    if (rowWidth != 0 && n > kVertexMatchMaxDpCells / rowWidth) {
      return output;
    }
    const std::size_t estimatedCells = n * rowWidth;
    if (estimatedCells > kVertexMatchMaxDpCells) {
      return output;
    }

    for (std::size_t i = 0; i < n; ++i) {
      const std::size_t begin = i > band ? i - band : 0;
      const std::size_t end = std::min<std::size_t>(n - 1, i + band);
      const std::size_t width = end - begin + 1;

      predecessors[i].begin = begin;
      predecessors[i].direction.assign(width, 0);
      std::vector<double> currentCosts(width, infinity);

      for (std::size_t j = begin; j <= end; ++j) {
        ++output.visitedCells;
        const std::size_t local = j - begin;
        const double localCost = vertex_match_cost(Set1[i], Set2[j]);

        if (i == 0 && j == 0) {
          currentCosts[local] = localCost;
          predecessors[i].direction[local] = 4;
          continue;
        }

        double best = infinity;
        std::uint8_t direction = 0;

        // Prefer diagonal on ties, then up, then left. This minimizes
        // unnecessary one-to-many matches when costs are equal.
        if (i > 0 && j > 0 && j - 1 >= previousBegin &&
            j - 1 < previousBegin + previousCosts.size()) {
          best = previousCosts[j - 1 - previousBegin];
          direction = 1;
        }

        if (i > 0 && j >= previousBegin &&
            j < previousBegin + previousCosts.size()) {
          const double candidate = previousCosts[j - previousBegin];
          if (candidate < best) {
            best = candidate;
            direction = 2;
          }
        }

        if (j > begin && currentCosts[local - 1] < best) {
          best = currentCosts[local - 1];
          direction = 3;
        }

        if (direction != 0 && std::isfinite(best)) {
          currentCosts[local] = best + localCost;
          predecessors[i].direction[local] = direction;
        }
      }

      previousCosts.swap(currentCosts);
      previousBegin = begin;

      if (verbose && n >= 1000) {
        const std::size_t step = std::max<std::size_t>(1, n / 10);
        if (i == 0 || i + 1 == n || (i + 1) % step == 0) {
          directional::diagnostic_stdout() << "[Directional::NFunctionMesher::"
                       "FindVertexMatchBanded()]: rows "
                    << (i + 1) << "/" << n << ", band " << band << std::endl;
        }
      }
    }

    if (n - 1 < previousBegin ||
        n - 1 >= previousBegin + previousCosts.size() ||
        !std::isfinite(previousCosts[n - 1 - previousBegin])) {
      return output;
    }

    std::size_t i = n - 1;
    std::size_t j = n - 1;
    output.matches.reserve(2 * n);

    while (true) {
      output.matches.emplace_back(static_cast<int>(i), static_cast<int>(j));
      if (band > 0 && (i > j ? i - j : j - i) == band)
        output.touchedBandBoundary = true;

      const PredRow &row = predecessors[i];
      if (j < row.begin || j >= row.begin + row.direction.size()) {
        output.matches.clear();
        return output;
      }

      const std::uint8_t direction = row.direction[j - row.begin];
      if (direction == 4)
        break;
      if (direction == 1) {
        --i;
        --j;
      } else if (direction == 2) {
        --i;
      } else if (direction == 3) {
        --j;
      } else {
        output.matches.clear();
        return output;
      }
    }

    std::reverse(output.matches.begin(), output.matches.end());
    output.success = true;

    if (verbose) {
      const double seconds =
          static_cast<double>(
              std::chrono::duration_cast<std::chrono::microseconds>(
                  Clock::now() - startTime)
                  .count()) /
          1e6;
      directional::diagnostic_stdout() << "[Directional::NFunctionMesher::"
                   "FindVertexMatchBanded()]: visited "
                << output.visitedCells << " cells with band " << band << " in "
                << seconds << " s" << std::endl;
    }

    return output;
  }

  template <typename PointSet1, typename PointSet2>
  std::vector<std::pair<int, int>> FindVertexMatch(const bool verbose,
                                                   const PointSet1 &Set1,
                                                   const PointSet2 &Set2) {
    if (Set1.size() != Set2.size()) {
      throw std::invalid_argument(
          "Directional::NFunctionMesher::FindVertexMatch(): "
          "the two point sets must have equal sizes");
    }

    if (Set1.empty())
      return {};

    const std::size_t pointCount = Set1.size();

    // Most paired boundary strips already have the same ordered sampling.
    // Detect that common case in linear time and avoid any candidate search.
    bool identityMatch = true;
    for (std::size_t i = 0; i < pointCount; ++i) {
      if (!exact_point_equal(Set1[i], Set2[i])) {
        identityMatch = false;
        break;
      }
    }

    if (identityMatch) {
      std::vector<std::pair<int, int>> result;
      result.reserve(pointCount);
      for (std::size_t i = 0; i < pointCount; ++i)
        result.emplace_back(static_cast<int>(i), static_cast<int>(i));

      return result;
    }

    if (pointCount > 0 &&
        pointCount > std::numeric_limits<std::size_t>::max() / pointCount) {
      throw std::overflow_error(
          "Directional::NFunctionMesher::FindVertexMatch(): "
          "candidate pair count overflows size_t");
    }

    const std::size_t candidatePairCount = pointCount * pointCount;
    if (candidatePairCount <= kVertexMatchGreedyPairLimit)
      return FindVertexMatchGreedyExact(verbose, Set1, Set2);

    directional::diagnostic_stderr() << "[Directional::NFunctionMesher::FindVertexMatch()]: "
              << "switching from exact all-pairs matching to bounded "
                 "order-preserving matching for "
              << pointCount << " vertices (" << candidatePairCount
              << " all-pairs candidates avoided)" << std::endl;

    const std::size_t maxBand =
        std::min<std::size_t>(pointCount - 1, kVertexMatchMaxBand);
    std::size_t band = std::min<std::size_t>(
        maxBand,
        std::max<std::size_t>(kVertexMatchInitialBand, pointCount / 100));

    while (true) {
      const std::size_t rowWidth =
          std::min<std::size_t>(pointCount, 2 * band + 1);
      if (rowWidth != 0 && pointCount > kVertexMatchMaxDpCells / rowWidth) {
        throw std::runtime_error(
            "Directional::NFunctionMesher::FindVertexMatch(): "
            "bounded matching would overflow or exceed the configured DP "
            "work budget");
      }
      const std::size_t estimatedCells = pointCount * rowWidth;
      if (estimatedCells > kVertexMatchMaxDpCells) {
        throw std::runtime_error(
            "Directional::NFunctionMesher::FindVertexMatch(): "
            "bounded matching would exceed the configured DP work budget");
      }

      BandedMatchResult result =
          FindVertexMatchBanded(verbose, Set1, Set2, band);
      if (!result.success) {
        throw std::runtime_error(
            "Directional::NFunctionMesher::FindVertexMatch(): "
            "bounded order-preserving matching failed");
      }

      if (!result.touchedBandBoundary || band == maxBand)
        return result.matches;

      const std::size_t nextBand = std::min<std::size_t>(maxBand, 2 * band);
      if (nextBand == band)
        return result.matches;

      directional::diagnostic_stderr() << "[Directional::NFunctionMesher::FindVertexMatch()]: "
                << "optimal path touched band boundary; retrying with band "
                << nextBand << std::endl;
      band = nextBand;
    }
  }

  /** @brief Reusable workspace for arrangement simplification. */
  struct SimplifyScratch {
    int maxOrigHE = -1;
    std::vector<bool> visitedOrig;
    std::vector<std::vector<int>> boundEdgeCollect1;
    std::vector<std::vector<int>> boundEdgeCollect2;
    std::vector<std::vector<int>> vertexSets1;
    std::vector<std::vector<int>> vertexSets2;
    std::vector<std::pair<int, int>> vertexMatches;
    std::vector<bool> marked;
    std::vector<bool> isPureTriangle;
    std::vector<bool> isBoundary;
    std::vector<bool> isEar;
    std::vector<int> valences;
  };

  bool should_log_progress(const int index, const int total) const {
    if (!mData.verbose || total <= 0)
      return false;
    if (index == 0 || index + 1 == total)
      return true;
    const int step = std::max(1, total / 10);
    return ((index + 1) % step) == 0;
  }

  void log_progress(const char *label, const int index, const int total) const {
    if (!should_log_progress(index, total))
      return;
    directional::diagnostic_stdout() << "[Directional::NFunctionMesher::simplify_mesh()]: " << label
              << ": " << (index + 1) << "/" << total << std::endl;
  }

  bool run_initial_consistency_check() {
    return genDcel.check_consistency(
        mData.verbose,
        true,   // check halfedge repetition
        false,  // twins may not yet be finalized
        false); // pure-boundary requirement deferred
  }

  void scan_original_halfedge_range(SimplifyScratch &scratch) {
    scratch.maxOrigHE = -1;

    for (const auto &he : genDcel.halfedges) {
      if (!he.valid || he.data.origHalfedge < 0)
        continue;

      scratch.maxOrigHE = std::max(scratch.maxOrigHE, he.data.origHalfedge);
    }
  }

  bool visit_boundary_seeds(SimplifyScratch &scratch) {
    const int halfedgeCount = static_cast<int>(genDcel.halfedges.size());

    const auto validOrig = [&](const int orig) -> bool {
      return orig >= 0 && orig <= scratch.maxOrigHE;
    };

    const auto fail = [&](const char *message, const int seed,
                          const int current = -1) -> bool {
      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "visit_boundary_seeds()]: "
                  << message << " (seed " << seed;

        if (current >= 0) {
          directional::diagnostic_stderr() << ", current halfedge " << current;
        }

        directional::diagnostic_stderr() << ")\n";
      }

      return false;
    };

    if (scratch.maxOrigHE < 0) {
      /*
       * No original boundary IDs is a valid no-op.
       */
      scratch.visitedOrig.clear();
      return true;
    }

    scratch.visitedOrig.assign(static_cast<std::size_t>(scratch.maxOrigHE + 1),
                               false);

    for (int seed = 0; seed < halfedgeCount; ++seed) {

      log_progress("boundary seed scan", seed, halfedgeCount);

      if (!genDcel.valid_halfedge(seed)) {
        continue;
      }

      const int seedOrig = genDcel.halfedges[seed].data.origHalfedge;

      if (seedOrig < 0) {
        continue;
      }

      if (!validOrig(seedOrig)) {
        return fail("seed has an out-of-range original "
                    "halfedge ID",
                    seed);
      }

      if (scratch.visitedOrig[seedOrig]) {
        continue;
      }

      std::vector<unsigned char> visitedHalfedges(
          static_cast<std::size_t>(halfedgeCount),
          static_cast<unsigned char>(0));

      int current = seed;
      bool closedAtSeed = false;

      for (int step = 0; step < halfedgeCount; ++step) {

        if (!genDcel.valid_halfedge(current)) {
          return fail("boundary traversal reached an invalid "
                      "halfedge",
                      seed, current);
        }

        if (visitedHalfedges[current]) {
          if (current == seed) {
            closedAtSeed = true;
            break;
          }

          return fail("boundary traversal entered a "
                      "non-seed cycle",
                      seed, current);
        }

        visitedHalfedges[current] = 1;

        const int orig = genDcel.halfedges[current].data.origHalfedge;

        if (orig >= 0) {
          if (orig > scratch.maxOrigHE)
            return false;

          scratch.visitedOrig[orig] = true;
        }

        int nextBoundary = current;

        if (!genDcel.walk_boundary(nextBoundary, mData.verbose,
                                   "visit_boundary_seeds")) {
          return fail("DCEL boundary walk failed", seed, current);
        }

        if (!genDcel.valid_halfedge(nextBoundary)) {
          return fail("boundary walk returned an invalid "
                      "halfedge",
                      seed, nextBoundary);
        }

        current = nextBoundary;

        if (current == seed) {
          closedAtSeed = true;
          break;
        }
      }

      if (!closedAtSeed) {
        return fail("boundary traversal exceeded the "
                    "halfedge bound without returning to "
                    "its seed",
                    seed, current);
      }
    }

    return true;
  }

  bool next_boundary_halfedge(const int current, int &next_boundary,
                              const char *context) const {
    const int halfedge_count = static_cast<int>(genDcel.halfedges.size());

    if (!genDcel.valid_halfedge(current)) {
      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::" << context
                  << "]: invalid starting halfedge " << current << '\n';
      }
      return false;
    }

    // This routine walks from one boundary halfedge to the next.
    if (genDcel.halfedges[current].twin >= 0) {
      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::" << context
                  << "]: halfedge " << current
                  << " is not a boundary halfedge\n";
      }
      return false;
    }

    int cursor = current;

    // A valid vertex fan cannot require more than the total number of
    // halfedges. This bound guarantees termination even for corrupt DCELs.
    for (int steps = 0; steps < halfedge_count; ++steps) {
      if (!genDcel.valid_halfedge(cursor)) {
        if (mData.verbose) {
          directional::diagnostic_stderr() << "[Directional::NFunctionMesher::" << context
                    << "]: invalid fan halfedge " << cursor << '\n';
        }
        return false;
      }

      const int next = genDcel.halfedges[cursor].next;
      if (!genDcel.valid_halfedge(next)) {
        if (mData.verbose) {
          directional::diagnostic_stderr() << "[Directional::NFunctionMesher::" << context
                    << "]: halfedge " << cursor << " has invalid next " << next
                    << '\n';
        }
        return false;
      }

      cursor = next;

      const int twin = genDcel.halfedges[cursor].twin;

      if (twin < 0) {
        next_boundary = cursor;
        return true;
      }

      if (!genDcel.valid_halfedge(twin)) {
        if (mData.verbose) {
          directional::diagnostic_stderr() << "[Directional::NFunctionMesher::" << context
                    << "]: halfedge " << cursor << " has invalid twin " << twin
                    << '\n';
        }
        return false;
      }

      cursor = twin;

      // An interior cycle returned to the original boundary halfedge
      // without finding another boundary edge.
      if (cursor == current) {
        if (mData.verbose) {
          directional::diagnostic_stderr() << "[Directional::NFunctionMesher::" << context
                    << "]: closed fan cycle at halfedge " << current << '\n';
        }
        return false;
      }
    }

    if (mData.verbose) {
      directional::diagnostic_stderr() << "[Directional::NFunctionMesher::" << context
                << "]: traversal exceeded " << halfedge_count
                << " steps from halfedge " << current << '\n';
    }

    return false;
  }

  bool collect_boundary_strips(SimplifyScratch &scratch) {
    if (scratch.maxOrigHE < 0) {
      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "collect_boundary_strips]: "
                     "no valid original-halfedge IDs\n";
      }
      return false;
    }

    scratch.boundEdgeCollect1.assign(scratch.maxOrigHE + 1, std::vector<int>());

    scratch.boundEdgeCollect2.assign(scratch.maxOrigHE + 1, std::vector<int>());

    scratch.marked.assign(genDcel.halfedges.size(), false);

    const int halfedge_count = static_cast<int>(genDcel.halfedges.size());

    const auto valid_orig = [&](const int orig) {
      return orig >= 0 && orig <= scratch.maxOrigHE;
    };

    for (int seed = 0; seed < halfedge_count; ++seed) {
      log_progress("boundary strip collection", seed, halfedge_count);

      const auto &seed_he = genDcel.halfedges[seed];

      if (!seed_he.valid || seed_he.twin >= 0 ||
          !valid_orig(seed_he.data.origHalfedge) || scratch.marked[seed]) {
        continue;
      }

      /*
       * Find the first edge immediately after an origHalfedge
       * transition. This preserves the original behavior of beginning a
       * component at the start of an orig-ID run.
       *
       * Crucially, if the entire boundary component has one orig ID,
       * traversal returns to seed and we use seed as the beginning.
       */
      int begin_edge = seed;
      int current = seed;

      std::vector<unsigned char> transition_visited(
          static_cast<std::size_t>(halfedge_count), 0);

      while (true) {
        if (current < 0 || current >= halfedge_count) {
          return false;
        }

        if (transition_visited[current]) {
          if (mData.verbose) {
            directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                         "collect_boundary_strips]: "
                         "transition search entered an unexpected "
                         "cycle from seed "
                      << seed << '\n';
          }
          return false;
        }

        transition_visited[current] = 1;

        const int previous_orig = genDcel.halfedges[current].data.origHalfedge;

        int next = -1;

        if (!next_boundary_halfedge(
                current, next, "collect_boundary_strips transition search")) {
          return false;
        }

        // The complete component had no orig-ID transition.
        if (next == seed) {
          begin_edge = seed;
          break;
        }

        const int next_orig = genDcel.halfedges[next].data.origHalfedge;

        if (!valid_orig(next_orig)) {
          if (mData.verbose) {
            directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                         "collect_boundary_strips]: "
                         "invalid origHalfedge "
                      << next_orig << " at boundary halfedge " << next << '\n';
          }
          return false;
        }

        current = next;

        if (previous_orig != next_orig) {
          begin_edge = current;
          break;
        }
      }

      /*
       * Collect one complete boundary component.
       *
       * Do not write scratch.marked until the component closes
       * successfully. A failed traversal therefore leaves no partial
       * state behind.
       */
      std::vector<std::pair<int, int>> component;
      std::vector<unsigned char> component_visited(
          static_cast<std::size_t>(halfedge_count), 0);

      current = begin_edge;

      while (true) {
        if (current < 0 || current >= halfedge_count ||
            component_visited[current]) {
          if (mData.verbose) {
            directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                         "collect_boundary_strips]: "
                         "component starting at "
                      << begin_edge << " did not close correctly\n";
          }
          return false;
        }

        component_visited[current] = 1;

        const int orig = genDcel.halfedges[current].data.origHalfedge;

        if (!valid_orig(orig)) {
          if (mData.verbose) {
            directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                         "collect_boundary_strips]: "
                         "invalid origHalfedge "
                      << orig << " at halfedge " << current << '\n';
          }
          return false;
        }

        component.emplace_back(orig, current);

        int next = -1;

        if (!next_boundary_halfedge(current, next,
                                    "collect_boundary_strips component walk")) {
          return false;
        }

        if (next == begin_edge)
          break;

        if (scratch.marked[next]) {
          if (mData.verbose) {
            directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                         "collect_boundary_strips]: "
                         "component starting at "
                      << begin_edge
                      << " intersects an already collected component at "
                      << next << '\n';
          }
          return false;
        }

        current = next;
      }

      // Commit only after successful closure.
      for (const auto &[orig, halfedge] : component) {
        scratch.marked[halfedge] = true;
      }

      int previous_orig = -1;
      bool use_first_side = false;

      for (const auto &[orig, halfedge] : component) {
        if (orig != previous_orig) {
          use_first_side = scratch.boundEdgeCollect1[orig].empty();
        }

        if (use_first_side) {
          scratch.boundEdgeCollect1[orig].push_back(halfedge);
        } else {
          scratch.boundEdgeCollect2[orig].push_back(halfedge);
        }

        previous_orig = orig;
      }
    }

    return true;
  }

  void build_boundary_vertex_sets(SimplifyScratch &scratch) {
    scratch.vertexSets1.assign(scratch.maxOrigHE + 1, std::vector<int>());
    scratch.vertexSets2.assign(scratch.maxOrigHE + 1, std::vector<int>());

    for (int i = 0; i < scratch.maxOrigHE + 1; i++) {
      log_progress("vertex set build", i, scratch.maxOrigHE + 1);
      if (mData.verbose && i == 21772) {
        const auto printHalfedgeStrip = [&](const char *label,
                                            const std::vector<int> &strip) {
          directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                       "build_boundary_vertex_sets()]: "
                    << label << " for origHalfedge " << i << '\n';

          for (std::size_t position = 0; position < strip.size(); ++position) {
            const int he = strip[position];

            if (!genDcel.valid_halfedge(he)) {
              directional::diagnostic_stderr() << "  [" << position << "] halfedge " << he
                        << " INVALID\n";
              continue;
            }

            const auto &halfedge = genDcel.halfedges[he];

            const int next = halfedge.next;

            directional::diagnostic_stderr() << "  [" << position << "] he=" << he
                      << " vertex=" << halfedge.vertex << " target="
                      << (genDcel.valid_halfedge(next)
                              ? genDcel.halfedges[next].vertex
                              : -1)
                      << " face=" << halfedge.face << " edge=" << halfedge.edge
                      << " twin=" << halfedge.twin
                      << " origHalfedge=" << halfedge.data.origHalfedge
                      << " origNFunctionIndex="
                      << halfedge.data.origNFunctionIndex << '\n';
          }
        };

        printHalfedgeStrip("side 1", scratch.boundEdgeCollect1[i]);

        printHalfedgeStrip("side 2", scratch.boundEdgeCollect2[i]);
      }
      for (int j = 0; j < static_cast<int>(scratch.boundEdgeCollect1[i].size()); j++)
        scratch.vertexSets1[i].push_back(
            genDcel.halfedges[scratch.boundEdgeCollect1[i][j]].vertex);

      if (scratch.boundEdgeCollect1[i].size() > 0)
        scratch.vertexSets1[i].push_back(
            genDcel
                .halfedges
                    [genDcel
                         .halfedges
                             [scratch.boundEdgeCollect1
                                  [i][scratch.boundEdgeCollect1[i].size() - 1]]
                         .next]
                .vertex);

      for (int j = 0; j < static_cast<int>(scratch.boundEdgeCollect2[i].size()); j++)
        scratch.vertexSets2[i].push_back(
            genDcel.halfedges[scratch.boundEdgeCollect2[i][j]].vertex);

      if (scratch.boundEdgeCollect2[i].size() > 0)
        scratch.vertexSets2[i].push_back(
            genDcel
                .halfedges
                    [genDcel
                         .halfedges
                             [scratch.boundEdgeCollect2
                                  [i][scratch.boundEdgeCollect2[i].size() - 1]]
                         .next]
                .vertex);

      std::reverse(scratch.vertexSets2[i].begin(),
                   scratch.vertexSets2[i].end());
    }
  }

  static int dominant_exact_axis(const EVector3 &start, const EVector3 &end) {
    int axis = 0;
    ENumber largest = (end[0] - start[0]).abs();

    for (int candidate = 1; candidate < 3; ++candidate) {
      const ENumber magnitude = (end[static_cast<std::size_t>(candidate)] -
                                 start[static_cast<std::size_t>(candidate)])
                                    .abs();

      if (magnitude > largest) {
        largest = magnitude;
        axis = candidate;
      }
    }

    return axis;
  }

  static bool exact_point_strictly_inside_segment(
      const EVector3 &point, const EVector3 &start, const EVector3 &end,
      ENumber *parameter = nullptr) {
    if (exact_point_equal(start, end))
      return false;

    const int axis = dominant_exact_axis(start, end);
    const ENumber denominator = end[axis] - start[axis];

    if (denominator == ENumber(0))
      return false;

    const ENumber t = (point[axis] - start[axis]) / denominator;

    if (t <= ENumber(0) || t >= ENumber(1))
      return false;

    const EVector3 reconstructed = start + (end - start) * t;

    if (!exact_point_equal(reconstructed, point))
      return false;

    if (parameter)
      *parameter = t;

    return true;
  }

  bool split_boundary_halfedge_at_exact_point(const int halfedgeIndex,
                                              const EVector3 &point,
                                              int &newHalfedgeIndex) {
    newHalfedgeIndex = -1;

    if (!genDcel.valid_halfedge(halfedgeIndex)) {
      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "split_boundary_halfedge_at_exact_point()]: invalid "
                     "halfedge "
                  << halfedgeIndex << '\n';
      }
      return false;
    }

    const FunctionDCEL::Halfedge originalHalfedge =
        genDcel.halfedges[halfedgeIndex];

    if (originalHalfedge.twin != -1) {
      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "split_boundary_halfedge_at_exact_point()]: halfedge "
                  << halfedgeIndex << " is not a boundary halfedge\n";
      }
      return false;
    }

    if (!genDcel.valid_halfedge(originalHalfedge.next) ||
        !genDcel.valid_face(originalHalfedge.face) ||
        !genDcel.valid_edge(originalHalfedge.edge) ||
        !genDcel.valid_vertex(originalHalfedge.vertex)) {
      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "split_boundary_halfedge_at_exact_point()]: invalid "
                     "local topology at halfedge "
                  << halfedgeIndex << '\n';
      }
      return false;
    }

    const int oldNext = originalHalfedge.next;
    const int targetVertex = genDcel.halfedges[oldNext].vertex;

    if (!genDcel.valid_vertex(targetVertex)) {
      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "split_boundary_halfedge_at_exact_point()]: invalid "
                     "target vertex at halfedge "
                  << halfedgeIndex << '\n';
      }
      return false;
    }

    const EVector3 &start =
        genDcel.vertices[originalHalfedge.vertex].data.eCoords;
    const EVector3 &end = genDcel.vertices[targetVertex].data.eCoords;

    if (exact_point_equal(point, start) || exact_point_equal(point, end))
      return true;

    if (!exact_point_strictly_inside_segment(point, start, end)) {
      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "split_boundary_halfedge_at_exact_point()]: requested "
                     "point is not strictly inside halfedge "
                  << halfedgeIndex << '\n';
      }
      return false;
    }

    if (genDcel.vertices.size() >=
            static_cast<std::size_t>(std::numeric_limits<int>::max()) ||
        genDcel.halfedges.size() >=
            static_cast<std::size_t>(std::numeric_limits<int>::max()) ||
        genDcel.edges.size() >=
            static_cast<std::size_t>(std::numeric_limits<int>::max())) {
      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "split_boundary_halfedge_at_exact_point()]: topology "
                     "index range exhausted\n";
      }
      return false;
    }

    const int newVertexIndex = static_cast<int>(genDcel.vertices.size());
    newHalfedgeIndex = static_cast<int>(genDcel.halfedges.size());
    const int newEdgeIndex = static_cast<int>(genDcel.edges.size());

    FunctionDCEL::Vertex newVertex;
    newVertex.ID = newVertexIndex;
    newVertex.valid = true;
    newVertex.halfedge = newHalfedgeIndex;
    newVertex.data.eCoords = point;
    newVertex.data.coords << static_cast<double>(point[0].to_double()),
        static_cast<double>(point[1].to_double()),
        static_cast<double>(point[2].to_double());

    FunctionDCEL::Halfedge newHalfedge = originalHalfedge;
    newHalfedge.ID = newHalfedgeIndex;
    newHalfedge.valid = true;
    newHalfedge.vertex = newVertexIndex;
    newHalfedge.prev = halfedgeIndex;
    newHalfedge.next = oldNext;
    newHalfedge.twin = -1;
    newHalfedge.edge = newEdgeIndex;

    FunctionDCEL::Edge newEdge = genDcel.edges[originalHalfedge.edge];
    newEdge.ID = newEdgeIndex;
    newEdge.valid = true;
    newEdge.halfedge = newHalfedgeIndex;

    try {
      genDcel.vertices.push_back(std::move(newVertex));
      genDcel.edges.push_back(std::move(newEdge));
      genDcel.halfedges.push_back(std::move(newHalfedge));
    } catch (...) {
      newHalfedgeIndex = -1;
      throw;
    }

    genDcel.halfedges[halfedgeIndex].next = newHalfedgeIndex;
    genDcel.halfedges[oldNext].prev = newHalfedgeIndex;
    genDcel.edges[originalHalfedge.edge].halfedge = halfedgeIndex;

    return true;
  }

  bool split_boundary_strip_at_exact_point(std::vector<int> &halfedgeStrip,
                                           const EVector3 &point,
                                           int &splitCount) {
    for (std::size_t position = 0; position < halfedgeStrip.size();
         ++position) {
      const int halfedgeIndex = halfedgeStrip[position];

      if (!genDcel.valid_halfedge(halfedgeIndex))
        return false;

      const int next = genDcel.halfedges[halfedgeIndex].next;
      if (!genDcel.valid_halfedge(next))
        return false;

      const int startVertex = genDcel.halfedges[halfedgeIndex].vertex;
      const int endVertex = genDcel.halfedges[next].vertex;

      if (!genDcel.valid_vertex(startVertex) ||
          !genDcel.valid_vertex(endVertex))
        return false;

      const EVector3 &start = genDcel.vertices[startVertex].data.eCoords;
      const EVector3 &end = genDcel.vertices[endVertex].data.eCoords;

      if (exact_point_equal(point, start) || exact_point_equal(point, end))
        return true;

      if (!exact_point_strictly_inside_segment(point, start, end))
        continue;

      int newHalfedge = -1;
      if (!split_boundary_halfedge_at_exact_point(halfedgeIndex, point,
                                                  newHalfedge))
        return false;

      if (newHalfedge < 0)
        return false;

      halfedgeStrip.insert(halfedgeStrip.begin() +
                               static_cast<std::ptrdiff_t>(position + 1),
                           newHalfedge);
      ++splitCount;
      return true;
    }

    return false;
  }

  bool strip_contains_exact_point(const std::vector<int> &vertexStrip,
                                  const EVector3 &point) const {
    for (const int vertex : vertexStrip) {
      if (!genDcel.valid_vertex(vertex))
        return false;

      if (exact_point_equal(genDcel.vertices[vertex].data.eCoords, point))
        return true;
    }

    return false;
  }

  bool synchronize_boundary_strip_subdivisions(SimplifyScratch &scratch,
                                               int &splitCount) {
    splitCount = 0;

    if (scratch.maxOrigHE < 0)
      return true;

    const FunctionDCEL backup = genDcel;

    const auto rollback = [&]() { genDcel = backup; };

    const auto fail = [&](const char *message, const int originalHalfedge) {
      rollback();

      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "synchronize_boundary_strip_subdivisions()]: "
                  << message;

        if (originalHalfedge >= 0)
          directional::diagnostic_stderr() << " (original halfedge " << originalHalfedge << ')';

        directional::diagnostic_stderr() << '\n';
      }

      return false;
    };

    try {
      for (int originalHalfedge = 0; originalHalfedge <= scratch.maxOrigHE;
           ++originalHalfedge) {
        const auto &vertices1 = scratch.vertexSets1[originalHalfedge];
        const auto &vertices2 = scratch.vertexSets2[originalHalfedge];

        if (vertices1.empty() || vertices2.empty())
          continue;

        std::vector<EVector3> missingFromFirst;
        std::vector<EVector3> missingFromSecond;

        missingFromFirst.reserve(vertices2.size());
        missingFromSecond.reserve(vertices1.size());

        for (const int vertex : vertices2) {
          if (!genDcel.valid_vertex(vertex))
            return fail("second strip contains an invalid vertex",
                        originalHalfedge);

          const EVector3 &point = genDcel.vertices[vertex].data.eCoords;
          if (!strip_contains_exact_point(vertices1, point))
            missingFromFirst.push_back(point);
        }

        for (const int vertex : vertices1) {
          if (!genDcel.valid_vertex(vertex))
            return fail("first strip contains an invalid vertex",
                        originalHalfedge);

          const EVector3 &point = genDcel.vertices[vertex].data.eCoords;
          if (!strip_contains_exact_point(vertices2, point))
            missingFromSecond.push_back(point);
        }

        if (missingFromFirst.empty() && missingFromSecond.empty())
          continue;

        std::vector<int> firstHalfedges =
            scratch.boundEdgeCollect1[originalHalfedge];
        std::vector<int> secondHalfedges =
            scratch.boundEdgeCollect2[originalHalfedge];

        for (const EVector3 &point : missingFromFirst) {
          if (!split_boundary_strip_at_exact_point(firstHalfedges, point,
                                                   splitCount))
            return fail("failed to split the first boundary strip",
                        originalHalfedge);
        }

        for (const EVector3 &point : missingFromSecond) {
          if (!split_boundary_strip_at_exact_point(secondHalfedges, point,
                                                   splitCount))
            return fail("failed to split the second boundary strip",
                        originalHalfedge);
        }
      }
    } catch (const std::exception &error) {
      rollback();
      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "synchronize_boundary_strip_subdivisions()]: "
                  << error.what() << '\n';
      }
      return false;
    } catch (...) {
      rollback();
      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "synchronize_boundary_strip_subdivisions()]: unknown "
                     "failure\n";
      }
      return false;
    }

    if (splitCount == 0)
      return true;

    if (!genDcel.check_consistency(mData.verbose, true, false, false))
      return fail("post-synchronization consistency check failed", -1);

    if (mData.verbose) {
      directional::diagnostic_stdout() << "[Directional::NFunctionMesher::"
                   "synchronize_boundary_strip_subdivisions()]: inserted "
                << splitCount << " shared-edge split vertices\n";
    }

    return true;
  }

  bool build_vertex_matches(SimplifyScratch &scratch) {
    scratch.vertexMatches.clear();

    /*
     * Reserve based only on paired strips. One-sided strips cannot
     * generate matches.
     */
    std::size_t estimatedMatchCount = 0;

    for (int i = 0; i <= scratch.maxOrigHE; ++i) {
      const auto &set1 = scratch.vertexSets1[i];
      const auto &set2 = scratch.vertexSets2[i];

      if (!set1.empty() && !set2.empty()) {
        estimatedMatchCount += std::max(set1.size(), set2.size());
      }
    }

    scratch.vertexMatches.reserve(estimatedMatchCount);

    for (int i = 0; i <= scratch.maxOrigHE; ++i) {
      log_progress("vertex match build", i, scratch.maxOrigHE + 1);

      const auto &vertexSet1 = scratch.vertexSets1[i];

      const auto &vertexSet2 = scratch.vertexSets2[i];

      /*
       * A match requires two corresponding strips.
       *
       * Both empty:
       *   this original halfedge produced no boundary strip.
       *
       * One empty:
       *   this is an external/open boundary with no opposite side to
       *   identify. Leave its vertices independent.
       */
      if (vertexSet1.empty() || vertexSet2.empty()) {
        if (mData.verbose && vertexSet1.empty() != vertexSet2.empty()) {
          directional::diagnostic_stdout() << "[Directional::NFunctionMesher::"
                       "build_vertex_matches()]: "
                    << "skipping one-sided boundary strip for "
                       "original halfedge "
                    << i << "; strip sizes " << vertexSet1.size() << " and "
                    << vertexSet2.size() << '\n';
        }

        continue;
      }

      /*
       * The current matching implementation requires equal-size strips.
       * This is still a real inconsistency because both sides exist but
       * have different sampling counts.
       */
      if (vertexSet1.size() != vertexSet2.size()) {
        if (mData.verbose) {
          directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                       "build_vertex_matches()]: "
                    << "mismatched paired strip sizes for original halfedge "
                    << i << ": " << vertexSet1.size() << " versus "
                    << vertexSet2.size() << '\n';
        }

        const auto printStrip = [&](const char *label,
                                    const std::vector<int> &strip) {
          directional::diagnostic_stderr() << "  " << label << ":\n";

          for (std::size_t position = 0; position < strip.size(); ++position) {
            const int vertex = strip[position];

            if (!genDcel.valid_vertex(vertex)) {
              directional::diagnostic_stderr() << "    [" << position << "] vertex " << vertex
                        << " INVALID\n";
              continue;
            }

            const auto &exact = genDcel.vertices[vertex].data.eCoords;

            const auto &approx = genDcel.vertices[vertex].data.coords;

            const double exactX = static_cast<double>(exact[0].to_double());

            const double exactY = static_cast<double>(exact[1].to_double());

            const double exactZ = static_cast<double>(exact[2].to_double());

            const double errorX = approx[0] - exactX;

            const double errorY = approx[1] - exactY;

            const double errorZ = approx[2] - exactZ;

            const double errorSquared =
                errorX * errorX + errorY * errorY + errorZ * errorZ;

            directional::diagnostic_stderr() << "    [" << position << "] vertex " << vertex
                      << " exact-as-double=(" << exactX << ", " << exactY
                      << ", " << exactZ << ")"
                      << " stored-double=(" << approx[0] << ", " << approx[1]
                      << ", " << approx[2] << ")"
                      << " error2=" << errorSquared << '\n';
          }
        };

        if (mData.verbose) {
          printStrip("side 1", vertexSet1);
          printStrip("side 2", vertexSet2);
        }

        /*
         * Report exact ordered correspondences and keep them if every vertex on
         * the smaller side has an unambiguous exact match. Extra vertices stay
         * independent rather than forcing a non-exact seam identification.
         */
        std::size_t first = 0;
        std::size_t second = 0;
        bool diverged = false;
        std::vector<std::pair<int, int>> partialMatches;

        while (first < vertexSet1.size() && second < vertexSet2.size()) {
          const auto &point1 = genDcel.vertices[vertexSet1[first]].data.eCoords;

          const auto &point2 =
              genDcel.vertices[vertexSet2[second]].data.eCoords;

          if (exact_point_equal(point1, point2)) {
            if (mData.verbose) {
              directional::diagnostic_stderr() << "    exact match: side1[" << first
                        << "] <-> side2[" << second << "]\n";
            }

            ++first;
            ++second;
            partialMatches.emplace_back(
                vertexSet1[first - 1], vertexSet2[second - 1]);
            continue;
          }

          bool skipFirst = false;
          bool skipSecond = false;

          if (first + 1 < vertexSet1.size()) {
            const auto &next1 =
                genDcel.vertices[vertexSet1[first + 1]].data.eCoords;

            skipFirst = exact_point_equal(next1, point2);
          }

          if (second + 1 < vertexSet2.size()) {
            const auto &next2 =
                genDcel.vertices[vertexSet2[second + 1]].data.eCoords;

            skipSecond = exact_point_equal(point1, next2);
          }

          if (skipFirst && !skipSecond) {
            if (mData.verbose) {
              directional::diagnostic_stderr() << "    unmatched side1[" << first << "] vertex "
                        << vertexSet1[first] << '\n';
            }

            ++first;
            continue;
          }

          if (skipSecond && !skipFirst) {
            if (mData.verbose) {
              directional::diagnostic_stderr() << "    unmatched side2[" << second << "] vertex "
                        << vertexSet2[second] << '\n';
            }

            ++second;
            continue;
          }

          if (mData.verbose) {
            directional::diagnostic_stderr() << "    correspondence diverges at side1[" << first
                      << "] and side2[" << second << "]\n";
          }

          diverged = true;
          break;
        }

        while (first < vertexSet1.size()) {
          if (mData.verbose) {
            directional::diagnostic_stderr() << "    trailing unmatched side1[" << first << "] vertex "
                      << vertexSet1[first] << '\n';
          }
          ++first;
        }

        while (second < vertexSet2.size()) {
          if (mData.verbose) {
            directional::diagnostic_stderr() << "    trailing unmatched side2[" << second
                      << "] vertex " << vertexSet2[second] << '\n';
          }
          ++second;
        }

        const std::size_t requiredMatches =
            std::min(vertexSet1.size(), vertexSet2.size());
        if (!diverged && partialMatches.size() == requiredMatches) {
          scratch.vertexMatches.insert(scratch.vertexMatches.end(),
                                       partialMatches.begin(),
                                       partialMatches.end());
          if (mData.verbose) {
            directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                         "build_vertex_matches()]: "
                      << "accepted " << partialMatches.size()
                      << " exact partial strip matches for original halfedge "
                      << i << " and left "
                      << (std::max(vertexSet1.size(), vertexSet2.size()) -
                          requiredMatches)
                      << " unmatched vertices independent\n";
          }
          continue;
        }

        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "build_vertex_matches()]: "
                  << "mismatched paired strip sizes for original halfedge " << i
                  << ": " << vertexSet1.size() << " versus "
                  << vertexSet2.size() << '\n';
        printStrip("side 1", vertexSet1);
        printStrip("side 2", vertexSet2);
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "build_vertex_matches()]: "
                  << "rejected partial strip match"
                  << " diverged=" << (diverged ? "true" : "false")
                  << " matches=" << partialMatches.size()
                  << " required=" << requiredMatches << '\n';
        return false;
      }

      /*
       * Validate vertex IDs before exposing their coordinates through
       * VertexCoordinateView.
       */
      for (const int vertex : vertexSet1) {
        if (!genDcel.valid_vertex(vertex)) {
          if (mData.verbose) {
            directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                         "build_vertex_matches()]: "
                      << "first strip contains invalid vertex " << vertex
                      << " for original halfedge " << i << '\n';
          }

          return false;
        }
      }

      for (const int vertex : vertexSet2) {
        if (!genDcel.valid_vertex(vertex)) {
          if (mData.verbose) {
            directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                         "build_vertex_matches()]: "
                      << "second strip contains invalid vertex " << vertex
                      << " for original halfedge " << i << '\n';
          }

          return false;
        }
      }

      /*
       * No EVector3 arrays are allocated or copied. These lightweight
       * views read exact coordinates directly from the DCEL vertices.
       */
      const VertexCoordinateView pointSet1(genDcel, vertexSet1);

      const VertexCoordinateView pointSet2(genDcel, vertexSet2);

      std::vector<std::pair<int, int>> currentMatches;

      try {
        currentMatches = FindVertexMatch(mData.verbose, pointSet1, pointSet2);

      } catch (const std::exception &error) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "build_vertex_matches()]: "
                  << "matching failed for original halfedge " << i
                  << " with strip sizes " << pointSet1.size() << " and "
                  << pointSet2.size() << ": " << error.what() << '\n';

        return false;
      }

      for (const auto &match : currentMatches) {
        const int firstLocal = match.first;

        const int secondLocal = match.second;

        if (firstLocal < 0 ||
            firstLocal >= static_cast<int>(vertexSet1.size()) ||
            secondLocal < 0 ||
            secondLocal >= static_cast<int>(vertexSet2.size())) {
          if (mData.verbose) {
            directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                         "build_vertex_matches()]: "
                      << "matcher returned an out-of-range local index "
                      << "for original halfedge " << i << ": (" << firstLocal
                      << ", " << secondLocal << ")\n";
          }

          return false;
        }

        scratch.vertexMatches.emplace_back(
            vertexSet1[static_cast<std::size_t>(firstLocal)],
            vertexSet2[static_cast<std::size_t>(secondLocal)]);
      }
    }

    return true;
  }

  double scan_vertex_match_distance(const SimplifyScratch &scratch) const {
    double MaxDist = -327670000.0;
    for (int i = 0; i < static_cast<int>(scratch.vertexMatches.size()); i++)
      MaxDist = std::max(
          MaxDist,
          (genDcel.vertices[scratch.vertexMatches[i].first].data.coords -
           genDcel.vertices[scratch.vertexMatches[i].second].data.coords)
              .squaredNorm());

    if (mData.verbose)
      directional::diagnostic_stdout() << "[Directional::NFunctionMesher::simplify_mesh()]: "
                << "Max matching distance: " << MaxDist << std::endl;

    return MaxDist;
  }

  int compute_vertex_representatives(const SimplifyScratch &scratch) {
    TransVertices.resize(genDcel.vertices.size());
    return connectedComponents(scratch.vertexMatches, TransVertices);
  }

  void rebuild_vertex_table(const int numNewVertices) {
    std::vector<bool> transClaimed(numNewVertices);
    for (int i = 0; i < numNewVertices; i++)
      transClaimed[i] = false;

    std::vector<FunctionDCEL::Vertex> NewVertices(numNewVertices);
    for (int i = 0; i < static_cast<int>(genDcel.vertices.size()); i++) {
      log_progress("vertex representative rebuild", i,
                   static_cast<int>(genDcel.vertices.size()));
      if (!genDcel.vertices[i].valid)
        continue;
      FunctionDCEL::Vertex NewVertex = genDcel.vertices[i];
      NewVertex.ID = TransVertices[i];
      transClaimed[TransVertices[i]] = true;
      NewVertices[TransVertices[i]] = NewVertex;
    }

    for (int i = 0; i < numNewVertices; i++)
      if (!transClaimed[i])
        NewVertices[i].valid = false;

    genDcel.vertices = NewVertices;
  }

  void remap_halfedge_vertices(std::vector<int> &preRemapOrigin,
                               std::vector<int> &preRemapTarget) {
    for (int i = 0; i < static_cast<int>(genDcel.halfedges.size()); i++) {
      log_progress("halfedge vertex remap", i,
                   static_cast<int>(genDcel.halfedges.size()));
      if (!genDcel.halfedges[i].valid)
        continue;
      preRemapOrigin[i] = genDcel.halfedges[i].vertex;
      if (genDcel.halfedges[i].next >= 0)
        preRemapTarget[i] = genDcel.halfedges[genDcel.halfedges[i].next].vertex;
      genDcel.halfedges[i].vertex = TransVertices[genDcel.halfedges[i].vertex];
      genDcel.vertices[genDcel.halfedges[i].vertex].halfedge = i;
    }
  }

  bool prune_remap_created_degenerates(const std::vector<int> &preRemapOrigin,
                                       const std::vector<int> &preRemapTarget) {
    int prunedCount = 0;
    int detailedLogs = 0;

    /*
     * Removing one degenerate may expose another, so repeat
     * until a complete pass makes no change.
     *
     * Each successful removal strictly reduces the number of
     * valid halfedges, which guarantees termination.
     */
    for (;;) {
      bool changed = false;

      const int halfedgeCount = static_cast<int>(genDcel.halfedges.size());

      for (int he = 0; he < halfedgeCount; ++he) {
        if (!genDcel.valid_halfedge(he))
          continue;

        const int next = genDcel.halfedges[he].next;

        if (!genDcel.valid_halfedge(next))
          return false;

        if (genDcel.halfedges[he].vertex != genDcel.halfedges[next].vertex) {
          continue;
        }

        if (mData.verbose && detailedLogs < 8) {
          directional::diagnostic_stdout() << "[Directional::NFunctionMesher::"
                       "prune_remap_created_degenerates()]: "
                    << "removing degenerate halfedge " << he << " origHalfedge="
                    << genDcel.halfedges[he].data.origHalfedge
                    << " face=" << genDcel.halfedges[he].face
                    << " edge=" << genDcel.halfedges[he].edge
                    << " twin=" << genDcel.halfedges[he].twin << " before=("
                    << preRemapOrigin[he] << " -> " << preRemapTarget[he]
                    << ") after=(" << genDcel.halfedges[he].vertex << " -> "
                    << genDcel.halfedges[next].vertex << ")" << std::endl;

          ++detailedLogs;
        }

        const std::size_t validBefore =
            std::count_if(genDcel.halfedges.begin(), genDcel.halfedges.end(),
                          [](const auto &halfedge) { return halfedge.valid; });

        if (!genDcel.remove_degenerate_edge(he, mData.verbose)) {
          return false;
        }

        const std::size_t validAfter =
            std::count_if(genDcel.halfedges.begin(), genDcel.halfedges.end(),
                          [](const auto &halfedge) { return halfedge.valid; });

        if (validAfter >= validBefore) {
          if (mData.verbose) {
            directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                         "prune_remap_created_degenerates()]: "
                      << "successful removal did not reduce "
                         "valid halfedge count"
                      << std::endl;
          }

          return false;
        }

        ++prunedCount;
        changed = true;

        /*
         * Topology changed; restart from index zero.
         */
        break;
      }

      if (!changed)
        break;
    }

    if (!genDcel.rebuild_representative_halfedges(mData.verbose, true)) {
      return false;
    }

    if (mData.verbose) {
      directional::diagnostic_stdout() << "[Directional::NFunctionMesher::"
                   "prune_remap_created_degenerates()]: "
                << "removed degenerate edges: " << prunedCount << std::endl;
    }

    return true;
  }

  int retwin_halfedges() {
    int preservedTwinPairs = 0;
    int staleTwinPairsCleared = 0;
    int twinPairsCreated = 0;

    const int halfedgeCount = static_cast<int>(genDcel.halfedges.size());

    const auto fail = [&](const char *message, const int index = -1) -> int {
      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "retwin_halfedges()]: "
                  << message;

        if (index >= 0) {
          directional::diagnostic_stderr() << " (index " << index << ")";
        }

        directional::diagnostic_stderr() << '\n';
      }

      return -1;
    };

    const auto endpoints = [&](const int halfedge, int &source,
                               int &target) -> bool {
      if (!genDcel.valid_halfedge(halfedge)) {
        return false;
      }

      const int next = genDcel.halfedges[halfedge].next;

      if (!genDcel.valid_halfedge(next)) {
        return false;
      }

      source = genDcel.halfedges[halfedge].vertex;

      target = genDcel.halfedges[next].vertex;

      if (!genDcel.valid_vertex(source) || !genDcel.valid_vertex(target)) {
        return false;
      }

      if (source == target) {
        return false;
      }

      return true;
    };

    const auto directedEdgeKey = [](const int source,
                                    const int target) -> std::uint64_t {
      const std::uint64_t sourceBits =
          static_cast<std::uint64_t>(static_cast<std::uint32_t>(source));

      const std::uint64_t targetBits =
          static_cast<std::uint64_t>(static_cast<std::uint32_t>(target));

      return (sourceBits << 32U) | targetBits;
    };

    /*
     * ------------------------------------------------------------
     * Phase 1: validate existing twin pairs after vertex remapping.
     *
     * Keep pairs whose endpoint directions are still opposite.
     * Clear stale pairs symmetrically so they can be rebuilt below.
     * ------------------------------------------------------------
     */
    std::vector<unsigned char> existingTwinVisited(
        static_cast<std::size_t>(halfedgeCount), static_cast<unsigned char>(0));

    for (int he = 0; he < halfedgeCount; ++he) {
      if (!genDcel.halfedges[he].valid) {
        continue;
      }

      if (existingTwinVisited[he]) {
        continue;
      }

      const int twin = genDcel.halfedges[he].twin;

      if (twin == -1) {
        continue;
      }

      if (twin < -1) {
        return fail("halfedge has invalid negative twin", he);
      }

      if (!genDcel.valid_halfedge(twin)) {
        return fail("halfedge references invalid twin", he);
      }

      if (twin == he) {
        return fail("halfedge is twinned with itself", he);
      }

      /*
       * Mark both now so the pair is handled once.
       */
      existingTwinVisited[he] = static_cast<unsigned char>(1);

      existingTwinVisited[twin] = static_cast<unsigned char>(1);

      const bool mutual = genDcel.halfedges[twin].twin == he;

      int source = -1;
      int target = -1;
      int twinSource = -1;
      int twinTarget = -1;

      if (!endpoints(he, source, target)) {
        return fail("failed to determine halfedge endpoints", he);
      }

      if (!endpoints(twin, twinSource, twinTarget)) {
        return fail("failed to determine twin endpoints", twin);
      }

      const bool reversedEndpoints =
          source == twinTarget && target == twinSource;

      if (mutual && reversedEndpoints) {
        /*
         * This pair is still geometrically and topologically valid.
         */
        ++preservedTwinPairs;
        continue;
      }

      /*
       * Clear both directions if either side still references the other.
       *
       * A non-mutual stale relationship must not survive into the hash
       * rebuild.
       */
      if (genDcel.halfedges[he].twin == twin) {
        genDcel.halfedges[he].twin = -1;
      }

      if (genDcel.halfedges[twin].twin == he) {
        genDcel.halfedges[twin].twin = -1;
      }

      /*
       * If the relationship was non-mutual, clear the current halfedge
       * regardless. Its referenced counterpart will be independently
       * validated when encountered.
       */
      if (!mutual) {
        genDcel.halfedges[he].twin = -1;
      }

      ++staleTwinPairsCleared;
    }

    /*
     * A stale non-mutual relationship may point to another halfedge
     * that still carries an unrelated twin. Perform a final cleanup:
     * every remaining twin must now be mutual and endpoint-reversed.
     */
    for (int he = 0; he < halfedgeCount; ++he) {
      if (!genDcel.halfedges[he].valid) {
        continue;
      }

      const int twin = genDcel.halfedges[he].twin;

      if (twin < 0) {
        continue;
      }

      if (!genDcel.valid_halfedge(twin) || genDcel.halfedges[twin].twin != he) {
        genDcel.halfedges[he].twin = -1;
        continue;
      }

      int source = -1;
      int target = -1;
      int twinSource = -1;
      int twinTarget = -1;

      if (!endpoints(he, source, target) ||
          !endpoints(twin, twinSource, twinTarget)) {
        return fail("failed to validate surviving twin endpoints", he);
      }

      if (source != twinTarget || target != twinSource) {
        genDcel.halfedges[he].twin = -1;

        if (genDcel.halfedges[twin].twin == he) {
          genDcel.halfedges[twin].twin = -1;
        }
      }
    }

    /*
     * ------------------------------------------------------------
     * Phase 2: hash all currently unmatched directed halfedges.
     * ------------------------------------------------------------
     */
    std::unordered_map<std::uint64_t, int> pendingTwins;

    pendingTwins.reserve(genDcel.halfedges.size());

    pendingTwins.max_load_factor(0.7f);

    for (int he = 0; he < halfedgeCount; ++he) {
      log_progress("halfedge twinning", he, halfedgeCount);

      if (!genDcel.halfedges[he].valid) {
        continue;
      }

      /*
       * Correct existing pairs survived Phase 1 and need no work.
       */
      if (genDcel.halfedges[he].twin >= 0) {
        continue;
      }

      int source = -1;
      int target = -1;

      if (!endpoints(he, source, target)) {
        return fail("invalid endpoints for unmatched halfedge", he);
      }

      const std::uint64_t reverseKey = directedEdgeKey(target, source);

      const auto reverse = pendingTwins.find(reverseKey);

      if (reverse == pendingTwins.end()) {
        const std::uint64_t forwardKey = directedEdgeKey(source, target);

        const auto insertion = pendingTwins.emplace(forwardKey, he);

        /*
         * Two unmatched halfedges with identical direction indicate
         * duplicate or non-manifold topology. Silently keeping one would
         * leave the other incorrectly classified as a boundary.
         */
        if (!insertion.second) {
          if (mData.verbose) {
            directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                         "retwin_halfedges()]: "
                      << "duplicate unmatched directed edge " << source
                      << " -> " << target << " at halfedges "
                      << insertion.first->second << " and " << he << '\n';
          }

          return -1;
        }

        continue;
      }

      const int other = reverse->second;

      if (!genDcel.valid_halfedge(other)) {
        return fail("hash table contains invalid halfedge", other);
      }

      if (genDcel.halfedges[other].twin >= 0) {
        return fail("hash candidate is already twinned", other);
      }

      int otherSource = -1;
      int otherTarget = -1;

      if (!endpoints(other, otherSource, otherTarget)) {
        return fail("invalid hash candidate endpoints", other);
      }

      if (otherSource != target || otherTarget != source) {
        return fail("hash candidate endpoint mismatch", other);
      }

      /*
       * ----------------------------------------------------------
       * Create mutual twin relationship.
       * ----------------------------------------------------------
       */
      genDcel.halfedges[other].twin = he;
      genDcel.halfedges[he].twin = other;

      const int otherEdge = genDcel.halfedges[other].edge;

      const int currentEdge = genDcel.halfedges[he].edge;

      if (!genDcel.valid_edge(otherEdge)) {
        return fail("candidate twin references invalid edge", otherEdge);
      }

      if (!genDcel.valid_edge(currentEdge)) {
        return fail("current halfedge references invalid edge", currentEdge);
      }

      if (otherEdge != currentEdge) {
        /*
         * Preserve the current implementation's ownership rule:
         *
         * currentEdge survives;
         * otherEdge is retired;
         * both halfedges point at currentEdge.
         */
        genDcel.edges[otherEdge].valid = false;
        genDcel.edges[otherEdge].halfedge = -1;

        genDcel.halfedges[other].edge = currentEdge;
      }

      genDcel.edges[currentEdge].valid = true;
      genDcel.edges[currentEdge].halfedge = he;

      if (genDcel.halfedges[he].data.isFunction ||
          genDcel.halfedges[other].data.isFunction) {
        genDcel.halfedges[he].data.isFunction = true;
        genDcel.halfedges[other].data.isFunction = true;
      }

      pendingTwins.erase(reverse);
      ++twinPairsCreated;
    }

    /*
     * ------------------------------------------------------------
     * Phase 3: validate all resulting twin relationships.
     * ------------------------------------------------------------
     */
    for (int he = 0; he < halfedgeCount; ++he) {
      if (!genDcel.halfedges[he].valid) {
        continue;
      }

      const int twin = genDcel.halfedges[he].twin;

      if (twin == -1) {
        continue;
      }

      if (!genDcel.valid_halfedge(twin)) {
        return fail("resulting twin is invalid", he);
      }

      if (genDcel.halfedges[twin].twin != he) {
        return fail("resulting twin relationship is not mutual", he);
      }

      int source = -1;
      int target = -1;
      int twinSource = -1;
      int twinTarget = -1;

      if (!endpoints(he, source, target) ||
          !endpoints(twin, twinSource, twinTarget)) {
        return fail("failed to validate final twin endpoints", he);
      }

      if (source != twinTarget || target != twinSource) {
        return fail("final twin endpoints are not reversed", he);
      }

      if (genDcel.halfedges[he].edge != genDcel.halfedges[twin].edge) {
        return fail("final twin pair references different edges", he);
      }
    }

    if (mData.verbose) {
      directional::diagnostic_stdout() << "[Directional::NFunctionMesher::"
                   "retwin_halfedges()]: preserved "
                << preservedTwinPairs << " existing twin pairs, cleared "
                << staleTwinPairsCleared << " stale pairs, created "
                << twinPairsCreated
                << " new twin pairs; unmatched boundary halfedges: "
                << pendingTwins.size() << '\n';
    }

    return twinPairsCreated;
  }

  bool classify_triangle_regions(SimplifyScratch &scratch) {
    const int vertexCount = static_cast<int>(genDcel.vertices.size());

    const int halfedgeCount = static_cast<int>(genDcel.halfedges.size());

    const auto fail = [&](const char *message, const int index = -1) {
      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "classify_triangle_regions]: "
                  << message;

        if (index >= 0)
          directional::diagnostic_stderr() << " " << index;

        directional::diagnostic_stderr() << '\n';
      }

      return false;
    };

    /*
     * Invalid vertices are never considered pure triangles,
     * boundaries, or ears.
     */
    scratch.isPureTriangle.assign(static_cast<std::size_t>(vertexCount), false);

    scratch.isBoundary.assign(static_cast<std::size_t>(vertexCount), false);

    scratch.isEar.assign(static_cast<std::size_t>(vertexCount), false);

    /*
     * Valid vertices start as pure-triangle candidates.
     */
    for (int vertex = 0; vertex < vertexCount; ++vertex) {
      log_progress("triangle component init", vertex, vertexCount);

      if (genDcel.vertices[vertex].valid)
        scratch.isPureTriangle[vertex] = true;
    }

    /*
     * Classify vertices touched by valid halfedges.
     */
    for (int halfedge = 0; halfedge < halfedgeCount; ++halfedge) {
      log_progress("triangle component classify", halfedge, halfedgeCount);

      const auto &he = genDcel.halfedges[halfedge];

      if (!he.valid)
        continue;

      const int origin = he.vertex;

      if (!genDcel.valid_vertex_index(origin)) {
        return fail("valid halfedge references invalid origin vertex",
                    halfedge);
      }

      const int next = he.next;

      if (!genDcel.valid_halfedge_index(next)) {
        return fail("valid halfedge has invalid next link", halfedge);
      }

      const int target = genDcel.halfedges[next].vertex;

      if (!genDcel.valid_vertex_index(target)) {
        return fail("valid halfedge references invalid target vertex",
                    halfedge);
      }

      /*
       * A function edge means both endpoints participate
       * in the retained non-triangular structure.
       */
      if (he.data.isFunction) {
        scratch.isPureTriangle[origin] = false;
        scratch.isPureTriangle[target] = false;
      }

      /*
       * Only valid halfedges may classify a boundary.
       */
      if (he.twin == -1) {
        scratch.isBoundary[origin] = true;
        scratch.isPureTriangle[origin] = false;
      } else if (he.twin < -1) {
        return fail("halfedge has invalid negative twin sentinel", halfedge);
      } else if (!genDcel.valid_halfedge(he.twin)) {
        return fail("halfedge has invalid twin", halfedge);
      }
    }

    /*
     * Detect ears.
     *
     * A boundary ear has two consecutive boundary halfedges
     * around the same origin vertex:
     *
     *     incident halfedge is boundary
     *     incident.prev is boundary
     */
    for (int vertex = 0; vertex < vertexCount; ++vertex) {
      log_progress("triangle ear classify", vertex, vertexCount);

      if (!genDcel.vertices[vertex].valid)
        continue;

      const int incident = genDcel.vertices[vertex].halfedge;

      if (!genDcel.valid_halfedge(incident)) {
        return fail("valid vertex references invalid incident halfedge",
                    vertex);
      }

      if (genDcel.halfedges[incident].vertex != vertex) {
        return fail("vertex incident halfedge has different origin", vertex);
      }

      const int prev = genDcel.halfedges[incident].prev;

      if (!genDcel.valid_halfedge_index(prev)) {
        return fail("incident halfedge has invalid prev link", incident);
      }

      const int incidentTwin = genDcel.halfedges[incident].twin;

      const int prevTwin = genDcel.halfedges[prev].twin;

      if (incidentTwin < -1) {
        return fail("incident halfedge has invalid twin sentinel", incident);
      }

      if (prevTwin < -1) {
        return fail("previous halfedge has invalid twin sentinel", prev);
      }

      if (incidentTwin >= 0 && !genDcel.valid_halfedge(incidentTwin)) {
        return fail("incident halfedge has invalid twin", incident);
      }

      if (prevTwin >= 0 && !genDcel.valid_halfedge(prevTwin)) {
        return fail("previous halfedge has invalid twin", prev);
      }

      const bool isEar = incidentTwin == -1 && prevTwin == -1;

      scratch.isEar[vertex] = isEar;

      if (isEar) {
        scratch.isBoundary[vertex] = true;
        scratch.isPureTriangle[vertex] = false;
      }
    }

    return true;
  }

  bool prune_dangling_interior_function_edges() {
    const int vertexCount = static_cast<int>(genDcel.vertices.size());

    const int halfedgeCount = static_cast<int>(genDcel.halfedges.size());

    if (vertexCount == 0 || halfedgeCount == 0) {
      return true;
    }

    /*
     * Function degree counts outgoing function halfedges at each vertex.
     *
     * A valid interior function skeleton should not contain degree-one
     * vertices. Such a vertex is a dangling leaf and cannot participate in
     * the cyclic rewiring performed by realign_hex_halfedges().
     */
    std::vector<int> functionDegree(static_cast<std::size_t>(vertexCount), 0);

    std::vector<unsigned char> isBoundaryVertex(
        static_cast<std::size_t>(vertexCount), static_cast<unsigned char>(0));

    for (int he = 0; he < halfedgeCount; ++he) {
      if (!genDcel.valid_halfedge(he)) {
        continue;
      }

      const auto &halfedge = genDcel.halfedges[static_cast<std::size_t>(he)];

      const int origin = halfedge.vertex;

      if (origin < 0 || origin >= vertexCount) {
        if (mData.verbose) {
          directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                       "prune_dangling_interior_function_edges()]: "
                    << "halfedge " << he << " has invalid origin vertex "
                    << origin << '\n';
        }

        return false;
      }

      if (halfedge.twin == -1) {
        isBoundaryVertex[static_cast<std::size_t>(origin)] =
            static_cast<unsigned char>(1);
      }

      if (halfedge.data.isFunction) {
        ++functionDegree[static_cast<std::size_t>(origin)];
      }
    }

    std::deque<int> pendingVertices;

    std::vector<unsigned char> queued(static_cast<std::size_t>(vertexCount),
                                      static_cast<unsigned char>(0));

    const auto queueIfDangling = [&](const int vertex) {
      if (vertex < 0 || vertex >= vertexCount) {
        return;
      }

      if (!genDcel.vertices[static_cast<std::size_t>(vertex)].valid) {
        return;
      }

      if (isBoundaryVertex[static_cast<std::size_t>(vertex)] != 0) {
        return;
      }

      if (functionDegree[static_cast<std::size_t>(vertex)] != 1) {
        return;
      }

      if (queued[static_cast<std::size_t>(vertex)] != 0) {
        return;
      }

      queued[static_cast<std::size_t>(vertex)] = static_cast<unsigned char>(1);

      pendingVertices.push_back(vertex);
    };

    for (int vertex = 0; vertex < vertexCount; ++vertex) {
      queueIfDangling(vertex);
    }

    std::size_t removedEdges = 0;
    std::size_t processedLeaves = 0;

    while (!pendingVertices.empty()) {
      const int vertex = pendingVertices.front();

      pendingVertices.pop_front();

      queued[static_cast<std::size_t>(vertex)] = static_cast<unsigned char>(0);

      if (!genDcel.vertices[static_cast<std::size_t>(vertex)].valid) {
        continue;
      }

      if (isBoundaryVertex[static_cast<std::size_t>(vertex)] != 0) {
        continue;
      }

      if (functionDegree[static_cast<std::size_t>(vertex)] != 1) {
        continue;
      }

      ++processedLeaves;

      int danglingHalfedge = -1;

      /*
       * Find the one remaining outgoing function halfedge.
       *
       * A linear scan is acceptable for diagnostics but unnecessarily
       * expensive globally. Walk the local fan instead.
       */
      const int fanStart =
          genDcel.vertices[static_cast<std::size_t>(vertex)].halfedge;

      if (!genDcel.valid_halfedge(fanStart)) {
        if (mData.verbose) {
          directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                       "prune_dangling_interior_function_edges()]: "
                    << "vertex " << vertex << " has invalid incident halfedge "
                    << fanStart << '\n';
        }

        return false;
      }

      int current = fanStart;

      std::vector<unsigned char> visited(
          static_cast<std::size_t>(halfedgeCount),
          static_cast<unsigned char>(0));

      for (int steps = 0; steps < halfedgeCount; ++steps) {
        if (!genDcel.valid_halfedge(current)) {
          if (mData.verbose) {
            directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                         "prune_dangling_interior_function_edges()]: "
                      << "invalid halfedge " << current
                      << " while walking fan of vertex " << vertex << '\n';
          }

          return false;
        }

        if (visited[static_cast<std::size_t>(current)] != 0) {
          if (current != fanStart) {
            if (mData.verbose) {
              directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                           "prune_dangling_interior_function_edges()]: "
                        << "fan of vertex " << vertex
                        << " entered a non-start cycle at halfedge " << current
                        << '\n';
            }

            return false;
          }

          break;
        }

        visited[static_cast<std::size_t>(current)] =
            static_cast<unsigned char>(1);

        const auto &halfedge =
            genDcel.halfedges[static_cast<std::size_t>(current)];

        if (halfedge.vertex != vertex) {
          if (mData.verbose) {
            directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                         "prune_dangling_interior_function_edges()]: "
                      << "fan walk for vertex " << vertex
                      << " reached halfedge " << current << " with origin "
                      << halfedge.vertex << '\n';
          }

          return false;
        }

        if (halfedge.data.isFunction) {
          if (danglingHalfedge != -1) {
            /*
             * The cached degree is inconsistent with the actual fan.
             */
            if (mData.verbose) {
              directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                           "prune_dangling_interior_function_edges()]: "
                        << "vertex " << vertex
                        << " was recorded with function degree one but fan "
                           "contains multiple function halfedges: "
                        << danglingHalfedge << " and " << current << '\n';
            }

            return false;
          }

          danglingHalfedge = current;
        }

        const int twin = halfedge.twin;

        if (twin == -1) {
          /*
           * This should have marked the vertex as boundary.
           */
          isBoundaryVertex[static_cast<std::size_t>(vertex)] =
              static_cast<unsigned char>(1);

          danglingHalfedge = -1;
          break;
        }

        if (!genDcel.valid_halfedge(twin)) {
          if (mData.verbose) {
            directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                         "prune_dangling_interior_function_edges()]: "
                      << "halfedge " << current << " has invalid twin " << twin
                      << '\n';
          }

          return false;
        }

        const int nextAroundVertex =
            genDcel.halfedges[static_cast<std::size_t>(twin)].next;

        if (!genDcel.valid_halfedge_index(nextAroundVertex)) {
          if (mData.verbose) {
            directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                         "prune_dangling_interior_function_edges()]: "
                      << "invalid twin-next " << nextAroundVertex
                      << " while walking vertex " << vertex << '\n';
          }

          return false;
        }

        current = nextAroundVertex;

        if (current == fanStart) {
          break;
        }
      }

      if (danglingHalfedge < 0) {
        continue;
      }

      auto &halfedge =
          genDcel.halfedges[static_cast<std::size_t>(danglingHalfedge)];

      const int twin = halfedge.twin;

      if (!genDcel.valid_halfedge(twin)) {
        if (mData.verbose) {
          directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                       "prune_dangling_interior_function_edges()]: "
                    << "dangling function halfedge " << danglingHalfedge
                    << " has invalid twin " << twin << '\n';
        }

        return false;
      }

      auto &twinHalfedge = genDcel.halfedges[static_cast<std::size_t>(twin)];

      const int oppositeVertex = twinHalfedge.vertex;

      if (oppositeVertex < 0 || oppositeVertex >= vertexCount) {
        if (mData.verbose) {
          directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                       "prune_dangling_interior_function_edges()]: "
                    << "twin " << twin << " has invalid origin vertex "
                    << oppositeVertex << '\n';
        }

        return false;
      }

      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "prune_dangling_interior_function_edges()]: "
                  << "removing dangling function edge"
                  << " halfedge=" << danglingHalfedge << " twin=" << twin
                  << " leafVertex=" << vertex
                  << " oppositeVertex=" << oppositeVertex
                  << " function=" << halfedge.data.origNFunctionIndex
                  << " leafDegree="
                  << functionDegree[static_cast<std::size_t>(vertex)]
                  << " oppositeDegree="
                  << functionDegree[static_cast<std::size_t>(oppositeVertex)]
                  << '\n';
      }

      /*
       * Preserve the DCEL edge and all geometric topology. Only remove it
       * from the retained function skeleton.
       */
      if (halfedge.data.isFunction) {
        halfedge.data.isFunction = false;

        --functionDegree[static_cast<std::size_t>(vertex)];
      }

      if (twinHalfedge.data.isFunction) {
        twinHalfedge.data.isFunction = false;

        --functionDegree[static_cast<std::size_t>(oppositeVertex)];
      }

      if (functionDegree[static_cast<std::size_t>(vertex)] < 0 ||
          functionDegree[static_cast<std::size_t>(oppositeVertex)] < 0) {
        if (mData.verbose) {
          directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                       "prune_dangling_interior_function_edges()]: "
                    << "function degree became negative while pruning edge "
                    << danglingHalfedge << '\n';
        }

        return false;
      }

      ++removedEdges;

      /*
       * Removing one leaf can expose another leaf at the opposite endpoint.
       * Queue both endpoints, allowing the process to peel an entire
       * dangling chain.
       */
      queueIfDangling(vertex);
      queueIfDangling(oppositeVertex);
    }

    /*
     * Verify that no interior degree-one function vertices remain.
     */
    std::size_t remainingInteriorLeaves = 0;

    for (int vertex = 0; vertex < vertexCount; ++vertex) {
      if (!genDcel.vertices[static_cast<std::size_t>(vertex)].valid) {
        continue;
      }

      if (isBoundaryVertex[static_cast<std::size_t>(vertex)] != 0) {
        continue;
      }

      if (functionDegree[static_cast<std::size_t>(vertex)] == 1) {
        ++remainingInteriorLeaves;

        if (mData.verbose && remainingInteriorLeaves <= 20) {
          directional::diagnostic_stderr()
              << "[Directional::NFunctionMesher::"
                 "prune_dangling_interior_function_edges()]: "
              << "remaining interior function leaf"
              << " vertex=" << vertex << " storedHalfedge="
              << genDcel.vertices[static_cast<std::size_t>(vertex)].halfedge
              << '\n';
        }
      }
    }

    if (mData.verbose) {
      directional::diagnostic_stdout() << "[Directional::NFunctionMesher::"
                   "prune_dangling_interior_function_edges()]: "
                << "summary\n"
                << "  initial queued/processed leaves: " << processedLeaves
                << '\n'
                << "  removed dangling function edges: " << removedEdges << '\n'
                << "  remaining interior leaves: " << remainingInteriorLeaves
                << '\n';
    }

    if (remainingInteriorLeaves == 0) {
      mData.diagnostics.danglingFunctionEdgesCleared += removedEdges;
      return true;
    }

    return false;
  }

  bool apply_function_skeleton_edit_plan(FunctionSkeletonEditPlan &plan) {
    std::set<int> clearedFunctionEdges;

    for (const int halfedgeIndex : plan.clearFunctionHalfedges) {
      if (!genDcel.valid_halfedge(halfedgeIndex)) {
        ++plan.rejectedEdits;
        continue;
      }

      auto &halfedge =
          genDcel.halfedges[static_cast<std::size_t>(halfedgeIndex)];
      if (!halfedge.data.isFunction) {
        continue;
      }

      const int twin = halfedge.twin;
      const int canonical =
          twin >= 0 ? std::min(halfedgeIndex, twin) : halfedgeIndex;
      clearedFunctionEdges.insert(canonical);
      halfedge.data.isFunction = false;

      if (twin >= 0) {
        if (!genDcel.valid_halfedge(twin)) {
          ++plan.rejectedEdits;
          continue;
        }
        genDcel.halfedges[static_cast<std::size_t>(twin)].data.isFunction =
            false;
      }
    }

    plan.appliedEdits = plan.plannedEdits;
    mData.diagnostics.danglingFunctionEdgesCleared +=
        clearedFunctionEdges.size();

    if (mData.verbose) {
      directional::diagnostic_stdout() << "[Directional::NFunctionMesher::"
                   "apply_function_skeleton_edit_plan()]: "
                << "planned " << plan.plannedEdits << " skeleton edits, "
                << "cleared " << clearedFunctionEdges.size()
                << " function edges, rejected " << plan.rejectedEdits << '\n';
    }

    return plan.rejectedEdits == plan.redundantDegreeTwoNodes +
                                     plan.duplicateChains + plan.tinyCycles;
  }

  bool realign_hex_halfedges(const SimplifyScratch &scratch) {
    const int halfedgeCount = static_cast<int>(genDcel.halfedges.size());

    const int vertexCount = static_cast<int>(genDcel.vertices.size());

    const auto fail = [&](const int vertex, const char *message,
                          const int he = -1) {
      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "realign_hex_halfedges()]: vertex "
                  << vertex << ": " << message;

        if (he >= 0) {
          directional::diagnostic_stderr() << " (halfedge " << he << ")";
        }

        directional::diagnostic_stderr() << '\n';
      }

      return false;
    };

    /*
     * Per-vertex fan tracing is disabled in the cleaned production path.
     * Failure paths still call dumpFan() when mData.verbose is enabled.
     */
    const auto shouldLogVertex = [](const int) { return false; };

    const auto printHalfedge = [&](const char *prefix, const int he) {
      directional::diagnostic_stderr() << prefix << " he=" << he;

      if (!genDcel.valid_halfedge_index(he)) {
        directional::diagnostic_stderr() << " indexValid=false\n";
        return;
      }

      const auto &halfedge = genDcel.halfedges[static_cast<std::size_t>(he)];

      directional::diagnostic_stderr() << " valid=" << halfedge.valid << " vertex=" << halfedge.vertex
                << " face=" << halfedge.face << " edge=" << halfedge.edge
                << " twin=" << halfedge.twin << " next=" << halfedge.next
                << " prev=" << halfedge.prev
                << " isFunction=" << halfedge.data.isFunction
                << " origHalfedge=" << halfedge.data.origHalfedge
                << " origNFunctionIndex=" << halfedge.data.origNFunctionIndex
                << '\n';
    };

    /*
     * Dump the original fan using the same twin->next traversal employed
     * by the function. This helper never mutates topology.
     */
    const auto dumpFan = [&](const int vertex, const int fanStart,
                             const char *reason) {
      if (!mData.verbose) {
        return;
      }

      directional::diagnostic_stderr()
          << "[Directional::NFunctionMesher::"
             "realign_hex_halfedges()]: fan diagnostic"
          << " vertex=" << vertex << " reason=\"" << reason << "\""
          << " classifiedBoundary="
          << (vertex >= 0 &&
                      vertex < static_cast<int>(scratch.isBoundary.size())
                  ? scratch.isBoundary[static_cast<std::size_t>(vertex)]
                  : false)
          << " classifiedPureTriangle="
          << (vertex >= 0 &&
                      vertex < static_cast<int>(scratch.isPureTriangle.size())
                  ? scratch.isPureTriangle[static_cast<std::size_t>(vertex)]
                  : false)
          << " storedHalfedge="
          << (vertex >= 0 && vertex < vertexCount
                  ? genDcel.vertices[static_cast<std::size_t>(vertex)].halfedge
                  : -1)
          << " requestedStart=" << fanStart << '\n';

      if (!genDcel.valid_halfedge(fanStart)) {
        printHalfedge("  invalid fan start:", fanStart);
        return;
      }

      std::vector<unsigned char> dumpVisited(
          static_cast<std::size_t>(halfedgeCount),
          static_cast<unsigned char>(0));

      int current = fanStart;

      for (int steps = 0; steps < halfedgeCount; ++steps) {
        if (!genDcel.valid_halfedge_index(current)) {
          printHalfedge("  invalid current:", current);
          break;
        }

        if (dumpVisited[static_cast<std::size_t>(current)] != 0) {
          directional::diagnostic_stderr() << "  traversal revisited halfedge " << current
                    << (current == fanStart ? " (closed at start)"
                                            : " (non-start cycle)")
                    << '\n';
          break;
        }

        dumpVisited[static_cast<std::size_t>(current)] = 1;

        printHalfedge("  fan member:", current);

        const auto &halfedge =
            genDcel.halfedges[static_cast<std::size_t>(current)];

        if (!halfedge.valid) {
          directional::diagnostic_stderr() << "  traversal stopped: halfedge record is invalid\n";
          break;
        }

        if (halfedge.vertex != vertex) {
          directional::diagnostic_stderr() << "  traversal stopped: origin vertex changed from "
                    << vertex << " to " << halfedge.vertex << '\n';
          break;
        }

        if (halfedge.twin == -1) {
          directional::diagnostic_stderr() << "  traversal stopped: reached boundary halfedge\n";
          break;
        }

        if (!genDcel.valid_halfedge(halfedge.twin)) {
          directional::diagnostic_stderr() << "  traversal stopped: invalid twin " << halfedge.twin
                    << '\n';
          break;
        }

        const int nextAroundVertex =
            genDcel.halfedges[static_cast<std::size_t>(halfedge.twin)].next;

        if (!genDcel.valid_halfedge_index(nextAroundVertex)) {
          directional::diagnostic_stderr() << "  traversal stopped: invalid twin->next "
                    << nextAroundVertex << '\n';
          break;
        }

        current = nextAroundVertex;

        if (current == fanStart) {
          directional::diagnostic_stderr() << "  traversal closed at the starting halfedge\n";
          break;
        }
      }
    };

    if (scratch.isPureTriangle.size() != genDcel.vertices.size() ||
        scratch.isBoundary.size() != genDcel.vertices.size()) {
      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "realign_hex_halfedges()]: "
                  << "classification arrays do not match vertex count"
                  << " isPureTriangle=" << scratch.isPureTriangle.size()
                  << " isBoundary=" << scratch.isBoundary.size()
                  << " vertices=" << genDcel.vertices.size() << '\n';
      }

      return false;
    }

    for (int i = 0; i < vertexCount; ++i) {
      log_progress("hex halfedge realignment", i, vertexCount);

      if (!genDcel.vertices[static_cast<std::size_t>(i)].valid) {
        if (shouldLogVertex(i)) {
          directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                       "realign_hex_halfedges()]: "
                    << "skipping vertex " << i << ": vertex is invalid\n";
        }

        continue;
      }

      if (scratch.isPureTriangle[static_cast<std::size_t>(i)]) {
        if (shouldLogVertex(i)) {
          directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                       "realign_hex_halfedges()]: "
                    << "skipping vertex " << i
                    << ": classified as pure triangle\n";
        }

        continue;
      }

      const bool logThisVertex = shouldLogVertex(i);

      int heBegin = genDcel.vertices[static_cast<std::size_t>(i)].halfedge;

      if (logThisVertex) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "realign_hex_halfedges()]: "
                  << "begin vertex=" << i << " boundary="
                  << scratch.isBoundary[static_cast<std::size_t>(i)]
                  << " pureTriangle="
                  << scratch.isPureTriangle[static_cast<std::size_t>(i)]
                  << " storedHalfedge=" << heBegin << '\n';

        dumpFan(i, heBegin, "fan before boundary-start normalization");
      }

      if (!genDcel.valid_halfedge(heBegin)) {
        dumpFan(i, heBegin, "invalid incident halfedge");

        return fail(i, "invalid incident halfedge", heBegin);
      }

      /*
       * For a boundary vertex, rotate backward around the fan until the
       * preceding edge is a boundary halfedge. This establishes the first
       * halfedge of the open fan.
       */
      if (scratch.isBoundary[static_cast<std::size_t>(i)]) {
        std::vector<unsigned char> backwardVisited(
            static_cast<std::size_t>(halfedgeCount),
            static_cast<unsigned char>(0));

        bool foundBoundaryStart = false;

        for (int steps = 0; steps < halfedgeCount; ++steps) {
          if (!genDcel.valid_halfedge(heBegin)) {
            dumpFan(i, genDcel.vertices[static_cast<std::size_t>(i)].halfedge,
                    "invalid halfedge during backward fan walk");

            return fail(i, "invalid halfedge during backward fan walk",
                        heBegin);
          }

          if (backwardVisited[static_cast<std::size_t>(heBegin)] != 0) {
            dumpFan(i, genDcel.vertices[static_cast<std::size_t>(i)].halfedge,
                    "backward fan walk entered a cycle");

            return fail(i, "backward fan walk entered a cycle", heBegin);
          }

          backwardVisited[static_cast<std::size_t>(heBegin)] = 1;

          const int prev =
              genDcel.halfedges[static_cast<std::size_t>(heBegin)].prev;

          if (logThisVertex) {
            directional::diagnostic_stderr() << "  backward step=" << steps << " current=" << heBegin
                      << " prev=" << prev << '\n';
          }

          if (!genDcel.valid_halfedge_index(prev)) {
            dumpFan(i, genDcel.vertices[static_cast<std::size_t>(i)].halfedge,
                    "invalid prev during backward fan walk");

            return fail(i, "invalid prev link during backward fan walk", prev);
          }

          const int twin =
              genDcel.halfedges[static_cast<std::size_t>(prev)].twin;

          if (logThisVertex) {
            directional::diagnostic_stderr() << "    prevTwin=" << twin
                      << (twin == -1 ? " boundary-start-found" : "") << '\n';
          }

          if (twin == -1) {
            foundBoundaryStart = true;
            break;
          }

          if (!genDcel.valid_halfedge(twin)) {
            dumpFan(i, genDcel.vertices[static_cast<std::size_t>(i)].halfedge,
                    "invalid twin during backward fan walk");

            return fail(i, "invalid twin during backward fan walk", twin);
          }

          heBegin = twin;
        }

        if (!foundBoundaryStart) {
          dumpFan(i, genDcel.vertices[static_cast<std::size_t>(i)].halfedge,
                  "boundary start not found");

          return fail(i, "could not locate a boundary start within the "
                         "traversal bound");
        }

        if (logThisVertex) {
          directional::diagnostic_stderr() << "  normalized boundary fan start=" << heBegin << '\n';
        }
      }

      /*
       * Collect retained halfedges without modifying topology.
       */
      std::vector<int> hexHEOrder;
      hexHEOrder.reserve(8);

      std::vector<unsigned char> forwardVisited(
          static_cast<std::size_t>(halfedgeCount),
          static_cast<unsigned char>(0));

      int he = heBegin;
      bool fanClosed = false;
      bool reachedBoundaryEnd = false;

      for (int steps = 0; steps < halfedgeCount; ++steps) {
        if (!genDcel.valid_halfedge(he)) {
          dumpFan(i, heBegin, "invalid halfedge during forward fan walk");

          return fail(i, "invalid halfedge during forward fan walk", he);
        }

        if (forwardVisited[static_cast<std::size_t>(he)] != 0) {
          if (he == heBegin) {
            fanClosed = true;

            if (logThisVertex) {
              directional::diagnostic_stderr() << "  forward fan closed by revisit at start\n";
            }

            break;
          }

          dumpFan(i, heBegin, "forward fan walk entered a non-start cycle");

          return fail(i, "forward fan walk entered a non-start cycle", he);
        }

        forwardVisited[static_cast<std::size_t>(he)] = 1;

        const auto &halfedge = genDcel.halfedges[static_cast<std::size_t>(he)];

        if (halfedge.vertex != i) {
          dumpFan(i, heBegin, "fan walk reached different origin vertex");

          return fail(i,
                      "fan walk reached a halfedge with a different "
                      "origin vertex",
                      he);
        }

        const bool isFunction = halfedge.data.isFunction;

        const bool isBoundaryHalfedge = halfedge.twin == -1;

        const bool retain = isFunction || isBoundaryHalfedge;

        if (logThisVertex) {
          directional::diagnostic_stderr() << "  forward step=" << steps << " he=" << he
                    << " retain=" << retain << " reason=";

          if (isFunction) {
            directional::diagnostic_stderr() << "function";
          } else if (isBoundaryHalfedge) {
            directional::diagnostic_stderr() << "boundary-terminal";
          } else {
            directional::diagnostic_stderr() << "non-function-interior";
          }

          directional::diagnostic_stderr() << " twin=" << halfedge.twin << " face=" << halfedge.face
                    << " edge=" << halfedge.edge << " next=" << halfedge.next
                    << " prev=" << halfedge.prev
                    << " origHalfedge=" << halfedge.data.origHalfedge
                    << " origNFunctionIndex="
                    << halfedge.data.origNFunctionIndex << '\n';
        }

        if (retain) {
          hexHEOrder.push_back(he);
        }

        const int twin = halfedge.twin;

        if (twin == -1) {
          reachedBoundaryEnd = true;

          if (logThisVertex) {
            directional::diagnostic_stderr() << "  forward fan reached boundary terminal at he=" << he
                      << '\n';
          }

          break;
        }

        if (!genDcel.valid_halfedge(twin)) {
          dumpFan(i, heBegin, "invalid twin during forward fan walk");

          return fail(i, "invalid twin during forward fan walk", twin);
        }

        const int next = genDcel.halfedges[static_cast<std::size_t>(twin)].next;

        if (!genDcel.valid_halfedge_index(next)) {
          dumpFan(i, heBegin, "invalid twin-next during forward fan walk");

          return fail(i, "invalid next link during forward fan walk", next);
        }

        he = next;

        if (he == heBegin) {
          fanClosed = true;

          if (logThisVertex) {
            directional::diagnostic_stderr() << "  forward fan closed at starting halfedge\n";
          }

          break;
        }
      }

      if (logThisVertex) {
        directional::diagnostic_stderr() << "  fan traversal summary:"
                  << " fanClosed=" << fanClosed
                  << " reachedBoundaryEnd=" << reachedBoundaryEnd
                  << " retainedCount=" << hexHEOrder.size() << " retained=[";

        for (std::size_t retainedIndex = 0; retainedIndex < hexHEOrder.size();
             ++retainedIndex) {
          if (retainedIndex != 0) {
            directional::diagnostic_stderr() << ", ";
          }

          directional::diagnostic_stderr() << hexHEOrder[retainedIndex];
        }

        directional::diagnostic_stderr() << "]\n";
      }

      if (scratch.isBoundary[static_cast<std::size_t>(i)]) {
        if (!reachedBoundaryEnd) {
          dumpFan(i, heBegin, "boundary fan failed to reach boundary end");

          return fail(i, "boundary fan did not terminate at a boundary "
                         "halfedge");
        }
      } else if (!fanClosed) {
        dumpFan(i, heBegin, "interior fan failed to close");

        return fail(i, "interior fan did not close within the traversal bound");
      }

      if (hexHEOrder.empty()) {
        dumpFan(i, heBegin, "fan has no retained halfedges");

        return fail(i, "fan contains no retained function or boundary "
                       "halfedges");
      }

      /*
       * Never rewire a singleton interior fan. For a cyclic fan this
       * would make:
       *
       *   successor == current
       *
       * and subsequently:
       *
       *   halfedges[current].prev == halfedges[current].twin
       *
       * producing a degenerate two-halfedge cycle.
       */
      if (!scratch.isBoundary[static_cast<std::size_t>(i)] &&
          hexHEOrder.size() < 2) {
        dumpFan(i, heBegin,
                "interior fan contains fewer than two retained "
                "halfedges");

        return fail(i,
                    "interior fan contains fewer than two retained "
                    "halfedges",
                    hexHEOrder.front());
      }

      /*
       * A boundary fan forms an open chain. Its final retained halfedge
       * has no twin and therefore is not used as the left side of a
       * rewiring pair.
       */
      const int linkCount = scratch.isBoundary[static_cast<std::size_t>(i)]
                                ? static_cast<int>(hexHEOrder.size()) - 1
                                : static_cast<int>(hexHEOrder.size());

      if (linkCount < 0) {
        dumpFan(i, heBegin, "negative link count");

        return fail(i, "invalid retained halfedge count");
      }

      /*
       * Validate all references before committing any mutation.
       */
      for (int j = 0; j < linkCount; ++j) {
        const int current = hexHEOrder[static_cast<std::size_t>(j)];

        const int successor = hexHEOrder[static_cast<std::size_t>(
            (j + 1) % static_cast<int>(hexHEOrder.size()))];

        if (!genDcel.valid_halfedge(current)) {
          dumpFan(i, heBegin,
                  "invalid current retained halfedge before rewiring");

          return fail(i, "invalid retained halfedge before rewiring", current);
        }

        if (!genDcel.valid_halfedge(successor)) {
          dumpFan(i, heBegin,
                  "invalid successor retained halfedge before rewiring");

          return fail(i, "invalid retained successor before rewiring",
                      successor);
        }

        const int twin =
            genDcel.halfedges[static_cast<std::size_t>(current)].twin;

        if (!genDcel.valid_halfedge(twin)) {
          dumpFan(i, heBegin,
                  "retained nonterminal halfedge has no valid twin");

          return fail(i, "retained nonterminal halfedge has no valid twin",
                      current);
        }

        if (current == successor) {
          dumpFan(i, heBegin,
                  "rewiring pair has identical current and successor");

          return fail(i, "rewiring pair has identical current and successor",
                      current);
        }

        if (twin == successor) {
          dumpFan(i, heBegin, "rewiring would set successor prev to itself");

          return fail(i, "retained successor is identical to current twin",
                      current);
        }

        if (logThisVertex) {
          directional::diagnostic_stderr() << "  validated rewire pair j=" << j
                    << " current=" << current << " currentTwin=" << twin
                    << " successor=" << successor << '\n';
        }
      }

      int boundaryPrev = -1;

      if (scratch.isBoundary[static_cast<std::size_t>(i)]) {
        boundaryPrev =
            genDcel.halfedges[static_cast<std::size_t>(heBegin)].prev;

        if (!genDcel.valid_halfedge(boundaryPrev)) {
          dumpFan(i, heBegin, "invalid boundary predecessor before rewiring");

          return fail(i, "invalid boundary predecessor before rewiring",
                      boundaryPrev);
        }

        if (logThisVertex) {
          directional::diagnostic_stderr() << "  boundary predecessor=" << boundaryPrev << '\n';
        }
      }

      /*
       * Commit rewiring only after full validation.
       */
      for (int j = 0; j < linkCount; ++j) {
        const int current = hexHEOrder[static_cast<std::size_t>(j)];

        const int successor = hexHEOrder[static_cast<std::size_t>(
            (j + 1) % static_cast<int>(hexHEOrder.size()))];

        const int twin =
            genDcel.halfedges[static_cast<std::size_t>(current)].twin;

        if (logThisVertex) {
          directional::diagnostic_stderr() << "  committing rewire:"
                    << " halfedges[" << successor << "].prev=" << twin
                    << " halfedges[" << twin << "].next=" << successor << '\n';
        }

        genDcel.halfedges[static_cast<std::size_t>(successor)].prev = twin;

        genDcel.halfedges[static_cast<std::size_t>(twin)].next = successor;

        const int origin =
            genDcel.halfedges[static_cast<std::size_t>(current)].vertex;

        if (origin < 0 || origin >= vertexCount) {
          /*
           * This should have been impossible after fan validation, but
           * retain the guard. Note that topology has been partially
           * committed at this point; this condition indicates severe
           * pre-existing corruption.
           */
          return fail(i, "retained halfedge has invalid origin vertex",
                      current);
        }

        genDcel.vertices[static_cast<std::size_t>(origin)].halfedge = current;
      }

      if (scratch.isBoundary[static_cast<std::size_t>(i)]) {
        const int first = hexHEOrder.front();

        if (logThisVertex) {
          directional::diagnostic_stderr() << "  committing boundary closure:"
                    << " halfedges[" << first << "].prev=" << boundaryPrev
                    << " halfedges[" << boundaryPrev << "].next=" << first
                    << '\n';
        }

        genDcel.halfedges[static_cast<std::size_t>(first)].prev = boundaryPrev;

        genDcel.halfedges[static_cast<std::size_t>(boundaryPrev)].next = first;

        const int origin =
            genDcel.halfedges[static_cast<std::size_t>(first)].vertex;

        if (origin < 0 || origin >= vertexCount) {
          return fail(i, "first retained boundary halfedge has invalid origin",
                      first);
        }

        genDcel.vertices[static_cast<std::size_t>(origin)].halfedge = first;
      }

      /*
       * Verify the exact links changed for this fan.
       */
      for (int j = 0; j < linkCount; ++j) {
        const int current = hexHEOrder[static_cast<std::size_t>(j)];

        const int successor = hexHEOrder[static_cast<std::size_t>(
            (j + 1) % static_cast<int>(hexHEOrder.size()))];

        const int twin =
            genDcel.halfedges[static_cast<std::size_t>(current)].twin;

        if (genDcel.halfedges[static_cast<std::size_t>(successor)].prev !=
            twin) {
          dumpFan(i, hexHEOrder.front(),
                  "post-commit successor-prev verification failed");

          return fail(i,
                      "post-commit successor prev does not equal current twin",
                      successor);
        }

        if (genDcel.halfedges[static_cast<std::size_t>(twin)].next !=
            successor) {
          dumpFan(i, hexHEOrder.front(),
                  "post-commit twin-next verification failed");

          return fail(i,
                      "post-commit current twin next does not equal successor",
                      twin);
        }

        if (genDcel.halfedges[static_cast<std::size_t>(successor)].prev ==
            successor) {
          return fail(i, "post-commit successor prev points to itself",
                      successor);
        }

        if (genDcel.halfedges[static_cast<std::size_t>(successor)].prev ==
            genDcel.halfedges[static_cast<std::size_t>(successor)].twin) {
          /*
           * This may be legitimate only in a degenerate two-edge cycle,
           * which this phase must never create.
           */
          dumpFan(i, hexHEOrder.front(),
                  "post-commit successor prev equals successor twin");

          return fail(i, "post-commit halfedge prev and twin are identical",
                      successor);
        }
      }

      if (logThisVertex) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "realign_hex_halfedges()]: "
                  << "completed vertex " << i << " successfully\n";
      }
    }

    return true;
  }

  void invalidate_triangle_regions(const SimplifyScratch &scratch) {
    for (int i = 0; i < static_cast<int>(genDcel.vertices.size()); i++)
      if (scratch.isPureTriangle[i])
        genDcel.vertices[i].valid = false;

    for (int i = 0; i < static_cast<int>(genDcel.halfedges.size()); i++)
      if ((!genDcel.halfedges[i].data.isFunction) &&
          (genDcel.halfedges[i].twin != -1))
        genDcel.halfedges[i].valid =
            genDcel.edges[genDcel.halfedges[i].edge].valid = false;
  }

  bool collect_face_cycle(const int startHalfedge, std::vector<int> &cycle,
                          const char *context,
                          const int expectedFace = -1) const {
    cycle.clear();

    const int halfedgeCount = static_cast<int>(genDcel.halfedges.size());

    const auto fail = [&](const char *message, const int index = -1) -> bool {
      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::" << context
                  << "]: " << message;

        if (index >= 0) {
          directional::diagnostic_stderr() << " (index " << index << ")";
        }

        directional::diagnostic_stderr() << '\n';
      }

      cycle.clear();
      return false;
    };

    if (halfedgeCount == 0) {
      return fail("DCEL contains no halfedges");
    }

    if (!genDcel.valid_halfedge(startHalfedge)) {
      return fail("invalid starting halfedge", startHalfedge);
    }

    if (expectedFace >= 0 && !genDcel.valid_face_index(expectedFace)) {
      return fail("expected face is out of range", expectedFace);
    }

    std::vector<unsigned char> visited(static_cast<std::size_t>(halfedgeCount),
                                       static_cast<unsigned char>(0));

    int current = startHalfedge;

    for (int step = 0; step < halfedgeCount; ++step) {

      if (!genDcel.valid_halfedge_index(current)) {
        return fail("face walk reached an out-of-range "
                    "halfedge",
                    current);
      }

      if (!genDcel.halfedges[current].valid) {
        return fail("face walk reached an invalid halfedge", current);
      }

      if (visited[current]) {
        if (current == startHalfedge) {
          return !cycle.empty();
        }

        return fail("face walk entered a cycle that does not "
                    "return to its starting halfedge",
                    current);
      }

      visited[current] = 1;

      if (expectedFace >= 0 &&
          genDcel.halfedges[current].face != expectedFace) {
        return fail("halfedge in cycle references a different "
                    "face",
                    current);
      }

      cycle.push_back(current);

      const int next = genDcel.halfedges[current].next;

      if (!genDcel.valid_halfedge_index(next)) {
        return fail("face walk encountered an out-of-range "
                    "next link",
                    next);
      }

      if (!genDcel.halfedges[next].valid) {
        return fail("face walk next link points to an invalid "
                    "halfedge",
                    next);
      }

      current = next;

      if (current == startHalfedge) {
        return true;
      }
    }

    return fail("face walk exceeded the halfedge traversal bound",
                startHalfedge);
  }

  bool realign_faces() {
    const int halfedgeCount = static_cast<int>(genDcel.halfedges.size());

    const int faceCount = static_cast<int>(genDcel.faces.size());

    const auto fail = [&](const char *message, const int index = -1) -> bool {
      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "realign_faces()]: "
                  << message;

        if (index >= 0) {
          directional::diagnostic_stderr() << " (index " << index << ")";
        }

        directional::diagnostic_stderr() << '\n';
      }

      return false;
    };

    std::vector<unsigned char> globallyVisited(
        static_cast<std::size_t>(halfedgeCount), static_cast<unsigned char>(0));

    std::vector<unsigned char> usedFace(static_cast<std::size_t>(faceCount),
                                        static_cast<unsigned char>(0));

    std::vector<int> cycle;

    for (int seed = 0; seed < halfedgeCount; ++seed) {

      log_progress("face realignment", seed, halfedgeCount);

      if (!genDcel.halfedges[seed].valid || globallyVisited[seed]) {
        continue;
      }

      const int currentFace = genDcel.halfedges[seed].face;

      if (!genDcel.valid_face_index(currentFace)) {
        return fail("valid halfedge references an "
                    "out-of-range face",
                    seed);
      }

      /*
       * Collect the complete cycle before mutating any
       * face assignments.
       *
       * expectedFace is deliberately -1 here because this
       * function is itself repairing face ownership.
       */
      if (!collect_face_cycle(seed, cycle, "realign_faces", -1)) {
        return false;
      }

      if (cycle.empty()) {
        return fail("collected an empty face cycle", seed);
      }

      /*
       * A cycle must not overlap one already assigned from
       * another seed.
       */
      for (const int he : cycle) {
        if (globallyVisited[he]) {
          return fail("face cycle overlaps a previously "
                      "processed cycle",
                      he);
        }
      }

      /*
       * Commit only after the whole cycle was validated.
       */
      genDcel.faces[currentFace].valid = true;
      genDcel.faces[currentFace].halfedge = seed;
      usedFace[currentFace] = 1;

      for (const int he : cycle) {
        genDcel.halfedges[he].face = currentFace;

        globallyVisited[he] = 1;
      }
    }

    /*
     * Any face that no longer owns a surviving cycle is
     * invalidated.
     */
    for (int face = 0; face < faceCount; ++face) {

      if (!usedFace[face]) {
        genDcel.faces[face].valid = false;
        genDcel.faces[face].halfedge = -1;
      }
    }

    return true;
  }

  bool prune_low_quality_faces_and_count_valence(SimplifyScratch &scratch) {
    const int vertexCount = static_cast<int>(genDcel.vertices.size());

    const int halfedgeCount = static_cast<int>(genDcel.halfedges.size());

    const int edgeCount = static_cast<int>(genDcel.edges.size());

    const int faceCount = static_cast<int>(genDcel.faces.size());

    /*
     * Preserve the complete DCEL so that any failure during mutation can
     * restore the exact topology that existed before this function.
     */
    const FunctionDCEL backupDcel = genDcel;

    const auto rollback = [&]() { genDcel = backupDcel; };

    const auto fail = [&](const std::string &message,
                          const int index = -1) -> bool {
      rollback();

      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "prune_low_quality_faces_and_count_valence()]: "
                  << message;

        if (index >= 0) {
          directional::diagnostic_stderr() << " (index " << index << ")";
        }

        directional::diagnostic_stderr() << std::endl;
      }

      return false;
    };

    const auto validVertexIndex = [&](const int index) -> bool {
      return index >= 0 && index < vertexCount;
    };

    const auto validHalfedgeIndex = [&](const int index) -> bool {
      return index >= 0 && index < halfedgeCount;
    };

    const auto validEdgeIndex = [&](const int index) -> bool {
      return index >= 0 && index < edgeCount;
    };

    const auto validFaceIndex = [&](const int index) -> bool {
      return index >= 0 && index < faceCount;
    };

    const auto validVertex = [&](const int index) -> bool {
      return validVertexIndex(index) && genDcel.vertices[index].valid;
    };

    const auto validHalfedge = [&](const int index) -> bool {
      return validHalfedgeIndex(index) && genDcel.halfedges[index].valid;
    };

    const auto validEdge = [&](const int index) -> bool {
      return validEdgeIndex(index) && genDcel.edges[index].valid;
    };

    const auto validFace = [&](const int index) -> bool {
      return validFaceIndex(index) && genDcel.faces[index].valid;
    };

    /*
     * Safely collect one complete face cycle.
     *
     * This function performs no topology mutation.
     */
    const auto collectFaceCycle = [&](const int faceIndex,
                                      std::vector<int> &cycle) -> bool {
      cycle.clear();

      if (!validFace(faceIndex)) {
        return false;
      }

      const int start = genDcel.faces[faceIndex].halfedge;

      if (!validHalfedge(start)) {
        return false;
      }

      std::vector<unsigned char> visited(
          static_cast<std::size_t>(halfedgeCount),
          static_cast<unsigned char>(0));

      int current = start;

      for (int step = 0; step < halfedgeCount; ++step) {
        if (!validHalfedge(current)) {
          return false;
        }

        if (visited[current]) {
          /*
           * Returning to the original halfedge is valid. Repeating any
           * other halfedge indicates a malformed subcycle.
           */
          return current == start && !cycle.empty();
        }

        const auto &halfedge = genDcel.halfedges[current];

        if (halfedge.face != faceIndex) {
          return false;
        }

        visited[current] = static_cast<unsigned char>(1);

        cycle.push_back(current);

        const int next = halfedge.next;

        if (!validHalfedge(next)) {
          return false;
        }

        if (genDcel.halfedges[next].prev != current) {
          return false;
        }

        current = next;

        if (current == start) {
          return true;
        }
      }

      return false;
    };

    /*
     * Compute valence from the current topology.
     *
     * On a boundary halfedge, count the target vertex in addition to the
     * origin vertex. This preserves the behavior of the original code.
     */
    const auto computeCurrentValences =
        [&](std::vector<int> &valences) -> bool {
      valences.assign(static_cast<std::size_t>(vertexCount), 0);

      for (int he = 0; he < halfedgeCount; ++he) {
        if (!genDcel.halfedges[he].valid) {
          continue;
        }

        const auto &halfedge = genDcel.halfedges[he];

        const int origin = halfedge.vertex;

        if (!validVertex(origin)) {
          return false;
        }

        ++valences[origin];

        if (halfedge.twin < 0) {
          const int next = halfedge.next;

          if (!validHalfedge(next)) {
            return false;
          }

          const int target = genDcel.halfedges[next].vertex;

          if (!validVertex(target)) {
            return false;
          }

          ++valences[target];
        }
      }

      return true;
    };

    /*
     * ------------------------------------------------------------------
     * Phase 1: calculate pre-pruning valences.
     * ------------------------------------------------------------------
     */
    std::vector<int> prePruneValences;

    if (!computeCurrentValences(prePruneValences)) {
      return fail("failed to compute valid pre-pruning vertex valences");
    }

    /*
     * ------------------------------------------------------------------
     * Phase 2: collect every valid face cycle and decide which faces
     * should be removed.
     *
     * No topology is changed during this phase.
     * ------------------------------------------------------------------
     */
    std::vector<int> facesToRemove;
    std::vector<std::vector<int>> removalCycles;

    facesToRemove.reserve(static_cast<std::size_t>(faceCount));

    removalCycles.reserve(static_cast<std::size_t>(faceCount));

    std::vector<unsigned char> halfedgeScheduledForRemoval(
        static_cast<std::size_t>(halfedgeCount), static_cast<unsigned char>(0));

    std::vector<int> cycle;

    for (int face = 0; face < faceCount; ++face) {
      log_progress("low-quality face scan", face, faceCount);

      if (!genDcel.faces[face].valid) {
        continue;
      }

      if (!collectFaceCycle(face, cycle)) {
        return fail("failed to collect a valid closed face cycle", face);
      }

      if (cycle.size() < 3) {
        return fail("valid face contains fewer than three halfedges", face);
      }

      int highValenceCornerCount = 0;

      for (const int he : cycle) {
        const int vertex = genDcel.halfedges[he].vertex;

        if (!validVertex(vertex)) {
          return fail("face cycle references an invalid vertex", he);
        }

        if (prePruneValences[vertex] > 2) {
          ++highValenceCornerCount;
        }
      }

      /*
       * Preserve faces containing at least three high-valence corners.
       */
      if (highValenceCornerCount >= 3) {
        continue;
      }

      /*
       * A valid halfedge must not occur in more than one face cycle.
       */
      for (const int he : cycle) {
        if (halfedgeScheduledForRemoval[he]) {
          return fail("halfedge occurs in more than one "
                      "face-removal cycle",
                      he);
        }

        halfedgeScheduledForRemoval[he] = static_cast<unsigned char>(1);
      }

      facesToRemove.push_back(face);
      removalCycles.push_back(cycle);
    }

    /*
     * ------------------------------------------------------------------
     * Phase 3: validate all scheduled removals before changing topology.
     * ------------------------------------------------------------------
     */
    for (std::size_t removalIndex = 0; removalIndex < removalCycles.size();
         ++removalIndex) {
      const int face = facesToRemove[removalIndex];

      if (!validFace(face)) {
        return fail("scheduled removal face became invalid before mutation",
                    face);
      }

      for (const int he : removalCycles[removalIndex]) {
        if (!validHalfedge(he)) {
          return fail("scheduled removal contains an invalid halfedge", he);
        }

        const auto &halfedge = genDcel.halfedges[he];

        if (halfedge.face != face) {
          return fail("scheduled halfedge references the wrong face", he);
        }

        if (!validHalfedge(halfedge.prev)) {
          return fail("scheduled halfedge has an invalid prev link", he);
        }

        if (!validHalfedge(halfedge.next)) {
          return fail("scheduled halfedge has an invalid next link", he);
        }

        if (genDcel.halfedges[halfedge.prev].next != he) {
          return fail("scheduled halfedge prev.next relation "
                      "is inconsistent",
                      he);
        }

        if (genDcel.halfedges[halfedge.next].prev != he) {
          return fail("scheduled halfedge next.prev relation "
                      "is inconsistent",
                      he);
        }

        if (!validEdge(halfedge.edge)) {
          return fail("scheduled halfedge references an invalid edge", he);
        }

        if (!validVertex(halfedge.vertex)) {
          return fail("scheduled halfedge references an invalid vertex", he);
        }

        const int twin = halfedge.twin;

        if (twin < -1) {
          return fail("scheduled halfedge has an invalid negative twin", he);
        }

        if (twin >= 0) {
          if (!validHalfedge(twin)) {
            return fail("scheduled halfedge references an invalid twin", he);
          }

          if (genDcel.halfedges[twin].twin != he) {
            return fail("scheduled halfedge twin relation is not mutual", he);
          }

          if (genDcel.halfedges[twin].edge != halfedge.edge) {
            return fail("twin halfedges reference different edges", he);
          }
        }
      }
    }

    /*
     * Optional pre-mutation edge ownership validation.
     *
     * Every manifold edge may have at most two valid halfedge users.
     */
    {
      std::vector<int> validUsersPerEdge(static_cast<std::size_t>(edgeCount),
                                         0);

      for (int he = 0; he < halfedgeCount; ++he) {
        if (!genDcel.halfedges[he].valid) {
          continue;
        }

        const int edge = genDcel.halfedges[he].edge;

        if (!validEdgeIndex(edge)) {
          return fail("valid halfedge references an out-of-range edge", he);
        }

        ++validUsersPerEdge[edge];

        if (validUsersPerEdge[edge] > 2) {
          return fail("edge is referenced by more than two "
                      "valid halfedges before pruning",
                      edge);
        }
      }
    }

    /*
     * ------------------------------------------------------------------
     * Phase 4: invalidate all scheduled faces and halfedges.
     *
     * Edge records are intentionally not invalidated here. Their final
     * status is rebuilt globally from the complete surviving halfedge set
     * in Phase 5.
     * ------------------------------------------------------------------
     */
    for (std::size_t removalIndex = 0; removalIndex < removalCycles.size();
         ++removalIndex) {
      const int face = facesToRemove[removalIndex];

      if (!validFace(face)) {
        return fail("scheduled removal face became invalid during commit",
                    face);
      }

      for (const int he : removalCycles[removalIndex]) {
        if (!validHalfedge(he)) {
          return fail("scheduled removal halfedge became invalid "
                      "during commit",
                      he);
        }

        const int twin = genDcel.halfedges[he].twin;

        /*
         * If the opposite side survives, convert it to a boundary
         * halfedge. Its edge representative is rebuilt later.
         */
        if (twin >= 0 && !halfedgeScheduledForRemoval[twin]) {
          if (!validHalfedge(twin)) {
            return fail("removed halfedge has an invalid surviving twin", he);
          }

          if (genDcel.halfedges[twin].twin != he) {
            return fail("removed halfedge has a non-mutual "
                        "surviving twin",
                        he);
          }

          genDcel.halfedges[twin].twin = -1;
        }

        genDcel.halfedges[he].twin = -1;
        genDcel.halfedges[he].valid = false;
      }

      genDcel.faces[face].valid = false;
      genDcel.faces[face].halfedge = -1;
    }

    /*
     * ------------------------------------------------------------------
     * Phase 5: rebuild every edge from the halfedges that actually
     * survived the complete removal set.
     *
     * A manifold edge has at most two valid halfedge users, so fixed
     * storage avoids one vector allocation per edge.
     * ------------------------------------------------------------------
     */
    /** @brief Tracks surviving edges after local simplification. */
    struct EdgeSurvivors {
      int first = -1;
      int second = -1;
      std::uint8_t count = 0;
    };

    std::vector<EdgeSurvivors> survivingHalfedgesByEdge(
        static_cast<std::size_t>(edgeCount));

    for (int he = 0; he < halfedgeCount; ++he) {
      if (!genDcel.halfedges[he].valid) {
        continue;
      }

      const int edge = genDcel.halfedges[he].edge;

      if (!validEdgeIndex(edge)) {
        return fail("surviving halfedge references an out-of-range edge", he);
      }

      EdgeSurvivors &entry =
          survivingHalfedgesByEdge[static_cast<std::size_t>(edge)];

      if (entry.count == 0) {
        entry.first = he;
        entry.count = 1;
      } else if (entry.count == 1) {
        entry.second = he;
        entry.count = 2;
      } else {
        return fail("edge has more than two surviving halfedges", edge);
      }
    }

    /*
     * Clear all edge records first. Surviving edges are explicitly
     * reactivated below.
     */
    for (int edge = 0; edge < edgeCount; ++edge) {
      genDcel.edges[edge].valid = false;
      genDcel.edges[edge].halfedge = -1;
    }

    for (int edge = 0; edge < edgeCount; ++edge) {
      const EdgeSurvivors &entry =
          survivingHalfedgesByEdge[static_cast<std::size_t>(edge)];

      if (entry.count == 0) {
        continue;
      }

      if (entry.count == 1) {
        const int he = entry.first;

        if (!validHalfedge(he)) {
          return fail("edge rebuild found an invalid sole survivor", edge);
        }

        if (genDcel.halfedges[he].edge != edge) {
          return fail("sole surviving halfedge references a different edge",
                      edge);
        }

        genDcel.edges[edge].valid = true;
        genDcel.edges[edge].halfedge = he;

        /*
         * One surviving side means this is now a boundary edge.
         */
        genDcel.halfedges[he].twin = -1;
        continue;
      }

      if (entry.count == 2) {
        const int first = entry.first;
        const int second = entry.second;

        if (!validHalfedge(first) || !validHalfedge(second)) {
          return fail("edge rebuild found an invalid two-sided survivor", edge);
        }

        if (first == second) {
          return fail("edge rebuild recorded the same halfedge twice", edge);
        }

        if (genDcel.halfedges[first].edge != edge ||
            genDcel.halfedges[second].edge != edge) {
          return fail("surviving halfedge edge ownership is inconsistent",
                      edge);
        }

        if (genDcel.halfedges[first].twin != second ||
            genDcel.halfedges[second].twin != first) {
          return fail("two surviving halfedges sharing an edge "
                      "are not mutual twins",
                      edge);
        }

        genDcel.edges[edge].valid = true;
        genDcel.edges[edge].halfedge = first;
        continue;
      }

      /*
       * The population loop above rejects count > 2, so reaching this
       * branch means the fixed-storage invariant was corrupted.
       */
      return fail("edge survivor count is outside the supported range", edge);
    }

    /*
     * ------------------------------------------------------------------
     * Phase 6: rebuild vertex, edge, and face representative pointers
     * from valid surviving halfedges.
     * ------------------------------------------------------------------
     */
    for (auto &vertex : genDcel.vertices) {
      vertex.halfedge = -1;
    }

    for (auto &edge : genDcel.edges) {
      edge.halfedge = -1;
    }

    for (auto &face : genDcel.faces) {
      face.halfedge = -1;
    }

    for (int he = 0; he < halfedgeCount; ++he) {
      if (!genDcel.halfedges[he].valid) {
        continue;
      }

      const auto &halfedge = genDcel.halfedges[he];

      const int vertex = halfedge.vertex;
      const int edge = halfedge.edge;
      const int face = halfedge.face;

      if (!validVertexIndex(vertex) || !genDcel.vertices[vertex].valid) {
        return fail("surviving halfedge references an invalid vertex", he);
      }

      if (!validEdgeIndex(edge) || !genDcel.edges[edge].valid) {
        return fail("surviving halfedge references an invalid edge", he);
      }

      if (!validFaceIndex(face) || !genDcel.faces[face].valid) {
        return fail("surviving halfedge references an invalid face", he);
      }

      if (genDcel.vertices[vertex].halfedge < 0) {
        genDcel.vertices[vertex].halfedge = he;
      }

      if (genDcel.edges[edge].halfedge < 0) {
        genDcel.edges[edge].halfedge = he;
      }

      if (genDcel.faces[face].halfedge < 0) {
        genDcel.faces[face].halfedge = he;
      }
    }

    /*
     * Vertices with no surviving incident halfedge are isolated and
     * should no longer remain active.
     */
    for (int vertex = 0; vertex < vertexCount; ++vertex) {
      if (!genDcel.vertices[vertex].valid) {
        continue;
      }

      if (genDcel.vertices[vertex].halfedge < 0) {
        genDcel.vertices[vertex].valid = false;
      }
    }

    /*
     * Every surviving edge and face must have a representative
     * halfedge.
     */
    for (int edge = 0; edge < edgeCount; ++edge) {
      if (genDcel.edges[edge].valid && genDcel.edges[edge].halfedge < 0) {
        return fail("surviving edge has no representative halfedge", edge);
      }
    }

    for (int face = 0; face < faceCount; ++face) {
      if (genDcel.faces[face].valid && genDcel.faces[face].halfedge < 0) {
        return fail("surviving face has no representative halfedge", face);
      }
    }

    /*
     * ------------------------------------------------------------------
     * Phase 7: validate rebuilt edge ownership.
     * ------------------------------------------------------------------
     */
    for (int edge = 0; edge < edgeCount; ++edge) {
      if (!genDcel.edges[edge].valid) {
        continue;
      }

      const EdgeSurvivors &entry =
          survivingHalfedgesByEdge[static_cast<std::size_t>(edge)];

      if (entry.count == 0 || entry.count > 2) {
        return fail("valid rebuilt edge has an invalid survivor count", edge);
      }

      const int representative = genDcel.edges[edge].halfedge;

      if (!validHalfedge(representative)) {
        return fail("valid rebuilt edge has an invalid representative", edge);
      }

      if (genDcel.halfedges[representative].edge != edge) {
        return fail("rebuilt edge representative points to a different edge",
                    edge);
      }

      if (entry.count == 1) {
        if (representative != entry.first) {
          return fail(
              "single-sided edge representative does not match survivor", edge);
        }

        if (genDcel.halfedges[entry.first].twin != -1) {
          return fail("single-sided rebuilt edge is not marked as a boundary",
                      edge);
        }

        continue;
      }

      const int first = entry.first;
      const int second = entry.second;

      if (!validHalfedge(first) || !validHalfedge(second)) {
        return fail("two-sided rebuilt edge contains an invalid survivor",
                    edge);
      }

      if (representative != first && representative != second) {
        return fail("two-sided edge representative is not one of its survivors",
                    edge);
      }

      if (genDcel.halfedges[first].edge != edge ||
          genDcel.halfedges[second].edge != edge) {
        return fail("two-sided rebuilt edge has inconsistent ownership", edge);
      }

      if (genDcel.halfedges[first].twin != second ||
          genDcel.halfedges[second].twin != first) {
        return fail("two-sided rebuilt edge does not contain mutual twins",
                    edge);
      }
    }

    /*
     * ------------------------------------------------------------------
     * Phase 8: recompute valences from the post-pruning topology.
     *
     * This prevents stale pre-pruning values from being passed into the
     * low-valence unification stage.
     * ------------------------------------------------------------------
     */
    if (!computeCurrentValences(scratch.valences)) {
      return fail("failed to compute post-pruning vertex valences");
    }

    /*
     * Final topology validation. Any failure restores the complete
     * pre-function DCEL.
     */
    if (!genDcel.check_consistency(mData.verbose, true, true, true)) {
      return fail("post-pruning DCEL consistency check failed");
    }

    if (mData.verbose) {
      directional::diagnostic_stdout() << "[Directional::NFunctionMesher::"
                   "prune_low_quality_faces_and_count_valence()]: "
                << "removed " << facesToRemove.size() << " low-quality faces"
                << std::endl;
    }
    mData.diagnostics.lowQualityFacesPruned += facesToRemove.size();

    return true;
  }

  bool refresh_low_valence_cache(SimplifyScratch &scratch) {
    const int vertexCount = static_cast<int>(genDcel.vertices.size());
    const int halfedgeCount = static_cast<int>(genDcel.halfedges.size());

    const auto fail = [&](const char *message, const int index = -1) {
      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "refresh_low_valence_cache()]: "
                  << message;

        if (index >= 0)
          directional::diagnostic_stderr() << " (index " << index << ")";

        directional::diagnostic_stderr() << '\n';
      }

      return false;
    };

    /*
     * Every topology mutation may invalidate or replace representative
     * halfedges. Rebuild those pointers before deriving cached state.
     */
    if (!genDcel.rebuild_representative_halfedges(mData.verbose, true)) {
      return false;
    }

    scratch.valences.assign(static_cast<std::size_t>(vertexCount), 0);
    scratch.isBoundary.assign(static_cast<std::size_t>(vertexCount), false);
    scratch.isEar.assign(static_cast<std::size_t>(vertexCount), false);

    /*
     * Recompute valence using the same convention already used by
     * prune_low_quality_faces_and_count_valence():
     *
     * - each valid halfedge contributes to its origin;
     * - a boundary halfedge also contributes to its target.
     */
    for (int he = 0; he < halfedgeCount; ++he) {
      if (!genDcel.halfedges[he].valid)
        continue;

      const auto &halfedge = genDcel.halfedges[he];
      const int origin = halfedge.vertex;

      if (!genDcel.valid_vertex(origin)) {
        return fail("valid halfedge references invalid origin vertex", he);
      }

      ++scratch.valences[origin];

      if (halfedge.twin == -1) {
        scratch.isBoundary[origin] = true;

        const int next = halfedge.next;

        if (!genDcel.valid_halfedge(next)) {
          return fail("boundary halfedge has invalid next", he);
        }

        const int target = genDcel.halfedges[next].vertex;

        if (!genDcel.valid_vertex(target)) {
          return fail("boundary halfedge references invalid target vertex", he);
        }

        ++scratch.valences[target];
        scratch.isBoundary[target] = true;

      } else if (halfedge.twin < -1) {
        return fail("halfedge has invalid negative twin sentinel", he);

      } else if (!genDcel.valid_halfedge(halfedge.twin)) {
        return fail("halfedge references invalid twin", he);
      }
    }

    /*
     * Recompute ears from all outgoing halfedges. This avoids making ear
     * classification depend on the arbitrary representative halfedge selected
     * by rebuild_representative_halfedges().
     */
    for (int he = 0; he < halfedgeCount; ++he) {
      if (!genDcel.halfedges[he].valid)
        continue;

      const auto &halfedge = genDcel.halfedges[he];
      const int vertex = halfedge.vertex;

      if (!genDcel.valid_vertex(vertex)) {
        return fail("valid halfedge references invalid vertex during ear scan",
                    he);
      }

      if (halfedge.twin != -1)
        continue;

      const int prev = halfedge.prev;

      if (!genDcel.valid_halfedge(prev)) {
        return fail("boundary halfedge has invalid prev during ear scan", he);
      }

      const int prevTwin = genDcel.halfedges[prev].twin;

      if (prevTwin == -1) {
        scratch.isEar[vertex] = true;
        scratch.isBoundary[vertex] = true;

      } else if (prevTwin < -1) {
        return fail("previous halfedge has invalid twin sentinel", prev);

      } else if (!genDcel.valid_halfedge(prevTwin)) {
        return fail("previous halfedge references invalid twin", prev);
      }
    }

    return true;
  }

  bool recompute_current_valences(SimplifyScratch &scratch) {
    const int vertexCount = static_cast<int>(genDcel.vertices.size());
    const int halfedgeCount = static_cast<int>(genDcel.halfedges.size());

    scratch.valences.assign(static_cast<std::size_t>(vertexCount), 0);

    for (int he = 0; he < halfedgeCount; ++he) {
      if (!genDcel.halfedges[he].valid)
        continue;

      const auto &halfedge = genDcel.halfedges[he];
      const int origin = halfedge.vertex;

      if (!genDcel.valid_vertex(origin))
        return false;

      ++scratch.valences[origin];

      if (halfedge.twin == -1) {
        const int next = halfedge.next;

        if (!genDcel.valid_halfedge(next))
          return false;

        const int target = genDcel.halfedges[next].vertex;

        if (!genDcel.valid_vertex(target))
          return false;

        ++scratch.valences[target];

      } else if (halfedge.twin < -1 || !genDcel.valid_halfedge(halfedge.twin)) {
        return false;
      }
    }

    return true;
  }



  int count_valid_boundary_halfedges() const {
    int boundaryHalfedges = 0;

    for (const auto &halfedge : genDcel.halfedges) {
      if (halfedge.valid && halfedge.twin == -1) {
        ++boundaryHalfedges;
      }
    }

    return boundaryHalfedges;
  }

  bool collect_valid_face_vertices(const int face,
                                   std::vector<int> &vertices) const {
    vertices.clear();
    if (!genDcel.valid_face(face)) {
      return false;
    }
    const int start = genDcel.faces[static_cast<std::size_t>(face)].halfedge;
    if (!genDcel.valid_halfedge(start)) {
      return false;
    }

    int current = start;
    const int halfedgeLimit = static_cast<int>(genDcel.halfedges.size()) + 1;
    for (int guard = 0; guard < halfedgeLimit; ++guard) {
      if (!genDcel.valid_halfedge(current)) {
        return false;
      }
      const auto &halfedge =
          genDcel.halfedges[static_cast<std::size_t>(current)];
      if (halfedge.face != face || !genDcel.valid_vertex(halfedge.vertex)) {
        return false;
      }
      vertices.push_back(halfedge.vertex);
      current = halfedge.next;
      if (current == start) {
        return vertices.size() >= 3;
      }
    }
    return false;
  }

  int count_valid_non_quad_faces() const {
    int nonQuadFaces = 0;
    std::vector<int> vertices;
    for (int face = 0; face < static_cast<int>(genDcel.faces.size()); ++face) {
      if (!genDcel.valid_face(face)) {
        continue;
      }
      if (!collect_valid_face_vertices(face, vertices) ||
          vertices.size() != 4U) {
        ++nonQuadFaces;
      }
    }
    return nonQuadFaces;
  }

  void try_local_patch_quadrangulation_fallback(const char *context) {
    using Clock = std::chrono::high_resolution_clock;

    const int nonQuadBefore = count_valid_non_quad_faces();
    mData.diagnostics.patchFallbackNonQuadFacesBefore =
        static_cast<std::size_t>(std::max(nonQuadBefore, 0));
    if (nonQuadBefore <= 0) {
      mData.diagnostics.patchFallbackNonQuadFacesAfter = 0;
      return;
    }

    mData.diagnostics.patchFallbackRegionsDetected +=
        static_cast<std::size_t>(nonQuadBefore);

    if (!mData.useLocalPatchQuadrangulationFallback) {
      mData.diagnostics.patchFallbackNonQuadFacesAfter =
          static_cast<std::size_t>(nonQuadBefore);
      return;
    }

    std::vector<int> boundary;
    for (int face = 0; face < static_cast<int>(genDcel.faces.size()); ++face) {
      if (!genDcel.valid_face(face) ||
          !collect_valid_face_vertices(face, boundary) ||
          boundary.size() == 4U) {
        continue;
      }

      ++mData.diagnostics.patchFallbackPatchesAttempted;

      detail::PatchRegion region;
      const auto extractionStart = Clock::now();
      region.boundaryVertices = boundary;
      region.sideEdgeCounts.assign(boundary.size(), 1);
      region.diskTopology = true;
      for (std::size_t index = 0; index < boundary.size(); ++index) {
        region.protectedBoundaryEdges.insert(detail::canonical_patch_edge(
            boundary[index], boundary[(index + 1) % boundary.size()]));
      }
      mData.diagnostics.patchFallbackExtractionSeconds +=
          static_cast<double>(
              std::chrono::duration_cast<std::chrono::microseconds>(
                  Clock::now() - extractionStart)
                  .count()) /
          1.0e6;

      const auto classificationStart = Clock::now();
      const detail::PatchClassification classification =
          detail::PatchClassifier::classify(region);
      mData.diagnostics.patchFallbackClassificationSeconds +=
          static_cast<double>(
              std::chrono::duration_cast<std::chrono::microseconds>(
                  Clock::now() - classificationStart)
                  .count()) /
          1.0e6;
      if (!classification.accepted) {
        ++mData.diagnostics.patchFallbackPatchesRejected;
        continue;
      }

      const auto quadrangulationStart = Clock::now();
      const detail::PatchQuadrangulationResult quadrangulation =
          detail::PatchQuadrangulator::quadrangulate(region);
      mData.diagnostics.patchFallbackQuadrangulationSeconds +=
          static_cast<double>(
              std::chrono::duration_cast<std::chrono::microseconds>(
                  Clock::now() - quadrangulationStart)
                  .count()) /
          1.0e6;

      /*
       * First live Phase 06 transaction: replace one simple even-sided face by
       * a center-vertex quad fan. More general multi-face region replacement
       * remains isolated behind this fallback hook.
       */
      const auto reinsertionStart = Clock::now();
      if (quadrangulation.success &&
          replace_face_with_quad_patch_transaction(face, boundary,
                                                   quadrangulation.mesh)) {
        mData.diagnostics.patchFallbackReinsertionSeconds +=
            static_cast<double>(
                std::chrono::duration_cast<std::chrono::microseconds>(
                    Clock::now() - reinsertionStart)
                    .count()) /
            1.0e6;
        ++mData.diagnostics.patchFallbackPatchesSucceeded;
        mData.diagnostics.patchFallbackFacesRepaired += 1;
        continue;
      }
      mData.diagnostics.patchFallbackReinsertionSeconds +=
          static_cast<double>(
              std::chrono::duration_cast<std::chrono::microseconds>(
                  Clock::now() - reinsertionStart)
                  .count()) /
          1.0e6;

      ++mData.diagnostics.patchFallbackPatchesRejected;
    }

    const int nonQuadAfter = count_valid_non_quad_faces();
    mData.diagnostics.patchFallbackNonQuadFacesAfter =
        static_cast<std::size_t>(std::max(nonQuadAfter, 0));

    if (mData.verbose) {
      directional::diagnostic_stdout() << "[Directional::NFunctionMesher::"
                   "try_local_patch_quadrangulation_fallback()]: "
                << context << " detected " << nonQuadBefore
                << " non-quad faces; attempted "
                << mData.diagnostics.patchFallbackPatchesAttempted
                << " patch fallbacks\n";
    }
  }

  bool replace_face_with_quad_patch_transaction(
      const int face, const std::vector<int> &boundaryVertices,
      const detail::PatchMesh &patchMesh) {
    if (!genDcel.valid_face(face) || boundaryVertices.size() < 6U ||
        boundaryVertices.size() % 2U != 0 || patchMesh.quads.empty() ||
        !detail::PatchQuadrangulator::output_is_pure_quad(patchMesh)) {
      return false;
    }

    FunctionDCEL backup = genDcel;
    const auto rollback = [&]() {
      genDcel = backup;
      return false;
    };

    std::vector<int> oldCycle;
    const int startHalfedge =
        genDcel.faces[static_cast<std::size_t>(face)].halfedge;
    if (!collect_face_cycle(startHalfedge, oldCycle,
                            "replace_face_with_quad_patch_transaction",
                            face) ||
        oldCycle.size() != boundaryVertices.size()) {
      return false;
    }

    for (std::size_t index = 0; index < oldCycle.size(); ++index) {
      const int halfedge = oldCycle[index];
      const int next = genDcel.halfedges[static_cast<std::size_t>(halfedge)].next;
      if (!genDcel.valid_halfedge(next) ||
          genDcel.halfedges[static_cast<std::size_t>(halfedge)].vertex !=
              boundaryVertices[index] ||
          genDcel.halfedges[static_cast<std::size_t>(next)].vertex !=
              boundaryVertices[(index + 1) % boundaryVertices.size()]) {
        return false;
      }
    }

    VData centerData;
    centerData.coords.setZero();
    EVector3 exactCenter;
    for (const int vertex : boundaryVertices) {
      if (!genDcel.valid_vertex(vertex)) {
        return false;
      }
      centerData.coords +=
          genDcel.vertices[static_cast<std::size_t>(vertex)].data.coords;
      exactCenter = exactCenter +
                    genDcel.vertices[static_cast<std::size_t>(vertex)]
                        .data.eCoords;
    }
    centerData.coords /= static_cast<double>(boundaryVertices.size());
    const ENumber invCount(1.0 / static_cast<double>(boundaryVertices.size()));
    centerData.eCoords = exactCenter * invCount;

    const int centerVertex = static_cast<int>(genDcel.vertices.size());
    typename FunctionDCEL::Vertex center;
    center.ID = centerVertex;
    center.valid = true;
    center.halfedge = -1;
    center.data = centerData;
    genDcel.vertices.push_back(center);

    const auto appendFace = [&]() {
      const int newFaceIndex = static_cast<int>(genDcel.faces.size());
      typename FunctionDCEL::Face newFace;
      newFace.ID = newFaceIndex;
      newFace.valid = true;
      newFace.halfedge = -1;
      newFace.data = genDcel.faces[static_cast<std::size_t>(face)].data;
      genDcel.faces.push_back(newFace);
      return newFaceIndex;
    };

    const auto appendHalfedge = [&](const int origin, const int faceIndex,
                                    const SegmentData &data) {
      const int halfedgeIndex = static_cast<int>(genDcel.halfedges.size());
      typename FunctionDCEL::Halfedge halfedge;
      halfedge.ID = halfedgeIndex;
      halfedge.valid = true;
      halfedge.vertex = origin;
      halfedge.face = faceIndex;
      halfedge.edge = -1;
      halfedge.next = -1;
      halfedge.prev = -1;
      halfedge.twin = -1;
      halfedge.data = data;
      genDcel.halfedges.push_back(halfedge);
      if (genDcel.vertices[static_cast<std::size_t>(origin)].halfedge < 0 ||
          !genDcel.valid_halfedge(
              genDcel.vertices[static_cast<std::size_t>(origin)].halfedge)) {
        genDcel.vertices[static_cast<std::size_t>(origin)].halfedge =
            halfedgeIndex;
      }
      return halfedgeIndex;
    };

    struct DirectedEdge {
      int origin = -1;
      int target = -1;
      bool operator==(const DirectedEdge &other) const {
        return origin == other.origin && target == other.target;
      }
    };
    struct DirectedEdgeHash {
      std::size_t operator()(const DirectedEdge &edge) const {
        const std::uint64_t packed =
            (static_cast<std::uint64_t>(static_cast<std::uint32_t>(edge.origin))
             << 32U) ^
            static_cast<std::uint32_t>(edge.target);
        return static_cast<std::size_t>(packed ^ (packed >> 33U));
      }
    };

    std::unordered_map<DirectedEdge, int, DirectedEdgeHash> pendingInterior;
    std::unordered_map<DirectedEdge, int, DirectedEdgeHash> oldBoundaryByEdge;
    oldBoundaryByEdge.reserve(oldCycle.size());
    for (const int halfedge : oldCycle) {
      const int next = genDcel.halfedges[static_cast<std::size_t>(halfedge)].next;
      oldBoundaryByEdge.emplace(
          DirectedEdge{genDcel.halfedges[static_cast<std::size_t>(halfedge)]
                           .vertex,
                       genDcel.halfedges[static_cast<std::size_t>(next)].vertex},
          halfedge);
    }

    const auto appendInteriorEdge = [&](const int halfedgeIndex,
                                        const int origin,
                                        const int target) -> bool {
      const DirectedEdge reverse{target, origin};
      const auto reverseIt = pendingInterior.find(reverse);
      if (reverseIt == pendingInterior.end()) {
        pendingInterior.emplace(DirectedEdge{origin, target}, halfedgeIndex);
        return true;
      }

      const int twin = reverseIt->second;
      const int edgeIndex = static_cast<int>(genDcel.edges.size());
      typename FunctionDCEL::Edge edge;
      edge.ID = edgeIndex;
      edge.valid = true;
      edge.halfedge = halfedgeIndex;
      genDcel.edges.push_back(edge);

      genDcel.halfedges[static_cast<std::size_t>(halfedgeIndex)].edge =
          edgeIndex;
      genDcel.halfedges[static_cast<std::size_t>(twin)].edge = edgeIndex;
      genDcel.halfedges[static_cast<std::size_t>(halfedgeIndex)].twin = twin;
      genDcel.halfedges[static_cast<std::size_t>(twin)].twin = halfedgeIndex;
      pendingInterior.erase(reverseIt);
      return true;
    };

    std::set<int> oldCycleSet(oldCycle.begin(), oldCycle.end());
    std::vector<int> newBoundaryHalfedges;

    for (const std::vector<int> &quad : patchMesh.quads) {
      if (quad.size() != 4U) {
        return rollback();
      }
      const int newFace = appendFace();
      std::array<int, 4> faceHalfedges{-1, -1, -1, -1};
      for (int edgeOffset = 0; edgeOffset < 4; ++edgeOffset) {
        int origin = quad[static_cast<std::size_t>(edgeOffset)];
        int target = quad[static_cast<std::size_t>((edgeOffset + 1) % 4)];
        if (origin < 0) {
          origin = centerVertex;
        }
        if (target < 0) {
          target = centerVertex;
        }
        if (!genDcel.valid_vertex(origin) || !genDcel.valid_vertex(target) ||
            origin == target) {
          return rollback();
        }

        SegmentData data;
        const auto oldIt = oldBoundaryByEdge.find(DirectedEdge{origin, target});
        if (oldIt != oldBoundaryByEdge.end()) {
          data = genDcel.halfedges[static_cast<std::size_t>(oldIt->second)].data;
        }

        const int he = appendHalfedge(origin, newFace, data);
        faceHalfedges[static_cast<std::size_t>(edgeOffset)] = he;
      }

      for (int edgeOffset = 0; edgeOffset < 4; ++edgeOffset) {
        const int he = faceHalfedges[static_cast<std::size_t>(edgeOffset)];
        genDcel.halfedges[static_cast<std::size_t>(he)].next =
            faceHalfedges[static_cast<std::size_t>((edgeOffset + 1) % 4)];
        genDcel.halfedges[static_cast<std::size_t>(he)].prev =
            faceHalfedges[static_cast<std::size_t>((edgeOffset + 3) % 4)];
      }
      genDcel.faces[static_cast<std::size_t>(newFace)].halfedge =
          faceHalfedges[0];

      for (int edgeOffset = 0; edgeOffset < 4; ++edgeOffset) {
        const int he = faceHalfedges[static_cast<std::size_t>(edgeOffset)];
        const int next = genDcel.halfedges[static_cast<std::size_t>(he)].next;
        const int origin =
            genDcel.halfedges[static_cast<std::size_t>(he)].vertex;
        const int target =
            genDcel.halfedges[static_cast<std::size_t>(next)].vertex;
        const auto oldIt = oldBoundaryByEdge.find(DirectedEdge{origin, target});
        if (oldIt != oldBoundaryByEdge.end()) {
          const int oldHalfedge = oldIt->second;
          const int edgeIndex =
              genDcel.halfedges[static_cast<std::size_t>(oldHalfedge)].edge;
          if (!genDcel.valid_edge(edgeIndex)) {
            return rollback();
          }
          genDcel.halfedges[static_cast<std::size_t>(he)].edge = edgeIndex;
          genDcel.edges[static_cast<std::size_t>(edgeIndex)].halfedge = he;
          const int twin =
              genDcel.halfedges[static_cast<std::size_t>(oldHalfedge)].twin;
          if (twin >= 0) {
            if (!genDcel.valid_halfedge(twin) ||
                oldCycleSet.count(twin) != 0) {
              return rollback();
            }
            genDcel.halfedges[static_cast<std::size_t>(he)].twin = twin;
            genDcel.halfedges[static_cast<std::size_t>(twin)].twin = he;
          }
          newBoundaryHalfedges.push_back(he);
        } else if (!appendInteriorEdge(he, origin, target)) {
          return rollback();
        }
      }
    }

    if (!pendingInterior.empty() ||
        newBoundaryHalfedges.size() != boundaryVertices.size()) {
      return rollback();
    }

    for (const int oldHalfedge : oldCycle) {
      const int edgeIndex =
          genDcel.halfedges[static_cast<std::size_t>(oldHalfedge)].edge;
      genDcel.halfedges[static_cast<std::size_t>(oldHalfedge)].valid = false;
      genDcel.halfedges[static_cast<std::size_t>(oldHalfedge)].twin = -1;
      genDcel.halfedges[static_cast<std::size_t>(oldHalfedge)].edge = -1;
      if (genDcel.valid_edge_index(edgeIndex) &&
          genDcel.edges[static_cast<std::size_t>(edgeIndex)].halfedge ==
              oldHalfedge) {
        genDcel.edges[static_cast<std::size_t>(edgeIndex)].halfedge = -1;
      }
    }
    genDcel.faces[static_cast<std::size_t>(face)].valid = false;
    genDcel.faces[static_cast<std::size_t>(face)].halfedge = -1;

    for (const int he : newBoundaryHalfedges) {
      const int origin = genDcel.halfedges[static_cast<std::size_t>(he)].vertex;
      if (genDcel.vertices[static_cast<std::size_t>(origin)].halfedge < 0 ||
          !genDcel.valid_halfedge(
              genDcel.vertices[static_cast<std::size_t>(origin)].halfedge)) {
        genDcel.vertices[static_cast<std::size_t>(origin)].halfedge = he;
      }
    }
    genDcel.vertices[static_cast<std::size_t>(centerVertex)].halfedge =
        patchMesh.quads.empty()
            ? -1
            : genDcel.halfedges.size() >= 4
                  ? static_cast<int>(genDcel.halfedges.size()) - 1
                  : -1;
    if (genDcel.vertices[static_cast<std::size_t>(centerVertex)].halfedge <
        0) {
      return rollback();
    }

    if (!genDcel.check_consistency(mData.verbose, true, true, true)) {
      return rollback();
    }
    return true;
  }

  int count_valid_face_components() const {
    const int faceCount = static_cast<int>(genDcel.faces.size());
    std::vector<unsigned char> visited(static_cast<std::size_t>(faceCount),
                                       static_cast<unsigned char>(0));

    int components = 0;

    for (int seedFace = 0; seedFace < faceCount; ++seedFace) {
      if (!genDcel.valid_face(seedFace) ||
          visited[static_cast<std::size_t>(seedFace)]) {
        continue;
      }

      ++components;
      std::queue<int> pending;
      pending.push(seedFace);
      visited[static_cast<std::size_t>(seedFace)] =
          static_cast<unsigned char>(1);

      while (!pending.empty()) {
        const int face = pending.front();
        pending.pop();

        if (!genDcel.valid_face(face)) {
          continue;
        }

        const int start = genDcel.faces[static_cast<std::size_t>(face)].halfedge;

        if (!genDcel.valid_halfedge(start)) {
          continue;
        }

        int current = start;
        int guard = 0;
        const int halfedgeLimit =
            static_cast<int>(genDcel.halfedges.size()) + 1;

        do {
          if (!genDcel.valid_halfedge(current)) {
            break;
          }

          const auto &halfedge =
              genDcel.halfedges[static_cast<std::size_t>(current)];
          const int twin = halfedge.twin;

          if (genDcel.valid_halfedge(twin)) {
            const int adjacentFace =
                genDcel.halfedges[static_cast<std::size_t>(twin)].face;

            if (genDcel.valid_face(adjacentFace) &&
                !visited[static_cast<std::size_t>(adjacentFace)]) {
              visited[static_cast<std::size_t>(adjacentFace)] =
                  static_cast<unsigned char>(1);
              pending.push(adjacentFace);
            }
          }

          current = halfedge.next;
          ++guard;
        } while (current != start && guard <= halfedgeLimit);
      }
    }

    return components;
  }

  bool prune_extra_valid_face_components(const int targetComponentCount,
                                         const char *context) {
    if (targetComponentCount <= 0) {
      return true;
    }

    const int faceCount = static_cast<int>(genDcel.faces.size());
    std::vector<unsigned char> visited(static_cast<std::size_t>(faceCount),
                                       static_cast<unsigned char>(0));
    std::vector<std::vector<int>> components;

    for (int seedFace = 0; seedFace < faceCount; ++seedFace) {
      if (!genDcel.valid_face(seedFace) ||
          visited[static_cast<std::size_t>(seedFace)]) {
        continue;
      }

      std::vector<int> component;
      std::queue<int> pending;
      pending.push(seedFace);
      visited[static_cast<std::size_t>(seedFace)] =
          static_cast<unsigned char>(1);

      while (!pending.empty()) {
        const int face = pending.front();
        pending.pop();

        if (!genDcel.valid_face(face)) {
          continue;
        }

        component.push_back(face);

        const int start = genDcel.faces[static_cast<std::size_t>(face)].halfedge;
        if (!genDcel.valid_halfedge(start)) {
          continue;
        }

        int current = start;
        int guard = 0;
        const int halfedgeLimit =
            static_cast<int>(genDcel.halfedges.size()) + 1;

        do {
          if (!genDcel.valid_halfedge(current)) {
            break;
          }

          const auto &halfedge =
              genDcel.halfedges[static_cast<std::size_t>(current)];
          const int twin = halfedge.twin;

          if (genDcel.valid_halfedge(twin)) {
            const int adjacentFace =
                genDcel.halfedges[static_cast<std::size_t>(twin)].face;

            if (genDcel.valid_face(adjacentFace) &&
                !visited[static_cast<std::size_t>(adjacentFace)]) {
              visited[static_cast<std::size_t>(adjacentFace)] =
                  static_cast<unsigned char>(1);
              pending.push(adjacentFace);
            }
          }

          current = halfedge.next;
          ++guard;
        } while (current != start && guard <= halfedgeLimit);
      }

      if (!component.empty()) {
        components.push_back(std::move(component));
      }
    }

    if (static_cast<int>(components.size()) <= targetComponentCount) {
      return true;
    }

    std::vector<ComponentPruneKey> keys;
    keys.reserve(components.size());
    for (const auto &component : components) {
      ComponentPruneKey key;
      key.faceCount = component.size();
      for (const int face : component) {
        const int start = genDcel.faces[static_cast<std::size_t>(face)].halfedge;
        int current = start;
        int guard = 0;
        const int halfedgeLimit =
            static_cast<int>(genDcel.halfedges.size()) + 1;
        do {
          if (!genDcel.valid_halfedge(current)) {
            break;
          }
          const auto &halfedge =
              genDcel.halfedges[static_cast<std::size_t>(current)];
          key.vertices.push_back(
              genDcel.vertices[static_cast<std::size_t>(halfedge.vertex)]
                  .data.eCoords);
          current = halfedge.next;
          ++guard;
        } while (current != start && guard <= halfedgeLimit);
      }
      std::sort(key.vertices.begin(), key.vertices.end());
      key.vertices.erase(std::unique(key.vertices.begin(), key.vertices.end()),
                         key.vertices.end());
      keys.push_back(std::move(key));
    }

    const std::vector<std::size_t> order = component_prune_order(keys);
    std::vector<std::vector<int>> orderedComponents;
    orderedComponents.reserve(components.size());
    for (const std::size_t index : order) {
      orderedComponents.push_back(std::move(components[index]));
    }
    components = std::move(orderedComponents);

    std::vector<unsigned char> removeFace(
        static_cast<std::size_t>(faceCount), static_cast<unsigned char>(0));

    int removedComponents = 0;
    int removedFaces = 0;

    for (std::size_t componentIndex =
             static_cast<std::size_t>(targetComponentCount);
         componentIndex < components.size(); ++componentIndex) {
      ++removedComponents;
      for (const int face : components[componentIndex]) {
        if (genDcel.valid_face(face)) {
          removeFace[static_cast<std::size_t>(face)] =
              static_cast<unsigned char>(1);
          ++removedFaces;
        }
      }
    }

    if (removedFaces == 0) {
      return true;
    }

    const int halfedgeCount = static_cast<int>(genDcel.halfedges.size());
    std::vector<unsigned char> removeHalfedge(
        static_cast<std::size_t>(halfedgeCount), static_cast<unsigned char>(0));

    for (int he = 0; he < halfedgeCount; ++he) {
      if (!genDcel.valid_halfedge(he)) {
        continue;
      }

      const int face = genDcel.halfedges[static_cast<std::size_t>(he)].face;
      if (face >= 0 && face < faceCount &&
          removeFace[static_cast<std::size_t>(face)]) {
        removeHalfedge[static_cast<std::size_t>(he)] =
            static_cast<unsigned char>(1);
      }
    }

    for (int he = 0; he < halfedgeCount; ++he) {
      if (!removeHalfedge[static_cast<std::size_t>(he)]) {
        continue;
      }

      const int twin = genDcel.halfedges[static_cast<std::size_t>(he)].twin;
      if (genDcel.valid_halfedge(twin) &&
          !removeHalfedge[static_cast<std::size_t>(twin)]) {
        genDcel.halfedges[static_cast<std::size_t>(twin)].twin = -1;
      }

      genDcel.halfedges[static_cast<std::size_t>(he)].valid = false;
      genDcel.halfedges[static_cast<std::size_t>(he)].twin = -1;
    }

    for (int face = 0; face < faceCount; ++face) {
      if (removeFace[static_cast<std::size_t>(face)]) {
        genDcel.faces[static_cast<std::size_t>(face)].valid = false;
        genDcel.faces[static_cast<std::size_t>(face)].halfedge = -1;
      }
    }

    for (auto &edge : genDcel.edges) {
      edge.valid = false;
      edge.halfedge = -1;
    }

    for (int he = 0; he < halfedgeCount; ++he) {
      if (!genDcel.valid_halfedge(he)) {
        continue;
      }

      const int edge = genDcel.halfedges[static_cast<std::size_t>(he)].edge;
      if (genDcel.valid_edge_index(edge)) {
        genDcel.edges[static_cast<std::size_t>(edge)].valid = true;
        genDcel.edges[static_cast<std::size_t>(edge)].halfedge = he;
      }
    }

    if (!genDcel.rebuild_representative_halfedges(mData.verbose, true)) {
      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "prune_extra_valid_face_components()]: "
                  << "representative rebuild failed";
        if (context != nullptr && context[0] != '\0') {
          directional::diagnostic_stderr() << " after " << context;
        }
        directional::diagnostic_stderr() << '\n';
      }
      return false;
    }

    if (mData.verbose) {
      directional::diagnostic_stdout() << "[Directional::NFunctionMesher::"
                   "prune_extra_valid_face_components()]: removed "
                << removedComponents << " detached components containing "
                << removedFaces << " faces";
      if (context != nullptr && context[0] != '\0') {
        directional::diagnostic_stdout() << " after " << context;
      }
      directional::diagnostic_stdout() << '\n';
    }

    return true;
  }

  bool fill_generated_boundary_holes(const char *context) {
    ++mData.diagnostics.boundaryHoleFillsAttempted;

    const int originalHalfedgeCount =
        static_cast<int>(genDcel.halfedges.size());

    std::vector<unsigned char> visited(
        static_cast<std::size_t>(originalHalfedgeCount),
        static_cast<unsigned char>(0));

    int filledLoops = 0;
    int filledHalfedges = 0;

    const auto fail = [&](const char *message, const int index = -1) -> bool {
      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "fill_generated_boundary_holes()]: "
                  << message;

        if (index >= 0) {
          directional::diagnostic_stderr() << " (index " << index << ")";
        }

        if (context != nullptr && context[0] != '\0') {
          directional::diagnostic_stderr() << " during " << context;
        }

        directional::diagnostic_stderr() << '\n';
      }

      return false;
    };

    const auto halfedgeTarget = [&](const int halfedge,
                                    int &target) -> bool {
      if (!genDcel.valid_halfedge(halfedge)) {
        return false;
      }

      const int next = genDcel.halfedges[static_cast<std::size_t>(halfedge)].next;

      if (!genDcel.valid_halfedge(next)) {
        return false;
      }

      target = genDcel.halfedges[static_cast<std::size_t>(next)].vertex;
      return genDcel.valid_vertex(target);
    };

    const auto fillSimpleBoundaryCycle =
        [&](const std::vector<int> &boundaryCycle) -> bool {
      const std::size_t degree = boundaryCycle.size();

      if (degree < 3) {
        return fail("boundary fill cycle has fewer than three halfedges",
                    degree == 0 ? -1 : boundaryCycle.front());
      }

      /*
       * Validate that the collected boundary halfedges form one vertex-
       * contiguous simple cycle. The decomposition step below guarantees no
       * repeated vertices for normal cases, but this validation keeps the
       * mutation below transactional and easy to audit.
       */
      for (std::size_t i = 0; i < degree; ++i) {
        const int boundary = boundaryCycle[i];

        if (!genDcel.valid_halfedge(boundary)) {
          return fail("boundary fill cycle references an invalid halfedge",
                      boundary);
        }

        const auto &boundaryHalfedge =
            genDcel.halfedges[static_cast<std::size_t>(boundary)];

        if (boundaryHalfedge.twin != -1) {
          return fail("boundary fill cycle references a non-boundary halfedge",
                      boundary);
        }

        const int origin = boundaryHalfedge.vertex;
        int target = -1;

        if (!genDcel.valid_vertex(origin) ||
            !halfedgeTarget(boundary, target)) {
          return fail("boundary fill cycle has invalid endpoints", boundary);
        }

        if (origin == target) {
          return fail("boundary fill cycle contains a zero-length edge",
                      boundary);
        }

        const int nextBoundary =
            boundaryCycle[static_cast<std::size_t>((i + 1) % degree)];
        const int nextOrigin =
            genDcel.halfedges[static_cast<std::size_t>(nextBoundary)].vertex;

        if (target != nextOrigin) {
          return fail("boundary fill cycle is not vertex-contiguous",
                      boundary);
        }
      }

      const int newFace = static_cast<int>(genDcel.faces.size());
      genDcel.faces.emplace_back();
      genDcel.faces[static_cast<std::size_t>(newFace)].ID = newFace;
      genDcel.faces[static_cast<std::size_t>(newFace)].valid = true;
      genDcel.faces[static_cast<std::size_t>(newFace)].data = false;

      std::vector<int> fillHalfedges(degree, -1);

      for (std::size_t i = 0; i < degree; ++i) {
        const int boundary = boundaryCycle[i];

        const int origin =
            genDcel.halfedges[static_cast<std::size_t>(boundary)].vertex;

        int target = -1;
        if (!halfedgeTarget(boundary, target)) {
          return fail("boundary fill cycle has invalid target", boundary);
        }

        const int fill = static_cast<int>(genDcel.halfedges.size());
        genDcel.halfedges.emplace_back();

        auto &fillHalfedge = genDcel.halfedges.back();
        fillHalfedge.ID = fill;
        fillHalfedge.valid = true;

        /*
         * The new halfedge is the opposite-oriented twin of the boundary
         * halfedge, so it starts at the boundary target and ends at the
         * boundary origin.
         */
        fillHalfedge.vertex = target;
        fillHalfedge.face = newFace;
        fillHalfedge.edge =
            genDcel.halfedges[static_cast<std::size_t>(boundary)].edge;
        fillHalfedge.twin = boundary;
        fillHalfedge.data =
            genDcel.halfedges[static_cast<std::size_t>(boundary)].data;

        genDcel.halfedges[static_cast<std::size_t>(boundary)].twin = fill;

        /*
         * Keep the edge representative valid for later consistency checks and
         * compaction. Boundary edges can legitimately have used the original
         * halfedge as their representative.
         */
        const int edge = fillHalfedge.edge;
        if (edge >= 0 && edge < static_cast<int>(genDcel.edges.size()) &&
            genDcel.edges[static_cast<std::size_t>(edge)].valid) {
          genDcel.edges[static_cast<std::size_t>(edge)].halfedge = boundary;
        }

        (void)origin;
        fillHalfedges[i] = fill;
      }

      /*
       * The fill cycle runs in the reverse order of the boundary cycle because
       * every fill halfedge is the twin of its boundary halfedge. Connecting by
       * cyclic order instead of endpoint lookup is essential for bow-tie /
       * repeated-vertex boundary walks, where endpoint lookup is ambiguous.
       */
      for (std::size_t i = 0; i < degree; ++i) {
        const int fill = fillHalfedges[i];
        const int nextFill =
            fillHalfedges[static_cast<std::size_t>((i + degree - 1) % degree)];
        const int prevFill =
            fillHalfedges[static_cast<std::size_t>((i + 1) % degree)];

        genDcel.halfedges[static_cast<std::size_t>(fill)].next = nextFill;
        genDcel.halfedges[static_cast<std::size_t>(fill)].prev = prevFill;
      }

      genDcel.faces[static_cast<std::size_t>(newFace)].halfedge =
          fillHalfedges.front();

      ++filledLoops;
      filledHalfedges += static_cast<int>(degree);
      return true;
    };

    const auto decomposeBoundaryWalk =
        [&](const std::vector<int> &boundaryWalk,
            std::vector<std::vector<int>> &simpleCycles) -> bool {
      simpleCycles.clear();

      if (boundaryWalk.size() < 3) {
        return fail("boundary loop has fewer than three halfedges",
                    boundaryWalk.empty() ? -1 : boundaryWalk.front());
      }

      std::vector<int> pathHalfedges;
      std::vector<int> pathVertices;
      std::unordered_map<int, std::size_t> vertexPosition;

      pathHalfedges.reserve(boundaryWalk.size());
      pathVertices.reserve(boundaryWalk.size() + 1U);
      vertexPosition.reserve(boundaryWalk.size() + 1U);

      for (const int boundary : boundaryWalk) {
        if (!genDcel.valid_halfedge(boundary)) {
          return fail("boundary decomposition reached an invalid halfedge",
                      boundary);
        }

        const int origin =
            genDcel.halfedges[static_cast<std::size_t>(boundary)].vertex;

        int target = -1;
        if (!genDcel.valid_vertex(origin) ||
            !halfedgeTarget(boundary, target)) {
          return fail("boundary decomposition found invalid endpoints",
                      boundary);
        }

        if (pathVertices.empty()) {
          pathVertices.push_back(origin);
          vertexPosition.emplace(origin, 0U);
        } else if (pathVertices.back() != origin) {
          return fail("boundary walk is not vertex-contiguous", boundary);
        }

        pathHalfedges.push_back(boundary);

        const auto existing = vertexPosition.find(target);
        if (existing == vertexPosition.end()) {
          pathVertices.push_back(target);
          vertexPosition.emplace(target, pathVertices.size() - 1U);
          continue;
        }

        const std::size_t cycleBegin = existing->second;
        if (cycleBegin >= pathHalfedges.size()) {
          return fail("boundary decomposition found an invalid repeat vertex",
                      boundary);
        }

        std::vector<int> cycle(pathHalfedges.begin() +
                                   static_cast<std::ptrdiff_t>(cycleBegin),
                               pathHalfedges.end());

        if (cycle.size() < 3) {
          return fail("boundary decomposition produced a degenerate cycle",
                      boundary);
        }

        simpleCycles.push_back(std::move(cycle));

        /*
         * Remove the closed sub-cycle from the active path. Vertices after the
         * repeated vertex belonged only to that sub-cycle; the repeated vertex
         * remains as the end of the current open path.
         */
        for (std::size_t i = cycleBegin + 1U; i < pathVertices.size(); ++i) {
          vertexPosition.erase(pathVertices[i]);
        }

        pathVertices.resize(cycleBegin + 1U);
        pathHalfedges.resize(cycleBegin);
      }

      if (!pathHalfedges.empty()) {
        return fail("boundary decomposition left an open path",
                    pathHalfedges.back());
      }

      if (simpleCycles.empty()) {
        return fail("boundary decomposition produced no fill cycles",
                    boundaryWalk.front());
      }

      return true;
    };

    for (int seed = 0; seed < originalHalfedgeCount; ++seed) {
      if (!genDcel.valid_halfedge(seed) ||
          genDcel.halfedges[static_cast<std::size_t>(seed)].twin != -1 ||
          visited[static_cast<std::size_t>(seed)]) {
        continue;
      }

      std::vector<int> boundaryLoop;
      int current = seed;
      bool closed = false;

      for (int step = 0; step <= originalHalfedgeCount; ++step) {
        if (!genDcel.valid_halfedge(current)) {
          return fail("boundary loop reached an invalid halfedge", current);
        }

        if (current < 0 || current >= originalHalfedgeCount) {
          return fail("boundary loop reached a newly-created halfedge",
                      current);
        }

        if (genDcel.halfedges[static_cast<std::size_t>(current)].twin != -1) {
          return fail("boundary loop reached a non-boundary halfedge",
                      current);
        }

        if (visited[static_cast<std::size_t>(current)]) {
          return fail("boundary loop merged into an already visited "
                      "boundary component",
                      current);
        }

        visited[static_cast<std::size_t>(current)] =
            static_cast<unsigned char>(1);
        boundaryLoop.push_back(current);

        int nextBoundary = -1;
        if (!next_boundary_halfedge(current, nextBoundary,
                                    "fill_generated_boundary_holes")) {
          return fail("failed to advance along boundary loop", current);
        }

        if (nextBoundary == seed) {
          closed = true;
          break;
        }

        current = nextBoundary;
      }

      if (!closed) {
        return fail("boundary loop did not close", seed);
      }

      std::vector<std::vector<int>> simpleCycles;
      if (!decomposeBoundaryWalk(boundaryLoop, simpleCycles)) {
        return false;
      }

      for (const auto &cycle : simpleCycles) {
        if (!fillSimpleBoundaryCycle(cycle)) {
          return false;
        }
      }
    }

    if (filledLoops == 0) {
      return true;
    }

    if (!genDcel.rebuild_representative_halfedges(mData.verbose, true)) {
      return fail("representative rebuild failed after boundary fill");
    }

    if (count_valid_boundary_halfedges() != 0) {
      return fail("boundary fill left boundary halfedges");
    }

    if (!genDcel.check_consistency(mData.verbose, true, true, true)) {
      return fail("consistency check failed after boundary fill");
    }

    if (mData.verbose) {
      directional::diagnostic_stdout() << "[Directional::NFunctionMesher::"
                   "fill_generated_boundary_holes()]: filled "
                << filledLoops << " boundary loops using " << filledHalfedges
                << " halfedges";

      if (context != nullptr && context[0] != '\0') {
        directional::diagnostic_stdout() << " after " << context;
      }

      directional::diagnostic_stdout() << '\n';
    }

    ++mData.diagnostics.boundaryHoleFillsSucceeded;

    return true;
  }

  int prune_non_simple_faces_after_unification() {
    const int halfedgeCount = static_cast<int>(genDcel.halfedges.size());
    const int edgeCount = static_cast<int>(genDcel.edges.size());
    const int faceCount = static_cast<int>(genDcel.faces.size());

    const auto fail = [&](const char *message, const int index = -1) -> int {
      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "prune_non_simple_faces_after_unification()]: "
                  << message;

        if (index >= 0) {
          directional::diagnostic_stderr() << " (index " << index << ")";
        }

        directional::diagnostic_stderr() << '\n';
      }

      return -1;
    };

    const auto collectFaceCycle = [&](const int face,
                                      std::vector<int> &cycle) -> bool {
      cycle.clear();

      if (!genDcel.valid_face(face)) {
        return false;
      }

      const int start = genDcel.faces[face].halfedge;

      if (!genDcel.valid_halfedge(start)) {
        return false;
      }

      std::vector<unsigned char> visited(
          static_cast<std::size_t>(halfedgeCount),
          static_cast<unsigned char>(0));

      int current = start;

      for (int step = 0; step < halfedgeCount; ++step) {
        if (!genDcel.valid_halfedge(current)) {
          return false;
        }

        if (visited[static_cast<std::size_t>(current)]) {
          return current == start && !cycle.empty();
        }

        const auto &halfedge = genDcel.halfedges[current];

        if (halfedge.face != face) {
          return false;
        }

        if (!genDcel.valid_halfedge(halfedge.next) ||
            !genDcel.valid_halfedge(halfedge.prev)) {
          return false;
        }

        if (genDcel.halfedges[halfedge.next].prev != current ||
            genDcel.halfedges[halfedge.prev].next != current) {
          return false;
        }

        visited[static_cast<std::size_t>(current)] =
            static_cast<unsigned char>(1);
        cycle.push_back(current);

        current = halfedge.next;

        if (current == start) {
          return true;
        }
      }

      return false;
    };

    std::vector<int> facesToRemove;
    std::vector<std::vector<int>> removalCycles;
    std::vector<unsigned char> faceScheduled(
        static_cast<std::size_t>(faceCount), static_cast<unsigned char>(0));
    std::vector<int> cycle;

    facesToRemove.reserve(static_cast<std::size_t>(faceCount));
    removalCycles.reserve(static_cast<std::size_t>(faceCount));

    const auto scheduleFace = [&](const int face,
                                  const std::vector<int> &faceCycle) -> bool {
      if (!genDcel.valid_face_index(face)) {
        return false;
      }

      if (faceScheduled[static_cast<std::size_t>(face)]) {
        return true;
      }

      faceScheduled[static_cast<std::size_t>(face)] =
          static_cast<unsigned char>(1);
      facesToRemove.push_back(face);
      removalCycles.push_back(faceCycle);
      return true;
    };

    for (int face = 0; face < faceCount; ++face) {
      if (!genDcel.faces[face].valid) {
        continue;
      }

      if (!collectFaceCycle(face, cycle)) {
        return fail("failed to collect face cycle", face);
      }

      bool removeFace = cycle.size() < 3;
      bool hasInteriorTwin = false;

      std::set<int> verticesInFace;

      for (const int he : cycle) {
        const auto &halfedge = genDcel.halfedges[he];

        if (!genDcel.valid_vertex(halfedge.vertex)) {
          return fail("face cycle references invalid vertex", he);
        }

        if (!verticesInFace.insert(halfedge.vertex).second) {
          removeFace = true;
        }

        const int twin = halfedge.twin;

        if (twin < -1) {
          return fail("halfedge has invalid negative twin", he);
        }

        if (twin >= 0) {
          if (!genDcel.valid_halfedge(twin)) {
            return fail("halfedge references invalid twin", he);
          }

          if (genDcel.halfedges[twin].twin != he) {
            return fail("halfedge twin is not mutual", he);
          }

          hasInteriorTwin = true;

          if (twin == halfedge.next || twin == halfedge.prev ||
              genDcel.halfedges[twin].face == face) {
            removeFace = true;
          }
        }
      }

      if (!hasInteriorTwin) {
        removeFace = true;
      }

      if (!removeFace) {
        continue;
      }

      if (!scheduleFace(face, cycle)) {
        return fail("failed to schedule non-simple face", face);
      }
    }

    /*
     * Low-valence vertex unification can also create two surviving halfedges
     * with the same directed endpoint pair. That is a global non-manifold
     * condition rather than a property of a single face, so the local
     * per-face scan above cannot catch it. Remove both incident faces here,
     * before the final strict check rejects the duplicate directed edge.
     */
    struct DirectedEdgeKey {
      int origin = -1;
      int target = -1;

      bool operator==(const DirectedEdgeKey &other) const {
        return origin == other.origin && target == other.target;
      }
    };

    struct DirectedEdgeKeyHash {
      std::size_t operator()(const DirectedEdgeKey &key) const {
        const std::uint64_t packed =
            (static_cast<std::uint64_t>(static_cast<std::uint32_t>(key.origin))
             << 32U) ^
            static_cast<std::uint32_t>(key.target);
        return static_cast<std::size_t>(packed ^ (packed >> 33U));
      }
    };

    std::unordered_map<DirectedEdgeKey, int, DirectedEdgeKeyHash>
        directedEdgeOwner;
    directedEdgeOwner.reserve(static_cast<std::size_t>(halfedgeCount));

    std::vector<int> ownerCycle;

    for (int face = 0; face < faceCount; ++face) {
      if (!genDcel.faces[face].valid ||
          faceScheduled[static_cast<std::size_t>(face)]) {
        continue;
      }

      if (!collectFaceCycle(face, cycle)) {
        return fail("failed to collect face cycle for directed edge scan",
                    face);
      }

      bool currentFaceScheduled = false;

      for (const int he : cycle) {
        const auto &halfedge = genDcel.halfedges[he];

        if (!genDcel.valid_vertex(halfedge.vertex) ||
            !genDcel.valid_halfedge(halfedge.next)) {
          return fail("invalid halfedge during directed edge scan", he);
        }

        const int target =
            genDcel.halfedges[static_cast<std::size_t>(halfedge.next)].vertex;

        if (!genDcel.valid_vertex(target)) {
          return fail("invalid target during directed edge scan", he);
        }

        const DirectedEdgeKey key{halfedge.vertex, target};
        const auto [ownerIt, inserted] = directedEdgeOwner.emplace(key, he);

        if (inserted) {
          continue;
        }

        const int ownerHalfedge = ownerIt->second;

        if (!genDcel.valid_halfedge(ownerHalfedge)) {
          ownerIt->second = he;
          continue;
        }

        const int ownerFace = genDcel.halfedges[ownerHalfedge].face;

        if (!genDcel.valid_face(ownerFace)) {
          ownerIt->second = he;
          continue;
        }

        if (ownerFace == face) {
          if (!scheduleFace(face, cycle)) {
            return fail("failed to schedule duplicate-directed-edge face",
                        face);
          }

          currentFaceScheduled = true;
          break;
        }

        if (!faceScheduled[static_cast<std::size_t>(ownerFace)]) {
          if (!collectFaceCycle(ownerFace, ownerCycle)) {
            return fail("failed to collect owner duplicate-edge face",
                        ownerFace);
          }

          if (!scheduleFace(ownerFace, ownerCycle)) {
            return fail("failed to schedule owner duplicate-edge face",
                        ownerFace);
          }
        }

        if (!scheduleFace(face, cycle)) {
          return fail("failed to schedule duplicate-directed-edge face", face);
        }

        currentFaceScheduled = true;
        break;
      }

      if (currentFaceScheduled) {
        continue;
      }
    }

    if (facesToRemove.empty()) {
      return 0;
    }

    std::vector<unsigned char> removeHalfedge(
        static_cast<std::size_t>(halfedgeCount), static_cast<unsigned char>(0));

    for (const auto &faceCycle : removalCycles) {
      for (const int he : faceCycle) {
        if (!genDcel.valid_halfedge(he)) {
          return fail("scheduled face contains invalid halfedge", he);
        }

        removeHalfedge[static_cast<std::size_t>(he)] =
            static_cast<unsigned char>(1);
      }
    }

    for (const auto &faceCycle : removalCycles) {
      for (const int he : faceCycle) {
        const int twin = genDcel.halfedges[he].twin;

        if (twin >= 0 && !removeHalfedge[static_cast<std::size_t>(twin)]) {
          if (!genDcel.valid_halfedge(twin)) {
            return fail("removed halfedge has invalid surviving twin", he);
          }

          if (genDcel.halfedges[twin].twin != he) {
            return fail("removed halfedge has non-mutual surviving twin", he);
          }

          genDcel.halfedges[twin].twin = -1;
        }

        genDcel.halfedges[he].twin = -1;
        genDcel.halfedges[he].valid = false;
      }
    }

    for (const int face : facesToRemove) {
      if (!genDcel.valid_face_index(face)) {
        return fail("scheduled face index became invalid", face);
      }

      genDcel.faces[face].valid = false;
      genDcel.faces[face].halfedge = -1;
    }

    for (int edge = 0; edge < edgeCount; ++edge) {
      genDcel.edges[edge].valid = false;
      genDcel.edges[edge].halfedge = -1;
    }

    for (int he = 0; he < halfedgeCount; ++he) {
      if (!genDcel.halfedges[he].valid) {
        continue;
      }

      const int edge = genDcel.halfedges[he].edge;

      if (!genDcel.valid_edge_index(edge)) {
        return fail("surviving halfedge references out-of-range edge", he);
      }

      genDcel.edges[edge].valid = true;
      genDcel.edges[edge].halfedge = he;
    }

    if (!genDcel.rebuild_representative_halfedges(mData.verbose, true)) {
      return fail("failed to rebuild representatives after face pruning");
    }

    if (mData.verbose) {
      directional::diagnostic_stdout() << "[Directional::NFunctionMesher::"
                   "prune_non_simple_faces_after_unification()]: removed "
                << facesToRemove.size()
                << " non-simple post-unification faces\n";
    }
    mData.diagnostics.nonSimpleFacesPruned += facesToRemove.size();

    return static_cast<int>(facesToRemove.size());
  }

  void record_local_patch_rejection(
      const detail::LocalPatchRejectionReason reason) {
    ++mData.diagnostics.localPatchPrevalidationRejected;
    switch (reason) {
    case detail::LocalPatchRejectionReason::None:
      break;
    case detail::LocalPatchRejectionReason::InvalidPatch:
      ++mData.diagnostics.localPatchInvalidPatchRejections;
      break;
    case detail::LocalPatchRejectionReason::DisconnectedRegion:
      ++mData.diagnostics.localPatchDisconnectedRegionRejections;
      break;
    case detail::LocalPatchRejectionReason::RepeatedBoundaryVertex:
      ++mData.diagnostics.localPatchRepeatedBoundaryVertexRejections;
      break;
    case detail::LocalPatchRejectionReason::ConsecutiveDuplicateEdge:
      ++mData.diagnostics.localPatchConsecutiveDuplicateEdgeRejections;
      break;
    case detail::LocalPatchRejectionReason::FaceDegreeBelowThree:
      ++mData.diagnostics.localPatchFaceDegreeBelowThreeRejections;
      break;
    case detail::LocalPatchRejectionReason::ZeroLengthBoundaryEdge:
      ++mData.diagnostics.localPatchZeroLengthBoundaryEdgeRejections;
      break;
    case detail::LocalPatchRejectionReason::EulerCharacteristicChanged:
      ++mData.diagnostics.localPatchEulerCharacteristicRejections;
      break;
    case detail::LocalPatchRejectionReason::ProtectedSeamMutation:
      ++mData.diagnostics.localPatchProtectedSeamRejections;
      break;
    case detail::LocalPatchRejectionReason::ComponentSplit:
      ++mData.diagnostics.localPatchComponentSplitRejections;
      break;
    case detail::LocalPatchRejectionReason::NewBoundaryOnClosedRegion:
      ++mData.diagnostics.localPatchNewBoundaryOnClosedRegionRejections;
      break;
    }
  }

  detail::LocalPatchValidationResult validate_low_valence_local_patch(
      const int halfedgeIndex, const bool preserveClosedGeneratedSurface) const {
    using detail::LocalPatchDescriptor;
    using detail::LocalPatchRejectionReason;
    using detail::LocalPatchValidationResult;
    using detail::LocalPatchValidator;

    const auto reject = [](const LocalPatchRejectionReason reason) {
      return LocalPatchValidationResult{false, reason};
    };

    if (!genDcel.valid_halfedge(halfedgeIndex)) {
      return reject(LocalPatchRejectionReason::InvalidPatch);
    }

    const auto &halfedge =
        genDcel.halfedges[static_cast<std::size_t>(halfedgeIndex)];
    const int prev = halfedge.prev;
    const int next = halfedge.next;
    const int twin = halfedge.twin;
    const int killedVertex = halfedge.vertex;

    if (!genDcel.valid_halfedge(prev) || !genDcel.valid_halfedge(next) ||
        !genDcel.valid_vertex(killedVertex)) {
      return reject(LocalPatchRejectionReason::InvalidPatch);
    }

    const int replacementVertex =
        genDcel.halfedges[static_cast<std::size_t>(prev)].vertex;
    if (!genDcel.valid_vertex(replacementVertex) ||
        replacementVertex == killedVertex) {
      return reject(LocalPatchRejectionReason::ZeroLengthBoundaryEdge);
    }

    LocalPatchDescriptor patch;
    patch.expectedComponentCount = 1;
    patch.postEditComponentCount = 1;
    patch.expectedEulerCharacteristic = 1;
    patch.postEditEulerCharacteristic = 1;
    patch.wasClosedRegion = preserveClosedGeneratedSurface;
    patch.introducesBoundary = twin < 0;

    const auto collectCycle = [&](const int face,
                                  std::vector<int> &cycle) -> bool {
      cycle.clear();
      if (!genDcel.valid_face(face)) {
        return false;
      }
      const int start = genDcel.faces[static_cast<std::size_t>(face)].halfedge;
      if (!genDcel.valid_halfedge(start)) {
        return false;
      }
      std::set<int> visited;
      int current = start;
      for (int step = 0; step < static_cast<int>(genDcel.halfedges.size());
           ++step) {
        if (!genDcel.valid_halfedge(current)) {
          return false;
        }
        if (!visited.insert(current).second) {
          return current == start && !cycle.empty();
        }
        const auto &currentHalfedge =
            genDcel.halfedges[static_cast<std::size_t>(current)];
        if (currentHalfedge.face != face ||
            !genDcel.valid_halfedge(currentHalfedge.next)) {
          return false;
        }
        cycle.push_back(current);
        current = currentHalfedge.next;
        if (current == start) {
          return true;
        }
      }
      return false;
    };

    const auto addFacePatch = [&](const int face,
                                  const int removedHalfedge) -> bool {
      std::vector<int> cycle;
      if (!collectCycle(face, cycle)) {
        return false;
      }
      if (cycle.size() <= 3) {
        return false;
      }

      std::vector<int> postBoundary;
      postBoundary.reserve(cycle.size());
      for (const int he : cycle) {
        if (he == removedHalfedge) {
          continue;
        }
        const auto &currentHalfedge =
            genDcel.halfedges[static_cast<std::size_t>(he)];
        int origin = currentHalfedge.vertex;
        if (origin == killedVertex) {
          origin = replacementVertex;
        }
        if (!genDcel.valid_vertex(origin)) {
          return false;
        }
        postBoundary.push_back(origin);
      }

      patch.postEditFaceDegrees.push_back(static_cast<int>(postBoundary.size()));
      for (std::size_t index = 0; index < postBoundary.size(); ++index) {
        patch.regionAdjacency.emplace_back(
            postBoundary[index],
            postBoundary[(index + 1) % postBoundary.size()]);
      }
      return true;
    };

    if (!addFacePatch(halfedge.face, halfedgeIndex)) {
      return reject(LocalPatchRejectionReason::FaceDegreeBelowThree);
    }

    if (twin >= 0) {
      if (!genDcel.valid_halfedge(twin)) {
        return reject(LocalPatchRejectionReason::InvalidPatch);
      }
      const auto &twinHalfedge =
          genDcel.halfedges[static_cast<std::size_t>(twin)];
      if (twinHalfedge.twin != halfedgeIndex) {
        return reject(LocalPatchRejectionReason::InvalidPatch);
      }
      if (!addFacePatch(twinHalfedge.face, twin)) {
        return reject(LocalPatchRejectionReason::FaceDegreeBelowThree);
      }
    }

    return LocalPatchValidator::validate(patch);
  }

  bool unify_low_valence_vertices(const SimplifyScratch &scratch,
                                  int &unifyCount,
                                  const bool preserveClosedGeneratedSurface) {
    using Clock = std::chrono::high_resolution_clock;

    unifyCount = 0;

    const int vertexCount = static_cast<int>(genDcel.vertices.size());

    if (scratch.valences.size() != genDcel.vertices.size() ||
        scratch.isEar.size() != genDcel.vertices.size()) {
      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "unify_low_valence_vertices()]: "
                  << "scratch cache size does not match vertex count\n";
      }

      return false;
    }

    if (!genDcel.rebuild_representative_halfedges(mData.verbose, true)) {
      return false;
    }

    /*
     * Build the immutable Pass-2-compatible candidate list once.
     */
    std::vector<int> eligibleVertices;
    eligibleVertices.reserve(static_cast<std::size_t>(vertexCount));

    for (int vertex = 0; vertex < vertexCount; ++vertex) {
      if (!genDcel.valid_vertex(vertex))
        continue;

      if (scratch.valences[vertex] > 2)
        continue;

      if (scratch.isEar[vertex])
        continue;

      eligibleVertices.push_back(vertex);
    }

    if (mData.verbose) {
      directional::diagnostic_stdout() << "[Directional::NFunctionMesher::"
                   "unify_low_valence_vertices()]: "
                << "eligible=" << eligibleVertices.size() << '\n';
    }
    mData.diagnostics.lowValenceCandidatesConsidered +=
        eligibleVertices.size();

    /*
     * One transaction for the entire phase instead of one complete
     * DCEL copy per operation.
     */
    const FunctionDCEL backupDcel = genDcel;
    const int initialValidFaceComponents =
        preserveClosedGeneratedSurface ? count_valid_face_components() : -1;

    const auto rollback = [&]() { genDcel = backupDcel; };

    const auto rollbackLowValencePhase = [&](const char *reason) -> bool {
      rollback();
      unifyCount = 0;
      ++mData.diagnostics.cleanupRollbacks;

      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "unify_low_valence_vertices()]: "
                  << reason
                  << "; rolled back low-valence unification to preserve "
                     "generated mesh topology\n";
      }

      return true;
    };

    /*
     * Track outgoing halfedges per vertex for the complete batch. A count-only
     * cache is not enough: after earlier unifications, a later candidate can
     * still have the expected low valence while its representative/twin pair is
     * no longer the complete set of halfedges that originate at that vertex.
     * Retiring such a vertex leaves a remote halfedge with an invalid endpoint,
     * which later makes retwin_halfedges() fail.
     *
     * The vectors are updated lazily. Before each candidate, stale entries are
     * filtered by checking that the halfedge is still valid and still has the
     * candidate as its origin.
     */
    std::vector<std::vector<int>> outgoingHalfedges(
        static_cast<std::size_t>(vertexCount));

    for (int halfedgeIndex = 0;
         halfedgeIndex < static_cast<int>(genDcel.halfedges.size());
         ++halfedgeIndex) {
      if (!genDcel.valid_halfedge(halfedgeIndex))
        continue;

      const int origin = genDcel.halfedges[halfedgeIndex].vertex;

      if (!genDcel.valid_vertex(origin)) {
        rollback();
        return false;
      }

      outgoingHalfedges[static_cast<std::size_t>(origin)].push_back(
          halfedgeIndex);
    }

    for (std::size_t candidateIndex = 0;
         candidateIndex < eligibleVertices.size(); ++candidateIndex) {
      const int vertex = eligibleVertices[candidateIndex];

      log_progress("low-valence edge unification",
                   static_cast<int>(candidateIndex),
                   static_cast<int>(eligibleVertices.size()));

      /*
       * A previous operation may have already removed this candidate.
       * Preserve fixed-snapshot semantics by skipping it rather than
       * introducing new candidates.
       */
      if (!genDcel.valid_vertex(vertex))
        continue;

      const int halfedge = genDcel.vertices[vertex].halfedge;

      if (!genDcel.valid_halfedge(halfedge)) {
        rollback();

        if (mData.verbose) {
          directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                       "unify_low_valence_vertices()]: "
                    << "vertex has no valid outgoing halfedge " << vertex
                    << '\n';
        }

        return false;
      }

      const int prev = genDcel.halfedges[halfedge].prev;
      const int twin = genDcel.halfedges[halfedge].twin;
      const int twinNext =
          twin >= 0 && genDcel.valid_halfedge(twin)
              ? genDcel.halfedges[static_cast<std::size_t>(twin)].next
              : -1;
      const int replacementVertex =
          genDcel.valid_halfedge(prev)
              ? genDcel.halfedges[static_cast<std::size_t>(prev)].vertex
              : -1;

      if (!genDcel.valid_vertex(replacementVertex)) {
        rollback();

        if (mData.verbose) {
          directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                       "unify_low_valence_vertices()]: "
                    << "candidate " << vertex
                    << " has invalid replacement vertex\n";
        }

        return false;
      }

      const int expectedOutgoingCount = twin >= 0 ? 2 : 1;

      std::vector<int> localOutgoing;

      auto &cachedOutgoing =
          outgoingHalfedges[static_cast<std::size_t>(vertex)];

      for (const int outgoing : cachedOutgoing) {
        if (genDcel.valid_halfedge(outgoing) &&
            genDcel.halfedges[static_cast<std::size_t>(outgoing)].vertex ==
                vertex) {
          localOutgoing.push_back(outgoing);
        }
      }

      cachedOutgoing = localOutgoing;

      const bool hasHalfedge =
          std::find(localOutgoing.begin(), localOutgoing.end(), halfedge) !=
          localOutgoing.end();
      const bool hasTwinNext =
          twin < 0 ||
          std::find(localOutgoing.begin(), localOutgoing.end(), twinNext) !=
              localOutgoing.end();

      if (static_cast<int>(localOutgoing.size()) != expectedOutgoingCount ||
          !hasHalfedge || !hasTwinNext) {
        if (mData.verbose) {
          directional::diagnostic_stdout() << "[Directional::NFunctionMesher::"
                       "unify_low_valence_vertices()]: "
                    << "skipping vertex " << vertex << " with "
                    << localOutgoing.size()
                    << " current outgoing halfedges; local operation expects "
                    << expectedOutgoingCount << " and owns only halfedge "
                    << halfedge;

          if (twin >= 0) {
            directional::diagnostic_stdout() << " plus twin-next " << twinNext;
          }

          directional::diagnostic_stdout() << '\n';
        }

        continue;
      }

      if (mData.useLocalPatchPrevalidation) {
        const auto prevalidationStart = Clock::now();
        const detail::LocalPatchValidationResult prevalidation =
            validate_low_valence_local_patch(halfedge,
                                             preserveClosedGeneratedSurface);
        mData.diagnostics.localPatchPrevalidationSeconds +=
            static_cast<double>(
                std::chrono::duration_cast<std::chrono::microseconds>(
                    Clock::now() - prevalidationStart)
                    .count()) /
            1.0e6;

        if (!prevalidation.accepted) {
          record_local_patch_rejection(prevalidation.reason);
          if (mData.verbose) {
            directional::diagnostic_stdout() << "[Directional::NFunctionMesher::"
                         "unify_low_valence_vertices()]: "
                      << "prevalidation rejected vertex " << vertex
                      << " halfedge " << halfedge << " reason="
                      << detail::LocalPatchValidator::reason_name(
                             prevalidation.reason)
                      << '\n';
          }
          continue;
        }
        ++mData.diagnostics.localPatchPrevalidationAccepted;
      }

      /*
       * Fast batch operation:
       * - no whole-DCEL backup;
       * - no global representative rebuild;
       * - no global consistency check.
       *
       * The function must still perform all local topology validation before
       * mutation; Phase 05 performs the local patch validation above.
       */
      ++mData.diagnostics.lowValenceMutationsAttempted;
      if (!genDcel.unify_edges_in_place(halfedge, mData.verbose, false,
                                        false)) {
        rollback();
        return false;
      }

      /*
       * A successful low-valence operation must retire its selected
       * vertex. This replaces two full count_if() scans.
       */
      if (genDcel.valid_vertex(vertex)) {
        rollback();

        if (mData.verbose) {
          directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                       "unify_low_valence_vertices()]: "
                    << "unification did not retire vertex " << vertex << '\n';
        }

        return false;
      }

      cachedOutgoing.clear();
      outgoingHalfedges[static_cast<std::size_t>(replacementVertex)].push_back(
          halfedge);

      ++unifyCount;

#ifndef NDEBUG
      /*
       * Periodic debug validation without paying the full cost for
       * every operation.
       */
      constexpr int validationInterval = 256;

      if ((unifyCount % validationInterval) == 0) {
        if (!genDcel.rebuild_representative_halfedges(mData.verbose, true) ||
            !genDcel.check_consistency(mData.verbose, true, true, false)) {
          rollback();
          return false;
        }
      }
#endif
    }

    /*
     * One global representative repair for the completed transaction.
     */
    if (!genDcel.rebuild_representative_halfedges(mData.verbose, true)) {
      rollback();
      return false;
    }

    /*
     * Unifications may create zero-length topological edges by making a
     * halfedge and its next halfedge originate at the same vertex.
     *
     * Prune these before retwinning. retwin_halfedges() intentionally rejects
     * source == target endpoints, so running it first makes repair impossible
     * for exactly the degenerate edges this phase can create.
     */
    std::vector<int> postUnifyOrigin(genDcel.halfedges.size(), -1);

    std::vector<int> postUnifyTarget(genDcel.halfedges.size(), -1);

    for (int he = 0; he < static_cast<int>(genDcel.halfedges.size()); ++he) {
      if (!genDcel.valid_halfedge(he)) {
        continue;
      }

      const int next = genDcel.halfedges[static_cast<std::size_t>(he)].next;

      if (!genDcel.valid_halfedge(next)) {
        if (mData.verbose) {
          directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                       "unify_low_valence_vertices()]: "
                    << "halfedge " << he << " has invalid next " << next
                    << " during finalization\n";
        }

        return false;
      }

      postUnifyOrigin[static_cast<std::size_t>(he)] =
          genDcel.halfedges[static_cast<std::size_t>(he)].vertex;

      postUnifyTarget[static_cast<std::size_t>(he)] =
          genDcel.halfedges[static_cast<std::size_t>(next)].vertex;
    }

    if (!prune_remap_created_degenerates(postUnifyOrigin, postUnifyTarget)) {
      rollback();

      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "unify_low_valence_vertices()]: "
                  << "post-unification degenerate pruning failed\n";
      }

      return false;
    }

    /*
     * Vertex unification changes halfedge endpoints. Even when each local
     * operation updates its immediate neighborhood, a remote halfedge can
     * become the reverse-oriented counterpart of another halfedge.
     *
     * Rebuild twin relationships globally after degenerate cleanup, then run
     * the strict consistency check below.
     */
    ++mData.diagnostics.retwinCallCount;
    ++mData.diagnostics.retwinCallsAfterFunctionCleanup;
    const auto finalRetwinStart = Clock::now();
    const int finalRetwinned = retwin_halfedges();
    mData.diagnostics.postUnificationRetwinSeconds +=
        static_cast<double>(
            std::chrono::duration_cast<std::chrono::microseconds>(
                Clock::now() - finalRetwinStart)
                .count()) /
        1.0e6;

    if (finalRetwinned < 0) {
      rollback();

      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "unify_low_valence_vertices()]: "
                  << "final halfedge retwinning failed\n";
      }

      return false;
    }

    if (mData.verbose) {
      directional::diagnostic_stdout() << "[Directional::NFunctionMesher::"
                   "unify_low_valence_vertices()]: "
                << "final retwinning created " << finalRetwinned
                << " twin pairs\n";
    }

    /*
     * Do not reject immediately if final retwinning exposes temporary
     * boundaries. Post-unification non-simple-face pruning and boundary
     * filling may still produce a compact closed arrangement. Rejecting here
     * forces a rollback to the pre-cleanup high-degree arrangement, which is
     * what creates fan-like polygonal output.
     */

    /*
     * Removing non-simple faces can make adjacent surviving faces become
     * boundary-only. Retwinning can also expose duplicate directed edges that
     * were hidden by invalidated neighbors. Iterate until the cleanup reaches a
     * fixed point before running the strict final consistency check.
     */
    const int initialFaceCount = static_cast<int>(genDcel.faces.size());
    int totalPrunedNonSimpleFaces = 0;

    for (;;) {
      const auto nonSimplePruneStart = Clock::now();
      const int prunedNonSimpleFaces =
          prune_non_simple_faces_after_unification();
      mData.diagnostics.nonSimplePruneSeconds +=
          static_cast<double>(
              std::chrono::duration_cast<std::chrono::microseconds>(
                  Clock::now() - nonSimplePruneStart)
                  .count()) /
          1.0e6;

      if (prunedNonSimpleFaces < 0) {
        rollback();

        if (mData.verbose) {
          directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                       "unify_low_valence_vertices()]: "
                    << "post-unification non-simple face pruning failed\n";
        }

        return false;
      }

      if (prunedNonSimpleFaces == 0) {
        break;
      }

      totalPrunedNonSimpleFaces += prunedNonSimpleFaces;

      if (totalPrunedNonSimpleFaces > initialFaceCount) {
        rollback();

        if (mData.verbose) {
          directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                       "unify_low_valence_vertices()]: "
                    << "post-unification face pruning did not converge\n";
        }

        return false;
      }

      ++mData.diagnostics.retwinCallCount;
      ++mData.diagnostics.retwinCallsAfterFunctionCleanup;
      const auto postFacePruneRetwinStart = Clock::now();
      const int postFacePruneRetwinned = retwin_halfedges();
      mData.diagnostics.postUnificationRetwinSeconds +=
          static_cast<double>(
              std::chrono::duration_cast<std::chrono::microseconds>(
                  Clock::now() - postFacePruneRetwinStart)
                  .count()) /
          1.0e6;

      if (postFacePruneRetwinned < 0) {
        rollback();

        if (mData.verbose) {
          directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                       "unify_low_valence_vertices()]: "
                    << "post-face-pruning retwinning failed\n";
        }

        return false;
      }

      if (mData.verbose) {
        directional::diagnostic_stdout() << "[Directional::NFunctionMesher::"
                     "unify_low_valence_vertices()]: "
                  << "post-face-pruning pass removed "
                  << prunedNonSimpleFaces << " faces and retwinning created "
                  << postFacePruneRetwinned << " twin pairs\n";
      }

      if (preserveClosedGeneratedSurface &&
          count_valid_boundary_halfedges() != 0) {
        const auto holeFillStart = Clock::now();
        const bool filled =
            fill_generated_boundary_holes("post-unification face pruning");
        mData.diagnostics.holeFillSeconds +=
            static_cast<double>(
                std::chrono::duration_cast<std::chrono::microseconds>(
                    Clock::now() - holeFillStart)
                    .count()) /
            1.0e6;
        if (!filled) {
          return rollbackLowValencePhase(
              "post-unification face pruning opened a previously closed "
              "generated surface and boundary fill failed");
        }
      }
    }

    if (preserveClosedGeneratedSurface &&
        count_valid_boundary_halfedges() != 0) {
      const auto holeFillStart = Clock::now();
      const bool filled = fill_generated_boundary_holes("low-valence cleanup");
      mData.diagnostics.holeFillSeconds +=
          static_cast<double>(
              std::chrono::duration_cast<std::chrono::microseconds>(
                  Clock::now() - holeFillStart)
                  .count()) /
          1.0e6;
      if (!filled) {
        return rollbackLowValencePhase(
            "low-valence cleanup would leave boundary halfedges on a "
            "previously closed generated surface and boundary fill failed");
      }
    }

    if (preserveClosedGeneratedSurface && initialValidFaceComponents > 0) {
      const int finalValidFaceComponents = count_valid_face_components();

      if (finalValidFaceComponents > initialValidFaceComponents) {
        if (!prune_extra_valid_face_components(
                initialValidFaceComponents, "low-valence cleanup")) {
          return rollbackLowValencePhase(
              "low-valence cleanup split a previously connected generated "
              "surface and detached-component pruning failed");
        }

        if (count_valid_boundary_halfedges() != 0 &&
            [&]() {
              const auto holeFillStart = Clock::now();
              const bool filled = fill_generated_boundary_holes(
                  "detached-component pruning after low-valence cleanup");
              mData.diagnostics.holeFillSeconds +=
                  static_cast<double>(
                      std::chrono::duration_cast<std::chrono::microseconds>(
                          Clock::now() - holeFillStart)
                          .count()) /
                  1.0e6;
              return !filled;
            }()) {
          return rollbackLowValencePhase(
              "detached-component pruning left boundary halfedges");
        }

        const int repairedValidFaceComponents = count_valid_face_components();
        if (repairedValidFaceComponents > initialValidFaceComponents) {
          return rollbackLowValencePhase(
              "low-valence cleanup still split a previously connected "
              "generated surface after detached-component pruning");
        }
      }
    }

    if (!genDcel.check_consistency(mData.verbose, true, true, true)) {
      rollback();

      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "unify_low_valence_vertices()]: "
                  << "final post-unification consistency check failed\n";
      }

      return false;
    }

    return true;
  }

  bool finalize_clean_mesh() {
    const auto fail = [&](const char *message) -> bool {
      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::"
                     "finalize_clean_mesh()]: "
                  << message << '\n';
      }

      return false;
    };

    /*
     * Snapshot pre-compaction sizes for monotonicity validation.
     */
    const std::size_t oldVertexCount = genDcel.vertices.size();
    const std::size_t oldHalfedgeCount = genDcel.halfedges.size();
    const std::size_t oldEdgeCount = genDcel.edges.size();
    const std::size_t oldFaceCount = genDcel.faces.size();

    const std::size_t expectedVertexCount = static_cast<std::size_t>(
        std::count_if(genDcel.vertices.begin(), genDcel.vertices.end(),
                      [](const auto &entry) { return entry.valid; }));

    const std::size_t expectedHalfedgeCount = static_cast<std::size_t>(
        std::count_if(genDcel.halfedges.begin(), genDcel.halfedges.end(),
                      [](const auto &entry) { return entry.valid; }));

    const std::size_t expectedEdgeCount = static_cast<std::size_t>(
        std::count_if(genDcel.edges.begin(), genDcel.edges.end(),
                      [](const auto &entry) { return entry.valid; }));

    const std::size_t expectedFaceCount = static_cast<std::size_t>(
        std::count_if(genDcel.faces.begin(), genDcel.faces.end(),
                      [](const auto &entry) { return entry.valid; }));

    /*
     * Finalization must begin from a fully consistent state.
     */
    if (!genDcel.check_consistency(mData.verbose, true, true, true)) {
      return fail("pre-clean consistency check failed");
    }

    if (!genDcel.clean_mesh(mData.verbose)) {
      return fail("transactional DCEL compaction failed");
    }

    /*
     * Compaction must preserve exactly the valid entities that existed
     * before the operation.
     */
    if (genDcel.vertices.size() != expectedVertexCount) {
      return fail("compacted vertex count does not match valid "
                  "pre-clean vertex count");
    }

    if (genDcel.halfedges.size() != expectedHalfedgeCount) {
      return fail("compacted halfedge count does not match valid "
                  "pre-clean halfedge count");
    }

    if (genDcel.edges.size() != expectedEdgeCount) {
      return fail("compacted edge count does not match valid "
                  "pre-clean edge count");
    }

    if (genDcel.faces.size() != expectedFaceCount) {
      return fail("compacted face count does not match valid "
                  "pre-clean face count");
    }

    /*
     * Compaction can only preserve or reduce container sizes.
     */
    if (genDcel.vertices.size() > oldVertexCount ||
        genDcel.halfedges.size() > oldHalfedgeCount ||
        genDcel.edges.size() > oldEdgeCount ||
        genDcel.faces.size() > oldFaceCount) {
      return fail("compaction unexpectedly increased an entity count");
    }

    /*
     * No invalid records may remain after compaction.
     */
    if (!std::all_of(genDcel.vertices.begin(), genDcel.vertices.end(),
                     [](const auto &entry) { return entry.valid; })) {
      return fail("invalid vertex survived compaction");
    }

    if (!std::all_of(genDcel.halfedges.begin(), genDcel.halfedges.end(),
                     [](const auto &entry) { return entry.valid; })) {
      return fail("invalid halfedge survived compaction");
    }

    if (!std::all_of(genDcel.edges.begin(), genDcel.edges.end(),
                     [](const auto &entry) { return entry.valid; })) {
      return fail("invalid edge survived compaction");
    }

    if (!std::all_of(genDcel.faces.begin(), genDcel.faces.end(),
                     [](const auto &entry) { return entry.valid; })) {
      return fail("invalid face survived compaction");
    }

    /*
     * Verify dense IDs after compaction.
     */
    for (int index = 0; index < static_cast<int>(genDcel.vertices.size());
         ++index) {
      if (genDcel.vertices[index].ID != index) {
        return fail("vertex IDs are not dense after compaction");
      }
    }

    for (int index = 0; index < static_cast<int>(genDcel.halfedges.size());
         ++index) {
      if (genDcel.halfedges[index].ID != index) {
        return fail("halfedge IDs are not dense after compaction");
      }
    }

    for (int index = 0; index < static_cast<int>(genDcel.edges.size());
         ++index) {
      if (genDcel.edges[index].ID != index) {
        return fail("edge IDs are not dense after compaction");
      }
    }

    for (int index = 0; index < static_cast<int>(genDcel.faces.size());
         ++index) {
      if (genDcel.faces[index].ID != index) {
        return fail("face IDs are not dense after compaction");
      }
    }

    /*
     * Final independent topology validation.
     *
     * clean_mesh() already validates its candidate before commit. Keeping
     * this second check verifies the committed object itself and protects
     * against future changes to clean_mesh().
     */
    if (!genDcel.check_consistency(mData.verbose, true, true, true)) {
      return fail("post-clean consistency check failed");
    }

    if (mData.verbose) {
      directional::diagnostic_stdout() << "[Directional::NFunctionMesher::"
                   "finalize_clean_mesh()]: "
                << "compaction validated successfully: "
                << genDcel.vertices.size() << " vertices, "
                << genDcel.halfedges.size() << " halfedges, "
                << genDcel.edges.size() << " edges, " << genDcel.faces.size()
                << " faces\n";
    }

    return true;
  }

  bool simplify_mesh() {
    // unifying vertices which are similar

    using namespace std;
    using namespace Eigen;
    using Clock = std::chrono::high_resolution_clock;

    SimplifyScratch scratch;

    const auto simplifyStart = Clock::now();
    auto phaseStart = simplifyStart;
    const auto logPhase = [&](const char *label) {
      const auto now = Clock::now();
      const auto phaseSeconds =
          static_cast<double>(
              std::chrono::duration_cast<std::chrono::microseconds>(
                  now - phaseStart)
                  .count()) /
          1e+6;
      const auto totalSeconds =
          static_cast<double>(
              std::chrono::duration_cast<std::chrono::microseconds>(
                  now - simplifyStart)
                  .count()) /
          1e+6;
      if (mData.verbose) {
        directional::diagnostic_stdout() << "[Directional::NFunctionMesher::simplify_mesh()]: "
                  << label << " completed in " << phaseSeconds << " s (total "
                  << totalSeconds << " s)" << std::endl;
      }
      phaseStart = now;
      return phaseSeconds;
    };
    const auto reportSimplifyProgress =
        [&](const std::size_t completed, const char *task) {
          report_progress(mData.progress, completed, std::size_t{100}, task);
        };

    reportSimplifyProgress(82, "Checking generated mesh consistency");
    mData.diagnostics.verticesBeforeSimplification = genDcel.vertices.size();
    mData.diagnostics.facesBeforeSimplification = genDcel.faces.size();
    mData.diagnostics.halfedgesBeforeSimplification =
        genDcel.halfedges.size();

    if (!run_initial_consistency_check()) {
      return false;
    }
    mData.diagnostics.initialConsistencySeconds +=
        logPhase("Initial consistency check");
    reportSimplifyProgress(83, "Scanning original halfedge range");

    scan_original_halfedge_range(scratch);
    mData.diagnostics.boundaryScanSeconds +=
        logPhase("Original halfedge range scan");
    reportSimplifyProgress(84, "Visiting mesh boundary seeds");

    if (!visit_boundary_seeds(scratch)) {
      return false;
    }
    mData.diagnostics.boundaryScanSeconds +=
        logPhase("Boundary visitation sweep");
    reportSimplifyProgress(85, "Collecting boundary strips");

    if (!collect_boundary_strips(scratch)) {
      return false;
    }
    mData.diagnostics.boundaryStripSeconds +=
        logPhase("Boundary strip collection");
    reportSimplifyProgress(86, "Building boundary vertex sets");

    build_boundary_vertex_sets(scratch);
    mData.diagnostics.boundaryStripSeconds +=
        logPhase("Boundary vertex set build");
    reportSimplifyProgress(87, "Matching boundary vertices");

    if (!build_vertex_matches(scratch)) {
      return false;
    }
    mData.diagnostics.vertexMatchSeconds += logPhase("Vertex match build");
    reportSimplifyProgress(88, "Computing vertex representatives");

    /*
     * Find connected components of matched vertices and assign one
     * representative to every component.
     */
    scan_vertex_match_distance(scratch);
    mData.diagnostics.vertexMatchSeconds +=
        logPhase("Vertex match distance scan");

    const int NumNewVertices = compute_vertex_representatives(scratch);
    mData.diagnostics.representativeBuildSeconds +=
        logPhase("Connected components");
    reportSimplifyProgress(89, "Rebuilding simplified vertex topology");

    if (!genDcel.check_consistency(mData.verbose, false, false, false)) {
      return false;
    }
    logPhase("Post-components consistency check");

    rebuild_vertex_table(NumNewVertices);
    mData.diagnostics.representativeBuildSeconds +=
        logPhase("Vertex representative rebuild");

    std::vector<int> preRemapOrigin(genDcel.halfedges.size(), -1);

    std::vector<int> preRemapTarget(genDcel.halfedges.size(), -1);

    remap_halfedge_vertices(preRemapOrigin, preRemapTarget);
    mData.diagnostics.halfedgeRemapSeconds +=
        logPhase("Halfedge vertex remap");
    reportSimplifyProgress(90, "Pruning remap-created degenerates");

    if (!prune_remap_created_degenerates(preRemapOrigin, preRemapTarget)) {
      return false;
    }
    mData.diagnostics.degeneratePruneSeconds +=
        logPhase("Remap-created degenerate pruning");

    if (!genDcel.check_consistency(mData.verbose, true, false, false)) {
      return false;
    }
    logPhase("Post-remap pre-twinning consistency check");
    reportSimplifyProgress(91, "Retwinning simplified halfedges");

    ++mData.diagnostics.retwinCallCount;
    ++mData.diagnostics.retwinCallsBeforeFunctionCleanup;
    const int retwinned = retwin_halfedges();

    if (retwinned < 0) {
      return false;
    }

    if (mData.verbose) {
      directional::diagnostic_stdout() << "[Directional::NFunctionMesher::simplify_mesh()]: "
                << "retwinned " << retwinned << " halfedge pairs\n";
    }
    mData.diagnostics.retwinnedPairCount +=
        static_cast<std::size_t>(retwinned);
    mData.diagnostics.retwinSeconds += logPhase("Halfedge twinning");

    /*
     * Twinning must be complete and consistent before inspecting the
     * function skeleton. The dangling-edge pruning pass relies on valid
     * twin relationships to update both directions of each function edge.
     */
    if (!genDcel.check_consistency(mData.verbose, true, true, true)) {
      return false;
    }
    logPhase("Post-twinning consistency check");
    if (mData.useFunctionSkeletonCleanup) {
      reportSimplifyProgress(92, "Planning function skeleton cleanup");

      FunctionSkeleton skeleton =
          detail::FunctionSkeletonBuilder::build(genDcel);
      mData.diagnostics.functionSkeletonNodeCount = skeleton.nodes.size();
      mData.diagnostics.functionSkeletonEdgeCount = skeleton.edges.size();
      mData.diagnostics.functionSkeletonRawFunctionEdgeCount =
          skeleton.rawFunctionEdgeCount;
      mData.diagnostics.functionSkeletonAverageHalfedgesPerEdge =
          skeleton.averageHalfedgesPerSkeletonEdge();
      mData.diagnostics.functionSkeletonMatchesConnectivity =
          skeleton.matchesFunctionConnectivity;
      mData.diagnostics.functionSkeletonBuildSeconds +=
          logPhase("Function skeleton build");
      if (!skeleton.matchesFunctionConnectivity) {
        if (mData.verbose) {
          directional::diagnostic_stderr() << "[Directional::NFunctionMesher::simplify_mesh()]: "
                    << "function skeleton failed connectivity validation\n";
        }
        return false;
      }

      /*
       * Move safe graph-cleanup decisions onto the skeleton edit plan. The
       * accepted Phase 04 operation is metadata-only: clear isFunction on
       * dangling skeleton chains in one grouped transaction before region
       * classification.
       */
      FunctionSkeletonEditPlan skeletonEditPlan =
          detail::FunctionSkeletonSimplifier::plan_safe_cleanup(skeleton);
      mData.diagnostics.functionSkeletonEditsPlanned =
          skeletonEditPlan.plannedEdits;
      mData.diagnostics.functionSkeletonSimplificationSeconds +=
          logPhase("Function skeleton simplification plan");

      if (!apply_function_skeleton_edit_plan(skeletonEditPlan)) {
        if (mData.verbose) {
          directional::diagnostic_stderr() << "[Directional::NFunctionMesher::simplify_mesh()]: "
                    << "function skeleton edit-plan application failed\n";
        }
        return false;
      }
      mData.diagnostics.functionSkeletonEditsApplied =
          skeletonEditPlan.appliedEdits;
      mData.diagnostics.functionSkeletonEditsRejected =
          skeletonEditPlan.rejectedEdits;
      mData.diagnostics.functionSkeletonEditPlanApplicationSeconds +=
          logPhase("Function skeleton edit-plan application");

      skeleton = detail::FunctionSkeletonBuilder::build(genDcel);
      mData.diagnostics.functionSkeletonNodeCount = skeleton.nodes.size();
      mData.diagnostics.functionSkeletonEdgeCount = skeleton.edges.size();
      mData.diagnostics.functionSkeletonRawFunctionEdgeCount =
          skeleton.rawFunctionEdgeCount;
      mData.diagnostics.functionSkeletonAverageHalfedgesPerEdge =
          skeleton.averageHalfedgesPerSkeletonEdge();
      mData.diagnostics.functionSkeletonMatchesConnectivity =
          skeleton.matchesFunctionConnectivity;
      mData.diagnostics.functionSkeletonBuildSeconds +=
          logPhase("Function skeleton validation build");
      if (!skeleton.matchesFunctionConnectivity) {
        if (mData.verbose) {
          directional::diagnostic_stderr() << "[Directional::NFunctionMesher::simplify_mesh()]: "
                    << "function skeleton failed post-application validation\n";
        }
        return false;
      }
    } else {
      reportSimplifyProgress(92, "Pruning dangling function edges");
      if (!prune_dangling_interior_function_edges()) {
        if (mData.verbose) {
          directional::diagnostic_stderr() << "[Directional::NFunctionMesher::simplify_mesh()]: "
                    << "dangling interior function-edge pruning failed\n";
        }
        return false;
      }
      mData.diagnostics.danglingFunctionPruneSeconds +=
          logPhase("Legacy dangling function-edge pruning");

      if (!genDcel.check_consistency(mData.verbose, true, true, true)) {
        if (mData.verbose) {
          directional::diagnostic_stderr() << "[Directional::NFunctionMesher::simplify_mesh()]: "
                    << "consistency check failed after legacy dangling "
                       "function-edge pruning\n";
        }
        return false;
      }
      logPhase("Post-legacy-dangling-pruning consistency check");
    }
    reportSimplifyProgress(93, "Classifying and realigning mesh regions");

    if (!classify_triangle_regions(scratch)) {
      return false;
    }
    mData.diagnostics.regionClassificationSeconds +=
        logPhase("Triangle component classification");

    if (!realign_hex_halfedges(scratch)) {
      return false;
    }
    mData.diagnostics.faceRealignmentSeconds +=
        logPhase("Hex halfedge realignment");

    invalidate_triangle_regions(scratch);
    mData.diagnostics.faceRealignmentSeconds +=
        logPhase("Triangle invalidation");

    if (!realign_faces()) {
      return false;
    }
    mData.diagnostics.faceRealignmentSeconds += logPhase("Face realignment");
    reportSimplifyProgress(94, "Pruning low-quality generated faces");

    /*
     * The generated arrangement should stay closed when it is closed before
     * local cleanup. Some thin regions can make pruning/unification delete
     * faces which only serve to repair non-simple intermediate topology. If
     * that creates boundary halfedges, prefer the conservative pre-cleanup
     * arrangement over an output mesh with holes.
     */
    const FunctionDCEL topologyCleanupBackupDcel = genDcel;
    const bool preserveClosedTopologyCleanup =
        count_valid_boundary_halfedges() == 0;

    bool skipLowValenceCleanup = false;

    const auto rollbackTopologyCleanup = [&](const char *reason) {
      genDcel = topologyCleanupBackupDcel;
      skipLowValenceCleanup = true;
      ++mData.diagnostics.cleanupRollbacks;

      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::simplify_mesh()]: "
                  << reason
                  << "; rolled back generated-arrangement cleanup to "
                     "preserve closed topology\n";
      }
    };

    if (!prune_low_quality_faces_and_count_valence(scratch)) {
      return false;
    }
    mData.diagnostics.lowQualityFacePruneSeconds +=
        logPhase("Low-quality face pruning");

    /*
     * Low-quality face pruning can temporarily expose boundary halfedges which
     * are repaired by the subsequent low-valence cleanup/retwinning phase. Do
     * not roll back here, or the output keeps the pre-cleanup arrangement and
     * the final quad conversion turns large polygon/triangle regions into a
     * fan-like all-quad mesh. Closedness is enforced after low-valence cleanup
     * instead, where newly opened holes can be filled or the phase can be
     * rolled back.
     */

    if (!genDcel.check_consistency(mData.verbose, true, true, true)) {
      return false;
    }
    logPhase("Post-pruning consistency check");

    int unifyCount = 0;

    if (!skipLowValenceCleanup) {
      reportSimplifyProgress(94, "Unifying low-valence mesh vertices");

      if (!unify_low_valence_vertices(scratch, unifyCount,
                                      preserveClosedTopologyCleanup)) {
        return false;
      }
      mData.diagnostics.lowValenceOperationsAccepted +=
          static_cast<std::size_t>(std::max(unifyCount, 0));
      if (mData.diagnostics.lowValenceCandidatesConsidered >=
          mData.diagnostics.lowValenceOperationsAccepted) {
        mData.diagnostics.lowValenceOperationsRejected =
            mData.diagnostics.lowValenceCandidatesConsidered -
            mData.diagnostics.lowValenceOperationsAccepted;
      }

      if (preserveClosedTopologyCleanup &&
          count_valid_boundary_halfedges() != 0) {
        if (unifyCount <= 0) {
          rollbackTopologyCleanup(
              "low-valence cleanup was rejected and low-quality pruning left "
              "boundary halfedges on a previously closed generated surface");
          unifyCount = 0;
        } else {
          const auto holeFillStart = Clock::now();
          const bool filled = fill_generated_boundary_holes(
              "accepted generated-arrangement cleanup");
          mData.diagnostics.holeFillSeconds +=
              static_cast<double>(
                  std::chrono::duration_cast<std::chrono::microseconds>(
                      Clock::now() - holeFillStart)
                      .count()) /
              1.0e6;
          if (!filled) {
          rollbackTopologyCleanup(
              "accepted low-valence cleanup left boundary halfedges on a "
              "previously closed generated surface and boundary fill failed");
          unifyCount = 0;
          }
        }
      }
    }

    if (mData.verbose) {
      directional::diagnostic_stdout() << "[Directional::NFunctionMesher::simplify_mesh()]: "
                << "Low-valence edge unification finished after " << unifyCount
                << " operations\n";
    }
    mData.diagnostics.lowValenceUnificationSeconds +=
        logPhase("Low-valence edge unification and validation");
    if (mData.useLocalPatchQuadrangulationFallback) {
      reportSimplifyProgress(95, "Evaluating local patch quadrangulation fallback");
      try_local_patch_quadrangulation_fallback("post-low-valence cleanup");
      logPhase("Local patch quadrangulation fallback");
    }
    reportSimplifyProgress(95, "Finalizing simplified mesh topology");

    /*
     * Remove invalidated topology and perform the final consistency
     * validation.
     */
    if (!finalize_clean_mesh()) {
      return false;
    }
    mData.diagnostics.finalCleanSeconds += logPhase("DCEL clean_mesh");

    if (mData.simplificationBackend == MesherSimplificationBackend::TriFlowDCEL) {
      reportSimplifyProgress(96, "Running experimental TriFlow DCEL simplification");
      if (!run_triflow_dcel_simplification()) {
        return false;
      }
      mData.diagnostics.triFlowSeconds +=
          logPhase("Experimental TriFlow DCEL simplification");
    }

    logPhase("Final consistency check");
    mData.diagnostics.simplifyTotalSeconds =
        static_cast<double>(
            std::chrono::duration_cast<std::chrono::microseconds>(
                Clock::now() - simplifyStart)
                .count()) /
        1.0e6;
    mData.diagnostics.verticesAfterSimplification = genDcel.vertices.size();
    mData.diagnostics.facesAfterSimplification = genDcel.faces.size();
    mData.diagnostics.halfedgesAfterSimplification =
        genDcel.halfedges.size();

    return true;
  }

  bool run_triflow_dcel_simplification() {
    TriFlowSimplificationDCELOptions options;
    options.targetVertexCount = -1;
    options.targetVertexRatio = std::clamp(mData.triFlowDcelTargetVertexRatio,
                                           1e-6, 1.0);
    options.targetFaceCount = -1;
    options.targetFaceRatio = std::clamp(mData.triFlowDcelTargetFaceRatio,
                                         1e-6, 1.0);
    options.topologyWeight = std::max(0.0, mData.triFlowDcelTopologyWeight);
    options.preserveBoundary = true;
    options.preserveFunctionEdges = mData.triFlowDcelPreserveFunctionEdges;
    options.preserveOriginalBoundaryEdges =
        mData.triFlowDcelPreserveOriginalBoundaryEdges;
    options.rejectFaceFlips = true;
    options.requireConsistentTwins = true;
    options.validateAfterEachCollapse = false;
    options.compactAfter = true;
    options.verbose = mData.verbose;

    const TriFlowSimplificationDCELResult result =
        tri_flow_simplify_dcel(genDcel, options);

    if (mData.verbose) {
      directional::diagnostic_stdout() << "[Directional::NFunctionMesher::"
                   "run_triflow_dcel_simplification()]: "
                << "success=" << result.success
                << " vertices " << result.initialValidVertices << " -> "
                << result.finalValidVertices << ", faces "
                << result.initialValidFaces << " -> "
                << result.finalValidFaces << ", collapsedEdges="
                << result.collapsedEdges << ", rejectedCandidates="
                << result.rejectedCandidates << std::endl;
    }

    return result.success;
  }

  void RemoveDegree2Faces();

  /*void Allocate(int NumofVertices, int NumofFaces, int NumofHEdges)
   {
   Vertices.resize(NumofVertices);
   faces.resize(NumofFaces);
   Halfedges.resize(NumofHEdges);
   }*/

  /*void init(const TriMesh& origMesh,
   const Eigen::MatrixXd& cutV,
   const Eigen::MatrixXi& cutF,
   const Eigen::VectorXd& vertexNFunction,
   const int N,
   const Eigen::SparseMatrix<double>& vertexToCornerMat,
   const Eigen::SparseMatrix<int>& exactVertexToCornerMat,
   const Eigen::VectorXi& integerVars,
   const unsigned long resolution=1e7)*/
  void init(const unsigned long resolution = 10000000UL) {
    using namespace std;
    using namespace Eigen;

    // ============================================================
    // 1. Validate input dimensions
    // ============================================================

    if (resolution == 0UL) {
      throw std::invalid_argument(
          "NFunctionMesher::init(): resolution must be nonzero");
    }

    if (mData.N <= 0) {
      throw std::runtime_error(
          "NFunctionMesher::init(): function count N must be positive");
    }

    const Eigen::Index sourceVariableCount = mData.vertexNFunction.size();

    if (sourceVariableCount <= 0) {
      throw std::runtime_error(
          "NFunctionMesher::init(): vertexNFunction is empty");
    }

    if (mData.orig2CutMat.cols() != sourceVariableCount) {
      throw std::runtime_error(
          "NFunctionMesher::init(): orig2CutMat column count does not "
          "match vertexNFunction size");
    }

    if (mData.exactOrig2CutMat.cols() != sourceVariableCount) {
      throw std::runtime_error(
          "NFunctionMesher::init(): exactOrig2CutMat column count does "
          "not match vertexNFunction size");
    }

    if (mData.orig2CutMat.rows() != mData.exactOrig2CutMat.rows()) {
      throw std::runtime_error(
          "NFunctionMesher::init(): floating and exact cut matrices "
          "have different row counts");
    }

    if (mData.orig2CutMat.rows() % mData.N != 0) {
      throw std::runtime_error(
          "NFunctionMesher::init(): cut-function row count is not "
          "divisible by N");
    }

    const int faceCount = static_cast<int>(origMesh.F.rows());

    if (mData.cutF.rows() != faceCount || mData.cutF.cols() != 3) {
      throw std::runtime_error(
          "NFunctionMesher::init(): cutF does not match the original "
          "triangle count");
    }

    if (origMesh.dcel.faces.size() < static_cast<std::size_t>(faceCount)) {
      throw std::runtime_error(
          "NFunctionMesher::init(): original DCEL has fewer faces "
          "than origMesh.F");
    }

    const double tolerance = 1.0 / static_cast<double>(resolution);

    if (!std::isfinite(tolerance) || tolerance <= 0.0) {
      throw std::runtime_error(
          "NFunctionMesher::init(): invalid rationalization tolerance");
    }

    // ============================================================
    // 2. Verify floating and exact cut matrices are equivalent
    // ============================================================

    double maximumMatrixDifference = 0.0;

    std::size_t floatingOnlyNonzeroCount = 0;
    std::size_t exactOnlyNonzeroCount = 0;

    for (int outer = 0; outer < mData.orig2CutMat.outerSize(); ++outer) {
      for (Eigen::SparseMatrix<double>::InnerIterator entry(mData.orig2CutMat,
                                                            outer);
           entry; ++entry) {
        const int row = static_cast<int>(entry.row());

        const int column = static_cast<int>(entry.col());

        const int exactCoefficient = mData.exactOrig2CutMat.coeff(row, column);

        if (entry.value() != 0.0 && exactCoefficient == 0) {
          ++floatingOnlyNonzeroCount;
        }

        const double difference =
            std::abs(entry.value() - static_cast<double>(exactCoefficient));

        if (difference > maximumMatrixDifference) {
          maximumMatrixDifference = difference;
        }
      }
    }

    for (int outer = 0; outer < mData.exactOrig2CutMat.outerSize(); ++outer) {
      for (Eigen::SparseMatrix<int>::InnerIterator entry(mData.exactOrig2CutMat,
                                                         outer);
           entry; ++entry) {
        const int row = static_cast<int>(entry.row());

        const int column = static_cast<int>(entry.col());

        const double floatingCoefficient = mData.orig2CutMat.coeff(row, column);

        if (entry.value() != 0 && floatingCoefficient == 0.0) {
          ++exactOnlyNonzeroCount;
        }

        const double difference =
            std::abs(floatingCoefficient - static_cast<double>(entry.value()));

        if (difference > maximumMatrixDifference) {
          maximumMatrixDifference = difference;
        }
      }
    }

    if (maximumMatrixDifference != 0.0 || floatingOnlyNonzeroCount != 0 ||
        exactOnlyNonzeroCount != 0) {
      throw std::runtime_error(
          "NFunctionMesher::init(): floating and exact cut matrices "
          "do not encode the same transformation");
    }

    // ============================================================
    // 3. Inspect integer variables without modifying the solution
    // ============================================================

    double maximumIntegerResidual = 0.0;
    int maximumIntegerResidualIndex = -1;

    std::vector<unsigned char> integerVariableSeen(
        static_cast<std::size_t>(sourceVariableCount),
        static_cast<unsigned char>(0));

    for (int entryIndex = 0; entryIndex < mData.integerVars.size();
         ++entryIndex) {
      const int variableIndex = mData.integerVars(entryIndex);

      if (variableIndex < 0 || variableIndex >= sourceVariableCount) {
        throw std::runtime_error(
            "NFunctionMesher::init(): integer variable index is "
            "out of range");
      }

      unsigned char &seen =
          integerVariableSeen[static_cast<std::size_t>(variableIndex)];

      if (seen != 0) {
        continue;
      }

      seen = 1;
      const double value = mData.vertexNFunction(variableIndex);

      if (!std::isfinite(value)) {
        throw std::runtime_error(
            "NFunctionMesher::init(): integer variable contains a "
            "non-finite value");
      }

      const double nearestInteger = std::round(value);

      const double residual = std::abs(value - nearestInteger);

      if (residual > maximumIntegerResidual) {
        maximumIntegerResidual = residual;

        maximumIntegerResidualIndex = variableIndex;
      }
    }

    if (maximumIntegerResidual > 0.25) {
      directional::diagnostic_stderr() << "[Directional::NFunctionMesher::init()]: "
                << "WARNING: final integer-variable residual is large ("
                << maximumIntegerResidual << " at variable "
                << maximumIntegerResidualIndex
                << "). Values are preserved exactly as supplied; no "
                   "post-solve rounding is applied.\n";
    }

    // ============================================================
    // 4. Rationalize the final solved vector uniformly
    // ============================================================

    Eigen::VectorXd quantizedVertexNFunction(sourceVariableCount);

    std::vector<ENumber> exactVertexNFunction(
        static_cast<std::size_t>(sourceVariableCount));

    double maximumSourceRationalizationError = 0.0;

    for (Eigen::Index variableIndex = 0; variableIndex < sourceVariableCount;
         ++variableIndex) {
      const double originalValue = mData.vertexNFunction(variableIndex);

      if (!std::isfinite(originalValue)) {
        throw std::runtime_error(
            "NFunctionMesher::init(): vertexNFunction contains a "
            "non-finite value");
      }

      const ENumber exactValue(originalValue, tolerance);

      const double rationalizedValue =
          static_cast<double>(exactValue.to_double());

      if (!std::isfinite(rationalizedValue)) {
        throw std::runtime_error(
            "NFunctionMesher::init(): rationalization produced a "
            "non-finite value");
      }

      exactVertexNFunction[static_cast<std::size_t>(variableIndex)] =
          exactValue;

      quantizedVertexNFunction(variableIndex) = rationalizedValue;

      const double error = std::abs(rationalizedValue - originalValue);

      if (error > maximumSourceRationalizationError) {
        maximumSourceRationalizationError = error;
      }
    }

    if (maximumSourceRationalizationError > 2.0 * tolerance) {
      directional::diagnostic_stderr() << "[Directional::NFunctionMesher::init()]: "
                << "WARNING: source rationalization error "
                << maximumSourceRationalizationError
                << " exceeds twice the requested tolerance " << tolerance
                << '\n';
    }

    // ============================================================
    // 5. Apply equivalent floating and exact cut transformations
    // ============================================================

    const Eigen::VectorXd cutNFunctionVec =
        mData.orig2CutMat * quantizedVertexNFunction;

    std::vector<ENumber> exactCutNFunctionVec;

    exactSparseMult(mData.exactOrig2CutMat, exactVertexNFunction,
                    exactCutNFunctionVec);

    if (exactCutNFunctionVec.size() !=
        static_cast<std::size_t>(cutNFunctionVec.size())) {
      throw std::runtime_error(
          "NFunctionMesher::init(): exact cut-function result has "
          "an unexpected size");
    }

    if (cutNFunctionVec.size() != mData.orig2CutMat.rows()) {
      throw std::runtime_error(
          "NFunctionMesher::init(): floating cut-function result has "
          "an unexpected size");
    }

    double maximumCutError = 0.0;

    for (Eigen::Index index = 0; index < cutNFunctionVec.size(); ++index) {
      const double exactValue = static_cast<double>(
          exactCutNFunctionVec[static_cast<std::size_t>(index)].to_double());

      const double floatingValue = cutNFunctionVec(index);

      if (!std::isfinite(exactValue) || !std::isfinite(floatingValue)) {
        throw std::runtime_error(
            "NFunctionMesher::init(): cut-function transformation "
            "produced a non-finite value");
      }

      const double error = std::abs(exactValue - floatingValue);

      if (error > maximumCutError) {
        maximumCutError = error;
      }
    }

    const double expectedCutError = std::max(
        1.0e-10,
        32.0 * std::numeric_limits<double>::epsilon() *
            std::max(1.0, quantizedVertexNFunction.cwiseAbs().maxCoeff()));

    if (maximumCutError > expectedCutError) {
      directional::diagnostic_stderr() << "[Directional::NFunctionMesher::init()]: "
                << "WARNING: floating and exact cut transformations "
                << "disagree by " << maximumCutError
                << " (expected approximately <= " << expectedCutError << ")\n";
    }

    // ============================================================
    // 6. Validate cutF indices
    // ============================================================

    const int cutVertexCount =
        static_cast<int>(cutNFunctionVec.size() / mData.N);

    int minimumCutVertex = std::numeric_limits<int>::max();

    int maximumCutVertex = -1;

    std::vector<unsigned char> cutVertexUsed(
        static_cast<std::size_t>(cutVertexCount),
        static_cast<unsigned char>(0));

    for (int face = 0; face < faceCount; ++face) {
      for (int corner = 0; corner < 3; ++corner) {
        const int cutVertex = mData.cutF(face, corner);

        if (cutVertex < 0 || cutVertex >= cutVertexCount) {
          throw std::runtime_error(
              "NFunctionMesher::init(): cutF contains an out-of-range "
              "cut-vertex index");
        }

        minimumCutVertex = std::min(minimumCutVertex, cutVertex);

        maximumCutVertex = std::max(maximumCutVertex, cutVertex);

        unsigned char &used =
            cutVertexUsed[static_cast<std::size_t>(cutVertex)];

        if (used == 0) {
          used = 1;
        }
      }
    }

    // ============================================================
    // 7. Populate per-face floating and exact functions
    // ============================================================

    exactNFunction.clear();

    exactNFunction.resize(static_cast<std::size_t>(faceCount));

    NFunction.resize(faceCount, 3 * mData.N);

    for (int face = 0; face < faceCount; ++face) {
      std::vector<ENumber> &faceExactFunction =
          exactNFunction[static_cast<std::size_t>(face)];

      faceExactFunction.resize(static_cast<std::size_t>(3 * mData.N));

      for (int corner = 0; corner < 3; ++corner) {
        const int cutVertex = mData.cutF(face, corner);

        const Eigen::Index sourceOffset = static_cast<Eigen::Index>(mData.N) *
                                          static_cast<Eigen::Index>(cutVertex);

        if (sourceOffset < 0 ||
            sourceOffset + mData.N > cutNFunctionVec.size()) {
          throw std::runtime_error(
              "NFunctionMesher::init(): cut-function lookup is "
              "out of range");
        }

        NFunction.block(face, mData.N * corner, 1, mData.N) =
            cutNFunctionVec.segment(sourceOffset, mData.N).transpose();

        for (int function = 0; function < mData.N; ++function) {
          const std::size_t faceFunctionIndex =
              static_cast<std::size_t>(corner * mData.N + function);

          const std::size_t cutFunctionIndex =
              static_cast<std::size_t>(sourceOffset + function);

          faceExactFunction[faceFunctionIndex] =
              exactCutNFunctionVec[cutFunctionIndex];
        }
      }
    }

    // ============================================================
    // 8. Verify stored per-face values
    // ============================================================

    double maximumStoredFaceError = 0.0;

    for (int face = 0; face < faceCount; ++face) {
      const std::vector<ENumber> &faceExactFunction =
          exactNFunction[static_cast<std::size_t>(face)];

      for (int corner = 0; corner < 3; ++corner) {
        for (int function = 0; function < mData.N; ++function) {
          const int localIndex = corner * mData.N + function;

          const double exactValue = static_cast<double>(
              faceExactFunction[static_cast<std::size_t>(localIndex)]
                  .to_double());

          const double floatingValue = NFunction(face, localIndex);

          const double error = std::abs(exactValue - floatingValue);

          if (error > maximumStoredFaceError) {
            maximumStoredFaceError = error;
          }
        }
      }
    }

    // ============================================================
    // 9. Transport-aware global seam validation
    // ============================================================

    if (mData.N != 2) {
      if (mData.verbose) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::init()]: "
                  << "skipping quarter-turn seam validation because N="
                  << mData.N
                  << "; validator currently expects exactly two functions\n";
      }

      return;
    }

    using ExactUV = std::array<ENumber, 2>;

    const auto rotateParameterPair = [](const ExactUV &value,
                                        const int rotation) -> ExactUV {
      const ENumber zero(0);

      const ENumber &u = value[0];

      const ENumber &v = value[1];

      switch ((rotation % 4 + 4) % 4) {
      case 0:
        return {u, v};

      case 1:
        return {zero - v, u};

      case 2:
        return {zero - u, zero - v};

      case 3:
        return {v, zero - u};

      default:
        throw std::runtime_error(
            "NFunctionMesher::init(): invalid seam rotation");
      }
    };

    const auto findLocalEdge = [&](const int faceIndex,
                                   const int searchedHalfedge) -> int {
      if (faceIndex < 0 || faceIndex >= faceCount) {
        return -1;
      }

      int currentHalfedge =
          origMesh.dcel.faces[static_cast<std::size_t>(faceIndex)].halfedge;

      for (int corner = 0; corner < 3; ++corner) {
        if (currentHalfedge == searchedHalfedge) {
          return corner;
        }

        if (!origMesh.dcel.valid_halfedge(currentHalfedge)) {
          return -1;
        }

        currentHalfedge = origMesh.dcel.halfedges[currentHalfedge].next;
      }

      return -1;
    };

    /** @brief Candidate seam connection considered during generated mesh stitching. */
    struct SeamCandidate {
      int rotation = -1;

      double endpointMismatch = std::numeric_limits<double>::infinity();

      double integerResidual = std::numeric_limits<double>::infinity();

      double startOffsetU = 0.0;
      double startOffsetV = 0.0;
      double endOffsetU = 0.0;
      double endOffsetV = 0.0;
    };

    const double seamTolerance = std::max(1.0e-9, 8.0 * tolerance);

    std::size_t invalidTransportCount = 0;

    double maximumBestEndpointMismatch = 0.0;

    double maximumBestIntegerResidual = 0.0;

    for (int halfedgeIndex = 0;
         halfedgeIndex < static_cast<int>(origMesh.dcel.halfedges.size());
         ++halfedgeIndex) {
      if (!origMesh.dcel.valid_halfedge(halfedgeIndex)) {
        continue;
      }

      const auto &halfedge = origMesh.dcel.halfedges[halfedgeIndex];

      const int twin = halfedge.twin;

      if (twin < 0 || !origMesh.dcel.valid_halfedge(twin)) {
        continue;
      }

      if (halfedgeIndex > twin) {
        continue;
      }

      const int firstFace = halfedge.face;

      const int secondFace = origMesh.dcel.halfedges[twin].face;

      if (firstFace < 0 || secondFace < 0 || firstFace >= faceCount ||
          secondFace >= faceCount) {
        continue;
      }

      const int firstLocalEdge = findLocalEdge(firstFace, halfedgeIndex);

      const int secondLocalEdge = findLocalEdge(secondFace, twin);

      if (firstLocalEdge < 0 || secondLocalEdge < 0) {
        throw std::runtime_error("NFunctionMesher::init(): failed to locate an "
                                 "interior halfedge in its incident face");
      }

      const int firstStartCorner = firstLocalEdge;

      const int firstEndCorner = (firstLocalEdge + 1) % 3;

      /*
       * The twin has opposite edge direction, so reverse its corner order.
       */
      const int secondStartCorner = (secondLocalEdge + 1) % 3;

      const int secondEndCorner = secondLocalEdge;

      const ExactUV firstStart = {
          exactNFunction[static_cast<std::size_t>(firstFace)]
                        [static_cast<std::size_t>(firstStartCorner * mData.N)],
          exactNFunction[static_cast<std::size_t>(firstFace)]
                        [static_cast<std::size_t>(firstStartCorner * mData.N +
                                                  1)]};

      const ExactUV firstEnd = {
          exactNFunction[static_cast<std::size_t>(firstFace)]
                        [static_cast<std::size_t>(firstEndCorner * mData.N)],
          exactNFunction[static_cast<std::size_t>(firstFace)]
                        [static_cast<std::size_t>(firstEndCorner * mData.N +
                                                  1)]};

      const ExactUV secondStart = {
          exactNFunction[static_cast<std::size_t>(secondFace)]
                        [static_cast<std::size_t>(secondStartCorner * mData.N)],
          exactNFunction[static_cast<std::size_t>(secondFace)]
                        [static_cast<std::size_t>(secondStartCorner * mData.N +
                                                  1)]};

      const ExactUV secondEnd = {
          exactNFunction[static_cast<std::size_t>(secondFace)]
                        [static_cast<std::size_t>(secondEndCorner * mData.N)],
          exactNFunction[static_cast<std::size_t>(secondFace)]
                        [static_cast<std::size_t>(secondEndCorner * mData.N +
                                                  1)]};

      SeamCandidate bestCandidate;

      for (int rotation = 0; rotation < 4; ++rotation) {
        const ExactUV transportedStart =
            rotateParameterPair(secondStart, rotation);

        const ExactUV transportedEnd = rotateParameterPair(secondEnd, rotation);

        const ENumber exactStartOffsetU = transportedStart[0] - firstStart[0];

        const ENumber exactStartOffsetV = transportedStart[1] - firstStart[1];

        const ENumber exactEndOffsetU = transportedEnd[0] - firstEnd[0];

        const ENumber exactEndOffsetV = transportedEnd[1] - firstEnd[1];

        const double startOffsetU =
            static_cast<double>(exactStartOffsetU.to_double());

        const double startOffsetV =
            static_cast<double>(exactStartOffsetV.to_double());

        const double endOffsetU =
            static_cast<double>(exactEndOffsetU.to_double());

        const double endOffsetV =
            static_cast<double>(exactEndOffsetV.to_double());

        const double endpointMismatch =
            std::max(std::abs(startOffsetU - endOffsetU),
                     std::abs(startOffsetV - endOffsetV));

        const double integerResidual =
            std::max(std::abs(startOffsetU - std::round(startOffsetU)),
                     std::abs(startOffsetV - std::round(startOffsetV)));

        const bool betterEndpointMatch =
            endpointMismatch < bestCandidate.endpointMismatch;

        const bool equivalentEndpointMatch =
            std::abs(endpointMismatch - bestCandidate.endpointMismatch) <=
            std::numeric_limits<double>::epsilon() *
                std::max(1.0, std::max(endpointMismatch,
                                       bestCandidate.endpointMismatch));

        const bool betterIntegerResidual =
            integerResidual < bestCandidate.integerResidual;

        if (betterEndpointMatch ||
            (equivalentEndpointMatch && betterIntegerResidual)) {
          bestCandidate.rotation = rotation;

          bestCandidate.endpointMismatch = endpointMismatch;

          bestCandidate.integerResidual = integerResidual;

          bestCandidate.startOffsetU = startOffsetU;

          bestCandidate.startOffsetV = startOffsetV;

          bestCandidate.endOffsetU = endOffsetU;

          bestCandidate.endOffsetV = endOffsetV;
        }
      }

      if (bestCandidate.endpointMismatch > maximumBestEndpointMismatch) {
        maximumBestEndpointMismatch = bestCandidate.endpointMismatch;
      }

      if (bestCandidate.integerResidual > maximumBestIntegerResidual) {
        maximumBestIntegerResidual = bestCandidate.integerResidual;
      }

      const bool constantTranslation =
          bestCandidate.endpointMismatch <= seamTolerance;

      const bool integerTranslation =
          bestCandidate.integerResidual <= seamTolerance;

      if (constantTranslation && integerTranslation) {
        continue;
      }

      ++invalidTransportCount;

      if (mData.verbose && invalidTransportCount <= 30) {
        directional::diagnostic_stderr() << "[Directional::NFunctionMesher::init()]: "
                  << "invalid transported seam"
                  << " halfedge=" << halfedgeIndex << " twin=" << twin
                  << " firstFace=" << firstFace << " secondFace=" << secondFace
                  << " bestRotation=" << bestCandidate.rotation
                  << " endpointMismatch=" << bestCandidate.endpointMismatch
                  << " integerResidual=" << bestCandidate.integerResidual
                  << " startOffset=(" << bestCandidate.startOffsetU << ", "
                  << bestCandidate.startOffsetV << ") endOffset=("
                  << bestCandidate.endOffsetU << ", "
                  << bestCandidate.endOffsetV << ")\n";
      }
    }
  }

  // corner angles is per vertex in each F
  void to_polygonal(Eigen::MatrixXd &generatedV, Eigen::VectorXi &generatedD,
                    Eigen::MatrixXi &generatedF) {
    generatedV.resize(genDcel.vertices.size(), 3);

    for (int i = 0; i < static_cast<int>(genDcel.vertices.size()); i++)
      generatedV.row(i) = genDcel.vertices[i].data.coords;

    std::vector<std::vector<int>> polygons;
    polygons.reserve(static_cast<std::size_t>(genDcel.faces.size()));

    int splitNonSimpleFaces = 0;
    int droppedDegenerateFaces = 0;

    const auto appendIfSimple = [&](const std::vector<int> &candidate) {
      std::vector<int> polygon;
      polygon.reserve(candidate.size());

      for (const int vertex : candidate) {
        if (!polygon.empty() && polygon.back() == vertex) {
          continue;
        }

        polygon.push_back(vertex);
      }

      if (polygon.size() > 1U && polygon.front() == polygon.back()) {
        polygon.pop_back();
      }

      if (polygon.size() < 3U) {
        ++droppedDegenerateFaces;
        return;
      }

      std::set<int> uniqueVertices(polygon.begin(), polygon.end());
      if (uniqueVertices.size() != polygon.size()) {
        ++droppedDegenerateFaces;
        return;
      }

      polygons.push_back(std::move(polygon));
    };

    const auto appendFaceCycle = [&](const std::vector<int> &cycle) {
      std::deque<std::vector<int>> pending;
      pending.push_back(cycle);

      while (!pending.empty()) {
        std::vector<int> polygon = std::move(pending.front());
        pending.pop_front();

        if (polygon.size() < 3U) {
          ++droppedDegenerateFaces;
          continue;
        }

        bool split = false;
        std::unordered_map<int, int> firstVertexPosition;
        firstVertexPosition.reserve(polygon.size());

        for (int i = 0; i < static_cast<int>(polygon.size()); ++i) {
          const int vertex = polygon[static_cast<std::size_t>(i)];
          const auto [it, inserted] = firstVertexPosition.emplace(vertex, i);

          if (inserted) {
            continue;
          }

          const int first = it->second;
          std::vector<int> innerLoop(
              polygon.begin() + first, polygon.begin() + i);

          std::vector<int> outerLoop;
          outerLoop.reserve(polygon.size() - innerLoop.size() + 1U);
          outerLoop.insert(outerLoop.end(), polygon.begin(),
                           polygon.begin() + first + 1);
          outerLoop.insert(outerLoop.end(), polygon.begin() + i + 1,
                           polygon.end());

          if (innerLoop.size() >= 3U) {
            pending.push_back(std::move(innerLoop));
          } else {
            ++droppedDegenerateFaces;
          }

          if (outerLoop.size() >= 3U && outerLoop.size() < polygon.size()) {
            pending.push_back(std::move(outerLoop));
          } else if (outerLoop.size() >= 3U) {
            appendIfSimple(outerLoop);
          } else {
            ++droppedDegenerateFaces;
          }

          ++splitNonSimpleFaces;
          split = true;
          break;
        }

        if (!split) {
          appendIfSimple(polygon);
        }
      }
    };

    for (int face = 0; face < static_cast<int>(genDcel.faces.size()); face++) {
      const int hebegin = genDcel.faces[face].halfedge;
      int heiterate = hebegin;
      std::vector<int> cycle;

      do {
        cycle.push_back(genDcel.halfedges[heiterate].vertex);
        heiterate = genDcel.halfedges[heiterate].next;
      } while (heiterate != hebegin);

      appendFaceCycle(cycle);
    }

    if (polygons.empty()) {
      generatedD.resize(0);
      generatedF.resize(0, 0);
      return;
    }

    generatedD.resize(static_cast<Eigen::Index>(polygons.size()));

    int maxDegree = 0;
    for (Eigen::Index i = 0; i < generatedD.size(); ++i) {
      const int degree =
          static_cast<int>(polygons[static_cast<std::size_t>(i)].size());
      generatedD(i) = degree;
      maxDegree = std::max(maxDegree, degree);
    }

    generatedF.resize(static_cast<Eigen::Index>(polygons.size()), maxDegree);
    generatedF.setConstant(-1);

    for (Eigen::Index face = 0; face < generatedD.size(); ++face) {
      const auto &polygon = polygons[static_cast<std::size_t>(face)];

      for (int corner = 0; corner < generatedD(face); ++corner) {
        generatedF(face, corner) = polygon[static_cast<std::size_t>(corner)];
      }
    }

    if (mData.verbose && (splitNonSimpleFaces > 0 ||
                          droppedDegenerateFaces > 0)) {
      directional::diagnostic_stderr() << "[Directional::NFunctionMesher::to_polygonal()]: "
                << "split " << splitNonSimpleFaces
                << " non-simple generated faces and dropped "
                << droppedDegenerateFaces
                << " degenerate subfaces before polygonal output\n";
    }
  }

  NFunctionMesher(const TriMesh &_origMesh, MesherData &_mData)
      : origMesh(_origMesh), mData(_mData) {}
  ~NFunctionMesher() {}

private:
  void
  arrange_on_triangle(const std::vector<EVector2> &triangle,
                      const std::vector<std::pair<EVector2, EVector2>> &lines,
                      const Eigen::VectorXi &lineData, std::vector<EVector2> &V,
                      FunctionDCEL &dcel, Eigen::VectorXi &dataH);

  void segment_arrangement(
      const std::vector<std::pair<EVector2, EVector2>> &segments,
      const std::vector<int> &data, std::vector<EVector2> &V,
      FunctionDCEL &dcel, Eigen::VectorXi &dataH);
};

} // namespace directional

#endif // DIRECTIONAL_MESHING_N_FUNCTION_MESHER
