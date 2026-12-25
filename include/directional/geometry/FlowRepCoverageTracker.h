// This file is part of Directional, a library for directional field processing.
// Copyright (C) 2026 Amir Vaxman <avaxman@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#pragma once

#ifndef DIRECTIONAL_GEOMETRY_FLOW_REP_COVERAGE_TRACKER_H
#define DIRECTIONAL_GEOMETRY_FLOW_REP_COVERAGE_TRACKER_H

#include <directional/geometry/FlowRepStrands.h>

#include <cstddef>
#include <limits>
#include <utility>
#include <vector>

namespace directional::geometry::flow_rep_detail {

struct CoverageCandidate {
  int arcId = -1;
  double normalizedDistance = std::numeric_limits<double>::infinity();
};

struct CoverageIndex {
  std::vector<std::vector<CoverageCandidate>> candidatesBySample;
};

/// The arcs on each sample's source face that are intrinsically compatible
/// with the sample, in arc order.
CoverageIndex build_coverage_index(
    const std::vector<FlowRepArc> &arcs,
    const std::vector<FlowRepCoverageSample> &samples);

/// coverage_max_distance over the candidates of `index`, counting only the
/// arcs whose flag in `active` is nonzero.
double coverage_max_distance(const CoverageIndex &index,
                             const std::vector<unsigned char> &active);

/// Keeps coverage_max_distance(index, active) current while the active flags
/// of individual arcs change. A change to one arc alters only the samples that
/// list that arc as a candidate, so each update recomputes just those samples
/// and the maximum comes from a segment tree over the sample values.
///
/// Usage per transaction: change the flags, call update() with the changed arcs,
/// then commit() or restore the flags and call rollback().
class CoverageMaxTracker {
public:
  /// `index` must outlive the tracker. `active` holds the flags the tracker
  /// starts from.
  CoverageMaxTracker(const CoverageIndex &index,
                     const std::vector<unsigned char> &active);

  /// Equals coverage_max_distance(index, flags) for the flags seen by the last
  /// update, including the infinite and empty-index cases.
  [[nodiscard]] double maximum() const;

  /// Recomputes the samples that list a changed arc. `active` must already hold
  /// the new flags. The previous values are kept until commit() or rollback().
  void update(const std::vector<unsigned char> &active,
              const std::vector<int> &changedArcIds);

  /// Keeps the pending updates.
  void commit();

  /// Restores the values from before the pending updates. The caller restores
  /// the flags it changed.
  void rollback();

private:
  void build_samples_by_arc();
  void set_sample_value(std::size_t sample, double value);

  const CoverageIndex *index_;
  // Built by the first update(), so a tracker that is never updated does not
  // allocate the lists.
  bool samplesByArcBuilt_ = false;
  std::vector<std::vector<std::size_t>> samplesByArc_;
  std::vector<double> sampleValues_;
  std::vector<double> tree_;
  std::vector<std::pair<std::size_t, double>> undo_;
};

} // namespace directional::geometry::flow_rep_detail

#endif // DIRECTIONAL_GEOMETRY_FLOW_REP_COVERAGE_TRACKER_H
