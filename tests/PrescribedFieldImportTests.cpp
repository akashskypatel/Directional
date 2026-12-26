#include <directional/authority/PrescribedFieldImport.h>
#include <directional/core/TriMesh.h>

#include <gtest/gtest.h>

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <utility>
#include <vector>

#include <Eigen/Core>

namespace {

using directional::TriMesh;
using directional::authority::FieldExactRational;
using directional::authority::import_prescribed_rays;
using directional::authority::PrescribedFieldErrorCode;
using directional::authority::PrescribedFieldImportResult;
using directional::authority::PrescribedRayDiscrepancy;
using directional::authority::PrescribedRayMode;
using Point = std::array<double, 3>;
using Row = std::array<double, 12>;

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

Row row(const Point &u0, const Point &u1, const Point &u2, const Point &u3) {
  return {u0[0], u0[1], u0[2], u1[0], u1[1], u1[2], u2[0], u2[1], u2[2], u3[0], u3[1], u3[2]};
}

// Two triangles sharing the edge (0,0,0)-(1,0,0) with opposite directions, so the mesh is
// consistently oriented. Face 0 lies in the plane z = 0 with normal (0, 0, 1). Face 1 has
// corners (1,0,0), (0,0,0), (0,1,1) with normal (0, 1, -1).
TriMesh two_face_mesh() {
  return make_mesh({{0, 0, 0}, {1, 0, 0}, {0, 1, 0}, {0, 1, 1}}, {{0, 1, 2}, {1, 0, 3}});
}

// A quad patch whose faces have the given corner tuples; face 0 is the first triangle.
TriMesh patch_mesh(const Point &a, const Point &b, const Point &c, const Point &d) {
  return make_mesh({a, b, c, d}, {{0, 1, 2}, {1, 0, 3}});
}

// Exact cross of face 0: d = (1, 0, 0), N x d = (0, 1, 0), so the rays are plane.rawfield's row.
Row axis_cross_row() { return row({1, 0, 0}, {0, 1, 0}, {-1, 0, 0}, {0, -1, 0}); }

// Exact cross of face 1: u0 = (2, 0, 0), N x u0 = (0, -2, -2), so u1 = (1/2)(N x u0),
// u2 = -(3/2) u0 and u3 = -(1/2)(N x u0).
Row tilted_cross_row() { return row({2, 0, 0}, {0, -1, -1}, {-3, 0, 0}, {0, 1, 1}); }

ENumber exact_value(const std::int64_t numerator, const std::int64_t denominator) {
  const FieldExactRational value = *FieldExactRational::from_ratio(numerator, denominator);
  return ENumber(value.exact_numerator(), value.exact_denominator(), true);
}

FieldExactRational rational(const std::int64_t numerator, const std::int64_t denominator) {
  return *FieldExactRational::from_ratio(numerator, denominator);
}

void expect_discrepancy(const PrescribedRayDiscrepancy &actual,
                        const FieldExactRational &squaredSineNumerator,
                        const FieldExactRational &squaredSineDenominator, const int alignmentSign) {
  EXPECT_TRUE(actual.squaredSineNumerator == squaredSineNumerator);
  EXPECT_TRUE(actual.squaredSineDenominator == squaredSineDenominator);
  EXPECT_EQ(actual.alignmentSign, alignmentSign);
}

bool same_bits(const Row &a, const Row &b) {
  for (std::size_t i = 0; i < a.size(); ++i) {
    if (std::bit_cast<std::uint64_t>(a[i]) != std::bit_cast<std::uint64_t>(b[i])) return false;
  }
  return true;
}

void expect_refused(const PrescribedFieldImportResult &result,
                    const PrescribedFieldErrorCode code, const std::size_t face) {
  ASSERT_FALSE(result.ok());
  EXPECT_EQ(result.failure().code, code);
  ASSERT_TRUE(result.failure().face.has_value());
  EXPECT_EQ(*result.failure().face, face);
}

const double kNaN = std::numeric_limits<double>::quiet_NaN();
const double kInf = std::numeric_limits<double>::infinity();

} // namespace

TEST(PrescribedFieldImport, ExactRaysKeepRepresentativeAndSuppliedBytes) {
  const TriMesh mesh = two_face_mesh();
  const std::vector<Row> rows = {axis_cross_row(), tilted_cross_row()};

  const auto result = import_prescribed_rays(mesh, rows, PrescribedRayMode::ExactRays);

  ASSERT_TRUE(result.ok());
  const auto &field = result.value();
  ASSERT_EQ(field.exactFaceRepresentatives.size(), 2U);
  // d = u0 exactly, including the scale of the tilted face's primary ray.
  EXPECT_TRUE(field.exactFaceRepresentatives[0] ==
              (std::array<ENumber, 3>{exact_value(1, 1), exact_value(0, 1), exact_value(0, 1)}));
  EXPECT_TRUE(field.exactFaceRepresentatives[1] ==
              (std::array<ENumber, 3>{exact_value(2, 1), exact_value(0, 1), exact_value(0, 1)}));
  ASSERT_EQ(field.publishedRays.size(), 2U);
  EXPECT_TRUE(same_bits(field.publishedRays[0], rows[0]));
  EXPECT_TRUE(same_bits(field.publishedRays[1], rows[1]));
  EXPECT_TRUE(field.discrepancies.empty());
}

TEST(PrescribedFieldImport, SampledPrimaryReconstructsFromExactProjection) {
  // Face 1 carries an exact cross, so the mesh has both kinds of face.
  const TriMesh mesh = two_face_mesh();
  // Face 0 has N = (0, 0, 1), so d = (N.N)u0 - (N.u0)N = (3, 1/16, 0) and w = N x d =
  // (-1/16, 3, 0). The reconstructed rays are d, w, -d and -w. The supplied rays are
  // u0 = (3, 1/16, 1/8), u1 = (-1/16, 3, 1/16), u2 = (6, 1/8, 0) = 2d and u3 = (1/16, -3, -1/16).
  // Derivations, with |u|^2 |r|^2 as the denominator and u x r as the numerator:
  //  u0 vs d:  u0 x d = (-1/128, 3/8, 0), so |u0 x d|^2 = 2305/16384. |u0|^2 = 2309/256 and
  //            |d|^2 = 2305/256, so the denominator is 5322245/65536 and sin^2 = 4/2309.
  //            u0 . d = 2305/256 > 0, so the sign is +1.
  //  u1 vs w:  u1 x w = (-3/16, -1/256, 0), so the numerator is 2305/65536. |u1|^2 = 2306/256 and
  //            |w|^2 = 2305/256, so the denominator is 5315330/65536 and sin^2 = 1/2306.
  //            u1 . w = 2305/256 > 0, so the sign is +1.
  //  u2 vs -d: u2 = -2(-d), so the numerator is 0. |u2|^2 = 2305/64 and |d|^2 = 2305/256, so the
  //            denominator is 5313025/16384. u2 . (-d) = -2305/128 < 0, so the sign is -1.
  //  u3 vs -w: u3 = (1/16, -3, -1/16) and -w = (1/16, -3, 0). u3 x (-w) = (-3/16, -1/256, 0), so
  //            the numerator is 2305/65536. The denominator is 5315330/65536, so sin^2 = 1/2306.
  //            u3 . (-w) = 2305/256 > 0, so the sign is +1.
  const Row sampled = row({3, 0.0625, 0.125}, {-0.0625, 3, 0.0625}, {6, 0.125, 0},
                          {0.0625, -3, -0.0625});
  const auto result = import_prescribed_rays(mesh, {sampled, tilted_cross_row()},
                                             PrescribedRayMode::SampledPrimary);

  ASSERT_TRUE(result.ok());
  const auto &field = result.value();
  ASSERT_EQ(field.exactFaceRepresentatives.size(), 2U);
  EXPECT_TRUE(field.exactFaceRepresentatives[0] ==
              (std::array<ENumber, 3>{exact_value(3, 1), exact_value(1, 16), exact_value(0, 1)}));
  EXPECT_TRUE(same_bits(field.publishedRays[0], sampled));

  ASSERT_EQ(field.discrepancies.size(), 2U);
  const auto &face0 = field.discrepancies[0];
  expect_discrepancy(face0.primaryRay, rational(2305, 16384), rational(5322245, 65536), 1);
  expect_discrepancy(face0.crossRay, rational(2305, 65536), rational(5315330, 65536), 1);
  expect_discrepancy(face0.negatedPrimaryRay, rational(0, 1), rational(5313025, 16384), -1);
  expect_discrepancy(face0.negatedCrossRay, rational(2305, 65536), rational(5315330, 65536), 1);
  EXPECT_TRUE(face0.primaryRay.squaredSineNumerator / face0.primaryRay.squaredSineDenominator ==
              rational(4, 2309));
  EXPECT_TRUE(face0.crossRay.squaredSineNumerator / face0.crossRay.squaredSineDenominator ==
              rational(1, 2306));
  EXPECT_TRUE(face0.negatedCrossRay.squaredSineNumerator /
                  face0.negatedCrossRay.squaredSineDenominator ==
              rational(1, 2306));

  // Face 1 has N = (0, 1, -1) with N.N = 2, so d = 2u0 = (4, 0, 0) and w = N x d = (0, -4, -4).
  // Every supplied ray is a positive multiple of its reconstruction: the numerators are 0 and the
  // signs are +1. The denominators are |u0|^2|d|^2 = 64, |u1|^2|w|^2 = 2 * 32 = 64,
  // |u2|^2|d|^2 = 9 * 16 = 144 and |u3|^2|w|^2 = 2 * 32 = 64.
  const auto &face1 = field.discrepancies[1];
  expect_discrepancy(face1.primaryRay, rational(0, 1), rational(64, 1), 1);
  expect_discrepancy(face1.crossRay, rational(0, 1), rational(64, 1), 1);
  expect_discrepancy(face1.negatedPrimaryRay, rational(0, 1), rational(144, 1), 1);
  expect_discrepancy(face1.negatedCrossRay, rational(0, 1), rational(64, 1), 1);
}

TEST(PrescribedFieldImport, ExactRaysRefuseSampledPrimaryWithFaceIndex) {
  const TriMesh mesh = two_face_mesh();
  // On face 1, N = (0, 1, -1) and N . u0 = 1/16 - 1/8 = -1/16, so u0 is not tangent.
  const Row sampledFace1 = row({3, 0.0625, 0.125}, {-0.0625, 3, 0.0625}, {-3, 0, 0}, {0, 0, 0});
  expect_refused(import_prescribed_rays(mesh, {axis_cross_row(), sampledFace1},
                                        PrescribedRayMode::ExactRays),
                 PrescribedFieldErrorCode::NonTangentRay, 1);
}

TEST(PrescribedFieldImport, ZeroTangentProjectionRefusesItsFace) {
  const TriMesh mesh = two_face_mesh();
  // u0 = (0, 2, -2) is parallel to N = (0, 1, -1), so its projection is zero.
  const Row parallel = row({0, 2, -2}, {0, -1, -1}, {0, 0, 0}, {0, 0, 0});
  expect_refused(import_prescribed_rays(mesh, {axis_cross_row(), parallel},
                                        PrescribedRayMode::SampledPrimary),
                 PrescribedFieldErrorCode::ZeroProjection, 1);
  // In ExactRays the same ray is not tangent, because N . u0 = 4.
  expect_refused(import_prescribed_rays(mesh, {axis_cross_row(), parallel},
                                        PrescribedRayMode::ExactRays),
                 PrescribedFieldErrorCode::NonTangentRay, 1);
}

TEST(PrescribedFieldImport, ZeroPrimaryRayIsRefusedInExactRays) {
  const TriMesh mesh = two_face_mesh();
  const Row zero = row({0, 0, 0}, {0, 1, 1}, {0, 0, 0}, {0, 0, 0});
  expect_refused(import_prescribed_rays(mesh, {axis_cross_row(), zero},
                                        PrescribedRayMode::ExactRays),
                 PrescribedFieldErrorCode::ZeroRay, 1);
}

TEST(PrescribedFieldImport, ReversedRayOrderIsRefused) {
  const TriMesh mesh = two_face_mesh();
  // u1 = -(N x u0) reverses the cyclic order of the exact cross; u2 and u3 stay exact.
  const Row reversed = row({2, 0, 0}, {0, 1, 1}, {-3, 0, 0}, {0, 1, 1});
  expect_refused(import_prescribed_rays(mesh, {axis_cross_row(), reversed},
                                        PrescribedRayMode::ExactRays),
                 PrescribedFieldErrorCode::RayOrderInvalid, 1);
  // The same reversed ray 1 points against N x d in SampledPrimary.
  expect_refused(import_prescribed_rays(mesh, {axis_cross_row(), reversed},
                                        PrescribedRayMode::SampledPrimary),
                 PrescribedFieldErrorCode::SignRuleViolated, 1);
}

TEST(PrescribedFieldImport, NonPositiveScaleIsRefused) {
  const TriMesh mesh = two_face_mesh();
  // u2 = +u0 has scale +1 where the exact cross needs a negative multiple of u0.
  const Row samePrimary = row({2, 0, 0}, {0, -1, -1}, {2, 0, 0}, {0, 1, 1});
  expect_refused(import_prescribed_rays(mesh, {axis_cross_row(), samePrimary},
                                        PrescribedRayMode::ExactRays),
                 PrescribedFieldErrorCode::RayOrderInvalid, 1);
}

TEST(PrescribedFieldImport, NonFiniteInputIsRefusedWithItsFace) {
  const TriMesh mesh = two_face_mesh();
  const Row nanPrimary = row({kNaN, 0, 0}, {0, -1, -1}, {-3, 0, 0}, {0, 1, 1});
  expect_refused(import_prescribed_rays(mesh, {axis_cross_row(), nanPrimary},
                                        PrescribedRayMode::ExactRays),
                 PrescribedFieldErrorCode::NonFiniteInput, 1);
  const Row infinite = row({2, 0, 0}, {0, -1, -1}, {-3, 0, 0}, {0, -kInf, 1});
  expect_refused(import_prescribed_rays(mesh, {axis_cross_row(), infinite},
                                        PrescribedRayMode::SampledPrimary),
                 PrescribedFieldErrorCode::NonFiniteInput, 1);
}

TEST(PrescribedFieldImport, WidthBeyondTheExactLimitIsRefused) {
  // With t = 2^-1050 the normal is (0, 0, t^2) = (0, 0, 2^-2100) and N . N = 2^-4200.
  // The projection d = (2^-4200, 0, 0) is 4201 bits wide, above the 4096-bit limit.
  const double t = std::ldexp(1.0, -1050);
  const TriMesh mesh = patch_mesh({0, 0, 0}, {t, 0, 0}, {0, t, 0}, {t, -t, 0});
  const Row unit = row({1, 0, 0}, {0, 1, 0}, {-1, 0, 0}, {0, -1, 0});
  expect_refused(import_prescribed_rays(mesh, {unit, unit}, PrescribedRayMode::SampledPrimary),
                 PrescribedFieldErrorCode::MagnitudeExceeded, 0);
}

TEST(PrescribedFieldImport, DegenerateFaceAndShapeAreRefused) {
  // Face 0 has collinear corners; face 1 is an ordinary triangle.
  const TriMesh collinear = patch_mesh({0, 0, 0}, {1, 0, 0}, {2, 0, 0}, {0, 1, 0});
  expect_refused(import_prescribed_rays(collinear, {axis_cross_row(), tilted_cross_row()},
                                        PrescribedRayMode::SampledPrimary),
                 PrescribedFieldErrorCode::DegenerateFace, 0);

  const auto shape = import_prescribed_rays(two_face_mesh(), {axis_cross_row()},
                                            PrescribedRayMode::ExactRays);
  ASSERT_FALSE(shape.ok());
  EXPECT_EQ(shape.failure().code, PrescribedFieldErrorCode::InvalidShape);
  EXPECT_FALSE(shape.failure().face.has_value());
}

// Matching and singularity records (import_prescribed_records).
//
// Square (0,0),(1,0),(1,1),(0,1) split along the diagonal into face 0 = (0,1,2) and
// face 1 = (0,2,3); both normals are +z and the diagonal is the only interior edge.
// Sorted corners: face 0 = {(0,0,0),(1,0,0),(1,1,0)}, face 1 = {(0,0,0),(0,1,0),(1,1,0)};
// face 1 sorts first, so face 1 is the forward face. With representatives d1 = (1,0,0)
// and d0 = (0,1,0) the cross of face 1 is [(1,0,0),(0,1,0),(-1,0,0),(0,-1,0)] and the
// cross of face 0 is [(0,1,0),(-1,0,0),(0,-1,0),(1,0,0)]. The forward label pairs
// (1,0,0) of face 1 with index 3 of face 0, so the forward label is 3. The backward label
// pairs (0,1,0) of face 0 with index 1 of face 1, so it is 1; 3 + 1 = 0 mod 4.
// A record names EF(e,0) first, so its label is 3 when EF(e,0) is face 1 and 1 otherwise.

using directional::authority::ExactVector3;
using directional::authority::FieldExactRational;
using directional::authority::FieldRecordProvenance;
using directional::authority::import_prescribed_records;
using directional::authority::PrescribedEdgeMatching;
using directional::authority::PrescribedRecordErrorCode;
using directional::authority::PrescribedRecordResult;
using directional::authority::PrescribedVertexIndex;

ExactVector3 exact_vec(const int x, const int y, const int z) {
  return {FieldExactRational::from_integer(x), FieldExactRational::from_integer(y),
          FieldExactRational::from_integer(z)};
}

TriMesh square_mesh() {
  return make_mesh({{0, 0, 0}, {1, 0, 0}, {1, 1, 0}, {0, 1, 0}}, {{0, 1, 2}, {0, 2, 3}});
}

// Flat fan of four right-angle triangles around vertex 0 (the E02-T11 fixture). The
// exact index of vertex 0 is +1 (ExactCrossIndexTests.FlatFanTurningPlusQuarterTurnHasIndexPlusOne).
TriMesh flat_fan_mesh() {
  return make_mesh({{0, 0, 0}, {1, 0, 0}, {0, 1, 0}, {-1, 0, 0}, {0, -1, 0}},
                   {{0, 1, 2}, {0, 2, 3}, {0, 3, 4}, {0, 4, 1}});
}

// Closed axis-aligned cube (the E02-T11 fixture) with the axis rays of its faces. Every
// corner has exact index +1 (ClosedCubeCornersHaveIndexOneAndSumToFourChi).
TriMesh closed_cube_mesh() {
  return make_mesh({{0, 0, 0}, {1, 0, 0}, {1, 1, 0}, {0, 1, 0}, {0, 0, 1}, {1, 0, 1}, {1, 1, 1}, {0, 1, 1}},
                   {{0, 2, 1}, {0, 3, 2}, {4, 5, 6}, {4, 6, 7}, {0, 1, 5}, {0, 5, 4},
                    {3, 7, 6}, {3, 6, 2}, {0, 4, 7}, {0, 7, 3}, {1, 6, 5}, {1, 2, 6}});
}

std::size_t interior_edge(const TriMesh &mesh) {
  for (Eigen::Index e = 0; e < mesh.EV.rows(); ++e) {
    if (mesh.EF(e, 1) >= 0) return static_cast<std::size_t>(e);
  }
  return 0;
}

// The label the record of the diagonal must carry, relative to EF(e,0): 3 if EF(e,0) is the
// forward face 1, otherwise its reciprocal 1.
int diagonal_label_in_first_face_order(const TriMesh &mesh) {
  return mesh.EF(static_cast<Eigen::Index>(interior_edge(mesh)), 0) == 1 ? 3 : 1;
}

std::vector<ExactVector3> square_representatives() { return {exact_vec(0, 1, 0), exact_vec(1, 0, 0)}; }

std::vector<ExactVector3> fan_representatives() {
  return {exact_vec(1, 0, 0), exact_vec(2, 1, 0), exact_vec(1, 1, 0), exact_vec(1, 2, 0)};
}

PrescribedEdgeMatching diagonal_record(const TriMesh &mesh, const int label) {
  const auto e = static_cast<Eigen::Index>(interior_edge(mesh));
  return {interior_edge(mesh), static_cast<std::size_t>(mesh.EF(e, 0)),
          static_cast<std::size_t>(mesh.EF(e, 1)), label};
}

TEST(PrescribedFieldImport, MatchingEqualToExactLabelIsPrescribed) {
  const TriMesh mesh = square_mesh();
  const std::vector<PrescribedEdgeMatching> matchings = {
      diagonal_record(mesh, diagonal_label_in_first_face_order(mesh))};
  const PrescribedRecordResult result =
      import_prescribed_records(mesh, square_representatives(), matchings, std::nullopt);
  ASSERT_TRUE(result.ok());
  const auto e = interior_edge(mesh);
  EXPECT_EQ(result.value().matchingProvenance, FieldRecordProvenance::Prescribed);
  EXPECT_EQ(result.value().edgeLabels[e], 3);
  EXPECT_EQ(result.value().edgeLabelForwardFaces[e], 1);
  for (Eigen::Index b = 0; b < mesh.EV.rows(); ++b) {
    if (mesh.EF(b, 1) < 0) {
      EXPECT_EQ(result.value().edgeLabels[static_cast<std::size_t>(b)], -1) << "boundary edge " << b;
    }
  }
}

TEST(PrescribedFieldImport, WrongMatchingLabelIsRefusedAtItsEdge) {
  const TriMesh mesh = square_mesh();
  const int wrong = (diagonal_label_in_first_face_order(mesh) + 1) % 4;
  const std::vector<PrescribedEdgeMatching> matchings = {diagonal_record(mesh, wrong)};
  const PrescribedRecordResult result =
      import_prescribed_records(mesh, square_representatives(), matchings, std::nullopt);
  ASSERT_FALSE(result.ok());
  EXPECT_EQ(result.failure().code, PrescribedRecordErrorCode::PrescribedMatchingMismatch);
  ASSERT_TRUE(result.failure().edge.has_value());
  EXPECT_EQ(*result.failure().edge, interior_edge(mesh));
}

TEST(PrescribedFieldImport, MissingInverseMatchingIsRefusedAtItsEdge) {
  const TriMesh mesh = square_mesh();
  const std::vector<PrescribedEdgeMatching> matchings;
  const PrescribedRecordResult result =
      import_prescribed_records(mesh, square_representatives(), matchings, std::nullopt);
  ASSERT_FALSE(result.ok());
  EXPECT_EQ(result.failure().code, PrescribedRecordErrorCode::MissingMatchingRecord);
  ASSERT_TRUE(result.failure().edge.has_value());
  EXPECT_EQ(*result.failure().edge, interior_edge(mesh));
}

TEST(PrescribedFieldImport, SwappedFacesOfAMatchingAreRefusedAtItsEdge) {
  const TriMesh mesh = square_mesh();
  PrescribedEdgeMatching swapped = diagonal_record(mesh, diagonal_label_in_first_face_order(mesh));
  std::swap(swapped.firstFace, swapped.secondFace);
  const std::vector<PrescribedEdgeMatching> matchings = {swapped};
  const PrescribedRecordResult result =
      import_prescribed_records(mesh, square_representatives(), matchings, std::nullopt);
  ASSERT_FALSE(result.ok());
  EXPECT_EQ(result.failure().code, PrescribedRecordErrorCode::MatchingFaceMismatch);
  ASSERT_TRUE(result.failure().edge.has_value());
  EXPECT_EQ(*result.failure().edge, interior_edge(mesh));
}

TEST(PrescribedFieldImport, MatchingLabelOutsideZeroToThreeIsRefusedAtItsEdge) {
  const TriMesh mesh = square_mesh();
  for (const int label : {4, -1}) {
    const std::vector<PrescribedEdgeMatching> matchings = {diagonal_record(mesh, label)};
    const PrescribedRecordResult result =
        import_prescribed_records(mesh, square_representatives(), matchings, std::nullopt);
    ASSERT_FALSE(result.ok()) << "label " << label;
    EXPECT_EQ(result.failure().code, PrescribedRecordErrorCode::InvalidMatchingLabel) << "label " << label;
    ASSERT_TRUE(result.failure().edge.has_value());
    EXPECT_EQ(*result.failure().edge, interior_edge(mesh));
  }
}

TEST(PrescribedFieldImport, MatchingRecordOnBoundaryEdgeIsRefused) {
  const TriMesh mesh = square_mesh();
  std::size_t boundary = 0;
  while (mesh.EF(static_cast<Eigen::Index>(boundary), 1) >= 0) ++boundary;
  const auto b = static_cast<Eigen::Index>(boundary);
  const PrescribedEdgeMatching onBoundary = {boundary, static_cast<std::size_t>(mesh.EF(b, 0)),
                                             static_cast<std::size_t>(mesh.EF(b, 0)), 0};
  const std::vector<PrescribedEdgeMatching> matchings = {
      diagonal_record(mesh, diagonal_label_in_first_face_order(mesh)), onBoundary};
  const PrescribedRecordResult result =
      import_prescribed_records(mesh, square_representatives(), matchings, std::nullopt);
  ASSERT_FALSE(result.ok());
  EXPECT_EQ(result.failure().code, PrescribedRecordErrorCode::UnexpectedMatchingRecord);
  ASSERT_TRUE(result.failure().edge.has_value());
  EXPECT_EQ(*result.failure().edge, boundary);
}

TEST(PrescribedFieldImport, DuplicateMatchingRecordIsRefusedAtItsEdge) {
  const TriMesh mesh = square_mesh();
  const PrescribedEdgeMatching record = diagonal_record(mesh, diagonal_label_in_first_face_order(mesh));
  const std::vector<PrescribedEdgeMatching> matchings = {record, record};
  const PrescribedRecordResult result =
      import_prescribed_records(mesh, square_representatives(), matchings, std::nullopt);
  ASSERT_FALSE(result.ok());
  EXPECT_EQ(result.failure().code, PrescribedRecordErrorCode::DuplicateMatchingRecord);
  ASSERT_TRUE(result.failure().edge.has_value());
  EXPECT_EQ(*result.failure().edge, interior_edge(mesh));
}

TEST(PrescribedFieldImport, DuplicateSingularityRecordIsRefusedAtItsVertex) {
  const TriMesh mesh = flat_fan_mesh();
  const std::vector<PrescribedVertexIndex> singularities = {{0, 1}, {0, 1}};
  const PrescribedRecordResult result =
      import_prescribed_records(mesh, fan_representatives(), std::nullopt, singularities);
  ASSERT_FALSE(result.ok());
  EXPECT_EQ(result.failure().code, PrescribedRecordErrorCode::DuplicateSingularityRecord);
  ASSERT_TRUE(result.failure().vertex.has_value());
  EXPECT_EQ(*result.failure().vertex, 0U);
}

TEST(PrescribedFieldImport, AbsentMatchingIsGeneratedExactlyAndMarked) {
  const TriMesh mesh = square_mesh();
  const PrescribedRecordResult result =
      import_prescribed_records(mesh, square_representatives(), std::nullopt, std::nullopt);
  ASSERT_TRUE(result.ok());
  const auto e = interior_edge(mesh);
  EXPECT_EQ(result.value().matchingProvenance, FieldRecordProvenance::Generated);
  EXPECT_EQ(result.value().edgeLabels[e], 3);
  EXPECT_EQ(result.value().edgeLabelForwardFaces[e], 1);
}

TEST(PrescribedFieldImport, CorrectSingularityOfFanIsPrescribed) {
  const TriMesh mesh = flat_fan_mesh();
  const std::vector<PrescribedVertexIndex> singularities = {{0, 1}};
  const PrescribedRecordResult result =
      import_prescribed_records(mesh, fan_representatives(), std::nullopt, singularities);
  ASSERT_TRUE(result.ok());
  EXPECT_EQ(result.value().singularityProvenance, FieldRecordProvenance::Prescribed);
  EXPECT_EQ(result.value().matchingProvenance, FieldRecordProvenance::Generated);
  ASSERT_TRUE(result.value().vertexIndices[0].has_value());
  EXPECT_EQ(*result.value().vertexIndices[0], 1);
}

TEST(PrescribedFieldImport, WrongSingularityValueIsRefusedAtItsVertex) {
  const TriMesh mesh = flat_fan_mesh();
  const std::vector<PrescribedVertexIndex> singularities = {{0, -1}};
  const PrescribedRecordResult result =
      import_prescribed_records(mesh, fan_representatives(), std::nullopt, singularities);
  ASSERT_FALSE(result.ok());
  EXPECT_EQ(result.failure().code, PrescribedRecordErrorCode::PrescribedSingularityMismatch);
  ASSERT_TRUE(result.failure().vertex.has_value());
  EXPECT_EQ(*result.failure().vertex, 0u);
}

TEST(PrescribedFieldImport, UnlistedInteriorIndexIsRefusedAsZero) {
  const TriMesh mesh = flat_fan_mesh();
  const std::vector<PrescribedVertexIndex> singularities;
  const PrescribedRecordResult result =
      import_prescribed_records(mesh, fan_representatives(), std::nullopt, singularities);
  ASSERT_FALSE(result.ok());
  EXPECT_EQ(result.failure().code, PrescribedRecordErrorCode::PrescribedSingularityMismatch);
  ASSERT_TRUE(result.failure().vertex.has_value());
  EXPECT_EQ(*result.failure().vertex, 0u);
}

TEST(PrescribedFieldImport, SingularityOnBoundaryVertexIsRefused) {
  const TriMesh mesh = flat_fan_mesh();
  const std::vector<PrescribedVertexIndex> singularities = {{0, 1}, {1, 0}};
  const PrescribedRecordResult result =
      import_prescribed_records(mesh, fan_representatives(), std::nullopt, singularities);
  ASSERT_FALSE(result.ok());
  EXPECT_EQ(result.failure().code, PrescribedRecordErrorCode::UnexpectedSingularityRecord);
  ASSERT_TRUE(result.failure().vertex.has_value());
  EXPECT_EQ(*result.failure().vertex, 1u);
}

TEST(PrescribedFieldImport, AbsentSingularitiesOfClosedCubeAreGeneratedAndSumToFourChi) {
  const TriMesh mesh = closed_cube_mesh();
  const auto point = [&](const int vertex) {
    return directional::authority::exact_point(
               {mesh.V(vertex, 0), mesh.V(vertex, 1), mesh.V(vertex, 2)})
        .value();
  };
  // Axis ray of each face: an axis tangent to the face, as in the E02-T11 fixture.
  std::vector<ExactVector3> rays;
  for (Eigen::Index f = 0; f < mesh.F.rows(); ++f) {
    const auto normal = directional::authority::exact_face_normal(
        point(mesh.F(f, 0)), point(mesh.F(f, 1)), point(mesh.F(f, 2)));
    ASSERT_TRUE(normal.ok()) << "face " << f;
    const ExactVector3 &n = normal.value();
    if (n[0] != FieldExactRational::from_integer(0)) {
      rays.push_back(exact_vec(0, 1, 0));
    } else if (n[1] != FieldExactRational::from_integer(0)) {
      rays.push_back(exact_vec(0, 0, 1));
    } else {
      rays.push_back(exact_vec(1, 0, 0));
    }
  }
  const PrescribedRecordResult result =
      import_prescribed_records(mesh, rays, std::nullopt, std::nullopt);
  ASSERT_TRUE(result.ok()) << "refused with code " << static_cast<int>(result.failure().code);
  EXPECT_EQ(result.value().singularityProvenance, FieldRecordProvenance::Generated);
  ASSERT_EQ(result.value().vertexIndices.size(), 8u);
  for (std::size_t v = 0; v < result.value().vertexIndices.size(); ++v) {
    ASSERT_TRUE(result.value().vertexIndices[v].has_value()) << "vertex " << v;
    EXPECT_EQ(*result.value().vertexIndices[v], 1) << "vertex " << v;
  }
}

TEST(PrescribedFieldImport, RepresentativeCountMustMatchFaces) {
  const TriMesh mesh = square_mesh();
  const PrescribedRecordResult result =
      import_prescribed_records(mesh, {exact_vec(1, 0, 0)}, std::nullopt, std::nullopt);
  ASSERT_FALSE(result.ok());
  EXPECT_EQ(result.failure().code, PrescribedRecordErrorCode::InvalidShape);
}
