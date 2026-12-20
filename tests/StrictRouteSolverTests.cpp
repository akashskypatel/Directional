#include <directional/diagnostics/RemeshDiagnostics.h>
#include <directional/pipeline/RemeshPipeline.h>

#include "support/SourceText.h"

#include <gtest/gtest.h>

#include <Eigen/Core>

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

// Positive control for the floating-solve trap. A mesh-only SurfaceCells run
// records the cross-field power factorization today. The strict-path target is
// zero (cards E02-T11 and E02-T12); E02-T11 S4 flips this assertion to zero.
TEST(StrictRouteSolverTrap, MeshOnlyRunRecordsPowerFieldFactorizationToday) {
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
