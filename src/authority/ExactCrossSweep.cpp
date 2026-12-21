#include <directional/authority/ExactCrossSweep.h>

#include <directional/core/TriMesh.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <map>
#include <numeric>
#include <utility>
#include <variant>

namespace directional::authority {
namespace {

using Rational = FieldExactRational;
using Corners = std::array<ExactVector3, 3>;

Rational zero() { return Rational::from_integer(0); }

bool is_zero_vector(const ExactVector3 &v) {
  return v[0] == zero() && v[1] == zero() && v[2] == zero();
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

// Same cross: some ray of a's cross is a positive multiple of b.
bool same_cross(const ExactVector3 &normal, const ExactVector3 &a, const ExactVector3 &b) {
  for (const ExactVector3 &ray : face_cross_rays(normal, a)) {
    if (is_zero_vector(cross(ray, b)) && zero() < dot(ray, b)) return true;
  }
  return false;
}

// Representative sign as in face_candidate_set: the first nonzero coordinate is positive.
ExactVector3 with_positive_leading_coordinate(const ExactVector3 &v) {
  for (const Rational &coordinate : v) {
    if (coordinate < zero()) return {-v[0], -v[1], -v[2]};
    if (zero() < coordinate) return v;
  }
  return v;
}

ExactCrossSweepFailure refusal(const ExactCrossSweepErrorCode code) {
  ExactCrossSweepFailure failure{};
  failure.code = code;
  return failure;
}

ExactCrossSweepFailure tangent_ray_refusal(const ExactTangentRayErrorCode code,
                                           const std::size_t face,
                                           const std::optional<std::size_t> edge) {
  ExactCrossSweepFailure failure = refusal(ExactCrossSweepErrorCode::TangentRayRefused);
  failure.tangentRayCode = code;
  failure.face = face;
  failure.edge = edge;
  return failure;
}

struct RailEdge {
  HardRailId rail;
  std::size_t edge;
};

using MoveDecision = std::variant<FieldExactSignDecision, ExactCrossSweepFailure>;

} // namespace

ExactCrossSweepResult sweep_exact_cross_field(const TriMesh &mesh,
                                              const ExactCrossSweepConstraints &constraints,
                                              const ExactCrossSweepOptions &options) {
  if (!constraints.pinnedVertices.empty()) {
    ExactCrossSweepFailure failure = refusal(ExactCrossSweepErrorCode::UnsupportedHardConstraint);
    failure.vertex = constraints.pinnedVertices.front().index();
    return failure;
  }

  const std::size_t vertexCount = static_cast<std::size_t>(mesh.V.rows());
  const std::size_t faceCount = static_cast<std::size_t>(mesh.F.rows());
  const std::size_t edgeCount = static_cast<std::size_t>(mesh.EV.rows());

  std::map<std::pair<std::size_t, std::size_t>, std::size_t> edgeRowByEndpoints;
  for (std::size_t e = 0; e < edgeCount; ++e) {
    const auto a = static_cast<std::size_t>(mesh.EV(e, 0));
    const auto b = static_cast<std::size_t>(mesh.EV(e, 1));
    edgeRowByEndpoints.emplace(std::minmax(a, b), e);
  }
  const auto edgeRow = [&](const SourceEdgeTopologyKey &key) -> std::optional<std::size_t> {
    const auto found =
        edgeRowByEndpoints.find(std::minmax(key.first().index(), key.second().index()));
    if (found == edgeRowByEndpoints.end()) return std::nullopt;
    return found->second;
  };

  if (!constraints.softFeatureEdges.empty()) {
    ExactCrossSweepFailure failure = refusal(ExactCrossSweepErrorCode::UnsupportedSoftConstraint);
    failure.edge = edgeRow(constraints.softFeatureEdges.front());
    return failure;
  }

  std::vector<ExactVector3> vertexPoints(vertexCount);
  for (std::size_t v = 0; v < vertexCount; ++v) {
    const auto point = exact_point({mesh.V(v, 0), mesh.V(v, 1), mesh.V(v, 2)});
    if (!point) {
      ExactCrossSweepFailure failure = refusal(ExactCrossSweepErrorCode::NonFiniteVertex);
      failure.vertex = v;
      return failure;
    }
    vertexPoints[v] = *point;
  }

  // Faces: corners, normals, and the canonical order by sorted exact corners.
  std::vector<Corners> corners(faceCount);
  std::vector<ExactVector3> normals(faceCount);
  std::vector<Corners> sortedKeys(faceCount);
  for (std::size_t f = 0; f < faceCount; ++f) {
    for (std::size_t k = 0; k < 3; ++k) {
      corners[f][k] = vertexPoints[static_cast<std::size_t>(mesh.F(f, k))];
    }
    const auto normal = exact_face_normal(corners[f][0], corners[f][1], corners[f][2]);
    if (!normal.ok()) return tangent_ray_refusal(normal.error(), f, std::nullopt);
    normals[f] = normal.value();
    sortedKeys[f] = corners[f];
    std::sort(sortedKeys[f].begin(), sortedKeys[f].end());
  }
  std::vector<std::size_t> faceOrder(faceCount);
  std::iota(faceOrder.begin(), faceOrder.end(), std::size_t{0});
  std::stable_sort(faceOrder.begin(), faceOrder.end(), [&](std::size_t left, std::size_t right) {
    return sortedKeys[left] < sortedKeys[right];
  });
  std::vector<std::size_t> rank(faceCount);
  for (std::size_t position = 0; position < faceCount; ++position) {
    rank[faceOrder[position]] = position;
  }

  // Edges: canonical hinge vector (from the lower exact endpoint), interior flag, barrier flag.
  std::vector<ExactVector3> hinge(edgeCount);
  std::vector<bool> barrierEdge(edgeCount, false);
  std::vector<std::size_t> interiorEdges;
  for (std::size_t e = 0; e < edgeCount; ++e) {
    const auto v0 = static_cast<std::size_t>(mesh.EV(e, 0));
    const auto v1 = static_cast<std::size_t>(mesh.EV(e, 1));
    const bool ordered = vertexPoints[v1] < vertexPoints[v0];
    hinge[e] = ordered ? difference(vertexPoints[v0], vertexPoints[v1])
                       : difference(vertexPoints[v1], vertexPoints[v0]);
    if (mesh.EF(e, 1) >= 0) interiorEdges.push_back(e);
  }

  // Hard rails: every rail edge fixes its incident faces. A rail edge is a barrier hinge.
  std::vector<std::vector<RailEdge>> railEdgesOfFace(faceCount);
  for (const ExactHardRail &rail : constraints.hardRails) {
    for (const SourceEdgeTopologyKey &key : rail.sourceEdges) {
      const auto row = edgeRow(key);
      if (!row) {
        ExactCrossSweepFailure failure = refusal(ExactCrossSweepErrorCode::HardRailEdgeNotInMesh);
        failure.firstRail = rail.id;
        return failure;
      }
      barrierEdge[*row] = true;
      for (const int side : {0, 1}) {
        const int face = mesh.EF(*row, side);
        if (face >= 0) railEdgesOfFace[static_cast<std::size_t>(face)].push_back({rail.id, *row});
      }
    }
  }
  const auto railTangent = [&](const std::size_t edge) {
    return difference(vertexPoints[static_cast<std::size_t>(mesh.EV(edge, 1))],
                      vertexPoints[static_cast<std::size_t>(mesh.EV(edge, 0))]);
  };

  std::vector<bool> fixed(faceCount, false);
  std::vector<ExactVector3> rep(faceCount);
  std::vector<std::vector<ExactFaceCandidate>> candidates(faceCount);
  for (std::size_t f = 0; f < faceCount; ++f) {
    auto &railEdges = railEdgesOfFace[f];
    std::sort(railEdges.begin(), railEdges.end(), [](const RailEdge &left, const RailEdge &right) {
      return std::make_pair(left.rail.index(), left.edge) <
             std::make_pair(right.rail.index(), right.edge);
    });
    std::vector<ExactRailTangent> railTangents;
    for (const RailEdge &entry : railEdges) {
      railTangents.push_back(
          {static_cast<std::uint64_t>(entry.rail.index()), railTangent(entry.edge)});
    }
    const auto set = face_candidate_set(corners[f], railTangents);
    if (!set.ok()) return tangent_ray_refusal(set.error(), f, std::nullopt);
    if (set.value().empty()) {
      return tangent_ray_refusal(ExactTangentRayErrorCode::ZeroProjection, f, std::nullopt);
    }
    candidates[f] = set.value();

    if (railEdges.empty()) {
      rep[f] = with_positive_leading_coordinate(candidates[f].front().tangent);
      continue;
    }
    fixed[f] = true;
    const ExactVector3 first = railTangent(railEdges.front().edge);
    for (const RailEdge &entry : railEdges) {
      if (!same_cross(normals[f], first, railTangent(entry.edge))) {
        ExactCrossSweepFailure failure = refusal(ExactCrossSweepErrorCode::HardConstraintConflict);
        failure.face = f;
        failure.edge = entry.edge;
        failure.firstRail = railEdges.front().rail;
        failure.secondRail = entry.rail;
        return failure;
      }
    }
    rep[f] = with_positive_leading_coordinate(first);
  }

  // Non-barrier interior hinges incident to each face, with the face on the other side.
  std::vector<std::vector<std::pair<std::size_t, std::size_t>>> hingesOfFace(faceCount);
  for (const std::size_t e : interiorEdges) {
    if (barrierEdge[e]) continue;
    const auto a = static_cast<std::size_t>(mesh.EF(e, 0));
    const auto b = static_cast<std::size_t>(mesh.EF(e, 1));
    hingesOfFace[a].push_back({e, b});
    hingesOfFace[b].push_back({e, a});
  }

  const Rational unitWeight = Rational::from_integer(1);
  const auto decide_move = [&](const std::size_t f, const ExactVector3 &tangent) -> MoveDecision {
    std::vector<ExactHingeCandidateChange> changes;
    for (const auto &[edge, other] : hingesOfFace[f]) {
      const auto before = hinge_mismatch_term(hinge[edge], normals[f], rep[f], normals[other],
                                              rep[other], unitWeight);
      const auto after = hinge_mismatch_term(hinge[edge], normals[f], tangent, normals[other],
                                             rep[other], unitWeight);
      if (!before.ok()) return tangent_ray_refusal(before.error(), f, edge);
      if (!after.ok()) return tangent_ray_refusal(after.error(), f, edge);
      changes.push_back({before.value(), after.value()});
    }
    const auto decision = certified_energy_delta_sign(changes);
    if (!decision.ok()) return tangent_ray_refusal(decision.error(), f, std::nullopt);
    return decision.value();
  };

  ExactSweptCrossField field;
  for (std::size_t sweep = 1; sweep <= options.maxSweeps; ++sweep) {
    std::size_t movesThisSweep = 0;
    for (const std::size_t f : faceOrder) {
      if (fixed[f]) continue;
      for (const ExactFaceCandidate &candidate : candidates[f]) {
        const MoveDecision decision = decide_move(f, candidate.tangent);
        if (std::holds_alternative<ExactCrossSweepFailure>(decision)) {
          return std::get<ExactCrossSweepFailure>(decision);
        }
        if (certified_decrease(std::get<FieldExactSignDecision>(decision))) {
          rep[f] = with_positive_leading_coordinate(candidate.tangent);
          ++movesThisSweep;
          break;
        }
      }
    }
    field.sweepsRun = sweep;
    field.movesMade += movesThisSweep;
    if (movesThisSweep == 0) {
      field.converged = true;
      break;
    }
  }

  // Labels on every interior edge, in the canonical (lower face rank first) order.
  field.edgeLabels.assign(edgeCount, kNoEdgeMatchingLabel);
  field.edgeLabelForwardFaces.assign(edgeCount, -1);
  for (const std::size_t e : interiorEdges) {
    const auto a = static_cast<std::size_t>(mesh.EF(e, 0));
    const auto b = static_cast<std::size_t>(mesh.EF(e, 1));
    const std::size_t forward = rank[a] < rank[b] ? a : b;
    const std::size_t backward = forward == a ? b : a;
    const auto forwardLabel = nearest_branch_label(hinge[e], normals[forward], rep[forward],
                                                   normals[backward], rep[backward], true);
    const auto backwardLabel = nearest_branch_label(hinge[e], normals[backward], rep[backward],
                                                    normals[forward], rep[forward], false);
    if (!forwardLabel.ok()) return tangent_ray_refusal(forwardLabel.error(), forward, e);
    if (!backwardLabel.ok()) return tangent_ray_refusal(backwardLabel.error(), backward, e);
    const auto reciprocal = check_reciprocal_labels(forwardLabel.value(), backwardLabel.value());
    if (!reciprocal.ok()) return tangent_ray_refusal(reciprocal.error(), forward, e);
    field.edgeLabels[e] = reciprocal.value();
    field.edgeLabelForwardFaces[e] = static_cast<int>(forward);
  }

  field.faceRays = rep;
  return field;
}

} // namespace directional::authority
