#include <directional/core/TriMesh.h>
#include <directional/diagnostics/RemeshDiagnostics.h>
#include <directional/fields/CrossField.h>
#include <directional/geometry/AdaptiveFeatureMap.h>
#include <directional/geometry/MeshComponents.h>
#include <directional/geometry/SurfaceCellTracing.h>
#include <directional/pipeline/RemeshPipeline.h>

#include "support/SourceText.h"

#include <gtest/gtest.h>

#include <Eigen/Core>

#include <algorithm>
#include <array>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <map>
#include <regex>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {

using directional::FloatingSolveCountScope;
using directional::FloatingSolveSite;

// Two triangles meeting at a right-angle hinge: the smallest mesh with an
// interior edge, so the cross-field power system has two faces to solve.
void make_hinge_pair(Eigen::MatrixXd &vertices, Eigen::MatrixXi &faces) {
  const double angle = 3.14159265358979323846 / 2.0;
  vertices.resize(4, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 1.0,
      std::cos(angle), std::sin(angle);
  faces.resize(2, 3);
  faces << 0, 1, 2, 1, 3, 2;
}

// Regular tetrahedron with integer corners and outward faces. Every edge is a
// sharp crease, so every edge becomes a hard feature rail. Two edges of one face
// meet at 60 degrees, which no 90-degree cross can carry at once.
void make_regular_tetrahedron(Eigen::MatrixXd &vertices, Eigen::MatrixXi &faces) {
  vertices.resize(4, 3);
  vertices << 1.0, 1.0, 1.0, 1.0, -1.0, -1.0, -1.0, 1.0, -1.0, -1.0, -1.0, 1.0;
  faces.resize(4, 3);
  faces << 0, 1, 2, 0, 3, 1, 0, 2, 3, 1, 3, 2;
}

std::string trim(const std::string &text) {
  const auto first = text.find_first_not_of(" \t\r");
  if (first == std::string::npos) {
    return "";
  }
  const auto last = text.find_last_not_of(" \t\r");
  return text.substr(first, last - first + 1);
}

// Reasons that the allowlist below carries for each kind of site.
constexpr const char *kPowerSolve =
    "E02-T11 S4 removes: cross-field power system, Eigen SimplicialLDLT "
    "factorization and solve (CrossField.cpp)";
constexpr const char *kBarycentricDerivativeSolve =
    "E02-T12 S2 removes: barycentric_derivative normal-equation LDLT solve";
constexpr const char *kFaceBarycentricInverse =
    "E02-T12 S2 removes: face_barycentric_from_uv 2x2 Eigen inverse";
constexpr const char *kChartBarycentricInverse =
    "E02-T12 S2 removes: chart_barycentric 2x2 Eigen inverse";
constexpr const char *kQuarterTurnInverse =
    "integer QuarterTurn inverse: a group element of the quarter-turn "
    "transport, not a floating solve; stays allowed";

struct AllowedSite {
  const char *file;
  const char *code;
  const char *reason;
};

// Strict mesh-only route sources. A forbidden solver token in any of them must
// be an allowlisted site, one entry per occurrence, or the test fails.
constexpr const char *kStrictRouteSources[] = {
    "src/fields/CrossField.cpp",
    "src/fields/FieldMatching.cpp",
    "src/fields/FieldCombing.cpp",
    "src/geometry/SurfaceCellTracing.cpp",
    "src/pipeline/RemeshPipeline.cpp",
    "src/pipeline/InputConditioner.cpp",
    "src/authority/FieldTransportAtlas.cpp",
};

constexpr AllowedSite kAllowedSites[] = {
    {"src/authority/FieldTransportAtlas.cpp",
     R"strict(const QuarterTurn reverse = forward.inverse();)strict",
     kQuarterTurnInverse},
    {"src/authority/FieldTransportAtlas.cpp",
     R"strict(forward, forward.inverse(), forwardLift,)strict",
     kQuarterTurnInverse},
    {"src/fields/CrossField.cpp",
     R"strict(Eigen::SimplicialLDLT<ComplexSparseMatrix> solver;)strict",
     kPowerSolve},
    {"src/fields/CrossField.cpp",
     R"strict(power.tail(faceCount - 1) = solver.solve(rhs);)strict",
     kPowerSolve},
    {"src/geometry/SurfaceCellTracing.cpp",
     R"strict((basis.transpose() * basis).ldlt().solve(basis.transpose() *)strict",
     kBarycentricDerivativeSolve},
    {"src/geometry/SurfaceCellTracing.cpp",
     R"strict(authority::QuarterTurn::from_integer(segment.matching).inverse().value());)strict",
     kQuarterTurnInverse},
    {"src/geometry/SurfaceCellTracing.cpp",
     R"strict(backward->transport == oriented.firstToSecond.inverse();)strict",
     kQuarterTurnInverse},
    {"src/geometry/SurfaceCellTracing.cpp",
     R"strict(branchAuthority.localFaceBranchRotation.inverse(), localBranch);)strict",
     kQuarterTurnInverse},
    {"src/geometry/SurfaceCellTracing.cpp",
     R"strict(candidateReverse != candidateForward.inverse() ||)strict",
     kQuarterTurnInverse},
    {"src/geometry/SurfaceCellTracing.cpp",
     R"strict(carrier->firstToSecond.inverse()})strict",
     kQuarterTurnInverse},
    {"src/geometry/SurfaceCellTracing.cpp",
     R"strict(carrier->firstToSecond.inverse()};)strict",
     kQuarterTurnInverse},
    {"src/geometry/SurfaceCellTracing.cpp",
     R"strict(const Eigen::Vector2d coordinates = matrix.inverse() * (uv - a);)strict",
     kFaceBarycentricInverse},
    {"src/geometry/SurfaceCellTracing.cpp",
     R"strict(const Eigen::Vector2d local = matrix.inverse() * (uv - triangle.uv[0]);)strict",
     kChartBarycentricInverse},
    {"src/geometry/SurfaceCellTracing.cpp",
     R"strict(probeCarrier->firstToSecond.inverse()})strict",
     kQuarterTurnInverse},
    {"src/geometry/SurfaceCellTracing.cpp",
     R"strict(record->firstToSecond.inverse() == transition.firstToSecond));)strict",
     kQuarterTurnInverse},
    {"src/geometry/SurfaceCellTracing.cpp",
     R"strict(record.edge, from, to, record.firstToSecond.inverse()};)strict",
     kQuarterTurnInverse},
    {"src/geometry/SurfaceCellTracing.cpp",
     R"strict(return compose(reverseCutGauge.inverse(),)strict",
     kQuarterTurnInverse},
    {"src/geometry/SurfaceCellTracing.cpp",
     R"strict(reverse->transport != forward->transport.inverse() ||)strict",
     kQuarterTurnInverse},
    {"src/geometry/SurfaceCellTracing.cpp",
     R"strict(reverse->transport != forward->transport.inverse()))strict",
     kQuarterTurnInverse},
    {"src/geometry/SurfaceCellTracing.cpp",
     R"strict(reverse->transport != forward->transport.inverse()))strict",
     kQuarterTurnInverse},
    {"src/geometry/SurfaceCellTracing.cpp",
     R"strict(reverse->transport != forward->transport.inverse()) {)strict",
     kQuarterTurnInverse},
    {"src/geometry/SurfaceCellTracing.cpp",
     R"strict(reverse->transport != forward->transport.inverse()) {)strict",
     kQuarterTurnInverse},
    {"src/geometry/SurfaceCellTracing.cpp",
     R"strict(reverse->transport == expected.inverse();)strict",
     kQuarterTurnInverse},
    {"src/geometry/SurfaceCellTracing.cpp",
     R"strict(transport = transport.inverse();)strict",
     kQuarterTurnInverse},
    {"src/geometry/SurfaceCellTracing.cpp",
     R"strict(underlying->firstToSecond.inverse()};)strict",
     kQuarterTurnInverse},
    {"src/pipeline/RemeshPipeline.cpp",
     R"strict(certificate.forward().inverse() != certificate.reverse()) {)strict",
     kQuarterTurnInverse},
    {"src/pipeline/RemeshPipeline.cpp",
     R"strict(compose(relationState->branchRotation, cutPlacementBranch.inverse());)strict",
     kQuarterTurnInverse},
    {"src/pipeline/RemeshPipeline.cpp",
     R"strict(compose(secondRegional, firstRegional.inverse());)strict",
     kQuarterTurnInverse},
    {"src/pipeline/RemeshPipeline.cpp",
     R"strict(firstGauge.localFaceBranchRotation.inverse(),)strict",
     kQuarterTurnInverse},
    {"src/pipeline/RemeshPipeline.cpp",
     R"strict(published.branchAuthority.localFaceBranchRotation.inverse(),)strict",
     kQuarterTurnInverse},
    {"src/pipeline/RemeshPipeline.cpp",
     R"strict(secondGauge.localFaceBranchRotation.inverse(),)strict",
     kQuarterTurnInverse},
};

} // namespace

// Floating-solve trap for the strict SurfaceCells route. The mesh-only strict run
// must reach zero floating solves at every site: the field comes from the exact
// chain, and the rest of the strict route is solver-free. The positive control
// below keeps the trap honest by showing the counter does record a solve.
TEST(StrictRouteSolverTrap, StrictMeshOnlyRunRecordsNoFloatingSolveAtAnySite) {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
  make_hinge_pair(vertices, faces);
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.parallelizeComponents = false;
  options.lengthRatio = 0.2;

  const FloatingSolveCountScope scope;
  (void)directional::pipeline::remesh_from_mesh(vertices, faces, options);
  EXPECT_EQ(scope.total(), 0U);
  for (std::size_t site = 0;
       site < static_cast<std::size_t>(FloatingSolveSite::count); ++site) {
    EXPECT_EQ(scope.count(static_cast<FloatingSolveSite>(site)), 0U)
        << "site " << site;
  }
}

TEST(StrictRouteSolverTrap, NonStrictMeshOnlyRunRecordsPowerFieldFactorization) {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
  make_hinge_pair(vertices, faces);
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::Legacy;
  options.surfaceCells.enabled = false;
  options.lengthRatio = 0.2;

  const FloatingSolveCountScope scope;
  (void)directional::pipeline::remesh_from_mesh(vertices, faces, options);
  EXPECT_GT(scope.count(FloatingSolveSite::power_field_factorization), 0U);
}

TEST(StrictRouteSolverTrap, CountScopeCountsOnlySolvesRecordedWhileAlive) {
  directional::record_floating_solve(
      FloatingSolveSite::chart_barycentric_inverse);
  const FloatingSolveCountScope scope;
  directional::record_floating_solve(FloatingSolveSite::face_barycentric_inverse);
  directional::record_floating_solve(FloatingSolveSite::face_barycentric_inverse);

  EXPECT_EQ(scope.count(FloatingSolveSite::face_barycentric_inverse), 2U);
  EXPECT_EQ(scope.count(FloatingSolveSite::chart_barycentric_inverse), 0U);
  EXPECT_EQ(scope.total(), 2U);
}

// Every forbidden solver token on the strict route must be an allowlisted site.
// The check reads the source tree, so a token added to a strict-route file fails
// it. An allowlisted site that disappears must also be removed from the list.
TEST(StrictRouteSolverTokens, ForbiddenSolverTokensAreAllowlistedSites) {
  const std::regex token(
      R"(\b(SimplicialLDLT|SimplicialLLT|SparseLU|PartialPivLU|FullPivLU|ColPivHouseholderQR|HouseholderQR)\b|\.(ldlt|llt|lu|partialPivLu|fullPivLu|colPivHouseholderQr|householderQr|solve|inverse)\s*\()");
  const std::filesystem::path root = DIRECTIONAL_SOURCE_ROOT;

  std::map<std::pair<std::string, std::string>, int> found;
  for (const char *file : kStrictRouteSources) {
    std::ifstream stream(root / file);
    ASSERT_TRUE(stream.good()) << "cannot read " << file;
    std::ostringstream buffer;
    buffer << stream.rdbuf();
    const std::string text = buffer.str();
    std::istringstream original(text);
    std::istringstream stripped(strip_comments_and_literals(text));
    std::string rawLine;
    std::string codeLine;
    while (std::getline(original, rawLine) && std::getline(stripped, codeLine)) {
      if (std::regex_search(codeLine, token)) {
        ++found[{file, trim(rawLine)}];
      }
    }
  }

  std::map<std::pair<std::string, std::string>, int> allowed;
  for (const AllowedSite &site : kAllowedSites) {
    ++allowed[{site.file, trim(site.code)}];
  }

  std::vector<std::string> violations;
  for (const auto &[key, count] : found) {
    const auto it = allowed.find(key);
    const int expected = it == allowed.end() ? 0 : it->second;
    if (count > expected) {
      violations.push_back("unallowlisted solver token in " + key.first + ": " +
                           key.second);
    }
  }
  for (const auto &[key, count] : allowed) {
    const auto it = found.find(key);
    const int actual = it == found.end() ? 0 : it->second;
    if (count > actual) {
      violations.push_back("stale allowlist entry in " + key.first + ": " +
                           key.second);
    }
  }
  std::string report;
  for (const std::string &violation : violations) {
    report += violation + "\n";
  }
  EXPECT_TRUE(violations.empty()) << report;
}

namespace {

void expect_same_feature_map(
    const directional::geometry::AdaptiveFeatureMap &expected,
    const directional::geometry::AdaptiveFeatureMap &actual) {
  ASSERT_EQ(expected.edges.size(), actual.edges.size());
  for (std::size_t index = 0; index < expected.edges.size(); ++index) {
    const auto &want = expected.edges[index];
    const auto &got = actual.edges[index];
    EXPECT_EQ(want.vertices, got.vertices) << "edge " << index;
    EXPECT_EQ(want.incidentFaces, got.incidentFaces) << "edge " << index;
    EXPECT_EQ(want.component, got.component) << "edge " << index;
    EXPECT_EQ(want.curve, got.curve) << "edge " << index;
    EXPECT_EQ(want.angleRadians, got.angleRadians) << "edge " << index;
    EXPECT_EQ(want.strength, got.strength) << "edge " << index;
    EXPECT_EQ(want.ridgeValleyConfidence, got.ridgeValleyConfidence)
        << "edge " << index;
    EXPECT_EQ(want.length, got.length) << "edge " << index;
    EXPECT_EQ(want.edgeClass, got.edgeClass) << "edge " << index;
    EXPECT_EQ(want.userTagged, got.userTagged) << "edge " << index;
  }
  EXPECT_TRUE(expected.edgeIndex == actual.edgeIndex);
  EXPECT_EQ(expected.componentStats.size(), actual.componentStats.size());
  EXPECT_EQ(expected.curves.size(), actual.curves.size());
  ASSERT_EQ(expected.vertexDensity.size(), actual.vertexDensity.size());
  EXPECT_TRUE(expected.vertexDensity == actual.vertexDensity);
  EXPECT_EQ(expected.hasNonManifold, actual.hasNonManifold);
  EXPECT_EQ(expected.tangentRejectedEdges, actual.tangentRejectedEdges);
  EXPECT_EQ(expected.indexedLookupCount, actual.indexedLookupCount);
}

void expect_same_rails(
    const std::vector<directional::geometry::SurfaceCellRail> &expected,
    const std::vector<directional::geometry::SurfaceCellRail> &actual) {
  ASSERT_EQ(expected.size(), actual.size());
  for (std::size_t index = 0; index < expected.size(); ++index) {
    const auto &want = expected[index];
    const auto &got = actual[index];
    EXPECT_TRUE(want.id == got.id) << "rail " << index;
    EXPECT_EQ(want.kind, got.kind) << "rail " << index;
    EXPECT_EQ(want.curveId, got.curveId) << "rail " << index;
    EXPECT_EQ(want.component, got.component) << "rail " << index;
    EXPECT_EQ(want.closed, got.closed) << "rail " << index;
    EXPECT_EQ(want.sourceVertices, got.sourceVertices) << "rail " << index;
    EXPECT_TRUE(want.sourceEdges == got.sourceEdges) << "rail " << index;
    ASSERT_EQ(want.samples.size(), got.samples.size()) << "rail " << index;
    for (std::size_t sample = 0; sample < want.samples.size(); ++sample) {
      const auto &wantSample = want.samples[sample];
      const auto &gotSample = got.samples[sample];
      EXPECT_EQ(wantSample.sourceFace, gotSample.sourceFace);
      EXPECT_EQ(wantSample.sourceEdge, gotSample.sourceEdge);
      EXPECT_EQ(wantSample.parameter, gotSample.parameter);
      EXPECT_EQ(wantSample.railParameter, gotSample.railParameter);
      EXPECT_TRUE(wantSample.barycentric == gotSample.barycentric);
      EXPECT_TRUE(wantSample.position == gotSample.position);
    }
  }
}

} // namespace

// The strict route builds the feature map and authoritative rails before field
// extraction and reuses them in the field stage. The public cross-field entry
// point builds them inside the field stage. Both must agree field by field.
TEST(StrictRouteSurfaceCellRails, PrebuiltFeatureMapAndRailsMatchFieldStageBuild) {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
  make_hinge_pair(vertices, faces);
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.parallelizeComponents = false;
  options.lengthRatio = 0.2;

  directional::TriMesh mesh;
  mesh.set_mesh(vertices, faces);
  directional::fields::CrossFieldOptions crossFieldOptions;
  crossFieldOptions.normalizeDirections = options.normalizeDirections;
  crossFieldOptions.computeMatching = true;
  const directional::fields::CrossFieldResult crossField =
      directional::fields::extract_cross_field(mesh, crossFieldOptions);

  const directional::pipeline::RemeshResult prebuilt =
      directional::pipeline::remesh_from_mesh(vertices, faces, options);
  const directional::pipeline::RemeshResult fieldStage =
      directional::pipeline::remesh_from_cross_field_result(vertices, faces,
                                                            crossField, options);

  ASSERT_TRUE(prebuilt.surfaceCellContext.hasFeatureMap);
  ASSERT_TRUE(fieldStage.surfaceCellContext.hasFeatureMap);
  ASSERT_TRUE(prebuilt.surfaceCellContext.productSnapshots.hasAuthoritativeRails);
  ASSERT_TRUE(fieldStage.surfaceCellContext.productSnapshots.hasAuthoritativeRails);
  const auto &rails =
      prebuilt.surfaceCellContext.productSnapshots.authoritativeRails;
  EXPECT_TRUE(std::any_of(rails.begin(), rails.end(), [](const auto &rail) {
    return rail.kind == directional::geometry::SurfaceCellRailKind::HardFeature;
  })) << "the hinge fixture must carry a hard feature rail";
  expect_same_feature_map(prebuilt.surfaceCellContext.featureMap,
                          fieldStage.surfaceCellContext.featureMap);
  expect_same_rails(
      rails, fieldStage.surfaceCellContext.productSnapshots.authoritativeRails);
}

// The component remap keeps each component's exact representatives truthful:
// the rows follow the component's faces, and the flag follows the source flag.
TEST(StrictRouteSurfaceCellRails, ComponentRemapCarriesExactRepresentativesOfItsFaces) {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
  make_hinge_pair(vertices, faces);
  directional::TriMesh sourceMesh;
  sourceMesh.set_mesh(vertices, faces);
  directional::fields::CrossFieldOptions crossFieldOptions;
  crossFieldOptions.computeMatching = true;
  directional::fields::CrossFieldResult source =
      directional::fields::extract_cross_field(sourceMesh, crossFieldOptions);
  source.exactFaceRepresentatives = {
      std::array<ENumber, 3>{ENumber(EInt(1)), ENumber(EInt(2)), ENumber(EInt(3))},
      std::array<ENumber, 3>{ENumber(EInt(4)), ENumber(EInt(5)), ENumber(EInt(6))}};
  source.exactFaceRepresentativesComputed = true;

  // The component keeps every vertex but lists its faces in reverse order, so
  // local face k is source face originalFaces[k].
  directional::geometry::FaceComponent component;
  component.originalFaces = {1, 0};
  component.originalVertices = {0, 1, 2, 3};
  Eigen::MatrixXi componentFaces(2, 3);
  componentFaces << faces.row(1), faces.row(0);
  directional::TriMesh componentMesh;
  componentMesh.set_mesh(vertices, componentFaces);

  const directional::fields::CrossFieldResult flagged =
      directional::pipeline::remap_surface_cell_cross_field_component(
          sourceMesh, component, componentMesh, source);
  EXPECT_TRUE(flagged.exactFaceRepresentativesComputed);
  ASSERT_EQ(flagged.exactFaceRepresentatives.size(), 2U);
  EXPECT_TRUE(flagged.exactFaceRepresentatives[0] ==
              source.exactFaceRepresentatives[1]);
  EXPECT_TRUE(flagged.exactFaceRepresentatives[1] ==
              source.exactFaceRepresentatives[0]);

  source.exactFaceRepresentativesComputed = false;
  const directional::fields::CrossFieldResult unflagged =
      directional::pipeline::remap_surface_cell_cross_field_component(
          sourceMesh, component, componentMesh, source);
  EXPECT_FALSE(unflagged.exactFaceRepresentativesComputed);
  EXPECT_TRUE(unflagged.exactFaceRepresentatives.empty());
}

// The strict route's field is the exact chain. Its product keeps the exact face
// representatives, which only the exact import sets.
TEST(StrictRouteExactField, StrictRunKeepsExactFaceRepresentatives) {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
  make_hinge_pair(vertices, faces);
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.parallelizeComponents = false;
  options.lengthRatio = 0.2;

  const auto result = directional::pipeline::remesh_from_mesh(vertices, faces, options);
  ASSERT_TRUE(result.surfaceCellContext.productSnapshots.hasCrossField);
  const auto &field = result.surfaceCellContext.productSnapshots.crossField;
  EXPECT_TRUE(field.exactFaceRepresentativesComputed);
  EXPECT_EQ(field.exactFaceRepresentatives.size(), static_cast<std::size_t>(faces.rows()));
}

// normalizeDirections=false has no exact counterpart, so the strict route refuses
// it. The legacy route still accepts it.
TEST(StrictRouteExactField, NonNormalizedDirectionsAreRefusedOnStrictRouteOnly) {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
  make_hinge_pair(vertices, faces);
  directional::pipeline::RemeshOptions strictOptions;
  strictOptions.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  strictOptions.surfaceCells.enabled = true;
  strictOptions.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  strictOptions.surfaceCells.allowSourceGridRecovery = false;
  strictOptions.parallelizeComponents = false;
  strictOptions.lengthRatio = 0.2;
  strictOptions.normalizeDirections = false;

  const auto strict = directional::pipeline::remesh_from_mesh(vertices, faces, strictOptions);
  ASSERT_TRUE(strict.is_rejected());
  ASSERT_NE(strict.rejection(), nullptr);
  EXPECT_EQ(strict.rejection()->surfaceCellFailure,
            directional::pipeline::SurfaceCellFailureCode::UnsupportedInput);

  directional::pipeline::RemeshOptions legacyOptions;
  legacyOptions.lengthRatio = 0.2;
  legacyOptions.normalizeDirections = false;
  const auto legacy = directional::pipeline::remesh_from_mesh(vertices, faces, legacyOptions);
  EXPECT_TRUE(legacy.is_produced());
}

namespace {

using ExactVector = std::array<ENumber, 3>;

ExactVector exact_vertex(const Eigen::MatrixXd &vertices, int row) {
  return ExactVector{ENumber(vertices(row, 0)), ENumber(vertices(row, 1)),
                     ENumber(vertices(row, 2))};
}

ExactVector exact_difference(const ExactVector &to, const ExactVector &from) {
  return ExactVector{to[0] - from[0], to[1] - from[1], to[2] - from[2]};
}

ExactVector exact_cross(const ExactVector &a, const ExactVector &b) {
  return ExactVector{a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2],
                     a[0] * b[1] - a[1] * b[0]};
}

ENumber exact_dot(const ExactVector &a, const ExactVector &b) {
  return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

bool exact_zero(const ExactVector &v) {
  return v[0] == ENumber(0) && v[1] == ENumber(0) && v[2] == ENumber(0);
}

} // namespace

// Two non-equivalent rail crosses on one face cannot both hold, so the exact
// sweep refuses the strict route and names the face in the diagnostics.
TEST(StrictRouteExactField, TwoNonEquivalentHardRailsOnOneFaceAreRefused) {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
  make_regular_tetrahedron(vertices, faces);
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.parallelizeComponents = false;
  options.lengthRatio = 0.2;

  const auto result = directional::pipeline::remesh_from_mesh(vertices, faces, options);
  ASSERT_TRUE(result.is_rejected());
  ASSERT_NE(result.rejection(), nullptr);
  EXPECT_EQ(result.rejection()->surfaceCellFailure,
            directional::pipeline::SurfaceCellFailureCode::ExactCrossFieldRefused);
  EXPECT_EQ(result.rejection()->stage, "cross-field-exact");
  EXPECT_EQ(result.diagnostics.terminalFailureCode,
            directional::pipeline::surface_cell_failure_code_name(
                directional::pipeline::SurfaceCellFailureCode::ExactCrossFieldRefused));
  const auto &locus = result.diagnostics.terminalFailureLocus;
  ASSERT_TRUE(locus.sourceFace.has_value());
  bool namesAFace = false;
  for (int row = 0; row < faces.rows(); ++row) {
    namesAFace = namesAFace ||
                 ((*locus.sourceFace)[0] == static_cast<std::size_t>(faces(row, 0)) &&
                  (*locus.sourceFace)[1] == static_cast<std::size_t>(faces(row, 1)) &&
                  (*locus.sourceFace)[2] == static_cast<std::size_t>(faces(row, 2)));
  }
  EXPECT_TRUE(namesAFace) << "the named face must be a face of the mesh";
}

// The hinge edge is a hard rail. Each face on it must carry a cross with that
// direction, so the representative is parallel or perpendicular to the edge.
// The check is exact: cross products and dot products are zero.
TEST(StrictRouteExactField, HardRailDirectionIsCarriedByEveryIncidentFace) {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
  make_hinge_pair(vertices, faces);
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.parallelizeComponents = false;
  options.lengthRatio = 0.2;

  const auto result = directional::pipeline::remesh_from_mesh(vertices, faces, options);
  ASSERT_TRUE(result.surfaceCellContext.productSnapshots.hasAuthoritativeRails);
  const auto &snapshots = result.surfaceCellContext.productSnapshots;
  const directional::geometry::SurfaceCellRail *hard = nullptr;
  for (const auto &rail : snapshots.authoritativeRails) {
    if (rail.kind == directional::geometry::SurfaceCellRailKind::HardFeature) {
      hard = &rail;
    }
  }
  ASSERT_NE(hard, nullptr) << "the hinge fixture must carry a hard feature rail";
  ASSERT_EQ(hard->sourceVertices.size(), 2U);
  const int first = hard->sourceVertices[0];
  const int second = hard->sourceVertices[1];
  const ExactVector direction =
      exact_difference(exact_vertex(vertices, second), exact_vertex(vertices, first));

  const auto &field = snapshots.crossField;
  ASSERT_TRUE(field.exactFaceRepresentativesComputed);
  std::size_t incident = 0;
  for (int row = 0; row < faces.rows(); ++row) {
    const bool holdsEdge =
        (faces(row, 0) == first || faces(row, 1) == first || faces(row, 2) == first) &&
        (faces(row, 0) == second || faces(row, 1) == second || faces(row, 2) == second);
    if (!holdsEdge) {
      continue;
    }
    ++incident;
    const ExactVector representative{
        field.exactFaceRepresentatives[static_cast<std::size_t>(row)][0],
        field.exactFaceRepresentatives[static_cast<std::size_t>(row)][1],
        field.exactFaceRepresentatives[static_cast<std::size_t>(row)][2]};
    const bool parallel = exact_zero(exact_cross(representative, direction));
    const bool perpendicular = exact_dot(representative, direction) == ENumber(0);
    EXPECT_TRUE(parallel || perpendicular) << "face row " << row;
  }
  EXPECT_EQ(incident, 2U);
}

// A boundary rail is not a hard constraint on the strict field. The flat
// parallelogram has boundary corners at 45 and 135 degrees: if its boundary rails
// were hard, they would conflict on a face, and the exact sweep would refuse.
TEST(StrictRouteExactField, BoundaryRailsDoNotConstrainTheStrictField) {
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0, 2.0, 0.0, 0.0, 3.0, 1.0, 0.0, 1.0, 1.0, 0.0;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2, 0, 2, 3;
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.parallelizeComponents = false;
  options.lengthRatio = 0.2;

  const auto result = directional::pipeline::remesh_from_mesh(vertices, faces, options);
  const auto &snapshots = result.surfaceCellContext.productSnapshots;
  ASSERT_TRUE(snapshots.hasAuthoritativeRails);
  ASSERT_TRUE(std::any_of(snapshots.authoritativeRails.begin(),
                          snapshots.authoritativeRails.end(), [](const auto &rail) {
                            return rail.kind ==
                                   directional::geometry::SurfaceCellRailKind::Boundary;
                          })) << "the triangle must carry boundary rails";
  EXPECT_FALSE(std::any_of(snapshots.authoritativeRails.begin(),
                           snapshots.authoritativeRails.end(), [](const auto &rail) {
                             return rail.kind ==
                                    directional::geometry::SurfaceCellRailKind::HardFeature;
                           }));
  EXPECT_TRUE(snapshots.hasCrossField) << "the exact chain must produce the field";
  EXPECT_TRUE(snapshots.crossField.exactFaceRepresentativesComputed);
}

namespace {

// Copy of make_grid_mesh(2) in tests/BoundedMeshPreconditionerTests.cpp: the unit
// square as a 2x2 grid of squares, each cut along its v00-v11 diagonal.
void make_two_by_two_grid(Eigen::MatrixXd &vertices, Eigen::MatrixXi &faces) {
  constexpr int n = 2;
  vertices.resize((n + 1) * (n + 1), 3);
  for (int y = 0; y <= n; ++y) {
    for (int x = 0; x <= n; ++x) {
      vertices.row(y * (n + 1) + x) << static_cast<double>(x) / n,
          static_cast<double>(y) / n, 0.0;
    }
  }
  faces.resize(2 * n * n, 3);
  int face = 0;
  for (int y = 0; y < n; ++y) {
    for (int x = 0; x < n; ++x) {
      const int v00 = y * (n + 1) + x;
      const int v10 = v00 + 1;
      const int v01 = (y + 1) * (n + 1) + x;
      const int v11 = v01 + 1;
      faces.row(face++) << v00, v10, v11;
      faces.row(face++) << v00, v11, v01;
    }
  }
}

} // namespace

// The 2x2 grid is flat, and its only interior vertex (the centre) carries no
// singularity. Combing along a spanning tree of the faces makes every tree-edge
// matching 0. With no holonomy around any cycle of faces (no singular interior
// vertex, so every enclosed index is 0), each remaining interior matching is 0 too.
// So the combed strict field has matching 0 on all 8 interior edges. Without the
// comb, the exact labels leave nonzero matchings on interior edges, so the test
// fails.
TEST(StrictRouteExactField, CombedFlatGridHasZeroMatchingOnEveryInteriorEdge) {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
  make_two_by_two_grid(vertices, faces);
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.parallelizeComponents = false;
  options.lengthRatio = 0.2;

  const auto result = directional::pipeline::remesh_from_mesh(vertices, faces, options);
  ASSERT_TRUE(result.surfaceCellContext.productSnapshots.hasCrossField);
  const auto &field = result.surfaceCellContext.productSnapshots.crossField;
  ASSERT_TRUE(field.matchingComputed);
  ASSERT_TRUE(field.singularitiesComputed);
  // Premise: the centre vertex (y=1, x=1 in the 3x3 vertex grid, id 4) carries no
  // nonzero index. It is either absent from singularCycles or listed with index 0.
  constexpr int centre = 1 * (2 + 1) + 1;
  for (Eigen::Index i = 0; i < field.singularCycles.size(); ++i) {
    if (field.singularCycles(i) == centre) {
      EXPECT_EQ(field.singularIndices(i), 0) << "premise: centre vertex is not singular";
    }
  }
  ASSERT_EQ(field.edgeTransitions.size(), 16U);

  std::size_t interior = 0;
  for (const auto &transition : field.edgeTransitions) {
    if (transition.secondFace < 0) {
      continue;
    }
    ++interior;
    EXPECT_EQ(transition.matching, 0) << "interior source edge " << transition.sourceEdge;
  }
  EXPECT_EQ(interior, 8U);
}
