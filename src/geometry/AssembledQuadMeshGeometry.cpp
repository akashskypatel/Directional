#include <directional/geometry/AssembledQuadMeshGeometry.h>

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <iterator>
#include <limits>
#include <utility>
#include <vector>

namespace directional::geometry {
namespace {

using Rational = authority::FieldExactRational;

ENumber exact_number(const Rational &value) {
  return ENumber(value.exact_numerator(), value.exact_denominator());
}

// The double nearest to `value`, ties to even.
double round_to_nearest(const ENumber &value) {
  const double toward = value.raw().get_d();
  if (ENumber(mpq_class(toward)) == value) return toward;
  const double away = std::nextafter(
      toward, value > ENumber(EInt(0)) ? std::numeric_limits<double>::infinity()
                                       : -std::numeric_limits<double>::infinity());
  const ENumber towardError = (value - ENumber(mpq_class(toward))).abs();
  const ENumber awayError = (value - ENumber(mpq_class(away))).abs();
  if (towardError < awayError) return toward;
  if (awayError < towardError) return away;
  return (std::bit_cast<std::uint64_t>(toward) & 1U) == 0U ? toward : away;
}

} // namespace

std::optional<Eigen::Vector3d> evaluate_exact_source_point(
    const Eigen::MatrixXd &sourceVertices, const authority::ExactSourcePoint &point) {
  if (sourceVertices.cols() != 3) return std::nullopt;
  std::vector<std::pair<std::size_t, Rational>> weights;
  if (const auto *vertex = std::get_if<authority::SourceVertexId>(&point)) {
    weights.push_back({vertex->index(), Rational::from_integer(1)});
  } else if (const auto *edge = std::get_if<authority::ExactSourceEdgePoint>(&point)) {
    weights.push_back({edge->edge.first().index(),
                       Rational::from_integer(1) - edge->parameter});
    weights.push_back({edge->edge.second().index(), edge->parameter});
  } else {
    const auto &face = std::get<authority::ExactSourceFacePoint>(point);
    for (std::size_t k = 0U; k < 3U; ++k) {
      weights.push_back({face.face.vertices()[k].index(), face.barycentric[k]});
    }
  }
  Eigen::Vector3d position;
  for (Eigen::Index axis = 0; axis < 3; ++axis) {
    ENumber sum(EInt(0));
    for (const auto &[vertex, weight] : weights) {
      if (vertex >= static_cast<std::size_t>(sourceVertices.rows())) return std::nullopt;
      const double coordinate = sourceVertices(static_cast<Eigen::Index>(vertex), axis);
      if (!std::isfinite(coordinate)) return std::nullopt;
      sum = sum + exact_number(weight) * ENumber(mpq_class(coordinate));
    }
    position(axis) = round_to_nearest(sum);
  }
  return position;
}

std::optional<PureQuadMesh> assembled_quad_mesh(const AssembledQuadComplex &complex,
                                                const Eigen::MatrixXd &sourceVertices) {
  if (complex.vertices.size() > static_cast<std::size_t>(std::numeric_limits<int>::max())) {
    return std::nullopt;
  }
  PureQuadMesh mesh;
  const auto count = static_cast<Eigen::Index>(complex.vertices.size());
  mesh.vertexPositions.resize(count, 3);
  mesh.vertices.reserve(complex.vertices.size());
  for (Eigen::Index v = 0; v < count; ++v) {
    const auto position = evaluate_exact_source_point(
        sourceVertices, complex.vertices[static_cast<std::size_t>(v)].point);
    if (!position) return std::nullopt;
    mesh.vertexPositions.row(v) = position->transpose();
    mesh.vertices.push_back(static_cast<int>(v));
  }
  mesh.quads.reserve(complex.quads.size());
  for (const auto &quad : complex.quads) {
    mesh.quads.push_back({static_cast<int>(quad[0]), static_cast<int>(quad[1]),
                          static_cast<int>(quad[2]), static_cast<int>(quad[3])});
  }
  return mesh;
}

const char *assembled_mesh_provenance_failure_reason_name(
    const AssembledMeshProvenanceFailureReason reason) noexcept {
  switch (reason) {
  case AssembledMeshProvenanceFailureReason::InputMismatch:
    return "input-mismatch";
  case AssembledMeshProvenanceFailureReason::MissingSourceFace:
    return "missing-source-face";
  case AssembledMeshProvenanceFailureReason::AmbiguousSourceSheet:
    return "ambiguous-source-sheet";
  }
  return "unknown";
}

AssembledMeshProvenanceResult assembled_mesh_source_provenance(
    const PureQuadMesh &mesh, const AssembledQuadComplex &complex,
    const Eigen::MatrixXd &sourceVertices, const Eigen::MatrixXi &sourceFaces,
    const SourceTopologyRegions &sourceAuthority) {
  using Reason = AssembledMeshProvenanceFailureReason;
  const auto refused = [](const Reason reason,
                          const std::optional<std::size_t> vertex = std::nullopt) {
    return AssembledMeshProvenanceResult{AssembledMeshProvenanceFailure{reason, vertex}};
  };
  const std::size_t count = complex.vertices.size();
  if (sourceVertices.cols() != 3 || sourceVertices.rows() <= 0 ||
      !sourceAuthority.matches_source_faces(
          sourceFaces, static_cast<std::size_t>(sourceVertices.rows())) ||
      mesh.vertices.size() != count ||
      mesh.vertexPositions.rows() != static_cast<Eigen::Index>(count) ||
      mesh.vertexPositions.cols() != 3) {
    return refused(Reason::InputMismatch);
  }

  // Rows containing each source vertex, ascending (the binding above keeps
  // every face index inside the source vertices).
  std::vector<std::vector<int>> rowsOfVertex(static_cast<std::size_t>(sourceVertices.rows()));
  for (int row = 0; row < sourceFaces.rows(); ++row) {
    for (int corner = 0; corner < 3; ++corner) {
      rowsOfVertex[static_cast<std::size_t>(sourceFaces(row, corner))].push_back(row);
    }
  }
  const auto face_id = [&](const int row) {
    return authority::SourceFaceId::from_index(row, static_cast<std::size_t>(sourceFaces.rows()))
        .value();
  };

  PureQuadMesh result = mesh;
  result.vertexProvenance.assign(count, SurfacePoint{});
  result.vertexLineage.assign(count, PureQuadVertexLineage{});
  for (std::size_t v = 0U; v < count; ++v) {
    const authority::ExactSourcePoint &point = complex.vertices[v].point;
    const Eigen::Vector3d meshPosition =
        mesh.vertexPositions.row(static_cast<Eigen::Index>(v)).transpose();
    const auto exact = evaluate_exact_source_point(sourceVertices, point);
    if (mesh.vertices[v] != static_cast<int>(v) ||
        !authority::exact_source_point_is_canonical(point) || !exact ||
        *exact != meshPosition) {
      return refused(Reason::InputMismatch, v);
    }

    // The point's exact weights by source vertex, its support, and the rows
    // that contain the support.
    std::vector<std::pair<std::size_t, Rational>> weights;
    std::optional<authority::SourceSupport> support;
    std::vector<int> rows;
    if (const auto *vertex = std::get_if<authority::SourceVertexId>(&point)) {
      weights.push_back({vertex->index(), Rational::from_integer(1)});
      support = authority::SourceVertexSupport{*vertex};
      rows = rowsOfVertex[vertex->index()];
    } else if (const auto *edge = std::get_if<authority::ExactSourceEdgePoint>(&point)) {
      weights.push_back({edge->edge.first().index(), Rational::from_integer(1) - edge->parameter});
      weights.push_back({edge->edge.second().index(), edge->parameter});
      support = authority::SourceEdgeSupport{edge->edge};
      const auto &first = rowsOfVertex[edge->edge.first().index()];
      const auto &second = rowsOfVertex[edge->edge.second().index()];
      std::set_intersection(first.begin(), first.end(), second.begin(), second.end(),
                            std::back_inserter(rows));
    } else {
      const auto &face = std::get<authority::ExactSourceFacePoint>(point);
      for (std::size_t k = 0U; k < 3U; ++k) {
        weights.push_back({face.face.vertices()[k].index(), face.barycentric[k]});
      }
      support = authority::SourceFaceInteriorSupport{face.face};
      if (const auto row = sourceAuthority.row_for_topology(face.face)) {
        rows.push_back(static_cast<int>(row->index()));
      }
    }
    if (rows.empty()) return refused(Reason::MissingSourceFace, v);
    const authority::SourceFaceId chosen = face_id(rows.front());
    for (const int row : rows) {
      const authority::SourceFaceId other = face_id(row);
      if (sourceAuthority.region_for_row(other) != sourceAuthority.region_for_row(chosen) ||
          sourceAuthority.sheet_for_row(other) != sourceAuthority.sheet_for_row(chosen)) {
        return refused(Reason::AmbiguousSourceSheet, v);
      }
    }

    SurfacePoint provenance;
    provenance.face = rows.front();
    provenance.component = static_cast<int>(sourceAuthority.component_for_row(chosen).index());
    provenance.sheet = static_cast<int>(sourceAuthority.sheet_for_row(chosen).index());
    for (int corner = 0; corner < 3; ++corner) {
      const auto cornerVertex = static_cast<std::size_t>(sourceFaces(rows.front(), corner));
      Rational weight = Rational::from_integer(0);
      for (const auto &[weightVertex, value] : weights) {
        if (weightVertex == cornerVertex) weight = value;
      }
      provenance.barycentric(corner) = round_to_nearest(exact_number(weight));
    }
    provenance.position = meshPosition;
    provenance.squaredDistance = 0.0;
    result.vertexProvenance[v] = provenance;

    PureQuadVertexLineage &lineage = result.vertexLineage[v];
    lineage.outputVertex = static_cast<int>(v);
    lineage.kind = PureQuadVertexLineageKind::SourceTriangle;
    lineage.sourcePoint = provenance;
    lineage.sourcePatch = mesh.sourcePatch;
    lineage.localVertex = static_cast<int>(v);
    lineage.sourceSupport = support;
  }
  return result;
}

} // namespace directional::geometry
