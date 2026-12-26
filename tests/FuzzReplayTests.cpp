#include "support/FuzzInputOracles.h"

#include <directional/core/TriMesh.h>
#include <directional/io/ReadOBJ.h>
#include <directional/io/ReadOFF.h>

#include <gtest/gtest.h>

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

// Each saved fuzzer input, and each reproducer found by review, is one test here.
// These tests need no fuzzing engine, so they build in the foundation
// configuration. A replay fails when the input crashes the reader again, when the
// reader accepts malformed input, or when an accepted mesh breaks the oracle.

namespace {

std::string replay_input(const char *relative_path) {
  return (std::filesystem::path(DIRECTIONAL_FUZZ_REPLAY_DIR) / relative_path).string();
}

void expect_replay_file_exists(const std::string &path) {
  ASSERT_TRUE(std::filesystem::is_regular_file(path)) << "missing replay input " << path;
}

// Malformed input: the reader refuses it, leaves the mesh empty, and the oracle holds.
void expect_obj_refused(const char *relative_path) {
  const std::string path = replay_input(relative_path);
  expect_replay_file_exists(path);
  directional::TriMesh mesh;
  EXPECT_FALSE(directional::readOBJ(path, mesh));
  EXPECT_EQ(mesh.F.size(), 0);
  EXPECT_EQ(std::string(), directional::fuzz::check_obj_input(path));
}

void expect_off_refused(const char *relative_path) {
  const std::string path = replay_input(relative_path);
  expect_replay_file_exists(path);
  directional::TriMesh mesh;
  EXPECT_FALSE(directional::readOFF(path, mesh));
  EXPECT_EQ(mesh.F.size(), 0);
  EXPECT_EQ(std::string(), directional::fuzz::check_off_input(path));
}

} // namespace

TEST(FuzzReplayObjReader, SeedTwoTrianglesIsAccepted) {
  const std::string path = replay_input("obj/seed_two_triangles.obj");
  expect_replay_file_exists(path);
  directional::TriMesh mesh;
  EXPECT_TRUE(directional::readOBJ(path, mesh));
  EXPECT_EQ(mesh.F.rows(), 2);
  EXPECT_EQ(std::string(), directional::fuzz::check_obj_input(path));
}

// Fuzzer finding: an OBJ with no faces reached Eigen's minCoeff on an empty
// matrix, which aborts in a debug build and reads uninitialized memory otherwise.
TEST(FuzzReplayObjReader, EmptyFileIsRefusedWithoutAborting) {
  expect_obj_refused("obj/empty_file_no_faces.obj");
}

// Review finding: a non-numeric face index threw std::invalid_argument from
// std::stoi, and the exception escaped readOBJ.
TEST(FuzzReplayObjReader, NonNumericFaceIndexIsRefused) {
  expect_obj_refused("obj/non_numeric_face_index.obj");
}

// Review finding: a zero index was accepted, because the reader shifted the
// indices by their minimum instead of rejecting indices below 1.
TEST(FuzzReplayObjReader, ZeroFaceIndexIsRefused) {
  expect_obj_refused("obj/face_index_zero.obj");
}

// Review finding: an index past the last vertex was accepted and reached
// TriMesh::set_mesh with an out-of-range vertex.
TEST(FuzzReplayObjReader, OutOfRangeFaceIndexIsRefused) {
  expect_obj_refused("obj/face_index_out_of_range.obj");
}

// Review finding: a quad face was accepted as its first three corners.
TEST(FuzzReplayObjReader, QuadFaceIsRefused) {
  expect_obj_refused("obj/quad_face.obj");
}

// Review finding: a vertex with two coordinates was accepted with an
// uninitialized third coordinate.
TEST(FuzzReplayObjReader, VertexWithMissingCoordinateIsRefused) {
  expect_obj_refused("obj/vertex_missing_coordinate.obj");
}

// Fuzzer finding in the oracle, not the reader: a face index with leading zeros
// denotes a valid vertex (here 2), and the reader accepts it. The oracle had rejected it.
TEST(FuzzReplayObjReader, LeadingZeroFaceIndexIsAccepted) {
  const std::string path = replay_input("obj/leading_zero_index.obj");
  expect_replay_file_exists(path);
  directional::TriMesh mesh;
  ASSERT_TRUE(directional::readOBJ(path, mesh));
  EXPECT_EQ(mesh.F.rows(), 2);
  EXPECT_EQ(std::string(), directional::fuzz::check_obj_input(path));
}

// Fuzzer finding: two coincident corners make a zero-area triangle, and curvature
// computed on it is not finite. Debug builds abort in Eigen's eigensolver.
TEST(FuzzReplayObjReader, CoincidentCornersTriangleIsRefused) {
  expect_obj_refused("obj/coincident_corners.obj");
}

// Fuzzer finding: at a sharp fold the first edge of a vertex is parallel to the vertex
// normal, so its tangent projection is zero and set_mesh produced NaN curvature, which
// aborts the Eigen eigensolver in debug builds. The mesh is valid and is accepted.
TEST(FuzzReplayObjReader, SharpFoldVertexIsAcceptedWithFiniteCurvature) {
  const std::string path = replay_input("obj/sharp_fold_tangent.obj");
  expect_replay_file_exists(path);
  directional::TriMesh mesh;
  ASSERT_TRUE(directional::readOBJ(path, mesh));
  EXPECT_TRUE(mesh.vertexPrincipalCurvatures.allFinite());
  EXPECT_TRUE(mesh.minVertexPrincipalDirections.allFinite());
  EXPECT_TRUE(mesh.maxVertexPrincipalDirections.allFinite());
  EXPECT_EQ(std::string(), directional::fuzz::check_obj_input(path));
}

// A valid unit-scale mesh with one coordinate of 1e-60 is accepted: the refusal criterion
// is about the edge lengths TriMesh multiplies, not the size of a single coordinate.
TEST(FuzzReplayObjReader, TinyCoordinateOnUnitMeshIsAccepted) {
  const std::string path = replay_input("obj/tiny_coordinate_valid.obj");
  expect_replay_file_exists(path);
  directional::TriMesh mesh;
  ASSERT_TRUE(directional::readOBJ(path, mesh));
  EXPECT_EQ(mesh.F.rows(), 2);
  EXPECT_TRUE(mesh.vertexPrincipalCurvatures.allFinite());
  EXPECT_EQ(std::string(), directional::fuzz::check_obj_input(path));
}

// The same triangles at 1e-200 scale: their fourth-power products underflow.
TEST(FuzzReplayObjReader, UnderflowingEdgeScaleIsRefused) {
  expect_obj_refused("obj/underflow_edge_scale.obj");
}

// Fuzzer finding: a coordinate near 1e200 overflows the normal and curvature products
// in TriMesh, so curvature turns non-finite. The reader refuses coordinates above 1e100.
TEST(FuzzReplayObjReader, HugeCoordinateIsRefused) {
  expect_obj_refused("obj/huge_coordinate.obj");
}

// Fuzzer finding: two faces that traverse a shared edge in the same direction make
// an inconsistent DCEL, and set_mesh threw out of readOBJ.
TEST(FuzzReplayObjReader, InconsistentOrientationIsRefused) {
  expect_obj_refused("obj/inconsistent_orientation.obj");
}

// Review finding: a valid OBJ with a vertex that no face uses threw from set_mesh,
// because the TriMesh consistency check rejects isolated vertices.
TEST(FuzzReplayObjReader, UnreferencedVertexIsRefused) {
  expect_obj_refused("obj/unreferenced_vertex.obj");
}

TEST(FuzzReplayOffReader, SeedTwoTrianglesIsAccepted) {
  const std::string path = replay_input("off/seed_two_triangles.off");
  expect_replay_file_exists(path);
  directional::TriMesh mesh;
  EXPECT_TRUE(directional::readOFF(path, mesh));
  EXPECT_EQ(mesh.F.rows(), 2);
  EXPECT_EQ(std::string(), directional::fuzz::check_off_input(path));
}

// Review finding: a negative vertex count reached Eigen's resize.
TEST(FuzzReplayOffReader, NegativeVertexCountIsRefused) {
  expect_off_refused("off/negative_vertex_count.off");
}

// Review finding: a huge declared vertex count allocated before any data was
// read, so a short file aborted with an allocation failure.
TEST(FuzzReplayOffReader, HugeVertexCountWithoutDataIsRefused) {
  expect_off_refused("off/huge_vertex_count_truncated.off");
}

// Review finding: a face index past the last vertex was accepted.
TEST(FuzzReplayOffReader, OutOfRangeFaceIndexIsRefused) {
  expect_off_refused("off/face_index_out_of_range.off");
}

// Review finding: a quad face hit an assert in a debug build and was misparsed in
// a release build.
TEST(FuzzReplayOffReader, QuadFaceIsRefused) {
  expect_off_refused("off/quad_face_asserts.off");
}

// Review finding: a vertex that no face uses threw from set_mesh, as for OBJ.
// Fuzzer finding: a file with no vertices and no faces reached Eigen's minCoeff on an
// empty matrix in TriMesh::set_mesh and aborted. Like OBJ, OFF needs at least one face.
TEST(FuzzReplayOffReader, EmptyMeshIsRefusedWithoutAborting) {
  expect_off_refused("off/empty_mesh.off");
}

// Zero-area triangle, the same defect as the OBJ fuzzer finding.
TEST(FuzzReplayOffReader, CoincidentCornersTriangleIsRefused) {
  expect_off_refused("off/coincident_corners.off");
}

// Same overflow as the OBJ fuzzer finding.
TEST(FuzzReplayOffReader, HugeCoordinateIsRefused) {
  expect_off_refused("off/huge_coordinate.off");
}

TEST(FuzzReplayOffReader, UnreferencedVertexIsRefused) {
  expect_off_refused("off/unreferenced_vertex.off");
}

// Review finding: truncated vertex data was read into uninitialized values and
// reached TriMesh::set_mesh.
TEST(FuzzReplayOffReader, TruncatedVertexDataIsRefused) {
  expect_off_refused("off/truncated_vertex_data.off");
}

TEST(FuzzReplayInputConditioner, SeedFlatTriangleHasNoOracleViolation) {
  const std::string path = replay_input("input_conditioner/seed_flat_triangle.bin");
  expect_replay_file_exists(path);
  std::ifstream file(path, std::ios::binary);
  const std::vector<std::uint8_t> bytes((std::istreambuf_iterator<char>(file)),
                                        std::istreambuf_iterator<char>());
  ASSERT_FALSE(bytes.empty());
  EXPECT_EQ(std::string(), directional::fuzz::check_input_conditioner_bytes(bytes));
}
