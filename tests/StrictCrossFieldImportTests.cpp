#include <directional/authority/PrescribedFieldImport.h>
#include <directional/core/TriMesh.h>
#include <directional/fields/CrossField.h>
#include <directional/numerics/ENumberGMP.h>
#include <directional/pipeline/RemeshPipeline.h>

#include <gtest/gtest.h>

#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

#include <Eigen/Core>

namespace {

using directional::TriMesh;
using directional::authority::FieldExactRational;
using directional::authority::FieldRecordProvenance;
using directional::authority::import_prescribed_records;
using directional::authority::check_exact_face_representatives;
using directional::authority::import_strict_cross_field;
using directional::authority::PrescribedRecordErrorCode;
using directional::authority::PrescribedVertexIndex;
using directional::authority::StrictCrossFieldErrorCode;
using directional::authority::StrictCrossFieldResult;
using directional::authority::ExactVector3;
using directional::authority::ExactCrossIndexErrorCode;
using directional::authority::ExactVertexIndexNumerators;
namespace detail = directional::authority::prescribed_field_import_detail;
using directional::fields::CrossFieldResult;
using Row = std::array<double, 12>;

TriMesh make_mesh(const std::vector<std::array<int, 3>> &vertices,
                  const std::vector<std::array<int, 3>> &faces) {
  Eigen::MatrixXd V(static_cast<Eigen::Index>(vertices.size()), 3);
  for (std::size_t v = 0; v < vertices.size(); ++v) {
    for (std::size_t k = 0; k < 3; ++k) {
      V(static_cast<Eigen::Index>(v), static_cast<Eigen::Index>(k)) = vertices[v][k];
    }
  }
  Eigen::MatrixXi F(static_cast<Eigen::Index>(faces.size()), 3);
  for (std::size_t f = 0; f < faces.size(); ++f) {
    for (std::size_t k = 0; k < 3; ++k) {
      F(static_cast<Eigen::Index>(f), static_cast<Eigen::Index>(k)) = faces[f][k];
    }
  }
  TriMesh mesh;
  mesh.set_mesh(V, F);
  return mesh;
}

// Two triangles of the unit square in the plane z = 0: edges 0..4, one interior (the diagonal).
TriMesh square_mesh() {
  return make_mesh({{0, 0, 0}, {1, 0, 0}, {1, 1, 0}, {0, 1, 0}}, {{0, 1, 2}, {0, 2, 3}});
}

std::size_t interior_edge(const TriMesh &mesh) {
  for (Eigen::Index e = 0; e < mesh.EV.rows(); ++e) {
    if (mesh.EF(e, 1) >= 0) return static_cast<std::size_t>(e);
  }
  return 0;
}

// Constant rays of the square: u0 = (1,0,0), u1 = N x u0 = (0,1,0), u2 = -u0, u3 = -u1.
Row square_row() { return {1, 0, 0, 0, 1, 0, -1, 0, 0, 0, -1, 0}; }

std::vector<Row> rows_of(const Eigen::MatrixXd &raw) {
  std::vector<Row> rows;
  for (Eigen::Index f = 0; f < raw.rows(); ++f) {
    Row row{};
    for (std::size_t k = 0; k < 12; ++k) row[k] = raw(f, static_cast<Eigen::Index>(k));
    rows.push_back(row);
  }
  return rows;
}

// A manual CrossFieldResult on the square: rays, a matching vector (one entry per edge) and
// empty singularities, with both as computed.
CrossFieldResult square_result(const int interiorLabel) {
  const TriMesh mesh = square_mesh();
  CrossFieldResult result;
  result.rawField = Eigen::MatrixXd(2, 12);
  for (Eigen::Index f = 0; f < 2; ++f) {
    for (std::size_t k = 0; k < 12; ++k) {
      result.rawField(f, static_cast<Eigen::Index>(k)) = square_row()[k];
    }
  }
  result.matching = Eigen::VectorXi::Zero(mesh.EV.rows());
  result.matching(static_cast<Eigen::Index>(interior_edge(mesh))) = interiorLabel;
  result.matchingComputed = true;
  result.singularCycles = Eigen::VectorXi(0);
  result.singularIndices = Eigen::VectorXi(0);
  result.singularitiesComputed = true;
  return result;
}

ENumber value_of(const long long n) { return ENumber(EInt(n)); }

// The cube of the E02-T11 fixture plus a disjoint open square. The cube is closed and its
// eight corners have exact index +1 (sum 8 = 4 chi); the square has no interior vertex.
// Every row is {d, N x d, -d, -(N x d)} with integer N and d, so the rays are exact.
struct MixedFixture {
  TriMesh mesh;
  std::vector<Row> rays;
  std::vector<ExactVector3> representatives;
};

// The E02-T11 cube: eight corners and twelve triangles (each of six squares split once).
std::vector<std::array<int, 3>> cube_points() {
  return {{0, 0, 0}, {1, 0, 0}, {1, 1, 0}, {0, 1, 0}, {0, 0, 1}, {1, 0, 1}, {1, 1, 1}, {0, 1, 1}};
}

std::vector<std::array<int, 3>> cube_faces() {
  return {{0, 2, 1}, {0, 3, 2}, {4, 5, 6}, {4, 6, 7}, {0, 1, 5}, {0, 5, 4},
          {3, 7, 6}, {3, 6, 2}, {0, 4, 7}, {0, 7, 3}, {1, 6, 5}, {1, 2, 6}};
}

MixedFixture mixed_fixture() {
  // The cube (rows 0..7) and an open square (rows 8..11) at x in [2,3].
  std::vector<std::array<int, 3>> points = cube_points();
  points.insert(points.end(), {{2, 0, 0}, {3, 0, 0}, {3, 1, 0}, {2, 1, 0}});
  // Cube faces 0..3 lie in z = const (d = x), 4..7 in y = const (d = z), 8..11 in x = const (d = y).
  std::vector<std::array<int, 3>> faces = cube_faces();
  faces.insert(faces.end(), {{8, 9, 10}, {8, 10, 11}});
  const std::vector<std::array<int, 3>> dirs = {
      {1, 0, 0}, {1, 0, 0}, {1, 0, 0}, {1, 0, 0}, {0, 0, 1}, {0, 0, 1}, {0, 0, 1}, {0, 0, 1},
      {0, 1, 0}, {0, 1, 0}, {0, 1, 0}, {0, 1, 0}, {1, 0, 0}, {1, 0, 0}};
  MixedFixture fixture{make_mesh(points, faces), {}, {}};
  for (std::size_t f = 0; f < faces.size(); ++f) {
    const auto sub = [&](const int a, const int b) {
      return std::array<int, 3>{points[faces[f][a]][0] - points[faces[f][b]][0],
                                points[faces[f][a]][1] - points[faces[f][b]][1],
                                points[faces[f][a]][2] - points[faces[f][b]][2]};
    };
    const auto e1 = sub(1, 0);
    const auto e2 = sub(2, 0);
    const std::array<int, 3> n = {e1[1] * e2[2] - e1[2] * e2[1], e1[2] * e2[0] - e1[0] * e2[2],
                                  e1[0] * e2[1] - e1[1] * e2[0]};
    const auto &d = dirs[f];
    const std::array<int, 3> cross = {n[1] * d[2] - n[2] * d[1], n[2] * d[0] - n[0] * d[2],
                                      n[0] * d[1] - n[1] * d[0]};
    Row row{};
    for (std::size_t k = 0; k < 3; ++k) {
      row[k] = d[k];
      row[3 + k] = cross[k];
      row[6 + k] = -d[k];
      row[9 + k] = -cross[k];
    }
    fixture.rays.push_back(row);
    fixture.representatives.push_back({FieldExactRational::from_integer(d[0]),
                                       FieldExactRational::from_integer(d[1]),
                                       FieldExactRational::from_integer(d[2])});
  }
  return fixture;
}

std::vector<int> int_array(const std::string &text, const std::string &key) {
  const auto start = text.find('[', text.find('"' + key + '"'));
  const auto end = text.find(']', start);
  std::string body = text.substr(start + 1, end - start - 1);
  for (char &c : body) {
    if (c == ',') c = ' ';
  }
  std::istringstream in(body);
  std::vector<int> values;
  int value = 0;
  while (in >> value) values.push_back(value);
  return values;
}

std::string read_text(const std::string &path) {
  std::ifstream in(path);
  std::stringstream buffer;
  buffer << in.rdbuf();
  return buffer.str();
}

TEST(StrictCrossFieldImport, RawRouteGeneratesMatchingAndSingularitiesWithProvenance) {
  const TriMesh mesh = square_mesh();
  const std::vector<Row> rays = {square_row(), square_row()};
  const StrictCrossFieldResult result = import_strict_cross_field(mesh, rays, nullptr);
  ASSERT_TRUE(result.ok()) << "refused with code " << static_cast<int>(result.failure().code);
  const auto &imported = result.value();
  ASSERT_EQ(imported.field.exactFaceRepresentatives.size(), 2u);
  EXPECT_EQ(imported.field.exactFaceRepresentatives[0][0], value_of(1));
  EXPECT_EQ(imported.records.matchingProvenance, FieldRecordProvenance::Generated);
  EXPECT_EQ(imported.records.singularityProvenance, FieldRecordProvenance::Generated);
  // Constant rays on two coplanar faces: the exact label of the interior edge is 0.
  EXPECT_EQ(imported.records.edgeLabels[interior_edge(mesh)], 0);
  for (const auto &index : imported.records.vertexIndices) {
    EXPECT_FALSE(index.has_value());
  }
}

TEST(StrictCrossFieldImport, ResultRouteRaysOneBitFromRawFieldAreInvalidResultShape) {
  const TriMesh mesh = square_mesh();
  const CrossFieldResult result = square_result(0);
  std::vector<Row> rays = rows_of(result.rawField);
  rays[1][4] = std::nextafter(rays[1][4], 2.0);
  const StrictCrossFieldResult refused = import_strict_cross_field(mesh, rays, &result);
  ASSERT_FALSE(refused.ok());
  EXPECT_EQ(refused.failure().code, StrictCrossFieldErrorCode::InvalidResultShape);
}

TEST(StrictCrossFieldImport, ResultRouteAcceptsFinalizedConsistentResult) {
  const TriMesh mesh = square_mesh();
  Eigen::MatrixXd raw(2, 12);
  for (Eigen::Index f = 0; f < 2; ++f) {
    for (std::size_t k = 0; k < 12; ++k) raw(f, static_cast<Eigen::Index>(k)) = square_row()[k];
  }
  const CrossFieldResult result = directional::pipeline::finalize_surface_cell_raw_cross_field(mesh, raw);
  const StrictCrossFieldResult imported = import_strict_cross_field(mesh, rows_of(result.rawField), &result);
  ASSERT_TRUE(imported.ok()) << "refused with code " << static_cast<int>(imported.failure().code);
  EXPECT_EQ(imported.value().records.matchingProvenance, FieldRecordProvenance::Prescribed);
  EXPECT_EQ(imported.value().records.singularityProvenance, FieldRecordProvenance::Prescribed);
  EXPECT_EQ(imported.value().records.edgeLabels[interior_edge(mesh)], 0);
}

TEST(StrictCrossFieldImport, ResultRouteRefusesContradictingMatchingAtItsEdge) {
  const TriMesh mesh = square_mesh();
  const CrossFieldResult result = square_result(1);
  const StrictCrossFieldResult imported = import_strict_cross_field(mesh, rows_of(result.rawField), &result);
  ASSERT_FALSE(imported.ok());
  EXPECT_EQ(imported.failure().code, StrictCrossFieldErrorCode::InvalidRecords);
  ASSERT_TRUE(imported.failure().record.has_value());
  EXPECT_EQ(imported.failure().record->code, PrescribedRecordErrorCode::PrescribedMatchingMismatch);
  EXPECT_EQ(imported.failure().record->edge, interior_edge(mesh));
}

TEST(StrictCrossFieldImport, ResultRouteWithoutComputedMatchingOrSingularitiesIsRefused) {
  const TriMesh mesh = square_mesh();
  CrossFieldResult noMatching = square_result(0);
  noMatching.matchingComputed = false;
  const StrictCrossFieldResult refusedMatching =
      import_strict_cross_field(mesh, rows_of(noMatching.rawField), &noMatching);
  ASSERT_FALSE(refusedMatching.ok());
  EXPECT_EQ(refusedMatching.failure().code, StrictCrossFieldErrorCode::MissingMatching);

  CrossFieldResult noSingularities = square_result(0);
  noSingularities.singularitiesComputed = false;
  const StrictCrossFieldResult refusedSingularities =
      import_strict_cross_field(mesh, rows_of(noSingularities.rawField), &noSingularities);
  ASSERT_FALSE(refusedSingularities.ok());
  EXPECT_EQ(refusedSingularities.failure().code, StrictCrossFieldErrorCode::MissingSingularities);
}

TEST(StrictCrossFieldImport, HandSetNonTangentOrZeroRepresentativeRefusesItsFace) {
  const TriMesh mesh = square_mesh();
  CrossFieldResult nonTangent = square_result(0);
  nonTangent.exactFaceRepresentativesComputed = true;
  // Face normal is (0,0,1): face 0 is tangent, face 1 is not (N . rep = 1).
  nonTangent.exactFaceRepresentatives = {
      {value_of(1), value_of(0), value_of(0)}, {value_of(0), value_of(0), value_of(1)}};
  const StrictCrossFieldResult refused =
      import_strict_cross_field(mesh, rows_of(nonTangent.rawField), &nonTangent);
  ASSERT_FALSE(refused.ok());
  EXPECT_EQ(refused.failure().code, StrictCrossFieldErrorCode::RepresentativeRefused);
  EXPECT_EQ(refused.failure().face, std::optional<std::size_t>(1));

  CrossFieldResult zero = square_result(0);
  zero.exactFaceRepresentativesComputed = true;
  zero.exactFaceRepresentatives = {
      {value_of(0), value_of(0), value_of(0)}, {value_of(1), value_of(0), value_of(0)}};
  const StrictCrossFieldResult refusedZero =
      import_strict_cross_field(mesh, rows_of(zero.rawField), &zero);
  ASSERT_FALSE(refusedZero.ok());
  EXPECT_EQ(refusedZero.failure().code, StrictCrossFieldErrorCode::RepresentativeRefused);
  EXPECT_EQ(refusedZero.failure().face, std::optional<std::size_t>(0));
}

// The trace's trust check. The import verifies representatives before tracing, so these cases reach
// the check only when a cross field is built without that verification.
TEST(StrictCrossFieldImport, RepresentativeGuardRefusesAbsentAndMiscountedRepresentatives) {
  const TriMesh mesh = square_mesh();
  CrossFieldResult absent = square_result(0);
  absent.exactFaceRepresentatives = {
      {value_of(1), value_of(0), value_of(0)}, {value_of(1), value_of(0), value_of(0)}};
  const auto refusedAbsent = check_exact_face_representatives(mesh, absent);
  ASSERT_TRUE(refusedAbsent.has_value());
  EXPECT_EQ(refusedAbsent->code, "RepresentativesAbsent");
  EXPECT_FALSE(refusedAbsent->face.has_value());

  CrossFieldResult miscounted = square_result(0);
  miscounted.exactFaceRepresentativesComputed = true;
  miscounted.exactFaceRepresentatives = {{value_of(1), value_of(0), value_of(0)}};
  const auto refusedCount = check_exact_face_representatives(mesh, miscounted);
  ASSERT_TRUE(refusedCount.has_value());
  EXPECT_EQ(refusedCount->code, "RepresentativeCountMismatch");
  EXPECT_FALSE(refusedCount->face.has_value());
}

TEST(StrictCrossFieldImport, RepresentativeGuardRefusesZeroAndNonTangentAtTheirFace) {
  const TriMesh mesh = square_mesh();
  // Face normal is (0,0,1): a zero representative and one with a normal component are refused.
  CrossFieldResult zero = square_result(0);
  zero.exactFaceRepresentativesComputed = true;
  zero.exactFaceRepresentatives = {
      {value_of(1), value_of(0), value_of(0)}, {value_of(0), value_of(0), value_of(0)}};
  const auto refusedZero = check_exact_face_representatives(mesh, zero);
  ASSERT_TRUE(refusedZero.has_value());
  EXPECT_EQ(refusedZero->code, "RepresentativeRefused");
  EXPECT_EQ(refusedZero->face, std::optional<std::size_t>(1));

  CrossFieldResult nonTangent = square_result(0);
  nonTangent.exactFaceRepresentativesComputed = true;
  nonTangent.exactFaceRepresentatives = {
      {value_of(1), value_of(0), value_of(0)}, {value_of(0), value_of(0), value_of(1)}};
  const auto refusedTangent = check_exact_face_representatives(mesh, nonTangent);
  ASSERT_TRUE(refusedTangent.has_value());
  EXPECT_EQ(refusedTangent->code, "RepresentativeRefused");
  EXPECT_EQ(refusedTangent->face, std::optional<std::size_t>(1));
}

TEST(StrictCrossFieldImport, RepresentativeGuardAcceptsTheImportedRepresentatives) {
  const TriMesh mesh = square_mesh();
  const std::vector<Row> rays = {square_row(), square_row()};
  const StrictCrossFieldResult imported = import_strict_cross_field(mesh, rays, nullptr);
  ASSERT_TRUE(imported.ok());
  CrossFieldResult field = square_result(0);
  field.exactFaceRepresentativesComputed = true;
  field.exactFaceRepresentatives = imported.value().field.exactFaceRepresentatives;
  EXPECT_FALSE(check_exact_face_representatives(mesh, field).has_value());
}

// 2 squared 13 times: 2^8192, tangent to face 0 and 8193 bits wide (the limit is 4096 bits).
ENumber wide_tangent_representative() {
  EInt power(2LL);
  for (int k = 0; k < 13; ++k) power = power * power;
  return ENumber(power);
}

TEST(StrictCrossFieldImport, HandSetRepresentativeWiderThanTheExactLimitIsRefusedAtItsFace) {
  const TriMesh mesh = square_mesh();
  CrossFieldResult result = square_result(0);
  result.exactFaceRepresentativesComputed = true;
  result.exactFaceRepresentatives = {
      {wide_tangent_representative(), value_of(0), value_of(0)},
      {value_of(1), value_of(0), value_of(0)}};
  const StrictCrossFieldResult refused =
      import_strict_cross_field(mesh, rows_of(result.rawField), &result);
  ASSERT_FALSE(refused.ok());
  EXPECT_EQ(refused.failure().code, StrictCrossFieldErrorCode::RepresentativeRefused);
  EXPECT_EQ(refused.failure().face, std::optional<std::size_t>(0));
}

TEST(StrictCrossFieldImport, HandSetValidRepresentativesAreKeptAsGiven) {
  const TriMesh mesh = square_mesh();
  CrossFieldResult result = square_result(0);
  result.exactFaceRepresentativesComputed = true;
  // Tangent and nonzero, but not the projection of ray 0 (which is (1,0,0)).
  result.exactFaceRepresentatives = {
      {value_of(3), value_of(0), value_of(0)}, {value_of(3), value_of(0), value_of(0)}};
  const StrictCrossFieldResult imported =
      import_strict_cross_field(mesh, rows_of(result.rawField), &result);
  ASSERT_TRUE(imported.ok()) << "refused with code " << static_cast<int>(imported.failure().code);
  EXPECT_EQ(imported.value().field.exactFaceRepresentatives[0][0], value_of(3));
  EXPECT_EQ(imported.value().field.exactFaceRepresentatives[1][0], value_of(3));
}

TEST(StrictCrossFieldImport, SphereResultWithDeclaredSingularitiesIsAcceptedAndPerturbedIndexRefused) {
  const std::string root = DIRECTIONAL_SOURCE_ROOT;
  const std::string base = root + "/benchmarks/fixtures/milestone-g/sphere_prescribed";
  std::istringstream objText(read_text(base + ".obj"));
  std::vector<std::array<double, 3>> points;
  std::vector<std::array<int, 3>> faces;
  for (std::string tag; objText >> tag;) {
    if (tag == "v") {
      std::array<double, 3> p{};
      objText >> p[0] >> p[1] >> p[2];
      points.push_back(p);
    } else if (tag == "f") {
      std::array<int, 3> f{};
      objText >> f[0] >> f[1] >> f[2];
      faces.push_back({f[0] - 1, f[1] - 1, f[2] - 1});
    } else {
      std::getline(objText, tag);
    }
  }
  Eigen::MatrixXd V(static_cast<Eigen::Index>(points.size()), 3);
  for (std::size_t v = 0; v < points.size(); ++v) {
    for (std::size_t k = 0; k < 3; ++k) V(static_cast<Eigen::Index>(v), static_cast<Eigen::Index>(k)) = points[v][k];
  }
  Eigen::MatrixXi F(static_cast<Eigen::Index>(faces.size()), 3);
  for (std::size_t f = 0; f < faces.size(); ++f) {
    for (std::size_t k = 0; k < 3; ++k) F(static_cast<Eigen::Index>(f), static_cast<Eigen::Index>(k)) = faces[f][k];
  }
  TriMesh mesh;
  mesh.set_mesh(V, F);

  std::istringstream rawText(read_text(base + ".rawfield"));
  int degree = 0;
  int rawFaces = 0;
  rawText >> degree >> rawFaces;
  Eigen::MatrixXd raw(rawFaces, 12);
  for (Eigen::Index f = 0; f < rawFaces; ++f) {
    for (std::size_t k = 0; k < 12; ++k) rawText >> raw(f, static_cast<Eigen::Index>(k));
  }

  const std::string meta = read_text(base + ".fieldmeta.json");
  const std::vector<int> vertices = int_array(meta, "singular_vertices");
  const std::vector<int> indices = int_array(meta, "singular_indices");
  ASSERT_EQ(vertices.size(), 8u);
  ASSERT_EQ(indices.size(), vertices.size());

  CrossFieldResult result = directional::pipeline::finalize_surface_cell_raw_cross_field(mesh, raw);
  result.singularCycles = Eigen::Map<const Eigen::VectorXi>(vertices.data(), static_cast<Eigen::Index>(vertices.size()));
  result.singularIndices = Eigen::Map<const Eigen::VectorXi>(indices.data(), static_cast<Eigen::Index>(indices.size()));
  result.singularitiesComputed = true;

  const StrictCrossFieldResult accepted = import_strict_cross_field(mesh, rows_of(result.rawField), &result);
  ASSERT_TRUE(accepted.ok()) << "refused with code " << static_cast<int>(accepted.failure().code);
  EXPECT_EQ(accepted.value().records.singularityProvenance, FieldRecordProvenance::Prescribed);
  ASSERT_EQ(accepted.value().records.vertexIndices.size(), 98u);
  EXPECT_EQ(accepted.value().records.vertexIndices[static_cast<std::size_t>(vertices[0])], std::optional<int>(1));

  result.singularIndices(0) = 2;
  const StrictCrossFieldResult perturbed = import_strict_cross_field(mesh, rows_of(result.rawField), &result);
  ASSERT_FALSE(perturbed.ok());
  EXPECT_EQ(perturbed.failure().code, StrictCrossFieldErrorCode::InvalidRecords);
  ASSERT_TRUE(perturbed.failure().record.has_value());
  EXPECT_EQ(perturbed.failure().record->code, PrescribedRecordErrorCode::PrescribedSingularityMismatch);
  EXPECT_EQ(perturbed.failure().record->vertex, std::optional<std::size_t>(static_cast<std::size_t>(vertices[0])));
}

TEST(StrictCrossFieldImport, ClosedCubeComponentChecksItsSuppliedIndexAndOpenSquareIsNotChecked) {
  const MixedFixture fixture = mixed_fixture();
  const StrictCrossFieldResult raw = import_strict_cross_field(fixture.mesh, fixture.rays, nullptr);
  ASSERT_TRUE(raw.ok()) << "refused with code " << static_cast<int>(raw.failure().code);
  const auto &indices = raw.value().records.vertexIndices;
  ASSERT_EQ(indices.size(), 12u);
  for (std::size_t v = 0; v < 8; ++v) {
    ASSERT_TRUE(indices[v].has_value()) << "vertex " << v;
    EXPECT_EQ(*indices[v], 1) << "vertex " << v;
  }
  for (std::size_t v = 8; v < 12; ++v) {
    EXPECT_FALSE(indices[v].has_value()) << "vertex " << v;
  }

  // A wrong supplied index on the closed cube is refused at that vertex.
  const auto wrong = import_prescribed_records(fixture.mesh, fixture.representatives, std::nullopt,
                                               std::vector<PrescribedVertexIndex>{{0, 2}});
  ASSERT_FALSE(wrong.ok());
  EXPECT_EQ(wrong.failure().code, PrescribedRecordErrorCode::PrescribedSingularityMismatch);
  EXPECT_EQ(wrong.failure().vertex, std::optional<std::size_t>(0));
}

// Two disjoint cubes: the second is the first translated by +5 in x (rows 8..15). With
// withOpenSquare, an open square at x in [10,11] follows (rows 16..19). Each cube is a closed
// triangulation with V = 8, E = 18, F = 12, so chi = 2 and 4 chi = 8.
TriMesh two_cube_mesh(const bool withOpenSquare) {
  std::vector<std::array<int, 3>> points = cube_points();
  std::vector<std::array<int, 3>> faces = cube_faces();
  for (const auto &p : cube_points()) points.push_back({p[0] + 5, p[1], p[2]});
  for (const auto &f : cube_faces()) faces.push_back({f[0] + 8, f[1] + 8, f[2] + 8});
  if (withOpenSquare) {
    points.insert(points.end(), {{10, 0, 0}, {11, 0, 0}, {11, 1, 0}, {10, 1, 0}});
    faces.insert(faces.end(), {{16, 17, 18}, {16, 18, 19}});
  }
  return make_mesh(points, faces);
}

ExactVertexIndexNumerators unit_numerators(const std::size_t count) {
  return ExactVertexIndexNumerators(count, std::optional<int>(1));
}

// Sets both face rows of a square result to one row.
void set_square_rays(CrossFieldResult &result, const Row &row) {
  for (Eigen::Index f = 0; f < 2; ++f) {
    for (std::size_t k = 0; k < 12; ++k) result.rawField(f, static_cast<Eigen::Index>(k)) = row[k];
  }
}

TEST(StrictCrossFieldImport, PerComponentPoincareHopfRefusesWhenOnlyTheTotalIsCorrect) {
  // Correct: each cube sums to 8, and the total 16 = 4 * (2 + 2). Move +4 from cube B to cube A:
  // A = 7 * 1 + 5 = 12, B = 7 * 1 - 3 = 4, total still 16. Vertex 0 (A) becomes 5, vertex 8 (B)
  // becomes -3. Both cubes are wrong, and the check stops at the first, so the row is 0 or 8.
  const TriMesh mesh = two_cube_mesh(false);
  ExactVertexIndexNumerators indices = unit_numerators(16);
  indices[0] = 5;
  indices[8] = -3;
  const auto refusal = detail::check_closed_components(mesh, indices);
  ASSERT_TRUE(refusal.has_value());
  EXPECT_EQ(refusal->code, PrescribedRecordErrorCode::IndexRefused);
  EXPECT_EQ(refusal->indexCode, ExactCrossIndexErrorCode::IndexSumMismatch);
  EXPECT_TRUE(refusal->vertex == std::optional<std::size_t>(0) ||
              refusal->vertex == std::optional<std::size_t>(8));
}

TEST(StrictCrossFieldImport, PerComponentPoincareHopfNamesTheFailingComponentSmallestRow) {
  // Cube A sums to 8. Vertex 8 becomes 5, so cube B sums to 7 * 1 + 5 = 12 != 8. Only B fails,
  // so the refusal names row 8, the smallest row of B.
  const TriMesh mesh = two_cube_mesh(false);
  ExactVertexIndexNumerators indices = unit_numerators(16);
  indices[8] = 5;
  const auto refusal = detail::check_closed_components(mesh, indices);
  ASSERT_TRUE(refusal.has_value());
  EXPECT_EQ(refusal->indexCode, ExactCrossIndexErrorCode::IndexSumMismatch);
  EXPECT_EQ(refusal->vertex, std::optional<std::size_t>(8));
}

TEST(StrictCrossFieldImport, PerComponentPoincareHopfAcceptsCorrectSumsAndSkipsOpenComponent) {
  // Both cubes sum to 8 (correct). The open square (rows 16..19) has indices 1, 1, 1, 0, sum 3,
  // which is not 4 chi = 4 * (4 - 5 + 2) = 4. It has boundary edges, so it is not checked.
  // The whole-mesh total would be 16 + 3 = 19 against 4 * (2 + 2 + 1) = 20.
  const TriMesh mesh = two_cube_mesh(true);
  ExactVertexIndexNumerators indices = unit_numerators(20);
  indices[19] = 0;
  EXPECT_FALSE(detail::check_closed_components(mesh, indices).has_value());
}

TEST(StrictCrossFieldImport, HandSetRepresentativeIsReportedAgainstItsOwnCross) {
  // Normal N = (0,0,1) on both faces. Ray 0 = (0,1,0), so its projection d0 = (0,1,0) and
  // N x d0 = (-1,0,0). Ray 1 = (-1,0,0) satisfies the sign rule: u1 . (N x d0) = 1 > 0.
  // Hand-set representative r = (3,0,0): tangent and nonzero. Its cross is N x r = (0,3,0).
  // Ray 0 against r: u0 x r = (0,0,-3), so the numerator is 9; |u0|^2 |r|^2 = 9; u0 . r = 0.
  // Ray 1 against N x r: u1 x (0,3,0) = (0,0,-3), numerator 9; |u1|^2 |N x r|^2 = 9; dot 0.
  // Ray 2 = -u0 against -r: (0,-1,0) x (-3,0,0) = (0,0,-3), so 9 / 9 and dot 0.
  // Ray 3 = -u1 against -(N x r): (1,0,0) x (0,-3,0) = (0,0,-3), so 9 / 9 and dot 0.
  // Against the projection of ray 0 (d0 = (0,1,0)) the first entry would instead be 0 / 1, sign +1.
  CrossFieldResult result = square_result(0);
  set_square_rays(result, {0, 1, 0, -1, 0, 0, 0, -1, 0, 1, 0, 0});
  result.exactFaceRepresentativesComputed = true;
  result.exactFaceRepresentatives = {{value_of(3), value_of(0), value_of(0)},
                                     {value_of(3), value_of(0), value_of(0)}};
  const StrictCrossFieldResult imported =
      import_strict_cross_field(square_mesh(), rows_of(result.rawField), &result);
  ASSERT_TRUE(imported.ok()) << "refused with code " << static_cast<int>(imported.failure().code);
  const auto &face0 = imported.value().field.discrepancies[0];
  EXPECT_TRUE(face0.primaryRay.squaredSineNumerator == FieldExactRational::from_integer(9));
  EXPECT_TRUE(face0.primaryRay.squaredSineDenominator == FieldExactRational::from_integer(9));
  EXPECT_EQ(face0.primaryRay.alignmentSign, 0);
  EXPECT_TRUE(face0.crossRay.squaredSineNumerator == FieldExactRational::from_integer(9));
  EXPECT_TRUE(face0.crossRay.squaredSineDenominator == FieldExactRational::from_integer(9));
  EXPECT_EQ(face0.crossRay.alignmentSign, 0);
  EXPECT_TRUE(face0.negatedPrimaryRay.squaredSineNumerator == FieldExactRational::from_integer(9));
  EXPECT_TRUE(face0.negatedCrossRay.squaredSineNumerator == FieldExactRational::from_integer(9));
}

TEST(StrictCrossFieldImport, HandSetRepresentativeAlongRayZeroReportsZeroSineAndPositiveSign) {
  // Ray 0 = (1,0,0) and the hand-set representative r = (3,0,0) are parallel. Ray 0 against r:
  // u0 x r = 0, so the numerator is 0; |u0|^2 |r|^2 = 9; u0 . r = 3 > 0, so the sign is +1.
  // Against the projection of ray 0 the denominator would be 1, not 9.
  CrossFieldResult result = square_result(0);
  result.exactFaceRepresentativesComputed = true;
  result.exactFaceRepresentatives = {{value_of(3), value_of(0), value_of(0)},
                                     {value_of(3), value_of(0), value_of(0)}};
  const StrictCrossFieldResult imported =
      import_strict_cross_field(square_mesh(), rows_of(result.rawField), &result);
  ASSERT_TRUE(imported.ok()) << "refused with code " << static_cast<int>(imported.failure().code);
  for (const std::size_t f : {std::size_t{0}, std::size_t{1}}) {
    const auto &primary = imported.value().field.discrepancies[f].primaryRay;
    EXPECT_TRUE(primary.squaredSineNumerator == FieldExactRational::from_integer(0)) << "face " << f;
    EXPECT_TRUE(primary.squaredSineDenominator == FieldExactRational::from_integer(9)) << "face " << f;
    EXPECT_EQ(primary.alignmentSign, 1) << "face " << f;
  }
}

} // namespace
