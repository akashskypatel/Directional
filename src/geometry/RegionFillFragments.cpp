#include <cstdlib>
#include <iostream>
#include <directional/geometry/RegionFillFragments.h>

#include "EmbeddedGraphTopology.h"

#include <algorithm>
#include <map>
#include <set>
#include <string>
#include <utility>

namespace directional::geometry {
namespace {

using Point = authority::ExactSourcePoint;
using Rational = authority::FieldExactRational;
using Reason = RegionFillFragmentsFailureReason;
using embedded_graph_topology_detail::SourceFaceRecord;

struct FacePiece {
  Point first;
  Point second;
  authority::NetworkArcId arc;
};

struct LocalPoint {
  Point key;
  std::array<Rational, 3> barycentric;
  Rational x;
  Rational y;
};

struct LocalEdge {
  std::size_t first = 0U;
  std::size_t second = 0U;
  /** The arc whose piece runs first -> second; none on a face edge interval. */
  std::optional<authority::NetworkArcId> arc;
  /** For an edge interval covered by an arc piece that lies on a source edge:
   *  the dart of the face on the left of first -> second. */
  std::optional<RegionFillDart> segmentDart;
};

// An arc piece that runs along a source edge (its carrier is the edge).
struct EdgePiece {
  Point first;
  Point second;
  authority::NetworkArcId arc;
};

RegionFillFragmentsFailure failure(const Reason reason,
                                   std::optional<authority::SourceFaceTopologyKey> face = {},
                                   std::optional<authority::NetworkRegionId> region = {}) {
  return RegionFillFragmentsFailure{reason, std::move(face), std::move(region)};
}

// `point` in `face`'s oriented barycentric coordinates.
std::optional<std::array<Rational, 3>> oriented_barycentric(
    const SourceFaceRecord &face, const Point &point) {
  const Rational zero = Rational::from_integer(0);
  const Rational one = Rational::from_integer(1);
  const auto corner = [&](const authority::SourceVertexId vertex)
      -> std::optional<std::size_t> {
    const auto found = std::find(face.vertices.begin(), face.vertices.end(), vertex);
    if (found == face.vertices.end()) return std::nullopt;
    return static_cast<std::size_t>(std::distance(face.vertices.begin(), found));
  };
  std::array<Rational, 3> barycentric{zero, zero, zero};
  if (const auto *vertex = std::get_if<authority::SourceVertexId>(&point)) {
    const auto index = corner(*vertex);
    if (!index) return std::nullopt;
    barycentric[*index] = one;
  } else if (const auto *edgePoint = std::get_if<authority::ExactSourceEdgePoint>(&point)) {
    const auto first = corner(edgePoint->edge.first());
    const auto second = corner(edgePoint->edge.second());
    if (!first || !second) return std::nullopt;
    barycentric[*first] = one - edgePoint->parameter;
    barycentric[*second] = edgePoint->parameter;
  } else {
    const auto &facePoint = std::get<authority::ExactSourceFacePoint>(point);
    if (facePoint.face != face.topology) return std::nullopt;
    const auto &keyVertices = facePoint.face.vertices();
    for (std::size_t k = 0U; k < 3U; ++k) {
      const auto index = corner(keyVertices[k]);
      if (!index) return std::nullopt;
      barycentric[*index] = facePoint.barycentric[k];
    }
  }
  if (barycentric[0] + barycentric[1] + barycentric[2] != one) return std::nullopt;
  return barycentric;
}

std::optional<Rational> edge_parameter(const authority::SourceEdgeTopologyKey &edge,
                                       const Point &point) {
  if (const auto *vertex = std::get_if<authority::SourceVertexId>(&point)) {
    if (*vertex == edge.first()) return Rational::from_integer(0);
    if (*vertex == edge.second()) return Rational::from_integer(1);
    return std::nullopt;
  }
  const auto *edgePoint = std::get_if<authority::ExactSourceEdgePoint>(&point);
  if (edgePoint == nullptr || edgePoint->edge != edge) return std::nullopt;
  return edgePoint->parameter;
}

// Twice the signed area of the triangle (a, b, c).
Rational cross(const LocalPoint &a, const LocalPoint &b, const LocalPoint &c) {
  return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

// Closed segments ab and cd that share no end point touch or cross.
bool segments_meet(const LocalPoint &a, const LocalPoint &b, const LocalPoint &c,
                   const LocalPoint &d) {
  const Rational zero = Rational::from_integer(0);
  const auto sign = [&](const Rational &value) {
    return value < zero ? -1 : value > zero ? 1 : 0;
  };
  const auto within = [](const LocalPoint &p, const LocalPoint &q, const LocalPoint &r) {
    return std::min(p.x, q.x) <= r.x && r.x <= std::max(p.x, q.x) &&
           std::min(p.y, q.y) <= r.y && r.y <= std::max(p.y, q.y);
  };
  const int s1 = sign(cross(a, b, c));
  const int s2 = sign(cross(a, b, d));
  const int s3 = sign(cross(c, d, a));
  const int s4 = sign(cross(c, d, b));
  if (s1 != 0 && s2 != 0 && s3 != 0 && s4 != 0) return s1 != s2 && s3 != s4;
  return (s1 == 0 && within(a, b, c)) || (s2 == 0 && within(a, b, d)) ||
         (s3 == 0 && within(c, d, a)) || (s4 == 0 && within(c, d, b));
}

struct FaceFragment {
  std::vector<std::size_t> ring;
  std::set<std::pair<authority::NetworkArcId, authority::Orientation>> pieceDarts;
  std::vector<std::optional<RegionFillDart>> ringDarts;
};

// The bounded faces of the planar graph of one source face, or a refusal.
std::variant<std::vector<FaceFragment>, Reason> face_fragments(
    const SourceFaceRecord &face, const std::vector<FacePiece> &pieces,
    const std::map<authority::SourceEdgeTopologyKey, std::set<Point>> &edgePoints,
    const std::map<authority::SourceEdgeTopologyKey, std::vector<EdgePiece>> &edgePieces,
    std::vector<LocalPoint> &points) {
  const Rational zero = Rational::from_integer(0);
  std::map<Point, std::size_t> pointIndex;
  const auto add_point = [&](const Point &point) -> std::optional<std::size_t> {
    const auto existing = pointIndex.find(point);
    if (existing != pointIndex.end()) return existing->second;
    const auto barycentric = oriented_barycentric(face, point);
    if (!barycentric) return std::nullopt;
    pointIndex.emplace(point, points.size());
    points.push_back(LocalPoint{point, *barycentric, (*barycentric)[1], (*barycentric)[2]});
    return points.size() - 1U;
  };
  for (const auto vertex : face.vertices) {
    if (!add_point(Point{vertex})) return Reason::PiecePointNotOnCarrier;
  }

  std::vector<LocalEdge> edges;
  std::set<std::pair<std::size_t, std::size_t>> edgeSet;
  const auto add_edge = [&](const std::size_t first, const std::size_t second,
                            std::optional<authority::NetworkArcId> arc,
                            std::optional<RegionFillDart> segmentDart) {
    if (first == second) return false;
    const auto key = std::minmax(first, second);
    if (!edgeSet.insert({key.first, key.second}).second) return false;
    edges.push_back(LocalEdge{first, second, arc, segmentDart});
    return true;
  };
  for (const auto &piece : pieces) {
    const auto first = add_point(piece.first);
    const auto second = add_point(piece.second);
    if (!first || !second) return Reason::PiecePointNotOnCarrier;
    if (!add_edge(*first, *second, piece.arc, std::nullopt)) {
      if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) {
        std::cerr << "CLAUDE_TRIAL_FACE_DUP first=" << *first << " second=" << *second << " arc="
                  << static_cast<long long>(piece.arc.index()) << " same=" << (*first == *second ? 1 : 0) << "\n";
      }
      return Reason::FaceGraphNotPlanar;
    }
  }
  for (const auto &edge : face.edges) {
    std::vector<std::pair<Rational, std::size_t>> ordered;
    std::set<Point> onEdge{Point{edge.first()}, Point{edge.second()}};
    if (const auto found = edgePoints.find(edge); found != edgePoints.end()) {
      onEdge.insert(found->second.begin(), found->second.end());
    }
    for (const auto &point : onEdge) {
      const auto parameter = edge_parameter(edge, point);
      const auto index = add_point(point);
      if (!parameter || !index) return Reason::PiecePointNotOnCarrier;
      ordered.push_back({*parameter, *index});
    }
    std::sort(ordered.begin(), ordered.end());
    // Arc pieces on this source edge. Their ends are edge points, so each one
    // is a union of whole intervals. Each interval takes the piece's dart, and
    // an interval covered by two pieces, or a piece not covered in full, is
    // refused rather than joined as interior.
    struct EdgeCover {
      Rational lo;
      Rational hi;
      Rational covered;
      authority::NetworkArcId arc;
      authority::Orientation orientation;
    };
    std::vector<EdgeCover> covers;
    if (const auto found = edgePieces.find(edge); found != edgePieces.end()) {
      for (const EdgePiece &piece : found->second) {
        const auto p0 = edge_parameter(edge, piece.first);
        const auto p1 = edge_parameter(edge, piece.second);
        if (!p0 || !p1 || *p0 == *p1) return Reason::PiecePointNotOnCarrier;
        // The planar edge runs in increasing parameter, so the piece agrees
        // with it exactly when it runs in increasing parameter.
        covers.push_back(EdgeCover{*p0 < *p1 ? *p0 : *p1, *p0 < *p1 ? *p1 : *p0, zero,
                                   piece.arc,
                                   *p0 < *p1 ? authority::Orientation::Forward
                                             : authority::Orientation::Reverse});
      }
    }
    for (std::size_t k = 1U; k < ordered.size(); ++k) {
      const Rational &s0 = ordered[k - 1U].first;
      const Rational &s1 = ordered[k].first;
      std::optional<RegionFillDart> segmentDart;
      std::size_t covering = 0U;
      for (EdgeCover &cover : covers) {
        if (s0 < cover.lo || cover.hi < s1) continue;
        if (++covering > 1U) return Reason::ArcPieceOverlap;
        cover.covered = cover.covered + (s1 - s0);
        segmentDart = RegionFillDart{cover.arc, cover.orientation};
      }
      if (!(ordered[k - 1U].first < ordered[k].first) ||
          !add_edge(ordered[k - 1U].second, ordered[k].second, std::nullopt, segmentDart)) {
        if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) {
          const auto describe = [](const Point &point) -> std::string {
            if (const auto *vertex = std::get_if<authority::SourceVertexId>(&point)) {
              return "V" + std::to_string(vertex->index());
            }
            if (const auto *edgePoint = std::get_if<authority::ExactSourceEdgePoint>(&point)) {
              return "E" + std::to_string(edgePoint->edge.first().index()) + "-" +
                     std::to_string(edgePoint->edge.second().index());
            }
            return "F";
          };
          std::cerr << "CLAUDE_TRIAL_FACE_DUP_SEG face=";
          for (const auto &vertex : face.vertices) std::cerr << vertex.index() << ",";
          std::cerr << " from=" << describe(points[ordered[k - 1U].second].key)
                    << " to=" << describe(points[ordered[k].second].key);
          const auto lo = std::min(ordered[k - 1U].second, ordered[k].second);
          const auto hi = std::max(ordered[k - 1U].second, ordered[k].second);
          for (const auto &existing : edges) {
            if (std::minmax(existing.first, existing.second) != std::make_pair(lo, hi)) continue;
            std::cerr << " existingArc=";
            if (existing.arc) std::cerr << static_cast<long long>(existing.arc->index());
            else std::cerr << "none";
            std::cerr << " existingPoints=" << describe(points[existing.first].key) << "-"
                      << describe(points[existing.second].key)
                      << " existingSegDart=" << (existing.segmentDart ? 1 : 0);
          }
          std::cerr << "\n";
          std::cerr << "CLAUDE_TRIAL_FACE_SEG ordered=" << (ordered[k - 1U].first < ordered[k].first ? 1 : 0)
                    << " p=" << ordered[k - 1U].second << " q=" << ordered[k].second
                    << " segDart=" << (segmentDart ? 1 : 0) << "\n";
        }
        return Reason::FaceGraphNotPlanar;
      }
    }
    for (const EdgeCover &cover : covers) {
      if (!(cover.covered == cover.hi - cover.lo)) return Reason::ArcPieceNotCovered;
    }
  }

  for (std::size_t i = 0U; i < edges.size(); ++i) {
    for (std::size_t j = i + 1U; j < edges.size(); ++j) {
      const auto &a = edges[i];
      const auto &b = edges[j];
      if (a.first == b.first || a.first == b.second || a.second == b.first ||
          a.second == b.second) {
        continue;
      }
      if (segments_meet(points[a.first], points[a.second], points[b.first],
                        points[b.second])) {
        if (std::getenv("CLAUDE_TRIAL_CENSUS") != nullptr) {
          std::cerr << "CLAUDE_TRIAL_FACE_CROSS a=" << a.first << "-" << a.second << " arcA="
                    << (a.arc ? static_cast<long long>(a.arc->index()) : -1LL) << " b=" << b.first << "-" << b.second
                    << " arcB=" << (b.arc ? static_cast<long long>(b.arc->index()) : -1LL) << "\n";
        }
        return Reason::FaceGraphNotPlanar;
      }
    }
  }

  // Darts 2e (first -> second) and 2e + 1 (second -> first), each point's
  // outgoing darts in counter-clockwise angular order.
  const std::size_t dartCount = 2U * edges.size();
  const auto from = [&](const std::size_t dart) {
    return (dart & 1U) == 0U ? edges[dart / 2U].first : edges[dart / 2U].second;
  };
  const auto to = [&](const std::size_t dart) {
    return (dart & 1U) == 0U ? edges[dart / 2U].second : edges[dart / 2U].first;
  };
  const auto upper = [&](const Rational &dx, const Rational &dy) {
    return dy > zero || (dy == zero && dx > zero);
  };
  std::vector<std::vector<std::size_t>> outgoing(points.size());
  for (std::size_t dart = 0U; dart < dartCount; ++dart) outgoing[from(dart)].push_back(dart);
  for (std::size_t vertex = 0U; vertex < points.size(); ++vertex) {
    auto &rotation = outgoing[vertex];
    if (rotation.empty()) return Reason::FaceGraphDisconnected;
    const auto direction = [&](const std::size_t dart) {
      return std::pair<Rational, Rational>{points[to(dart)].x - points[vertex].x,
                                           points[to(dart)].y - points[vertex].y};
    };
    for (std::size_t i = 0U; i < rotation.size(); ++i) {
      for (std::size_t j = i + 1U; j < rotation.size(); ++j) {
        const auto [ax, ay] = direction(rotation[i]);
        const auto [bx, by] = direction(rotation[j]);
        if (upper(ax, ay) == upper(bx, by) && ax * by - ay * bx == zero) {
          return Reason::FaceGraphNotPlanar;
        }
      }
    }
    std::sort(rotation.begin(), rotation.end(), [&](const std::size_t lhs, const std::size_t rhs) {
      const auto [lx, ly] = direction(lhs);
      const auto [rx, ry] = direction(rhs);
      if (upper(lx, ly) != upper(rx, ry)) return upper(lx, ly);
      return lx * ry - ly * rx > zero;
    });
  }
  // The next dart of a face keeps the face on its left.
  std::vector<std::size_t> successor(dartCount, dartCount);
  for (std::size_t dart = 0U; dart < dartCount; ++dart) {
    const auto &rotation = outgoing[to(dart)];
    const auto found = std::find(rotation.begin(), rotation.end(), dart ^ 1U);
    const auto offset = static_cast<std::size_t>(std::distance(rotation.begin(), found));
    successor[dart] = rotation[offset == 0U ? rotation.size() - 1U : offset - 1U];
  }

  std::vector<FaceFragment> fragments;
  std::vector<bool> visited(dartCount, false);
  std::size_t unbounded = 0U;
  for (std::size_t start = 0U; start < dartCount; ++start) {
    if (visited[start]) continue;
    FaceFragment fragment;
    Rational area2 = zero;
    std::size_t dart = start;
    do {
      visited[dart] = true;
      fragment.ring.push_back(from(dart));
      const auto &a = points[from(dart)];
      const auto &b = points[to(dart)];
      area2 = area2 + a.x * b.y - a.y * b.x;
      const auto orientation = (dart & 1U) == 0U ? authority::Orientation::Forward
                                                 : authority::Orientation::Reverse;
      if (const auto &arc = edges[dart / 2U].arc) {
        fragment.pieceDarts.insert({*arc, orientation});
        fragment.ringDarts.push_back(RegionFillDart{*arc, orientation});
      } else if (const auto &segment = edges[dart / 2U].segmentDart) {
        // The planar edge's even dart has the face on its left, as above.
        fragment.ringDarts.push_back(RegionFillDart{
            segment->arc, (dart & 1U) == 0U
                              ? segment->orientation
                              : authority::reverse_orientation(segment->orientation)});
      } else {
        fragment.ringDarts.push_back(std::nullopt);
      }
      dart = successor[dart];
    } while (dart != start);
    if (area2 < zero) {
      ++unbounded;
      continue;
    }
    std::set<std::size_t> distinct(fragment.ring.begin(), fragment.ring.end());
    if (distinct.size() != fragment.ring.size()) return Reason::FragmentNotSimple;
    fragments.push_back(std::move(fragment));
  }
  if (unbounded != 1U) return Reason::FaceGraphDisconnected;
  return fragments;
}

} // namespace

const char *region_fill_fragments_failure_reason_name(
    const RegionFillFragmentsFailureReason reason) noexcept {
  switch (reason) {
  case Reason::SourceIndexUnavailable:
    return "source-index-unavailable";
  case Reason::PiecePointNotOnCarrier:
    return "piece-point-not-on-carrier";
  case Reason::FaceGraphNotPlanar:
    return "face-graph-not-planar";
  case Reason::FaceGraphDisconnected:
    return "face-graph-disconnected";
  case Reason::FragmentNotSimple:
    return "fragment-not-simple";
  case Reason::FragmentRegionAmbiguous:
    return "fragment-region-ambiguous";
  case Reason::FragmentNotListedByRegion:
    return "fragment-not-listed-by-region";
  case Reason::RegionFaceWithoutFragment:
    return "region-face-without-fragment";
  case Reason::ArcPieceNotCovered:
    return "arc-piece-not-covered";
  case Reason::ArcPieceOverlap:
    return "arc-piece-overlap";
  }
  return "unknown";
}

RegionFillFragmentsResult build_region_fill_fragments(
    const Eigen::MatrixXi &sourceFaces, const std::size_t sourceVertexCount,
    const SourceTopologyRegions &sourceAuthority,
    const GlobalTopologyPlan &topology) {
  const auto index = embedded_graph_topology_detail::build_source_index(
      sourceFaces, sourceVertexCount, sourceAuthority);
  if (!index) return failure(Reason::SourceIndexUnavailable);

  // Every point where an arc meets a source edge, and every face piece.
  std::map<authority::SourceEdgeTopologyKey, std::set<Point>> edgePoints;
  std::map<authority::SourceFaceTopologyKey, std::vector<FacePiece>> facePieces;
  std::map<authority::SourceEdgeTopologyKey, std::vector<EdgePiece>> edgePieces;
  for (const GlobalTopologyArc &arc : topology.arcs()) {
    for (const auto &piece : arc.sourcePath) {
      for (const Point *end : {&piece.first, &piece.second}) {
        if (const auto *edgePoint = std::get_if<authority::ExactSourceEdgePoint>(end)) {
          edgePoints[edgePoint->edge].insert(*end);
        }
      }
      if (const auto *face =
              std::get_if<authority::SourceFaceInteriorSupport>(&piece.carrier)) {
        if (index->faces.count(face->face) == 0U) {
          return failure(Reason::PiecePointNotOnCarrier, face->face);
        }
        facePieces[face->face].push_back(FacePiece{piece.first, piece.second, arc.id});
      } else if (const auto *edge =
                     std::get_if<authority::SourceEdgeSupport>(&piece.carrier)) {
        if (!edge_parameter(edge->edge, piece.first) ||
            !edge_parameter(edge->edge, piece.second)) {
          return failure(Reason::PiecePointNotOnCarrier);
        }
        edgePieces[edge->edge].push_back(EdgePiece{piece.first, piece.second, arc.id});
      } else {
        return failure(Reason::PiecePointNotOnCarrier);
      }
    }
  }

  const auto &regions = topology.regions();
  std::map<std::pair<authority::NetworkArcId, authority::Orientation>, std::size_t>
      regionByDart;
  std::map<authority::SourceFaceTopologyKey, std::vector<std::size_t>> listedBy;
  for (std::size_t r = 0U; r < regions.size(); ++r) {
    for (const auto &oriented : regions[r].boundary) {
      if (!regionByDart.emplace(std::pair{oriented.arc, oriented.orientation}, r).second) {
        return failure(Reason::FragmentRegionAmbiguous, std::nullopt, regions[r].id);
      }
    }
    for (const auto &face : regions[r].sourceFaces) listedBy[face].push_back(r);
  }

  std::vector<RegionFillDomain> domains;
  domains.reserve(regions.size());
  for (const auto &region : regions) domains.push_back(RegionFillDomain{region.id, {}});
  // Every source edge that carries an arc piece must be an edge of an indexed
  // face, so that no piece is left out of the face graphs.
  std::set<authority::SourceEdgeTopologyKey> faceEdges;
  for (const auto &[faceKey, face] : index->faces) {
    (void)faceKey;
    faceEdges.insert(face.edges.begin(), face.edges.end());
  }
  for (const auto &[edge, carried] : edgePieces) {
    (void)carried;
    if (faceEdges.count(edge) == 0U) return failure(Reason::ArcPieceNotCovered);
  }
  const std::vector<FacePiece> noPieces;
  for (const auto &[faceKey, face] : index->faces) {
    const auto pieces = facePieces.find(faceKey);
    std::vector<LocalPoint> points;
    auto built = face_fragments(face, pieces != facePieces.end() ? pieces->second : noPieces,
                                edgePoints, edgePieces, points);
    if (const auto *reason = std::get_if<Reason>(&built)) return failure(*reason, faceKey);
    for (const FaceFragment &fragment : std::get<std::vector<FaceFragment>>(built)) {
      std::set<std::size_t> owners;
      for (const auto &dart : fragment.pieceDarts) {
        const auto found = regionByDart.find(dart);
        if (found == regionByDart.end()) {
          return failure(Reason::FragmentRegionAmbiguous, faceKey);
        }
        owners.insert(found->second);
      }
      if (owners.empty()) {
        const auto listed = listedBy.find(faceKey);
        if (listed == listedBy.end() || listed->second.size() != 1U) {
          return failure(Reason::FragmentRegionAmbiguous, faceKey);
        }
        owners.insert(listed->second.front());
      }
      if (owners.size() != 1U) return failure(Reason::FragmentRegionAmbiguous, faceKey);
      const std::size_t owner = *owners.begin();
      const auto &listed = regions[owner].sourceFaces;
      if (std::find(listed.begin(), listed.end(), faceKey) == listed.end()) {
        return failure(Reason::FragmentNotListedByRegion, faceKey, regions[owner].id);
      }
      RegionFillFragment published{faceKey, face.vertices, {}, fragment.ringDarts};
      published.ring.reserve(fragment.ring.size());
      for (const std::size_t vertex : fragment.ring) {
        published.ring.push_back(
            RegionFillVertex{points[vertex].key, points[vertex].barycentric});
      }
      domains[owner].fragments.push_back(std::move(published));
    }
  }
  for (std::size_t r = 0U; r < regions.size(); ++r) {
    for (const auto &faceKey : regions[r].sourceFaces) {
      const auto &fragments = domains[r].fragments;
      if (std::none_of(fragments.begin(), fragments.end(),
                       [&](const RegionFillFragment &fragment) {
                         return fragment.face == faceKey;
                       })) {
        return failure(Reason::RegionFaceWithoutFragment, faceKey, regions[r].id);
      }
    }
  }
  return domains;
}

} // namespace directional::geometry
