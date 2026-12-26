#include <directional/authority/ExactCrossSweep.h>
#include <directional/authority/ExactTangentRays.h>
#include <directional/authority/FieldExactSquareRoots.h>
#include <directional/core/TriMesh.h>

#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <map>
#include <utility>
#include <vector>

namespace {

using directional::TriMesh;
using directional::authority::ExactCrossSweepConstraints;
using directional::authority::ExactCrossSweepErrorCode;
using directional::authority::ExactCrossSweepOptions;
using directional::authority::ExactCrossSweepResult;
using directional::authority::ExactHardRail;
using directional::authority::ExactHingeCandidateChange;
using directional::authority::ExactSweptCrossField;
using directional::authority::ExactTangentRayErrorCode;
using directional::authority::ExactVector3;
using directional::authority::FieldExactRational;
using directional::authority::FieldExactSignDecision;
using directional::authority::HardRailId;
using directional::authority::SourceEdgeTopologyKey;
using directional::authority::SourceVertexId;
using directional::authority::certified_energy_delta_sign;
using directional::authority::check_reciprocal_labels;
using directional::authority::exact_face_normal;
using directional::authority::exact_point;
using directional::authority::face_candidate_set;
using directional::authority::hinge_mismatch_term;
using directional::authority::nearest_branch_label;
using directional::authority::sweep_exact_cross_field;

using Point = std::array<double, 3>;
using Rational = FieldExactRational;

Rational zero() { return Rational::from_integer(0); }

TriMesh make_mesh(const std::vector<Point> &vertices,
                  const std::vector<std::array<int, 3>> &faces) {
  Eigen::MatrixXd V(static_cast<Eigen::Index>(vertices.size()), 3);
  for (std::size_t v = 0; v < vertices.size(); ++v) {
    V.row(static_cast<Eigen::Index>(v)) << vertices[v][0], vertices[v][1], vertices[v][2];
  }
  Eigen::MatrixXi F(static_cast<Eigen::Index>(faces.size()), 3);
  for (std::size_t f = 0; f < faces.size(); ++f) {
    F.row(static_cast<Eigen::Index>(f)) << faces[f][0], faces[f][1], faces[f][2];
  }
  TriMesh mesh;
  mesh.set_mesh(V, F);
  return mesh;
}

// Square grid of 3x3 vertices with unit cells. Cell (i,j) is split along the
// diagonal a-c when i+j is even and along b-d otherwise. Vertex (1,1) is lifted by bump.
TriMesh grid_mesh(const double bump) {
  std::vector<Point> vertices;
  for (int j = 0; j < 3; ++j) {
    for (int i = 0; i < 3; ++i) {
      const double z = (i == 1 && j == 1) ? bump : 0.0;
      vertices.push_back({static_cast<double>(i), static_cast<double>(j), z});
    }
  }
  const auto id = [](int i, int j) { return 3 * j + i; };
  std::vector<std::array<int, 3>> faces;
  for (int j = 0; j < 2; ++j) {
    for (int i = 0; i < 2; ++i) {
      const int a = id(i, j), b = id(i + 1, j), c = id(i + 1, j + 1), d = id(i, j + 1);
      if ((i + j) % 2 == 0) {
        faces.push_back({a, b, c});
        faces.push_back({a, c, d});
      } else {
        faces.push_back({a, b, d});
        faces.push_back({b, c, d});
      }
    }
  }
  return make_mesh(vertices, faces);
}

ExactCrossSweepResult sweep(const TriMesh &mesh, const std::size_t maxSweeps,
                            const ExactCrossSweepConstraints &constraints = {}) {
  return sweep_exact_cross_field(mesh, constraints, ExactCrossSweepOptions{maxSweeps});
}

HardRailId rail_id(const std::uint64_t index) {
  return HardRailId::from_index(static_cast<std::int64_t>(index), 1000).value();
}

SourceEdgeTopologyKey edge_key(const std::int64_t a, const std::int64_t b) {
  return SourceEdgeTopologyKey::from_indices(a, b, 1000).value();
}

ExactHardRail rail(const std::uint64_t index, const std::vector<SourceEdgeTopologyKey> &edges) {
  return ExactHardRail{rail_id(index), edges};
}

ExactVector3 exact_row(const TriMesh &mesh, const std::size_t row) {
  const auto point = exact_point({mesh.V(static_cast<Eigen::Index>(row), 0),
                                  mesh.V(static_cast<Eigen::Index>(row), 1),
                                  mesh.V(static_cast<Eigen::Index>(row), 2)});
  return *point;
}

std::size_t face_count(const TriMesh &mesh) { return static_cast<std::size_t>(mesh.F.rows()); }
std::size_t edge_count(const TriMesh &mesh) { return static_cast<std::size_t>(mesh.EV.rows()); }

std::vector<ExactVector3> face_normals(const TriMesh &mesh) {
  std::vector<ExactVector3> normals;
  for (std::size_t f = 0; f < face_count(mesh); ++f) {
    const auto corner = [&](int k) {
      return exact_row(mesh, static_cast<std::size_t>(mesh.F(static_cast<Eigen::Index>(f), k)));
    };
    normals.push_back(exact_face_normal(corner(0), corner(1), corner(2)).value());
  }
  return normals;
}

struct InteriorHinge {
  std::size_t a;
  std::size_t b;
  ExactVector3 vector;
};

std::vector<InteriorHinge> interior_hinges(const TriMesh &mesh) {
  std::vector<InteriorHinge> hinges;
  for (std::size_t e = 0; e < edge_count(mesh); ++e) {
    const auto row = static_cast<Eigen::Index>(e);
    if (mesh.EF(row, 1) < 0) continue;
    const ExactVector3 from = exact_row(mesh, static_cast<std::size_t>(mesh.EV(row, 0)));
    const ExactVector3 to = exact_row(mesh, static_cast<std::size_t>(mesh.EV(row, 1)));
    hinges.push_back({static_cast<std::size_t>(mesh.EF(row, 0)),
                      static_cast<std::size_t>(mesh.EF(row, 1)),
                      {to[0] - from[0], to[1] - from[1], to[2] - from[2]}});
  }
  return hinges;
}

// Certified sign of the energy change from one field of representatives to another.
FieldExactSignDecision energy_change_sign(const TriMesh &mesh,
                                          const std::vector<ExactVector3> &from,
                                          const std::vector<ExactVector3> &to) {
  const auto normals = face_normals(mesh);
  std::vector<ExactHingeCandidateChange> changes;
  for (const InteriorHinge &hinge : interior_hinges(mesh)) {
    const auto before = hinge_mismatch_term(hinge.vector, normals[hinge.a], from[hinge.a],
                                            normals[hinge.b], from[hinge.b], Rational::from_integer(1));
    const auto after = hinge_mismatch_term(hinge.vector, normals[hinge.a], to[hinge.a],
                                           normals[hinge.b], to[hinge.b], Rational::from_integer(1));
    changes.push_back({before.value(), after.value()});
  }
  return certified_energy_delta_sign(changes).value();
}

// Total energy of a field whose hinge radicands are all 1 (unit normals): sum of (p+q)/d.
Rational total_energy_unit_radicands(const TriMesh &mesh, const std::vector<ExactVector3> &reps) {
  const auto normals = face_normals(mesh);
  Rational total = zero();
  for (const InteriorHinge &hinge : interior_hinges(mesh)) {
    const auto term = hinge_mismatch_term(hinge.vector, normals[hinge.a], reps[hinge.a],
                                          normals[hinge.b], reps[hinge.b], Rational::from_integer(1));
    EXPECT_TRUE(term.value().radicand == Rational::from_integer(1));
    total = total + (term.value().p + term.value().q) / term.value().denominator;
  }
  return total;
}

std::vector<ExactVector3> reps_of(const ExactSweptCrossField &field) { return field.faceRays; }

bool is_axis_direction(const ExactVector3 &v) {
  int nonzero = 0;
  for (const Rational &coordinate : v) {
    if (!(coordinate == zero())) ++nonzero;
  }
  return nonzero == 1;
}

bool same_ray(const ExactVector3 &a, const ExactVector3 &b) {
  return a[0] == b[0] && a[1] == b[1] && a[2] == b[2];
}

using FaceKey = std::array<Point, 3>;

FaceKey face_key(const TriMesh &mesh, const std::size_t f) {
  FaceKey key{};
  for (int k = 0; k < 3; ++k) {
    const auto row = static_cast<Eigen::Index>(mesh.F(static_cast<Eigen::Index>(f), k));
    key[static_cast<std::size_t>(k)] = {mesh.V(row, 0), mesh.V(row, 1), mesh.V(row, 2)};
  }
  std::sort(key.begin(), key.end());
  return key;
}

using EdgeKey = std::pair<Point, Point>;

// Result keyed by physical identity (corner coordinates), independent of row order.
std::map<FaceKey, ExactVector3> rays_by_face(const TriMesh &mesh, const ExactSweptCrossField &field) {
  std::map<FaceKey, ExactVector3> rays;
  for (std::size_t f = 0; f < face_count(mesh); ++f) rays.emplace(face_key(mesh, f), field.faceRays[f]);
  return rays;
}

std::map<EdgeKey, int> labels_by_edge(const TriMesh &mesh, const ExactSweptCrossField &field) {
  std::map<EdgeKey, int> labels;
  for (std::size_t e = 0; e < edge_count(mesh); ++e) {
    const auto row = static_cast<Eigen::Index>(e);
    Point p{mesh.V(mesh.EV(row, 0), 0), mesh.V(mesh.EV(row, 0), 1), mesh.V(mesh.EV(row, 0), 2)};
    Point q{mesh.V(mesh.EV(row, 1), 0), mesh.V(mesh.EV(row, 1), 1), mesh.V(mesh.EV(row, 1), 2)};
    if (q < p) std::swap(p, q);
    labels.emplace(EdgeKey{p, q}, field.edgeLabels[e]);
  }
  return labels;
}

// Faces in reverse row order, each corner list rotated by one.
TriMesh permuted_mesh(const TriMesh &mesh) {
  std::vector<Point> vertices;
  for (Eigen::Index v = 0; v < mesh.V.rows(); ++v) {
    vertices.push_back({mesh.V(v, 0), mesh.V(v, 1), mesh.V(v, 2)});
  }
  std::vector<std::array<int, 3>> faces;
  for (Eigen::Index f = mesh.F.rows() - 1; f >= 0; --f) {
    faces.push_back({mesh.F(f, 1), mesh.F(f, 2), mesh.F(f, 0)});
  }
  return make_mesh(vertices, faces);
}

} // namespace

// Two triangles on the square (0,0),(1,0),(1,1),(0,1) split along the diagonal from
// (0,0) to (1,1). Hand-derived seeds: face 0 takes (1,0,0) from its edge to (1,0);
// face 1 takes (0,1,0) from its edge to (0,1). Both lie in the axis cross, so the
// seed has zero energy and the first sweep makes no move. The diagonal is the
// only hinge; its canonical direction is (1,1,0), and the lower-key face is face 1.
// Forward (face 1 with ray (0,1,0), face 0 with ray (1,0,0)) gives D0 = 0 and
// D1 = 2, so the label is 1; the backward call gives 3, and 1 + 3 = 0 mod 4.
TEST(ExactCrossSweepTests, DiagonalSquareSeedIsAlreadyFlatAndLabelIsHandDerived) {
  const TriMesh mesh = make_mesh({{0, 0, 0}, {1, 0, 0}, {1, 1, 0}, {0, 1, 0}},
                                 {{0, 1, 2}, {0, 2, 3}});
  const auto result = sweep(mesh, 64);
  ASSERT_TRUE(result.ok());
  const ExactSweptCrossField &field = result.value();
  EXPECT_TRUE(field.converged);
  EXPECT_EQ(field.sweepsRun, 1U);
  EXPECT_EQ(field.movesMade, 0U);
  ASSERT_EQ(field.faceRays.size(), 2U);
  EXPECT_TRUE(same_ray(field.faceRays[0], {Rational::from_integer(1), zero(), zero()}));
  EXPECT_TRUE(same_ray(field.faceRays[1], {zero(), Rational::from_integer(1), zero()}));
  EXPECT_EQ(total_energy_unit_radicands(mesh, reps_of(field)), zero());
  int interiorLabels = 0;
  for (std::size_t e = 0; e < edge_count(mesh); ++e) {
    if (mesh.EF(static_cast<Eigen::Index>(e), 1) < 0) {
      EXPECT_EQ(field.edgeLabels[e], directional::authority::kNoEdgeMatchingLabel);
    } else {
      EXPECT_EQ(field.edgeLabels[e], 1);
      ++interiorLabels;
    }
  }
  EXPECT_EQ(interiorLabels, 1);
}

// Flat axis-aligned 2x2 grid: a flat seed can have diagonal crosses, so sweeps move
// faces to the axis cross. Zero energy and convergence are hand-derived; the axis
// cross is the only zero-energy state here. Labels depend on the representative gauge,
// so they are not asserted here.
TEST(ExactCrossSweepTests, FlatGridConvergesToZeroEnergyAxisCross) {
  const TriMesh mesh = grid_mesh(0.0);
  const auto result = sweep(mesh, 64);
  ASSERT_TRUE(result.ok());
  const ExactSweptCrossField &field = result.value();
  EXPECT_TRUE(field.converged);
  EXPECT_EQ(total_energy_unit_radicands(mesh, reps_of(field)), zero());
  for (const ExactVector3 &ray : field.faceRays) EXPECT_TRUE(is_axis_direction(ray));
}

// Physical identity: a row permutation with corner rotation gives the same rays per
// face and the same labels per edge, and the same sweep counts.
TEST(ExactCrossSweepTests, RowAndCornerRotationPermutationGivesSameFieldAndLabels) {
  const TriMesh mesh = grid_mesh(0.5);
  const TriMesh permuted = permuted_mesh(mesh);
  const auto original = sweep(mesh, 64);
  const auto reordered = sweep(permuted, 64);
  ASSERT_TRUE(original.ok());
  ASSERT_TRUE(reordered.ok());
  EXPECT_EQ(original.value().sweepsRun, reordered.value().sweepsRun);
  EXPECT_EQ(original.value().movesMade, reordered.value().movesMade);
  EXPECT_TRUE(original.value().converged);
  EXPECT_TRUE(reordered.value().converged);
  EXPECT_EQ(rays_by_face(mesh, original.value()).size(), face_count(mesh));
  const auto originalRays = rays_by_face(mesh, original.value());
  const auto reorderedRays = rays_by_face(permuted, reordered.value());
  ASSERT_EQ(originalRays.size(), reorderedRays.size());
  for (const auto &[key, ray] : originalRays) {
    ASSERT_TRUE(reorderedRays.count(key) == 1);
    EXPECT_TRUE(same_ray(ray, reorderedRays.at(key)));
  }
  EXPECT_EQ(labels_by_edge(mesh, original.value()), labels_by_edge(permuted, reordered.value()));
}

// Two triangles (0,0),(1,0),(0,1) and (1,0),(1,1),(0,1), split along the anti-diagonal.
// The second face's seed is the 45-degree cross of its edge to (1,0), so the hinge
// has energy 1/2 at the seed. A rail on the boundary edge (0,0)-(0,1) fixes the first
// face to the axis cross with representative (0,1,0). Hand-derived: the second face
// moves in sweep 1 to (1,0,0), the first edge of its axis cross in declared order
// after the zero-delta seed. Sweep 2 makes no move.
TEST(ExactCrossSweepTests, HardRailKeepsItsCrossWhileNeighbourMovesToIt) {
  const TriMesh mesh = make_mesh({{0, 0, 0}, {1, 0, 0}, {0, 1, 0}, {1, 1, 0}},
                                 {{0, 1, 2}, {1, 3, 2}});
  ExactCrossSweepConstraints constraints;
  constraints.hardRails.push_back(rail(1, {edge_key(0, 2)}));
  const auto result = sweep(mesh, 64, constraints);
  ASSERT_TRUE(result.ok());
  const ExactSweptCrossField &field = result.value();
  EXPECT_TRUE(field.converged);
  EXPECT_EQ(field.sweepsRun, 2U);
  EXPECT_EQ(field.movesMade, 1U);
  EXPECT_TRUE(same_ray(field.faceRays[0], {zero(), Rational::from_integer(1), zero()}));
  EXPECT_TRUE(same_ray(field.faceRays[1], {Rational::from_integer(1), zero(), zero()}));
  EXPECT_EQ(total_energy_unit_radicands(mesh, reps_of(field)), zero());
}

// Face 0 is (0,0),(2,0),(1,1) and face 1 is glued along its edge (2,0)-(1,1). Face 0
// carries two boundary rails with tangents (2,0,0) and (1,1,0), whose crosses differ:
// face 0 is refused, naming both rails.
TEST(ExactCrossSweepTests, HardConstraintConflictNamesFaceAndBothRails) {
  const TriMesh mesh =
      make_mesh({{0, 0, 0}, {2, 0, 0}, {1, 1, 0}, {2, 2, 0}}, {{0, 1, 2}, {2, 1, 3}});
  ExactCrossSweepConstraints constraints;
  constraints.hardRails.push_back(rail(1, {edge_key(0, 1)}));
  constraints.hardRails.push_back(rail(2, {edge_key(0, 2)}));
  const auto result = sweep(mesh, 64, constraints);
  ASSERT_FALSE(result.ok());
  EXPECT_EQ(result.failure().code, ExactCrossSweepErrorCode::HardConstraintConflict);
  EXPECT_EQ(result.failure().face, std::optional<std::size_t>{0});
  EXPECT_TRUE(result.failure().edge.has_value());
  EXPECT_EQ(result.failure().firstRail, std::optional<HardRailId>{rail_id(1)});
  EXPECT_EQ(result.failure().secondRail, std::optional<HardRailId>{rail_id(2)});
}

// Two rails that share a right-angle corner have equivalent crosses: no conflict.
TEST(ExactCrossSweepTests, RightAngleRailsOnOneFaceAreEquivalentNotConflicting) {
  const TriMesh mesh =
      make_mesh({{0, 0, 0}, {2, 0, 0}, {0, 1, 0}, {2, 2, 0}}, {{0, 1, 2}, {2, 1, 3}});
  ExactCrossSweepConstraints constraints;
  constraints.hardRails.push_back(rail(1, {edge_key(0, 1)}));
  constraints.hardRails.push_back(rail(2, {edge_key(0, 2)}));
  const auto result = sweep(mesh, 64, constraints);
  ASSERT_TRUE(result.ok());
  EXPECT_TRUE(same_ray(result.value().faceRays[0], {Rational::from_integer(2), zero(), zero()}));
}

TEST(ExactCrossSweepTests, PinnedVertexIsRefusedAsUnsupportedHardConstraint) {
  const TriMesh mesh =
      make_mesh({{0, 0, 0}, {2, 0, 0}, {0, 1, 0}, {2, 2, 0}}, {{0, 1, 2}, {2, 1, 3}});
  ExactCrossSweepConstraints constraints;
  constraints.pinnedVertices.push_back(SourceVertexId::from_index(1, 3).value());
  const auto result = sweep(mesh, 64, constraints);
  ASSERT_FALSE(result.ok());
  EXPECT_EQ(result.failure().code, ExactCrossSweepErrorCode::UnsupportedHardConstraint);
  EXPECT_EQ(result.failure().vertex, std::optional<std::size_t>{1});
}

TEST(ExactCrossSweepTests, SoftFeatureIsRefusedAsUnsupportedSoftConstraintNamingItsEdge) {
  const TriMesh mesh =
      make_mesh({{0, 0, 0}, {2, 0, 0}, {0, 1, 0}, {2, 2, 0}}, {{0, 1, 2}, {2, 1, 3}});
  ExactCrossSweepConstraints constraints;
  constraints.softFeatureEdges.push_back(edge_key(0, 1));
  const auto result = sweep(mesh, 64, constraints);
  ASSERT_FALSE(result.ok());
  EXPECT_EQ(result.failure().code, ExactCrossSweepErrorCode::UnsupportedSoftConstraint);
  ASSERT_TRUE(result.failure().edge.has_value());
  const auto row = static_cast<Eigen::Index>(*result.failure().edge);
  EXPECT_EQ(mesh.EV(row, 0) + mesh.EV(row, 1), 1);
}

TEST(ExactCrossSweepTests, RailOnANonEdgeIsRefused) {
  const TriMesh mesh = make_mesh({{0, 0, 0}, {1, 0, 0}, {1, 1, 0}, {0, 1, 0}},
                                 {{0, 1, 2}, {0, 2, 3}});
  ExactCrossSweepConstraints constraints;
  constraints.hardRails.push_back(rail(1, {edge_key(1, 3)}));
  const auto result = sweep(mesh, 64, constraints);
  ASSERT_FALSE(result.ok());
  EXPECT_EQ(result.failure().code, ExactCrossSweepErrorCode::HardRailEdgeNotInMesh);
  EXPECT_EQ(result.failure().firstRail, std::optional<HardRailId>{rail_id(1)});
}

// maxSweeps == 0 returns the seed unchanged: the first candidate of each free face.
TEST(ExactCrossSweepTests, ZeroSweepLimitReturnsSeedUnconverged) {
  const TriMesh mesh = grid_mesh(0.5);
  const auto result = sweep(mesh, 0);
  ASSERT_TRUE(result.ok());
  const ExactSweptCrossField &field = result.value();
  EXPECT_FALSE(field.converged);
  EXPECT_EQ(field.sweepsRun, 0U);
  EXPECT_EQ(field.movesMade, 0U);
  for (std::size_t f = 0; f < face_count(mesh); ++f) {
    const auto corners = [&](int k) {
      return exact_row(mesh, static_cast<std::size_t>(mesh.F(static_cast<Eigen::Index>(f), k)));
    };
    const auto seed = face_candidate_set({corners(0), corners(1), corners(2)}, {}).value();
    EXPECT_TRUE(same_ray(field.faceRays[f], seed.front().tangent));
  }
}

// Strict decrease: the sweep limit is raised one sweep at a time. Between consecutive
// limits the certified energy change is Negative when the later run moved more faces,
// and Zero when it made no further move. The seed-to-final change is Negative.
TEST(ExactCrossSweepTests, EveryMovingSweepCertifiesAStrictEnergyDecrease) {
  const TriMesh mesh = grid_mesh(0.5);
  std::vector<ExactSweptCrossField> fields;
  for (std::size_t limit = 0; limit <= 64; ++limit) {
    const auto result = sweep(mesh, limit);
    ASSERT_TRUE(result.ok());
    fields.push_back(result.value());
    if (result.value().converged) break;
  }
  ASSERT_TRUE(fields.back().converged);
  ASSERT_GT(fields.back().movesMade, 0U);
  for (std::size_t k = 0; k + 1 < fields.size(); ++k) {
    const auto decision =
        energy_change_sign(mesh, reps_of(fields[k]), reps_of(fields[k + 1]));
    if (fields[k + 1].movesMade > fields[k].movesMade) {
      EXPECT_EQ(decision, FieldExactSignDecision::Negative) << "sweep limit " << k;
    } else {
      EXPECT_EQ(decision, FieldExactSignDecision::Zero) << "sweep limit " << k;
    }
  }
  EXPECT_EQ(energy_change_sign(mesh, reps_of(fields.front()), reps_of(fields.back())),
            FieldExactSignDecision::Negative);
}

// A fold: a 90-degree hinge between (0,0,0),(1,0,0),(0,1,0) and (1,0,0),(0,0,0),(0,0,1).
// The output must pass reciprocity on every interior edge, checked here independently.
TEST(ExactCrossSweepTests, FoldMeshRunsAndEveryInteriorEdgePassesReciprocity) {
  const TriMesh mesh = make_mesh({{0, 0, 0}, {1, 0, 0}, {0, 1, 0}, {0, 0, 1}},
                                 {{0, 1, 2}, {1, 0, 3}});
  const auto result = sweep(mesh, 64);
  ASSERT_TRUE(result.ok());
  const ExactSweptCrossField &field = result.value();
  EXPECT_TRUE(field.converged);
  const auto normals = face_normals(mesh);
  std::size_t interiorEdges = 0;
  for (std::size_t e = 0; e < edge_count(mesh); ++e) {
    const auto row = static_cast<Eigen::Index>(e);
    if (mesh.EF(row, 1) < 0) continue;
    ++interiorEdges;
    const std::size_t a = static_cast<std::size_t>(mesh.EF(row, 0));
    const std::size_t b = static_cast<std::size_t>(mesh.EF(row, 1));
    const ExactVector3 from = exact_row(mesh, static_cast<std::size_t>(mesh.EV(row, 0)));
    const ExactVector3 to = exact_row(mesh, static_cast<std::size_t>(mesh.EV(row, 1)));
    const ExactVector3 hinge{to[0] - from[0], to[1] - from[1], to[2] - from[2]};
    const std::size_t lower = face_key(mesh, a) < face_key(mesh, b) ? a : b;
    const std::size_t upper = lower == a ? b : a;
    const auto forward = nearest_branch_label(hinge, normals[lower], field.faceRays[lower],
                                              normals[upper], field.faceRays[upper], true);
    const auto backward = nearest_branch_label(hinge, normals[upper], field.faceRays[upper],
                                               normals[lower], field.faceRays[lower], false);
    ASSERT_TRUE(forward.ok());
    ASSERT_TRUE(backward.ok());
    const auto reciprocal = check_reciprocal_labels(forward.value(), backward.value());
    ASSERT_TRUE(reciprocal.ok());
    EXPECT_EQ(field.edgeLabels[e], reciprocal.value());
  }
  EXPECT_EQ(interiorEdges, 1U);
}
