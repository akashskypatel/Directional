#include <directional/core/CartesianField.h>
#include <directional/core/TriMesh.h>
#include <directional/fields/CrossField.h>
#include <directional/fields/FieldCombing.h>
#include <directional/fields/FieldMatching.h>
#include <directional/fields/PCFaceTangentBundle.h>

#include <gtest/gtest.h>

#include <array>
#include <optional>
#include <vector>

#include <Eigen/Core>

namespace {

using directional::CartesianField;
using directional::PCFaceTangentBundle;
using directional::TriMesh;

// Two disconnected squares in the plane z = 0, each split into two counterclockwise
// triangles. Square A is vertices 0-3 (faces 0 and 1), square B is vertices 4-7 shifted
// by three in x (faces 2 and 3). Mesh face k of a run is original face order[k].
TriMesh two_squares(const std::vector<int> &order) {
  const std::array<std::array<int, 3>, 4> originalFaces = {
      std::array<int, 3>{0, 1, 2}, std::array<int, 3>{0, 2, 3},
      std::array<int, 3>{4, 5, 6}, std::array<int, 3>{4, 6, 7}};
  Eigen::MatrixXd V(8, 3);
  V << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 0.0,
      3.0, 0.0, 0.0, 4.0, 0.0, 0.0, 4.0, 1.0, 0.0, 3.0, 1.0, 0.0;
  Eigen::MatrixXi F(4, 3);
  for (std::size_t k = 0; k < order.size(); ++k) {
    for (std::size_t c = 0; c < 3; ++c) {
      F(static_cast<Eigen::Index>(k), static_cast<Eigen::Index>(c)) =
          originalFaces[static_cast<std::size_t>(order[k])][c];
    }
  }
  TriMesh mesh;
  mesh.set_mesh(V, F);
  return mesh;
}

// Branches [d, n x d, -d, -(n x d)] of a cross whose primary is the unit direction
// (x, y, 0) on a face with normal n = (0, 0, 1); n x d = (-y, x, 0).
std::array<double, 12> cross_branches(const double x, const double y) {
  return {x, y, 0.0, -y, x, 0.0, -x, -y, 0.0, y, -x, 0.0};
}

struct CombingOutcome {
  Eigen::MatrixXd combedExt;               // one row per mesh face, 12 columns
  std::optional<int> rawInterior[2];       // raw matching across original edges {0,1} and {2,3}
  std::optional<int> combedInterior[2];    // combed matching across the same edges
};

// Index of the interior edge between two original faces, or nullopt when they are not adjacent.
std::optional<int> matching_between(const CartesianField &field,
                                    const Eigen::VectorXi &matching,
                                    const std::vector<int> &order, const int first,
                                    const int second) {
  int firstMesh = -1;
  int secondMesh = -1;
  for (std::size_t k = 0; k < order.size(); ++k) {
    if (order[k] == first) firstMesh = static_cast<int>(k);
    if (order[k] == second) secondMesh = static_cast<int>(k);
  }
  for (Eigen::Index e = 0; e < field.tb->adjSpaces.rows(); ++e) {
    const int a = field.tb->adjSpaces(e, 0);
    const int b = field.tb->adjSpaces(e, 1);
    if ((a == firstMesh && b == secondMesh) || (a == secondMesh && b == firstMesh)) {
      return matching(e);
    }
  }
  return std::nullopt;
}

// Hand-set raw field: original faces 0, 1 and 2 have primary (1, 0, 0), and face 3 has
// primary (0, 1, 0). The shared edge of square B is therefore a quarter turn.
CombingOutcome comb_two_squares(const std::vector<int> &order) {
  const TriMesh mesh = two_squares(order);
  PCFaceTangentBundle bundle;
  bundle.init(mesh);
  CartesianField raw;
  raw.init(bundle, directional::fieldTypeEnum::RAW_FIELD, directional::fields::kCrossFieldDegree);

  Eigen::MatrixXd directions(4, 12);
  for (std::size_t k = 0; k < order.size(); ++k) {
    const auto branches = order[k] == 3 ? cross_branches(0.0, 1.0) : cross_branches(1.0, 0.0);
    for (std::size_t j = 0; j < 12; ++j) {
      directions(static_cast<Eigen::Index>(k), static_cast<Eigen::Index>(j)) = branches[j];
    }
  }
  raw.set_extrinsic_field(directions);
  directional::principal_matching(raw);

  CartesianField combed;
  directional::combing(raw, combed);

  CombingOutcome outcome;
  outcome.combedExt = combed.extField;
  const std::array<std::array<int, 2>, 2> interiorPairs = {std::array<int, 2>{0, 1},
                                                           std::array<int, 2>{2, 3}};
  for (std::size_t p = 0; p < 2; ++p) {
    outcome.rawInterior[p] = matching_between(raw, raw.matching, order, interiorPairs[p][0],
                                              interiorPairs[p][1]);
    outcome.combedInterior[p] = matching_between(combed, combed.matching, order,
                                                 interiorPairs[p][0], interiorPairs[p][1]);
  }
  return outcome;
}

// Every face of the combed field has primary (1, 0, 0). Faces 0, 1 and 2 keep their raw
// branches. Face 3 is combed by one quarter turn across the shared edge of square B, which
// rotates its branches so that the branch continuing (1, 0, 0) across the edge comes first:
// the combed row is then the same branch list as the other faces.
const std::array<double, 12> kCombedRow = cross_branches(1.0, 0.0);

void expect_all_faces_combed_to_primary_x(const Eigen::MatrixXd &combedExt) {
  ASSERT_EQ(combedExt.rows(), 4);
  for (Eigen::Index f = 0; f < 4; ++f) {
    for (Eigen::Index j = 0; j < 12; ++j) {
      EXPECT_NEAR(combedExt(f, j), kCombedRow[static_cast<std::size_t>(j)], 1e-12)
          << "face " << f << " column " << j;
    }
  }
}

} // namespace

TEST(FieldCombingTests, CombsEveryConnectedComponentOfADisconnectedMesh) {
  const CombingOutcome outcome = comb_two_squares({0, 1, 2, 3});

  // Square A has no quarter turn across its interior edge; square B needs one.
  ASSERT_TRUE(outcome.rawInterior[0].has_value());
  ASSERT_TRUE(outcome.rawInterior[1].has_value());
  EXPECT_EQ(*outcome.rawInterior[0] % 4, 0);
  EXPECT_NE(*outcome.rawInterior[1] % 4, 0);

  expect_all_faces_combed_to_primary_x(outcome.combedExt);
  // Combed matching is identity across the interior edge of each square.
  ASSERT_TRUE(outcome.combedInterior[0].has_value());
  ASSERT_TRUE(outcome.combedInterior[1].has_value());
  EXPECT_EQ(*outcome.combedInterior[0], 0);
  EXPECT_EQ(*outcome.combedInterior[1], 0);
}

TEST(FieldCombingTests, CombedComponentsDoNotDependOnFaceOrder) {
  // Square B's faces come first, so the second component is seeded from face 0 of the mesh.
  const CombingOutcome outcome = comb_two_squares({2, 0, 3, 1});

  expect_all_faces_combed_to_primary_x(outcome.combedExt);
  ASSERT_TRUE(outcome.combedInterior[0].has_value());
  ASSERT_TRUE(outcome.combedInterior[1].has_value());
  EXPECT_EQ(*outcome.combedInterior[0], 0);
  EXPECT_EQ(*outcome.combedInterior[1], 0);
}
