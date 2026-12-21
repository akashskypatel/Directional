#include <directional/authority/ExactCrossIndex.h>
#include <directional/authority/ExactTangentRays.h>
#include <directional/authority/FieldExactSquareRoots.h>
#include <directional/core/TriMesh.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <map>
#include <numeric>
#include <utility>
#include <vector>

namespace directional::authority {
namespace {

using Rational = FieldExactRational;
using Rays = std::array<ExactVector3, 4>;

Rational zero() { return Rational::from_integer(0); }

int sign_of(const Rational &value) {
  if (value < zero()) return -1;
  return zero() < value ? 1 : 0;
}

Rational dot(const ExactVector3 &a, const ExactVector3 &b) {
  return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

ExactVector3 cross(const ExactVector3 &a, const ExactVector3 &b) {
  return {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]};
}

ExactVector3 difference(const ExactVector3 &a, const ExactVector3 &b) {
  return {a[0] - b[0], a[1] - b[1], a[2] - b[2]};
}

bool is_zero_vector(const ExactVector3 &v) {
  return v[0] == zero() && v[1] == zero() && v[2] == zero();
}

struct Face {
  std::array<std::size_t, 3> vertices;
  ExactVector3 normal;
  ExactVector3 ray;
  Rays cross;
};

/// One face of the star of the centre vertex, with its spokes in positive order:
/// the face is (centre, from, to) counterclockwise about its normal.
struct Sector {
  std::size_t face;
  std::size_t from;
  std::size_t to;
};

ExactCrossIndexFailure make_failure(const ExactCrossIndexErrorCode code,
                                    const std::optional<std::size_t> vertex = std::nullopt,
                                    const std::optional<std::size_t> face = std::nullopt) {
  ExactCrossIndexFailure failure{};
  failure.code = code;
  failure.vertex = vertex;
  failure.face = face;
  return failure;
}

ExactCrossIndexFailure tangent_ray_refusal(const ExactTangentRayErrorCode code,
                                           const std::optional<std::size_t> vertex,
                                           const std::optional<std::size_t> face) {
  ExactCrossIndexFailure failure = make_failure(ExactCrossIndexErrorCode::TangentRayRefused, vertex, face);
  failure.tangentRayCode = code;
  return failure;
}

std::pair<std::size_t, std::size_t> edge_key(const std::size_t a, const std::size_t b) {
  return a < b ? std::make_pair(a, b) : std::make_pair(b, a);
}

// Corners of a face that follow `centre` in its cyclic order.
std::pair<std::size_t, std::size_t> corners_after(const Face &face, const std::size_t centre) {
  for (std::size_t k = 0; k < 3; ++k) {
    if (face.vertices[k] == centre) {
      return {face.vertices[(k + 1) % 3], face.vertices[(k + 2) % 3]};
    }
  }
  return {centre, centre};
}

/**
 * Number of the four rays of a face's cross that lie in the half-open wedge
 * (from, to] of the face, measured counterclockwise about the normal. A ray on
 * `to` counts; a ray on `from` does not.
 */
int wedge_count(const Rays &rays, const ExactVector3 &from, const ExactVector3 &to,
                const ExactVector3 &normal) {
  int count = 0;
  for (const ExactVector3 &ray : rays) {
    const int leftOfFrom = sign_of(dot(cross(from, ray), normal));
    const int leftOfTo = sign_of(dot(cross(ray, to), normal));
    const bool onTo = leftOfTo == 0 && zero() < dot(ray, to);
    if (leftOfFrom > 0 && (leftOfTo > 0 || onTo)) ++count;
  }
  return count;
}

/**
 * Sign of the rotation from the face-f ray u to the partner w in the plane that
 * unfolds face g across the hinge spoke t. In that plane u has coordinates
 * (dot(t,u), cross(t,u).N_f / |N_f|) and w has (dot(t,w), cross(t,w).N_g / |N_g|),
 * up to the positive factor |t|. The sign of the cross product is
 * sign(a sqrt(A) - b sqrt(B)) with A = N_f.N_f, B = N_g.N_g.
 */
std::optional<int> rotation_sign(const ExactVector3 &spoke, const Face &f, const Face &g,
                                 const ExactVector3 &partner) {
  const Rational a = dot(spoke, f.ray) * dot(cross(spoke, partner), g.normal);
  const Rational b = dot(cross(spoke, f.ray), f.normal) * dot(spoke, partner);
  const auto decision = decide_rational_plus_square_root_sum(
      zero(), {FieldExactSquareRootTerm{a, dot(f.normal, f.normal)},
               FieldExactSquareRootTerm{-b, dot(g.normal, g.normal)}});
  if (!decision) return std::nullopt;
  switch (decision.value()) {
  case FieldExactSignDecision::Negative:
    return -1;
  case FieldExactSignDecision::Zero:
    return 0;
  case FieldExactSignDecision::Positive:
    return 1;
  case FieldExactSignDecision::Unresolved:
  case FieldExactSignDecision::WidthExceeded:
    return std::nullopt;
  }
  return std::nullopt;
}

/**
 * Signed passes of the four rays of face f across the hinge spoke t while the
 * cross is carried into face g by the rotation of sign `sigma`. Each ray e moves
 * to its partner e' = rays_g[q + partner]. For a counterclockwise move (sigma > 0)
 * the spoke counts when it lies in [e, e'); a clockwise move counts it, with sign
 * -1, when it lies in [e', e). In both arcs the counterclockwise-first endpoint is
 * included and the other endpoint is excluded.
 */
int hinge_count(const Face &f, const Face &g, const ExactVector3 &spoke, const int partner,
                const int sigma) {
  int count = 0;
  for (int q = 0; q < 4; ++q) {
    const ExactVector3 &e = f.cross[static_cast<std::size_t>(q)];
    const ExactVector3 &ePartner = g.cross[static_cast<std::size_t>((q + partner) % 4)];
    const int xe = sign_of(dot(spoke, e));
    const int ye = sign_of(dot(cross(spoke, e), f.normal));
    const int xp = sign_of(dot(spoke, ePartner));
    const int yp = sign_of(dot(cross(spoke, ePartner), g.normal));
    const int straddle = (ye * yp < 0 && xe > 0) ? 1 : 0;
    if (sigma > 0) {
      count += straddle + ((ye == 0 && xe > 0) ? 1 : 0);
    } else {
      count -= straddle + ((yp == 0 && xp > 0) ? 1 : 0);
    }
  }
  return count;
}

} // namespace

ExactVertexIndexResult exact_vertex_index_numerators(const TriMesh &mesh,
                                                     const ExactSweptCrossField &field) {
  const auto vertexCount = static_cast<std::size_t>(mesh.V.rows());
  const auto faceCount = static_cast<std::size_t>(mesh.F.rows());
  const auto edgeCount = static_cast<std::size_t>(mesh.EV.rows());
  if (field.faceRays.size() != faceCount || field.edgeLabels.size() != edgeCount) {
    return make_failure(ExactCrossIndexErrorCode::InvalidField);
  }

  std::vector<ExactVector3> points(vertexCount);
  for (std::size_t v = 0; v < vertexCount; ++v) {
    const auto row = static_cast<Eigen::Index>(v);
    const auto point = exact_point({mesh.V(row, 0), mesh.V(row, 1), mesh.V(row, 2)});
    if (!point) return make_failure(ExactCrossIndexErrorCode::InvalidVertex, v);
    points[v] = *point;
  }

  std::vector<Face> faces(faceCount);
  for (std::size_t f = 0; f < faceCount; ++f) {
    const auto row = static_cast<Eigen::Index>(f);
    for (std::size_t k = 0; k < 3; ++k) {
      faces[f].vertices[k] = static_cast<std::size_t>(mesh.F(row, static_cast<Eigen::Index>(k)));
    }
    const auto &[a, b, c] = faces[f].vertices;
    const auto normal = exact_face_normal(points[a], points[b], points[c]);
    if (!normal.ok()) return tangent_ray_refusal(normal.error(), std::nullopt, f);
    const ExactVector3 &ray = field.faceRays[f];
    if (is_zero_vector(ray) || !(dot(ray, normal.value()) == zero())) {
      return make_failure(ExactCrossIndexErrorCode::InvalidField, std::nullopt, f);
    }
    faces[f].normal = normal.value();
    faces[f].ray = ray;
    faces[f].cross = face_cross_rays(normal.value(), ray);
  }

  // The canonical order of the sweep: faces sorted by their sorted exact corners.
  std::vector<std::array<ExactVector3, 3>> sortedCorners(faceCount);
  for (std::size_t f = 0; f < faceCount; ++f) {
    sortedCorners[f] = {points[faces[f].vertices[0]], points[faces[f].vertices[1]],
                        points[faces[f].vertices[2]]};
    std::sort(sortedCorners[f].begin(), sortedCorners[f].end());
  }
  std::vector<std::size_t> order(faceCount);
  std::iota(order.begin(), order.end(), std::size_t{0});
  std::stable_sort(order.begin(), order.end(), [&](std::size_t left, std::size_t right) {
    return sortedCorners[left] < sortedCorners[right];
  });
  std::vector<std::size_t> rank(faceCount);
  for (std::size_t position = 0; position < faceCount; ++position) {
    rank[order[position]] = position;
  }

  std::map<std::pair<std::size_t, std::size_t>, std::size_t> edgeRow;
  for (std::size_t e = 0; e < edgeCount; ++e) {
    const auto row = static_cast<Eigen::Index>(e);
    edgeRow.emplace(edge_key(static_cast<std::size_t>(mesh.EV(row, 0)),
                             static_cast<std::size_t>(mesh.EV(row, 1))),
                    e);
    const bool interior = mesh.EF(row, 1) >= 0;
    if (interior && (field.edgeLabels[e] < 0 || field.edgeLabels[e] > 3)) {
      return make_failure(ExactCrossIndexErrorCode::InvalidField);
    }
  }

  std::vector<std::vector<std::size_t>> incident(vertexCount);
  for (std::size_t f = 0; f < faceCount; ++f) {
    for (const std::size_t v : faces[f].vertices) incident[v].push_back(f);
  }

  ExactVertexIndexNumerators numerators(vertexCount);
  for (std::size_t centre = 0; centre < vertexCount; ++centre) {
    if (mesh.isBoundaryVertex(static_cast<Eigen::Index>(centre)) != 0) continue;
    if (incident[centre].empty()) return make_failure(ExactCrossIndexErrorCode::NotClosedSurface, centre);

    // Walk the star: start at the first incident face, then cross each spoke.
    std::vector<Sector> star;
    const std::size_t start = incident[centre].front();
    const auto [startFrom, startTo] = corners_after(faces[start], centre);
    star.push_back(Sector{start, startFrom, startTo});
    std::size_t face = start;
    std::size_t next = startTo;
    while (true) {
      const auto edge = edgeRow.find(edge_key(centre, next));
      if (edge == edgeRow.end()) return make_failure(ExactCrossIndexErrorCode::NotClosedSurface, centre);
      const auto row = static_cast<Eigen::Index>(edge->second);
      if (mesh.EF(row, 1) < 0) return make_failure(ExactCrossIndexErrorCode::NotClosedSurface, centre);
      const auto a = static_cast<std::size_t>(mesh.EF(row, 0));
      const auto b = static_cast<std::size_t>(mesh.EF(row, 1));
      const std::size_t other = a == face ? b : a;
      if (other == start) {
        if (next != startFrom) return make_failure(ExactCrossIndexErrorCode::NotClosedSurface, centre);
        break;
      }
      if (star.size() >= incident[centre].size()) {
        return make_failure(ExactCrossIndexErrorCode::NotClosedSurface, centre);
      }
      const auto [from, to] = corners_after(faces[other], centre);
      if (from != next) return make_failure(ExactCrossIndexErrorCode::NotClosedSurface, centre);
      star.push_back(Sector{other, from, to});
      face = other;
      next = to;
    }
    if (star.size() != incident[centre].size()) {
      return make_failure(ExactCrossIndexErrorCode::NotClosedSurface, centre);
    }

    // k = 4 - W + H: W counts the rays passing the spokes inside the faces, H the
    // passes at the hinges. The residue of the transported labels must agree.
    const std::size_t sectorCount = star.size();
    int wedges = 0;
    int hinges = 0;
    std::vector<int> starLabels;
    starLabels.reserve(sectorCount);
    for (std::size_t i = 0; i < sectorCount; ++i) {
      const Sector &sector = star[i];
      const Face &f = faces[sector.face];
      const ExactVector3 from = difference(points[sector.from], points[centre]);
      const ExactVector3 spoke = difference(points[sector.to], points[centre]);
      wedges += wedge_count(f.cross, from, spoke, f.normal);

      const Sector &nextSector = star[(i + 1) % sectorCount];
      const Face &g = faces[nextSector.face];
      const bool forwardFirst = rank[sector.face] < rank[nextSector.face];
      const auto nearest = nearest_branch_label(spoke, f.normal, f.ray, g.normal, g.ray, forwardFirst);
      if (!nearest.ok()) return tangent_ray_refusal(nearest.error(), centre, sector.face);
      const int partner = nearest.value();

      const auto hinge = edgeRow.find(edge_key(centre, sector.to));
      const int stored = field.edgeLabels[hinge->second];
      starLabels.push_back(forwardFirst ? stored : (4 - stored) % 4);

      const auto sigma = rotation_sign(spoke, f, g, g.cross[static_cast<std::size_t>(partner)]);
      if (!sigma) return make_failure(ExactCrossIndexErrorCode::UnresolvedSign, centre, sector.face);
      if (sigma.value() != 0) hinges += hinge_count(f, g, spoke, partner, sigma.value());
    }

    const long long numerator = 4 - wedges + hinges;
    const int residue = static_cast<int>(((numerator % 4) + 4) % 4);
    if (quarter_turn_residue(starLabels) != residue) {
      return make_failure(ExactCrossIndexErrorCode::IndexResidueMismatch, centre);
    }
    numerators[centre] = static_cast<int>(numerator);
  }
  return numerators;
}

std::optional<ExactCrossIndexFailure>
check_poincare_hopf_index_sum(const TriMesh &mesh, const ExactVertexIndexNumerators &numerators) {
  const auto vertexCount = static_cast<std::size_t>(mesh.V.rows());
  const auto edgeCount = static_cast<std::size_t>(mesh.EV.rows());
  const auto faceCount = static_cast<std::size_t>(mesh.F.rows());
  if (numerators.size() != vertexCount) return make_failure(ExactCrossIndexErrorCode::InvalidField);
  for (std::size_t e = 0; e < edgeCount; ++e) {
    if (mesh.EF(static_cast<Eigen::Index>(e), 1) < 0) {
      return make_failure(ExactCrossIndexErrorCode::NotClosedSurface);
    }
  }
  std::int64_t indexSum = 0;
  for (std::size_t v = 0; v < vertexCount; ++v) {
    if (!numerators[v]) return make_failure(ExactCrossIndexErrorCode::NotClosedSurface, v);
    indexSum += *numerators[v];
  }
  const auto chi = static_cast<std::int64_t>(vertexCount) - static_cast<std::int64_t>(edgeCount) +
                   static_cast<std::int64_t>(faceCount);
  if (indexSum != 4 * chi) {
    ExactCrossIndexFailure failure = make_failure(ExactCrossIndexErrorCode::IndexSumMismatch);
    failure.indexSum = indexSum;
    failure.requiredIndexSum = 4 * chi;
    return failure;
  }
  return std::nullopt;
}

} // namespace directional::authority
