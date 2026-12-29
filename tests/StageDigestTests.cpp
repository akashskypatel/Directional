#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <limits>
#include <optional>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include <directional/pipeline/RemeshPipeline.h>
#include <directional/pipeline/StageDigest.h>

namespace {

struct Mesh {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
};

// Two unit squares side by side, as in the phase-20 stage-lineage fixture.
Mesh two_square_components() {
  Mesh mesh;
  mesh.vertices.resize(8, 3);
  mesh.vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 0.0,
      3.0, 0.0, 0.0, 4.0, 0.0, 0.0, 4.0, 1.0, 0.0, 3.0, 1.0, 0.0;
  mesh.faces.resize(4, 3);
  mesh.faces << 0, 1, 2, 0, 2, 3, 4, 5, 6, 4, 6, 7;
  return mesh;
}

// make_planar_grid(1) of the phase-20 fixtures: one cell, two triangles.
Mesh planar_grid_one() {
  Mesh mesh;
  mesh.vertices.resize(4, 3);
  mesh.vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 1.0, 1.0, 0.0;
  mesh.faces.resize(2, 3);
  mesh.faces << 0, 1, 3, 0, 3, 2;
  return mesh;
}

Eigen::MatrixXd constant_raw_field(const Eigen::Index faceCount) {
  Eigen::MatrixXd raw(faceCount, 12);
  for (Eigen::Index face = 0; face < faceCount; ++face) {
    raw.block(face, 0, 1, 3) << 1.0, 0.0, 0.0;
    raw.block(face, 3, 1, 3) << 0.0, 1.0, 0.0;
    raw.block(face, 6, 1, 3) << -1.0, 0.0, 0.0;
    raw.block(face, 9, 1, 3) << 0.0, -1.0, 0.0;
  }
  return raw;
}

directional::pipeline::RemeshOptions surface_options() {
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.retainIntermediateGeometry = true;
  options.surfaceCells.allowSourceGridRecovery = true;
  options.lengthRatio = 0.2;
  // The optimizer wall-time gate makes the verdict depend on machine speed.
  // Raising the public ratio disables the gate for the digest fixtures. The
  // digest excludes the gate flag, so this only pins the verdict.
  options.surfaceCells.maxOptimizerTimeRatio = 1.0e9;
  return options;
}

directional::pipeline::RemeshResult run(const Mesh &mesh) {
  return directional::pipeline::remesh_from_raw_cross_field(
      mesh.vertices, mesh.faces, constant_raw_field(mesh.faces.rows()),
      surface_options());
}

// Stages whose digests are enforced across platforms. Every other digested
// stage is printed for diagnosis only:
//  - arrangement, simplification, completion and optimization digest stored
//    vertex, node or halfedge indices, which are numbering-dependent until
//    E02-T21 makes the numbering canonical (plan Q7).
// Metric and relief are not digested (floating target size; relief waits for
// E02-T09). Tracing, strands and embedding are not digested in this slice.
// global-topology-plan has no digest (see StageDigest.h).
bool is_comparable_stage(const std::string &stage) {
  return stage == "source" || stage == "source-labels" ||
         stage == "surface-cut-graph" || stage == "feature" ||
         stage == "validation";
}

// Stages whose digests the fixture test must find in the table.
const std::vector<std::string> &digested_stages() {
  static const std::vector<std::string> stages = {
      "source", "source-labels", "surface-cut-graph", "feature",
      "arrangement", "simplification", "completion", "optimization",
      "validation"};
  return stages;
}

struct DigestRow {
  std::string stage;
  std::optional<std::uint64_t> digest;
};

// The table in pipeline order. Context products are recorded in pipeline order
// and carry their own digest. A lineage record is recorded together with the
// context product of the same name, so the two lists pair in order: the
// lineage digest is taken from its pair. A lineage record with no pair is
// appended, so it is never dropped from the table.
std::vector<DigestRow> digest_rows(
    const directional::pipeline::RemeshResult &result) {
  const std::vector<directional::SurfaceCellStageLineage> &lineage =
      result.diagnostics.surfaceCellStageLineage;
  std::vector<DigestRow> rows;
  std::size_t next = 0;
  for (const directional::pipeline::SurfaceCellContextProductDebug &product :
       result.surfaceCellContext.debugProducts) {
    DigestRow row{product.name, product.semanticDigest};
    if (next < lineage.size() && lineage[next].stage == product.name) {
      row.digest = lineage[next].semanticDigest;
      ++next;
    }
    rows.push_back(row);
  }
  for (; next < lineage.size(); ++next) {
    rows.push_back({lineage[next].stage, lineage[next].semanticDigest});
  }
  return rows;
}

// Reports the first stage, in pipeline order, whose digest differs from the
// expected table, or is absent from the actual table. Empty means equal.
std::string first_divergence(const std::vector<DigestRow> &expected,
                             const std::vector<DigestRow> &actual) {
  for (std::size_t index = 0; index < expected.size(); ++index) {
    if (index >= actual.size()) {
      return "stage=" + expected[index].stage + " missing from actual";
    }
    if (expected[index].stage != actual[index].stage ||
        expected[index].digest != actual[index].digest) {
      return "stage=" + expected[index].stage + " position=" +
             std::to_string(index) + " differs";
    }
  }
  return actual.size() > expected.size() ? "extra actual stages" : "";
}

void print_table(const std::string &fixture,
                 const directional::pipeline::RemeshResult &result,
                 const double seconds) {
  std::cout << "STAGE_DIGEST_TIME fixture=" << fixture << " wall_seconds="
            << seconds << " optimizer_seconds="
            << result.diagnostics.surfaceCellOptimizationSeconds
            << " pipeline_seconds="
            << result.diagnostics.overallPipelineSeconds << '\n';
  for (const DigestRow &row : digest_rows(result)) {
    std::cout << "STAGE_DIGEST fixture=" << fixture << " stage=" << row.stage
              << " comparable=" << (is_comparable_stage(row.stage) ? "yes" : "no")
              << " digest="
              << (row.digest.has_value()
                      ? directional::pipeline::structural_hash_string(*row.digest)
                      : std::string("absent"))
              << '\n';
  }
}

void expect_comparable_digests(const std::string &fixture,
                               const directional::pipeline::RemeshResult &result) {
  ASSERT_TRUE(result.is_produced())
      << result.diagnostics.terminalFailureCode << "/"
      << result.diagnostics.terminalFailureStage;
  const std::vector<DigestRow> rows = digest_rows(result);
  for (const std::string &stage : digested_stages()) {
    const auto found = std::find_if(
        rows.begin(), rows.end(),
        [&](const DigestRow &row) { return row.stage == stage; });
    ASSERT_NE(found, rows.end()) << fixture << " has no row for stage " << stage;
    EXPECT_TRUE(found->digest.has_value())
        << fixture << " stage " << stage << " has no semantic digest";
  }
  // Not comparable: the row must stay absent, so a digest cannot be added here
  // without also changing the comparable set.
  const auto plan = std::find_if(
      rows.begin(), rows.end(),
      [](const DigestRow &row) { return row.stage == "global-topology-plan"; });
  ASSERT_NE(plan, rows.end()) << fixture << " has no global-topology-plan row";
  EXPECT_FALSE(plan->digest.has_value());
}

// Cross-platform agreement of the comparable digests for commit 1b4944250
// (Linux and macOS CI, both fixtures). Rows are in pipeline order. The values
// are bumped together with kStageDigestSchemaVersion: any serializer change
// changes them on every platform, so the table is regenerated in the same change.
constexpr std::uint32_t kExpectedTableSchemaVersion = 1U;

struct ExpectedDigest {
  std::string fixture;
  std::string stage;
  std::uint64_t digest;
};

const std::vector<ExpectedDigest> &expected_comparable_digests() {
  static const std::vector<ExpectedDigest> table = {
      {"two-square-components", "source", 0xcbb1357aa3c54d12ULL},
      {"two-square-components", "feature", 0x2c4ee226ae818ac4ULL},
      {"two-square-components", "source-labels", 0x53c60dc691645b33ULL},
      {"two-square-components", "surface-cut-graph", 0x717a19f7522ebf69ULL},
      {"two-square-components", "validation", 0x78375d0075fb9b8cULL},
      {"planar-grid", "source", 0x361afb233477ab9dULL},
      {"planar-grid", "feature", 0x1e9ac3a11caa049fULL},
      {"planar-grid", "source-labels", 0x2abfb28f2d0c7ab3ULL},
      {"planar-grid", "surface-cut-graph", 0x9fbc6c753645cfa3ULL},
      {"planar-grid", "validation", 0x68fc8970151d596cULL},
  };
  return table;
}

std::string digest_text(const std::optional<std::uint64_t> &digest) {
  return digest.has_value() ? directional::pipeline::structural_hash_string(*digest)
                            : std::string("absent");
}

// The first comparable stage, in pipeline order, whose digest differs from the
// expected rows of this fixture. Non-comparable rows are not compared. Returns
// an empty string when the fixture matches.
std::string first_expected_mismatch(const std::string &fixture,
                                    const std::vector<ExpectedDigest> &expected,
                                    const std::vector<DigestRow> &rows) {
  std::vector<ExpectedDigest> wanted;
  for (const ExpectedDigest &entry : expected) {
    if (entry.fixture == fixture) {
      wanted.push_back(entry);
    }
  }
  std::vector<DigestRow> actual;
  for (const DigestRow &row : rows) {
    if (is_comparable_stage(row.stage)) {
      actual.push_back(row);
    }
  }
  const std::size_t count = std::max(wanted.size(), actual.size());
  for (std::size_t index = 0; index < count; ++index) {
    const bool haveWanted = index < wanted.size();
    const bool haveActual = index < actual.size();
    if (haveWanted && haveActual && wanted[index].stage == actual[index].stage &&
        actual[index].digest == wanted[index].digest) {
      continue;
    }
    const std::string stage = haveWanted ? wanted[index].stage : actual[index].stage;
    std::string message = "fixture=" + fixture + " first differing stage=" + stage +
                          " expected=" +
                          (haveWanted ? digest_text(wanted[index].digest) : "absent") +
                          " actual=" +
                          (haveActual ? digest_text(actual[index].digest) : "absent");
    if (haveWanted && haveActual && actual[index].stage != stage) {
      message += " (actual stage at this position is " + actual[index].stage + ")";
    }
    return message;
  }
  return "";
}

void expect_expected_digests(const std::string &fixture,
                             const directional::pipeline::RemeshResult &result) {
  EXPECT_EQ(kExpectedTableSchemaVersion,
            directional::pipeline::kStageDigestSchemaVersion)
      << "the expected table is bumped with the schema version";
  const std::string mismatch = first_expected_mismatch(
      fixture, expected_comparable_digests(), digest_rows(result));
  EXPECT_TRUE(mismatch.empty()) << mismatch;
}

} // namespace

TEST(StageDigestFixtures, TwoSquareComponentsDigestsComparableStages) {
  const auto start = std::chrono::steady_clock::now();
  const directional::pipeline::RemeshResult result = run(two_square_components());
  const double seconds =
      std::chrono::duration<double>(std::chrono::steady_clock::now() - start)
          .count();
  print_table("two-square-components", result, seconds);
  expect_comparable_digests("two-square-components", result);
  expect_expected_digests("two-square-components", result);
}

TEST(StageDigestFixtures, PlanarGridDigestsComparableStages) {
  const auto start = std::chrono::steady_clock::now();
  const directional::pipeline::RemeshResult result = run(planar_grid_one());
  const double seconds =
      std::chrono::duration<double>(std::chrono::steady_clock::now() - start)
          .count();
  print_table("planar-grid", result, seconds);
  expect_comparable_digests("planar-grid", result);
  expect_expected_digests("planar-grid", result);
}

TEST(StageDigestComparator, EqualTablesHaveNoDivergence) {
  const std::vector<DigestRow> table = {{"feature", 1U}, {"validation", 2U}};
  EXPECT_EQ("", first_divergence(table, table));
}

TEST(StageDigestComparator, FirstDifferingStageIsNamedWhenLaterStageAlsoDiffers) {
  const std::vector<DigestRow> expected = {
      {"feature", 1U}, {"arrangement", 2U}, {"validation", 3U}};
  const std::vector<DigestRow> actual = {
      {"feature", 1U}, {"arrangement", 9U}, {"validation", 8U}};
  EXPECT_EQ("stage=arrangement position=1 differs",
            first_divergence(expected, actual));
}

TEST(StageDigestComparator, AbsentDigestIsNotEqualToZero) {
  const std::vector<DigestRow> expected = {{"feature", 0U}};
  const std::vector<DigestRow> actual = {{"feature", std::nullopt}};
  EXPECT_NE("", first_divergence(expected, actual));
}

TEST(StageDigestComparator, ExpectedMismatchNamesFirstStageWithValues) {
  const std::vector<ExpectedDigest> expected = {
      {"f", "source", 1U}, {"f", "feature", 2U}, {"f", "validation", 3U}};
  const std::vector<DigestRow> actual = {
      {"source", 1U}, {"feature", 9U}, {"validation", 8U}};
  EXPECT_EQ("fixture=f first differing stage=feature expected=0000000000000002 "
            "actual=0000000000000009",
            first_expected_mismatch("f", expected, actual));
}

TEST(StageDigestComparator, ExpectedMismatchShowsAbsentDigest) {
  const std::vector<ExpectedDigest> expected = {
      {"f", "source", 1U}, {"f", "feature", 2U}, {"f", "validation", 3U}};
  const std::vector<DigestRow> actual = {
      {"source", 1U}, {"feature", std::nullopt}, {"validation", 3U}};
  EXPECT_EQ("fixture=f first differing stage=feature expected=0000000000000002 "
            "actual=absent",
            first_expected_mismatch("f", expected, actual));
}

TEST(StageDigestComparator, ExpectedMismatchNamesMissingStage) {
  const std::vector<ExpectedDigest> expected = {
      {"f", "source", 1U}, {"f", "feature", 2U}, {"f", "validation", 3U}};
  const std::vector<DigestRow> actual = {{"source", 1U}, {"feature", 2U}};
  EXPECT_EQ("fixture=f first differing stage=validation expected=0000000000000003 "
            "actual=absent",
            first_expected_mismatch("f", expected, actual));
}

TEST(StageDigestComparator, ExpectedMismatchIgnoresNonComparableRows) {
  // arrangement is digested but not comparable, so its value is not enforced.
  const std::vector<ExpectedDigest> expected = {
      {"f", "source", 1U}, {"f", "feature", 2U}};
  const std::vector<DigestRow> actual = {
      {"source", 1U}, {"arrangement", 99U}, {"feature", 2U}};
  EXPECT_EQ("", first_expected_mismatch("f", expected, actual));
}

TEST(StageDigestComparator, MissingStageIsNamed) {
  const std::vector<DigestRow> expected = {{"feature", 1U}, {"completion", 2U}};
  const std::vector<DigestRow> actual = {{"feature", 1U}};
  EXPECT_EQ("stage=completion missing from actual",
            first_divergence(expected, actual));
}

// Mutation and invariance checks on the real products of the two-square
// fixture. A "killed" mutant changes a semantic field and must change its
// stage digest. An "equivalent" change touches only excluded or canonicalized
// content and must leave the digest unchanged.
class StageDigestMutants : public ::testing::Test {
protected:
  void SetUp() override {
    result_ = run(two_square_components());
    ASSERT_TRUE(result_.is_produced());
    ASSERT_TRUE(result_.surfaceCellContext.hasFeatureMap);
    ASSERT_FALSE(result_.surfaceCellContext.productSnapshots.arrangement.halfedges.empty());
    ASSERT_TRUE(result_.surfaceCellContext.productSnapshots.hasOptimizationResult);
    ASSERT_TRUE(result_.surfaceCellContext.productSnapshots.hasValidationResult);
    ASSERT_TRUE(result_.surfaceCellContext.productSnapshots.hasSourceSurfaceLabels);
    ASSERT_TRUE(result_.surfaceCellContext.productSnapshots.surfaceCutGraph.has_value());
  }

  const directional::pipeline::RemeshResult &result() const { return result_; }

  directional::pipeline::RemeshResult result_;
};

TEST_F(StageDigestMutants, FeatureEdgeClassChangeIsKilled) {
  directional::geometry::AdaptiveFeatureMap map =
      result().surfaceCellContext.featureMap;
  ASSERT_FALSE(map.edges.empty());
  const auto base = directional::pipeline::stage_digest_feature(map);
  map.edges[0].edgeClass =
      map.edges[0].edgeClass == directional::geometry::AdaptiveFeatureClass::Hard
          ? directional::geometry::AdaptiveFeatureClass::Smooth
          : directional::geometry::AdaptiveFeatureClass::Hard;
  EXPECT_NE(base, directional::pipeline::stage_digest_feature(map));
}

TEST_F(StageDigestMutants, FeatureFloatingFieldsAreEquivalent) {
  // 1e-6 is far above round-off, so a digest that quantized these fields at
  // 1e-9 would see it. The digest must not.
  directional::geometry::AdaptiveFeatureMap map =
      result().surfaceCellContext.featureMap;
  ASSERT_FALSE(map.edges.empty());
  const auto base = directional::pipeline::stage_digest_feature(map);
  map.edges[0].angleRadians += 1.0e-6;
  map.edges[0].length *= 1.0 + 1.0e-6;
  map.edges[0].strength += 1.0e-6;
  map.vertexDensity = map.vertexDensity.array() + 1.0e-6;
  EXPECT_EQ(base, directional::pipeline::stage_digest_feature(map));
}

TEST_F(StageDigestMutants, FeatureStorageOrderIsCanonical) {
  // Reverse the edge storage and remap every index into it: edgeIndex values
  // and curve edge lists. The map describes the same features.
  directional::geometry::AdaptiveFeatureMap map =
      result().surfaceCellContext.featureMap;
  ASSERT_GT(map.edges.size(), 1U);
  const int last = static_cast<int>(map.edges.size()) - 1;
  const auto base = directional::pipeline::stage_digest_feature(map);
  std::reverse(map.edges.begin(), map.edges.end());
  for (auto &entry : map.edgeIndex) {
    entry.second = last - entry.second;
  }
  for (directional::geometry::AdaptiveFeatureCurve &curve : map.curves) {
    for (int &edge : curve.edges) {
      edge = last - edge;
    }
  }
  EXPECT_EQ(base, directional::pipeline::stage_digest_feature(map));
}

TEST_F(StageDigestMutants, ArrangementHalfedgeNextChangeIsKilled) {
  directional::geometry::SurfaceCellComplex complex =
      result().surfaceCellContext.productSnapshots.arrangement;
  ASSERT_FALSE(complex.halfedges.empty());
  const auto base = directional::pipeline::stage_digest_surface_complex(
      "arrangement", complex);
  complex.halfedges[0].next = complex.halfedges[0].next + 1;
  EXPECT_NE(base, directional::pipeline::stage_digest_surface_complex(
                      "arrangement", complex));
}

TEST_F(StageDigestMutants, ArrangementStageLabelIsPartOfDigest) {
  const directional::geometry::SurfaceCellComplex &complex =
      result().surfaceCellContext.productSnapshots.arrangement;
  EXPECT_NE(directional::pipeline::stage_digest_surface_complex("arrangement",
                                                                complex),
            directional::pipeline::stage_digest_surface_complex("simplification",
                                                                complex));
}

TEST_F(StageDigestMutants, ArrangementCoordinatesAreEquivalent) {
  directional::geometry::SurfaceCellComplex complex =
      result().surfaceCellContext.productSnapshots.arrangement;
  ASSERT_FALSE(complex.nodes.empty());
  const auto base = directional::pipeline::stage_digest_surface_complex(
      "arrangement", complex);
  for (directional::geometry::SurfaceArrangementNode &node : complex.nodes) {
    node.barycentric.array() += 1.0e-12;
    node.sourceEdgeParameter += 1.0e-12;
  }
  EXPECT_EQ(base, directional::pipeline::stage_digest_surface_complex(
                      "arrangement", complex));
}

TEST_F(StageDigestMutants, ArrangementStorageOrderIsCanonical) {
  directional::geometry::SurfaceCellComplex complex =
      result().surfaceCellContext.productSnapshots.arrangement;
  const auto base = directional::pipeline::stage_digest_surface_complex(
      "arrangement", complex);
  std::reverse(complex.nodes.begin(), complex.nodes.end());
  std::reverse(complex.halfedges.begin(), complex.halfedges.end());
  std::reverse(complex.cells.begin(), complex.cells.end());
  EXPECT_EQ(base, directional::pipeline::stage_digest_surface_complex(
                      "arrangement", complex));
}

TEST_F(StageDigestMutants, ArrangementCycleStartIsCanonical) {
  directional::geometry::SurfaceCellComplex complex =
      result().surfaceCellContext.productSnapshots.arrangement;
  const auto base = directional::pipeline::stage_digest_surface_complex(
      "arrangement", complex);
  bool rotated = false;
  for (directional::geometry::SurfaceArrangementCell &cell : complex.cells) {
    if (cell.halfedges.size() > 1U && cell.boundaryCycleOffsets.size() <= 1U) {
      std::rotate(cell.halfedges.begin(), cell.halfedges.begin() + 1,
                  cell.halfedges.end());
      rotated = true;
      break;
    }
  }
  ASSERT_TRUE(rotated) << "fixture has no single-cycle cell to rotate";
  EXPECT_EQ(base, directional::pipeline::stage_digest_surface_complex(
                      "arrangement", complex));
}

TEST_F(StageDigestMutants, CompletionQuadIndexChangeIsKilled) {
  Eigen::MatrixXi quads = result().surfaceCellContext.completedQuads;
  ASSERT_GT(quads.rows(), 0);
  const auto vertexCount = static_cast<Eigen::Index>(
      result().surfaceCellContext.completedVertices.rows());
  const auto base =
      directional::pipeline::stage_digest_quad_mesh("completion", quads, vertexCount);
  quads(0, 0) = (quads(0, 0) + 1) % static_cast<int>(vertexCount);
  EXPECT_NE(base, directional::pipeline::stage_digest_quad_mesh("completion",
                                                                quads, vertexCount));
}

TEST_F(StageDigestMutants, CompletionRowAndCornerOrderAreCanonical) {
  Eigen::MatrixXi quads = result().surfaceCellContext.completedQuads;
  ASSERT_GT(quads.rows(), 1);
  const auto vertexCount = static_cast<Eigen::Index>(
      result().surfaceCellContext.completedVertices.rows());
  const auto base =
      directional::pipeline::stage_digest_quad_mesh("completion", quads, vertexCount);
  Eigen::MatrixXi reversedRows = quads.colwise().reverse();
  EXPECT_EQ(base, directional::pipeline::stage_digest_quad_mesh(
                      "completion", reversedRows, vertexCount));
  Eigen::MatrixXi rotated = quads;
  Eigen::RowVectorXi corners = rotated.row(0);
  rotated.row(0) << corners.segment(1, corners.cols() - 1), corners(0);
  EXPECT_EQ(base, directional::pipeline::stage_digest_quad_mesh("completion",
                                                                rotated, vertexCount));
}

TEST_F(StageDigestMutants, OptimizationPositionsAreEquivalent) {
  directional::geometry::SurfaceOptimizationResult optimization =
      result().surfaceCellContext.productSnapshots.optimizationResult;
  ASSERT_GT(optimization.quads.rows(), 0);
  const auto vertexCount = optimization.vertices.rows();
  const auto base = directional::pipeline::stage_digest_quad_mesh(
      "optimization", optimization.quads, vertexCount);
  optimization.vertices.array() += 1.0e-15;
  EXPECT_EQ(base, directional::pipeline::stage_digest_quad_mesh(
                      "optimization", optimization.quads, vertexCount));
}

TEST_F(StageDigestMutants, ValidationVerdictChangeIsKilled) {
  directional::geometry::SurfaceFinalValidationReport report =
      result().surfaceCellContext.productSnapshots.validationResult;
  const auto base = directional::pipeline::stage_digest_validation(report);
  report.accepted = !report.accepted;
  EXPECT_NE(base, directional::pipeline::stage_digest_validation(report));
}

TEST_F(StageDigestMutants, ValidationCountChangeIsKilled) {
  directional::geometry::SurfaceFinalValidationReport report =
      result().surfaceCellContext.productSnapshots.validationResult;
  const auto base = directional::pipeline::stage_digest_validation(report);
  report.tJunctions += 1;
  EXPECT_NE(base, directional::pipeline::stage_digest_validation(report));
}

TEST_F(StageDigestMutants, ValidationMetricsAndWallTimeFlagAreEquivalent) {
  directional::geometry::SurfaceFinalValidationReport report =
      result().surfaceCellContext.productSnapshots.validationResult;
  const auto base = directional::pipeline::stage_digest_validation(report);
  report.surfaceP95 += 1.0e-12;
  report.scaledJacobianMin *= 1.0 + 1.0e-12;
  report.optimizerTimeWithinGate = !report.optimizerTimeWithinGate;
  EXPECT_EQ(base, directional::pipeline::stage_digest_validation(report));
}

// The source digest is a pure function of the input, so these run without the
// pipeline.
TEST(StageDigestSource, CoordinateOneUlpChangeIsKilled) {
  Mesh mesh = two_square_components();
  const auto base = directional::pipeline::stage_digest_source(mesh.vertices, mesh.faces);
  ASSERT_TRUE(base.has_value());
  mesh.vertices(4, 0) = std::nextafter(mesh.vertices(4, 0), 4.0);
  EXPECT_NE(base, directional::pipeline::stage_digest_source(mesh.vertices, mesh.faces));
}

TEST(StageDigestSource, ConnectivityChangeIsKilled) {
  Mesh mesh = two_square_components();
  const auto base = directional::pipeline::stage_digest_source(mesh.vertices, mesh.faces);
  ASSERT_TRUE(base.has_value());
  std::swap(mesh.faces(0, 1), mesh.faces(0, 2));
  EXPECT_NE(base, directional::pipeline::stage_digest_source(mesh.vertices, mesh.faces));
}

TEST(StageDigestSource, SignedZeroIsEquivalent) {
  // -0.0 and 0.0 are the same exact rational, so the digest must not change.
  Mesh mesh = two_square_components();
  const auto base = directional::pipeline::stage_digest_source(mesh.vertices, mesh.faces);
  ASSERT_TRUE(base.has_value());
  ASSERT_EQ(mesh.vertices(0, 0), 0.0);
  mesh.vertices(0, 0) = -0.0;
  EXPECT_EQ(base, directional::pipeline::stage_digest_source(mesh.vertices, mesh.faces));
}

TEST(StageDigestSource, NonFiniteCoordinateHasNoDigest) {
  // An absent digest is not a zero digest.
  Mesh mesh = two_square_components();
  mesh.vertices(2, 1) = std::numeric_limits<double>::quiet_NaN();
  EXPECT_FALSE(
      directional::pipeline::stage_digest_source(mesh.vertices, mesh.faces).has_value());
}

TEST_F(StageDigestMutants, SourceLabelChangeIsKilled) {
  directional::geometry::SourceSurfaceLabels labels =
      result().surfaceCellContext.productSnapshots.sourceSurfaceLabels;
  ASSERT_FALSE(labels.localSheetByFace.empty());
  const auto base = directional::pipeline::stage_digest_source_labels(labels);
  labels.localSheetByFace[0] += 1;
  EXPECT_NE(base, directional::pipeline::stage_digest_source_labels(labels));
}

TEST_F(StageDigestMutants, CutEdgeAdditionIsKilled) {
  const directional::geometry::SurfaceCutGraph &graph =
      *result().surfaceCellContext.productSnapshots.surfaceCutGraph;
  std::vector<directional::authority::SourceEdgeTopologyKey> edges = graph.cut_edges();
  const auto base = directional::pipeline::stage_digest_surface_cut_graph(
      edges, graph.certificate());
  // Add a source edge that is not already a cut edge.
  const auto vertex = [](const std::int64_t index) {
    return directional::authority::SourceVertexId::from_index(index, 8U).value();
  };
  for (std::int64_t a = 0; a < 8; ++a) {
    for (std::int64_t b = a + 1; b < 8; ++b) {
      const auto key = directional::authority::SourceEdgeTopologyKey::make(vertex(a), vertex(b));
      if (key &&
          std::find(edges.begin(), edges.end(), key.value()) == edges.end()) {
        edges.push_back(key.value());
        EXPECT_NE(base, directional::pipeline::stage_digest_surface_cut_graph(
                            edges, graph.certificate()));
        return;
      }
    }
  }
  FAIL() << "no unused source edge to add";
}

TEST_F(StageDigestMutants, CutCertificateFaceCountChangeIsKilled) {
  const directional::geometry::SurfaceCutGraph &graph =
      *result().surfaceCellContext.productSnapshots.surfaceCutGraph;
  directional::geometry::SurfaceCutGraphCellularityCertificate certificate =
      graph.certificate();
  const auto base = directional::pipeline::stage_digest_surface_cut_graph(
      graph.cut_edges(), certificate);
  certificate.faceCount += 1U;
  EXPECT_NE(base, directional::pipeline::stage_digest_surface_cut_graph(
                      graph.cut_edges(), certificate));
}

TEST_F(StageDigestMutants, CutGraphExcludedFieldsAreEquivalent) {
  // orbit (enumeration index), boundaryAnchorOrientation (relative to the
  // numbered anchor arc) and the owner census are excluded by design.
  const directional::geometry::SurfaceCutGraph &graph =
      *result().surfaceCellContext.productSnapshots.surfaceCutGraph;
  directional::geometry::SurfaceCutGraphCellularityCertificate certificate =
      graph.certificate();
  ASSERT_FALSE(certificate.faces.empty());
  const auto base = directional::pipeline::stage_digest_surface_cut_graph(
      graph.cut_edges(), certificate);
  for (directional::geometry::SurfaceCutGraphFaceCertificate &face :
       certificate.faces) {
    face.orbit += 7U;
    face.boundaryAnchorOrientation =
        directional::authority::reverse_orientation(face.boundaryAnchorOrientation);
  }
  certificate.sourceFaceOwners.clear();
  certificate.certifiedOwnerConflictCensus.clear();
  EXPECT_EQ(base, directional::pipeline::stage_digest_surface_cut_graph(
                      graph.cut_edges(), certificate));
}

TEST_F(StageDigestMutants, CutEdgeStorageOrderIsCanonical) {
  const directional::geometry::SurfaceCutGraph &graph =
      *result().surfaceCellContext.productSnapshots.surfaceCutGraph;
  std::vector<directional::authority::SourceEdgeTopologyKey> edges = graph.cut_edges();
  const auto vertex = [](const std::int64_t index) {
    return directional::authority::SourceVertexId::from_index(index, 8U).value();
  };
  // Two extra keys make the order observable, whatever the fixture's cut set.
  std::size_t added = 0U;
  for (std::int64_t a = 0; a < 8 && added < 2U; ++a) {
    for (std::int64_t b = a + 1; b < 8 && added < 2U; ++b) {
      const auto key = directional::authority::SourceEdgeTopologyKey::make(vertex(a), vertex(b));
      if (key &&
          std::find(edges.begin(), edges.end(), key.value()) == edges.end()) {
        edges.push_back(key.value());
        ++added;
      }
    }
  }
  ASSERT_EQ(added, 2U);
  const auto base = directional::pipeline::stage_digest_surface_cut_graph(
      edges, graph.certificate());
  std::reverse(edges.begin(), edges.end());
  EXPECT_EQ(base, directional::pipeline::stage_digest_surface_cut_graph(
                      edges, graph.certificate()));
}

// Fixture-level sensitivity: the same geometry with one square split along the
// other diagonal. The input connectivity changes, so the first diverging stage
// is "source", the first table row, which digests that connectivity.
TEST(StageDigestSensitivity, DiagonalChangeDivergesAtSourceStage) {
  Mesh changed = two_square_components();
  changed.faces.row(0) << 0, 1, 3;
  changed.faces.row(1) << 1, 2, 3;
  const directional::pipeline::RemeshResult base = run(two_square_components());
  const directional::pipeline::RemeshResult other = run(changed);
  ASSERT_TRUE(base.is_produced());
  ASSERT_TRUE(other.is_produced());
  EXPECT_EQ("stage=source position=0 differs",
            first_divergence(digest_rows(base), digest_rows(other)));
}
