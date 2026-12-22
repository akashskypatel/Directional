#include <directional/geometry/SurfaceArrangement.h>
#include <directional/numerics/ExactGeometry.h>

#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <vector>

namespace {

using directional::exact_predicates::exact_point;
using directional::exact_predicates::ExactPoint2;
using directional::geometry::surface_arrangement_detail::
    order_boundary_segments;
using directional::geometry::surface_arrangement_detail::
    order_face_interior_rays;

// Synthetic records with the members the ordering functions read.
struct SyntheticRay {
  int halfedge = -1;
  ExactPoint2 exactDirection;
};

struct SyntheticWitness {
  int halfedge = -1;
  double parameter0 = 0.0;
};

// Calls check with every permutation of the indices 0..count-1.
template <typename Check>
void for_each_permutation(const std::size_t count, Check check) {
  std::vector<std::size_t> order(count);
  for (std::size_t index = 0; index < count; ++index) {
    order[index] = index;
  }
  do {
    check(order);
  } while (std::next_permutation(order.begin(), order.end()));
}

TEST(SurfaceArrangementOrdering,
     FaceInteriorRaysOneEleventhRadApartOrderInEveryInputPermutation) {
  // Halfedge ids run opposite to the angular order, so a comparator that falls
  // back to halfedge order inside a tolerance band returns the wrong order.
  const std::vector<SyntheticRay> canonical = {{0, exact_point(1.0, 2.0e-11)},
                                               {1, exact_point(1.0, 1.0e-11)},
                                               {2, exact_point(1.0, 0.0)}};
  for_each_permutation(canonical.size(),
                       [&](const std::vector<std::size_t> &order) {
                         std::vector<SyntheticRay> rays;
                         for (const std::size_t index : order) {
                           rays.push_back(canonical[index]);
                         }
                         EXPECT_TRUE(order_face_interior_rays(rays).empty());
                         ASSERT_EQ(rays.size(), 3U);
                         EXPECT_EQ(rays[0].halfedge, 2);
                         EXPECT_EQ(rays[1].halfedge, 1);
                         EXPECT_EQ(rays[2].halfedge, 0);
                       });
}

TEST(SurfaceArrangementOrdering,
     FaceInteriorRaysWithExactlyEqualDirectionsReportTheTie) {
  // (3, 6) and (1, 2) have the same exact direction at different magnitudes.
  const std::vector<SyntheticRay> canonical = {{4, exact_point(3.0, 6.0)},
                                               {5, exact_point(1.0, 2.0)},
                                               {6, exact_point(-1.0, 0.0)}};
  for_each_permutation(
      canonical.size(), [&](const std::vector<std::size_t> &order) {
        std::vector<SyntheticRay> rays;
        for (const std::size_t index : order) {
          rays.push_back(canonical[index]);
        }
        const std::vector<std::size_t> tied = order_face_interior_rays(rays);
        ASSERT_EQ(tied.size(), 1U);
        EXPECT_EQ(tied[0], 1U);
        ASSERT_EQ(rays.size(), 3U);
        EXPECT_EQ(rays[2].halfedge, 6);
      });
}

TEST(SurfaceArrangementOrdering,
     BoundarySegmentsOneEleventhApartOrderInEveryInputPermutation) {
  // Halfedge ids run opposite to the parameter order, as above.
  const std::vector<SyntheticWitness> witnesses = {
      {7, 0.5 + 2.0e-11}, {8, 0.5 + 1.0e-11}, {9, 0.5}};
  for_each_permutation(witnesses.size(), [&](const std::vector<std::size_t>
                                                 &order) {
    std::vector<int> ascending(order.begin(), order.end());
    EXPECT_EQ(order_boundary_segments(ascending, witnesses, true), -1);
    ASSERT_EQ(ascending.size(), 3U);
    EXPECT_EQ(witnesses[static_cast<std::size_t>(ascending[0])].halfedge, 9);
    EXPECT_EQ(witnesses[static_cast<std::size_t>(ascending[1])].halfedge, 8);
    EXPECT_EQ(witnesses[static_cast<std::size_t>(ascending[2])].halfedge, 7);

    std::vector<int> descending(order.begin(), order.end());
    EXPECT_EQ(order_boundary_segments(descending, witnesses, false), -1);
    ASSERT_EQ(descending.size(), 3U);
    EXPECT_EQ(witnesses[static_cast<std::size_t>(descending[0])].halfedge, 7);
    EXPECT_EQ(witnesses[static_cast<std::size_t>(descending[1])].halfedge, 8);
    EXPECT_EQ(witnesses[static_cast<std::size_t>(descending[2])].halfedge, 9);
  });
}

TEST(SurfaceArrangementOrdering,
     BoundarySegmentsWithEqualParameterReportTheTie) {
  const std::vector<SyntheticWitness> witnesses = {
      {3, 0.25}, {5, 0.75}, {4, 0.25}};
  for_each_permutation(
      witnesses.size(), [&](const std::vector<std::size_t> &order) {
        std::vector<int> segments(order.begin(), order.end());
        // The first tied segment in sorted order is halfedge 3 (witness 0).
        EXPECT_EQ(order_boundary_segments(segments, witnesses, true), 0);
      });
}

} // namespace
