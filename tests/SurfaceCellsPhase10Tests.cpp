#include <directional/fields/PointSampledCrossField.h>
#include <directional/io/ReadOBJ.h>
#include <directional/meshing/NFunctionMesher.h>
#include <directional/meshing/PatchQuadrangulator.h>
#include <directional/geometry/SurfaceCellTracing.h>
#include <directional/numerics/ExactGeometry.h>
#include <directional/pipeline/RemeshPipeline.h>
#include <directional/authority/PrescribedFieldImport.h>
#include <directional/diagnostics/RemeshDiagnostics.h>

#include <Eigen/Eigenvalues>
#include <gmpxx.h>

#include "TestFixturePaths.h"
#include <directional/validation/MeshValidator.h>
#include <directional/validation/ValidationVisualizer.h>

#include <algorithm>
#include <numbers>
#include <array>
#include <bit>
#include <cmath>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <memory>
#include <numeric>
#include <random>
#include <stdexcept>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <optional>
#include <sstream>
#include <set>
#include <string>
#include <tuple>
#include <type_traits>

#include <variant>
#include <utility>
#include <vector>
#include <gtest/gtest.h>

namespace {

std::string describe_phase_front_product_error(
    const directional::geometry::SurfacePhaseFrontProductError &error) {
  std::ostringstream out;
  out << "code=" << static_cast<int>(error.code)
      << ";sourceAuthoritySite="
      << (error.sourceAuthoritySite.empty() ? "none" : error.sourceAuthoritySite)
      << ";edge=" << error.edge << ";event=" << error.event
      << ";cell=";
  if (error.cell) out << error.cell->index();
  else out << "none";
  out << ";region=";
  if (error.region) out << error.region->index();
  else out << "none";
  out << ";periodicRelation=";
  if (!error.periodicRelation) {
    out << "none";
  } else {
    const auto &relation = *error.periodicRelation;
    out << "(region=" << relation.region().index();
    const auto write_carrier = [&](const char *name, const auto &carrier) {
      out << ";" << name << "=[";
      for (std::size_t i = 0; i < carrier.size(); ++i) {
        if (i != 0U) out << ",";
        const auto &step = carrier[i];
        out << "(" << static_cast<int>(step.kind) << ":"
            << step.topology.first().index() << "-"
            << step.topology.second().index() << ":";
        if (step.interior) out << step.interior->index();
        else out << "none";
        out << ")";
      }
      out << "]";
    };
    write_carrier("generator", relation.generator_carrier());
    write_carrier("cut", relation.cut_carrier());
    out << ")";
  }
  return out.str();
}

std::string describe_field_atlas_build_error(
    const directional::authority::FieldAtlasBuildError &error) {
  std::ostringstream out;
  out << "code="
      << directional::authority::field_atlas_build_error_code_name(error.code);
  if (error.sourceEdge) {
    out << ";sourceEdge=(" << error.sourceEdge->first().index() << ","
        << error.sourceEdge->second().index() << ")";
  }
  if (error.sourceFace) out << ";sourceFace=" << error.sourceFace->index();
  if (error.sourceVertex) out << ";sourceVertex=" << error.sourceVertex->index();
  if (error.topologyRegion) out << ";topologyRegion=" << error.topologyRegion->index();
  if (!error.site.empty()) out << ";site=" << error.site;
  if (error.cycleOrderingDiagnostics) {
    out << ";cycleRowIndex=" << error.cycleOrderingDiagnostics->cycleRowIndex;
    out << ";cycleKind=" << directional::authority::field_cycle_kind_name(
                               error.cycleOrderingDiagnostics->cycleKind);
  }
  if (error.incompleteCycleBasisReason) {
    out << ";incompleteCycleBasisReason="
        << directional::authority::incomplete_cycle_basis_reason_name(
               *error.incompleteCycleBasisReason);
  }
  return out.str();
}

using directional::validation::MeshValidationFailureCode;

directional::authority::SourceComponentId test_source_component_id(
    const int value) {
  const auto id = directional::authority::SourceComponentId::from_index(
      value, static_cast<std::size_t>(std::max(value + 1, 1)));
  if (!id) throw std::runtime_error("Invalid test source-component ID.");
  return id.value();
}

directional::authority::IsolationSheetId test_isolation_sheet_id(
    const int value) {
  const auto id = directional::authority::IsolationSheetId::from_index(
      value, static_cast<std::size_t>(std::max(value + 1, 1)));
  if (!id) throw std::runtime_error("Invalid test isolation-sheet ID.");
  return id.value();
}

directional::authority::FieldChartId test_field_chart_id(const int value) {
  const auto id = directional::authority::FieldChartId::from_index(
      value, static_cast<std::size_t>(std::max(value + 1, 1)));
  if (!id) throw std::runtime_error("Invalid test field-chart ID.");
  return id.value();
}

directional::authority::SourceEdgeTopologyKey test_source_edge_topology(
    const int firstVertex, const int secondVertex) {
  const std::size_t extent = static_cast<std::size_t>(
      std::max({firstVertex + 1, secondVertex + 1, 1}));
  const auto first = directional::authority::SourceVertexId::from_index(
      firstVertex, extent);
  const auto second = directional::authority::SourceVertexId::from_index(
      secondVertex, extent);
  if (!first || !second) throw std::runtime_error("Invalid test source edge.");
  const auto topology = directional::authority::SourceEdgeTopologyKey::make(
      first.value(), second.value());
  if (!topology) throw std::runtime_error("Degenerate test source edge.");
  return topology.value();
}

std::vector<directional::authority::SourceEdgeTopologyKey> route_topology(
    const directional::authority::CanonicalRoute &route) {
  std::vector<directional::authority::SourceEdgeTopologyKey> result;
  result.reserve(route.steps().size());
  for (const auto &step : route.steps()) {
    result.push_back(step.topology());
  }
  return result;
}

std::vector<int> route_transition_ids(
    const directional::authority::CanonicalRoute &route) {
  std::vector<int> result;
  result.reserve(route.steps().size());
  for (const auto &step : route.steps()) {
    result.push_back(step.interior().has_value()
                         ? static_cast<int>(step.interior()->index())
                         : -1);
  }
  return result;
}

bool route_is_all_boundary(const directional::authority::CanonicalRoute &route) {
  return !route.empty() &&
         std::all_of(route.steps().begin(), route.steps().end(), [](const auto &step) {
           return step.kind() ==
                  directional::authority::TransitionStepKind::Boundary;
         });
}

bool route_is_all_interior(const directional::authority::CanonicalRoute &route) {
  return !route.empty() &&
         std::all_of(route.steps().begin(), route.steps().end(), [](const auto &step) {
           return step.kind() ==
                      directional::authority::TransitionStepKind::Interior &&
                  step.interior().has_value();
         });
}



const directional::geometry::SurfacePhaseFrontFailure &phase_front_rejection(
    const directional::geometry::SurfacePhaseFrontResult &phaseFront) {
  const auto *failure = phaseFront.rejection();
  if (failure == nullptr) {
    throw std::runtime_error("Expected rejected phase-front outcome.");
  }
  return *failure;
}

const directional::geometry::SurfaceTopologyRegion &phase_front_region(
    const directional::geometry::SurfacePhaseFrontResult &phaseFront,
    const directional::authority::TopologyRegionId id) {
  const auto found = std::find_if(
      phaseFront.product().sourceTopologyRegions().regions().begin(),
      phaseFront.product().sourceTopologyRegions().regions().end(),
      [&](const auto &region) { return region.id() == id; });
  if (found == phaseFront.product().sourceTopologyRegions().regions().end()) {
    throw std::runtime_error("Missing typed topology-region authority.");
  }
  return *found;
}

template <typename Owner>
const directional::geometry::SurfaceTopologyRegion &phase_front_region(
    const directional::geometry::SurfacePhaseFrontResult &phaseFront,
    const Owner &owner) {
  if constexpr (requires { owner.sourceTopologyRegion(); }) {
    return phase_front_region(phaseFront, owner.sourceTopologyRegion());
  } else {
    return phase_front_region(phaseFront, owner.sourceTopologyRegion);
  }
}

directional::authority::SourceComponentId phase_front_component(
    const directional::geometry::SurfacePhaseFrontResult &phaseFront,
    const auto &owner) {
  return phase_front_region(phaseFront, owner).component();
}

std::vector<directional::authority::IsolationSheetId> topology_region_sheets(
    const directional::geometry::SurfaceTopologyRegion &region) {
  std::vector<directional::authority::IsolationSheetId> sheets;
  sheets.reserve(region.faces().size());
  for (const auto &face : region.faces()) {
    sheets.push_back(face.sheet);
  }
  std::sort(sheets.begin(), sheets.end());
  sheets.erase(std::unique(sheets.begin(), sheets.end()), sheets.end());
  return sheets;
}

std::optional<directional::authority::IsolationSheetId> phase_front_single_sheet(
    const directional::geometry::SurfacePhaseFrontResult &phaseFront,
    const auto &owner) {
  const auto sheets = topology_region_sheets(phase_front_region(phaseFront, owner));
  if (sheets.size() != 1U) return std::nullopt;
  return sheets.front();
}

std::vector<directional::authority::IsolationSheetId> phase_front_sheets(
    const directional::geometry::SurfacePhaseFrontResult &phaseFront,
    const auto &owner) {
  return topology_region_sheets(phase_front_region(phaseFront, owner));
}


directional::TriMesh make_two_sheet_mesh() {
  Eigen::MatrixXd vertices(8, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 0.0,
      0.0, 0.0, 0.001, 1.0, 0.0, 0.001, 1.0, 1.0, 0.001, 0.0, 1.0, 0.001;
  Eigen::MatrixXi faces(4, 3);
  faces << 0, 1, 2, 0, 2, 3, 4, 6, 5, 4, 7, 6;
  directional::TriMesh mesh;
  mesh.set_mesh(vertices, faces);
  return mesh;
}

directional::TriMesh make_square_mesh() {
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0,
      0.0;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2, 0, 2, 3;
  directional::TriMesh mesh;
  mesh.set_mesh(vertices, faces);
  return mesh;
}

directional::TriMesh make_disconnected_square_pair_mesh(
    const bool reverseFaceRows = false) {
  Eigen::MatrixXd vertices(8, 3);
  vertices << 0.0, 0.0, 0.0,
              1.0, 0.0, 0.0,
              1.0, 1.0, 0.0,
              0.0, 1.0, 0.0,
              0.0, 0.0, 2.0,
              1.0, 0.0, 2.0,
              1.0, 1.0, 2.0,
              0.0, 1.0, 2.0;
  Eigen::MatrixXi faces(4, 3);
  faces << 0, 1, 2,
           0, 2, 3,
           4, 5, 6,
           4, 6, 7;
  if (reverseFaceRows) faces = faces.colwise().reverse().eval();
  directional::TriMesh mesh;
  mesh.set_mesh(vertices, faces);
  return mesh;
}

directional::TriMesh make_disconnected_rectangular_feature_pair_mesh() {
  // Each disconnected component is a 2x2 planar grid. The internal x=1
  // mid-line is represented by two source edges, so declaring it hard splits
  // the component into two rectangular source-topology regions. This keeps the
  // feature internal while placing both regions inside the uniform phase-front
  // producer's planar-and-rectangular domain.
  constexpr int columns = 3;
  constexpr int rows = 3;
  constexpr int verticesPerComponent = columns * rows;
  constexpr int facesPerComponent = 8;
  Eigen::MatrixXd vertices(2 * verticesPerComponent, 3);
  for (int component = 0; component < 2; ++component) {
    const double z = component == 0 ? 0.0 : 2.0;
    const int offset = component * verticesPerComponent;
    for (int y = 0; y < rows; ++y) {
      for (int x = 0; x < columns; ++x) {
        vertices.row(offset + y * columns + x) <<
            static_cast<double>(x), static_cast<double>(y), z;
      }
    }
  }

  Eigen::MatrixXi faces(2 * facesPerComponent, 3);
  int face = 0;
  for (int component = 0; component < 2; ++component) {
    const int offset = component * verticesPerComponent;
    for (int y = 0; y < rows - 1; ++y) {
      for (int x = 0; x < columns - 1; ++x) {
        const int lowerLeft = offset + y * columns + x;
        const int lowerRight = lowerLeft + 1;
        const int upperLeft = lowerLeft + columns;
        const int upperRight = upperLeft + 1;
        faces.row(face++) << lowerLeft, lowerRight, upperRight;
        faces.row(face++) << lowerLeft, upperRight, upperLeft;
      }
    }
  }

  directional::TriMesh mesh;
  mesh.set_mesh(vertices, faces);
  return mesh;
}

void add_rectangular_midline_hard_feature(
    directional::pipeline::RemeshOptions &options,
    const int componentIndex) {
  constexpr int verticesPerComponent = 9;
  const int offset = componentIndex * verticesPerComponent;
  options.surfaceCells.featureMap.userHardEdges.insert({offset + 1, offset + 4});
  options.surfaceCells.featureMap.userHardEdges.insert({offset + 4, offset + 7});
}

directional::fields::PointSampledCrossFieldOptions two_sheet_projection_options() {
  directional::fields::PointSampledCrossFieldOptions options;
  options.uncoveredFacePolicy =
      directional::fields::UncoveredFacePolicy::PropagateWithinComponent;
  options.faceComponents = {0, 0, 1, 1};
  options.faceSheets = {0, 0, 1, 1};
  return options;
}

bool has_code(const directional::validation::MeshValidationResult &result,
              const MeshValidationFailureCode code) {
  for (const auto &issue : result.issues) {
    if (issue.code == code) {
      return true;
    }
  }
  return false;
}

std::uint64_t hash_matrix(const Eigen::MatrixXd &matrix) {
  std::uint64_t hash = 1469598103934665603ULL;
  for (int row = 0; row < matrix.rows(); ++row) {
    for (int col = 0; col < matrix.cols(); ++col) {
      const long long quantized =
          static_cast<long long>(std::llround(matrix(row, col) * 1.0e12));
      hash ^= static_cast<std::uint64_t>(quantized);
      hash *= 1099511628211ULL;
    }
  }
  return hash;
}

std::uint64_t hash_matrix(const Eigen::MatrixXi &matrix) {
  std::uint64_t hash = 1469598103934665603ULL;
  for (int row = 0; row < matrix.rows(); ++row) {
    for (int col = 0; col < matrix.cols(); ++col) {
      hash ^= static_cast<std::uint64_t>(matrix(row, col));
      hash *= 1099511628211ULL;
    }
  }
  return hash;
}

directional::pipeline::RemeshResult run_phase10_tiny_remesh() {
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2, 0, 2, 3;
  directional::pipeline::RemeshOptions options;
  options.lengthRatio = 0.2;
  options.integralSeamless = false;
  options.roundSeams = false;
  return directional::pipeline::remesh_from_mesh(vertices, faces, options);
}


struct FieldTransitionFixture {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
  Eigen::MatrixXd faceAxisX;
  Eigen::MatrixXd faceAxisY;
  std::map<directional::authority::SourceEdgeTopologyKey, std::array<int, 2>> edgeFaces;
  std::map<directional::authority::SourceEdgeTopologyKey, int> edgeMatchingIndices;
  directional::geometry::surface_cell_tracing_detail::EdgeTransitionLookup
      transitionLookup;
  std::optional<directional::authority::SourceEdgeTopologyKey> edgeKey;
  std::vector<directional::fields::CrossFieldEdgeTransition> transitions;
};

FieldTransitionFixture make_field_transition_fixture(const int matching = 1) {
  namespace detail = directional::geometry::surface_cell_tracing_detail;
  FieldTransitionFixture fixture;
  fixture.vertices.resize(4, 3);
  fixture.vertices << 0.0, 0.0, 0.0,
                      1.0, 0.0, 0.0,
                      1.0, 1.0, 0.0,
                      0.0, 1.0, 0.0;
  fixture.faces.resize(2, 3);
  fixture.faces << 0, 1, 2,
                   0, 2, 3;
  fixture.faceAxisX.resize(2, 3);
  fixture.faceAxisX << 1.0, 0.0, 0.0,
                       1.0, 0.0, 0.0;
  fixture.faceAxisY.resize(2, 3);
  fixture.faceAxisY << 0.0, 1.0, 0.0,
                       0.0, 1.0, 0.0;
  fixture.edgeFaces = detail::edge_faces(fixture.faces);
  fixture.edgeMatchingIndices = detail::edge_matching_indices(fixture.edgeFaces);
  fixture.edgeKey = test_source_edge_topology(0, 2);

  directional::fields::CrossFieldEdgeTransition transition;
  transition.sourceEdge = fixture.edgeMatchingIndices.at(fixture.edgeKey.value());
  transition.sourceVertex0 = 0;
  transition.sourceVertex1 = 2;
  transition.firstFace = 0;
  transition.secondFace = 1;
  transition.matching = matching;
  transition.effort = 0.25;
  fixture.transitions.push_back(transition);
  fixture.transitionLookup = detail::edge_transition_lookup(
      fixture.transitions, static_cast<std::size_t>(fixture.vertices.rows()));
  return fixture;
}

directional::geometry::surface_cell_tracing_detail::BranchTransitionResult
resolve_field_transition(
    const FieldTransitionFixture &fixture, const int sourceFace,
    const int targetFace, const int sourceFamily, const int sourceSign,
    const Eigen::RowVector3d &sourceDirection,
    const Eigen::VectorXi *edgeMatching = nullptr,
    const Eigen::VectorXd *edgeEffort = nullptr,
    const bool useAuthoritativeTransitions = true) {
  namespace detail = directional::geometry::surface_cell_tracing_detail;
  return detail::resolve_branch_transition(
      fixture.vertices, fixture.faces, fixture.faceAxisX, fixture.faceAxisY,
      fixture.edgeFaces, fixture.edgeMatchingIndices, fixture.transitionLookup,
      fixture.edgeKey.value(), sourceFace, targetFace, sourceFamily, sourceSign,
      sourceDirection, edgeMatching, edgeEffort,
      useAuthoritativeTransitions ? &fixture.transitions : nullptr);
}

TEST(SurfaceCellTracingPhase14,
     SourceClassifierExplicitIsolationBarrierSplitsOtherwiseConnectedSheet) {
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0,
              1.0, 0.0, 0.0,
              0.0, 1.0, 0.0,
              1.0, 1.0, 0.0;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 3,
           0, 3, 2;

  const auto baseline = directional::geometry::surface_cell_tracing_detail::
      classify_source_surface_labels(vertices, faces);
  ASSERT_EQ(2U, baseline.localSheetByFace.size());
  EXPECT_EQ(baseline.localSheetByFace[0], baseline.localSheetByFace[1]);

  const std::set<directional::authority::SourceEdgeTopologyKey> isolationBarriers{
      test_source_edge_topology(0, 3)};
  const auto split = directional::geometry::surface_cell_tracing_detail::
      classify_source_surface_labels(vertices, faces, isolationBarriers);
  ASSERT_EQ(2U, split.localSheetByFace.size());
  EXPECT_NE(split.localSheetByFace[0], split.localSheetByFace[1]);
}

TEST(SurfaceCellFieldTransitionAuthorityMigration,
     ForwardQuarterTurnUsesTypedModuloTransport) {
  const FieldTransitionFixture fixture = make_field_transition_fixture(1);

  const auto result = resolve_field_transition(
      fixture, 0, 1, 0, 1, Eigen::RowVector3d(1.0, 0.0, 0.0));

  ASSERT_TRUE(result.valid);
  EXPECT_EQ(1, result.matching);
  EXPECT_EQ(1, result.family);
  EXPECT_EQ(1, result.sign);
  EXPECT_TRUE(result.direction.isApprox(Eigen::RowVector3d(0.0, 1.0, 0.0),
                                        1.0e-12));
}

TEST(SurfaceCellFieldTransitionAuthorityMigration,
     ReverseTraversalUsesExactQuarterTurnInverse) {
  const FieldTransitionFixture fixture = make_field_transition_fixture(1);

  const auto result = resolve_field_transition(
      fixture, 1, 0, 1, 1, Eigen::RowVector3d(0.0, 1.0, 0.0));

  ASSERT_TRUE(result.valid);
  EXPECT_EQ(-1, result.matching);
  EXPECT_EQ(0, result.family);
  EXPECT_EQ(1, result.sign);
  EXPECT_TRUE(result.direction.isApprox(Eigen::RowVector3d(1.0, 0.0, 0.0),
                                        1.0e-12));
}

TEST(SurfaceCellFieldTransitionAuthorityMigration,
     EquivalentQuarterTurnsNormalizeSemantically) {
  const FieldTransitionFixture plusOne = make_field_transition_fixture(1);
  const FieldTransitionFixture plusFive = make_field_transition_fixture(5);

  const auto one = resolve_field_transition(
      plusOne, 0, 1, 0, 1, Eigen::RowVector3d(1.0, 0.0, 0.0));
  const auto five = resolve_field_transition(
      plusFive, 0, 1, 0, 1, Eigen::RowVector3d(1.0, 0.0, 0.0));

  ASSERT_TRUE(one.valid);
  ASSERT_TRUE(five.valid);
  EXPECT_EQ(1, one.matching);
  EXPECT_EQ(5, five.matching);
  EXPECT_EQ(one.family, five.family);
  EXPECT_EQ(one.sign, five.sign);
  EXPECT_TRUE(one.direction.isApprox(five.direction, 1.0e-12));
}

TEST(SurfaceCellFieldTransitionAuthorityMigration,
     ReversedSourceEdgeEndpointsPreserveSemanticIdentity) {
  FieldTransitionFixture fixture = make_field_transition_fixture(1);
  fixture.transitions.front().sourceVertex0 = 2;
  fixture.transitions.front().sourceVertex1 = 0;
  fixture.transitionLookup =
      directional::geometry::surface_cell_tracing_detail::edge_transition_lookup(
          fixture.transitions, static_cast<std::size_t>(fixture.vertices.rows()));

  const auto result = resolve_field_transition(
      fixture, 0, 1, 0, 1, Eigen::RowVector3d(1.0, 0.0, 0.0));

  ASSERT_TRUE(result.valid);
  EXPECT_EQ(1, result.matching);
  EXPECT_EQ(1, result.family);
  EXPECT_EQ(1, result.sign);
}

TEST(SurfaceCellFieldTransitionAuthorityMigration,
     MalformedAuthoritativeFaceOrEdgeFailsClosed) {
  FieldTransitionFixture fixture = make_field_transition_fixture(1);
  const int matchingIndex = fixture.edgeMatchingIndices.at(fixture.edgeKey.value());
  Eigen::VectorXi fallbackMatching =
      Eigen::VectorXi::Zero(static_cast<int>(fixture.edgeMatchingIndices.size()));
  Eigen::VectorXd fallbackEffort =
      Eigen::VectorXd::Constant(static_cast<int>(fixture.edgeMatchingIndices.size()),
                                0.75);
  fallbackMatching[matchingIndex] = 3;

  auto malformedFace = fixture.transitions.front();
  malformedFace.firstFace = static_cast<int>(fixture.faces.rows());
  fixture.transitions = {malformedFace};
  fixture.transitionLookup.byEdge.clear();
  fixture.transitionLookup.byEdge.emplace(fixture.edgeKey.value(), malformedFace);
  const auto faceResult = resolve_field_transition(
      fixture, 0, 1, 0, 1, Eigen::RowVector3d(1.0, 0.0, 0.0),
      &fallbackMatching, &fallbackEffort, true);
  EXPECT_FALSE(faceResult.valid);

  auto malformedEdge = malformedFace;
  malformedEdge.firstFace = 0;
  malformedEdge.sourceVertex1 = static_cast<int>(fixture.vertices.rows());
  fixture.transitions = {malformedEdge};
  fixture.transitionLookup.byEdge.clear();
  fixture.transitionLookup.byEdge.emplace(fixture.edgeKey.value(), malformedEdge);
  const auto edgeResult = resolve_field_transition(
      fixture, 0, 1, 0, 1, Eigen::RowVector3d(1.0, 0.0, 0.0),
      &fallbackMatching, &fallbackEffort, true);
  EXPECT_FALSE(edgeResult.valid);
}

TEST(SurfaceCellFieldTransitionAuthorityMigration,
     LegacyMatchingFallbackRemainsUnchangedWhenTransitionMetadataAbsent) {
  const FieldTransitionFixture fixture = make_field_transition_fixture(1);
  const int matchingIndex = fixture.edgeMatchingIndices.at(fixture.edgeKey.value());
  Eigen::VectorXi fallbackMatching =
      Eigen::VectorXi::Zero(static_cast<int>(fixture.edgeMatchingIndices.size()));
  Eigen::VectorXd fallbackEffort =
      Eigen::VectorXd::Constant(static_cast<int>(fixture.edgeMatchingIndices.size()),
                                0.75);
  fallbackMatching[matchingIndex] = 3;

  const auto result = resolve_field_transition(
      fixture, 0, 1, 0, 1, Eigen::RowVector3d(1.0, 0.0, 0.0),
      &fallbackMatching, &fallbackEffort, false);

  ASSERT_TRUE(result.valid);
  EXPECT_EQ(3, result.matching);
  EXPECT_DOUBLE_EQ(0.75, result.effort);
  EXPECT_EQ(1, result.family);
  EXPECT_EQ(-1, result.sign);
  EXPECT_TRUE(result.direction.isApprox(Eigen::RowVector3d(0.0, -1.0, 0.0),
                                        1.0e-12));
}

TEST(SurfaceCellsPhase10, MeshValidatorDetectsMissingVertex) {
  Eigen::MatrixXd vertices(3, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi faces(1, 3);
  faces << 0, 1, 8;

  const auto result =
      directional::validation::MeshValidator::validate_surface_mesh(vertices,
                                                                    faces);

  EXPECT_FALSE(result.accepted);
  EXPECT_TRUE(has_code(result, MeshValidationFailureCode::MissingVertex));
}

TEST(SurfaceCellsPhase10, MeshValidatorAcceptsPaddedTriangleSentinel) {
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0,
      0.0;
  Eigen::MatrixXi faces(2, 4);
  faces << 0, 1, 2, -1, 0, 2, 3, -1;

  const auto result =
      directional::validation::MeshValidator::validate_surface_mesh(vertices,
                                                                    faces);

  EXPECT_TRUE(result.accepted);
}

TEST(SurfaceCellsPhase10, MeshValidatorDetectsInteriorEdgeIncidenceDefects) {
  Eigen::MatrixXd vertices(5, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 0.0,
      2.0, 0.0, 0.0;
  Eigen::MatrixXi oneSided(1, 3);
  oneSided << 0, 1, 2;
  directional::validation::MeshValidatorOptions options;
  options.authoritativeBoundaryEdges.insert({0, 1});
  options.authoritativeBoundaryEdges.insert({1, 2});

  auto result =
      directional::validation::MeshValidator::validate_surface_mesh(vertices,
                                                                    oneSided,
                                                                    options);
  EXPECT_FALSE(result.accepted);
  EXPECT_TRUE(has_code(result, MeshValidationFailureCode::OneSidedInteriorEdge));

  Eigen::MatrixXi threeSided(3, 3);
  threeSided << 0, 1, 2, 1, 0, 3, 0, 1, 4;
  result = directional::validation::MeshValidator::validate_surface_mesh(
      vertices, threeSided);
  EXPECT_FALSE(result.accepted);
  EXPECT_TRUE(has_code(result, MeshValidationFailureCode::ThreeSidedInteriorEdge));
}

TEST(SurfaceCellsPhase10, MeshValidatorDetectsDuplicateAndInvalidFaces) {
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi duplicate(2, 3);
  duplicate << 0, 1, 2, 2, 0, 1;

  auto result =
      directional::validation::MeshValidator::validate_surface_mesh(vertices,
                                                                    duplicate);
  EXPECT_FALSE(result.accepted);
  EXPECT_TRUE(has_code(result, MeshValidationFailureCode::DuplicateFace));

  Eigen::MatrixXi zeroArea(1, 4);
  zeroArea << 0, 1, 1, 3;
  result = directional::validation::MeshValidator::validate_surface_mesh(
      vertices, zeroArea);
  EXPECT_FALSE(result.accepted);
  EXPECT_TRUE(has_code(result, MeshValidationFailureCode::ZeroAreaFace));

  Eigen::MatrixXi bowTie(1, 4);
  bowTie << 0, 1, 3, 2;
  result =
      directional::validation::MeshValidator::validate_surface_mesh(vertices,
                                                                    bowTie);
  EXPECT_FALSE(result.accepted);
  EXPECT_TRUE(has_code(result, MeshValidationFailureCode::SelfIntersectingFace));
}

TEST(SurfaceCellsPhase10,
     MeshValidatorDetectsWrongBoundaryChangedLoopAndFlippedFace) {
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2, 0, 2, 3;

  directional::validation::MeshValidatorOptions options;
  options.authoritativeBoundaryEdges.insert({0, 2});
  auto result =
      directional::validation::MeshValidator::validate_surface_mesh(vertices,
                                                                    faces,
                                                                    options);
  EXPECT_FALSE(result.accepted);
  EXPECT_TRUE(has_code(result, MeshValidationFailureCode::WrongBoundaryEdge));

  options = {};
  options.authoritativeBoundaryLoop = {0, 1, 2, 7};
  result = directional::validation::MeshValidator::validate_surface_mesh(
      vertices, faces, options);
  EXPECT_FALSE(result.accepted);
  EXPECT_TRUE(has_code(result, MeshValidationFailureCode::ChangedBoundaryLoop));

  Eigen::MatrixXi flipped(2, 3);
  flipped << 0, 1, 2, 2, 0, 3;
  options = {};
  options.requireConsistentOrientation = true;
  result = directional::validation::MeshValidator::validate_surface_mesh(
      vertices, flipped, options);
  EXPECT_FALSE(result.accepted);
  EXPECT_TRUE(has_code(result, MeshValidationFailureCode::FlippedFace));
}

TEST(SurfaceCellsPhase10, MeshValidatorDetectsBowTieVertexAndComponentMismatch) {
  Eigen::MatrixXd vertices(6, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0, -1.0, 0.0, 0.0,
      0.0, -1.0, 0.0, 2.0, 2.0, 0.0;
  Eigen::MatrixXi bowTie(2, 3);
  bowTie << 0, 1, 2, 0, 3, 4;

  auto result =
      directional::validation::MeshValidator::validate_surface_mesh(vertices,
                                                                    bowTie);
  EXPECT_FALSE(result.accepted);
  EXPECT_TRUE(has_code(result, MeshValidationFailureCode::BowTieVertex));

  Eigen::MatrixXi disconnected(2, 3);
  disconnected << 0, 1, 2, 3, 4, 5;
  directional::validation::MeshValidatorOptions options;
  options.expectedConnectedComponents = 1;
  result = directional::validation::MeshValidator::validate_surface_mesh(
      vertices, disconnected, options);
  EXPECT_FALSE(result.accepted);
  EXPECT_TRUE(has_code(result, MeshValidationFailureCode::ComponentMerge));
}

TEST(SurfaceCellsPhase10, MeshValidatorDetectsFaceToFaceIntersection) {
  Eigen::MatrixXd vertices(6, 3);
  vertices << -1.0, -1.0, 0.0, 1.0, -1.0, 0.0, 0.0, 1.0, 0.0, 0.0,
      -0.25, -1.0, 0.0, -0.25, 1.0, 0.0, 0.75, 0.0;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2, 3, 4, 5;

  const auto result =
      directional::validation::MeshValidator::validate_surface_mesh(vertices,
                                                                    faces);

  EXPECT_FALSE(result.accepted);
  EXPECT_TRUE(has_code(result, MeshValidationFailureCode::SelfIntersectingFace));
}

TEST(SurfaceCellsPhase10, MeshValidatorDetectsGeometricTJunction) {
  Eigen::MatrixXd vertices(5, 3);
  vertices << 0.0, 0.0, 0.0, 2.0, 0.0, 0.0, 2.0, 1.0, 0.0, 0.0, 1.0, 0.0,
      1.0, 0.0, 0.0;
  Eigen::MatrixXi faces(1, 4);
  faces << 0, 1, 2, 3;

  const auto result =
      directional::validation::MeshValidator::validate_surface_mesh(vertices,
                                                                    faces);

  EXPECT_FALSE(result.accepted);
  EXPECT_TRUE(
      has_code(result, MeshValidationFailureCode::GeometricVertexOnUnsplitEdge));
}

TEST(SurfaceCellsPhase10, MeshValidatorNearMissOnEdgeIsNotATJunction) {
  // Same square as MeshValidatorDetectsGeometricTJunction, with vertex 4
  // moved 1e-12 off the edge (0,0)-(2,0). The cross product of the edge with
  // the offset vertex is nonzero in exact arithmetic, so the vertex is not on
  // the edge and no T-junction is reported.
  Eigen::MatrixXd vertices(5, 3);
  vertices << 0.0, 0.0, 0.0, 2.0, 0.0, 0.0, 2.0, 1.0, 0.0, 0.0, 1.0, 0.0,
      1.0, 1.0e-12, 0.0;
  Eigen::MatrixXi faces(1, 4);
  faces << 0, 1, 2, 3;

  const auto result =
      directional::validation::MeshValidator::validate_surface_mesh(vertices,
                                                                    faces);

  EXPECT_FALSE(
      has_code(result, MeshValidationFailureCode::GeometricVertexOnUnsplitEdge));
}

TEST(SurfaceCellsPhase10, MeshValidatorTinyFaceHasNonzeroExactArea) {
  // The square scaled to extent 1e-300. Its area is about 2e-600, which binary64
  // cannot represent, so an area test in floating point reads it as zero. The
  // exact vector area is nonzero, so the face is not reported as zero-area and
  // its edges do not cross.
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0, 2.0e-300, 0.0, 0.0, 2.0e-300, 1.0e-300, 0.0,
      0.0, 1.0e-300, 0.0;
  Eigen::MatrixXi faces(1, 4);
  faces << 0, 1, 2, 3;

  const auto result =
      directional::validation::MeshValidator::validate_surface_mesh(vertices,
                                                                    faces);

  EXPECT_FALSE(has_code(result, MeshValidationFailureCode::ZeroAreaFace));
  EXPECT_FALSE(has_code(result, MeshValidationFailureCode::SelfIntersectingFace));
}

TEST(SurfaceCellsPhase10, DefectVisualizerColorsExactIssueReferences) {
  directional::validation::MeshValidationResult validation;
  validation.fail({MeshValidationFailureCode::GeometricVertexOnUnsplitEdge, 4,
                   0, 1, 0});

  const directional::validation::ValidationDebugColors colors =
      directional::validation::make_validation_debug_colors(5, 1, validation);

  EXPECT_TRUE(
      colors.vertexColors.row(4).isApprox(Eigen::RowVector3d(1.0, 0.0, 0.0)));
  EXPECT_TRUE(colors.vertexColors.row(0).isApprox(
      Eigen::RowVector3d(1.0, 0.55, 0.0)));
  EXPECT_TRUE(colors.vertexColors.row(1).isApprox(
      Eigen::RowVector3d(1.0, 0.55, 0.0)));
  EXPECT_TRUE(
      colors.faceColors.row(0).isApprox(Eigen::RowVector3d(0.85, 0.0, 1.0)));
}

TEST(SurfaceCellsPhase10,
     PatchQuadrangulatorRejectsGeometricTJunctionAcceptedByPhase06ShapeCheck) {
  directional::detail::PatchMesh mesh;
  mesh.vertices = {0, 1, 2, 3, 4};
  mesh.boundaryVertices = {0, 1, 2, 3};
  mesh.quads = {{0, 1, 2, 3}};
  mesh.vertexPositions.resize(5, 3);
  mesh.vertexPositions << 0.0, 0.0, 0.0, 2.0, 0.0, 0.0, 2.0, 1.0, 0.0, 0.0,
      1.0, 0.0, 1.0, 0.0, 0.0;

  EXPECT_FALSE(
      directional::detail::PatchQuadrangulator::output_has_no_t_junctions(
          mesh));
}

TEST(SurfaceCellsPhase10, GeometricTJunctionIgnoresDisconnectedCloseSheet) {
  Eigen::MatrixXd vertices(5, 3);
  vertices << 0.0, 0.0, 0.0, 2.0, 0.0, 0.0, 2.0, 1.0, 0.0, 0.0, 1.0, 0.0,
      1.0, 0.0, 0.0;
  Eigen::MatrixXi faces(1, 4);
  faces << 0, 1, 2, 3;
  directional::validation::MeshValidatorOptions options;
  options.vertexProvenance.resize(5);
  for (int vertex = 0; vertex < 4; ++vertex) {
    options.vertexProvenance[static_cast<std::size_t>(vertex)].face = 0;
  }
  options.vertexProvenance[4].face = 1;

  const auto result =
      directional::validation::MeshValidator::validate_surface_mesh(vertices,
                                                                    faces,
                                                                    options);

  EXPECT_TRUE(result.accepted);
}

TEST(SurfaceCellsPhase10,
     MeshValidatorFailsClosedWhenRequiredAuthorityIsMissing) {
  Eigen::MatrixXd vertices(5, 3);
  vertices << 0.0, 0.0, 0.0, 2.0, 0.0, 0.0, 2.0, 1.0, 0.0, 0.0, 1.0, 0.0,
      1.0, 0.0, 0.0;
  Eigen::MatrixXi faces(1, 4);
  faces << 0, 1, 2, 3;

  directional::validation::MeshValidatorOptions options;
  options.requireVertexProvenanceForGeometry = true;
  auto result =
      directional::validation::MeshValidator::validate_surface_mesh(vertices,
                                                                    faces,
                                                                    options);
  EXPECT_FALSE(result.accepted);
  EXPECT_TRUE(has_code(result, MeshValidationFailureCode::MissingProvenance));

  options = {};
  options.requireAuthoritativeBoundary = true;
  result = directional::validation::MeshValidator::validate_surface_mesh(
      vertices, faces, options);
  EXPECT_FALSE(result.accepted);
  EXPECT_TRUE(
      has_code(result, MeshValidationFailureCode::MissingBoundaryAuthority));

  result = directional::validation::MeshValidator::validate_topology_only(
      vertices, faces);
  EXPECT_TRUE(result.accepted);
}

TEST(SurfaceCellsPhase10,
     MeshValidatorUsesComponentSheetInsteadOfExactFaceEquality) {
  Eigen::MatrixXd vertices(5, 3);
  vertices << 0.0, 0.0, 0.0, 2.0, 0.0, 0.0, 2.0, 1.0, 0.0, 0.0, 1.0, 0.0,
      1.0, 0.0, 0.0;
  Eigen::MatrixXi faces(1, 4);
  faces << 0, 1, 2, 3;
  directional::validation::MeshValidatorOptions options;
  options.requireVertexProvenanceForGeometry = true;
  options.vertexProvenance.resize(5);
  options.vertexProvenance[0].face = 0;
  options.vertexProvenance[1].face = 0;
  options.vertexProvenance[4].face = 1;
  for (auto &point : options.vertexProvenance) {
    point.component = 7;
    point.sheet = 3;
  }

  const auto result =
      directional::validation::MeshValidator::validate_surface_mesh(vertices,
                                                                    faces,
                                                                    options);

  EXPECT_FALSE(result.accepted);
  EXPECT_TRUE(
      has_code(result, MeshValidationFailureCode::GeometricVertexOnUnsplitEdge));
}

TEST(SurfaceCellsPhase10,
     PointSampledCrossFieldIsInvariantToNinetyDegreeRelabeling) {
  const directional::TriMesh mesh = make_square_mesh();
  std::vector<directional::fields::PointCrossFieldSample> samples = {
      {Eigen::Vector3d(0.75, 0.25, 0.0), Eigen::Vector3d::UnitX(), 1.0,
       0},
      {Eigen::Vector3d(0.25, 0.75, 0.0), Eigen::Vector3d::UnitY(), 1.0,
       1}};

  const auto projected =
      directional::fields::project_point_sampled_cross_field(mesh, samples);

  ASSERT_EQ(projected.field.rawField.rows(), mesh.F.rows());
  EXPECT_GT(projected.faceConfidence(0), 0.99);
  const Eigen::RowVector3d primary = projected.field.rawField.block(0, 0, 1, 3);
  EXPECT_NEAR(std::abs(primary.dot(Eigen::RowVector3d(1, 0, 0))), 1.0,
              1.0e-10);
}

TEST(SurfaceCellsPhase10,
     PointSampledCrossFieldComputesMatchingEffortAndSingularityStorage) {
  const directional::TriMesh mesh = make_square_mesh();
  const Eigen::Vector3d tilted(std::cos(0.25), std::sin(0.25), 0.0);
  std::vector<directional::fields::PointCrossFieldSample> samples = {
      {Eigen::Vector3d(0.75, 0.25, 0.0), Eigen::Vector3d::UnitX(), 1.0, 0},
      {Eigen::Vector3d(0.25, 0.75, 0.0), tilted, 1.0, 1}};
  directional::fields::PointSampledCrossFieldOptions options;
  options.combDirections = false;

  const auto projected =
      directional::fields::project_point_sampled_cross_field(mesh, samples,
                                                             options);

  ASSERT_EQ(projected.field.matching.size(), mesh.EV.rows());
  ASSERT_EQ(projected.field.effort.size(), mesh.EV.rows());
  EXPECT_FALSE((projected.field.matching.array() == 0).all());
  EXPECT_GT(projected.field.effort.cwiseAbs().sum(), 1.0e-8);
  EXPECT_EQ(projected.field.singularCycles.size(),
            projected.field.singularIndices.size());
}

TEST(SurfaceCellsPhase10, SurfaceProjectionRecordsFaceAndBarycentricPoint) {
  const directional::TriMesh mesh = make_two_sheet_mesh();

  const directional::geometry::SurfacePoint projected =
      directional::geometry::project_to_surface(
          mesh.V, mesh.F, Eigen::Vector3d(0.25, 0.25, 0.0001));

  ASSERT_TRUE(projected.valid());
  EXPECT_EQ(projected.face, 0);
  EXPECT_NEAR(projected.barycentric.sum(), 1.0, 1.0e-12);
  EXPECT_NEAR(projected.position.z(), 0.0, 1.0e-12);
}

TEST(SurfaceCellsPhase10,
     PointSampledConstantPlanarFieldHasTinyDegreeFourComplexError) {
  const directional::TriMesh mesh = make_square_mesh();
  std::vector<directional::fields::PointCrossFieldSample> samples = {
      {Eigen::Vector3d(0.75, 0.25, 0.0), Eigen::Vector3d::UnitX(), 1.0,
       0},
      {Eigen::Vector3d(0.25, 0.75, 0.0), Eigen::Vector3d::UnitX(), 1.0,
       1}};

  const auto projected =
      directional::fields::project_point_sampled_cross_field(mesh, samples);

  const Eigen::RowVector3d primary = projected.field.rawField.block(0, 0, 1, 3);
  const std::complex<double> z(primary.dot(mesh.FBx.row(0)),
                               primary.dot(mesh.FBy.row(0)));
  EXPECT_NEAR(std::abs(std::pow(z, directional::fields::kCrossFieldDegree) -
                       std::complex<double>(1.0, 0.0)),
              0.0, 1.0e-10);
}

TEST(SurfaceCellsPhase10,
     PointSampledCrossFieldReportsConfidenceCancellationAndUncoveredFaces) {
  const directional::TriMesh mesh = make_square_mesh();
  std::vector<directional::fields::PointCrossFieldSample> samples = {
      {Eigen::Vector3d(0.75, 0.25, 0.0), Eigen::Vector3d::UnitX(), 1.0,
       0},
      {Eigen::Vector3d(0.25, 0.25, 0.0),
       Eigen::Vector3d(std::sqrt(0.5), std::sqrt(0.5), 0.0), 1.0, 0}};

  EXPECT_THROW(
      (void)directional::fields::project_point_sampled_cross_field(mesh,
                                                                   samples),
      std::runtime_error);
}

TEST(SurfaceCellsPhase10, PointSampledCrossFieldDoesNotLeakToCloseSheet) {
  const directional::TriMesh mesh = make_two_sheet_mesh();
  std::vector<directional::fields::PointCrossFieldSample> samples = {
      {Eigen::Vector3d(0.25, 0.25, 0.0008), Eigen::Vector3d::UnitX(), 1.0,
       -1, 0, 0},
      {Eigen::Vector3d(0.25, 0.25, 0.001), Eigen::Vector3d::UnitY(), 1.0,
       -1, 1, 1}};
  const auto options = two_sheet_projection_options();

  const auto projected = directional::fields::project_point_sampled_cross_field(
      mesh, samples, options);

  EXPECT_GT(projected.faceConfidence(0), 0.99);
  EXPECT_GT(projected.faceConfidence(2), 0.99);
  ASSERT_EQ(projected.sampleProvenance.size(), 2U);
  EXPECT_EQ(projected.sampleProvenance.front().face, 0);
  EXPECT_EQ(projected.sampleProvenance.front().component, 0);
}

TEST(SurfaceCellsPhase10,
     PointSampledCrossFieldExplicitlyPropagatesWithinComponent) {
  const directional::TriMesh mesh = make_two_sheet_mesh();
  std::vector<directional::fields::PointCrossFieldSample> samples = {
      {Eigen::Vector3d(0.25, 0.25, 0.0), Eigen::Vector3d::UnitX(), 1.0, -1,
       0, 0},
      {Eigen::Vector3d(0.25, 0.25, 0.001), Eigen::Vector3d::UnitY(), 1.0,
       -1, 1, 1}};

  const auto projected = directional::fields::project_point_sampled_cross_field(
      mesh, samples, two_sheet_projection_options());

  EXPECT_GT(projected.faceConfidence(1), 0.99);
  EXPECT_GT(projected.faceConfidence(3), 0.99);
}

TEST(SurfaceCellsPhase10, SurfaceCellsBackendIsDefaultOffAndSupportsPlanarFixture) {
  directional::pipeline::RemeshOptions options;
  EXPECT_EQ(options.backend, directional::pipeline::RemeshBackend::Legacy);
  EXPECT_FALSE(options.surfaceCells.enabled);
  EXPECT_FALSE(options.surfaceCells.allowSourceGridRecovery);

  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0,
      0.0;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2, 0, 2, 3;
  Eigen::MatrixXd raw(2, 12);
  raw << 1.0, 0.0, 0.0, 0.0, 1.0, 0.0, -1.0, 0.0, 0.0, 0.0, -1.0,
      0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0, -1.0, 0.0, 0.0, 0.0, -1.0,
      0.0;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.lengthRatio = 0.2;

  const auto result = directional::pipeline::remesh_from_raw_cross_field(
      vertices, faces, raw, options);

  EXPECT_TRUE(result.is_produced());
  EXPECT_TRUE(result.diagnostics.surfaceCellRemeshOccurred);
  EXPECT_EQ("SurfaceCells", result.diagnostics.requestedBackend);
  EXPECT_EQ("SurfaceCells", result.diagnostics.executedBackend);
  EXPECT_EQ(result.diagnostics.surfaceCellValidationFailures, 0U);
  EXPECT_FALSE(result.diagnostics.surfaceCellSourceGridRecoveryUsed);
  EXPECT_EQ(directional::SurfaceCellOutputOrigin::CompletedSurfaceCells,
            result.diagnostics.surfaceCellOutputOrigin);
  EXPECT_GT(result.product().faces.rows(), 0);
  ASSERT_EQ(result.product().degrees.size(), result.product().faces.rows());
  EXPECT_TRUE((result.product().degrees.array() == 4).all());
  EXPECT_GE(result.diagnostics.surfaceCellFeatureSeconds, 0.0);
  EXPECT_GT(result.diagnostics.adaptiveFeatureBoundaryEdgeCount, 0U);
  EXPECT_GT(result.diagnostics.adaptiveFeatureCurveCount, 0U);
}

TEST(SurfaceCellsPhase10, StrictValidatorAcceptsLegacySyntheticOutput) {
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0,
      0.0;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2, 0, 2, 3;
  std::vector<directional::pipeline::RemeshOptions> variants;
  variants.push_back({});
  variants.back().lengthRatio = 0.2;
  variants.back().integralSeamless = false;
  variants.back().roundSeams = false;
  variants.push_back(variants.front());
  variants.back().useFunctionSkeletonCleanup = false;
  variants.push_back(variants.front());
  variants.back().preconditionInputMesh = true;
  variants.push_back(variants.front());
  variants.back().parallelizeComponents = true;
  variants.back().maxComponentThreads = 2;

  for (const auto &options : variants) {
    const auto result =
        directional::pipeline::remesh_from_mesh(vertices, faces, options);
    ASSERT_TRUE(result.is_produced());

    const auto validation =
        directional::validation::MeshValidator::validate_surface_mesh(
            result.product().vertices, result.product().faces);

    EXPECT_TRUE(validation.accepted);
  }
}

TEST(SurfaceCellsPhase10, StrictValidatorOverheadStaysBelowFivePercent) {
  const auto remeshStart = std::chrono::steady_clock::now();
  const auto result = run_phase10_tiny_remesh();
  const auto remeshEnd = std::chrono::steady_clock::now();
  ASSERT_TRUE(result.is_produced());

  const auto validationStart = std::chrono::steady_clock::now();
  const auto validation =
      directional::validation::MeshValidator::validate_surface_mesh(
          result.product().vertices, result.product().faces);
  const auto validationEnd = std::chrono::steady_clock::now();
  ASSERT_TRUE(validation.accepted);

  const double remeshSeconds =
      std::chrono::duration<double>(remeshEnd - remeshStart).count();
  const double validationSeconds =
      std::chrono::duration<double>(validationEnd - validationStart).count();
  EXPECT_LT(validationSeconds, remeshSeconds * 0.05);
}

TEST(SurfaceCellsPhase10, LegacySyntheticOutputHashIsStableAcrossTenRuns) {
  const auto first = run_phase10_tiny_remesh();
  ASSERT_TRUE(first.is_produced());
  const std::uint64_t vertexHash = hash_matrix(first.product().vertices);
  const std::uint64_t faceHash = hash_matrix(first.product().faces);

  for (int run = 1; run < 10; ++run) {
    const auto next = run_phase10_tiny_remesh();
    ASSERT_TRUE(next.is_produced());
    EXPECT_EQ(hash_matrix(next.product().vertices), vertexHash);
    EXPECT_EQ(hash_matrix(next.product().faces), faceHash);
  }
}

namespace {

using directional::EVector2;
using directional::NFunctionMesher;

/*
 * Exact inputs of the local arrangement that generate_mesh builds for one
 * triangle of the square fixture. Each rational is an exact numerator/
 * denominator string, not a rounded double. Every pencil has its origin at
 * (0, 0) and a vertical offset, so pVec has zero x component.
 */
struct LocalArrangementFixture {
  int triangleIndex;
  std::vector<std::pair<int, bool>> triangleData;
  std::vector<directional::LinePencil> linePencils;
  std::vector<int> linePencilData;
  /*
   * Bounded regions that the lines cut the triangle into. Each pencil line
   * that crosses the open triangle is a chord. For chords in general
   * position, the regions number 1 + chords + interior crossings.
   */
  int boundedFaceCount;
};

ENumber exact_number(const char *text) { return ENumber(mpq_class(text)); }

EVector2 exact_vector(const char *x, const char *y) {
  EVector2 v;
  v[0] = exact_number(x);
  v[1] = exact_number(y);
  return v;
}

directional::LinePencil make_pencil(int numLines, const char *dirX,
                                    const char *dirY, const char *pVecY) {
  directional::LinePencil pencil;
  pencil.numLines = numLines;
  pencil.direction = exact_vector(dirX, dirY);
  pencil.p0 = exact_vector("0/1", "0/1");
  pencil.pVec = exact_vector("0/1", pVecY);
  return pencil;
}

directional::LinePencil make_general_pencil(
    const int numLines, const char *p0X, const char *p0Y, const char *pVecX,
    const char *pVecY, const char *dirX, const char *dirY) {
  directional::LinePencil pencil;
  pencil.numLines = numLines;
  pencil.direction = exact_vector(dirX, dirY);
  pencil.p0 = exact_vector(p0X, p0Y);
  pencil.pVec = exact_vector(pVecX, pVecY);
  return pencil;
}

/*
 * Triangle 1 of the two-triangle square under row permutation seed 7. Pencil 1
 * contains the hypotenuse, so one line lies on a triangle side. The six chords
 * (three from each pencil) and their three interior crossings cut the triangle
 * into 1 + 6 + 3 = 10 bounded faces.
 */
LocalArrangementFixture side_coincident_chord_fixture() {
  return LocalArrangementFixture{
      1,
      {{2, false}, {4, true}, {5, true}},
      {make_general_pencil(5, "0/1", "1/1", "0/1",
                           "-1267650600228229401496703205376/2573485501354569",
                           "2573485501354569/1267650600228229401496703205376",
                           "4481821677982889348594273054135/1267650600228229401496703205376"),
       make_general_pencil(6, "0/1", "-522942332041889/3980657295328607", "0/1",
                           "1125899906842624/3980657295328607",
                           "-3980657295328607/1125899906842624",
                           "3980657295328607/1125899906842624")},
      {0, 1},
      10};
}

std::vector<LocalArrangementFixture> local_arrangement_fixtures() {
  std::vector<LocalArrangementFixture> fixtures;
  fixtures.push_back(LocalArrangementFixture{
      0,
      {{0, true}, {1, true}, {2, true}},
      {make_pencil(5, "-3980657295328607/1125899906842624",
                   "3980657295328607/1125899906842624",
                   "1125899906842624/3980657295328607"),
       make_pencil(5, "-7961314590657213/2251799813685248", "0/1",
                   "2251799813685248/7961314590657213")},
      {0, 1},
      /* 1 + 6 chords + 3 interior crossings. */
      10});
  fixtures.push_back(LocalArrangementFixture{
      1,
      {{2, false}, {4, true}, {5, true}},
      {make_pencil(5, "-2627099782632789/10141204801825835211973625643008",
                   "3980657295328607/1125899906842624",
                   "10141204801825835211973625643008/2627099782632789"),
       make_pencil(5, "-1990328647664303/562949953421312",
                   "7961314590657213/2251799813685248",
                   "562949953421312/1990328647664303")},
      {0, 1},
      /*
       * 1 + 6 chords + 6 interior crossings. The exact pencil offsets do not
       * meet the bottom side at common points: three chord pairs cross a few
       * 1e-17 above it, which makes three thin regions. No three lines meet at
       * one point.
       */
      13});
  fixtures.push_back(side_coincident_chord_fixture());
  return fixtures;
}

struct LocalArrangement {
  std::vector<EVector2> vertices;
  NFunctionMesher::FunctionDCEL dcel;
};

LocalArrangement run_local_arrangement(const LocalArrangementFixture &fixture) {
  const std::vector<EVector2> triangle = {exact_vector("0/1", "0/1"),
                                          exact_vector("1/1", "0/1"),
                                          exact_vector("0/1", "1/1")};
  directional::TriMesh origMesh;
  directional::MesherData mesherData;
  NFunctionMesher mesher(origMesh, mesherData);
  LocalArrangement arrangement;
  mesher.arrange_on_triangle(triangle, fixture.triangleData,
                             fixture.linePencils, fixture.linePencilData,
                             arrangement.vertices, arrangement.dcel,
                             fixture.triangleIndex);
  return arrangement;
}

/* Half-open half-plane of a nonzero direction: [0, pi) is 0, [pi, 2 pi) is 1. */
int half_plane(const EVector2 &direction) {
  const ENumber zero(0.0);
  const bool upper =
      zero < direction[1] || (direction[1] == zero && zero < direction[0]);
  return upper ? 0 : 1;
}

/* Exact strict counterclockwise order of nonzero directions from the x-axis. */
bool ccw_before(const EVector2 &a, const EVector2 &b) {
  const int halfA = half_plane(a);
  const int halfB = half_plane(b);
  if (halfA != halfB) {
    return halfA < halfB;
  }
  const ENumber zero(0.0);
  return zero < a[0] * b[1] - a[1] * b[0];
}

} // namespace

/*
 * Each halfedge has its face on the left. For an outgoing halfedge g at v,
 * next(twin(g)) is the clockwise successor of g around v, so the rotation
 * must match the exact angular order at every vertex.
 */
TEST(LegacySegmentArrangement, LocalRotationIsExactAngularOrderAtEveryVertex) {
  for (const auto &fixture : local_arrangement_fixtures()) {
    SCOPED_TRACE("triangle " + std::to_string(fixture.triangleIndex));
    const auto arrangement = run_local_arrangement(fixture);
    const auto &dcel = arrangement.dcel;
    const auto &V = arrangement.vertices;
    ASSERT_EQ(V.size(), dcel.vertices.size());

    std::vector<std::vector<int>> outgoing(dcel.vertices.size());
    for (int h = 0; h < static_cast<int>(dcel.halfedges.size()); ++h) {
      if (!dcel.valid_halfedge(h)) {
        continue;
      }
      const int origin = dcel.halfedges[h].vertex;
      ASSERT_TRUE(dcel.valid_vertex(origin));
      outgoing[origin].push_back(h);
    }

    for (int v = 0; v < static_cast<int>(outgoing.size()); ++v) {
      if (!dcel.valid_vertex(v)) {
        continue;
      }
      const auto &edges = outgoing[v];
      ASSERT_FALSE(edges.empty()) << "valid vertex " << v << " has no edges";

      /*
       * The destination of an outgoing halfedge is the origin of its next
       * halfedge, which stays in the same bounded face even when the twin
       * was removed with the outer face.
       */
      std::vector<EVector2> directions;
      for (const int h : edges) {
        const int next = dcel.halfedges[h].next;
        ASSERT_TRUE(dcel.valid_halfedge(next));
        directions.push_back(V[dcel.halfedges[next].vertex] - V[v]);
      }

      std::vector<int> ccwOrder(edges.size());
      std::iota(ccwOrder.begin(), ccwOrder.end(), 0);
      std::sort(ccwOrder.begin(), ccwOrder.end(), [&](int a, int b) {
        return ccw_before(directions[a], directions[b]);
      });

      const int degree = static_cast<int>(edges.size());
      int danglingCount = 0;
      for (int p = 0; p < degree; ++p) {
        const int g = edges[ccwOrder[p]];
        const int twin = dcel.halfedges[g].twin;
        if (!dcel.valid_halfedge(twin)) {
          ++danglingCount;
          continue;
        }
        const int expectedClockwiseSuccessor =
            edges[ccwOrder[(p + degree - 1) % degree]];
        const int successor = dcel.halfedges[twin].next;
        ASSERT_TRUE(dcel.valid_halfedge(successor));
        EXPECT_EQ(dcel.halfedges[successor].vertex, v) << "halfedge " << g;
        EXPECT_EQ(successor, expectedClockwiseSuccessor)
            << "halfedge " << g << " at vertex " << v;
      }
      /*
       * A dangling edge borders the removed outer face, so it is the outgoing
       * counterclockwise triangle side. Exactly the vertices on the triangle
       * boundary have one.
       */
      const EVector2 &p = V[v];
      const ENumber zero(0.0);
      const bool onTriangleBoundary = p[0] == zero || p[1] == zero ||
                                      p[0] + p[1] == exact_number("1/1");
      EXPECT_EQ(danglingCount, onTriangleBoundary ? 1 : 0)
          << "vertex " << v << " boundary/dangling mismatch";
    }
  }
}

/*
 * The local arrangement of a triangle with exact line geometry has a fixed
 * number of bounded faces, and they tile the triangle exactly. The outer
 * boundary cycle is deleted inside arrange_on_triangle, so every face cycle
 * left in the output is bounded.
 */
TEST(LegacySegmentArrangement, LocalCycleCountAndAreaMatchExactGeometry) {
  const ENumber zero(0.0);
  for (const auto &fixture : local_arrangement_fixtures()) {
    SCOPED_TRACE("triangle " + std::to_string(fixture.triangleIndex));
    const auto arrangement = run_local_arrangement(fixture);
    const auto &dcel = arrangement.dcel;
    const auto &V = arrangement.vertices;

    int cycleCount = 0;
    int boundedCount = 0;
    ENumber boundedTwiceArea(0.0);
    for (int f = 0; f < static_cast<int>(dcel.faces.size()); ++f) {
      if (!dcel.valid_face(f)) {
        continue;
      }
      ++cycleCount;
      const int start = dcel.faces[f].halfedge;
      ASSERT_TRUE(dcel.valid_halfedge(start));
      ENumber twiceArea(0.0);
      int h = start;
      std::size_t steps = 0;
      do {
        ASSERT_TRUE(dcel.valid_halfedge(h));
        const int next = dcel.halfedges[h].next;
        ASSERT_TRUE(dcel.valid_halfedge(next));
        const EVector2 &p = V[dcel.halfedges[h].vertex];
        const EVector2 &q = V[dcel.halfedges[next].vertex];
        twiceArea = twiceArea + (p[0] * q[1] - p[1] * q[0]);
        h = next;
        ++steps;
        ASSERT_LE(steps, dcel.halfedges.size());
      } while (h != start);

      if (zero < twiceArea) {
        ++boundedCount;
        boundedTwiceArea = boundedTwiceArea + twiceArea;
      }
    }

    EXPECT_EQ(cycleCount, fixture.boundedFaceCount)
        << "every face cycle must be a bounded face with positive area";
    EXPECT_EQ(boundedCount, fixture.boundedFaceCount);
    EXPECT_TRUE(boundedTwiceArea == exact_number("1/1"))
        << "bounded faces must tile the triangle exactly (twice area 1)";
  }
}



/*
 * Row permutations of a legacy input. Vertex and face rows are relabeled by a
 * fixed-seed shuffle; corners keep their cyclic order, so only row numbering
 * changes and the input stays the same semantic mesh.
 */
struct LegacyMeshInput {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
};

LegacyMeshInput permute_legacy_mesh_rows(const LegacyMeshInput &input,
                                         const std::uint32_t seed) {
  std::mt19937 generator(seed);
  std::vector<int> vertexSource(static_cast<std::size_t>(input.vertices.rows()));
  std::iota(vertexSource.begin(), vertexSource.end(), 0);
  std::shuffle(vertexSource.begin(), vertexSource.end(), generator);
  std::vector<int> vertexTarget(vertexSource.size());
  for (std::size_t row = 0; row < vertexSource.size(); ++row) {
    vertexTarget[static_cast<std::size_t>(vertexSource[row])] = static_cast<int>(row);
  }
  std::vector<int> faceSource(static_cast<std::size_t>(input.faces.rows()));
  std::iota(faceSource.begin(), faceSource.end(), 0);
  std::shuffle(faceSource.begin(), faceSource.end(), generator);

  LegacyMeshInput permuted;
  permuted.vertices.resize(input.vertices.rows(), input.vertices.cols());
  for (std::size_t row = 0; row < vertexSource.size(); ++row) {
    permuted.vertices.row(static_cast<Eigen::Index>(row)) =
        input.vertices.row(vertexSource[row]);
  }
  permuted.faces.resize(input.faces.rows(), input.faces.cols());
  for (std::size_t row = 0; row < faceSource.size(); ++row) {
    for (Eigen::Index corner = 0; corner < input.faces.cols(); ++corner) {
      permuted.faces(static_cast<Eigen::Index>(row), corner) =
          vertexTarget[static_cast<std::size_t>(
              input.faces(faceSource[row], corner))];
    }
  }
  return permuted;
}



/*
 * The side-coincident fixture produces an exact tiling: every bounded face is
 * positive, the twice areas sum to the triangle's twice area, and twin and
 * next pointers agree.
 */
TEST(LegacySegmentArrangement, SideCoincidentChordProducesExactTiling) {
  const LocalArrangementFixture fixture = side_coincident_chord_fixture();

  const auto arrangement = run_local_arrangement(fixture);
  const auto &dcel = arrangement.dcel;
  const auto &V = arrangement.vertices;

  int boundedCount = 0;
  ENumber tiledTwiceArea(0);
  for (int f = 0; f < static_cast<int>(dcel.faces.size()); ++f) {
    if (!dcel.valid_face(f)) {
      continue;
    }
    ++boundedCount;
    const int start = dcel.faces[f].halfedge;
    ASSERT_TRUE(dcel.valid_halfedge(start));
    ENumber twiceArea(0);
    int h = start;
    std::size_t steps = 0;
    do {
      ASSERT_TRUE(dcel.valid_halfedge(h));
      const int next = dcel.halfedges[h].next;
      ASSERT_TRUE(dcel.valid_halfedge(next));
      const EVector2 &p = V[dcel.halfedges[h].vertex];
      const EVector2 &q = V[dcel.halfedges[next].vertex];
      twiceArea = twiceArea + (p[0] * q[1] - p[1] * q[0]);
      h = next;
      ASSERT_LE(++steps, dcel.halfedges.size());
    } while (h != start);
    EXPECT_TRUE(ENumber(0) < twiceArea) << "face " << f << " is not positive";
    tiledTwiceArea = tiledTwiceArea + twiceArea;
  }
  EXPECT_EQ(boundedCount, fixture.boundedFaceCount);
  EXPECT_TRUE(tiledTwiceArea == exact_number("1/1"))
      << "bounded faces must tile the triangle exactly (twice area 1)";

  for (int h = 0; h < static_cast<int>(dcel.halfedges.size()); ++h) {
    if (!dcel.valid_halfedge(h)) {
      continue;
    }
    const int next = dcel.halfedges[h].next;
    ASSERT_TRUE(dcel.valid_halfedge(next)) << "halfedge " << h;
    const int twin = dcel.halfedges[h].twin;
    if (twin < 0) {
      continue;
    }
    ASSERT_TRUE(dcel.valid_halfedge(twin)) << "halfedge " << h;
    EXPECT_EQ(dcel.halfedges[twin].twin, h);
    EXPECT_EQ(dcel.halfedges[twin].vertex, dcel.halfedges[next].vertex)
        << "twin of halfedge " << h << " must start where " << h << " ends";
  }
}

/*
 * The tiling guard is reached by no public input for this fixture, because the
 * arrangement is exact and tiles. The guard is therefore tested directly on a
 * valid arrangement with one bounded face removed, which leaves area uncovered.
 */
TEST(LegacySegmentArrangement, TilingGuardRefusesBoundedFacesThatMissArea) {
  const std::vector<EVector2> triangle = {exact_vector("0/1", "0/1"),
                                          exact_vector("1/1", "0/1"),
                                          exact_vector("0/1", "1/1")};
  auto arrangement = run_local_arrangement(local_arrangement_fixtures()[0]);
  EXPECT_NO_THROW(NFunctionMesher::require_bounded_faces_tile_triangle(
      triangle, arrangement.vertices, arrangement.dcel));

  int removedFace = -1;
  for (int f = 0; f < static_cast<int>(arrangement.dcel.faces.size()); ++f) {
    if (arrangement.dcel.valid_face(f)) {
      removedFace = f;
      break;
    }
  }
  ASSERT_GE(removedFace, 0);
  arrangement.dcel.faces[removedFace].valid = false;
  EXPECT_THROW(NFunctionMesher::require_bounded_faces_tile_triangle(
                   triangle, arrangement.vertices, arrangement.dcel),
               directional::LocalArrangementRefusal);
}

/*
 * Row-permuted square through the public route, fixed seeds. The floating
 * integration is row-order sensitive on this route, so outputs are not
 * compared across seeds. Every row permutation must produce a mesh: a refusal
 * here would mean an arrangement defect remains, not an acceptable outcome.
 */
TEST(LegacySegmentArrangement, RowPermutedSquareProducesForEverySeed) {
  directional::pipeline::RemeshOptions options;
  options.lengthRatio = 0.2;
  options.integralSeamless = false;
  options.roundSeams = false;

  Eigen::MatrixXd square(4, 3);
  square << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi squareFaces(2, 3);
  squareFaces << 0, 1, 2, 0, 2, 3;
  const LegacyMeshInput identity{square, squareFaces};

  for (const std::uint32_t seed : {1U, 7U, 42U}) {
    SCOPED_TRACE("row permutation seed " + std::to_string(seed));
    const LegacyMeshInput permuted = permute_legacy_mesh_rows(identity, seed);
    const auto result = directional::pipeline::remesh_from_mesh(
        permuted.vertices, permuted.faces, options);
    EXPECT_TRUE(result.is_produced());
  }
}

namespace {

using directional::EVector3;

/*
 * A local arrangement with its numbering removed: exact vertex coordinates,
 * directed boundary edges by coordinates, and each face cycle by coordinates
 * starting at its smallest vertex. Equal forms mean the same geometry, so the
 * comparison does not depend on vertex, halfedge, or face indices.
 */
struct CanonicalArrangement {
  std::vector<EVector2> vertices;
  std::vector<std::pair<EVector2, EVector2>> directedEdges;
  std::vector<std::vector<EVector2>> faceCycles;

  bool operator==(const CanonicalArrangement &other) const {
    return vertices == other.vertices &&
           directedEdges == other.directedEdges &&
           faceCycles == other.faceCycles;
  }
};

CanonicalArrangement canonical_arrangement(const LocalArrangement &arrangement) {
  const auto &dcel = arrangement.dcel;
  const auto &V = arrangement.vertices;
  CanonicalArrangement canonical;

  for (int v = 0; v < static_cast<int>(dcel.vertices.size()); ++v) {
    if (dcel.valid_vertex(v)) {
      canonical.vertices.push_back(V[v]);
    }
  }
  std::sort(canonical.vertices.begin(), canonical.vertices.end());

  for (int h = 0; h < static_cast<int>(dcel.halfedges.size()); ++h) {
    if (!dcel.valid_halfedge(h)) {
      continue;
    }
    const int next = dcel.halfedges[h].next;
    if (!dcel.valid_halfedge(next)) {
      throw std::runtime_error("canonical_arrangement(): invalid next halfedge");
    }
    canonical.directedEdges.emplace_back(V[dcel.halfedges[h].vertex],
                                         V[dcel.halfedges[next].vertex]);
  }
  std::sort(canonical.directedEdges.begin(), canonical.directedEdges.end());

  for (int f = 0; f < static_cast<int>(dcel.faces.size()); ++f) {
    if (!dcel.valid_face(f)) {
      continue;
    }
    const int start = dcel.faces[f].halfedge;
    if (!dcel.valid_halfedge(start)) {
      throw std::runtime_error("canonical_arrangement(): invalid face halfedge");
    }
    std::vector<EVector2> cycle;
    int h = start;
    do {
      if (!dcel.valid_halfedge(h)) {
        throw std::runtime_error("canonical_arrangement(): invalid face cycle");
      }
      cycle.push_back(V[dcel.halfedges[h].vertex]);
      h = dcel.halfedges[h].next;
    } while (h != start && cycle.size() <= dcel.halfedges.size());
    const auto smallest = std::min_element(cycle.begin(), cycle.end());
    std::rotate(cycle.begin(), smallest, cycle.end());
    canonical.faceCycles.push_back(std::move(cycle));
  }
  std::sort(canonical.faceCycles.begin(), canonical.faceCycles.end());
  return canonical;
}

/*
 * The same local arrangement with the three corners cyclically shifted by
 * cornerShift and the pencils fed in pencilOrder. Each side keeps its label
 * and its pencils keep their lines, so the geometry must not change.
 */
LocalArrangement run_local_arrangement_in_order(
    const LocalArrangementFixture &fixture, const int cornerShift,
    const std::vector<std::size_t> &pencilOrder) {
  const std::vector<EVector2> corners = {exact_vector("0/1", "0/1"),
                                         exact_vector("1/1", "0/1"),
                                         exact_vector("0/1", "1/1")};
  std::vector<EVector2> triangle;
  std::vector<std::pair<int, bool>> triangleData;
  for (std::size_t corner = 0; corner < 3; ++corner) {
    const std::size_t source = (corner + static_cast<std::size_t>(cornerShift)) % 3;
    triangle.push_back(corners[source]);
    triangleData.push_back(fixture.triangleData[source]);
  }

  std::vector<directional::LinePencil> pencils;
  std::vector<int> pencilData;
  for (const std::size_t source : pencilOrder) {
    pencils.push_back(fixture.linePencils[source]);
    pencilData.push_back(fixture.linePencilData[source]);
  }

  directional::TriMesh origMesh;
  directional::MesherData mesherData;
  NFunctionMesher mesher(origMesh, mesherData);
  LocalArrangement arrangement;
  mesher.arrange_on_triangle(triangle, triangleData, pencils, pencilData,
                             arrangement.vertices, arrangement.dcel,
                             fixture.triangleIndex);
  return arrangement;
}

EVector3 exact_point3(const char *x, const char *y, const char *z) {
  EVector3 point;
  point[0] = exact_number(x);
  point[1] = exact_number(y);
  point[2] = exact_number(z);
  return point;
}

} // namespace

/*
 * Arrangement-stage invariance: every corner rotation and every feed order of
 * the two pencils gives the same exact geometry. The orders are enumerated
 * exhaustively, so no random seed is involved.
 */
TEST(LegacySegmentArrangement, ArrangementGeometryIsInvariantUnderCornerAndPencilOrder) {
  for (const auto &fixture : local_arrangement_fixtures()) {
    SCOPED_TRACE("triangle " + std::to_string(fixture.triangleIndex));
    std::vector<std::size_t> identityOrder(fixture.linePencils.size());
    std::iota(identityOrder.begin(), identityOrder.end(), std::size_t{0});

    const CanonicalArrangement reference =
        canonical_arrangement(run_local_arrangement_in_order(fixture, 0, identityOrder));
    ASSERT_EQ(reference.faceCycles.size(),
              static_cast<std::size_t>(fixture.boundedFaceCount));

    std::vector<std::size_t> pencilOrder = identityOrder;
    do {
      for (int cornerShift = 0; cornerShift < 3; ++cornerShift) {
        SCOPED_TRACE("corner shift " + std::to_string(cornerShift) +
                     ", pencil order " + std::to_string(pencilOrder[0]) +
                     std::to_string(pencilOrder[1]));
        const CanonicalArrangement permuted = canonical_arrangement(
            run_local_arrangement_in_order(fixture, cornerShift, pencilOrder));
        EXPECT_TRUE(permuted == reference);
      }
    } while (std::next_permutation(pencilOrder.begin(), pencilOrder.end()));
  }
}

/*
 * Rule R1 (ccw_direction_order). Unit-level: no public input reaches an exact
 * same-direction tie, so the rule is tested on the key function directly. The
 * order runs over angles in (0, 2 pi], so the positive x-axis itself is last.
 * The near-45-degree pair differs from the diagonal by one part in a million.
 */
TEST(LegacySegmentArrangement, CcwDirectionOrderIsExactAndTotalOnDistinctDirections) {
  const std::vector<EVector2> ccwDirections = {
      exact_vector("1000001/1", "1000000/1"),
      exact_vector("1/1", "1/1"),
      exact_vector("0/1", "1/1"),
      exact_vector("-1/1", "0/1"),
      exact_vector("-1/1", "-1/1"),
      exact_vector("1/1", "0/1")};

  std::vector<std::size_t> permutation(ccwDirections.size());
  std::iota(permutation.begin(), permutation.end(), std::size_t{0});
  do {
    std::vector<EVector2> shuffled;
    for (const std::size_t source : permutation) {
      shuffled.push_back(ccwDirections[source]);
    }
    const std::vector<int> order = NFunctionMesher::ccw_direction_order(shuffled);
    ASSERT_EQ(order.size(), ccwDirections.size());
    for (std::size_t rank = 0; rank < order.size(); ++rank) {
      EXPECT_TRUE(shuffled[static_cast<std::size_t>(order[rank])] ==
                  ccwDirections[rank])
          << "rank " << rank;
    }
  } while (std::next_permutation(permutation.begin(), permutation.end()));
}

TEST(LegacySegmentArrangement, CcwDirectionOrderRefusesTwoEqualDirections) {
  EXPECT_THROW(NFunctionMesher::ccw_direction_order(
                   {exact_vector("1/1", "2/1"), exact_vector("2/1", "4/1")}),
               directional::LocalArrangementRefusal);
}

/*
 * Rule R2 (component_prune_order). Unit-level: the prune step is reached only
 * when low-valence cleanup splits a closed surface, which no tested fixture
 * does. Larger face count first, then the smaller exact vertex list.
 */
TEST(LegacySegmentArrangement, ComponentPruneOrderIsInvariantUnderInputOrder) {
  NFunctionMesher::ComponentPruneKey larger;
  larger.faceCount = 3;
  larger.vertices = {exact_point3("9/1", "9/1", "9/1")};

  NFunctionMesher::ComponentPruneKey lowerVertices;
  lowerVertices.faceCount = 2;
  lowerVertices.vertices = {exact_point3("0/1", "0/1", "0/1"),
                            exact_point3("1/1", "0/1", "0/1")};

  NFunctionMesher::ComponentPruneKey higherVertices;
  higherVertices.faceCount = 2;
  higherVertices.vertices = {exact_point3("5/1", "0/1", "0/1"),
                             exact_point3("6/1", "0/1", "0/1")};

  const std::vector<NFunctionMesher::ComponentPruneKey> expected = {
      larger, lowerVertices, higherVertices};

  std::vector<std::size_t> permutation = {0, 1, 2};
  do {
    std::vector<NFunctionMesher::ComponentPruneKey> input;
    for (const std::size_t source : permutation) {
      input.push_back(expected[source]);
    }
    const std::vector<std::size_t> order =
        NFunctionMesher::component_prune_order(input);
    ASSERT_EQ(order.size(), expected.size());
    for (std::size_t rank = 0; rank < order.size(); ++rank) {
      const auto &key = input[order[rank]];
      EXPECT_EQ(key.faceCount, expected[rank].faceCount) << "rank " << rank;
      EXPECT_TRUE(key.vertices == expected[rank].vertices) << "rank " << rank;
    }
  } while (std::next_permutation(permutation.begin(), permutation.end()));
}

TEST(LegacySegmentArrangement, ComponentPruneOrderRefusesIdenticalKeys) {
  NFunctionMesher::ComponentPruneKey key;
  key.faceCount = 2;
  key.vertices = {exact_point3("0/1", "0/1", "0/1"),
                  exact_point3("1/1", "0/1", "0/1")};
  EXPECT_THROW(NFunctionMesher::component_prune_order({key, key}),
               directional::LocalArrangementRefusal);
}

/*
 * Rule R3 (greedy vertex match). Unit-level: the greedy path runs only for at
 * most 500 boundary points, and the tested fixtures take the identity match.
 * Candidates (1,0) and (1,1) tie at distance 1 from the same point. The exact
 * point of the second set decides the tie: 9 comes before 11, so (1,1) wins.
 */
TEST(LegacySegmentArrangement, GreedyVertexMatchResolvesExactDistanceTieByExactPoints) {
  directional::TriMesh origMesh;
  directional::MesherData mesherData;
  NFunctionMesher mesher(origMesh, mesherData);

  const std::vector<EVector3> first = {exact_point3("0/1", "0/1", "0/1"),
                                       exact_point3("10/1", "0/1", "0/1"),
                                       exact_point3("20/1", "0/1", "0/1")};
  const std::vector<EVector3> second = {exact_point3("11/1", "0/1", "0/1"),
                                        exact_point3("9/1", "0/1", "0/1"),
                                        exact_point3("21/1", "0/1", "0/1")};

  const auto matches = mesher.FindVertexMatchGreedyExact(false, first, second);
  const std::set<std::pair<int, int>> got(matches.begin(), matches.end());
  EXPECT_EQ(got, (std::set<std::pair<int, int>>{{0, 0}, {1, 1}, {2, 2}}));
}

TEST(LegacySegmentArrangement, GreedyVertexMatchRefusesCoincidentPointsWithinOneSet) {
  directional::TriMesh origMesh;
  directional::MesherData mesherData;
  NFunctionMesher mesher(origMesh, mesherData);

  const std::vector<EVector3> distinct = {exact_point3("0/1", "0/1", "0/1"),
                                          exact_point3("10/1", "0/1", "0/1"),
                                          exact_point3("20/1", "0/1", "0/1")};
  const std::vector<EVector3> coincident = {exact_point3("0/1", "0/1", "0/1"),
                                            exact_point3("10/1", "0/1", "0/1"),
                                            exact_point3("0/1", "0/1", "0/1")};
  EXPECT_THROW(mesher.FindVertexMatchGreedyExact(false, coincident, distinct),
               directional::LocalArrangementRefusal);
  EXPECT_THROW(mesher.FindVertexMatchGreedyExact(false, distinct, coincident),
               directional::LocalArrangementRefusal);
}

/*
 * Rule R4 (outer face). Two disjoint triangles give two faces with negative
 * area, so no single outer face is defined and the choice must be refused. A
 * single triangle has one outer face and is accepted. Unit-level: a valid
 * single-region arrangement has one outer face.
 */
TEST(LegacySegmentArrangement, OuterFaceChoiceRefusesTwoNegativeAreaCandidates) {
  directional::TriMesh origMesh;
  directional::MesherData mesherData;
  NFunctionMesher mesher(origMesh, mesherData);

  const auto runArrangement = [&](const int triangleCount) {
    const std::vector<EVector2> corners = {exact_vector("0/1", "0/1"),
                                           exact_vector("1/1", "0/1"),
                                           exact_vector("0/1", "1/1")};
    const EVector2 offset = exact_vector("3/1", "0/1");
    std::vector<directional::Segment2> segments;
    std::vector<NFunctionMesher::SegmentData> data;
    for (int copy = 0; copy < triangleCount; ++copy) {
      const EVector2 shift = copy == 0 ? exact_vector("0/1", "0/1") : offset;
      for (int edge = 0; edge < 3; ++edge) {
        segments.emplace_back(corners[edge] + shift,
                              corners[(edge + 1) % 3] + shift);
        NFunctionMesher::SegmentData segment;
        segment.origHalfedge = edge;
        segment.intParams.insert(ENumber(0));
        segment.intParams.insert(ENumber(1));
        data.push_back(std::move(segment));
      }
    }
    Eigen::Matrix<ENumber, Eigen::Dynamic, 2> I2dts(0, 2);
    Eigen::Matrix<ENumber, Eigen::Dynamic, 1> t00s(0);
    std::vector<std::uint8_t> pencilPairHasPointIntersections;
    std::vector<EVector2> V;
    NFunctionMesher::FunctionDCEL dcel;
    mesher.segment_arrangement(segments, data, I2dts, t00s,
                               pencilPairHasPointIntersections, V, dcel);
  };

  EXPECT_NO_THROW(runArrangement(1));
  EXPECT_THROW(runArrangement(2), directional::LocalArrangementRefusal);
}

directional::TriMesh make_vertex_fan_plane_mesh(bool reverseFaces = false) {
  constexpr int columns = 5;
  constexpr int rows = 4;
  Eigen::MatrixXd vertices(columns * rows, 3);
  for (int y = 0; y < rows; ++y) {
    for (int x = 0; x < columns; ++x) {
      const int vertex = y * columns + x;
      vertices.row(vertex) << static_cast<double>(x) / 4.0,
          static_cast<double>(y) / 3.0, 0.0;
    }
  }
  Eigen::MatrixXi faces(2 * (columns - 1) * (rows - 1), 3);
  int face = 0;
  for (int y = 0; y + 1 < rows; ++y) {
    for (int x = 0; x + 1 < columns; ++x) {
      const int v00 = y * columns + x;
      const int v10 = v00 + 1;
      const int v01 = v00 + columns;
      const int v11 = v01 + 1;
      faces.row(face++) << v00, v10, v11;
      faces.row(face++) << v00, v11, v01;
    }
  }
  if (reverseFaces) {
    Eigen::MatrixXi reversed = faces.colwise().reverse().eval();
    faces = reversed;
  }
  directional::TriMesh mesh;
  mesh.set_mesh(vertices, faces);
  return mesh;
}

Eigen::MatrixXd constant_xy_raw_field(const Eigen::Index faceCount) {
  Eigen::MatrixXd field(faceCount, 12);
  for (int face = 0; face < faceCount; ++face) {
    field.row(face) << 1.0, 0.0, 0.0, 0.0, 1.0, 0.0, -1.0, 0.0,
        0.0, 0.0, -1.0, 0.0;
  }
  return field;
}

Eigen::MatrixXd read_rawfield_fixture(
    const std::filesystem::path &path, const Eigen::Index expectedFaces) {
  std::ifstream stream(path);
  if (!stream) {
    throw std::runtime_error("Failed to open rawfield fixture: " +
                             path.string());
  }
  int degree = 0;
  int faceCount = 0;
  if (!(stream >> degree >> faceCount) || degree != 4 ||
      faceCount != expectedFaces) {
    throw std::runtime_error("Invalid rawfield fixture header: " +
                             path.string());
  }
  Eigen::MatrixXd field(faceCount, 3 * degree);
  for (int face = 0; face < faceCount; ++face) {
    for (int column = 0; column < field.cols(); ++column) {
      if (!(stream >> field(face, column))) {
        throw std::runtime_error("Invalid rawfield fixture payload: " +
                                 path.string());
      }
    }
  }
  return field;
}

std::set<directional::authority::SourceEdgeTopologyKey> interior_source_edges(
    const directional::TriMesh &mesh) {
  std::set<directional::authority::SourceEdgeTopologyKey> edges;
  for (int edge = 0; edge < mesh.EV.rows(); ++edge) {
    if (mesh.EF(edge, 0) < 0 || mesh.EF(edge, 1) < 0) {
      continue;
    }
    edges.insert(test_source_edge_topology(
        mesh.EV(edge, 0), mesh.EV(edge, 1)));
  }
  return edges;
}

std::size_t multi_edge_transition_count(
    const directional::geometry::SurfaceCellNetwork &network) {
  std::size_t count = 0;
  for (const auto &cell : network.phaseFront.product().cells()) {
    for (const auto &path : cell.boundaryPaths) {
      for (const auto &segment : path) {
        if (segment.entryRoute.steps().size() > 1U) {
          ++count;
        }
      }
    }
  }
  return count;
}

int fixture_quarter_turn(const int value) {
  return ((value % 4) + 4) % 4;
}

Eigen::MatrixXd relabeled_xy_raw_field(
    const std::vector<int> &branchLabels) {
  Eigen::Matrix<double, 4, 3> branches;
  branches << 1.0, 0.0, 0.0,
              0.0, 1.0, 0.0,
             -1.0, 0.0, 0.0,
              0.0, -1.0, 0.0;
  Eigen::MatrixXd field(static_cast<Eigen::Index>(branchLabels.size()), 12);
  for (Eigen::Index face = 0; face < field.rows(); ++face) {
    const int label = fixture_quarter_turn(
        branchLabels[static_cast<std::size_t>(face)]);
    for (int branch = 0; branch < 4; ++branch) {
      field.block<1, 3>(face, 3 * branch) =
          branches.row(fixture_quarter_turn(label + branch));
    }
  }
  return field;
}

struct SegmentRouteKey {
  int previousFace = -1;
  int currentFace = -1;
  std::vector<directional::authority::SourceEdgeTopologyKey> sourceTopology;

  bool operator==(const SegmentRouteKey &) const = default;
};

struct SegmentRouteObservation {
  SegmentRouteKey key;
  int matching = 0;
  std::vector<int> sourceEdges;
  int sourceVertex = -1;
  int previousExitEdge = -1;
  int currentEntryEdge = -1;
};

int attached_source_vertex(const directional::TriMesh &mesh, const int face,
                           const Eigen::RowVector3d &barycentric) {
  int sourceVertex = -1;
  for (int corner = 0; corner < 3; ++corner) {
    if (barycentric[corner] < 1.0 - 1.0e-10) continue;
    if (sourceVertex >= 0) return -1;
    sourceVertex = mesh.F(face, corner);
  }
  return sourceVertex;
}

std::vector<SegmentRouteObservation> segment_route_observations(
    const directional::TriMesh &mesh,
    const directional::geometry::SurfaceCellNetwork &network) {
  std::vector<SegmentRouteObservation> observations;
  for (const auto &cell : network.phaseFront.product().cells()) {
    for (const auto &path : cell.boundaryPaths) {
      for (std::size_t index = 1; index < path.size(); ++index) {
        const auto &previous = path[index - 1U];
        const auto &current = path[index];
        const auto routeSteps = current.entryRoute.oriented_steps();
        if (routeSteps.empty()) continue;
        std::vector<directional::authority::SourceEdgeTopologyKey> sourceTopology;
        std::vector<int> sourceEdges;
        sourceTopology.reserve(routeSteps.size());
        sourceEdges.reserve(routeSteps.size());
        bool routeValid = true;
        for (const auto &step : routeSteps) {
          if (step.kind() != directional::authority::TransitionStepKind::Interior ||
              !step.interior().has_value()) {
            routeValid = false;
            break;
          }
          sourceTopology.push_back(step.topology());
          sourceEdges.push_back(static_cast<int>(step.interior()->index()));
        }
        if (!routeValid) continue;
        const int previousVertex = attached_source_vertex(
            mesh, previous.face, previous.endBarycentric);
        const int currentVertex = attached_source_vertex(
            mesh, current.face, current.startBarycentric);
        observations.push_back(
            {{previous.face, current.face, std::move(sourceTopology)},
             current.matching, std::move(sourceEdges),
             previousVertex >= 0 && previousVertex == currentVertex
                 ? previousVertex
                 : -1,
             previous.exitEdge, current.entryEdge});
      }
    }
  }
  return observations;
}

std::vector<SegmentRouteObservation> observations_for_route(
    const directional::TriMesh &mesh,
    const directional::geometry::SurfaceCellNetwork &network,
    const SegmentRouteKey &key) {
  std::vector<SegmentRouteObservation> matches;
  for (const auto &observation : segment_route_observations(mesh, network)) {
    if (observation.key == key) matches.push_back(observation);
  }
  return matches;
}

using SegmentRouteSemanticSnapshot =
    std::tuple<int, int, std::vector<directional::authority::SourceEdgeTopologyKey>, int, std::vector<int>,
               int, int, int>;

std::vector<SegmentRouteSemanticSnapshot> segment_route_semantic_snapshot(
    const directional::TriMesh &mesh,
    const directional::geometry::SurfaceCellNetwork &network) {
  std::vector<SegmentRouteSemanticSnapshot> snapshot;
  for (const auto &observation : segment_route_observations(mesh, network)) {
    snapshot.emplace_back(
        observation.key.previousFace, observation.key.currentFace,
        observation.key.sourceTopology, observation.matching,
        observation.sourceEdges, observation.sourceVertex,
        observation.previousExitEdge,
        observation.currentEntryEdge);
  }
  std::sort(snapshot.begin(), snapshot.end());
  return snapshot;
}

struct SegmentRouteFixture {
  directional::TriMesh mesh;
  std::vector<int> branchLabels;
  directional::fields::CrossFieldResult authoritativeField;
  SegmentRouteKey forwardRoute;
  SegmentRouteKey reverseRoute;
  std::vector<int> forwardCompactEdges;
  std::vector<int> reverseCompactEdges;
};

SegmentRouteFixture make_segment_route_fixture() {
  SegmentRouteFixture fixture;
  fixture.mesh = make_vertex_fan_plane_mesh();
  fixture.branchLabels.assign(
      static_cast<std::size_t>(fixture.mesh.F.rows()), 0);
  fixture.branchLabels[3] = 1;
  fixture.branchLabels[10] = 3;
  fixture.authoritativeField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          fixture.mesh, relabeled_xy_raw_field(fixture.branchLabels));

  fixture.forwardRoute = {2, 10, {test_source_edge_topology(1, 7),
                                  test_source_edge_topology(6, 7)}};
  fixture.reverseRoute = {10, 2, {test_source_edge_topology(6, 7),
                                  test_source_edge_topology(1, 7)}};
  // Independent lexicographic enumeration of the fixture's 29 interior
  // source edges assigns (1,7) -> 2 and (6,7) -> 9.
  fixture.forwardCompactEdges = {2, 9};
  fixture.reverseCompactEdges = {9, 2};
  return fixture;
}

directional::geometry::SurfaceCellNetwork build_segment_route_network(
    const SegmentRouteFixture &fixture,
    const directional::fields::CrossFieldResult &crossField) {
  const Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(fixture.mesh.V.rows(), 0.25);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(
      static_cast<std::size_t>(fixture.mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(
      static_cast<std::size_t>(fixture.mesh.F.rows()), 0);
  // Legacy compact matching omits edge records, but checked A4 still requires
  // a source-bound atlas. Construct independent A2/A3 from the original full
  // fixture field; do not repair or fabricate the supplied tracing metadata.
  const auto sourceAuthority =
      directional::geometry::surface_cell_tracing_detail::
          build_source_topology_regions(fixture.mesh.F, options);
  if (!sourceAuthority) {
    throw std::runtime_error("segment-route fixture source A2 unavailable");
  }
  auto sourceAtlas = directional::authority::FieldTransportAtlas::make(
      fixture.mesh, *sourceAuthority, options.hardFeatureEdges,
      fixture.authoritativeField);
  if (!sourceAtlas) {
    throw std::runtime_error("segment-route fixture source A3 unavailable");
  }
  options.fieldTransportAtlas = &sourceAtlas.value();
  return directional::geometry::build_surface_cell_network(
      fixture.mesh.V, fixture.mesh.F, crossField, targetSize, options);
}

const directional::fields::CrossFieldEdgeTransition *transition_for_edge(
    const directional::fields::CrossFieldResult &crossField,
    const directional::authority::SourceEdgeTopologyKey &topology) {
  const auto found = std::find_if(
      crossField.edgeTransitions.begin(), crossField.edgeTransitions.end(),
      [&](const auto &transition) {
        return test_source_edge_topology(
                   transition.sourceVertex0, transition.sourceVertex1) ==
               topology;
      });
  return found == crossField.edgeTransitions.end() ? nullptr : &*found;
}

directional::fields::CrossFieldEdgeTransition *transition_for_edge(
    directional::fields::CrossFieldResult &crossField,
    const directional::authority::SourceEdgeTopologyKey &topology) {
  const auto found = std::find_if(
      crossField.edgeTransitions.begin(), crossField.edgeTransitions.end(),
      [&](const auto &transition) {
        return test_source_edge_topology(
                   transition.sourceVertex0, transition.sourceVertex1) ==
               topology;
      });
  return found == crossField.edgeTransitions.end() ? nullptr : &*found;
}

int directed_matching(
    const directional::fields::CrossFieldEdgeTransition &transition,
    const int sourceFace, const int targetFace) {
  if (transition.firstFace == sourceFace &&
      transition.secondFace == targetFace) {
    return transition.matching;
  }
  if (transition.firstFace == targetFace &&
      transition.secondFace == sourceFace) {
    return -transition.matching;
  }
  return 0;
}

directional::fields::CrossFieldResult make_legacy_segment_route_field(
    const SegmentRouteFixture &fixture) {
  auto legacy = fixture.authoritativeField;
  legacy.edgeTransitions.clear();

  std::map<directional::authority::SourceEdgeTopologyKey, std::array<int, 2>> incidence;
  for (int face = 0; face < fixture.mesh.F.rows(); ++face) {
    for (int corner = 0; corner < 3; ++corner) {
      const auto topology =
          test_source_edge_topology(
              fixture.mesh.F(face, corner),
              fixture.mesh.F(face, (corner + 1) % 3));
      auto [found, inserted] = incidence.try_emplace(
          topology, std::array<int, 2>{face, -1});
      if (!inserted && found->second[0] != face && found->second[1] < 0) {
        found->second[1] = face;
      }
    }
  }

  int interiorCount = 0;
  for (const auto &[topology, faces] : incidence) {
    (void)topology;
    if (faces[0] >= 0 && faces[1] >= 0) ++interiorCount;
  }
  legacy.matching.resize(interiorCount);
  legacy.effort = Eigen::VectorXd::Zero(interiorCount);
  int compact = 0;
  for (const auto &[topology, faces] : incidence) {
    (void)topology;
    if (faces[0] < 0 || faces[1] < 0) continue;
    legacy.matching[compact++] = fixture_quarter_turn(
        fixture.branchLabels[static_cast<std::size_t>(faces[0])] -
        fixture.branchLabels[static_cast<std::size_t>(faces[1])]);
  }
  return legacy;
}

TEST(SurfaceCellSegmentRouteTransportAuthorityMigration,
     MultiStepVertexFanComposesTypedRouteTransport) {
  const SegmentRouteFixture fixture = make_segment_route_fixture();
  const auto *first = transition_for_edge(
      fixture.authoritativeField, fixture.forwardRoute.sourceTopology[0]);
  const auto *second = transition_for_edge(
      fixture.authoritativeField, fixture.forwardRoute.sourceTopology[1]);
  ASSERT_NE(nullptr, first);
  ASSERT_NE(nullptr, second);
  const int firstTurn = fixture_quarter_turn(directed_matching(*first, 2, 3));
  const int secondTurn =
      fixture_quarter_turn(directed_matching(*second, 3, 10));
  EXPECT_EQ(3, firstTurn);
  EXPECT_EQ(2, secondTurn);
  EXPECT_NE(0, firstTurn);
  EXPECT_NE(0, secondTurn);

  const auto network =
      build_segment_route_network(fixture, fixture.authoritativeField);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             network.phaseFront.rejection_reason());
  const auto witnesses =
      observations_for_route(fixture.mesh, network, fixture.forwardRoute);
  ASSERT_FALSE(witnesses.empty())
      << "fixture must execute the exact 2 -> 3 -> 10 vertex-fan route";
  for (const auto &witness : witnesses) {
    EXPECT_EQ(1, witness.matching);
    EXPECT_EQ(7, witness.sourceVertex);
    EXPECT_GE(witness.previousExitEdge, 0);
    EXPECT_GE(witness.currentEntryEdge, 0);
  }
}

TEST(SurfaceCellSegmentRouteTransportAuthorityMigration,
     ReverseObservedRouteUsesExactTransportInverse) {
  const SegmentRouteFixture fixture = make_segment_route_fixture();
  const auto network =
      build_segment_route_network(fixture, fixture.authoritativeField);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition());

  const auto forward =
      observations_for_route(fixture.mesh, network, fixture.forwardRoute);
  const auto reverse =
      observations_for_route(fixture.mesh, network, fixture.reverseRoute);
  ASSERT_FALSE(forward.empty());
  ASSERT_FALSE(reverse.empty());
  for (const auto &observation : forward) {
    EXPECT_EQ(1, observation.matching);
    EXPECT_EQ(7, observation.sourceVertex);
  }
  for (const auto &observation : reverse) {
    EXPECT_EQ(3, observation.matching);
    EXPECT_EQ(7, observation.sourceVertex);
  }
  EXPECT_EQ(0, fixture_quarter_turn(forward.front().matching +
                                    reverse.front().matching));
}

TEST(SurfaceCellSegmentRouteTransportAuthorityMigration,
     EquivalentSignedQuarterTurnsComposeSemantically) {
  const SegmentRouteFixture fixture = make_segment_route_fixture();
  auto equivalent = fixture.authoritativeField;
  auto *first =
      transition_for_edge(equivalent, fixture.forwardRoute.sourceTopology[0]);
  auto *second =
      transition_for_edge(equivalent, fixture.forwardRoute.sourceTopology[1]);
  ASSERT_NE(nullptr, first);
  ASSERT_NE(nullptr, second);
  const int originalFirst = first->matching;
  const int originalSecond = second->matching;
  first->matching += 4;
  second->matching -= 4;
  EXPECT_NE(originalFirst, first->matching);
  EXPECT_NE(originalSecond, second->matching);
  EXPECT_EQ(fixture_quarter_turn(originalFirst),
            fixture_quarter_turn(first->matching));
  EXPECT_EQ(fixture_quarter_turn(originalSecond),
            fixture_quarter_turn(second->matching));

  const auto baseline =
      build_segment_route_network(fixture, fixture.authoritativeField);
  const auto relabeled = build_segment_route_network(fixture, equivalent);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            baseline.phaseFront.disposition());
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            relabeled.phaseFront.disposition());
  EXPECT_EQ(segment_route_semantic_snapshot(fixture.mesh, baseline),
            segment_route_semantic_snapshot(fixture.mesh, relabeled));
  const auto witnesses =
      observations_for_route(fixture.mesh, relabeled, fixture.forwardRoute);
  ASSERT_FALSE(witnesses.empty());
  for (const auto &witness : witnesses) EXPECT_EQ(1, witness.matching);
}

TEST(SurfaceCellSegmentRouteTransportAuthorityMigration,
     RouteTopologyAndCompactTransitionProvenanceRemainUnchanged) {
  const SegmentRouteFixture fixture = make_segment_route_fixture();
  const auto network =
      build_segment_route_network(fixture, fixture.authoritativeField);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition());

  const auto forward =
      observations_for_route(fixture.mesh, network, fixture.forwardRoute);
  const auto reverse =
      observations_for_route(fixture.mesh, network, fixture.reverseRoute);
  ASSERT_FALSE(forward.empty());
  ASSERT_FALSE(reverse.empty());
  for (const auto &observation : forward) {
    EXPECT_EQ(fixture.forwardRoute.sourceTopology,
              observation.key.sourceTopology);
    EXPECT_EQ(fixture.forwardCompactEdges, observation.sourceEdges);
    ASSERT_FALSE(observation.sourceEdges.empty());
    EXPECT_EQ(9, observation.sourceEdges.back());
    EXPECT_EQ(7, observation.sourceVertex);
  }
  for (const auto &observation : reverse) {
    EXPECT_EQ(fixture.reverseRoute.sourceTopology,
              observation.key.sourceTopology);
    EXPECT_EQ(fixture.reverseCompactEdges, observation.sourceEdges);
    ASSERT_FALSE(observation.sourceEdges.empty());
    EXPECT_EQ(2, observation.sourceEdges.back());
    EXPECT_EQ(7, observation.sourceVertex);
  }
}

TEST(SurfaceCellSegmentRouteTransportAuthorityMigration,
     MalformedAuthoritativeStepMetadataFailsClosedWithoutFallback) {
  const SegmentRouteFixture fixture = make_segment_route_fixture();
  const auto baseline =
      build_segment_route_network(fixture, fixture.authoritativeField);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            baseline.phaseFront.disposition());
  ASSERT_FALSE(observations_for_route(fixture.mesh, baseline,
                                      fixture.forwardRoute)
                   .empty());

  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(
      static_cast<std::size_t>(fixture.mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(
      static_cast<std::size_t>(fixture.mesh.F.rows()), 0);
  const auto sourceAuthority =
      directional::geometry::surface_cell_tracing_detail::
          build_source_topology_regions(fixture.mesh.F, options);
  ASSERT_TRUE(sourceAuthority.has_value());
  const auto untamperedAtlas = directional::authority::FieldTransportAtlas::make(
      fixture.mesh, *sourceAuthority, options.hardFeatureEdges,
      fixture.authoritativeField);
  ASSERT_TRUE(untamperedAtlas.has_value());

  const auto tamperedKey = fixture.forwardRoute.sourceTopology[1];
  ASSERT_TRUE(interior_source_edges(fixture.mesh).contains(tamperedKey));
  auto malformed = fixture.authoritativeField;
  auto *transition = transition_for_edge(malformed, tamperedKey);
  ASSERT_NE(nullptr, transition);
  ASSERT_GE(transition->sourceEdge, 0);
  transition->sourceEdge = -1;

  const auto rejectedAtlas = directional::authority::FieldTransportAtlas::make(
      fixture.mesh, *sourceAuthority, options.hardFeatureEdges, malformed);
  ASSERT_FALSE(rejectedAtlas.has_value());
  EXPECT_EQ(directional::authority::FieldAtlasBuildErrorCode::
                NonReciprocalAdjacency,
            rejectedAtlas.error().code);
  EXPECT_EQ(std::make_optional(tamperedKey), rejectedAtlas.error().sourceEdge);
}

TEST(SurfaceCellSegmentRouteTransportAuthorityMigration,
     LegacyMatchingFallbackUsesSameTypedRouteComposition) {
  const SegmentRouteFixture fixture = make_segment_route_fixture();
  const auto legacyField = make_legacy_segment_route_field(fixture);
  ASSERT_TRUE(legacyField.edgeTransitions.empty());
  ASSERT_EQ(29, legacyField.matching.size());
  EXPECT_EQ(3, legacyField.matching[2]);
  EXPECT_EQ(2, legacyField.matching[9]);

  const auto authoritative =
      build_segment_route_network(fixture, fixture.authoritativeField);
  const auto legacy = build_segment_route_network(fixture, legacyField);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            authoritative.phaseFront.disposition());
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            legacy.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             legacy.phaseFront.rejection_reason());
  EXPECT_EQ(segment_route_semantic_snapshot(fixture.mesh, authoritative),
            segment_route_semantic_snapshot(fixture.mesh, legacy));
  const auto forward =
      observations_for_route(fixture.mesh, legacy, fixture.forwardRoute);
  const auto reverse =
      observations_for_route(fixture.mesh, legacy, fixture.reverseRoute);
  ASSERT_FALSE(forward.empty());
  ASSERT_FALSE(reverse.empty());
  for (const auto &observation : forward) EXPECT_EQ(1, observation.matching);
  for (const auto &observation : reverse) EXPECT_EQ(3, observation.matching);
}

// Defined below with the Phase10 source-authority helpers. These row-order
// regressions must enter A4 with an independently reconstructed A2/A3 atlas.
directional::geometry::SurfaceCellNetwork build_phase10_with_source_atlas(
    const directional::TriMesh &mesh,
    const directional::fields::CrossFieldResult &crossField,
    const Eigen::VectorXd &targetSize,
    directional::geometry::SurfaceCellTracingOptions options);

TEST(SurfaceCellsPhase10,
     UniformPhaseFrontTraversesOrderedAuthoritativeSourceVertexFans) {
  const directional::TriMesh mesh = make_vertex_fan_plane_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(mesh.V.rows(), 0.125);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(
      static_cast<std::size_t>(mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);

  const auto network = build_phase10_with_source_atlas(
      mesh, crossField, targetSize, options);

  ASSERT_TRUE(network.phaseFront.is_produced())
      << directional::geometry::surface_phase_front_failure_reason_name(
             network.phaseFront.rejection_reason());
  EXPECT_EQ(8, network.phaseFront.product().gridU());
  EXPECT_EQ(8, network.phaseFront.product().gridV());
  EXPECT_EQ(64U, network.phaseFront.product().cells().size());
  EXPECT_GT(multi_edge_transition_count(network), 0U);
  for (const auto &cell : network.phaseFront.product().cells()) {
    EXPECT_TRUE(cell.orientationValidated);
    for (const auto &path : cell.boundaryPaths) {
      ASSERT_FALSE(path.empty());
      for (const auto &segment : path) {
        for (const auto &step : segment.entryRoute.oriented_steps()) {
          EXPECT_EQ(directional::authority::TransitionStepKind::Interior,
                    step.kind());
          EXPECT_TRUE(step.interior().has_value());
        }
      }
    }
  }
}

TEST(SurfaceCellsPhase10,
     UniformPhaseFrontVertexFanIsInvariantToFaceRowOrdering) {
  const directional::TriMesh forwardMesh = make_vertex_fan_plane_mesh(false);
  const directional::TriMesh reverseMesh = make_vertex_fan_plane_mesh(true);
  const auto forwardField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          forwardMesh, constant_xy_raw_field(forwardMesh.F.rows()));
  const auto reverseField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          reverseMesh, constant_xy_raw_field(reverseMesh.F.rows()));
  Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(forwardMesh.V.rows(), 0.125);
  directional::geometry::SurfaceCellTracingOptions forwardOptions;
  forwardOptions.sourceFaceComponents.assign(
      static_cast<std::size_t>(forwardMesh.F.rows()), 0);
  forwardOptions.sourceFaceSheets.assign(
      static_cast<std::size_t>(forwardMesh.F.rows()), 0);
  directional::geometry::SurfaceCellTracingOptions reverseOptions =
      forwardOptions;

  const auto forward = build_phase10_with_source_atlas(
      forwardMesh, forwardField, targetSize, forwardOptions);
  const auto reverse = build_phase10_with_source_atlas(
      reverseMesh, reverseField, targetSize, reverseOptions);

  ASSERT_TRUE(forward.phaseFront.is_produced());
  ASSERT_TRUE(reverse.phaseFront.is_produced());
  EXPECT_EQ(forward.phaseFront.product().cells().size(), reverse.phaseFront.product().cells().size());
  EXPECT_EQ(forward.phaseFront.product().edges().size(), reverse.phaseFront.product().edges().size());
  EXPECT_EQ(multi_edge_transition_count(forward),
            multi_edge_transition_count(reverse));
}

TEST(SurfaceCellsPhase10,
     UniformPhaseFrontDuplicateTransitionMetadataFailsClosedWithTypedReason) {
  const directional::TriMesh mesh = make_vertex_fan_plane_mesh();
  const auto sourceField = directional::pipeline::finalize_surface_cell_raw_cross_field(
      mesh, constant_xy_raw_field(mesh.F.rows()));
  auto crossField = sourceField;
  ASSERT_FALSE(crossField.edgeTransitions.empty());
  crossField.edgeTransitions.push_back(crossField.edgeTransitions.front());
  Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(mesh.V.rows(), 0.125);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(
      static_cast<std::size_t>(mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);

  const auto sourceAuthority =
      directional::geometry::surface_cell_tracing_detail::
          build_source_topology_regions(mesh.F, options);
  ASSERT_TRUE(sourceAuthority.has_value());
  auto sourceAtlas = directional::authority::FieldTransportAtlas::make(
      mesh, *sourceAuthority, options.hardFeatureEdges, sourceField);
  ASSERT_TRUE(sourceAtlas.has_value());
  options.fieldTransportAtlas = &sourceAtlas.value();

  const auto network = directional::geometry::build_surface_cell_network(
      mesh.V, mesh.F, crossField, targetSize, options);

  EXPECT_FALSE(network.phaseFront.is_produced());
  EXPECT_EQ(directional::geometry::SurfaceCellProducerDisposition::Rejected,
            network.phaseFront.disposition());
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontFailureReason::
                DuplicateTransitionMetadata,
            network.phaseFront.rejection_reason());
  EXPECT_TRUE(network.seeds.empty());
  EXPECT_TRUE(network.traces.empty());
  EXPECT_TRUE(network.proposals.empty());
}

TEST(SurfaceCellsPhase10,
     UniformPhaseFrontReliefGuidanceOnlyBlocksWhenEmbedded) {
  const directional::TriMesh mesh = make_vertex_fan_plane_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  const Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(mesh.V.rows(), 0.125);
  directional::geometry::SurfaceCellTracingOptions guidanceOptions;
  guidanceOptions.sourceFaceComponents.assign(
      static_cast<std::size_t>(mesh.F.rows()), 0);
  guidanceOptions.sourceFaceSheets.assign(
      static_cast<std::size_t>(mesh.F.rows()), 0);
  guidanceOptions.reliefBarrierEdges = interior_source_edges(mesh);
  ASSERT_FALSE(guidanceOptions.reliefBarrierEdges.empty());
  guidanceOptions.reliefBarriersEmbedded = false;

  const auto guidance = build_phase10_with_source_atlas(
      mesh, crossField, targetSize, guidanceOptions);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            guidance.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             guidance.phaseFront.rejection_reason());
  EXPECT_TRUE(guidance.phaseFront.is_produced());
  for (const auto &edge : guidance.phaseFront.product().edges()) {
    EXPECT_GE(edge.filledSide, 0);
    EXPECT_LT(edge.filledSide, 4);
    EXPECT_NE(edge.boundaryKind,
              directional::geometry::SurfaceFrontBoundaryKind::
                  EmbeddedReliefCut);
    if (edge.oppositeEdge < 0) {
      EXPECT_EQ(edge.boundaryKind,
                directional::geometry::SurfaceFrontBoundaryKind::
                    GenuineSourceBoundary);
      EXPECT_TRUE(route_is_all_boundary(edge.route));
    }
  }
  const auto materialized =
      directional::pipeline::build_authoritative_phase_front_mesh(
          mesh.V, mesh.F, guidance.phaseFront.product());
  ASSERT_TRUE(materialized.success) << materialized.failure;
  EXPECT_EQ(materialized.connectedComponents, 1);
  EXPECT_EQ(materialized.boundaryLoopCount, 1);
  EXPECT_EQ(materialized.eulerCharacteristic, 1);
  EXPECT_EQ(materialized.consumedTopologyRegions,
            guidance.phaseFront.product().sourceTopologyRegions().regions().size());

  auto embeddedOptions = guidanceOptions;
  embeddedOptions.reliefBarriersEmbedded = true;
  const auto embedded = build_phase10_with_source_atlas(
      mesh, crossField, targetSize, embeddedOptions);
  EXPECT_EQ(directional::geometry::SurfaceCellProducerDisposition::Rejected,
            embedded.phaseFront.disposition());
  EXPECT_FALSE(embedded.phaseFront.is_produced());
  EXPECT_TRUE(embedded.seeds.empty());
  EXPECT_TRUE(embedded.traces.empty());
  EXPECT_TRUE(embedded.proposals.empty());
  ASSERT_EQ(1U, guidance.phaseFront.product().sourceTopologyRegions().regions().size());
  EXPECT_EQ(nullptr, embedded.phaseFront.produced_product());
  EXPECT_NE(embedded.phaseFront.rejection_reason(),
            directional::geometry::SurfacePhaseFrontFailureReason::None);
}

TEST(SurfaceCellsPhase10,
     UniformPhaseFrontPartitionsDisconnectedCloseSheetsBySourceAuthority) {
  const auto meshPath = directional::tests::benchmark_fixture_path(
      "milestone-g/close_sheets.obj");
  const auto fieldPath = directional::tests::benchmark_fixture_path(
      "milestone-g/close_sheets.rawfield");
  directional::TriMesh mesh;
  ASSERT_TRUE(directional::readOBJ(meshPath.string(), mesh));
  const Eigen::MatrixXd rawField =
      read_rawfield_fixture(fieldPath, mesh.F.rows());
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, rawField);
  const Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(mesh.V.rows(), 0.125);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.resize(static_cast<std::size_t>(mesh.F.rows()));
  options.sourceFaceSheets.resize(static_cast<std::size_t>(mesh.F.rows()));
  for (int face = 0; face < mesh.F.rows(); ++face) {
    const int component = mesh.F(face, 0) < 16 ? 0 : 1;
    options.sourceFaceComponents[static_cast<std::size_t>(face)] = component;
    options.sourceFaceSheets[static_cast<std::size_t>(face)] = component;
  }

  const auto network = build_phase10_with_source_atlas(
      mesh, crossField, targetSize, options);

  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             network.phaseFront.rejection_reason());
  ASSERT_TRUE(network.phaseFront.is_produced());
  EXPECT_EQ(128U, network.phaseFront.product().cells().size());
  using SourceScope = std::pair<directional::authority::SourceComponentId,
                                directional::authority::IsolationSheetId>;
  std::set<SourceScope> sheetKeys;
  for (const auto &cell : network.phaseFront.product().cells()) {
    const auto sheet = phase_front_single_sheet(network.phaseFront, cell);
    ASSERT_TRUE(sheet.has_value());
    sheetKeys.emplace(phase_front_component(network.phaseFront, cell),
                      sheet.value());
  }
  EXPECT_EQ((std::set<SourceScope>{{test_source_component_id(0),
                                    test_isolation_sheet_id(0)},
                                   {test_source_component_id(1),
                                    test_isolation_sheet_id(1)}}),
            sheetKeys);
  for (const auto &edge : network.phaseFront.product().edges()) {
    if (edge.oppositeEdge < 0) {
      continue;
    }
    ASSERT_LT(edge.oppositeEdge,
              static_cast<int>(network.phaseFront.product().edges().size()));
    const auto &opposite = network.phaseFront.product().edges()[
        static_cast<std::size_t>(edge.oppositeEdge)];
    EXPECT_EQ(edge.sourceTopologyRegion, opposite.sourceTopologyRegion);
  }
}

TEST(SurfaceCellsPhase10,
     UniformPhaseFrontCloseSheetsIgnoresFaceRowEnumeration) {
  const auto meshPath = directional::tests::benchmark_fixture_path(
      "milestone-g/close_sheets.obj");
  const auto fieldPath = directional::tests::benchmark_fixture_path(
      "milestone-g/close_sheets.rawfield");
  directional::TriMesh forwardMesh;
  ASSERT_TRUE(directional::readOBJ(meshPath.string(), forwardMesh));
  const Eigen::MatrixXd forwardRaw =
      read_rawfield_fixture(fieldPath, forwardMesh.F.rows());

  Eigen::MatrixXi reversedFaces = forwardMesh.F.colwise().reverse().eval();
  Eigen::MatrixXd reversedRaw = forwardRaw.colwise().reverse().eval();
  directional::TriMesh reverseMesh;
  reverseMesh.set_mesh(forwardMesh.V, reversedFaces);

  const auto build = [](const directional::TriMesh &mesh,
                        const Eigen::MatrixXd &rawField) {
    const auto crossField =
        directional::pipeline::finalize_surface_cell_raw_cross_field(
            mesh, rawField);
    const Eigen::VectorXd targetSize =
        Eigen::VectorXd::Constant(mesh.V.rows(), 0.125);
    directional::geometry::SurfaceCellTracingOptions options;
    options.sourceFaceComponents.resize(
        static_cast<std::size_t>(mesh.F.rows()));
    options.sourceFaceSheets.resize(static_cast<std::size_t>(mesh.F.rows()));
    for (int face = 0; face < mesh.F.rows(); ++face) {
      const int component = mesh.F(face, 0) < 16 ? 0 : 1;
      options.sourceFaceComponents[static_cast<std::size_t>(face)] = component;
      options.sourceFaceSheets[static_cast<std::size_t>(face)] = component;
    }
    return build_phase10_with_source_atlas(
        mesh, crossField, targetSize, options);
  };

  const auto forward = build(forwardMesh, forwardRaw);
  const auto reverse = build(reverseMesh, reversedRaw);

  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            forward.phaseFront.disposition());
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            reverse.phaseFront.disposition());
  EXPECT_EQ(forward.phaseFront.product().cells().size(), reverse.phaseFront.product().cells().size());
  EXPECT_EQ(forward.phaseFront.product().edges().size(), reverse.phaseFront.product().edges().size());
  EXPECT_EQ(forward.phaseFront.product().events().size(), reverse.phaseFront.product().events().size());
}

TEST(SurfaceCellsPhase10,
     PeriodicPhaseFrontDerivesAnnulusFromSourceTopology) {
  const auto meshPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.obj");
  const auto fieldPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.rawfield");
  directional::TriMesh mesh;
  ASSERT_TRUE(directional::readOBJ(meshPath.string(), mesh));
  const Eigen::MatrixXd rawField = read_rawfield_fixture(fieldPath, mesh.F.rows());
  const auto crossField = directional::pipeline::finalize_surface_cell_raw_cross_field(
      mesh, rawField);
  const Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(mesh.V.rows(), 0.25);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);

  const auto network = build_phase10_with_source_atlas(
      mesh, crossField, targetSize, options);

  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             network.phaseFront.rejection_reason());
  ASSERT_TRUE(!network.phaseFront.product().periodicHolonomies().empty());
  EXPECT_EQ(directional::authority::QuarterTurn{},
            network.phaseFront.product().periodicHolonomies().front().action().rotation);
  EXPECT_EQ(network.phaseFront.product().gridU(),
            network.phaseFront.product().periodicHolonomies().front().action().shift.x);
  EXPECT_EQ(0, network.phaseFront.product().periodicHolonomies().front().action().shift.y);
  EXPECT_GT(network.phaseFront.product().gridU(), 2);
  EXPECT_GT(network.phaseFront.product().gridV(), 0);
  EXPECT_EQ(static_cast<std::size_t>(network.phaseFront.product().gridU() *
                                     network.phaseFront.product().gridV()),
            network.phaseFront.product().cells().size());
  EXPECT_TRUE(route_is_all_interior(
      network.phaseFront.product().periodicHolonomies().front().route()));
  EXPECT_FALSE(network.phaseFront.product().periodicHolonomies().front().cutRoute().empty());
  int periodicEdgeCount = 0;
  for (const auto &edge : network.phaseFront.product().edges()) {
    EXPECT_GE(edge.filledSide, 0);
    EXPECT_LT(edge.filledSide, 4);
    if (edge.boundaryKind ==
        directional::geometry::SurfaceFrontBoundaryKind::PeriodicCut) {
      ++periodicEdgeCount;
      ASSERT_TRUE(edge.periodicRelation.has_value());
      const auto owner = std::find_if(
          network.phaseFront.product().periodicHolonomies().begin(),
          network.phaseFront.product().periodicHolonomies().end(),
          [&](const auto &relation) {
            return relation.id() == *edge.periodicRelation;
          });
      ASSERT_NE(network.phaseFront.product().periodicHolonomies().end(), owner);
      EXPECT_EQ(edge.sourceTopologyRegion, owner->sourceTopologyRegion());
      EXPECT_GE(edge.oppositeEdge, 0);
      EXPECT_FALSE(edge.route.empty());
    }
  }
  EXPECT_GT(periodicEdgeCount, 0);
  const auto materialized =
      directional::pipeline::build_authoritative_phase_front_mesh(
          mesh.V, mesh.F, network.phaseFront.product());
  ASSERT_TRUE(materialized.success) << materialized.failure;
  EXPECT_EQ(materialized.connectedComponents, 1);
  EXPECT_EQ(materialized.boundaryLoopCount, 2);
  EXPECT_EQ(materialized.eulerCharacteristic, 0);
  EXPECT_EQ(materialized.consumedPeriodicHolonomies,
            network.phaseFront.product().periodicHolonomies().size());
}

TEST(SurfaceCellsPhase10,
     PeriodicPhaseFrontCutAndHolonomyIgnoreFaceRowEnumeration) {
  const auto meshPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.obj");
  const auto fieldPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.rawfield");
  directional::TriMesh forwardMesh;
  ASSERT_TRUE(directional::readOBJ(meshPath.string(), forwardMesh));
  const Eigen::MatrixXd forwardRaw =
      read_rawfield_fixture(fieldPath, forwardMesh.F.rows());
  Eigen::MatrixXi reversedFaces = forwardMesh.F.colwise().reverse().eval();
  Eigen::MatrixXd reversedRaw = forwardRaw.colwise().reverse().eval();
  directional::TriMesh reverseMesh;
  reverseMesh.set_mesh(forwardMesh.V, reversedFaces);

  const auto build = [](const directional::TriMesh &mesh,
                        const Eigen::MatrixXd &rawField) {
    const auto crossField =
        directional::pipeline::finalize_surface_cell_raw_cross_field(mesh,
                                                                      rawField);
    const Eigen::VectorXd targetSize =
        Eigen::VectorXd::Constant(mesh.V.rows(), 0.25);
    directional::geometry::SurfaceCellTracingOptions options;
    options.sourceFaceComponents.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
    options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
    return build_phase10_with_source_atlas(
        mesh, crossField, targetSize, options);
  };

  const auto forward = build(forwardMesh, forwardRaw);
  const auto reverse = build(reverseMesh, reversedRaw);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            forward.phaseFront.disposition());
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            reverse.phaseFront.disposition());
  EXPECT_EQ(forward.phaseFront.product().gridU(), reverse.phaseFront.product().gridU());
  EXPECT_EQ(forward.phaseFront.product().gridV(), reverse.phaseFront.product().gridV());
  EXPECT_EQ(forward.phaseFront.product().periodicHolonomies().front().action(),
            reverse.phaseFront.product().periodicHolonomies().front().action());
  const auto expectCanonicalCompactRoute = [](
      const directional::TriMesh &mesh, const std::vector<int> &sourceEdges,
      const std::vector<directional::authority::SourceEdgeTopologyKey> &sourceTopology) {
    ASSERT_EQ(sourceEdges.size(), sourceTopology.size());
    const auto sourceIncidence = directional::geometry::
        surface_cell_tracing_detail::edge_faces(mesh.F);
    const auto sourceWide = directional::geometry::
        surface_cell_tracing_detail::edge_matching_indices(sourceIncidence);
    for (std::size_t route = 0; route < sourceTopology.size(); ++route) {
      const auto expected = sourceWide.find(sourceTopology[route]);
      ASSERT_NE(expected, sourceWide.end());
      EXPECT_EQ(expected->second, sourceEdges[route]);
    }
  };
  const auto &forwardHolonomy = forward.phaseFront.product().periodicHolonomies().front();
  const auto &reverseHolonomy = reverse.phaseFront.product().periodicHolonomies().front();
  EXPECT_EQ(forwardHolonomy.route(), reverseHolonomy.route());
  EXPECT_EQ(forwardHolonomy.cutRoute(), reverseHolonomy.cutRoute());
  expectCanonicalCompactRoute(forwardMesh,
                              route_transition_ids(forwardHolonomy.route()),
                              route_topology(forwardHolonomy.route()));
  expectCanonicalCompactRoute(reverseMesh,
                              route_transition_ids(reverseHolonomy.route()),
                              route_topology(reverseHolonomy.route()));
  expectCanonicalCompactRoute(forwardMesh,
                              route_transition_ids(forwardHolonomy.cutRoute()),
                              route_topology(forwardHolonomy.cutRoute()));
  expectCanonicalCompactRoute(reverseMesh,
                              route_transition_ids(reverseHolonomy.cutRoute()),
                              route_topology(reverseHolonomy.cutRoute()));
}

TEST(SurfaceCellsPhase10,
     PeriodicPhaseFrontRetainsCanonicalBoundaryStripBreakpoints) {
  const auto meshPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.obj");
  const auto fieldPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.rawfield");
  directional::TriMesh mesh;
  ASSERT_TRUE(directional::readOBJ(meshPath.string(), mesh));
  const Eigen::MatrixXd rawField = read_rawfield_fixture(fieldPath, mesh.F.rows());
  const auto crossField = directional::pipeline::finalize_surface_cell_raw_cross_field(
      mesh, rawField);
  const Eigen::VectorXd targetSize = Eigen::VectorXd::Constant(mesh.V.rows(), 0.25);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  const auto network = build_phase10_with_source_atlas(
      mesh, crossField, targetSize, options);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition());

  std::set<int> sourceBoundaryVertices;
  for (int edge = 0; edge < mesh.EV.rows(); ++edge) {
    if (mesh.EF(edge, 0) >= 0 && mesh.EF(edge, 1) >= 0) {
      continue;
    }
    sourceBoundaryVertices.insert(mesh.EV(edge, 0));
    sourceBoundaryVertices.insert(mesh.EV(edge, 1));
  }
  ASSERT_FALSE(sourceBoundaryVertices.empty());

  std::set<int> phaseBoundaryVertices;
  for (const auto &cell : network.phaseFront.product().cells()) {
    for (int corner = 0; corner < 4; ++corner) {
      const auto &state = cell.lattice[static_cast<std::size_t>(corner)];
      if (state.latticeCoordinate.y != 0 &&
          state.latticeCoordinate.y != network.phaseFront.product().gridV()) {
        continue;
      }
      const auto &point = cell.corners[static_cast<std::size_t>(corner)];
      ASSERT_GE(point.face, 0);
      ASSERT_LT(point.face, mesh.F.rows());
      int sourceCorner = -1;
      for (int coordinate = 0; coordinate < 3; ++coordinate) {
        if (std::abs(point.barycentric[coordinate] - 1.0) <= 1.0e-10) {
          sourceCorner = coordinate;
          break;
        }
      }
      if (sourceCorner >= 0) {
        phaseBoundaryVertices.insert(mesh.F(point.face, sourceCorner));
      }
    }
  }
  EXPECT_EQ(sourceBoundaryVertices, phaseBoundaryVertices);
}

TEST(SurfaceCellsPhase10,
     PeriodicPhaseFrontCanonicalizesSourceSimplexEndpoints) {
  const auto meshPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.obj");
  const auto fieldPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.rawfield");
  directional::TriMesh mesh;
  ASSERT_TRUE(directional::readOBJ(meshPath.string(), mesh));
  const Eigen::MatrixXd rawField = read_rawfield_fixture(fieldPath, mesh.F.rows());
  const auto crossField = directional::pipeline::finalize_surface_cell_raw_cross_field(
      mesh, rawField);
  const Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(mesh.V.rows(), 0.25);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  const auto network = build_phase10_with_source_atlas(
      mesh, crossField, targetSize, options);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             network.phaseFront.rejection_reason());

  const auto segmentPoint = [&mesh](
      const directional::geometry::SurfaceTraceSegment &segment,
      const bool end) -> Eigen::RowVector3d {
    const Eigen::RowVector3d barycentric =
        end ? segment.endBarycentric : segment.startBarycentric;
    Eigen::RowVector3d point = Eigen::RowVector3d::Zero();
    for (int coordinate = 0; coordinate < 3; ++coordinate) {
      point += barycentric[coordinate] *
               Eigen::RowVector3d(mesh.V.row(mesh.F(segment.face, coordinate)));
    }
    return point;
  };

  int exactSourceVertexEndpoints = 0;
  for (const auto &cell : network.phaseFront.product().cells()) {
    for (int side = 0; side < 4; ++side) {
      const auto &path = cell.boundaryPaths[static_cast<std::size_t>(side)];
      ASSERT_FALSE(path.empty());
      for (const auto &segment : path) {
        ASSERT_GE(segment.face, 0);
        ASSERT_LT(segment.face, mesh.F.rows());
        const std::array<Eigen::RowVector3d, 2> endpointBarycentrics{
            segment.startBarycentric, segment.endBarycentric};
        for (const Eigen::RowVector3d &barycentric : endpointBarycentrics) {
          EXPECT_TRUE(barycentric.allFinite());
          EXPECT_NEAR(1.0, barycentric.sum(), 1.0e-14);
          for (int coordinate = 0; coordinate < 3; ++coordinate) {
            EXPECT_GE(barycentric[coordinate], 0.0);
            EXPECT_LE(barycentric[coordinate], 1.0);
          }
          int dominant = -1;
          for (int coordinate = 0; coordinate < 3; ++coordinate) {
            if (barycentric[coordinate] >= 1.0 - 1.0e-10) {
              dominant = coordinate;
              break;
            }
          }
          if (dominant >= 0) {
            EXPECT_DOUBLE_EQ(1.0, barycentric[dominant]);
            for (int coordinate = 0; coordinate < 3; ++coordinate) {
              if (coordinate != dominant) {
                EXPECT_DOUBLE_EQ(0.0, barycentric[coordinate]);
              }
            }
            ++exactSourceVertexEndpoints;
          }
        }
        EXPECT_GT((segmentPoint(segment, true) - segmentPoint(segment, false)).norm(),
                  1.0e-14)
            << "tolerance-only periodic chart segments must not be emitted";
      }

      const auto &next =
          cell.boundaryPaths[static_cast<std::size_t>((side + 1) % 4)];
      ASSERT_FALSE(next.empty());
      EXPECT_NEAR(0.0,
                  (segmentPoint(path.back(), true) -
                   segmentPoint(next.front(), false))
                      .norm(),
                  1.0e-12)
          << "adjacent periodic sides must share the exact source breakpoint";
    }
    EXPECT_EQ(directional::geometry::CellRejectionReason::Accepted,
              directional::geometry::surface_cell_tracing_detail::
                  validate_closed_boundary_paths(mesh.V, mesh.F, cell.corners,
                                                 cell.boundaryPaths, 1.0e-7));
  }
  EXPECT_GT(exactSourceVertexEndpoints, 0);
}

TEST(SurfaceCellsPhase10,
     PeriodicChartEndpointCanonicalizationKeepsGenuineOverlapRejected) {
  using directional::geometry::surface_cell_tracing_detail::
      segments_intersect_beyond_shared_endpoint_2d;
  const Eigen::Vector2d a(0.0, 0.0);
  const Eigen::Vector2d b(1.0, 0.0);
  const Eigen::Vector2d c(1.0, 0.0);
  const Eigen::Vector2d d(2.0, 0.0);
  const Eigen::Vector2d overlap(0.5, 0.0);

  EXPECT_FALSE(segments_intersect_beyond_shared_endpoint_2d(a, b, c, d));
  EXPECT_TRUE(segments_intersect_beyond_shared_endpoint_2d(a, b, c, overlap));
}

TEST(SurfaceCellsPhase10,
     PeriodicPhaseFrontUsesFieldAuthoritativeAdjacentRingCorrespondence) {
  const auto meshPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.obj");
  const auto fieldPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.rawfield");
  directional::TriMesh mesh;
  ASSERT_TRUE(directional::readOBJ(meshPath.string(), mesh));
  const Eigen::MatrixXd rawField = read_rawfield_fixture(fieldPath, mesh.F.rows());
  const auto crossField = directional::pipeline::finalize_surface_cell_raw_cross_field(
      mesh, rawField);
  Eigen::MatrixXd faceAxisX;
  Eigen::MatrixXd faceAxisY;
  directional::geometry::cross_field_axes(crossField, faceAxisX, faceAxisY);
  const Eigen::VectorXd targetSize = Eigen::VectorXd::Constant(mesh.V.rows(), 0.25);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  const auto network = build_phase10_with_source_atlas(
      mesh, crossField, targetSize, options);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             network.phaseFront.rejection_reason());

  const auto faceNormal = [&](const int face) -> Eigen::RowVector3d {
    const Eigen::RowVector3d edge01 =
        mesh.V.row(mesh.F(face, 1)) - mesh.V.row(mesh.F(face, 0));
    const Eigen::RowVector3d edge02 =
        mesh.V.row(mesh.F(face, 2)) - mesh.V.row(mesh.F(face, 0));
    Eigen::RowVector3d normal = edge01.cross(edge02);
    const double norm = normal.norm();
    if (norm > 0.0) return Eigen::RowVector3d(normal / norm);
    return Eigen::RowVector3d(0.0, 0.0, 0.0);
  };
  const auto tangent = [&](Eigen::RowVector3d direction,
                           const int face) -> Eigen::RowVector3d {
    const Eigen::RowVector3d normal = faceNormal(face);
    direction -= direction.dot(normal) * normal;
    const double norm = direction.norm();
    if (norm > 0.0) return Eigen::RowVector3d(direction / norm);
    return Eigen::RowVector3d(0.0, 0.0, 0.0);
  };
  const auto segmentPoint = [&mesh](
      const directional::geometry::SurfaceTraceSegment &segment,
      const Eigen::RowVector3d &barycentric) -> Eigen::RowVector3d {
    Eigen::RowVector3d point = Eigen::RowVector3d::Zero();
    for (int coordinate = 0; coordinate < 3; ++coordinate) {
      point += barycentric[coordinate] *
          Eigen::RowVector3d(mesh.V.row(mesh.F(segment.face, coordinate)));
    }
    return point;
  };

  int observedVSegments = 0;
  for (const auto &cell : network.phaseFront.product().cells()) {
    for (const auto &path : cell.boundaryPaths) {
      for (const auto &segment : path) {
        if (segment.family != 1) continue;
        ASSERT_GE(segment.face, 0);
        ASSERT_LT(segment.face, mesh.F.rows());
        const Eigen::RowVector3d start = segment.startBarycentric;
        const Eigen::RowVector3d end = segment.endBarycentric;
        ASSERT_TRUE(start.allFinite());
        ASSERT_TRUE(end.allFinite());
        EXPECT_NEAR(1.0, start.sum(), 1.0e-12);
        EXPECT_NEAR(1.0, end.sum(), 1.0e-12);
        for (int coordinate = 0; coordinate < 3; ++coordinate) {
          EXPECT_GE(start[coordinate], -1.0e-12);
          EXPECT_LE(start[coordinate], 1.0 + 1.0e-12);
          EXPECT_GE(end[coordinate], -1.0e-12);
          EXPECT_LE(end[coordinate], 1.0 + 1.0e-12);
        }

        const Eigen::RowVector3d sourceDirection =
            segmentPoint(segment, end) - segmentPoint(segment, start);
        if (sourceDirection.norm() <= 1.0e-14) continue;
        const Eigen::RowVector3d segmentDirection =
            tangent(sourceDirection, segment.face);
        const Eigen::RowVector3d authoritativeV =
            tangent(faceAxisY.row(segment.face), segment.face);
        ASSERT_GT(segmentDirection.squaredNorm(), 0.0);
        ASSERT_GT(authoritativeV.squaredNorm(), 0.0);
        EXPECT_NEAR(1.0, std::abs(segmentDirection.dot(authoritativeV)), 1.0e-10)
            << "source-attached phase-front V path segments must consume the "
               "axial field family independent of target subdivision";
        ++observedVSegments;
      }
    }
  }
  EXPECT_GT(observedVSegments, 0)
      << "field-authoritative correspondence requires a nonempty V-family "
         "source-attached path witness";
}

TEST(SurfaceCellsPhase10,
     PeriodicPhaseFrontFieldAmbiguousRingCorrespondenceFailsClosed) {
  const auto meshPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.obj");
  directional::TriMesh mesh;
  ASSERT_TRUE(directional::readOBJ(meshPath.string(), mesh));

  // Every cylinder source triangle contains one same-height ring edge and two
  // upward inter-ring edges: the axial edge and the strip diagonal.  Define a
  // synthetic 4-RoSy whose V family is their exact tangent bisector.  Both
  // topology-compatible ring bijections are then genuinely field-equivalent,
  // so production must reject ambiguity rather than recover the old
  // lexicographic source-vertex tie-break.
  Eigen::MatrixXd faceAxisX(mesh.F.rows(), 3);
  Eigen::MatrixXd faceAxisY(mesh.F.rows(), 3);
  for (int face = 0; face < mesh.F.rows(); ++face) {
    const Eigen::RowVector3d p0 = mesh.V.row(mesh.F(face, 0));
    const Eigen::RowVector3d p1 = mesh.V.row(mesh.F(face, 1));
    const Eigen::RowVector3d p2 = mesh.V.row(mesh.F(face, 2));
    Eigen::RowVector3d normal = (p1 - p0).cross(p2 - p0);
    ASSERT_GT(normal.norm(), 0.0);
    normal.normalize();

    std::vector<Eigen::RowVector3d> rising;
    for (const auto &edgeVertices :
         {std::pair<int, int>{mesh.F(face, 0), mesh.F(face, 1)},
          std::pair<int, int>{mesh.F(face, 1), mesh.F(face, 2)},
          std::pair<int, int>{mesh.F(face, 2), mesh.F(face, 0)}}) {
      Eigen::RowVector3d direction =
          mesh.V.row(edgeVertices.second) - mesh.V.row(edgeVertices.first);
      if (std::abs(direction.z()) <= 1.0e-12) continue;
      if (direction.z() < 0.0) direction *= -1.0;
      direction -= direction.dot(normal) * normal;
      ASSERT_GT(direction.norm(), 0.0);
      rising.push_back(direction.normalized());
    }
    ASSERT_EQ(2U, rising.size());
    if (rising[0].dot(rising[1]) < 0.0) rising[1] *= -1.0;
    Eigen::RowVector3d vAxis = rising[0] + rising[1];
    ASSERT_GT(vAxis.norm(), 0.0);
    vAxis.normalize();
    Eigen::RowVector3d uAxis = normal.cross(vAxis);
    ASSERT_GT(uAxis.norm(), 0.0);
    uAxis.normalize();
    faceAxisX.row(face) = uAxis;
    faceAxisY.row(face) = vAxis;
  }

  const Eigen::VectorXd targetSize = Eigen::VectorXd::Constant(mesh.V.rows(), 0.25);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  // Build independent source-matched A2/A3 from the original ambiguous
  // field; do not let absent atlas authority mask the ring ambiguity.
  Eigen::MatrixXd sourceRaw(mesh.F.rows(), 12);
  for (int face = 0; face < mesh.F.rows(); ++face) {
    const Eigen::RowVector3d x = faceAxisX.row(face);
    const Eigen::RowVector3d y = faceAxisY.row(face);
    sourceRaw.row(face) << x, y, -x, -y;
  }
  const auto sourceField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(mesh, sourceRaw);
  const auto sourceAuthority = directional::geometry::surface_cell_tracing_detail::
      build_source_topology_regions(mesh.F, options);
  ASSERT_TRUE(sourceAuthority.has_value());
  auto sourceAtlas = directional::authority::FieldTransportAtlas::make(
      mesh, *sourceAuthority, options.hardFeatureEdges, sourceField);
  ASSERT_TRUE(sourceAtlas.has_value());
  options.fieldTransportAtlas = &sourceAtlas.value();

  const auto network = directional::geometry::build_surface_cell_network(
      mesh.V, mesh.F, faceAxisX, faceAxisY, targetSize, options);
  EXPECT_EQ(directional::geometry::SurfaceCellProducerDisposition::Rejected,
            network.phaseFront.disposition());
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontFailureReason::
                AmbiguousPeriodicRingCorrespondence,
            network.phaseFront.rejection_reason())
      << directional::geometry::surface_phase_front_failure_reason_name(
             network.phaseFront.rejection_reason());
  EXPECT_TRUE(network.seeds.empty());
  EXPECT_TRUE(network.traces.empty());
  EXPECT_TRUE(network.proposals.empty());
}

TEST(SurfaceCellsPhase10,
     PeriodicPhaseFrontPairsArtificialCutWithoutExteriorSeam) {
  const auto meshPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.obj");
  const auto fieldPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.rawfield");
  directional::TriMesh mesh;
  ASSERT_TRUE(directional::readOBJ(meshPath.string(), mesh));
  const Eigen::MatrixXd rawField = read_rawfield_fixture(fieldPath, mesh.F.rows());
  const auto crossField = directional::pipeline::finalize_surface_cell_raw_cross_field(
      mesh, rawField);
  const Eigen::VectorXd targetSize = Eigen::VectorXd::Constant(mesh.V.rows(), 0.25);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  const auto network = build_phase10_with_source_atlas(
      mesh, crossField, targetSize, options);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition());

  int periodicMergeCount = 0;
  for (const auto &event : network.phaseFront.product().events()) {
    if (event.kind == directional::geometry::SurfaceFrontEventKind::PeriodicFrontMerge) {
      ++periodicMergeCount;
    }
  }
  EXPECT_EQ(network.phaseFront.product().gridV(), periodicMergeCount);
  for (const auto &edge : network.phaseFront.product().edges()) {
    const std::int64_t fromU = edge.fromLattice.latticeCoordinate.x;
    const std::int64_t toU = edge.toLattice.latticeCoordinate.x;
    const bool cutEdge = edge.family == 1 &&
        ((fromU == 0 && toU == 0) ||
         (fromU == network.phaseFront.product().gridU() &&
          toU == network.phaseFront.product().gridU()));
    if (cutEdge) {
      EXPECT_FALSE(edge.exterior);
      EXPECT_GE(edge.oppositeEdge, 0);
    }
  }
}

struct CurvedDiskFixture {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
  Eigen::MatrixXd faceAxisX;
  Eigen::MatrixXd faceAxisY;
  Eigen::VectorXd targetSize;
  directional::geometry::SurfaceCellTracingOptions options;
  std::shared_ptr<const directional::authority::FieldTransportAtlas> atlas;
};

Eigen::MatrixXd curved_disk_raw_field(const CurvedDiskFixture &fixture);
void bind_curved_disk_atlas(CurvedDiskFixture &fixture);

CurvedDiskFixture make_curved_disk_fixture(const bool reverseFaceRows = false) {
  CurvedDiskFixture fixture;
  fixture.vertices.resize(9, 3);
  for (int y = 0; y < 3; ++y) {
    for (int x = 0; x < 3; ++x) {
      const int vertex = y * 3 + x;
      const double px = 0.5 * static_cast<double>(x);
      const double py = 0.5 * static_cast<double>(y);
      const double pz = (x == 1 && y == 1) ? 0.22 : 0.0;
      fixture.vertices.row(vertex) << px, py, pz;
    }
  }
  fixture.faces.resize(8, 3);
  int face = 0;
  for (int y = 0; y < 2; ++y) {
    for (int x = 0; x < 2; ++x) {
      const int a = y * 3 + x;
      const int b = a + 1;
      const int c = a + 3;
      const int d = c + 1;
      fixture.faces.row(face++) << a, b, d;
      fixture.faces.row(face++) << a, d, c;
    }
  }
  if (reverseFaceRows) {
    fixture.faces = fixture.faces.colwise().reverse().eval();
  }

  fixture.faceAxisX.resize(fixture.faces.rows(), 3);
  fixture.faceAxisY.resize(fixture.faces.rows(), 3);
  for (int currentFace = 0; currentFace < fixture.faces.rows(); ++currentFace) {
    const Eigen::RowVector3d a =
        fixture.vertices.row(fixture.faces(currentFace, 0));
    const Eigen::RowVector3d b =
        fixture.vertices.row(fixture.faces(currentFace, 1));
    const Eigen::RowVector3d c =
        fixture.vertices.row(fixture.faces(currentFace, 2));
    Eigen::RowVector3d normal = (b - a).cross(c - a);
    normal.normalize();
    Eigen::RowVector3d axisX(1.0, 0.0, 0.0);
    axisX -= axisX.dot(normal) * normal;
    axisX.normalize();
    Eigen::RowVector3d axisY = normal.cross(axisX);
    axisY.normalize();
    fixture.faceAxisX.row(currentFace) = axisX;
    fixture.faceAxisY.row(currentFace) = axisY;
  }
  fixture.targetSize = Eigen::VectorXd::Constant(fixture.vertices.rows(), 0.25);
  fixture.options.sourceFaceComponents.assign(
      static_cast<std::size_t>(fixture.faces.rows()), 0);
  fixture.options.sourceFaceSheets.assign(
      static_cast<std::size_t>(fixture.faces.rows()), 0);
  const auto add_boundary = [&](const int a, const int b) {
    fixture.options.hardFeatureEdges.insert(
        test_source_edge_topology(a, b));
  };
  for (int x = 0; x < 2; ++x) {
    add_boundary(x, x + 1);
    add_boundary(6 + x, 6 + x + 1);
  }
  for (int y = 0; y < 2; ++y) {
    add_boundary(y * 3, (y + 1) * 3);
    add_boundary(y * 3 + 2, (y + 1) * 3 + 2);
  }
  // These source-boundary edges are intentionally Hard: Boundary-kind rails
  // validate as boundary rails, but do not project hard-feature closed chains.
  // The checked A4 product requires the latter for hardFeatureEdges.
  directional::TriMesh source;
  source.set_mesh(fixture.vertices, fixture.faces);
  directional::geometry::AdaptiveFeatureMap features;
  directional::geometry::AdaptiveFeatureCurve boundary;
  boundary.id = 0;
  boundary.component = 0;
  boundary.closed = true;
  boundary.vertices = {0, 1, 2, 5, 8, 7, 6, 3, 0};
  for (std::size_t i = 0; i + 1 < boundary.vertices.size(); ++i) {
    const int a = boundary.vertices[i];
    const int b = boundary.vertices[i + 1];
    directional::geometry::AdaptiveFeatureEdge edge;
    edge.vertices = {a, b};
    edge.edgeClass = directional::geometry::AdaptiveFeatureClass::Hard;
    edge.component = 0;
    edge.curve = boundary.id;
    for (int f = 0; f < fixture.faces.rows(); ++f) {
      bool hasA = false;
      bool hasB = false;
      for (int c = 0; c < 3; ++c) {
        hasA |= fixture.faces(f, c) == a;
        hasB |= fixture.faces(f, c) == b;
      }
      if (hasA && hasB) edge.incidentFaces.push_back(f);
    }
    if (edge.incidentFaces.size() != 1U) {
      throw std::runtime_error("Curved-disk rail must be a source-boundary edge");
    }
    boundary.edges.push_back(static_cast<int>(features.edges.size()));
    features.edges.push_back(std::move(edge));
  }
  features.curves.push_back(std::move(boundary));
  const auto built = directional::pipeline::build_authoritative_surface_cell_rails(
      source, features);
  if (!built.is_produced() || built.product().rails.size() != 1U ||
      !built.product().rails.front().closed) {
    throw std::runtime_error("Curved-disk boundary rail production failed");
  }
  fixture.options.authoritativeRails = built.product().rails;
  const auto provenance = directional::pipeline::hard_rail_source_provenance_from_rails(
      fixture.options.authoritativeRails,
      static_cast<std::size_t>(fixture.vertices.rows()));
  if (!provenance || provenance->closedChains.empty() ||
      directional::pipeline::hard_feature_edge_keys_from_rails(
          fixture.options.authoritativeRails,
          static_cast<std::size_t>(fixture.vertices.rows())) !=
          fixture.options.hardFeatureEdges) {
    throw std::runtime_error("Curved-disk hard rail provenance is incomplete");
  }
  fixture.options.hardRailTerminalContacts = provenance->terminalContacts;
  fixture.options.hardRailClosedChains = provenance->closedChains;
  fixture.options.hardRailOpenChains = provenance->openChains;
  bind_curved_disk_atlas(fixture);
  return fixture;
}

std::string curved_disk_factory_rejection_detail(
    const directional::geometry::SurfacePhaseFrontResult &front) {
  std::ostringstream detail;
  detail << directional::geometry::surface_phase_front_failure_reason_name(
      front.rejection_reason());
  if (const auto *failure = front.rejection()) {
    if (failure->publishedProductError) {
      detail << " publishedProductError="
             << static_cast<int>(*failure->publishedProductError);
    }
    if (failure->publishedProductSourceAuthorityDetail) {
      detail << " publishedProductSourceAuthorityDetail="
             << static_cast<int>(*failure->publishedProductSourceAuthorityDetail);
    }
  }
  return detail.str();
}

Eigen::MatrixXd curved_disk_raw_field(const CurvedDiskFixture &fixture) {
  Eigen::MatrixXd raw(fixture.faces.rows(), 12);
  for (int face = 0; face < fixture.faces.rows(); ++face) {
    const Eigen::RowVector3d x = fixture.faceAxisX.row(face);
    const Eigen::RowVector3d y = fixture.faceAxisY.row(face);
    raw.row(face) << x, y, -x, -y;
  }
  return raw;
}

// Produce A3 from the original fixture mesh and field, independently of
// all copied or tampered A4 product certificates.
void bind_curved_disk_atlas(CurvedDiskFixture &fixture) {
  directional::TriMesh mesh;
  mesh.set_mesh(fixture.vertices, fixture.faces);
  const auto authority = directional::geometry::surface_cell_tracing_detail::
      build_source_topology_regions(fixture.faces, fixture.options);
  if (!authority) throw std::runtime_error("Curved-disk source authority unavailable");
  const auto field = directional::pipeline::finalize_surface_cell_raw_cross_field(
      mesh, curved_disk_raw_field(fixture));
  auto atlas = directional::authority::FieldTransportAtlas::make(
      mesh, *authority, fixture.options.hardFeatureEdges, field);
  if (!atlas) throw std::runtime_error("Curved-disk A3 atlas unavailable");
  fixture.atlas = std::make_shared<const directional::authority::FieldTransportAtlas>(
      std::move(atlas.value()));
  fixture.options.fieldTransportAtlas = fixture.atlas.get();
}

// Reconstruct from the complete immutable source/A3 receipt so a bounded-disk
// mutation is rejected for its intended reason, not earlier for missing A2b
// hard-feature, terminal-contact, or conformity authority.
directional::geometry::SurfacePhaseFrontProduct::ConstructionResult
rebuild_curved_disk_phase_front(
    const CurvedDiskFixture &fixture,
    const directional::geometry::SurfacePhaseFrontProduct &product,
    std::vector<directional::geometry::SurfaceBoundedDiskBoundaryPhase> phases) {
  return directional::geometry::SurfacePhaseFrontProduct::make(
      product.gridU(), product.gridV(), product.sourceTopologyRegions(),
      fixture.faces, static_cast<std::size_t>(fixture.vertices.rows()),
      fixture.options.fieldTransportAtlas,
      product.isolationSeamTransportCertificates(), product.periodicHolonomies(),
      std::move(phases), product.edges(), product.events(), product.cells(),
      product.conformityPlanReceipt(), product.hardFeatureEdges(),
      product.sourceFaceBranchRotations(), product.hardRailFieldTransitions(),
      product.hardRailRouteCertificates(), product.hardRailTerminalContacts(),
      product.hardRailClosedChains(), product.hardRailOpenChains());
}

struct PhaseFrontGeometrySignature {
  std::uint64_t geometryHash = 1469598103934665603ULL;
  std::vector<std::pair<directional::authority::SourceComponentId,
                        std::optional<directional::authority::IsolationSheetId>>>
      sourceScopes;

  auto operator<=>(const PhaseFrontGeometrySignature &) const = default;
};

PhaseFrontGeometrySignature phase_front_geometry_hash(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const directional::geometry::SurfaceCellNetwork &network) {
  PhaseFrontGeometrySignature signature;
  const auto consume = [&](const long long value, std::uint64_t &state) {
    state ^= static_cast<std::uint64_t>(value);
    state *= 1099511628211ULL;
  };
  for (const auto &cell : network.phaseFront.product().cells()) {
    signature.sourceScopes.emplace_back(
        phase_front_component(network.phaseFront, cell),
        phase_front_single_sheet(network.phaseFront, cell));
    consume(cell.lattice[0].latticeCoordinate.x, signature.geometryHash);
    consume(cell.lattice[0].latticeCoordinate.y, signature.geometryHash);
    for (const auto &corner : cell.corners) {
      const Eigen::RowVector3d position =
          directional::geometry::surface_cell_tracing_detail::point_position(
              vertices, faces, corner);
      for (int coordinate = 0; coordinate < 3; ++coordinate) {
        consume(static_cast<long long>(
                    std::llround(position[coordinate] * 1.0e12)),
                signature.geometryHash);
      }
    }
  }
  return signature;
}

PhaseFrontGeometrySignature curved_disk_phase_front_geometry_hash(
    const CurvedDiskFixture &fixture,
    const directional::geometry::SurfaceCellNetwork &network) {
  return phase_front_geometry_hash(fixture.vertices, fixture.faces, network);
}

CurvedDiskFixture make_curved_disk_with_adjacent_source_sheet(
    const bool reverseDiskFaceRows = false,
    const bool distinctSourceSheets = true) {
  CurvedDiskFixture fixture = make_curved_disk_fixture(reverseDiskFaceRows);
  const int diskFaceCount = static_cast<int>(fixture.faces.rows());
  const auto sharedEdge =
      test_source_edge_topology(0, 1);
  fixture.options.hardFeatureEdges.erase(sharedEdge);

  fixture.vertices.conservativeResize(11, 3);
  fixture.vertices.row(9) << 0.0, -0.5, 0.0;
  fixture.vertices.row(10) << 0.5, -0.5, 0.0;
  fixture.faces.conservativeResize(diskFaceCount + 2, 3);
  fixture.faces.row(diskFaceCount) << 9, 10, 1;
  fixture.faces.row(diskFaceCount + 1) << 9, 1, 0;

  fixture.faceAxisX.conservativeResize(fixture.faces.rows(), 3);
  fixture.faceAxisY.conservativeResize(fixture.faces.rows(), 3);
  for (int face = diskFaceCount; face < fixture.faces.rows(); ++face) {
    const Eigen::RowVector3d a =
        fixture.vertices.row(fixture.faces(face, 0));
    const Eigen::RowVector3d b =
        fixture.vertices.row(fixture.faces(face, 1));
    const Eigen::RowVector3d c =
        fixture.vertices.row(fixture.faces(face, 2));
    Eigen::RowVector3d normal = (b - a).cross(c - a);
    normal.normalize();
    Eigen::RowVector3d axisX(1.0, 0.0, 0.0);
    axisX -= axisX.dot(normal) * normal;
    axisX.normalize();
    Eigen::RowVector3d axisY = normal.cross(axisX);
    axisY.normalize();
    fixture.faceAxisX.row(face) = axisX;
    fixture.faceAxisY.row(face) = axisY;
  }

  fixture.targetSize = Eigen::VectorXd::Constant(fixture.vertices.rows(), 0.25);
  fixture.options.sourceFaceComponents.resize(
      static_cast<std::size_t>(fixture.faces.rows()), 0);
  fixture.options.sourceFaceSheets.resize(
      static_cast<std::size_t>(fixture.faces.rows()), 0);
  const int adjacentSheet = distinctSourceSheets ? 1 : 0;
  for (int face = diskFaceCount; face < fixture.faces.rows(); ++face) {
    fixture.options.sourceFaceComponents[static_cast<std::size_t>(face)] = 0;
    fixture.options.sourceFaceSheets[static_cast<std::size_t>(face)] =
        adjacentSheet;
  }
  bind_curved_disk_atlas(fixture);
  return fixture;
}


struct TopologyRegionFixture {
  Eigen::MatrixXi faces;
  directional::geometry::SurfaceCellTracingOptions options;
};

TopologyRegionFixture make_split_isolation_annulus_fixture(
    const bool reverseFaceRows = false) {
  TopologyRegionFixture fixture;
  fixture.faces.resize(8, 3);
  fixture.faces << 0, 1, 5,
                   0, 5, 4,
                   1, 2, 6,
                   1, 6, 5,
                   2, 3, 7,
                   2, 7, 6,
                   3, 0, 4,
                   3, 4, 7;
  std::vector<int> sheets{0, 0, 0, 0, 1, 1, 1, 1};
  if (reverseFaceRows) {
    fixture.faces = fixture.faces.colwise().reverse().eval();
    std::reverse(sheets.begin(), sheets.end());
  }
  fixture.options.sourceFaceComponents.assign(8U, 0);
  fixture.options.sourceFaceSheets = std::move(sheets);
  return fixture;
}

CurvedDiskFixture make_polygonal_curved_disk_fixture(
    const bool reverseFaceRows = false) {
  CurvedDiskFixture fixture;
  fixture.vertices.resize(6, 3);
  fixture.vertices << 0.0, 0.0, 0.00,
                      1.0, 0.0, 0.02,
                      1.0, 0.5, 0.03,
                      0.5, 0.5, 0.02,
                      0.5, 1.0, 0.01,
                      0.0, 1.0, 0.02;
  fixture.faces.resize(4, 3);
  fixture.faces << 0, 1, 3,
                   1, 2, 3,
                   0, 3, 5,
                   3, 4, 5;
  if (reverseFaceRows) {
    fixture.faces = fixture.faces.colwise().reverse().eval();
  }

  fixture.faceAxisX.resize(fixture.faces.rows(), 3);
  fixture.faceAxisY.resize(fixture.faces.rows(), 3);
  for (int face = 0; face < fixture.faces.rows(); ++face) {
    const Eigen::RowVector3d a = fixture.vertices.row(fixture.faces(face, 0));
    const Eigen::RowVector3d b = fixture.vertices.row(fixture.faces(face, 1));
    const Eigen::RowVector3d c = fixture.vertices.row(fixture.faces(face, 2));
    Eigen::RowVector3d normal = (b - a).cross(c - a);
    normal.normalize();
    Eigen::RowVector3d axisX(1.0, 0.0, 0.0);
    axisX -= axisX.dot(normal) * normal;
    axisX.normalize();
    Eigen::RowVector3d axisY = normal.cross(axisX);
    axisY.normalize();
    fixture.faceAxisX.row(face) = axisX;
    fixture.faceAxisY.row(face) = axisY;
  }
  fixture.targetSize = Eigen::VectorXd::Constant(fixture.vertices.rows(), 0.25);
  fixture.options.sourceFaceComponents.assign(
      static_cast<std::size_t>(fixture.faces.rows()), 0);
  fixture.options.sourceFaceSheets.assign(
      static_cast<std::size_t>(fixture.faces.rows()), 0);
  for (const auto edge : std::array<std::array<int, 2>, 6>{{
           {{0, 1}}, {{1, 2}}, {{2, 3}},
           {{3, 4}}, {{4, 5}}, {{5, 0}}}}) {
    fixture.options.hardFeatureEdges.insert(
        test_source_edge_topology(edge[0], edge[1]));
  }
  bind_curved_disk_atlas(fixture);
  return fixture;
}

CurvedDiskFixture make_invalid_boundary_turn_disk_fixture() {
  CurvedDiskFixture fixture;
  fixture.vertices.resize(4, 3);
  fixture.vertices << 0.0, 0.0, 0.00,
                      1.0, 0.0, 0.02,
                      0.1, 0.2, 0.03,
                      0.0, 1.0, 0.01;
  fixture.faces.resize(2, 3);
  fixture.faces << 0, 1, 2,
                   0, 2, 3;
  fixture.faceAxisX.resize(fixture.faces.rows(), 3);
  fixture.faceAxisY.resize(fixture.faces.rows(), 3);
  for (int face = 0; face < fixture.faces.rows(); ++face) {
    const Eigen::RowVector3d a = fixture.vertices.row(fixture.faces(face, 0));
    const Eigen::RowVector3d b = fixture.vertices.row(fixture.faces(face, 1));
    const Eigen::RowVector3d c = fixture.vertices.row(fixture.faces(face, 2));
    Eigen::RowVector3d normal = (b - a).cross(c - a);
    normal.normalize();
    Eigen::RowVector3d axisX(1.0, 0.0, 0.0);
    axisX -= axisX.dot(normal) * normal;
    axisX.normalize();
    Eigen::RowVector3d axisY = normal.cross(axisX);
    axisY.normalize();
    fixture.faceAxisX.row(face) = axisX;
    fixture.faceAxisY.row(face) = axisY;
  }
  fixture.targetSize = Eigen::VectorXd::Constant(fixture.vertices.rows(), 0.25);
  fixture.options.sourceFaceComponents.assign(
      static_cast<std::size_t>(fixture.faces.rows()), 0);
  fixture.options.sourceFaceSheets.assign(
      static_cast<std::size_t>(fixture.faces.rows()), 0);
  for (const auto edge : std::array<std::array<int, 2>, 4>{{
           {{0, 1}}, {{1, 2}}, {{2, 3}}, {{3, 0}}}}) {
    fixture.options.hardFeatureEdges.insert(
        test_source_edge_topology(edge[0], edge[1]));
  }
  // Give the invalid-turn negative a real source-owned A3 so it cannot
  // pass from an earlier missing-atlas rejection.
  bind_curved_disk_atlas(fixture);
  return fixture;
}

TEST(SurfaceCellsPhase10,
     ExistingRectangularCurvedDiskRetainsExactBoundaryPhaseFastPath) {
  const CurvedDiskFixture fixture = make_curved_disk_fixture();
  const auto network = directional::geometry::build_surface_cell_network(
      fixture.vertices, fixture.faces, fixture.faceAxisX, fixture.faceAxisY,
      fixture.targetSize, fixture.options);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             network.phaseFront.rejection_reason());
  ASSERT_NE(nullptr, network.phaseFront.produced_product());
  ASSERT_EQ(1U, network.phaseFront.product().boundedDiskBoundaryPhases().size());
  const auto &phase = network.phaseFront.product().boundedDiskBoundaryPhases().front();
  EXPECT_TRUE(phase.rectangular);
  EXPECT_TRUE(phase.polygonClosed);
  EXPECT_TRUE(phase.chartConstructed);
  EXPECT_EQ(4, phase.signedQuarterTurnSum);
  ASSERT_EQ(4U, phase.runs.size());
  EXPECT_NE(0U, phase.structuralHash);
  for (const auto &run : phase.runs) {
    EXPECT_EQ(1, run.signedQuarterTurnToNext);
    EXPECT_GT(run.intrinsicLength, 0.0);
    EXPECT_FALSE(run.sourceEdgeTopology.empty());
  }
}

TEST(SurfaceCellsPhase10,
     PolygonalCurvedDiskRejectsWithoutPublishingPartialPhase) {
  const CurvedDiskFixture fixture = make_polygonal_curved_disk_fixture();
  const auto network = directional::geometry::build_surface_cell_network(
      fixture.vertices, fixture.faces, fixture.faceAxisX, fixture.faceAxisY,
      fixture.targetSize, fixture.options);

  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Rejected,
            network.phaseFront.disposition());
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontFailureReason::
                InvalidBoundedDiskFrontPairing,
            network.phaseFront.rejection_reason())
      << directional::geometry::surface_phase_front_failure_reason_name(
             network.phaseFront.rejection_reason());
  ASSERT_NE(nullptr, network.phaseFront.rejection());
  EXPECT_EQ(-1, network.phaseFront.rejection()->cell);
  EXPECT_EQ(-1, network.phaseFront.rejection()->side);
  EXPECT_EQ(nullptr, network.phaseFront.produced_product())
      << "rejected producer outcomes must not expose partial phase authority";
}

TEST(SurfaceCellsPhase10,
     PolygonalCurvedDiskInvalidCyclicFieldTurnFailsClosed) {
  const CurvedDiskFixture fixture = make_invalid_boundary_turn_disk_fixture();
  const auto network = directional::geometry::build_surface_cell_network(
      fixture.vertices, fixture.faces, fixture.faceAxisX, fixture.faceAxisY,
      fixture.targetSize, fixture.options);

  EXPECT_EQ(directional::geometry::SurfaceCellProducerDisposition::Rejected,
            network.phaseFront.disposition());
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontFailureReason::
                InvalidBoundedDiskBoundaryTurn,
            network.phaseFront.rejection_reason())
      << directional::geometry::surface_phase_front_failure_reason_name(
             network.phaseFront.rejection_reason());
  EXPECT_EQ(nullptr, network.phaseFront.produced_product());
}

TEST(SurfaceCellsPhase10,
     PolygonalCurvedDiskRejectionIsInvariantToFaceRowEnumeration) {
  const CurvedDiskFixture forward = make_polygonal_curved_disk_fixture(false);
  const CurvedDiskFixture reversed = make_polygonal_curved_disk_fixture(true);
  const auto forwardNetwork = directional::geometry::build_surface_cell_network(
      forward.vertices, forward.faces, forward.faceAxisX, forward.faceAxisY,
      forward.targetSize, forward.options);
  const auto reversedNetwork = directional::geometry::build_surface_cell_network(
      reversed.vertices, reversed.faces, reversed.faceAxisX, reversed.faceAxisY,
      reversed.targetSize, reversed.options);

  EXPECT_EQ(directional::geometry::SurfaceCellProducerDisposition::Rejected,
            forwardNetwork.phaseFront.disposition());
  EXPECT_EQ(directional::geometry::SurfaceCellProducerDisposition::Rejected,
            reversedNetwork.phaseFront.disposition());
  EXPECT_EQ(forwardNetwork.phaseFront.rejection_reason(),
            reversedNetwork.phaseFront.rejection_reason());
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontFailureReason::
                InvalidBoundedDiskFrontPairing,
            forwardNetwork.phaseFront.rejection_reason());
  ASSERT_NE(nullptr, forwardNetwork.phaseFront.rejection());
  EXPECT_EQ(-1, forwardNetwork.phaseFront.rejection()->cell);
  EXPECT_EQ(-1, forwardNetwork.phaseFront.rejection()->side);
  ASSERT_NE(nullptr, reversedNetwork.phaseFront.rejection());
  EXPECT_EQ(-1, reversedNetwork.phaseFront.rejection()->cell);
  EXPECT_EQ(-1, reversedNetwork.phaseFront.rejection()->side);
  EXPECT_EQ(nullptr, forwardNetwork.phaseFront.produced_product());
  EXPECT_EQ(nullptr, reversedNetwork.phaseFront.produced_product());
}

TEST(SurfaceCellsPhase10,
     ExactAdjacentCrossSheetEdgeIsInternalTopologyRegionIsolationSeam) {
  const CurvedDiskFixture fixture =
      make_curved_disk_with_adjacent_source_sheet(false, true);
  const auto sharedEdge =
      test_source_edge_topology(0, 1);
  ASSERT_EQ(0U, fixture.options.hardFeatureEdges.count(sharedEdge));

  const auto fullIncident =
      directional::geometry::surface_cell_tracing_detail::edge_faces(fixture.faces);
  const auto found = fullIncident.find(sharedEdge);
  ASSERT_NE(fullIncident.end(), found);
  ASSERT_GE(found->second[0], 0);
  ASSERT_GE(found->second[1], 0);
  const auto topology =
      directional::geometry::surface_cell_tracing_detail::
          build_source_topology_regions(fixture.faces, fixture.options);
  ASSERT_TRUE(topology.has_value());
  directional::geometry::SurfaceCellTracingOptions typedOptions = fixture.options;
  typedOptions.sourceFaceComponents.clear();
  typedOptions.sourceFaceSheets.clear();
  typedOptions.sourceAuthority = &*topology;
  ASSERT_FALSE(directional::geometry::surface_cell_tracing_detail::
                   source_faces_compatible(typedOptions, found->second[0],
                                           found->second[1]));
  ASSERT_EQ(1U, topology->regions().size());
  const auto &region = topology->regions().front();
  EXPECT_EQ(1, region.euler_characteristic());
  EXPECT_EQ(1, region.boundary_loop_count());
  ASSERT_EQ(2U, topology_region_sheets(region).size());
  const auto firstVertex = directional::authority::SourceVertexId::from_index(
      0, static_cast<std::size_t>(fixture.vertices.rows()));
  const auto secondVertex = directional::authority::SourceVertexId::from_index(
      1, static_cast<std::size_t>(fixture.vertices.rows()));
  ASSERT_TRUE(firstVertex);
  ASSERT_TRUE(secondVertex);
  const auto typedSharedEdge = directional::authority::SourceEdgeTopologyKey::make(
      firstVertex.value(), secondVertex.value());
  ASSERT_TRUE(typedSharedEdge);
  EXPECT_TRUE(std::binary_search(region.isolation_seams().begin(),
                                 region.isolation_seams().end(),
                                 typedSharedEdge.value()));
  EXPECT_FALSE(
      directional::geometry::surface_cell_tracing_detail::
          source_edge_is_authoritative_local_boundary(
              typedOptions, static_cast<int>(fixture.faces.rows()), found->second[0],
              found->second, sharedEdge));
}

TEST(SurfaceCellsPhase10,
     SameSheetInternalEdgeIsNeitherBoundaryNorIsolationSeam) {
  const CurvedDiskFixture fixture =
      make_curved_disk_with_adjacent_source_sheet(false, false);
  const auto sharedEdge =
      test_source_edge_topology(0, 1);
  const auto fullIncident =
      directional::geometry::surface_cell_tracing_detail::edge_faces(fixture.faces);
  const auto found = fullIncident.find(sharedEdge);
  ASSERT_NE(fullIncident.end(), found);
  ASSERT_GE(found->second[0], 0);
  ASSERT_GE(found->second[1], 0);
  const auto topology =
      directional::geometry::surface_cell_tracing_detail::
          build_source_topology_regions(fixture.faces, fixture.options);
  ASSERT_TRUE(topology.has_value());
  directional::geometry::SurfaceCellTracingOptions typedOptions = fixture.options;
  typedOptions.sourceFaceComponents.clear();
  typedOptions.sourceFaceSheets.clear();
  typedOptions.sourceAuthority = &*topology;
  ASSERT_TRUE(directional::geometry::surface_cell_tracing_detail::
                  source_faces_compatible(typedOptions, found->second[0],
                                          found->second[1]));
  ASSERT_EQ(1U, topology->regions().size());
  EXPECT_FALSE(
      directional::geometry::surface_cell_tracing_detail::
          source_edge_is_authoritative_local_boundary(
              typedOptions, static_cast<int>(fixture.faces.rows()), found->second[0],
              found->second, sharedEdge));
}

TEST(SurfaceCellsPhase10,
     TopologyRegionIsolationSeamIsInvariantToFaceRowEnumeration) {
  const CurvedDiskFixture forward =
      make_curved_disk_with_adjacent_source_sheet(false, true);
  const CurvedDiskFixture reversed =
      make_curved_disk_with_adjacent_source_sheet(true, true);
  const auto forwardTopology =
      directional::geometry::surface_cell_tracing_detail::
          build_source_topology_regions(forward.faces, forward.options);
  const auto reversedTopology =
      directional::geometry::surface_cell_tracing_detail::
          build_source_topology_regions(reversed.faces, reversed.options);
  ASSERT_TRUE(forwardTopology.has_value());
  ASSERT_TRUE(reversedTopology.has_value());
  ASSERT_EQ(1U, forwardTopology->regions().size());
  ASSERT_EQ(1U, reversedTopology->regions().size());
  const auto &a = forwardTopology->regions().front();
  const auto &b = reversedTopology->regions().front();
  EXPECT_EQ(a.euler_characteristic(), b.euler_characteristic());
  EXPECT_EQ(a.boundary_loop_count(), b.boundary_loop_count());
  EXPECT_EQ(topology_region_sheets(a), topology_region_sheets(b));
  EXPECT_EQ(a.boundary_edges(), b.boundary_edges());
  EXPECT_EQ(a.isolation_seams(), b.isolation_seams());
  EXPECT_EQ(directional::geometry::surface_topology_region_hash(a),
            directional::geometry::surface_topology_region_hash(b));
}

TEST(SurfaceCellsPhase10,
     ClassifierSplitAnnulusRemainsOneSourceTopologyRegion) {
  const TopologyRegionFixture fixture = make_split_isolation_annulus_fixture();
  const auto topology =
      directional::geometry::surface_cell_tracing_detail::
          build_source_topology_regions(fixture.faces, fixture.options);
  ASSERT_TRUE(topology.has_value());
  ASSERT_EQ(1U, topology->regions().size());
  const auto &region = topology->regions().front();
  EXPECT_EQ(0, region.euler_characteristic());
  EXPECT_EQ(2, region.boundary_loop_count());
  ASSERT_EQ(2U, topology_region_sheets(region).size());
  EXPECT_FALSE(region.isolation_seams().empty());
  EXPECT_NE(0U, directional::geometry::surface_topology_region_hash(region));
}

TEST(SurfaceCellsPhase10,
     ClassifierSplitAnnulusTopologyRegionIsRowOrderInvariant) {
  const TopologyRegionFixture forward = make_split_isolation_annulus_fixture(false);
  const TopologyRegionFixture reversed = make_split_isolation_annulus_fixture(true);
  const auto a = directional::geometry::surface_cell_tracing_detail::
      build_source_topology_regions(forward.faces, forward.options);
  const auto b = directional::geometry::surface_cell_tracing_detail::
      build_source_topology_regions(reversed.faces, reversed.options);
  ASSERT_TRUE(a.has_value());
  ASSERT_TRUE(b.has_value());
  ASSERT_EQ(1U, a->regions().size());
  ASSERT_EQ(1U, b->regions().size());
  EXPECT_EQ(a->regions().front().euler_characteristic(),
            b->regions().front().euler_characteristic());
  EXPECT_EQ(a->regions().front().boundary_loop_count(),
            b->regions().front().boundary_loop_count());
  EXPECT_EQ(a->regions().front().boundary_edges(),
            b->regions().front().boundary_edges());
  EXPECT_EQ(a->regions().front().isolation_seams(),
            b->regions().front().isolation_seams());
  EXPECT_EQ(directional::geometry::surface_topology_region_hash(
                a->regions().front()),
            directional::geometry::surface_topology_region_hash(
                b->regions().front()));
}

TEST(SurfaceCellsPhase10,
     HardFeatureCannotBeReinterpretedAsInternalIsolationSeam) {
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2,
           0, 2, 3;
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents = {0, 0};
  options.sourceFaceSheets = {0, 1};
  const auto sharedEdge =
      test_source_edge_topology(0, 2);
  options.hardFeatureEdges.insert(sharedEdge);
  const auto topology = directional::geometry::surface_cell_tracing_detail::
      build_source_topology_regions(faces, options);
  ASSERT_TRUE(topology.has_value());
  ASSERT_EQ(2U, topology->regions().size());
}

TEST(SurfaceCellsPhase10,
     HardRailRegionCopiesPairReciprocallyBeforeQuotientMaterialization) {
  Eigen::MatrixXd vertices(6, 3);
  vertices << 0.0, 0.0, 0.0,
              1.0, 0.0, 0.0,
              2.0, 0.0, 0.0,
              0.0, 1.0, 0.0,
              1.0, 1.0, 0.0,
              2.0, 1.0, 0.0;
  Eigen::MatrixXi faces(4, 3);
  faces << 0, 1, 4,
           0, 4, 3,
           1, 2, 5,
           1, 5, 4;
  directional::TriMesh mesh;
  mesh.set_mesh(vertices, faces);
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(faces.rows()));
  directional::geometry::SurfaceCellTracingOptions options;
  options.defaultTargetSize = 0.5;
  options.sourceFaceComponents.assign(static_cast<std::size_t>(faces.rows()),
                                      0);
  options.sourceFaceSheets.assign(static_cast<std::size_t>(faces.rows()), 0);
  options.hardFeatureEdges.insert(
      test_source_edge_topology(1, 4));
  const Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(vertices.rows(), 0.5);

  const auto network = build_phase10_with_source_atlas(
      mesh, crossField, targetSize, options);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             network.phaseFront.rejection_reason());
  ASSERT_EQ(2U, network.phaseFront.product().sourceTopologyRegions().regions().size());
  int hardEdges = 0;
  int hardMerges = 0;
  for (const auto &edge : network.phaseFront.product().edges()) {
    if (edge.boundaryKind !=
        directional::geometry::SurfaceFrontBoundaryKind::HardRail) {
      continue;
    }
    ++hardEdges;
    ASSERT_GE(edge.oppositeEdge, 0);
    EXPECT_FALSE(edge.exterior);
    EXPECT_TRUE(route_is_all_interior(edge.route));
    const auto &opposite = network.phaseFront.product().edges()[static_cast<std::size_t>(
        edge.oppositeEdge)];
    EXPECT_EQ(opposite.oppositeEdge,
              static_cast<int>(&edge - network.phaseFront.product().edges().data()));
    EXPECT_NE(edge.sourceTopologyRegion, opposite.sourceTopologyRegion);
  }
  for (const auto &event : network.phaseFront.product().events()) {
    hardMerges += event.kind ==
                      directional::geometry::SurfaceFrontEventKind::
                          HardRailMerge
                      ? 1
                      : 0;
  }
  EXPECT_GT(hardEdges, 0);
  EXPECT_EQ(hardEdges, hardMerges * 2);

  const auto materialized =
      directional::pipeline::build_authoritative_phase_front_mesh(
          vertices, faces, network.phaseFront.product());
  ASSERT_TRUE(materialized.success) << materialized.failure;
  EXPECT_EQ(materialized.connectedComponents, 1);
  EXPECT_EQ(materialized.boundaryLoopCount, 1);
  EXPECT_EQ(materialized.eulerCharacteristic, 1);
  EXPECT_EQ(materialized.consumedTopologyRegions, 2U);
}

TEST(SurfaceCellsPhase10,
     SourceDisconnectedCloseSheetsRemainSeparateTopologyRegions) {
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2,
           3, 4, 5;
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents = {0, 1};
  options.sourceFaceSheets = {0, 1};
  const auto topology = directional::geometry::surface_cell_tracing_detail::
      build_source_topology_regions(faces, options);
  ASSERT_TRUE(topology.has_value());
  ASSERT_EQ(2U, topology->regions().size());
  const auto firstRow = directional::authority::SourceFaceId::from_index(
      0, topology->face_count());
  const auto secondRow = directional::authority::SourceFaceId::from_index(
      1, topology->face_count());
  ASSERT_TRUE(firstRow);
  ASSERT_TRUE(secondRow);
  EXPECT_NE(topology->region_for_row(firstRow.value()),
            topology->region_for_row(secondRow.value()));
}

TEST(SurfaceCellsPhase10,
     ExactReciprocalTransportCrossesSourceAdjacentIsolationSeam) {
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0,
              1.0, 0.0, 0.0,
              1.0, 1.0, 0.0,
              0.0, 1.0, 0.0;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2,
           0, 2, 3;
  Eigen::MatrixXd raw(2, 12);
  for (int face = 0; face < 2; ++face) {
    raw.row(face) << 1.0, 0.0, 0.0,
                     0.0, 1.0, 0.0,
                    -1.0, 0.0, 0.0,
                     0.0,-1.0, 0.0;
  }
  directional::TriMesh mesh;
  mesh.set_mesh(vertices, faces);
  auto crossField = directional::pipeline::finalize_surface_cell_raw_cross_field(
      mesh, raw);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents = {0, 0};
  options.sourceFaceSheets = {0, 1};
  const Eigen::VectorXd targetSize = Eigen::VectorXd::Constant(4, 0.5);
  const auto network = build_phase10_with_source_atlas(
      mesh, crossField, targetSize, options);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             network.phaseFront.rejection_reason());
  ASSERT_EQ(1U, network.phaseFront.product().sourceTopologyRegions().regions().size());
  EXPECT_FALSE(network.phaseFront.product().sourceTopologyRegions().regions().front()
                   .isolation_seams().empty());
  ASSERT_EQ(1U,
            network.phaseFront.product().isolationSeamTransportCertificates().size());
  const auto &certificate =
      network.phaseFront.product().isolationSeamTransportCertificates().front();
  EXPECT_EQ(network.phaseFront.product().sourceTopologyRegions().regions().front().id(),
            certificate.region());
  EXPECT_EQ(network.phaseFront.product().sourceTopologyRegions().regions().front()
                .isolation_seams().front(),
            certificate.seam());
  EXPECT_LT(certificate.transition().index(),
            static_cast<std::size_t>(crossField.matching.size()));
  EXPECT_NE(certificate.firstSheet(), certificate.secondSheet());
  EXPECT_EQ(certificate.forward().inverse(), certificate.reverse());
  EXPECT_NE(0U, directional::geometry::surface_cell_tracing_detail::
                    isolation_seam_transport_certificate_hash(certificate));
  bool sawCrossSheetScope = false;
  for (const auto &cell : network.phaseFront.product().cells()) {
    sawCrossSheetScope |=
        topology_region_sheets(phase_front_region(network.phaseFront, cell)).size() > 1U;
    EXPECT_EQ(network.phaseFront.product().sourceTopologyRegions().regions().front().id(),
              cell.sourceTopologyRegion);
  }
  EXPECT_TRUE(sawCrossSheetScope);
  const auto materialized =
      directional::pipeline::build_authoritative_phase_front_mesh(
          vertices, faces, network.phaseFront.product());
  ASSERT_TRUE(materialized.success) << materialized.failure;
  EXPECT_EQ(network.phaseFront.product().isolationSeamTransportCertificates().size(),
            materialized.consumedInternalIsolationSeams);
  EXPECT_EQ(network.phaseFront.product().sourceTopologyRegions().regions().size(),
            materialized.consumedTopologyRegions);
  EXPECT_EQ(1, materialized.connectedComponents);
  EXPECT_EQ(1, materialized.boundaryLoopCount);
  EXPECT_EQ(1, materialized.eulerCharacteristic);
}

TEST(SurfaceCellsPhase10,
     NonReciprocalSourceAdjacentIsolationSeamFailsClosed) {
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0,
              1.0, 0.0, 0.0,
              1.0, 1.0, 0.0,
              0.0, 1.0, 0.0;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2,
           0, 2, 3;
  Eigen::MatrixXd raw(2, 12);
  for (int face = 0; face < 2; ++face) {
    raw.row(face) << 1.0, 0.0, 0.0,
                     0.0, 1.0, 0.0,
                    -1.0, 0.0, 0.0,
                     0.0,-1.0, 0.0;
  }
  directional::TriMesh mesh;
  mesh.set_mesh(vertices, faces);
  const auto sourceField = directional::pipeline::finalize_surface_cell_raw_cross_field(
      mesh, raw);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents = {0, 0};
  options.sourceFaceSheets = {0, 1};
  const Eigen::VectorXd targetSize = Eigen::VectorXd::Constant(4, 0.5);
  const auto network = build_phase10_with_source_atlas(
      mesh, sourceField, targetSize, options);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition());
  const auto &product = network.phaseFront.product();
  ASSERT_EQ(1U, product.isolationSeamTransportCertificates().size());
  const auto &certificate = product.isolationSeamTransportCertificates().front();

  const auto wrongReverse = directional::authority::QuarterTurn::from_integer(
      static_cast<int>(certificate.reverse().value()) + 1);
  const auto reverseResult =
      directional::geometry::SurfaceIsolationSeamTransportCertificate::make(
          product.sourceTopologyRegions(), certificate.region(),
          certificate.seam(), certificate.transition(), certificate.firstFace(),
          certificate.secondFace(), certificate.firstSheet(),
          certificate.secondSheet(), certificate.forward(), wrongReverse);
  const auto *reverseError = std::get_if<
      directional::geometry::SurfaceIsolationSeamTransportCertificateError>(
          &reverseResult);
  ASSERT_NE(nullptr, reverseError);
  EXPECT_EQ(directional::geometry::
                SurfaceIsolationSeamTransportCertificateErrorCode::
                    NonReciprocalTransport,
            reverseError->code);
  EXPECT_EQ(certificate.seam(), reverseError->seam);
  EXPECT_EQ(certificate.region(), reverseError->region);

  const auto wrongForward = directional::authority::QuarterTurn::from_integer(
      static_cast<int>(certificate.forward().value()) + 1);
  const auto forwardResult =
      directional::geometry::SurfaceIsolationSeamTransportCertificate::make(
          product.sourceTopologyRegions(), certificate.region(),
          certificate.seam(), certificate.transition(), certificate.firstFace(),
          certificate.secondFace(), certificate.firstSheet(),
          certificate.secondSheet(), wrongForward, certificate.reverse());
  const auto *forwardError = std::get_if<
      directional::geometry::SurfaceIsolationSeamTransportCertificateError>(
          &forwardResult);
  ASSERT_NE(nullptr, forwardError);
  EXPECT_EQ(directional::geometry::
                SurfaceIsolationSeamTransportCertificateErrorCode::
                    NonReciprocalTransport,
            forwardError->code);
  EXPECT_EQ(certificate.seam(), forwardError->seam);
  EXPECT_EQ(certificate.region(), forwardError->region);

  const auto controlResult =
      directional::geometry::SurfaceIsolationSeamTransportCertificate::make(
          product.sourceTopologyRegions(), certificate.region(),
          certificate.seam(), certificate.transition(), certificate.firstFace(),
          certificate.secondFace(), certificate.firstSheet(),
          certificate.secondSheet(), certificate.forward(),
          certificate.reverse());
  const auto *controlCertificate = std::get_if<
      directional::geometry::SurfaceIsolationSeamTransportCertificate>(
          &controlResult);
  ASSERT_NE(nullptr, controlCertificate);
  EXPECT_EQ(directional::geometry::surface_cell_tracing_detail::
                isolation_seam_transport_certificate_hash(certificate),
            directional::geometry::surface_cell_tracing_detail::
                isolation_seam_transport_certificate_hash(*controlCertificate));

  auto mutatedField = sourceField;
  auto transition = std::find_if(
      mutatedField.edgeTransitions.begin(), mutatedField.edgeTransitions.end(),
      [](const auto &candidate) {
        return candidate.firstFace >= 0 && candidate.secondFace >= 0;
      });
  ASSERT_NE(mutatedField.edgeTransitions.end(), transition);
  transition->matching += 1;
  const auto sourceAuthority =
      directional::geometry::surface_cell_tracing_detail::
          build_source_topology_regions(mesh.F, options);
  ASSERT_TRUE(sourceAuthority.has_value());
  const auto sourceAtlas = directional::authority::FieldTransportAtlas::make(
      mesh, *sourceAuthority, options.hardFeatureEdges, sourceField);
  ASSERT_TRUE(sourceAtlas.has_value());
  const auto mutatedAtlas = directional::authority::FieldTransportAtlas::make(
      mesh, *sourceAuthority, options.hardFeatureEdges, mutatedField);
  ASSERT_TRUE(mutatedAtlas.has_value());
  const auto fromFace = sourceAuthority->row_for_topology(certificate.firstFace());
  const auto toFace = sourceAuthority->row_for_topology(certificate.secondFace());
  ASSERT_TRUE(fromFace.has_value());
  ASSERT_TRUE(toFace.has_value());
  const auto originalForward = sourceAtlas.value().transition_value(
      certificate.seam(), fromFace.value(), toFace.value());
  const auto changedForward = mutatedAtlas.value().transition_value(
      certificate.seam(), fromFace.value(), toFace.value());
  const auto changedReverse = mutatedAtlas.value().transition_value(
      certificate.seam(), toFace.value(), fromFace.value());
  ASSERT_TRUE(originalForward.has_value());
  ASSERT_TRUE(changedForward.has_value());
  ASSERT_TRUE(changedReverse.has_value());
  EXPECT_EQ(changedForward->transport.inverse(), changedReverse->transport);
  EXPECT_NE(originalForward->transport, changedForward->transport);
}

namespace {
using BoundedDiskSide =
    directional::geometry::surface_cell_tracing_detail::BoundedDiskBoundarySide;
using BoundedDiskVerdict =
    directional::geometry::surface_cell_tracing_detail::BoundedDiskChartVerdict;

Eigen::Vector2d bounded_disk_point(const double x, const double y) {
  return Eigen::Vector2d(x, y);
}

// A side whose values are the stored values of its vertices.
BoundedDiskSide bounded_disk_side(const std::map<int, Eigen::Vector2d> &uv,
                                  const Eigen::Vector2d &start,
                                  const Eigen::Vector2d &end,
                                  const std::vector<int> &vertices) {
  BoundedDiskSide side{start, end, vertices, {}};
  for (const int vertex : vertices) side.values.push_back(uv.at(vertex));
  return side;
}
} // namespace

// Corners 0..3 of the square (0,0),(2,0),(2,2),(0,2) bound a fan around the
// interior vertex 4. Its start value is the boundary mean (1,1), exact in
// binary64, and every fan triangle has exact orientation 2 > 0 there, so the
// schedule certifies before sweep 0.
TEST(BoundedDiskChartSolve, InteriorVertexCertifiesAtBoundaryMean) {
  std::map<int, Eigen::Vector2d> uv = {
      {0, bounded_disk_point(0.0, 0.0)}, {1, bounded_disk_point(2.0, 0.0)},
      {2, bounded_disk_point(2.0, 2.0)}, {3, bounded_disk_point(0.0, 2.0)}};
  const std::vector<BoundedDiskSide> sides = {
      bounded_disk_side(uv, bounded_disk_point(0.0, 0.0), bounded_disk_point(2.0, 0.0), {0, 1}),
      bounded_disk_side(uv, bounded_disk_point(2.0, 0.0), bounded_disk_point(2.0, 2.0), {1, 2}),
      bounded_disk_side(uv, bounded_disk_point(2.0, 2.0), bounded_disk_point(0.0, 2.0), {2, 3}),
      bounded_disk_side(uv, bounded_disk_point(0.0, 2.0), bounded_disk_point(0.0, 0.0), {3, 0})};
  const BoundedDiskVerdict verdict =
      directional::geometry::surface_cell_tracing_detail::solve_bounded_disk_chart(
          uv, {4}, {{4, {0, 1, 2, 3}}},
          {{0, 1, 4}, {1, 2, 4}, {2, 3, 4}, {3, 0, 4}}, sides, 16);
  EXPECT_EQ(verdict, BoundedDiskVerdict::Certified);
  ASSERT_EQ(uv.count(4), 1U);
  EXPECT_EQ(uv.at(4).x(), 1.0);
  EXPECT_EQ(uv.at(4).y(), 1.0);
}

// The triangle (0,0),(1,0),(0.5,1e-15) has exact orientation 1e-15 > 0. The
// retired floating check compared the same area with 1e-14 * max(1, width *
// height) >= 1e-14, so it rejected this triangle.
TEST(BoundedDiskChartSolve, CertifiesPositiveSliverBelowRetiredFloatingTolerance) {
  std::map<int, Eigen::Vector2d> uv = {
      {0, bounded_disk_point(0.0, 0.0)}, {1, bounded_disk_point(1.0, 0.0)},
      {2, bounded_disk_point(0.5, 1.0e-15)}};
  const std::vector<BoundedDiskSide> sides = {
      bounded_disk_side(uv, bounded_disk_point(0.0, 0.0), bounded_disk_point(1.0, 0.0), {0, 1}),
      bounded_disk_side(uv, bounded_disk_point(1.0, 0.0), bounded_disk_point(0.5, 1.0e-15), {1, 2}),
      bounded_disk_side(uv, bounded_disk_point(0.5, 1.0e-15), bounded_disk_point(0.0, 0.0), {2, 0})};
  const BoundedDiskVerdict verdict =
      directional::geometry::surface_cell_tracing_detail::solve_bounded_disk_chart(
          uv, {}, {}, {{0, 1, 2}}, sides, 0);
  EXPECT_EQ(verdict, BoundedDiskVerdict::Certified);
}

// Dart (0,0),(2,3),(4,0),(2,4) with interior vertex 4 fanned to all corners.
// Its fixed point is the corner mean (2,1.75), which lies below the notch at
// (2,3). Triangle (0,1,4) has exact orientation -2.5, so no sweep certifies.
TEST(BoundedDiskChartSolve, InteriorOutsideDartNotchIsUncertified) {
  std::map<int, Eigen::Vector2d> uv = {
      {0, bounded_disk_point(0.0, 0.0)}, {1, bounded_disk_point(2.0, 3.0)},
      {2, bounded_disk_point(4.0, 0.0)}, {3, bounded_disk_point(2.0, 4.0)}};
  const std::vector<BoundedDiskSide> sides = {
      bounded_disk_side(uv, bounded_disk_point(0.0, 0.0), bounded_disk_point(2.0, 3.0), {0, 1}),
      bounded_disk_side(uv, bounded_disk_point(2.0, 3.0), bounded_disk_point(4.0, 0.0), {1, 2}),
      bounded_disk_side(uv, bounded_disk_point(4.0, 0.0), bounded_disk_point(2.0, 4.0), {2, 3}),
      bounded_disk_side(uv, bounded_disk_point(2.0, 4.0), bounded_disk_point(0.0, 0.0), {3, 0})};
  const BoundedDiskVerdict verdict =
      directional::geometry::surface_cell_tracing_detail::solve_bounded_disk_chart(
          uv, {4}, {{4, {0, 1, 2, 3}}},
          {{0, 1, 4}, {1, 2, 4}, {2, 3, 4}, {3, 0, 4}}, sides, 16);
  EXPECT_EQ(verdict, BoundedDiskVerdict::Uncertified);
}

// Right triangle (0,0),(2^M,0),(0,2^M). Binary exponent M = 971 is within the
// 4096-bit bound 2(M + 1076) + 1 = 4095, and M = 972 gives 4097 and is refused
// before any boundary or triangle test runs.
TEST(BoundedDiskChartSolve, WidthBoundRefusesExponent972AndCertifiesExponent971) {
  const auto solve_right_triangle = [](const double scale) {
    std::map<int, Eigen::Vector2d> uv = {
        {0, bounded_disk_point(0.0, 0.0)}, {1, bounded_disk_point(scale, 0.0)},
        {2, bounded_disk_point(0.0, scale)}};
    const std::vector<BoundedDiskSide> sides = {
        bounded_disk_side(uv, bounded_disk_point(0.0, 0.0), bounded_disk_point(scale, 0.0), {0, 1}),
        bounded_disk_side(uv, bounded_disk_point(scale, 0.0), bounded_disk_point(0.0, scale), {1, 2}),
        bounded_disk_side(uv, bounded_disk_point(0.0, scale), bounded_disk_point(0.0, 0.0), {2, 0})};
    return directional::geometry::surface_cell_tracing_detail::solve_bounded_disk_chart(
        uv, {}, {}, {{0, 1, 2}}, sides, 0);
  };
  EXPECT_EQ(solve_right_triangle(std::ldexp(1.0, 971)), BoundedDiskVerdict::Certified);
  EXPECT_EQ(solve_right_triangle(std::ldexp(1.0, 972)),
            BoundedDiskVerdict::WidthExceeded);
}

// Vertex 3 is listed on side 0 at (1,1e-300), off the segment from (0,0) to
// (2,0). Both triangles are positively oriented, so only the exact boundary
// certificate rejects it.
TEST(BoundedDiskChartSolve, BoundaryValueOffItsSideIsUncertified) {
  std::map<int, Eigen::Vector2d> uv = {
      {0, bounded_disk_point(0.0, 0.0)}, {1, bounded_disk_point(2.0, 0.0)},
      {2, bounded_disk_point(0.0, 2.0)}, {3, bounded_disk_point(1.0, 1.0e-300)}};
  const std::vector<BoundedDiskSide> sides = {
      bounded_disk_side(uv, bounded_disk_point(0.0, 0.0), bounded_disk_point(2.0, 0.0), {0, 3, 1}),
      bounded_disk_side(uv, bounded_disk_point(2.0, 0.0), bounded_disk_point(0.0, 2.0), {1, 2}),
      bounded_disk_side(uv, bounded_disk_point(0.0, 2.0), bounded_disk_point(0.0, 0.0), {2, 0})};
  const BoundedDiskVerdict verdict =
      directional::geometry::surface_cell_tracing_detail::solve_bounded_disk_chart(
          uv, {}, {}, {{0, 3, 2}, {3, 1, 2}}, sides, 0);
  EXPECT_EQ(verdict, BoundedDiskVerdict::Uncertified);
}

// The fan of the square has a diagonal triangle (0,4,2) with corners
// (0,0),(1,1),(2,2), exact orientation 0. The fixed point of the fan is the
// mean (1,1) for every sweep, so the certificate fails at every scheduled check.
TEST(BoundedDiskChartSolve, ZeroOrientationTriangleIsUncertified) {
  std::map<int, Eigen::Vector2d> uv = {
      {0, bounded_disk_point(0.0, 0.0)}, {1, bounded_disk_point(2.0, 0.0)},
      {2, bounded_disk_point(2.0, 2.0)}, {3, bounded_disk_point(0.0, 2.0)}};
  const std::vector<BoundedDiskSide> sides = {
      bounded_disk_side(uv, bounded_disk_point(0.0, 0.0), bounded_disk_point(2.0, 0.0), {0, 1}),
      bounded_disk_side(uv, bounded_disk_point(2.0, 0.0), bounded_disk_point(2.0, 2.0), {1, 2}),
      bounded_disk_side(uv, bounded_disk_point(2.0, 2.0), bounded_disk_point(0.0, 2.0), {2, 3}),
      bounded_disk_side(uv, bounded_disk_point(0.0, 2.0), bounded_disk_point(0.0, 0.0), {3, 0})};
  const BoundedDiskVerdict verdict =
      directional::geometry::surface_cell_tracing_detail::solve_bounded_disk_chart(
          uv, {4}, {{4, {0, 1, 2, 3}}},
          {{0, 1, 4}, {1, 2, 4}, {2, 3, 4}, {3, 0, 4}, {0, 4, 2}}, sides, 16);
  EXPECT_EQ(verdict, BoundedDiskVerdict::Uncertified);
}

// Triangle (0,0),(2,0),(0,2) with corner 1 shared by sides A and B. The stored
// value of corner 1 is A's (2,0). Side B assigns (1.5,0.5), which lies on B's
// segment at position 2 of 8, so B's own geometry is valid. The stored boundary
// is a simple positive loop and the single triangle has orientation 4, so only
// the requirement that each side's value equal the stored value refuses it.
TEST(BoundedDiskChartSolve, SharedCornerWithDifferentSideValuesIsUncertified) {
  std::map<int, Eigen::Vector2d> uv = {
      {0, bounded_disk_point(0.0, 0.0)}, {1, bounded_disk_point(2.0, 0.0)},
      {2, bounded_disk_point(0.0, 2.0)}};
  const std::vector<BoundedDiskSide> sides = {
      {bounded_disk_point(0.0, 0.0), bounded_disk_point(2.0, 0.0), {0, 1},
       {bounded_disk_point(0.0, 0.0), bounded_disk_point(2.0, 0.0)}},
      {bounded_disk_point(2.0, 0.0), bounded_disk_point(0.0, 2.0), {1, 2},
       {bounded_disk_point(1.5, 0.5), bounded_disk_point(0.0, 2.0)}},
      {bounded_disk_point(0.0, 2.0), bounded_disk_point(0.0, 0.0), {2, 0},
       {bounded_disk_point(0.0, 2.0), bounded_disk_point(0.0, 0.0)}}};
  const BoundedDiskVerdict verdict =
      directional::geometry::surface_cell_tracing_detail::solve_bounded_disk_chart(
          uv, {}, {}, {{0, 1, 2}}, sides, 0);
  EXPECT_EQ(verdict, BoundedDiskVerdict::Uncertified);
}

// The same triangle with side B assigning the stored value (2,0) to corner 1.
// Position 0 on B's segment is valid, so the chart certifies.
TEST(BoundedDiskChartSolve, SharedCornerWithEqualSideValuesIsCertified) {
  std::map<int, Eigen::Vector2d> uv = {
      {0, bounded_disk_point(0.0, 0.0)}, {1, bounded_disk_point(2.0, 0.0)},
      {2, bounded_disk_point(0.0, 2.0)}};
  const std::vector<BoundedDiskSide> sides = {
      {bounded_disk_point(0.0, 0.0), bounded_disk_point(2.0, 0.0), {0, 1},
       {bounded_disk_point(0.0, 0.0), bounded_disk_point(2.0, 0.0)}},
      {bounded_disk_point(2.0, 0.0), bounded_disk_point(0.0, 2.0), {1, 2},
       {bounded_disk_point(2.0, 0.0), bounded_disk_point(0.0, 2.0)}},
      {bounded_disk_point(0.0, 2.0), bounded_disk_point(0.0, 0.0), {2, 0},
       {bounded_disk_point(0.0, 2.0), bounded_disk_point(0.0, 0.0)}}};
  const BoundedDiskVerdict verdict =
      directional::geometry::surface_cell_tracing_detail::solve_bounded_disk_chart(
          uv, {}, {}, {{0, 1, 2}}, sides, 0);
  EXPECT_EQ(verdict, BoundedDiskVerdict::Certified);
}

namespace {
// Square 0..3 with interior vertices 4 at (0.5,1) and 5 at (1.5,1), split into
// six positively oriented triangles. Neighbour lists are sorted, as the chart
// builder supplies them.
struct TwoInteriorBoundedDisk {
  std::map<int, Eigen::Vector2d> uv;
  std::vector<BoundedDiskSide> sides;
  std::vector<int> interior;
  std::map<int, std::vector<int>> neighbors;
  std::vector<std::array<int, 3>> triangles;
};

TwoInteriorBoundedDisk make_two_interior_bounded_disk() {
  TwoInteriorBoundedDisk disk;
  disk.uv = {{0, bounded_disk_point(0.0, 0.0)}, {1, bounded_disk_point(2.0, 0.0)},
             {2, bounded_disk_point(2.0, 2.0)}, {3, bounded_disk_point(0.0, 2.0)}};
  disk.sides = {
      bounded_disk_side(disk.uv, bounded_disk_point(0.0, 0.0), bounded_disk_point(2.0, 0.0), {0, 1}),
      bounded_disk_side(disk.uv, bounded_disk_point(2.0, 0.0), bounded_disk_point(2.0, 2.0), {1, 2}),
      bounded_disk_side(disk.uv, bounded_disk_point(2.0, 2.0), bounded_disk_point(0.0, 2.0), {2, 3}),
      bounded_disk_side(disk.uv, bounded_disk_point(0.0, 2.0), bounded_disk_point(0.0, 0.0), {3, 0})};
  disk.interior = {4, 5};
  disk.neighbors = {{4, {0, 1, 3, 5}}, {5, {1, 2, 3, 4}}};
  disk.triangles = {{0, 1, 4}, {1, 5, 4}, {1, 2, 5}, {2, 3, 5}, {3, 4, 5}, {3, 0, 4}};
  return disk;
}

// One synchronous unit-weight sweep, written here rather than taken from the
// solver: each interior value becomes its neighbours' sum, added in the listed
// order, divided by the neighbour count. Boundary values are copied unchanged.
std::map<int, Eigen::Vector2d> bounded_disk_sweep(
    const std::map<int, Eigen::Vector2d> &uv, const std::vector<int> &interior,
    const std::map<int, std::vector<int>> &neighbors) {
  std::map<int, Eigen::Vector2d> next = uv;
  for (const int vertex : interior) {
    Eigen::Vector2d sum = Eigen::Vector2d::Zero();
    for (const int neighbor : neighbors.at(vertex)) sum += uv.at(neighbor);
    next[vertex] = sum / static_cast<double>(neighbors.at(vertex).size());
  }
  return next;
}

// True when every coordinate of the listed keys has identical binary64 bits.
bool bounded_disk_bits_equal(const std::map<int, Eigen::Vector2d> &a,
                             const std::map<int, Eigen::Vector2d> &b,
                             const std::vector<int> &keys) {
  for (const int key : keys) {
    for (const int axis : {0, 1}) {
      if (std::bit_cast<std::uint64_t>(a.at(key)[axis]) !=
          std::bit_cast<std::uint64_t>(b.at(key)[axis])) {
        return false;
      }
    }
  }
  return true;
}
} // namespace

// Both interior vertices start at the boundary mean (1,1), which is not a fixed
// point: one sweep gives 4 = (0.75,0.75) and 5 = (1.25,1.25), and all six
// triangles certify there. The chart is accepted only at a binary64 fixed point,
// so the returned values must survive one more sweep bit for bit and must differ
// from the start, which shows that sweeps ran. The sweep is the test's own.
TEST(BoundedDiskChartSolve, CertifiesOnlyAtBinary64FixedPoint) {
  TwoInteriorBoundedDisk disk = make_two_interior_bounded_disk();
  const BoundedDiskVerdict verdict =
      directional::geometry::surface_cell_tracing_detail::solve_bounded_disk_chart(
          disk.uv, disk.interior, disk.neighbors, disk.triangles, disk.sides, 32);
  EXPECT_EQ(verdict, BoundedDiskVerdict::Certified);
  const auto next = bounded_disk_sweep(disk.uv, disk.interior, disk.neighbors);
  EXPECT_TRUE(bounded_disk_bits_equal(next, disk.uv, disk.interior));
  EXPECT_FALSE(disk.uv.at(4) == bounded_disk_point(1.0, 1.0));
  EXPECT_FALSE(disk.uv.at(5) == bounded_disk_point(1.0, 1.0));
}

// Let k be the number of test-counted sweeps that change some bit before the
// first sweep that changes none. The solver observes a fixed point only at a
// sweep that changes none, so it needs k + 1 sweeps. The first sweep changes
// both interior values, so k >= 1. With budget k every sweep changes a value and
// the chart is Uncertified. With budget k + 1 it certifies.
TEST(BoundedDiskChartSolve, BudgetEndingBeforeBinary64FixedPointIsUncertified) {
  TwoInteriorBoundedDisk counted = make_two_interior_bounded_disk();
  std::map<int, Eigen::Vector2d> current = counted.uv;
  for (const int vertex : counted.interior) current[vertex] = bounded_disk_point(1.0, 1.0);
  int changingSweeps = 0;
  for (;;) {
    const auto next = bounded_disk_sweep(current, counted.interior, counted.neighbors);
    if (bounded_disk_bits_equal(next, current, counted.interior)) break;
    current = next;
    ++changingSweeps;
    ASSERT_LT(changingSweeps, 10000);
  }
  ASSERT_GE(changingSweeps, 1);

  TwoInteriorBoundedDisk exhausted = make_two_interior_bounded_disk();
  EXPECT_EQ(directional::geometry::surface_cell_tracing_detail::solve_bounded_disk_chart(
                exhausted.uv, exhausted.interior, exhausted.neighbors, exhausted.triangles,
                exhausted.sides, changingSweeps),
            BoundedDiskVerdict::Uncertified);
  TwoInteriorBoundedDisk observed = make_two_interior_bounded_disk();
  EXPECT_EQ(directional::geometry::surface_cell_tracing_detail::solve_bounded_disk_chart(
                observed.uv, observed.interior, observed.neighbors, observed.triangles,
                observed.sides, changingSweeps + 1),
            BoundedDiskVerdict::Certified);
}

namespace {
using BoundedDiskLocatorTriangle =
    directional::geometry::surface_cell_tracing_detail::BoundedDiskLocatorTriangle;
using BoundedDiskLocation =
    directional::geometry::surface_cell_tracing_detail::BoundedDiskPointLocation;
using ExactRational = directional::authority::FieldExactRational;

ExactRational exact_fraction(const std::int64_t numerator,
                             const std::int64_t denominator) {
  return ExactRational::from_ratio(numerator, denominator).value();
}

directional::authority::SourceVertexId source_vertex(const std::int64_t index) {
  return directional::authority::SourceVertexId::from_index(index, 4).value();
}

BoundedDiskLocation locate_in_chart(
    const std::vector<BoundedDiskLocatorTriangle> &triangles,
    const Eigen::Vector2d &uv, directional::geometry::SurfaceTracePoint &point) {
  return directional::geometry::surface_cell_tracing_detail::locate_bounded_disk_point(
      triangles, 4, uv, point);
}
} // namespace

// Triangle (0,0),(1,0),(0.5,2^-63) is certified: its exact orientation 2^-63 is
// positive. That determinant is below the retired 1e-18 threshold of
// chart_barycentric, which refused every point of this triangle. The node
// (0.5,2^-64) equals a + 1/4 (b - a) + 1/2 (c - a), so its exact barycentrics in
// corner order are (1/4, 1/4, 1/2).
TEST(BoundedDiskChartLocate, LocatesNodeInSliverBelowRetiredDeterminantThreshold) {
  const double apex = std::ldexp(1.0, -63);
  std::map<int, Eigen::Vector2d> uv = {
      {0, bounded_disk_point(0.0, 0.0)}, {1, bounded_disk_point(1.0, 0.0)},
      {2, bounded_disk_point(0.5, apex)}};
  const std::vector<BoundedDiskSide> sides = {
      bounded_disk_side(uv, bounded_disk_point(0.0, 0.0), bounded_disk_point(1.0, 0.0), {0, 1}),
      bounded_disk_side(uv, bounded_disk_point(1.0, 0.0), bounded_disk_point(0.5, apex), {1, 2}),
      bounded_disk_side(uv, bounded_disk_point(0.5, apex), bounded_disk_point(0.0, 0.0), {2, 0})};
  ASSERT_EQ(directional::geometry::surface_cell_tracing_detail::solve_bounded_disk_chart(
                uv, {}, {}, {{0, 1, 2}}, sides, 0),
            BoundedDiskVerdict::Certified);
  const std::vector<BoundedDiskLocatorTriangle> triangles = {
      {0, {0, 1, 2}, {bounded_disk_point(0.0, 0.0), bounded_disk_point(1.0, 0.0),
                      bounded_disk_point(0.5, apex)}}};
  directional::geometry::SurfaceTracePoint point;
  ASSERT_EQ(locate_in_chart(triangles, bounded_disk_point(0.5, 0.5 * apex), point),
            BoundedDiskLocation::Located);
  EXPECT_EQ(point.face, 0);
  EXPECT_EQ(point.barycentric(0), 0.25);
  EXPECT_EQ(point.barycentric(1), 0.25);
  EXPECT_EQ(point.barycentric(2), 0.5);
  ASSERT_TRUE(point.exactPoint.has_value());
  const auto key = directional::authority::SourceFaceTopologyKey::make(
                       {source_vertex(0), source_vertex(1), source_vertex(2)})
                       .value();
  EXPECT_EQ(*point.exactPoint,
            directional::authority::ExactSourcePoint(
                directional::authority::ExactSourceFacePoint{
                    key, {exact_fraction(1, 4), exact_fraction(1, 4),
                          exact_fraction(1, 2)}}));
}

// The unit square is split along its diagonal from vertex 0 (0,0) to vertex 2
// (1,1). Triangle face 0 has vertices (0,1,2) and face 1 has (0,2,3); both are
// certified. The node (0.5,0.5) lies on the shared diagonal, so both contain it.
// Triangle face 0 has the smaller sorted key and owns the node. Its exact
// barycentrics are (1/2, 0, 1/2), which is the exact edge point at parameter
// 1/2 of the edge 0-2. Triangles are listed with face 1 first.
TEST(BoundedDiskChartLocate, SharedEdgeNodeIsOwnedBySmallestKeyWithExactEdgePoint) {
  const std::vector<BoundedDiskLocatorTriangle> triangles = {
      {1, {0, 2, 3}, {bounded_disk_point(0.0, 0.0), bounded_disk_point(1.0, 1.0),
                      bounded_disk_point(0.0, 1.0)}},
      {0, {0, 1, 2}, {bounded_disk_point(0.0, 0.0), bounded_disk_point(1.0, 0.0),
                      bounded_disk_point(1.0, 1.0)}}};
  directional::geometry::SurfaceTracePoint point;
  ASSERT_EQ(locate_in_chart(triangles, bounded_disk_point(0.5, 0.5), point),
            BoundedDiskLocation::Located);
  EXPECT_EQ(point.face, 0);
  EXPECT_EQ(point.barycentric(0), 0.5);
  EXPECT_EQ(point.barycentric(1), 0.0);
  EXPECT_EQ(point.barycentric(2), 0.5);
  ASSERT_TRUE(point.exactPoint.has_value());
  const auto edge = directional::authority::SourceEdgeTopologyKey::make(
                        source_vertex(0), source_vertex(2))
                        .value();
  EXPECT_EQ(*point.exactPoint,
            directional::authority::ExactSourcePoint(
                directional::authority::ExactSourceEdgePoint{edge, exact_fraction(1, 2)}));
}

// Vertex 2 at (1,1) is a corner of both faces of the square above. Face 0 owns
// it, and its exact barycentrics are (0, 0, 1). The exact source point is the
// vertex itself.
TEST(BoundedDiskChartLocate, SharedVertexNodeIsOwnedBySmallestKeyWithExactVertex) {
  const std::vector<BoundedDiskLocatorTriangle> triangles = {
      {1, {0, 2, 3}, {bounded_disk_point(0.0, 0.0), bounded_disk_point(1.0, 1.0),
                      bounded_disk_point(0.0, 1.0)}},
      {0, {0, 1, 2}, {bounded_disk_point(0.0, 0.0), bounded_disk_point(1.0, 0.0),
                      bounded_disk_point(1.0, 1.0)}}};
  directional::geometry::SurfaceTracePoint point;
  ASSERT_EQ(locate_in_chart(triangles, bounded_disk_point(1.0, 1.0), point),
            BoundedDiskLocation::Located);
  EXPECT_EQ(point.face, 0);
  EXPECT_EQ(point.barycentric(0), 0.0);
  EXPECT_EQ(point.barycentric(1), 0.0);
  EXPECT_EQ(point.barycentric(2), 1.0);
  ASSERT_TRUE(point.exactPoint.has_value());
  EXPECT_EQ(*point.exactPoint,
            directional::authority::ExactSourcePoint(source_vertex(2)));
}

// The determinant bound of solve_bounded_disk_chart refuses a binary exponent M
// when 2(M + 1076) + 1 > 4096, that is M >= 972. For exponent 971 the bound is
// 4095 bits. The triangle (0,0),(2^971,0),(0,2^971) has determinant 2^1942, and
// its node (2^969,2^969) is located with exact barycentrics (1/2, 1/4, 1/4). For
// exponent 972 the bound is 4097 bits and the same node is refused.
TEST(BoundedDiskChartLocate, WidthBoundRefusesExponent972AndLocatesExponent971) {
  const double node = 1.0;
  const std::vector<BoundedDiskLocatorTriangle> below = {
      {0, {0, 1, 2}, {bounded_disk_point(0.0, 0.0),
                      bounded_disk_point(std::ldexp(1.0, 971), 0.0),
                      bounded_disk_point(0.0, std::ldexp(1.0, 971))}}};
  directional::geometry::SurfaceTracePoint point;
  // The node (2^969, 2^969) has exact barycentrics (1/2, 1/4, 1/4): determinant
  // 2^1942, x = y = 2^969 * 2^971 / 2^1942 = 1/4, and the first is 1 - 1/4 - 1/4.
  const double quarter = std::ldexp(1.0, 969);
  ASSERT_EQ(locate_in_chart(below, bounded_disk_point(quarter, quarter), point),
            BoundedDiskLocation::Located);
  EXPECT_EQ(point.barycentric(0), 0.5);
  EXPECT_EQ(point.barycentric(1), 0.25);
  EXPECT_EQ(point.barycentric(2), 0.25);
  ASSERT_TRUE(point.exactPoint.has_value());
  const auto key = directional::authority::SourceFaceTopologyKey::make(
                       {source_vertex(0), source_vertex(1), source_vertex(2)})
                       .value();
  EXPECT_EQ(*point.exactPoint,
            directional::authority::ExactSourcePoint(
                directional::authority::ExactSourceFacePoint{
                    key, {exact_fraction(1, 2), exact_fraction(1, 4), exact_fraction(1, 4)}}));
  // The node (1,1) has exact barycentrics (1 - 2^-970, 2^-971, 2^-971) on this
  // triangle. Its first component rounds to 1.0, and the node is sqrt(2) from vertex 0, far
  // inside that vertex's threshold, so it is published on vertex 0.
  ASSERT_EQ(locate_in_chart(below, bounded_disk_point(node, node), point),
            BoundedDiskLocation::Located);
  EXPECT_EQ(point.barycentric(0), 1.0);
  EXPECT_EQ(point.barycentric(1), 0.0);
  EXPECT_EQ(point.barycentric(2), 0.0);
  ASSERT_TRUE(point.exactPoint.has_value());
  EXPECT_EQ(*point.exactPoint, directional::authority::ExactSourcePoint(source_vertex(0)));

  const std::vector<BoundedDiskLocatorTriangle> above = {
      {0, {0, 1, 2}, {bounded_disk_point(0.0, 0.0),
                      bounded_disk_point(std::ldexp(1.0, 972), 0.0),
                      bounded_disk_point(0.0, std::ldexp(1.0, 972))}}};
  EXPECT_EQ(locate_in_chart(above, bounded_disk_point(node, node), point),
            BoundedDiskLocation::WidthExceeded);
}

// The point (1,1) lies in the bounding box of the triangle (0,0),(1,0),(0,1)
// but beyond its hypotenuse: its exact coordinate sum is 2. The point (-0.5,0.25)
// lies outside the bounding box.
TEST(BoundedDiskChartLocate, PointOutsideEveryTriangleIsNotLocated) {
  const std::vector<BoundedDiskLocatorTriangle> triangles = {
      {0, {0, 1, 2}, {bounded_disk_point(0.0, 0.0), bounded_disk_point(1.0, 0.0),
                      bounded_disk_point(0.0, 1.0)}}};
  directional::geometry::SurfaceTracePoint point;
  EXPECT_EQ(locate_in_chart(triangles, bounded_disk_point(1.0, 1.0), point),
            BoundedDiskLocation::NotLocated);
  EXPECT_EQ(locate_in_chart(triangles, bounded_disk_point(-0.5, 0.25), point),
            BoundedDiskLocation::NotLocated);
}

// Triangle (0,0),(1,0),(0,10) has exact orientation 10. The node (0.5,1) has exact
// barycentrics (2/5, 1/2, 1/10) in corner order. Their nearest binary64 values are
// the literals 0.4, 0.5 and 0.1; truncation returns the doubles just below 0.4 and 0.1.
TEST(BoundedDiskChartLocate, ProjectsExactBarycentricToNearestBinary64) {
  const std::vector<BoundedDiskLocatorTriangle> triangles = {
      {0, {0, 1, 2}, {bounded_disk_point(0.0, 0.0), bounded_disk_point(1.0, 0.0),
                      bounded_disk_point(0.0, 10.0)}}};
  directional::geometry::SurfaceTracePoint point;
  ASSERT_EQ(locate_in_chart(triangles, bounded_disk_point(0.5, 1.0), point),
            BoundedDiskLocation::Located);
  EXPECT_EQ(point.barycentric(0), 0.4);
  EXPECT_EQ(point.barycentric(1), 0.5);
  EXPECT_EQ(point.barycentric(2), 0.1);
}

// Triangle (0,0),(3,0),(0,3) has exact orientation 9. The node (1,1) has exact
// barycentrics (1/3, 1/3, 1/3). Each published value is the nearest binary64 of
// 1/3. A floating 2x2 inverse of the chart matrix gives 0.3333333333333334 as the
// third coordinate (1 - x - x with x = 3 * (1/9)), which this test refuses.
TEST(BoundedDiskChartLocate, ThirdsAreNearestBinary64OfExactRationals) {
  const std::vector<BoundedDiskLocatorTriangle> triangles = {
      {0, {0, 1, 2}, {bounded_disk_point(0.0, 0.0), bounded_disk_point(3.0, 0.0),
                      bounded_disk_point(0.0, 3.0)}}};
  directional::geometry::SurfaceTracePoint point;
  ASSERT_EQ(locate_in_chart(triangles, bounded_disk_point(1.0, 1.0), point),
            BoundedDiskLocation::Located);
  const double third = exact_fraction(1, 3).nearest_binary64();
  EXPECT_EQ(point.barycentric(0), third);
  EXPECT_EQ(point.barycentric(1), third);
  EXPECT_EQ(point.barycentric(2), third);
}

// Triangle (0,0),(1,0),(0,1e19) has exact orientation 1e19, which is exact in
// binary64. The node (0.5,1) has third barycentric exactly 10^-19, which is kept
// nonzero and rounds to the literal 1e-19. The first is 1/2 - 10^-19, which rounds
// to 0.5 because the spacing below 0.5 is 2^-54.
TEST(BoundedDiskChartLocate, KeepsTinyExactBarycentricNonzeroAndNearest) {
  const std::vector<BoundedDiskLocatorTriangle> triangles = {
      {0, {0, 1, 2}, {bounded_disk_point(0.0, 0.0), bounded_disk_point(1.0, 0.0),
                      bounded_disk_point(0.0, 1e19)}}};
  directional::geometry::SurfaceTracePoint point;
  ASSERT_EQ(locate_in_chart(triangles, bounded_disk_point(0.5, 1.0), point),
            BoundedDiskLocation::Located);
  EXPECT_EQ(point.barycentric(0), 0.5);
  EXPECT_EQ(point.barycentric(1), 0.5);
  EXPECT_EQ(point.barycentric(2), 1e-19);
}

// Triangle (0,0),(1,0),(0,4) has exact orientation 4. The node (0.5, 2^-1074) has
// exact third barycentric 2^-1076: nonzero, but it rounds to 0.0. The projection
// lies 2^-1074 from edge 0-1 and far inside the edge threshold, so the node is published on that
// edge at its exact parameter 1/2.
TEST(BoundedDiskChartLocate, SnapsNonzeroBarycentricThatRoundsToZeroToEdge) {
  const std::vector<BoundedDiskLocatorTriangle> triangles = {
      {0, {0, 1, 2}, {bounded_disk_point(0.0, 0.0), bounded_disk_point(1.0, 0.0),
                      bounded_disk_point(0.0, 4.0)}}};
  directional::geometry::SurfaceTracePoint point;
  ASSERT_EQ(locate_in_chart(triangles, bounded_disk_point(0.5, std::ldexp(1.0, -1074)), point),
            BoundedDiskLocation::Located);
  EXPECT_EQ(point.barycentric(0), 0.5);
  EXPECT_EQ(point.barycentric(1), 0.5);
  EXPECT_EQ(point.barycentric(2), 0.0);
  const auto edge = directional::authority::SourceEdgeTopologyKey::make(
                        source_vertex(0), source_vertex(1))
                        .value();
  ASSERT_TRUE(point.exactPoint.has_value());
  EXPECT_EQ(*point.exactPoint,
            directional::authority::ExactSourcePoint(
                directional::authority::ExactSourceEdgePoint{edge, exact_fraction(1, 2)}));
}

// Triangle (0,0),(2^30,0),(0,2^30) has exact orientation 2^60. The node (2^-30,0)
// lies on edge 0-1 with exact barycentrics (1 - 2^-60, 2^-60, 0). The first is not
// one but rounds to 1.0. The node is 2^-30 from vertex 0, far inside that vertex's threshold,
// so it is published on vertex 0.
TEST(BoundedDiskChartLocate, SnapsBarycentricBelowOneThatRoundsToOneToVertex) {
  const double thirtyBits = std::ldexp(1.0, 30);
  const std::vector<BoundedDiskLocatorTriangle> triangles = {
      {0, {0, 1, 2}, {bounded_disk_point(0.0, 0.0), bounded_disk_point(thirtyBits, 0.0),
                      bounded_disk_point(0.0, thirtyBits)}}};
  directional::geometry::SurfaceTracePoint point;
  ASSERT_EQ(locate_in_chart(triangles, bounded_disk_point(std::ldexp(1.0, -30), 0.0), point),
            BoundedDiskLocation::Located);
  EXPECT_EQ(point.barycentric(0), 1.0);
  EXPECT_EQ(point.barycentric(1), 0.0);
  EXPECT_EQ(point.barycentric(2), 0.0);
  ASSERT_TRUE(point.exactPoint.has_value());
  EXPECT_EQ(*point.exactPoint, directional::authority::ExactSourcePoint(source_vertex(0)));
}

namespace {
using BoundedDiskSideClipVerdict =
    directional::geometry::surface_cell_tracing_detail::BoundedDiskSideVerdict;
} // namespace

// Triangle (0,0),(1,0),(0.5,1e-19) has exact orientation 1e-19, which is positive
// and so satisfies the certified-chart precondition, but lies below the retired
// 1e-18 determinant refusal of chart_barycentric. The side from (0.25,0) to
// (0.75,0) lies on its base, with exact barycentrics (3/4,1/4,0) at the start and
// (1/4,3/4,0) at the end. It is one piece.
TEST(BoundedDiskSideClip, SliverChordBelowRetiredDeterminantIsClipped) {
  const std::vector<BoundedDiskLocatorTriangle> triangles = {
      {0, {0, 1, 2}, {bounded_disk_point(0.0, 0.0), bounded_disk_point(1.0, 0.0),
                      bounded_disk_point(0.5, 1.0e-19)}}};
  const auto clip =
      directional::geometry::surface_cell_tracing_detail::clip_bounded_disk_side(
          triangles, bounded_disk_point(0.25, 0.0), bounded_disk_point(0.75, 0.0));
  ASSERT_EQ(clip.verdict, BoundedDiskSideClipVerdict::Clipped);
  ASSERT_EQ(clip.pieces.size(), 1U);
  EXPECT_EQ(clip.pieces[0].face, 0);
  EXPECT_EQ(clip.pieces[0].startBarycentric(0), 0.75);
  EXPECT_EQ(clip.pieces[0].startBarycentric(1), 0.25);
  EXPECT_EQ(clip.pieces[0].startBarycentric(2), 0.0);
  EXPECT_EQ(clip.pieces[0].endBarycentric(0), 0.25);
  EXPECT_EQ(clip.pieces[0].endBarycentric(1), 0.75);
  EXPECT_EQ(clip.pieces[0].endBarycentric(2), 0.0);
}

// Triangle (0,0),(1,0),(0.18798828125,0.115478515625) has exact orientation
// 0.115478515625. The side from (0.643310546875,0.04248046875) to the vertex
// (1,0) lies inside it. The start has exact barycentrics (112329/1937408,
// 101125/176128, 174/473); the nearest binary64 values are the literals below.
// The end is the vertex (0,1,0) exactly. The binary64 inverse that chart_barycentric
// used does not round these to the nearest values on this input.
TEST(BoundedDiskSideClip, ProjectsExactSideBarycentricToNearestBinary64) {
  const std::vector<BoundedDiskLocatorTriangle> triangles = {
      {0, {0, 1, 2}, {bounded_disk_point(0.0, 0.0), bounded_disk_point(1.0, 0.0),
                      bounded_disk_point(0.18798828125, 0.115478515625)}}};
  const auto clip =
      directional::geometry::surface_cell_tracing_detail::clip_bounded_disk_side(
          triangles, bounded_disk_point(0.643310546875, 0.04248046875),
          bounded_disk_point(1.0, 0.0));
  ASSERT_EQ(clip.verdict, BoundedDiskSideClipVerdict::Clipped);
  ASSERT_EQ(clip.pieces.size(), 1U);
  EXPECT_EQ(clip.pieces[0].startBarycentric(0), 0.057979011132399574);
  EXPECT_EQ(clip.pieces[0].startBarycentric(1), 0.5741562954215116);
  EXPECT_EQ(clip.pieces[0].startBarycentric(2), 0.3678646934460888);
  EXPECT_EQ(clip.pieces[0].endBarycentric(0), 0.0);
  EXPECT_EQ(clip.pieces[0].endBarycentric(1), 1.0);
  EXPECT_EQ(clip.pieces[0].endBarycentric(2), 0.0);
}

// The exact parameter 1/10 truncates to the binary64 value 0.09999999999999999167
// (0x3FB9999999999999), but its nearest binary64 value is the literal 0.1.
TEST(BoundedDiskSideClip, AcceptedBoundaryParameterRoundsToNearestBinary64) {
  const Eigen::Vector2d uv =
      directional::geometry::surface_cell_tracing_detail::bounded_disk_boundary_uv(
          bounded_disk_point(0.0, 0.0), bounded_disk_point(1.0, 0.0),
          exact_fraction(1, 10), true);
  EXPECT_EQ(uv.x(), 0.1);
  EXPECT_EQ(uv.y(), 0.0);
}

// Triangle (0,0),(1,0),(0,1) with a side starting at (2^972,0). Its exponent is
// 972, so the determinant bound of solve_bounded_disk_chart is 4097 bits, beyond
// the 4096-bit limit. The side is refused as WidthExceeded, not as unclipped.
TEST(BoundedDiskSideClip, WidthBoundRefusesSideBeyondExponent971) {
  const std::vector<BoundedDiskLocatorTriangle> triangles = {
      {0, {0, 1, 2}, {bounded_disk_point(0.0, 0.0), bounded_disk_point(1.0, 0.0),
                      bounded_disk_point(0.0, 1.0)}}};
  const auto clip =
      directional::geometry::surface_cell_tracing_detail::clip_bounded_disk_side(
          triangles, bounded_disk_point(std::ldexp(1.0, 972), 0.0),
          bounded_disk_point(0.5, 0.25));
  EXPECT_EQ(clip.verdict, BoundedDiskSideClipVerdict::WidthExceeded);
  EXPECT_TRUE(clip.pieces.empty());
}

TEST(SurfaceCellsPhase10, CurvedBoundedDiskPhaseFrontIsStructurallyApplicable) {
  const CurvedDiskFixture fixture = make_curved_disk_fixture();
  const auto network = directional::geometry::build_surface_cell_network(
      fixture.vertices, fixture.faces, fixture.faceAxisX, fixture.faceAxisY,
      fixture.targetSize, fixture.options);

  EXPECT_NE(directional::geometry::SurfacePhaseFrontFailureReason::
                UnsupportedSourceSheetTopology,
            network.phaseFront.rejection_reason());
  EXPECT_NE(directional::geometry::SurfacePhaseFrontFailureReason::NonPlanarSource,
            network.phaseFront.rejection_reason());
  if (network.phaseFront.disposition() ==
      directional::geometry::SurfaceCellProducerDisposition::Rejected) {
    EXPECT_TRUE(
        network.phaseFront.rejection_reason() ==
            directional::geometry::SurfacePhaseFrontFailureReason::
                InvalidBoundedDiskTransport ||
        network.phaseFront.rejection_reason() ==
            directional::geometry::SurfacePhaseFrontFailureReason::
                InvalidBoundedDiskBoundaryPhase ||
        network.phaseFront.rejection_reason() ==
            directional::geometry::SurfacePhaseFrontFailureReason::
                InvalidBoundedDiskChart ||
        network.phaseFront.rejection_reason() ==
            directional::geometry::SurfacePhaseFrontFailureReason::
                InvalidBoundedDiskFrontPairing)
        << directional::geometry::surface_phase_front_failure_reason_name(
               network.phaseFront.rejection_reason());
  } else {
    EXPECT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
              network.phaseFront.disposition());
    EXPECT_TRUE(network.phaseFront.is_produced());
    EXPECT_FALSE(network.phaseFront.product().cells().empty());
  }
}

TEST(SurfacePhaseFrontProductFactoryAuthority,
     ForeignBoundedDiskRegionRejectsAtCheckedFactory) {
  const CurvedDiskFixture fixture = make_curved_disk_fixture();
  const auto network = directional::geometry::build_surface_cell_network(
      fixture.vertices, fixture.faces, fixture.faceAxisX, fixture.faceAxisY,
      fixture.targetSize, fixture.options);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition())
      << curved_disk_factory_rejection_detail(network.phaseFront);
  const auto &product = network.phaseFront.product();
  ASSERT_EQ(1U, product.boundedDiskBoundaryPhases().size());
  // Positive independent factory round-trip excludes an earlier authority
  // rejection from satisfying the mutation's expected error by coincidence.
  const auto accepted = rebuild_curved_disk_phase_front(
      fixture, product, product.boundedDiskBoundaryPhases());
  ASSERT_NE(nullptr, std::get_if<directional::geometry::SurfacePhaseFrontProduct>(
                         &accepted));
  auto phases = product.boundedDiskBoundaryPhases();
  const auto regionCount = product.sourceTopologyRegions().regions().size();
  const auto foreignRegion = directional::authority::TopologyRegionId::from_index(
      static_cast<std::int64_t>(regionCount), regionCount + 1U);
  ASSERT_TRUE(foreignRegion.has_value());
  phases.front().sourceTopologyRegion = foreignRegion.value();

  const auto rejected = rebuild_curved_disk_phase_front(
      fixture, product, std::move(phases));
  const auto *error =
      std::get_if<directional::geometry::SurfacePhaseFrontProductError>(&rejected);
  ASSERT_NE(nullptr, error);
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontProductErrorCode::
                InvalidBoundedDiskRegion,
            error->code);
}

TEST(SurfacePhaseFrontProductFactoryAuthority,
     DuplicateBoundedDiskRegionRejectsAtCheckedFactory) {
  const CurvedDiskFixture fixture = make_curved_disk_fixture();
  const auto network = directional::geometry::build_surface_cell_network(
      fixture.vertices, fixture.faces, fixture.faceAxisX, fixture.faceAxisY,
      fixture.targetSize, fixture.options);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition())
      << curved_disk_factory_rejection_detail(network.phaseFront);
  const auto &product = network.phaseFront.product();
  ASSERT_EQ(1U, product.boundedDiskBoundaryPhases().size());
  // Positive independent factory round-trip excludes an earlier authority
  // rejection from satisfying the mutation's expected error by coincidence.
  const auto accepted = rebuild_curved_disk_phase_front(
      fixture, product, product.boundedDiskBoundaryPhases());
  ASSERT_NE(nullptr, std::get_if<directional::geometry::SurfacePhaseFrontProduct>(
                         &accepted));
  auto phases = product.boundedDiskBoundaryPhases();
  phases.push_back(phases.front());

  const auto rejected = rebuild_curved_disk_phase_front(
      fixture, product, std::move(phases));
  const auto *error =
      std::get_if<directional::geometry::SurfacePhaseFrontProductError>(&rejected);
  ASSERT_NE(nullptr, error);
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontProductErrorCode::
                DuplicateBoundedDiskRegion,
            error->code);
}

TEST(SurfaceCellsPhase10, CurvedBoundedDiskIsInvariantToFaceRowEnumeration) {
  const CurvedDiskFixture forward = make_curved_disk_fixture(false);
  const CurvedDiskFixture reversed = make_curved_disk_fixture(true);
  const auto forwardNetwork = directional::geometry::build_surface_cell_network(
      forward.vertices, forward.faces, forward.faceAxisX, forward.faceAxisY,
      forward.targetSize, forward.options);
  const auto reversedNetwork = directional::geometry::build_surface_cell_network(
      reversed.vertices, reversed.faces, reversed.faceAxisX, reversed.faceAxisY,
      reversed.targetSize, reversed.options);

  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            forwardNetwork.phaseFront.disposition())
      << curved_disk_factory_rejection_detail(forwardNetwork.phaseFront);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            reversedNetwork.phaseFront.disposition());
  EXPECT_EQ(forwardNetwork.phaseFront.product().gridU(),
            reversedNetwork.phaseFront.product().gridU());
  EXPECT_EQ(forwardNetwork.phaseFront.product().gridV(), reversedNetwork.phaseFront.product().gridV());
  EXPECT_EQ(forwardNetwork.phaseFront.product().cells().size(),
            reversedNetwork.phaseFront.product().cells().size());
  if (forwardNetwork.phaseFront.disposition() ==
      directional::geometry::SurfaceCellProducerDisposition::Produced) {
    EXPECT_EQ(curved_disk_phase_front_geometry_hash(forward, forwardNetwork),
              curved_disk_phase_front_geometry_hash(reversed, reversedNetwork));
  }
}

TEST(SurfaceCellsPhase10, CurvedBoundedDiskPreservesAuthoritativeHardBoundary) {
  const CurvedDiskFixture fixture = make_curved_disk_fixture();
  const auto network = directional::geometry::build_surface_cell_network(
      fixture.vertices, fixture.faces, fixture.faceAxisX, fixture.faceAxisY,
      fixture.targetSize, fixture.options);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition())
      << curved_disk_factory_rejection_detail(network.phaseFront);
  ASSERT_EQ(1U, network.phaseFront.product().boundedDiskBoundaryPhases().size());
  bool sawHardFeatureAuthority = false;
  for (const auto &run :
       network.phaseFront.product().boundedDiskBoundaryPhases().front().runs) {
    for (const auto &authority : run.edgeAuthority) {
      sawHardFeatureAuthority |= authority.hardFeature;
    }
  }
  EXPECT_TRUE(sawHardFeatureAuthority);

  std::size_t exteriorCount = 0;
  for (const auto &edge : network.phaseFront.product().edges()) {
    if (!edge.exterior) continue;
    ++exteriorCount;
    const auto &cells = network.phaseFront.product().cells();
    const auto owner = std::find_if(
        cells.begin(), cells.end(),
        [&](const auto &cell) { return cell.id == edge.filledCell; });
    ASSERT_NE(cells.end(), owner);
    const auto &cell = *owner;
    bool matchedSide = false;
    for (int side = 0; side < 4; ++side) {
      if (cell.lattice[static_cast<std::size_t>(side)].latticeCoordinate !=
              edge.fromLattice.latticeCoordinate ||
          cell.lattice[static_cast<std::size_t>((side + 1) % 4)]
                  .latticeCoordinate != edge.toLattice.latticeCoordinate) {
        continue;
      }
      matchedSide = true;
      for (const auto &segment :
           cell.boundaryPaths[static_cast<std::size_t>(side)]) {
        bool onHardBoundary = false;
        for (int corner = 0; corner < 3; ++corner) {
          if (std::abs(segment.startBarycentric[corner]) <= 1.0e-9 &&
              std::abs(segment.endBarycentric[corner]) <= 1.0e-9) {
            const int a = fixture.faces(segment.face, (corner + 1) % 3);
            const int b = fixture.faces(segment.face, (corner + 2) % 3);
            onHardBoundary =
                fixture.options.hardFeatureEdges.count(
                    test_source_edge_topology(a, b)) !=
                0U;
          }
        }
        EXPECT_TRUE(onHardBoundary);
      }
      break;
    }
    EXPECT_TRUE(matchedSide);
  }
  EXPECT_GT(exteriorCount, 0U);
}

TEST(SurfaceCellsPhase10, CurvedBoundedDiskInvalidReciprocalTransportFailsClosed) {
  const CurvedDiskFixture fixture = make_curved_disk_fixture();
  directional::TriMesh mesh;
  mesh.set_mesh(fixture.vertices, fixture.faces);
  auto crossField = directional::pipeline::finalize_surface_cell_raw_cross_field(
      mesh, curved_disk_raw_field(fixture));
  ASSERT_FALSE(crossField.edgeTransitions.empty());
  auto transition = std::find_if(
      crossField.edgeTransitions.begin(), crossField.edgeTransitions.end(),
      [&](const auto &candidate) {
        return candidate.firstFace >= 0 && candidate.secondFace >= 0;
      });
  ASSERT_NE(crossField.edgeTransitions.end(), transition);
  transition->matching += 1;

  const auto network = directional::geometry::build_surface_cell_network(
      fixture.vertices, fixture.faces, crossField, fixture.targetSize,
      fixture.options);
  EXPECT_EQ(directional::geometry::SurfaceCellProducerDisposition::Rejected,
            network.phaseFront.disposition());
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontFailureReason::
                InvalidBoundedDiskTransport,
            network.phaseFront.rejection_reason())
      << directional::geometry::surface_phase_front_failure_reason_name(
             network.phaseFront.rejection_reason());
  EXPECT_EQ(nullptr, network.phaseFront.produced_product());
}

TEST(SurfaceCellsPhase10, PhaseFrontComposesPlanarPeriodicAndCurvedDiskSheets) {
  directional::TriMesh plane;
  directional::TriMesh cylinder;
  ASSERT_TRUE(directional::readOBJ(
      directional::tests::benchmark_fixture_path("milestone-g/plane.obj").string(),
      plane));
  ASSERT_TRUE(directional::readOBJ(
      directional::tests::benchmark_fixture_path("milestone-g/cylinder.obj").string(),
      cylinder));
  const Eigen::MatrixXd planeRaw = read_rawfield_fixture(
      directional::tests::benchmark_fixture_path("milestone-g/plane.rawfield"),
      plane.F.rows());
  const Eigen::MatrixXd cylinderRaw = read_rawfield_fixture(
      directional::tests::benchmark_fixture_path("milestone-g/cylinder.rawfield"),
      cylinder.F.rows());
  const CurvedDiskFixture disk = make_curved_disk_fixture();
  const Eigen::MatrixXd diskRaw = curved_disk_raw_field(disk);

  const int planeVertices = static_cast<int>(plane.V.rows());
  const int cylinderVertices = static_cast<int>(cylinder.V.rows());
  const Eigen::Index planeFaces = plane.F.rows();
  const Eigen::Index cylinderFaces = cylinder.F.rows();
  Eigen::MatrixXd vertices(
      planeVertices + cylinderVertices + disk.vertices.rows(), 3);
  vertices.topRows(planeVertices) = plane.V;
  vertices.middleRows(planeVertices, cylinderVertices) = cylinder.V;
  vertices.middleRows(planeVertices, cylinderVertices).col(0).array() += 10.0;
  vertices.bottomRows(disk.vertices.rows()) = disk.vertices;
  vertices.bottomRows(disk.vertices.rows()).col(0).array() += 20.0;

  Eigen::MatrixXi faces(planeFaces + cylinderFaces + disk.faces.rows(), 3);
  faces.topRows(planeFaces) = plane.F;
  faces.middleRows(planeFaces, cylinderFaces) =
      (cylinder.F.array() + planeVertices).matrix();
  faces.bottomRows(disk.faces.rows()) =
      (disk.faces.array() + planeVertices + cylinderVertices).matrix();
  Eigen::MatrixXd rawField(planeRaw.rows() + cylinderRaw.rows() + diskRaw.rows(),
                           planeRaw.cols());
  rawField.topRows(planeRaw.rows()) = planeRaw;
  rawField.middleRows(planeRaw.rows(), cylinderRaw.rows()) = cylinderRaw;
  rawField.bottomRows(diskRaw.rows()) = diskRaw;

  directional::TriMesh mesh;
  mesh.set_mesh(vertices, faces);
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(mesh, rawField);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.resize(static_cast<std::size_t>(faces.rows()));
  options.sourceFaceSheets.resize(static_cast<std::size_t>(faces.rows()));
  for (int face = 0; face < faces.rows(); ++face) {
    const int sheet = face < planeFaces ? 0 : (face < planeFaces + cylinderFaces ? 1 : 2);
    options.sourceFaceComponents[static_cast<std::size_t>(face)] = sheet;
    options.sourceFaceSheets[static_cast<std::size_t>(face)] = sheet;
  }
  const int diskOffset = planeVertices + cylinderVertices;
  const auto addDiskBoundary = [&](const int a, const int b) {
    options.hardFeatureEdges.insert(
        test_source_edge_topology(diskOffset + a,
                                                             diskOffset + b));
  };
  for (int x = 0; x < 2; ++x) {
    addDiskBoundary(x, x + 1);
    addDiskBoundary(6 + x, 6 + x + 1);
  }
  for (int y = 0; y < 2; ++y) {
    addDiskBoundary(y * 3, (y + 1) * 3);
    addDiskBoundary(y * 3 + 2, (y + 1) * 3 + 2);
  }
  directional::geometry::AdaptiveFeatureMap features;
  directional::geometry::AdaptiveFeatureCurve boundary;
  boundary.id = 0;
  boundary.component = 2;
  boundary.closed = true;
  for (const int vertex : {0, 1, 2, 5, 8, 7, 6, 3, 0}) {
    boundary.vertices.push_back(diskOffset + vertex);
  }
  for (std::size_t i = 0; i + 1 < boundary.vertices.size(); ++i) {
    const int a = boundary.vertices[i];
    const int b = boundary.vertices[i + 1];
    directional::geometry::AdaptiveFeatureEdge edge;
    edge.vertices = {a, b};
    edge.edgeClass = directional::geometry::AdaptiveFeatureClass::Hard;
    edge.component = 2;
    edge.curve = boundary.id;
    for (int f = 0; f < faces.rows(); ++f) {
      bool hasA = false;
      bool hasB = false;
      for (int c = 0; c < 3; ++c) {
        hasA |= faces(f, c) == a;
        hasB |= faces(f, c) == b;
      }
      if (hasA && hasB) edge.incidentFaces.push_back(f);
    }
    if (edge.incidentFaces.size() != 1U) {
      throw std::runtime_error("Combined curved-disk rail is not a boundary edge");
    }
    boundary.edges.push_back(static_cast<int>(features.edges.size()));
    features.edges.push_back(std::move(edge));
  }
  features.curves.push_back(std::move(boundary));
  const auto built = directional::pipeline::build_authoritative_surface_cell_rails(
      mesh, features);
  if (!built.is_produced() || built.product().rails.size() != 1U ||
      !built.product().rails.front().closed) {
    throw std::runtime_error("Combined curved-disk rail production failed");
  }
  options.authoritativeRails = built.product().rails;
  const auto provenance = directional::pipeline::hard_rail_source_provenance_from_rails(
      options.authoritativeRails, static_cast<std::size_t>(vertices.rows()));
  if (!provenance || provenance->closedChains.empty() ||
      directional::pipeline::hard_feature_edge_keys_from_rails(
          options.authoritativeRails, static_cast<std::size_t>(vertices.rows())) !=
          options.hardFeatureEdges) {
    throw std::runtime_error("Combined curved-disk hard rail authority is incomplete");
  }
  options.hardRailTerminalContacts = provenance->terminalContacts;
  options.hardRailClosedChains = provenance->closedChains;
  options.hardRailOpenChains = provenance->openChains;
  const Eigen::VectorXd targetSize = Eigen::VectorXd::Constant(vertices.rows(), 0.25);
  const auto network = build_phase10_with_source_atlas(
      mesh, crossField, targetSize, options);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition())
      << curved_disk_factory_rejection_detail(network.phaseFront)
      << " site="
      << (network.phaseFront.rejection()
              ? network.phaseFront.rejection()->publishedProductSourceAuthoritySite
              : std::string{});

  using SourceScope = std::pair<directional::authority::SourceComponentId,
                                directional::authority::IsolationSheetId>;
  std::map<SourceScope, int> cellsBySheet;
  for (const auto &cell : network.phaseFront.product().cells()) {
    const auto sheet = phase_front_single_sheet(network.phaseFront, cell);
    ASSERT_TRUE(sheet.has_value());
    ++cellsBySheet[{phase_front_component(network.phaseFront, cell), sheet.value()}];
  }
  ASSERT_EQ(3U, cellsBySheet.size());
  EXPECT_GT(cellsBySheet.at({test_source_component_id(0), test_isolation_sheet_id(0)}), 0);
  EXPECT_GT(cellsBySheet.at({test_source_component_id(1), test_isolation_sheet_id(1)}), 0);
  EXPECT_GT(cellsBySheet.at({test_source_component_id(2), test_isolation_sheet_id(2)}), 0);
  ASSERT_EQ(1U, network.phaseFront.product().periodicHolonomies().size());
  const auto periodicSheet = phase_front_single_sheet(
      network.phaseFront,
      network.phaseFront.product().periodicHolonomies().front());
  ASSERT_TRUE(periodicSheet.has_value());
  EXPECT_EQ(test_isolation_sheet_id(1), periodicSheet.value());
}

TEST(SurfaceCellsPhase10,
     PolygonalCurvedDiskRetainsPeriodicAuthorityWithoutPartialSheetCells) {
  directional::TriMesh plane;
  directional::TriMesh cylinder;
  ASSERT_TRUE(directional::readOBJ(
      directional::tests::benchmark_fixture_path("milestone-g/plane.obj").string(),
      plane));
  ASSERT_TRUE(directional::readOBJ(
      directional::tests::benchmark_fixture_path("milestone-g/cylinder.obj").string(),
      cylinder));
  const Eigen::MatrixXd planeRaw = read_rawfield_fixture(
      directional::tests::benchmark_fixture_path("milestone-g/plane.rawfield"),
      plane.F.rows());
  const Eigen::MatrixXd cylinderRaw = read_rawfield_fixture(
      directional::tests::benchmark_fixture_path("milestone-g/cylinder.rawfield"),
      cylinder.F.rows());
  const CurvedDiskFixture disk = make_polygonal_curved_disk_fixture();
  const Eigen::MatrixXd diskRaw = curved_disk_raw_field(disk);

  const int planeVertices = static_cast<int>(plane.V.rows());
  const int cylinderVertices = static_cast<int>(cylinder.V.rows());
  const Eigen::Index planeFaces = plane.F.rows();
  const Eigen::Index cylinderFaces = cylinder.F.rows();
  Eigen::MatrixXd vertices(
      planeVertices + cylinderVertices + disk.vertices.rows(), 3);
  vertices.topRows(planeVertices) = plane.V;
  vertices.middleRows(planeVertices, cylinderVertices) = cylinder.V;
  vertices.middleRows(planeVertices, cylinderVertices).col(0).array() += 10.0;
  vertices.bottomRows(disk.vertices.rows()) = disk.vertices;
  vertices.bottomRows(disk.vertices.rows()).col(0).array() += 20.0;

  Eigen::MatrixXi faces(planeFaces + cylinderFaces + disk.faces.rows(), 3);
  faces.topRows(planeFaces) = plane.F;
  faces.middleRows(planeFaces, cylinderFaces) =
      (cylinder.F.array() + planeVertices).matrix();
  faces.bottomRows(disk.faces.rows()) =
      (disk.faces.array() + planeVertices + cylinderVertices).matrix();
  Eigen::MatrixXd rawField(planeRaw.rows() + cylinderRaw.rows() + diskRaw.rows(),
                           planeRaw.cols());
  rawField.topRows(planeRaw.rows()) = planeRaw;
  rawField.middleRows(planeRaw.rows(), cylinderRaw.rows()) = cylinderRaw;
  rawField.bottomRows(diskRaw.rows()) = diskRaw;

  directional::TriMesh mesh;
  mesh.set_mesh(vertices, faces);
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(mesh, rawField);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.resize(static_cast<std::size_t>(faces.rows()));
  options.sourceFaceSheets.resize(static_cast<std::size_t>(faces.rows()));
  for (int face = 0; face < faces.rows(); ++face) {
    const int sheet = face < planeFaces
                          ? 0
                          : (face < planeFaces + cylinderFaces ? 1 : 2);
    options.sourceFaceComponents[static_cast<std::size_t>(face)] = sheet;
    options.sourceFaceSheets[static_cast<std::size_t>(face)] = sheet;
  }
  const int diskOffset = planeVertices + cylinderVertices;
  for (const auto edge : std::array<std::array<int, 2>, 6>{{
           {{0, 1}}, {{1, 2}}, {{2, 3}},
           {{3, 4}}, {{4, 5}}, {{5, 0}}}}) {
    options.hardFeatureEdges.insert(
        test_source_edge_topology(
            diskOffset + edge[0], diskOffset + edge[1]));
  }
  const Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(vertices.rows(), 0.25);
  const auto network = build_phase10_with_source_atlas(
      mesh, crossField, targetSize, options);

  EXPECT_EQ(directional::geometry::SurfaceCellProducerDisposition::Rejected,
            network.phaseFront.disposition());
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontFailureReason::
                InvalidBoundedDiskFrontPairing,
            network.phaseFront.rejection_reason())
      << directional::geometry::surface_phase_front_failure_reason_name(
             network.phaseFront.rejection_reason());
  ASSERT_NE(nullptr, network.phaseFront.rejection());
  EXPECT_EQ(-1, network.phaseFront.rejection()->cell);
  EXPECT_EQ(-1, network.phaseFront.rejection()->side);
  EXPECT_EQ(nullptr, network.phaseFront.produced_product())
      << "rejected producer outcomes must not expose partial authority";

}

TEST(SurfaceCellsPhase10,
     PhaseFrontComposesBoundedAndPeriodicAuthoritativeSheets) {
  directional::TriMesh plane;
  directional::TriMesh cylinder;
  ASSERT_TRUE(directional::readOBJ(
      directional::tests::benchmark_fixture_path("milestone-g/plane.obj").string(),
      plane));
  ASSERT_TRUE(directional::readOBJ(
      directional::tests::benchmark_fixture_path("milestone-g/cylinder.obj").string(),
      cylinder));
  const Eigen::MatrixXd planeRaw = read_rawfield_fixture(
      directional::tests::benchmark_fixture_path("milestone-g/plane.rawfield"),
      plane.F.rows());
  const Eigen::MatrixXd cylinderRaw = read_rawfield_fixture(
      directional::tests::benchmark_fixture_path("milestone-g/cylinder.rawfield"),
      cylinder.F.rows());

  Eigen::MatrixXd vertices(plane.V.rows() + cylinder.V.rows(), 3);
  vertices.topRows(plane.V.rows()) = plane.V;
  vertices.bottomRows(cylinder.V.rows()) = cylinder.V;
  vertices.bottomRows(cylinder.V.rows()).col(0).array() += 10.0;
  Eigen::MatrixXi faces(plane.F.rows() + cylinder.F.rows(), 3);
  faces.topRows(plane.F.rows()) = plane.F;
  faces.bottomRows(cylinder.F.rows()) =
      (cylinder.F.array() + plane.V.rows()).matrix();
  Eigen::MatrixXd rawField(planeRaw.rows() + cylinderRaw.rows(), planeRaw.cols());
  rawField.topRows(planeRaw.rows()) = planeRaw;
  rawField.bottomRows(cylinderRaw.rows()) = cylinderRaw;

  directional::TriMesh mesh;
  mesh.set_mesh(vertices, faces);
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(mesh, rawField);
  const Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(mesh.V.rows(), 0.25);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.resize(static_cast<std::size_t>(mesh.F.rows()));
  options.sourceFaceSheets.resize(static_cast<std::size_t>(mesh.F.rows()));
  for (int face = 0; face < mesh.F.rows(); ++face) {
    const bool onPlane = face < plane.F.rows();
    options.sourceFaceComponents[static_cast<std::size_t>(face)] = onPlane ? 0 : 1;
    options.sourceFaceSheets[static_cast<std::size_t>(face)] = onPlane ? 0 : 1;
  }

  const auto network = build_phase10_with_source_atlas(
      mesh, crossField, targetSize, options);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             network.phaseFront.rejection_reason());
  ASSERT_TRUE(network.phaseFront.is_produced());
  ASSERT_EQ(1U, network.phaseFront.product().periodicHolonomies().size());
  EXPECT_EQ(test_source_component_id(1), phase_front_component(
                   network.phaseFront,
                   network.phaseFront.product().periodicHolonomies().front()));
  const auto periodicSheet = phase_front_single_sheet(
      network.phaseFront,
      network.phaseFront.product().periodicHolonomies().front());
  ASSERT_TRUE(periodicSheet.has_value());
  EXPECT_EQ(test_isolation_sheet_id(1), periodicSheet.value());

  using SourceScope = std::pair<directional::authority::SourceComponentId,
                                directional::authority::IsolationSheetId>;
  std::map<SourceScope, int> cellsBySheet;
  for (const auto &cell : network.phaseFront.product().cells()) {
    const auto sheet = phase_front_single_sheet(network.phaseFront, cell);
    ASSERT_TRUE(sheet.has_value());
    ++cellsBySheet[{phase_front_component(network.phaseFront, cell), sheet.value()}];
  }
  ASSERT_EQ(2U, cellsBySheet.size());
  EXPECT_GT(cellsBySheet.at({test_source_component_id(0), test_isolation_sheet_id(0)}), 0);
  EXPECT_GT(cellsBySheet.at({test_source_component_id(1), test_isolation_sheet_id(1)}), 0);
}

TEST(SurfaceCellsPhase10,
     PhaseFrontProducedThenUnsupportedSheetFailsClosedWithoutPartialAuthority) {
  const auto build = [](const bool reverseFaces) {
    Eigen::MatrixXd vertices(8, 3);
    vertices << 0.0, 0.0, 0.0,
                1.0, 0.0, 0.0,
                1.0, 1.0, 0.0,
                0.0, 1.0, 0.0,
                0.0, 0.0, 3.0,
                1.0, 0.0, 3.0,
                0.5, 0.9, 3.0,
                0.5, 0.3, 3.8;
    Eigen::MatrixXi faces(6, 3);
    faces << 0, 1, 2,
             0, 2, 3,
             4, 6, 5,
             4, 5, 7,
             5, 6, 7,
             6, 4, 7;
    if (reverseFaces) {
      faces = faces.colwise().reverse().eval();
    }

    Eigen::MatrixXd faceAxisX(faces.rows(), 3);
    Eigen::MatrixXd faceAxisY(faces.rows(), 3);
    for (int face = 0; face < faces.rows(); ++face) {
      const Eigen::RowVector3d a = vertices.row(faces(face, 0));
      const Eigen::RowVector3d b = vertices.row(faces(face, 1));
      const Eigen::RowVector3d c = vertices.row(faces(face, 2));
      Eigen::RowVector3d normal = (b - a).cross(c - a);
      normal.normalize();
      Eigen::RowVector3d reference =
          std::abs(normal.z()) < 0.9 ? Eigen::RowVector3d(0.0, 0.0, 1.0)
                                     : Eigen::RowVector3d(1.0, 0.0, 0.0);
      Eigen::RowVector3d axisX = reference - reference.dot(normal) * normal;
      axisX.normalize();
      Eigen::RowVector3d axisY = normal.cross(axisX);
      axisY.normalize();
      faceAxisX.row(face) = axisX;
      faceAxisY.row(face) = axisY;
    }

    directional::geometry::SurfaceCellTracingOptions options;
    options.sourceFaceComponents.resize(static_cast<std::size_t>(faces.rows()));
    options.sourceFaceSheets.resize(static_cast<std::size_t>(faces.rows()));
    for (int face = 0; face < faces.rows(); ++face) {
      const bool planeFace = faces(face, 0) < 4 && faces(face, 1) < 4 &&
                             faces(face, 2) < 4;
      options.sourceFaceComponents[static_cast<std::size_t>(face)] =
          planeFace ? 0 : 1;
      options.sourceFaceSheets[static_cast<std::size_t>(face)] =
          planeFace ? 0 : 1;
    }
    const Eigen::VectorXd targetSize =
        Eigen::VectorXd::Constant(vertices.rows(), 0.25);
    // The unsupported-sheet negative still needs independently original-source
    // A2/A3 authority; otherwise a missing-atlas gate can mask its first
    // unsupported-region rejection. Use the same unmodified face axes.
    directional::TriMesh mesh;
    mesh.set_mesh(vertices, faces);
    Eigen::MatrixXd rawField(faces.rows(), 12);
    for (int face = 0; face < faces.rows(); ++face) {
      rawField.block(face, 0, 1, 3) = faceAxisX.row(face);
      rawField.block(face, 3, 1, 3) = faceAxisY.row(face);
      rawField.block(face, 6, 1, 3) = -faceAxisX.row(face);
      rawField.block(face, 9, 1, 3) = -faceAxisY.row(face);
    }
    const auto originalField =
        directional::pipeline::finalize_surface_cell_raw_cross_field(mesh, rawField);
    const auto sourceAuthority =
        directional::geometry::surface_cell_tracing_detail::
            build_source_topology_regions(mesh.F, options);
    if (!sourceAuthority) {
      throw std::runtime_error("unsupported-sheet source A2 unavailable");
    }
    auto sourceAtlas = directional::authority::FieldTransportAtlas::make(
        mesh, *sourceAuthority, options.hardFeatureEdges, originalField);
    if (!sourceAtlas) {
      throw std::runtime_error("unsupported-sheet source A3 unavailable");
    }
    auto boundOptions = options;
    boundOptions.fieldTransportAtlas = &sourceAtlas.value();
    auto network = directional::geometry::build_surface_cell_network(
        vertices, faces, faceAxisX, faceAxisY, targetSize, boundOptions);
    return std::make_pair(std::move(network), std::move(options));
  };

  const auto forward = build(false);
  const auto reverse = build(true);
  for (const auto *built : {&forward, &reverse}) {
    const auto &network = built->first;
    const auto &options = built->second;
    EXPECT_EQ(directional::geometry::SurfaceCellProducerDisposition::Rejected,
              network.phaseFront.disposition());
    EXPECT_EQ(directional::geometry::SurfacePhaseFrontFailureReason::
                  UnsupportedSourceSheetTopology,
              network.phaseFront.rejection_reason())
        << directional::geometry::surface_phase_front_failure_reason_name(
               network.phaseFront.rejection_reason());
    EXPECT_FALSE(network.phaseFront.is_produced());
    EXPECT_EQ(nullptr, network.phaseFront.produced_product());
    ASSERT_GE(phase_front_rejection(network.phaseFront).face, 0);
    ASSERT_LT(phase_front_rejection(network.phaseFront).face,
              static_cast<int>(options.sourceFaceSheets.size()));
    EXPECT_EQ(1, options.sourceFaceComponents[
                     static_cast<std::size_t>(phase_front_rejection(network.phaseFront).face)]);
    EXPECT_EQ(1, options.sourceFaceSheets[
                     static_cast<std::size_t>(phase_front_rejection(network.phaseFront).face)]);
  }
}

directional::authority::TopologyRegionId test_topology_region(const int value) {
  const auto id = directional::authority::TopologyRegionId::from_index(value, 64);
  if (!id) throw std::runtime_error("Invalid test topology-region id.");
  return id.value();
}

directional::authority::CanonicalRoute test_interior_route(
    std::initializer_list<std::array<int, 3>> steps) {
  std::vector<directional::authority::TransitionStep> observed;
  observed.reserve(steps.size());
  for (const auto &step : steps) {
    const auto first = directional::authority::SourceVertexId::from_index(step[0], 4096);
    const auto second = directional::authority::SourceVertexId::from_index(step[1], 4096);
    const auto transition =
        directional::authority::InteriorTransitionId::from_index(step[2], 4096);
    if (!first || !second || !transition) {
      throw std::runtime_error("Invalid test route authority.");
    }
    const auto topology = directional::authority::SourceEdgeTopologyKey::make(
        first.value(), second.value());
    if (!topology) throw std::runtime_error("Degenerate test route topology.");
    const auto typedStep = directional::authority::TransitionStep::interior(
        topology.value(), transition.value(),
        directional::authority::GridAutomorphism::identity(),
        directional::authority::Orientation::Forward);
    if (!typedStep) throw std::runtime_error("Invalid test route step.");
    observed.push_back(typedStep.value());
  }
  return directional::authority::CanonicalRoute::from_observed_steps(
      std::move(observed));
}

std::pair<
    std::vector<directional::authority::PeriodicCarrierStepIdentity>,
    std::vector<directional::authority::PeriodicCarrierStepIdentity>>
independent_periodic_carrier_identity(
    const directional::authority::CanonicalRoute &route,
    const directional::authority::CanonicalRoute &cutRoute) {
  const auto carrier = [](const directional::authority::CanonicalRoute &value) {
    std::vector<directional::authority::PeriodicCarrierStepIdentity> result;
    result.reserve(value.steps().size());
    for (const auto &step : value.oriented_steps()) {
      result.push_back({
          step.kind() == directional::authority::TransitionStepKind::Boundary
              ? directional::authority::PeriodicCarrierStepKind::Boundary
              : directional::authority::PeriodicCarrierStepKind::Interior,
          step.topology(), step.interior()});
    }
    return result;
  };
  auto generator = carrier(route);
  auto cut = carrier(cutRoute);
  auto reversedGenerator = generator;
  auto reversedCut = cut;
  std::reverse(reversedGenerator.begin(), reversedGenerator.end());
  std::reverse(reversedCut.begin(), reversedCut.end());
  if (std::tie(reversedGenerator, reversedCut) < std::tie(generator, cut)) {
    generator = std::move(reversedGenerator);
    cut = std::move(reversedCut);
  }
  return {std::move(generator), std::move(cut)};
}

directional::geometry::SurfacePeriodicHolonomy test_periodic_holonomy(
    const directional::authority::TopologyRegionId region,
    const directional::authority::GridAutomorphism &action,
    const directional::authority::CanonicalRoute &route,
    const directional::authority::CanonicalRoute &cutRoute) {
  auto result = directional::geometry::SurfacePeriodicHolonomy::make(
      region, action, route, cutRoute);
  auto *value =
      std::get_if<directional::geometry::SurfacePeriodicHolonomy>(&result);
  if (value == nullptr) {
    throw std::runtime_error("Invalid test periodic relation.");
  }
  return std::move(*value);
}

TEST(SurfaceCellsPhase10,
     PeriodicHolonomyReverseDescriptionCanonicalizesWithoutDuplicateGenerator) {
  using directional::geometry::SurfacePeriodicHolonomy;
  using directional::geometry::SurfacePeriodicHolonomyInsertStatus;
  using directional::geometry::surface_cell_tracing_detail::insert_periodic_holonomy;

  const auto route = test_interior_route({{0, 1, 4}, {1, 2, 6},
                                          {2, 3, 8}, {3, 4, 10}});
  const auto cutRoute = test_interior_route({{4, 5, 12}, {5, 6, 14}});
  const directional::authority::GridAutomorphism action{
      directional::authority::QuarterTurn{}, {8, 0}};
  SurfacePeriodicHolonomy forward =
      test_periodic_holonomy(test_topology_region(2), action, route, cutRoute);
  SurfacePeriodicHolonomy reverse = test_periodic_holonomy(
      test_topology_region(2), action.checked_inverse().value(), route.reversed(),
      cutRoute.reversed());

  const auto expectedCarrier =
      independent_periodic_carrier_identity(route, cutRoute);
  EXPECT_EQ(forward.id(), reverse.id());
  EXPECT_EQ(test_topology_region(2), forward.id().region());
  EXPECT_EQ(expectedCarrier.first, forward.id().generator_carrier());
  EXPECT_EQ(expectedCarrier.second, forward.id().cut_carrier());

  std::vector<SurfacePeriodicHolonomy> relations;
  EXPECT_EQ(SurfacePeriodicHolonomyInsertStatus::Inserted,
            insert_periodic_holonomy(relations, forward));
  EXPECT_EQ(SurfacePeriodicHolonomyInsertStatus::Equivalent,
            insert_periodic_holonomy(relations, reverse));
  ASSERT_EQ(1U, relations.size());
  EXPECT_EQ(8, relations.front().action().shift.x);
  EXPECT_EQ(0, relations.front().action().shift.y);
}

TEST(SurfaceCellsPhase10,
     PeriodicHolonomyDistinctTopologyRegionsRetainEveryRelation) {
  using directional::geometry::SurfacePeriodicHolonomy;
  using directional::geometry::SurfacePeriodicHolonomyInsertStatus;
  using directional::geometry::surface_cell_tracing_detail::insert_periodic_holonomy;

  const auto makeRelation = [](const int region, const int routeBase) {
    return test_periodic_holonomy(
        test_topology_region(region),
        directional::authority::GridAutomorphism{
            directional::authority::QuarterTurn{}, {6, 0}},
        test_interior_route({{routeBase, routeBase + 1, routeBase + 10}}),
        test_interior_route({{routeBase + 2, routeBase + 3, routeBase + 11}}));
  };

  std::vector<SurfacePeriodicHolonomy> relations;
  EXPECT_EQ(SurfacePeriodicHolonomyInsertStatus::Inserted,
            insert_periodic_holonomy(relations, makeRelation(3, 30)));
  ASSERT_EQ(1U, relations.size());
  const auto firstOwner = relations.front().id();

  EXPECT_EQ(SurfacePeriodicHolonomyInsertStatus::Inserted,
            insert_periodic_holonomy(relations, makeRelation(1, 10)));
  ASSERT_EQ(2U, relations.size());
  EXPECT_EQ(test_topology_region(1), relations[0].sourceTopologyRegion());
  EXPECT_EQ(test_topology_region(3), relations[1].sourceTopologyRegion());
  EXPECT_NE(relations[0].id(), relations[1].id());
  EXPECT_EQ(firstOwner, relations[1].id())
      << "adding a relation must not renumber an existing typed owner";
}

TEST(SurfaceCellsPhase10,
     PeriodicHolonomySameRegionTopologyDistinctRelationsAreRetained) {
  using directional::geometry::SurfacePeriodicHolonomy;
  using directional::geometry::SurfacePeriodicHolonomyInsertStatus;
  using directional::geometry::surface_cell_tracing_detail::insert_periodic_holonomy;

  const auto makeRelation = [](const int base) {
    return test_periodic_holonomy(
        test_topology_region(0),
        directional::authority::GridAutomorphism{
            directional::authority::QuarterTurn{}, {4, 0}},
        test_interior_route({{base, base + 1, base + 10}}),
        test_interior_route({{base + 2, base + 3, base + 11}}));
  };

  const auto relationA = makeRelation(1);
  const auto relationB = makeRelation(5);
  ASSERT_NE(relationA.id(), relationB.id());
  const std::set<directional::authority::PeriodicRelationId> expectedIds{
      relationA.id(), relationB.id()};

  for (const bool reversed : {false, true}) {
    std::vector<SurfacePeriodicHolonomy> relations;
    auto first = relationA;
    auto second = relationB;
    if (reversed) std::swap(first, second);
    EXPECT_EQ(SurfacePeriodicHolonomyInsertStatus::Inserted,
              insert_periodic_holonomy(relations, first));
    EXPECT_EQ(SurfacePeriodicHolonomyInsertStatus::Inserted,
              insert_periodic_holonomy(relations, second));
    ASSERT_EQ(2U, relations.size());
    std::set<directional::authority::PeriodicRelationId> actualIds;
    for (const auto &relation : relations) actualIds.insert(relation.id());
    EXPECT_EQ(expectedIds, actualIds);
  }
}

TEST(SurfaceCellsPhase10,
     PeriodicHolonomyConflictingTransportFailsClosed) {
  using directional::geometry::SurfacePeriodicHolonomy;
  using directional::geometry::SurfacePeriodicHolonomyInsertStatus;
  using directional::geometry::surface_cell_tracing_detail::insert_periodic_holonomy;

  const auto route = test_interior_route({{0, 1, 1}, {1, 2, 2}});
  const auto cutRoute = test_interior_route({{2, 3, 3}});
  SurfacePeriodicHolonomy first = test_periodic_holonomy(
      test_topology_region(0),
      directional::authority::GridAutomorphism{
          directional::authority::QuarterTurn{}, {4, 0}},
      route, cutRoute);
  SurfacePeriodicHolonomy conflicting = test_periodic_holonomy(
      test_topology_region(0),
      directional::authority::GridAutomorphism{
          directional::authority::QuarterTurn::from_integer(1), {0, 4}},
      route, cutRoute);
  EXPECT_EQ(first.id(), conflicting.id())
      << "transport/action is relation value, not canonical identity";

  std::vector<SurfacePeriodicHolonomy> relations;
  EXPECT_EQ(SurfacePeriodicHolonomyInsertStatus::Inserted,
            insert_periodic_holonomy(relations, first));
  EXPECT_EQ(SurfacePeriodicHolonomyInsertStatus::Incompatible,
            insert_periodic_holonomy(relations, conflicting));
}

struct PeriodicHolonomyRouteStep {
  int sourceFace = -1;
  int targetFace = -1;
  directional::authority::SourceEdgeTopologyKey currentTopology;
  directional::authority::SourceEdgeTopologyKey correspondenceTopology;
  // Representation-only packed key retained solely for the independent compact-ID
  // oracle. It is never compared with produced route authority. The packed-edge-key
  // family is explicitly deferred to the unit-3 candidate recorded by C-R2-06.
  std::uint64_t packedCurrentTopologyForCompactId = 0;
};

struct PeriodicHolonomyRouteFixture {
  directional::TriMesh mesh;
  Eigen::MatrixXd rawField;
  directional::fields::CrossFieldResult authoritativeField;
  std::vector<PeriodicHolonomyRouteStep> expectedRoute;
};

std::vector<std::vector<int>> periodic_cylinder_vertex_rings() {
  return {
      {0, 1, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30},
      {3, 2, 5, 7, 9, 11, 13, 15, 17, 19, 21, 23, 25, 27, 29, 31},
      {33, 32, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47},
      {49, 48, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63},
      {65, 64, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79}};
}

PeriodicHolonomyRouteStep periodic_route_step(
    const int sourceFace, const int targetFace, const int currentFirstVertex,
    const int currentSecondVertex, const int correspondenceFirstVertex,
    const int correspondenceSecondVertex) {
  return {
      sourceFace,
      targetFace,
      test_source_edge_topology(currentFirstVertex, currentSecondVertex),
      test_source_edge_topology(correspondenceFirstVertex,
                                correspondenceSecondVertex),
      (static_cast<std::uint64_t>(std::min(currentFirstVertex, currentSecondVertex)) << 32U) |
          static_cast<std::uint64_t>(std::max(currentFirstVertex, currentSecondVertex))};
}

std::vector<PeriodicHolonomyRouteStep> expected_forward_periodic_route() {
  const auto rings = periodic_cylinder_vertex_rings();
  const auto &bottom = rings[0];
  const auto &top = rings[1];
  std::vector<PeriodicHolonomyRouteStep> route;
  route.reserve(32);
  const auto append = [&](const int sourceFace, const int targetFace,
                          const int firstVertex, const int secondVertex) {
    route.push_back(periodic_route_step(
        sourceFace, targetFace, firstVertex, secondVertex, firstVertex,
        secondVertex));
  };

  append(0, 1, bottom[0], top[1]);
  append(1, 30, bottom[0], top[0]);
  for (int strip = 15; strip >= 1; --strip) {
    append(2 * strip, 2 * strip + 1, bottom[strip],
           top[(strip + 1) % 16]);
    append(2 * strip + 1, 2 * (strip - 1), bottom[strip], top[strip]);
  }
  return route;
}

PeriodicHolonomyRouteFixture make_periodic_holonomy_route_fixture() {
  PeriodicHolonomyRouteFixture fixture;
  const auto meshPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.obj");
  const auto fieldPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.rawfield");
  if (!directional::readOBJ(meshPath.string(), fixture.mesh)) {
    throw std::runtime_error("Could not load the committed cylinder fixture.");
  }
  fixture.rawField =
      read_rawfield_fixture(fieldPath, fixture.mesh.F.rows());
  fixture.authoritativeField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          fixture.mesh, fixture.rawField);
  fixture.expectedRoute = expected_forward_periodic_route();
  return fixture;
}

PeriodicHolonomyRouteFixture reflect_periodic_holonomy_route_fixture(
    const PeriodicHolonomyRouteFixture &source) {
  const auto rings = periodic_cylinder_vertex_rings();
  std::vector<int> oldToNew(static_cast<std::size_t>(source.mesh.V.rows()), -1);
  Eigen::MatrixXd vertices = source.mesh.V;
  for (const auto &ring : rings) {
    for (int position = 0; position < 16; ++position) {
      const int oldVertex = ring[static_cast<std::size_t>(position)];
      const int newVertex =
          ring[static_cast<std::size_t>((16 - position) % 16)];
      oldToNew[static_cast<std::size_t>(oldVertex)] = newVertex;
      vertices.row(newVertex) = source.mesh.V.row(oldVertex);
    }
  }
  if (std::find(oldToNew.begin(), oldToNew.end(), -1) != oldToNew.end()) {
    throw std::runtime_error("Incomplete reflected cylinder vertex authority.");
  }

  Eigen::MatrixXi faces = source.mesh.F;
  for (int face = 0; face < faces.rows(); ++face) {
    for (int corner = 0; corner < 3; ++corner) {
      faces(face, corner) =
          oldToNew[static_cast<std::size_t>(source.mesh.F(face, corner))];
    }
  }

  PeriodicHolonomyRouteFixture reflected;
  reflected.mesh.set_mesh(vertices, faces);
  reflected.rawField = source.rawField;
  reflected.authoritativeField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          reflected.mesh, reflected.rawField);

  const auto &bottom = rings[0];
  const auto &top = rings[1];
  const auto append = [&](const int sourceFace, const int targetFace,
                          const int oldFirstVertex,
                          const int oldSecondVertex) {
    reflected.expectedRoute.push_back(periodic_route_step(
        sourceFace, targetFace,
        oldToNew[static_cast<std::size_t>(oldFirstVertex)],
        oldToNew[static_cast<std::size_t>(oldSecondVertex)], oldFirstVertex,
        oldSecondVertex));
  };
  reflected.expectedRoute.reserve(32);
  append(30, 1, bottom[0], top[0]);
  for (int strip = 0; strip <= 14; ++strip) {
    append(2 * strip + 1, 2 * strip, bottom[strip],
           top[(strip + 1) % 16]);
    append(2 * strip, 2 * (strip + 1) + 1, bottom[strip + 1],
           top[strip + 1]);
  }
  append(31, 30, bottom[15], top[0]);
  return reflected;
}

PeriodicHolonomyRouteFixture reorder_periodic_holonomy_faces(
    const PeriodicHolonomyRouteFixture &source) {
  PeriodicHolonomyRouteFixture reordered;
  const int faceCount = static_cast<int>(source.mesh.F.rows());
  Eigen::MatrixXi faces(faceCount, 3);
  reordered.rawField.resize(source.rawField.rows(), source.rawField.cols());
  std::vector<int> oldToNewFace(static_cast<std::size_t>(faceCount), -1);
  for (int oldFace = 0; oldFace < faceCount; ++oldFace) {
    const int newFace = faceCount - 1 - oldFace;
    oldToNewFace[static_cast<std::size_t>(oldFace)] = newFace;
    faces.row(newFace) = source.mesh.F.row(oldFace);
    reordered.rawField.row(newFace) = source.rawField.row(oldFace);
  }
  reordered.mesh.set_mesh(source.mesh.V, faces);
  reordered.authoritativeField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          reordered.mesh, reordered.rawField);
  reordered.expectedRoute = source.expectedRoute;
  for (auto &step : reordered.expectedRoute) {
    step.sourceFace =
        oldToNewFace[static_cast<std::size_t>(step.sourceFace)];
    step.targetFace =
        oldToNewFace[static_cast<std::size_t>(step.targetFace)];
  }
  return reordered;
}

bool assign_directed_matching(
    directional::fields::CrossFieldResult &field,
    const PeriodicHolonomyRouteStep &step, const int matching) {
  auto *transition = transition_for_edge(field, step.currentTopology);
  if (transition == nullptr) return false;
  if (transition->firstFace == step.sourceFace &&
      transition->secondFace == step.targetFace) {
    transition->matching = matching;
    return true;
  }
  if (transition->firstFace == step.targetFace &&
      transition->secondFace == step.sourceFace) {
    transition->matching = -matching;
    return true;
  }
  return false;
}

directional::fields::CrossFieldResult balanced_periodic_route_field(
    const PeriodicHolonomyRouteFixture &fixture) {
  if (fixture.expectedRoute.size() != 32U ||
      fixture.expectedRoute[0].targetFace != fixture.expectedRoute[1].sourceFace) {
    throw std::runtime_error("Unexpected periodic route gauge face.");
  }
  const int gaugeFace = fixture.expectedRoute[0].targetFace;
  if (gaugeFace < 0 || gaugeFace >= fixture.mesh.F.rows()) {
    throw std::runtime_error("Periodic route gauge face is outside source mesh.");
  }
  auto field = fixture.authoritativeField;
  std::array<directional::fields::CrossFieldEdgeTransition *, 3> edges{};
  for (int corner = 0; corner < 3; ++corner) {
    const auto topology = test_source_edge_topology(
        fixture.mesh.F(gaugeFace, corner),
        fixture.mesh.F(gaugeFace, (corner + 1) % 3));
    auto *edge = transition_for_edge(field, topology);
    if (edge == nullptr ||
        (edge->firstFace != gaugeFace && edge->secondFace != gaugeFace) ||
        edge->firstFace < 0 || edge->secondFace < 0 ||
        edge->matching != 0 || edge->sourceEdge < 0 ||
        edge->sourceEdge >= field.matching.size() ||
        field.matching[edge->sourceEdge] != 0) {
      throw std::runtime_error(
          "Periodic route face gauge requires three zero interior matchings.");
    }
    edges[static_cast<std::size_t>(corner)] = edge;
  }
  for (auto *edge : edges) {
    // The gauge difference g(to)-g(from) is +1 into this face, -1 out.
    edge->matching += edge->secondFace == gaugeFace ? 1 : -1;
    field.matching[edge->sourceEdge] = edge->matching;
  }

  const Eigen::RowVector3d primary = field.primaryDirections.row(gaugeFace);
  const Eigen::RowVector3d secondary = field.secondaryDirections.row(gaugeFace);
  field.primaryDirections.row(gaugeFace) = -secondary;
  field.secondaryDirections.row(gaugeFace) = primary;
  const Eigen::Matrix<double, 1, 12> original = field.rawField.row(gaugeFace);
  for (int branch = 0; branch < 4; ++branch) {
    field.rawField.block(gaugeFace, 3 * branch, 1, 3) =
        original.block(0, 3 * ((branch + 3) % 4), 1, 3);
  }
  return field;
}

std::optional<directional::authority::QuarterTurn> periodic_route_rotation(
    const PeriodicHolonomyRouteFixture &fixture,
    const directional::fields::CrossFieldResult &field) {
  directional::authority::QuarterTurn rotation;
  for (const auto &step : fixture.expectedRoute) {
    const auto *transition = transition_for_edge(field, step.currentTopology);
    if (transition == nullptr) return std::nullopt;
    const bool ownsDirectedPair =
        (transition->firstFace == step.sourceFace &&
         transition->secondFace == step.targetFace) ||
        (transition->firstFace == step.targetFace &&
         transition->secondFace == step.sourceFace);
    if (!ownsDirectedPair) return std::nullopt;
    rotation = compose(
        directional::authority::QuarterTurn::from_integer(directed_matching(
            *transition, step.sourceFace, step.targetFace)),
        rotation);
  }
  return rotation;
}

// Build the source-owned A2/A3 atlas independently from the complete original
// fixture field. The supplied tracing field remains unchanged: a legacy
// compact representation or signed +4 relabeling is not used to manufacture
// or repair checked A4 authority.
directional::geometry::SurfaceCellNetwork
build_periodic_route_network_with_source_atlas(
    const PeriodicHolonomyRouteFixture &fixture,
    const directional::fields::CrossFieldResult &tracingField,
    const directional::fields::CrossFieldResult &sourceField) {
  const Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(fixture.mesh.V.rows(), 0.25);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(
      static_cast<std::size_t>(fixture.mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(
      static_cast<std::size_t>(fixture.mesh.F.rows()), 0);
  const auto sourceAuthority =
      directional::geometry::surface_cell_tracing_detail::
          build_source_topology_regions(fixture.mesh.F, options);
  if (!sourceAuthority) {
    throw std::runtime_error("periodic-route fixture source A2 unavailable");
  }
  auto sourceAtlas = directional::authority::FieldTransportAtlas::make(
      fixture.mesh, *sourceAuthority, options.hardFeatureEdges, sourceField);
  if (!sourceAtlas) {
    throw std::runtime_error(
        "periodic-route fixture source A3 unavailable;" +
        describe_field_atlas_build_error(sourceAtlas.error()));
  }
  options.fieldTransportAtlas = &sourceAtlas.value();
  return directional::geometry::build_surface_cell_network(
      fixture.mesh.V, fixture.mesh.F, tracingField, targetSize, options);
}

std::vector<directional::authority::SourceEdgeTopologyKey> periodic_route_topology(
    const PeriodicHolonomyRouteFixture &fixture) {
  std::vector<directional::authority::SourceEdgeTopologyKey> topology;
  topology.reserve(fixture.expectedRoute.size());
  for (const auto &step : fixture.expectedRoute) {
    topology.push_back(step.currentTopology);
  }
  return topology;
}

std::vector<int> independent_periodic_route_compact_ids(
    const PeriodicHolonomyRouteFixture &fixture) {
  const auto compact_oracle_key = [](
      const directional::authority::SourceEdgeTopologyKey &topology) {
    return (static_cast<std::uint64_t>(topology.first().index()) << 32U) |
           static_cast<std::uint64_t>(topology.second().index());
  };
  std::map<std::uint64_t, int> compactByTopology;
  int compact = 0;
  for (const auto &topology : interior_source_edges(fixture.mesh)) {
    compactByTopology.emplace(compact_oracle_key(topology), compact++);
  }
  std::vector<int> route;
  route.reserve(fixture.expectedRoute.size());
  for (const auto &step : fixture.expectedRoute) {
    const auto found =
        compactByTopology.find(step.packedCurrentTopologyForCompactId);
    route.push_back(found == compactByTopology.end() ? -1 : found->second);
  }
  return route;
}

using PeriodicHolonomySnapshot =
    std::tuple<directional::authority::GridAutomorphism,
               directional::authority::CanonicalRoute,
               directional::authority::CanonicalRoute>;

PeriodicHolonomySnapshot periodic_holonomy_snapshot(
    const directional::geometry::SurfacePeriodicHolonomy &holonomy) {
  return {holonomy.action(), holonomy.route(), holonomy.cutRoute()};
}

directional::fields::CrossFieldResult make_legacy_periodic_route_field(
    const PeriodicHolonomyRouteFixture &fixture,
    const directional::fields::CrossFieldResult &authoritative) {
  std::map<directional::authority::SourceEdgeTopologyKey, std::array<int, 2>> incidence;
  for (int face = 0; face < fixture.mesh.F.rows(); ++face) {
    for (int corner = 0; corner < 3; ++corner) {
      const auto topology =
          test_source_edge_topology(
              fixture.mesh.F(face, corner),
              fixture.mesh.F(face, (corner + 1) % 3));
      auto [found, inserted] = incidence.try_emplace(
          topology, std::array<int, 2>{face, -1});
      if (!inserted && found->second[0] != face && found->second[1] < 0) {
        found->second[1] = face;
      }
    }
  }

  auto legacy = authoritative;
  const std::size_t interiorCount = static_cast<std::size_t>(std::count_if(
      incidence.begin(), incidence.end(), [](const auto &entry) {
        return entry.second[0] >= 0 && entry.second[1] >= 0;
      }));
  legacy.matching.resize(static_cast<Eigen::Index>(interiorCount));
  legacy.effort.resize(static_cast<Eigen::Index>(interiorCount));
  int compact = 0;
  for (const auto &[topology, faces] : incidence) {
    if (faces[0] < 0 || faces[1] < 0) continue;
    const auto *transition = transition_for_edge(authoritative, topology);
    if (transition == nullptr) {
      throw std::runtime_error("Missing periodic legacy transition authority.");
    }
    legacy.matching[compact] =
        directed_matching(*transition, faces[0], faces[1]);
    legacy.effort[compact] = transition->effort;
    ++compact;
  }
  legacy.edgeTransitions.clear();
  return legacy;
}

directional::fields::CrossFieldResult turning_periodic_route_field(
    const PeriodicHolonomyRouteFixture &fixture, const int quarterTurns) {
  const Eigen::Vector3d center = fixture.mesh.V.colwise().mean().transpose();
  // The fixture has equal positional variances in all three axes. The null
  // principal direction of its face-normal covariance is the cylinder axis.
  Eigen::Matrix3d normalCovariance = Eigen::Matrix3d::Zero();
  for (int face = 0; face < fixture.mesh.F.rows(); ++face) {
    const Eigen::Vector3d a =
        fixture.mesh.V.row(fixture.mesh.F(face, 0)).transpose();
    const Eigen::Vector3d b =
        fixture.mesh.V.row(fixture.mesh.F(face, 1)).transpose();
    const Eigen::Vector3d c =
        fixture.mesh.V.row(fixture.mesh.F(face, 2)).transpose();
    const Eigen::Vector3d normal = (b - a).cross(c - a).normalized();
    normalCovariance += normal * normal.transpose();
  }
  const Eigen::SelfAdjointEigenSolver<Eigen::Matrix3d> solver(normalCovariance);
  if (solver.info() != Eigen::Success || solver.eigenvalues()[1] <= 0.0) {
    throw std::runtime_error("Cylinder normal principal axis is undefined.");
  }
  Eigen::Vector3d axis = solver.eigenvectors().col(0);
  Eigen::Index major = 0;
  axis.cwiseAbs().maxCoeff(&major);
  if (axis[major] < 0.0) axis = -axis;

  const auto face_centroid = [&](const int face) -> Eigen::Vector3d {
    Eigen::Vector3d centroid = Eigen::Vector3d::Zero();
    for (int corner = 0; corner < 3; ++corner) {
      centroid += fixture.mesh.V.row(fixture.mesh.F(face, corner)).transpose();
    }
    return centroid / 3.0;
  };
  const auto radial = [&](const int face) -> Eigen::Vector3d {
    const Eigen::Vector3d offset = face_centroid(face) - center;
    return (offset - offset.dot(axis) * axis).normalized();
  };
  const Eigen::Vector3d basisU = radial(0);
  const Eigen::Vector3d basisV = axis.cross(basisU);
  const double twoPi = 2.0 * std::acos(-1.0);
  Eigen::MatrixXd rotatedRaw = fixture.rawField;
  for (int face = 0; face < fixture.mesh.F.rows(); ++face) {
    const Eigen::Vector3d r = radial(face);
    double azimuth = std::atan2(r.dot(basisV), r.dot(basisU));
    if (azimuth < 0.0) azimuth += twoPi;
    const double alpha = quarterTurns * (twoPi / 4.0) * azimuth / twoPi;
    const Eigen::Vector3d a =
        fixture.mesh.V.row(fixture.mesh.F(face, 0)).transpose();
    const Eigen::Vector3d b =
        fixture.mesh.V.row(fixture.mesh.F(face, 1)).transpose();
    const Eigen::Vector3d c =
        fixture.mesh.V.row(fixture.mesh.F(face, 2)).transpose();
    const Eigen::Vector3d normal = (b - a).cross(c - a).normalized();
    for (int branch = 0; branch < 4; ++branch) {
      const Eigen::Vector3d v =
          fixture.rawField.block(face, 3 * branch, 1, 3).transpose();
      rotatedRaw.block(face, 3 * branch, 1, 3) =
          (std::cos(alpha) * v + std::sin(alpha) * normal.cross(v)).transpose();
    }
  }
  return directional::pipeline::finalize_surface_cell_raw_cross_field(
      fixture.mesh, rotatedRaw);
}

void expect_authoritative_periodic_monodromy_rejected(const int quarterTurns) {
  const auto fixture = make_periodic_holonomy_route_fixture();
  const auto field = turning_periodic_route_field(fixture, quarterTurns);
  ASSERT_EQ(0U, field.singularIndices.size());
  const auto rotation = periodic_route_rotation(fixture, field);
  ASSERT_TRUE(rotation.has_value());
  ASSERT_NE(directional::authority::QuarterTurn{}, *rotation);
  const auto expected = directional::authority::QuarterTurn::from_integer(quarterTurns);
  ASSERT_TRUE(*rotation == expected || *rotation == expected.inverse())
      << "observed rotation=" << static_cast<int>(rotation->value());

  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(
      static_cast<std::size_t>(fixture.mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(
      static_cast<std::size_t>(fixture.mesh.F.rows()), 0);
  const auto source = directional::geometry::surface_cell_tracing_detail::
      build_source_topology_regions(fixture.mesh.F, options);
  ASSERT_TRUE(source.has_value());
  const auto atlas = directional::authority::FieldTransportAtlas::make(
      fixture.mesh, *source, options.hardFeatureEdges, field);
  ASSERT_TRUE(atlas.has_value())
      << (atlas.has_value() ? "" : describe_field_atlas_build_error(atlas.error()));

  const auto rejected = build_periodic_route_network_with_source_atlas(
      fixture, field, field);
  EXPECT_EQ(directional::geometry::SurfaceCellProducerDisposition::Rejected,
            rejected.phaseFront.disposition());
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontFailureReason::
                PeriodicHolonomyMismatch,
            rejected.phaseFront.rejection_reason());
  EXPECT_TRUE(rejected.phaseFront.is_rejected());
  EXPECT_FALSE(rejected.phaseFront.is_produced());
  EXPECT_EQ(nullptr, rejected.phaseFront.produced_product());
  const auto &failure = phase_front_rejection(rejected.phaseFront);
  EXPECT_EQ(-1, failure.cell);
  EXPECT_EQ(-1, failure.side);
  EXPECT_EQ(-1, failure.face);
  EXPECT_EQ(-1, failure.targetFace);
  EXPECT_EQ(-1, failure.sourceVertex);
  EXPECT_EQ(-1, failure.sourceEdge);
  EXPECT_EQ(-1, failure.secondarySourceEdge);
}

TEST(SurfaceCellPeriodicHolonomyRouteTransportAuthorityMigration,
     AuthoritativeQuarterTurnMonodromyRejectsAtPeriodicGuard) {
  expect_authoritative_periodic_monodromy_rejected(1);
}

TEST(SurfaceCellPeriodicHolonomyRouteTransportAuthorityMigration,
     AuthoritativeHalfTurnMonodromyRejectsAtPeriodicGuard) {
  expect_authoritative_periodic_monodromy_rejected(2);
}

TEST(SurfaceCellPeriodicHolonomyRouteTransportAuthorityMigration,
     PublishedRouteStepsCarryAtlasTransport) {
  const auto fixture = make_periodic_holonomy_route_fixture();
  const auto field = balanced_periodic_route_field(fixture);
  const auto network = build_periodic_route_network_with_source_atlas(
      fixture, field, field);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             network.phaseFront.rejection_reason());
  ASSERT_EQ(1U, network.phaseFront.product().periodicHolonomies().size());
  const auto &route =
      network.phaseFront.product().periodicHolonomies().front().route();
  const auto steps = route.oriented_steps();
  ASSERT_EQ(fixture.expectedRoute.size(), steps.size());
  ASSERT_EQ(32U, steps.size());
  EXPECT_EQ(periodic_route_topology(fixture), route_topology(route));
  // The fixture defines a directed face cycle independently of the published
  // route. Canonical steps alone cannot detect an inverted published traversal.
  const auto expectedCompact = independent_periodic_route_compact_ids(fixture);
  const auto matchesDirectedFixture = [&](const directional::authority::CanonicalRoute &candidate) {
    const auto oriented = candidate.oriented_steps();
    if (oriented.size() != fixture.expectedRoute.size() ||
        oriented.size() != expectedCompact.size()) {
      return false;
    }
    for (std::size_t index = 0; index < oriented.size(); ++index) {
      const auto &step = oriented[index];
      if (step.topology() != fixture.expectedRoute[index].currentTopology ||
          step.orientation() != directional::authority::Orientation::Forward ||
          step.kind() != directional::authority::TransitionStepKind::Interior ||
          !step.interior().has_value() ||
          static_cast<int>(step.interior()->index()) != expectedCompact[index]) {
        return false;
      }
    }
    return true;
  };
  EXPECT_TRUE(matchesDirectedFixture(route));
  // Reversal preserves canonical storage, so this must specifically reject a
  // different oriented traversal rather than a canonicalized self-comparison.
  EXPECT_EQ(route_topology(route), route_topology(route.reversed()));
  EXPECT_FALSE(matchesDirectedFixture(route.reversed()));
  const auto first = fixture.expectedRoute[0].currentTopology;
  const auto second = fixture.expectedRoute[1].currentTopology;
  const auto identity = directional::authority::QuarterTurn{};
  const auto zeroShift = directional::authority::LatticeTranslation{};
  std::optional<directional::authority::QuarterTurn> firstRotation;
  std::optional<directional::authority::QuarterTurn> secondRotation;
  directional::authority::GridAutomorphism total =
      directional::authority::GridAutomorphism::identity();
  for (const auto &step : steps) {
    EXPECT_EQ(zeroShift, step.transport().shift);
    const auto rotation = step.transport().rotation;
    if (step.topology() == first) {
      ASSERT_FALSE(firstRotation.has_value());
      firstRotation = rotation;
      EXPECT_TRUE(rotation.value() == 1U || rotation.value() == 3U);
    } else if (step.topology() == second) {
      ASSERT_FALSE(secondRotation.has_value());
      secondRotation = rotation;
    } else {
      EXPECT_EQ(identity, rotation);
    }
    total = directional::authority::checked_compose(step.transport(), total).value();
  }
  ASSERT_TRUE(firstRotation.has_value());
  ASSERT_TRUE(secondRotation.has_value());
  EXPECT_EQ(firstRotation->inverse(), *secondRotation);
  EXPECT_EQ(directional::authority::GridAutomorphism::identity(), total);
}

TEST(SurfaceCellPeriodicHolonomyRouteTransportAuthorityMigration,
     BalancedRouteFieldIsPureFaceGauge) {
  const auto fixture = make_periodic_holonomy_route_fixture();
  const auto gaugedField = balanced_periodic_route_field(fixture);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(
      static_cast<std::size_t>(fixture.mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(
      static_cast<std::size_t>(fixture.mesh.F.rows()), 0);
  const auto source = directional::geometry::surface_cell_tracing_detail::
      build_source_topology_regions(fixture.mesh.F, options);
  ASSERT_TRUE(source.has_value());
  const auto originalAtlas = directional::authority::FieldTransportAtlas::make(
      fixture.mesh, *source, options.hardFeatureEdges, fixture.authoritativeField);
  ASSERT_TRUE(originalAtlas);
  const auto gaugedAtlas = directional::authority::FieldTransportAtlas::make(
      fixture.mesh, *source, options.hardFeatureEdges, gaugedField);
  ASSERT_TRUE(gaugedAtlas);
  EXPECT_EQ(originalAtlas.value().branch_topology().semantic_digest(),
            gaugedAtlas.value().branch_topology().semantic_digest());
  EXPECT_EQ(originalAtlas.value().branch_topology().frames(),
            gaugedAtlas.value().branch_topology().frames());
  EXPECT_EQ(originalAtlas.value().branch_topology().transports(),
            gaugedAtlas.value().branch_topology().transports());

  const auto check_raw_step = [&](
      const directional::authority::SourceEdgeTopologyKey &edge,
      const int from, const int to, const int expected) {
    const auto sourceFace = directional::authority::SourceFaceId::from_index(
        static_cast<std::size_t>(from),
        static_cast<std::size_t>(fixture.mesh.F.rows()));
    const auto targetFace = directional::authority::SourceFaceId::from_index(
        static_cast<std::size_t>(to),
        static_cast<std::size_t>(fixture.mesh.F.rows()));
    if (!sourceFace || !targetFace) return false;
    const auto value = gaugedAtlas.value().transition_value(
        edge, sourceFace.value(), targetFace.value());
    return value && value->signedLift == expected;
  };
  const auto &into = fixture.expectedRoute[0];
  const auto &out = fixture.expectedRoute[1];
  ASSERT_EQ(into.targetFace, out.sourceFace);
  EXPECT_TRUE(check_raw_step(
      into.currentTopology, into.sourceFace, into.targetFace, 1));
  EXPECT_TRUE(check_raw_step(
      out.currentTopology, out.sourceFace, out.targetFace, -1));
  const int gaugeFace = into.targetFace;
  int remainingEdges = 0;
  for (int corner = 0; corner < 3; ++corner) {
    const auto edge = test_source_edge_topology(
        fixture.mesh.F(gaugeFace, corner),
        fixture.mesh.F(gaugeFace, (corner + 1) % 3));
    if (edge == into.currentTopology || edge == out.currentTopology) continue;
    const auto *transition = transition_for_edge(gaugedField, edge);
    ASSERT_NE(nullptr, transition);
    const int neighbor = transition->firstFace == gaugeFace
                             ? transition->secondFace : transition->firstFace;
    EXPECT_TRUE(check_raw_step(edge, gaugeFace, neighbor, -1));
    ++remainingEdges;
  }
  EXPECT_EQ(1, remainingEdges);

  auto invalidTwoEdgeField = fixture.authoritativeField;
  ASSERT_TRUE(assign_directed_matching(invalidTwoEdgeField, into, 1));
  ASSERT_TRUE(assign_directed_matching(invalidTwoEdgeField, out, -1));
  const auto invalidAtlas = directional::authority::FieldTransportAtlas::make(
      fixture.mesh, *source, options.hardFeatureEdges, invalidTwoEdgeField);
  ASSERT_FALSE(invalidAtlas);
  EXPECT_EQ(
      directional::authority::FieldAtlasBuildErrorCode::CycleTransportMismatch,
      invalidAtlas.error().code);
  EXPECT_EQ("cycle-transport", invalidAtlas.error().site);
  ASSERT_TRUE(invalidAtlas.error().cycleOrderingDiagnostics.has_value());
  EXPECT_EQ(directional::authority::FieldCycleKind::LocalVertex,
            invalidAtlas.error().cycleOrderingDiagnostics->cycleKind);
}

TEST(SurfaceCellPeriodicHolonomyRouteTransportAuthorityMigration,
     NonzeroStepsComposeToZeroWholeCycle) {
  const auto fixture = make_periodic_holonomy_route_fixture();
  const auto field = balanced_periodic_route_field(fixture);
  const auto *first = transition_for_edge(field, fixture.expectedRoute[0].currentTopology);
  const auto *second = transition_for_edge(field, fixture.expectedRoute[1].currentTopology);
  ASSERT_NE(nullptr, first);
  ASSERT_NE(nullptr, second);
  EXPECT_EQ(1, directed_matching(*first, fixture.expectedRoute[0].sourceFace,
                                 fixture.expectedRoute[0].targetFace));
  EXPECT_EQ(-1, directed_matching(*second, fixture.expectedRoute[1].sourceFace,
                                  fixture.expectedRoute[1].targetFace));

  const auto network = build_periodic_route_network_with_source_atlas(
          fixture, field, field);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             network.phaseFront.rejection_reason());
  ASSERT_EQ(1U, network.phaseFront.product().periodicHolonomies().size());
  const auto &holonomy = network.phaseFront.product().periodicHolonomies().front();
  EXPECT_EQ(directional::authority::QuarterTurn{}, holonomy.action().rotation);
  EXPECT_EQ(periodic_route_topology(fixture), route_topology(holonomy.route()));
  EXPECT_EQ(independent_periodic_route_compact_ids(fixture),
            route_transition_ids(holonomy.route()));
}

TEST(SurfaceCellPeriodicHolonomyRouteTransportAuthorityMigration,
     NonzeroNetCycleFailsClosedAtPeriodicHolonomyGuard) {
  const auto fixture = make_periodic_holonomy_route_fixture();
  const auto balancedField = balanced_periodic_route_field(fixture);
  const auto balancedRotation = periodic_route_rotation(fixture, balancedField);
  ASSERT_TRUE(balancedRotation.has_value());
  ASSERT_EQ(directional::authority::QuarterTurn{}, balancedRotation.value());

  // Build the positive checked A4 subject with A2/A3 derived independently
  // from the original balanced source field.
  const auto valid = build_periodic_route_network_with_source_atlas(
      fixture, balancedField, balancedField);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            valid.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             valid.phaseFront.rejection_reason());
  ASSERT_EQ(1U, valid.phaseFront.product().periodicHolonomies().size());

  // The negative has true winding on the committed cylinder, not a
  // one-edge matching change that A3 rejects before reaching A4.
  const auto nonzeroField = turning_periodic_route_field(fixture, 1);
  ASSERT_EQ(0, nonzeroField.singularIndices.size());
  const auto nonzeroRotation = periodic_route_rotation(fixture, nonzeroField);
  ASSERT_TRUE(nonzeroRotation.has_value());
  const auto quarterTurn = directional::authority::QuarterTurn::from_integer(1);
  ASSERT_TRUE(*nonzeroRotation == quarterTurn ||
              *nonzeroRotation == quarterTurn.inverse());
  directional::geometry::SurfaceCellTracingOptions nonzeroOptions;
  nonzeroOptions.sourceFaceComponents.assign(
      static_cast<std::size_t>(fixture.mesh.F.rows()), 0);
  nonzeroOptions.sourceFaceSheets.assign(
      static_cast<std::size_t>(fixture.mesh.F.rows()), 0);
  const auto nonzeroSource = directional::geometry::surface_cell_tracing_detail::
      build_source_topology_regions(fixture.mesh.F, nonzeroOptions);
  ASSERT_TRUE(nonzeroSource.has_value());
  const auto nonzeroAtlas = directional::authority::FieldTransportAtlas::make(
      fixture.mesh, *nonzeroSource, nonzeroOptions.hardFeatureEdges,
      nonzeroField);
  ASSERT_TRUE(nonzeroAtlas.has_value());
  const auto rejected = build_periodic_route_network_with_source_atlas(
      fixture, nonzeroField, nonzeroField);
  EXPECT_EQ(directional::geometry::SurfaceCellProducerDisposition::Rejected,
            rejected.phaseFront.disposition());
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontFailureReason::
                PeriodicHolonomyMismatch,
            rejected.phaseFront.rejection_reason());
  EXPECT_TRUE(rejected.phaseFront.is_rejected());
  EXPECT_FALSE(rejected.phaseFront.is_produced());
  EXPECT_EQ(nullptr, rejected.phaseFront.produced_product());
  const auto &failure = phase_front_rejection(rejected.phaseFront);
  EXPECT_EQ(-1, failure.cell);
  EXPECT_EQ(-1, failure.side);
  EXPECT_EQ(-1, failure.face);
  EXPECT_EQ(-1, failure.targetFace);
  EXPECT_EQ(-1, failure.sourceVertex);
  EXPECT_EQ(-1, failure.sourceEdge);
  EXPECT_EQ(-1, failure.secondarySourceEdge);
}

TEST(SurfaceCellPeriodicHolonomyRouteTransportAuthorityMigration,
     ReverseObservedCycleUsesExactTransportInverse) {
  const auto forwardFixture = make_periodic_holonomy_route_fixture();
  const auto reverseFixture =
      reflect_periodic_holonomy_route_fixture(forwardFixture);
  ASSERT_TRUE(std::all_of(
      forwardFixture.expectedRoute.begin(), forwardFixture.expectedRoute.end(),
      [](const auto &step) {
        return step.currentTopology == step.correspondenceTopology;
      }));
  ASSERT_TRUE(std::any_of(
      reverseFixture.expectedRoute.begin(), reverseFixture.expectedRoute.end(),
      [](const auto &step) {
        return step.currentTopology != step.correspondenceTopology;
      }));
  const auto forwardField = balanced_periodic_route_field(forwardFixture);
  const auto reverseField = balanced_periodic_route_field(reverseFixture);

  for (const auto &forwardStep : forwardFixture.expectedRoute) {
    const auto reverseStep = std::find_if(
        reverseFixture.expectedRoute.begin(), reverseFixture.expectedRoute.end(),
        [&](const auto &candidate) {
          return candidate.correspondenceTopology ==
                     forwardStep.correspondenceTopology &&
                 candidate.sourceFace == forwardStep.targetFace &&
                 candidate.targetFace == forwardStep.sourceFace;
        });
    ASSERT_NE(reverseFixture.expectedRoute.end(), reverseStep);
    const auto *forwardTransition =
        transition_for_edge(forwardField, forwardStep.currentTopology);
    const auto *reverseTransition =
        transition_for_edge(reverseField, reverseStep->currentTopology);
    ASSERT_NE(nullptr, forwardTransition);
    ASSERT_NE(nullptr, reverseTransition);
    const int forwardMatching = directed_matching(
        *forwardTransition, forwardStep.sourceFace, forwardStep.targetFace);
    const int reverseMatching = directed_matching(
        *reverseTransition, reverseStep->sourceFace, reverseStep->targetFace);
    EXPECT_EQ(0, fixture_quarter_turn(forwardMatching + reverseMatching));
  }

  const auto forward =
      build_periodic_route_network_with_source_atlas(
          forwardFixture, forwardField, forwardField);
  const auto reverse =
      build_periodic_route_network_with_source_atlas(
          reverseFixture, reverseField, reverseField);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            forward.phaseFront.disposition());
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            reverse.phaseFront.disposition());
  ASSERT_EQ(1U, forward.phaseFront.product().periodicHolonomies().size());
  ASSERT_EQ(1U, reverse.phaseFront.product().periodicHolonomies().size());
  EXPECT_EQ(directional::authority::QuarterTurn{},
            forward.phaseFront.product().periodicHolonomies().front().action().rotation);
  EXPECT_EQ(directional::authority::QuarterTurn{},
            reverse.phaseFront.product().periodicHolonomies().front().action().rotation);
  EXPECT_EQ(periodic_route_topology(forwardFixture),
            route_topology(forward.phaseFront.product().periodicHolonomies().front().route()));
  EXPECT_EQ(periodic_route_topology(reverseFixture),
            route_topology(reverse.phaseFront.product().periodicHolonomies().front().route()));
}

TEST(SurfaceCellPeriodicHolonomyRouteTransportAuthorityMigration,
     EquivalentSignedRepresentationsNormalizeSemantically) {
  const auto fixture = make_periodic_holonomy_route_fixture();
  const auto baselineField = balanced_periodic_route_field(fixture);
  auto equivalentField = baselineField;
  auto *first = transition_for_edge(
      equivalentField, fixture.expectedRoute[0].currentTopology);
  auto *second = transition_for_edge(
      equivalentField, fixture.expectedRoute[1].currentTopology);
  ASSERT_NE(nullptr, first);
  ASSERT_NE(nullptr, second);
  const int originalFirst = first->matching;
  const int originalSecond = second->matching;
  first->matching += 4;
  second->matching -= 4;
  ASSERT_EQ(originalFirst + 4, first->matching);
  ASSERT_EQ(originalSecond - 4, second->matching);
  ASSERT_EQ(fixture_quarter_turn(originalFirst),
            fixture_quarter_turn(first->matching));
  ASSERT_EQ(fixture_quarter_turn(originalSecond),
            fixture_quarter_turn(second->matching));

  // Each candidate must pass A3 with its own raw matching lifts. Building
  // both checked A4 subjects from baselineField's atlas makes this oracle
  // vacuous even when the equivalent raw lifts differ by four.
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(
      static_cast<std::size_t>(fixture.mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(
      static_cast<std::size_t>(fixture.mesh.F.rows()), 0);
  const auto source = directional::geometry::surface_cell_tracing_detail::
      build_source_topology_regions(fixture.mesh.F, options);
  ASSERT_TRUE(source.has_value());
  const auto baselineAtlas = directional::authority::FieldTransportAtlas::make(
      fixture.mesh, *source, options.hardFeatureEdges, baselineField);
  const auto equivalentAtlas = directional::authority::FieldTransportAtlas::make(
      fixture.mesh, *source, options.hardFeatureEdges, equivalentField);
  ASSERT_TRUE(baselineAtlas.has_value());
  ASSERT_TRUE(equivalentAtlas.has_value());

  for (const auto &step : {fixture.expectedRoute[0],
                           fixture.expectedRoute[1]}) {
    const auto from = directional::authority::SourceFaceId::from_index(
        static_cast<std::size_t>(step.sourceFace),
        static_cast<std::size_t>(fixture.mesh.F.rows()));
    const auto to = directional::authority::SourceFaceId::from_index(
        static_cast<std::size_t>(step.targetFace),
        static_cast<std::size_t>(fixture.mesh.F.rows()));
    ASSERT_TRUE(from.has_value());
    ASSERT_TRUE(to.has_value());
    const auto original = baselineAtlas.value().transition_value(
        step.currentTopology, from.value(), to.value());
    const auto relabeled = equivalentAtlas.value().transition_value(
        step.currentTopology, from.value(), to.value());
    ASSERT_TRUE(original.has_value());
    ASSERT_TRUE(relabeled.has_value());
    const auto *baselineTransition =
        transition_for_edge(baselineField, step.currentTopology);
    const auto *equivalentTransition =
        transition_for_edge(equivalentField, step.currentTopology);
    ASSERT_NE(nullptr, baselineTransition);
    ASSERT_NE(nullptr, equivalentTransition);
    EXPECT_EQ(directed_matching(*equivalentTransition, step.sourceFace,
                                step.targetFace) -
                  directed_matching(*baselineTransition, step.sourceFace,
                                    step.targetFace),
              relabeled->signedLift - original->signedLift);
    EXPECT_EQ(4, std::abs(relabeled->signedLift - original->signedLift));
    EXPECT_EQ(original->transport, relabeled->transport);
  }

  const auto baseline = build_periodic_route_network_with_source_atlas(
      fixture, baselineField, baselineField);
  const auto equivalent = build_periodic_route_network_with_source_atlas(
      fixture, equivalentField, equivalentField);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            baseline.phaseFront.disposition());
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            equivalent.phaseFront.disposition());
  ASSERT_EQ(1U, baseline.phaseFront.product().periodicHolonomies().size());
  ASSERT_EQ(1U, equivalent.phaseFront.product().periodicHolonomies().size());
  EXPECT_EQ(periodic_holonomy_snapshot(
                baseline.phaseFront.product().periodicHolonomies().front()),
            periodic_holonomy_snapshot(
                equivalent.phaseFront.product().periodicHolonomies().front()));
}

TEST(SurfaceCellPeriodicHolonomyRouteTransportAuthorityMigration,
     RouteTopologyAndCompactIdentityIgnoreFaceRowOrder) {
  const auto fixture = make_periodic_holonomy_route_fixture();
  const auto reordered = reorder_periodic_holonomy_faces(fixture);
  const auto field = balanced_periodic_route_field(fixture);
  const auto reorderedField = balanced_periodic_route_field(reordered);

  const auto baseline = build_periodic_route_network_with_source_atlas(
          fixture, field, field);
  const auto permuted =
      build_periodic_route_network_with_source_atlas(
          reordered, reorderedField, reorderedField);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            baseline.phaseFront.disposition());
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            permuted.phaseFront.disposition());
  ASSERT_EQ(1U, baseline.phaseFront.product().periodicHolonomies().size());
  ASSERT_EQ(1U, permuted.phaseFront.product().periodicHolonomies().size());
  const auto expectedTopology = periodic_route_topology(fixture);
  const auto expectedCompact = independent_periodic_route_compact_ids(fixture);
  ASSERT_EQ(expectedTopology, periodic_route_topology(reordered));
  ASSERT_EQ(expectedCompact, independent_periodic_route_compact_ids(reordered));
  EXPECT_EQ(expectedTopology,
            route_topology(baseline.phaseFront.product().periodicHolonomies().front().route()));
  EXPECT_EQ(expectedTopology,
            route_topology(permuted.phaseFront.product().periodicHolonomies().front().route()));
  EXPECT_EQ(expectedCompact,
            route_transition_ids(baseline.phaseFront.product().periodicHolonomies().front().route()));
  EXPECT_EQ(expectedCompact,
            route_transition_ids(permuted.phaseFront.product().periodicHolonomies().front().route()));
}

TEST(SurfaceCellPeriodicHolonomyRouteTransportAuthorityMigration,
     MalformedAuthoritativeCrossingProvenanceFailsClosed) {
  const auto fixture = make_periodic_holonomy_route_fixture();
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(
      static_cast<std::size_t>(fixture.mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(
      static_cast<std::size_t>(fixture.mesh.F.rows()), 0);
  const auto sourceAuthority =
      directional::geometry::surface_cell_tracing_detail::
          build_source_topology_regions(fixture.mesh.F, options);
  ASSERT_TRUE(sourceAuthority.has_value());
  const auto untamperedField = balanced_periodic_route_field(fixture);
  const auto untamperedAtlas = directional::authority::FieldTransportAtlas::make(
      fixture.mesh, *sourceAuthority, options.hardFeatureEdges,
      untamperedField);
  ASSERT_TRUE(untamperedAtlas.has_value());

  const auto tamperedKey = fixture.expectedRoute.front().currentTopology;
  ASSERT_TRUE(interior_source_edges(fixture.mesh).contains(tamperedKey));
  auto malformed = untamperedField;
  auto *transition = transition_for_edge(malformed, tamperedKey);
  ASSERT_NE(nullptr, transition);
  ASSERT_GE(transition->sourceEdge, 0);
  transition->sourceEdge = -1;

  const auto rejectedAtlas = directional::authority::FieldTransportAtlas::make(
      fixture.mesh, *sourceAuthority, options.hardFeatureEdges, malformed);
  ASSERT_FALSE(rejectedAtlas.has_value());
  EXPECT_EQ(directional::authority::FieldAtlasBuildErrorCode::
                NonReciprocalAdjacency,
            rejectedAtlas.error().code);
  EXPECT_EQ(std::make_optional(tamperedKey), rejectedAtlas.error().sourceEdge);
}

TEST(SurfaceCellPeriodicHolonomyRouteTransportAuthorityMigration,
     LegacyMatchingPathUsesSameTypedAlgebra) {
  const auto fixture = make_periodic_holonomy_route_fixture();
  const auto authoritativeField = balanced_periodic_route_field(fixture);
  const auto legacyField =
      make_legacy_periodic_route_field(fixture, authoritativeField);
  ASSERT_TRUE(legacyField.edgeTransitions.empty());

  // Positive: the source-owned A3 atlas admits one periodic holonomy.
  const auto authoritative =
      build_periodic_route_network_with_source_atlas(
          fixture, authoritativeField, authoritativeField);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            authoritative.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             authoritative.phaseFront.rejection_reason());
  ASSERT_EQ(1U, authoritative.phaseFront.product().periodicHolonomies().size());

  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(
      static_cast<std::size_t>(fixture.mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(
      static_cast<std::size_t>(fixture.mesh.F.rows()), 0);
  const auto sourceAuthority =
      directional::geometry::surface_cell_tracing_detail::
          build_source_topology_regions(fixture.mesh.F, options);
  ASSERT_TRUE(sourceAuthority.has_value());

  // Independently count source-triangle incidences, not atlas adjacency rows.
  std::map<directional::authority::SourceEdgeTopologyKey, int> incidence;
  for (int face = 0; face < fixture.mesh.F.rows(); ++face) {
    for (int corner = 0; corner < 3; ++corner) {
      ++incidence[test_source_edge_topology(
          fixture.mesh.F(face, corner),
          fixture.mesh.F(face, (corner + 1) % 3))];
    }
  }
  std::optional<directional::authority::SourceEdgeTopologyKey> firstInterior;
  for (const auto &[edge, count] : incidence) {
    if (count == 2) {
      firstInterior = edge;
      break;
    }
  }
  ASSERT_TRUE(firstInterior.has_value())
      << "the witness needs at least one interior source edge";

  // Negative A3 ingress: legacy compact matching has no edge transitions.
  const auto missingAdjacency =
      directional::authority::FieldTransportAtlas::make(
          fixture.mesh, *sourceAuthority, options.hardFeatureEdges, legacyField);
  ASSERT_FALSE(missingAdjacency.has_value());
  EXPECT_EQ(directional::authority::FieldAtlasBuildErrorCode::MissingAdjacency,
            missingAdjacency.error().code)
      << describe_field_atlas_build_error(missingAdjacency.error());
  EXPECT_EQ(firstInterior, missingAdjacency.error().sourceEdge);

  // Anti-vacuity: restoring only the authoritative edge transitions admits A3.
  auto restoredField = legacyField;
  restoredField.edgeTransitions = authoritativeField.edgeTransitions;
  const auto restoredAtlas = directional::authority::FieldTransportAtlas::make(
      fixture.mesh, *sourceAuthority, options.hardFeatureEdges, restoredField);
  ASSERT_TRUE(restoredAtlas.has_value())
      << (restoredAtlas ? "" : describe_field_atlas_build_error(
                                    restoredAtlas.error()));

  // The explicit legacy CrossFieldResult overload has no A3/source binding.
  options.fieldTransportAtlas = nullptr;
  options.sourceAuthority = nullptr;
  const Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(fixture.mesh.V.rows(), 0.25);
  const auto rejected = directional::geometry::build_surface_cell_network(
      fixture.mesh.V, fixture.mesh.F, legacyField, targetSize, options);
  const auto *failure = rejected.phaseFront.rejection();
  std::ostringstream detail;
  detail << directional::geometry::surface_phase_front_failure_reason_name(
      rejected.phaseFront.rejection_reason());
  if (failure != nullptr) {
    detail << ";error=";
    if (failure->publishedProductError) {
      detail << static_cast<int>(*failure->publishedProductError);
    } else {
      detail << "none";
    }
    detail << ";detail=";
    if (failure->publishedProductSourceAuthorityDetail) {
      detail << static_cast<int>(
          *failure->publishedProductSourceAuthorityDetail);
    } else {
      detail << "none";
    }
    detail << ";site=" << failure->publishedProductSourceAuthoritySite;
  }
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Rejected,
            rejected.phaseFront.disposition()) << detail.str();
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontFailureReason::
                PublishedProductRejected,
            rejected.phaseFront.rejection_reason()) << detail.str();
  ASSERT_NE(nullptr, failure) << detail.str();
  EXPECT_EQ(std::make_optional(
                directional::geometry::SurfacePhaseFrontProductErrorCode::
                    InvalidSourceAuthority),
            failure->publishedProductError) << detail.str();
  EXPECT_EQ(std::make_optional(
                directional::geometry::SurfacePhaseFrontSourceAuthorityDetail::
                    AtlasSourceMismatch),
            failure->publishedProductSourceAuthorityDetail) << detail.str();
  EXPECT_EQ("atlas-binding", failure->publishedProductSourceAuthoritySite)
      << detail.str();
  EXPECT_EQ(nullptr, rejected.phaseFront.produced_product()) << detail.str();
  EXPECT_TRUE(rejected.seeds.empty()) << detail.str();
  EXPECT_TRUE(rejected.traces.empty()) << detail.str();
  EXPECT_TRUE(rejected.proposals.empty()) << detail.str();
}

// O2 (RA-183): a closed feature-free input leaves every region NotApplicable.
// Without an A3 atlas the seed fallback would publish seeds, traces and
// proposals decided by legacy matching; A4 must reject at the same
// atlas-binding locus as a produced phase front without an atlas.
TEST(SurfaceCellAuthorityContractCutover,
     NoAtlasNotApplicableInputRejectsBeforeLegacySeedFallback) {
  Eigen::MatrixXd vertices(8, 3);
  vertices << 0, 0, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0,
              0, 0, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1;
  Eigen::MatrixXi faces(12, 3);
  faces << 0, 2, 1, 0, 3, 2, 4, 5, 6, 4, 6, 7, 0, 1, 5, 0, 5, 4,
           1, 2, 6, 1, 6, 5, 2, 3, 7, 2, 7, 6, 3, 0, 4, 3, 4, 7;
  directional::fields::CrossFieldResult field;
  field.degree = directional::fields::kCrossFieldDegree;
  field.primaryDirections.resize(faces.rows(), 3);
  field.secondaryDirections.resize(faces.rows(), 3);
  for (int face = 0; face < faces.rows(); ++face) {
    field.primaryDirections.row(face) = Eigen::RowVector3d::UnitX();
    field.secondaryDirections.row(face) = Eigen::RowVector3d::UnitY();
  }
  std::map<directional::authority::SourceEdgeTopologyKey, int> incidence;
  for (int face = 0; face < faces.rows(); ++face)
    for (int corner = 0; corner < 3; ++corner)
      ++incidence[test_source_edge_topology(faces(face, corner),
                                            faces(face, (corner + 1) % 3))];
  const auto interior = static_cast<int>(std::count_if(
      incidence.begin(), incidence.end(),
      [](const auto &entry) { return entry.second == 2; }));
  field.matching = Eigen::VectorXi::Zero(interior);
  field.effort = Eigen::VectorXd::Zero(interior);
  field.matchingComputed = true;
  field.singularitiesComputed = true;
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(static_cast<std::size_t>(faces.rows()), 0);
  options.sourceFaceSheets.assign(static_cast<std::size_t>(faces.rows()), 0);
  options.fieldTransportAtlas = nullptr;
  options.sourceAuthority = nullptr;
  const Eigen::VectorXd targetSize = Eigen::VectorXd::Constant(vertices.rows(), 0.25);

  const auto rejected = directional::geometry::build_surface_cell_network(
      vertices, faces, field, targetSize, options);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Rejected,
            rejected.phaseFront.disposition());
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontFailureReason::
                PublishedProductRejected,
            rejected.phaseFront.rejection_reason());
  const auto *failure = rejected.phaseFront.rejection();
  ASSERT_NE(nullptr, failure);
  EXPECT_EQ(std::make_optional(
                directional::geometry::SurfacePhaseFrontProductErrorCode::
                    InvalidSourceAuthority),
            failure->publishedProductError);
  EXPECT_EQ(std::make_optional(
                directional::geometry::SurfacePhaseFrontSourceAuthorityDetail::
                    AtlasSourceMismatch),
            failure->publishedProductSourceAuthorityDetail);
  EXPECT_EQ("atlas-binding", failure->publishedProductSourceAuthoritySite);
  EXPECT_EQ(nullptr, rejected.phaseFront.produced_product());
  EXPECT_TRUE(rejected.seeds.empty());
  EXPECT_TRUE(rejected.traces.empty());
  EXPECT_TRUE(rejected.proposals.empty());
}

TEST(SurfaceCellsPhase10,
     ExactCommittedTorusDoesNotTreatIsolationSeamAsBoundedDiskBoundary) {
  const auto meshPath = directional::tests::benchmark_fixture_path(
      "milestone-g/torus.obj");
  const auto fieldPath = directional::tests::benchmark_fixture_path(
      "milestone-g/torus.rawfield");
  directional::TriMesh mesh;
  ASSERT_TRUE(directional::readOBJ(meshPath.string(), mesh));
  const Eigen::MatrixXd rawField = read_rawfield_fixture(fieldPath, mesh.F.rows());

  directional::pipeline::RemeshOptions options;
  options.lengthRatio = 0.2;
  options.integralSeamless = false;
  options.roundSeams = false;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.surfaceCells.preserveDebugArtifacts = true;
  options.surfaceCells.retainIntermediateGeometry = true;

  const auto result = directional::pipeline::remesh_from_raw_cross_field(
      mesh.V, mesh.F, rawField, options);

  EXPECT_GT(result.diagnostics.surfaceCellTopologyRegionCount, 0U);
  EXPECT_GT(result.diagnostics.surfaceCellInternalIsolationSeamCount, 0U);
  EXPECT_EQ(result.diagnostics.surfaceCellTopologyRegionCount,
            result.diagnostics.surfaceCellConsumedTopologyRegionCount);
  EXPECT_EQ(result.diagnostics.surfaceCellInternalIsolationSeamCount,
            result.diagnostics.surfaceCellConsumedInternalIsolationSeamCount);
  EXPECT_EQ(result.diagnostics.surfaceCellPeriodicHolonomies.size(),
            result.diagnostics.surfaceCellConsumedPeriodicHolonomyCount);
  EXPECT_EQ(1,
            result.diagnostics.surfaceCellMaterializedConnectedComponentCount);
  EXPECT_EQ(0, result.diagnostics.surfaceCellMaterializedBoundaryLoopCount);
  EXPECT_EQ(0, result.diagnostics.surfaceCellMaterializedEulerCharacteristic);
  EXPECT_FALSE(result.diagnostics.surfaceCellFallbackAttempted);
  EXPECT_FALSE(result.diagnostics.surfaceCellSourceGridRecoveryUsed);
  ASSERT_TRUE(result.is_produced())
      << result.diagnostics.terminalFailureCode << ":"
      << result.diagnostics.terminalFailureStage << " producer="
      << result.diagnostics.surfaceCellFirstInvalidProducerStage << "/"
      << result.diagnostics.surfaceCellFirstInvalidProducerReason;
  EXPECT_EQ(directional::SurfaceCellOutputOrigin::CompletedSurfaceCells,
            result.diagnostics.surfaceCellOutputOrigin);
  ASSERT_TRUE(result.surfaceCellContext.hasTraceNetwork);
  const auto &network = result.surfaceCellContext.productSnapshots.traceNetwork;
  const auto &phaseFront = network.phaseFront;
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             phaseFront.rejection_reason());
  EXPECT_TRUE(phaseFront.is_produced());
  ASSERT_FALSE(network.phaseFront.product().sourceTopologyRegions().regions().empty());
  EXPECT_EQ(network.phaseFront.product().sourceTopologyRegions().regions().size(),
            result.diagnostics.surfaceCellTopologyRegionCount);
  ASSERT_EQ(static_cast<std::size_t>(mesh.F.rows()),
            network.phaseFront.product().sourceTopologyRegions().face_count());
  for (std::size_t rowIndex = 0;
       rowIndex < network.phaseFront.product().sourceTopologyRegions().face_count();
       ++rowIndex) {
    const auto row = directional::authority::SourceFaceId::from_index(
        rowIndex, network.phaseFront.product().sourceTopologyRegions().face_count());
    ASSERT_TRUE(row);
    EXPECT_LT(network.phaseFront.product().sourceTopologyRegions()
                  .region_for_row(row.value()).index(),
              network.phaseFront.product().sourceTopologyRegions().regions().size());
  }
  bool sawMultiSheetRegionWithInternalSeam = false;
  for (const auto &region : network.phaseFront.product().sourceTopologyRegions().regions()) {
    if (topology_region_sheets(region).size() > 1U &&
        !region.isolation_seams().empty()) {
      sawMultiSheetRegionWithInternalSeam = true;
    }
  }
  EXPECT_TRUE(sawMultiSheetRegionWithInternalSeam);
  EXPECT_EQ(result.diagnostics.surfaceCellInternalIsolationSeamCount,
            phaseFront.product().isolationSeamTransportCertificates().size());
  EXPECT_EQ(result.diagnostics.surfaceCellTopologyRegionCount,
            result.diagnostics.surfaceCellTopologyRegionHashes.size());
  EXPECT_FALSE(phaseFront.product().periodicHolonomies().empty());
  EXPECT_EQ(phaseFront.product().periodicHolonomies().size(),
            result.diagnostics.surfaceCellPeriodicHolonomies.size());
  ASSERT_EQ(static_cast<std::size_t>(result.product().vertices.rows()),
            result.product().outputVertexLineage.size());
  ASSERT_EQ(static_cast<std::size_t>(result.product().faces.rows()),
            result.product().outputQuadLineage.size());
  EXPECT_GT(result.product().faces.rows(), 0);
  EXPECT_EQ(4, result.product().faces.cols());
  for (const auto &lineage : result.product().outputVertexLineage) {
    EXPECT_TRUE(lineage.sourcePoint.valid());
    EXPECT_FALSE(lineage.sourceTopologyRegions.empty());
    EXPECT_FALSE(lineage.sourceIsolationSheets.empty());
    EXPECT_FALSE(lineage.sourceCharts.empty());
    EXPECT_TRUE(lineage.sourceSupport.has_value());
  }
}

TEST(SurfaceCellsPhase10,
     PeriodicPhaseFrontMalformedHolonomyFailsClosedWithTypedReason) {
  const auto meshPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.obj");
  const auto fieldPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.rawfield");
  directional::TriMesh mesh;
  ASSERT_TRUE(directional::readOBJ(meshPath.string(), mesh));
  const Eigen::MatrixXd rawField = read_rawfield_fixture(fieldPath, mesh.F.rows());
  auto crossField = directional::pipeline::finalize_surface_cell_raw_cross_field(
      mesh, rawField);
  const Eigen::VectorXd targetSize = Eigen::VectorXd::Constant(mesh.V.rows(), 0.25);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);

  // The checked A4 positive and its deliberately malformed tracing variant
  // must share A3 reconstructed from the original, unmodified source field.
  // The selected route mutation must not rewrite independent A3 authority.
  const auto sourceAuthority = directional::geometry::surface_cell_tracing_detail::
      build_source_topology_regions(mesh.F, options);
  ASSERT_TRUE(sourceAuthority.has_value());
  auto sourceAtlas = directional::authority::FieldTransportAtlas::make(
      mesh, *sourceAuthority, options.hardFeatureEdges, crossField);
  ASSERT_TRUE(sourceAtlas.has_value());
  options.fieldTransportAtlas = &sourceAtlas.value();

  const auto valid = directional::geometry::build_surface_cell_network(
      mesh.V, mesh.F, crossField, targetSize, options);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            valid.phaseFront.disposition());
  const auto &holonomy = valid.phaseFront.product().periodicHolonomies().front();
  ASSERT_TRUE(route_is_all_interior(holonomy.route()));
  const auto sourceIncidence = directional::geometry::
      surface_cell_tracing_detail::edge_faces(mesh.F);
  const auto incident = sourceIncidence.find(holonomy.route().steps().front().topology());
  ASSERT_NE(sourceIncidence.end(), incident);
  const auto tamperedTopology = incident->first;
  ASSERT_GE(incident->second[0], 0);
  ASSERT_GE(incident->second[1], 0);
  const auto sourceWide = directional::geometry::
      surface_cell_tracing_detail::edge_matching_indices(sourceIncidence);
  const auto expectedRouteIndex = sourceWide.find(tamperedTopology);
  ASSERT_NE(sourceWide.end(), expectedRouteIndex);
  ASSERT_TRUE(holonomy.route().steps().front().interior().has_value());
  EXPECT_EQ(expectedRouteIndex->second,
            static_cast<int>(holonomy.route().steps().front().interior()->index()));

  auto transition = crossField.edgeTransitions.end();
  int transitionCount = 0;
  for (auto candidate = crossField.edgeTransitions.begin();
       candidate != crossField.edgeTransitions.end(); ++candidate) {
    const bool sameTopology =
        test_source_edge_topology(
            candidate->sourceVertex0, candidate->sourceVertex1) ==
        tamperedTopology;
    const bool reciprocalFaces =
        (candidate->firstFace == incident->second[0] &&
         candidate->secondFace == incident->second[1]) ||
        (candidate->firstFace == incident->second[1] &&
         candidate->secondFace == incident->second[0]);
    if (!sameTopology || !reciprocalFaces) continue;
    ++transitionCount;
    transition = candidate;
  }
  ASSERT_EQ(1, transitionCount);
  ASSERT_NE(crossField.edgeTransitions.end(), transition);
  ASSERT_GE(transition->sourceEdge, 0);
  ASSERT_LT(transition->sourceEdge, mesh.EV.rows());
  ASSERT_EQ(tamperedTopology,
            test_source_edge_topology(
                mesh.EV(transition->sourceEdge, 0),
                mesh.EV(transition->sourceEdge, 1)));
  const bool reciprocalEfFaces =
      (mesh.EF(transition->sourceEdge, 0) == incident->second[0] &&
       mesh.EF(transition->sourceEdge, 1) == incident->second[1]) ||
      (mesh.EF(transition->sourceEdge, 0) == incident->second[1] &&
       mesh.EF(transition->sourceEdge, 1) == incident->second[0]);
  ASSERT_TRUE(reciprocalEfFaces);
  // Do not alter one isolated matching: A3 rejects that local-cycle
  // inconsistency before A4 can inspect periodic holonomy. Use the same
  // committed cylinder with a coherent half-turn field instead.
  const auto fixture = make_periodic_holonomy_route_fixture();
  ASSERT_TRUE((mesh.V.array() == fixture.mesh.V.array()).all());
  ASSERT_TRUE((mesh.F.array() == fixture.mesh.F.array()).all());
  ASSERT_TRUE((rawField.array() == fixture.rawField.array()).all());
  const auto nonzeroField = turning_periodic_route_field(fixture, 2);
  ASSERT_EQ(0, nonzeroField.singularIndices.size());
  const auto rotation = periodic_route_rotation(fixture, nonzeroField);
  ASSERT_TRUE(rotation.has_value());
  ASSERT_EQ(directional::authority::QuarterTurn::from_integer(2), *rotation);
  const auto nonzeroAtlas = directional::authority::FieldTransportAtlas::make(
      mesh, *sourceAuthority, options.hardFeatureEdges, nonzeroField);
  ASSERT_TRUE(nonzeroAtlas.has_value());
  options.fieldTransportAtlas = &nonzeroAtlas.value();
  const auto malformed = directional::geometry::build_surface_cell_network(
      mesh.V, mesh.F, nonzeroField, targetSize, options);
  EXPECT_EQ(directional::geometry::SurfaceCellProducerDisposition::Rejected,
            malformed.phaseFront.disposition());
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontFailureReason::
                PeriodicHolonomyMismatch,
            malformed.phaseFront.rejection_reason());
  EXPECT_TRUE(malformed.seeds.empty());
  EXPECT_TRUE(malformed.traces.empty());
  EXPECT_TRUE(malformed.proposals.empty());
}

TEST(SurfaceCellsPhase10,
     ExactCommittedCylinderReachesAuthoritativePeriodicProducerBoundary) {
  const auto meshPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.obj");
  const auto fieldPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.rawfield");
  directional::TriMesh mesh;
  ASSERT_TRUE(directional::readOBJ(meshPath.string(), mesh));
  const Eigen::MatrixXd rawField = read_rawfield_fixture(fieldPath, mesh.F.rows());

  directional::pipeline::RemeshOptions options;
  options.lengthRatio = 0.2;
  options.integralSeamless = false;
  options.roundSeams = false;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.preserveDebugArtifacts = true;
  options.surfaceCells.retainIntermediateGeometry = true;

  const auto result = directional::pipeline::remesh_from_raw_cross_field(
      mesh.V, mesh.F, rawField, options);
  EXPECT_GT(result.diagnostics.surfaceCellTopologyRegionCount, 0U);
  EXPECT_EQ(result.diagnostics.surfaceCellTopologyRegionCount,
            result.diagnostics.surfaceCellConsumedTopologyRegionCount);
  EXPECT_EQ(result.diagnostics.surfaceCellPeriodicHolonomies.size(),
            result.diagnostics.surfaceCellConsumedPeriodicHolonomyCount);
  EXPECT_EQ(1,
            result.diagnostics.surfaceCellMaterializedConnectedComponentCount);
  EXPECT_EQ(2, result.diagnostics.surfaceCellMaterializedBoundaryLoopCount);
  EXPECT_EQ(0, result.diagnostics.surfaceCellMaterializedEulerCharacteristic);
  EXPECT_FALSE(result.diagnostics.surfaceCellFallbackAttempted);
  EXPECT_FALSE(result.diagnostics.surfaceCellSourceGridRecoveryUsed);
  ASSERT_TRUE(result.is_produced())
      << result.diagnostics.terminalFailureCode << ":"
      << result.diagnostics.terminalFailureStage << " producer="
      << result.diagnostics.surfaceCellFirstInvalidProducerStage << "/"
      << result.diagnostics.surfaceCellFirstInvalidProducerReason;
  EXPECT_EQ(directional::SurfaceCellOutputOrigin::CompletedSurfaceCells,
            result.diagnostics.surfaceCellOutputOrigin);
  ASSERT_TRUE(result.surfaceCellContext.hasTraceNetwork);
  const auto &network = result.surfaceCellContext.productSnapshots.traceNetwork;
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             network.phaseFront.rejection_reason());
  EXPECT_TRUE(network.phaseFront.is_produced());
  EXPECT_FALSE(network.phaseFront.product().periodicHolonomies().empty());
  EXPECT_TRUE(result.diagnostics.surfaceCellPeriodicHolonomyAvailable);
  EXPECT_TRUE(network.seeds.empty());
  EXPECT_TRUE(network.traces.empty());

  // RA-228: on how many rim edges the plan reads as an annulus rim, and with
  // the count of output rim edges the annulus builds there.
  const auto &snapshots = result.surfaceCellContext.productSnapshots;
  if (!snapshots.globalTopologyPlan.has_value() ||
      !snapshots.globalConformityBaseline.has_value() ||
      !snapshots.fieldAlignedCurveNetwork.has_value()) {
    std::cout << "annulus-read case=CommittedCylinder inputs=missing" << std::endl;
    return;
  }
  const auto &curveNetwork = *snapshots.fieldAlignedCurveNetwork;
  std::map<directional::authority::NetworkEdgeId, std::size_t> output;
  std::size_t outputRimEdges = 0U;
  std::size_t recorded = 0U;
  // RA-229: the rim edge under each lattice column, on each rim.
  std::array<std::map<std::int64_t, directional::authority::NetworkEdgeId>, 2>
      columnEdge;
  for (const auto &edge : network.phaseFront.product().edges()) {
    if (edge.boundaryKind !=
            directional::geometry::SurfaceFrontBoundaryKind::GenuineSourceBoundary ||
        edge.route.steps().empty()) {
      continue;
    }
    ++outputRimEdges;
    if (edge.sharedBoundaryInterval.has_value()) ++recorded;
    const auto *mandatory =
        curveNetwork.find_mandatory_edge(edge.route.steps().front().topology());
    if (mandatory != nullptr) {
      ++output[mandatory->id];
      const std::int64_t column =
          std::min<std::int64_t>(edge.fromLattice.latticeCoordinate.x,
                                 edge.toLattice.latticeCoordinate.x);
      columnEdge[edge.fromLattice.latticeCoordinate.y == 0 ? 0U : 1U].emplace(
          column, mandatory->id);
    }
  }
  std::size_t rimEdges = 0U;
  std::size_t readable = 0U;
  std::size_t equalOutput = 0U;
  std::map<directional::authority::NetworkEdgeId, std::size_t> planCount;
  for (const auto &mandatory : curveNetwork.mandatory_edges()) {
    if (mandatory.kind != directional::geometry::SurfaceCellRailKind::Boundary) {
      continue;
    }
    ++rimEdges;
    const auto arcs =
        directional::geometry::surface_cell_tracing_detail::source_edge_arc_breakpoints(
            *snapshots.globalTopologyPlan, *snapshots.globalConformityBaseline,
            mandatory.id, mandatory.sourceEdge);
    if (!arcs) continue;
    const auto rim =
        directional::geometry::surface_cell_tracing_detail::read_annulus_rim_edge(
            *arcs, true);
    if (!rim) continue;
    ++readable;
    planCount.emplace(mandatory.id, rim->size());
    const auto built = output.find(mandatory.id);
    if (built != output.end() && built->second == rim->size()) ++equalOutput;
  }
  // RA-229: the annulus pairs the two rim edges whose output edges share a
  // lattice column into one strip. The plan pairs a strip when it gives both
  // edges the same count; the annulus can read the plan only if every strip
  // pairs.
  std::set<std::pair<directional::authority::NetworkEdgeId,
                     directional::authority::NetworkEdgeId>>
      strips;
  for (const auto &[column, first] : columnEdge[0]) {
    const auto second = columnEdge[1].find(column);
    if (second != columnEdge[1].end()) strips.emplace(first, second->second);
  }
  std::size_t paired = 0U;
  for (const auto &[first, second] : strips) {
    const auto a = planCount.find(first);
    const auto b = planCount.find(second);
    if (a != planCount.end() && b != planCount.end() && a->second == b->second) {
      ++paired;
    }
  }
  std::array<std::set<directional::authority::NetworkEdgeId>, 2> rimSources;
  std::array<std::size_t, 2> planRim{0U, 0U};
  for (std::size_t rim = 0U; rim < 2U; ++rim) {
    for (const auto &[column, edge] : columnEdge[rim]) rimSources[rim].insert(edge);
    for (const auto &edge : rimSources[rim]) {
      const auto count = planCount.find(edge);
      if (count != planCount.end()) planRim[rim] += count->second;
    }
  }
  std::cout << "annulus-pair case=CommittedCylinder strips=" << strips.size()
            << " paired=" << paired << " rimSources=" << rimSources[0].size()
            << '/' << rimSources[1].size() << " planRims=" << planRim[0] << '/'
            << planRim[1] << std::endl;
  std::cout << "annulus-read case=CommittedCylinder rimEdges=" << rimEdges
            << " readable=" << readable << " equalOutput=" << equalOutput
            << " outputRimEdges=" << outputRimEdges << " recorded=" << recorded
            << std::endl;
  // RA-228: the annulus reads both rims from the plan, so every output rim
  // edge records its interval.
  EXPECT_GT(outputRimEdges, 0U);
  EXPECT_EQ(outputRimEdges, recorded);
}


TEST(SurfaceCellsPhase10,
     ExactCommittedPlaneUsesAuthoritativeProductionProducerBoundary) {
  const auto meshPath = directional::tests::benchmark_fixture_path(
      "milestone-g/plane.obj");
  const auto fieldPath = directional::tests::benchmark_fixture_path(
      "milestone-g/plane.rawfield");
  directional::TriMesh mesh;
  ASSERT_TRUE(directional::readOBJ(meshPath.string(), mesh));
  const Eigen::MatrixXd rawField =
      read_rawfield_fixture(fieldPath, mesh.F.rows());

  directional::pipeline::RemeshOptions options;
  options.lengthRatio = 0.2;
  options.integralSeamless = false;
  options.roundSeams = false;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.preserveDebugArtifacts = true;
  options.surfaceCells.retainIntermediateGeometry = true;

  const auto result = directional::pipeline::remesh_from_raw_cross_field(
      mesh.V, mesh.F, rawField, options);

  ASSERT_TRUE(result.surfaceCellContext.hasTraceNetwork);
  const auto &network = result.surfaceCellContext.productSnapshots.traceNetwork;
  EXPECT_EQ("Produced",
            result.diagnostics.surfaceCellAuthoritativeProducerDisposition);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             network.phaseFront.rejection_reason());
  EXPECT_TRUE(network.phaseFront.is_produced());
  EXPECT_EQ(64U, network.phaseFront.product().cells().size());
  EXPECT_TRUE(network.seeds.empty());
  EXPECT_TRUE(network.traces.empty());
  ASSERT_TRUE(result.is_produced())
      << result.diagnostics.terminalFailureCode << ":"
      << result.diagnostics.terminalFailureStage;
  EXPECT_EQ(64U, result.diagnostics.surfaceCellCompletedQuadCount);
}


struct VertexContinuationRouteFixture {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
  Eigen::MatrixXd faceAxisX;
  Eigen::MatrixXd faceAxisY;
  std::map<directional::authority::SourceEdgeTopologyKey, std::array<int, 2>> edgeFaces;
  std::map<directional::authority::SourceEdgeTopologyKey, int> edgeMatchingIndices;
  std::vector<directional::fields::CrossFieldEdgeTransition> transitions;
  Eigen::VectorXi legacyMatching;
  Eigen::VectorXd legacyEffort;
  directional::geometry::SurfaceCellTracingOptions options;
  std::vector<directional::authority::SourceEdgeTopologyKey> forwardTopology;
  std::vector<int> forwardCompactEdges;
  Eigen::RowVector3d forwardDirection = Eigen::RowVector3d::Zero();
};

VertexContinuationRouteFixture make_vertex_continuation_route_fixture() {
  namespace detail = directional::geometry::surface_cell_tracing_detail;
  VertexContinuationRouteFixture fixture;
  fixture.vertices.resize(5, 3);
  fixture.vertices << 0.0, 0.0, 0.0,
                      1.0, 0.0, 0.0,
                      0.0, 1.0, 0.0,
                     -1.0, 0.0, 0.0,
                      0.0,-1.0, 0.0;
  fixture.faces.resize(4, 3);
  fixture.faces << 0, 1, 2,
                   0, 2, 3,
                   0, 3, 4,
                   0, 4, 1;

  const double invSqrt2 = 1.0 / std::sqrt(2.0);
  const Eigen::RowVector3d diagonal(invSqrt2, invSqrt2, 0.0);
  const Eigen::RowVector3d perpendicular(-invSqrt2, invSqrt2, 0.0);
  fixture.forwardDirection = diagonal;
  fixture.faceAxisX.resize(4, 3);
  fixture.faceAxisY.resize(4, 3);
  fixture.faceAxisX.row(0) = perpendicular;
  fixture.faceAxisY.row(0) = -diagonal;
  fixture.faceAxisX.row(1) = perpendicular;
  fixture.faceAxisY.row(1) = diagonal;
  fixture.faceAxisX.row(2) = diagonal;
  fixture.faceAxisY.row(2) = perpendicular;
  fixture.faceAxisX.row(3) = perpendicular;
  fixture.faceAxisY.row(3) = -diagonal;

  fixture.edgeFaces = detail::edge_faces(fixture.faces);
  fixture.edgeMatchingIndices = detail::edge_matching_indices(fixture.edgeFaces);
  const auto first = test_source_edge_topology(0, 3);
  const auto second = test_source_edge_topology(0, 2);
  fixture.forwardTopology = {first, second};
  fixture.forwardCompactEdges = {2, 1};

  directional::fields::CrossFieldEdgeTransition firstTransition;
  firstTransition.sourceEdge = 2;
  firstTransition.sourceVertex0 = 0;
  firstTransition.sourceVertex1 = 3;
  firstTransition.firstFace = 2;
  firstTransition.secondFace = 1;
  firstTransition.matching = 1;
  firstTransition.effort = 0.25;
  fixture.transitions.push_back(firstTransition);

  directional::fields::CrossFieldEdgeTransition secondTransition;
  secondTransition.sourceEdge = 1;
  secondTransition.sourceVertex0 = 0;
  secondTransition.sourceVertex1 = 2;
  secondTransition.firstFace = 1;
  secondTransition.secondFace = 0;
  secondTransition.matching = 2;
  secondTransition.effort = 0.5;
  fixture.transitions.push_back(secondTransition);

  fixture.legacyMatching =
      Eigen::VectorXi::Zero(static_cast<int>(fixture.edgeMatchingIndices.size()));
  fixture.legacyEffort =
      Eigen::VectorXd::Zero(static_cast<int>(fixture.edgeMatchingIndices.size()));
  fixture.legacyMatching[fixture.edgeMatchingIndices.at(first)] = -1;
  fixture.legacyMatching[fixture.edgeMatchingIndices.at(second)] = -2;
  fixture.legacyEffort[fixture.edgeMatchingIndices.at(first)] = 0.25;
  fixture.legacyEffort[fixture.edgeMatchingIndices.at(second)] = 0.5;

  fixture.options.sourceFaceComponents = {0, 0, 0, 0};
  fixture.options.sourceFaceSheets = {0, 0, 0, 0};
  fixture.options.hardFeatureEdges.insert(test_source_edge_topology(0, 1));
  fixture.options.hardFeatureEdges.insert(test_source_edge_topology(0, 4));
  return fixture;
}

directional::geometry::surface_cell_tracing_detail::VertexContinuationResult
resolve_vertex_continuation_fixture(
    const VertexContinuationRouteFixture &fixture, const int currentFace,
    const int currentFamily, const int currentSign,
    const Eigen::RowVector3d &incomingDirection,
    const std::vector<directional::fields::CrossFieldEdgeTransition>
        *transitions) {
  namespace detail = directional::geometry::surface_cell_tracing_detail;
  const auto lookup = transitions != nullptr
                          ? detail::edge_transition_lookup(
                                *transitions, static_cast<std::size_t>(fixture.vertices.rows()))
                          : detail::EdgeTransitionLookup{};
  return detail::resolve_vertex_continuation(
      fixture.vertices, fixture.faces, fixture.faceAxisX, fixture.faceAxisY,
      fixture.edgeFaces, fixture.edgeMatchingIndices, lookup, currentFace, 0,
      currentFamily, currentSign, incomingDirection, fixture.options,
      &fixture.legacyMatching, &fixture.legacyEffort, transitions);
}

TEST(SurfaceCellVertexContinuationRouteTransportAuthorityMigration,
     MultiStepContinuationComposesTypedTransport) {
  const auto fixture = make_vertex_continuation_route_fixture();
  ASSERT_EQ(2U, fixture.transitions.size());
  EXPECT_EQ(1, fixture.transitions[0].matching);
  EXPECT_EQ(2, fixture.transitions[1].matching);

  const auto result = resolve_vertex_continuation_fixture(
      fixture, 2, 0, 1, fixture.forwardDirection, &fixture.transitions);

  ASSERT_EQ(directional::geometry::surface_cell_tracing_detail::
                VertexContinuationStatus::Found,
            result.status);
  EXPECT_EQ(0, result.face);
  EXPECT_EQ((std::vector<int>{2, 1, 0}), result.facePath);
  EXPECT_EQ(3, result.matching);
  EXPECT_EQ(1, result.family);
  EXPECT_EQ(-1, result.sign);
  EXPECT_TRUE(result.direction.isApprox(fixture.forwardDirection, 1.0e-12));
}

TEST(SurfaceCellVertexContinuationRouteTransportAuthorityMigration,
     ReverseObservedContinuationUsesExactTransportInverse) {
  const auto fixture = make_vertex_continuation_route_fixture();
  const auto forward = resolve_vertex_continuation_fixture(
      fixture, 2, 0, 1, fixture.forwardDirection, &fixture.transitions);
  const auto reverse = resolve_vertex_continuation_fixture(
      fixture, 0, 1, 1, -fixture.forwardDirection, &fixture.transitions);

  ASSERT_EQ(directional::geometry::surface_cell_tracing_detail::
                VertexContinuationStatus::Found,
            forward.status);
  ASSERT_EQ(directional::geometry::surface_cell_tracing_detail::
                VertexContinuationStatus::Found,
            reverse.status);
  EXPECT_EQ(3, forward.matching);
  EXPECT_EQ(1, reverse.matching);
  EXPECT_EQ((std::vector<int>{0, 1, 2}), reverse.facePath);
  EXPECT_EQ(0, fixture_quarter_turn(forward.matching + reverse.matching));
}

TEST(SurfaceCellVertexContinuationRouteTransportAuthorityMigration,
     EquivalentSignedRepresentationsNormalizeSemantically) {
  const auto fixture = make_vertex_continuation_route_fixture();
  auto plusFour = fixture.transitions;
  plusFour[0].matching += 4;
  auto minusFour = fixture.transitions;
  minusFour[1].matching -= 4;

  const auto baseline = resolve_vertex_continuation_fixture(
      fixture, 2, 0, 1, fixture.forwardDirection, &fixture.transitions);
  const auto positive = resolve_vertex_continuation_fixture(
      fixture, 2, 0, 1, fixture.forwardDirection, &plusFour);
  const auto negative = resolve_vertex_continuation_fixture(
      fixture, 2, 0, 1, fixture.forwardDirection, &minusFour);

  for (const auto *result : {&baseline, &positive, &negative}) {
    ASSERT_EQ(directional::geometry::surface_cell_tracing_detail::
                  VertexContinuationStatus::Found,
              result->status);
    EXPECT_EQ(3, result->matching);
    EXPECT_EQ((std::vector<int>{2, 1, 0}), result->facePath);
  }
}

TEST(SurfaceCellVertexContinuationRouteTransportAuthorityMigration,
     ContinuationFacePathPreservesIndependentCompactRouteAuthority) {
  const auto fixture = make_vertex_continuation_route_fixture();
  ASSERT_EQ(2U, fixture.forwardTopology.size());
  ASSERT_EQ(2U, fixture.forwardCompactEdges.size());
  EXPECT_EQ(test_source_edge_topology(0, 3),
            fixture.forwardTopology[0]);
  EXPECT_EQ(test_source_edge_topology(0, 2),
            fixture.forwardTopology[1]);
  EXPECT_EQ((std::vector<int>{2, 1}), fixture.forwardCompactEdges);

  const auto result = resolve_vertex_continuation_fixture(
      fixture, 2, 0, 1, fixture.forwardDirection, &fixture.transitions);
  ASSERT_EQ(directional::geometry::surface_cell_tracing_detail::
                VertexContinuationStatus::Found,
            result.status);
  EXPECT_EQ((std::vector<int>{2, 1, 0}), result.facePath);
  EXPECT_EQ(3, result.matching);
}

TEST(SurfaceCellVertexContinuationRouteTransportAuthorityMigration,
     MalformedAuthoritativeStepProvenanceFailsClosedWithoutLegacyFallback) {
  const auto fixture = make_vertex_continuation_route_fixture();
  const auto baseline = resolve_vertex_continuation_fixture(
      fixture, 2, 0, 1, fixture.forwardDirection, &fixture.transitions);
  ASSERT_EQ(directional::geometry::surface_cell_tracing_detail::
                VertexContinuationStatus::Found,
            baseline.status);

  auto malformed = fixture.transitions;
  malformed[0].sourceEdge = -1;
  const auto rejected = resolve_vertex_continuation_fixture(
      fixture, 2, 0, 1, fixture.forwardDirection, &malformed);
  EXPECT_EQ(directional::geometry::surface_cell_tracing_detail::
                VertexContinuationStatus::FieldMetadata,
            rejected.status);
  EXPECT_EQ(-1, rejected.face);
  EXPECT_TRUE(rejected.facePath.empty());
}

TEST(SurfaceCellVertexContinuationRouteTransportAuthorityMigration,
     LegacyMatchingPathUsesSameTypedRouteComposition) {
  const auto fixture = make_vertex_continuation_route_fixture();
  const auto authoritative = resolve_vertex_continuation_fixture(
      fixture, 2, 0, 1, fixture.forwardDirection, &fixture.transitions);
  const auto legacy = resolve_vertex_continuation_fixture(
      fixture, 2, 0, 1, fixture.forwardDirection, nullptr);

  ASSERT_EQ(directional::geometry::surface_cell_tracing_detail::
                VertexContinuationStatus::Found,
            authoritative.status);
  ASSERT_EQ(directional::geometry::surface_cell_tracing_detail::
                VertexContinuationStatus::Found,
            legacy.status);
  EXPECT_EQ(authoritative.face, legacy.face);
  EXPECT_EQ(authoritative.family, legacy.family);
  EXPECT_EQ(authoritative.sign, legacy.sign);
  EXPECT_EQ(authoritative.facePath, legacy.facePath);
  EXPECT_EQ(3, authoritative.matching);
  EXPECT_EQ(3, legacy.matching);
  EXPECT_NEAR(authoritative.matchingEffort, legacy.matchingEffort, 1.0e-12);
}


TEST(SurfaceCellPhaseFrontFieldChartAuthorityMigration,
     PlanarMultiFaceFrontPublishesCheckedSingleChart) {
  const directional::TriMesh mesh = make_vertex_fan_plane_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  const Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(mesh.V.rows(), 0.125);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);

  const auto network = build_phase10_with_source_atlas(
      mesh, crossField, targetSize, options);

  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             network.phaseFront.rejection_reason());
  ASSERT_FALSE(network.phaseFront.product().cells().empty());
  for (const auto &cell : network.phaseFront.product().cells()) {
    for (const auto &state : cell.lattice) {
      ASSERT_TRUE(state.sourceChart.has_value());
      EXPECT_EQ(test_field_chart_id(0), state.sourceChart.value());
    }
  }
}

TEST(SurfaceCellPhaseFrontFieldChartAuthorityMigration,
     MultipleOrientationChartsPreserveEstablishedNumbering) {
  const SegmentRouteFixture fixture = make_segment_route_fixture();
  const auto network =
      build_segment_route_network(fixture, fixture.authoritativeField);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             network.phaseFront.rejection_reason());

  ASSERT_GT(fixture.mesh.F.rows(), 10);
  std::vector<int> expectedChartByFace(
      static_cast<std::size_t>(fixture.mesh.F.rows()), 0);
  expectedChartByFace[3] = 1;
  expectedChartByFace[10] = 2;

  std::map<int, std::set<int>> compatibilityChartsByFace;
  std::set<int> producerCompatibilityCharts;
  for (const auto &cell : network.phaseFront.product().cells()) {
    for (const auto &path : cell.boundaryPaths) {
      for (const auto &segment : path) {
        ASSERT_GE(segment.face, 0);
        ASSERT_LT(segment.face, fixture.mesh.F.rows());
        const int expectedChart =
            expectedChartByFace[static_cast<std::size_t>(segment.face)];
        ASSERT_TRUE(segment.sourceChart.has_value());
        EXPECT_EQ(static_cast<std::size_t>(expectedChart),
                  segment.sourceChart->index())
            << "source face " << segment.face
            << " must preserve the hard-authored producer chart identity";
        compatibilityChartsByFace[segment.face].insert(
            static_cast<int>(segment.sourceChart->index()));
        producerCompatibilityCharts.insert(
            static_cast<int>(segment.sourceChart->index()));
      }
    }
  }
  EXPECT_EQ((std::set<int>{0, 1, 2}), producerCompatibilityCharts);
  EXPECT_EQ((std::set<int>{1}), compatibilityChartsByFace[3]);
  EXPECT_EQ((std::set<int>{2}), compatibilityChartsByFace[10]);

  std::set<directional::authority::FieldChartId> typedOccurrenceCharts;
  for (const auto &cell : network.phaseFront.product().cells()) {
    ASSERT_EQ(cell.corners.size(), cell.lattice.size());
    for (std::size_t corner = 0; corner < cell.lattice.size(); ++corner) {
      const auto &state = cell.lattice[corner];
      ASSERT_TRUE(state.sourceChart.has_value());
      const int sourceFace = cell.corners[corner].face;
      ASSERT_GE(sourceFace, 0);
      ASSERT_LT(sourceFace, fixture.mesh.F.rows());
      const auto typedChart = state.sourceChart.value();
      const auto expectedTypedChart = directional::authority::FieldChartId::from_index(
          expectedChartByFace[static_cast<std::size_t>(sourceFace)], 3U);
      ASSERT_TRUE(expectedTypedChart);
      EXPECT_EQ(expectedTypedChart.value(), typedChart)
          << "lattice occurrence on source face " << sourceFace
          << " must carry that face's producer-owned FieldChartId";
      typedOccurrenceCharts.insert(typedChart);
    }
  }
  EXPECT_GE(typedOccurrenceCharts.size(), 2U)
      << "the fixture must exercise more than the default chart in actual "
         "constructive-front occurrences";
}

TEST(SurfaceCellPhaseFrontFieldChartAuthorityMigration,
     NumericCoincidenceCannotCrossAuthorityDomains) {
  using directional::authority::AuthorityDomain;
  using directional::authority::DomainErrorCode;
  using directional::authority::FieldChartId;
  const auto chart = directional::authority::FieldChartId::from_index(0, 1);
  const auto face = directional::authority::SourceFaceId::from_index(0, 1);
  ASSERT_TRUE(chart);
  ASSERT_TRUE(face);
  EXPECT_EQ(FieldChartId::domain(), AuthorityDomain::FieldChart);
  EXPECT_EQ(directional::authority::SourceFaceId::domain(),
            AuthorityDomain::SourceFace);
  EXPECT_NE(FieldChartId::domain(), directional::authority::SourceFaceId::domain());

  const auto wrongDomain = FieldChartId::from_domain_index(
      AuthorityDomain::SourceFace, 0, 1);
  ASSERT_FALSE(wrongDomain);
  EXPECT_EQ(DomainErrorCode::DomainMismatch, wrongDomain.error().code);
  EXPECT_EQ(AuthorityDomain::FieldChart, wrongDomain.error().expectedDomain);
}

TEST(SurfaceCellPhaseFrontFieldChartAuthorityMigration,
     MissingOrInvalidChartAuthorityCannotMasqueradeAsValid) {
  directional::geometry::LocalLatticeState state;
  EXPECT_FALSE(state.sourceChart.has_value());

  const auto negative =
      directional::authority::FieldChartId::from_index(-1, 3);
  const auto outOfRange =
      directional::authority::FieldChartId::from_index(3, 3);
  EXPECT_FALSE(negative);
  EXPECT_FALSE(outOfRange);

  const auto valid =
      directional::authority::FieldChartId::from_index(0, 3);
  ASSERT_TRUE(valid);
  state.sourceChart = valid.value();
  ASSERT_TRUE(state.sourceChart.has_value());
  EXPECT_EQ(test_field_chart_id(0), state.sourceChart.value());
}

TEST(SurfaceCellPhaseFrontFieldChartAuthorityMigration,
     FaceRowPermutationPreservesTypedPlanarChartAuthority) {
  const directional::TriMesh forwardMesh = make_vertex_fan_plane_mesh(false);
  const directional::TriMesh reverseMesh = make_vertex_fan_plane_mesh(true);
  const auto forwardField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          forwardMesh, constant_xy_raw_field(forwardMesh.F.rows()));
  const auto reverseField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          reverseMesh, constant_xy_raw_field(reverseMesh.F.rows()));
  const Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(forwardMesh.V.rows(), 0.125);
  directional::geometry::SurfaceCellTracingOptions forwardOptions;
  forwardOptions.sourceFaceComponents.assign(
      static_cast<std::size_t>(forwardMesh.F.rows()), 0);
  forwardOptions.sourceFaceSheets.assign(
      static_cast<std::size_t>(forwardMesh.F.rows()), 0);
  directional::geometry::SurfaceCellTracingOptions reverseOptions = forwardOptions;

  const auto forward = build_phase10_with_source_atlas(
      forwardMesh, forwardField, targetSize, forwardOptions);
  const auto reverse = build_phase10_with_source_atlas(
      reverseMesh, reverseField, targetSize, reverseOptions);

  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            forward.phaseFront.disposition());
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            reverse.phaseFront.disposition());
  ASSERT_EQ(forward.phaseFront.product().cells().size(), reverse.phaseFront.product().cells().size());
  for (const auto *network : {&forward, &reverse}) {
    for (const auto &cell : network->phaseFront.product().cells()) {
      for (const auto &state : cell.lattice) {
        ASSERT_TRUE(state.sourceChart.has_value());
        EXPECT_EQ(test_field_chart_id(0), state.sourceChart.value());
      }
    }
  }
}

TEST(SurfaceCellPhaseFrontFieldChartAuthorityMigration,
     PeriodicAndBoundedDiskSingleChartPathsUseCheckedChartZero) {
  const CurvedDiskFixture disk = make_curved_disk_fixture();
  const auto bounded = directional::geometry::build_surface_cell_network(
      disk.vertices, disk.faces, disk.faceAxisX, disk.faceAxisY,
      disk.targetSize, disk.options);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            bounded.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             bounded.phaseFront.rejection_reason());
  ASSERT_FALSE(bounded.phaseFront.product().cells().empty());
  for (const auto &cell : bounded.phaseFront.product().cells()) {
    for (const auto &state : cell.lattice) {
      ASSERT_TRUE(state.sourceChart.has_value());
      EXPECT_EQ(test_field_chart_id(0), state.sourceChart.value());
    }
  }

  const auto meshPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.obj");
  const auto fieldPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.rawfield");
  directional::TriMesh mesh;
  ASSERT_TRUE(directional::readOBJ(meshPath.string(), mesh));
  const Eigen::MatrixXd rawField =
      read_rawfield_fixture(fieldPath, mesh.F.rows());
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(mesh,
                                                                    rawField);
  const Eigen::VectorXd target =
      Eigen::VectorXd::Constant(mesh.V.rows(), 0.25);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  // The bounded-disk half already carries independent source A3. Give the
  // original cylinder half the same checked-factory ingress without changing
  // its field, target, sheet labels or chart-zero assertions.
  const auto periodic = build_phase10_with_source_atlas(
      mesh, crossField, target, options);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            periodic.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             periodic.phaseFront.rejection_reason());
  ASSERT_FALSE(periodic.phaseFront.product().cells().empty());
  for (const auto &cell : periodic.phaseFront.product().cells()) {
    for (const auto &state : cell.lattice) {
      ASSERT_TRUE(state.sourceChart.has_value());
      EXPECT_EQ(test_field_chart_id(0), state.sourceChart.value());
    }
  }
}


// Reconstruct independent A2/A3 authority from the source mesh and the
// original cross field before exercising an ordinary Phase10 A4 publication.
// A checked A4 factory must not be made to accept a null atlas merely to
// preserve an older synthetic test ingress.
directional::geometry::SurfaceCellNetwork
build_phase10_with_source_atlas(
    const directional::TriMesh &mesh,
    const directional::fields::CrossFieldResult &crossField,
    const Eigen::VectorXd &targetSize,
    directional::geometry::SurfaceCellTracingOptions options) {
  const auto sourceAuthority =
      directional::geometry::surface_cell_tracing_detail::
          build_source_topology_regions(mesh.F, options);
  if (!sourceAuthority) {
    throw std::runtime_error("Phase10 test source A2 authority unavailable");
  }
  auto sourceAtlas = directional::authority::FieldTransportAtlas::make(
      mesh, *sourceAuthority, options.hardFeatureEdges, crossField);
  if (!sourceAtlas) {
    throw std::runtime_error("Phase10 test independent A3 atlas unavailable");
  }
  options.fieldTransportAtlas = &sourceAtlas.value();
  return directional::geometry::build_surface_cell_network(
      mesh.V, mesh.F, crossField, targetSize, options);
}

TEST(SurfaceCellAuthorityContractCutover,
     PlanarCellsReferenceRegionThatOwnsComponentAndSheet) {
  const directional::TriMesh mesh = make_vertex_fan_plane_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  const Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(mesh.V.rows(), 0.125);
  directional::geometry::SurfaceCellTracingOptions options;

  const auto network = build_phase10_with_source_atlas(
      mesh, crossField, targetSize, options);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             network.phaseFront.rejection_reason());
  ASSERT_EQ(1U, network.phaseFront.product().sourceTopologyRegions().regions().size());
  ASSERT_FALSE(network.phaseFront.product().cells().empty());
  const auto &region = network.phaseFront.product().sourceTopologyRegions().regions().front();
  ASSERT_EQ(1U, topology_region_sheets(region).size());
  EXPECT_EQ(test_source_component_id(0), region.component());
  EXPECT_EQ(test_isolation_sheet_id(0), topology_region_sheets(region).front());
  for (const auto &cell : network.phaseFront.product().cells()) {
    EXPECT_EQ(region.id(), cell.sourceTopologyRegion);
  }
}

TEST(SurfaceCellAuthorityContractCutover,
     ExplicitSourceLabelsRemainDistinctTypedDomains) {
  static_assert(!std::is_same_v<directional::authority::SourceComponentId,
                                directional::authority::IsolationSheetId>);
  static_assert(!std::is_same_v<directional::authority::TopologyRegionId,
                                directional::authority::IsolationSheetId>);
  const directional::TriMesh mesh = make_vertex_fan_plane_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  const Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(mesh.V.rows(), 0.125);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(static_cast<std::size_t>(mesh.F.rows()), 2);
  options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 5);

  const auto network = build_phase10_with_source_atlas(
      mesh, crossField, targetSize, options);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition());
  ASSERT_EQ(1U, network.phaseFront.product().sourceTopologyRegions().regions().size());
  const auto &region = network.phaseFront.product().sourceTopologyRegions().regions().front();
  ASSERT_EQ(1U, topology_region_sheets(region).size());
  EXPECT_EQ(test_source_component_id(2), region.component());
  EXPECT_EQ(test_isolation_sheet_id(5), topology_region_sheets(region).front());
  for (const auto &cell : network.phaseFront.product().cells()) {
    EXPECT_EQ(region.id(), cell.sourceTopologyRegion);
  }
}

TEST(SurfaceCellAuthorityContractCutover,
     MultiSheetCellsDeriveCompleteSheetSetFromOwningRegion) {
  const directional::TriMesh mesh = make_square_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents = {0, 0};
  options.sourceFaceSheets = {0, 1};
  const Eigen::VectorXd targetSize = Eigen::VectorXd::Constant(4, 0.5);

  const auto network = build_phase10_with_source_atlas(
      mesh, crossField, targetSize, options);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             network.phaseFront.rejection_reason());
  ASSERT_EQ(1U, network.phaseFront.product().sourceTopologyRegions().regions().size());
  const auto &region = network.phaseFront.product().sourceTopologyRegions().regions().front();
  ASSERT_EQ(2U, topology_region_sheets(region).size());
  EXPECT_EQ(test_isolation_sheet_id(0), topology_region_sheets(region)[0]);
  EXPECT_EQ(test_isolation_sheet_id(1), topology_region_sheets(region)[1]);
  for (const auto &cell : network.phaseFront.product().cells()) {
    EXPECT_EQ(region.id(), cell.sourceTopologyRegion);
    EXPECT_EQ((std::vector<directional::authority::IsolationSheetId>{
                   test_isolation_sheet_id(0), test_isolation_sheet_id(1)}),
              phase_front_sheets(network.phaseFront, cell));
    EXPECT_FALSE(phase_front_single_sheet(network.phaseFront, cell).has_value());
  }
}

TEST(SurfaceCellAuthorityContractCutover,
     CellAndEdgeConsumersReferenceThePublishedRegion) {
  const directional::TriMesh mesh = make_disconnected_square_pair_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  const Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(mesh.V.rows(), 0.5);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);

  const auto network = build_phase10_with_source_atlas(
      mesh, crossField, targetSize, options);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition());
  ASSERT_EQ(2U, network.phaseFront.product().sourceTopologyRegions().regions().size());
  std::map<directional::authority::CellId,
           const directional::geometry::SurfacePhaseFrontCell *> cellsById;
  for (const auto &cell : network.phaseFront.product().cells()) {
    ASSERT_TRUE(cellsById.emplace(cell.id, &cell).second);
    EXPECT_EQ(cell.sourceTopologyRegion,
              phase_front_region(network.phaseFront, cell).id());
  }
  ASSERT_FALSE(network.phaseFront.product().edges().empty());
  for (const auto &edge : network.phaseFront.product().edges()) {
    const auto owner = cellsById.find(edge.filledCell);
    ASSERT_NE(cellsById.end(), owner);
    EXPECT_EQ(owner->second->sourceTopologyRegion, edge.sourceTopologyRegion);
    EXPECT_EQ(edge.sourceTopologyRegion,
              phase_front_region(network.phaseFront, edge).id());
  }
}

TEST(SurfaceCellAuthorityContractCutover,
     ProductionAggregationCounterfactualIgnoresPreConsumerRawProjectionTamper) {
  const directional::TriMesh mesh = make_disconnected_square_pair_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.parallelizeComponents = true;
  options.maxComponentThreads = 2;
  options.lengthRatio = 0.2;

  const auto baseline =
      directional::pipeline::remesh_surface_cell_components_from_cross_field(
          mesh.V, mesh.F, crossField, options);
  const auto tampered = directional::pipeline::remesh_pipeline_detail::
      remesh_surface_cell_components_from_cross_field_counterfactual(
          mesh.V, mesh.F, crossField, options,
          [](const std::size_t componentIndex,
             directional::pipeline::RemeshResult &componentResult,
              directional::pipeline::remesh_pipeline_detail::
                  SurfaceCellComponentStageProducts &) {
            const int token = 10000 + static_cast<int>(componentIndex) * 1000;
            for (auto &point : componentResult.product().outputVertexProvenance) {
              point.component = token + 1;
              point.sheet = token + 2;
            }
            for (auto &lineage : componentResult.product().outputVertexLineage) {
              lineage.sourcePoint.component = token + 3;
              lineage.sourcePoint.sheet = token + 4;
              lineage.featureInterval.start.component = token + 5;
              lineage.featureInterval.start.sheet = token + 6;
              lineage.featureInterval.end.component = token + 7;
              lineage.featureInterval.end.sheet = token + 8;
            }
            for (auto &patch : componentResult.surfaceCellContext.productSnapshots.completedPatches) {
              for (auto &point : patch.vertexProvenance) {
                point.component = token + 9;
                point.sheet = token + 10;
              }
              for (auto &lineage : patch.vertexLineage) {
                lineage.sourcePoint.component = token + 11;
                lineage.sourcePoint.sheet = token + 12;
                lineage.featureInterval.start.component = token + 13;
                lineage.featureInterval.start.sheet = token + 14;
                lineage.featureInterval.end.component = token + 15;
                lineage.featureInterval.end.sheet = token + 16;
              }
            }
            for (int &component :
                 componentResult.surfaceCellContext.productSnapshots.sourceSurfaceLabels
                     .componentByFace) {
              component = token + 17;
            }
            for (int &sheet :
                 componentResult.surfaceCellContext.productSnapshots.sourceSurfaceLabels
                     .localSheetByFace) {
              sheet = token + 18;
            }
          });

  ASSERT_TRUE(baseline.is_produced())
      << baseline.diagnostics.terminalFailureCode << ':'
      << baseline.diagnostics.terminalFailureStage;
  ASSERT_TRUE(tampered.is_produced())
      << tampered.diagnostics.terminalFailureCode << ':'
      << tampered.diagnostics.terminalFailureStage;
  EXPECT_EQ(2U, baseline.diagnostics.componentCount);
  EXPECT_EQ(baseline.product().vertices, tampered.product().vertices);
  EXPECT_EQ(baseline.product().faces, tampered.product().faces);
  EXPECT_EQ(baseline.product().degrees, tampered.product().degrees);

  const auto typedSnapshot = [](const directional::pipeline::RemeshResult &value) {
    using Row = std::tuple<
        std::vector<directional::authority::TopologyRegionId>,
        std::vector<directional::authority::IsolationSheetId>,
        std::vector<directional::geometry::SourceProjectionChart>,
        directional::authority::SourceSupport>;
    std::vector<Row> rows;
    rows.reserve(value.product().outputVertexLineage.size());
    for (const auto &lineage : value.product().outputVertexLineage) {
      if (!lineage.sourceSupport.has_value()) {
        throw std::runtime_error("Missing typed lineage support in aggregation witness.");
      }
      rows.emplace_back(lineage.sourceTopologyRegions,
                        lineage.sourceIsolationSheets,
                        lineage.sourceCharts,
                        lineage.sourceSupport.value());
    }
    std::sort(rows.begin(), rows.end());
    return rows;
  };
  EXPECT_EQ(typedSnapshot(baseline), typedSnapshot(tampered));

  const auto completionHash = [](const directional::pipeline::RemeshResult &value) {
    directional::geometry::PureQuadMesh semanticMesh;
    semanticMesh.vertices.resize(static_cast<std::size_t>(value.product().vertices.rows()));
    std::iota(semanticMesh.vertices.begin(), semanticMesh.vertices.end(), 0);
    semanticMesh.vertexPositions = value.product().vertices;
    semanticMesh.vertexProvenance = value.product().outputVertexProvenance;
    semanticMesh.vertexLineage = value.product().outputVertexLineage;
    semanticMesh.quadLineage = value.product().outputQuadLineage;
    semanticMesh.quads.reserve(static_cast<std::size_t>(value.product().faces.rows()));
    for (int face = 0; face < value.product().faces.rows(); ++face) {
      const Eigen::Index degree = value.product().degrees.size() == value.product().faces.rows()
                             ? value.product().degrees(face)
                             : value.product().faces.cols();
      std::vector<int> polygon;
      polygon.reserve(static_cast<std::size_t>(std::max<Eigen::Index>(0, degree)));
      for (int corner = 0; corner < degree; ++corner) {
        polygon.push_back(value.product().faces(face, corner));
      }
      semanticMesh.quads.push_back(std::move(polygon));
    }
    return directional::pipeline::hash_completion(semanticMesh);
  };
  EXPECT_EQ(completionHash(baseline), completionHash(tampered));

  ASSERT_TRUE(baseline.surfaceCellContext.productSnapshots.hasValidationResult);
  ASSERT_TRUE(tampered.surfaceCellContext.productSnapshots.hasValidationResult);
  const auto &baselineValidation = baseline.surfaceCellContext.productSnapshots.validationResult;
  const auto &tamperedValidation = tampered.surfaceCellContext.productSnapshots.validationResult;
  EXPECT_EQ(baselineValidation.accepted, tamperedValidation.accepted);
  EXPECT_EQ(baselineValidation.sourceAuthoritativeValidationUsed,
            tamperedValidation.sourceAuthoritativeValidationUsed);
  EXPECT_EQ(baselineValidation.provenanceValidationUsed,
            tamperedValidation.provenanceValidationUsed);
  EXPECT_EQ(baselineValidation.localSheetCompatibilityPassed,
            tamperedValidation.localSheetCompatibilityPassed);
  EXPECT_EQ(baselineValidation.connectedComponentMismatchCount,
            tamperedValidation.connectedComponentMismatchCount);
  EXPECT_EQ(baselineValidation.eulerCharacteristicMismatchCount,
            tamperedValidation.eulerCharacteristicMismatchCount);
  EXPECT_EQ(baselineValidation.boundaryCycleMismatchCount,
            tamperedValidation.boundaryCycleMismatchCount);

  std::set<directional::authority::IsolationSheetId> firstComponentSheets;
  std::set<directional::authority::IsolationSheetId> secondComponentSheets;
  for (const auto &lineage : baseline.product().outputVertexLineage) {
    ASSERT_FALSE(lineage.sourceTopologyRegions.empty());
    ASSERT_FALSE(lineage.sourceIsolationSheets.empty());
    ASSERT_FALSE(lineage.sourceCharts.empty());
    ASSERT_TRUE(lineage.sourceSupport.has_value());
    auto &sheets = lineage.sourcePoint.face < 2 ? firstComponentSheets
                                                : secondComponentSheets;
    for (const auto sheet : lineage.sourceIsolationSheets) {
      sheets.insert(sheet);
    }
  }
  ASSERT_FALSE(firstComponentSheets.empty());
  ASSERT_FALSE(secondComponentSheets.empty());
  EXPECT_LT(*firstComponentSheets.rbegin(), *secondComponentSheets.begin());
}

TEST(SurfaceCellAuthorityContractCutover,
     ProductionAggregationRejectsUnownedTypedRemapWithZeroPublication) {
  const directional::TriMesh mesh = make_disconnected_square_pair_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.parallelizeComponents = true;
  options.maxComponentThreads = 2;
  options.lengthRatio = 0.2;

  const auto rejected = directional::pipeline::remesh_pipeline_detail::
      remesh_surface_cell_components_from_cross_field_counterfactual(
          mesh.V, mesh.F, crossField, options,
          [](const std::size_t componentIndex,
             directional::pipeline::RemeshResult &componentResult,
              directional::pipeline::remesh_pipeline_detail::
                  SurfaceCellComponentStageProducts &) {
            if (componentIndex != 0U ||
                componentResult.product().outputVertexLineage.empty()) {
              return;
            }
            const auto unowned =
                directional::authority::TopologyRegionId::from_index(99, 128);
            if (!unowned) return;
            componentResult.product().outputVertexLineage.front().sourceTopologyRegions =
                {unowned.value()};
          });

  EXPECT_FALSE(rejected.is_produced());
  EXPECT_EQ("component-merge-authority",
            rejected.diagnostics.terminalFailureStage);
  EXPECT_EQ("InvalidTypedComponentAuthorityRemap",
            rejected.diagnostics.surfaceCellFirstInvalidProducerReason);
  EXPECT_EQ(nullptr, rejected.produced_product());
  EXPECT_TRUE(rejected.surfaceCellContext.productSnapshots.completedPatches.empty());
}


TEST(M5CP1,
     ComponentAggregationPreservesCanonicalPeriodicRelationIdWithoutOffsetRemap) {
  const directional::TriMesh mesh = make_disconnected_square_pair_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.parallelizeComponents = true;
  options.maxComponentThreads = 2;
  options.lengthRatio = 0.2;

  std::optional<directional::authority::PeriodicRelationId> injectedId;
  const auto result = directional::pipeline::remesh_pipeline_detail::
      remesh_surface_cell_components_from_cross_field_counterfactual(
          mesh.V, mesh.F, crossField, options,
          [&](const std::size_t componentIndex,
              directional::pipeline::RemeshResult &componentResult,
              directional::pipeline::remesh_pipeline_detail::
                  SurfaceCellComponentStageProducts &) {
            if (componentIndex != 0U) return;
            const auto route = test_interior_route({{0, 2, 0}});
            for (auto &lineage : componentResult.product().outputVertexLineage) {
              if (lineage.sourceTopologyRegions.empty()) continue;
              directional::geometry::PureQuadEquivalenceProvenance equivalence;
              equivalence.kind =
                  directional::geometry::PureQuadEquivalenceKind::PeriodicHolonomy;
              equivalence.action = {
                  directional::authority::QuarterTurn{}, {3, 0}};
              equivalence.route = route;
              equivalence.cutRoute = route;
              const auto relationId = directional::authority::periodic_relation_id(
                  lineage.sourceTopologyRegions.front(), equivalence.route,
                  equivalence.cutRoute);
              if (!relationId.has_value()) {
                throw std::runtime_error(
                    "Failed to author aggregation periodic relation identity.");
              }
              if (!injectedId.has_value()) {
                injectedId = relationId.value();
              } else if (injectedId.value() != relationId.value()) {
                throw std::runtime_error(
                    "Aggregation witness changed local relation identity.");
              }
              equivalence.periodicRelation = relationId.value();
              lineage.equivalences.push_back(std::move(equivalence));
            }
          });

  ASSERT_TRUE(result.is_produced())
      << result.diagnostics.terminalFailureCode << ':'
      << result.diagnostics.terminalFailureStage;
  ASSERT_TRUE(injectedId.has_value());
  bool foundPreservedId = false;
  for (const auto &lineage : result.product().outputVertexLineage) {
    for (const auto &equivalence : lineage.equivalences) {
      if (equivalence.kind ==
              directional::geometry::PureQuadEquivalenceKind::PeriodicHolonomy &&
          equivalence.periodicRelation == injectedId) {
        foundPreservedId = true;
      }
    }
  }
  EXPECT_TRUE(foundPreservedId)
      << "component aggregation must not offset/remap canonical relation IDs";
}

TEST(SurfaceCellAuthorityContractCutover,
     PostMoveSingleComponentOptimizerUsesRetainedSourceAuthority) {
  const directional::TriMesh mesh = make_square_mesh();
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.lengthRatio = 0.2;

  const auto result = directional::pipeline::remesh_from_raw_cross_field(
      mesh.V, mesh.F, constant_xy_raw_field(mesh.F.rows()), options);

  ASSERT_TRUE(result.surfaceCellContext.productSnapshots.sourceTopologyRegions.has_value())
      << result.diagnostics.terminalFailureCode << ':'
      << result.diagnostics.terminalFailureStage << ':'
      << result.diagnostics.surfaceCellFirstInvalidProducerReason;
  EXPECT_TRUE(result.surfaceCellContext.productSnapshots.sourceTopologyRegions->matches_source_faces(
      mesh.F, static_cast<std::size_t>(mesh.V.rows())));
  EXPECT_NE("MissingSourceAuthority",
            result.diagnostics.surfaceCellFirstInvalidProducerReason);
}

TEST(SurfaceCellAuthorityContractCutover,
     DisconnectedAggregationPublishesGlobalOwnerAndRebuildsIdentityCaches) {
  const directional::TriMesh mesh = make_disconnected_square_pair_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.parallelizeComponents = true;
  options.maxComponentThreads = 2;
  options.lengthRatio = 0.2;

  const auto result =
      directional::pipeline::remesh_surface_cell_components_from_cross_field(
          mesh.V, mesh.F, crossField, options);
  ASSERT_TRUE(result.is_produced())
      << result.diagnostics.terminalFailureCode << ':'
      << result.diagnostics.terminalFailureStage;
  ASSERT_TRUE(result.surfaceCellContext.productSnapshots.sourceTopologyRegions.has_value());
  const auto &authority =
      result.surfaceCellContext.productSnapshots.sourceTopologyRegions.value();
  EXPECT_TRUE(authority.matches_source_faces(
      mesh.F, static_cast<std::size_t>(mesh.V.rows())));
  EXPECT_EQ(
      result.surfaceCellContext.productSnapshots.completedPatches.size(),
      result.diagnostics.surfaceCellAggregateIdentityBoundaryCacheRebuildCount)
      << "every component-produced completion patch in this fixture enters "
         "aggregation without the final-size boundary identity cache";

  const auto row0 = directional::authority::SourceFaceId::from_index(
      0, authority.face_count());
  const auto row2 = directional::authority::SourceFaceId::from_index(
      2, authority.face_count());
  ASSERT_TRUE(row0);
  ASSERT_TRUE(row2);
  EXPECT_NE(authority.component_for_row(row0.value()),
            authority.component_for_row(row2.value()));
  EXPECT_NE(authority.region_for_row(row0.value()),
            authority.region_for_row(row2.value()));
  EXPECT_NE(authority.sheet_for_row(row0.value()),
            authority.sheet_for_row(row2.value()));

  for (const auto &lineage : result.product().outputVertexLineage) {
    ASSERT_TRUE(lineage.stitchIdentity.valid());
    ASSERT_TRUE(lineage.authoritativeIdentity.valid());
    EXPECT_EQ(
        lineage.authoritativeIdentity,
        directional::geometry::pure_quad_detail::canonical_authoritative_identity(
            lineage, mesh.F, authority, &directional::geometry::empty_hard_feature_edges()));
  }
  for (const auto &lineage : result.product().outputQuadLineage) {
    EXPECT_NE(0U, lineage.canonicalStitchCycleHash);
    EXPECT_NE(0U, lineage.canonicalAuthoritativeCycleHash);
  }
  ASSERT_TRUE(result.surfaceCellContext.productSnapshots.hasValidationResult);
  ASSERT_TRUE(
      result.surfaceCellContext.hasFinalSourceAuthorityValidationResult);
  EXPECT_TRUE(result.surfaceCellContext.componentValidationReportsComplete);
  const auto &finalValidation = result.surfaceCellContext.productSnapshots.validationResult;
  const auto &finalSourceAuthorityValidation =
      result.surfaceCellContext.finalSourceAuthorityValidationResult;
  ASSERT_TRUE(finalSourceAuthorityValidation.accepted);
  EXPECT_EQ(finalSourceAuthorityValidation.strictValidationUsed,
            finalValidation.strictValidationUsed);
  EXPECT_EQ(finalSourceAuthorityValidation.provenanceValidationUsed,
            finalValidation.provenanceValidationUsed);
  EXPECT_EQ(finalSourceAuthorityValidation.sourceAuthorityUsed,
            finalValidation.sourceAuthoritativeValidationUsed);
  EXPECT_EQ(finalSourceAuthorityValidation.boundaryAuthorityUsed,
            finalValidation.authoritativeBoundaryUsed);
  EXPECT_EQ(finalSourceAuthorityValidation.featureRailAuthorityUsed,
            finalValidation.authoritativeFeatureRailsUsed);
  EXPECT_TRUE(finalValidation.sourceAuthoritativeValidationUsed);
  EXPECT_TRUE(finalValidation.authoritativeBoundaryUsed);
  EXPECT_TRUE(finalValidation.authoritativeFeatureRailsPassed);
  EXPECT_TRUE(finalValidation.orderedBoundaryCyclesPassed);
  EXPECT_TRUE(finalValidation.localSheetCompatibilityPassed);
  EXPECT_TRUE(finalValidation.strictValidationIssues.empty());

  bool sawGeneratedInterior = false;
  for (const auto &patch : result.surfaceCellContext.productSnapshots.completedPatches) {
    ASSERT_EQ(patch.boundaryVertices.size(),
              patch.boundaryNodeIdentities.size());
    for (std::size_t row = 0; row < patch.vertexLineage.size(); ++row) {
      const auto &lineage = patch.vertexLineage[row];
      ASSERT_TRUE(lineage.stitchIdentity.valid());
      ASSERT_TRUE(lineage.authoritativeIdentity.valid());
      EXPECT_EQ(
          directional::geometry::pure_quad_detail::canonical_lineage_stitch_identity(
              patch, static_cast<int>(row)),
          lineage.stitchIdentity);
      EXPECT_EQ(
          lineage.authoritativeIdentity,
          directional::geometry::pure_quad_detail::canonical_authoritative_identity(
              lineage, mesh.F, authority, &directional::geometry::empty_hard_feature_edges()));
      sawGeneratedInterior =
          sawGeneratedInterior ||
          lineage.stitchIdentity.kind ==
              directional::geometry::PureQuadStitchIdentityKind::GeneratedPatchInterior;
    }
    for (const auto &lineage : patch.quadLineage) {
      EXPECT_NE(0U, lineage.canonicalStitchCycleHash);
      EXPECT_NE(0U, lineage.canonicalAuthoritativeCycleHash);
    }
  }
  EXPECT_TRUE(sawGeneratedInterior)
      << "fixture must exercise generated-interior canonical identity";
  const auto restitched = directional::geometry::stitch_pure_quad_patches(
      result.surfaceCellContext.productSnapshots.completedPatches, 1.0e-9, &mesh.F, &authority, &directional::geometry::empty_hard_feature_edges());
  EXPECT_TRUE(restitched.success) << restitched.failure;
}

namespace {

// Independent reference for a stored quad cycle hash: the smallest of the
// four forward rotations, then 64-bit FNV steps over each corner's kind and
// canonical hash from the stored offset.
std::uint64_t reference_forward_cycle_hash(
    std::array<directional::geometry::PureQuadStitchIdentity, 4> cycle) {
  auto smallest = cycle;
  for (int shift = 1; shift < 4; ++shift) {
    std::rotate(cycle.begin(), cycle.begin() + 1, cycle.end());
    if (std::lexicographical_compare(cycle.begin(), cycle.end(), smallest.begin(),
                                     smallest.end())) {
      smallest = cycle;
    }
  }
  std::uint64_t seed = 1469598103934665603ULL;
  for (const auto &identity : smallest) {
    seed ^= static_cast<std::uint64_t>(identity.kind);
    seed *= 1099511628211ULL;
    seed ^= identity.canonical.hash();
    seed *= 1099511628211ULL;
  }
  return seed;
}

} // namespace

// Disconnected aggregation rewrites every completed patch's quad cycle
// hashes and every output quad's cycle hashes from the rebuilt identities,
// and restitching the published patches writes them once more. Each stored
// stitch and authoritative cycle hash must equal the independent forward
// reference over the corner identities it was written from. Fails if any of
// these writers stores a different encoding.
TEST(SurfaceCellAuthorityContractCutover,
     DisconnectedAggregationStoresForwardCanonicalCycleHashes) {
  namespace g = directional::geometry;
  const directional::TriMesh mesh = make_disconnected_square_pair_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.parallelizeComponents = true;
  options.maxComponentThreads = 2;
  options.lengthRatio = 0.2;

  const auto result =
      directional::pipeline::remesh_surface_cell_components_from_cross_field(
          mesh.V, mesh.F, crossField, options);
  ASSERT_TRUE(result.is_produced())
      << result.diagnostics.terminalFailureCode << ':'
      << result.diagnostics.terminalFailureStage;
  ASSERT_TRUE(result.surfaceCellContext.productSnapshots.sourceTopologyRegions.has_value());
  const auto &authority =
      result.surfaceCellContext.productSnapshots.sourceTopologyRegions.value();
  const auto &patches = result.surfaceCellContext.productSnapshots.completedPatches;
  ASSERT_FALSE(patches.empty());

  std::size_t patchQuads = 0U;
  for (std::size_t patch = 0; patch < patches.size(); ++patch) {
    std::map<int, std::size_t> rowByLocalVertex;
    for (std::size_t row = 0; row < patches[patch].vertexLineage.size(); ++row) {
      rowByLocalVertex.emplace(patches[patch].vertexLineage[row].localVertex, row);
    }
    ASSERT_EQ(patches[patch].quads.size(), patches[patch].quadLineage.size());
    for (std::size_t quad = 0; quad < patches[patch].quads.size(); ++quad) {
      ASSERT_EQ(4U, patches[patch].quads[quad].size());
      std::array<g::PureQuadStitchIdentity, 4> stitch;
      std::array<g::PureQuadStitchIdentity, 4> authoritative;
      for (std::size_t corner = 0; corner < 4U; ++corner) {
        const auto row = rowByLocalVertex.find(patches[patch].quads[quad][corner]);
        ASSERT_NE(rowByLocalVertex.end(), row);
        stitch[corner] = patches[patch].vertexLineage[row->second].stitchIdentity;
        authoritative[corner] =
            patches[patch].vertexLineage[row->second].authoritativeIdentity;
      }
      EXPECT_EQ(reference_forward_cycle_hash(stitch),
                patches[patch].quadLineage[quad].canonicalStitchCycleHash)
          << "patch " << patch << " quad " << quad;
      EXPECT_EQ(reference_forward_cycle_hash(authoritative),
                patches[patch].quadLineage[quad].canonicalAuthoritativeCycleHash)
          << "patch " << patch << " quad " << quad;
      ++patchQuads;
    }
  }
  EXPECT_GT(patchQuads, 0U);

  const auto &product = result.product();
  std::map<int, std::size_t> lineageByOutputVertex;
  for (std::size_t row = 0; row < product.outputVertexLineage.size(); ++row) {
    lineageByOutputVertex.emplace(product.outputVertexLineage[row].outputVertex, row);
  }
  ASSERT_GT(product.faces.rows(), 0);
  ASSERT_EQ(static_cast<std::size_t>(product.faces.rows()),
            product.outputQuadLineage.size());
  for (const auto &quad : product.outputQuadLineage) {
    ASSERT_GE(quad.outputQuad, 0);
    ASSERT_LT(quad.outputQuad, product.faces.rows());
    std::array<g::PureQuadStitchIdentity, 4> stitch;
    std::array<g::PureQuadStitchIdentity, 4> authoritative;
    for (int corner = 0; corner < 4; ++corner) {
      const auto row = lineageByOutputVertex.find(product.faces(quad.outputQuad, corner));
      ASSERT_NE(lineageByOutputVertex.end(), row);
      stitch[static_cast<std::size_t>(corner)] =
          product.outputVertexLineage[row->second].stitchIdentity;
      authoritative[static_cast<std::size_t>(corner)] =
          product.outputVertexLineage[row->second].authoritativeIdentity;
    }
    EXPECT_EQ(reference_forward_cycle_hash(stitch), quad.canonicalStitchCycleHash)
        << "output quad " << quad.outputQuad;
    EXPECT_EQ(reference_forward_cycle_hash(authoritative),
              quad.canonicalAuthoritativeCycleHash)
        << "output quad " << quad.outputQuad;
  }

  const auto restitched = g::stitch_pure_quad_patches(
      patches, 1.0e-9, &mesh.F, &authority, &g::empty_hard_feature_edges());
  ASSERT_TRUE(restitched.success) << restitched.failure;
  ASSERT_EQ(restitched.mesh.quads.size(), restitched.mesh.quadLineage.size());
  ASSERT_FALSE(restitched.mesh.quads.empty());
  for (std::size_t quad = 0; quad < restitched.mesh.quads.size(); ++quad) {
    ASSERT_EQ(4U, restitched.mesh.quads[quad].size());
    std::array<g::PureQuadStitchIdentity, 4> stitch;
    std::array<g::PureQuadStitchIdentity, 4> authoritative;
    for (std::size_t corner = 0; corner < 4U; ++corner) {
      const int vertex = restitched.mesh.quads[quad][corner];
      ASSERT_GE(vertex, 0);
      ASSERT_LT(static_cast<std::size_t>(vertex), restitched.mesh.vertexLineage.size());
      stitch[corner] =
          restitched.mesh.vertexLineage[static_cast<std::size_t>(vertex)].stitchIdentity;
      authoritative[corner] = restitched.mesh.vertexLineage[static_cast<std::size_t>(vertex)]
                                  .authoritativeIdentity;
    }
    EXPECT_EQ(reference_forward_cycle_hash(stitch),
              restitched.mesh.quadLineage[quad].canonicalStitchCycleHash)
        << "restitched quad " << quad;
    EXPECT_EQ(reference_forward_cycle_hash(authoritative),
              restitched.mesh.quadLineage[quad].canonicalAuthoritativeCycleHash)
        << "restitched quad " << quad;
  }
}

// RA-47.7: compare genuine disconnected component aggregation against
// independent single-component producer runs on the identical source geometry.
// The second component has a nonzero global vertex offset; treating typed
// source-edge keys as local EV rows cannot satisfy this comparison.
TEST(SurfaceCellAuthorityContractCutover,
     DecomposedRailSourceKeysEqualIndependentComponentProducerKeys) {
  const directional::TriMesh mesh = make_disconnected_square_pair_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.parallelizeComponents = true;
  options.maxComponentThreads = 2;
  options.lengthRatio = 0.2;

  const auto aggregated =
      directional::pipeline::remesh_surface_cell_components_from_cross_field(
          mesh.V, mesh.F, crossField, options);
  ASSERT_TRUE(aggregated.is_produced())
      << aggregated.diagnostics.terminalFailureCode << ':'
      << aggregated.diagnostics.terminalFailureStage;
  const auto &aggregatedRails =
      aggregated.surfaceCellContext.productSnapshots.authoritativeRails;
  ASSERT_FALSE(aggregatedRails.empty());
  using Key = directional::authority::SourceEdgeTopologyKey;
  std::array<std::multiset<Key>, 2> published;
  bool sawNonaliasInSecondComponent = false;
  std::vector<Key> lexicalKeys;
  for (int row = 0; row < mesh.EV.rows(); ++row) {
    lexicalKeys.push_back(test_source_edge_topology(
        mesh.EV(row, 0), mesh.EV(row, 1)));
  }
  std::sort(lexicalKeys.begin(), lexicalKeys.end());
  for (const auto &rail : aggregatedRails) {
    ASSERT_FALSE(rail.sourceEdges.empty());
    const std::size_t intervals =
        rail.closed ? rail.sourceVertices.size()
                    : (rail.sourceVertices.empty() ? 0U
                                                   : rail.sourceVertices.size() - 1U);
    ASSERT_EQ(intervals, rail.sourceEdges.size());
    for (std::size_t interval = 0; interval < intervals; ++interval) {
      const Key &key = rail.sourceEdges[interval];
      const std::size_t next = (interval + 1U) % rail.sourceVertices.size();
      const int first = rail.sourceVertices[interval];
      const int second = rail.sourceVertices[next];
      ASSERT_GE(first, 0);
      ASSERT_GE(second, 0);
      ASSERT_LT(first, mesh.V.rows());
      ASSERT_LT(second, mesh.V.rows());
      const int component = first / 4;
      ASSERT_EQ(component, second / 4)
          << "a produced rail cannot cross disconnected source components";
      ASSERT_LT(component, 2);
      EXPECT_EQ(test_source_edge_topology(first, second), key);
      published[static_cast<std::size_t>(component)].insert(key);
      if (component == 1) {
        const auto lexical = std::lower_bound(
            lexicalKeys.begin(), lexicalKeys.end(), key);
        ASSERT_NE(lexicalKeys.end(), lexical);
        ASSERT_EQ(key, *lexical);
        for (int row = 0; row < mesh.EV.rows(); ++row) {
          if (test_source_edge_topology(mesh.EV(row, 0), mesh.EV(row, 1)) == key) {
            sawNonaliasInSecondComponent |=
                std::distance(lexicalKeys.begin(), lexical) != row;
            break;
          }
        }
      }
    }
  }
  EXPECT_TRUE(sawNonaliasInSecondComponent)
      << "the component-remap oracle must exercise a rail with distinct "
         "lexical and DCEL edge ordinals";

  for (int component = 0; component < 2; ++component) {
    const int vertexOffset = component * 4;
    Eigen::MatrixXd localVertices = mesh.V.middleRows(vertexOffset, 4);
    Eigen::MatrixXi localFaces = mesh.F.middleRows(component * 2, 2);
    localFaces.array() -= vertexOffset;
    directional::TriMesh isolated;
    isolated.set_mesh(localVertices, localFaces);
    auto isolatedOptions = options;
    isolatedOptions.parallelizeComponents = false;
    isolatedOptions.maxComponentThreads = 1;
    const auto alone = directional::pipeline::remesh_from_raw_cross_field(
        isolated.V, isolated.F,
        constant_xy_raw_field(isolated.F.rows()), isolatedOptions);
    ASSERT_TRUE(alone.is_produced())
        << "isolated component " << component << " first failed at "
        << alone.diagnostics.terminalFailureStage << ':'
        << alone.diagnostics.terminalFailureCode;
    const auto &localRails =
        alone.surfaceCellContext.productSnapshots.authoritativeRails;
    ASSERT_FALSE(localRails.empty());
    std::multiset<Key> independentlyProduced;
    for (const auto &rail : localRails) {
      for (const Key &key : rail.sourceEdges) {
        independentlyProduced.insert(test_source_edge_topology(
            static_cast<int>(key.first().index()) + vertexOffset,
            static_cast<int>(key.second().index()) + vertexOffset));
      }
    }
    ASSERT_FALSE(published[static_cast<std::size_t>(component)].empty());
    EXPECT_EQ(independentlyProduced,
              published[static_cast<std::size_t>(component)])
        << "aggregation must preserve each independently produced source "
           "edge topology key across local-to-global remapping";
  }
}

TEST(SurfaceCellAuthorityContractCutover,
     DisconnectedAggregationDoesNotPublishStalePreRemapIdentityCaches) {
  const directional::TriMesh mesh = make_disconnected_square_pair_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.parallelizeComponents = true;
  options.maxComponentThreads = 2;
  options.lengthRatio = 0.2;

  constexpr std::int64_t staleToken = 0x5354414c45;
  const auto result = directional::pipeline::remesh_pipeline_detail::
      remesh_surface_cell_components_from_cross_field_counterfactual(
          mesh.V, mesh.F, crossField, options,
          [staleToken](const std::size_t,
             directional::pipeline::RemeshResult &componentResult,
              directional::pipeline::remesh_pipeline_detail::
                  SurfaceCellComponentStageProducts &stageProducts) {
            const auto makeStale = [staleToken](auto &lineage) {
              if (lineage.stitchIdentity.valid()) {
                lineage.stitchIdentity.kind =
                    lineage.stitchIdentity.kind ==
                            directional::geometry::PureQuadStitchIdentityKind::
                                ArrangementBoundaryNode
                        ? directional::geometry::PureQuadStitchIdentityKind::
                              GeneratedPatchInterior
                        : directional::geometry::PureQuadStitchIdentityKind::
                              ArrangementBoundaryNode;
                lineage.stitchIdentity.canonical.valid = true;
                lineage.stitchIdentity.canonical.values = {staleToken};
              }
              if (lineage.authoritativeIdentity.valid()) {
                lineage.authoritativeIdentity.canonical.valid = true;
                lineage.authoritativeIdentity.canonical.values = {staleToken};
              }
            };
            for (auto &lineage : componentResult.product().outputVertexLineage) {
              makeStale(lineage);
            }
            for (auto &patch : stageProducts.completedPatches) {
              for (auto &lineage : patch.vertexLineage) {
                makeStale(lineage);
              }
              patch.boundaryNodeIdentities.assign(
                  patch.boundaryVertices.size(),
                  directional::geometry::SurfaceCellCanonicalIdentity{});
              for (auto &identity : patch.boundaryNodeIdentities) {
                identity.valid = true;
                identity.values = {staleToken};
              }
            }
          });

  ASSERT_TRUE(result.is_produced())
      << result.diagnostics.terminalFailureCode << ':'
      << result.diagnostics.terminalFailureStage;
  ASSERT_TRUE(result.surfaceCellContext.productSnapshots.sourceTopologyRegions.has_value());
  const auto &authority =
      result.surfaceCellContext.productSnapshots.sourceTopologyRegions.value();
  for (const auto &lineage : result.product().outputVertexLineage) {
    EXPECT_TRUE(lineage.stitchIdentity.valid());
    EXPECT_TRUE(lineage.authoritativeIdentity.valid());
    EXPECT_NE((std::vector<std::int64_t>{staleToken}),
              lineage.stitchIdentity.canonical.values);
    EXPECT_EQ(
        lineage.authoritativeIdentity,
        directional::geometry::pure_quad_detail::canonical_authoritative_identity(
            lineage, mesh.F, authority, &directional::geometry::empty_hard_feature_edges()));
  }
  for (const auto &patch : result.surfaceCellContext.productSnapshots.completedPatches) {
    for (std::size_t row = 0; row < patch.vertexLineage.size(); ++row) {
      EXPECT_EQ(
          directional::geometry::pure_quad_detail::canonical_lineage_stitch_identity(
              patch, static_cast<int>(row)),
          patch.vertexLineage[row].stitchIdentity);
    }
    ASSERT_EQ(patch.boundaryVertices.size(),
              patch.boundaryNodeIdentities.size());
    for (std::size_t boundary = 0; boundary < patch.boundaryVertices.size();
         ++boundary) {
      const int localVertex = patch.boundaryVertices[boundary];
      const auto lineage = std::find_if(
          patch.vertexLineage.begin(), patch.vertexLineage.end(),
          [localVertex](const auto &candidate) {
            return candidate.localVertex == localVertex;
          });
      ASSERT_NE(patch.vertexLineage.end(), lineage);
      const auto &identity = patch.boundaryNodeIdentities[boundary];
      ASSERT_TRUE(identity.valid);
      EXPECT_EQ(lineage->stitchIdentity.canonical, identity);
      EXPECT_NE((std::vector<std::int64_t>{staleToken}), identity.values);
    }
  }
  EXPECT_EQ(
      0U,
      result.diagnostics.surfaceCellAggregateIdentityBoundaryCacheRebuildCount)
      << "the stale-token fixture preserves cache cardinality, so canonical "
         "refresh must not be misreported as a cardinality rebuild";
}

TEST(SurfaceCellAuthorityContractCutover,
     AggregateIdentityRebuildReportsInvalidPatchMetadataSubInvariant) {
  const directional::TriMesh mesh = make_disconnected_square_pair_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.parallelizeComponents = true;
  options.maxComponentThreads = 2;
  options.lengthRatio = 0.2;

  bool mutated = false;
  const auto rejected = directional::pipeline::remesh_pipeline_detail::
      remesh_surface_cell_components_from_cross_field_counterfactual(
          mesh.V, mesh.F, crossField, options,
          [&mutated](const std::size_t componentIndex,
                     directional::pipeline::RemeshResult &,
              directional::pipeline::remesh_pipeline_detail::
                  SurfaceCellComponentStageProducts &stageProducts) {
            if (componentIndex != 1U ||
                stageProducts.completedPatches.empty()) {
              return;
            }
            stageProducts.completedPatches.front().sourcePatch = -1;
            mutated = true;
          });

  ASSERT_TRUE(mutated) << "fixture must expose a completed component patch";
  EXPECT_FALSE(rejected.is_produced());
  EXPECT_EQ("component-merge-authority",
            rejected.diagnostics.terminalFailureStage);
  EXPECT_EQ("AggregateIdentityInvalidPatchMetadata",
            rejected.diagnostics.surfaceCellFirstInvalidProducerReason);
  EXPECT_GE(rejected.diagnostics.surfaceCellFirstInvalidProducerCell, 0);
  EXPECT_EQ(nullptr, rejected.produced_product());
  EXPECT_FALSE(rejected.surfaceCellContext.productSnapshots.hasValidationResult);
}

TEST(SurfaceCellAuthorityContractCutover,
     ComponentBoundaryRailTamperRejectsAtAggregationSeam) {
  const directional::TriMesh mesh = make_disconnected_square_pair_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.parallelizeComponents = true;
  options.maxComponentThreads = 2;
  options.lengthRatio = 0.2;

  bool mutated = false;
  const auto rejected = directional::pipeline::remesh_pipeline_detail::
      remesh_surface_cell_components_from_cross_field_counterfactual(
          mesh.V, mesh.F, crossField, options,
          [&mutated](const std::size_t componentIndex,
                     directional::pipeline::RemeshResult &,
              directional::pipeline::remesh_pipeline_detail::
                  SurfaceCellComponentStageProducts &stageProducts) {
            if (componentIndex != 1U) return;
            auto &rails = stageProducts.authoritativeRails;
            const auto boundary = std::find_if(
                rails.begin(), rails.end(), [](const auto &rail) {
                  return rail.kind ==
                         directional::geometry::SurfaceCellRailKind::Boundary;
                });
            if (boundary == rails.end()) return;
            rails.erase(boundary);
            mutated = true;
          });

  ASSERT_TRUE(mutated) << "fixture must expose component boundary authority";
  EXPECT_FALSE(rejected.is_produced());
  EXPECT_EQ("component-merge-authority",
            rejected.diagnostics.terminalFailureStage);
  EXPECT_EQ("ChangedComponentValidationAuthority",
            rejected.diagnostics.surfaceCellFirstInvalidProducerReason);
  EXPECT_EQ(nullptr, rejected.produced_product());
  EXPECT_FALSE(rejected.surfaceCellContext.productSnapshots.hasValidationResult);
}

TEST(SurfaceCellAuthorityContractCutover,
     HardFeatureRegionDeclinedByAllPhaseFrontProducersFailsClosedTyped) {
  const directional::TriMesh mesh = make_square_mesh();
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.surfaceCells.featureMap.userHardEdges.insert({0, 2});
  options.lengthRatio = 0.2;

  const auto rejected = directional::pipeline::remesh_from_raw_cross_field(
      mesh.V, mesh.F, constant_xy_raw_field(mesh.F.rows()), options);

  EXPECT_FALSE(rejected.is_produced());
  EXPECT_EQ("Rejected",
            rejected.diagnostics.surfaceCellAuthoritativeProducerDisposition);
  EXPECT_EQ("tracing", rejected.diagnostics.terminalFailureStage);
  EXPECT_EQ("tracing/phase-front",
            rejected.diagnostics.surfaceCellFirstInvalidProducerStage);
  EXPECT_EQ("UnsupportedSourceSheetTopology",
            rejected.diagnostics.surfaceCellFirstInvalidProducerReason);
  EXPECT_TRUE(rejected.diagnostics.surfaceCellUniformPhaseFrontProducerDeclined);
  EXPECT_TRUE(rejected.diagnostics.surfaceCellPeriodicPhaseFrontProducerDeclined);
  EXPECT_TRUE(rejected.diagnostics.surfaceCellBoundedDiskPhaseFrontProducerDeclined);
  EXPECT_EQ(nullptr, rejected.produced_product());
  EXPECT_FALSE(rejected.surfaceCellContext.productSnapshots.hasValidationResult);
}

struct RectangularHardRailPhaseFrontFixture {
  directional::TriMesh mesh;
  directional::geometry::SurfaceCellNetwork network;
  std::set<directional::authority::SourceEdgeTopologyKey> hardFeatureEdges;
  std::size_t railCount = 0U;
  directional::fields::CrossFieldResult crossField;
  std::optional<directional::geometry::SourceTopologyRegions> sourceAuthority;
  std::optional<directional::authority::FieldTransportAtlas> atlas;
  std::optional<directional::geometry::FieldAlignedCurveNetwork> fieldNetwork;
  std::optional<directional::geometry::GlobalTopologyPlan> topologyPlan;
  std::optional<directional::geometry::GlobalConformityBaselinePlan>
      conformityBaseline;
  std::vector<directional::geometry::SurfaceCellRail> rails;
  Eigen::VectorXd targetSize;
  std::vector<directional::geometry::AdaptiveFeatureCurve> featureCurves;
};

directional::TriMesh make_reversed_rectangular_feature_pair_mesh() {
  const directional::TriMesh source =
      make_disconnected_rectangular_feature_pair_mesh();
  const Eigen::MatrixXd vertices = source.V;
  const Eigen::MatrixXi reversedFaces = source.F.colwise().reverse().eval();
  directional::TriMesh permuted;
  permuted.set_mesh(vertices, reversedFaces);
  return permuted;
}

RectangularHardRailPhaseFrontFixture build_rectangular_hard_rail_phase_front(
    const bool reverseFaceRows = false, const bool withHardRail = true) {
  RectangularHardRailPhaseFrontFixture fixture;
  fixture.mesh = reverseFaceRows
                     ? make_reversed_rectangular_feature_pair_mesh()
                     : make_disconnected_rectangular_feature_pair_mesh();

  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.surfaceCells.retainIntermediateGeometry = true;
  options.lengthRatio = 0.2;
  for (const int component : {0, 1}) {
    if (!withHardRail) break;
    const int offset = component * 9;
    options.surfaceCells.featureMap.userHardEdges.insert(
        {offset + 1, offset + 4});
    options.surfaceCells.featureMap.userHardEdges.insert(
        {offset + 4, offset + 7});
    fixture.hardFeatureEdges.insert(
        test_source_edge_topology(offset + 1, offset + 4));
    fixture.hardFeatureEdges.insert(
        test_source_edge_topology(offset + 4, offset + 7));
  }

  const auto result = directional::pipeline::remesh_from_raw_cross_field(
      fixture.mesh.V, fixture.mesh.F,
      constant_xy_raw_field(fixture.mesh.F.rows()), options);
  fixture.network = result.surfaceCellContext.productSnapshots.traceNetwork;
  fixture.railCount =
      result.surfaceCellContext.productSnapshots.authoritativeRails.size();
  fixture.crossField = result.surfaceCellContext.productSnapshots.crossField;
  fixture.sourceAuthority =
      result.surfaceCellContext.productSnapshots.sourceTopologyRegions;
  fixture.atlas = result.surfaceCellContext.productSnapshots.fieldTransportAtlas;
  fixture.fieldNetwork =
      result.surfaceCellContext.productSnapshots.fieldAlignedCurveNetwork;
  fixture.topologyPlan =
      result.surfaceCellContext.productSnapshots.globalTopologyPlan;
  fixture.conformityBaseline =
      result.surfaceCellContext.productSnapshots.globalConformityBaseline;
  fixture.rails =
      result.surfaceCellContext.productSnapshots.authoritativeRails;
  fixture.targetSize = result.surfaceCellContext.metricField.targetSize;
  fixture.featureCurves = result.surfaceCellContext.featureMap.curves;
  return fixture;
}

// "2:3,1:1": each A3 span as support pieces : count, sorted.
std::string a3_span_count_shape(
    const directional::geometry::GlobalConformityBaselinePlan &baseline) {
  std::vector<std::string> spans;
  for (const auto &entry : baseline.schedule()) {
    spans.push_back(std::to_string(entry.supportPieces.size()) + ':' +
                    entry.count.to_string());
  }
  std::sort(spans.begin(), spans.end());
  std::string out;
  for (const auto &span : spans) out += (out.empty() ? "" : ",") + span;
  return out;
}

// Report the source-attested A4 first-rejected predicate only after a
// producer failure. This changes test logs, never route acceptance or fixtures.
std::string hard_rail_first_failure_detail(
    const directional::geometry::SurfaceCellNetwork &network) {
  const auto *failure = network.phaseFront.rejection();
  if (failure == nullptr || failure->hardRailRouteDiagnostic.empty()) return {};
  return " firstPredicate=" + failure->hardRailRouteDiagnostic;
}

std::vector<std::pair<int, int>> hard_rail_phase_front_pairs(
    const directional::geometry::SurfacePhaseFrontProduct &product) {
  std::vector<std::pair<int, int>> pairs;
  for (int edgeIndex = 0; edgeIndex < static_cast<int>(product.edges().size());
       ++edgeIndex) {
    const auto &edge = product.edges()[static_cast<std::size_t>(edgeIndex)];
    if (edge.boundaryKind !=
            directional::geometry::SurfaceFrontBoundaryKind::HardRail ||
        edge.oppositeEdge <= edgeIndex ||
        edge.oppositeEdge >= static_cast<int>(product.edges().size())) {
      continue;
    }
    pairs.emplace_back(edgeIndex, edge.oppositeEdge);
  }
  return pairs;
}

Eigen::MatrixXi pure_quad_mesh_quads_matrix(
    const directional::geometry::PureQuadMesh &mesh) {
  Eigen::MatrixXi quads(static_cast<int>(mesh.quads.size()), 4);
  for (int face = 0; face < static_cast<int>(mesh.quads.size()); ++face) {
    const auto &quad = mesh.quads[static_cast<std::size_t>(face)];
    if (quad.size() != 4U) {
      throw std::runtime_error(
          "Authoritative phase-front materializer emitted non-quad face.");
    }
    for (int corner = 0; corner < 4; ++corner) {
      quads(face, corner) = quad[static_cast<std::size_t>(corner)];
    }
  }
  return quads;
}

directional::geometry::SurfacePhaseFrontProduct
rebuild_phase_front_with_edges(
    const directional::geometry::SurfacePhaseFrontProduct &product,
    std::vector<directional::geometry::SurfaceFrontEdge> edges,
    const RectangularHardRailPhaseFrontFixture &fixture) {
  auto rebuilt = directional::geometry::SurfacePhaseFrontProduct::make(
      product.gridU(), product.gridV(), product.sourceTopologyRegions(),
      fixture.mesh.F, static_cast<std::size_t>(fixture.mesh.V.rows()),
      fixture.atlas ? &*fixture.atlas : nullptr,
      product.isolationSeamTransportCertificates(), product.periodicHolonomies(),
      product.boundedDiskBoundaryPhases(), std::move(edges), product.events(),
      product.cells(), product.conformityPlanReceipt(),
      product.hardFeatureEdges(), product.sourceFaceBranchRotations(),
      product.hardRailFieldTransitions(), product.hardRailRouteCertificates(),
      product.hardRailTerminalContacts(), product.hardRailClosedChains(), product.hardRailOpenChains());
  auto *value =
      std::get_if<directional::geometry::SurfacePhaseFrontProduct>(&rebuilt);
  if (value == nullptr) {
    throw std::runtime_error(
        "Failed to rebuild structurally valid phase-front product;" +
        describe_phase_front_product_error(
            std::get<directional::geometry::SurfacePhaseFrontProductError>(rebuilt)));
  }
  return std::move(*value);
}

directional::geometry::SurfaceCellNetwork
build_fixed_plan_rectangular_hard_rail_network(
    const RectangularHardRailPhaseFrontFixture &fixture,
    const double targetScale,
    const directional::geometry::SurfaceHardRailTerminalContacts *contacts = nullptr,
    const std::set<directional::authority::SourceEdgeTopologyKey> *hardEdges = nullptr,
    const directional::geometry::SurfaceHardRailClosedChains *closedChains = nullptr,
    const std::vector<directional::geometry::SurfaceCellRail> *rails = nullptr) {
  if (!fixture.sourceAuthority.has_value() || !fixture.atlas.has_value() ||
      !fixture.fieldNetwork.has_value() || !fixture.topologyPlan.has_value() ||
      !fixture.conformityBaseline.has_value()) {
    throw std::runtime_error(
        "Rectangular hard-rail fixture is missing accepted A2b/A3 authority.");
  }
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceAuthority = &*fixture.sourceAuthority;
  options.fieldTransportAtlas = &*fixture.atlas;
  options.fieldAlignedNetwork = &*fixture.fieldNetwork;
  options.globalTopologyPlan = &*fixture.topologyPlan;
  options.globalConformityBaselinePlan = &*fixture.conformityBaseline;
  options.hardFeatureEdges = hardEdges ? *hardEdges : fixture.hardFeatureEdges;
  options.authoritativeRails = rails != nullptr ? *rails : fixture.rails;
  if (contacts != nullptr) {
    options.hardRailTerminalContacts = *contacts;
    const auto provenance = directional::pipeline::hard_rail_source_provenance_from_rails(
        options.authoritativeRails, static_cast<std::size_t>(fixture.mesh.V.rows()));
    if (!provenance) throw std::runtime_error("Missing source rail chain provenance");
    options.hardRailOpenChains = provenance->openChains;
  }
  if (closedChains != nullptr) options.hardRailClosedChains = *closedChains;
  const Eigen::VectorXd target = fixture.targetSize * targetScale;
  if (target.size() > 0) options.defaultTargetSize = target.mean();
  return directional::geometry::build_surface_cell_network(
      fixture.mesh.V, fixture.mesh.F, fixture.crossField, target, options);
}

std::vector<directional::geometry::SurfaceSharedBoundaryInterval>
shared_boundary_intervals(
    const directional::geometry::SurfacePhaseFrontProduct &product) {
  std::vector<directional::geometry::SurfaceSharedBoundaryInterval> intervals;
  for (const auto &edge : product.edges()) {
    if (edge.boundaryKind !=
            directional::geometry::SurfaceFrontBoundaryKind::HardRail ||
        !edge.sharedBoundaryInterval.has_value()) {
      continue;
    }
    intervals.push_back(*edge.sharedBoundaryInterval);
  }
  std::sort(intervals.begin(), intervals.end());
  return intervals;
}

std::vector<std::vector<directional::authority::TransitionStep>>
hard_rail_route_content_signatures(
    const directional::geometry::SurfacePhaseFrontProduct &product) {
  std::vector<std::vector<directional::authority::TransitionStep>> signatures;
  for (const auto &[firstIndex, secondIndex] :
       hard_rail_phase_front_pairs(product)) {
    (void)secondIndex;
    signatures.push_back(
        product.edges()[static_cast<std::size_t>(firstIndex)].route.steps());
  }
  std::sort(signatures.begin(), signatures.end());
  return signatures;
}

TEST(SurfaceCellAuthorityContractCutover,
     ProductionA4PublishesAcceptedA2bA3ConformityReceipt) {
  const auto fixture = build_rectangular_hard_rail_phase_front();
  ASSERT_TRUE(fixture.topologyPlan.has_value());
  ASSERT_TRUE(fixture.conformityBaseline.has_value());
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             fixture.network.phaseFront.rejection_reason())
      << hard_rail_first_failure_detail(fixture.network);
  const auto &product = fixture.network.phaseFront.product();
  ASSERT_TRUE(product.conformityPlanReceipt().has_value());
  const auto &receipt = *product.conformityPlanReceipt();
  EXPECT_EQ(fixture.topologyPlan->semantic_digest(), receipt.topologyPlanDigest);
  EXPECT_EQ(fixture.conformityBaseline->semantic_digest(),
            receipt.baselinePlanDigest);
  EXPECT_EQ(fixture.conformityBaseline->schedule().size(),
            receipt.scheduleEntryCount);
  ASSERT_FALSE(hard_rail_phase_front_pairs(product).empty());
  for (const auto &[firstIndex, secondIndex] :
       hard_rail_phase_front_pairs(product)) {
    EXPECT_TRUE(product.edges()[static_cast<std::size_t>(firstIndex)]
                    .sharedBoundaryInterval.has_value());
    EXPECT_TRUE(product.edges()[static_cast<std::size_t>(secondIndex)]
                    .sharedBoundaryInterval.has_value());
  }
}

// RA-214 D4: the receipt binds plan digests only. The coverage summary
// observes which A3 spans the product records as consumed, and must notice a
// dropped or stretched interval on an otherwise covered hard-rail span.
TEST(SurfaceCellAuthorityContractCutover,
     A3SpanCoverageObservesRecordedHardRailIntervalsAndTheirLoss) {
  const auto fixture = build_rectangular_hard_rail_phase_front();
  ASSERT_TRUE(fixture.conformityBaseline.has_value());
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             fixture.network.phaseFront.rejection_reason())
      << hard_rail_first_failure_detail(fixture.network);
  const auto &product = fixture.network.phaseFront.product();
  const auto &baseline = *fixture.conformityBaseline;
  const auto summary =
      directional::geometry::summarize_a3_span_coverage(product.edges(), baseline);
  ASSERT_EQ(baseline.schedule().size(), summary.scheduledSpans);
  ASSERT_EQ(summary.scheduledSpans, summary.spans.size());
  EXPECT_EQ(summary.scheduledSpans, summary.coveredSpans + summary.partialSpans +
                                        summary.unrecordedSpans);
  EXPECT_EQ(0U, summary.partialSpans);
  EXPECT_EQ(0U, summary.foreignIntervalEdges);
  std::set<directional::authority::NetworkArcId> railSpans;
  for (const auto &interval : shared_boundary_intervals(product)) {
    railSpans.insert(interval.span);
  }
  ASSERT_FALSE(railSpans.empty());
  for (const auto &coverage : summary.spans) {
    if (railSpans.count(coverage.span) != 0U) {
      EXPECT_TRUE(coverage.covered) << coverage.span.index();
    }
  }
  EXPECT_GE(summary.coveredSpans, railSpans.size());
  RecordProperty("a3CoverageScheduled", std::to_string(summary.scheduledSpans));
  RecordProperty("a3CoverageCovered", std::to_string(summary.coveredSpans));
  RecordProperty("a3CoverageUnrecorded", std::to_string(summary.unrecordedSpans));

  const auto pairs = hard_rail_phase_front_pairs(product);
  ASSERT_FALSE(pairs.empty());
  const auto railEdge = static_cast<std::size_t>(pairs.front().first);
  ASSERT_TRUE(product.edges()[railEdge].sharedBoundaryInterval.has_value());

  auto droppedEdges = product.edges();
  droppedEdges[railEdge].sharedBoundaryInterval.reset();
  const auto dropped =
      directional::geometry::summarize_a3_span_coverage(droppedEdges, baseline);
  EXPECT_EQ(summary.coveredSpans - 1U, dropped.coveredSpans);
  EXPECT_EQ(1U, dropped.partialSpans);

  auto stretchedEdges = product.edges();
  auto &stretched = *stretchedEdges[railEdge].sharedBoundaryInterval;
  const auto two = directional::authority::FieldExactRational::from_integer(2);
  if (stretched.firstOrdinal < stretched.secondOrdinal) {
    stretched.secondOrdinal = stretched.firstOrdinal + two;
  } else {
    stretched.firstOrdinal = stretched.secondOrdinal + two;
  }
  const auto stretchedSummary =
      directional::geometry::summarize_a3_span_coverage(stretchedEdges, baseline);
  EXPECT_EQ(summary.coveredSpans - 1U, stretchedSummary.coveredSpans);
  EXPECT_EQ(1U, stretchedSummary.partialSpans);
}

// RA-215 (D9): every region of this fixture touches a rail, so curved-disk
// produces all of them and subdivides each physical rim edge by A3. It must
// record that single-sided interval: on the span that owns the edge, with the
// route's orientation, tiling every physical-boundary span. The factory checks
// a present rim interval only; an absent one stays legal (coverage sees it).
TEST(SurfaceCellAuthorityContractCutover,
     A3SourceRimIntervalsAreRecordedSingleSidedAndValidated) {
  using directional::geometry::SurfaceFrontBoundaryKind;
  using directional::geometry::SurfacePhaseFrontProductErrorCode;
  for (const bool reverseFaceRows : {false, true}) {
    SCOPED_TRACE(reverseFaceRows ? "reversed face rows" : "forward face rows");
    const auto fixture = build_rectangular_hard_rail_phase_front(reverseFaceRows);
    ASSERT_TRUE(fixture.conformityBaseline.has_value());
    ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
              fixture.network.phaseFront.disposition())
        << directional::geometry::surface_phase_front_failure_reason_name(
               fixture.network.phaseFront.rejection_reason())
        << hard_rail_first_failure_detail(fixture.network);
    const auto &product = fixture.network.phaseFront.product();
    const auto &baseline = *fixture.conformityBaseline;

    std::map<directional::authority::SourceEdgeTopologyKey, int> faceCount;
    for (int face = 0; face < fixture.mesh.F.rows(); ++face) {
      for (int corner = 0; corner < 3; ++corner) {
        ++faceCount[test_source_edge_topology(
            fixture.mesh.F(face, corner), fixture.mesh.F(face, (corner + 1) % 3))];
      }
    }
    const auto physical_carrier = [&](const auto &schedule)
        -> const directional::authority::SourceEdgeSupport * {
      if (schedule.supportPieces.size() != 1U) return nullptr;
      const auto *carrier = std::get_if<directional::authority::SourceEdgeSupport>(
          &schedule.supportPieces.front().carrier);
      if (carrier == nullptr || faceCount[carrier->edge] != 1) return nullptr;
      return carrier;
    };

    std::set<directional::authority::NetworkArcId> rimSpans;
    std::size_t rimEdge = product.edges().size();
    for (std::size_t index = 0; index < product.edges().size(); ++index) {
      const auto &edge = product.edges()[index];
      if (edge.boundaryKind != SurfaceFrontBoundaryKind::GenuineSourceBoundary) {
        continue;
      }
      if (rimEdge == product.edges().size()) rimEdge = index;
      EXPECT_TRUE(edge.exterior) << index;
      EXPECT_LT(edge.oppositeEdge, 0) << index;
      ASSERT_TRUE(edge.sharedBoundaryInterval.has_value()) << index;
      const auto &interval = *edge.sharedBoundaryInterval;
      const auto *schedule = baseline.find_schedule(
          directional::geometry::ConformitySpanId::from_network_arc(interval.span));
      ASSERT_NE(nullptr, schedule) << index;
      const auto *carrier = physical_carrier(*schedule);
      ASSERT_NE(nullptr, carrier) << "rim interval on a non-physical span " << index;
      ASSERT_EQ(1U, edge.route.steps().size()) << index;
      const auto observedSteps = edge.route.oriented_steps();
      ASSERT_EQ(1U, observedSteps.size()) << index;
      const auto &step = observedSteps.front();
      EXPECT_EQ(directional::authority::TransitionStepKind::Boundary, step.kind());
      EXPECT_EQ(carrier->edge, step.topology()) << index;
      EXPECT_EQ(step.orientation(), interval.orientation) << index;
      rimSpans.insert(interval.span);
    }
    ASSERT_LT(rimEdge, product.edges().size());

    // Independently of the product, every A3 span on a physical source edge
    // must be recorded and tile [0, count] once.
    const auto summary =
        directional::geometry::summarize_a3_span_coverage(product.edges(), baseline);
    EXPECT_EQ(0U, summary.partialSpans);
    EXPECT_EQ(0U, summary.foreignIntervalEdges);
    std::size_t physicalSpans = 0U;
    for (const auto &entry : baseline.schedule()) {
      if (physical_carrier(entry) == nullptr) continue;
      ++physicalSpans;
      EXPECT_EQ(1U, rimSpans.count(entry.span.network_arc()))
          << entry.span.network_arc().index();
    }
    EXPECT_EQ(physicalSpans, rimSpans.size());
    for (const auto &coverage : summary.spans) {
      if (rimSpans.count(coverage.span) != 0U) {
        EXPECT_TRUE(coverage.covered) << coverage.span.index();
      }
    }
    if (reverseFaceRows) continue;
    RecordProperty("a3RimSpans", std::to_string(rimSpans.size()));
    RecordProperty("a3CoverageCovered", std::to_string(summary.coveredSpans));
    RecordProperty("a3CoverageUnrecorded", std::to_string(summary.unrecordedSpans));

    const auto remake_error =
        [&](std::vector<directional::geometry::SurfaceFrontEdge> edges)
        -> std::optional<directional::geometry::SurfacePhaseFrontProductError> {
      auto remade = directional::geometry::SurfacePhaseFrontProduct::make(
          product.gridU(), product.gridV(), product.sourceTopologyRegions(),
          fixture.mesh.F, static_cast<std::size_t>(fixture.mesh.V.rows()),
          fixture.atlas ? &*fixture.atlas : nullptr,
          product.isolationSeamTransportCertificates(), product.periodicHolonomies(),
          product.boundedDiskBoundaryPhases(), std::move(edges), product.events(),
          product.cells(), product.conformityPlanReceipt(),
          product.hardFeatureEdges(), product.sourceFaceBranchRotations(),
          product.hardRailFieldTransitions(), product.hardRailRouteCertificates(),
          product.hardRailTerminalContacts(), product.hardRailClosedChains(),
          product.hardRailOpenChains());
      const auto *error =
          std::get_if<directional::geometry::SurfacePhaseFrontProductError>(&remade);
      if (error == nullptr) return std::nullopt;
      return *error;
    };
    EXPECT_FALSE(remake_error(product.edges()).has_value());

    auto droppedEdges = product.edges();
    droppedEdges[rimEdge].sharedBoundaryInterval.reset();
    const auto dropped =
        directional::geometry::summarize_a3_span_coverage(droppedEdges, baseline);
    EXPECT_FALSE(remake_error(std::move(droppedEdges)).has_value())
        << "an absent rim interval is the producer's to refuse";
    EXPECT_EQ(summary.coveredSpans - 1U, dropped.coveredSpans);
    EXPECT_EQ(summary.partialSpans + summary.unrecordedSpans + 1U,
              dropped.partialSpans + dropped.unrecordedSpans);

    const auto expect_rejected = [&](auto mutate, const char *what) {
      auto edges = product.edges();
      mutate(edges[rimEdge]);
      const auto error = remake_error(std::move(edges));
      ASSERT_TRUE(error.has_value()) << what;
      EXPECT_EQ(SurfacePhaseFrontProductErrorCode::InvalidSharedBoundaryInterval,
                error->code) << what;
      EXPECT_EQ(static_cast<int>(rimEdge), error->edge) << what;
    };
    const auto two = directional::authority::FieldExactRational::from_integer(2);
    expect_rejected([&](directional::geometry::SurfaceFrontEdge &edge) {
      auto &interval = *edge.sharedBoundaryInterval;
      if (interval.firstOrdinal < interval.secondOrdinal) {
        interval.secondOrdinal = interval.firstOrdinal + two;
      } else {
        interval.firstOrdinal = interval.secondOrdinal + two;
      }
    }, "stretched");
    expect_rejected([](directional::geometry::SurfaceFrontEdge &edge) {
      edge.sharedBoundaryInterval->orientation =
          directional::authority::reverse_orientation(
              edge.sharedBoundaryInterval->orientation);
    }, "orientation against ordinal sign");
    expect_rejected([](directional::geometry::SurfaceFrontEdge &edge) {
      edge.exterior = false;
    }, "interior rim");
  }
}

// RA-43.4: an explicitly named standalone geometry diagnostic may not
// bypass typed source ownership once the real A2a network is supplied.
// Exercise the same genuinely produced rail in both modes. Runtime is deferred.
TEST(SurfaceCellAuthorityContractCutover,
     StandaloneRailDiagnosticModeCannotBypassProducedNetworkTypedIngress) {
  const auto fixture = build_rectangular_hard_rail_phase_front();
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition())
      << hard_rail_first_failure_detail(fixture.network);
  ASSERT_TRUE(fixture.fieldNetwork.has_value());
  ASSERT_FALSE(fixture.rails.empty());
  auto untypedRail = fixture.rails.front();
  ASSERT_FALSE(untypedRail.closed);
  ASSERT_FALSE(untypedRail.sourceVertices.empty());
  ASSERT_FALSE(untypedRail.sourceEdges.empty());
  untypedRail.sourceVertices.clear();
  untypedRail.sourceEdges.clear();

  using directional::geometry::surface_cell_tracing_detail::RailBuildStatus;
  using directional::geometry::surface_cell_tracing_detail::RailIntervalAuthorityMode;
  using directional::geometry::surface_cell_tracing_detail::rail_interval_refs;
  const auto edgeFaces =
      directional::geometry::surface_cell_tracing_detail::edge_faces(
          fixture.mesh.F);
  const auto diagnostic = rail_interval_refs(
      {untypedRail}, fixture.mesh.V, fixture.mesh.F, edgeFaces, nullptr,
      RailIntervalAuthorityMode::LegacyStandaloneDiagnostic);
  ASSERT_EQ(RailBuildStatus::Valid, diagnostic.status)
      << "historical untyped rail geometry is available only as a standalone diagnostic";
  const auto strict = rail_interval_refs(
      {untypedRail}, fixture.mesh.V, fixture.mesh.F, edgeFaces);
  EXPECT_EQ(RailBuildStatus::TypedAuthorityMismatch, strict.status);
  const auto forbiddenNetworkOptout = rail_interval_refs(
      {untypedRail}, fixture.mesh.V, fixture.mesh.F, edgeFaces,
      &*fixture.fieldNetwork,
      RailIntervalAuthorityMode::LegacyStandaloneDiagnostic);
  EXPECT_EQ(RailBuildStatus::TypedAuthorityMismatch,
            forbiddenNetworkOptout.status)
      << "a real field-aligned network must override any diagnostic-only mode";

  // With the complete producer rails, this same network must accept all
  // published source edges. Remove only the typed edge-key receipt for one
  // rail while preserving its typed vertices and geometric sample sequence.
  const auto allOwned = rail_interval_refs(
      fixture.rails, fixture.mesh.V, fixture.mesh.F, edgeFaces,
      &*fixture.fieldNetwork);
  ASSERT_EQ(RailBuildStatus::Valid, allOwned.status);
  // Correct edge, rail and kind cannot override the producer's component.
  ASSERT_TRUE(fixture.sourceAuthority.has_value());
  auto foreignComponentRails = fixture.rails;
  const int originalComponent = foreignComponentRails.front().component;
  const int foreignComponent = originalComponent == 0 ? 1 : 0;
  ASSERT_TRUE(std::any_of(
      fixture.sourceAuthority->regions().begin(),
      fixture.sourceAuthority->regions().end(), [&](const auto &region) {
        return static_cast<int>(region.component().index()) == foreignComponent;
      }));
  foreignComponentRails.front().component = foreignComponent;
  const auto foreignComponentRefs = rail_interval_refs(
      foreignComponentRails, fixture.mesh.V, fixture.mesh.F, edgeFaces,
      &*fixture.fieldNetwork,
      RailIntervalAuthorityMode::LegacyStandaloneDiagnostic);
  EXPECT_EQ(RailBuildStatus::TypedAuthorityMismatch,
            foreignComponentRefs.status);
  ASSERT_TRUE(foreignComponentRefs.railId.has_value());
  EXPECT_EQ(foreignComponentRails.front().id, *foreignComponentRefs.railId);
  EXPECT_EQ(0, foreignComponentRefs.intervalIndex);
  auto missingKeys = fixture.rails;
  ASSERT_FALSE(missingKeys.front().sourceEdges.empty());
  ASSERT_FALSE(missingKeys.front().sourceVertices.empty());
  const auto damagedRail = missingKeys.front().id;
  missingKeys.front().sourceEdges.clear();
  const auto missingPublishedKeys = rail_interval_refs(
      missingKeys, fixture.mesh.V, fixture.mesh.F, edgeFaces,
      &*fixture.fieldNetwork,
      RailIntervalAuthorityMode::LegacyStandaloneDiagnostic);
  EXPECT_EQ(RailBuildStatus::TypedAuthorityMismatch,
            missingPublishedKeys.status);
  ASSERT_TRUE(missingPublishedKeys.railId.has_value());
  EXPECT_EQ(damagedRail, *missingPublishedKeys.railId)
      << "network-bound validation must not infer missing published keys";

  // Distinct consumer-first protection: a present but wrong producer edge
  // key must also reject before a geometrically valid interval is accepted.
  // The separate FieldAlignedCurveNetwork::make oracle below checks factory
  // ingress; it does not establish this rail_interval_refs consumer boundary.
  auto substitutedKeys = fixture.rails;
  const auto originalKey = substitutedKeys.front().sourceEdges.front();
  const auto foreignKey = std::find_if(
      fixture.hardFeatureEdges.begin(), fixture.hardFeatureEdges.end(),
      [&](const auto &key) { return key != originalKey; });
  ASSERT_NE(foreignKey, fixture.hardFeatureEdges.end());
  substitutedKeys.front().sourceEdges.front() = *foreignKey;
  const auto substitutedPublishedKey = rail_interval_refs(
      substitutedKeys, fixture.mesh.V, fixture.mesh.F, edgeFaces,
      &*fixture.fieldNetwork,
      RailIntervalAuthorityMode::LegacyStandaloneDiagnostic);
  EXPECT_EQ(RailBuildStatus::TypedAuthorityMismatch,
            substitutedPublishedKey.status);
  ASSERT_TRUE(substitutedPublishedKey.railId.has_value());
  EXPECT_EQ(damagedRail, *substitutedPublishedKey.railId)
      << "network-bound ingress must reject a different published edge key";
}

// RA-47.12: production-path reachability must not be inferred from a
// hand-authored network fixture. This exact pipeline fixture publishes both
// the rails and the network; a typed mutation must fail in the same consumer.
// Source-only Code+Build oracle; execution evidence belongs to TB/Review.
TEST(SurfaceCellAuthorityContractCutover,
     ProducedRailsReachTypedFieldAlignedConsumerOnDefaultPipelinePath) {
  const auto fixture = build_rectangular_hard_rail_phase_front();
  ASSERT_TRUE(fixture.sourceAuthority.has_value());
  ASSERT_TRUE(fixture.atlas.has_value());
  ASSERT_TRUE(fixture.fieldNetwork.has_value())
      << "default producer did not reach field-aligned network publication";
  ASSERT_FALSE(fixture.rails.empty());
  ASSERT_FALSE(fixture.hardFeatureEdges.empty());
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition())
      << hard_rail_first_failure_detail(fixture.network);

  std::size_t ownedIntervals = 0U;
  for (const auto &rail : fixture.rails) {
    ASSERT_FALSE(rail.sourceEdges.empty());
    for (const auto &edge : rail.sourceEdges) {
      const auto *mandatory = fixture.fieldNetwork->find_mandatory_edge(edge);
      ASSERT_NE(mandatory, nullptr)
          << "producer-published typed rail key did not reach A2a";
      EXPECT_EQ(rail.id, mandatory->rail);
      EXPECT_EQ(rail.kind, mandatory->kind);
      ++ownedIntervals;
    }
  }
  EXPECT_GT(ownedIntervals, 0U);

  auto forgedRails = fixture.rails;
  const auto original = forgedRails.front().sourceEdges.front();
  const auto foreign = std::find_if(
      fixture.hardFeatureEdges.begin(), fixture.hardFeatureEdges.end(),
      [&](const auto &key) { return key != original; });
  ASSERT_NE(foreign, fixture.hardFeatureEdges.end());
  forgedRails.front().sourceEdges.front() = *foreign;
  const auto rejected = directional::geometry::FieldAlignedCurveNetwork::make(
      fixture.mesh, *fixture.sourceAuthority, *fixture.atlas, forgedRails);
  ASSERT_FALSE(rejected);
  EXPECT_EQ(directional::geometry::FieldAlignedCurveNetworkErrorCode::
                InvalidRailGeometry,
            rejected.error().code);
}

// RP-02: the produced A2a network must actually reach the open-front
// boundary consumer. A2a publication and a direct rail_interval_refs call do
// not prove the conditional consumer ran. The HardRail owner on a published
// open-front side is assigned by assign_open_front_boundary_authority, after its
// network-bound rail_interval_refs check; skipping that consumer leaves no
// such owner/route. Runtime evidence is reserved for the separate TB turn.
TEST(SurfaceCellAuthorityContractCutover,
     ProducedRailIntervalReachesNetworkBoundOpenFrontConsumer) {
  using directional::geometry::SurfaceCellProducerDisposition;
  using directional::geometry::SurfaceFrontBoundaryKind;
  using directional::geometry::SurfacePhaseFrontFailureReason;

  const auto fixture = build_rectangular_hard_rail_phase_front();
  ASSERT_TRUE(fixture.fieldNetwork.has_value());
  ASSERT_FALSE(fixture.rails.empty());
  ASSERT_EQ(SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition())
      << hard_rail_first_failure_detail(fixture.network);
  const auto &product = fixture.network.phaseFront.product();
  const auto &edges = product.edges();
  const auto &cells = product.cells();
  ASSERT_FALSE(cells.empty());

  // An actual published exterior rail side, not merely a produced rail or
  // network entry, is the consumer's observable, non-vacuous receipt.
  const directional::geometry::SurfaceCellRail *consumedRail = nullptr;
  for (const auto &edge : edges) {
    if (edge.boundaryKind != SurfaceFrontBoundaryKind::HardRail) continue;
    ASSERT_TRUE(edge.railId.has_value());
    ASSERT_FALSE(edge.route.steps().empty());
    ASSERT_GE(edge.filledSide, 0);
    ASSERT_LT(edge.filledSide, 4);
    const auto rail = std::find_if(
        fixture.rails.begin(), fixture.rails.end(), [&](const auto &candidate) {
          return candidate.id == *edge.railId;
        });
    ASSERT_NE(rail, fixture.rails.end());
    ASSERT_FALSE(rail->sourceVertices.empty());
    ASSERT_FALSE(rail->sourceEdges.empty());
    ASSERT_EQ(rail->sourceVertices.size(), rail->sourceEdges.size() + 1U);
    for (const auto &key : rail->sourceEdges) {
      const auto *mandatory = fixture.fieldNetwork->find_mandatory_edge(key);
      ASSERT_NE(mandatory, nullptr);
      EXPECT_EQ(rail->id, mandatory->rail);
    }
    ASSERT_NE(cells.end(),
              std::find_if(cells.begin(), cells.end(), [&](const auto &cell) {
                return cell.id == edge.filledCell;
              }));
    consumedRail = &*rail;
  }
  ASSERT_NE(consumedRail, nullptr)
      << "the network-bound boundary consumer must publish an actual rail side";

  // RA-170 P1-b: swap the IDs of two produced rails of one component.
  // Every typed interval predicate (vertices, edge keys, samples, component)
  // still holds, so only A2a mandatory-edge ownership can tell them apart.
  // A network-absent A4 is not a producing configuration, so the
  // differential is taken at rail_interval_refs, and A4 must reject.
  auto swappedRails = fixture.rails;
  std::optional<std::pair<std::size_t, std::size_t>> sameComponent;
  for (std::size_t i = 0U; i < swappedRails.size() && !sameComponent; ++i) {
    if (swappedRails[i].id != consumedRail->id) continue;
    for (std::size_t j = 0U; j < swappedRails.size(); ++j) {
      if (j != i && swappedRails[j].component == swappedRails[i].component) {
        sameComponent = std::make_pair(i, j);
        break;
      }
    }
  }
  ASSERT_TRUE(sameComponent.has_value())
      << "the witness requires a second rail in the consumed rail's component";
  std::swap(swappedRails[sameComponent->first].id,
            swappedRails[sameComponent->second].id);

  using directional::geometry::surface_cell_tracing_detail::RailBuildStatus;
  using directional::geometry::surface_cell_tracing_detail::rail_interval_refs;
  const auto edgeFaces =
      directional::geometry::surface_cell_tracing_detail::edge_faces(
          fixture.mesh.F);
  const auto typedOnly = rail_interval_refs(
      swappedRails, fixture.mesh.V, fixture.mesh.F, edgeFaces);
  EXPECT_EQ(RailBuildStatus::Valid, typedOnly.status)
      << "an ID swap must satisfy every typed interval predicate";
  const auto networkBound = rail_interval_refs(
      swappedRails, fixture.mesh.V, fixture.mesh.F, edgeFaces,
      &*fixture.fieldNetwork);
  EXPECT_EQ(RailBuildStatus::TypedAuthorityMismatch, networkBound.status);
  ASSERT_TRUE(networkBound.railId.has_value());
  EXPECT_TRUE(*networkBound.railId == swappedRails[sameComponent->first].id ||
              *networkBound.railId == swappedRails[sameComponent->second].id);
  EXPECT_EQ(0, networkBound.intervalIndex);

  const auto rejected = build_fixed_plan_rectangular_hard_rail_network(
      fixture, 1.0, nullptr, nullptr, nullptr, &swappedRails);
  ASSERT_EQ(SurfaceCellProducerDisposition::Rejected,
            rejected.phaseFront.disposition());
  EXPECT_EQ(SurfacePhaseFrontFailureReason::InvalidFrontBoundaryAuthority,
            rejected.phaseFront.rejection_reason());
  const auto *failure = rejected.phaseFront.rejection();
  ASSERT_NE(failure, nullptr);
  EXPECT_GE(failure->cell, 0)
      << "typed rejection must occur at an actual open-front cell boundary";
  EXPECT_GE(failure->side, 0);
  EXPECT_LT(failure->side, 4);
}

// RA-43.1: distinguish producer-attested hard carrier barriers from
// caller-labelled star filters. This uses the unmodified A1/A2a producer
// atlas and genuine typed source keys; it does not execute the later A4 gate.
TEST(SurfaceCellAuthorityContractCutover,
     ProducedHardCarriersAreAtlasBarriersNotSourceBoundaryTransit) {
  using directional::authority::FieldTransportBarrierKind;
  using directional::geometry::SurfaceCellRailKind;
  const auto fixture = build_rectangular_hard_rail_phase_front();
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition())
      << hard_rail_first_failure_detail(fixture.network);
  ASSERT_TRUE(fixture.atlas.has_value());
  ASSERT_TRUE(fixture.fieldNetwork.has_value());
  ASSERT_FALSE(fixture.hardFeatureEdges.empty());
  ASSERT_FALSE(fixture.rails.empty());

  const auto &transportEdges = fixture.atlas->branch_topology().transports();
  std::set<directional::authority::SourceEdgeTopologyKey> hardBarriers;
  std::set<directional::authority::SourceEdgeTopologyKey> boundaryBarriers;
  for (const auto &barrier : fixture.atlas->nontraversable_edges()) {
    if (barrier.kind == FieldTransportBarrierKind::HardFeature) {
      ASSERT_TRUE(fixture.hardFeatureEdges.contains(barrier.sourceEdge))
          << "a producer hard carrier must be an actual source hard edge";
      ASSERT_TRUE(barrier.firstFace.has_value());
      ASSERT_TRUE(barrier.secondFace.has_value())
          << "this fixture's hard carriers are interior source edges";
      EXPECT_TRUE(hardBarriers.insert(barrier.sourceEdge).second);
      EXPECT_EQ(transportEdges.end(),
                std::find_if(transportEdges.begin(), transportEdges.end(),
                             [&](const auto &step) {
                               return step.sourceEdge == barrier.sourceEdge;
                             }))
          << "an A1 hard carrier cannot remain an A3 traversable link";
      const auto *mandatory =
          fixture.fieldNetwork->find_mandatory_edge(barrier.sourceEdge);
      ASSERT_NE(mandatory, nullptr);
      EXPECT_EQ(SurfaceCellRailKind::HardFeature, mandatory->kind);

      // The producer's real hard carrier is a nontraversable A3 barrier,
      // not a missing directed A3 value. The terminal-star consumer needs
      // reciprocal values even though ordinary adjacency stays cut.
      const auto forward = fixture.atlas->transition_value(
          barrier.sourceEdge, *barrier.firstFace, *barrier.secondFace);
      const auto reverse = fixture.atlas->transition_value(
          barrier.sourceEdge, *barrier.secondFace, *barrier.firstFace);
      ASSERT_TRUE(forward.has_value());
      ASSERT_TRUE(reverse.has_value());
      EXPECT_EQ(forward->transport.inverse(), reverse->transport);
      EXPECT_EQ(-forward->signedLift, reverse->signedLift);
      EXPECT_EQ(-forward->effort, reverse->effort);
      EXPECT_FALSE(fixture.atlas->transport(
          barrier.sourceEdge, *barrier.firstFace, *barrier.secondFace));
      EXPECT_FALSE(fixture.atlas->transport(
          barrier.sourceEdge, *barrier.secondFace, *barrier.firstFace));
      EXPECT_EQ(nullptr, fixture.atlas->find_adjacency(barrier.sourceEdge));
      const auto ownedRail = std::find_if(
          fixture.rails.begin(), fixture.rails.end(), [&](const auto &rail) {
            return rail.kind == SurfaceCellRailKind::HardFeature &&
                   std::find(rail.sourceEdges.begin(), rail.sourceEdges.end(),
                             barrier.sourceEdge) != rail.sourceEdges.end();
          });
      ASSERT_NE(fixture.rails.end(), ownedRail);
      EXPECT_EQ(ownedRail->id, mandatory->rail);
    } else if (barrier.kind == FieldTransportBarrierKind::SourceBoundary) {
      EXPECT_FALSE(fixture.hardFeatureEdges.contains(barrier.sourceEdge));
      EXPECT_FALSE(barrier.secondFace.has_value());
      EXPECT_TRUE(boundaryBarriers.insert(barrier.sourceEdge).second);
    }
  }
  EXPECT_EQ(fixture.hardFeatureEdges, hardBarriers)
      << "every requested genuine source hard carrier must be A1 published";
  EXPECT_FALSE(boundaryBarriers.empty())
      << "the comparison requires real source boundary classifications";

  // Independently derive the admissible face-to-face source-star edges from
  // the original source triangles. Testing only the absence of hard carriers
  // would also pass if A1 silently dropped every non-hard interior transport.
  ASSERT_TRUE(fixture.sourceAuthority.has_value());
  std::map<directional::authority::SourceEdgeTopologyKey, std::vector<int>>
      sourceIncidence;
  for (int row = 0; row < fixture.mesh.F.rows(); ++row) {
    for (int corner = 0; corner < 3; ++corner) {
      const auto sourceEdge = test_source_edge_topology(
          fixture.mesh.F(row, corner), fixture.mesh.F(row, (corner + 1) % 3));
      sourceIncidence[sourceEdge].push_back(row);
    }
  }
  std::set<directional::authority::SourceEdgeTopologyKey> expectedTransports;
  for (const auto &[sourceEdge, incidentRows] : sourceIncidence) {
    ASSERT_TRUE(incidentRows.size() == 1 || incidentRows.size() == 2)
        << "the actual producer fixture must have manifold source incidence";
    if (incidentRows.size() != 2 || fixture.hardFeatureEdges.contains(sourceEdge))
      continue;
    const auto first = directional::authority::SourceFaceId::from_index(
        incidentRows[0], static_cast<std::size_t>(fixture.mesh.F.rows()));
    const auto second = directional::authority::SourceFaceId::from_index(
        incidentRows[1], static_cast<std::size_t>(fixture.mesh.F.rows()));
    ASSERT_TRUE(first.has_value());
    ASSERT_TRUE(second.has_value());
    if (fixture.sourceAuthority->region_for_row(first.value()) ==
            fixture.sourceAuthority->region_for_row(second.value()) &&
        fixture.sourceAuthority->component_for_row(first.value()) ==
            fixture.sourceAuthority->component_for_row(second.value()))
      expectedTransports.insert(sourceEdge);
  }
  std::set<directional::authority::SourceEdgeTopologyKey> actualTransports;
  for (const auto &transport : transportEdges) {
    EXPECT_TRUE(actualTransports.insert(transport.sourceEdge).second);
    // The same producer atlas that retains hard-carrier directed A3 values
    // must also retain ordinary A3 adjacency and identical directed values
    // on every independently source-admissible non-hard interior edge.
    const auto *adjacency = fixture.atlas->find_adjacency(transport.sourceEdge);
    ASSERT_NE(adjacency, nullptr);
    const auto forward = fixture.atlas->transport(
        transport.sourceEdge, adjacency->firstFace, adjacency->secondFace);
    const auto reverse = fixture.atlas->transport(
        transport.sourceEdge, adjacency->secondFace, adjacency->firstFace);
    const auto forwardValue = fixture.atlas->transition_value(
        transport.sourceEdge, adjacency->firstFace, adjacency->secondFace);
    const auto reverseValue = fixture.atlas->transition_value(
        transport.sourceEdge, adjacency->secondFace, adjacency->firstFace);
    ASSERT_TRUE(forward.has_value());
    ASSERT_TRUE(reverse.has_value());
    ASSERT_TRUE(forwardValue.has_value());
    ASSERT_TRUE(reverseValue.has_value());
    const auto firstTopo =
        fixture.sourceAuthority->topology_for_row(adjacency->firstFace);
    const auto secondTopo =
        fixture.sourceAuthority->topology_for_row(adjacency->secondFace);
    const bool sameOrientation =
        transport.firstFace == firstTopo && transport.secondFace == secondTopo;
    const bool reversedOrientation =
        transport.firstFace == secondTopo && transport.secondFace == firstTopo;
    ASSERT_TRUE(sameOrientation || reversedOrientation);
    EXPECT_EQ(sameOrientation ? transport.forward : transport.reverse,
              forward->transport);
    EXPECT_EQ(sameOrientation ? transport.forwardLift : -transport.forwardLift,
              forward->signedLift);
    EXPECT_EQ(forward->transport, forwardValue->transport);
    EXPECT_EQ(reverse->transport, reverseValue->transport);
    EXPECT_EQ(forward->signedLift, forwardValue->signedLift);
    EXPECT_EQ(reverse->signedLift, reverseValue->signedLift);
    EXPECT_EQ(forward->effort, forwardValue->effort);
    EXPECT_EQ(reverse->effort, reverseValue->effort);
    EXPECT_EQ(forward->transport.inverse(), reverse->transport);
    EXPECT_EQ(-forward->signedLift, reverse->signedLift);
    EXPECT_EQ(-forward->effort, reverse->effort);
  }
  ASSERT_FALSE(expectedTransports.empty());
  EXPECT_EQ(expectedTransports, actualTransports)
      << "A1 must retain every within-region non-hard interior transit, "
         "not merely remove certified hard carriers";
}

// RA-220 (D5): the chained A3 input joins the source-boundary arcs of one rail
// between stops into one span and copies every other arc verbatim. Nothing
// consumes it yet. At target size 1 every arc is a unit source edge and both
// regions have an even boundary, so the counts are exact with no flip.
TEST(SurfaceCellAuthorityContractCutover,
     D5ChainedInputJoinsOnlySourceBoundaryRailsAndCountsEachChainOnce) {
  using directional::geometry::ConformitySpanId;
  const auto fixture = build_rectangular_hard_rail_phase_front();
  ASSERT_TRUE(fixture.topologyPlan.has_value());
  ASSERT_TRUE(fixture.fieldNetwork.has_value());
  const auto &topology = *fixture.topologyPlan;
  const auto &edges = fixture.fieldNetwork->mandatory_edges();
  const Eigen::VectorXd unit =
      Eigen::VectorXd::Constant(fixture.mesh.V.rows(), 1.0);
  const auto chained =
      directional::geometry::make_chained_global_conformity_baseline_input(
          fixture.mesh.V, unit, topology, *fixture.fieldNetwork,
          fixture.featureCurves);
  ASSERT_TRUE(chained.has_value());

  // Chains exist and hold only source-boundary arcs.
  ASSERT_FALSE(chained->chains.empty());
  std::map<directional::authority::NetworkArcId, std::size_t> chainLength;
  std::set<directional::authority::NetworkArcId> laterArcs;
  for (const auto &chain : chained->chains) {
    ASSERT_GE(chain.size(), 2U);
    chainLength[chain.front().arc] = chain.size();
    for (std::size_t ordinal = 0U; ordinal < chain.size(); ++ordinal) {
      if (ordinal != 0U) laterArcs.insert(chain[ordinal].arc);
      const auto *arc = topology.find_arc(chain[ordinal].arc);
      ASSERT_NE(nullptr, arc);
      ASSERT_TRUE(arc->mandatoryEdge.has_value());
      const auto edge = std::find_if(edges.begin(), edges.end(), [&](const auto &e) {
        return e.id == *arc->mandatoryEdge;
      });
      ASSERT_NE(edges.end(), edge);
      EXPECT_TRUE(edge->kind !=
                  directional::geometry::SurfaceCellRailKind::HardFeature);
    }
  }
  // Every arc outside a chain keeps its own span and its verbatim support; a
  // chain's later arcs have none.
  ASSERT_EQ(topology.arcs().size(), chained->spans.size() + laterArcs.size());
  for (const auto &arc : topology.arcs()) {
    const auto span = std::find_if(
        chained->spans.begin(), chained->spans.end(), [&](const auto &candidate) {
          return candidate.id == ConformitySpanId::from_network_arc(arc.id);
        });
    if (laterArcs.count(arc.id) != 0U) {
      EXPECT_EQ(chained->spans.end(), span) << arc.id.index();
      continue;
    }
    ASSERT_NE(chained->spans.end(), span) << arc.id.index();
    if (chainLength.count(arc.id) == 0U) {
      EXPECT_TRUE(span->supportPieces == arc.sourcePath) << arc.id.index();
    }
  }

  const auto perArc = directional::geometry::build_global_conformity_baseline(
      topology, directional::pipeline::remesh_pipeline_detail::
                    make_global_conformity_baseline_input(fixture.mesh.V, unit,
                                                          topology));
  const auto built =
      directional::geometry::build_global_conformity_baseline(topology, *chained);
  ASSERT_TRUE(perArc);
  ASSERT_TRUE(built);
  EXPECT_TRUE(directional::geometry::validate_global_conformity_baseline(
      topology, *chained, built.value()));
  for (const auto &entry : perArc.value().schedule()) {
    EXPECT_EQ("1", entry.count.to_string());
  }
  for (const auto &entry : built.value().schedule()) {
    const auto chain = chainLength.find(entry.span.network_arc());
    const std::size_t length = chain == chainLength.end() ? 1U : chain->second;
    EXPECT_EQ(std::to_string(length), entry.count.to_string());
    EXPECT_EQ(length, entry.supportPieces.size());
  }
  for (const auto &chain : chained->chains) {
    for (std::size_t ordinal = 0U; ordinal < chain.size(); ++ordinal) {
      const auto *binding = built.value().find_arc_binding(chain[ordinal].arc);
      ASSERT_NE(nullptr, binding);
      EXPECT_TRUE(binding->span ==
                  ConformitySpanId::from_network_arc(chain.front().arc));
      EXPECT_EQ(ordinal, binding->chainOrdinal);
      EXPECT_EQ(ordinal, binding->firstSupportPiece);
    }
  }
  std::cout << "D5_FACTORY_RECEIPT case=unit arcs=" << topology.arcs().size()
            << " chains=" << chained->chains.size()
            << " chainedArcs=" << laterArcs.size()
            << " perArc=" << a3_span_count_shape(perArc.value())
            << " chained=" << a3_span_count_shape(built.value()) << "\n";

  // At the fixture's own target size the chained input still builds and
  // validates. Its counts are reported: a chain and the per-arc hard rail that
  // faces it round separately.
  const auto targetChained =
      directional::geometry::make_chained_global_conformity_baseline_input(
          fixture.mesh.V, fixture.targetSize, topology, *fixture.fieldNetwork,
          fixture.featureCurves);
  ASSERT_TRUE(targetChained.has_value());
  EXPECT_TRUE(targetChained->chains == chained->chains);
  const auto targetBuilt = directional::geometry::build_global_conformity_baseline(
      topology, *targetChained);
  ASSERT_TRUE(targetBuilt);
  EXPECT_TRUE(directional::geometry::validate_global_conformity_baseline(
      topology, *targetChained, targetBuilt.value()));
  ASSERT_TRUE(fixture.conformityBaseline.has_value());
  std::cout << "D5_FACTORY_RECEIPT case=fixtureTarget perArc="
            << a3_span_count_shape(*fixture.conformityBaseline)
            << " chained=" << a3_span_count_shape(targetBuilt.value()) << "\n";
}

// RA-220 (D5): at target size 1 every unit source edge is one interval under
// the per-arc and the chained A3 input alike, so the chain-aware bounded-disk
// producer must build the same cells from both. Only the span labels differ.
TEST(SurfaceCellAuthorityContractCutover,
     D5ChainedBaselineAtUnitSizeReproducesThePerArcGrid) {
  auto fixture = build_rectangular_hard_rail_phase_front();
  ASSERT_TRUE(fixture.topologyPlan.has_value());
  ASSERT_TRUE(fixture.fieldNetwork.has_value());
  const auto &topology = *fixture.topologyPlan;
  const auto provenance = directional::pipeline::hard_rail_source_provenance_from_rails(
      fixture.rails, static_cast<std::size_t>(fixture.mesh.V.rows()));
  ASSERT_TRUE(provenance.has_value());
  const Eigen::VectorXd unit =
      Eigen::VectorXd::Constant(fixture.mesh.V.rows(), 1.0);
  const auto chainedInput =
      directional::geometry::make_chained_global_conformity_baseline_input(
          fixture.mesh.V, unit, topology, *fixture.fieldNetwork,
          fixture.featureCurves);
  ASSERT_TRUE(chainedInput.has_value());
  ASSERT_FALSE(chainedInput->chains.empty());
  std::set<directional::authority::NetworkArcId> chainSpans;
  std::size_t chainedArcs = 0U;
  for (const auto &chain : chainedInput->chains) {
    chainSpans.insert(chain.front().arc);
    chainedArcs += chain.size() - 1U;
  }
  const auto perArcBuilt = directional::geometry::build_global_conformity_baseline(
      topology, directional::pipeline::remesh_pipeline_detail::
                    make_global_conformity_baseline_input(fixture.mesh.V, unit,
                                                          topology));
  const auto chainedBuilt = directional::geometry::build_global_conformity_baseline(
      topology, *chainedInput);
  ASSERT_TRUE(perArcBuilt);
  ASSERT_TRUE(chainedBuilt);

  const auto produce = [&](const directional::geometry::GlobalConformityBaselinePlan &baseline) {
    fixture.conformityBaseline = baseline;
    return build_fixed_plan_rectangular_hard_rail_network(
        fixture, 1.0, &provenance->terminalContacts, nullptr,
        &provenance->closedChains);
  };
  const auto perArc = produce(perArcBuilt.value());
  const auto chained = produce(chainedBuilt.value());
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            perArc.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             perArc.phaseFront.rejection_reason())
      << hard_rail_first_failure_detail(perArc);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            chained.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             chained.phaseFront.rejection_reason())
      << hard_rail_first_failure_detail(chained);
  const auto &perArcProduct = perArc.phaseFront.product();
  const auto &chainedProduct = chained.phaseFront.product();
  EXPECT_EQ(perArcProduct.gridU(), chainedProduct.gridU());
  EXPECT_EQ(perArcProduct.gridV(), chainedProduct.gridV());
  ASSERT_EQ(perArcProduct.edges().size(), chainedProduct.edges().size());
  ASSERT_EQ(perArcProduct.cells().size(), chainedProduct.cells().size());
  for (std::size_t cell = 0U; cell < perArcProduct.cells().size(); ++cell) {
    for (std::size_t corner = 0U; corner < 4U; ++corner) {
      const auto &expected = perArcProduct.cells()[cell].corners[corner];
      const auto &actual = chainedProduct.cells()[cell].corners[corner];
      EXPECT_EQ(expected.face, actual.face) << cell << '/' << corner;
      EXPECT_TRUE(expected.barycentric == actual.barycentric)
          << cell << '/' << corner;
    }
  }
  // Edge for edge, the two products record the same unit intervals or none.
  std::size_t chainIntervals = 0U;
  for (std::size_t edge = 0U; edge < perArcProduct.edges().size(); ++edge) {
    const auto &expected = perArcProduct.edges()[edge].sharedBoundaryInterval;
    const auto &actual = chainedProduct.edges()[edge].sharedBoundaryInterval;
    ASSERT_EQ(expected.has_value(), actual.has_value()) << edge;
    if (!actual.has_value()) continue;
    const auto *binding = chainedBuilt.value().find_arc_binding(expected->span);
    ASSERT_NE(nullptr, binding) << edge;
    EXPECT_TRUE(actual->span == binding->span.network_arc()) << edge;
    if (chainSpans.count(actual->span) != 0U) ++chainIntervals;
  }
  EXPECT_EQ(chainedArcs + chainSpans.size(), chainIntervals);

  // The chained product tiles every span the per-arc product tiled.
  const auto perArcSummary = directional::geometry::summarize_a3_span_coverage(
      perArcProduct.edges(), perArcBuilt.value());
  const auto chainedSummary = directional::geometry::summarize_a3_span_coverage(
      chainedProduct.edges(), chainedBuilt.value());
  EXPECT_EQ(0U, chainedSummary.partialSpans);
  EXPECT_EQ(0U, chainedSummary.foreignIntervalEdges);
  EXPECT_EQ(perArcSummary.unrecordedSpans, chainedSummary.unrecordedSpans);
  EXPECT_EQ(perArcSummary.coveredSpans, chainedSummary.coveredSpans + chainedArcs);
  for (const auto &coverage : chainedSummary.spans) {
    if (chainSpans.count(coverage.span) != 0U) {
      EXPECT_TRUE(coverage.covered) << coverage.span.index();
    }
  }
  std::cout << "D5_CONSUMER_RECEIPT case=unit chains=" << chainSpans.size()
            << " chainedArcs=" << chainedArcs
            << " cells=" << chainedProduct.cells().size()
            << " chainIntervals=" << chainIntervals
            << " coveredPerArc=" << perArcSummary.coveredSpans
            << " coveredChained=" << chainedSummary.coveredSpans << "\n";

  // At the fixture's own target size a chained boundary side and the per-arc
  // hard rail facing it round separately. What the producer then does is
  // reported, not asserted; a produced network must still tile its spans.
  const auto targetInput =
      directional::geometry::make_chained_global_conformity_baseline_input(
          fixture.mesh.V, fixture.targetSize, topology, *fixture.fieldNetwork,
          fixture.featureCurves);
  ASSERT_TRUE(targetInput.has_value());
  const auto targetBuilt = directional::geometry::build_global_conformity_baseline(
      topology, *targetInput);
  ASSERT_TRUE(targetBuilt);
  const auto target = produce(targetBuilt.value());
  const bool produced =
      target.phaseFront.disposition() ==
      directional::geometry::SurfaceCellProducerDisposition::Produced;
  std::string covered = "none";
  if (produced) {
    const auto summary = directional::geometry::summarize_a3_span_coverage(
        target.phaseFront.product().edges(), targetBuilt.value());
    EXPECT_EQ(0U, summary.partialSpans);
    EXPECT_EQ(0U, summary.foreignIntervalEdges);
    covered = std::to_string(summary.coveredSpans) + '/' +
              std::to_string(summary.scheduledSpans);
  }
  std::cout << "D5_CONSUMER_RECEIPT case=fixtureTarget spans="
            << a3_span_count_shape(targetBuilt.value())
            << " disposition=" << (produced ? "Produced" : "Rejected")
            << " reason="
            << (produced ? "None"
                         : directional::geometry::surface_phase_front_failure_reason_name(
                               target.phaseFront.rejection_reason()))
            << " covered=" << covered << "\n";
}

// RA-223 (D4): the uniform producer builds its lattice from the target size and
// cannot place a chained span's breakpoints, so it declines every region of a
// chained A3 plan and the curved producer, which reads the plan, takes over.
// The fixture is the two plain 2x2 squares, with no hard rail.
TEST(SurfaceCellAuthorityContractCutover,
     D4UniformProducerDeclinesAChainedPlan) {
  for (const bool reverseFaceRows : {false, true}) {
    SCOPED_TRACE(reverseFaceRows ? "reversed face rows" : "forward face rows");
    auto fixture = build_rectangular_hard_rail_phase_front(reverseFaceRows, false);
    ASSERT_TRUE(fixture.topologyPlan.has_value());
    ASSERT_TRUE(fixture.fieldNetwork.has_value());
    ASSERT_TRUE(fixture.hardFeatureEdges.empty());
    const auto &topology = *fixture.topologyPlan;
    const Eigen::VectorXd unit =
        Eigen::VectorXd::Constant(fixture.mesh.V.rows(), 1.0);
    const auto chainedInput =
        directional::geometry::make_chained_global_conformity_baseline_input(
            fixture.mesh.V, unit, topology, *fixture.fieldNetwork,
            fixture.featureCurves);
    ASSERT_TRUE(chainedInput.has_value());
    // Each square's rim is cut at its four corners into four two-edge sides.
    ASSERT_FALSE(chainedInput->chains.empty());
    const auto perArcBuilt = directional::geometry::build_global_conformity_baseline(
        topology, directional::pipeline::remesh_pipeline_detail::
                      make_global_conformity_baseline_input(fixture.mesh.V, unit,
                                                            topology));
    const auto chainedBuilt = directional::geometry::build_global_conformity_baseline(
        topology, *chainedInput);
    ASSERT_TRUE(perArcBuilt);
    ASSERT_TRUE(chainedBuilt);
    ASSERT_LT(chainedBuilt.value().schedule().size(), topology.arcs().size());

    struct Outcome {
      bool produced = false;
      std::string reason = "None";
      std::size_t cells = 0U;
      std::size_t discPhases = 0U;
      directional::geometry::SurfaceA3CoverageSummary coverage;
    };
    const auto produce = [&](const directional::geometry::GlobalConformityBaselinePlan &baseline) {
      fixture.conformityBaseline = baseline;
      const auto network = build_fixed_plan_rectangular_hard_rail_network(fixture, 1.0);
      Outcome outcome;
      outcome.produced =
          network.phaseFront.disposition() ==
          directional::geometry::SurfaceCellProducerDisposition::Produced;
      if (!outcome.produced) {
        outcome.reason = directional::geometry::surface_phase_front_failure_reason_name(
            network.phaseFront.rejection_reason());
        return outcome;
      }
      const auto &product = network.phaseFront.product();
      outcome.cells = product.cells().size();
      outcome.discPhases = product.boundedDiskBoundaryPhases().size();
      outcome.coverage = directional::geometry::summarize_a3_span_coverage(
          product.edges(), baseline);
      return outcome;
    };
    const Outcome perArc = produce(perArcBuilt.value());
    const Outcome chained = produce(chainedBuilt.value());

    // Whatever builds a chained plan's regions reads the plan: a produced
    // network comes from the curved producer and tiles every scheduled span.
    if (chained.produced) {
      EXPECT_GT(chained.discPhases, 0U);
      EXPECT_EQ(0U, chained.coverage.unrecordedSpans);
      EXPECT_EQ(0U, chained.coverage.partialSpans);
      EXPECT_EQ(0U, chained.coverage.foreignIntervalEdges);
      EXPECT_EQ(chained.coverage.scheduledSpans, chained.coverage.coveredSpans);
    }
    if (reverseFaceRows) continue;
    const auto report = [](const char *plan, const Outcome &outcome) {
      std::cout << "D4_UNIFORM_RECEIPT plan=" << plan << " disposition="
                << (outcome.produced ? "Produced" : "Rejected")
                << " reason=" << outcome.reason << " cells=" << outcome.cells
                << " discPhases=" << outcome.discPhases
                << " scheduled=" << outcome.coverage.scheduledSpans
                << " covered=" << outcome.coverage.coveredSpans
                << " unrecorded=" << outcome.coverage.unrecordedSpans << "\n";
    };
    report("perArc", perArc);
    report("chained", chained);
  }
}

// RA-224: the source-boundary vertices where the boundary-following field
// branch changes are derived from the field alone, with no region. This mesh
// separates them from geometric corners: an isosceles triangle with a 4-unit
// base (split at its midpoint, vertex 3) and height 1, under a field along the
// base. The two base ends turn by 153 degrees, which the feature map's
// line-angle test reads as nearly straight, and the field branch reverses
// there. The apex turns by 53 degrees, a geometric corner, and both of its
// edges follow one branch.
TEST(SurfaceCellAuthorityContractCutover,
     BoundaryFieldCornersFollowTheFieldNotTheGeometry) {
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0, 4.0, 0.0, 0.0, 2.0, 1.0, 0.0, 2.0, 0.0, 0.0;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 3, 2, 3, 1, 2;
  const auto corners = [&](const Eigen::MatrixXi &faceRows,
                           const Eigen::RowVector3d &axisX,
                           const Eigen::RowVector3d &axisY) {
    std::vector<int> out;
    for (const auto vertex :
         directional::geometry::derive_boundary_field_corner_vertices(
             vertices, faceRows, axisX.replicate(faceRows.rows(), 1),
             axisY.replicate(faceRows.rows(), 1))) {
      out.push_back(static_cast<int>(vertex.index()));
    }
    return out;
  };
  const Eigen::RowVector3d x(1.0, 0.0, 0.0);
  const Eigen::RowVector3d y(0.0, 1.0, 0.0);
  EXPECT_EQ((std::vector<int>{0, 1}), corners(faces, x, y));
  // Source-face row order does not change the answer.
  EXPECT_EQ((std::vector<int>{0, 1}),
            corners(faces.colwise().reverse().eval(), x, y));
  // A field at 45 degrees to the base ties two branches on every base edge. A
  // vertex with an undecided branch is reported, and the apex now turns.
  const double c = std::sqrt(0.5);
  EXPECT_EQ((std::vector<int>{0, 1, 2, 3}),
            corners(faces, Eigen::RowVector3d(c, c, 0.0),
                    Eigen::RowVector3d(-c, c, 0.0)));
}

// O39: the rim branch rule decides on the stored values themselves. The
// binary64 rule cannot separate the inputs of either group below: the
// threshold group differs by less than one rounding unit, and the tie group
// lies inside its tolerance.
TEST(SurfaceCellAuthorityContractCutover,
     ExactRimBranchDecidesThresholdAndTiesOnStoredValues) {
  Eigen::MatrixXi faces(1, 3);
  faces << 0, 1, 2;
  // The branch of the single face along a -> b, or -1 when undecided.
  const auto branch = [&](const Eigen::MatrixXd &vertices,
                          const Eigen::RowVector3d &axisX,
                          const Eigen::RowVector3d &axisY, const int a,
                          const int b) {
    return directional::geometry::surface_cell_tracing_detail::
        exact_boundary_edge_field_branch(vertices, faces, axisX, axisY, 0, a, b)
            .value_or(-1);
  };
  const double tiny = std::ldexp(1.0, -600);

  // Threshold. The face spans the edge (3,4,5) and the X axis (1,1,0), whose
  // cosine is 7 / (sqrt(50) sqrt(2)) = 7/10. Y lies in the face, across the
  // edge. Raising X out of the face by `tiny` turns its in-plane part toward
  // the edge; lowering it turns it away.
  Eigen::MatrixXd tilted(3, 3);
  tilted << 0.0, 0.0, 0.0, 3.0, 4.0, 5.0, 1.0, 1.0, 0.0;
  const Eigen::RowVector3d atThreshold(1.0, 1.0, 0.0);
  const Eigen::RowVector3d across(29.0, 22.0, -35.0);
  const Eigen::RowVector3d normal(-5.0, 5.0, -1.0);
  EXPECT_EQ(0, branch(tilted, atThreshold, across, 0, 1));
  EXPECT_EQ(0, branch(tilted, Eigen::RowVector3d(1.0, 1.0, tiny), across, 0, 1));
  EXPECT_EQ(-1,
            branch(tilted, Eigen::RowVector3d(1.0, 1.0, -tiny), across, 0, 1));
  // The reversed edge follows the opposite branch.
  EXPECT_EQ(2, branch(tilted, atThreshold, across, 1, 0));
  // Only the in-plane part of an axis counts, and no scale does.
  EXPECT_EQ(0, branch(tilted, atThreshold + 7.0 * normal, across, 0, 1));
  EXPECT_EQ(0, branch(tiny * tilted, std::ldexp(1.0, 300) * atThreshold,
                      tiny * across, 0, 1));

  // Ties. On a flat face with the edge along x, axes at exactly 45 degrees
  // tie. One unit in the last place of one component decides.
  Eigen::MatrixXd flat(3, 3);
  flat << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0;
  const Eigen::RowVector3d diagonal(1.0, 1.0, 0.0);
  EXPECT_EQ(-1,
            branch(flat, diagonal, Eigen::RowVector3d(-1.0, 1.0, 0.0), 0, 1));
  EXPECT_EQ(0, branch(flat, diagonal,
                      Eigen::RowVector3d(-1.0, std::nextafter(1.0, 2.0), 0.0),
                      0, 1));
  EXPECT_EQ(3, branch(flat, diagonal,
                      Eigen::RowVector3d(-1.0, std::nextafter(1.0, 0.0), 0.0),
                      0, 1));

  // A family with no in-plane part is not a candidate, and a face with no
  // area decides nothing.
  const Eigen::RowVector3d x(1.0, 0.0, 0.0);
  EXPECT_EQ(0, branch(flat, x, Eigen::RowVector3d(0.0, 0.0, 1.0), 0, 1));
  Eigen::MatrixXd collinear(3, 3);
  collinear << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 2.0, 0.0, 0.0;
  EXPECT_EQ(-1, branch(collinear, x, Eigen::RowVector3d(0.0, 1.0, 0.0), 0, 1));
}

// D4 (RA-228): an annulus rim edge is read from its arcs' span breakpoints in
// the strip's walk order. It reads only when every arc starts and ends on a
// breakpoint, consecutive breakpoints are consecutive ordinals and the edge is
// split evenly. Walking it the other way reads the same intervals reversed.
TEST(SurfaceCellAuthorityContractCutover,
     D4AnnulusRimEdgeReadsEvenSplitsInWalkOrder) {
  namespace detail = directional::geometry::surface_cell_tracing_detail;
  using directional::authority::FieldExactRational;
  using directional::authority::NetworkArcId;
  const NetworkArcId spanA = NetworkArcId::from_index(0, 2U).value();
  const NetworkArcId spanB = NetworkArcId::from_index(1, 2U).value();
  const auto q = [](const std::int64_t numerator, const std::int64_t denominator) {
    return FieldExactRational::from_integer(numerator) /
           FieldExactRational::from_integer(denominator);
  };
  const auto arc =
      [](const NetworkArcId span, const FieldExactRational &first,
         const FieldExactRational &second,
         const std::vector<std::pair<std::size_t, FieldExactRational>> &points) {
        detail::SourceEdgeArcBreakpoints located{span, first, second, {}};
        for (const auto &[ordinal, parameter] : points) {
          located.breakpoints.push_back({ordinal, parameter});
        }
        return located;
      };
  using Read = std::vector<std::tuple<char, std::size_t, std::size_t>>;
  const auto read = [&](const std::vector<detail::SourceEdgeArcBreakpoints> &arcs,
                        const bool forward) -> std::optional<Read> {
    const auto intervals = detail::read_annulus_rim_edge(arcs, forward);
    if (!intervals) return std::nullopt;
    Read named;
    for (const auto &interval : *intervals) {
      named.emplace_back(interval.span == spanA ? 'A' : 'B',
                         interval.startOrdinal, interval.endOrdinal);
    }
    return named;
  };

  // One arc, its span running with the edge, count 2.
  const std::vector<detail::SourceEdgeArcBreakpoints> withEdge{
      arc(spanA, q(0, 1), q(1, 1), {{0U, q(0, 1)}, {1U, q(1, 2)}, {2U, q(1, 1)}})};
  EXPECT_EQ(std::optional<Read>(Read{{'A', 0U, 1U}, {'A', 1U, 2U}}),
            read(withEdge, true));
  EXPECT_EQ(std::optional<Read>(Read{{'A', 2U, 1U}, {'A', 1U, 0U}}),
            read(withEdge, false));
  // Its span running against the edge.
  const std::vector<detail::SourceEdgeArcBreakpoints> againstEdge{
      arc(spanA, q(0, 1), q(1, 1), {{3U, q(1, 1)}, {4U, q(1, 2)}, {5U, q(0, 1)}})};
  EXPECT_EQ(std::optional<Read>(Read{{'A', 5U, 4U}, {'A', 4U, 3U}}),
            read(againstEdge, true));
  // Two arcs meeting at the middle of the edge.
  const std::vector<detail::SourceEdgeArcBreakpoints> twoArcs{
      arc(spanA, q(0, 1), q(1, 2), {{0U, q(0, 1)}, {1U, q(1, 2)}}),
      arc(spanB, q(1, 2), q(1, 1), {{0U, q(1, 2)}, {1U, q(1, 1)}})};
  EXPECT_EQ(std::optional<Read>(Read{{'A', 0U, 1U}, {'B', 0U, 1U}}),
            read(twoArcs, true));
  EXPECT_EQ(std::optional<Read>(Read{{'B', 1U, 0U}, {'A', 1U, 0U}}),
            read(twoArcs, false));

  // A span that bridges the edge's far vertex has no breakpoint there.
  EXPECT_FALSE(read({arc(spanA, q(0, 1), q(1, 1), {{0U, q(0, 1)}, {1U, q(2, 3)}})},
                    true)
                   .has_value());
  // Arcs meeting off the middle split the edge unevenly.
  EXPECT_FALSE(read({arc(spanA, q(0, 1), q(1, 3), {{0U, q(0, 1)}, {1U, q(1, 3)}}),
                     arc(spanB, q(1, 3), q(1, 1), {{0U, q(1, 3)}, {1U, q(1, 1)}})},
                    true)
                   .has_value());
  // A skipped ordinal, an arc that leaves the edge's start uncovered, and no
  // arc at all.
  EXPECT_FALSE(read({arc(spanA, q(0, 1), q(1, 1), {{0U, q(0, 1)}, {2U, q(1, 1)}})},
                    true)
                   .has_value());
  EXPECT_FALSE(read({arc(spanA, q(1, 2), q(1, 1), {{0U, q(1, 2)}, {1U, q(1, 1)}})},
                    true)
                   .has_value());
  EXPECT_FALSE(read({}, true).has_value());
}

// At a rim node that only its two rim arcs reach, a field corner (RA-224) must
// be exactly a side start the curved producer derives inside the region, on
// its accepted-cut path (hard rail) and on its plain path (chained plan).
TEST(SurfaceCellAuthorityContractCutover,
     BoundaryFieldCornersMatchTheCurvedProducersSideStarts) {
  using directional::geometry::SurfaceCellProducerDisposition;
  for (const bool withHardRail : {true, false}) {
    for (const bool reverseFaceRows : {false, true}) {
      SCOPED_TRACE(std::string(withHardRail ? "hard rail" : "plain") +
                   (reverseFaceRows ? ", reversed face rows"
                                    : ", forward face rows"));
      auto fixture =
          build_rectangular_hard_rail_phase_front(reverseFaceRows, withHardRail);
      ASSERT_TRUE(fixture.topologyPlan.has_value());
      ASSERT_TRUE(fixture.fieldNetwork.has_value());
      ASSERT_TRUE(fixture.atlas.has_value());
      const auto &topology = *fixture.topologyPlan;

      Eigen::MatrixXd faceAxisX;
      Eigen::MatrixXd faceAxisY;
      directional::geometry::cross_field_axes(fixture.crossField, faceAxisX,
                                              faceAxisY);
      std::set<int> corners;
      for (const auto vertex :
           directional::geometry::derive_boundary_field_corner_vertices(
               fixture.mesh.V, fixture.mesh.F, faceAxisX, faceAxisY,
               &*fixture.atlas)) {
        corners.insert(static_cast<int>(vertex.index()));
      }
      // Derive the hard-rail endpoints from the configured source edges,
      // not from the field-corner product or the regional side starts.
      using directional::authority::FieldTransportBarrierKind;
      using directional::authority::SourceEdgeTopologyKey;
      std::set<SourceEdgeTopologyKey> sourceEdges;
      std::set<SourceEdgeTopologyKey> interiorEdges;
      for (int face = 0; face < fixture.mesh.F.rows(); ++face) {
        for (int corner = 0; corner < 3; ++corner) {
          const auto edge = test_source_edge_topology(
              fixture.mesh.F(face, corner),
              fixture.mesh.F(face, (corner + 1) % 3));
          if (!sourceEdges.insert(edge).second) {
            EXPECT_TRUE(interiorEdges.insert(edge).second)
                << "source edge belongs to more than two triangles";
          }
        }
      }
      std::set<int> boundaryVertices;
      for (const auto &edge : sourceEdges) {
        if (interiorEdges.contains(edge)) continue;
        boundaryVertices.insert(static_cast<int>(edge.first().index()));
        boundaryVertices.insert(static_cast<int>(edge.second().index()));
      }
      std::set<SourceEdgeTopologyKey> atlasHardBarriers;
      for (const auto &barrier : fixture.atlas->nontraversable_edges()) {
        if (barrier.kind != FieldTransportBarrierKind::HardFeature) continue;
        EXPECT_TRUE(atlasHardBarriers.insert(barrier.sourceEdge).second);
        EXPECT_TRUE(barrier.firstFace.has_value());
        EXPECT_TRUE(barrier.secondFace.has_value());
        EXPECT_EQ(nullptr, fixture.atlas->find_adjacency(barrier.sourceEdge));
      }
      EXPECT_EQ(fixture.hardFeatureEdges, atlasHardBarriers)
          << "configured source hard edges must all block atlas transport";

      std::set<int> hardRailBoundaryEndpoints;
      for (const auto &edge : fixture.hardFeatureEdges) {
        EXPECT_TRUE(interiorEdges.contains(edge))
            << "a configured hard rail must be an interior source edge";
        EXPECT_EQ(nullptr, fixture.atlas->find_adjacency(edge));
        for (const auto vertex : {edge.first(), edge.second()}) {
          if (boundaryVertices.contains(static_cast<int>(vertex.index()))) {
            hardRailBoundaryEndpoints.insert(static_cast<int>(vertex.index()));
          }
        }
      }
      EXPECT_EQ(withHardRail ? (std::set<int>{1, 7, 10, 16})
                             : std::set<int>{},
                hardRailBoundaryEndpoints)
          << "the source fixture must attest the four rail termini";
      std::set<int> expectedCorners{0, 2, 6, 8, 9, 11, 15, 17};
      expectedCorners.insert(hardRailBoundaryEndpoints.begin(),
                             hardRailBoundaryEndpoints.end());
      EXPECT_EQ(expectedCorners, corners);

      std::set<directional::authority::NetworkNodeId> rimNodes;
      for (const auto &edge : fixture.fieldNetwork->mandatory_edges()) {
        if (edge.kind != directional::geometry::SurfaceCellRailKind::Boundary) {
          continue;
        }
        rimNodes.insert(edge.firstNode);
        rimNodes.insert(edge.secondNode);
      }
      std::set<directional::authority::NetworkNodeId> passThrough;
      for (const auto &rotation : topology.rotation_system()) {
        if (rotation.counterClockwise.size() == 2U &&
            rimNodes.count(rotation.node) != 0U) {
          passThrough.insert(rotation.node);
        }
      }
      std::set<int> rimVertices;
      for (const auto &node : fixture.fieldNetwork->nodes()) {
        if (passThrough.count(node.id) != 0U) {
          rimVertices.insert(static_cast<int>(node.sourceVertex.index()));
        }
      }

      directional::geometry::SurfaceCellNetwork network = fixture.network;
      if (!withHardRail) {
        const Eigen::VectorXd unit =
            Eigen::VectorXd::Constant(fixture.mesh.V.rows(), 1.0);
        const auto chainedInput =
            directional::geometry::make_chained_global_conformity_baseline_input(
                fixture.mesh.V, unit, topology, *fixture.fieldNetwork,
                fixture.featureCurves);
        ASSERT_TRUE(chainedInput.has_value());
        const auto chainedBuilt =
            directional::geometry::build_global_conformity_baseline(
                topology, *chainedInput);
        ASSERT_TRUE(chainedBuilt);
        fixture.conformityBaseline = chainedBuilt.value();
        network = build_fixed_plan_rectangular_hard_rail_network(fixture, 1.0);
      }
      ASSERT_EQ(SurfaceCellProducerDisposition::Produced,
                network.phaseFront.disposition())
          << directional::geometry::surface_phase_front_failure_reason_name(
                 network.phaseFront.rejection_reason());
      const auto &phases =
          network.phaseFront.product().boundedDiskBoundaryPhases();
      ASSERT_FALSE(phases.empty());
      std::set<int> sideStarts;
      for (const auto &phase : phases) {
        for (const auto &run : phase.runs) sideStarts.insert(run.startVertex);
      }

      std::set<int> rimCorners;
      std::set<int> rimSideStarts;
      for (const int vertex : rimVertices) {
        if (corners.count(vertex) != 0U) rimCorners.insert(vertex);
        if (sideStarts.count(vertex) != 0U) rimSideStarts.insert(vertex);
      }
      EXPECT_FALSE(rimCorners.empty());
      EXPECT_LT(rimCorners.size(), rimVertices.size());
      EXPECT_EQ(rimSideStarts, rimCorners);
      if (reverseFaceRows) continue;
      std::cout << "FIELD_CORNER_RECEIPT case="
                << (withHardRail ? "rail" : "plain")
                << " corners=" << corners.size()
                << " passThroughRimNodes=" << rimVertices.size()
                << " sideStarts=" << sideStarts.size()
                << " rimSideStarts=" << rimSideStarts.size() << "\n";
    }
  }
}

// A field corner is a stop in the factory, including at a pass-through rim
// vertex. Existing field corners do not change the existing chain partition.
TEST(SurfaceCellAuthorityContractCutover,
     ChainedInputStopsAtBoundaryFieldCorners) {
  for (const bool reverseFaceRows : {false, true}) {
    SCOPED_TRACE(reverseFaceRows ? "reversed" : "forward");
    const auto fixture = build_rectangular_hard_rail_phase_front(reverseFaceRows);
    ASSERT_TRUE(fixture.topologyPlan.has_value());
    ASSERT_TRUE(fixture.fieldNetwork.has_value());
    ASSERT_TRUE(fixture.atlas.has_value());
    const auto &topology = *fixture.topologyPlan;
    Eigen::MatrixXd faceAxisX;
    Eigen::MatrixXd faceAxisY;
    directional::geometry::cross_field_axes(fixture.crossField, faceAxisX,
                                            faceAxisY);
    const auto corners =
        directional::geometry::derive_boundary_field_corner_vertices(
            fixture.mesh.V, fixture.mesh.F, faceAxisX, faceAxisY,
            &*fixture.atlas);
    const auto input =
        [&](const std::vector<directional::authority::SourceVertexId> &stops) {
          return directional::geometry::make_chained_global_conformity_baseline_input(
              fixture.mesh.V, fixture.targetSize, topology,
              *fixture.fieldNetwork, fixture.featureCurves, stops);
        };
    const auto original = input({});
    const auto derived = input(corners);
    ASSERT_TRUE(original.has_value());
    ASSERT_TRUE(derived.has_value());
    ASSERT_EQ(4U, original->chains.size());
    EXPECT_EQ(original->chains, derived->chains);
    EXPECT_EQ(original->spans.size(), derived->spans.size());

    const auto sourceVertex = [&](const int index) {
      return directional::authority::SourceVertexId::from_index(
                 index, static_cast<std::size_t>(fixture.mesh.V.rows()))
          .value();
    };
    // Vertex 3 is on a side interior, not an existing chain stop.
    const auto split = input({sourceVertex(3)});
    const auto duplicate = input({sourceVertex(3), sourceVertex(3)});
    ASSERT_TRUE(split.has_value());
    ASSERT_TRUE(duplicate.has_value());
    EXPECT_EQ(3U, split->chains.size());
    EXPECT_EQ(original->spans.size() + 1U, split->spans.size());
    EXPECT_EQ(split->chains, duplicate->chains);
    EXPECT_EQ(split->spans.size(), duplicate->spans.size());
    const auto built =
        directional::geometry::build_global_conformity_baseline(topology, *split);
    ASSERT_TRUE(built);
    EXPECT_TRUE(directional::geometry::validate_global_conformity_baseline(
        topology, *split, built.value()));
  }
}

TEST(SurfaceCellAuthorityContractCutover,
     FixedConformityPlanTargetPerturbationPreservesSharedBoundaryIntervals) {
  const auto fixture = build_rectangular_hard_rail_phase_front();
  const auto provenance = directional::pipeline::hard_rail_source_provenance_from_rails(
      fixture.rails, static_cast<std::size_t>(fixture.mesh.V.rows()));
  ASSERT_TRUE(provenance.has_value());
  const auto fine = build_fixed_plan_rectangular_hard_rail_network(
      fixture, 0.5, &provenance->terminalContacts, nullptr,
      &provenance->closedChains);
  const auto coarse = build_fixed_plan_rectangular_hard_rail_network(
      fixture, 2.0, &provenance->terminalContacts, nullptr,
      &provenance->closedChains);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            fine.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             fine.phaseFront.rejection_reason())
      << hard_rail_first_failure_detail(fine);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            coarse.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             coarse.phaseFront.rejection_reason())
      << hard_rail_first_failure_detail(coarse);
  ASSERT_TRUE(fine.phaseFront.product().conformityPlanReceipt().has_value());
  ASSERT_TRUE(coarse.phaseFront.product().conformityPlanReceipt().has_value());
  EXPECT_EQ(fine.phaseFront.product().conformityPlanReceipt(),
            coarse.phaseFront.product().conformityPlanReceipt());
  const auto fineIntervals = shared_boundary_intervals(fine.phaseFront.product());
  const auto coarseIntervals =
      shared_boundary_intervals(coarse.phaseFront.product());
  ASSERT_FALSE(fineIntervals.empty());
  EXPECT_EQ(fineIntervals, coarseIntervals)
      << "fixed accepted A3 authority must dominate A4 target/grid perturbation";
}

// RA-43.2 / RA-46.5: missing producer-owned terminal incidence may not be
// silently treated as a closed rail. Probe the A4 consumer's *first* failure,
// not just the later checked-factory rejection. Runtime execution is deferred.
TEST(SurfaceCellAuthorityContractCutover,
     MissingOpenRailTerminalContactRejectsBeforeClosedRailFallback) {
  const auto fixture = build_rectangular_hard_rail_phase_front();
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition())
      << hard_rail_first_failure_detail(fixture.network);
  const auto &front = fixture.network.phaseFront.product();
  ASSERT_FALSE(front.hardRailRouteCertificates().empty());
  const auto &route = front.hardRailRouteCertificates().front();
  auto contacts = front.hardRailTerminalContacts();
  ASSERT_TRUE(contacts.contains(route.rail));
  ASSERT_FALSE(front.hardRailClosedChains().contains(route.rail))
      << "the selected produced rail must be open";
  ASSERT_EQ(1U, contacts.erase(route.rail));

  const auto rejected = build_fixed_plan_rectangular_hard_rail_network(
      fixture, 1.0, &contacts);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Rejected,
            rejected.phaseFront.disposition());
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontFailureReason::
                InvalidHardRailRouteCertificate,
            rejected.phaseFront.rejection_reason());
  const auto *failure = rejected.phaseFront.rejection();
  ASSERT_NE(failure, nullptr);
  EXPECT_EQ(directional::geometry::SurfaceHardRailRouteFailureLocus::
                EndpointAttachment,
            failure->hardRailRouteLocus);
  EXPECT_NE(std::string::npos,
            failure->hardRailRouteDiagnostic.find(
                "a2bProbeFailure=missing-terminal-or-closed-rail-provenance"))
      << failure->hardRailRouteDiagnostic;
  EXPECT_EQ(std::string::npos,
            failure->hardRailRouteDiagnostic.find(
                "a2bProbeFailure=no-exact-terminal-corner"));

  // A fabricated closed-chain record must not bypass this same first A4
  // consumer merely because the rail ID is present: it must own the exact
  // produced endpoint edge. Preserve the other valid producer inputs.
  std::vector<directional::authority::SourceVertexId> foreignVertices;
  const auto endpointEdge = route.route.oriented_steps().front().topology();
  for (int i = 0; i < fixture.mesh.V.rows() && foreignVertices.size() < 3U;
       ++i) {
    const auto vertex = directional::authority::SourceVertexId::from_index(
        i, static_cast<std::size_t>(fixture.mesh.V.rows()));
    ASSERT_TRUE(vertex.has_value());
    if (vertex.value() != endpointEdge.first() &&
        vertex.value() != endpointEdge.second())
      foreignVertices.push_back(vertex.value());
  }
  ASSERT_EQ(3U, foreignVertices.size());
  directional::geometry::SurfaceHardRailClosedChains unrelatedClosed;
  unrelatedClosed.emplace(route.rail,
      directional::geometry::SurfaceHardRailClosedChain{
          front.hardRailTerminalContacts().at(route.rail).component,
          foreignVertices});
  const auto forged = build_fixed_plan_rectangular_hard_rail_network(
      fixture, 1.0, &contacts, nullptr, &unrelatedClosed);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Rejected,
            forged.phaseFront.disposition());
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontFailureReason::
                InvalidHardRailRouteCertificate,
            forged.phaseFront.rejection_reason());
  const auto *forgedFailure = forged.phaseFront.rejection();
  ASSERT_NE(forgedFailure, nullptr);
  EXPECT_EQ(directional::geometry::SurfaceHardRailRouteFailureLocus::
                EndpointAttachment,
            forgedFailure->hardRailRouteLocus);
  EXPECT_NE(std::string::npos,
            forgedFailure->hardRailRouteDiagnostic.find(
                "a2bProbeFailure=closed-rail-endpoint-edge-not-owned"))
      << forgedFailure->hardRailRouteDiagnostic;

  // A stronger forgery owns the actual endpoint carrier but appends two
  // source edges that the A1 producer did not publish as hard features.
  // Reject at this A4 consumer, not only in the checked A4 product factory.
  std::optional<directional::authority::SourceVertexId> alienVertex;
  for (int i = 0; i < fixture.mesh.V.rows(); ++i) {
    const auto vertex = directional::authority::SourceVertexId::from_index(
        i, static_cast<std::size_t>(fixture.mesh.V.rows()));
    ASSERT_TRUE(vertex.has_value());
    if (vertex.value() == endpointEdge.first() ||
        vertex.value() == endpointEdge.second()) continue;
    const auto outgoing = directional::authority::SourceEdgeTopologyKey::make(
        endpointEdge.second(), vertex.value());
    const auto incoming = directional::authority::SourceEdgeTopologyKey::make(
        vertex.value(), endpointEdge.first());
    if (outgoing && incoming &&
        (!fixture.hardFeatureEdges.contains(outgoing.value()) ||
         !fixture.hardFeatureEdges.contains(incoming.value()))) {
      alienVertex = vertex.value();
      break;
    }
  }
  ASSERT_TRUE(alienVertex.has_value())
      << "the independent forged chain needs a source-valid non-hard edge";
  directional::geometry::SurfaceHardRailClosedChains partlyForeignClosed;
  partlyForeignClosed.emplace(
      route.rail, directional::geometry::SurfaceHardRailClosedChain{
                      front.hardRailTerminalContacts().at(route.rail).component,
                      {endpointEdge.first(), endpointEdge.second(),
                       *alienVertex}});
  const auto partlyForged = build_fixed_plan_rectangular_hard_rail_network(
      fixture, 1.0, &contacts, nullptr, &partlyForeignClosed);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Rejected,
            partlyForged.phaseFront.disposition());
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontFailureReason::
                InvalidHardRailRouteCertificate,
            partlyForged.phaseFront.rejection_reason());
  const auto *partlyForgedFailure = partlyForged.phaseFront.rejection();
  ASSERT_NE(partlyForgedFailure, nullptr);
  EXPECT_EQ(directional::geometry::SurfaceHardRailRouteFailureLocus::
                EndpointAttachment,
            partlyForgedFailure->hardRailRouteLocus);
  EXPECT_NE(std::string::npos,
            partlyForgedFailure->hardRailRouteDiagnostic.find(
                "a2bProbeFailure=closed-rail-chain-non-hard-edge"))
      << partlyForgedFailure->hardRailRouteDiagnostic;

  // Change only the closed-chain component. The same endpoint-owning
  // chain reaches the later non-hard-edge check above with its actual
  // component, so this must reject at the earlier source-component gate.
  auto foreignComponentClosed = partlyForeignClosed;
  auto &foreignChain = foreignComponentClosed.at(route.rail);
  foreignChain.component = foreignChain.component == 0 ? 1 : 0;
  ASSERT_TRUE(fixture.sourceAuthority.has_value());
  ASSERT_TRUE(std::any_of(
      fixture.sourceAuthority->regions().begin(),
      fixture.sourceAuthority->regions().end(),
      [&](const auto &region) {
        return static_cast<int>(region.component().index()) ==
               foreignChain.component;
      })) << "the forgery must name another real source component";
  const auto foreignComponent = build_fixed_plan_rectangular_hard_rail_network(
      fixture, 1.0, &contacts, nullptr, &foreignComponentClosed);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Rejected,
            foreignComponent.phaseFront.disposition());
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontFailureReason::
                InvalidHardRailRouteCertificate,
            foreignComponent.phaseFront.rejection_reason());
  const auto *foreignFailure = foreignComponent.phaseFront.rejection();
  ASSERT_NE(foreignFailure, nullptr);
  EXPECT_EQ(directional::geometry::SurfaceHardRailRouteFailureLocus::
                EndpointAttachment,
            foreignFailure->hardRailRouteLocus);
  EXPECT_NE(std::string::npos,
            foreignFailure->hardRailRouteDiagnostic.find(
                "a2bProbeFailure=closed-rail-component-mismatch"))
      << foreignFailure->hardRailRouteDiagnostic;
  EXPECT_EQ(std::string::npos,
            foreignFailure->hardRailRouteDiagnostic.find(
                "a2bProbeFailure=closed-rail-chain-non-hard-edge"));

  // Repeating a source vertex is not a closed source-owned cycle even when
  // the endpoint carrier itself is one of the supplied consecutive edges.
  directional::geometry::SurfaceHardRailClosedChains repeatedClosed;
  repeatedClosed.emplace(
      route.rail, directional::geometry::SurfaceHardRailClosedChain{
                      front.hardRailTerminalContacts().at(route.rail).component,
                      {endpointEdge.first(), endpointEdge.second(),
                       endpointEdge.first()}});
  const auto repeated = build_fixed_plan_rectangular_hard_rail_network(
      fixture, 1.0, &contacts, nullptr, &repeatedClosed);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Rejected,
            repeated.phaseFront.disposition());
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontFailureReason::
                InvalidHardRailRouteCertificate,
            repeated.phaseFront.rejection_reason());
  const auto *repeatedFailure = repeated.phaseFront.rejection();
  ASSERT_NE(repeatedFailure, nullptr);
  EXPECT_EQ(directional::geometry::SurfaceHardRailRouteFailureLocus::
                EndpointAttachment,
            repeatedFailure->hardRailRouteLocus);
  EXPECT_NE(std::string::npos,
            repeatedFailure->hardRailRouteDiagnostic.find(
                "a2bProbeFailure=closed-rail-chain-not-simple"))
      << repeatedFailure->hardRailRouteDiagnostic;
}

// An authentic open terminal contact cannot borrow a different real source
// component while retaining its producer-owned endpoint vertices and rail ID.
// The rejection must occur in the first A4 endpoint consumer, not in the
// downstream checked product factory. Runtime execution is deferred to TB.
TEST(SurfaceCellAuthorityContractCutover,
     ForeignOpenRailComponentRejectsAtFirstA4ConsumerPredicate) {
  const auto fixture = build_rectangular_hard_rail_phase_front();
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition())
      << hard_rail_first_failure_detail(fixture.network);
  const auto &front = fixture.network.phaseFront.product();
  ASSERT_FALSE(front.hardRailRouteCertificates().empty());
  const auto &route = front.hardRailRouteCertificates().front();
  auto contacts = front.hardRailTerminalContacts();
  auto contact = contacts.find(route.rail);
  ASSERT_NE(contact, contacts.end());
  ASSERT_TRUE(fixture.sourceAuthority.has_value());
  const int actualComponent = contact->second.component;
  ASSERT_TRUE(actualComponent == 0 || actualComponent == 1);
  contact->second.component = actualComponent == 0 ? 1 : 0;
  ASSERT_TRUE(std::any_of(
      fixture.sourceAuthority->regions().begin(),
      fixture.sourceAuthority->regions().end(), [&](const auto &region) {
        return static_cast<int>(region.component().index()) ==
               contact->second.component;
      })) << "the forged component must name a real, foreign source component";

  const auto rejected = build_fixed_plan_rectangular_hard_rail_network(
      fixture, 1.0, &contacts);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Rejected,
            rejected.phaseFront.disposition());
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontFailureReason::
                InvalidHardRailRouteCertificate,
            rejected.phaseFront.rejection_reason());
  const auto *failure = rejected.phaseFront.rejection();
  ASSERT_NE(failure, nullptr);
  EXPECT_EQ(directional::geometry::SurfaceHardRailRouteFailureLocus::
                EndpointAttachment,
            failure->hardRailRouteLocus);
  EXPECT_NE(std::string::npos,
            failure->hardRailRouteDiagnostic.find(
                "a2bProbeFailure=terminal-contact-component-mismatch"))
      << failure->hardRailRouteDiagnostic;
}

// The expected decisions are independent of the implementation's branching.
TEST(SurfaceCellAuthorityContractCutover, OpenRailRouteChainIntervalTruthTable) {
  using directional::authority::SourceVertexId;
  using directional::authority::SourceEdgeTopologyKey;
  const auto vertex = [](int i) {
    const auto id = SourceVertexId::from_index(i, 8);
    if (!id) throw std::runtime_error("Invalid open-rail test vertex");
    return id.value();
  };
  const auto t1 = vertex(1);
  const auto t4 = vertex(4);
  const auto t7 = vertex(7);
  const directional::geometry::SurfaceHardRailOpenChain chain{0, {t1, t4, t7}};
  const directional::geometry::SurfaceHardRailOpenChain shortChain{0, {t1, t4}};
  const auto check = [&](const std::vector<std::pair<int, int>> &edges,
                         std::optional<SourceVertexId> first,
                         std::optional<SourceVertexId> last,
                         const auto &railChain,
                         std::optional<SourceVertexId> firstRail = std::nullopt,
                         std::optional<SourceVertexId> lastRail = std::nullopt) {
    std::vector<SourceEdgeTopologyKey> steps;
    for (const auto [a, b] : edges)
      steps.push_back(test_source_edge_topology(a, b));
    return directional::geometry::surface_cell_tracing_detail::
        open_rail_route_interval_valid(steps, first, last, railChain,
                                       firstRail, lastRail);
  };
  EXPECT_TRUE(check({{1, 4}}, t1, std::nullopt, chain));  // T-I
  EXPECT_TRUE(check({{1, 4}}, std::nullopt, t1, chain));  // I-T (reverse)
  EXPECT_TRUE(check({{1, 4}}, std::nullopt, std::nullopt, chain)); // I-I
  EXPECT_TRUE(check({{1, 4}, {4, 7}}, t1, t7, chain)); // T-T
  EXPECT_TRUE(check({{1, 4}, {4, 7}}, std::nullopt, std::nullopt, chain));
  EXPECT_TRUE(check({{1, 4}}, t1, t4, shortChain));
  EXPECT_FALSE(check({{1, 4}, {4, 7}}, t7, t1, chain));
  EXPECT_TRUE(check({{4, 7}, {1, 4}}, std::nullopt, std::nullopt, chain));
  EXPECT_TRUE(check({{4, 7}, {1, 4}}, t7, t1, chain));
  EXPECT_FALSE(check({{4, 7}, {1, 4}}, t1, t7, chain));
  EXPECT_FALSE(check({{1, 4}, {1, 4}}, std::nullopt, std::nullopt, chain));
  EXPECT_FALSE(check({{1, 4}}, t7, std::nullopt, chain));
  EXPECT_FALSE(check({{1, 4}}, t4, std::nullopt, chain));
  EXPECT_FALSE(check({{1, 7}}, std::nullopt, std::nullopt, chain));
  EXPECT_FALSE(check({}, std::nullopt, std::nullopt, chain));
  // R endpoints must be strictly interior vertices at the route's outer ends.
  EXPECT_TRUE(check({{1, 4}}, std::nullopt, std::nullopt, chain,
                    std::nullopt, t4)); // I-R
  EXPECT_TRUE(check({{4, 7}}, std::nullopt, std::nullopt, chain,
                    t4, std::nullopt)); // R-I
  EXPECT_TRUE(check({{1, 4}}, t1, std::nullopt, chain,
                    std::nullopt, t4)); // T-R
  EXPECT_FALSE(check({{1, 4}}, std::nullopt, std::nullopt, chain,
                     std::nullopt, t1)); // R at chain terminal
  EXPECT_FALSE(check({{1, 4}}, std::nullopt, std::nullopt, chain,
                     std::nullopt, t7)); // R outside route
  EXPECT_FALSE(check({{1, 4}, {4, 7}}, std::nullopt, std::nullopt,
                     chain, t4, std::nullopt)); // R not outer endpoint
  EXPECT_FALSE(check({{1, 4}}, std::nullopt, t4, chain,
                     std::nullopt, t4)); // both T and R
  EXPECT_FALSE(check({{1, 4}}, std::nullopt, std::nullopt, shortChain,
                     std::nullopt, t4)); // no interior vertices
  const directional::geometry::SurfaceHardRailOpenChain longerChain{
      0, {vertex(0), t1, t4, t7}};
  EXPECT_TRUE(check({{1, 4}}, std::nullopt, std::nullopt, longerChain,
                    t1, t4)); // R-R
}

TEST(SurfaceCellAuthorityContractCutover,
     OpenRailInteriorVertexEligibilityTruthTable) {
  using directional::authority::SourceVertexId;
  const auto vertex = [](int i) {
    const auto id = SourceVertexId::from_index(i, 8);
    if (!id) throw std::runtime_error("Invalid open-rail test vertex");
    return id.value();
  };
  using directional::geometry::SurfaceHardRailOpenChain;
  const SurfaceHardRailOpenChain chain{0, {vertex(1), vertex(4), vertex(7)}};
  const auto edge = [](int a, int b) { return test_source_edge_topology(a, b); };
  const std::set<directional::authority::SourceEdgeTopologyKey> hard{
      edge(1, 4), edge(4, 7)};
  const auto valid = [&](int id, const SurfaceHardRailOpenChain &rail,
                         const auto &spokes) {
    return directional::geometry::surface_cell_tracing_detail::
        open_rail_interior_vertex_valid(vertex(id), rail, spokes);
  };
  EXPECT_TRUE(valid(4, chain, hard));
  EXPECT_FALSE(valid(1, chain, hard));
  EXPECT_FALSE(valid(7, chain, hard));
  EXPECT_FALSE(valid(5, chain, hard));
  auto extra = hard;
  extra.insert(edge(4, 5));
  EXPECT_FALSE(valid(4, chain, extra));
  EXPECT_FALSE(valid(4, chain, std::set<directional::authority::SourceEdgeTopologyKey>{
      edge(1, 4)}));
  EXPECT_FALSE(valid(4, SurfaceHardRailOpenChain{0, {vertex(1), vertex(4)}}, hard));
  EXPECT_FALSE(valid(4, SurfaceHardRailOpenChain{
      0, {vertex(1), vertex(4), vertex(7), vertex(4)}}, hard));
}

// An open rail may have a field-determined endpoint in the interior of
// one source carrier, but only alongside a source-attested whole-rail terminal.
// A forged terminal claim at that same interior sample must remain rejected.
TEST(SurfaceCellAuthorityContractCutover,
     ProducedOpenRailInteriorEndpointPreservesExactTerminalGuard) {
  const auto fixture = build_rectangular_hard_rail_phase_front();
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition())
      << hard_rail_first_failure_detail(fixture.network);
  const auto &front = fixture.network.phaseFront.product();
  const auto &routes = front.hardRailRouteCertificates();
  const auto candidate = std::find_if(routes.begin(), routes.end(),
      [&](const auto &route) {
        return front.hardRailTerminalContacts().contains(route.rail) &&
               route.endpoints[0].terminalVertex.has_value() &&
               !route.endpoints[1].terminalVertex.has_value() &&
               !route.endpoints[1].railVertex.has_value() &&
               route.endpoints[1].contactPaths[0].empty() &&
               route.endpoints[1].contactPaths[1].empty();
      });
  ASSERT_NE(routes.end(), candidate)
      << "real producer must witness one terminal and one interior carrier end";
  const auto contact = front.hardRailTerminalContacts().find(candidate->rail);
  ASSERT_NE(front.hardRailTerminalContacts().end(), contact);

  auto forged = routes;
  const auto index = static_cast<std::size_t>(std::distance(routes.begin(), candidate));
  const auto legitimate = *candidate->endpoints[0].terminalVertex;
  forged[index].endpoints[1].terminalVertex =
      contact->second.endpoints[0] == legitimate
          ? contact->second.endpoints[1]
          : contact->second.endpoints[0];
  const auto invalid = directional::geometry::SurfacePhaseFrontProduct::make(
      front.gridU(), front.gridV(), front.sourceTopologyRegions(),
      fixture.mesh.F, static_cast<std::size_t>(fixture.mesh.V.rows()),
      fixture.atlas ? &*fixture.atlas : nullptr,
      front.isolationSeamTransportCertificates(), front.periodicHolonomies(),
      front.boundedDiskBoundaryPhases(), front.edges(), front.events(),
      front.cells(), front.conformityPlanReceipt(), front.hardFeatureEdges(),
      front.sourceFaceBranchRotations(), front.hardRailFieldTransitions(),
      std::move(forged), front.hardRailTerminalContacts(),
      front.hardRailClosedChains(), front.hardRailOpenChains());
  const auto *error =
      std::get_if<directional::geometry::SurfacePhaseFrontProductError>(&invalid);
  ASSERT_NE(nullptr, error);
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontProductErrorCode::
                InvalidSourceAuthority, error->code);
}

// Clearing the sole legitimate terminal removes the open route's anchor.
// This is an independent factory rejection; the consumer I-I path has not
// been witnessed end-to-end and is covered by the shared helper above.
TEST(SurfaceCellAuthorityContractCutover,
     CheckedFactoryRejectsOpenRailWithClearedTerminalAnchor) {
  const auto fixture = build_rectangular_hard_rail_phase_front();
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition())
      << hard_rail_first_failure_detail(fixture.network);
  const auto &front = fixture.network.phaseFront.product();
  const auto &routes = front.hardRailRouteCertificates();
  const auto candidate = std::find_if(routes.begin(), routes.end(),
      [&](const auto &route) {
        return front.hardRailTerminalContacts().contains(route.rail) &&
               route.endpoints[0].terminalVertex.has_value() &&
               !route.endpoints[1].terminalVertex.has_value();
      });
  ASSERT_NE(routes.end(), candidate);
  auto forged = routes;
  const auto index = static_cast<std::size_t>(
      std::distance(routes.begin(), candidate));
  forged[index].endpoints[0].terminalVertex.reset();
  const auto invalid = directional::geometry::SurfacePhaseFrontProduct::make(
      front.gridU(), front.gridV(), front.sourceTopologyRegions(),
      fixture.mesh.F, static_cast<std::size_t>(fixture.mesh.V.rows()),
      fixture.atlas ? &*fixture.atlas : nullptr,
      front.isolationSeamTransportCertificates(), front.periodicHolonomies(),
      front.boundedDiskBoundaryPhases(), front.edges(), front.events(),
      front.cells(), front.conformityPlanReceipt(), front.hardFeatureEdges(),
      front.sourceFaceBranchRotations(), front.hardRailFieldTransitions(),
      std::move(forged), front.hardRailTerminalContacts(),
      front.hardRailClosedChains(), front.hardRailOpenChains());
  const auto *error =
      std::get_if<directional::geometry::SurfacePhaseFrontProductError>(&invalid);
  ASSERT_NE(nullptr, error);
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontProductErrorCode::
                InvalidSourceAuthority, error->code);
}

// The producer must publish an R endpoint anchored to a strictly internal
// source-chain vertex. The checked factory independently authenticates both
// the positive receipt and each altered endpoint tag.
TEST(SurfaceCellAuthorityContractCutover,
     ProducedOpenRailInteriorVertexEndpointRejectsForgedTags) {
  const auto fixture = build_rectangular_hard_rail_phase_front();
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition())
      << hard_rail_first_failure_detail(fixture.network);
  const auto &front = fixture.network.phaseFront.product();
  const auto &routes = front.hardRailRouteCertificates();
  const auto candidate = std::find_if(routes.begin(), routes.end(),
      [](const auto &route) {
        return std::any_of(route.endpoints.begin(), route.endpoints.end(),
            [](const auto &endpoint) { return endpoint.railVertex.has_value(); });
      });
  ASSERT_NE(routes.end(), candidate) << "real producer must emit an R endpoint";
  const auto endpointIndex = candidate->endpoints[0].railVertex ? 0U : 1U;
  const auto &endpoint = candidate->endpoints[endpointIndex];
  ASSERT_TRUE(endpoint.railVertex.has_value());
  EXPECT_FALSE(endpoint.terminalVertex.has_value());
  const auto contact = front.hardRailTerminalContacts().find(candidate->rail);
  ASSERT_NE(front.hardRailTerminalContacts().end(), contact);
  const auto vertex = *endpoint.railVertex;
  EXPECT_NE(contact->second.endpoints[0], vertex);
  EXPECT_NE(contact->second.endpoints[1], vertex);
  const auto chain = front.hardRailOpenChains().find(candidate->rail);
  ASSERT_NE(front.hardRailOpenChains().end(), chain);
  EXPECT_TRUE(directional::geometry::surface_cell_tracing_detail::
      open_rail_interior_vertex_valid(
          vertex, chain->second, front.hardFeatureEdges()));
  const auto carrier = endpoint.terminalCarrier.edge;
  ASSERT_TRUE(carrier.first() == vertex || carrier.second() == vertex);

  const auto checked = [&](const auto &candidateRoutes) {
    return directional::geometry::SurfacePhaseFrontProduct::make(
        front.gridU(), front.gridV(), front.sourceTopologyRegions(),
        fixture.mesh.F, static_cast<std::size_t>(fixture.mesh.V.rows()),
        fixture.atlas ? &*fixture.atlas : nullptr,
        front.isolationSeamTransportCertificates(), front.periodicHolonomies(),
        front.boundedDiskBoundaryPhases(), front.edges(), front.events(),
        front.cells(), front.conformityPlanReceipt(), front.hardFeatureEdges(),
        front.sourceFaceBranchRotations(), front.hardRailFieldTransitions(),
        candidateRoutes, front.hardRailTerminalContacts(),
        front.hardRailClosedChains(), front.hardRailOpenChains());
  };
  const auto valid = checked(routes);
  ASSERT_NE(nullptr,
      std::get_if<directional::geometry::SurfacePhaseFrontProduct>(&valid));

  const auto index = static_cast<std::size_t>(
      std::distance(routes.begin(), candidate));
  const auto invalid_auth = [&](const auto &forged) {
    const auto result = checked(forged);
    const auto *error = std::get_if<
        directional::geometry::SurfacePhaseFrontProductError>(&result);
    ASSERT_NE(nullptr, error);
    EXPECT_EQ(directional::geometry::SurfacePhaseFrontProductErrorCode::
                  InvalidSourceAuthority, error->code);
  };
  auto forged = routes;
  forged[index].endpoints[endpointIndex].terminalVertex = vertex;
  invalid_auth(forged);
  forged = routes;
  forged[index].endpoints[endpointIndex].railVertex.reset();
  invalid_auth(forged);
  forged = routes;
  forged[index].endpoints[endpointIndex].railVertex =
      carrier.first() == vertex ? carrier.second() : carrier.first();
  invalid_auth(forged);
}

// RA-49.2: use the actual first certified terminal vertex, not a fabricated
// second geometric match. Duplicating that typed ID causes the consumer to
// reject before the downstream checked factory can validate the contact.
TEST(SurfaceCellAuthorityContractCutover,
     DuplicateSourceTerminalContactRejectsAtFirstA4ConsumerPredicate) {
  const auto fixture = build_rectangular_hard_rail_phase_front();
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition())
      << hard_rail_first_failure_detail(fixture.network);
  const auto &front = fixture.network.phaseFront.product();
  ASSERT_FALSE(front.hardRailRouteCertificates().empty());
  const auto &firstRoute = front.hardRailRouteCertificates().front();
  ASSERT_TRUE(firstRoute.endpoints[0].terminalVertex.has_value());
  auto contacts = front.hardRailTerminalContacts();
  auto contact = contacts.find(firstRoute.rail);
  ASSERT_NE(contact, contacts.end());
  const auto vertex = *firstRoute.endpoints[0].terminalVertex;
  ASSERT_TRUE(contact->second.endpoints[0] == vertex ||
              contact->second.endpoints[1] == vertex);
  contact->second.endpoints = {vertex, vertex};

  const auto rejected = build_fixed_plan_rectangular_hard_rail_network(
      fixture, 1.0, &contacts);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Rejected,
            rejected.phaseFront.disposition());
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontFailureReason::
                InvalidHardRailRouteCertificate,
            rejected.phaseFront.rejection_reason());
  const auto *failure = rejected.phaseFront.rejection();
  ASSERT_NE(failure, nullptr);
  EXPECT_EQ(directional::geometry::SurfaceHardRailRouteFailureLocus::
                EndpointAttachment,
            failure->hardRailRouteLocus);
  EXPECT_NE(std::string::npos,
            failure->hardRailRouteDiagnostic.find(
                "a2bProbeFailure=ambiguous-terminal-contact"))
      << failure->hardRailRouteDiagnostic;
  EXPECT_EQ(std::string::npos,
            failure->hardRailRouteDiagnostic.find(
                "a2bProbeFailure=no-exact-terminal-corner"));
}

// RA-46.5: a source-valid but foreign typed terminal must be rejected by
// the consumer's exact corner predicate, before checked-factory validation.
TEST(SurfaceCellAuthorityContractCutover,
     ForeignSourceTerminalContactRejectsAtFirstA4ConsumerPredicate) {
  const auto fixture = build_rectangular_hard_rail_phase_front();
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition())
      << hard_rail_first_failure_detail(fixture.network);
  const auto &front = fixture.network.phaseFront.product();
  ASSERT_FALSE(front.hardRailRouteCertificates().empty());
  const auto &firstRoute = front.hardRailRouteCertificates().front();
  ASSERT_TRUE(firstRoute.endpoints[0].terminalVertex.has_value());
  auto contacts = front.hardRailTerminalContacts();
  auto contact = contacts.find(firstRoute.rail);
  ASSERT_NE(contact, contacts.end());
  const auto terminal = *firstRoute.endpoints[0].terminalVertex;
  ASSERT_NE(contact->second.endpoints[0], contact->second.endpoints[1]);

  std::optional<directional::authority::SourceVertexId> foreign;
  for (int i = 0; i < fixture.mesh.V.rows(); ++i) {
    const auto candidate = directional::authority::SourceVertexId::from_index(
        i, static_cast<std::size_t>(fixture.mesh.V.rows()));
    ASSERT_TRUE(candidate.has_value());
    if (candidate.value() != contact->second.endpoints[0] &&
        candidate.value() != contact->second.endpoints[1]) {
      foreign = candidate.value();
      break;
    }
  }
  ASSERT_TRUE(foreign.has_value());
  if (contact->second.endpoints[0] == terminal) {
    contact->second.endpoints[0] = *foreign;
  } else {
    ASSERT_EQ(contact->second.endpoints[1], terminal);
    contact->second.endpoints[1] = *foreign;
  }

  const auto rejected = build_fixed_plan_rectangular_hard_rail_network(
      fixture, 1.0, &contacts);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Rejected,
            rejected.phaseFront.disposition());
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontFailureReason::
                InvalidHardRailRouteCertificate,
            rejected.phaseFront.rejection_reason());
  const auto *failure = rejected.phaseFront.rejection();
  ASSERT_NE(failure, nullptr);
  EXPECT_EQ(directional::geometry::SurfaceHardRailRouteFailureLocus::
                EndpointAttachment,
            failure->hardRailRouteLocus);
  EXPECT_NE(std::string::npos,
            failure->hardRailRouteDiagnostic.find(
                "a2bProbeFailure=no-exact-terminal-corner"))
      << failure->hardRailRouteDiagnostic;
  EXPECT_EQ(std::string::npos,
            failure->hardRailRouteDiagnostic.find(
                "a2bProbeFailure=ambiguous-terminal-contact"));
}

// The foreign-source fixture of the test above, with exact representatives
// supplied. The rectangular field is the constant +x field, so every face's exact
// representative is (1,0,0), the binary64 field exactly. The probed endpoints are
// exact grid points: v1 = (1,0), and q = (1,1/4) on the hard edge 1-4, which
// left face 0 and right face 3 share. The first front edge runs v1 to q in the
// left region, so its endpoints are admissible in face 0 only. The second runs q
// to v1 in the right region: q is admissible in face 3 only, and v1 in faces 2
// and 3. The rejection must be unchanged, and no floating inverse may run.
TEST(SurfaceCellAuthorityContractCutover,
     ForeignSourceTerminalProbeLocatesExactlyWithExactRepresentatives) {
  const auto fixture = build_rectangular_hard_rail_phase_front();
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition())
      << hard_rail_first_failure_detail(fixture.network);
  const auto &front = fixture.network.phaseFront.product();
  ASSERT_FALSE(front.hardRailRouteCertificates().empty());
  const auto &firstRoute = front.hardRailRouteCertificates().front();
  ASSERT_TRUE(firstRoute.endpoints[0].terminalVertex.has_value());
  auto contacts = front.hardRailTerminalContacts();
  auto contact = contacts.find(firstRoute.rail);
  ASSERT_NE(contact, contacts.end());
  const auto terminal = *firstRoute.endpoints[0].terminalVertex;
  ASSERT_NE(contact->second.endpoints[0], contact->second.endpoints[1]);

  std::optional<directional::authority::SourceVertexId> foreign;
  for (int i = 0; i < fixture.mesh.V.rows(); ++i) {
    const auto candidate = directional::authority::SourceVertexId::from_index(
        i, static_cast<std::size_t>(fixture.mesh.V.rows()));
    ASSERT_TRUE(candidate.has_value());
    if (candidate.value() != contact->second.endpoints[0] &&
        candidate.value() != contact->second.endpoints[1]) {
      foreign = candidate.value();
      break;
    }
  }
  ASSERT_TRUE(foreign.has_value());
  if (contact->second.endpoints[0] == terminal) {
    contact->second.endpoints[0] = *foreign;
  } else {
    ASSERT_EQ(contact->second.endpoints[1], terminal);
    contact->second.endpoints[1] = *foreign;
  }

  // The raw route publishes representatives into the fixture, so the legacy run
  // takes a copy with them cleared: that is the no-representatives input.
  auto withoutReps = fixture;
  withoutReps.crossField.exactFaceRepresentatives.clear();
  withoutReps.crossField.exactFaceRepresentativesComputed = false;
  std::optional<directional::geometry::SurfaceHardRailRouteFailureLocus> legacyLocus;
  std::uint64_t legacyFloatingSolves = 0;
  {
    directional::FloatingSolveCountScope legacyScope;
    const auto legacy = build_fixed_plan_rectangular_hard_rail_network(
        withoutReps, 1.0, &contacts);
    legacyFloatingSolves =
        legacyScope.count(directional::FloatingSolveSite::face_barycentric_inverse);
    ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Rejected,
              legacy.phaseFront.disposition());
    ASSERT_NE(legacy.phaseFront.rejection(), nullptr);
    legacyLocus = legacy.phaseFront.rejection()->hardRailRouteLocus;
  }
  // Without representatives the probe keeps the floating inverse, so the count
  // above is a real signal for the exact run below.
  EXPECT_GT(legacyFloatingSolves, 0U);

  auto withReps = fixture;
  withReps.crossField.exactFaceRepresentatives.assign(
      static_cast<std::size_t>(fixture.mesh.F.rows()),
      std::array<ENumber, 3>{ENumber(EInt(1)), ENumber(EInt(0)), ENumber(EInt(0))});
  withReps.crossField.exactFaceRepresentativesComputed = true;
  directional::FloatingSolveCountScope exactScope;
  const auto exact = build_fixed_plan_rectangular_hard_rail_network(
      withReps, 1.0, &contacts);
  EXPECT_EQ(0U, exactScope.count(directional::FloatingSolveSite::face_barycentric_inverse));

  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Rejected,
            exact.phaseFront.disposition());
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontFailureReason::
                InvalidHardRailRouteCertificate,
            exact.phaseFront.rejection_reason());
  const auto *failure = exact.phaseFront.rejection();
  ASSERT_NE(failure, nullptr);
  EXPECT_EQ(legacyLocus, failure->hardRailRouteLocus);
  EXPECT_EQ(directional::geometry::SurfaceHardRailRouteFailureLocus::
                EndpointAttachment,
            failure->hardRailRouteLocus);

  const auto has_evidence_token = [&](const std::string &token) {
    std::istringstream stream(failure->hardRailRouteDiagnostic);
    std::string item;
    while (std::getline(stream, item, ';')) {
      if (item == token) return true;
    }
    return false;
  };
  EXPECT_TRUE(has_evidence_token("a2bProbeFailure=no-exact-terminal-corner"))
      << failure->hardRailRouteDiagnostic;
  EXPECT_FALSE(has_evidence_token("a2bProbeFailure=ambiguous-terminal-contact"));
  EXPECT_TRUE(has_evidence_token("a2bProbeFirstFromAdmissibleFaces=0"))
      << failure->hardRailRouteDiagnostic;
  EXPECT_TRUE(has_evidence_token("a2bProbeFirstToAdmissibleFaces=0"))
      << failure->hardRailRouteDiagnostic;
  EXPECT_TRUE(has_evidence_token("a2bProbeSecondFromAdmissibleFaces=3"))
      << failure->hardRailRouteDiagnostic;
  EXPECT_TRUE(has_evidence_token("a2bProbeSecondToAdmissibleFaces=2,3"))
      << failure->hardRailRouteDiagnostic;
}

// RA-169 C1: a hard-feature edge outside every published rail chain is a
// torn A2b set. Network ingress rejects it before any A4 consumer reads it;
// the same full provenance without the orphan still produces.
TEST(SurfaceCellAuthorityContractCutover,
     OrphanHardFeatureEdgeRejectsBeforeA4Consumer) {
  const auto fixture = build_rectangular_hard_rail_phase_front();
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition())
      << hard_rail_first_failure_detail(fixture.network);
  const auto &front = fixture.network.phaseFront.product();
  ASSERT_FALSE(front.hardRailOpenChains().empty());
  std::optional<directional::authority::SourceEdgeTopologyKey> orphan;
  for (const auto &route : front.hardRailRouteCertificates()) {
    for (const auto &endpoint : route.endpoints) {
      for (const auto &path : endpoint.contactPaths) {
        if (!path.empty() && !orphan.has_value()) orphan = path.front().edge;
      }
    }
  }
  ASSERT_TRUE(orphan.has_value())
      << "the witness requires a produced non-hard terminal A3 step";
  auto torn = fixture.hardFeatureEdges;
  ASSERT_TRUE(torn.insert(*orphan).second)
      << "the selected source-star step must originally be non-hard";
  auto contacts = front.hardRailTerminalContacts();

  const auto accepted =
      build_fixed_plan_rectangular_hard_rail_network(fixture, 1.0, &contacts);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            accepted.phaseFront.disposition())
      << hard_rail_first_failure_detail(accepted);

  const auto rejected = build_fixed_plan_rectangular_hard_rail_network(
      fixture, 1.0, &contacts, &torn);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Rejected,
            rejected.phaseFront.disposition());
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontFailureReason::
                InvalidFrontBoundaryAuthority,
            rejected.phaseFront.rejection_reason());
  const auto *failure = rejected.phaseFront.rejection();
  ASSERT_NE(failure, nullptr);
  std::ostringstream expected;
  expected << "firstPredicate=orphan-hard-feature-edge;edge="
           << orphan->first().index() << ',' << orphan->second().index();
  EXPECT_EQ(expected.str(), failure->hardRailRouteDiagnostic);
}

TEST(SurfaceCellAuthorityContractCutover,
     ExactSharedBoundaryIntervalRejectsMissingOrTamperedIdentityWithoutFallback) {
  const auto fixture = build_rectangular_hard_rail_phase_front();
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             fixture.network.phaseFront.rejection_reason())
      << hard_rail_first_failure_detail(fixture.network);
  const auto &product = fixture.network.phaseFront.product();
  const auto pairs = hard_rail_phase_front_pairs(product);
  ASSERT_GE(pairs.size(), 2U);
  ASSERT_TRUE(product.conformityPlanReceipt().has_value());
  // First prove that the checked A4 factory accepts the complete, unmodified
  // produced authority; otherwise the negative can fail for missing A2b/A3
  // provenance before reaching shared-boundary interval validation.
  const auto reconstructed =
      rebuild_phase_front_with_edges(product, product.edges(), fixture);
  ASSERT_EQ(product.edges().size(), reconstructed.edges().size());

  auto missingEdges = product.edges();
  missingEdges[static_cast<std::size_t>(pairs.front().first)]
      .sharedBoundaryInterval.reset();
  auto missing = directional::geometry::SurfacePhaseFrontProduct::make(
      product.gridU(), product.gridV(), product.sourceTopologyRegions(),
      fixture.mesh.F, static_cast<std::size_t>(fixture.mesh.V.rows()),
      fixture.atlas ? &*fixture.atlas : nullptr,
      product.isolationSeamTransportCertificates(), product.periodicHolonomies(),
      product.boundedDiskBoundaryPhases(), std::move(missingEdges),
      product.events(), product.cells(), product.conformityPlanReceipt(),
      product.hardFeatureEdges(), product.sourceFaceBranchRotations(),
      product.hardRailFieldTransitions(), product.hardRailRouteCertificates(),
      product.hardRailTerminalContacts(), product.hardRailClosedChains(), product.hardRailOpenChains());
  const auto *missingError =
      std::get_if<directional::geometry::SurfacePhaseFrontProductError>(&missing);
  ASSERT_NE(nullptr, missingError);
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontProductErrorCode::
                InvalidSharedBoundaryInterval,
            missingError->code);

  auto tamperedEdges = product.edges();
  auto &tampered =
      tamperedEdges[static_cast<std::size_t>(pairs.front().first)];
  const auto &foreign = product.edges()[static_cast<std::size_t>(
      pairs.back().first)];
  ASSERT_TRUE(tampered.sharedBoundaryInterval.has_value());
  ASSERT_TRUE(foreign.sharedBoundaryInterval.has_value());
  tampered.sharedBoundaryInterval->span = foreign.sharedBoundaryInterval->span;
  auto tamperedProduct = directional::geometry::SurfacePhaseFrontProduct::make(
      product.gridU(), product.gridV(), product.sourceTopologyRegions(),
      fixture.mesh.F, static_cast<std::size_t>(fixture.mesh.V.rows()),
      fixture.atlas ? &*fixture.atlas : nullptr,
      product.isolationSeamTransportCertificates(), product.periodicHolonomies(),
      product.boundedDiskBoundaryPhases(), std::move(tamperedEdges),
      product.events(), product.cells(), product.conformityPlanReceipt(),
      product.hardFeatureEdges(), product.sourceFaceBranchRotations(),
      product.hardRailFieldTransitions(), product.hardRailRouteCertificates(),
      product.hardRailTerminalContacts(), product.hardRailClosedChains(), product.hardRailOpenChains());
  const auto *tamperedError =
      std::get_if<directional::geometry::SurfacePhaseFrontProductError>(
          &tamperedProduct);
  ASSERT_NE(nullptr, tamperedError);
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontProductErrorCode::
                InvalidSharedBoundaryInterval,
            tamperedError->code)
      << "unchanged floating geometry must not restore shared-boundary identity";
}

TEST(SurfaceCellAuthorityContractCutover,
     A3SharedBoundaryCutoverPreservesA4LocalFamilyAndAdvanceSign) {
  const auto fixture = build_rectangular_hard_rail_phase_front();
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             fixture.network.phaseFront.rejection_reason())
      << hard_rail_first_failure_detail(fixture.network);
  const auto &product = fixture.network.phaseFront.product();
  ASSERT_TRUE(product.conformityPlanReceipt().has_value());
  const auto pairs = hard_rail_phase_front_pairs(product);
  ASSERT_FALSE(pairs.empty());
  for (const auto &[firstIndex, secondIndex] : pairs) {
    const auto &first = product.edges()[static_cast<std::size_t>(firstIndex)];
    const auto &second = product.edges()[static_cast<std::size_t>(secondIndex)];
    ASSERT_TRUE(first.sharedBoundaryInterval.has_value());
    ASSERT_TRUE(second.sharedBoundaryInterval.has_value());
    EXPECT_EQ(first.sharedBoundaryInterval->span,
              second.sharedBoundaryInterval->span);
    EXPECT_EQ(first.sharedBoundaryInterval->firstOrdinal,
              second.sharedBoundaryInterval->secondOrdinal);
    EXPECT_EQ(first.sharedBoundaryInterval->secondOrdinal,
              second.sharedBoundaryInterval->firstOrdinal);
    EXPECT_NE(first.sharedBoundaryInterval->orientation,
              second.sharedBoundaryInterval->orientation);
    EXPECT_EQ(first.family, second.family);
    EXPECT_NE(first.advanceSign, second.advanceSign);
  }
}

TEST(SurfaceCellAuthorityContractCutover,
     AuthoritativePhaseFrontPublishesCanonicalSourceChartsBeforeMaterialization) {
  const auto fixture = build_rectangular_hard_rail_phase_front();
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             fixture.network.phaseFront.rejection_reason())
      << hard_rail_first_failure_detail(fixture.network);
  const auto &product = fixture.network.phaseFront.product();
  directional::geometry::SourceChartTransitionGraph chartGraph(
      &fixture.mesh.F, &product.sourceTopologyRegions(),
      fixture.hardFeatureEdges);
  ASSERT_TRUE(chartGraph.available());

  std::set<directional::authority::FieldChartId> canonicalChartIds;
  for (const auto &cell : product.cells()) {
    for (int corner = 0; corner < 4; ++corner) {
      const int sourceFace = cell.corners[static_cast<std::size_t>(corner)].face;
      const auto canonicalChart = chartGraph.chart(sourceFace);
      ASSERT_TRUE(canonicalChart.has_value());
      ASSERT_TRUE(cell.lattice[static_cast<std::size_t>(corner)]
                      .sourceChart.has_value());
      EXPECT_EQ(cell.lattice[static_cast<std::size_t>(corner)].sourceChart.value(),
                canonicalChart->chart)
          << "authoritative regional production must publish the canonical "
             "full-source chart identity before materialization";
      canonicalChartIds.insert(canonicalChart->chart);
    }
  }
  EXPECT_GE(canonicalChartIds.size(), 4U)
      << "the disconnected two-component HardRail fixture must expose multiple "
         "canonical full-source chart identities, not one region-local ordinal";

  const auto pairs = hard_rail_phase_front_pairs(product);
  ASSERT_FALSE(pairs.empty());
  bool sawSeparatedCanonicalHardRailCharts = false;
  for (const auto &[firstIndex, secondIndex] : pairs) {
    const auto &first = product.edges()[static_cast<std::size_t>(firstIndex)];
    const auto &second = product.edges()[static_cast<std::size_t>(secondIndex)];
    ASSERT_TRUE(first.fromLattice.sourceChart.has_value());
    ASSERT_TRUE(second.toLattice.sourceChart.has_value());
    const auto firstCanonical = chartGraph.chart(first.from.face);
    const auto secondCanonical = chartGraph.chart(second.to.face);
    ASSERT_TRUE(firstCanonical.has_value());
    ASSERT_TRUE(secondCanonical.has_value());
    EXPECT_EQ(first.fromLattice.sourceChart.value(), firstCanonical->chart);
    EXPECT_EQ(second.toLattice.sourceChart.value(), secondCanonical->chart);
    if (first.fromLattice.sourceChart.value() !=
        second.toLattice.sourceChart.value()) {
      sawSeparatedCanonicalHardRailCharts = true;
    }
  }
  EXPECT_TRUE(sawSeparatedCanonicalHardRailCharts)
      << "HardRail-separated regional copies must not collide at local chart ordinal zero";
}

TEST(SurfaceCellAuthorityContractCutover,
     AuthoritativePhaseFrontClosureProjectsAndValidatesBeforeOptimizer) {
  const auto fixture = build_rectangular_hard_rail_phase_front();
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             fixture.network.phaseFront.rejection_reason())
      << hard_rail_first_failure_detail(fixture.network);
  const auto &product = fixture.network.phaseFront.product();
  auto materialized = directional::pipeline::build_authoritative_phase_front_mesh(
      fixture.mesh.V, fixture.mesh.F, product);
  ASSERT_TRUE(materialized.success) << materialized.failure;

  std::string ownershipFailure;
  ASSERT_TRUE(directional::geometry::pure_quad_detail::
                  validate_materialized_completion_domain_ownership(
                      materialized.mesh, fixture.mesh.F,
                      &product.sourceTopologyRegions(), &fixture.hardFeatureEdges,
                      ownershipFailure))
      << ownershipFailure;

  std::vector<directional::validation::SourceVertexChartAuthority>
      projectedAuthority;
  ASSERT_TRUE(directional::pipeline::project_surface_cell_vertex_chart_authority(
      materialized.mesh.vertexLineage,
      static_cast<int>(materialized.mesh.vertexLineage.size()),
      fixture.railCount, projectedAuthority));
  ASSERT_EQ(materialized.mesh.vertexLineage.size(), projectedAuthority.size());

  directional::geometry::SourceChartTransitionGraph chartGraph(
      &fixture.mesh.F, &product.sourceTopologyRegions(),
      fixture.hardFeatureEdges);
  ASSERT_TRUE(chartGraph.available());
  std::map<directional::validation::SourceHardRailChartEquivalence, int>
      ownersByRelation;
  bool sawHardRailOwner = false;
  for (std::size_t row = 0; row < projectedAuthority.size(); ++row) {
    const auto &authority = projectedAuthority[row];
    if (authority.hardRailEquivalences.empty()) {
      continue;
    }
    sawHardRailOwner = true;
    std::set<int> chartComponents;
    for (const auto &chart : authority.sourceCharts) {
      const int component = chartGraph.chart_component(chart);
      ASSERT_GE(component, 0);
      chartComponents.insert(component);
    }
    EXPECT_GE(chartComponents.size(), 2U)
        << "each HardRail owner must expose both certified separated chart components";
    EXPECT_GE(materialized.mesh.vertexLineage[row].sourceTopologyRegions.size(),
              2U)
        << "each HardRail owner must expose both certified topology regions";
    EXPECT_EQ(1U,
              materialized.mesh.vertexLineage[row].sourceIsolationSheets.size())
        << "HardRail chart closure must not broaden isolation-sheet authority";
    for (const auto &relation : authority.hardRailEquivalences) {
      ++ownersByRelation[relation];
    }
  }
  ASSERT_TRUE(sawHardRailOwner);
  ASSERT_FALSE(ownersByRelation.empty());
  for (const auto &[relation, ownerCount] : ownersByRelation) {
    (void)relation;
    EXPECT_EQ(2, ownerCount)
        << "each projected HardRail relation must have exactly two output owners";
  }

  const Eigen::MatrixXi outputQuads =
      pure_quad_mesh_quads_matrix(materialized.mesh);
  directional::validation::SourceAuthoritativeMeshValidatorOptions
      validationOptions;
  validationOptions.sourceVertices = &fixture.mesh.V;
  validationOptions.sourceFaces = &fixture.mesh.F;
  validationOptions.sourceAuthority = &product.sourceTopologyRegions();
  validationOptions.vertexProvenance = &materialized.mesh.vertexProvenance;
  validationOptions.vertexChartAuthority = &projectedAuthority;
  validationOptions.sourceHardFeatureEdges = fixture.hardFeatureEdges;
  validationOptions.authoritativeBoundaryLoops = materialized.mesh.boundaryLoops;
  validationOptions.requireBoundaryAuthority = true;
  validationOptions.requireFeatureRailAuthority = false;
  validationOptions.requireLocalSheetCompatibility = true;
  const auto validation =
      directional::validation::validate_source_authoritative_surface_mesh(
          materialized.mesh.vertexPositions, outputQuads, validationOptions);
  EXPECT_TRUE(validation.accepted);
  EXPECT_TRUE(validation.localSheetCompatibilityPassed)
      << "materializer-to-validator HardRail authority must close before optimizer execution";
}

TEST(SurfaceCellAuthorityContractCutover,
     AuthoritativePhaseFrontClosureRejectsIncompleteOrForeignAuthority) {
  const auto fixture = build_rectangular_hard_rail_phase_front();
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             fixture.network.phaseFront.rejection_reason())
      << hard_rail_first_failure_detail(fixture.network);
  const auto &product = fixture.network.phaseFront.product();
  auto materialized = directional::pipeline::build_authoritative_phase_front_mesh(
      fixture.mesh.V, fixture.mesh.F, product);
  ASSERT_TRUE(materialized.success) << materialized.failure;

  std::string ownershipFailure;
  ASSERT_TRUE(directional::geometry::pure_quad_detail::
                  validate_materialized_completion_domain_ownership(
                      materialized.mesh, fixture.mesh.F,
                      &product.sourceTopologyRegions(), &fixture.hardFeatureEdges,
                      ownershipFailure))
      << ownershipFailure;
  std::vector<directional::validation::SourceVertexChartAuthority>
      projectedAuthority;
  ASSERT_TRUE(directional::pipeline::project_surface_cell_vertex_chart_authority(
      materialized.mesh.vertexLineage,
      static_cast<int>(materialized.mesh.vertexLineage.size()),
      fixture.railCount, projectedAuthority));
  const Eigen::MatrixXi outputQuads =
      pure_quad_mesh_quads_matrix(materialized.mesh);
  directional::geometry::SourceChartTransitionGraph chartGraph(
      &fixture.mesh.F, &product.sourceTopologyRegions(),
      fixture.hardFeatureEdges);
  ASSERT_TRUE(chartGraph.available());

  const auto validate = [&](const auto &authority) {
    directional::validation::SourceAuthoritativeMeshValidatorOptions options;
    options.sourceVertices = &fixture.mesh.V;
    options.sourceFaces = &fixture.mesh.F;
    options.sourceAuthority = &product.sourceTopologyRegions();
    options.vertexProvenance = &materialized.mesh.vertexProvenance;
    options.vertexChartAuthority = &authority;
    options.sourceHardFeatureEdges = fixture.hardFeatureEdges;
    options.authoritativeBoundaryLoops = materialized.mesh.boundaryLoops;
    options.requireBoundaryAuthority = true;
    options.requireFeatureRailAuthority = false;
    options.requireLocalSheetCompatibility = true;
    return directional::validation::validate_source_authoritative_surface_mesh(
        materialized.mesh.vertexPositions, outputQuads, options);
  };

  const auto baseline = validate(projectedAuthority);
  ASSERT_TRUE(baseline.accepted);
  ASSERT_TRUE(baseline.localSheetCompatibilityPassed);

  for (int mutationCase = 0; mutationCase < 5; ++mutationCase) {
    auto mutatedAuthority = projectedAuthority;
    bool mutated = false;
    for (std::size_t row = 0; row < mutatedAuthority.size() && !mutated; ++row) {
      auto &authority = mutatedAuthority[row];
      if (authority.hardRailEquivalences.empty()) {
        continue;
      }
      if (mutationCase == 0) {
        const auto pointChart =
            chartGraph.chart(materialized.mesh.vertexProvenance[row].face);
        if (!pointChart.has_value()) {
          continue;
        }
        const int pointChartComponent =
            chartGraph.chart_component(pointChart.value());
        const std::size_t before = authority.sourceCharts.size();
        authority.sourceCharts.erase(
            std::remove_if(authority.sourceCharts.begin(),
                           authority.sourceCharts.end(), [&](const auto &chart) {
                             return chartGraph.chart_component(chart) !=
                                    pointChartComponent;
                           }),
            authority.sourceCharts.end());
        mutated = authority.sourceCharts.size() < before;
      } else if (mutationCase == 1) {
        authority.hardRailEquivalences.front().rail.reset();
        mutated = true;
      } else if (mutationCase == 2) {
        const auto targetRail = authority.hardRailEquivalences.front().rail;
        for (const auto &candidateAuthority : projectedAuthority) {
          for (const auto &candidate : candidateAuthority.hardRailEquivalences) {
            if (candidate.rail.has_value() && targetRail.has_value() &&
                candidate.rail != targetRail &&
                candidate.route != authority.hardRailEquivalences.front().route) {
              authority.hardRailEquivalences.front().route = candidate.route;
              mutated = true;
              break;
            }
          }
          if (mutated) break;
        }
      } else if (mutationCase == 3) {
        const auto target = authority.hardRailEquivalences.front();
        authority.hardRailEquivalences.erase(
            std::remove(authority.hardRailEquivalences.begin(),
                        authority.hardRailEquivalences.end(), target),
            authority.hardRailEquivalences.end());
        mutated = true;
      } else {
        const auto pointChart =
            chartGraph.chart(materialized.mesh.vertexProvenance[row].face);
        if (!pointChart.has_value()) {
          continue;
        }
        const auto pointComponent =
            chartGraph.source_component(pointChart.value());
        if (!pointComponent.has_value()) {
          continue;
        }
        for (int face = 0; face < fixture.mesh.F.rows(); ++face) {
          const auto candidate = chartGraph.chart(face);
          if (!candidate.has_value()) continue;
          const auto candidateComponent =
              chartGraph.source_component(candidate.value());
          if (!candidateComponent.has_value() ||
              candidateComponent.value() == pointComponent.value()) {
            continue;
          }
          authority.sourceCharts.push_back(candidate.value());
          std::sort(authority.sourceCharts.begin(), authority.sourceCharts.end());
          authority.sourceCharts.erase(
              std::unique(authority.sourceCharts.begin(),
                          authority.sourceCharts.end()),
              authority.sourceCharts.end());
          mutated = true;
          break;
        }
      }
    }

    ASSERT_TRUE(mutated)
        << "direct strict HardRail negative must mutate for case "
        << mutationCase << "; mutated=false is non-evidence";
    const auto rejected = validate(mutatedAuthority);
    EXPECT_FALSE(rejected.accepted) << "mutation case " << mutationCase;
    EXPECT_FALSE(rejected.localSheetCompatibilityPassed)
        << "mutation case " << mutationCase;
    EXPECT_TRUE(has_code(rejected, MeshValidationFailureCode::LocalSheetMismatch))
        << "mutation case " << mutationCase;
  }
}

TEST(SurfaceCellAuthorityContractCutover,
     RectangularInternalHardFeatureProducesAuthoritativePhaseFrontPerComponent) {
  const directional::TriMesh mesh =
      make_disconnected_rectangular_feature_pair_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  add_rectangular_midline_hard_feature(options, 0);
  add_rectangular_midline_hard_feature(options, 1);
  options.parallelizeComponents = true;
  options.maxComponentThreads = 2;
  options.lengthRatio = 0.2;

  std::array<bool, 2> inspected{{false, false}};
  std::array<bool, 2> produced{{false, false}};
  std::array<std::size_t, 2> regionCounts{{0U, 0U}};
  std::array<std::size_t, 2> sheetCounts{{0U, 0U}};
  const auto result = directional::pipeline::remesh_pipeline_detail::
      remesh_surface_cell_components_from_cross_field_counterfactual(
          mesh.V, mesh.F, crossField, options,
          [&](const std::size_t componentIndex,
              directional::pipeline::RemeshResult &componentResult,
              directional::pipeline::remesh_pipeline_detail::
                  SurfaceCellComponentStageProducts &) {
            if (componentIndex >= inspected.size()) return;
            inspected[componentIndex] = true;
            produced[componentIndex] =
                componentResult.diagnostics.
                    surfaceCellAuthoritativeProducerDisposition == "Produced";
            regionCounts[componentIndex] =
                componentResult.diagnostics.surfaceCellTopologyRegionCount;
            const auto &sheetLabels =
                componentResult.surfaceCellContext.productSnapshots.sourceSurfaceLabels.localSheetByFace;
            sheetCounts[componentIndex] =
                std::set<int>(sheetLabels.begin(), sheetLabels.end()).size();
          });

  EXPECT_TRUE(inspected[0]);
  EXPECT_TRUE(inspected[1]);
  EXPECT_TRUE(produced[0]);
  EXPECT_TRUE(produced[1]);
  EXPECT_EQ(2U, regionCounts[0]);
  EXPECT_EQ(2U, regionCounts[1]);
  EXPECT_EQ(1U, sheetCounts[0])
      << "hard-feature topology separation must not create an isolation sheet";
  EXPECT_EQ(1U, sheetCounts[1])
      << "hard-feature topology separation must not create an isolation sheet";
  ASSERT_TRUE(result.is_produced())
      << result.diagnostics.terminalFailureCode << ':'
      << result.diagnostics.terminalFailureStage << ':'
      << result.diagnostics.surfaceCellFirstInvalidProducerReason;
  ASSERT_TRUE(result.surfaceCellContext.productSnapshots.sourceTopologyRegions.has_value());
  const auto &sourceAuthority =
      result.surfaceCellContext.productSnapshots.sourceTopologyRegions.value();
  const std::set<directional::authority::SourceEdgeTopologyKey> hardFeatureEdges = {
      test_source_edge_topology(1, 4),
      test_source_edge_topology(4, 7),
      test_source_edge_topology(10, 13),
      test_source_edge_topology(13, 16)};
  directional::geometry::SourceChartTransitionGraph chartGraph(
      &mesh.F, &sourceAuthority, hardFeatureEdges);
  directional::geometry::SurfacePointSourceSupportResolver supportResolver(mesh.F);
  std::vector<directional::geometry::PureQuadEquivalenceProvenance>
      hardRailEquivalences;
  bool sawCertifiedHardRailCompletionLineage = false;
  for (const auto &lineage : result.product().outputVertexLineage) {
    bool hardRailVertex = false;
    for (const auto &equivalence : lineage.equivalences) {
      if (equivalence.kind !=
          directional::geometry::PureQuadEquivalenceKind::HardRail) {
        continue;
      }
      hardRailVertex = true;
      hardRailEquivalences.push_back(equivalence);
    }
    if (!hardRailVertex) {
      continue;
    }
    sawCertifiedHardRailCompletionLineage = true;
    const auto support = supportResolver.resolve(lineage.sourcePoint);
    ASSERT_TRUE(support.valid());
    std::set<int> chartComponents;
    for (const auto &chart : lineage.sourceCharts) {
      const auto chartRow = chartGraph.source_face_row(chart);
      ASSERT_TRUE(chartRow.has_value());
      EXPECT_NE(support.incidentFaces.end(),
                std::find(support.incidentFaces.begin(),
                          support.incidentFaces.end(), chartRow.value()));
      const int component = chartGraph.chart_component(chart);
      ASSERT_GE(component, 0);
      chartComponents.insert(component);
    }
    EXPECT_GE(chartComponents.size(), 2U)
        << "completed HardRail lineage must retain both exact chart components";
    EXPECT_GE(lineage.sourceTopologyRegions.size(), 2U)
        << "completed HardRail lineage must retain certified regions on both sides";
    EXPECT_EQ(1U, lineage.sourceIsolationSheets.size())
        << "HardRail closure must not broaden isolation-sheet authority";
  }
  ASSERT_TRUE(sawCertifiedHardRailCompletionLineage);
  ASSERT_FALSE(hardRailEquivalences.empty());
  for (const auto &equivalence : hardRailEquivalences) {
    EXPECT_EQ(2, static_cast<int>(std::count(hardRailEquivalences.begin(),
                                             hardRailEquivalences.end(),
                                             equivalence)))
        << "each retained HardRail equivalence must have exactly two output owners";
  }
  ASSERT_TRUE(result.surfaceCellContext.hasFinalSourceAuthorityValidationResult);
  EXPECT_TRUE(result.surfaceCellContext.finalSourceAuthorityValidationResult
                  .localSheetCompatibilityPassed)
      << "adjacent output quads must resolve exactly one compatible local chart";
}

TEST(SurfaceCellAuthorityContractCutover,
     FinalOracleRejectsMissingForeignOrUncertifiedHardRailChartAuthority) {
  const directional::TriMesh mesh =
      make_disconnected_rectangular_feature_pair_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  add_rectangular_midline_hard_feature(options, 0);
  add_rectangular_midline_hard_feature(options, 1);
  options.parallelizeComponents = true;
  options.maxComponentThreads = 2;
  options.lengthRatio = 0.2;

  for (int mutationCase = 0; mutationCase < 3; ++mutationCase) {
    bool reachedFinalValidationCallback = false;
    bool mutated = false;
    std::vector<directional::validation::SourceVertexChartAuthority>
        mutatedChartAuthority;
    const auto rejected = directional::pipeline::remesh_pipeline_detail::
        remesh_surface_cell_components_from_cross_field_final_validation_counterfactual(
            mesh.V, mesh.F, crossField, options,
            [&](directional::validation::SourceAuthoritativeMeshValidatorOptions
                    &validationOptions) {
              reachedFinalValidationCallback = true;
              if (validationOptions.vertexChartAuthority == nullptr ||
                  validationOptions.vertexProvenance == nullptr ||
                  validationOptions.sourceFaces == nullptr ||
                  validationOptions.sourceAuthority == nullptr) {
                return;
              }
              mutatedChartAuthority = *validationOptions.vertexChartAuthority;
              directional::geometry::SourceChartTransitionGraph chartGraph(
                  validationOptions.sourceFaces,
                  validationOptions.sourceAuthority,
                  validationOptions.sourceHardFeatureEdges);
              for (std::size_t row = 0; row < mutatedChartAuthority.size(); ++row) {
                auto &authority = mutatedChartAuthority[row];
                if (authority.hardRailEquivalences.empty() ||
                    authority.sourceCharts.size() < 2U) {
                  continue;
                }
                if (mutationCase == 0) {
                  authority.sourceCharts.erase(
                      authority.sourceCharts.begin() + 1,
                      authority.sourceCharts.end());
                  mutated = true;
                } else if (mutationCase == 1) {
                  authority.hardRailEquivalences.front().rail.reset();
                  mutated = true;
                } else {
                  const auto &point =
                      (*validationOptions.vertexProvenance)[row];
                  const auto pointChart = chartGraph.chart(point.face);
                  if (!pointChart.has_value()) {
                    continue;
                  }
                  const auto pointComponent =
                      chartGraph.source_component(pointChart.value());
                  if (!pointComponent.has_value()) {
                    continue;
                  }
                  for (int face = 0; face < validationOptions.sourceFaces->rows();
                       ++face) {
                    const auto candidate = chartGraph.chart(face);
                    if (!candidate.has_value()) {
                      continue;
                    }
                    const auto candidateComponent =
                        chartGraph.source_component(candidate.value());
                    if (!candidateComponent.has_value() ||
                        candidateComponent.value() == pointComponent.value()) {
                      continue;
                    }
                    authority.sourceCharts.push_back(candidate.value());
                    std::sort(authority.sourceCharts.begin(),
                              authority.sourceCharts.end());
                    authority.sourceCharts.erase(
                        std::unique(authority.sourceCharts.begin(),
                                    authority.sourceCharts.end()),
                        authority.sourceCharts.end());
                    mutated = true;
                    break;
                  }
                }
                if (mutated) {
                  validationOptions.vertexChartAuthority = &mutatedChartAuthority;
                  return;
                }
              }
            });

    ASSERT_TRUE(reachedFinalValidationCallback)
        << "base fixture must reach final validation; otherwise this negative is vacuous"
      << " firstProducerReason="
      << rejected.diagnostics.surfaceCellFirstInvalidProducerReason;
    ASSERT_TRUE(mutated)
        << "fixture must expose certified HardRail chart authority for mutation "
        << mutationCase << "; mutated=false is non-evidence";
    EXPECT_FALSE(rejected.is_produced());
    EXPECT_EQ("component-merge-authority",
              rejected.diagnostics.terminalFailureStage);
    EXPECT_EQ("FinalMergedSourceAuthorityValidationFailed",
              rejected.diagnostics.surfaceCellFirstInvalidProducerReason);
    EXPECT_EQ("LocalSheetMismatch",
              rejected.diagnostics.surfaceCellFirstInvalidProducerValidationIssue);
  }
}

TEST(SurfaceCellAuthorityContractCutover,
     HardRailPairPublishesReverseRouteTransportBeforeMaterialization) {
  const auto fixture = build_rectangular_hard_rail_phase_front();
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             fixture.network.phaseFront.rejection_reason())
      << hard_rail_first_failure_detail(fixture.network);
  const auto &product = fixture.network.phaseFront.product();
  const auto pairs = hard_rail_phase_front_pairs(product);
  ASSERT_FALSE(pairs.empty());
  for (const auto &[firstIndex, secondIndex] : pairs) {
    const auto &first = product.edges()[static_cast<std::size_t>(firstIndex)];
    const auto &second = product.edges()[static_cast<std::size_t>(secondIndex)];
    EXPECT_TRUE(first.railId.has_value());
    EXPECT_TRUE(second.railId.has_value());
    EXPECT_EQ(first.railId, second.railId);
    EXPECT_EQ(first.route.steps(), second.route.steps());
    EXPECT_EQ(first.route, second.route.reversed());
    EXPECT_NE(first.route.canonical_orientation(),
              second.route.canonical_orientation());
    EXPECT_EQ(secondIndex, first.oppositeEdge);
    EXPECT_EQ(firstIndex, second.oppositeEdge);
    EXPECT_EQ(first.family, second.family);
    EXPECT_NE(first.advanceSign, second.advanceSign);
  }
  const auto materialized =
      directional::pipeline::build_authoritative_phase_front_mesh(
          fixture.mesh.V, fixture.mesh.F, product);
  EXPECT_TRUE(materialized.success) << materialized.failure;
  bool sawMaterializedHardRailOwner = false;
  for (const auto &lineage : materialized.mesh.vertexLineage) {
    for (const auto &equivalence : lineage.equivalences) {
      if (equivalence.kind ==
          directional::geometry::PureQuadEquivalenceKind::HardRail) {
        sawMaterializedHardRailOwner = true;
        EXPECT_TRUE(equivalence.railId.has_value());
      }
    }
  }
  EXPECT_TRUE(sawMaterializedHardRailOwner);
}

TEST(SurfaceCellAuthorityContractCutover,
     HardRailPairSameOrientationRejectsStrictTransport) {
  const auto fixture = build_rectangular_hard_rail_phase_front();
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             fixture.network.phaseFront.rejection_reason())
      << hard_rail_first_failure_detail(fixture.network);
  const auto &product = fixture.network.phaseFront.product();
  const auto pairs = hard_rail_phase_front_pairs(product);
  ASSERT_FALSE(pairs.empty());
  auto edges = product.edges();
  auto &first = edges[static_cast<std::size_t>(pairs.front().first)];
  auto &second = edges[static_cast<std::size_t>(pairs.front().second)];
  ASSERT_EQ(first.route, second.route.reversed());
  second.route = first.route;
  ASSERT_NE(first.route, second.route.reversed());
  const auto tampered = rebuild_phase_front_with_edges(product, std::move(edges), fixture);
  const auto rejected = directional::pipeline::build_authoritative_phase_front_mesh(
      fixture.mesh.V, fixture.mesh.F, tampered);
  EXPECT_FALSE(rejected.success);
  EXPECT_EQ("InvalidHardRailTransport", rejected.failure);
}

// DIAG-RETAIN (RA-184): each A5-A7 product is copied as soon as it is
// produced, the copies never change the materialization result, and a stage
// that rejects leaves no copy of its own or any later product.
TEST(SurfaceCellAuthorityContractCutover,
     MaterializationDiagnosticsAreCopiesAndStopAtTheFailingStage) {
  const auto fixture = build_rectangular_hard_rail_phase_front();
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition())
      << hard_rail_first_failure_detail(fixture.network);
  const auto &product = fixture.network.phaseFront.product();

  directional::pipeline::AuthoritativePhaseFrontDiagnostics accepted;
  const auto materialized =
      directional::pipeline::build_authoritative_phase_front_mesh_with_diagnostics(
          fixture.mesh.V, fixture.mesh.F, product, accepted);
  const auto plain = directional::pipeline::build_authoritative_phase_front_mesh(
      fixture.mesh.V, fixture.mesh.F, product);
  ASSERT_TRUE(materialized.success) << materialized.failure;
  EXPECT_EQ(plain.mesh.quads, materialized.mesh.quads);
  EXPECT_TRUE(plain.mesh.vertexPositions == materialized.mesh.vertexPositions);
  ASSERT_NE(nullptr, accepted.occurrenceComplex);
  ASSERT_NE(nullptr, accepted.quotientProduct);
  ASSERT_NE(nullptr, accepted.sourceAttachedGeometry);
  EXPECT_EQ(materialized.mesh.quads.size(), accepted.occurrenceComplex->cells().size());
  EXPECT_EQ(materialized.mesh.quads.size(), accepted.quotientProduct->classed_cells().size());
  EXPECT_EQ(accepted.quotientProduct->classes().size(),
            accepted.sourceAttachedGeometry->vertices().size());

  // The strict hard-rail transport negative is rejected by A5 itself.
  const auto pairs = hard_rail_phase_front_pairs(product);
  ASSERT_FALSE(pairs.empty());
  auto edges = product.edges();
  auto &first = edges[static_cast<std::size_t>(pairs.front().first)];
  auto &second = edges[static_cast<std::size_t>(pairs.front().second)];
  second.route = first.route;
  const auto tampered = rebuild_phase_front_with_edges(product, std::move(edges), fixture);
  directional::pipeline::AuthoritativePhaseFrontDiagnostics rejectedDiagnostics;
  const auto rejected =
      directional::pipeline::build_authoritative_phase_front_mesh_with_diagnostics(
          fixture.mesh.V, fixture.mesh.F, tampered, rejectedDiagnostics);
  const auto plainRejected = directional::pipeline::build_authoritative_phase_front_mesh(
      fixture.mesh.V, fixture.mesh.F, tampered);
  EXPECT_FALSE(rejected.success);
  EXPECT_EQ("InvalidHardRailTransport", rejected.failure);
  EXPECT_EQ(plainRejected.failure, rejected.failure);
  EXPECT_EQ(nullptr, rejectedDiagnostics.occurrenceComplex);
  EXPECT_EQ(nullptr, rejectedDiagnostics.quotientProduct);
  EXPECT_EQ(nullptr, rejectedDiagnostics.sourceAttachedGeometry);
}

TEST(SurfaceCellAuthorityContractCutover,
     HardRailPairChangedRouteContentRejectsStrictTransport) {
  const auto fixture = build_rectangular_hard_rail_phase_front();
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             fixture.network.phaseFront.rejection_reason())
      << hard_rail_first_failure_detail(fixture.network);
  const auto &product = fixture.network.phaseFront.product();
  const auto pairs = hard_rail_phase_front_pairs(product);
  ASSERT_GE(pairs.size(), 2U);
  auto edges = product.edges();
  auto &first = edges[static_cast<std::size_t>(pairs.front().first)];
  auto &second = edges[static_cast<std::size_t>(pairs.front().second)];
  second.route = edges[static_cast<std::size_t>(pairs.back().first)].route;
  ASSERT_NE(first.route, second.route.reversed());
  const auto tampered = rebuild_phase_front_with_edges(product, std::move(edges), fixture);
  const auto rejected = directional::pipeline::build_authoritative_phase_front_mesh(
      fixture.mesh.V, fixture.mesh.F, tampered);
  EXPECT_FALSE(rejected.success);
  EXPECT_EQ("InvalidHardRailTransport", rejected.failure);
}

TEST(SurfaceCellAuthorityContractCutover,
     HardRailPairExplicitRailIdMismatchRejectsStrictTransport) {
  const auto fixture = build_rectangular_hard_rail_phase_front();
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             fixture.network.phaseFront.rejection_reason())
      << hard_rail_first_failure_detail(fixture.network);
  const auto &product = fixture.network.phaseFront.product();
  const auto pairs = hard_rail_phase_front_pairs(product);
  ASSERT_FALSE(pairs.empty());
  auto edges = product.edges();
  auto &first = edges[static_cast<std::size_t>(pairs.front().first)];
  auto &second = edges[static_cast<std::size_t>(pairs.front().second)];
  const auto firstRail = directional::authority::HardRailId::from_index(0, 2);
  const auto secondRail = directional::authority::HardRailId::from_index(1, 2);
  ASSERT_TRUE(firstRail);
  ASSERT_TRUE(secondRail);
  first.railId = firstRail.value();
  second.railId = secondRail.value();
  const auto tampered = rebuild_phase_front_with_edges(product, std::move(edges), fixture);
  const auto rejected = directional::pipeline::build_authoritative_phase_front_mesh(
      fixture.mesh.V, fixture.mesh.F, tampered);
  EXPECT_FALSE(rejected.success);
  EXPECT_EQ("InvalidHardRailTransport", rejected.failure);
}

TEST(SurfaceCellAuthorityContractCutover,
     HardRailPairingIsFaceRowOrderInvariant) {
  const auto forward = build_rectangular_hard_rail_phase_front(false);
  const auto reversed = build_rectangular_hard_rail_phase_front(true);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            forward.network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             forward.network.phaseFront.rejection_reason())
      << hard_rail_first_failure_detail(forward.network);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            reversed.network.phaseFront.disposition())
      << directional::geometry::surface_phase_front_failure_reason_name(
             reversed.network.phaseFront.rejection_reason())
      << hard_rail_first_failure_detail(reversed.network);
  const auto &forwardProduct = forward.network.phaseFront.product();
  const auto &reversedProduct = reversed.network.phaseFront.product();
  ASSERT_FALSE(hard_rail_phase_front_pairs(forwardProduct).empty());
  ASSERT_FALSE(hard_rail_phase_front_pairs(reversedProduct).empty());
  EXPECT_EQ(hard_rail_route_content_signatures(forwardProduct),
            hard_rail_route_content_signatures(reversedProduct));

  const auto forwardMaterialized =
      directional::pipeline::build_authoritative_phase_front_mesh(
          forward.mesh.V, forward.mesh.F, forwardProduct);
  const auto reversedMaterialized =
      directional::pipeline::build_authoritative_phase_front_mesh(
          reversed.mesh.V, reversed.mesh.F, reversedProduct);
  EXPECT_TRUE(forwardMaterialized.success) << forwardMaterialized.failure;
  EXPECT_TRUE(reversedMaterialized.success) << reversedMaterialized.failure;
}

TEST(SurfaceCellAuthorityContractCutover,
     ComponentFeatureRailTamperRejectsAtAggregationSeam) {
  const directional::TriMesh mesh =
      make_disconnected_rectangular_feature_pair_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  add_rectangular_midline_hard_feature(options, 1);
  options.parallelizeComponents = true;
  options.maxComponentThreads = 2;
  options.lengthRatio = 0.2;

  bool producedBeforeTamper = false;
  bool mutated = false;
  const auto rejected = directional::pipeline::remesh_pipeline_detail::
      remesh_surface_cell_components_from_cross_field_counterfactual(
          mesh.V, mesh.F, crossField, options,
          [&producedBeforeTamper, &mutated](const std::size_t componentIndex,
                     directional::pipeline::RemeshResult &componentResult,
              directional::pipeline::remesh_pipeline_detail::
                  SurfaceCellComponentStageProducts &stageProducts) {
            if (componentIndex != 1U) return;
            producedBeforeTamper =
                componentResult.diagnostics.
                    surfaceCellAuthoritativeProducerDisposition == "Produced";
            auto &rails = stageProducts.authoritativeRails;
            const auto feature = std::find_if(
                rails.begin(), rails.end(), [](const auto &rail) {
                  return rail.kind ==
                         directional::geometry::SurfaceCellRailKind::HardFeature;
                });
            if (feature == rails.end()) return;
            rails.erase(feature);
            mutated = true;
          });

  ASSERT_TRUE(producedBeforeTamper)
      << "fixture must enter the authoritative phase-front producer before tamper"
      << " firstProducerReason="
      << rejected.diagnostics.surfaceCellFirstInvalidProducerReason;
  ASSERT_TRUE(mutated) << "fixture must expose hard-feature authority to tamper";
  EXPECT_FALSE(rejected.is_produced());
  EXPECT_EQ("component-merge-authority",
            rejected.diagnostics.terminalFailureStage);
  EXPECT_EQ("ChangedComponentValidationAuthority",
            rejected.diagnostics.surfaceCellFirstInvalidProducerReason);
  EXPECT_EQ(nullptr, rejected.produced_product());
  EXPECT_FALSE(rejected.surfaceCellContext.productSnapshots.hasValidationResult);
}

TEST(SurfaceCellAuthorityContractCutover,
     ComponentFeatureOptionsRemapOwnedEdgesWithoutCrossComponentLeakage) {
  const directional::TriMesh mesh = make_disconnected_square_pair_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.surfaceCells.featureMap.userHardEdges.insert({4, 6});
  options.surfaceCells.featureMap.userSoftEdges.insert({6, 7});
  options.surfaceCells.featureMap.userSoftEdges.insert({0, 4});
  options.parallelizeComponents = true;
  options.maxComponentThreads = 2;
  options.lengthRatio = 0.2;

  std::array<bool, 2> inspected{{false, false}};
  bool firstComponentSawForeignHard = false;
  bool firstComponentSawForeignSoft = false;
  bool secondComponentSawOwnedHard = false;
  bool secondComponentSawOwnedSoft = false;
  const auto result = directional::pipeline::remesh_pipeline_detail::
      remesh_surface_cell_components_from_cross_field_counterfactual(
          mesh.V, mesh.F, crossField, options,
          [&](const std::size_t componentIndex,
              directional::pipeline::RemeshResult &componentResult,
              directional::pipeline::remesh_pipeline_detail::
                  SurfaceCellComponentStageProducts &) {
            if (componentIndex >= inspected.size() ||
                !componentResult.surfaceCellContext.hasFeatureMap) {
              return;
            }
            inspected[componentIndex] = true;
            const auto &featureMap =
                componentResult.surfaceCellContext.featureMap;
            const int localHard = featureMap.find_edge({0, 2});
            const int localSoft = featureMap.find_edge({2, 3});
            const bool hardTagged =
                localHard >= 0 &&
                featureMap.edges[static_cast<std::size_t>(localHard)]
                    .userTagged &&
                featureMap.edges[static_cast<std::size_t>(localHard)].edgeClass ==
                    directional::geometry::AdaptiveFeatureClass::Hard;
            const bool softTagged =
                localSoft >= 0 &&
                featureMap.edges[static_cast<std::size_t>(localSoft)]
                    .userTagged &&
                featureMap.edges[static_cast<std::size_t>(localSoft)].edgeClass ==
                    directional::geometry::AdaptiveFeatureClass::Soft;
            if (componentIndex == 0U) {
              firstComponentSawForeignHard = hardTagged;
              firstComponentSawForeignSoft = softTagged;
            } else {
              secondComponentSawOwnedHard = hardTagged;
              secondComponentSawOwnedSoft = softTagged;
            }
          });

  ASSERT_TRUE(inspected[0]);
  ASSERT_TRUE(inspected[1]);
  EXPECT_FALSE(firstComponentSawForeignHard);
  EXPECT_FALSE(firstComponentSawForeignSoft);
  EXPECT_TRUE(secondComponentSawOwnedHard);
  EXPECT_TRUE(secondComponentSawOwnedSoft);
  EXPECT_EQ(1U,
            result.diagnostics.surfaceCellUserHardFeatureEdgeRequestedCount);
  EXPECT_EQ(1U,
            result.diagnostics.surfaceCellUserHardFeatureEdgeRemappedCount);
  EXPECT_EQ(0U,
            result.diagnostics.surfaceCellUserHardFeatureEdgeUnassignedCount);
  EXPECT_EQ(2U,
            result.diagnostics.surfaceCellUserSoftFeatureEdgeRequestedCount);
  EXPECT_EQ(1U,
            result.diagnostics.surfaceCellUserSoftFeatureEdgeRemappedCount);
  EXPECT_EQ(1U,
            result.diagnostics.surfaceCellUserSoftFeatureEdgeUnassignedCount);
  EXPECT_EQ(result.diagnostics.surfaceCellUserHardFeatureEdgeRequestedCount,
            result.diagnostics.surfaceCellUserHardFeatureEdgeRemappedCount +
                result.diagnostics.surfaceCellUserHardFeatureEdgeUnassignedCount);
  EXPECT_EQ(result.diagnostics.surfaceCellUserSoftFeatureEdgeRequestedCount,
            result.diagnostics.surfaceCellUserSoftFeatureEdgeRemappedCount +
                result.diagnostics.surfaceCellUserSoftFeatureEdgeUnassignedCount);
  EXPECT_EQ(directional::SurfaceCellFeatureOptionRemapIssue::UnassignedSoftEdge,
            result.diagnostics.surfaceCellFeatureOptionFirstIssue);
  EXPECT_EQ((std::array<int, 2>{{0, 4}}),
            result.diagnostics.surfaceCellFirstUnassignedFeatureEdge);
}

TEST(SurfaceCellAuthorityContractCutover,
     UnassignedUserHardFeatureEdgeFailsClosedBeforeComponentExecution) {
  const directional::TriMesh mesh = make_disconnected_square_pair_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.surfaceCells.featureMap.userHardEdges.insert({0, 4});
  options.parallelizeComponents = true;
  options.maxComponentThreads = 2;
  options.lengthRatio = 0.2;

  const auto rejected =
      directional::pipeline::remesh_surface_cell_components_from_cross_field(
          mesh.V, mesh.F, crossField, options);

  EXPECT_FALSE(rejected.is_produced());
  EXPECT_EQ("component-feature-remap",
            rejected.diagnostics.terminalFailureStage);
  EXPECT_EQ("UnassignedUserHardFeatureEdge",
            rejected.diagnostics.surfaceCellFirstInvalidProducerReason);
  EXPECT_EQ(directional::SurfaceCellFeatureOptionRemapIssue::UnassignedHardEdge,
            rejected.diagnostics.surfaceCellFeatureOptionFirstIssue);
  EXPECT_EQ((std::array<int, 2>{{0, 4}}),
            rejected.diagnostics.surfaceCellFirstUnassignedFeatureEdge);
  EXPECT_EQ(1U,
            rejected.diagnostics.surfaceCellUserHardFeatureEdgeRequestedCount);
  EXPECT_EQ(0U,
            rejected.diagnostics.surfaceCellUserHardFeatureEdgeRemappedCount);
  EXPECT_EQ(1U,
            rejected.diagnostics.surfaceCellUserHardFeatureEdgeUnassignedCount);
  EXPECT_EQ(nullptr, rejected.produced_product());
  EXPECT_FALSE(rejected.surfaceCellContext.productSnapshots.sourceTopologyRegions.has_value());
}

TEST(SurfaceCellAuthorityContractCutover,
     FinalMergedOracleRejectsMissingRemappedBoundaryAuthority) {
  const directional::TriMesh mesh = make_disconnected_square_pair_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.parallelizeComponents = true;
  options.maxComponentThreads = 2;
  options.lengthRatio = 0.2;

  bool reachedFinalOracleSeam = false;
  const auto rejected = directional::pipeline::remesh_pipeline_detail::
      remesh_surface_cell_components_from_cross_field_final_validation_counterfactual(
          mesh.V, mesh.F, crossField, options,
          [&reachedFinalOracleSeam](
              directional::validation::SourceAuthoritativeMeshValidatorOptions
                  &validationOptions) {
            reachedFinalOracleSeam =
                !validationOptions.authoritativeBoundaryEdges.empty() ||
                !validationOptions.authoritativeBoundaryLoops.empty();
            validationOptions.authoritativeBoundaryEdges.clear();
            validationOptions.authoritativeBoundaryLoops.clear();
          });

  ASSERT_TRUE(reachedFinalOracleSeam)
      << "fixture must carry remapped boundary authority to the final oracle";
  EXPECT_FALSE(rejected.is_produced());
  EXPECT_EQ("component-merge-authority",
            rejected.diagnostics.terminalFailureStage);
  EXPECT_EQ("FinalMergedSourceAuthorityValidationFailed",
            rejected.diagnostics.surfaceCellFirstInvalidProducerReason);
  EXPECT_EQ("MissingBoundaryAuthority",
            rejected.diagnostics.surfaceCellFirstInvalidProducerValidationIssue);
  EXPECT_EQ(nullptr, rejected.produced_product());
  EXPECT_FALSE(rejected.surfaceCellContext.productSnapshots.sourceTopologyRegions.has_value());
  EXPECT_FALSE(rejected.surfaceCellContext.hasCompletedPatches);
  EXPECT_FALSE(rejected.surfaceCellContext.productSnapshots.hasValidationResult);
  EXPECT_FALSE(
      rejected.surfaceCellContext.hasFinalSourceAuthorityValidationResult);
}

TEST(SurfaceCellAuthorityContractCutover,
     FinalMergedOracleRejectsMissingRemappedFeatureAuthority) {
  const directional::TriMesh mesh =
      make_disconnected_rectangular_feature_pair_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  add_rectangular_midline_hard_feature(options, 0);
  options.parallelizeComponents = true;
  options.maxComponentThreads = 2;
  options.lengthRatio = 0.2;

  bool reachedFinalOracleSeam = false;
  const auto rejected = directional::pipeline::remesh_pipeline_detail::
      remesh_surface_cell_components_from_cross_field_final_validation_counterfactual(
          mesh.V, mesh.F, crossField, options,
          [&reachedFinalOracleSeam](
              directional::validation::SourceAuthoritativeMeshValidatorOptions
                  &validationOptions) {
            reachedFinalOracleSeam =
                validationOptions.expectedFeatureRailCount > 0U &&
                !validationOptions.authoritativeFeatureRails.empty();
            validationOptions.authoritativeFeatureRails.clear();
          });

  ASSERT_TRUE(reachedFinalOracleSeam)
      << "fixture must carry remapped hard-feature authority to the final oracle"
      << " firstProducerReason="
      << rejected.diagnostics.surfaceCellFirstInvalidProducerReason;
  EXPECT_FALSE(rejected.is_produced());
  EXPECT_EQ("component-merge-authority",
            rejected.diagnostics.terminalFailureStage);
  EXPECT_EQ("FinalMergedSourceAuthorityValidationFailed",
            rejected.diagnostics.surfaceCellFirstInvalidProducerReason);
  EXPECT_EQ("MissingFeatureRail",
            rejected.diagnostics.surfaceCellFirstInvalidProducerValidationIssue);
  EXPECT_EQ(nullptr, rejected.produced_product());
  EXPECT_FALSE(rejected.surfaceCellContext.productSnapshots.sourceTopologyRegions.has_value());
  EXPECT_FALSE(rejected.surfaceCellContext.hasCompletedPatches);
  EXPECT_FALSE(rejected.surfaceCellContext.productSnapshots.hasValidationResult);
  EXPECT_FALSE(
      rejected.surfaceCellContext.hasFinalSourceAuthorityValidationResult);
}

TEST(SurfaceCellAuthorityContractCutover,
     FinalMergedOracleRejectsChangedRemappedBoundaryLoopContent) {
  const directional::TriMesh mesh = make_disconnected_square_pair_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.parallelizeComponents = true;
  options.maxComponentThreads = 2;
  options.lengthRatio = 0.2;

  bool reachedFinalOracleSeam = false;
  bool mutatedBoundaryContent = false;
  const auto rejected = directional::pipeline::remesh_pipeline_detail::
      remesh_surface_cell_components_from_cross_field_final_validation_counterfactual(
          mesh.V, mesh.F, crossField, options,
          [&reachedFinalOracleSeam, &mutatedBoundaryContent](
              directional::validation::SourceAuthoritativeMeshValidatorOptions
                  &validationOptions) {
            if (validationOptions.authoritativeBoundaryLoops.size() < 2U ||
                validationOptions.authoritativeBoundaryLoops[0].size() < 3U ||
                validationOptions.authoritativeBoundaryLoops[1].empty()) {
              return;
            }
            auto &loop = validationOptions.authoritativeBoundaryLoops.front();
            const int replacement =
                validationOptions.authoritativeBoundaryLoops[1].front();
            if (std::find(loop.begin(), loop.end(), replacement) != loop.end()) {
              return;
            }

            reachedFinalOracleSeam =
                !validationOptions.authoritativeBoundaryEdges.empty();
            loop.front() = replacement;
            validationOptions.authoritativeBoundaryEdges.clear();
            for (const auto &boundaryLoop :
                 validationOptions.authoritativeBoundaryLoops) {
              for (std::size_t index = 0; index < boundaryLoop.size(); ++index) {
                const int a = boundaryLoop[index];
                const int b =
                    boundaryLoop[(index + 1U) % boundaryLoop.size()];
                validationOptions.authoritativeBoundaryEdges.insert(
                    {std::min(a, b), std::max(a, b)});
              }
            }
            mutatedBoundaryContent = true;
          });

  ASSERT_TRUE(reachedFinalOracleSeam)
      << "fixture must carry present remapped boundary authority";
  ASSERT_TRUE(mutatedBoundaryContent)
      << "fixture must expose two disjoint aggregate boundary loops";
  EXPECT_FALSE(rejected.is_produced());
  EXPECT_EQ("component-merge-authority",
            rejected.diagnostics.terminalFailureStage);
  EXPECT_EQ("FinalMergedSourceAuthorityValidationFailed",
            rejected.diagnostics.surfaceCellFirstInvalidProducerReason);
  EXPECT_EQ("ChangedBoundaryLoop",
            rejected.diagnostics.surfaceCellFirstInvalidProducerValidationIssue);
  const auto &issues =
      rejected.diagnostics.surfaceCellFinalSourceAuthorityValidationIssues;
  EXPECT_NE(std::find(issues.begin(), issues.end(), "ChangedBoundaryLoop"),
            issues.end());
  EXPECT_EQ(nullptr, rejected.produced_product());
  EXPECT_FALSE(rejected.surfaceCellContext.productSnapshots.sourceTopologyRegions.has_value());
  EXPECT_FALSE(rejected.surfaceCellContext.hasCompletedPatches);
  EXPECT_FALSE(rejected.surfaceCellContext.productSnapshots.hasValidationResult);
  EXPECT_FALSE(
      rejected.surfaceCellContext.hasFinalSourceAuthorityValidationResult);
}

TEST(SurfaceCellAuthorityContractCutover,
     FinalMergedOracleRejectsChangedRemappedFeatureRailContent) {
  const directional::TriMesh mesh =
      make_disconnected_rectangular_feature_pair_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  add_rectangular_midline_hard_feature(options, 0);
  options.parallelizeComponents = true;
  options.maxComponentThreads = 2;
  options.lengthRatio = 0.2;

  bool reachedFinalOracleSeam = false;
  bool mutatedFeatureContent = false;
  const auto rejected = directional::pipeline::remesh_pipeline_detail::
      remesh_surface_cell_components_from_cross_field_final_validation_counterfactual(
          mesh.V, mesh.F, crossField, options,
          [&reachedFinalOracleSeam, &mutatedFeatureContent](
              directional::validation::SourceAuthoritativeMeshValidatorOptions
                  &validationOptions) {
            if (validationOptions.authoritativeFeatureRails.empty() ||
                validationOptions.expectedFeatureRailCount == 0U ||
                validationOptions.authoritativeBoundaryLoops.size() < 2U ||
                validationOptions.authoritativeBoundaryLoops[0].empty() ||
                validationOptions.authoritativeBoundaryLoops[1].empty()) {
              return;
            }
            reachedFinalOracleSeam =
                validationOptions.authoritativeFeatureRails.size() ==
                validationOptions.expectedFeatureRailCount;
            const int first =
                validationOptions.authoritativeBoundaryLoops[0].front();
            const int second =
                validationOptions.authoritativeBoundaryLoops[1].front();
            validationOptions.authoritativeFeatureRails.front() = {first, second};
            mutatedFeatureContent = true;
          });

  ASSERT_TRUE(reachedFinalOracleSeam)
      << "fixture must carry non-empty remapped feature authority"
      << " firstProducerReason="
      << rejected.diagnostics.surfaceCellFirstInvalidProducerReason;
  ASSERT_TRUE(mutatedFeatureContent)
      << "fixture must expose two disconnected boundary loops";
  EXPECT_FALSE(rejected.is_produced());
  EXPECT_EQ("component-merge-authority",
            rejected.diagnostics.terminalFailureStage);
  EXPECT_EQ("FinalMergedSourceAuthorityValidationFailed",
            rejected.diagnostics.surfaceCellFirstInvalidProducerReason);
  EXPECT_EQ("MissingFeatureRail",
            rejected.diagnostics.surfaceCellFirstInvalidProducerValidationIssue);
  const auto &issues =
      rejected.diagnostics.surfaceCellFinalSourceAuthorityValidationIssues;
  EXPECT_NE(std::find(issues.begin(), issues.end(), "MissingFeatureRail"),
            issues.end());
  EXPECT_EQ(nullptr, rejected.produced_product());
  EXPECT_FALSE(rejected.surfaceCellContext.productSnapshots.sourceTopologyRegions.has_value());
  EXPECT_FALSE(rejected.surfaceCellContext.hasCompletedPatches);
  EXPECT_FALSE(rejected.surfaceCellContext.productSnapshots.hasValidationResult);
  EXPECT_FALSE(
      rejected.surfaceCellContext.hasFinalSourceAuthorityValidationResult);
}

TEST(SurfaceCellAuthorityContractCutover,
     FeatureBearingFinalMergedOracleAcceptsPresentRemappedFeatureAuthority) {
  const directional::TriMesh mesh =
      make_disconnected_rectangular_feature_pair_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  add_rectangular_midline_hard_feature(options, 0);
  options.parallelizeComponents = true;
  options.maxComponentThreads = 2;
  options.lengthRatio = 0.2;

  bool observedNonEmptyFeatureAuthority = false;
  const auto result = directional::pipeline::remesh_pipeline_detail::
      remesh_surface_cell_components_from_cross_field_final_validation_counterfactual(
          mesh.V, mesh.F, crossField, options,
          [&observedNonEmptyFeatureAuthority](
              directional::validation::SourceAuthoritativeMeshValidatorOptions
                  &validationOptions) {
            observedNonEmptyFeatureAuthority =
                validationOptions.expectedFeatureRailCount > 0U &&
                validationOptions.authoritativeFeatureRails.size() ==
                    validationOptions.expectedFeatureRailCount &&
                std::all_of(
                    validationOptions.authoritativeFeatureRails.begin(),
                    validationOptions.authoritativeFeatureRails.end(),
                    [](const auto &rail) { return rail.size() >= 2U; });
          });

  ASSERT_TRUE(observedNonEmptyFeatureAuthority)
      << "fixture must reach the final oracle with non-empty feature authority"
      << " firstProducerReason="
      << result.diagnostics.surfaceCellFirstInvalidProducerReason;
  ASSERT_TRUE(result.is_produced())
      << result.diagnostics.terminalFailureCode << ':'
      << result.diagnostics.terminalFailureStage;
  ASSERT_TRUE(result.surfaceCellContext.hasFinalSourceAuthorityValidationResult);
  const auto &oracle =
      result.surfaceCellContext.finalSourceAuthorityValidationResult;
  EXPECT_TRUE(oracle.accepted);
  EXPECT_TRUE(oracle.sourceAuthorityUsed);
  EXPECT_TRUE(oracle.boundaryAuthorityUsed);
  EXPECT_TRUE(oracle.featureRailsPassed);
  EXPECT_TRUE(oracle.orderedBoundaryCyclesPassed);
  EXPECT_TRUE(oracle.localSheetCompatibilityPassed);
  EXPECT_TRUE(oracle.issues.empty());
  ASSERT_TRUE(result.surfaceCellContext.productSnapshots.hasValidationResult);
  EXPECT_TRUE(
      result.surfaceCellContext.productSnapshots.validationResult.authoritativeFeatureRailsPassed);
}

TEST(SurfaceCellAuthorityContractCutover,
     FinalOracleOutcomePublishesWhenComponentValidationReportIsMissing) {
  const directional::TriMesh mesh = make_disconnected_square_pair_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.parallelizeComponents = true;
  options.maxComponentThreads = 2;
  options.lengthRatio = 0.2;

  bool removedComponentReport = false;
  const auto result = directional::pipeline::remesh_pipeline_detail::
      remesh_surface_cell_components_from_cross_field_counterfactual(
          mesh.V, mesh.F, crossField, options,
          [&removedComponentReport](
              const std::size_t componentIndex,
              directional::pipeline::RemeshResult &,
              directional::pipeline::remesh_pipeline_detail::
                  SurfaceCellComponentStageProducts &stageProducts) {
            if (componentIndex != 1U ||
                !stageProducts.validationResult.has_value()) {
              return;
            }
            stageProducts.validationResult.reset();
            removedComponentReport = true;
          });

  ASSERT_TRUE(removedComponentReport)
      << "fixture must remove one component report after authority capture";
  ASSERT_TRUE(result.is_produced())
      << result.diagnostics.terminalFailureCode << ':'
      << result.diagnostics.terminalFailureStage;
  EXPECT_FALSE(result.surfaceCellContext.productSnapshots.hasValidationResult);
  EXPECT_FALSE(result.surfaceCellContext.componentValidationReportsComplete);
  ASSERT_TRUE(
      result.surfaceCellContext.hasFinalSourceAuthorityValidationResult);
  const auto &oracle =
      result.surfaceCellContext.finalSourceAuthorityValidationResult;
  EXPECT_TRUE(oracle.accepted);
  EXPECT_TRUE(oracle.sourceAuthorityUsed);
  EXPECT_TRUE(oracle.provenanceValidationUsed);
  EXPECT_TRUE(oracle.boundaryAuthorityUsed);
  EXPECT_TRUE(oracle.orderedBoundaryCyclesPassed);
  EXPECT_TRUE(oracle.featureRailsPassed);
  EXPECT_TRUE(oracle.localSheetCompatibilityPassed);
  EXPECT_TRUE(oracle.issues.empty());
}

TEST(SurfaceCellAuthorityContractCutover,
     SecondComponentAuthorityFailurePublishesNoSemanticAggregateContext) {
  const directional::TriMesh mesh = make_disconnected_square_pair_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.parallelizeComponents = true;
  options.maxComponentThreads = 2;
  options.lengthRatio = 0.2;

  const auto rejected = directional::pipeline::remesh_pipeline_detail::
      remesh_surface_cell_components_from_cross_field_counterfactual(
          mesh.V, mesh.F, crossField, options,
          [](const std::size_t componentIndex,
             directional::pipeline::RemeshResult &componentResult,
              directional::pipeline::remesh_pipeline_detail::
                  SurfaceCellComponentStageProducts &) {
            if (componentIndex != 1U ||
                componentResult.product().outputVertexLineage.empty()) {
              return;
            }
            const auto unowned =
                directional::authority::TopologyRegionId::from_index(99, 128);
            if (!unowned) return;
            componentResult.product().outputVertexLineage.front().sourceTopologyRegions =
                {unowned.value()};
          });

  EXPECT_FALSE(rejected.is_produced());
  EXPECT_EQ("component-merge-authority",
            rejected.diagnostics.terminalFailureStage);
  EXPECT_EQ(nullptr, rejected.produced_product());
  EXPECT_TRUE(rejected.surfaceCellContext.productSnapshots.completedPatches.empty());
  EXPECT_TRUE(rejected.surfaceCellContext.productSnapshots.authoritativeRails.empty());
  EXPECT_TRUE(rejected.surfaceCellContext.debugProducts.empty());
  EXPECT_TRUE(rejected.surfaceCellContext.productSnapshots.sourceSurfaceLabels.componentByFace.empty());
  EXPECT_TRUE(rejected.surfaceCellContext.productSnapshots.sourceSurfaceLabels.localSheetByFace.empty());
  EXPECT_FALSE(rejected.surfaceCellContext.productSnapshots.sourceTopologyRegions.has_value());
  EXPECT_FALSE(rejected.surfaceCellContext.hasSourceMesh);
  EXPECT_FALSE(rejected.surfaceCellContext.productSnapshots.hasCrossField);
  EXPECT_FALSE(rejected.surfaceCellContext.productSnapshots.hasSourceSurfaceLabels);
  EXPECT_FALSE(rejected.surfaceCellContext.productSnapshots.hasAuthoritativeRails);
  EXPECT_FALSE(rejected.surfaceCellContext.hasCompletedPatches);
  EXPECT_FALSE(rejected.surfaceCellContext.productSnapshots.hasOptimizationResult);
  EXPECT_FALSE(rejected.surfaceCellContext.productSnapshots.hasValidationResult);
}

TEST(SurfaceCellAuthorityContractCutover,
     FinalMergedOracleRejectsPostComponentProvenanceTamper) {
  const directional::TriMesh mesh = make_disconnected_square_pair_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.parallelizeComponents = true;
  options.maxComponentThreads = 2;
  options.lengthRatio = 0.2;

  bool mutatedProvenance = false;
  const auto rejected = directional::pipeline::remesh_pipeline_detail::
      remesh_surface_cell_components_from_cross_field_counterfactual(
          mesh.V, mesh.F, crossField, options,
          [&mutatedProvenance](
              const std::size_t componentIndex,
              directional::pipeline::RemeshResult &componentResult,
              directional::pipeline::remesh_pipeline_detail::
                  SurfaceCellComponentStageProducts &) {
            if (componentIndex != 1U ||
                componentResult.product().outputVertexProvenance.empty()) {
              return;
            }
            auto &point = componentResult.product().outputVertexProvenance.front();
            if (!point.valid() || !point.position.allFinite()) return;
            const Eigen::Vector3d original = point.position;
            point.position += Eigen::Vector3d(0.125, -0.25, 0.5);
            mutatedProvenance =
                (point.position - original).norm() > 1.0e-12;
          });

  ASSERT_TRUE(mutatedProvenance)
      << "fixture must alter the source-attached provenance certificate";
  EXPECT_FALSE(rejected.is_produced());
  EXPECT_EQ("component-merge-authority",
            rejected.diagnostics.terminalFailureStage);
  EXPECT_EQ("FinalMergedSourceAuthorityValidationFailed",
            rejected.diagnostics.surfaceCellFirstInvalidProducerReason);
  EXPECT_EQ("SourcePositionMismatch",
            rejected.diagnostics.surfaceCellFirstInvalidProducerValidationIssue);
  EXPECT_EQ(nullptr, rejected.produced_product());
  EXPECT_FALSE(rejected.surfaceCellContext.productSnapshots.sourceTopologyRegions.has_value());
  EXPECT_FALSE(rejected.surfaceCellContext.productSnapshots.hasValidationResult);
}

TEST(SurfaceCellAuthorityContractCutover,
     SameExtentForeignSourceTopologyDoesNotMatchPublishedAuthority) {
  const directional::TriMesh mesh = make_square_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(
      static_cast<std::size_t>(mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(
      static_cast<std::size_t>(mesh.F.rows()), 0);
  const Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(mesh.V.rows(), 0.5);
  const auto network = build_phase10_with_source_atlas(
      mesh, crossField, targetSize, options);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition());
  const auto &authority =
      network.phaseFront.product().sourceTopologyRegions();
  ASSERT_TRUE(authority.matches_source_faces(
      mesh.F, static_cast<std::size_t>(mesh.V.rows())));

  Eigen::MatrixXi foreignFaces = mesh.F;
  ASSERT_GE(foreignFaces.rows(), 1);
  foreignFaces.row(0) << 0, 1, 3;
  EXPECT_FALSE(authority.matches_source_faces(
      foreignFaces, static_cast<std::size_t>(mesh.V.rows())));
  directional::geometry::SourceChartTransitionGraph foreignTransitions(
      foreignFaces, authority, directional::geometry::empty_hard_feature_edges());
  EXPECT_FALSE(foreignTransitions.available());
}

TEST(SurfaceCellAuthorityContractCutover,
     AuthorityOnlyFaceRowPermutationRejectsExactTopologyBinding) {
  const directional::TriMesh mesh = make_disconnected_square_pair_mesh(false);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(
      static_cast<std::size_t>(mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(
      static_cast<std::size_t>(mesh.F.rows()), 0);
  const auto authority = directional::geometry::surface_cell_tracing_detail::
      build_source_topology_regions(mesh.F, options);
  ASSERT_TRUE(authority.has_value());
  ASSERT_TRUE(authority->matches_source_faces(
      mesh.F, static_cast<std::size_t>(mesh.V.rows())));

  Eigen::MatrixXi permuted = mesh.F;
  ASSERT_GE(permuted.rows(), 2);
  permuted.row(0).swap(permuted.row(1));
  EXPECT_FALSE(authority->matches_source_faces(
      permuted, static_cast<std::size_t>(mesh.V.rows())));
  directional::geometry::SourceChartTransitionGraph mismatched(
      permuted, authority.value(),
      directional::geometry::empty_hard_feature_edges());
  EXPECT_FALSE(mismatched.available());
}

using SurfaceTopologyRegionSemanticKey = std::tuple<
    directional::authority::SourceComponentId,
    std::vector<directional::geometry::SourceRegionFaceAuthority>,
    std::vector<directional::authority::IsolationSheetId>, int, int,
    std::vector<directional::authority::SourceEdgeTopologyKey>,
    std::vector<directional::authority::SourceEdgeTopologyKey>>;

SurfaceTopologyRegionSemanticKey surface_topology_region_semantic_key(
    const directional::geometry::SurfaceTopologyRegion &region) {
  return {region.component(), region.faces(), region.isolation_sheets(),
          region.euler_characteristic(), region.boundary_loop_count(),
          region.boundary_edges(), region.isolation_seams()};
}

TEST(SurfaceCellAuthorityContractCutover,
     ConsistentlyPermutedSourceMatrixAndAuthorityPreserveSemanticTopology) {
  const directional::TriMesh mesh = make_disconnected_square_pair_mesh(false);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(
      static_cast<std::size_t>(mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(
      static_cast<std::size_t>(mesh.F.rows()), 0);
  const auto forwardAuthority =
      directional::geometry::surface_cell_tracing_detail::
          build_source_topology_regions(mesh.F, options);
  ASSERT_TRUE(forwardAuthority.has_value());

  Eigen::MatrixXi permuted = mesh.F;
  ASSERT_GE(permuted.rows(), 4);
  permuted.row(0).swap(permuted.row(3));
  permuted.row(1).swap(permuted.row(2));
  const auto permutedAuthority =
      directional::geometry::surface_cell_tracing_detail::
          build_source_topology_regions(permuted, options);
  ASSERT_TRUE(permutedAuthority.has_value());
  EXPECT_TRUE(permutedAuthority->matches_source_faces(
      permuted, static_cast<std::size_t>(mesh.V.rows())));
  EXPECT_FALSE(forwardAuthority->matches_source_faces(
      permuted, static_cast<std::size_t>(mesh.V.rows())));

  const auto snapshot = [](const auto &authority) {
    std::multiset<SurfaceTopologyRegionSemanticKey> result;
    for (const auto &region : authority.regions()) {
      result.insert(surface_topology_region_semantic_key(region));
    }
    return result;
  };
  EXPECT_EQ(snapshot(forwardAuthority.value()),
            snapshot(permutedAuthority.value()));
}

TEST(SurfaceCellAuthorityContractCutover,
     FaceRowPermutationPreservesSemanticRegionIdentity) {
  const directional::TriMesh forwardMesh = make_disconnected_square_pair_mesh(false);
  const directional::TriMesh reverseMesh = make_disconnected_square_pair_mesh(true);
  const auto forwardField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          forwardMesh, constant_xy_raw_field(forwardMesh.F.rows()));
  const auto reverseField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          reverseMesh, constant_xy_raw_field(reverseMesh.F.rows()));
  const Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(forwardMesh.V.rows(), 0.5);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(
      static_cast<std::size_t>(forwardMesh.F.rows()), 0);
  options.sourceFaceSheets.assign(
      static_cast<std::size_t>(forwardMesh.F.rows()), 0);

  const auto forward = build_phase10_with_source_atlas(
      forwardMesh, forwardField, targetSize, options);
  const auto reverse = build_phase10_with_source_atlas(
      reverseMesh, reverseField, targetSize, options);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            forward.phaseFront.disposition());
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            reverse.phaseFront.disposition());

  const auto snapshot = [](const auto &network) {
    const auto &product = network.phaseFront.product();
    const auto &regions = product.sourceTopologyRegions().regions();
    const auto keyForRegion = [&](const auto regionId) {
      const auto found = std::find_if(
          regions.begin(), regions.end(),
          [&](const auto &region) { return region.id() == regionId; });
      if (found == regions.end()) {
        throw std::runtime_error("Produced consumer has no semantic region owner.");
      }
      return surface_topology_region_semantic_key(*found);
    };

    std::multiset<SurfaceTopologyRegionSemanticKey> regionKeys;
    std::multiset<SurfaceTopologyRegionSemanticKey> cellOwners;
    std::multiset<SurfaceTopologyRegionSemanticKey> edgeOwners;
    for (const auto &region : regions) {
      regionKeys.insert(surface_topology_region_semantic_key(region));
    }
    for (const auto &cell : product.cells()) {
      cellOwners.insert(keyForRegion(cell.sourceTopologyRegion));
    }
    for (const auto &edge : product.edges()) {
      edgeOwners.insert(keyForRegion(edge.sourceTopologyRegion));
    }
    return std::make_tuple(regionKeys, cellOwners, edgeOwners);
  };
  EXPECT_EQ(snapshot(forward), snapshot(reverse));
}

// Preserve the complete producer-owned A2b/A3/A4 ingress when altering only
// a region reference. Otherwise missing optional authority can reject before
// the intended InvalidCellRegion or InvalidEdgeRegion validator.
directional::geometry::SurfacePhaseFrontProduct::ConstructionResult
rebuild_checked_region_reference_product(
    const directional::TriMesh &mesh,
    const directional::geometry::SurfacePhaseFrontProduct &product,
    const directional::authority::FieldTransportAtlas &atlas,
    std::vector<directional::geometry::SurfaceFrontEdge> edges,
    std::vector<directional::geometry::SurfacePhaseFrontCell> cells) {
  return directional::geometry::SurfacePhaseFrontProduct::make(
      product.gridU(), product.gridV(), product.sourceTopologyRegions(),
      mesh.F, static_cast<std::size_t>(mesh.V.rows()), &atlas,
      product.isolationSeamTransportCertificates(), product.periodicHolonomies(),
      product.boundedDiskBoundaryPhases(), std::move(edges), product.events(),
      std::move(cells), product.conformityPlanReceipt(), product.hardFeatureEdges(),
      product.sourceFaceBranchRotations(), product.hardRailFieldTransitions(),
      product.hardRailRouteCertificates(), product.hardRailTerminalContacts(),
      product.hardRailClosedChains(), product.hardRailOpenChains());
}

TEST(SurfaceCellAuthorityContractCutover,
     ConflictingCellRegionFailsBeforeMaterialization) {
  const directional::TriMesh mesh = make_disconnected_square_pair_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  const Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(mesh.V.rows(), 0.5);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  const auto network = build_phase10_with_source_atlas(
      mesh, crossField, targetSize, options);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition());
  ASSERT_EQ(2U, network.phaseFront.product().sourceTopologyRegions().regions().size());
  ASSERT_FALSE(network.phaseFront.product().cells().empty());

  const auto &product = network.phaseFront.product();
  auto atlas = directional::authority::FieldTransportAtlas::make(
      mesh, product.sourceTopologyRegions(), product.hardFeatureEdges(), crossField);
  ASSERT_TRUE(atlas.has_value());
  const auto unchanged = rebuild_checked_region_reference_product(
      mesh, product, atlas.value(), product.edges(), product.cells());
  ASSERT_NE(nullptr, std::get_if<directional::geometry::SurfacePhaseFrontProduct>(
                         &unchanged))
      << "Original produced front must pass checked A4 before cell-region mutation";
  auto cells = product.cells();
  const auto regionCount = product.sourceTopologyRegions().regions().size();
  const auto missingRegion = directional::authority::TopologyRegionId::from_index(
      static_cast<std::int64_t>(regionCount), regionCount + 1U);
  ASSERT_TRUE(missingRegion.has_value());
  ASSERT_TRUE(std::none_of(
      product.sourceTopologyRegions().regions().begin(),
      product.sourceTopologyRegions().regions().end(),
      [&](const auto &region) { return region.id() == missingRegion.value(); }));
  cells.front().sourceTopologyRegion = missingRegion.value();
  const auto rejected = rebuild_checked_region_reference_product(
      mesh, product, atlas.value(), product.edges(), std::move(cells));
  const auto *error =
      std::get_if<directional::geometry::SurfacePhaseFrontProductError>(&rejected);
  ASSERT_NE(nullptr, error);
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontProductErrorCode::
                InvalidCellRegion,
            error->code);
}

TEST(SurfaceCellAuthorityContractCutover,
     ConflictingEdgeRegionFailsBeforeMaterialization) {
  const directional::TriMesh mesh = make_disconnected_square_pair_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  const Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(mesh.V.rows(), 0.5);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  const auto network = build_phase10_with_source_atlas(
      mesh, crossField, targetSize, options);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition());
  ASSERT_EQ(2U, network.phaseFront.product().sourceTopologyRegions().regions().size());
  ASSERT_FALSE(network.phaseFront.product().edges().empty());

  const auto &product = network.phaseFront.product();
  auto atlas = directional::authority::FieldTransportAtlas::make(
      mesh, product.sourceTopologyRegions(), product.hardFeatureEdges(), crossField);
  ASSERT_TRUE(atlas.has_value());
  const auto unchanged = rebuild_checked_region_reference_product(
      mesh, product, atlas.value(), product.edges(), product.cells());
  ASSERT_NE(nullptr, std::get_if<directional::geometry::SurfacePhaseFrontProduct>(
                         &unchanged))
      << "Original produced front must pass checked A4 before edge-region mutation";
  auto edges = product.edges();
  const auto current = edges.front().sourceTopologyRegion;
  const auto replacement = std::find_if(
      product.sourceTopologyRegions().regions().begin(),
      product.sourceTopologyRegions().regions().end(),
      [&](const auto &region) { return region.id() != current; });
  ASSERT_NE(product.sourceTopologyRegions().regions().end(), replacement);
  edges.front().sourceTopologyRegion = replacement->id();
  const auto rejected = rebuild_checked_region_reference_product(
      mesh, product, atlas.value(), std::move(edges), product.cells());
  const auto *error =
      std::get_if<directional::geometry::SurfacePhaseFrontProductError>(&rejected);
  ASSERT_NE(nullptr, error);
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontProductErrorCode::
                InvalidEdgeRegion,
            error->code);
}

TEST(SurfaceCellAuthorityContractCutover,
     RequiredRegionReferencesCannotPublishMissingAuthority) {
  using PhaseFrontProduct = directional::geometry::SurfacePhaseFrontProduct;
  using PhaseFrontResult = directional::geometry::SurfacePhaseFrontResult;
  using PeriodicHolonomy = directional::geometry::SurfacePeriodicHolonomy;
  using IsolationCertificate =
      directional::geometry::SurfaceIsolationSeamTransportCertificate;
  using Materializer = directional::pipeline::AuthoritativePhaseFrontMeshResult (*)(
      const Eigen::MatrixXd &, const Eigen::MatrixXi &,
      const PhaseFrontProduct &);

  static_assert(!std::is_default_constructible_v<
                directional::geometry::SurfacePhaseFrontCell>);
  static_assert(!std::is_default_constructible_v<
                directional::geometry::SurfaceFrontEdge>);
  static_assert(!std::is_default_constructible_v<PeriodicHolonomy>);
  static_assert(!std::is_default_constructible_v<IsolationCertificate>);
  static_assert(!std::is_default_constructible_v<PhaseFrontProduct>);
  static_assert(!std::is_default_constructible_v<
                directional::geometry::SourceTopologyRegions>);
  static_assert(!std::is_constructible_v<
                PhaseFrontProduct, directional::geometry::SourceTopologyRegions>);
  static_assert(!std::is_default_constructible_v<
                directional::geometry::SurfaceBoundedDiskBoundaryPhase>);

  static_assert(std::is_same_v<
                decltype(std::declval<PhaseFrontResult &>().product()),
                const PhaseFrontProduct &>);
  static_assert(std::is_same_v<
                decltype(std::declval<PhaseFrontResult &>().produced_product()),
                const PhaseFrontProduct *>);
  static_assert(std::is_same_v<
                decltype(std::declval<const PhaseFrontProduct &>().edges()),
                const std::vector<directional::geometry::SurfaceFrontEdge> &>);
  static_assert(std::is_same_v<
                decltype(std::declval<const PeriodicHolonomy &>().action()),
                const directional::authority::GridAutomorphism &>);
  static_assert(std::is_same_v<
                decltype(&directional::pipeline::build_authoritative_phase_front_mesh),
                Materializer>);
}

TEST(SurfaceCellAuthorityContractCutover,
     MaterializerConsumesPublishedTopologyRegionsExactlyOnce) {
  const directional::TriMesh mesh = make_disconnected_square_pair_mesh();
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          mesh, constant_xy_raw_field(mesh.F.rows()));
  const Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(mesh.V.rows(), 0.5);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  const auto network = build_phase10_with_source_atlas(
      mesh, crossField, targetSize, options);
  ASSERT_EQ(directional::geometry::SurfaceCellProducerDisposition::Produced,
            network.phaseFront.disposition());

  const auto materialized = directional::pipeline::build_authoritative_phase_front_mesh(
      mesh.V, mesh.F, network.phaseFront.product());
  ASSERT_TRUE(materialized.success) << materialized.failure;
  EXPECT_EQ(network.phaseFront.product().sourceTopologyRegions().regions().size(),
            materialized.consumedTopologyRegions);
  EXPECT_EQ(static_cast<std::size_t>(mesh.F.rows()),
            network.phaseFront.product().sourceTopologyRegions().face_count());
}


TEST(SurfaceCellAuthorityContractCutover,
     AcceptedBoundaryRoundingReproducesTemplatePair) {
  using namespace directional;
  using namespace directional::geometry::surface_cell_tracing_detail;
  Eigen::MatrixXi faces(4, 3);
  faces << 0, 1, 4,
           0, 1, 7,
           0, 4, 7,
           1, 7, 4;
  const auto edge = test_source_edge_topology(1, 4);
  const auto parameter = authority::FieldExactRational::from_double_exact(
      0x1.9999999999999p-3);
  ASSERT_TRUE(parameter);
  const auto forward = accepted_boundary_trace_point(
      faces, 0, 1, 4, *parameter, edge);
  const auto reverse = accepted_boundary_trace_point(
      faces, 3, 4, 1, *parameter, edge);
  ASSERT_TRUE(forward);
  ASSERT_TRUE(reverse);
  ASSERT_TRUE(forward->exactPoint);
  ASSERT_TRUE(reverse->exactPoint);
  EXPECT_EQ(forward->exactPoint, reverse->exactPoint);
  const auto same_bits = [](double a, double b) {
    return std::bit_cast<std::uint64_t>(a) ==
           std::bit_cast<std::uint64_t>(b);
  };
  EXPECT_TRUE(same_bits(forward->barycentric[0], 0.0));
  EXPECT_TRUE(same_bits(forward->barycentric[1], 0x1.999999999999ap-1));
  EXPECT_TRUE(same_bits(forward->barycentric[2], 0x1.9999999999999p-3));
  EXPECT_TRUE(same_bits(reverse->barycentric[0], 0x1.999999999999ap-1));
  EXPECT_TRUE(same_bits(reverse->barycentric[1], 0.0));
  EXPECT_TRUE(same_bits(reverse->barycentric[2], 0x1.9999999999998p-3));
  for (const auto boundary : {0, 1}) {
    const auto endpoint = accepted_boundary_trace_point(
        faces, 0, 1, 4,
        authority::FieldExactRational::from_integer(boundary), edge);
    ASSERT_TRUE(endpoint);
    // An endpoint carries its exact source vertex, not an edge witness.
    ASSERT_TRUE(endpoint->exactPoint);
    EXPECT_EQ(*endpoint->exactPoint,
              authority::ExactSourcePoint{boundary == 0 ? edge.first()
                                                         : edge.second()});
  }
}

TEST(SurfaceCellAuthorityContractCutover,
     AcceptedBoundaryPublishesNearestBinary64ForRoundingUpParameter) {
  using namespace directional;
  using namespace directional::geometry::surface_cell_tracing_detail;
  Eigen::MatrixXi faces(4, 3);
  faces << 0, 1, 4,
           0, 1, 7,
           0, 4, 7,
           1, 7, 4;
  const auto edge = test_source_edge_topology(1, 4);
  // 5/6 = 1.101010...b * 2^-1. The bits after the 52nd fraction bit are 2/3 of
  // an ulp, so the nearest binary64 rounds up to 0x1.aaaaaaaaaaaabp-1 while
  // truncation keeps 0x1.aaaaaaaaaaaaap-1.
  const auto parameter = authority::FieldExactRational::from_ratio(5, 6);
  ASSERT_TRUE(parameter);
  const auto forward = accepted_boundary_trace_point(
      faces, 0, 1, 4, *parameter, edge);
  ASSERT_TRUE(forward);
  const auto same_bits = [](double a, double b) {
    return std::bit_cast<std::uint64_t>(a) ==
           std::bit_cast<std::uint64_t>(b);
  };
  EXPECT_TRUE(same_bits(forward->barycentric[2], 0x1.aaaaaaaaaaaabp-1));
  EXPECT_FALSE(same_bits(forward->barycentric[2], 0x1.aaaaaaaaaaaaap-1));
}

TEST(SurfaceCellAuthorityContractCutover,
     ExactInteriorWitnessBindsOnlyItsOwnRounding) {
  using namespace directional;
  using namespace directional::geometry::surface_cell_tracing_detail;
  Eigen::MatrixXi faces(5, 3);
  faces << 0, 1, 4,
           0, 1, 7,
           0, 4, 7,
           1, 7, 4,
           0, 6, 7;
  const auto edge = test_source_edge_topology(1, 4);
  const auto parameter = authority::FieldExactRational::from_double_exact(
      0x1.9999999999999p-3);
  const auto otherParameter = authority::FieldExactRational::from_double_exact(
      0x1.9999999999998p-3);
  ASSERT_TRUE(parameter);
  ASSERT_TRUE(otherParameter);
  const auto forward = accepted_boundary_trace_point(
      faces, 0, 1, 4, *parameter, edge);
  const auto reverse = accepted_boundary_trace_point(
      faces, 3, 4, 1, *parameter, edge);
  ASSERT_TRUE(forward);
  ASSERT_TRUE(reverse);
  ASSERT_TRUE(exact_interior_witness_binds(*forward, faces, edge));
  ASSERT_TRUE(exact_interior_witness_binds(*reverse, faces, edge));

  auto altered = *forward;
  altered.barycentric[2] = std::nextafter(altered.barycentric[2], 1.0);
  EXPECT_FALSE(exact_interior_witness_binds(altered, faces, edge));
  EXPECT_FALSE(exact_interior_witness_binds(
      *forward, faces, test_source_edge_topology(4, 7)));
  altered = *forward;
  std::get<authority::ExactSourceEdgePoint>(*altered.exactPoint).parameter =
      *otherParameter;
  EXPECT_FALSE(exact_interior_witness_binds(altered, faces, edge));
  altered = *forward;
  altered.face = 4;
  EXPECT_FALSE(exact_interior_witness_binds(altered, faces, edge));
  altered = *forward;
  altered.exactPoint.reset();
  EXPECT_FALSE(exact_interior_witness_binds(altered, faces, edge));
}

TEST(SurfaceCellAuthorityContractCutover,
     ExactVertexCarrierIsTheCornerVertexNotARoundedWeight) {
  using namespace directional;
  using namespace directional::geometry::surface_cell_tracing_detail;
  Eigen::MatrixXi faces(4, 3);
  faces << 0, 1, 4,
           0, 1, 7,
           0, 4, 7,
           1, 7, 4;
  // The largest source vertex is 7, so the extent is 8.
  const auto vertexId = [](const std::int64_t index) {
    return authority::SourceVertexId::from_index(index, 8U).value();
  };
  // Vertex 4 is corner 2 of face 0 = (0, 1, 4).
  const auto corner = vertex_point_in_face(faces, 0, 4);
  ASSERT_TRUE(corner.exactPoint.has_value());
  EXPECT_EQ(*corner.exactPoint, authority::ExactSourcePoint{vertexId(4)});
  EXPECT_EQ(corner.barycentric[0], 0.0);
  EXPECT_EQ(corner.barycentric[1], 0.0);
  EXPECT_EQ(corner.barycentric[2], 1.0);

  // Vertex 7 is incident to faces 1, 2 and 3. The front face is 1 = (0, 1, 7),
  // where 7 is corner 2.
  std::vector<std::vector<int>> incident(8);
  incident[7] = {1, 2, 3};
  const auto byIncidence = vertex_point(7, incident, faces);
  EXPECT_EQ(byIncidence.face, 1);
  ASSERT_TRUE(byIncidence.exactPoint.has_value());
  EXPECT_EQ(*byIncidence.exactPoint, authority::ExactSourcePoint{vertexId(7)});

  // Vertex 1 is not a corner of face 2 = (0, 4, 7), so no exact carrier is set.
  const auto absent = vertex_point_in_face(faces, 2, 1);
  EXPECT_FALSE(absent.exactPoint.has_value());
}

TEST(SurfaceCellAuthorityContractCutover,
     EdgeReversalMapsTheExactParameterToOneMinusT) {
  using namespace directional;
  using namespace directional::geometry::surface_cell_tracing_detail;
  Eigen::MatrixXi faces(4, 3);
  faces << 0, 1, 4,
           0, 1, 7,
           0, 4, 7,
           1, 7, 4;
  const auto edge = test_source_edge_topology(1, 4);
  const auto vertexId = [](const std::int64_t index) {
    return authority::SourceVertexId::from_index(index, 8U).value();
  };
  // Face 0 = (0, 1, 4) walks 1 -> 4, so the parameter is the coefficient of 4.
  // Face 3 = (1, 7, 4) walks 4 -> 1, so its parameter is 1 - t.
  const std::array<std::array<std::int64_t, 2>, 4> cases{
      std::array<std::int64_t, 2>{0, 1}, std::array<std::int64_t, 2>{1, 2},
      std::array<std::int64_t, 2>{1, 1}, std::array<std::int64_t, 2>{1, 4}};
  for (const auto &[numerator, denominator] : cases) {
    SCOPED_TRACE(numerator * 10 + denominator);
    const auto t = authority::FieldExactRational::from_ratio(
        numerator, denominator).value();
    const double tDouble = static_cast<double>(numerator) /
                           static_cast<double>(denominator);
    const auto forward = accepted_boundary_trace_point(faces, 0, 1, 4, t, edge);
    const auto reverse = accepted_boundary_trace_point(faces, 3, 4, 1, t, edge);
    ASSERT_TRUE(forward);
    ASSERT_TRUE(reverse);
    ASSERT_TRUE(forward->exactPoint);
    // Both views name one canonical source point.
    EXPECT_EQ(forward->exactPoint, reverse->exactPoint);
    if (numerator == 0) {
      EXPECT_EQ(*forward->exactPoint, authority::ExactSourcePoint{vertexId(1)});
    } else if (numerator == denominator) {
      EXPECT_EQ(*forward->exactPoint, authority::ExactSourcePoint{vertexId(4)});
    } else {
      const authority::ExactSourcePoint expected{
          authority::ExactSourceEdgePoint{edge, t}};
      EXPECT_EQ(*forward->exactPoint, expected);
    }
    // Binary64 views of the same walk: forward weight on 4 is t; reverse weight
    // on 1 is 1 - t, and on 4 is t.
    EXPECT_EQ(forward->barycentric[2], tDouble);
    EXPECT_EQ(forward->barycentric[1], 1.0 - tDouble);
    EXPECT_EQ(reverse->barycentric[0], 1.0 - tDouble);
    EXPECT_EQ(reverse->barycentric[2], tDouble);
  }
}

TEST(SurfaceCellAuthorityContractCutover,
     ExactCarrierKeepsTheExactParameterNotItsRoundedValue) {
  using namespace directional;
  using namespace directional::geometry::surface_cell_tracing_detail;
  Eigen::MatrixXi faces(4, 3);
  faces << 0, 1, 4,
           0, 1, 7,
           0, 4, 7,
           1, 7, 4;
  const auto edge = test_source_edge_topology(1, 4);
  // 1/3 has no binary64 value, so a carrier rebuilt from the rounded weight
  // would differ from the exact parameter.
  const auto third = authority::FieldExactRational::from_ratio(1, 3).value();
  const auto point = accepted_boundary_trace_point(faces, 0, 1, 4, third, edge);
  ASSERT_TRUE(point);
  ASSERT_TRUE(point->exactPoint);
  const auto *carried = std::get_if<authority::ExactSourceEdgePoint>(&*point->exactPoint);
  ASSERT_NE(carried, nullptr);
  EXPECT_EQ(carried->parameter, third);
  const double rounded = static_cast<double>(third.to_double());
  const auto fromRounded = authority::FieldExactRational::from_double_exact(rounded);
  ASSERT_TRUE(fromRounded.has_value());
  EXPECT_NE(carried->parameter, *fromRounded);
  EXPECT_EQ(point->barycentric[2], rounded);
}

TEST(SurfaceCellAuthorityContractCutover,
     OneBinary64StepOffAnEndpointStaysOnTheEdge) {
  using namespace directional;
  using namespace directional::geometry::surface_cell_tracing_detail;
  Eigen::MatrixXi faces(4, 3);
  faces << 0, 1, 4,
           0, 1, 7,
           0, 4, 7,
           1, 7, 4;
  const auto edge = test_source_edge_topology(1, 4);
  // One binary64 step above zero, and its mirror below one. Both are exact
  // interior points of the edge, so neither may collapse to a vertex.
  const auto step = authority::FieldExactRational::from_double_exact(
      std::numeric_limits<double>::denorm_min());
  ASSERT_TRUE(step.has_value());
  const auto mirror = authority::FieldExactRational::from_integer(1) - *step;
  for (const auto &parameter : {*step, mirror}) {
    const auto point = accepted_boundary_trace_point(faces, 0, 1, 4, parameter, edge);
    ASSERT_TRUE(point);
    ASSERT_TRUE(point->exactPoint);
    const authority::ExactSourcePoint expected{
        authority::ExactSourceEdgePoint{edge, parameter}};
    EXPECT_EQ(*point->exactPoint, expected);
  }
}

TEST(SurfaceCellAuthorityContractCutover,
     WidthBeyondTheLocalLimitRefusesBeforeARoundedPointIsBuilt) {
  using namespace directional;
  using namespace directional::geometry::surface_cell_tracing_detail;
  Eigen::MatrixXi faces(4, 3);
  faces << 0, 1, 4,
           0, 1, 7,
           0, 4, 7,
           1, 7, 4;
  const auto edge = test_source_edge_topology(1, 4);
  const auto two = authority::FieldExactRational::from_integer(2);
  // A parameter of width `bits`: (2^(n-1) + 1) / 2^n with n = bits - 1. The
  // numerator is odd, so the reduced width is the denominator's, bits.
  const auto widthParameter = [&two](const std::size_t bits) {
    const std::size_t n = bits - 1U;
    auto denominator = authority::FieldExactRational::from_integer(1);
    for (std::size_t i = 0U; i < n; ++i) denominator = denominator * two;
    auto numerator = authority::FieldExactRational::from_integer(1);
    for (std::size_t i = 0U; i + 1U < n; ++i) numerator = numerator * two;
    numerator = numerator + authority::FieldExactRational::from_integer(1);
    return numerator / denominator;
  };
  const std::size_t limit = kFieldExactContinuationMagnitudeBits;
  ASSERT_EQ(widthParameter(limit + 1U).magnitude_bits(), limit + 1U);
  ASSERT_EQ(widthParameter(limit).magnitude_bits(), limit);
  EXPECT_FALSE(accepted_boundary_trace_point(
      faces, 0, 1, 4, widthParameter(limit + 1U), edge));
  // The producer path records the typed reason; 4096 bits records none.
  std::optional<directional::geometry::SurfacePhaseFrontFailureReason> refusal;
  EXPECT_FALSE(accepted_boundary_trace_point_or_refusal(
      faces, 0, 1, 4, widthParameter(limit + 1U), edge, refusal));
  ASSERT_TRUE(refusal.has_value());
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontFailureReason::
                BoundaryParameterMagnitudeExceeded,
            *refusal);
  std::optional<directional::geometry::SurfacePhaseFrontFailureReason>
      keptRefusal;
  EXPECT_TRUE(accepted_boundary_trace_point_or_refusal(
      faces, 0, 1, 4, widthParameter(limit), edge, keptRefusal));
  EXPECT_FALSE(keptRefusal.has_value());
  const auto atLimit = accepted_boundary_trace_point(
      faces, 0, 1, 4, widthParameter(limit), edge);
  ASSERT_TRUE(atLimit);
  EXPECT_TRUE(atLimit->exactPoint.has_value());
  const auto underLimit = accepted_boundary_trace_point(
      faces, 0, 1, 4, widthParameter(limit - 1U), edge);
  ASSERT_TRUE(underLimit);
  EXPECT_TRUE(underLimit->exactPoint.has_value());
}

TEST(SurfaceCellAuthorityContractCutover,
     OneUlpDistinctCrossingsKeepDistinctWitnesses) {
  using namespace directional;
  using namespace directional::geometry::surface_cell_tracing_detail;
  Eigen::MatrixXi faces(1, 3);
  faces << 0, 1, 4;
  const auto edge = test_source_edge_topology(1, 4);
  const auto firstParameter = authority::FieldExactRational::from_double_exact(
      0x1.9999999999999p-3);
  const auto secondParameter = authority::FieldExactRational::from_double_exact(
      0x1.999999999999ap-3);
  ASSERT_TRUE(firstParameter);
  ASSERT_TRUE(secondParameter);
  const auto first = accepted_boundary_trace_point(
      faces, 0, 1, 4, *firstParameter, edge);
  const auto second = accepted_boundary_trace_point(
      faces, 0, 1, 4, *secondParameter, edge);
  ASSERT_TRUE(first);
  ASSERT_TRUE(second);
  ASSERT_TRUE(first->exactPoint);
  ASSERT_TRUE(second->exactPoint);
  EXPECT_NE(first->exactPoint, second->exactPoint);
  EXPECT_TRUE(exact_interior_witness_binds(*first, faces, edge));
  EXPECT_TRUE(exact_interior_witness_binds(*second, faces, edge));
  auto firstWithSecondWitness = *first;
  firstWithSecondWitness.exactPoint = second->exactPoint;
  auto secondWithFirstWitness = *second;
  secondWithFirstWitness.exactPoint = first->exactPoint;
  EXPECT_FALSE(exact_interior_witness_binds(
      firstWithSecondWitness, faces, edge));
  EXPECT_FALSE(exact_interior_witness_binds(
      secondWithFirstWitness, faces, edge));
}

TEST(SurfaceCellAuthorityContractCutover,
     ExactWitnessIdentifiesTemplateInteriorPair) {
  using namespace directional;
  using namespace directional::geometry::surface_cell_tracing_detail;
  Eigen::MatrixXi faces(4, 3);
  faces << 0, 1, 4,
           0, 1, 7,
           0, 4, 7,
           1, 7, 4;
  const auto edge = test_source_edge_topology(1, 4);
  const auto p = authority::FieldExactRational::from_ratio(1, 5);
  ASSERT_TRUE(p);
  const auto forward = accepted_boundary_trace_point(
      faces, 0, 1, 4, *p, edge);
  const auto reverse = accepted_boundary_trace_point(
      faces, 3, 4, 1, *p, edge);
  ASSERT_TRUE(forward);
  ASSERT_TRUE(reverse);
  ASSERT_TRUE(forward->exactPoint);
  ASSERT_TRUE(reverse->exactPoint);
  ASSERT_TRUE(exact_interior_witness_binds(*forward, faces, edge));
  ASSERT_TRUE(exact_interior_witness_binds(*reverse, faces, edge));
  EXPECT_TRUE(same_interior_carrier_point(*forward, *reverse, faces, edge));

  auto forwardWithoutWitness = *forward;
  auto reverseWithoutWitness = *reverse;
  forwardWithoutWitness.exactPoint.reset();
  reverseWithoutWitness.exactPoint.reset();
  EXPECT_FALSE(same_interior_carrier_point(
      forwardWithoutWitness, reverseWithoutWitness, faces, edge));
}

TEST(SurfaceCellAuthorityContractCutover,
     ExactWitnessRejectsDistinctValuesWithEqualDoubles) {
  using namespace directional;
  using namespace directional::geometry::surface_cell_tracing_detail;
  Eigen::MatrixXi faces(4, 3);
  faces << 0, 1, 4,
           0, 1, 7,
           0, 4, 7,
           1, 7, 4;
  const auto edge = test_source_edge_topology(1, 4);
  const auto p = authority::FieldExactRational::from_ratio(1, 5);
  ASSERT_TRUE(p);
  const auto q = authority::FieldExactRational::from_double_exact(
      static_cast<double>(p->to_double()));
  ASSERT_TRUE(q);
  ASSERT_NE(*p, *q);
  const auto first = accepted_boundary_trace_point(
      faces, 3, 4, 1, *p, edge);
  const auto second = accepted_boundary_trace_point(
      faces, 3, 4, 1, *q, edge);
  ASSERT_TRUE(first);
  ASSERT_TRUE(second);
  ASSERT_TRUE(exact_interior_witness_binds(*first, faces, edge));
  ASSERT_TRUE(exact_interior_witness_binds(*second, faces, edge));
  for (int corner = 0; corner < 3; ++corner) {
    EXPECT_EQ(std::bit_cast<std::uint64_t>(first->barycentric[corner]),
              std::bit_cast<std::uint64_t>(second->barycentric[corner]));
  }
  EXPECT_FALSE(same_interior_carrier_point(*first, *second, faces, edge));
  auto firstWithoutWitness = *first;
  auto secondWithoutWitness = *second;
  firstWithoutWitness.exactPoint.reset();
  secondWithoutWitness.exactPoint.reset();
  EXPECT_TRUE(same_interior_carrier_point(
      firstWithoutWitness, secondWithoutWitness, faces, edge));
}

TEST(SurfaceCellAuthorityContractCutover,
     ExactWitnessUnboundFailsClosedAndMixedKeepsLegacy) {
  using namespace directional;
  using namespace directional::geometry::surface_cell_tracing_detail;
  Eigen::MatrixXi faces(4, 3);
  faces << 0, 1, 4,
           0, 1, 7,
           0, 4, 7,
           1, 7, 4;
  const auto edge = test_source_edge_topology(1, 4);
  const auto p = authority::FieldExactRational::from_ratio(1, 5);
  ASSERT_TRUE(p);
  const auto forward = accepted_boundary_trace_point(
      faces, 0, 1, 4, *p, edge);
  const auto reverse = accepted_boundary_trace_point(
      faces, 3, 4, 1, *p, edge);
  const auto forwardInFace3 = accepted_boundary_trace_point(
      faces, 3, 1, 4, *p, edge);
  ASSERT_TRUE(forward);
  ASSERT_TRUE(reverse);
  ASSERT_TRUE(forwardInFace3);
  auto corrupted = *reverse;
  corrupted.barycentric[2] = std::nextafter(corrupted.barycentric[2], 0.0);
  EXPECT_NE(std::bit_cast<std::uint64_t>(corrupted.barycentric[2]),
            std::bit_cast<std::uint64_t>(reverse->barycentric[2]));
  EXPECT_NE(std::bit_cast<std::uint64_t>(corrupted.barycentric[2]),
            std::bit_cast<std::uint64_t>(forwardInFace3->barycentric[2]));
  EXPECT_FALSE(exact_interior_witness_binds(corrupted, faces, edge));
  EXPECT_FALSE(same_interior_carrier_point(*reverse, corrupted, faces, edge));

  auto otherImage = *reverse;
  otherImage.barycentric = forwardInFace3->barycentric;
  EXPECT_TRUE(exact_interior_witness_binds(otherImage, faces, edge));
  EXPECT_TRUE(same_interior_carrier_point(*reverse, otherImage, faces, edge));

  const auto wrongEdge = test_source_edge_topology(4, 7);
  const auto edge47 = accepted_boundary_trace_point(
      faces, 3, 4, 7, *p, wrongEdge);
  ASSERT_TRUE(edge47);
  ASSERT_TRUE(edge47->exactPoint);
  EXPECT_FALSE(exact_interior_witness_binds(*edge47, faces, edge));
  EXPECT_FALSE(same_interior_carrier_point(*reverse, *edge47, faces, edge));

  auto reverseWithoutWitness = *reverse;
  reverseWithoutWitness.exactPoint.reset();
  EXPECT_FALSE(same_interior_carrier_point(
      *forward, reverseWithoutWitness, faces, edge));
  EXPECT_TRUE(same_interior_carrier_point(
      *reverse, reverseWithoutWitness, faces, edge));
}

TEST(SurfaceCellsPhase10, QuadSelfIntersectionDoesNotDependOnCornerOrder) {
  // Corners 0-3: a non-planar quad whose crossing, seen along its first
  // triangle's normal, appeared for the reversed cycle only. Corners 4-7: a
  // twisted quad from the CB92 Vase completed mesh whose opposite edges cross
  // in its own plane but not along the coordinate axis nearest its normal.
  // Corners 8-11: a symmetric planar bow-tie with zero vector area. A
  // validity verdict must not depend on where a cycle starts or which way it
  // runs, and both crossing quads fail in every order (RA-208, RA-209).
  Eigen::MatrixXd vertices(12, 3);
  vertices << 0.0, 0.0, 0.0, 3.0, 1.0, 0.0, 2.0, 2.0, 1.0, -4.0, -3.0, -3.0,
      -0.17542684861736774, 1.1803095815696305, -0.11279117483668762,
      -0.1778677436400376, 1.1785769999861855, -0.11315809959938455,
      -0.16560114040051754, 1.1940129948811948, -0.10997860050669725,
      -0.16554393196104053, 1.1956754839538677, -0.10957741066081621,
      10.0, 0.0, 0.0, 11.0, 1.0, 0.0, 11.0, 0.0, 0.0, 10.0, 1.0, 0.0;
  const auto self_intersects = [&](const std::array<int, 4> &cycle) {
    Eigen::MatrixXi face(1, 4);
    face << cycle[0], cycle[1], cycle[2], cycle[3];
    return has_code(
        directional::validation::MeshValidator::validate_surface_mesh(vertices,
                                                                      face),
        MeshValidationFailureCode::SelfIntersectingFace);
  };
  const auto orders = [](const std::array<int, 4> &cycle) {
    std::vector<std::array<int, 4>> result;
    for (int start = 0; start < 4; ++start) {
      result.push_back({cycle[start], cycle[(start + 1) % 4],
                        cycle[(start + 2) % 4], cycle[(start + 3) % 4]});
      result.push_back({cycle[start], cycle[(start + 3) % 4],
                        cycle[(start + 2) % 4], cycle[(start + 1) % 4]});
    }
    return result;
  };

  const bool skew = self_intersects({0, 1, 2, 3});
  for (const auto &cycle : orders({0, 1, 2, 3})) {
    EXPECT_EQ(skew, self_intersects(cycle))
        << cycle[0] << ' ' << cycle[1] << ' ' << cycle[2] << ' ' << cycle[3];
  }
  for (const std::array<int, 4> &crossing :
       {std::array<int, 4>{4, 5, 6, 7}, std::array<int, 4>{8, 9, 10, 11}}) {
    for (const auto &cycle : orders(crossing)) {
      EXPECT_TRUE(self_intersects(cycle))
          << cycle[0] << ' ' << cycle[1] << ' ' << cycle[2] << ' ' << cycle[3];
    }
  }
}

} // namespace

namespace {

// An exact source point by coordinates instead of vertex numbering: each
// (vertex position, weight) term, merged by position, zero weights dropped,
// sorted. Component vertex numbering follows face order, positions do not.
using CanonicalSourcePoint = std::vector<std::pair<std::array<double, 3>, ENumber>>;

CanonicalSourcePoint canonical_source_point(const Eigen::MatrixXd &vertices,
                                            const directional::authority::ExactSourcePoint &point) {
  using Rational = directional::authority::FieldExactRational;
  std::vector<std::pair<std::size_t, Rational>> terms;
  if (const auto *vertex = std::get_if<directional::authority::SourceVertexId>(&point)) {
    terms.push_back({vertex->index(), Rational::from_integer(1)});
  } else if (const auto *edge = std::get_if<directional::authority::ExactSourceEdgePoint>(&point)) {
    terms.push_back({edge->edge.first().index(), Rational::from_integer(1) - edge->parameter});
    terms.push_back({edge->edge.second().index(), edge->parameter});
  } else {
    const auto &face = std::get<directional::authority::ExactSourceFacePoint>(point);
    for (std::size_t k = 0U; k < 3U; ++k) {
      terms.push_back({face.face.vertices()[k].index(), face.barycentric[k]});
    }
  }
  std::map<std::array<double, 3>, ENumber> merged;
  for (const auto &[vertex, weight] : terms) {
    const auto row = static_cast<Eigen::Index>(vertex);
    const std::array<double, 3> position{vertices(row, 0), vertices(row, 1), vertices(row, 2)};
    const ENumber value(weight.exact_numerator(), weight.exact_denominator());
    const auto [entry, inserted] = merged.emplace(position, value);
    if (!inserted) entry->second = entry->second + value;
  }
  CanonicalSourcePoint canonical;
  for (const auto &[position, weight] : merged) {
    if (weight != ENumber(EInt(0))) canonical.push_back({position, weight});
  }
  return canonical;
}

// A region's boundary as its cycle of canonical path points in walk order,
// started at its least rotation (orientation kept).
std::vector<CanonicalSourcePoint> canonical_region_boundary(
    const directional::geometry::GlobalTopologyPlan &plan,
    const directional::geometry::GlobalTopologyRegion &region, const Eigen::MatrixXd &vertices) {
  std::vector<CanonicalSourcePoint> cycle;
  for (const auto &oriented : region.boundary) {
    const auto *arc = plan.find_arc(oriented.arc);
    if (arc == nullptr) return {};
    const bool forward = oriented.orientation == directional::authority::Orientation::Forward;
    const auto &path = arc->sourcePath;
    for (std::size_t i = 0U; i < path.size(); ++i) {
      const auto &piece = path[forward ? i : path.size() - 1U - i];
      cycle.push_back(canonical_source_point(vertices, forward ? piece.first : piece.second));
    }
  }
  std::vector<CanonicalSourcePoint> least = cycle;
  for (std::size_t start = 1U; start < cycle.size(); ++start) {
    std::vector<CanonicalSourcePoint> rotated(cycle.begin() + static_cast<std::ptrdiff_t>(start),
                                              cycle.end());
    rotated.insert(rotated.end(), cycle.begin(),
                   cycle.begin() + static_cast<std::ptrdiff_t>(start));
    if (rotated < least) least = std::move(rotated);
  }
  return least;
}

// A plan's regions: their ids in plan order and each region's canonical
// boundary.
struct PlanRegionBoundaries {
  std::vector<std::size_t> ids;
  std::vector<std::vector<CanonicalSourcePoint>> boundaries;

  bool operator==(const PlanRegionBoundaries &) const = default;
};

// Per component (keyed by its sorted vertex positions): its plan's regions.
using ComponentRegionBoundaries =
    std::map<std::vector<std::array<double, 3>>, PlanRegionBoundaries>;

ComponentRegionBoundaries plan_region_boundaries(const directional::TriMesh &mesh,
                                                 std::size_t &componentsWithoutPlan) {
  const auto crossField = directional::pipeline::finalize_surface_cell_raw_cross_field(
      mesh, constant_xy_raw_field(mesh.F.rows()));
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy = directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  add_rectangular_midline_hard_feature(options, 1);
  options.parallelizeComponents = true;
  options.maxComponentThreads = 2;
  options.lengthRatio = 0.2;
  ComponentRegionBoundaries boundaries;
  componentsWithoutPlan = 0U;
  (void)directional::pipeline::remesh_pipeline_detail::
      remesh_surface_cell_components_from_cross_field_counterfactual(
          mesh.V, mesh.F, crossField, options,
          [&](const std::size_t, directional::pipeline::RemeshResult &componentResult,
              directional::pipeline::remesh_pipeline_detail::SurfaceCellComponentStageProducts
                  &stageProducts) {
            if (!stageProducts.globalTopologyPlan) {
              ++componentsWithoutPlan;
              return;
            }
            const Eigen::MatrixXd &vertices = componentResult.surfaceCellContext.sourceMesh.V;
            std::vector<std::array<double, 3>> key;
            for (Eigen::Index v = 0; v < vertices.rows(); ++v) {
              key.push_back({vertices(v, 0), vertices(v, 1), vertices(v, 2)});
            }
            std::sort(key.begin(), key.end());
            auto &regions = boundaries[key];
            for (const auto &region : stageProducts.globalTopologyPlan->regions()) {
              regions.ids.push_back(region.id.index());
              regions.boundaries.push_back(
                  canonical_region_boundary(*stageProducts.globalTopologyPlan, region, vertices));
            }
          });
  return boundaries;
}

std::string canonical_boundary_text(const std::vector<CanonicalSourcePoint> &boundary) {
  std::ostringstream out;
  out.precision(17);
  out << '[';
  for (const auto &point : boundary) {
    out << " {";
    for (const auto &[position, weight] : point) {
      out << " (" << position[0] << ',' << position[1] << ',' << position[2] << ")*"
          << weight.raw().get_str();
    }
    out << " }";
  }
  out << " ]";
  return out.str();
}

// Boundaries in `from` with no counterpart left in `against`, counted with
// multiplicity.
std::vector<std::vector<CanonicalSourcePoint>> boundaries_not_in(
    std::vector<std::vector<CanonicalSourcePoint>> from,
    std::vector<std::vector<CanonicalSourcePoint>> against) {
  std::sort(from.begin(), from.end());
  std::sort(against.begin(), against.end());
  std::vector<std::vector<CanonicalSourcePoint>> missing;
  std::size_t at = 0U;
  for (auto &boundary : from) {
    while (at < against.size() && against[at] < boundary) ++at;
    if (at < against.size() && !(boundary < against[at])) {
      ++at;
    } else {
      missing.push_back(std::move(boundary));
    }
  }
  return missing;
}

} // namespace

// The plans of the disconnected rectangular feature pair (the fixture of
// ComponentFeatureRailTamperRejectsAtAggregationSeam). Each region boundary is
// its cycle of path points in walk order, each point as merged (position,
// exact weight) terms, started at its least rotation, so equal regions compare
// equal whatever their arc ids or cycle start.
//
// Run to run: the same input built twice in one process has the same region
// ids in the same order with the same boundaries.
//
// Under a source face row permutation (row i of the permuted faces is
// original row n - 1 - ((i + n / 3) mod n), each row keeping its vertex order;
// the constant raw field is rebuilt per row and the hard feature is
// vertex-indexed): each component's multiset of region boundaries is the same.
// Region ids follow arc ids, which key on source edge ids that may follow face
// enumeration, so id order is measured and printed, not asserted.
TEST(SurfaceCellAuthorityContractCutover,
     RegionBoundariesAreRunStableAndSourceFaceRowPermutationInvariant) {
  const directional::TriMesh original = make_disconnected_rectangular_feature_pair_mesh();
  std::size_t withoutPlan = 0U;
  const auto first = plan_region_boundaries(original, withoutPlan);
  ASSERT_EQ(0U, withoutPlan);
  ASSERT_EQ(2U, first.size()) << "both components must reach plan construction";
  for (const auto &[key, regions] : first) {
    (void)key;
    ASSERT_FALSE(regions.ids.empty());
    for (const auto &boundary : regions.boundaries) ASSERT_FALSE(boundary.empty());
  }
  const auto second = plan_region_boundaries(original, withoutPlan);
  ASSERT_EQ(0U, withoutPlan);
  ASSERT_EQ(first.size(), second.size());
  {
    std::size_t component = 0U;
    for (const auto &[key, regions] : first) {
      const auto other = second.find(key);
      ASSERT_NE(second.end(), other) << "component " << component;
      EXPECT_EQ(regions.ids, other->second.ids) << "component " << component;
      ASSERT_EQ(regions.boundaries.size(), other->second.boundaries.size())
          << "component " << component;
      for (std::size_t r = 0U; r < regions.boundaries.size(); ++r) {
        EXPECT_TRUE(regions.boundaries[r] == other->second.boundaries[r])
            << "component " << component << " region " << r
            << " differs between two builds of the same input";
      }
      ++component;
    }
  }

  const Eigen::Index n = original.F.rows();
  Eigen::MatrixXi permutedFaces(n, 3);
  Eigen::Index moved = 0;
  for (Eigen::Index row = 0; row < n; ++row) {
    permutedFaces.row(row) = original.F.row(n - 1 - (row + n / 3) % n);
    moved += permutedFaces.row(row) == original.F.row(row) ? 0 : 1;
  }
  ASSERT_GT(moved, n / 2) << "the permutation moves most rows";
  directional::TriMesh permuted;
  permuted.set_mesh(original.V, permutedFaces);
  const auto reordered = plan_region_boundaries(permuted, withoutPlan);
  ASSERT_EQ(0U, withoutPlan);
  ASSERT_EQ(first.size(), reordered.size());
  std::size_t component = 0U;
  for (const auto &[key, regions] : first) {
    const auto other = reordered.find(key);
    ASSERT_NE(reordered.end(), other) << "component " << component;
    for (const auto &boundary : boundaries_not_in(regions.boundaries, other->second.boundaries)) {
      ADD_FAILURE() << "component " << component
                    << " region boundary missing after the face rows are permuted: "
                    << canonical_boundary_text(boundary);
    }
    for (const auto &boundary : boundaries_not_in(other->second.boundaries, regions.boundaries)) {
      ADD_FAILURE() << "component " << component
                    << " region boundary extra after the face rows are permuted: "
                    << canonical_boundary_text(boundary);
    }
    std::cout << "RegionDraftPermutationReceipt component=" << component
              << " regions=" << regions.boundaries.size()
              << " permutedRegions=" << other->second.boundaries.size()
              << " idOrderCoincides="
              << (regions.boundaries == other->second.boundaries ? 1 : 0) << '\n';
    ++component;
  }
}

namespace {

// Everything a component hands to aggregation that the tests can read, in
// the order the aggregator presents components (component index).
struct ComponentExecutionRecord {
  std::size_t index = 0U;
  bool hasPlan = false;
  PlanRegionBoundaries regions;
  std::size_t planArcs = 0U;
  std::size_t authoritativeRails = 0U;
  std::vector<directional::geometry::PureQuadMesh> completedPatches;
  bool produced = false;
};

struct FeaturePairExecution {
  directional::pipeline::RemeshResult result;
  std::vector<ComponentExecutionRecord> components;
};

// The fixture of ComponentFeatureRailTamperRejectsAtAggregationSeam (rows
// 164 and 176), untampered, through the same production aggregator with
// `threads` component workers. With one worker the aggregator runs the
// components in a loop (RemeshPipeline.cpp:17749-17752); with two it runs
// them on futures (:17753-17767). Either way each run is stored at its
// component index (:17751, :17762), and the mutator (:17771-17775) and merge
// (:17807-17809, :18060-18065) read the runs in index order, so the merged
// order never depends on completion order.
FeaturePairExecution run_feature_pair_components(const int threads) {
  const directional::TriMesh mesh = make_disconnected_rectangular_feature_pair_mesh();
  const auto crossField = directional::pipeline::finalize_surface_cell_raw_cross_field(
      mesh, constant_xy_raw_field(mesh.F.rows()));
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy = directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  add_rectangular_midline_hard_feature(options, 1);
  options.parallelizeComponents = true;
  options.maxComponentThreads = threads;
  options.lengthRatio = 0.2;
  FeaturePairExecution execution;
  execution.result = directional::pipeline::remesh_pipeline_detail::
      remesh_surface_cell_components_from_cross_field_counterfactual(
          mesh.V, mesh.F, crossField, options,
          [&](const std::size_t index, directional::pipeline::RemeshResult &componentResult,
              directional::pipeline::remesh_pipeline_detail::SurfaceCellComponentStageProducts
                  &stageProducts) {
            ComponentExecutionRecord record;
            record.index = index;
            record.produced = componentResult.is_produced();
            record.authoritativeRails = stageProducts.authoritativeRails.size();
            record.completedPatches = stageProducts.completedPatches;
            if (stageProducts.globalTopologyPlan) {
              record.hasPlan = true;
              const auto &plan = *stageProducts.globalTopologyPlan;
              record.planArcs = plan.arcs().size();
              const Eigen::MatrixXd &vertices = componentResult.surfaceCellContext.sourceMesh.V;
              for (const auto &region : plan.regions()) {
                record.regions.ids.push_back(region.id.index());
                record.regions.boundaries.push_back(
                    canonical_region_boundary(plan, region, vertices));
              }
            }
            execution.components.push_back(std::move(record));
          });
  return execution;
}

template <typename Matrix>
bool same_matrix(const Matrix &a, const Matrix &b) {
  return a.rows() == b.rows() && a.cols() == b.cols() && (a.size() == 0 || a == b);
}

bool same_surface_point(const directional::geometry::SurfacePoint &a,
                        const directional::geometry::SurfacePoint &b) {
  return a.face == b.face && a.component == b.component && a.sheet == b.sheet &&
         a.barycentric == b.barycentric && a.position == b.position &&
         (a.squaredDistance == b.squaredDistance ||
          (std::isnan(a.squaredDistance) && std::isnan(b.squaredDistance)));
}

} // namespace

// The same input with one component worker and with two: the merged outcome,
// its published mesh and every reachable product field, and each component's
// plan regions (ids, canonical boundaries), arcs, rails, completed patches
// and outcome, identical in order. Diagnostics are excluded.
TEST(SurfaceCellAuthorityContractCutover,
     SerialAndParallelComponentExecutionProduceIdenticalOutputs) {
  const auto serial = run_feature_pair_components(1);
  const auto parallel = run_feature_pair_components(2);

  ASSERT_EQ(2U, serial.components.size()) << "both components reach aggregation";
  ASSERT_EQ(serial.components.size(), parallel.components.size());
  for (std::size_t c = 0U; c < serial.components.size(); ++c) {
    const auto &a = serial.components[c];
    const auto &b = parallel.components[c];
    EXPECT_EQ(c, a.index);
    EXPECT_EQ(c, b.index);
    EXPECT_EQ(a.produced, b.produced) << "component " << c;
    ASSERT_TRUE(a.hasPlan) << "component " << c << " must reach plan construction";
    EXPECT_EQ(a.hasPlan, b.hasPlan) << "component " << c;
    EXPECT_EQ(a.planArcs, b.planArcs) << "component " << c;
    EXPECT_EQ(a.regions.ids, b.regions.ids) << "component " << c;
    ASSERT_EQ(a.regions.boundaries.size(), b.regions.boundaries.size()) << "component " << c;
    for (std::size_t r = 0U; r < a.regions.boundaries.size(); ++r) {
      EXPECT_TRUE(a.regions.boundaries[r] == b.regions.boundaries[r])
          << "component " << c << " region " << r;
    }
    EXPECT_EQ(a.authoritativeRails, b.authoritativeRails) << "component " << c;
    ASSERT_EQ(a.completedPatches.size(), b.completedPatches.size()) << "component " << c;
    for (std::size_t p = 0U; p < a.completedPatches.size(); ++p) {
      EXPECT_EQ(a.completedPatches[p].vertices, b.completedPatches[p].vertices);
      EXPECT_EQ(a.completedPatches[p].quads, b.completedPatches[p].quads);
      EXPECT_TRUE(same_matrix(a.completedPatches[p].vertexPositions,
                              b.completedPatches[p].vertexPositions))
          << "component " << c << " patch " << p;
    }
  }

  ASSERT_EQ(serial.result.is_produced(), parallel.result.is_produced());
  if (const auto *a = serial.result.produced_product()) {
    const auto *b = parallel.result.produced_product();
    ASSERT_NE(nullptr, b);
    EXPECT_EQ(a->kind, b->kind);
    EXPECT_EQ(a->crossFieldAccepted, b->crossFieldAccepted);
    const auto &x = a->output;
    const auto &y = b->output;
    EXPECT_TRUE(same_matrix(x.vertices, y.vertices));
    EXPECT_TRUE(same_matrix(x.degrees, y.degrees));
    EXPECT_TRUE(same_matrix(x.faces, y.faces));
    EXPECT_TRUE(same_matrix(x.cutVertices, y.cutVertices));
    EXPECT_TRUE(same_matrix(x.cutFaces, y.cutFaces));
    EXPECT_TRUE(same_matrix(x.cutFunctions, y.cutFunctions));
    EXPECT_TRUE(same_matrix(x.cutCornerFunctions, y.cutCornerFunctions));
    EXPECT_TRUE(same_matrix(x.rawCrossField, y.rawCrossField));
    EXPECT_TRUE(same_matrix(x.crossFieldMatching, y.crossFieldMatching));
    EXPECT_TRUE(same_matrix(x.crossFieldEffort, y.crossFieldEffort));
    EXPECT_TRUE(same_matrix(x.crossFieldSingularCycles, y.crossFieldSingularCycles));
    EXPECT_TRUE(same_matrix(x.crossFieldSingularIndices, y.crossFieldSingularIndices));
    ASSERT_EQ(x.outputVertexProvenance.size(), y.outputVertexProvenance.size());
    for (std::size_t v = 0U; v < x.outputVertexProvenance.size(); ++v) {
      EXPECT_TRUE(same_surface_point(x.outputVertexProvenance[v], y.outputVertexProvenance[v]))
          << "vertex " << v;
    }
    ASSERT_EQ(x.outputVertexLineage.size(), y.outputVertexLineage.size());
    for (std::size_t v = 0U; v < x.outputVertexLineage.size(); ++v) {
      const auto &p = x.outputVertexLineage[v];
      const auto &q = y.outputVertexLineage[v];
      EXPECT_TRUE(p.outputVertex == q.outputVertex && p.kind == q.kind &&
                  same_surface_point(p.sourcePoint, q.sourcePoint) &&
                  p.sourcePatch == q.sourcePatch && p.localVertex == q.localVertex &&
                  p.sourceTopologyRegions == q.sourceTopologyRegions)
          << "vertex lineage " << v;
    }
    ASSERT_EQ(x.outputQuadLineage.size(), y.outputQuadLineage.size());
    for (std::size_t f = 0U; f < x.outputQuadLineage.size(); ++f) {
      const auto &p = x.outputQuadLineage[f];
      const auto &q = y.outputQuadLineage[f];
      EXPECT_TRUE(p.outputQuad == q.outputQuad && p.sourcePatch == q.sourcePatch &&
                  p.operation == q.operation && p.operationLocalQuad == q.operationLocalQuad &&
                  p.completionVariant == q.completionVariant &&
                  p.boundaryOnly == q.boundaryOnly &&
                  p.canonicalStitchCycleHash == q.canonicalStitchCycleHash &&
                  p.canonicalAuthoritativeCycleHash == q.canonicalAuthoritativeCycleHash)
          << "quad lineage " << f;
    }
  } else {
    const auto *serialFailure = serial.result.rejection();
    const auto *parallelFailure = parallel.result.rejection();
    ASSERT_TRUE(serialFailure != nullptr && parallelFailure != nullptr);
    EXPECT_EQ(serialFailure->kind, parallelFailure->kind);
    EXPECT_EQ(serialFailure->surfaceCellFailure, parallelFailure->surfaceCellFailure);
    EXPECT_EQ(serialFailure->stage, parallelFailure->stage);
    EXPECT_EQ(serialFailure->crossFieldAccepted, parallelFailure->crossFieldAccepted);
  }
}

namespace {

// Redirects std::cerr into a string for its lifetime. The fragment
// diagnostics are written with `std::cerr << ...` (GlobalTopologyPlan.cpp
// emit_* functions), so swapping the stream buffer captures them on every
// platform and from every thread that writes to std::cerr.
class CerrCapture {
public:
  CerrCapture() : previous_(std::cerr.rdbuf(captured_.rdbuf())) {}
  ~CerrCapture() { std::cerr.rdbuf(previous_); }
  CerrCapture(const CerrCapture &) = delete;
  CerrCapture &operator=(const CerrCapture &) = delete;
  [[nodiscard]] std::string text() const { return captured_.str(); }

private:
  std::ostringstream captured_;
  std::streambuf *previous_;
};

} // namespace

// Building component plans writes no fragment diagnostic record to std::cerr.
// The record was once a switchable probe; the marker check guards against an
// unconditional fragment record returning. Both components of this fixture
// build a plan (asserted below), and the capture itself is checked with a
// marker, so the absence is not vacuous.
TEST(SurfaceCellAuthorityContractCutover, ComponentPlanBuildWritesNoFragmentDiagnosticsByDefault) {
  std::string text;
  FeaturePairExecution execution;
  {
    const CerrCapture capture;
    std::cerr << "capture-marker\n";
    execution = run_feature_pair_components(1);
    text = capture.text();
  }
  ASSERT_NE(std::string::npos, text.find("capture-marker")) << "std::cerr was not captured";
  ASSERT_EQ(2U, execution.components.size());
  for (const auto &component : execution.components) {
    ASSERT_TRUE(component.hasPlan) << "component " << component.index
                                   << " must build its plan";
  }
  EXPECT_EQ(std::string::npos, text.find("M3_CP4AB_FRAGMENT_DIAG"))
      << "fragment diagnostics written with the switch off:\n"
      << text.substr(0, 2000);
}

namespace {

// What the final aggregate validation of the feature pair receives, copied
// out of the final-validation seam (RemeshPipeline.cpp:19292-19293).
struct FinalValidationAuthorityRecord {
  bool reached = false;
  double geometricTolerance = 0.0;
  std::optional<Eigen::MatrixXd> sourceVertices;
  std::optional<Eigen::MatrixXi> sourceFaces;
  std::optional<std::vector<directional::geometry::SurfacePoint>> vertexProvenance;
  std::optional<std::vector<directional::validation::SourceVertexChartAuthority>>
      vertexChartAuthority;
  std::optional<std::vector<int>> outputQuadSourceFaces;
  std::set<directional::authority::SourceEdgeTopologyKey> sourceHardFeatureEdges;
  std::set<std::pair<int, int>> authoritativeBoundaryEdges;
  std::vector<std::vector<int>> authoritativeBoundaryLoops;
  std::vector<std::vector<int>> authoritativeFeatureRails;
  std::size_t expectedFeatureRailCount = 0U;
  bool requireBoundaryAuthority = false;
  bool requireFeatureRailAuthority = false;
  bool requireLocalSheetCompatibility = false;
};

struct ProducedFeaturePairRun {
  directional::pipeline::RemeshResult result;
  FinalValidationAuthorityRecord authority;
};

// The configuration of FeatureBearingFinalMergedOracleAcceptsPresentRemappedFeatureAuthority
// (hard feature on component 0, the final-validation counterfactual entry),
// with `threads` component workers.
ProducedFeaturePairRun run_produced_feature_pair(const int threads) {
  const directional::TriMesh mesh = make_disconnected_rectangular_feature_pair_mesh();
  const auto crossField = directional::pipeline::finalize_surface_cell_raw_cross_field(
      mesh, constant_xy_raw_field(mesh.F.rows()));
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy = directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  add_rectangular_midline_hard_feature(options, 0);
  options.parallelizeComponents = true;
  options.maxComponentThreads = threads;
  options.lengthRatio = 0.2;
  ProducedFeaturePairRun run;
  run.result = directional::pipeline::remesh_pipeline_detail::
      remesh_surface_cell_components_from_cross_field_final_validation_counterfactual(
          mesh.V, mesh.F, crossField, options,
          [&run](directional::validation::SourceAuthoritativeMeshValidatorOptions &validation) {
            auto &record = run.authority;
            record.reached = true;
            record.geometricTolerance = validation.geometricTolerance;
            if (validation.sourceVertices) record.sourceVertices = *validation.sourceVertices;
            if (validation.sourceFaces) record.sourceFaces = *validation.sourceFaces;
            if (validation.vertexProvenance) record.vertexProvenance = *validation.vertexProvenance;
            if (validation.vertexChartAuthority) {
              record.vertexChartAuthority = *validation.vertexChartAuthority;
            }
            if (validation.outputQuadSourceFaces) {
              record.outputQuadSourceFaces = *validation.outputQuadSourceFaces;
            }
            record.sourceHardFeatureEdges = validation.sourceHardFeatureEdges;
            record.authoritativeBoundaryEdges = validation.authoritativeBoundaryEdges;
            record.authoritativeBoundaryLoops = validation.authoritativeBoundaryLoops;
            record.authoritativeFeatureRails = validation.authoritativeFeatureRails;
            record.expectedFeatureRailCount = validation.expectedFeatureRailCount;
            record.requireBoundaryAuthority = validation.requireBoundaryAuthority;
            record.requireFeatureRailAuthority = validation.requireFeatureRailAuthority;
            record.requireLocalSheetCompatibility = validation.requireLocalSheetCompatibility;
          });
  return run;
}

bool same_bits(const double a, const double b) {
  return std::bit_cast<std::uint64_t>(a) == std::bit_cast<std::uint64_t>(b);
}

template <typename Derived>
std::optional<std::string> first_double_difference(const Eigen::MatrixBase<Derived> &a,
                                                   const Eigen::MatrixBase<Derived> &b,
                                                   const std::string &what) {
  if (a.rows() != b.rows() || a.cols() != b.cols()) return what + " shape";
  for (Eigen::Index r = 0; r < a.rows(); ++r) {
    for (Eigen::Index c = 0; c < a.cols(); ++c) {
      if (!same_bits(a(r, c), b(r, c))) {
        return what + "(" + std::to_string(r) + "," + std::to_string(c) + ")";
      }
    }
  }
  return std::nullopt;
}

template <typename Derived>
std::optional<std::string> first_integer_difference(const Eigen::MatrixBase<Derived> &a,
                                                    const Eigen::MatrixBase<Derived> &b,
                                                    const std::string &what) {
  if (a.rows() != b.rows() || a.cols() != b.cols()) return what + " shape";
  if (a.size() != 0 && a != b) return what;
  return std::nullopt;
}

std::optional<std::string> first_point_difference(const directional::geometry::SurfacePoint &a,
                                                  const directional::geometry::SurfacePoint &b,
                                                  const std::string &what) {
  if (a.face != b.face || a.component != b.component || a.sheet != b.sheet) return what + " ids";
  if (auto d = first_double_difference(a.barycentric, b.barycentric, what + " barycentric")) return d;
  if (auto d = first_double_difference(a.position, b.position, what + " position")) return d;
  if (!same_bits(a.squaredDistance, b.squaredDistance)) return what + " squaredDistance";
  return std::nullopt;
}

std::optional<std::string> first_vertex_lineage_difference(
    const directional::geometry::PureQuadVertexLineage &a,
    const directional::geometry::PureQuadVertexLineage &b, const std::string &what) {
  if (a.outputVertex != b.outputVertex || a.kind != b.kind) return what + " vertex/kind";
  if (auto d = first_point_difference(a.sourcePoint, b.sourcePoint, what + " sourcePoint")) return d;
  const auto &x = a.featureInterval;
  const auto &y = b.featureInterval;
  if (x.railId != y.railId || x.curveId != y.curveId) return what + " featureInterval ids";
  if (auto d = first_point_difference(x.start, y.start, what + " featureInterval start")) return d;
  if (auto d = first_point_difference(x.end, y.end, what + " featureInterval end")) return d;
  if (!same_bits(x.parameter, y.parameter)) return what + " featureInterval parameter";
  if (a.stitchIdentity != b.stitchIdentity) return what + " stitchIdentity";
  if (a.authoritativeIdentity != b.authoritativeIdentity) return what + " authoritativeIdentity";
  if (a.sourcePatch != b.sourcePatch || a.localVertex != b.localVertex) return what + " patch/local";
  if (a.sourceTopologyRegions != b.sourceTopologyRegions) return what + " sourceTopologyRegions";
  if (a.sourceCharts != b.sourceCharts) return what + " sourceCharts";
  if (a.sourceIsolationSheets != b.sourceIsolationSheets) return what + " sourceIsolationSheets";
  if (a.sourceSupport != b.sourceSupport) return what + " sourceSupport";
  if (a.quotientClass != b.quotientClass) return what + " quotientClass";
  if (a.sourceOccurrences != b.sourceOccurrences) return what + " sourceOccurrences";
  if (a.equivalences != b.equivalences) return what + " equivalences";
  if (a.selectedRelationPaths != b.selectedRelationPaths) return what + " selectedRelationPaths";
  return std::nullopt;
}

// The first difference between two produced runs, or nothing when they agree
// on every compared field. Doubles compare by bit pattern.
std::optional<std::string> first_produced_run_difference(const ProducedFeaturePairRun &a,
                                                         const ProducedFeaturePairRun &b) {
  if (a.result.is_produced() != b.result.is_produced()) return std::string("produced");
  const auto *p = a.result.produced_product();
  const auto *q = b.result.produced_product();
  if (p == nullptr || q == nullptr) return std::string("no product");
  if (p->kind != q->kind || p->crossFieldAccepted != q->crossFieldAccepted) {
    return std::string("product kind/crossFieldAccepted");
  }
  const auto &x = p->output;
  const auto &y = q->output;
  if (auto d = first_double_difference(x.vertices, y.vertices, "vertices")) return d;
  if (auto d = first_integer_difference(x.degrees, y.degrees, "degrees")) return d;
  if (auto d = first_integer_difference(x.faces, y.faces, "faces")) return d;
  if (auto d = first_double_difference(x.cutVertices, y.cutVertices, "cutVertices")) return d;
  if (auto d = first_integer_difference(x.cutFaces, y.cutFaces, "cutFaces")) return d;
  if (auto d = first_double_difference(x.cutFunctions, y.cutFunctions, "cutFunctions")) return d;
  if (auto d = first_double_difference(x.cutCornerFunctions, y.cutCornerFunctions,
                                       "cutCornerFunctions")) {
    return d;
  }
  if (auto d = first_double_difference(x.rawCrossField, y.rawCrossField, "rawCrossField")) return d;
  if (auto d = first_integer_difference(x.crossFieldMatching, y.crossFieldMatching,
                                        "crossFieldMatching")) {
    return d;
  }
  if (auto d = first_double_difference(x.crossFieldEffort, y.crossFieldEffort, "crossFieldEffort")) {
    return d;
  }
  if (auto d = first_integer_difference(x.crossFieldSingularCycles, y.crossFieldSingularCycles,
                                        "crossFieldSingularCycles")) {
    return d;
  }
  if (auto d = first_integer_difference(x.crossFieldSingularIndices, y.crossFieldSingularIndices,
                                        "crossFieldSingularIndices")) {
    return d;
  }
  if (x.outputVertexProvenance.size() != y.outputVertexProvenance.size()) {
    return std::string("outputVertexProvenance size");
  }
  for (std::size_t v = 0U; v < x.outputVertexProvenance.size(); ++v) {
    if (auto d = first_point_difference(x.outputVertexProvenance[v], y.outputVertexProvenance[v],
                                        "outputVertexProvenance " + std::to_string(v))) {
      return d;
    }
  }
  if (x.outputVertexLineage.size() != y.outputVertexLineage.size()) {
    return std::string("outputVertexLineage size");
  }
  for (std::size_t v = 0U; v < x.outputVertexLineage.size(); ++v) {
    if (auto d = first_vertex_lineage_difference(x.outputVertexLineage[v],
                                                 y.outputVertexLineage[v],
                                                 "outputVertexLineage " + std::to_string(v))) {
      return d;
    }
  }
  if (x.outputQuadLineage.size() != y.outputQuadLineage.size()) {
    return std::string("outputQuadLineage size");
  }
  for (std::size_t f = 0U; f < x.outputQuadLineage.size(); ++f) {
    const auto &s = x.outputQuadLineage[f];
    const auto &t = y.outputQuadLineage[f];
    if (s.outputQuad != t.outputQuad || s.sourcePatch != t.sourcePatch ||
        s.operation != t.operation || s.operationLocalQuad != t.operationLocalQuad ||
        s.completionVariant != t.completionVariant || s.boundaryOnly != t.boundaryOnly ||
        s.canonicalStitchCycleHash != t.canonicalStitchCycleHash ||
        s.canonicalAuthoritativeCycleHash != t.canonicalAuthoritativeCycleHash) {
      return "outputQuadLineage " + std::to_string(f);
    }
  }
  // The final source-authority oracle the merged result records.
  const auto &ca = a.result.surfaceCellContext;
  const auto &cb = b.result.surfaceCellContext;
  if (ca.hasFinalSourceAuthorityValidationResult != cb.hasFinalSourceAuthorityValidationResult) {
    return std::string("final oracle presence");
  }
  const auto &o = ca.finalSourceAuthorityValidationResult;
  const auto &r = cb.finalSourceAuthorityValidationResult;
  if (o.accepted != r.accepted || o.sourceAuthorityUsed != r.sourceAuthorityUsed ||
      o.strictValidationUsed != r.strictValidationUsed ||
      o.provenanceValidationUsed != r.provenanceValidationUsed ||
      o.boundaryAuthorityUsed != r.boundaryAuthorityUsed ||
      o.featureRailAuthorityUsed != r.featureRailAuthorityUsed ||
      o.provenanceCoverageComplete != r.provenanceCoverageComplete ||
      o.localSheetCompatibilityPassed != r.localSheetCompatibilityPassed ||
      o.orderedBoundaryCyclesPassed != r.orderedBoundaryCyclesPassed ||
      o.featureRailsPassed != r.featureRailsPassed ||
      o.spatialAccelerationUsed != r.spatialAccelerationUsed) {
    return std::string("final oracle flags");
  }
  for (const auto *pair : {&o.sourceTopology, &o.outputTopology}) {
    const auto &u = *pair;
    const auto &w = pair == &o.sourceTopology ? r.sourceTopology : r.outputTopology;
    if (u.usedVertices != w.usedVertices || u.edges != w.edges || u.faces != w.faces ||
        u.connectedComponents != w.connectedComponents ||
        u.eulerCharacteristic != w.eulerCharacteristic ||
        u.boundaryLoopCount != w.boundaryLoopCount ||
        u.boundaryCyclesClosed != w.boundaryCyclesClosed) {
      return std::string("final oracle topology");
    }
  }
  if (o.issues.size() != r.issues.size()) return std::string("final oracle issue count");
  for (std::size_t i = 0U; i < o.issues.size(); ++i) {
    const auto &u = o.issues[i];
    const auto &w = r.issues[i];
    if (u.code != w.code || u.vertex != w.vertex || u.edgeFirst != w.edgeFirst ||
        u.edgeSecond != w.edgeSecond || u.face != w.face) {
      return "final oracle issue " + std::to_string(i);
    }
  }
  // The authority handed to the final validation.
  const auto &m = a.authority;
  const auto &n = b.authority;
  if (m.reached != n.reached) return std::string("final validation reach");
  if (!same_bits(m.geometricTolerance, n.geometricTolerance)) return std::string("tolerance");
  if (m.sourceVertices.has_value() != n.sourceVertices.has_value()) {
    return std::string("sourceVertices presence");
  }
  if (m.sourceVertices) {
    if (auto d = first_double_difference(*m.sourceVertices, *n.sourceVertices, "sourceVertices")) {
      return d;
    }
  }
  if (m.sourceFaces.has_value() != n.sourceFaces.has_value()) return std::string("sourceFaces presence");
  if (m.sourceFaces) {
    if (auto d = first_integer_difference(*m.sourceFaces, *n.sourceFaces, "sourceFaces")) return d;
  }
  if (m.vertexProvenance.has_value() != n.vertexProvenance.has_value() ||
      (m.vertexProvenance && m.vertexProvenance->size() != n.vertexProvenance->size())) {
    return std::string("validation provenance size");
  }
  if (m.vertexProvenance) {
    for (std::size_t v = 0U; v < m.vertexProvenance->size(); ++v) {
      if (auto d = first_point_difference((*m.vertexProvenance)[v], (*n.vertexProvenance)[v],
                                          "validation provenance " + std::to_string(v))) {
        return d;
      }
    }
  }
  if (m.vertexChartAuthority.has_value() != n.vertexChartAuthority.has_value() ||
      (m.vertexChartAuthority && m.vertexChartAuthority->size() != n.vertexChartAuthority->size())) {
    return std::string("chart authority size");
  }
  if (m.vertexChartAuthority) {
    for (std::size_t v = 0U; v < m.vertexChartAuthority->size(); ++v) {
      const auto &u = (*m.vertexChartAuthority)[v];
      const auto &w = (*n.vertexChartAuthority)[v];
      if (u.retained != w.retained || u.sourceCharts != w.sourceCharts ||
          u.hardRailEquivalences != w.hardRailEquivalences) {
        return "chart authority " + std::to_string(v);
      }
    }
  }
  if (m.outputQuadSourceFaces != n.outputQuadSourceFaces) return std::string("outputQuadSourceFaces");
  if (m.sourceHardFeatureEdges != n.sourceHardFeatureEdges) return std::string("hard feature edges");
  if (m.authoritativeBoundaryEdges != n.authoritativeBoundaryEdges) return std::string("boundary edges");
  if (m.authoritativeBoundaryLoops != n.authoritativeBoundaryLoops) return std::string("boundary loops");
  if (m.authoritativeFeatureRails != n.authoritativeFeatureRails) return std::string("feature rails");
  if (m.expectedFeatureRailCount != n.expectedFeatureRailCount ||
      m.requireBoundaryAuthority != n.requireBoundaryAuthority ||
      m.requireFeatureRailAuthority != n.requireFeatureRailAuthority ||
      m.requireLocalSheetCompatibility != n.requireLocalSheetCompatibility) {
    return std::string("validation requirements");
  }
  return std::nullopt;
}

} // namespace

// The produced feature-pair configuration with one component worker and with
// two: both produce, and agree on the published product (all matrices bit for
// bit, provenance, vertex lineage including its stitch identities, feature
// intervals, charts, supports, occurrences, equivalences and relation paths,
// and quad lineage), the final oracle's result and the authority it was
// given. The comparison is checked to see a signed-zero flip and a lineage
// change.
//
// Not compared: diagnostics (excluded by design); the oracle's
// SourceTopologyRegions authority (no equality is defined on it); and the
// per-component stage products, which this entry does not expose (the
// aggregation seam that does is a different entry whose production on this
// fixture is not gate-asserted).
//
// With one worker the aggregator runs components in a loop
// (RemeshPipeline.cpp:17749-17752); with two, on futures (:17753-17767).
// FeatureBearingFinalMergedOracleAcceptsPresentRemappedFeatureAuthority
// asserts production with two workers; production with one is a prediction,
// and a failure there is a product finding.
TEST(SurfaceCellAuthorityContractCutover,
     ProducedFeaturePairIsIdenticalUnderSerialAndParallelComponentExecution) {
  const auto serial = run_produced_feature_pair(1);
  const auto parallel = run_produced_feature_pair(2);
  ASSERT_TRUE(serial.result.is_produced())
      << serial.result.diagnostics.terminalFailureCode << ':'
      << serial.result.diagnostics.terminalFailureStage;
  ASSERT_TRUE(parallel.result.is_produced())
      << parallel.result.diagnostics.terminalFailureCode << ':'
      << parallel.result.diagnostics.terminalFailureStage;
  ASSERT_TRUE(serial.authority.reached && parallel.authority.reached);
  const auto difference = first_produced_run_difference(serial, parallel);
  EXPECT_FALSE(difference.has_value()) << "first difference: " << *difference;

  // The comparison sees what it claims to.
  EXPECT_FALSE(first_produced_run_difference(serial, serial).has_value());
  {
    auto positiveZero = serial;
    auto negativeZero = serial;
    auto &a = positiveZero.result.produced_product()->output.vertices;
    auto &b = negativeZero.result.produced_product()->output.vertices;
    ASSERT_GT(a.size(), 0);
    a(0, 0) = 0.0;
    b(0, 0) = -0.0;
    EXPECT_FALSE(first_produced_run_difference(positiveZero, positiveZero).has_value());
    EXPECT_TRUE(first_produced_run_difference(positiveZero, negativeZero).has_value())
        << "a signed-zero flip must compare unequal";
  }
  {
    auto changed = serial;
    auto &lineage = changed.result.produced_product()->output.outputVertexLineage;
    ASSERT_FALSE(lineage.empty());
    ++lineage.front().localVertex;
    EXPECT_TRUE(first_produced_run_difference(serial, changed).has_value())
        << "a lineage change must compare unequal";
  }
}

namespace {

CurvedDiskFixture make_bounded_disk_seam_route_fixture(const bool reversedRows) {
  auto fixture = make_curved_disk_fixture(reversedRows);
  fixture.targetSize.setConstant(1.0 / 3.0);
  const std::set<std::array<int, 3>> rightFaces{
      {1, 2, 5}, {1, 4, 5}, {4, 5, 8}, {4, 7, 8}};
  for (int row = 0; row < fixture.faces.rows(); ++row) {
    std::array<int, 3> key{fixture.faces(row, 0), fixture.faces(row, 1),
                           fixture.faces(row, 2)};
    std::sort(key.begin(), key.end());
    fixture.options.sourceFaceSheets[static_cast<std::size_t>(row)] =
        rightFaces.contains(key) ? 1 : 0;
  }
  bind_curved_disk_atlas(fixture);
  return fixture;
}

directional::authority::SourceFaceTopologyKey bounded_seam_face(
    const int first, const int second, const int third) {
  using directional::authority::SourceVertexId;
  return directional::authority::SourceFaceTopologyKey::make({
      SourceVertexId::from_index(first, 9U).value(),
      SourceVertexId::from_index(second, 9U).value(),
      SourceVertexId::from_index(third, 9U).value()}).value();
}

std::vector<const directional::geometry::SurfaceFrontEdge *> bounded_seam_sides(
    const directional::geometry::SurfacePhaseFrontProduct &front) {
  using directional::authority::LatticeTranslation;
  std::vector<const directional::geometry::SurfaceFrontEdge *> sides;
  for (const auto &edge : front.edges()) {
    const auto from = edge.fromLattice.latticeCoordinate;
    const auto to = edge.toLattice.latticeCoordinate;
    if ((from == LatticeTranslation{1, 1} && to == LatticeTranslation{2, 1}) ||
        (from == LatticeTranslation{2, 1} && to == LatticeTranslation{1, 1}))
      sides.push_back(&edge);
  }
  return sides;
}

void expect_bounded_disk_seam_source(
    const CurvedDiskFixture &fixture,
    const directional::geometry::SurfacePhaseFrontProduct &front,
    const directional::geometry::SurfaceFrontEdge &edge) {
  ASSERT_EQ(front.gridU(), 3);
  ASSERT_EQ(front.gridV(), 3);
  ASSERT_EQ(front.boundedDiskBoundaryPhases().size(), 1U);
  ASSERT_TRUE(front.boundedDiskBoundaryPhases().front().chartConstructed);
  ASSERT_TRUE(front.boundedDiskBoundaryPhases().front().rectangular);
  ASSERT_EQ(front.sourceTopologyRegions().regions().size(), 1U);
  const auto region = directional::authority::TopologyRegionId::from_index(0, 1U).value();
  const auto seam = test_source_edge_topology(1, 4);
  ASSERT_EQ(front.sourceTopologyRegions().region(region).isolation_seams(),
      (std::vector<directional::authority::SourceEdgeTopologyKey>{
          seam, test_source_edge_topology(4, 7)}));
  ASSERT_FALSE(front.hardFeatureEdges().contains(seam));
  ASSERT_EQ(edge.sourceTopologyRegion, region);
  ASSERT_EQ(edge.boundaryKind,
            directional::geometry::SurfaceFrontBoundaryKind::OrdinaryInterior);
  ASSERT_GE(edge.filledSide, 0);
  ASSERT_LT(edge.filledSide, 4);
  ASSERT_GE(edge.oppositeEdge, 0);
  ASSERT_LT(static_cast<std::size_t>(edge.oppositeEdge), front.edges().size());
  const auto &opposite = front.edges()[static_cast<std::size_t>(edge.oppositeEdge)];
  ASSERT_EQ(opposite.fromLattice.latticeCoordinate, edge.toLattice.latticeCoordinate);
  ASSERT_EQ(opposite.toLattice.latticeCoordinate, edge.fromLattice.latticeCoordinate);
  const auto cell = std::find_if(front.cells().begin(), front.cells().end(),
      [&](const auto &value) { return value.id == edge.filledCell; });
  ASSERT_NE(cell, front.cells().end());
  ASSERT_TRUE(cell->orientationValidated);
  const auto &path = cell->boundaryPaths[static_cast<std::size_t>(edge.filledSide)];
  ASSERT_EQ(path.size(), 2U);
  const bool forward = edge.fromLattice.latticeCoordinate.x == 1;
  const auto left = bounded_seam_face(0, 1, 4);
  const auto right = bounded_seam_face(1, 5, 4);
  for (std::size_t index = 0U; index < path.size(); ++index) {
    const bool leftSegment = forward ? index == 0U : index == 1U;
    const auto face = leftSegment ? left : right;
    const auto row = front.sourceTopologyRegions().row_for_topology(face);
    ASSERT_TRUE(row.has_value());
    ASSERT_EQ(path[index].face, static_cast<int>(row->index()));
    ASSERT_EQ(front.sourceTopologyRegions().region_for_row(row.value()), region);
    ASSERT_EQ(front.sourceTopologyRegions().sheet_for_row(row.value()),
              test_isolation_sheet_id(leftSegment ? 0 : 1));
    const Eigen::RowVector3d midpoint =
        0.5 * (path[index].startBarycentric + path[index].endBarycentric);
    ASSERT_GT(midpoint.minCoeff(), 1.0e-8);
    const Eigen::RowVector3d expectedMidpoint = leftSegment
        ? Eigen::RowVector3d(1.0 / 6.0, 1.0 / 6.0, 2.0 / 3.0)
        : Eigen::RowVector3d(1.0 / 3.0, 1.0 / 6.0, 0.5);
    for (int coordinate = 0; coordinate < 3; ++coordinate)
      ASSERT_NEAR(midpoint(coordinate), expectedMidpoint(coordinate), 1.0e-8);
    for (const bool atStart : {true, false}) {
      const auto &weights = atStart ? path[index].startBarycentric
                                    : path[index].endBarycentric;
      ASSERT_TRUE(weights.allFinite());
      ASSERT_NEAR(weights.sum(), 1.0, 1.0e-12);
      ASSERT_GE(weights.minCoeff(), -1.0e-12);
      const Eigen::RowVector3d position =
          weights(0) * fixture.vertices.row(fixture.faces(path[index].face, 0)) +
          weights(1) * fixture.vertices.row(fixture.faces(path[index].face, 1)) +
          weights(2) * fixture.vertices.row(fixture.faces(path[index].face, 2));
      const double low = leftSegment ? 1.0 / 3.0 : 0.5;
      const double high = leftSegment ? 0.5 : 2.0 / 3.0;
      ASSERT_NEAR(position.x(), forward == atStart ? low : high, 1.0e-8);
      ASSERT_NEAR(position.y(), 1.0 / 3.0, 1.0e-8);
      if (leftSegment ? forward != atStart : forward == atStart) {
        ASSERT_NEAR(position.z(), 11.0 / 75.0, 1.0e-8); }
    }
  }
  const auto certificate = std::find_if(front.isolationSeamTransportCertificates().begin(),
      front.isolationSeamTransportCertificates().end(), [&](const auto &value) {
        return value.region() == region && value.seam() == seam;
      });
  ASSERT_NE(certificate, front.isolationSeamTransportCertificates().end());
  ASSERT_EQ(certificate->firstFace(), left);
  ASSERT_EQ(certificate->secondFace(), right);
  ASSERT_EQ(certificate->firstSheet(), test_isolation_sheet_id(0));
  ASSERT_EQ(certificate->secondSheet(), test_isolation_sheet_id(1));
  ASSERT_EQ(certificate->transition().index(), 1U);
  ASSERT_NE(fixture.atlas, nullptr);
  const auto leftRow = front.sourceTopologyRegions().row_for_topology(left);
  const auto rightRow = front.sourceTopologyRegions().row_for_topology(right);
  ASSERT_TRUE(leftRow.has_value());
  ASSERT_TRUE(rightRow.has_value());
  const auto forwardTransport = fixture.atlas->transport(seam, leftRow.value(), rightRow.value());
  const auto reverseTransport = fixture.atlas->transport(seam, rightRow.value(), leftRow.value());
  ASSERT_TRUE(forwardTransport.has_value());
  ASSERT_TRUE(reverseTransport.has_value());
  ASSERT_EQ(certificate->forward(), forwardTransport->transport);
  ASSERT_EQ(certificate->reverse(), reverseTransport->transport);
}

TEST(SurfaceCellChartSideRoutes, BoundedDiskPublishesDirectedSeamEntryRoutes) {
  for (const bool reversedRows : {false, true}) {
    SCOPED_TRACE(reversedRows);
    const auto fixture = make_bounded_disk_seam_route_fixture(reversedRows);
    const auto network = directional::geometry::build_surface_cell_network(
        fixture.vertices, fixture.faces, fixture.faceAxisX, fixture.faceAxisY,
        fixture.targetSize, fixture.options);
    ASSERT_EQ(network.phaseFront.disposition(),
              directional::geometry::SurfaceCellProducerDisposition::Produced)
        << curved_disk_factory_rejection_detail(network.phaseFront);
    const auto &front = network.phaseFront.product();
    const auto sides = bounded_seam_sides(front);
    ASSERT_EQ(sides.size(), 2U);
    ASSERT_NE(sides[0]->fromLattice.latticeCoordinate, sides[1]->fromLattice.latticeCoordinate);
    for (const auto *edge : sides) {
      ASSERT_NO_FATAL_FAILURE(expect_bounded_disk_seam_source(fixture, front, *edge));
      const auto cell = std::find_if(front.cells().begin(), front.cells().end(),
          [&](const auto &value) { return value.id == edge->filledCell; });
      ASSERT_NE(cell, front.cells().end());
      const auto &path = cell->boundaryPaths[static_cast<std::size_t>(edge->filledSide)];
      EXPECT_TRUE(path.front().entryRoute.empty());
      const auto steps = path.back().entryRoute.oriented_steps();
      EXPECT_EQ(steps.size(), 1U) << "The receiving interval must own the seam crossing.";
      if (steps.size() != 1U) continue;
      const auto &step = steps.front();
      EXPECT_EQ(step.kind(), directional::authority::TransitionStepKind::Interior);
      EXPECT_EQ(step.topology(), test_source_edge_topology(1, 4));
      ASSERT_TRUE(step.interior().has_value());
      EXPECT_EQ(step.interior()->index(), 1U);
      const auto from = directional::authority::SourceFaceId::from_index(
          path.front().face, static_cast<std::size_t>(fixture.faces.rows()));
      const auto to = directional::authority::SourceFaceId::from_index(
          path.back().face, static_cast<std::size_t>(fixture.faces.rows()));
      ASSERT_TRUE(from.has_value());
      ASSERT_TRUE(to.has_value());
      const auto transport = fixture.atlas->transport(
          test_source_edge_topology(1, 4), from.value(), to.value());
      ASSERT_TRUE(transport.has_value());
      const directional::authority::GridAutomorphism expected{transport->transport, {0, 0}};
      EXPECT_EQ(step.transport(), expected);
      EXPECT_EQ(path.back().matching, static_cast<int>(expected.rotation.value()));
      EXPECT_EQ(path.back().matchingEffort, std::abs(transport->effort));
    }
  }
}

TEST(SurfaceCellChartSideRoutes, BoundedDiskPublishesDirectedSideSeamInventory) {
  for (const bool reversedRows : {false, true}) {
    SCOPED_TRACE(reversedRows);
    const auto fixture = make_bounded_disk_seam_route_fixture(reversedRows);
    const auto network = directional::geometry::build_surface_cell_network(
        fixture.vertices, fixture.faces, fixture.faceAxisX, fixture.faceAxisY,
        fixture.targetSize, fixture.options);
    ASSERT_EQ(network.phaseFront.disposition(),
              directional::geometry::SurfaceCellProducerDisposition::Produced)
        << curved_disk_factory_rejection_detail(network.phaseFront);
    const auto &front = network.phaseFront.product();
    const auto sides = bounded_seam_sides(front);
    ASSERT_EQ(sides.size(), 2U);
    ASSERT_NE(sides[0]->fromLattice.latticeCoordinate, sides[1]->fromLattice.latticeCoordinate);
    for (const auto *edge : sides)
      ASSERT_NO_FATAL_FAILURE(expect_bounded_disk_seam_source(fixture, front, *edge));
    const auto construction = directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
        fixture.vertices, fixture.faces, front);
    const auto *published = std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(&construction);
    const auto *error = std::get_if<directional::pipeline::SurfaceOccurrenceComplexError>(&construction);
    ASSERT_NE(published, nullptr)
        << "The source fixture must reach A5: "
        << (error == nullptr ? "unknown" : directional::pipeline::surface_occurrence_complex_error_name(error->code))
        << ':' << (error == nullptr ? "" : error->isolationSite);
    for (const auto *edge : sides) {
      const auto cell = std::find_if(published->cells().begin(), published->cells().end(),
          [&](const auto &value) { return value.id == edge->filledCell; });
      ASSERT_NE(cell, published->cells().end());
      const auto &side = cell->directedSideAuthority[static_cast<std::size_t>(edge->filledSide)];
      ASSERT_EQ(side.spans.size(), 2U);
      const bool forward = edge->fromLattice.latticeCoordinate.x == 1;
      for (std::size_t index = 0U; index < side.spans.size(); ++index) {
        const bool left = forward ? index == 0U : index == 1U;
        const auto expectedFace = left ? bounded_seam_face(0, 1, 4)
                                      : bounded_seam_face(1, 5, 4);
        const auto *support = std::get_if<directional::authority::SourceFaceInteriorSupport>(
            &side.spans[index].support);
        ASSERT_NE(support, nullptr);
        ASSERT_EQ(support->face, expectedFace);
        ASSERT_EQ(side.spans[index].interiorBinding.face, expectedFace);
        ASSERT_EQ(side.spans[index].interiorBinding.sheet,
                  test_isolation_sheet_id(left ? 0 : 1));
        ASSERT_FALSE(side.spans[index].collinearEdge.has_value());
      }
      const directional::geometry::CornerWedgeIsolationTransition expected{
          directional::authority::TopologyRegionId::from_index(0, 1U).value(), test_source_edge_topology(1, 4),
          test_isolation_sheet_id(forward ? 0 : 1),
          test_isolation_sheet_id(forward ? 1 : 0)};
      EXPECT_TRUE(side.spans.front().isolationTransitions.empty());
      EXPECT_EQ(side.spans.back().isolationTransitions,
          (std::vector<directional::geometry::CornerWedgeIsolationTransition>{expected}));
      EXPECT_EQ(side.isolationEvidence,
          (std::vector<directional::geometry::CornerWedgeIsolationTransition>{expected}));
    }
  }
}

namespace {

struct BoundedCarrierExpectation {
  directional::authority::LatticeTranslation from;
  directional::authority::LatticeTranslation to;
  std::array<int, 3> face;
  int firstVertex;
  int secondVertex;
  double startSecondWeight;
  double endSecondWeight;
  int family;
  int sign;
};

void expect_bounded_cell_interior_carrier(
    const CurvedDiskFixture &fixture,
    const directional::geometry::SurfacePhaseFrontProduct &front,
    const directional::geometry::SourceChartTransitionGraph &charts,
    const directional::pipeline::SurfaceOccurrenceComplex &published,
    const BoundedCarrierExpectation &expected, const bool splitSheets) {
  const auto matches = [&](const auto &edge) {
    return edge.fromLattice.latticeCoordinate == expected.from &&
           edge.toLattice.latticeCoordinate == expected.to;
  };
  ASSERT_EQ(std::count_if(front.edges().begin(), front.edges().end(), matches), 1);
  const auto edge = std::find_if(front.edges().begin(), front.edges().end(), matches);
  ASSERT_NE(edge, front.edges().end());
  ASSERT_GE(edge->filledSide, 0);
  ASSERT_LT(edge->filledSide, 4);
  const auto cell = std::find_if(front.cells().begin(), front.cells().end(),
      [&](const auto &value) { return value.id == edge->filledCell; });
  ASSERT_NE(cell, front.cells().end());
  ASSERT_TRUE(cell->orientationValidated);
  const auto &path = cell->boundaryPaths[static_cast<std::size_t>(edge->filledSide)];
  ASSERT_EQ(path.size(), 1U);
  const auto face = bounded_seam_face(expected.face[0], expected.face[1],
                                      expected.face[2]);
  const auto row = front.sourceTopologyRegions().row_for_topology(face);
  ASSERT_TRUE(row.has_value());
  const auto &segment = path.front();
  ASSERT_EQ(segment.face, static_cast<int>(row->index()));
  ASSERT_TRUE(segment.sourceChart.has_value());
  const auto chart = charts.chart(segment.face);
  ASSERT_TRUE(chart.has_value());
  EXPECT_EQ(segment.sourceChart.value(), chart->chart);
  EXPECT_EQ(segment.family, expected.family);
  EXPECT_EQ(segment.sign, expected.sign);

  for (const bool atStart : {true, false}) {
    const double parameter = atStart ? expected.startSecondWeight
                                     : expected.endSecondWeight;
    const auto &weights = atStart ? segment.startBarycentric
                                  : segment.endBarycentric;
    Eigen::RowVector3d position = Eigen::RowVector3d::Zero();
    for (int corner = 0; corner < 3; ++corner) {
      const int vertex = fixture.faces(segment.face, corner);
      const double weight = vertex == expected.firstVertex ? 1.0 - parameter
                          : vertex == expected.secondVertex ? parameter : 0.0;
      EXPECT_EQ(weights(corner), weight);
      position += weights(corner) * fixture.vertices.row(vertex);
    }
    const Eigen::RowVector3d expectedPosition =
        (1.0 - parameter) * fixture.vertices.row(expected.firstVertex) +
        parameter * fixture.vertices.row(expected.secondVertex);
    for (int coordinate = 0; coordinate < 3; ++coordinate)
      EXPECT_EQ(position(coordinate), expectedPosition(coordinate));
  }

  const auto publishedCell = std::find_if(published.cells().begin(),
      published.cells().end(),
      [&](const auto &value) { return value.id == cell->id; });
  ASSERT_NE(publishedCell, published.cells().end());
  const auto &side = publishedCell->directedSideAuthority[
      static_cast<std::size_t>(edge->filledSide)];
  ASSERT_EQ(side.spans.size(), 1U);
  const auto &span = side.spans.front();
  const auto carrier = test_source_edge_topology(expected.firstVertex,
                                                 expected.secondVertex);
  const auto *support = std::get_if<directional::authority::SourceEdgeSupport>(
      &span.support);
  ASSERT_NE(support, nullptr);
  EXPECT_EQ(support->edge, carrier);
  ASSERT_TRUE(span.collinearEdge.has_value());
  EXPECT_EQ(span.collinearEdge.value(), carrier);
  EXPECT_EQ(span.interiorBinding.face, face);
  const bool right = expected.face == std::array<int, 3>{1, 2, 5} ||
                     expected.face == std::array<int, 3>{1, 4, 5} ||
                     expected.face == std::array<int, 3>{4, 5, 8} ||
                     expected.face == std::array<int, 3>{4, 7, 8};
  const int sheet = splitSheets && right ? 1 : 0;
  EXPECT_EQ(span.interiorBinding.sheet, test_isolation_sheet_id(sheet));
  EXPECT_EQ(span.interiorBinding.chart, chart.value());
  std::vector<directional::geometry::CornerWedgeIsolationTransition> transitions;
  if (splitSheets && (carrier == test_source_edge_topology(1, 4) ||
                      carrier == test_source_edge_topology(4, 7))) {
    transitions.push_back({
        directional::authority::TopologyRegionId::from_index(0, 1U).value(),
        carrier, test_isolation_sheet_id(sheet), test_isolation_sheet_id(1 - sheet)});
  }
  EXPECT_EQ(span.isolationTransitions, transitions);
  EXPECT_EQ(side.isolationEvidence, transitions);
}

}

TEST(SurfaceCellChartSideCarriers, BoundedDiskUsesCellInteriorFaces) {
  const std::array<BoundedCarrierExpectation, 16> expected{{
      {{0, 0}, {1, 0}, {0, 1, 4}, 0, 1, 0.0, 1.0, 0, 1},
      {{1, 0}, {1, 1}, {0, 1, 4}, 1, 4, 0.0, 1.0, 1, 1},
      {{1, 1}, {0, 1}, {0, 3, 4}, 3, 4, 1.0, 0.0, 0, -1},
      {{0, 1}, {0, 0}, {0, 3, 4}, 0, 3, 1.0, 0.0, 1, -1},
      {{1, 0}, {2, 0}, {1, 2, 5}, 1, 2, 0.0, 1.0, 0, 1},
      {{2, 0}, {2, 1}, {1, 2, 5}, 2, 5, 0.0, 1.0, 1, 1},
      {{2, 1}, {1, 1}, {1, 4, 5}, 4, 5, 1.0, 0.0, 0, -1},
      {{1, 1}, {1, 0}, {1, 4, 5}, 1, 4, 1.0, 0.0, 1, -1},
      {{0, 1}, {1, 1}, {3, 4, 7}, 3, 4, 0.0, 1.0, 0, 1},
      {{1, 1}, {1, 2}, {3, 4, 7}, 4, 7, 0.0, 1.0, 1, 1},
      {{1, 2}, {0, 2}, {3, 6, 7}, 6, 7, 1.0, 0.0, 0, -1},
      {{0, 2}, {0, 1}, {3, 6, 7}, 3, 6, 1.0, 0.0, 1, -1},
      {{1, 1}, {2, 1}, {4, 5, 8}, 4, 5, 0.0, 1.0, 0, 1},
      {{2, 1}, {2, 2}, {4, 5, 8}, 5, 8, 0.0, 1.0, 1, 1},
      {{2, 2}, {1, 2}, {4, 7, 8}, 7, 8, 1.0, 0.0, 0, -1},
      {{1, 2}, {1, 1}, {4, 7, 8}, 4, 7, 1.0, 0.0, 1, -1}}};
  for (const bool reversedRows : {false, true}) {
    SCOPED_TRACE(reversedRows);
    for (const bool splitSheets : {false, true}) {
      SCOPED_TRACE(splitSheets);
      auto fixture = splitSheets ? make_bounded_disk_seam_route_fixture(reversedRows)
                                 : make_curved_disk_fixture(reversedRows);
      fixture.targetSize.setConstant(0.5);
      const auto network = directional::geometry::build_surface_cell_network(
          fixture.vertices, fixture.faces, fixture.faceAxisX, fixture.faceAxisY,
          fixture.targetSize, fixture.options);
      ASSERT_TRUE(network.phaseFront.is_produced())
          << curved_disk_factory_rejection_detail(network.phaseFront);
      const auto &front = network.phaseFront.product();
      ASSERT_EQ(front.gridU(), 2);
      ASSERT_EQ(front.gridV(), 2);
      ASSERT_EQ(front.sourceTopologyRegions().regions().size(), 1U);
      ASSERT_EQ(front.cells().size(), 4U);
      ASSERT_EQ(front.edges().size(), expected.size());
      ASSERT_EQ(front.boundedDiskBoundaryPhases().size(), 1U);
      ASSERT_TRUE(front.boundedDiskBoundaryPhases().front().chartConstructed);
      ASSERT_TRUE(front.boundedDiskBoundaryPhases().front().rectangular);
      const directional::geometry::SourceChartTransitionGraph charts(
          fixture.faces, front.sourceTopologyRegions(), front.hardFeatureEdges());
      ASSERT_TRUE(charts.available());
      const auto construction = directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.vertices, fixture.faces, front);
      const auto *published = std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &construction);
      ASSERT_NE(published, nullptr);
      ASSERT_EQ(published->cells().size(), 4U);
      for (std::size_t index = 0U; index < expected.size(); ++index) {
        SCOPED_TRACE(index);
        ASSERT_NO_FATAL_FAILURE(expect_bounded_cell_interior_carrier(
            fixture, front, charts, *published, expected[index], splitSheets));
      }
    }
  }
}

TEST(SurfaceCellChartSideCarriers, BoundedDiskPreservesPartialEdgeWeightsAndBranch) {
  for (const bool reversedRows : {false, true}) {
    SCOPED_TRACE(reversedRows);
    auto fixture = make_curved_disk_fixture(reversedRows);
    fixture.targetSize.setConstant(0.25);
    const auto northFace = bounded_seam_face(3, 4, 7);
    const auto southFace = bounded_seam_face(0, 3, 4);
    int relabeledRow = -1;
    for (int row = 0; row < fixture.faces.rows(); ++row) {
      const auto face = bounded_seam_face(fixture.faces(row, 0),
          fixture.faces(row, 1), fixture.faces(row, 2));
      if (face != northFace) continue;
      ASSERT_EQ(relabeledRow, -1);
      relabeledRow = row;
      const Eigen::RowVector3d oldX = fixture.faceAxisX.row(row);
      const Eigen::RowVector3d oldY = fixture.faceAxisY.row(row);
      fixture.faceAxisX.row(row) = -oldY;
      fixture.faceAxisY.row(row) = oldX;
    }
    ASSERT_GE(relabeledRow, 0);
    bind_curved_disk_atlas(fixture);
    const auto network = directional::geometry::build_surface_cell_network(
        fixture.vertices, fixture.faces, fixture.faceAxisX, fixture.faceAxisY,
        fixture.targetSize, fixture.options);
    ASSERT_TRUE(network.phaseFront.is_produced())
        << curved_disk_factory_rejection_detail(network.phaseFront);
    const auto &front = network.phaseFront.product();
    ASSERT_EQ(front.gridU(), 4);
    ASSERT_EQ(front.gridV(), 4);
    ASSERT_EQ(front.sourceTopologyRegions().regions().size(), 1U);
    ASSERT_EQ(front.boundedDiskBoundaryPhases().size(), 1U);
    ASSERT_TRUE(front.boundedDiskBoundaryPhases().front().chartConstructed);
    ASSERT_TRUE(front.boundedDiskBoundaryPhases().front().rectangular);
    const auto northRow = front.sourceTopologyRegions().row_for_topology(northFace);
    const auto southRow = front.sourceTopologyRegions().row_for_topology(southFace);
    ASSERT_TRUE(northRow.has_value());
    ASSERT_TRUE(southRow.has_value());
    ASSERT_EQ(static_cast<int>(northRow->index()), relabeledRow);
    ASSERT_NE(fixture.atlas, nullptr);
    const auto carrier = test_source_edge_topology(3, 4);
    const auto toNorth = fixture.atlas->transport(carrier, southRow.value(), northRow.value());
    const auto toSouth = fixture.atlas->transport(carrier, northRow.value(), southRow.value());
    ASSERT_TRUE(toNorth.has_value());
    ASSERT_TRUE(toSouth.has_value());
    ASSERT_EQ(toNorth->transport.value(), 1U);
    ASSERT_EQ(toSouth->transport.value(), 3U);
    ASSERT_EQ(toSouth->transport, toNorth->transport.inverse());
    const directional::geometry::SourceChartTransitionGraph charts(
        fixture.faces, front.sourceTopologyRegions(), front.hardFeatureEdges());
    ASSERT_TRUE(charts.available());
    const auto construction = directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
        fixture.vertices, fixture.faces, front);
    const auto *published = std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
        &construction);
    ASSERT_NE(published, nullptr);
    const int northBranch = static_cast<int>(toNorth->transport.value());
    const std::array<BoundedCarrierExpectation, 2> expected{{
        {{1, 2}, {2, 2}, {3, 4, 7}, 3, 4, 0.5, 1.0,
         northBranch % 2, northBranch < 2 ? 1 : -1},
        {{2, 2}, {1, 2}, {0, 3, 4}, 3, 4, 1.0, 0.5, 0, -1}}};
    for (std::size_t index = 0U; index < expected.size(); ++index) {
      SCOPED_TRACE(index);
      ASSERT_NO_FATAL_FAILURE(expect_bounded_cell_interior_carrier(
          fixture, front, charts, *published, expected[index], false));
    }
  }
}

namespace {

void rotate_bounded_route_face(CurvedDiskFixture &fixture,
                               const std::array<int, 3> &faceKey) {
  int selected = -1;
  for (int row = 0; row < fixture.faces.rows(); ++row) {
    std::array<int, 3> key{fixture.faces(row, 0), fixture.faces(row, 1),
                           fixture.faces(row, 2)};
    std::sort(key.begin(), key.end());
    if (key != faceKey) continue;
    ASSERT_EQ(selected, -1);
    selected = row;
  }
  ASSERT_GE(selected, 0);
  const Eigen::RowVector3d oldX = fixture.faceAxisX.row(selected);
  const Eigen::RowVector3d oldY = fixture.faceAxisY.row(selected);
  const double cosine = std::cos(0.2);
  const double sine = std::sin(0.2);
  fixture.faceAxisX.row(selected) = sine * oldX - cosine * oldY;
  fixture.faceAxisY.row(selected) = cosine * oldX + sine * oldY;
}

CurvedDiskFixture make_closed_vertex_route_fixture(const bool reversedRows) {
  CurvedDiskFixture fixture;
  fixture.vertices.resize(5, 3);
  fixture.vertices << 0.0, 0.0, 0.0,
                      1.0, 0.0, 0.0,
                      1.0, 1.5, 0.0,
                      0.0, 1.5, 0.0,
                      2.0 / 3.0, 0.5, 0.22;
  fixture.faces.resize(4, 3);
  fixture.faces << 0, 1, 4,
                   1, 2, 4,
                   2, 0, 4,
                   0, 2, 3;
  if (reversedRows)
    fixture.faces = fixture.faces.colwise().reverse().eval();
  fixture.faceAxisX.resize(fixture.faces.rows(), 3);
  fixture.faceAxisY.resize(fixture.faces.rows(), 3);
  for (int row = 0; row < fixture.faces.rows(); ++row) {
    const Eigen::RowVector3d a = fixture.vertices.row(fixture.faces(row, 0));
    const Eigen::RowVector3d b = fixture.vertices.row(fixture.faces(row, 1));
    const Eigen::RowVector3d c = fixture.vertices.row(fixture.faces(row, 2));
    Eigen::RowVector3d normal = (b - a).cross(c - a);
    normal.normalize();
    Eigen::RowVector3d x(1.0, 0.0, 0.0);
    x -= x.dot(normal) * normal;
    x.normalize();
    fixture.faceAxisX.row(row) = x;
    fixture.faceAxisY.row(row) = normal.cross(x).normalized();
  }
  fixture.targetSize = Eigen::VectorXd::Constant(fixture.vertices.rows(), 0.5);
  fixture.options.sourceFaceComponents.assign(4U, 0);
  fixture.options.sourceFaceSheets.assign(4U, 0);
  directional::geometry::AdaptiveFeatureMap features;
  directional::geometry::AdaptiveFeatureCurve boundary;
  boundary.id = 0;
  boundary.component = 0;
  boundary.closed = true;
  boundary.vertices = {0, 1, 2, 3, 0};
  for (std::size_t index = 0U; index + 1U < boundary.vertices.size(); ++index) {
    const int a = boundary.vertices[index];
    const int b = boundary.vertices[index + 1U];
    fixture.options.hardFeatureEdges.insert(test_source_edge_topology(a, b));
    directional::geometry::AdaptiveFeatureEdge edge;
    edge.vertices = {a, b};
    edge.edgeClass = directional::geometry::AdaptiveFeatureClass::Hard;
    edge.component = 0;
    edge.curve = boundary.id;
    for (int row = 0; row < fixture.faces.rows(); ++row) {
      bool hasA = false;
      bool hasB = false;
      for (int corner = 0; corner < 3; ++corner) {
        hasA = hasA || fixture.faces(row, corner) == a;
        hasB = hasB || fixture.faces(row, corner) == b;
      }
      if (hasA && hasB) edge.incidentFaces.push_back(row);
    }
    if (edge.incidentFaces.size() != 1U)
      throw std::runtime_error("The route fixture boundary must have one source face.");
    boundary.edges.push_back(static_cast<int>(features.edges.size()));
    features.edges.push_back(std::move(edge));
  }
  features.curves.push_back(std::move(boundary));
  directional::TriMesh mesh;
  mesh.set_mesh(fixture.vertices, fixture.faces);
  const auto built = directional::pipeline::build_authoritative_surface_cell_rails(
      mesh, features);
  if (!built.is_produced() || built.product().rails.size() != 1U ||
      !built.product().rails.front().closed)
    throw std::runtime_error("The route fixture boundary rail must be produced.");
  fixture.options.authoritativeRails = built.product().rails;
  const auto provenance = directional::pipeline::hard_rail_source_provenance_from_rails(
      fixture.options.authoritativeRails,
      static_cast<std::size_t>(fixture.vertices.rows()));
  if (!provenance || provenance->closedChains.empty() ||
      directional::pipeline::hard_feature_edge_keys_from_rails(
          fixture.options.authoritativeRails,
          static_cast<std::size_t>(fixture.vertices.rows())) !=
          fixture.options.hardFeatureEdges)
    throw std::runtime_error("The route fixture must retain its source boundary.");
  fixture.options.hardRailTerminalContacts = provenance->terminalContacts;
  fixture.options.hardRailClosedChains = provenance->closedChains;
  fixture.options.hardRailOpenChains = provenance->openChains;
  bind_curved_disk_atlas(fixture);
  return fixture;
}

void expect_bounded_side_route(
    const CurvedDiskFixture &fixture,
    const directional::geometry::SurfacePhaseFrontProduct &front,
    const directional::pipeline::SurfaceOccurrenceComplex &published,
    const directional::authority::LatticeTranslation from,
    const directional::authority::LatticeTranslation to,
    const std::vector<std::array<int, 3>> &faceKeys,
    const std::vector<int> &rotations,
    const int sourceVertex, const bool requireNonzeroEfforts,
    const std::vector<directional::geometry::CornerWedgeIsolationTransition> &events) {
  ASSERT_GE(faceKeys.size(), 2U);
  ASSERT_EQ(rotations.size() + 1U, faceKeys.size());
  ASSERT_NE(fixture.atlas, nullptr);
  const auto matches = [&](const auto &edge) {
    return edge.fromLattice.latticeCoordinate == from &&
           edge.toLattice.latticeCoordinate == to;
  };
  ASSERT_EQ(std::count_if(front.edges().begin(), front.edges().end(), matches), 1);
  const auto edge = std::find_if(front.edges().begin(), front.edges().end(), matches);
  ASSERT_NE(edge, front.edges().end());
  ASSERT_GE(edge->filledSide, 0);
  ASSERT_LT(edge->filledSide, 4);
  const auto cell = std::find_if(front.cells().begin(), front.cells().end(),
      [&](const auto &value) { return value.id == edge->filledCell; });
  ASSERT_NE(cell, front.cells().end());
  ASSERT_TRUE(cell->orientationValidated);
  const auto &path = cell->boundaryPaths[static_cast<std::size_t>(edge->filledSide)];
  ASSERT_EQ(path.size(), 2U);
  std::vector<int> rows;
  for (const auto &expected : faceKeys) {
    int selected = -1;
    for (int row = 0; row < fixture.faces.rows(); ++row) {
      std::array<int, 3> key{fixture.faces(row, 0), fixture.faces(row, 1),
                             fixture.faces(row, 2)};
      std::sort(key.begin(), key.end());
      if (key != expected) continue;
      ASSERT_EQ(selected, -1);
      selected = row;
    }
    ASSERT_GE(selected, 0);
    rows.push_back(selected);
  }
  ASSERT_EQ(path.front().face, rows.front());
  ASSERT_EQ(path.back().face, rows.back());
  if (sourceVertex >= 0) {
    for (int corner = 0; corner < 3; ++corner) {
      EXPECT_EQ(path.front().endBarycentric[corner],
          fixture.faces(rows.front(), corner) == sourceVertex ? 1.0 : 0.0);
      EXPECT_EQ(path.back().startBarycentric[corner],
          fixture.faces(rows.back(), corner) == sourceVertex ? 1.0 : 0.0);
    }
  } else {
    ASSERT_EQ(faceKeys.size(), 2U);
    for (int corner = 0; corner < 3; ++corner) {
      const int firstVertex = fixture.faces(rows.front(), corner);
      const bool firstShared = std::find(faceKeys.back().begin(), faceKeys.back().end(),
          firstVertex) != faceKeys.back().end();
      if (firstShared) {
        ASSERT_GT(path.front().endBarycentric[corner], 0.0);
      } else {
        ASSERT_EQ(path.front().endBarycentric[corner], 0.0);
      }
      const int lastVertex = fixture.faces(rows.back(), corner);
      const bool lastShared = std::find(faceKeys.front().begin(), faceKeys.front().end(),
          lastVertex) != faceKeys.front().end();
      if (lastShared) {
        ASSERT_GT(path.back().startBarycentric[corner], 0.0);
      } else {
        ASSERT_EQ(path.back().startBarycentric[corner], 0.0);
      }
    }
  }
  EXPECT_TRUE(path.front().entryRoute.empty());
  EXPECT_EQ(path.front().entryEdge, -1);
  EXPECT_EQ(path.front().matching, 0);
  EXPECT_EQ(path.front().matchingEffort, 0.0);
  EXPECT_EQ(path.back().exitEdge, -1);
  const auto steps = path.back().entryRoute.oriented_steps();
  ASSERT_EQ(steps.size(), rotations.size());
  directional::TriMesh mesh;
  mesh.set_mesh(fixture.vertices, fixture.faces);
  const auto interiorEdges = interior_source_edges(mesh);
  int expectedMatching = 0;
  double expectedEffort = 0.0;
  double signedEffort = 0.0;
  int expectedExit = -1;
  int expectedEntry = -1;
  for (std::size_t index = 0U; index < steps.size(); ++index) {
    std::vector<int> shared;
    for (const int vertex : faceKeys[index]) {
      if (std::find(faceKeys[index + 1U].begin(), faceKeys[index + 1U].end(),
                    vertex) != faceKeys[index + 1U].end())
        shared.push_back(vertex);
    }
    ASSERT_EQ(shared.size(), 2U);
    const auto crossing = test_source_edge_topology(shared[0], shared[1]);
    const auto identity = interiorEdges.find(crossing);
    ASSERT_NE(identity, interiorEdges.end());
    EXPECT_EQ(steps[index].kind(), directional::authority::TransitionStepKind::Interior);
    EXPECT_EQ(steps[index].topology(), crossing);
    ASSERT_TRUE(steps[index].interior().has_value());
    EXPECT_EQ(steps[index].interior()->index(),
              static_cast<std::size_t>(std::distance(interiorEdges.begin(), identity)));
    const auto previous = directional::authority::SourceFaceId::from_index(
        rows[index], static_cast<std::size_t>(fixture.faces.rows()));
    const auto current = directional::authority::SourceFaceId::from_index(
        rows[index + 1U], static_cast<std::size_t>(fixture.faces.rows()));
    ASSERT_TRUE(previous.has_value());
    ASSERT_TRUE(current.has_value());
    const auto transport = fixture.atlas->transport(crossing, previous.value(), current.value());
    ASSERT_TRUE(transport.has_value());
    ASSERT_EQ(transport->transport.value(), static_cast<unsigned>(rotations[index]));
    ASSERT_TRUE(std::isfinite(transport->effort));
    if (requireNonzeroEfforts) { ASSERT_GT(std::abs(transport->effort), 0.0); }
    const directional::authority::GridAutomorphism expected{transport->transport, {0, 0}};
    EXPECT_EQ(steps[index].transport(), expected);
    EXPECT_EQ(steps[index].orientation(), directional::authority::Orientation::Forward);
    expectedMatching = (expectedMatching + rotations[index]) % 4;
    expectedEffort += std::abs(transport->effort);
    signedEffort += transport->effort;
    for (int corner = 0; corner < 3; ++corner) {
      if (index == 0U && fixture.faces(rows[index], corner) != shared[0] &&
          fixture.faces(rows[index], corner) != shared[1]) expectedExit = corner;
      if (index + 1U == steps.size() &&
          fixture.faces(rows[index + 1U], corner) != shared[0] &&
          fixture.faces(rows[index + 1U], corner) != shared[1]) expectedEntry = corner;
    }
  }
  ASSERT_GE(expectedExit, 0);
  ASSERT_GE(expectedEntry, 0);
  if (requireNonzeroEfforts && steps.size() > 1U) {
    ASSERT_GT(expectedEffort, std::abs(signedEffort)); }
  EXPECT_EQ(path.front().exitEdge, expectedExit);
  EXPECT_EQ(path.back().entryEdge, expectedEntry);
  EXPECT_EQ(path.back().matching, expectedMatching);
  EXPECT_EQ(path.back().matchingEffort, expectedEffort);
  EXPECT_EQ(path.back().entryRoute.composed_transport().value().rotation.value(),
            static_cast<unsigned>(expectedMatching));
  const int previousBranch = path.front().family + (path.front().sign < 0 ? 2 : 0);
  const int currentBranch = path.back().family + (path.back().sign < 0 ? 2 : 0);
  EXPECT_EQ((previousBranch + expectedMatching) % 4, currentBranch);
  const auto publishedCell = std::find_if(published.cells().begin(), published.cells().end(),
      [&](const auto &value) { return value.id == cell->id; });
  ASSERT_NE(publishedCell, published.cells().end());
  const auto &side = publishedCell->directedSideAuthority[
      static_cast<std::size_t>(edge->filledSide)];
  ASSERT_EQ(side.spans.size(), 2U);
  const auto sourceFaceKey = [&](const std::array<int, 3> &key) {
    const auto extent = static_cast<std::size_t>(fixture.vertices.rows());
    using directional::authority::SourceVertexId;
    return directional::authority::SourceFaceTopologyKey::make({
        SourceVertexId::from_index(key[0], extent).value(),
        SourceVertexId::from_index(key[1], extent).value(),
        SourceVertexId::from_index(key[2], extent).value()}).value();
  };
  EXPECT_EQ(side.spans.front().interiorBinding.face, sourceFaceKey(faceKeys.front()));
  EXPECT_EQ(side.spans.back().interiorBinding.face, sourceFaceKey(faceKeys.back()));
  EXPECT_TRUE(side.spans.front().isolationTransitions.empty());
  EXPECT_EQ(side.spans.back().isolationTransitions, events);
  EXPECT_EQ(side.isolationEvidence, events);
}

}

TEST(SurfaceCellChartSideRoutes, BoundedDiskPublishesOrdinaryEntryMetadata) {
  for (const bool reversedRows : {false, true}) {
    SCOPED_TRACE(reversedRows);
    auto fixture = make_curved_disk_fixture(reversedRows);
    fixture.targetSize.setConstant(1.0 / 3.0);
    ASSERT_NO_FATAL_FAILURE(rotate_bounded_route_face(fixture, {1, 4, 5}));
    bind_curved_disk_atlas(fixture);
    const auto network = directional::geometry::build_surface_cell_network(
        fixture.vertices, fixture.faces, fixture.faceAxisX, fixture.faceAxisY,
        fixture.targetSize, fixture.options);
    ASSERT_TRUE(network.phaseFront.is_produced())
        << curved_disk_factory_rejection_detail(network.phaseFront);
    const auto &front = network.phaseFront.product();
    ASSERT_EQ(front.gridU(), 3);
    ASSERT_EQ(front.gridV(), 3);
    ASSERT_EQ(front.sourceTopologyRegions().regions().size(), 1U);
    const auto construction = directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
        fixture.vertices, fixture.faces, front);
    const auto *published = std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
        &construction);
    ASSERT_NE(published, nullptr);
    ASSERT_NO_FATAL_FAILURE(expect_bounded_side_route(fixture, front, *published,
        {1, 1}, {2, 1}, {{0, 1, 4}, {1, 4, 5}}, {1}, -1, true, {}));
    ASSERT_NO_FATAL_FAILURE(expect_bounded_side_route(fixture, front, *published,
        {2, 1}, {1, 1}, {{1, 4, 5}, {0, 1, 4}}, {3}, -1, true, {}));
  }
}

TEST(SurfaceCellChartSideRoutes, BoundedDiskPublishesBoundaryVertexFanRoutes) {
  for (const bool reversedRows : {false, true}) {
    SCOPED_TRACE(reversedRows);
    auto fixture = make_bounded_disk_seam_route_fixture(reversedRows);
    ASSERT_NO_FATAL_FAILURE(rotate_bounded_route_face(fixture, {1, 4, 5}));
    ASSERT_NO_FATAL_FAILURE(rotate_bounded_route_face(fixture, {3, 4, 7}));
    bind_curved_disk_atlas(fixture);
    const auto network = directional::geometry::build_surface_cell_network(
        fixture.vertices, fixture.faces, fixture.faceAxisX, fixture.faceAxisY,
        fixture.targetSize, fixture.options);
    ASSERT_TRUE(network.phaseFront.is_produced())
        << curved_disk_factory_rejection_detail(network.phaseFront);
    const auto &front = network.phaseFront.product();
    ASSERT_EQ(front.gridU(), 3);
    ASSERT_EQ(front.gridV(), 3);
    ASSERT_EQ(front.sourceTopologyRegions().regions().size(), 1U);
    const auto construction = directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
        fixture.vertices, fixture.faces, front);
    const auto *published = std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
        &construction);
    ASSERT_NE(published, nullptr);
    const auto region = directional::authority::TopologyRegionId::from_index(0, 1U).value();
    ASSERT_NO_FATAL_FAILURE(expect_bounded_side_route(fixture, front, *published,
        {1, 0}, {2, 0}, {{0, 1, 4}, {1, 4, 5}, {1, 2, 5}}, {1, 3}, 1, true,
        {{region, test_source_edge_topology(1, 4),
          test_isolation_sheet_id(0), test_isolation_sheet_id(1)}}));
    ASSERT_NO_FATAL_FAILURE(expect_bounded_side_route(fixture, front, *published,
        {2, 3}, {1, 3}, {{4, 7, 8}, {3, 4, 7}, {3, 6, 7}}, {1, 3}, 7, true,
        {{region, test_source_edge_topology(4, 7),
          test_isolation_sheet_id(1), test_isolation_sheet_id(0)}}));
  }
}

TEST(SurfaceCellChartSideRoutes, BoundedDiskUsesCellInteriorVertexFan) {
  for (const bool reversedRows : {false, true}) {
    SCOPED_TRACE(reversedRows);
    const auto fixture = make_closed_vertex_route_fixture(reversedRows);
    const auto network = directional::geometry::build_surface_cell_network(
        fixture.vertices, fixture.faces, fixture.faceAxisX, fixture.faceAxisY,
        fixture.targetSize, fixture.options);
    ASSERT_TRUE(network.phaseFront.is_produced())
        << curved_disk_factory_rejection_detail(network.phaseFront);
    const auto &front = network.phaseFront.product();
    ASSERT_EQ(front.gridU(), 2);
    ASSERT_EQ(front.gridV(), 3);
    ASSERT_EQ(front.sourceTopologyRegions().regions().size(), 1U);
    ASSERT_EQ(front.boundedDiskBoundaryPhases().size(), 1U);
    ASSERT_TRUE(front.boundedDiskBoundaryPhases().front().chartConstructed);
    ASSERT_TRUE(front.boundedDiskBoundaryPhases().front().rectangular);
    const auto construction = directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
        fixture.vertices, fixture.faces, front);
    const auto *published = std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
        &construction);
    ASSERT_NE(published, nullptr);
    ASSERT_NO_FATAL_FAILURE(expect_bounded_side_route(fixture, front, *published,
        {1, 1}, {2, 1}, {{0, 2, 4}, {1, 2, 4}}, {0}, 4, false, {}));
    ASSERT_NO_FATAL_FAILURE(expect_bounded_side_route(fixture, front, *published,
        {2, 1}, {1, 1}, {{1, 2, 4}, {0, 1, 4}, {0, 2, 4}}, {0, 0}, 4, false, {}));
  }
}

void expect_periodic_chart_side_route_witness(const bool checkSideInventory) {
  using directional::authority::GridAutomorphism;
  using directional::authority::LatticeTranslation;
  using directional::authority::SourceEdgeTopologyKey;
  using directional::authority::SourceFaceTopologyKey;
  using directional::authority::SourceVertexId;
  using directional::geometry::CornerWedgeIsolationTransition;
  using directional::pipeline::SurfaceOccurrenceComplex;
  using directional::pipeline::SurfaceOccurrenceComplexError;
  using directional::pipeline::SurfaceOccurrenceComplexProducer;

  for (const bool reversedRows : {false, true}) {
    SCOPED_TRACE(reversedRows);
    auto fixture = make_periodic_holonomy_route_fixture();
    if (reversedRows) fixture = reorder_periodic_holonomy_faces(fixture);
    const auto &mesh = fixture.mesh;
    ASSERT_EQ(mesh.V.rows(), 80);
    ASSERT_EQ(mesh.F.rows(), 128);
    ASSERT_EQ(fixture.authoritativeField.singularIndices.size(), 0);
    const auto vertexExtent = static_cast<std::size_t>(mesh.V.rows());
    const auto sourceVertex = [&](const int index) {
      return SourceVertexId::from_index(index, vertexExtent).value();
    };
    const auto sourceFace = [&](const int a, const int b, const int c) {
      return SourceFaceTopologyKey::make(
          {sourceVertex(a), sourceVertex(b), sourceVertex(c)}).value();
    };
    const auto sourceEdge = [&](const int a, const int b) {
      return SourceEdgeTopologyKey::make(sourceVertex(a), sourceVertex(b)).value();
    };
    const auto firstFace = sourceFace(0, 2, 3);
    const auto secondFace = sourceFace(0, 1, 2);
    const auto seam = sourceEdge(0, 2);
    directional::geometry::SurfaceCellTracingOptions options;
    options.sourceFaceComponents.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
    options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
    for (int row = 0; row < mesh.F.rows(); ++row) {
      if (sourceFace(mesh.F(row, 0), mesh.F(row, 1), mesh.F(row, 2)) == secondFace)
        options.sourceFaceSheets[static_cast<std::size_t>(row)] = 1;
    }
    ASSERT_EQ(std::count(options.sourceFaceSheets.begin(),
                         options.sourceFaceSheets.end(), 1), 1);
    const auto source = directional::geometry::surface_cell_tracing_detail::
        build_source_topology_regions(mesh.F, options);
    ASSERT_TRUE(source.has_value());
    ASSERT_EQ(source->regions().size(), 1U);
    const auto region = source->regions().front().id();
    ASSERT_EQ(source->region(region).isolation_seams(),
        (std::vector<SourceEdgeTopologyKey>{seam, sourceEdge(1, 2)}));
    const auto atlas = directional::authority::FieldTransportAtlas::make(
        mesh, *source, options.hardFeatureEdges, fixture.authoritativeField);
    ASSERT_TRUE(atlas.has_value())
        << (atlas.has_value() ? "" : describe_field_atlas_build_error(atlas.error()));
    options.fieldTransportAtlas = &atlas.value();
    const auto network = directional::geometry::build_surface_cell_network(
        mesh.V, mesh.F, fixture.authoritativeField,
        Eigen::VectorXd::Constant(mesh.V.rows(), 0.3), options);
    ASSERT_TRUE(network.phaseFront.is_produced())
        << curved_disk_factory_rejection_detail(network.phaseFront);
    const auto &front = network.phaseFront.product();
    ASSERT_EQ(front.gridU(), 16);
    ASSERT_EQ(front.gridV(), 7);
    ASSERT_EQ(front.cells().size(), 112U);
    ASSERT_TRUE(front.boundedDiskBoundaryPhases().empty());
    ASSERT_EQ(front.sourceTopologyRegions().regions().size(), 1U);
    ASSERT_EQ(front.sourceTopologyRegions().region(region).isolation_seams(),
        source->region(region).isolation_seams());
    ASSERT_EQ(front.periodicHolonomies().size(), 1U);
    const auto &holonomy = front.periodicHolonomies().front();
    ASSERT_EQ(holonomy.sourceTopologyRegion(), region);
    ASSERT_EQ(holonomy.action(),
        (GridAutomorphism{directional::authority::QuarterTurn{}, {16, 0}}));
    const auto generator = holonomy.route().oriented_steps();
    const auto compact = independent_periodic_route_compact_ids(fixture);
    ASSERT_EQ(generator.size(), 32U);
    ASSERT_EQ(generator.size(), fixture.expectedRoute.size());
    ASSERT_EQ(compact.size(), generator.size());
    for (std::size_t index = 0U; index < generator.size(); ++index) {
      const auto &step = generator[index];
      const auto &expected = fixture.expectedRoute[index];
      ASSERT_EQ(step.kind(), directional::authority::TransitionStepKind::Interior);
      ASSERT_EQ(step.topology(), expected.currentTopology);
      ASSERT_EQ(step.orientation(), directional::authority::Orientation::Forward);
      ASSERT_TRUE(step.interior().has_value());
      ASSERT_EQ(static_cast<int>(step.interior()->index()), compact[index]);
      const auto from = directional::authority::SourceFaceId::from_index(
          expected.sourceFace, static_cast<std::size_t>(mesh.F.rows()));
      const auto to = directional::authority::SourceFaceId::from_index(
          expected.targetFace, static_cast<std::size_t>(mesh.F.rows()));
      ASSERT_TRUE(from.has_value());
      ASSERT_TRUE(to.has_value());
      const auto transport = atlas.value().transport(
          expected.currentTopology, from.value(), to.value());
      ASSERT_TRUE(transport.has_value());
      ASSERT_EQ(step.transport(), (GridAutomorphism{transport->transport, {0, 0}}));
    }
    ASSERT_EQ(holonomy.route().composed_transport().value(), GridAutomorphism::identity());
    const std::vector<SourceEdgeTopologyKey> cut{
        sourceEdge(0, 3), sourceEdge(3, 33), sourceEdge(33, 49), sourceEdge(49, 65)};
    const auto cutSteps = holonomy.cutRoute().oriented_steps();
    const auto interiorEdges = interior_source_edges(mesh);
    ASSERT_EQ(cutSteps.size(), cut.size());
    for (std::size_t index = 0U; index < cut.size(); ++index) {
      ASSERT_EQ(cutSteps[index].topology(), cut[index]);
      ASSERT_EQ(cutSteps[index].kind(),
                directional::authority::TransitionStepKind::Interior);
      ASSERT_EQ(cutSteps[index].orientation(), directional::authority::Orientation::Forward);
      ASSERT_TRUE(cutSteps[index].interior().has_value());
      const auto expected = std::find(interiorEdges.begin(), interiorEdges.end(), cut[index]);
      ASSERT_NE(expected, interiorEdges.end());
      ASSERT_EQ(cutSteps[index].interior()->index(),
                static_cast<std::size_t>(std::distance(interiorEdges.begin(), expected)));
    }
    std::size_t periodicSideCount = 0U;
    std::vector<const directional::geometry::SurfaceFrontEdge *> sides;
    for (const auto &edge : front.edges()) {
      const auto from = edge.fromLattice.latticeCoordinate;
      const auto to = edge.toLattice.latticeCoordinate;
      if (edge.boundaryKind == directional::geometry::SurfaceFrontBoundaryKind::PeriodicCut) {
        ++periodicSideCount;
        ASSERT_EQ(from.x, to.x);
        ASSERT_TRUE(from.x == 0 || from.x == 16);
        ASSERT_TRUE(edge.periodicRelation.has_value());
        ASSERT_EQ(*edge.periodicRelation, holonomy.id());
        ASSERT_EQ(edge.route,
                  from.x == 0 ? holonomy.cutRoute() : holonomy.cutRoute().reversed());
      }
      if ((from == LatticeTranslation{0, 1} && to == LatticeTranslation{1, 1}) ||
          (from == LatticeTranslation{1, 1} && to == LatticeTranslation{0, 1}))
        sides.push_back(&edge);
    }
    ASSERT_EQ(periodicSideCount, 14U);
    ASSERT_EQ(sides.size(), 2U);
    ASSERT_NE(sides[0]->fromLattice.latticeCoordinate, sides[1]->fromLattice.latticeCoordinate);
    const directional::geometry::SourceChartTransitionGraph charts(
        mesh.F, front.sourceTopologyRegions(), front.hardFeatureEdges(), 0.0);
    ASSERT_TRUE(charts.available());
    const auto certificate = std::find_if(
        front.isolationSeamTransportCertificates().begin(),
        front.isolationSeamTransportCertificates().end(), [&](const auto &value) {
          return value.region() == region && value.seam() == seam;
        });
    ASSERT_NE(certificate, front.isolationSeamTransportCertificates().end());
    ASSERT_EQ(certificate->firstFace(), secondFace);
    ASSERT_EQ(certificate->secondFace(), firstFace);
    ASSERT_EQ(certificate->firstSheet(), test_isolation_sheet_id(1));
    ASSERT_EQ(certificate->secondSheet(), test_isolation_sheet_id(0));
    ASSERT_EQ(certificate->transition().index(), 0U);
    std::optional<SurfaceOccurrenceComplexProducer::ConstructionResult> construction;
    const SurfaceOccurrenceComplex *published = nullptr;
    if (checkSideInventory) {
      construction.emplace(SurfaceOccurrenceComplexProducer::produce(mesh.V, mesh.F, front));
      published = std::get_if<SurfaceOccurrenceComplex>(&construction.value());
      const auto *error = std::get_if<SurfaceOccurrenceComplexError>(&construction.value());
      ASSERT_NE(published, nullptr)
          << "The periodic fixture must reach A5: "
          << (error == nullptr ? "unknown" :
              directional::pipeline::surface_occurrence_complex_error_name(error->code))
          << ':' << (error == nullptr ? "" : error->isolationSite);
    }
    for (const auto *edge : sides) {
      const bool forward = edge->fromLattice.latticeCoordinate.x == 0;
      SCOPED_TRACE(forward);
      ASSERT_EQ(edge->sourceTopologyRegion, region);
      ASSERT_EQ(edge->boundaryKind,
                directional::geometry::SurfaceFrontBoundaryKind::OrdinaryInterior);
      ASSERT_GE(edge->filledSide, 0);
      ASSERT_LT(edge->filledSide, 4);
      ASSERT_GE(edge->oppositeEdge, 0);
      ASSERT_LT(static_cast<std::size_t>(edge->oppositeEdge), front.edges().size());
      const auto &opposite = front.edges()[static_cast<std::size_t>(edge->oppositeEdge)];
      ASSERT_EQ(opposite.fromLattice.latticeCoordinate, edge->toLattice.latticeCoordinate);
      ASSERT_EQ(opposite.toLattice.latticeCoordinate, edge->fromLattice.latticeCoordinate);
      const auto cell = std::find_if(front.cells().begin(), front.cells().end(),
          [&](const auto &value) { return value.id == edge->filledCell; });
      ASSERT_NE(cell, front.cells().end());
      ASSERT_TRUE(cell->orientationValidated);
      const auto &path = cell->boundaryPaths[static_cast<std::size_t>(edge->filledSide)];
      ASSERT_EQ(path.size(), 2U);
      for (std::size_t index = 0U; index < path.size(); ++index) {
        const bool first = forward ? index == 0U : index == 1U;
        const auto expectedFace = first ? firstFace : secondFace;
        const auto row = front.sourceTopologyRegions().row_for_topology(expectedFace);
        ASSERT_TRUE(row.has_value());
        ASSERT_EQ(path[index].face, static_cast<int>(row->index()));
        ASSERT_EQ(front.sourceTopologyRegions().region_for_row(*row), region);
        ASSERT_EQ(front.sourceTopologyRegions().sheet_for_row(*row),
                  test_isolation_sheet_id(first ? 0 : 1));
        const auto chart = charts.chart(path[index].face);
        ASSERT_TRUE(chart.has_value());
        ASSERT_TRUE(path[index].sourceChart.has_value());
        ASSERT_EQ(*path[index].sourceChart, chart->chart);
        const Eigen::RowVector3d low(3.0 / 7.0, 0.0, 4.0 / 7.0);
        const Eigen::RowVector3d high = first
            ? Eigen::RowVector3d(3.0 / 7.0, 4.0 / 7.0, 0.0)
            : Eigen::RowVector3d(0.0, 3.0 / 7.0, 4.0 / 7.0);
        for (int coordinate = 0; coordinate < 3; ++coordinate) {
          ASSERT_NEAR(path[index].startBarycentric[coordinate],
                      (forward ? low : high)[coordinate], 1.0e-12);
          ASSERT_NEAR(path[index].endBarycentric[coordinate],
                      (forward ? high : low)[coordinate], 1.0e-12);
        }
        const auto &crossing = first == forward ? path[index].endBarycentric
                                                : path[index].startBarycentric;
        ASSERT_EQ(crossing[first ? 2 : 1], 0.0);
        ASSERT_GT(crossing[0], 0.0);
        ASSERT_GT(crossing[first ? 1 : 2], 0.0);
        const Eigen::RowVector3d midpoint =
            0.5 * (path[index].startBarycentric + path[index].endBarycentric);
        ASSERT_GT(midpoint.minCoeff(), 0.0);
      }
      const auto from = directional::authority::SourceFaceId::from_index(
          path.front().face, static_cast<std::size_t>(mesh.F.rows()));
      const auto to = directional::authority::SourceFaceId::from_index(
          path.back().face, static_cast<std::size_t>(mesh.F.rows()));
      ASSERT_TRUE(from.has_value());
      ASSERT_TRUE(to.has_value());
      const auto transport = atlas.value().transport(seam, from.value(), to.value());
      ASSERT_TRUE(transport.has_value());
      ASSERT_TRUE(std::isfinite(transport->effort));
      ASSERT_EQ(transport->transport, directional::authority::QuarterTurn{});
      ASSERT_EQ(forward ? certificate->reverse() : certificate->forward(),
                transport->transport);
      if (!checkSideInventory) {
        EXPECT_TRUE(path.front().entryRoute.empty());
        EXPECT_EQ(path.front().entryEdge, -1);
        EXPECT_EQ(path.front().matching, 0);
        EXPECT_EQ(path.front().matchingEffort, 0.0);
        EXPECT_EQ(path.back().exitEdge, -1);
        const auto steps = path.back().entryRoute.oriented_steps();
        EXPECT_EQ(steps.size(), 1U)
            << "The receiving periodic interval must own the source crossing.";
        if (steps.size() != 1U) continue;
        EXPECT_EQ(steps.front().kind(), directional::authority::TransitionStepKind::Interior);
        EXPECT_EQ(steps.front().topology(), seam);
        EXPECT_EQ(steps.front().orientation(), directional::authority::Orientation::Forward);
        ASSERT_TRUE(steps.front().interior().has_value());
        EXPECT_EQ(steps.front().interior()->index(), 0U);
        EXPECT_EQ(steps.front().transport(), (GridAutomorphism{transport->transport, {0, 0}}));
        EXPECT_EQ(path.front().exitEdge, forward ? 2 : 1);
        EXPECT_EQ(path.back().entryEdge, forward ? 1 : 2);
        EXPECT_EQ(path.back().matching, static_cast<int>(transport->transport.value()));
        EXPECT_EQ(path.back().matchingEffort, std::abs(transport->effort));
      } else {
        const auto occurrenceCell = std::find_if(published->cells().begin(), published->cells().end(),
            [&](const auto &value) { return value.id == edge->filledCell; });
        ASSERT_NE(occurrenceCell, published->cells().end());
        const auto &side = occurrenceCell->directedSideAuthority[
            static_cast<std::size_t>(edge->filledSide)];
        ASSERT_EQ(side.spans.size(), 2U);
        for (std::size_t index = 0U; index < side.spans.size(); ++index) {
          const bool first = forward ? index == 0U : index == 1U;
          const auto expectedFace = first ? firstFace : secondFace;
          const auto *support = std::get_if<directional::authority::SourceFaceInteriorSupport>(
              &side.spans[index].support);
          ASSERT_NE(support, nullptr);
          ASSERT_EQ(support->face, expectedFace);
          ASSERT_EQ(side.spans[index].interiorBinding.face, expectedFace);
          ASSERT_EQ(side.spans[index].interiorBinding.sheet,
                    test_isolation_sheet_id(first ? 0 : 1));
          const auto chart = charts.chart(path[index].face);
          ASSERT_TRUE(chart.has_value());
          ASSERT_EQ(side.spans[index].interiorBinding.chart, *chart);
          ASSERT_FALSE(side.spans[index].collinearEdge.has_value());
        }
        const CornerWedgeIsolationTransition expected{
            region, seam, test_isolation_sheet_id(forward ? 0 : 1),
            test_isolation_sheet_id(forward ? 1 : 0)};
        EXPECT_TRUE(side.spans.front().isolationTransitions.empty());
        EXPECT_EQ(side.spans.back().isolationTransitions,
                  (std::vector<CornerWedgeIsolationTransition>{expected}));
        EXPECT_EQ(side.isolationEvidence,
                  (std::vector<CornerWedgeIsolationTransition>{expected}));
      }
    }
  }
}

TEST(SurfaceCellChartSideRoutes, PeriodicChartPublishesDirectedSeamEntryRoutes) {
  ASSERT_NO_FATAL_FAILURE(expect_periodic_chart_side_route_witness(false));
}

TEST(SurfaceCellChartSideRoutes, PeriodicChartPublishesDirectedSideSeamInventory) {
  ASSERT_NO_FATAL_FAILURE(expect_periodic_chart_side_route_witness(true));
}

void expect_periodic_side_branch_binding(const bool changeGauge) {
  using directional::authority::LatticeTranslation;
  using directional::authority::SourceFaceId;
  using directional::geometry::SurfaceCellNetwork;
  using directional::geometry::SurfaceCellTracingOptions;

  for (const bool reflectVertices : {false, true}) {
    for (const bool reversedRows : {false, true}) {
      SCOPED_TRACE(reflectVertices);
      SCOPED_TRACE(reversedRows);
      auto fixture = make_periodic_holonomy_route_fixture();
      if (reflectVertices)
        fixture = reflect_periodic_holonomy_route_fixture(fixture);
      if (reversedRows) fixture = reorder_periodic_holonomy_faces(fixture);
      const auto &mesh = fixture.mesh;
      ASSERT_EQ(mesh.V.rows(), 80);
      ASSERT_EQ(mesh.F.rows(), 128);
      ASSERT_EQ(fixture.expectedRoute.size(), 32U);
      const int gaugeFace = fixture.expectedRoute.front().targetFace;
      ASSERT_GE(gaugeFace, 0);
      ASSERT_LT(gaugeFace, mesh.F.rows());
      const auto field = changeGauge ? balanced_periodic_route_field(fixture)
                                     : fixture.authoritativeField;
      ASSERT_EQ(field.singularIndices.size(), 0U);
      ASSERT_EQ(field.rawField.rows(), mesh.F.rows());
      ASSERT_EQ(field.rawField.cols(), 12);
      for (int face = 0; face < mesh.F.rows(); ++face) {
        for (int branch = 0; branch < 4; ++branch) {
          const int oldBranch = changeGauge && face == gaugeFace
                                    ? (branch + 3) % 4 : branch;
          for (int axis = 0; axis < 3; ++axis) {
            ASSERT_EQ(field.rawField(face, 3 * branch + axis),
                      fixture.authoritativeField.rawField(
                          face, 3 * oldBranch + axis));
          }
        }
      }
      SurfaceCellTracingOptions options;
      options.sourceFaceComponents.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
      options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
      const auto source = directional::geometry::surface_cell_tracing_detail::
          build_source_topology_regions(mesh.F, options);
      ASSERT_TRUE(source.has_value());
      ASSERT_EQ(source->regions().size(), 1U);
      const auto atlas = directional::authority::FieldTransportAtlas::make(
          mesh, *source, options.hardFeatureEdges, field);
      ASSERT_TRUE(atlas.has_value())
          << (atlas.has_value() ? "" : describe_field_atlas_build_error(atlas.error()));
      for (std::size_t index = 0U; index < 2U; ++index) {
        const auto &step = fixture.expectedRoute[index];
        const auto from = SourceFaceId::from_index(step.sourceFace,
            static_cast<std::size_t>(mesh.F.rows()));
        const auto to = SourceFaceId::from_index(step.targetFace,
            static_cast<std::size_t>(mesh.F.rows()));
        ASSERT_TRUE(from.has_value());
        ASSERT_TRUE(to.has_value());
        const auto transport = atlas.value().transport(
            step.currentTopology, from.value(), to.value());
        ASSERT_TRUE(transport.has_value());
        ASSERT_EQ(transport->transport.value(), changeGauge ? (index == 0U ? 1U : 3U) : 0U);
      }
      options.fieldTransportAtlas = &atlas.value();
      const auto network = directional::geometry::build_surface_cell_network(
          mesh.V, mesh.F, field, Eigen::VectorXd::Constant(mesh.V.rows(), 0.3), options);
      ASSERT_TRUE(network.phaseFront.is_produced())
          << curved_disk_factory_rejection_detail(network.phaseFront);
      const auto &front = network.phaseFront.product();
      ASSERT_EQ(front.gridU(), 16);
      ASSERT_EQ(front.gridV(), 7);
      ASSERT_EQ(front.cells().size(), 112U);
      ASSERT_TRUE(front.boundedDiskBoundaryPhases().empty());
      ASSERT_EQ(front.periodicHolonomies().size(), 1U);
      ASSERT_EQ(front.periodicHolonomies().front().action(),
          (directional::authority::GridAutomorphism{
              directional::authority::QuarterTurn{}, {16, 0}}));
      ASSERT_EQ(front.periodicHolonomies().front().route().oriented_steps().size(), 32U);
      std::optional<SurfaceCellNetwork> control;
      if (changeGauge) {
        const auto controlAtlas = directional::authority::FieldTransportAtlas::make(
            mesh, *source, options.hardFeatureEdges, fixture.authoritativeField);
        ASSERT_TRUE(controlAtlas.has_value());
        options.fieldTransportAtlas = &controlAtlas.value();
        control.emplace(directional::geometry::build_surface_cell_network(
            mesh.V, mesh.F, fixture.authoritativeField,
            Eigen::VectorXd::Constant(mesh.V.rows(), 0.3), options));
        ASSERT_TRUE(control->phaseFront.is_produced())
            << curved_disk_factory_rejection_detail(control->phaseFront);
        const auto &baseline = control->phaseFront.product();
        ASSERT_EQ(baseline.gridU(), front.gridU());
        ASSERT_EQ(baseline.gridV(), front.gridV());
        ASSERT_EQ(baseline.cells().size(), front.cells().size());
        ASSERT_EQ(baseline.edges().size(), front.edges().size());
        ASSERT_EQ(baseline.periodicHolonomies().size(), 1U);
        EXPECT_EQ(baseline.periodicHolonomies().front().action(),
                  front.periodicHolonomies().front().action());
        EXPECT_EQ(route_topology(baseline.periodicHolonomies().front().route()),
                  route_topology(front.periodicHolonomies().front().route()));
      }
      std::array<std::size_t, 4> directions{};
      std::array<std::size_t, 4> gaugeDirections{};
      for (std::size_t cellIndex = 0U; cellIndex < front.cells().size(); ++cellIndex) {
        const auto &cell = front.cells()[cellIndex];
        ASSERT_TRUE(cell.orientationValidated);
        const auto *baseline = control.has_value()
            ? &control->phaseFront.product().cells()[cellIndex] : nullptr;
        if (baseline != nullptr) { ASSERT_EQ(baseline->id, cell.id); }
        for (std::size_t side = 0U; side < 4U; ++side) {
          const auto delta = directional::authority::checked_subtract(
                                 cell.lattice[(side + 1U) % 4U].latticeCoordinate,
                                 cell.lattice[side].latticeCoordinate)
                                 .value();
          int direction = -1;
          if (delta == LatticeTranslation{1, 0}) direction = 0;
          if (delta == LatticeTranslation{0, 1}) direction = 1;
          if (delta == LatticeTranslation{-1, 0}) direction = 2;
          if (delta == LatticeTranslation{0, -1}) direction = 3;
          ASSERT_GE(direction, 0);
          const auto &path = cell.boundaryPaths[side];
          ASSERT_FALSE(path.empty());
          if (baseline != nullptr) {
            ASSERT_EQ(baseline->boundaryPaths[side].size(), path.size()); }
          for (std::size_t index = 0U; index < path.size(); ++index) {
            const auto &segment = path[index];
            ASSERT_GE(segment.face, 0);
            ASSERT_LT(segment.face, mesh.F.rows());
            ASSERT_TRUE(segment.family == 0 || segment.family == 1);
            ASSERT_TRUE(segment.sign == -1 || segment.sign == 1);
            const int branch = segment.family + (segment.sign < 0 ? 2 : 0);
            Eigen::RowVector3d displacement = Eigen::RowVector3d::Zero();
            for (int corner = 0; corner < 3; ++corner) {
              displacement += (segment.endBarycentric[corner] -
                               segment.startBarycentric[corner]) *
                              mesh.V.row(mesh.F(segment.face, corner));
            }
            ASSERT_TRUE(displacement.allFinite());
            ASSERT_GT(displacement.norm(), 0.0);
            displacement.normalize();
            int expectedBranch = -1;
            double best = -std::numeric_limits<double>::infinity();
            double second = best;
            for (int candidate = 0; candidate < 4; ++candidate) {
              const Eigen::RowVector3d axis =
                  field.rawField.block(segment.face, 3 * candidate, 1, 3);
              ASSERT_TRUE(axis.allFinite());
              ASSERT_GT(axis.norm(), 0.0);
              const double projection = displacement.dot(axis.normalized());
              if (projection > best) {
                second = best;
                best = projection;
                expectedBranch = candidate;
              } else {
                second = std::max(second, projection);
              }
            }
            ASSERT_GT(best, 1.0 - 1.0e-12);
            ASSERT_GT(best - second, 0.5);
            EXPECT_EQ(branch, expectedBranch);
            ++directions[static_cast<std::size_t>(direction)];
            if (segment.face == gaugeFace)
              ++gaugeDirections[static_cast<std::size_t>(direction)];
            if (baseline == nullptr) continue;
            const auto &old = baseline->boundaryPaths[side][index];
            ASSERT_EQ(old.face, segment.face);
            EXPECT_EQ(old.sourceChart, segment.sourceChart);
            for (int corner = 0; corner < 3; ++corner) {
              EXPECT_EQ(old.startBarycentric[corner], segment.startBarycentric[corner]);
              EXPECT_EQ(old.endBarycentric[corner], segment.endBarycentric[corner]);
            }
            const int oldBranch = old.family + (old.sign < 0 ? 2 : 0);
            EXPECT_EQ(branch, (oldBranch + (segment.face == gaugeFace ? 1 : 0)) % 4);
          }
        }
      }
      for (const auto count : directions) EXPECT_GT(count, 0U);
      EXPECT_GT(gaugeDirections[0], 0U);
      EXPECT_GT(gaugeDirections[2], 0U);
      EXPECT_GT(gaugeDirections[1] + gaugeDirections[3], 0U);
    }
  }
}

TEST(SurfaceCellChartSideRoutes, PeriodicChartPublishesDirectedSourceBranches) {
  ASSERT_NO_FATAL_FAILURE(expect_periodic_side_branch_binding(false));
}

TEST(SurfaceCellChartSideRoutes, PeriodicChartSideBranchesRespectFaceGauge) {
  ASSERT_NO_FATAL_FAILURE(expect_periodic_side_branch_binding(true));
}

void expect_periodic_corner_branch_binding(const bool changeGauge,
                                          const bool checkRefusal) {
  using directional::authority::GridAutomorphism;
  using directional::authority::LatticeTranslation;
  using directional::authority::OccurrenceId;
  using directional::authority::QuarterTurn;
  using directional::authority::SourceFaceId;
  using directional::geometry::SurfaceCellNetwork;
  using directional::geometry::SurfaceCellTracingOptions;
  using directional::geometry::SurfaceFrontBoundaryKind;
  using directional::geometry::SurfacePhaseFrontProduct;
  using directional::geometry::SurfacePhaseFrontProductError;
  using directional::geometry::SurfacePhaseFrontProductErrorCode;
  using directional::pipeline::SurfaceOccurrence;
  using directional::pipeline::SurfaceOccurrenceComplex;
  using directional::pipeline::SurfaceOccurrenceComplexError;
  using directional::pipeline::SurfaceOccurrenceComplexProducer;
  using directional::pipeline::SurfaceOccurrenceRelationKind;

  for (const bool reflectVertices : {false, true}) {
    for (const bool reversedRows : {false, true}) {
      SCOPED_TRACE(reflectVertices);
      SCOPED_TRACE(reversedRows);
      auto fixture = make_periodic_holonomy_route_fixture();
      if (reflectVertices)
        fixture = reflect_periodic_holonomy_route_fixture(fixture);
      if (reversedRows) fixture = reorder_periodic_holonomy_faces(fixture);
      const auto &mesh = fixture.mesh;
      ASSERT_EQ(mesh.V.rows(), 80);
      ASSERT_EQ(mesh.F.rows(), 128);
      ASSERT_EQ(fixture.expectedRoute.size(), 32U);
      const int gaugeFace = fixture.expectedRoute.front().targetFace;
      ASSERT_GE(gaugeFace, 0);
      ASSERT_LT(gaugeFace, mesh.F.rows());
      const auto field = changeGauge ? balanced_periodic_route_field(fixture)
                                     : fixture.authoritativeField;
      ASSERT_EQ(field.singularIndices.size(), 0U);
      ASSERT_EQ(field.rawField.rows(), mesh.F.rows());
      ASSERT_EQ(field.rawField.cols(), 12);
      for (int face = 0; face < mesh.F.rows(); ++face) {
        for (int branch = 0; branch < 4; ++branch) {
          const int oldBranch = changeGauge && face == gaugeFace
                                    ? (branch + 3) % 4 : branch;
          for (int axis = 0; axis < 3; ++axis) {
            ASSERT_EQ(field.rawField(face, 3 * branch + axis),
                      fixture.authoritativeField.rawField(
                          face, 3 * oldBranch + axis));
          }
        }
      }
      SurfaceCellTracingOptions options;
      options.sourceFaceComponents.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
      options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
      const auto source = directional::geometry::surface_cell_tracing_detail::
          build_source_topology_regions(mesh.F, options);
      ASSERT_TRUE(source.has_value());
      ASSERT_EQ(source->regions().size(), 1U);
      const auto atlas = directional::authority::FieldTransportAtlas::make(
          mesh, *source, options.hardFeatureEdges, field);
      ASSERT_TRUE(atlas.has_value())
          << (atlas.has_value() ? "" : describe_field_atlas_build_error(atlas.error()));
      for (std::size_t index = 0U; index < 2U; ++index) {
        const auto &step = fixture.expectedRoute[index];
        const auto from = SourceFaceId::from_index(step.sourceFace,
            static_cast<std::size_t>(mesh.F.rows()));
        const auto to = SourceFaceId::from_index(step.targetFace,
            static_cast<std::size_t>(mesh.F.rows()));
        ASSERT_TRUE(from.has_value());
        ASSERT_TRUE(to.has_value());
        const auto transport = atlas.value().transport(
            step.currentTopology, from.value(), to.value());
        ASSERT_TRUE(transport.has_value());
        ASSERT_EQ(transport->transport.value(), changeGauge ? (index == 0U ? 1U : 3U) : 0U);
      }
      options.fieldTransportAtlas = &atlas.value();
      const auto network = directional::geometry::build_surface_cell_network(
          mesh.V, mesh.F, field, Eigen::VectorXd::Constant(mesh.V.rows(), 0.3), options);
      ASSERT_TRUE(network.phaseFront.is_produced())
          << curved_disk_factory_rejection_detail(network.phaseFront);
      const auto &front = network.phaseFront.product();
      ASSERT_EQ(front.gridU(), 16);
      ASSERT_EQ(front.gridV(), 7);
      ASSERT_EQ(front.cells().size(), 112U);
      ASSERT_EQ(front.edges().size(), 448U);
      ASSERT_TRUE(front.boundedDiskBoundaryPhases().empty());
      ASSERT_EQ(front.periodicHolonomies().size(), 1U);
      ASSERT_EQ(front.periodicHolonomies().front().action(),
                (GridAutomorphism{QuarterTurn{}, {16, 0}}));
      ASSERT_EQ(front.periodicHolonomies().front().route().oriented_steps().size(), 32U);
      std::optional<SurfaceCellNetwork> control;
      if (changeGauge) {
        const auto controlAtlas = directional::authority::FieldTransportAtlas::make(
            mesh, *source, options.hardFeatureEdges, fixture.authoritativeField);
        ASSERT_TRUE(controlAtlas.has_value());
        options.fieldTransportAtlas = &controlAtlas.value();
        control.emplace(directional::geometry::build_surface_cell_network(
            mesh.V, mesh.F, fixture.authoritativeField,
            Eigen::VectorXd::Constant(mesh.V.rows(), 0.3), options));
        ASSERT_TRUE(control->phaseFront.is_produced())
            << curved_disk_factory_rejection_detail(control->phaseFront);
        const auto &baseline = control->phaseFront.product();
        ASSERT_EQ(baseline.gridU(), front.gridU());
        ASSERT_EQ(baseline.gridV(), front.gridV());
        ASSERT_EQ(baseline.cells().size(), front.cells().size());
        ASSERT_EQ(baseline.edges().size(), front.edges().size());
        ASSERT_EQ(baseline.periodicHolonomies().size(), 1U);
        EXPECT_EQ(baseline.periodicHolonomies().front().action(),
                  front.periodicHolonomies().front().action());
        EXPECT_EQ(route_topology(baseline.periodicHolonomies().front().route()),
                  route_topology(front.periodicHolonomies().front().route()));
      }
      std::map<int, std::pair<int, int>> ringIndex;
      const auto rings = periodic_cylinder_vertex_rings();
      for (std::size_t layer = 0U; layer < rings.size(); ++layer) {
        ASSERT_EQ(rings[layer].size(), 16U);
        for (int column = 0; column < 16; ++column)
          ASSERT_TRUE(ringIndex.emplace(rings[layer][static_cast<std::size_t>(column)],
              std::make_pair(static_cast<int>(layer), column)).second);
      }
      ASSERT_EQ(ringIndex.size(), 80U);
      std::vector<int> expectedBranches(static_cast<std::size_t>(mesh.F.rows()), -1);
      for (int face = 0; face < mesh.F.rows(); ++face) {
        Eigen::RowVector3d direction = Eigen::RowVector3d::Zero();
        int alongRingEdges = 0;
        for (int corner = 0; corner < 3; ++corner) {
          const int first = mesh.F(face, corner);
          const int second = mesh.F(face, (corner + 1) % 3);
          const auto a = ringIndex.find(first);
          const auto b = ringIndex.find(second);
          ASSERT_NE(a, ringIndex.end());
          ASSERT_NE(b, ringIndex.end());
          if (a->second.first != b->second.first) continue;
          ASSERT_TRUE((a->second.second + 1) % 16 == b->second.second ||
                      (b->second.second + 1) % 16 == a->second.second);
          direction = (a->second.second + 1) % 16 == b->second.second
              ? (mesh.V.row(second) - mesh.V.row(first)).eval()
              : (mesh.V.row(first) - mesh.V.row(second)).eval();
          ++alongRingEdges;
        }
        ASSERT_EQ(alongRingEdges, 1);
        ASSERT_TRUE(direction.allFinite());
        ASSERT_GT(direction.norm(), 0.0);
        direction.normalize();
        int expected = -1;
        double best = -std::numeric_limits<double>::infinity();
        double second = best;
        for (int branch = 0; branch < 4; ++branch) {
          const Eigen::RowVector3d axis = field.rawField.block(face, 3 * branch, 1, 3);
          ASSERT_TRUE(axis.allFinite());
          ASSERT_GT(axis.norm(), 0.0);
          const double projection = direction.dot(axis.normalized());
          if (projection > best) {
            second = best;
            best = projection;
            expected = branch;
          } else {
            second = std::max(second, projection);
          }
        }
        ASSERT_GT(best, 1.0 - 1.0e-12);
        ASSERT_GT(best - second, 0.5);
        ASSERT_EQ(expected, ((reflectVertices ? 2 : 0) +
                             (changeGauge && face == gaugeFace ? 1 : 0)) % 4);
        expectedBranches[static_cast<std::size_t>(face)] = expected;
      }
      std::size_t corners = 0U;
      std::size_t gaugeCorners = 0U;
      for (std::size_t cellIndex = 0U; cellIndex < front.cells().size(); ++cellIndex) {
        const auto &cell = front.cells()[cellIndex];
        ASSERT_TRUE(cell.orientationValidated);
        const auto *baseline = control.has_value()
            ? &control->phaseFront.product().cells()[cellIndex] : nullptr;
        if (baseline != nullptr) { ASSERT_EQ(baseline->id, cell.id); }
        for (std::size_t corner = 0U; corner < 4U; ++corner) {
          const int face = cell.corners[corner].face;
          const auto &state = cell.lattice[corner];
          ASSERT_GE(face, 0);
          ASSERT_LT(face, mesh.F.rows());
          ASSERT_GE(state.branchRotation, 0);
          ASSERT_LT(state.branchRotation, 4);
          EXPECT_EQ(state.branchRotation, expectedBranches[static_cast<std::size_t>(face)]);
          ++corners;
          if (face == gaugeFace) ++gaugeCorners;
          if (baseline == nullptr) continue;
          const auto &old = baseline->lattice[corner];
          EXPECT_EQ(baseline->corners[corner].face, face);
          EXPECT_EQ(old.sourceChart, state.sourceChart);
          EXPECT_EQ(old.latticeCoordinate, state.latticeCoordinate);
          EXPECT_EQ(old.scaleLevel, state.scaleLevel);
          for (int axis = 0; axis < 2; ++axis) EXPECT_EQ(old.phase[axis], state.phase[axis]);
          for (int axis = 0; axis < 3; ++axis)
            EXPECT_EQ(baseline->corners[corner].barycentric[axis],
                      cell.corners[corner].barycentric[axis]);
          EXPECT_EQ(state.branchRotation,
                    (old.branchRotation + (face == gaugeFace ? 1 : 0)) % 4);
        }
      }
      EXPECT_EQ(corners, 448U);
      EXPECT_GT(gaugeCorners, 0U);
      const auto construction = SurfaceOccurrenceComplexProducer::produce(mesh.V, mesh.F, front);
      const auto *published = std::get_if<SurfaceOccurrenceComplex>(&construction);
      const auto *error = std::get_if<SurfaceOccurrenceComplexError>(&construction);
      ASSERT_NE(published, nullptr)
          << "The periodic corner fixture must reach A5: "
          << (error == nullptr ? "unknown" :
              directional::pipeline::surface_occurrence_complex_error_name(error->code))
          << ':' << (error == nullptr ? "" : error->isolationSite);
      ASSERT_EQ(published->occurrences().size(), 448U);
      std::map<OccurrenceId, const SurfaceOccurrence *> occurrences;
      for (const auto &occurrence : published->occurrences()) {
        ASSERT_TRUE(occurrences.emplace(occurrence.id, &occurrence).second);
        const auto face = front.sourceTopologyRegions().row_for_topology(
            occurrence.placement.selectedFace);
        ASSERT_TRUE(face.has_value());
        ASSERT_LT(face->index(), expectedBranches.size());
        EXPECT_EQ(occurrence.placement.lattice.branchRotation,
                  expectedBranches[static_cast<std::size_t>(face->index())]);
      }
      std::size_t periodicRelations = 0U;
      std::size_t differentLocalBranches = 0U;
      for (const auto &relation : published->owned_relations()) {
        if (relation.id.kind != SurfaceOccurrenceRelationKind::Periodic) continue;
        ++periodicRelations;
        const auto first = occurrences.find(relation.id.first);
        const auto second = occurrences.find(relation.id.second);
        ASSERT_NE(first, occurrences.end());
        ASSERT_NE(second, occurrences.end());
        const auto &from = first->second->placement.lattice;
        const auto &to = second->second->placement.lattice;
        const auto delta = directional::authority::checked_subtract(
                               to.latticeCoordinate, from.latticeCoordinate)
                               .value();
        ASSERT_TRUE((delta == LatticeTranslation{16, 0} ||
                     delta == LatticeTranslation{-16, 0}));
        const GridAutomorphism expected{QuarterTurn{}, delta};
        ASSERT_TRUE(relation.evidence.canonicalTransport.has_value());
        ASSERT_TRUE(relation.evidence.canonicalRelationValue.has_value());
        EXPECT_EQ(*relation.evidence.canonicalTransport, expected);
        EXPECT_EQ(*relation.evidence.canonicalRelationValue, expected);
        EXPECT_EQ(from.scaleLevel, to.scaleLevel);
        if (from.branchRotation != to.branchRotation) ++differentLocalBranches;
      }
      EXPECT_EQ(periodicRelations, 14U);
      if (changeGauge) { EXPECT_GT(differentLocalBranches, 0U); }
      if (!checkRefusal) continue;
      const auto controlProduct = rebuild_checked_region_reference_product(
          mesh, front, atlas.value(), front.edges(), front.cells());
      ASSERT_TRUE(std::holds_alternative<SurfacePhaseFrontProduct>(controlProduct));
      const auto cutEdge = std::find_if(front.edges().begin(), front.edges().end(),
          [&](const auto &edge) {
            return edge.boundaryKind == SurfaceFrontBoundaryKind::PeriodicCut &&
                   (edge.from.face == gaugeFace || edge.to.face == gaugeFace);
          });
      ASSERT_NE(cutEdge, front.edges().end());
      const auto selectedCoordinate = cutEdge->from.face == gaugeFace
          ? cutEdge->fromLattice.latticeCoordinate : cutEdge->toLattice.latticeCoordinate;
      for (const bool invalidRange : {false, true}) {
        SCOPED_TRACE(invalidRange);
        auto cells = front.cells();
        auto edges = front.edges();
        const auto change = [&](auto &state) {
          if (state.latticeCoordinate != selectedCoordinate) return false;
          state.branchRotation = invalidRange ? state.branchRotation + 4
                                             : (state.branchRotation + 1) % 4;
          return true;
        };
        std::size_t changedCorners = 0U;
        std::size_t changedEndpoints = 0U;
        for (auto &cell : cells)
          for (auto &state : cell.lattice)
            if (change(state)) ++changedCorners;
        for (auto &edge : edges) {
          if (change(edge.fromLattice)) ++changedEndpoints;
          if (change(edge.toLattice)) ++changedEndpoints;
        }
        ASSERT_GT(changedCorners, 0U);
        ASSERT_EQ(changedEndpoints, 2U * changedCorners);
        const auto rejected = rebuild_checked_region_reference_product(
            mesh, front, atlas.value(), std::move(edges), std::move(cells));
        const auto *rejection = std::get_if<SurfacePhaseFrontProductError>(&rejected);
        ASSERT_NE(rejection, nullptr);
        EXPECT_EQ(rejection->code,
                  SurfacePhaseFrontProductErrorCode::NonReciprocalPeriodicRelation);
      }
    }
  }
}

TEST(SurfaceCellChartSideRoutes, PeriodicChartPublishesCornerSourceBranches) {
  ASSERT_NO_FATAL_FAILURE(expect_periodic_corner_branch_binding(false, false));
}

TEST(SurfaceCellChartSideRoutes, PeriodicChartCornerBranchesRespectFaceGauge) {
  ASSERT_NO_FATAL_FAILURE(expect_periodic_corner_branch_binding(true, false));
}

TEST(SurfaceCellChartSideRoutes, PeriodicChartRejectsIncorrectCornerBranch) {
  ASSERT_NO_FATAL_FAILURE(expect_periodic_corner_branch_binding(true, true));
}

void expect_periodic_cell_interior_side_carriers(const bool changeGauge) {
  using directional::authority::SourceEdgeTopologyKey;
  using directional::authority::SourceFaceId;
  using directional::authority::SourceFaceTopologyKey;
  using directional::geometry::SurfaceCellNetwork;
  using directional::pipeline::SurfaceOccurrenceComplex;
  using directional::pipeline::SurfaceOccurrenceComplexProducer;

  for (const bool reflectVertices : {false, true}) {
    for (const bool reversedRows : {false, true}) {
      SCOPED_TRACE(reflectVertices);
      SCOPED_TRACE(reversedRows);
      auto fixture = make_periodic_holonomy_route_fixture();
      if (reflectVertices)
        fixture = reflect_periodic_holonomy_route_fixture(fixture);
      if (reversedRows) fixture = reorder_periodic_holonomy_faces(fixture);
      const auto &mesh = fixture.mesh;
      ASSERT_EQ(mesh.V.rows(), 80);
      ASSERT_EQ(mesh.F.rows(), 128);
      const auto rings = periodic_cylinder_vertex_rings();
      std::vector<std::pair<int, int>> vertexChart(80U, {-1, -1});
      for (std::size_t layer = 0U; layer < rings.size(); ++layer)
        for (int column = 0; column < 16; ++column)
          vertexChart[static_cast<std::size_t>(rings[layer][column])] =
              {column, static_cast<int>(layer)};
      std::map<SourceEdgeTopologyKey, std::vector<int>> incident;
      std::vector<std::array<int, 3>> faceKeys;
      for (int face = 0; face < mesh.F.rows(); ++face) {
        std::array<int, 3> key{mesh.F(face, 0), mesh.F(face, 1), mesh.F(face, 2)};
        std::sort(key.begin(), key.end());
        faceKeys.push_back(key);
        for (int corner = 0; corner < 3; ++corner)
          incident[test_source_edge_topology(
              mesh.F(face, corner), mesh.F(face, (corner + 1) % 3))].push_back(face);
      }
      const auto gaugeCarrier = test_source_edge_topology(rings[1][1], rings[2][1]);
      const auto gaugePair = incident.find(gaugeCarrier);
      ASSERT_NE(gaugePair, incident.end());
      ASSERT_EQ(gaugePair->second.size(), 2U);
      const int first = gaugePair->second[0];
      const int second = gaugePair->second[1];
      const int gaugeFace = faceKeys[first] < faceKeys[second] ? second : first;
      auto field = fixture.authoritativeField;
      ASSERT_EQ(field.singularIndices.size(), 0U);
      if (changeGauge) {
        for (int corner = 0; corner < 3; ++corner) {
          const auto key = test_source_edge_topology(
              mesh.F(gaugeFace, corner), mesh.F(gaugeFace, (corner + 1) % 3));
          auto *transition = transition_for_edge(field, key);
          ASSERT_NE(transition, nullptr);
          ASSERT_GE(transition->firstFace, 0);
          ASSERT_GE(transition->secondFace, 0);
          ASSERT_EQ(transition->matching, 0);
          ASSERT_GE(transition->sourceEdge, 0);
          ASSERT_LT(transition->sourceEdge, field.matching.size());
          transition->matching = transition->secondFace == gaugeFace ? 1 : -1;
          field.matching[transition->sourceEdge] = transition->matching;
        }
        const Eigen::RowVector3d primary = field.primaryDirections.row(gaugeFace);
        field.primaryDirections.row(gaugeFace) = -field.secondaryDirections.row(gaugeFace);
        field.secondaryDirections.row(gaugeFace) = primary;
        for (int branch = 0; branch < 4; ++branch)
          field.rawField.block(gaugeFace, 3 * branch, 1, 3) =
              fixture.authoritativeField.rawField.block(
                  gaugeFace, 3 * ((branch + 3) % 4), 1, 3);
      }
      for (int face = 0; face < mesh.F.rows(); ++face)
        for (int branch = 0; branch < 4; ++branch)
          for (int axis = 0; axis < 3; ++axis)
            ASSERT_EQ(field.rawField(face, 3 * branch + axis),
                fixture.authoritativeField.rawField(face,
                    3 * ((branch + (changeGauge && face == gaugeFace ? 3 : 0)) % 4) + axis));
      directional::geometry::SurfaceCellTracingOptions options;
      options.sourceFaceComponents.assign(128U, 0);
      options.sourceFaceSheets.assign(128U, 0);
      const auto source = directional::geometry::surface_cell_tracing_detail::
          build_source_topology_regions(mesh.F, options);
      ASSERT_TRUE(source.has_value());
      ASSERT_EQ(source->regions().size(), 1U);
      const auto atlas = directional::authority::FieldTransportAtlas::make(
          mesh, *source, options.hardFeatureEdges, field);
      ASSERT_TRUE(atlas.has_value());
      const int otherFace = gaugeFace == first ? second : first;
      const auto gaugeRow = SourceFaceId::from_index(gaugeFace, 128U).value();
      const auto otherRow = SourceFaceId::from_index(otherFace, 128U).value();
      const auto intoGauge = atlas.value().transport(gaugeCarrier, otherRow, gaugeRow);
      const auto outOfGauge = atlas.value().transport(gaugeCarrier, gaugeRow, otherRow);
      ASSERT_TRUE(intoGauge.has_value());
      ASSERT_TRUE(outOfGauge.has_value());
      ASSERT_EQ(intoGauge->transport.value(), changeGauge ? 1U : 0U);
      ASSERT_EQ(outOfGauge->transport.value(), changeGauge ? 3U : 0U);
      options.fieldTransportAtlas = &atlas.value();
      const auto network = directional::geometry::build_surface_cell_network(
          mesh.V, mesh.F, field, Eigen::VectorXd::Constant(mesh.V.rows(), 0.3), options);
      ASSERT_TRUE(network.phaseFront.is_produced())
          << curved_disk_factory_rejection_detail(network.phaseFront);
      const auto &front = network.phaseFront.product();
      ASSERT_EQ(front.gridU(), 16);
      ASSERT_EQ(front.gridV(), 7);
      ASSERT_EQ(front.cells().size(), 112U);
      ASSERT_EQ(front.edges().size(), 448U);
      ASSERT_EQ(front.periodicHolonomies().size(), 1U);
      ASSERT_EQ(front.periodicHolonomies().front().action(),
          (directional::authority::GridAutomorphism{
              directional::authority::QuarterTurn{}, {16, 0}}));
      ASSERT_EQ(front.periodicHolonomies().front().route().oriented_steps().size(), 32U);
      std::optional<SurfaceCellNetwork> control;
      if (changeGauge) {
        const auto controlAtlas = directional::authority::FieldTransportAtlas::make(
            mesh, *source, options.hardFeatureEdges, fixture.authoritativeField);
        ASSERT_TRUE(controlAtlas.has_value());
        options.fieldTransportAtlas = &controlAtlas.value();
        control.emplace(directional::geometry::build_surface_cell_network(
            mesh.V, mesh.F, fixture.authoritativeField,
            Eigen::VectorXd::Constant(mesh.V.rows(), 0.3), options));
        ASSERT_TRUE(control->phaseFront.is_produced());
        ASSERT_EQ(control->phaseFront.product().cells().size(), front.cells().size());
      }
      const auto construction = SurfaceOccurrenceComplexProducer::produce(mesh.V, mesh.F, front);
      const auto *published = std::get_if<SurfaceOccurrenceComplex>(&construction);
      ASSERT_NE(published, nullptr);
      const directional::geometry::SourceChartTransitionGraph charts(
          mesh.F, front.sourceTopologyRegions(), front.hardFeatureEdges(), 0.0);
      ASSERT_TRUE(charts.available());
      const auto sourcePosition = [&](const Eigen::Vector2d &point) {
        const int column = std::clamp(static_cast<int>(std::floor(point.x())), 0, 15);
        const int layer = std::clamp(static_cast<int>(std::floor(point.y())), 0, 3);
        const double u = point.x() - column;
        const double v = point.y() - layer;
        const Eigen::RowVector3d lower =
            (1.0 - u) * mesh.V.row(rings[layer][column]) +
            u * mesh.V.row(rings[layer][(column + 1) % 16]);
        const Eigen::RowVector3d upper =
            (1.0 - u) * mesh.V.row(rings[layer + 1][column]) +
            u * mesh.V.row(rings[layer + 1][(column + 1) % 16]);
        return Eigen::RowVector3d((1.0 - v) * lower + v * upper);
      };
      std::size_t collinearIntervals = 0U;
      std::size_t cutIntervals = 0U;
      std::size_t cutSides = 0U;
      std::size_t gaugeCarrierIntervals = 0U;
      std::map<SourceEdgeTopologyKey, std::array<std::set<SourceFaceTopologyKey>, 2>> cutFaces;
      for (std::size_t cellIndex = 0U; cellIndex < front.cells().size(); ++cellIndex) {
        const auto &cell = front.cells()[cellIndex];
        ASSERT_TRUE(cell.orientationValidated);
        const auto occurrenceCell = std::find_if(published->cells().begin(), published->cells().end(),
            [&](const auto &value) { return value.id == cell.id; });
        ASSERT_NE(occurrenceCell, published->cells().end());
        Eigen::Vector2d cellCenter = Eigen::Vector2d::Zero();
        for (const auto &state : cell.lattice)
          cellCenter += Eigen::Vector2d(static_cast<double>(state.latticeCoordinate.x),
                                        4.0 * static_cast<double>(state.latticeCoordinate.y) / 7.0) / 4.0;
        for (std::size_t side = 0U; side < 4U; ++side) {
          const auto from = cell.lattice[side].latticeCoordinate;
          const auto to = cell.lattice[(side + 1U) % 4U].latticeCoordinate;
          const Eigen::Vector2d start(static_cast<double>(from.x), 4.0 * static_cast<double>(from.y) / 7.0);
          const Eigen::Vector2d end(static_cast<double>(to.x), 4.0 * static_cast<double>(to.y) / 7.0);
          const Eigen::Vector2d delta = end - start;
          ASSERT_TRUE((from.x == to.x) != (from.y == to.y));
          const bool cutSide = from.x == to.x && (from.x == 0 || from.x == 16);
          if (cutSide) ++cutSides;
          const auto &path = cell.boundaryPaths[side];
          const auto &spans = occurrenceCell->directedSideAuthority[side].spans;
          ASSERT_FALSE(path.empty());
          ASSERT_EQ(spans.size(), path.size());
          const auto *baseline = control.has_value()
              ? &control->phaseFront.product().cells()[cellIndex].boundaryPaths[side] : nullptr;
          if (baseline != nullptr) { ASSERT_EQ(baseline->size(), path.size()); }
          double previous = 0.0;
          for (std::size_t index = 0U; index < path.size(); ++index) {
            const auto &segment = path[index];
            ASSERT_GE(segment.face, 0);
            ASSERT_LT(segment.face, mesh.F.rows());
            std::array<Eigen::Vector2d, 3> coordinates;
            int minimumColumn = 16;
            int maximumColumn = 0;
            for (int corner = 0; corner < 3; ++corner) {
              const auto coordinate = vertexChart[static_cast<std::size_t>(mesh.F(segment.face, corner))];
              ASSERT_GE(coordinate.first, 0);
              coordinates[corner] = Eigen::Vector2d(coordinate.first, coordinate.second);
              minimumColumn = std::min(minimumColumn, coordinate.first);
              maximumColumn = std::max(maximumColumn, coordinate.first);
            }
            if (minimumColumn == 0 && maximumColumn == 15)
              for (auto &coordinate : coordinates)
                if (coordinate.x() == 0.0) coordinate.x() = 16.0;
            std::array<Eigen::Vector2d, 2> chartPoints{
                Eigen::Vector2d::Zero(), Eigen::Vector2d::Zero()};
            std::array<Eigen::RowVector3d, 2> positions{
                Eigen::RowVector3d::Zero(), Eigen::RowVector3d::Zero()};
            for (int endpoint = 0; endpoint < 2; ++endpoint) {
              const auto &weights = endpoint == 0 ? segment.startBarycentric : segment.endBarycentric;
              ASSERT_TRUE(weights.allFinite());
              ASSERT_GE(weights.minCoeff(), 0.0);
              ASSERT_LE(weights.maxCoeff(), 1.0);
              ASSERT_NEAR(weights.sum(), 1.0, 1.0e-12);
              for (int corner = 0; corner < 3; ++corner) {
                chartPoints[endpoint] += weights[corner] * coordinates[corner];
                positions[endpoint] += weights[corner] * mesh.V.row(mesh.F(segment.face, corner));
              }
              const double parameter = from.x != to.x
                  ? (chartPoints[endpoint].x() - start.x()) / delta.x()
                  : (chartPoints[endpoint].y() - start.y()) / delta.y();
              EXPECT_GE(parameter, -1.0e-12);
              EXPECT_LE(parameter, 1.0 + 1.0e-12);
              if (endpoint == 0) EXPECT_NEAR(parameter, previous, 1.0e-12);
              else {
                EXPECT_GT(parameter, previous);
                previous = parameter;
              }
              const Eigen::Vector2d expected = start + parameter * delta;
              const Eigen::RowVector3d expectedPosition = sourcePosition(expected);
              for (int axis = 0; axis < 2; ++axis)
                EXPECT_NEAR(chartPoints[endpoint][axis], expected[axis], 1.0e-12);
              for (int axis = 0; axis < 3; ++axis)
                EXPECT_NEAR(positions[endpoint][axis], expectedPosition[axis], 1.0e-12);
            }
            const auto faceId = SourceFaceId::from_index(segment.face, 128U).value();
            const auto faceKey = source->topology_for_row(faceId);
            const auto chart = charts.chart(segment.face);
            ASSERT_TRUE(chart.has_value());
            ASSERT_TRUE(segment.sourceChart.has_value());
            EXPECT_EQ(*segment.sourceChart, chart->chart);
            EXPECT_EQ(spans[index].interiorBinding.face, faceKey);
            EXPECT_EQ(spans[index].interiorBinding.chart, *chart);
            EXPECT_EQ(spans[index].interiorBinding.sheet, test_isolation_sheet_id(0));
            int oppositeCorner = -1;
            for (int corner = 0; corner < 3; ++corner)
              if (segment.startBarycentric[corner] == 0.0 &&
                  segment.endBarycentric[corner] == 0.0) {
                ASSERT_EQ(oppositeCorner, -1);
                oppositeCorner = corner;
              }
            if (oppositeCorner >= 0) {
              ++collinearIntervals;
              const auto carrier = test_source_edge_topology(
                  mesh.F(segment.face, (oppositeCorner + 1) % 3),
                  mesh.F(segment.face, (oppositeCorner + 2) % 3));
              const auto *support = std::get_if<directional::authority::SourceEdgeSupport>(
                  &spans[index].support);
              ASSERT_NE(support, nullptr);
              EXPECT_EQ(support->edge, carrier);
              ASSERT_TRUE(spans[index].collinearEdge.has_value());
              EXPECT_EQ(*spans[index].collinearEdge, carrier);
              const int normalAxis = from.x == to.x ? 0 : 1;
              EXPECT_GT((coordinates[oppositeCorner][normalAxis] - start[normalAxis]) *
                        (cellCenter[normalAxis] - start[normalAxis]), 0.0);
              if (segment.face == gaugeFace && carrier == gaugeCarrier)
                ++gaugeCarrierIntervals;
              if (cutSide) {
                ++cutIntervals;
                cutFaces[carrier][from.x == 0 ? 0U : 1U].insert(faceKey);
              }
            } else {
              const auto *support = std::get_if<directional::authority::SourceFaceInteriorSupport>(
                  &spans[index].support);
              ASSERT_NE(support, nullptr);
              EXPECT_EQ(support->face, faceKey);
              EXPECT_FALSE(spans[index].collinearEdge.has_value());
              EXPECT_FALSE(cutSide);
            }
            ASSERT_TRUE(segment.family == 0 || segment.family == 1);
            ASSERT_TRUE(segment.sign == -1 || segment.sign == 1);
            Eigen::RowVector3d direction = positions[1] - positions[0];
            ASSERT_GT(direction.norm(), 0.0);
            direction.normalize();
            int expectedBranch = -1;
            double best = -std::numeric_limits<double>::infinity();
            double next = best;
            for (int branch = 0; branch < 4; ++branch) {
              const Eigen::RowVector3d axis = field.rawField.block(segment.face, 3 * branch, 1, 3);
              const double projection = direction.dot(axis.normalized());
              if (projection > best) {
                next = best;
                best = projection;
                expectedBranch = branch;
              } else next = std::max(next, projection);
            }
            ASSERT_GT(best, 1.0 - 1.0e-12);
            ASSERT_GT(best - next, 0.5);
            const int branch = segment.family + (segment.sign < 0 ? 2 : 0);
            EXPECT_EQ(branch, expectedBranch);
            if (baseline != nullptr) {
              const auto &old = (*baseline)[index];
              EXPECT_EQ(old.face, segment.face);
              EXPECT_EQ(old.sourceChart, segment.sourceChart);
              for (int coordinate = 0; coordinate < 3; ++coordinate) {
                EXPECT_EQ(old.startBarycentric[coordinate], segment.startBarycentric[coordinate]);
                EXPECT_EQ(old.endBarycentric[coordinate], segment.endBarycentric[coordinate]);
              }
              const int oldBranch = old.family + (old.sign < 0 ? 2 : 0);
              EXPECT_EQ(branch, (oldBranch + (segment.face == gaugeFace ? 1 : 0)) % 4);
            }
          }
          EXPECT_NEAR(previous, 1.0, 1.0e-12);
        }
      }
      EXPECT_EQ(collinearIntervals, 352U);
      EXPECT_EQ(cutSides, 14U);
      EXPECT_EQ(cutIntervals, 20U);
      EXPECT_GT(gaugeCarrierIntervals, 0U);
      ASSERT_EQ(cutFaces.size(), 4U);
      for (std::size_t layer = 0U; layer + 1U < rings.size(); ++layer) {
        const auto carrier = test_source_edge_topology(rings[layer][0], rings[layer + 1U][0]);
        const auto found = cutFaces.find(carrier);
        ASSERT_NE(found, cutFaces.end());
        ASSERT_EQ(found->second[0].size(), 1U);
        ASSERT_EQ(found->second[1].size(), 1U);
        EXPECT_NE(*found->second[0].begin(), *found->second[1].begin());
      }
    }
  }
}

TEST(SurfaceCellChartSideRoutes, PeriodicChartBindsCellInteriorSideCarriers) {
  ASSERT_NO_FATAL_FAILURE(expect_periodic_cell_interior_side_carriers(false));
}

TEST(SurfaceCellChartSideRoutes, PeriodicChartSideCarriersRespectFaceGauge) {
  ASSERT_NO_FATAL_FAILURE(expect_periodic_cell_interior_side_carriers(true));
}

int periodic_local_route_vertex(const int vertex, const bool reflected) {
  if (!reflected) return vertex;
  for (const auto &ring : periodic_cylinder_vertex_rings()) {
    const auto found = std::find(ring.begin(), ring.end(), vertex);
    if (found == ring.end()) continue;
    const auto column = static_cast<std::size_t>(std::distance(ring.begin(), found));
    return ring[(ring.size() - column) % ring.size()];
  }
  throw std::runtime_error("The periodic route vertex is outside the source rings.");
}

int periodic_local_route_face_row(
    const PeriodicHolonomyRouteFixture &fixture,
    std::array<int, 3> key, const bool reflected) {
  for (int &vertex : key) vertex = periodic_local_route_vertex(vertex, reflected);
  std::sort(key.begin(), key.end());
  int selected = -1;
  for (int face = 0; face < fixture.mesh.F.rows(); ++face) {
    std::array<int, 3> actual{fixture.mesh.F(face, 0), fixture.mesh.F(face, 1),
                              fixture.mesh.F(face, 2)};
    std::sort(actual.begin(), actual.end());
    if (actual != key) continue;
    if (selected >= 0) return -1;
    selected = face;
  }
  return selected;
}

void expect_periodic_local_side_route(
    const PeriodicHolonomyRouteFixture &fixture,
    const directional::authority::FieldTransportAtlas &atlas,
    const directional::geometry::SurfacePhaseFrontProduct &front,
    const directional::pipeline::SurfaceOccurrenceComplex &published,
    const bool reflected,
    directional::authority::LatticeTranslation from,
    directional::authority::LatticeTranslation to,
    const std::vector<std::array<int, 3>> &faceKeys,
    const std::vector<int> &rotations,
    const int pivot, const bool requireCancellation) {
  using directional::authority::GridAutomorphism;
  using directional::authority::SourceFaceId;
  if (reflected) {
    from.x = 16 - from.x;
    to.x = 16 - to.x;
  }
  ASSERT_GE(faceKeys.size(), 2U);
  ASSERT_EQ(rotations.size() + 1U, faceKeys.size());
  const auto matches = [&](const auto &edge) {
    return edge.fromLattice.latticeCoordinate == from &&
           edge.toLattice.latticeCoordinate == to;
  };
  ASSERT_EQ(std::count_if(front.edges().begin(), front.edges().end(), matches), 1);
  const auto edge = std::find_if(front.edges().begin(), front.edges().end(), matches);
  ASSERT_NE(edge, front.edges().end());
  const auto cell = std::find_if(front.cells().begin(), front.cells().end(),
      [&](const auto &value) { return value.id == edge->filledCell; });
  ASSERT_NE(cell, front.cells().end());
  ASSERT_TRUE(cell->orientationValidated);
  ASSERT_GE(edge->filledSide, 0);
  ASSERT_LT(edge->filledSide, 4);
  const auto &path = cell->boundaryPaths[static_cast<std::size_t>(edge->filledSide)];
  ASSERT_EQ(path.size(), 2U);
  std::vector<int> rows;
  for (const auto &key : faceKeys) {
    const int row = periodic_local_route_face_row(fixture, key, reflected);
    ASSERT_GE(row, 0);
    rows.push_back(row);
  }
  ASSERT_EQ(path.front().face, rows.front());
  ASSERT_EQ(path.back().face, rows.back());
  if (pivot >= 0) {
    const int vertex = periodic_local_route_vertex(pivot, reflected);
    for (int corner = 0; corner < 3; ++corner) {
      ASSERT_EQ(path.front().endBarycentric[corner],
                fixture.mesh.F(rows.front(), corner) == vertex ? 1.0 : 0.0);
      ASSERT_EQ(path.back().startBarycentric[corner],
                fixture.mesh.F(rows.back(), corner) == vertex ? 1.0 : 0.0);
    }
  } else {
    ASSERT_EQ(rows.size(), 2U);
    for (int corner = 0; corner < 3; ++corner) {
      const int first = fixture.mesh.F(rows.front(), corner);
      const int last = fixture.mesh.F(rows.back(), corner);
      bool firstShared = false;
      bool lastShared = false;
      for (int other = 0; other < 3; ++other) {
        firstShared = firstShared || fixture.mesh.F(rows.back(), other) == first;
        lastShared = lastShared || fixture.mesh.F(rows.front(), other) == last;
      }
      if (firstShared) ASSERT_GT(path.front().endBarycentric[corner], 0.0);
      else ASSERT_EQ(path.front().endBarycentric[corner], 0.0);
      if (lastShared) ASSERT_GT(path.back().startBarycentric[corner], 0.0);
      else ASSERT_EQ(path.back().startBarycentric[corner], 0.0);
    }
  }
  EXPECT_TRUE(path.front().entryRoute.empty());
  EXPECT_EQ(path.front().entryEdge, -1);
  EXPECT_EQ(path.front().matching, 0);
  EXPECT_EQ(path.front().matchingEffort, 0.0);
  EXPECT_EQ(path.back().exitEdge, -1);
  const auto steps = path.back().entryRoute.oriented_steps();
  ASSERT_EQ(steps.size(), rotations.size());
  const auto interiorEdges = interior_source_edges(fixture.mesh);
  int totalMatching = 0;
  double absoluteEffort = 0.0;
  double signedEffort = 0.0;
  int expectedExit = -1;
  int expectedEntry = -1;
  for (std::size_t index = 0U; index < steps.size(); ++index) {
    std::vector<int> shared;
    for (int corner = 0; corner < 3; ++corner) {
      const int vertex = fixture.mesh.F(rows[index], corner);
      for (int other = 0; other < 3; ++other)
        if (fixture.mesh.F(rows[index + 1U], other) == vertex) shared.push_back(vertex);
    }
    ASSERT_EQ(shared.size(), 2U);
    const auto crossing = test_source_edge_topology(shared[0], shared[1]);
    const auto identity = interiorEdges.find(crossing);
    ASSERT_NE(identity, interiorEdges.end());
    const auto source = SourceFaceId::from_index(rows[index], 128U).value();
    const auto target = SourceFaceId::from_index(rows[index + 1U], 128U).value();
    const auto transport = atlas.transport(crossing, source, target);
    ASSERT_TRUE(transport.has_value());
    ASSERT_EQ(transport->transport.value(), static_cast<unsigned>(rotations[index]));
    ASSERT_TRUE(std::isfinite(transport->effort));
    if (rotations[index] != 0) { ASSERT_GT(std::abs(transport->effort), 1.0e-6); }
    EXPECT_EQ(steps[index].kind(), directional::authority::TransitionStepKind::Interior);
    EXPECT_EQ(steps[index].topology(), crossing);
    EXPECT_EQ(steps[index].orientation(), directional::authority::Orientation::Forward);
    ASSERT_TRUE(steps[index].interior().has_value());
    EXPECT_EQ(steps[index].interior()->index(),
              static_cast<std::size_t>(std::distance(interiorEdges.begin(), identity)));
    EXPECT_EQ(steps[index].transport(), (GridAutomorphism{transport->transport, {0, 0}}));
    totalMatching = (totalMatching + rotations[index]) % 4;
    absoluteEffort += std::abs(transport->effort);
    signedEffort += transport->effort;
    for (int corner = 0; corner < 3; ++corner) {
      if (index == 0U && fixture.mesh.F(rows[index], corner) != shared[0] &&
          fixture.mesh.F(rows[index], corner) != shared[1]) expectedExit = corner;
      if (index + 1U == steps.size() &&
          fixture.mesh.F(rows[index + 1U], corner) != shared[0] &&
          fixture.mesh.F(rows[index + 1U], corner) != shared[1]) expectedEntry = corner;
    }
  }
  ASSERT_GE(expectedExit, 0);
  ASSERT_GE(expectedEntry, 0);
  if (requireCancellation) { ASSERT_GT(absoluteEffort, std::abs(signedEffort) + 1.0e-6); }
  EXPECT_EQ(path.front().exitEdge, expectedExit);
  EXPECT_EQ(path.back().entryEdge, expectedEntry);
  EXPECT_EQ(path.back().matching, totalMatching);
  EXPECT_EQ(path.back().matchingEffort, absoluteEffort);
  EXPECT_EQ(path.back().entryRoute.composed_transport().value().rotation.value(),
            static_cast<unsigned>(totalMatching));
  const int previousBranch = path.front().family + (path.front().sign < 0 ? 2 : 0);
  const int currentBranch = path.back().family + (path.back().sign < 0 ? 2 : 0);
  EXPECT_EQ((previousBranch + totalMatching) % 4, currentBranch);
  const auto occurrenceCell = std::find_if(published.cells().begin(), published.cells().end(),
      [&](const auto &value) { return value.id == cell->id; });
  ASSERT_NE(occurrenceCell, published.cells().end());
  const auto &side = occurrenceCell->directedSideAuthority[
      static_cast<std::size_t>(edge->filledSide)];
  ASSERT_EQ(side.spans.size(), 2U);
  EXPECT_EQ(side.spans.front().interiorBinding.face,
      front.sourceTopologyRegions().topology_for_row(
          SourceFaceId::from_index(rows.front(), 128U).value()));
  EXPECT_EQ(side.spans.back().interiorBinding.face,
      front.sourceTopologyRegions().topology_for_row(
          SourceFaceId::from_index(rows.back(), 128U).value()));
  EXPECT_TRUE(side.spans.front().isolationTransitions.empty());
  EXPECT_TRUE(side.spans.back().isolationTransitions.empty());
  EXPECT_TRUE(side.isolationEvidence.empty());
}

void expect_periodic_local_route_publication(const bool vertexRoutes) {
  using directional::authority::GridAutomorphism;
  using directional::pipeline::SurfaceOccurrenceComplex;
  for (const bool reflected : {false, true}) {
    for (const bool reversedRows : {false, true}) {
      SCOPED_TRACE(reflected);
      SCOPED_TRACE(reversedRows);
      auto fixture = make_periodic_holonomy_route_fixture();
      if (reflected) fixture = reflect_periodic_holonomy_route_fixture(fixture);
      if (reversedRows) fixture = reorder_periodic_holonomy_faces(fixture);
      ASSERT_EQ(fixture.mesh.V.rows(), 80);
      ASSERT_EQ(fixture.mesh.F.rows(), 128);
      ASSERT_EQ(fixture.rawField.rows(), 128);
      ASSERT_EQ(fixture.rawField.cols(), 12);
      Eigen::MatrixXd raw = fixture.rawField;
      for (const std::array<int, 3> key :
           {std::array<int, 3>{0, 2, 3}, std::array<int, 3>{2, 5, 34}}) {
        const int row = periodic_local_route_face_row(fixture, key, reflected);
        ASSERT_GE(row, 0);
        const Eigen::Matrix<double, 1, 12> previous = raw.row(row);
        for (int branch = 0; branch < 4; ++branch)
          raw.block(row, 3 * branch, 1, 3) =
              std::cos(0.2) * previous.block(0, 3 * ((branch + 3) % 4), 1, 3) +
              std::sin(0.2) * previous.block(0, 3 * branch, 1, 3);
      }
      const auto field = directional::pipeline::finalize_surface_cell_raw_cross_field(
          fixture.mesh, raw);
      ASSERT_EQ(field.singularIndices.size(), 0U);
      directional::geometry::SurfaceCellTracingOptions options;
      options.sourceFaceComponents.assign(128U, 0);
      options.sourceFaceSheets.assign(128U, 0);
      const auto source = directional::geometry::surface_cell_tracing_detail::
          build_source_topology_regions(fixture.mesh.F, options);
      ASSERT_TRUE(source.has_value());
      ASSERT_EQ(source->regions().size(), 1U);
      const auto atlas = directional::authority::FieldTransportAtlas::make(
          fixture.mesh, *source, options.hardFeatureEdges, field);
      ASSERT_TRUE(atlas.has_value())
          << (atlas.has_value() ? "" : describe_field_atlas_build_error(atlas.error()));
      options.fieldTransportAtlas = &atlas.value();
      const auto network = directional::geometry::build_surface_cell_network(
          fixture.mesh.V, fixture.mesh.F, field,
          Eigen::VectorXd::Constant(80, 0.3), options);
      ASSERT_TRUE(network.phaseFront.is_produced())
          << curved_disk_factory_rejection_detail(network.phaseFront);
      const auto &front = network.phaseFront.product();
      ASSERT_EQ(front.gridU(), 16);
      ASSERT_EQ(front.gridV(), 7);
      ASSERT_EQ(front.cells().size(), 112U);
      ASSERT_TRUE(front.boundedDiskBoundaryPhases().empty());
      ASSERT_EQ(front.periodicHolonomies().size(), 1U);
      const auto &holonomy = front.periodicHolonomies().front();
      ASSERT_EQ(holonomy.action(),
          (GridAutomorphism{directional::authority::QuarterTurn{}, {16, 0}}));
      ASSERT_EQ(holonomy.route().oriented_steps().size(), 32U);
      ASSERT_EQ(holonomy.route().composed_transport().value(), GridAutomorphism::identity());
      const auto construction = directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, fixture.mesh.F, front);
      const auto *published = std::get_if<SurfaceOccurrenceComplex>(&construction);
      ASSERT_NE(published, nullptr);
      if (!vertexRoutes) {
        ASSERT_NO_FATAL_FAILURE(expect_periodic_local_side_route(fixture, atlas.value(),
            front, *published, reflected, {0, 1}, {1, 1},
            {{0, 2, 3}, {0, 1, 2}}, {3}, -1, false));
        ASSERT_NO_FATAL_FAILURE(expect_periodic_local_side_route(fixture, atlas.value(),
            front, *published, reflected, {1, 1}, {0, 1},
            {{0, 1, 2}, {0, 2, 3}}, {1}, -1, false));
        continue;
      }
      ASSERT_NO_FATAL_FAILURE(expect_periodic_local_side_route(fixture, atlas.value(),
          front, *published, reflected, {1, 1}, {1, 2},
          {{0, 1, 2}, {0, 2, 3}, {2, 3, 32}}, {1, 3}, 2, true));
      ASSERT_NO_FATAL_FAILURE(expect_periodic_local_side_route(fixture, atlas.value(),
          front, *published, reflected, {1, 2}, {1, 1},
          {{2, 32, 34}, {2, 5, 34}, {1, 2, 5}}, {1, 3}, 2, true));
      ASSERT_NO_FATAL_FAILURE(expect_periodic_local_side_route(fixture, atlas.value(),
          front, *published, reflected, {16, 1}, {16, 2},
          {{0, 3, 30}, {3, 30, 31}, {3, 31, 33}}, {0, 0}, 3, false));
      ASSERT_NO_FATAL_FAILURE(expect_periodic_local_side_route(fixture, atlas.value(),
          front, *published, reflected, {0, 2}, {0, 1},
          {{3, 32, 33}, {2, 3, 32}, {0, 2, 3}}, {0, 1}, 3, false));
      std::set<directional::authority::SourceEdgeTopologyKey> cut;
      const auto rings = periodic_cylinder_vertex_rings();
      for (std::size_t layer = 0U; layer + 1U < rings.size(); ++layer)
        cut.insert(test_source_edge_topology(rings[layer][0], rings[layer + 1U][0]));
      std::size_t localSteps = 0U;
      for (const auto &cell : front.cells())
        for (const auto &path : cell.boundaryPaths)
          for (const auto &segment : path)
            for (const auto &step : segment.entryRoute.oriented_steps()) {
              EXPECT_EQ(cut.count(step.topology()), 0U);
              ++localSteps;
            }
      EXPECT_EQ(localSteps, 384U);
    }
  }
}

TEST(SurfaceCellChartSideRoutes, PeriodicChartPublishesLocalTransportAndEffort) {
  ASSERT_NO_FATAL_FAILURE(expect_periodic_local_route_publication(false));
}

TEST(SurfaceCellChartSideRoutes, PeriodicChartPublishesCellInteriorVertexRoutes) {
  ASSERT_NO_FATAL_FAILURE(expect_periodic_local_route_publication(true));
}

TEST(SurfaceCellChartSideRoutes, PeriodicChartRejectsCrossedEmbeddedBarrier) {
  for (const bool reflected : {false, true}) {
    for (const bool reversedRows : {false, true}) {
      SCOPED_TRACE(reflected);
      SCOPED_TRACE(reversedRows);
      auto fixture = make_periodic_holonomy_route_fixture();
      if (reflected) fixture = reflect_periodic_holonomy_route_fixture(fixture);
      if (reversedRows) fixture = reorder_periodic_holonomy_faces(fixture);
      directional::geometry::SurfaceCellTracingOptions options;
      options.sourceFaceComponents.assign(128U, 0);
      options.sourceFaceSheets.assign(128U, 0);
      const auto crossing = reflected ? test_source_edge_topology(1, 3)
                                     : test_source_edge_topology(0, 2);
      options.reliefBarrierEdges.insert(crossing);
      options.reliefBarriersEmbedded = false;
      const auto source = directional::geometry::surface_cell_tracing_detail::
          build_source_topology_regions(fixture.mesh.F, options);
      ASSERT_TRUE(source.has_value());
      ASSERT_EQ(source->regions().size(), 1U);
      const auto atlas = directional::authority::FieldTransportAtlas::make(
          fixture.mesh, *source, options.hardFeatureEdges, fixture.authoritativeField);
      ASSERT_TRUE(atlas.has_value());
      options.fieldTransportAtlas = &atlas.value();
      const auto control = directional::geometry::build_surface_cell_network(
          fixture.mesh.V, fixture.mesh.F, fixture.authoritativeField,
          Eigen::VectorXd::Constant(80, 0.3), options);
      ASSERT_TRUE(control.phaseFront.is_produced())
          << curved_disk_factory_rejection_detail(control.phaseFront);
      ASSERT_EQ(control.phaseFront.product().cells().size(), 112U);
      const auto &firstCell = control.phaseFront.product().cells().front();
      ASSERT_EQ(firstCell.id.index(), 0U);
      const int side = reflected ? 1 : 2;
      const auto &path = firstCell.boundaryPaths[static_cast<std::size_t>(side)];
      ASSERT_EQ(path.size(), 2U);
      const auto steps = path.back().entryRoute.oriented_steps();
      ASSERT_EQ(steps.size(), 1U);
      ASSERT_EQ(steps.front().topology(), crossing);
      options.reliefBarriersEmbedded = true;
      const auto blocked = directional::geometry::build_surface_cell_network(
          fixture.mesh.V, fixture.mesh.F, fixture.authoritativeField,
          Eigen::VectorXd::Constant(80, 0.3), options);
      ASSERT_TRUE(blocked.phaseFront.is_rejected());
      EXPECT_EQ(blocked.phaseFront.rejection_reason(),
                directional::geometry::SurfacePhaseFrontFailureReason::InvalidPeriodicChart);
      const auto *failure = blocked.phaseFront.rejection();
      ASSERT_NE(failure, nullptr);
      EXPECT_EQ(failure->cell, 0);
      EXPECT_EQ(failure->side, side);
      EXPECT_EQ(blocked.phaseFront.produced_product(), nullptr);
      EXPECT_TRUE(blocked.seeds.empty());
      EXPECT_TRUE(blocked.traces.empty());
      EXPECT_TRUE(blocked.proposals.empty());
    }
  }
}

}

namespace {

using UniformExactVector = std::array<ENumber, 3>;

UniformExactVector uniform_exact_row(const Eigen::MatrixXd &vertices, int row) {
  return {directional::exact_predicates::exact_binary64(vertices(row, 0)),
          directional::exact_predicates::exact_binary64(vertices(row, 1)),
          directional::exact_predicates::exact_binary64(vertices(row, 2))};
}

UniformExactVector uniform_exact_minus(const UniformExactVector &a,
                                       const UniformExactVector &b) {
  return {a[0] - b[0], a[1] - b[1], a[2] - b[2]};
}

UniformExactVector uniform_exact_cross(const UniformExactVector &a,
                                       const UniformExactVector &b) {
  return {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2],
          a[0] * b[1] - a[1] * b[0]};
}

ENumber uniform_exact_dot(const UniformExactVector &a,
                          const UniformExactVector &b) {
  return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

UniformExactVector uniform_exact_from_binary64(const Eigen::RowVector3d &v) {
  return {directional::exact_predicates::exact_binary64(v(0)),
          directional::exact_predicates::exact_binary64(v(1)),
          directional::exact_predicates::exact_binary64(v(2))};
}

directional::authority::FieldTransportAtlasBuildResult
uniform_plane_atlas(const directional::TriMesh &mesh,
                    const directional::fields::CrossFieldResult &sourceField) {
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  const auto sourceAuthority =
      directional::geometry::surface_cell_tracing_detail::
          build_source_topology_regions(mesh.F, options);
  if (!sourceAuthority) {
    throw std::runtime_error("uniform plane fixture source A2 unavailable");
  }
  return directional::authority::FieldTransportAtlas::make(
      mesh, *sourceAuthority, options.hardFeatureEdges, sourceField);
}

directional::geometry::SurfaceCellNetwork build_uniform_plane_network(
    const directional::TriMesh &mesh,
    const directional::fields::CrossFieldResult &crossField,
    const directional::authority::FieldTransportAtlas &atlas,
    const double target = 0.125) {
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  options.fieldTransportAtlas = &atlas;
  const Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(mesh.V.rows(), target);
  return directional::geometry::build_surface_cell_network(
      mesh.V, mesh.F, crossField, targetSize, options);
}

} // namespace

// This test calls the network builder directly, with a field whose exact
// representatives are set. The fan plane carries the constant xy field, and its
// exact representatives are (f mod 3 + 1) times +x for face f: unnormalised, so
// the frame must keep the scale. The frame is (d, N x d) of the reference face,
// with N its exact normal, and the binary64 frame that drives location must
// point the same way.
TEST(UniformPhaseExactFrame, PlanePhaseFrontCarriesExactReferenceFrameOfItsReferenceFace) {
  const directional::TriMesh mesh = make_vertex_fan_plane_mesh();
  const auto sourceField = directional::pipeline::finalize_surface_cell_raw_cross_field(
      mesh, constant_xy_raw_field(mesh.F.rows()));
  auto crossField = sourceField;
  crossField.exactFaceRepresentatives.clear();
  for (Eigen::Index face = 0; face < mesh.F.rows(); ++face) {
    const int scale = static_cast<int>(face % 3 + 1);
    crossField.exactFaceRepresentatives.push_back(
        UniformExactVector{ENumber(EInt(scale)), ENumber(EInt(0)), ENumber(EInt(0))});
  }
  crossField.exactFaceRepresentativesComputed = true;

  const auto atlas = uniform_plane_atlas(mesh, sourceField);
  ASSERT_TRUE(atlas.has_value());
  const auto network = build_uniform_plane_network(mesh, crossField, atlas.value());
  ASSERT_TRUE(network.phaseFront.is_produced());
  const auto &frames = network.phaseFront.product().uniformExactFrames();
  ASSERT_EQ(frames.size(), 1U);
  const auto &frame = frames.front();
  const int row = frame.referenceFaceRow;
  ASSERT_GE(row, 0);
  ASSERT_LT(row, mesh.F.rows());

  const UniformExactVector &d =
      crossField.exactFaceRepresentatives[static_cast<std::size_t>(row)];
  const UniformExactVector a = uniform_exact_row(mesh.V, mesh.F(row, 0));
  const UniformExactVector b = uniform_exact_row(mesh.V, mesh.F(row, 1));
  const UniformExactVector c = uniform_exact_row(mesh.V, mesh.F(row, 2));
  const UniformExactVector normal =
      uniform_exact_cross(uniform_exact_minus(b, a), uniform_exact_minus(c, a));
  const UniformExactVector e = uniform_exact_cross(normal, d);

  EXPECT_TRUE(frame.axisU == d);
  EXPECT_TRUE(frame.axisV == e);
  EXPECT_TRUE(uniform_exact_dot(d, e) == ENumber(EInt(0)));
  EXPECT_TRUE(uniform_exact_dot(d, normal) == ENumber(EInt(0)));
  EXPECT_GT(directional::exact_predicates::exact_sign(uniform_exact_dot(
                uniform_exact_from_binary64(frame.binaryAxisU), d)),
            0);
  EXPECT_GT(directional::exact_predicates::exact_sign(uniform_exact_dot(
                uniform_exact_from_binary64(frame.binaryAxisV), e)),
            0);
}

// Without exact representatives the uniform front is produced exactly as before,
// and it carries no exact frame.
TEST(UniformPhaseExactFrame, FieldWithoutExactRepresentativesProducesNoExactFrame) {
  const directional::TriMesh mesh = make_vertex_fan_plane_mesh();
  const auto crossField = directional::pipeline::finalize_surface_cell_raw_cross_field(
      mesh, constant_xy_raw_field(mesh.F.rows()));
  ASSERT_FALSE(crossField.exactFaceRepresentativesComputed);

  const auto atlas = uniform_plane_atlas(mesh, crossField);
  ASSERT_TRUE(atlas.has_value());
  const auto network = build_uniform_plane_network(mesh, crossField, atlas.value());
  ASSERT_TRUE(network.phaseFront.is_produced());
  EXPECT_TRUE(network.phaseFront.product().uniformExactFrames().empty());
}

// End to end: a strict remesh of a planar 2x2 grid retains a phase front whose
// uniform exact frames are the exact representative of their reference face (the
// retained cross field) and the exact normal cross product of that face.
TEST(UniformPhaseExactFrame, StrictRemeshRetainsExactFrameOfReferenceFace) {
  Eigen::MatrixXd vertices(9, 3);
  for (int y = 0; y < 3; ++y) {
    for (int x = 0; x < 3; ++x) {
      vertices.row(y * 3 + x) << x / 2.0, y / 2.0, 0.0;
    }
  }
  Eigen::MatrixXi faces(8, 3);
  int face = 0;
  for (int y = 0; y < 2; ++y) {
    for (int x = 0; x < 2; ++x) {
      const int v00 = y * 3 + x;
      const int v01 = (y + 1) * 3 + x;
      faces.row(face++) << v00, v00 + 1, v01 + 1;
      faces.row(face++) << v00, v01 + 1, v01;
    }
  }

  directional::pipeline::RemeshOptions options;
  options.lengthRatio = 0.2;
  options.integralSeamless = false;
  options.roundSeams = false;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.surfaceCells.retainIntermediateGeometry = true;
  options.parallelizeComponents = false;

  const auto result = directional::pipeline::remesh_from_mesh(vertices, faces, options);
  EXPECT_EQ("Produced",
            result.diagnostics.surfaceCellAuthoritativeProducerDisposition);
  ASSERT_TRUE(result.surfaceCellContext.hasTraceNetwork);
  const auto &snapshots = result.surfaceCellContext.productSnapshots;
  ASSERT_TRUE(snapshots.hasCrossField);
  ASSERT_TRUE(snapshots.crossField.exactFaceRepresentativesComputed);
  const auto &network = snapshots.traceNetwork;
  ASSERT_TRUE(network.phaseFront.is_produced());
  const auto &frames = network.phaseFront.product().uniformExactFrames();
  ASSERT_FALSE(frames.empty());

  for (const auto &frame : frames) {
    const int row = frame.referenceFaceRow;
    ASSERT_GE(row, 0);
    ASSERT_LT(row, faces.rows());
    const UniformExactVector &d =
        snapshots.crossField.exactFaceRepresentatives[static_cast<std::size_t>(row)];
    const UniformExactVector a = uniform_exact_row(vertices, faces(row, 0));
    const UniformExactVector b = uniform_exact_row(vertices, faces(row, 1));
    const UniformExactVector c = uniform_exact_row(vertices, faces(row, 2));
    const UniformExactVector normal =
        uniform_exact_cross(uniform_exact_minus(b, a), uniform_exact_minus(c, a));
    EXPECT_TRUE(frame.axisU == d);
    EXPECT_TRUE(frame.axisV == uniform_exact_cross(normal, d));
  }
}

namespace {

// Planar 2x2 grid over the unit square: vertex y * 3 + x sits at (x / 2, y / 2)
// shifted by offset. Faces are the strict remesh fixture's; face row 0 is
// (0, 1, 4) with corners (0,0), (1/2,0), (1/2,1/2).
directional::TriMesh make_unit_grid_mesh(const Eigen::Vector3d &offset) {
  Eigen::MatrixXd vertices(9, 3);
  for (int y = 0; y < 3; ++y) {
    for (int x = 0; x < 3; ++x) {
      vertices.row(y * 3 + x) << x / 2.0 + offset(0), y / 2.0 + offset(1), offset(2);
    }
  }
  Eigen::MatrixXi faces(8, 3);
  int face = 0;
  for (int y = 0; y < 2; ++y) {
    for (int x = 0; x < 2; ++x) {
      const int v00 = y * 3 + x;
      const int v01 = (y + 1) * 3 + x;
      faces.row(face++) << v00, v00 + 1, v01 + 1;
      faces.row(face++) << v00, v01 + 1, v01;
    }
  }
  directional::TriMesh mesh;
  mesh.set_mesh(vertices, faces);
  return mesh;
}

// Network of the unit grid built by the network builder directly. With exact
// representatives every face carries the exact unit +x vector.
directional::geometry::SurfaceCellNetwork
build_unit_grid_network(const directional::TriMesh &mesh,
                        const bool exactRepresentatives,
                        const double target = 0.125) {
  const auto sourceField = directional::pipeline::finalize_surface_cell_raw_cross_field(
      mesh, constant_xy_raw_field(mesh.F.rows()));
  auto crossField = sourceField;
  if (exactRepresentatives) {
    crossField.exactFaceRepresentatives.clear();
    for (Eigen::Index face = 0; face < mesh.F.rows(); ++face) {
      crossField.exactFaceRepresentatives.push_back(
          UniformExactVector{ENumber(EInt(1)), ENumber(EInt(0)), ENumber(EInt(0))});
    }
    crossField.exactFaceRepresentativesComputed = true;
  }
  const auto atlas = uniform_plane_atlas(mesh, sourceField);
  if (!atlas) throw std::runtime_error("unit grid fixture atlas unavailable");
  return build_uniform_plane_network(mesh, crossField, atlas.value(), target);
}

// Binary64 position of a node. The fixture values are dyadic, so the rounding
// of each exact value and of each product is exact.
template <typename Corner>
Eigen::RowVector3d unit_grid_node_position(const directional::TriMesh &mesh,
                                           const Corner &corner) {
  using directional::authority::ExactSourceEdgePoint;
  using directional::authority::SourceVertexId;
  const auto &exact = *corner.exactPoint;
  if (const auto *vertex = std::get_if<SourceVertexId>(&exact)) {
    return mesh.V.row(static_cast<Eigen::Index>(vertex->index()));
  }
  if (const auto *edge = std::get_if<ExactSourceEdgePoint>(&exact)) {
    const double p = edge->parameter.nearest_binary64();
    const Eigen::RowVector3d first =
        mesh.V.row(static_cast<Eigen::Index>(edge->edge.first().index()));
    const Eigen::RowVector3d second =
        mesh.V.row(static_cast<Eigen::Index>(edge->edge.second().index()));
    return (1.0 - p) * first + p * second;
  }
  Eigen::RowVector3d position = Eigen::RowVector3d::Zero();
  for (int c = 0; c < 3; ++c) {
    position += corner.barycentric[c] * mesh.V.row(mesh.F(corner.face, c));
  }
  return position;
}

std::array<std::size_t, 3> face_vertex_indices(const directional::TriMesh &mesh,
                                               const int face) {
  return {static_cast<std::size_t>(mesh.F(face, 0)),
          static_cast<std::size_t>(mesh.F(face, 1)),
          static_cast<std::size_t>(mesh.F(face, 2))};
}

// Exact barycentric of an exact source point in the corner order of the face
// with source vertex indices `faceVertices`, rounded to binary64 as the producers
// publish it. A vertex or edge point has zero weight on the corners it does not
// touch. A face point not on the face yields NaN, which fails the comparison.
std::array<double, 3> nearest_binary64_face_barycentric(
    const directional::authority::ExactSourcePoint &point,
    const std::array<std::size_t, 3> &faceVertices) {
  using directional::authority::ExactSourceEdgePoint;
  using directional::authority::ExactSourceFacePoint;
  using directional::authority::FieldExactRational;
  using directional::authority::SourceVertexId;
  std::array<double, 3> expected{0.0, 0.0, 0.0};
  if (const auto *vertex = std::get_if<SourceVertexId>(&point)) {
    for (std::size_t c = 0; c < 3; ++c) {
      expected[c] = vertex->index() == faceVertices[c] ? 1.0 : 0.0;
    }
  } else if (const auto *edge = std::get_if<ExactSourceEdgePoint>(&point)) {
    const FieldExactRational one = FieldExactRational::from_integer(1);
    for (std::size_t c = 0; c < 3; ++c) {
      if (edge->edge.first().index() == faceVertices[c]) {
        expected[c] = (one - edge->parameter).nearest_binary64();
      } else if (edge->edge.second().index() == faceVertices[c]) {
        expected[c] = edge->parameter.nearest_binary64();
      }
    }
  } else {
    const auto &face = std::get<ExactSourceFacePoint>(point);
    const auto &keyVertices = face.face.vertices();
    for (std::size_t c = 0; c < 3; ++c) {
      const auto found = std::find_if(
          keyVertices.begin(), keyVertices.end(), [&](const SourceVertexId &id) {
            return id.index() == faceVertices[c];
          });
      if (found == keyVertices.end()) {
        expected[c] = std::nan("");
        continue;
      }
      const auto key = static_cast<std::size_t>(std::distance(keyVertices.begin(), found));
      expected[c] = face.barycentric[key].nearest_binary64();
    }
  }
  return expected;
}

} // namespace

// Lattice nodes at k/8 (k = 0..8) of the unit square. A node at a source vertex
// (0, 0), (1/2, 0), (1, 0), ... publishes that vertex, and its binary64
// barycentric is the unit vector of that corner in its face's corner order.
TEST(UniformPhaseExactLocation, VertexNodesPublishTheirSourceVertex) {
  const directional::TriMesh mesh = make_unit_grid_mesh(Eigen::Vector3d::Zero());
  const auto network = build_unit_grid_network(mesh, true);
  ASSERT_TRUE(network.phaseFront.is_produced());
  std::set<std::size_t> vertices;
  for (const auto &cell : network.phaseFront.product().cells()) {
    for (const auto &corner : cell.corners) {
      ASSERT_TRUE(corner.exactPoint.has_value());
      const auto *vertex =
          std::get_if<directional::authority::SourceVertexId>(&*corner.exactPoint);
      if (vertex == nullptr) continue;
      int ones = 0;
      int unitCorner = -1;
      for (int c = 0; c < 3; ++c) {
        if (corner.barycentric[c] == 1.0) {
          ++ones;
          unitCorner = c;
        }
      }
      EXPECT_EQ(ones, 1);
      if (unitCorner >= 0) {
        EXPECT_EQ(static_cast<std::size_t>(mesh.F(corner.face, unitCorner)),
                  vertex->index());
      }
      vertices.insert(vertex->index());
    }
  }
  // The 9 vertices sit at lattice nodes (k/8, l/8) with k, l in {0, 4, 8}.
  EXPECT_EQ(vertices.size(), 9U);
}

// The node (1/4, 0) is the midpoint of the boundary edge (0,0)-(1/2,0), so it
// publishes that canonical edge point with parameter exactly 1/2. Every edge
// point parameter lies strictly inside (0, 1).
TEST(UniformPhaseExactLocation, EdgeMidpointNodePublishesParameterOneHalf) {
  const directional::TriMesh mesh = make_unit_grid_mesh(Eigen::Vector3d::Zero());
  const auto network = build_unit_grid_network(mesh, true);
  ASSERT_TRUE(network.phaseFront.is_produced());
  const auto half = directional::authority::FieldExactRational::from_integer(1) /
                    directional::authority::FieldExactRational::from_integer(2);
  bool midpointFound = false;
  for (const auto &cell : network.phaseFront.product().cells()) {
    for (const auto &corner : cell.corners) {
      EXPECT_TRUE(corner.exactPoint.has_value());
      if (!corner.exactPoint) continue;
      const auto *edge = std::get_if<directional::authority::ExactSourceEdgePoint>(
          &*corner.exactPoint);
      if (edge == nullptr) continue;
      const auto zero = directional::authority::FieldExactRational::from_integer(0);
      const auto one = directional::authority::FieldExactRational::from_integer(1);
      EXPECT_TRUE(zero < edge->parameter);
      EXPECT_TRUE(edge->parameter < one);
      if (edge->parameter == half &&
          edge->edge.first().index() + edge->edge.second().index() == 1U) {
        midpointFound = true;
      }
    }
  }
  EXPECT_TRUE(midpointFound);
}

// Consecutive corners of a cell are adjacent lattice nodes, one step (1/8) apart
// along one axis. This checks the positions of edge points (which need the
// correct parameter direction) as well as vertex and interior points.
TEST(UniformPhaseExactLocation, AdjacentNodesOfEveryCellAreOneLatticeStepApart) {
  const directional::TriMesh mesh = make_unit_grid_mesh(Eigen::Vector3d::Zero());
  const auto network = build_unit_grid_network(mesh, true);
  ASSERT_TRUE(network.phaseFront.is_produced());
  ASSERT_EQ(network.phaseFront.product().gridU(), 8);
  ASSERT_EQ(network.phaseFront.product().gridV(), 8);
  ASSERT_FALSE(network.phaseFront.product().cells().empty());
  for (const auto &cell : network.phaseFront.product().cells()) {
    for (std::size_t c = 0; c < 4; ++c) {
      ASSERT_TRUE(cell.corners[c].exactPoint.has_value());
      const Eigen::RowVector3d here = unit_grid_node_position(mesh, cell.corners[c]);
      const Eigen::RowVector3d next =
          unit_grid_node_position(mesh, cell.corners[(c + 1) % 4]);
      const Eigen::RowVector3d step = (next - here).cwiseAbs();
      EXPECT_EQ(step(0) + step(1), 0.125);
      EXPECT_EQ(step(2), 0.0);
    }
  }
}

// The node (1/4, 1/8) is strictly inside face row 0 = (0, 1, 4): it equals
// 1/2 * (0,0) + 1/4 * (1/2,0) + 1/4 * (1/2,1/2) = (1/4, 1/8). Its exact face point
// has barycentrics (1/2, 1/4, 1/4), all positive and summing to exactly 1.
TEST(UniformPhaseExactLocation, InteriorNodePublishesExactFacePointWithPositiveBarycentrics) {
  const directional::TriMesh mesh = make_unit_grid_mesh(Eigen::Vector3d::Zero());
  const auto network = build_unit_grid_network(mesh, true);
  ASSERT_TRUE(network.phaseFront.is_produced());
  bool interiorFound = false;
  for (const auto &cell : network.phaseFront.product().cells()) {
    for (const auto &corner : cell.corners) {
      if (!std::holds_alternative<directional::authority::ExactSourceFacePoint>(
              *corner.exactPoint)) {
        continue;
      }
      EXPECT_GT(corner.barycentric.minCoeff(), 0.0);
      EXPECT_EQ(corner.barycentric.sum(), 1.0);
      if (corner.face == 0 && corner.barycentric[0] == 0.5 &&
          corner.barycentric[1] == 0.25 && corner.barycentric[2] == 0.25) {
        interiorFound = true;
      }
    }
  }
  EXPECT_TRUE(interiorFound);
}

// Every binary64 barycentric of a face point is the nearest binary64 of the exact
// barycentric it was produced from, read in the face's corner order. (The keys
// store their vertices in canonical order, so the exact coordinate is matched by
// its vertex id.)
TEST(UniformPhaseExactLocation, PublishedBarycentricIsNearestBinary64OfItsExactValue) {
  const directional::TriMesh mesh = make_unit_grid_mesh(Eigen::Vector3d::Zero());
  const auto network = build_unit_grid_network(mesh, true);
  ASSERT_TRUE(network.phaseFront.is_produced());
  const std::size_t extent = static_cast<std::size_t>(mesh.V.rows());
  std::size_t checked = 0;
  for (const auto &cell : network.phaseFront.product().cells()) {
    for (const auto &corner : cell.corners) {
      const auto *face = std::get_if<directional::authority::ExactSourceFacePoint>(
          &*corner.exactPoint);
      if (face == nullptr) continue;
      const auto &keyVertices = face->face.vertices();
      for (int c = 0; c < 3; ++c) {
        const auto id = directional::authority::SourceVertexId::from_index(
            static_cast<std::int64_t>(mesh.F(corner.face, c)), extent);
        ASSERT_TRUE(id.has_value());
        const auto found = std::find(keyVertices.begin(), keyVertices.end(), id.value());
        ASSERT_NE(found, keyVertices.end());
        const auto key = static_cast<std::size_t>(std::distance(keyVertices.begin(), found));
        EXPECT_EQ(corner.barycentric[c], face->barycentric[key].nearest_binary64());
        ++checked;
      }
    }
  }
  EXPECT_GT(checked, 0U);
}

// Each side of a cell starts at its first corner and ends at its second, and
// consecutive segments of a side share their breakpoint. Every endpoint carries
// the exact point of the node or breakpoint it touches.
TEST(UniformPhaseExactLocation, SegmentEndpointsCarryTheExactPointsOfTheirNodes) {
  const directional::TriMesh mesh = make_unit_grid_mesh(Eigen::Vector3d::Zero());
  const auto network = build_unit_grid_network(mesh, true);
  ASSERT_TRUE(network.phaseFront.is_produced());
  std::size_t endpoints = 0;
  for (const auto &cell : network.phaseFront.product().cells()) {
    for (std::size_t side = 0; side < 4; ++side) {
      const auto &path = cell.boundaryPaths[side];
      const auto &startCorner = cell.corners[side];
      const auto &endCorner = cell.corners[(side + 1) % 4];
      ASSERT_FALSE(path.empty());
      ASSERT_TRUE(startCorner.exactPoint.has_value());
      ASSERT_TRUE(endCorner.exactPoint.has_value());
      ASSERT_TRUE(path.front().startExactPoint.has_value());
      EXPECT_TRUE(*path.front().startExactPoint == *startCorner.exactPoint);
      ASSERT_TRUE(path.back().endExactPoint.has_value());
      EXPECT_TRUE(*path.back().endExactPoint == *endCorner.exactPoint);
      for (std::size_t i = 0; i < path.size(); ++i) {
        ASSERT_TRUE(path[i].startExactPoint.has_value());
        ASSERT_TRUE(path[i].endExactPoint.has_value());
        ++endpoints;
        if (i > 0) {
          EXPECT_TRUE(*path[i - 1].endExactPoint == *path[i].startExactPoint);
        }
      }
    }
  }
  EXPECT_GT(endpoints, 0U);
}

// Reversing a segment exchanges its exact endpoint carriers, so the reversed
// segment starts on the exact point it ended on and ends on the one it started on.
TEST(UniformPhaseExactLocation, ReversedTraceSegmentExchangesExactEndpointCarriers) {
  using directional::authority::ExactSourcePoint;
  using directional::authority::SourceVertexId;
  const ExactSourcePoint first{SourceVertexId::from_index(1, 32U).value()};
  const ExactSourcePoint second{SourceVertexId::from_index(2, 32U).value()};
  directional::geometry::SurfaceTraceSegment segment;
  segment.startExactPoint = first;
  segment.endExactPoint = second;
  const auto reversed =
      directional::geometry::surface_cell_tracing_detail::reversed_trace_segment(segment);
  ASSERT_TRUE(reversed.startExactPoint.has_value());
  ASSERT_TRUE(reversed.endExactPoint.has_value());
  EXPECT_TRUE(*reversed.startExactPoint == second);
  EXPECT_TRUE(*reversed.endExactPoint == first);
}

// The published binary64 barycentric of each uniform segment endpoint is the
// nearest binary64 of the exact barycentric of its exact point, in its face.
TEST(UniformPhaseExactLocation, SegmentEndpointBarycentricsAreNearestBinary64OfTheirExactPoints) {
  const directional::TriMesh mesh = make_unit_grid_mesh(Eigen::Vector3d::Zero());
  const auto network = build_unit_grid_network(mesh, true);
  ASSERT_TRUE(network.phaseFront.is_produced());
  std::size_t checked = 0;
  for (const auto &cell : network.phaseFront.product().cells()) {
    for (const auto &path : cell.boundaryPaths) {
      for (const auto &segment : path) {
        ASSERT_TRUE(segment.startExactPoint.has_value());
        ASSERT_TRUE(segment.endExactPoint.has_value());
        const auto vertices = face_vertex_indices(mesh, segment.face);
        const auto start =
            nearest_binary64_face_barycentric(*segment.startExactPoint, vertices);
        const auto end = nearest_binary64_face_barycentric(*segment.endExactPoint, vertices);
        for (int c = 0; c < 3; ++c) {
          EXPECT_EQ(segment.startBarycentric[c], start[static_cast<std::size_t>(c)]);
          EXPECT_EQ(segment.endBarycentric[c], end[static_cast<std::size_t>(c)]);
        }
        ++checked;
      }
    }
  }
  EXPECT_GT(checked, 0U);
}

// Without an exact frame the uniform producer publishes no exact points, so its
// segment endpoints carry none.
TEST(UniformPhaseExactLocation, LegacyFieldWithoutExactRepresentativesLeavesEndpointsEmpty) {
  const directional::TriMesh mesh = make_vertex_fan_plane_mesh();
  const auto crossField = directional::pipeline::finalize_surface_cell_raw_cross_field(
      mesh, constant_xy_raw_field(mesh.F.rows()));
  ASSERT_FALSE(crossField.exactFaceRepresentativesComputed);
  const auto atlas = uniform_plane_atlas(mesh, crossField);
  ASSERT_TRUE(atlas.has_value());
  const auto network = build_uniform_plane_network(mesh, crossField, atlas.value());
  ASSERT_TRUE(network.phaseFront.is_produced());
  std::size_t endpoints = 0;
  for (const auto &cell : network.phaseFront.product().cells()) {
    for (const auto &path : cell.boundaryPaths) {
      for (const auto &segment : path) {
        EXPECT_FALSE(segment.startExactPoint.has_value());
        EXPECT_FALSE(segment.endExactPoint.has_value());
        ++endpoints;
      }
    }
  }
  EXPECT_GT(endpoints, 0U);
}

// Translating the mesh by 2^20 in x and y leaves the exact frame coordinates,
// lattice, faces and exact barycentrics unchanged: the exact path depends only on
// differences of exact dyadic positions, which are the same in both copies.
TEST(UniformPhaseExactLocation, TranslatedDyadicMeshGivesIdenticalExactLattice) {
  const double offset = 1048576.0;  // 2^20
  const directional::TriMesh origin = make_unit_grid_mesh(Eigen::Vector3d::Zero());
  const directional::TriMesh shifted =
      make_unit_grid_mesh(Eigen::Vector3d(offset, offset, 0.0));
  const auto first = build_unit_grid_network(origin, true);
  const auto second = build_unit_grid_network(shifted, true);
  ASSERT_TRUE(first.phaseFront.is_produced());
  ASSERT_TRUE(second.phaseFront.is_produced());
  const auto &firstProduct = first.phaseFront.product();
  const auto &secondProduct = second.phaseFront.product();
  EXPECT_EQ(firstProduct.gridU(), secondProduct.gridU());
  EXPECT_EQ(firstProduct.gridV(), secondProduct.gridV());
  ASSERT_EQ(firstProduct.cells().size(), secondProduct.cells().size());
  for (std::size_t index = 0; index < firstProduct.cells().size(); ++index) {
    const auto &a = firstProduct.cells()[index];
    const auto &b = secondProduct.cells()[index];
    for (std::size_t c = 0; c < 4; ++c) {
      EXPECT_EQ(a.corners[c].face, b.corners[c].face);
      EXPECT_TRUE(a.corners[c].exactPoint == b.corners[c].exactPoint);
      EXPECT_TRUE(a.corners[c].barycentric == b.corners[c].barycentric);
    }
  }
}

// On the exact path no face_barycentric_from_uv solve runs. A run without exact
// representatives takes the floating inverse, so the counter does see that site.
TEST(UniformPhaseExactLocation, ExactPathRecordsNoFaceBarycentricInverseSolve) {
  const directional::TriMesh mesh = make_unit_grid_mesh(Eigen::Vector3d::Zero());
  {
    directional::FloatingSolveCountScope exactScope;
    const auto exact = build_unit_grid_network(mesh, true);
    EXPECT_TRUE(exact.phaseFront.is_produced());
    EXPECT_EQ(exactScope.count(directional::FloatingSolveSite::face_barycentric_inverse),
              0U);
  }
  {
    directional::FloatingSolveCountScope floatingScope;
    const auto floating = build_unit_grid_network(mesh, false);
    EXPECT_TRUE(floating.phaseFront.is_produced());
    EXPECT_GT(floatingScope.count(directional::FloatingSolveSite::face_barycentric_inverse),
              0U);
  }
}

// End to end: a strict remesh of the unit grid publishes its uniform phase front
// through the exact chain, so the floating 2x2 face inverse is never solved.
TEST(UniformPhaseExactLocation, StrictRemeshSolvesNoFaceBarycentricInverse) {
  const directional::TriMesh mesh = make_unit_grid_mesh(Eigen::Vector3d::Zero());
  directional::pipeline::RemeshOptions options;
  options.lengthRatio = 0.2;
  options.integralSeamless = false;
  options.roundSeams = false;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.surfaceCells.retainIntermediateGeometry = true;
  options.parallelizeComponents = false;

  directional::FloatingSolveCountScope solveScope;
  const auto result = directional::pipeline::remesh_from_mesh(mesh.V, mesh.F, options);
  EXPECT_EQ("Produced",
            result.diagnostics.surfaceCellAuthoritativeProducerDisposition);
  EXPECT_EQ(solveScope.count(directional::FloatingSolveSite::face_barycentric_inverse),
            0U);
}

// Target 1/3 gives gridU = gridV = 3, because llround(1 / (1/3)) = 3. The nodes
// k/3 are not binary64 values, so every published parameter and barycentric is
// the exact rational. Node (1/3, 0) lies on edge (0, 1) of parameter 2/3 from
// vertex 0 at (0,0), since (1/3, 0) = (1 - 2/3) (0,0) + 2/3 (1/2, 0). Node
// (2/3, 0) lies on edge (1, 2) of parameter 1/3 from vertex 1 at (1/2, 0).
// Node (2/3, 1/3) is the centroid of face row 3 = (1/2,0), (1,1/2), (1/2,1/2),
// with exact barycentrics (1/3, 1/3, 1/3). Every parameter is 1/3 or 2/3 here.
TEST(UniformPhaseExactLocation, ThirdsLatticePublishesExactParametersAndBarycentrics) {
  const directional::TriMesh mesh = make_unit_grid_mesh(Eigen::Vector3d::Zero());
  const auto network = build_unit_grid_network(mesh, true, 1.0 / 3.0);
  ASSERT_TRUE(network.phaseFront.is_produced());
  ASSERT_EQ(network.phaseFront.product().gridU(), 3);
  ASSERT_EQ(network.phaseFront.product().gridV(), 3);
  using Rational = directional::authority::FieldExactRational;
  const Rational one = Rational::from_integer(1);
  const Rational third = Rational::from_integer(1) / Rational::from_integer(3);
  const Rational twoThirds = Rational::from_integer(2) / Rational::from_integer(3);
  bool bottomLeftFound = false;
  bool bottomRightFound = false;
  bool centroidFound = false;
  for (const auto &cell : network.phaseFront.product().cells()) {
    for (const auto &corner : cell.corners) {
      ASSERT_TRUE(corner.exactPoint.has_value());
      if (const auto *edge = std::get_if<directional::authority::ExactSourceEdgePoint>(
              &*corner.exactPoint)) {
        EXPECT_TRUE(edge->parameter == third || edge->parameter == twoThirds);
        const auto first = edge->edge.first().index();
        const auto second = edge->edge.second().index();
        if (first == 0 && second == 1) {
          EXPECT_TRUE(edge->parameter == twoThirds);
          bottomLeftFound = true;
        }
        if (first == 1 && second == 2) {
          EXPECT_TRUE(edge->parameter == third);
          bottomRightFound = true;
        }
      }
      if (const auto *face = std::get_if<directional::authority::ExactSourceFacePoint>(
              &*corner.exactPoint)) {
        EXPECT_TRUE(face->barycentric[0] + face->barycentric[1] + face->barycentric[2] == one);
        if (face->barycentric[0] == third && face->barycentric[1] == third &&
            face->barycentric[2] == third) {
          centroidFound = true;
        }
      }
    }
  }
  EXPECT_TRUE(bottomLeftFound);
  EXPECT_TRUE(bottomRightFound);
  EXPECT_TRUE(centroidFound);
}

// Rounding refusal. The binary64 value p of 1/3 lies below 1/3. The lattice node
// (1/3, 0) lies on the bottom edge from vertex p to vertex (1, 0), at exact
// barycentric (1/3 - p) / (1 - p) = 1 / (2^55 + 1) for vertex (1, 0). The
// barycentric of vertex p is 1 - 1 / (2^55 + 1), within 2^-54 of 1, so it rounds
// to exactly 1.0 in binary64 while the exact value is not 1. The node is 2^-54 from vertex p, far
// inside its threshold, so the producer publishes the node on vertex p and the network is produced.
TEST(UniformPhaseExactLocation, RoundingPatternPublishesNodeNearVertexWithinBinary64Gap) {
  const double third = 1.0 / 3.0;
  Eigen::MatrixXd vertices(5, 3);
  vertices << 0.0, 0.0, 0.0,
              third, 0.0, 0.0,
              1.0, 0.0, 0.0,
              1.0, 1.0, 0.0,
              0.0, 1.0, 0.0;
  Eigen::MatrixXi faces(3, 3);
  faces << 0, 1, 4,
           1, 2, 3,
           1, 3, 4;
  directional::TriMesh mesh;
  mesh.set_mesh(vertices, faces);
  const auto sourceField = directional::pipeline::finalize_surface_cell_raw_cross_field(
      mesh, constant_xy_raw_field(mesh.F.rows()));
  auto crossField = sourceField;
  crossField.exactFaceRepresentatives.clear();
  for (Eigen::Index face = 0; face < mesh.F.rows(); ++face) {
    crossField.exactFaceRepresentatives.push_back(
        UniformExactVector{ENumber(EInt(1)), ENumber(EInt(0)), ENumber(EInt(0))});
  }
  crossField.exactFaceRepresentativesComputed = true;

  const auto atlas = uniform_plane_atlas(mesh, sourceField);
  ASSERT_TRUE(atlas.has_value());
  const auto network = build_uniform_plane_network(mesh, crossField, atlas.value(), third);
  ASSERT_TRUE(network.phaseFront.is_produced());
  const auto *product = network.phaseFront.produced_product();
  ASSERT_NE(nullptr, product);
  // Every front endpoint at lattice node (1,0) is the exact point (1/3, 0), which is source
  // vertex 1 (binary64 1/3) within rounding. Each such endpoint must carry vertex 1.
  std::size_t endpoints = 0;
  const auto check_endpoint = [&endpoints](const auto &lattice, const auto &trace) {
    if (lattice.latticeCoordinate != directional::authority::LatticeTranslation{1, 0}) return;
    ++endpoints;
    ASSERT_TRUE(trace.exactPoint.has_value());
    const auto *vertex = std::get_if<directional::authority::SourceVertexId>(&*trace.exactPoint);
    ASSERT_NE(nullptr, vertex);
    EXPECT_EQ(1U, vertex->index());
  };
  for (const auto &edge : product->edges()) {
    check_endpoint(edge.fromLattice, edge.from);
    check_endpoint(edge.toLattice, edge.to);
  }
  EXPECT_GT(endpoints, 0U);
}

namespace {

// build_uniform_plane_network with one binary64 target size per vertex.
directional::geometry::SurfaceCellNetwork build_uniform_plane_network_with_targets(
    const directional::TriMesh &mesh,
    const directional::fields::CrossFieldResult &crossField,
    const directional::authority::FieldTransportAtlas &atlas,
    const Eigen::VectorXd &targetSize) {
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  options.fieldTransportAtlas = &atlas;
  return directional::geometry::build_surface_cell_network(
      mesh.V, mesh.F, crossField, targetSize, options);
}

// The unit grid with its x and y coordinates scaled by sx and sy; the scales
// are powers of two or exact binary64 values whose products are exact.
directional::TriMesh make_scaled_unit_grid_mesh(const double sx, const double sy) {
  directional::TriMesh mesh = make_unit_grid_mesh(Eigen::Vector3d::Zero());
  mesh.V.col(0) *= sx;
  mesh.V.col(1) *= sy;
  return mesh;
}

// The constant xy cross field turned by the angle with cosine c and sine s, so
// its binary64 frame points along the exact direction (c, s, 0) of an exact
// representative.
Eigen::MatrixXd turned_xy_raw_field(const Eigen::Index faceCount, const double c,
                                    const double s) {
  Eigen::MatrixXd field(faceCount, 12);
  for (Eigen::Index face = 0; face < faceCount; ++face) {
    field.row(face) << c, s, 0.0, -s, c, 0.0, -c, -s, 0.0, s, -c, 0.0;
  }
  return field;
}

// Network of the grid whose every face carries the exact representative rep,
// with the given binary64 raw field and target sizes.
directional::geometry::SurfaceCellNetwork
build_lattice_count_network(const directional::TriMesh &mesh,
                            const Eigen::MatrixXd &rawField,
                            const UniformExactVector &rep,
                            const Eigen::VectorXd &targetSize) {
  const auto sourceField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(mesh, rawField);
  auto crossField = sourceField;
  crossField.exactFaceRepresentatives.assign(
      static_cast<std::size_t>(mesh.F.rows()), rep);
  crossField.exactFaceRepresentativesComputed = true;
  const auto atlas = uniform_plane_atlas(mesh, sourceField);
  if (!atlas) throw std::runtime_error("lattice count fixture atlas unavailable");
  return build_uniform_plane_network_with_targets(mesh, crossField, atlas.value(),
                                                  targetSize);
}

} // namespace

// Exact lattice counts of the uniform producer. The count is llround of the
// metric width over the target, decided exactly: halves round away from zero,
// the target is the exact mean of the binary64 target sizes, and the metric
// length of an axis is the length of its exact vector.
TEST(UniformPhaseExactLatticeCount, HalfWayTieRoundsAwayFromZero) {
  // Width 5/2 over target 1: the exact ratio is the tie 5/2, which rounds to 3.
  const directional::TriMesh mesh = make_scaled_unit_grid_mesh(5.0 / 2.0, 1.0);
  const auto network = build_lattice_count_network(
      mesh, constant_xy_raw_field(mesh.F.rows()), UniformExactVector{ENumber(EInt(1)), ENumber(EInt(0)), ENumber(EInt(0))},
      Eigen::VectorXd::Constant(mesh.V.rows(), 1.0));
  ASSERT_TRUE(network.phaseFront.is_produced());
  EXPECT_EQ(network.phaseFront.product().gridU(), 3);
  EXPECT_EQ(network.phaseFront.product().gridV(), 1);
}

// sx = 5/2 + 2^-51 over target 1 + 2^-52: the exact ratio is 5/2 - 2^-53 /
// (1 + 2^-52), just below the tie, so the exact count is 2. Binary64 division
// rounds that ratio onto the tie, and its llround gives 3.
TEST(UniformPhaseExactLatticeCount, BelowTieExactCountIsTwoWhereBinary64RoundsOntoTie) {
  const double sx = 2.5 + std::ldexp(1.0, -51);
  const double target = 1.0 + std::ldexp(1.0, -52);
  const directional::TriMesh mesh = make_scaled_unit_grid_mesh(sx, 1.0);
  const auto network = build_lattice_count_network(
      mesh, constant_xy_raw_field(mesh.F.rows()), UniformExactVector{ENumber(EInt(1)), ENumber(EInt(0)), ENumber(EInt(0))},
      Eigen::VectorXd::Constant(mesh.V.rows(), target));
  ASSERT_TRUE(network.phaseFront.is_produced());
  EXPECT_EQ(network.phaseFront.product().gridU(), 2);
  EXPECT_EQ(network.phaseFront.product().gridV(), 1);
}

// The targets 1 + 2^-52 and eight 1s have exact mean 1 + 2^-52 / 9, so the
// exact ratio 5/2 / (1 + 2^-52 / 9) is below the tie and the count is 2. The
// binary64 mean of these targets is exactly 1, whose llround of 5/2 is 3.
TEST(UniformPhaseExactLatticeCount, ExactMeanTargetDiffersFromBinary64Mean) {
  const directional::TriMesh mesh = make_scaled_unit_grid_mesh(5.0 / 2.0, 1.0);
  Eigen::VectorXd targets = Eigen::VectorXd::Ones(mesh.V.rows());
  targets(0) = 1.0 + std::ldexp(1.0, -52);
  const auto network = build_lattice_count_network(
      mesh, constant_xy_raw_field(mesh.F.rows()), UniformExactVector{ENumber(EInt(1)), ENumber(EInt(0)), ENumber(EInt(0))},
      targets);
  ASSERT_TRUE(network.phaseFront.is_produced());
  EXPECT_EQ(network.phaseFront.product().gridU(), 2);
  EXPECT_EQ(network.phaseFront.product().gridV(), 1);
}

// Rotated integer square with corner o = (0, 0, 0) and side vectors d = (3, 4, 0)
// and e = (-4, 3, 0), so its metric side is 5, split into two triangles. The
// binary64 frame is the nearest binary64 values of the unit vectors d/5 = (3/5,
// 4/5, 0) and N x d/5 = (-4/5, 3/5, 0), which are the literals 0.6, 0.8 and -0.8,
// 0.6. With the exact representative d, the lattice extent along d is 25 (vertex
// projections 0, 25, 0, 25) and along N x d = 25 e it is 625, so the metric width
// on both axes is 5 and the count at target 1/2 is 10 (no tie: sqrt(R) = 20).
// The representative 2d gives the same count.
TEST(UniformPhaseExactLatticeCount, RotatedSquareCountIsScaleInvariant) {
  directional::TriMesh mesh;
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0, 3.0, 4.0, 0.0, -4.0, 3.0, 0.0, -1.0, 7.0, 0.0;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 3, 0, 3, 2;
  mesh.set_mesh(vertices, faces);
  const Eigen::VectorXd targets = Eigen::VectorXd::Constant(mesh.V.rows(), 0.5);
  const Eigen::MatrixXd field = turned_xy_raw_field(mesh.F.rows(), 0.6, 0.8);
  const auto unit = build_lattice_count_network(
      mesh, field, UniformExactVector{ENumber(EInt(3)), ENumber(EInt(4)), ENumber(EInt(0))},
      targets);
  ASSERT_TRUE(unit.phaseFront.is_produced());
  EXPECT_EQ(unit.phaseFront.product().gridU(), 10);
  EXPECT_EQ(unit.phaseFront.product().gridV(), 10);
  const auto doubled = build_lattice_count_network(
      mesh, field, UniformExactVector{ENumber(EInt(6)), ENumber(EInt(8)), ENumber(EInt(0))},
      targets);
  ASSERT_TRUE(doubled.phaseFront.is_produced());
  EXPECT_EQ(doubled.phaseFront.product().gridU(), 10);
  EXPECT_EQ(doubled.phaseFront.product().gridV(), 10);
}

// A width of 1/4 over target 1 rounds to zero cells; the count is clamped to one.
TEST(UniformPhaseExactLatticeCount, ClampKeepsOneLatticeCell) {
  const directional::TriMesh mesh = make_scaled_unit_grid_mesh(0.25, 0.25);
  const auto network = build_lattice_count_network(
      mesh, constant_xy_raw_field(mesh.F.rows()), UniformExactVector{ENumber(EInt(1)), ENumber(EInt(0)), ENumber(EInt(0))},
      Eigen::VectorXd::Constant(mesh.V.rows(), 1.0));
  ASSERT_TRUE(network.phaseFront.is_produced());
  EXPECT_EQ(network.phaseFront.product().gridU(), 1);
  EXPECT_EQ(network.phaseFront.product().gridV(), 1);
}

// The count takes n = sqrt_bounds(0).first as floor(sqrt(R)); this checks that
// integer root at the boundaries where it changes: R = 9 is a perfect square,
// 9 - 2^-40 is just below it and 9 + 2^-40 just above.
TEST(UniformPhaseExactLatticeCount, IntegerRootIsFloorSqrtAtSquareBoundaries) {
  using Rational = directional::authority::FieldExactRational;
  const auto below = Rational::from_exact_fraction(EInt(9895604649983LL), EInt(1099511627776LL));
  const auto above = Rational::from_exact_fraction(EInt(9895604649985LL), EInt(1099511627776LL));
  ASSERT_TRUE(below.has_value());
  ASSERT_TRUE(above.has_value());
  EXPECT_EQ(Rational::from_integer(9).sqrt_bounds(0).value().first, Rational::from_integer(3));
  EXPECT_EQ(below->sqrt_bounds(0).value().first, Rational::from_integer(2));
  EXPECT_EQ(above->sqrt_bounds(0).value().first, Rational::from_integer(3));
}

// Width 3/2 over target 1: R = 4 (3/2)^2 = 9 is a perfect square, n = 3, so the
// count is floor((3 + 1) / 2) = 2. The short axis has R = 4, n = 2, count 1.
TEST(UniformPhaseExactLatticeCount, PerfectSquareRatioCountsTwo) {
  const directional::TriMesh mesh = make_scaled_unit_grid_mesh(1.5, 1.0);
  const auto network = build_lattice_count_network(
      mesh, constant_xy_raw_field(mesh.F.rows()), UniformExactVector{ENumber(EInt(1)), ENumber(EInt(0)), ENumber(EInt(0))},
      Eigen::VectorXd::Constant(mesh.V.rows(), 1.0));
  ASSERT_TRUE(network.phaseFront.is_produced());
  EXPECT_EQ(network.phaseFront.product().gridU(), 2);
  EXPECT_EQ(network.phaseFront.product().gridV(), 1);
}

// Rectangle with corner at the origin and side vectors (p, p, 0) and (-1, 1, 0),
// split into two triangles. With the representative (1, 1, 0) (norm2 2) and
// target 1, the U ratio is R = 8 p^2 and the V ratio is 8.
directional::TriMesh make_diagonal_rectangle_mesh(const double p) {
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0, p, p, 0.0, p - 1.0, p + 1.0, 0.0, -1.0, 1.0, 0.0;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2, 0, 2, 3;
  directional::TriMesh mesh;
  mesh.set_mesh(vertices, faces);
  return mesh;
}

// Just below and just above the square boundary of R = 9: p = 135/128 gives
// R = 8 (135/128)^2 = 8.8989... (n = 2, count 1) and p = 17/16 gives
// R = 8 (17/16)^2 = 9.03125 (n = 3, count 2). Both are exact dyadic inputs.
TEST(UniformPhaseExactLatticeCount, NonSquareRatioAroundNineCountsByFloorRoot) {
  const Eigen::MatrixXd field = turned_xy_raw_field(2, 0.70710678118654752440, 0.70710678118654752440);
  const UniformExactVector diagonal{ENumber(EInt(1)), ENumber(EInt(1)), ENumber(EInt(0))};
  const auto below = build_lattice_count_network(
      make_diagonal_rectangle_mesh(135.0 / 128.0), field, diagonal,
      Eigen::VectorXd::Constant(4, 1.0));
  ASSERT_TRUE(below.phaseFront.is_produced());
  EXPECT_EQ(below.phaseFront.product().gridU(), 1);
  EXPECT_EQ(below.phaseFront.product().gridV(), 1);
  const auto above = build_lattice_count_network(
      make_diagonal_rectangle_mesh(17.0 / 16.0), field, diagonal,
      Eigen::VectorXd::Constant(4, 1.0));
  ASSERT_TRUE(above.phaseFront.is_produced());
  EXPECT_EQ(above.phaseFront.product().gridU(), 2);
  EXPECT_EQ(above.phaseFront.product().gridV(), 1);
}

// Hand-derived stored periodic charts. Corners 0..3 of the unit square are
// (0,0), (1,0), (1,1), (0,1). The diagonal from corner 0 to corner 2 splits it into
// T0 = (0,1,2) and T1 = (0,2,3), both counterclockwise. Every expected barycentric
// below is derived by hand in face corner order.
namespace periodic_exact_location_fixture {
using directional::authority::FieldExactRational;
using directional::geometry::SurfaceTracePoint;
using directional::geometry::SurfacePhaseFrontFailureReason;
using directional::geometry::surface_cell_tracing_detail::PeriodicChartVerdict;
using directional::geometry::surface_cell_tracing_detail::PeriodicLocatorTriangle;
using directional::geometry::surface_cell_tracing_detail::certify_periodic_chart_orientation;
using directional::geometry::surface_cell_tracing_detail::locate_periodic_chart_node;

std::array<FieldExactRational, 2> exact_node(const std::int64_t xNumerator,
                                             const std::int64_t xDenominator,
                                             const std::int64_t yNumerator,
                                             const std::int64_t yDenominator) {
  return {FieldExactRational::from_ratio(xNumerator, xDenominator).value(),
          FieldExactRational::from_ratio(yNumerator, yDenominator).value()};
}

const PeriodicLocatorTriangle kPositiveT0{
    0, {0, 1, 2}, {Eigen::Vector2d(0, 0), Eigen::Vector2d(1, 0), Eigen::Vector2d(1, 1)}};
const PeriodicLocatorTriangle kPositiveT1{
    1, {0, 2, 3}, {Eigen::Vector2d(0, 0), Eigen::Vector2d(1, 1), Eigen::Vector2d(0, 1)}};
// The same chart reflected by s -> -s: every determinant becomes negative.
const PeriodicLocatorTriangle kReflectedT0{
    0, {0, 1, 2}, {Eigen::Vector2d(0, 0), Eigen::Vector2d(-1, 0), Eigen::Vector2d(-1, 1)}};
const PeriodicLocatorTriangle kReflectedT1{
    1, {0, 2, 3}, {Eigen::Vector2d(0, 0), Eigen::Vector2d(-1, 1), Eigen::Vector2d(0, 1)}};
// T1 reflected alone: the sign differs from T0.
const PeriodicLocatorTriangle kFoldedT1{
    1, {0, 2, 3}, {Eigen::Vector2d(0, 0), Eigen::Vector2d(-1, 1), Eigen::Vector2d(0, 1)}};
// Collinear corners: determinant zero.
const PeriodicLocatorTriangle kDegenerateT1{
    1, {0, 2, 3}, {Eigen::Vector2d(0, 0), Eigen::Vector2d(1, 1), Eigen::Vector2d(2, 2)}};
// Seam-crossing pair: corner 1 of each triangle sits at x = period = 1.
const PeriodicLocatorTriangle kSeamS0{
    0, {0, 1, 2}, {Eigen::Vector2d(0.5, 0), Eigen::Vector2d(1, 0), Eigen::Vector2d(1, 1)}};
const PeriodicLocatorTriangle kSeamS1{
    1, {0, 2, 3}, {Eigen::Vector2d(0.5, 0), Eigen::Vector2d(1, 1), Eigen::Vector2d(0.5, 1)}};
} // namespace periodic_exact_location_fixture

TEST(PeriodicChartExactLocation, PositiveChartCertifiesAndLocatesUpperTriangleNode) {
  using namespace periodic_exact_location_fixture;
  const std::vector<PeriodicLocatorTriangle> chart{kPositiveT0, kPositiveT1};
  std::size_t offending = 99;
  EXPECT_EQ(PeriodicChartVerdict::Positive,
            certify_periodic_chart_orientation(chart, offending));
  EXPECT_EQ(99U, offending);
  // (1/4, 1/2) = 1/2 * (0,0) + 1/4 * (1,1) + 1/4 * (0,1): face 1, corner order (0,2,3).
  std::size_t selected = 99;
  SurfaceTracePoint point;
  EXPECT_EQ(SurfacePhaseFrontFailureReason::None,
            locate_periodic_chart_node(chart, false, exact_node(1, 4, 1, 2), 4,
                                       selected, point));
  EXPECT_EQ(1U, selected);
  EXPECT_EQ(1, point.face);
  EXPECT_DOUBLE_EQ(0.5, point.barycentric[0]);
  EXPECT_DOUBLE_EQ(0.25, point.barycentric[1]);
  EXPECT_DOUBLE_EQ(0.25, point.barycentric[2]);
  EXPECT_TRUE(point.exactPoint.has_value());
}

TEST(PeriodicChartExactLocation, GloballyReversedChartIsAcceptedAndLocatesSameBarycentrics) {
  using namespace periodic_exact_location_fixture;
  const std::vector<PeriodicLocatorTriangle> chart{kReflectedT0, kReflectedT1};
  std::size_t offending = 99;
  EXPECT_EQ(PeriodicChartVerdict::Reversed,
            certify_periodic_chart_orientation(chart, offending));
  // The reflected node (-1/4, 1/2) reproduces the positive chart's face and its
  // barycentrics in face corner order.
  std::size_t selected = 99;
  SurfaceTracePoint upper;
  EXPECT_EQ(SurfacePhaseFrontFailureReason::None,
            locate_periodic_chart_node(chart, true, exact_node(-1, 4, 1, 2), 4,
                                       selected, upper));
  EXPECT_EQ(1U, selected);
  EXPECT_EQ(1, upper.face);
  EXPECT_DOUBLE_EQ(0.5, upper.barycentric[0]);
  EXPECT_DOUBLE_EQ(0.25, upper.barycentric[1]);
  EXPECT_DOUBLE_EQ(0.25, upper.barycentric[2]);
  // The reflected node (-3/4, 1/4) lies in T0 with barycentric (1/4, 1/2, 1/4).
  SurfaceTracePoint lower;
  EXPECT_EQ(SurfacePhaseFrontFailureReason::None,
            locate_periodic_chart_node(chart, true, exact_node(-3, 4, 1, 4), 4,
                                       selected, lower));
  EXPECT_EQ(0U, selected);
  EXPECT_EQ(0, lower.face);
  EXPECT_DOUBLE_EQ(0.25, lower.barycentric[0]);
  EXPECT_DOUBLE_EQ(0.5, lower.barycentric[1]);
  EXPECT_DOUBLE_EQ(0.25, lower.barycentric[2]);
}

TEST(PeriodicChartExactLocation, FoldedTriangleIsUncertifiedAtItsIndex) {
  using namespace periodic_exact_location_fixture;
  const std::vector<PeriodicLocatorTriangle> chart{kPositiveT0, kFoldedT1};
  std::size_t offending = 99;
  EXPECT_EQ(PeriodicChartVerdict::Uncertified,
            certify_periodic_chart_orientation(chart, offending));
  EXPECT_EQ(1U, offending);
}

TEST(PeriodicChartExactLocation, DegenerateTriangleIsUncertifiedAtItsIndex) {
  using namespace periodic_exact_location_fixture;
  const std::vector<PeriodicLocatorTriangle> chart{kPositiveT0, kDegenerateT1};
  std::size_t offending = 99;
  EXPECT_EQ(PeriodicChartVerdict::Uncertified,
            certify_periodic_chart_orientation(chart, offending));
  EXPECT_EQ(1U, offending);
}

TEST(PeriodicChartExactLocation, SharedEdgeNodeTakesLeastSortedVertexKeyNotVectorOrder) {
  using namespace periodic_exact_location_fixture;
  // (1/2, 1/2) lies on the shared diagonal. Sorted keys: T0 = (0,1,2) < T1 = (0,2,3).
  // T0 barycentric in corner order is (1/2, 0, 1/2); T1 would be (1/2, 1/2, 0).
  const std::array<FieldExactRational, 2> onDiagonal = exact_node(1, 2, 1, 2);
  for (const bool t0First : {true, false}) {
    const std::vector<PeriodicLocatorTriangle> chart =
        t0First ? std::vector<PeriodicLocatorTriangle>{kPositiveT0, kPositiveT1}
                : std::vector<PeriodicLocatorTriangle>{kPositiveT1, kPositiveT0};
    std::size_t selected = 99;
    SurfaceTracePoint point;
    EXPECT_EQ(SurfacePhaseFrontFailureReason::None,
              locate_periodic_chart_node(chart, false, onDiagonal, 4, selected, point));
    EXPECT_EQ(t0First ? 0U : 1U, selected);
    EXPECT_EQ(0, point.face);
    EXPECT_DOUBLE_EQ(0.5, point.barycentric[0]);
    EXPECT_DOUBLE_EQ(0.0, point.barycentric[1]);
    EXPECT_DOUBLE_EQ(0.5, point.barycentric[2]);
  }
}

TEST(PeriodicChartExactLocation, SeamCrossingChartIsCertifiedAndLocatesNodeNearSeam) {
  using namespace periodic_exact_location_fixture;
  const std::vector<PeriodicLocatorTriangle> chart{kSeamS0, kSeamS1};
  std::size_t offending = 99;
  EXPECT_EQ(PeriodicChartVerdict::Positive,
            certify_periodic_chart_orientation(chart, offending));
  // (7/8, 1/4) = 1/4 * (1/2,0) + 1/2 * (1,0) + 1/4 * (1,1): face 0, corner order (0,1,2).
  std::size_t selected = 99;
  SurfaceTracePoint point;
  EXPECT_EQ(SurfacePhaseFrontFailureReason::None,
            locate_periodic_chart_node(chart, false, exact_node(7, 8, 1, 4), 4,
                                       selected, point));
  EXPECT_EQ(0U, selected);
  EXPECT_EQ(0, point.face);
  EXPECT_DOUBLE_EQ(0.25, point.barycentric[0]);
  EXPECT_DOUBLE_EQ(0.5, point.barycentric[1]);
  EXPECT_DOUBLE_EQ(0.25, point.barycentric[2]);
}

TEST(PeriodicChartExactLocation, NonDyadicNodeKeepsExactThirdsAndRoundsPublishedBarycentrics) {
  using namespace periodic_exact_location_fixture;
  using directional::authority::ExactSourceFacePoint;
  using directional::authority::FieldExactRational;
  // (2/3, 1/3) is the centroid of T0 = (0,0),(1,0),(1,1): exact barycentrics (1/3, 1/3, 1/3).
  // Its weight on T1 = (0,0),(1,1),(0,1) is -1/3 for corner (1,1), so T1 is not selected.
  const std::vector<PeriodicLocatorTriangle> chart{kPositiveT0, kPositiveT1};
  std::size_t selected = 99;
  SurfaceTracePoint point;
  EXPECT_EQ(SurfacePhaseFrontFailureReason::None,
            locate_periodic_chart_node(chart, false, exact_node(2, 3, 1, 3), 4,
                                       selected, point));
  EXPECT_EQ(0U, selected);
  EXPECT_EQ(0, point.face);
  ASSERT_TRUE(point.exactPoint.has_value());
  const auto *face = std::get_if<ExactSourceFacePoint>(&*point.exactPoint);
  ASSERT_NE(nullptr, face);
  // Face key order is (0,1,2), the same as corner order for T0.
  const FieldExactRational third = FieldExactRational::from_ratio(1, 3).value();
  for (std::size_t k = 0; k < 3; ++k) {
    EXPECT_TRUE(face->barycentric[k] == third);
    EXPECT_EQ(std::bit_cast<std::uint64_t>(third.nearest_binary64()),
              std::bit_cast<std::uint64_t>(point.barycentric[k]));
  }
}

TEST(PeriodicChartExactLocation, NodeWhoseBarycentricRoundsToOnePublishesVertex) {
  using namespace periodic_exact_location_fixture;
  // d = binary64(1/3) = (2^54 - 1) / (3 * 2^54) < 1/3, so V = (d, 0) sits on the bottom edge.
  // The node N = (1/3, 0) lies on edge V-B with B = (1,0), inside T1 = (V,B,C), C = (1,1).
  // Its exact weights in (V,B,C) are (2^55/(2^55+1), 1/(2^55+1), 0). The weight on V is
  // 1 - eps with eps = 1/(2^55+1) < 2^-54, so it rounds to 1.0 in binary64 but is not 1.
  // T0 = (0,V,D) and T2 = (V,C,D) with D = (0,1) give N a negative weight.
  const double third = 1.0 / 3.0;
  const std::vector<PeriodicLocatorTriangle> chart{
      {0, {0, 4, 3}, {Eigen::Vector2d(0, 0), Eigen::Vector2d(third, 0), Eigen::Vector2d(0, 1)}},
      {1, {4, 1, 2}, {Eigen::Vector2d(third, 0), Eigen::Vector2d(1, 0), Eigen::Vector2d(1, 1)}},
      {2, {4, 2, 3}, {Eigen::Vector2d(third, 0), Eigen::Vector2d(1, 1), Eigen::Vector2d(0, 1)}}};
  std::size_t offending = 99;
  EXPECT_EQ(PeriodicChartVerdict::Positive,
            certify_periodic_chart_orientation(chart, offending));
  EXPECT_EQ(99U, offending);
  std::size_t selected = 99;
  SurfaceTracePoint point;
  EXPECT_EQ(SurfacePhaseFrontFailureReason::None,
            locate_periodic_chart_node(chart, false, exact_node(1, 3, 0, 1), 5,
                                       selected, point));
  EXPECT_EQ(0U, selected);
  EXPECT_EQ(0, point.face);
  EXPECT_EQ(0.0, point.barycentric(0));
  EXPECT_EQ(1.0, point.barycentric(1));
  EXPECT_EQ(0.0, point.barycentric(2));
  ASSERT_TRUE(point.exactPoint.has_value());
  const auto *vertex = std::get_if<directional::authority::SourceVertexId>(&*point.exactPoint);
  ASSERT_NE(nullptr, vertex);
  EXPECT_EQ(4U, vertex->index());
}

TEST(PeriodicChartExactLocation, StrictCylinderPeriodicNodesCarryExactPoints) {
  const auto meshPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.obj");
  const auto fieldPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.rawfield");
  directional::TriMesh mesh;
  ASSERT_TRUE(directional::readOBJ(meshPath.string(), mesh));
  const Eigen::MatrixXd rawField = read_rawfield_fixture(fieldPath, mesh.F.rows());
  const auto crossField = directional::pipeline::finalize_surface_cell_raw_cross_field(
      mesh, rawField);
  const Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(mesh.V.rows(), 0.25);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  const auto network = build_phase10_with_source_atlas(
      mesh, crossField, targetSize, options);
  ASSERT_TRUE(network.phaseFront.is_produced());
  using directional::authority::ExactSourceEdgePoint;
  using directional::authority::ExactSourceFacePoint;
  using directional::authority::FieldExactRational;
  using directional::authority::SourceVertexId;
  const std::size_t extent = static_cast<std::size_t>(mesh.V.rows());
  const FieldExactRational one = FieldExactRational::from_integer(1);
  std::size_t faceCorners = 0;
  std::size_t edgeCorners = 0;
  std::size_t vertexCorners = 0;
  for (const auto &cell : network.phaseFront.product().cells()) {
    for (const auto &corner : cell.corners) {
      // Every periodic node carries its exact source point.
      ASSERT_TRUE(corner.exactPoint.has_value());
      std::array<double, 3> expected{0.0, 0.0, 0.0};
      for (int c = 0; c < 3; ++c) {
        const auto id = SourceVertexId::from_index(
            static_cast<std::int64_t>(mesh.F(corner.face, c)), extent);
        ASSERT_TRUE(id.has_value());
        const auto cornerIndex = static_cast<std::size_t>(c);
        if (const auto *face = std::get_if<ExactSourceFacePoint>(&*corner.exactPoint)) {
          const auto &keyVertices = face->face.vertices();
          const auto found = std::find(keyVertices.begin(), keyVertices.end(), id.value());
          ASSERT_NE(found, keyVertices.end());
          const auto key = static_cast<std::size_t>(std::distance(keyVertices.begin(), found));
          expected[cornerIndex] = face->barycentric[key].nearest_binary64();
        } else if (const auto *vertex = std::get_if<SourceVertexId>(&*corner.exactPoint)) {
          expected[cornerIndex] = vertex->index() == id.value().index() ? 1.0 : 0.0;
        } else if (const auto *edge = std::get_if<ExactSourceEdgePoint>(&*corner.exactPoint)) {
          // Parameter p runs from the edge's first vertex to its second.
          if (id.value().index() == edge->edge.first().index()) {
            expected[cornerIndex] = (one - edge->parameter).nearest_binary64();
          } else if (id.value().index() == edge->edge.second().index()) {
            expected[cornerIndex] = edge->parameter.nearest_binary64();
          }
        }
      }
      if (std::holds_alternative<ExactSourceFacePoint>(*corner.exactPoint)) {
        ++faceCorners;
      } else if (std::holds_alternative<SourceVertexId>(*corner.exactPoint)) {
        ++vertexCorners;
      } else {
        ++edgeCorners;
      }
      for (int c = 0; c < 3; ++c) {
        EXPECT_EQ(corner.barycentric[c], expected[static_cast<std::size_t>(c)]);
      }
    }
  }
  RecordProperty("periodicExactFaceCorners", static_cast<int>(faceCorners));
  RecordProperty("periodicExactEdgeCorners", static_cast<int>(edgeCorners));
  RecordProperty("periodicExactVertexCorners", static_cast<int>(vertexCorners));
  EXPECT_GT(faceCorners + edgeCorners + vertexCorners, 0U);
}

namespace periodic_exact_segment_fixture {
using directional::geometry::SurfacePhaseFrontFailureReason;
using directional::geometry::surface_cell_tracing_detail::PeriodicChartVerdict;
using directional::geometry::surface_cell_tracing_detail::PeriodicLocatorTriangle;
using directional::geometry::surface_cell_tracing_detail::PeriodicSidePiece;
using directional::geometry::surface_cell_tracing_detail::certify_periodic_chart_orientation;
using directional::geometry::surface_cell_tracing_detail::clip_periodic_chart_side;
// Four positive triangles around the centre (1/2, 1/2) of the unit square.
const PeriodicLocatorTriangle kFanBottom{
    0, {0, 1, 4}, {Eigen::Vector2d(0, 0), Eigen::Vector2d(1, 0), Eigen::Vector2d(0.5, 0.5)}};
const PeriodicLocatorTriangle kFanRight{
    1, {1, 2, 4}, {Eigen::Vector2d(1, 0), Eigen::Vector2d(1, 1), Eigen::Vector2d(0.5, 0.5)}};
const PeriodicLocatorTriangle kFanTop{
    2, {2, 3, 4}, {Eigen::Vector2d(1, 1), Eigen::Vector2d(0, 1), Eigen::Vector2d(0.5, 0.5)}};
const PeriodicLocatorTriangle kFanLeft{
    3, {3, 0, 4}, {Eigen::Vector2d(0, 1), Eigen::Vector2d(0, 0), Eigen::Vector2d(0.5, 0.5)}};
// One positive triangle (0,0), (1,0), (0,1).
const PeriodicLocatorTriangle kCorner{
    0, {0, 1, 2}, {Eigen::Vector2d(0, 0), Eigen::Vector2d(1, 0), Eigen::Vector2d(0, 1)}};

void expect_row(const Eigen::RowVector3d &row, const double a, const double b,
                const double c) {
  EXPECT_EQ(a, row[0]);
  EXPECT_EQ(b, row[1]);
  EXPECT_EQ(c, row[2]);
}

void expect_same_row(const Eigen::RowVector3d &row, const Eigen::RowVector3d &other) {
  EXPECT_EQ(other[0], row[0]);
  EXPECT_EQ(other[1], row[1]);
  EXPECT_EQ(other[2], row[2]);
}
} // namespace periodic_exact_segment_fixture

TEST(PeriodicChartExactSegment, SideCrossingAnEdgeSplitsAtExactRationalParameter) {
  using namespace periodic_exact_segment_fixture;
  using namespace periodic_exact_location_fixture;
  using directional::authority::FieldExactRational;
  const std::vector<PeriodicLocatorTriangle> chart{kPositiveT0, kPositiveT1};
  // (1/4, 1/2) + t (1/2, -1/4) meets the diagonal y = x at t = 1/3.
  std::vector<PeriodicSidePiece> pieces;
  ASSERT_EQ(SurfacePhaseFrontFailureReason::None,
            clip_periodic_chart_side(chart, false, exact_node(1, 4, 1, 2),
                                     exact_node(3, 4, 1, 4), pieces));
  ASSERT_EQ(2U, pieces.size());
  EXPECT_EQ(1U, pieces[0].triangle);
  EXPECT_EQ(0U, pieces[1].triangle);
  EXPECT_TRUE(pieces[0].startParameter.is_zero());
  EXPECT_TRUE(pieces[0].endParameter == FieldExactRational::from_ratio(1, 3).value());
  EXPECT_TRUE(pieces[1].startParameter == FieldExactRational::from_ratio(1, 3).value());
  EXPECT_TRUE(pieces[1].endParameter == FieldExactRational::from_integer(1));
  // Piece 0 is in corner order (0,0), (1,1), (0,1): (1/2, 1/4, 1/4) to (7/12, 5/12, 0).
  expect_row(pieces[0].startBarycentric, 0.5, 0.25, 0.25);
  expect_row(pieces[0].endBarycentric, 7.0 / 12.0, 5.0 / 12.0, 0.0);
  // Piece 1 is in corner order (0,0), (1,0), (1,1): (7/12, 0, 5/12) to (1/4, 1/2, 1/4).
  expect_row(pieces[1].startBarycentric, 7.0 / 12.0, 0.0, 5.0 / 12.0);
  expect_row(pieces[1].endBarycentric, 0.25, 0.5, 0.25);
}

TEST(PeriodicChartExactSegment, SideThroughChartVertexSplitsAtTheVertex) {
  using namespace periodic_exact_location_fixture;
  using namespace periodic_exact_segment_fixture;
  using directional::authority::FieldExactRational;
  const std::vector<PeriodicLocatorTriangle> fan{kFanBottom, kFanRight, kFanTop, kFanLeft};
  // (1/4, 0) + t (1/2, 1) passes the centre (1/2, 1/2) at t = 1/2.
  std::vector<PeriodicSidePiece> pieces;
  ASSERT_EQ(SurfacePhaseFrontFailureReason::None,
            clip_periodic_chart_side(fan, false, exact_node(1, 4, 0, 1),
                                     exact_node(3, 4, 1, 1), pieces));
  ASSERT_EQ(2U, pieces.size());
  EXPECT_EQ(0U, pieces[0].triangle);
  EXPECT_EQ(2U, pieces[1].triangle);
  EXPECT_TRUE(pieces[0].endParameter == FieldExactRational::from_ratio(1, 2).value());
  EXPECT_TRUE(pieces[1].startParameter == FieldExactRational::from_ratio(1, 2).value());
  // The centre is corner 2 of both triangles, so its barycentric is exactly (0, 0, 1).
  expect_row(pieces[0].startBarycentric, 0.75, 0.25, 0.0);
  expect_row(pieces[0].endBarycentric, 0.0, 0.0, 1.0);
  expect_row(pieces[1].startBarycentric, 0.0, 0.0, 1.0);
  expect_row(pieces[1].endBarycentric, 0.75, 0.25, 0.0);
}

TEST(PeriodicChartExactSegment, SideLyingOnSharedEdgeTakesLeastSortedVertexKey) {
  using namespace periodic_exact_segment_fixture;
  using namespace periodic_exact_location_fixture;
  // The diagonal is the shared edge of kPositiveT0 {0,1,2} and kPositiveT1 {0,2,3}.
  // Both contain the whole side; the least sorted key {0,1,2} wins in either order.
  const std::vector<PeriodicLocatorTriangle> forward{kPositiveT0, kPositiveT1};
  const std::vector<PeriodicLocatorTriangle> backward{kPositiveT1, kPositiveT0};
  for (const auto &chart : {forward, backward}) {
    const std::size_t t0Index = chart[0].vertices == kPositiveT0.vertices ? 0U : 1U;
    std::vector<PeriodicSidePiece> pieces;
    ASSERT_EQ(SurfacePhaseFrontFailureReason::None,
              clip_periodic_chart_side(chart, false, exact_node(0, 1, 0, 1),
                                       exact_node(1, 1, 1, 1), pieces));
    ASSERT_EQ(1U, pieces.size());
    EXPECT_EQ(t0Index, pieces[0].triangle);
    expect_row(pieces[0].startBarycentric, 1.0, 0.0, 0.0);
    expect_row(pieces[0].endBarycentric, 0.0, 0.0, 1.0);
  }
}

TEST(PeriodicChartExactSegment, SeamEndpointSideSplitsAtExactDiagonalCrossing) {
  using namespace periodic_exact_segment_fixture;
  using namespace periodic_exact_location_fixture;
  const std::vector<PeriodicLocatorTriangle> chart{kSeamS0, kSeamS1};
  // (3/4, 3/4) to (1, 1/4) crosses the diagonal (1/2, 0)-(1, 1) at t = 1/4, at (13/16, 5/8).
  // The end lies on the seam x = 1, a stored corner column.
  std::vector<PeriodicSidePiece> pieces;
  ASSERT_EQ(SurfacePhaseFrontFailureReason::None,
            clip_periodic_chart_side(chart, false, exact_node(3, 4, 3, 4),
                                     exact_node(1, 1, 1, 4), pieces));
  ASSERT_EQ(2U, pieces.size());
  EXPECT_EQ(1U, pieces[0].triangle);
  EXPECT_EQ(0U, pieces[1].triangle);
  EXPECT_TRUE(pieces[0].endParameter ==
              directional::authority::FieldExactRational::from_ratio(1, 4).value());
  expect_row(pieces[0].startBarycentric, 0.25, 0.5, 0.25);
  expect_row(pieces[0].endBarycentric, 0.375, 0.625, 0.0);
  expect_row(pieces[1].startBarycentric, 0.375, 0.0, 0.625);
  expect_row(pieces[1].endBarycentric, 0.0, 0.75, 0.25);
}

TEST(PeriodicChartExactSegment, ReversedChartGivesThePositiveMirrorPieces) {
  using namespace periodic_exact_segment_fixture;
  using namespace periodic_exact_location_fixture;
  using directional::authority::FieldExactRational;
  const std::vector<PeriodicLocatorTriangle> positive{kPositiveT0, kPositiveT1};
  const std::vector<PeriodicLocatorTriangle> reflected{kReflectedT0, kReflectedT1};
  std::size_t offending = 99;
  ASSERT_EQ(PeriodicChartVerdict::Reversed,
            certify_periodic_chart_orientation(reflected, offending));
  std::vector<PeriodicSidePiece> expected;
  std::vector<PeriodicSidePiece> mirror;
  ASSERT_EQ(SurfacePhaseFrontFailureReason::None,
            clip_periodic_chart_side(positive, false, exact_node(1, 4, 1, 2),
                                     exact_node(3, 4, 1, 4), expected));
  ASSERT_EQ(SurfacePhaseFrontFailureReason::None,
            clip_periodic_chart_side(reflected, true, exact_node(-1, 4, 1, 2),
                                     exact_node(-3, 4, 1, 4), mirror));
  ASSERT_EQ(expected.size(), mirror.size());
  for (std::size_t index = 0; index < expected.size(); ++index) {
    EXPECT_EQ(expected[index].triangle, mirror[index].triangle);
    EXPECT_TRUE(expected[index].startParameter == mirror[index].startParameter);
    EXPECT_TRUE(expected[index].endParameter == mirror[index].endParameter);
    expect_same_row(mirror[index].startBarycentric, expected[index].startBarycentric);
    expect_same_row(mirror[index].endBarycentric, expected[index].endBarycentric);
  }
  EXPECT_TRUE(mirror[0].endParameter == FieldExactRational::from_ratio(1, 3).value());
}

TEST(PeriodicChartExactSegment, EndpointRoundingToOneSnapsToCorner) {
  using namespace periodic_exact_location_fixture;
  using namespace periodic_exact_segment_fixture;
  using directional::authority::FieldExactRational;
  const std::vector<PeriodicLocatorTriangle> chart{kCorner};
  // The start (1 - 2^-60, 0) has exact weight 1 - 2^-60 on corner (1,0). It rounds to 1.0.
  const std::array<FieldExactRational, 2> start{
      FieldExactRational::from_ratio((1LL << 60) - 1, 1LL << 60).value(),
      FieldExactRational::from_integer(0)};
  std::vector<PeriodicSidePiece> pieces;
  EXPECT_EQ(SurfacePhaseFrontFailureReason::None,
            clip_periodic_chart_side(chart, false, start, exact_node(1, 2, 0, 1),
                                     pieces));
  ASSERT_EQ(1U, pieces.size());
  EXPECT_EQ(0U, pieces[0].triangle);
  EXPECT_TRUE(pieces[0].startParameter == FieldExactRational::from_integer(0));
  EXPECT_TRUE(pieces[0].endParameter == FieldExactRational::from_integer(1));
  EXPECT_EQ(0.0, pieces[0].startBarycentric(0));
  EXPECT_EQ(1.0, pieces[0].startBarycentric(1));
  EXPECT_EQ(0.0, pieces[0].startBarycentric(2));
  EXPECT_EQ(0.5, pieces[0].endBarycentric(0));
  EXPECT_EQ(0.5, pieces[0].endBarycentric(1));
  EXPECT_EQ(0.0, pieces[0].endBarycentric(2));
}

TEST(PeriodicChartExactSegment, WideExactEndpointIsWidthExceeded) {
  using namespace periodic_exact_segment_fixture;
  using namespace periodic_exact_location_fixture;
  using directional::authority::FieldExactRational;
  const std::vector<PeriodicLocatorTriangle> chart{kPositiveT0, kPositiveT1};
  // (2^-1000)^5 = 2^-5000 has 5001 denominator bits, beyond the 4096-bit bound.
  const FieldExactRational tiny =
      FieldExactRational::from_double_exact(std::ldexp(1.0, -1000)).value();
  const FieldExactRational wide = tiny * tiny * tiny * tiny * tiny;
  const std::array<FieldExactRational, 2> start{wide, FieldExactRational::from_integer(0)};
  std::vector<PeriodicSidePiece> pieces;
  EXPECT_EQ(SurfacePhaseFrontFailureReason::PeriodicChartWidthExceeded,
            clip_periodic_chart_side(chart, false, start, exact_node(1, 2, 1, 2),
                                     pieces));
}

TEST(PeriodicChartExactSegment, StrictCylinderSideEndpointsMatchCornerNodesExactly) {
  using namespace periodic_exact_segment_fixture;
  const auto meshPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.obj");
  const auto fieldPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.rawfield");
  directional::TriMesh mesh;
  ASSERT_TRUE(directional::readOBJ(meshPath.string(), mesh));
  const Eigen::MatrixXd rawField = read_rawfield_fixture(fieldPath, mesh.F.rows());
  const auto crossField = directional::pipeline::finalize_surface_cell_raw_cross_field(
      mesh, rawField);
  const Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(mesh.V.rows(), 0.25);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  const auto network = build_phase10_with_source_atlas(
      mesh, crossField, targetSize, options);
  ASSERT_TRUE(network.phaseFront.is_produced());
  // A side endpoint and the corner node it starts or ends at are the same exact point.
  // Within one face the barycentric coordinates are unique, so they must agree exactly.
  std::size_t matched = 0;
  std::size_t otherFace = 0;
  for (const auto &cell : network.phaseFront.product().cells()) {
    for (std::size_t side = 0; side < 4; ++side) {
      const auto &path = cell.boundaryPaths[side];
      ASSERT_FALSE(path.empty());
      const auto &startCorner = cell.corners[side];
      const auto &endCorner = cell.corners[(side + 1) % 4];
      // Every endpoint carries the exact point of its corner node. Exact source
      // points are canonical (a vertex, an edge point at its canonical parameter,
      // or a face interior point), so equal carriers name the same exact point in
      // any face that contains it, including across a shared edge.
      ASSERT_TRUE(path.front().startExactPoint.has_value());
      ASSERT_TRUE(startCorner.exactPoint.has_value());
      EXPECT_TRUE(*path.front().startExactPoint == *startCorner.exactPoint);
      ASSERT_TRUE(path.back().endExactPoint.has_value());
      ASSERT_TRUE(endCorner.exactPoint.has_value());
      EXPECT_TRUE(*path.back().endExactPoint == *endCorner.exactPoint);
      if (path.front().face == startCorner.face) {
        expect_same_row(path.front().startBarycentric, startCorner.barycentric);
        ++matched;
      } else {
        ++otherFace;
      }
      if (path.back().face == endCorner.face) {
        expect_same_row(path.back().endBarycentric, endCorner.barycentric);
        ++matched;
      } else {
        ++otherFace;
      }
    }
  }
  RecordProperty("periodicSideEndpointsMatched", static_cast<int>(matched));
  RecordProperty("periodicSideEndpointsOtherFace", static_cast<int>(otherFace));
  EXPECT_GT(matched, 0U);
  EXPECT_EQ(matched + otherFace, 2U * 4U * network.phaseFront.product().cells().size());
}

// The published binary64 barycentric of each periodic segment endpoint is the
// nearest binary64 of the exact barycentric of its exact point, in its face.
TEST(PeriodicChartExactSegment, StrictCylinderSideEndpointBarycentricsAreNearestBinary64OfTheirExactPoints) {
  const auto meshPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.obj");
  const auto fieldPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.rawfield");
  directional::TriMesh mesh;
  ASSERT_TRUE(directional::readOBJ(meshPath.string(), mesh));
  const Eigen::MatrixXd rawField = read_rawfield_fixture(fieldPath, mesh.F.rows());
  const auto crossField = directional::pipeline::finalize_surface_cell_raw_cross_field(
      mesh, rawField);
  const Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(mesh.V.rows(), 0.25);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  const auto network = build_phase10_with_source_atlas(
      mesh, crossField, targetSize, options);
  ASSERT_TRUE(network.phaseFront.is_produced());
  std::size_t checked = 0;
  for (const auto &cell : network.phaseFront.product().cells()) {
    for (const auto &path : cell.boundaryPaths) {
      for (const auto &segment : path) {
        ASSERT_TRUE(segment.startExactPoint.has_value());
        ASSERT_TRUE(segment.endExactPoint.has_value());
        const auto vertices = face_vertex_indices(mesh, segment.face);
        const auto start =
            nearest_binary64_face_barycentric(*segment.startExactPoint, vertices);
        const auto end = nearest_binary64_face_barycentric(*segment.endExactPoint, vertices);
        for (int c = 0; c < 3; ++c) {
          EXPECT_EQ(segment.startBarycentric[c], start[static_cast<std::size_t>(c)]);
          EXPECT_EQ(segment.endBarycentric[c], end[static_cast<std::size_t>(c)]);
        }
        ++checked;
      }
    }
  }
  EXPECT_GT(checked, 0U);
}

namespace {

// Two triangles of the unit square in the z = 0 plane, with one interior diagonal edge.
// Both faces carry the same in-plane rays, so the interior edge has matching 0.
Eigen::MatrixXd planar_square_vertices() {
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 0.0;
  return vertices;
}

Eigen::MatrixXi planar_square_faces() {
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2, 0, 2, 3;
  return faces;
}

Eigen::MatrixXd planar_square_raw_field() {
  Eigen::MatrixXd raw(2, 12);
  raw << 1.0, 0.0, 0.0, 0.0, 1.0, 0.0, -1.0, 0.0, 0.0, 0.0, -1.0, 0.0,
      1.0, 0.0, 0.0, 0.0, 1.0, 0.0, -1.0, 0.0, 0.0, 0.0, -1.0, 0.0;
  return raw;
}

directional::pipeline::RemeshOptions planar_square_strict_options() {
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.lengthRatio = 0.2;
  return options;
}

directional::fields::CrossFieldResult planar_square_finalized_field() {
  directional::TriMesh mesh;
  mesh.set_mesh(planar_square_vertices(), planar_square_faces());
  return directional::pipeline::finalize_surface_cell_raw_cross_field(
      mesh, planar_square_raw_field());
}

} // namespace

// The raw route imports its cross field after validation. The import product keeps the
// exact representatives, while the downstream cross field stays floating.
TEST(SurfaceCellsPhase10, RawRouteImportsCrossFieldExactlyAndPublishesRepresentatives) {
  const auto result = directional::pipeline::remesh_from_raw_cross_field(
      planar_square_vertices(), planar_square_faces(), planar_square_raw_field(),
      planar_square_strict_options());

  ASSERT_TRUE(result.is_produced());
  const auto &snapshots = result.surfaceCellContext.productSnapshots;
  ASSERT_TRUE(snapshots.crossFieldImport);
  const auto &imported = *snapshots.crossFieldImport;
  EXPECT_EQ(directional::authority::FieldRecordProvenance::Generated,
            imported.records.matchingProvenance);
  EXPECT_EQ(2U, imported.field.exactFaceRepresentatives.size());
  EXPECT_EQ(directional::authority::PrescribedRayMode::SampledPrimary, imported.field.mode);
  int interiorEdges = 0;
  for (const int label : imported.records.edgeLabels) {
    if (label == directional::authority::kNoEdgeMatchingLabel) {
      continue;
    }
    ++interiorEdges;
    EXPECT_EQ(0, label);
  }
  EXPECT_EQ(1, interiorEdges);
  EXPECT_TRUE(snapshots.crossField.matchingComputed);
  EXPECT_TRUE(snapshots.crossField.exactFaceRepresentativesComputed);
  EXPECT_EQ(imported.field.exactFaceRepresentatives,
            snapshots.crossField.exactFaceRepresentatives);
}

// A caller's result without exact representatives gets the representatives the strict import
// verified for it, the same ones the raw route publishes for the same field.
TEST(SurfaceCellsPhase10, CallerResultWithoutRepresentativesPublishesVerifiedRepresentatives) {
  const auto caller = planar_square_finalized_field();
  ASSERT_FALSE(caller.exactFaceRepresentativesComputed);
  const auto result = directional::pipeline::remesh_from_cross_field_result(
      planar_square_vertices(), planar_square_faces(), caller,
      planar_square_strict_options());
  const auto raw = directional::pipeline::remesh_from_raw_cross_field(
      planar_square_vertices(), planar_square_faces(), planar_square_raw_field(),
      planar_square_strict_options());

  ASSERT_TRUE(result.is_produced());
  ASSERT_TRUE(raw.is_produced());
  const auto &published = result.surfaceCellContext.productSnapshots.crossField;
  EXPECT_TRUE(published.exactFaceRepresentativesComputed);
  EXPECT_EQ(2U, published.exactFaceRepresentatives.size());
  EXPECT_EQ(raw.surfaceCellContext.productSnapshots.crossField.exactFaceRepresentatives,
            published.exactFaceRepresentatives);
}

// A caller's hand-set representative that is exactly zero is refused at its face by the strict
// import before tracing starts.
TEST(SurfaceCellsPhase10, CallerResultWithZeroRepresentativeIsRefusedAtItsFace) {
  auto caller = planar_square_finalized_field();
  caller.exactFaceRepresentativesComputed = true;
  caller.exactFaceRepresentatives = {
      {ENumber(1.0), ENumber(0.0), ENumber(0.0)}, {ENumber(0.0), ENumber(0.0), ENumber(0.0)}};
  const auto result = directional::pipeline::remesh_from_cross_field_result(
      planar_square_vertices(), planar_square_faces(), caller, planar_square_strict_options());

  ASSERT_TRUE(result.is_rejected());
  ASSERT_NE(result.rejection(), nullptr);
  EXPECT_EQ(directional::pipeline::SurfaceCellFailureCode::ExactCrossFieldRefused,
            result.rejection()->surfaceCellFailure);
  EXPECT_EQ("cross-field-import", result.rejection()->stage);
  EXPECT_EQ("strict-import RepresentativeRefused face 1",
            result.diagnostics.terminalFailureDetailCode);
}

// A hand-set representative with a normal component is refused at its face the same way.
TEST(SurfaceCellsPhase10, CallerResultWithNonTangentRepresentativeIsRefusedAtItsFace) {
  auto caller = planar_square_finalized_field();
  caller.exactFaceRepresentativesComputed = true;
  caller.exactFaceRepresentatives = {
      {ENumber(0.0), ENumber(0.0), ENumber(1.0)}, {ENumber(1.0), ENumber(0.0), ENumber(0.0)}};
  const auto result = directional::pipeline::remesh_from_cross_field_result(
      planar_square_vertices(), planar_square_faces(), caller, planar_square_strict_options());

  ASSERT_TRUE(result.is_rejected());
  ASSERT_NE(result.rejection(), nullptr);
  EXPECT_EQ(directional::pipeline::SurfaceCellFailureCode::ExactCrossFieldRefused,
            result.rejection()->surfaceCellFailure);
  EXPECT_EQ("cross-field-import", result.rejection()->stage);
  EXPECT_EQ("strict-import RepresentativeRefused face 0",
            result.diagnostics.terminalFailureDetailCode);
}

// Face 1 rays sit exactly 45 degrees from face 0's rays, so the floating principal matching
// breaks the tie by candidate index (matching 0). The strict import resolves the same tie by
// the exact positive-turn rule, label 1 relative to the forward face, which is matching 3
// relative to EF(edge, 0). The downstream matching must carry the exact label.
TEST(SurfaceCellsPhase10, RawRouteExactTieMatchingFollowsStrictImportNotFloatingPrincipalMatching) {
  Eigen::MatrixXd raw = planar_square_raw_field();
  raw.row(1) << 1.0, 1.0, 0.0, -1.0, 1.0, 0.0, -1.0, -1.0, 0.0, 1.0, -1.0, 0.0;
  directional::TriMesh mesh;
  mesh.set_mesh(planar_square_vertices(), planar_square_faces());
  Eigen::Index interior = -1;
  for (Eigen::Index e = 0; e < mesh.EF.rows(); ++e) {
    if (mesh.EF(e, 1) >= 0) {
      interior = e;
    }
  }
  ASSERT_GE(interior, 0);
  const auto floating =
      directional::pipeline::finalize_surface_cell_raw_cross_field(mesh, raw);
  ASSERT_EQ(0, floating.matching(interior));

  const auto result = directional::pipeline::remesh_from_raw_cross_field(
      planar_square_vertices(), planar_square_faces(), raw,
      planar_square_strict_options());

  // The fixture is refused later, at tracing; the stage products before it are checked.
  EXPECT_NE("cross-field-import", result.diagnostics.terminalFailureStage);
  const auto &snapshots = result.surfaceCellContext.productSnapshots;
  ASSERT_TRUE(snapshots.crossFieldImport);
  EXPECT_EQ(1, snapshots.crossFieldImport->records.edgeLabels[interior]);
  EXPECT_EQ(mesh.EF(interior, 1),
            snapshots.crossFieldImport->records.edgeLabelForwardFaces[interior]);
  EXPECT_EQ(3, snapshots.crossField.matching(interior));
}

// A caller's matching that contradicts the exact sweep is refused at the named edge.
TEST(SurfaceCellsPhase10, CrossFieldResultRefusesContradictingMatchingAtItsEdge) {
  directional::TriMesh mesh;
  mesh.set_mesh(planar_square_vertices(), planar_square_faces());
  directional::fields::CrossFieldResult field = planar_square_finalized_field();
  ASSERT_TRUE(field.matchingComputed);
  Eigen::Index interior = -1;
  for (Eigen::Index e = 0; e < field.matching.size(); ++e) {
    if (mesh.EF(e, 1) >= 0) {
      interior = e;
      break;
    }
  }
  ASSERT_GE(interior, 0);
  // Change the label and its transition together, so the result stays self-consistent.
  const int contradicting = (field.matching(interior) + 2) % 4;
  field.matching(interior) = contradicting;
  for (auto &transition : field.edgeTransitions) {
    if (transition.sourceEdge == interior) {
      transition.matching = contradicting;
    }
  }

  const auto result = directional::pipeline::remesh_from_cross_field_result(
      planar_square_vertices(), planar_square_faces(), field,
      planar_square_strict_options());

  EXPECT_FALSE(result.is_produced());
  EXPECT_EQ("ExactCrossFieldRefused", result.diagnostics.terminalFailureCode);
  EXPECT_EQ("cross-field-import", result.diagnostics.terminalFailureStage);
  EXPECT_EQ("strict-import InvalidRecords/PrescribedMatchingMismatch edge " +
                std::to_string(interior),
            result.diagnostics.terminalFailureDetailCode);
}

// A hand-set representative that leaves its face's plane is refused at that face.
TEST(SurfaceCellsPhase10, CrossFieldResultRefusesHandSetNonTangentRepresentativeAtItsFace) {
  directional::fields::CrossFieldResult field = planar_square_finalized_field();
  field.exactFaceRepresentatives = {
      std::array<ENumber, 3>{exact_number("1"), exact_number("0"), exact_number("0")},
      std::array<ENumber, 3>{exact_number("0"), exact_number("0"), exact_number("1")}};
  field.exactFaceRepresentativesComputed = true;

  const auto result = directional::pipeline::remesh_from_cross_field_result(
      planar_square_vertices(), planar_square_faces(), field,
      planar_square_strict_options());

  EXPECT_FALSE(result.is_produced());
  EXPECT_EQ("ExactCrossFieldRefused", result.diagnostics.terminalFailureCode);
  EXPECT_EQ("cross-field-import", result.diagnostics.terminalFailureStage);
  EXPECT_EQ("strict-import RepresentativeRefused face 1",
            result.diagnostics.terminalFailureDetailCode);
}

// A cross field without matching is refused by validation before any import runs.
TEST(SurfaceCellsPhase10, CrossFieldResultWithoutMatchingIsRefusedBeforeImport) {
  directional::fields::CrossFieldResult field = planar_square_finalized_field();
  field.matchingComputed = false;

  const auto result = directional::pipeline::remesh_from_cross_field_result(
      planar_square_vertices(), planar_square_faces(), field,
      planar_square_strict_options());

  EXPECT_FALSE(result.is_produced());
  EXPECT_EQ("MissingMatching", result.diagnostics.terminalFailureCode);
  EXPECT_EQ("cross-field-validation", result.diagnostics.terminalFailureStage);
  EXPECT_FALSE(result.surfaceCellContext.productSnapshots.crossFieldImport);
}

// The mesh-only exact chain already holds its exact field, so the pipeline records no import.
TEST(SurfaceCellsPhase10, MeshOnlyExactChainDoesNotImportCrossFieldAgain) {
  const auto result = directional::pipeline::remesh_from_mesh(
      planar_square_vertices(), planar_square_faces(), planar_square_strict_options());

  const auto &snapshots = result.surfaceCellContext.productSnapshots;
  ASSERT_TRUE(snapshots.hasCrossField);
  EXPECT_TRUE(snapshots.crossField.exactFaceRepresentativesComputed);
  EXPECT_FALSE(snapshots.crossFieldImport);
}

// Flow-rep arcs copy the exact endpoints of the proposal segments they are
// built from, in the segment's own orientation. The first cell of the exact
// phase front is published as one accepted proposal for these checks.
namespace {

directional::geometry::SurfaceCellNetwork
network_with_first_phase_cell_as_proposal(
    const directional::TriMesh &mesh,
    const std::array<std::vector<directional::geometry::SurfaceTraceSegment>, 4>
        &boundaryPaths) {
  directional::geometry::SurfaceCellNetwork network =
      build_unit_grid_network(mesh, true);
  network.proposals.clear();
  directional::geometry::SurfaceCellProposal proposal;
  proposal.accepted = true;
  proposal.boundaryPaths = boundaryPaths;
  network.proposals.push_back(proposal);
  return network;
}

} // namespace

TEST(UniformPhaseExactLocation, FlowRepArcsCarryTheExactEndpointsOfTheirSegments) {
  const directional::TriMesh mesh = make_unit_grid_mesh(Eigen::Vector3d::Zero());
  const auto source = build_unit_grid_network(mesh, true);
  ASSERT_TRUE(source.phaseFront.is_produced());
  const auto &cells = source.phaseFront.product().cells();
  ASSERT_FALSE(cells.empty());
  const auto &paths = cells.front().boundaryPaths;
  const auto network = network_with_first_phase_cell_as_proposal(mesh, paths);
  const auto arcs = directional::geometry::build_flow_rep_arcs_from_network(
      mesh.V, mesh.F, network);
  std::size_t checked = 0;
  for (const auto &arc : arcs) {
    ASSERT_EQ(arc.proposalId, 0);
    const auto &segment = paths[static_cast<std::size_t>(arc.proposalSide)]
        [static_cast<std::size_t>(arc.proposalBoundarySegment)];
    ASSERT_TRUE(segment.startExactPoint.has_value());
    ASSERT_TRUE(segment.endExactPoint.has_value());
    ASSERT_TRUE(segment.startExactBarycentric.has_value());
    ASSERT_TRUE(segment.endExactBarycentric.has_value());
    EXPECT_TRUE(arc.startExactPoint == segment.startExactPoint);
    EXPECT_TRUE(arc.endExactPoint == segment.endExactPoint);
    EXPECT_TRUE(arc.startExactBarycentric == segment.startExactBarycentric);
    EXPECT_TRUE(arc.endExactBarycentric == segment.endExactBarycentric);
    ++checked;
  }
  EXPECT_GT(checked, 0U);
}

TEST(UniformPhaseExactLocation, ReversedFlowRepArcsCarryTheExactEndpointsOfTheReversedSegment) {
  const directional::TriMesh mesh = make_unit_grid_mesh(Eigen::Vector3d::Zero());
  const auto source = build_unit_grid_network(mesh, true);
  ASSERT_TRUE(source.phaseFront.is_produced());
  const auto &cells = source.phaseFront.product().cells();
  ASSERT_FALSE(cells.empty());
  std::array<std::vector<directional::geometry::SurfaceTraceSegment>, 4> reversed;
  for (std::size_t side = 0; side < 4; ++side) {
    const auto &path = cells.front().boundaryPaths[side];
    for (auto segment = path.rbegin(); segment != path.rend(); ++segment) {
      reversed[side].push_back(
          directional::geometry::surface_cell_tracing_detail::reversed_trace_segment(
              *segment));
    }
  }
  const auto network = network_with_first_phase_cell_as_proposal(mesh, reversed);
  const auto arcs = directional::geometry::build_flow_rep_arcs_from_network(
      mesh.V, mesh.F, network);
  std::size_t checked = 0;
  for (const auto &arc : arcs) {
    const auto &segment = reversed[static_cast<std::size_t>(arc.proposalSide)]
        [static_cast<std::size_t>(arc.proposalBoundarySegment)];
    ASSERT_TRUE(segment.startExactPoint.has_value());
    ASSERT_TRUE(segment.startExactBarycentric.has_value());
    ASSERT_TRUE(segment.endExactBarycentric.has_value());
    EXPECT_TRUE(arc.startExactPoint == segment.startExactPoint);
    EXPECT_TRUE(arc.endExactPoint == segment.endExactPoint);
    EXPECT_TRUE(arc.startExactBarycentric == segment.startExactBarycentric);
    EXPECT_TRUE(arc.endExactBarycentric == segment.endExactBarycentric);
    ++checked;
  }
  EXPECT_GT(checked, 0U);
}

TEST(UniformPhaseExactLocation, FloatingOnlyFlowRepArcsHaveNoExactEndpoints) {
  const directional::TriMesh mesh = make_unit_grid_mesh(Eigen::Vector3d::Zero());
  const auto source = build_unit_grid_network(mesh, true);
  ASSERT_TRUE(source.phaseFront.is_produced());
  const auto &cells = source.phaseFront.product().cells();
  ASSERT_FALSE(cells.empty());
  std::array<std::vector<directional::geometry::SurfaceTraceSegment>, 4> floating =
      cells.front().boundaryPaths;
  for (auto &path : floating) {
    for (auto &segment : path) {
      segment.startExactPoint.reset();
      segment.endExactPoint.reset();
      segment.startExactBarycentric.reset();
      segment.endExactBarycentric.reset();
    }
  }
  const auto network = network_with_first_phase_cell_as_proposal(mesh, floating);
  const auto arcs = directional::geometry::build_flow_rep_arcs_from_network(
      mesh.V, mesh.F, network);
  ASSERT_FALSE(arcs.empty());
  for (const auto &arc : arcs) {
    EXPECT_FALSE(arc.startExactPoint.has_value());
    EXPECT_FALSE(arc.endExactPoint.has_value());
    EXPECT_FALSE(arc.startExactBarycentric.has_value());
    EXPECT_FALSE(arc.endExactBarycentric.has_value());
  }
}

TEST(UniformPhaseExactLocation, MovedFlowRepEndpointsDoNotKeepExactCarriers) {
  const directional::TriMesh mesh = make_unit_grid_mesh(Eigen::Vector3d::Zero());
  const auto source = build_unit_grid_network(mesh, true);
  ASSERT_TRUE(source.phaseFront.is_produced());
  const auto &cells = source.phaseFront.product().cells();
  ASSERT_FALSE(cells.empty());
  const auto &arcSource = cells.front().boundaryPaths[0];
  ASSERT_FALSE(arcSource.empty());
  directional::geometry::FlowRepArc arc;
  arc.startExactPoint = arcSource.front().startExactPoint;
  arc.endExactPoint = arcSource.front().endExactPoint;
  arc.startExactBarycentric = arcSource.front().startExactBarycentric;
  arc.endExactBarycentric = arcSource.front().endExactBarycentric;
  ASSERT_TRUE(arc.startExactPoint.has_value());
  ASSERT_TRUE(arc.endExactPoint.has_value());
  ASSERT_TRUE(arc.startExactBarycentric.has_value());
  ASSERT_TRUE(arc.endExactBarycentric.has_value());
  const directional::geometry::FlowRepArc projected =
      directional::geometry::flow_rep_detail::predicate_arc(arc);
  EXPECT_FALSE(projected.startExactPoint.has_value());
  EXPECT_FALSE(projected.endExactPoint.has_value());
  EXPECT_FALSE(projected.startExactBarycentric.has_value());
  EXPECT_FALSE(projected.endExactBarycentric.has_value());
}

// Each endpoint's exact barycentric, in the corner order of its face, sums to
// one exactly, rounds to the published binary64 barycentric of its exact point,
// and is an exact unit vector when the point is a source vertex.
void expect_exact_local_barycentric(
    const directional::authority::ExactSourcePoint &point,
    const std::array<directional::authority::FieldExactRational, 3> &exact,
    const Eigen::RowVector3d &published,
    const std::array<std::size_t, 3> &vertices) {
  using directional::authority::FieldExactRational;
  using directional::authority::SourceVertexId;
  const FieldExactRational zero = FieldExactRational::from_integer(0);
  const FieldExactRational one = FieldExactRational::from_integer(1);
  const auto expected = nearest_binary64_face_barycentric(point, vertices);
  EXPECT_TRUE(one - exact[0] - exact[1] - exact[2] == zero);
  for (std::size_t c = 0; c < 3; ++c) {
    EXPECT_EQ(exact[c].nearest_binary64(), published[static_cast<int>(c)]);
    EXPECT_EQ(exact[c].nearest_binary64(), expected[c]);
  }
  if (const auto *vertex = std::get_if<SourceVertexId>(&point)) {
    for (std::size_t c = 0; c < 3; ++c) {
      EXPECT_TRUE(exact[c] == (vertex->index() == vertices[c] ? one : zero));
    }
  }
}

TEST(UniformPhaseExactLocation, SegmentEndpointsCarryExactLocalBarycentrics) {
  const directional::TriMesh mesh = make_unit_grid_mesh(Eigen::Vector3d::Zero());
  const auto network = build_unit_grid_network(mesh, true);
  ASSERT_TRUE(network.phaseFront.is_produced());
  std::size_t checked = 0;
  for (const auto &cell : network.phaseFront.product().cells()) {
    for (const auto &path : cell.boundaryPaths) {
      for (const auto &segment : path) {
        ASSERT_TRUE(segment.startExactPoint.has_value());
        ASSERT_TRUE(segment.endExactPoint.has_value());
        ASSERT_TRUE(segment.startExactBarycentric.has_value());
        ASSERT_TRUE(segment.endExactBarycentric.has_value());
        const auto vertices = face_vertex_indices(mesh, segment.face);
        expect_exact_local_barycentric(*segment.startExactPoint,
                                       *segment.startExactBarycentric,
                                       segment.startBarycentric, vertices);
        expect_exact_local_barycentric(*segment.endExactPoint,
                                       *segment.endExactBarycentric,
                                       segment.endBarycentric, vertices);
        ++checked;
      }
    }
  }
  EXPECT_GT(checked, 0U);
}

TEST(PeriodicChartExactSegment, StrictCylinderSideEndpointsCarryExactLocalBarycentrics) {
  const auto meshPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.obj");
  const auto fieldPath = directional::tests::benchmark_fixture_path(
      "milestone-g/cylinder.rawfield");
  directional::TriMesh mesh;
  ASSERT_TRUE(directional::readOBJ(meshPath.string(), mesh));
  const Eigen::MatrixXd rawField = read_rawfield_fixture(fieldPath, mesh.F.rows());
  const auto crossField = directional::pipeline::finalize_surface_cell_raw_cross_field(
      mesh, rawField);
  const Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(mesh.V.rows(), 0.25);
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  options.sourceFaceSheets.assign(static_cast<std::size_t>(mesh.F.rows()), 0);
  const auto network = build_phase10_with_source_atlas(
      mesh, crossField, targetSize, options);
  ASSERT_TRUE(network.phaseFront.is_produced());
  std::size_t checked = 0;
  for (const auto &cell : network.phaseFront.product().cells()) {
    for (const auto &path : cell.boundaryPaths) {
      for (const auto &segment : path) {
        ASSERT_TRUE(segment.startExactPoint.has_value());
        ASSERT_TRUE(segment.endExactPoint.has_value());
        ASSERT_TRUE(segment.startExactBarycentric.has_value());
        ASSERT_TRUE(segment.endExactBarycentric.has_value());
        const auto vertices = face_vertex_indices(mesh, segment.face);
        expect_exact_local_barycentric(*segment.startExactPoint,
                                       *segment.startExactBarycentric,
                                       segment.startBarycentric, vertices);
        expect_exact_local_barycentric(*segment.endExactPoint,
                                       *segment.endExactBarycentric,
                                       segment.endBarycentric, vertices);
        ++checked;
      }
    }
  }
  EXPECT_GT(checked, 0U);
}

TEST(UniformPhaseExactLocation, ReversedTraceSegmentExchangesExactBarycentrics) {
  using directional::authority::FieldExactRational;
  const FieldExactRational zero = FieldExactRational::from_integer(0);
  const FieldExactRational one = FieldExactRational::from_integer(1);
  const std::array<FieldExactRational, 3> first{one, zero, zero};
  const std::array<FieldExactRational, 3> second{zero, one, zero};
  directional::geometry::SurfaceTraceSegment segment;
  segment.startExactBarycentric = first;
  segment.endExactBarycentric = second;
  const auto reversed =
      directional::geometry::surface_cell_tracing_detail::reversed_trace_segment(segment);
  ASSERT_TRUE(reversed.startExactBarycentric.has_value());
  ASSERT_TRUE(reversed.endExactBarycentric.has_value());
  EXPECT_TRUE(*reversed.startExactBarycentric == second);
  EXPECT_TRUE(*reversed.endExactBarycentric == first);
}

// Coincidence within floating-point rounding (docs/DESIGN.md, "Coincidence within rounding").
// Expected values are derived by hand from the chart: binary64(1/3) = 1/3 - 2^-54 / 3, and the
// vertex threshold is 2^-38 times the longest edge (about 4.4e-12 here), far above the offset.
TEST(PeriodicChartExactLocation, NodeWithinRoundingOfVertexPublishesThatVertexAtAnyScale) {
  using namespace periodic_exact_location_fixture;
  struct ScaledNode {
    double scale;
    std::int64_t numerator;
    std::int64_t denominator;
  };
  // Scales are powers of two, so every binary64 chart value scales exactly.
  for (const ScaledNode scaled : {ScaledNode{1.0, 1, 3}, ScaledNode{1024.0, 1024, 3},
                                  ScaledNode{1.0 / 128.0, 1, 384}}) {
    const double third = scaled.scale * (1.0 / 3.0);
    const std::vector<directional::geometry::surface_cell_tracing_detail::PeriodicLocatorTriangle>
        chart{{0, {0, 4, 3},
                {Eigen::Vector2d(0, 0), Eigen::Vector2d(third, 0),
                 Eigen::Vector2d(0, scaled.scale)}},
              {1, {4, 1, 2},
               {Eigen::Vector2d(third, 0), Eigen::Vector2d(scaled.scale, 0),
                Eigen::Vector2d(scaled.scale, scaled.scale)}},
              {2, {4, 2, 3},
               {Eigen::Vector2d(third, 0), Eigen::Vector2d(scaled.scale, scaled.scale),
                Eigen::Vector2d(0, scaled.scale)}}};
    std::size_t selected = 99;
    SurfaceTracePoint point;
    // The node is V + scale/(3 * 2^54), inside the threshold of V, so it publishes on V. V is
    // corner 1 of triangle 0, the least sorted key among the triangles that contain V.
    EXPECT_EQ(SurfacePhaseFrontFailureReason::None,
              directional::geometry::surface_cell_tracing_detail::locate_periodic_chart_node(
                  chart, false, exact_node(scaled.numerator, scaled.denominator, 0, 1), 5,
                  selected, point))
        << "scale " << scaled.scale;
    EXPECT_EQ(0U, selected);
    EXPECT_EQ(0, point.face);
    EXPECT_EQ(0.0, point.barycentric(0));
    EXPECT_EQ(1.0, point.barycentric(1));
    EXPECT_EQ(0.0, point.barycentric(2));
    ASSERT_TRUE(point.exactPoint.has_value());
    const auto *vertex =
        std::get_if<directional::authority::SourceVertexId>(&*point.exactPoint);
    ASSERT_NE(nullptr, vertex);
    EXPECT_EQ(4U, vertex->index());
  }
}

// The same chart with the node 2^-28 to the right of V. The vertex threshold is about 4.4e-12, so
// the node is about 850 thresholds from V and keeps its exact position on the bottom edge V-B,
// inside triangle 1 only.
TEST(PeriodicChartExactLocation, NodeBeyondCoincidenceThresholdKeepsItsEdgePosition) {
  using namespace periodic_exact_location_fixture;
  const double third = 1.0 / 3.0;
  const std::vector<directional::geometry::surface_cell_tracing_detail::PeriodicLocatorTriangle>
      chart{{0, {0, 4, 3}, {Eigen::Vector2d(0, 0), Eigen::Vector2d(third, 0), Eigen::Vector2d(0, 1)}},
            {1, {4, 1, 2}, {Eigen::Vector2d(third, 0), Eigen::Vector2d(1, 0), Eigen::Vector2d(1, 1)}},
            {2, {4, 2, 3}, {Eigen::Vector2d(third, 0), Eigen::Vector2d(1, 1), Eigen::Vector2d(0, 1)}}};
  const std::array<directional::authority::FieldExactRational, 2> node{
      directional::authority::FieldExactRational::from_double_exact(third).value() +
          directional::authority::FieldExactRational::from_ratio(1, std::int64_t{1} << 28).value(),
      directional::authority::FieldExactRational::from_integer(0)};
  std::size_t selected = 99;
  SurfaceTracePoint point;
  EXPECT_EQ(SurfacePhaseFrontFailureReason::None,
            directional::geometry::surface_cell_tracing_detail::locate_periodic_chart_node(
                chart, false, node, 5, selected, point));
  EXPECT_EQ(1U, selected);
  EXPECT_EQ(1, point.face);
  // Weights of the node in triangle 1 (V, B, C): t on B with t = 3 * 2^26 / (2^55 + 1), about
  // 3 * 2^-29, and 1 - t on V; the weight on C is exactly zero.
  EXPECT_NEAR(3.0 * std::ldexp(1.0, -29), point.barycentric(1), 1.0e-20);
  EXPECT_NEAR(1.0 - 3.0 * std::ldexp(1.0, -29), point.barycentric(0), 1.0e-15);
  EXPECT_EQ(0.0, point.barycentric(2));
}

// The triangle with legs 2^971 puts the node (1,1) about 2^-971 of its size from vertex (0,0), far
// inside that vertex's threshold, so the node publishes on the vertex: barycentric (1,0,0).
TEST(BoundedDiskChartLocate, NodeWithinRoundingOfVertexPublishesThatVertex) {
  const std::vector<BoundedDiskLocatorTriangle> below = {
      {0, {0, 1, 2}, {bounded_disk_point(0.0, 0.0),
                      bounded_disk_point(std::ldexp(1.0, 971), 0.0),
                      bounded_disk_point(0.0, std::ldexp(1.0, 971))}}};
  directional::geometry::SurfaceTracePoint point;
  ASSERT_EQ(locate_in_chart(below, bounded_disk_point(1.0, 1.0), point),
            BoundedDiskLocation::Located);
  EXPECT_EQ(point.barycentric(0), 1.0);
  EXPECT_EQ(point.barycentric(1), 0.0);
  EXPECT_EQ(point.barycentric(2), 0.0);
  ASSERT_TRUE(point.exactPoint.has_value());
  EXPECT_EQ(*point.exactPoint,
            directional::authority::ExactSourcePoint(source_vertex(0)));
}

// The unit triangle with the node 2^-28 from vertex (0,0) along the bottom edge. The vertex
// threshold is 2^-38 sqrt(2), so the node is about 720 thresholds away and keeps its exact edge
// position, with weights (1 - 2^-28, 2^-28, 0), all exactly representable in binary64.
TEST(BoundedDiskChartLocate, NodeBeyondCoincidenceThresholdKeepsItsEdgePosition) {
  const std::vector<BoundedDiskLocatorTriangle> unit = {
      {0, {0, 1, 2}, {bounded_disk_point(0.0, 0.0), bounded_disk_point(1.0, 0.0),
                      bounded_disk_point(0.0, 1.0)}}};
  directional::geometry::SurfaceTracePoint point;
  const double offset = std::ldexp(1.0, -28);
  ASSERT_EQ(locate_in_chart(unit, bounded_disk_point(offset, 0.0), point),
            BoundedDiskLocation::Located);
  EXPECT_EQ(point.barycentric(0), 1.0 - offset);
  EXPECT_EQ(point.barycentric(1), offset);
  EXPECT_EQ(point.barycentric(2), 0.0);
}

// A thin triangle (0,0), (1,0), (0,1e6). Its smallest altitude is 1 (to the hypotenuse) and its
// longest edge is about 1e6, so the rounding term 2^-38 * 1e6 (about 3.6e-6) exceeds the cap
// 2^-20 * 1 (about 9.5e-7). A node 2^-19 (about 1.9e-6) from the long leg lies between the two:
// it keeps its exact position with weights (1/2 - 2^-19, 2^-19, 1/2), where without the cap it
// would snap onto the leg with weights (1/2, 0, 1/2). A node 2^-24 from the leg is inside the cap
// and snaps onto the leg.
TEST(BoundedDiskChartLocate, ThinTriangleCapKeepsNodeBetweenCapAndRoundingTermExact) {
  const std::vector<BoundedDiskLocatorTriangle> thin = {
      {0, {0, 1, 2}, {bounded_disk_point(0.0, 0.0), bounded_disk_point(1.0, 0.0),
                      bounded_disk_point(0.0, 1.0e6)}}};
  directional::geometry::SurfaceTracePoint point;
  ASSERT_EQ(locate_in_chart(thin, bounded_disk_point(std::ldexp(1.0, -19), 5.0e5), point),
            BoundedDiskLocation::Located);
  EXPECT_EQ(point.barycentric(0), 0.5 - std::ldexp(1.0, -19));
  EXPECT_EQ(point.barycentric(1), std::ldexp(1.0, -19));
  EXPECT_EQ(point.barycentric(2), 0.5);
  ASSERT_EQ(locate_in_chart(thin, bounded_disk_point(std::ldexp(1.0, -24), 5.0e5), point),
            BoundedDiskLocation::Located);
  EXPECT_EQ(point.barycentric(0), 0.5);
  EXPECT_EQ(point.barycentric(1), 0.0);
  EXPECT_EQ(point.barycentric(2), 0.5);
}

namespace {

struct TubeMesh {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
};

// Open tube over a closed ring of wall corners, one ring of vertices per row.
// Faces are wound so that their normals point out of the tube.
TubeMesh make_ring_tube(const std::vector<Eigen::Vector2d> &ring,
                        const int rows, const double height) {
  const int sides = static_cast<int>(ring.size());
  TubeMesh mesh;
  mesh.vertices.resize(sides * (rows + 1), 3);
  for (int row = 0; row <= rows; ++row) {
    for (int side = 0; side < sides; ++side) {
      mesh.vertices.row(row * sides + side) << ring[side].x(), ring[side].y(),
          height * row / rows;
    }
  }
  mesh.faces.resize(2 * sides * rows, 3);
  int face = 0;
  for (int row = 0; row < rows; ++row) {
    for (int side = 0; side < sides; ++side) {
      const int a = row * sides + side;
      const int b = row * sides + (side + 1) % sides;
      const int c = (row + 1) * sides + (side + 1) % sides;
      const int d = (row + 1) * sides + side;
      mesh.faces.row(face++) << a, b, c;
      mesh.faces.row(face++) << a, c, d;
    }
  }
  return mesh;
}

} // namespace

TEST(SurfaceSourceClassifier, CoarseRoundTubeStaysOneSheetUnderRigidMotionAndScale) {
  // Eight wall columns and three rows around a unit circle, the cyl_8x3
  // shape. Opposite walls are one tube surface, not two sheets, so the whole
  // tube is one local sheet wherever it is placed and however large it is.
  std::vector<Eigen::Vector2d> ring;
  for (int side = 0; side < 8; ++side) {
    const double angle = 2.0 * std::numbers::pi * side / 8.0;
    ring.emplace_back(std::cos(angle), std::sin(angle));
  }
  TubeMesh mesh = make_ring_tube(ring, 3, 1.0);
  const double cz = std::cos(0.7);
  const double sz = std::sin(0.7);
  const double cx = std::cos(0.4);
  const double sx = std::sin(0.4);
  Eigen::Matrix3d turnZ;
  turnZ << cz, -sz, 0.0, sz, cz, 0.0, 0.0, 0.0, 1.0;
  Eigen::Matrix3d turnX;
  turnX << 1.0, 0.0, 0.0, 0.0, cx, -sx, 0.0, sx, cx;
  mesh.vertices = (mesh.vertices * (turnZ * turnX).transpose()) * 1000.0;
  mesh.vertices.rowwise() += Eigen::RowVector3d(5.0, -3.0, 2.0);

  const directional::geometry::SourceSurfaceLabels labels =
      directional::geometry::surface_cell_tracing_detail::
          classify_source_surface_labels(mesh.vertices, mesh.faces);

  ASSERT_EQ(mesh.faces.rows(), labels.localSheetByFace.size());
  for (std::size_t face = 0; face < labels.localSheetByFace.size(); ++face) {
    EXPECT_EQ(labels.localSheetByFace[0], labels.localSheetByFace[face])
        << "face " << face;
  }
}

TEST(SurfaceSourceClassifier, FlattenedTubeWallsStaySeparateSheets) {
  // A tube 3 wide and 1 thick, three rows high, with each long wall split at
  // its midpoint. Every bottom-wall face is 1 from the top wall. The only
  // surface routes around an end wall cross two right-angle corners, which
  // are sharp bends, so no bottom face and no top face may share a local
  // sheet. Ignoring the corners, the route from a bottom face centroid 0.5
  // from the end is about 2 long for a separation of 1, below pi, so the walls
  // would merge.
  const TubeMesh mesh =
      make_ring_tube({{0.0, 0.0}, {1.5, 0.0}, {3.0, 0.0},
                      {3.0, 1.0}, {1.5, 1.0}, {0.0, 1.0}},
                     3, 1.0);
  const directional::geometry::SourceSurfaceLabels labels =
      directional::geometry::surface_cell_tracing_detail::
          classify_source_surface_labels(mesh.vertices, mesh.faces);
  ASSERT_EQ(mesh.faces.rows(), labels.localSheetByFace.size());

  std::set<int> bottomSheets;
  std::set<int> topSheets;
  int bottomFace = -1;
  int topFace = -1;
  for (int face = 0; face < mesh.faces.rows(); ++face) {
    bool onBottom = true;
    bool onTop = true;
    for (int corner = 0; corner < 3; ++corner) {
      const double y = mesh.vertices(mesh.faces(face, corner), 1);
      onBottom = onBottom && y == 0.0;
      onTop = onTop && y == 1.0;
    }
    if (onBottom) {
      bottomSheets.insert(labels.localSheetByFace[face]);
      bottomFace = face;
    }
    if (onTop) {
      topSheets.insert(labels.localSheetByFace[face]);
      topFace = face;
    }
  }
  ASSERT_GE(bottomFace, 0);
  ASSERT_GE(topFace, 0);
  EXPECT_EQ(labels.componentByFace[bottomFace], labels.componentByFace[topFace]);
  for (const int sheet : bottomSheets) {
    EXPECT_EQ(topSheets.count(sheet), 0u) << "shared sheet " << sheet;
  }
}

// The committed torus is a smooth closed surface (fitted radii R = 1.6 and r =
// 0.55) whose adjacent faces turn by at most 61 degrees, so no bend is sharp
// under the default options. Walls opposed across the tube meet at pi/2 times
// their separation at the antipodes (half a meridian of length pi r over a
// chord of 2 r). No close opposing pair is far apart along the surface: the
// largest geodesic-to-chord ratio over all 1884 such pairs is 1.54, below pi,
// and a replica of the classifier's route is at most 2.09 times the separation
// for each. The default options therefore keep the committed torus in one
// sheet. The earlier three-sheet split of the same mesh was a false positive.
TEST(SurfaceSourceClassifier, DefaultClassificationKeepsCommittedTorusInOneSheet) {
  directional::TriMesh mesh;
  const auto meshPath =
      directional::tests::benchmark_fixture_path("milestone-g/torus.obj");
  ASSERT_TRUE(directional::readOBJ(meshPath.string(), mesh));

  const directional::geometry::SourceSurfaceLabels labels =
      directional::geometry::surface_cell_tracing_detail::
          classify_source_surface_labels(mesh.V, mesh.F);

  ASSERT_EQ(mesh.F.rows(), labels.localSheetByFace.size());
  for (std::size_t face = 0; face < labels.localSheetByFace.size(); ++face) {
    EXPECT_EQ(labels.localSheetByFace[0], labels.localSheetByFace[face])
        << "face " << face << " leaves the sheet of face 0";
  }
}
