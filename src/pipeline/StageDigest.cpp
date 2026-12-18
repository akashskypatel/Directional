#include <directional/pipeline/StageDigest.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include <gmpxx.h>

namespace directional::pipeline {
namespace {

// Byte stream writer. Integers are little-endian, text and nested encodings
// are length-prefixed, so the framing is unambiguous.
class Bytes {
public:
  void u64(const std::uint64_t value) {
    for (int shift = 0; shift < 64; shift += 8) {
      bytes_.push_back(static_cast<char>((value >> shift) & 0xffU));
    }
  }
  void i64(const std::int64_t value) { u64(static_cast<std::uint64_t>(value)); }
  void flag(const bool value) { bytes_.push_back(value ? '\1' : '\0'); }
  void text(const std::string &value) {
    u64(value.size());
    bytes_ += value;
  }
  [[nodiscard]] const std::string &str() const { return bytes_; }

private:
  std::string bytes_;
};

std::uint64_t fnv1a_64(const std::string &bytes) {
  std::uint64_t hash = 1469598103934665603ULL;
  for (const char ch : bytes) {
    hash ^= static_cast<unsigned char>(ch);
    hash *= 1099511628211ULL;
  }
  return hash;
}

void begin_stream(Bytes &out, const std::string_view stage) {
  out.text("directional.stage-digest");
  out.u64(kStageDigestSchemaVersion);
  out.text(std::string(stage));
}

template <typename Tag>
void put_id(Bytes &out, const authority::SemanticId<Tag> &id) {
  out.i64(static_cast<std::int64_t>(id.index()));
}

template <typename Tag>
void put_optional_id(Bytes &out,
                     const std::optional<authority::SemanticId<Tag>> &id) {
  out.flag(id.has_value());
  if (id.has_value()) {
    put_id(out, *id);
  }
}

void put_face(Bytes &out, const authority::SourceFaceTopologyKey &face) {
  for (const authority::SourceVertexId vertex : face.vertices()) {
    put_id(out, vertex);
  }
}

void put_chart(Bytes &out, const geometry::SourceProjectionChart &chart) {
  put_id(out, chart.chart);
  put_face(out, chart.face);
}

void put_optional_chart(
    Bytes &out, const std::optional<geometry::SourceProjectionChart> &chart) {
  out.flag(chart.has_value());
  if (chart.has_value()) {
    put_chart(out, *chart);
  }
}

// Sorts the canonical encodings of the items, so storage order is not
// observable. Each encoding is length-prefixed in the output.
template <typename Item, typename Encode>
void put_sorted(Bytes &out, const std::vector<Item> &items, Encode encode) {
  std::vector<std::string> encodings;
  encodings.reserve(items.size());
  for (const Item &item : items) {
    Bytes element;
    encode(element, item);
    encodings.push_back(element.str());
  }
  std::sort(encodings.begin(), encodings.end());
  out.u64(encodings.size());
  for (const std::string &encoding : encodings) {
    out.text(encoding);
  }
}

template <typename Item, typename Encode>
void put_sequence(Bytes &out, const std::vector<Item> &items, Encode encode) {
  out.u64(items.size());
  for (const Item &item : items) {
    encode(out, item);
  }
}

void put_int_sequence(Bytes &out, const std::vector<int> &values) {
  put_sequence(out, values, [](Bytes &bytes, const int value) {
    bytes.i64(value);
  });
}

void put_sorted_int_sequence(Bytes &out, std::vector<int> values) {
  std::sort(values.begin(), values.end());
  put_int_sequence(out, values);
}

// Rotates the cyclic sequence [first, last) to its lexicographically minimal
// rotation. The sequence is short (a boundary cycle), so the quadratic scan
// is adequate.
template <typename Iterator>
void rotate_to_minimal(Iterator first, Iterator last) {
  if (first == last) {
    return;
  }
  Iterator best = first;
  for (Iterator start = first; start != last; ++start) {
    if (std::lexicographical_compare(start, last, best, last)) {
      best = start;
    }
  }
  std::rotate(first, best, last);
}

// Halfedge list of a cell with each directed boundary cycle rotated to its
// minimal start. Cycle order (the offsets) is kept as stored.
std::vector<int> canonical_cycle_halfedges(
    const std::vector<int> &halfedges, const std::vector<int> &cycleOffsets) {
  std::vector<int> result = halfedges;
  if (result.empty()) {
    return result;
  }
  std::vector<std::size_t> starts;
  for (const int offset : cycleOffsets) {
    if (offset >= 0 && static_cast<std::size_t>(offset) < result.size()) {
      starts.push_back(static_cast<std::size_t>(offset));
    }
  }
  if (starts.empty() || starts.front() != 0U) {
    starts.insert(starts.begin(), 0U);
  }
  for (std::size_t index = 0; index < starts.size(); ++index) {
    const std::size_t first = starts[index];
    const std::size_t last = index + 1U < starts.size()
                                 ? starts[index + 1U]
                                 : result.size();
    if (first < last) {
      rotate_to_minimal(result.begin() + static_cast<std::ptrdiff_t>(first),
                        result.begin() + static_cast<std::ptrdiff_t>(last));
    }
  }
  return result;
}

// ---- Feature map ----

std::pair<int, int> edge_key(const geometry::AdaptiveFeatureMap &map,
                             const int edgeIndex) {
  if (edgeIndex < 0 || static_cast<std::size_t>(edgeIndex) >= map.edges.size()) {
    return {-1, -1};
  }
  return map.edges[static_cast<std::size_t>(edgeIndex)].vertices;
}

void put_vertex_pair(Bytes &out, const std::pair<int, int> &pair) {
  out.i64(pair.first);
  out.i64(pair.second);
}

std::string encode_curve(const geometry::AdaptiveFeatureMap &map,
                         const geometry::AdaptiveFeatureCurve &curve) {
  Bytes out;
  out.i64(curve.component);
  out.flag(curve.closed);
  put_sequence(out, curve.edges, [&](Bytes &bytes, const int edgeIndex) {
    put_vertex_pair(bytes, edge_key(map, edgeIndex));
  });
  put_int_sequence(out, curve.vertices);
  put_int_sequence(out, curve.corners);
  put_int_sequence(out, curve.junctions);
  return out.str();
}

std::string encode_feature_edge(const geometry::AdaptiveFeatureMap &map,
                                const geometry::AdaptiveFeatureEdge &edge) {
  Bytes out;
  put_vertex_pair(out, edge.vertices);
  put_sorted_int_sequence(out, edge.incidentFaces);
  out.i64(edge.component);
  out.i64(static_cast<int>(edge.edgeClass));
  out.flag(edge.userTagged);
  // The curve is referenced by id. Its content, not its id, is the digest key.
  const auto curve = std::find_if(
      map.curves.begin(), map.curves.end(),
      [&](const geometry::AdaptiveFeatureCurve &candidate) {
        return candidate.id == edge.curve;
      });
  out.flag(curve != map.curves.end());
  if (curve != map.curves.end()) {
    out.text(encode_curve(map, *curve));
  }
  return out.str();
}

} // namespace

std::uint64_t stage_digest_feature(const geometry::AdaptiveFeatureMap &map) {
  Bytes out;
  begin_stream(out, "feature");
  put_sorted(out, map.edges,
             [&](Bytes &bytes, const geometry::AdaptiveFeatureEdge &edge) {
               bytes.text(encode_feature_edge(map, edge));
             });
  put_sorted(out, map.curves,
             [&](Bytes &bytes, const geometry::AdaptiveFeatureCurve &curve) {
               bytes.text(encode_curve(map, curve));
             });
  put_sequence(out, map.componentStats,
               [](Bytes &bytes,
                  const geometry::AdaptiveFeatureComponentStats &stats) {
                 bytes.u64(stats.manifoldInteriorEdgeCount);
                 bytes.flag(stats.cadLike);
               });
  // The map is ordered by key, so the stored sequence is canonical.
  out.u64(map.edgeIndex.size());
  for (const auto &entry : map.edgeIndex) {
    put_vertex_pair(out, entry.first);
    put_vertex_pair(out, edge_key(map, entry.second));
  }
  out.flag(map.hasNonManifold);
  return fnv1a_64(out.str());
}

// ---- Surface cell complex ----

namespace {

std::string encode_occurrence(
    const geometry::SurfaceArrangementNodeOccurrence &occurrence) {
  Bytes out;
  out.i64(occurrence.sourceFace);
  put_optional_id(out, occurrence.sourceTopologyRegion);
  put_optional_chart(out, occurrence.sourceChart);
  out.i64(occurrence.sourceArc);
  out.i64(occurrence.provenance);
  put_optional_id(out, occurrence.railId);
  out.i64(occurrence.curveId);
  return out.str();
}

std::string encode_node(const geometry::SurfaceArrangementNode &node) {
  Bytes out;
  out.i64(node.id);
  out.i64(node.sourceFace);
  put_optional_id(out, node.sourceTopologyRegion);
  put_optional_chart(out, node.sourceChart);
  out.flag(node.hardBarrierCrossing);
  out.i64(node.sourceEdge);
  put_sorted(out, node.occurrences,
             [](Bytes &bytes,
                const geometry::SurfaceArrangementNodeOccurrence &occurrence) {
               bytes.text(encode_occurrence(occurrence));
             });
  return out.str();
}

void put_provenance(Bytes &out,
                    const geometry::SurfaceArrangementProvenance &provenance) {
  out.i64(provenance.sourceArc);
  out.i64(provenance.provenance);
  out.i64(provenance.sourceFace);
  out.i64(provenance.family);
  out.i64(provenance.strand);
  out.i64(provenance.featureClass);
  out.flag(provenance.hardFeature);
  out.flag(provenance.layoutSupport);
  out.flag(provenance.singularitySupport);
  put_optional_id(out, provenance.railId);
  out.i64(provenance.curveId);
  put_optional_id(out, provenance.sourceTopologyRegion);
  put_optional_chart(out, provenance.sourceChart);
  out.i64(provenance.proposalId);
  out.i64(provenance.proposalSeedId);
  out.i64(provenance.proposalSide);
  out.i64(provenance.proposalBoundarySegment);
}

std::string encode_halfedge(const geometry::SurfaceArrangementHalfedge &edge) {
  Bytes out;
  out.i64(edge.id);
  out.i64(edge.twin);
  out.i64(edge.next);
  out.i64(edge.from);
  out.i64(edge.to);
  out.i64(edge.sourceArc);
  out.i64(edge.family);
  out.i64(edge.strand);
  out.i64(edge.featureClass);
  out.i64(edge.sourceFace);
  out.flag(edge.hardFeature);
  out.flag(edge.layoutSupport);
  out.flag(edge.singularitySupport);
  put_optional_id(out, edge.railId);
  out.i64(edge.curveId);
  put_optional_id(out, edge.sourceTopologyRegion);
  put_optional_chart(out, edge.sourceChart);
  out.i64(edge.proposalId);
  out.i64(edge.proposalSeedId);
  out.i64(edge.proposalSide);
  out.i64(edge.proposalBoundarySegment);
  out.i64(edge.authoritativeChartRoot);
  put_sequence(out, edge.provenance,
               [](Bytes &bytes,
                  const geometry::SurfaceArrangementProvenance &provenance) {
                 put_provenance(bytes, provenance);
               });
  out.i64(edge.cell);
  return out.str();
}

std::string encode_cell(const geometry::SurfaceArrangementCell &cell) {
  Bytes out;
  out.i64(cell.id);
  out.i64(cell.sourceFace);
  put_optional_id(out, cell.sourceTopologyRegion);
  put_optional_id(out, cell.sourceOwnershipClass);
  put_sequence(out, cell.sourceCharts,
               [](Bytes &bytes, const geometry::SourceProjectionChart &chart) {
                 put_chart(bytes, chart);
               });
  put_sorted_int_sequence(out, cell.sourceFaces);
  put_int_sequence(out, canonical_cycle_halfedges(cell.halfedges,
                                                  cell.boundaryCycleOffsets));
  put_int_sequence(out, cell.boundaryCycleOffsets);
  put_sorted_int_sequence(out, cell.sourceBoundaryLoopIds);
  out.i64(cell.sourceBoundarySide);
  put_int_sequence(out, cell.sideFamilies);
  put_int_sequence(out, cell.sideEdgeCounts);
  out.flag(cell.boundaryCycle);
  out.flag(cell.closed);
  out.flag(cell.disk);
  out.flag(cell.cutCellDisk);
  out.flag(cell.bridgeExcursion);
  out.flag(cell.supportOnlyCycle);
  out.i64(cell.boundaryComponentCount);
  out.i64(cell.eulerCharacteristic);
  out.flag(cell.quadReady);
  out.i64(static_cast<int>(cell.cellClass));
  out.i64(static_cast<int>(cell.rejectReason));
  return out.str();
}

std::string encode_ownership_record(
    const geometry::SurfaceCellOwnershipClassRecord &record) {
  Bytes out;
  put_optional_id(out, record.sourceTopologyRegion);
  put_sequence(out, record.exactCharts,
               [](Bytes &bytes, const geometry::SourceProjectionChart &chart) {
                 put_chart(bytes, chart);
               });
  return out.str();
}

} // namespace

std::uint64_t stage_digest_surface_complex(
    const std::string_view stage, const geometry::SurfaceCellComplex &complex) {
  Bytes out;
  begin_stream(out, stage);
  put_sorted(out, complex.sourceOwnershipRegistry,
             [](Bytes &bytes,
                const geometry::SurfaceCellOwnershipClassRecord &record) {
               bytes.text(encode_ownership_record(record));
             });
  put_sorted(out, complex.nodes,
             [](Bytes &bytes, const geometry::SurfaceArrangementNode &node) {
               bytes.text(encode_node(node));
             });
  put_sorted(out, complex.halfedges,
             [](Bytes &bytes, const geometry::SurfaceArrangementHalfedge &edge) {
               bytes.text(encode_halfedge(edge));
             });
  put_sorted(out, complex.cells,
             [](Bytes &bytes, const geometry::SurfaceArrangementCell &cell) {
               bytes.text(encode_cell(cell));
             });
  return fnv1a_64(out.str());
}

// ---- Quads and validation ----

std::uint64_t stage_digest_quad_mesh(const std::string_view stage,
                                     const Eigen::MatrixXi &quads,
                                     const Eigen::Index vertexCount) {
  Bytes out;
  begin_stream(out, stage);
  out.i64(static_cast<std::int64_t>(vertexCount));
  std::vector<std::string> rows;
  rows.reserve(static_cast<std::size_t>(quads.rows()));
  for (Eigen::Index row = 0; row < quads.rows(); ++row) {
    std::vector<int> corners;
    for (Eigen::Index column = 0; column < quads.cols(); ++column) {
      corners.push_back(quads(row, column));
    }
    rotate_to_minimal(corners.begin(), corners.end());
    Bytes element;
    put_int_sequence(element, corners);
    rows.push_back(element.str());
  }
  std::sort(rows.begin(), rows.end());
  out.u64(rows.size());
  for (const std::string &row : rows) {
    out.text(row);
  }
  return fnv1a_64(out.str());
}

// Known risk: the optimizer wall-time gate (surfaceCells.enforceOptimizerTimeGate,
// off by default; ratio surfaceCells.maxOptimizerTimeRatio, default 0.25) sets
// optimizerTimeWithinGate and can flip `accepted` when a caller enables it. This
// digest excludes the flag but includes the verdict it may have changed. On the
// S1a fixtures the optimizer takes 80% (two squares) and 92% (planar grid) of
// end-to-end time, so both would fail the default ratio; the digest tests pin the
// ratio to 1e9 so the gate cannot trip there. Follow-up: review the gate ratio.
std::uint64_t stage_digest_validation(
    const geometry::SurfaceFinalValidationReport &report) {
  Bytes out;
  begin_stream(out, "validation");
  out.flag(report.accepted);
  out.flag(report.topologyHashFixed);
  out.flag(report.featureParametersOrdered);
  out.flag(report.projectionStayedOnComponents);
  out.flag(report.strictValidationUsed);
  out.flag(report.authoritativeBoundaryUsed);
  out.flag(report.authoritativeFeatureRailsUsed);
  out.flag(report.provenanceValidationUsed);
  out.flag(report.sourceAuthoritativeValidationUsed);
  out.flag(report.spatialAccelerationUsed);
  out.flag(report.orderedBoundaryCyclesPassed);
  out.flag(report.authoritativeFeatureRailsPassed);
  out.flag(report.localSheetCompatibilityPassed);
  const int counts[] = {
      report.tJunctions,
      report.nonManifold,
      report.degenerate,
      report.inverted,
      report.selfIntersecting,
      report.nonConvex,
      report.boundaryValenceTargetCount,
      report.boundaryValenceMismatchCount,
      report.requiredSingularityValenceTargetCount,
      report.requiredSingularityValenceMismatchCount,
      report.connectedComponentMismatchCount,
      report.eulerCharacteristicMismatchCount,
      report.boundaryCycleMismatchCount,
      report.featureRailMismatchCount,
      report.provenanceFailureCount,
      report.localSheetMismatchCount,
      report.duplicateFaceCount,
      report.bowTieVertexCount,
  };
  for (const int count : counts) {
    out.i64(count);
  }
  out.u64(report.quadToSourceSampleCount);
  out.u64(report.sourceToOutputSampleCount);
  put_sorted(out, report.missingFeatureRailIds,
             [](Bytes &bytes, const authority::HardRailId &id) {
               put_id(bytes, id);
             });
  return fnv1a_64(out.str());
}

// ---- Context products ----

std::optional<std::uint64_t> stage_digest_source(const Eigen::MatrixXd &vertices,
                                                 const Eigen::MatrixXi &faces) {
  Bytes out;
  begin_stream(out, "source");
  out.i64(static_cast<std::int64_t>(vertices.rows()));
  out.i64(static_cast<std::int64_t>(vertices.cols()));
  for (Eigen::Index row = 0; row < vertices.rows(); ++row) {
    for (Eigen::Index column = 0; column < vertices.cols(); ++column) {
      const double value = vertices(row, column);
      if (!std::isfinite(value)) {
        return std::nullopt;
      }
      // mpq_set_d is exact for every finite double, and mpq values are kept in
      // lowest terms, so the text is the canonical exact rational.
      mpq_class exact;
      mpq_set_d(exact.get_mpq_t(), value);
      out.text(exact.get_str());
    }
  }
  out.i64(static_cast<std::int64_t>(faces.rows()));
  out.i64(static_cast<std::int64_t>(faces.cols()));
  for (Eigen::Index row = 0; row < faces.rows(); ++row) {
    for (Eigen::Index column = 0; column < faces.cols(); ++column) {
      out.i64(faces(row, column));
    }
  }
  return fnv1a_64(out.str());
}

std::uint64_t stage_digest_source_labels(
    const geometry::SourceSurfaceLabels &labels) {
  Bytes out;
  begin_stream(out, "source-labels");
  put_int_sequence(out, labels.componentByFace);
  put_int_sequence(out, labels.localSheetByFace);
  return fnv1a_64(out.str());
}

std::uint64_t stage_digest_surface_cut_graph(
    const std::vector<authority::SourceEdgeTopologyKey> &cutEdges,
    const geometry::SurfaceCutGraphCellularityCertificate &certificate) {
  Bytes out;
  begin_stream(out, "surface-cut-graph");
  put_sorted(out, cutEdges,
             [](Bytes &bytes, const authority::SourceEdgeTopologyKey &edge) {
               put_id(bytes, edge.first());
               put_id(bytes, edge.second());
             });
  out.u64(certificate.vertexCount);
  out.u64(certificate.edgeCount);
  out.u64(certificate.totalOrbitCount);
  out.u64(certificate.excludedBoundaryOrbitCount);
  out.u64(certificate.sourceBoundaryLoopCount);
  out.u64(certificate.faceCount);
  out.u64(certificate.graphComponentCount);
  out.u64(certificate.sourceComponentCount);
  out.i64(certificate.disconnectedComponentCorrection);
  out.i64(certificate.eulerCharacteristic);
  out.i64(certificate.sourceEulerCharacteristic);
  out.flag(certificate.saturationUsed);
  out.flag(certificate.saturationLocus.has_value());
  if (certificate.saturationLocus.has_value()) {
    put_face(out, *certificate.saturationLocus);
  }
  out.u64(certificate.saturationPromotedEdgeCount);
  out.u64(certificate.sourceFaceCount);
  put_sorted(out, certificate.faces,
             [](Bytes &bytes, const geometry::SurfaceCutGraphFaceCertificate &face) {
               bytes.u64(face.boundaryWalkCount);
               bytes.u64(face.boundaryArcCount);
               bytes.flag(face.discTopologyEstablished);
             });
  put_sorted(out, certificate.cutCandidates,
             [](Bytes &bytes, const geometry::SurfaceCutCandidateEvidence &candidate) {
               put_id(bytes, candidate.sourceEdge.first());
               put_id(bytes, candidate.sourceEdge.second());
               bytes.i64(static_cast<int>(candidate.classification));
               bytes.flag(candidate.selected);
             });
  return fnv1a_64(out.str());
}

} // namespace directional::pipeline
