// This file is part of Directional, a library for directional field processing.
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#include <gtest/gtest.h>

#include <directional/authority/AuthorityIds.h>
#include <directional/authority/ExactSourcePath.h>
#include <directional/authority/FieldTransportAtlas.h>

#include <array>
#include <cstdint>
#include <map>

namespace directional::authority {
namespace {

// Expected values are derived by hand (E02-T07).
//
// Face keys sort their vertices, so the face (3, 7, 11) has key positions 0, 1,
// 2 for vertices 3, 7, 11. The face (3, 7, 13) is a distinct source binding.
//
// P = (1/2, 1/3, 1/6) and Q = (1/2 + 2^-80, 1/3 - 2^-80, 1/6) are face
// interiors on (3, 7, 11). P and Q differ exactly by 2^-80 in two coordinates.
//
// binary64 conversion truncates (GMP mpq_get_d), so:
//  - 1/2 + 2^-80 lies in [1/2, 1), where the binary64 spacing is 2^-53. It
//    truncates to 1/2.
//  - 1/3 = (1.0101...01 + 1/3 ulp) * 2^-2 with ulp 2^-54, because 2^54 = 1 mod
//    3. Truncation keeps 0x1.5555555555555p-2, and the remainder 2^-54/3 is
//    larger than 2^-80. So 1/3 - 2^-80 also truncates to 0x1.5555555555555p-2.
//  - 1/6 is unchanged, and it truncates to 0x1.5555555555555p-3.
// Hence P and Q have identical binary64 coordinates, and the rounded values
// cannot tell them apart. The exact points must.

SourceVertexId vertex(const std::int64_t index) {
  return SourceVertexId::from_index(index, 32U).value();
}

SourceFaceTopologyKey face(const std::int64_t a, const std::int64_t b,
                           const std::int64_t c) {
  return SourceFaceTopologyKey::make({vertex(a), vertex(b), vertex(c)}).value();
}

NetworkNodeId node(const std::int64_t index) {
  return NetworkNodeId::from_index(index, 16U).value();
}

FieldExactRational ratio(const std::int64_t numerator,
                         const std::int64_t denominator) {
  return FieldExactRational::from_ratio(numerator, denominator).value();
}

ExactSourcePoint face_point(const SourceFaceTopologyKey &key,
                            const FieldExactRational &a,
                            const FieldExactRational &b,
                            const FieldExactRational &c) {
  return canonical_exact_source_face_point(key, {a, b, c}).value();
}

// 2^-80 as an exact rational: (2^-40)^2.
FieldExactRational two_to_minus_eighty() {
  const auto twoToMinusForty = ratio(1, std::int64_t{1} << 40);
  return twoToMinusForty * twoToMinusForty;
}

ExactSourcePoint point_p(const SourceFaceTopologyKey &key) {
  return face_point(key, ratio(1, 2), ratio(1, 3), ratio(1, 6));
}

ExactSourcePoint point_q(const SourceFaceTopologyKey &key) {
  const auto tiny = two_to_minus_eighty();
  return face_point(key, ratio(1, 2) + tiny, ratio(1, 3) - tiny, ratio(1, 6));
}

double binary64(const FieldExactRational &value) {
  return static_cast<double>(value.to_double());
}

const std::array<FieldExactRational, 3> &face_weights(const ExactSourcePoint &point) {
  return std::get<ExactSourceFacePoint>(point).barycentric;
}

TEST(ExactPointBinding, RepeatedBindingReusesItsIdentity) {
  const auto key = face(3, 7, 11);
  const auto first = point_p(key);
  // The same exact point, spelled with unreduced fractions.
  const auto again = face_point(key, ratio(2, 4), ratio(2, 6), ratio(1, 6));
  ASSERT_EQ(first, again);

  std::map<ExactSourcePoint, NetworkNodeId> contactNodes;
  std::map<NetworkNodeId, ExactSourcePoint> nodePoints;
  EXPECT_EQ(bind_exact_witness(contactNodes, first, node(5)),
            ExactWitnessBinding::Inserted);
  EXPECT_EQ(bind_exact_witness(contactNodes, again, node(5)),
            ExactWitnessBinding::Repeated);
  EXPECT_EQ(contactNodes.size(), 1U);
  EXPECT_EQ(bind_exact_witness(nodePoints, node(5), first),
            ExactWitnessBinding::Inserted);
  EXPECT_EQ(bind_exact_witness(nodePoints, node(5), again),
            ExactWitnessBinding::Repeated);
  EXPECT_EQ(nodePoints.size(), 1U);
}

TEST(ExactPointBinding, NearbyPointsStayDistinctWhenTheirBinary64ValuesAgree) {
  const auto key = face(3, 7, 11);
  const auto p = point_p(key);
  const auto q = point_q(key);
  ASSERT_NE(p, q);

  // Premise: P and Q have the same truncated binary64 coordinates. The
  // expected values are 1/2, 0x1.5555555555555p-2 and 0x1.5555555555555p-3.
  for (std::size_t corner = 0U; corner < 3U; ++corner) {
    EXPECT_EQ(binary64(face_weights(p)[corner]), binary64(face_weights(q)[corner]));
  }
  EXPECT_EQ(binary64(face_weights(p)[0]), 0.5);
  EXPECT_EQ(binary64(face_weights(p)[1]), 0x1.5555555555555p-2);
  EXPECT_EQ(binary64(face_weights(p)[2]), 0x1.5555555555555p-3);

  std::map<ExactSourcePoint, NetworkNodeId> contactNodes;
  EXPECT_EQ(bind_exact_witness(contactNodes, p, node(5)),
            ExactWitnessBinding::Inserted);
  EXPECT_EQ(bind_exact_witness(contactNodes, q, node(6)),
            ExactWitnessBinding::Inserted);
  EXPECT_EQ(contactNodes.size(), 2U);
  EXPECT_EQ(contactNodes.at(p), node(5));
  EXPECT_EQ(contactNodes.at(q), node(6));
}

TEST(ExactPointBinding, EqualRoundedCoordinatesOnDistinctFacesStayDistinct) {
  const auto onFaceA = point_p(face(3, 7, 11));
  const auto onFaceB = point_p(face(3, 7, 13));
  ASSERT_NE(onFaceA, onFaceB);
  // The same weights in the same key order, so the rounded coordinates agree.
  for (std::size_t corner = 0U; corner < 3U; ++corner) {
    EXPECT_EQ(binary64(face_weights(onFaceA)[corner]),
              binary64(face_weights(onFaceB)[corner]));
  }

  std::map<ExactSourcePoint, NetworkNodeId> contactNodes;
  std::map<NetworkNodeId, ExactSourcePoint> nodePoints;
  EXPECT_EQ(bind_exact_witness(contactNodes, onFaceA, node(5)),
            ExactWitnessBinding::Inserted);
  EXPECT_EQ(bind_exact_witness(contactNodes, onFaceB, node(6)),
            ExactWitnessBinding::Inserted);
  EXPECT_EQ(contactNodes.size(), 2U);
  EXPECT_EQ(bind_exact_witness(nodePoints, node(5), onFaceA),
            ExactWitnessBinding::Inserted);
  EXPECT_EQ(bind_exact_witness(nodePoints, node(6), onFaceB),
            ExactWitnessBinding::Inserted);
  EXPECT_EQ(nodePoints.size(), 2U);
}

TEST(ExactPointBinding, ContradictoryWitnessRefusesAndKeepsTheFirstBinding) {
  const auto key = face(3, 7, 11);
  const auto p = point_p(key);
  const auto q = point_q(key);

  // One exact point with two nodes is contradictory.
  std::map<ExactSourcePoint, NetworkNodeId> contactNodes;
  ASSERT_EQ(bind_exact_witness(contactNodes, p, node(5)),
            ExactWitnessBinding::Inserted);
  EXPECT_EQ(bind_exact_witness(contactNodes, p, node(6)),
            ExactWitnessBinding::Contradicted);
  EXPECT_EQ(contactNodes.at(p), node(5));
  EXPECT_EQ(contactNodes.size(), 1U);

  // One node with two exact points is contradictory, even when the two points
  // have the same rounded coordinates.
  std::map<NetworkNodeId, ExactSourcePoint> nodePoints;
  ASSERT_EQ(bind_exact_witness(nodePoints, node(5), p),
            ExactWitnessBinding::Inserted);
  EXPECT_EQ(bind_exact_witness(nodePoints, node(5), q),
            ExactWitnessBinding::Contradicted);
  EXPECT_EQ(nodePoints.at(node(5)), p);
  EXPECT_EQ(nodePoints.size(), 1U);
}

} // namespace
} // namespace directional::authority
