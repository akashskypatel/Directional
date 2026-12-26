#include "BenchmarkQuality.h"
#include "TestFixturePaths.h"
#include <directional/io/ReadOBJ.h>
#include <directional/pipeline/RemeshPipeline.h>
#include <directional/geometry/SurfaceMeshOptimizer.h>
#include <directional/validation/MeshValidator.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <limits>
#include <map>
#include <memory>
#include <variant>
#include <numbers>
#include <numeric>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <type_traits>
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

directional::geometry::SourceProjectionChart test_projection_chart(
    const int fieldChart, const int sourceFaceToken) {
  const auto chart = directional::authority::FieldChartId::from_index(
      fieldChart, static_cast<std::size_t>(std::max(fieldChart + 1, 1)));
  const int firstIndex = 3 * sourceFaceToken;
  const std::size_t vertexExtent = static_cast<std::size_t>(
      std::max(firstIndex + 3, 1));
  const auto first = directional::authority::SourceVertexId::from_index(
      firstIndex, vertexExtent);
  const auto second = directional::authority::SourceVertexId::from_index(
      firstIndex + 1, vertexExtent);
  const auto third = directional::authority::SourceVertexId::from_index(
      firstIndex + 2, vertexExtent);
  if (!chart || !first || !second || !third) {
    throw std::runtime_error("Invalid test projection chart.");
  }
  const auto face = directional::authority::SourceFaceTopologyKey::make(
      {first.value(), second.value(), third.value()});
  if (!face) {
    throw std::runtime_error("Invalid test projection chart topology.");
  }
  return {chart.value(), face.value()};
}


directional::authority::TopologyRegionId test_topology_region_id(
    const int value) {
  const auto id = directional::authority::TopologyRegionId::from_index(
      value, static_cast<std::size_t>(std::max(value + 1, 1)));
  if (!id) throw std::runtime_error("Invalid test topology-region ID.");
  return id.value();
}

directional::authority::IsolationSheetId test_isolation_sheet_id(
    const int value) {
  const auto id = directional::authority::IsolationSheetId::from_index(
      value, static_cast<std::size_t>(std::max(value + 1, 1)));
  if (!id) throw std::runtime_error("Invalid test isolation-sheet ID.");
  return id.value();
}

directional::authority::SourceEdgeTopologyKey test_source_edge_topology(
    const int firstVertex, const int secondVertex,
    const std::size_t vertexExtent) {
  const auto topology = directional::authority::SourceEdgeTopologyKey::from_indices(
      firstVertex, secondVertex, vertexExtent);
  if (!topology) throw std::runtime_error("Invalid test source-edge topology.");
  return topology.value();
}

directional::authority::SourceEdgeTopologyKey test_source_edge_topology(
    const int firstVertex, const int secondVertex) {
  return test_source_edge_topology(
      firstVertex, secondVertex, static_cast<std::size_t>(
          std::max({firstVertex + 1, secondVertex + 1, 1})));
}

directional::authority::SourceSupport test_source_vertex_support(
    const int value) {
  const auto id = directional::authority::SourceVertexId::from_index(
      value, static_cast<std::size_t>(std::max(value + 1, 1)));
  if (!id) throw std::runtime_error("Invalid test source-vertex support.");
  return directional::authority::SourceVertexSupport{id.value()};
}

using directional::geometry::SurfaceCellNetwork;
using directional::geometry::SurfaceCellProducerDisposition;
using directional::geometry::SurfaceFrontBoundaryKind;
using directional::geometry::SurfacePhaseFrontResult;
using directional::pipeline::AuthoritativePhaseFrontMeshResult;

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

directional::authority::CanonicalRoute boundary_route_from_topology(
    const directional::authority::SourceEdgeTopologyKey &topology) {
  return directional::authority::CanonicalRoute::from_observed_steps({
      directional::authority::TransitionStep::boundary(
          topology, directional::authority::GridAutomorphism::identity(),
          directional::authority::Orientation::Forward)
          .value()});
}

directional::authority::CanonicalRoute test_interior_route(
    const int firstVertex, const int secondVertex, const int transitionId,
    const std::size_t vertexExtent = 64,
    const std::size_t transitionExtent = 64) {
  const auto first = directional::authority::SourceVertexId::from_index(
      firstVertex, vertexExtent);
  const auto second = directional::authority::SourceVertexId::from_index(
      secondVertex, vertexExtent);
  const auto transition = directional::authority::InteriorTransitionId::from_index(
      transitionId, transitionExtent);
  if (!first || !second || !transition) {
    throw std::runtime_error("Invalid test interior-route authority.");
  }
  const auto topology = directional::authority::SourceEdgeTopologyKey::make(
      first.value(), second.value());
  if (!topology) throw std::runtime_error("Degenerate test route topology.");
  const auto step = directional::authority::TransitionStep::interior(
      topology.value(), transition.value(),
      directional::authority::GridAutomorphism::identity(),
      directional::authority::Orientation::Forward);
  if (!step) throw std::runtime_error("Invalid test interior-route step.");
  return directional::authority::CanonicalRoute::from_observed_steps(
      {step.value()});
}

std::vector<directional::authority::PeriodicCarrierStepIdentity>
independent_periodic_route_carrier(
    const directional::authority::CanonicalRoute &route) {
  std::vector<directional::authority::PeriodicCarrierStepIdentity> carrier;
  carrier.reserve(route.steps().size());
  for (const auto &step : route.oriented_steps()) {
    carrier.push_back({
        step.kind() == directional::authority::TransitionStepKind::Boundary
            ? directional::authority::PeriodicCarrierStepKind::Boundary
            : directional::authority::PeriodicCarrierStepKind::Interior,
        step.topology(), step.interior()});
  }
  return carrier;
}

std::pair<
    std::vector<directional::authority::PeriodicCarrierStepIdentity>,
    std::vector<directional::authority::PeriodicCarrierStepIdentity>>
independent_periodic_carrier_identity(
    const directional::authority::CanonicalRoute &route,
    const directional::authority::CanonicalRoute &cutRoute) {
  auto generator = independent_periodic_route_carrier(route);
  auto cut = independent_periodic_route_carrier(cutRoute);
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

std::optional<directional::authority::PeriodicRelationId>
independent_periodic_relation_id(
    const directional::authority::TopologyRegionId region,
    const directional::authority::CanonicalRoute &route,
    const directional::authority::CanonicalRoute &cutRoute) {
  auto [generator, cut] =
      independent_periodic_carrier_identity(route, cutRoute);
  return directional::authority::PeriodicRelationId::from_carriers(
      region, std::move(generator), std::move(cut));
}

directional::authority::GridAutomorphism independent_route_transport(
    const directional::authority::CanonicalRoute &route) {
  auto transport = directional::authority::GridAutomorphism::identity();
  for (const auto &step : route.oriented_steps()) {
    transport = directional::authority::checked_compose(step.transport(), transport).value();
  }
  return transport;
}

directional::authority::CanonicalRoute
tamper_route_transport_preserving_carrier(
    const directional::authority::CanonicalRoute &route) {
  auto steps = route.oriented_steps();
  if (steps.empty()) {
    throw std::runtime_error("Cannot tamper an empty periodic route.");
  }
  const auto &original = steps.front();
  auto transport = original.transport();
  ++transport.shift.x;
  if (original.kind() == directional::authority::TransitionStepKind::Boundary) {
    steps.front() = directional::authority::TransitionStep::boundary(
        original.topology(), transport, original.orientation())
        .value();
  } else {
    const auto replacement = directional::authority::TransitionStep::interior(
        original.topology(), original.interior(), transport,
        original.orientation());
    if (!replacement) {
      throw std::runtime_error("Failed to tamper periodic interior route.");
    }
    steps.front() = replacement.value();
  }
  return directional::authority::CanonicalRoute::from_observed_steps(
      std::move(steps));
}

Eigen::MatrixXd constant_xy_field(Eigen::Index faceCount);

struct DirectPeriodicOwnerFixture {
  directional::geometry::SurfacePhaseFrontProduct product;
  Eigen::MatrixXi sourceFaces;
  std::size_t sourceVertexCount;
  directional::authority::FieldTransportAtlas sourceAtlas;
};

DirectPeriodicOwnerFixture
direct_periodic_owner_fixture() {
  const auto projection = test_projection_chart(0, 0);
  const auto component = directional::authority::SourceComponentId::from_index(0, 1);
  const auto sheet = directional::authority::IsolationSheetId::from_index(0, 1);
  const auto regionId = directional::authority::TopologyRegionId::from_index(0, 1);
  if (!component || !sheet || !regionId) {
    throw std::runtime_error("Invalid direct periodic-owner source IDs.");
  }

  const auto &vertices = projection.face.vertices();
  const auto edge01 = directional::authority::SourceEdgeTopologyKey::make(
      vertices[0], vertices[1]);
  const auto edge12 = directional::authority::SourceEdgeTopologyKey::make(
      vertices[1], vertices[2]);
  const auto fourth = directional::authority::SourceVertexId::from_index(3, 4);
  if (!fourth) throw std::runtime_error("Invalid direct periodic-owner vertex.");
  const auto secondFace = directional::authority::SourceFaceTopologyKey::make(
      {vertices[0], vertices[2], fourth.value()});
  const auto edge23 = directional::authority::SourceEdgeTopologyKey::make(
      vertices[2], fourth.value());
  const auto edge30 = directional::authority::SourceEdgeTopologyKey::make(
      fourth.value(), vertices[0]);
  if (!edge01 || !edge12 || !edge23 || !edge30 || !secondFace) {
    throw std::runtime_error("Invalid direct periodic-owner boundary topology.");
  }

  // Two consistently oriented triangles share the internal diagonal (0,2).
  // The region boundary contains only the four exterior edges.
  std::vector<directional::authority::SourceEdgeTopologyKey>
      boundaryTopology = {edge01.value(), edge12.value(),
                          edge23.value(), edge30.value()};
  std::sort(boundaryTopology.begin(), boundaryTopology.end());
  boundaryTopology.erase(
      std::unique(boundaryTopology.begin(), boundaryTopology.end()),
      boundaryTopology.end());
  if (boundaryTopology.size() != 4U) {
    throw std::runtime_error(
        "Direct periodic-owner boundary topology is not three distinct edges.");
  }

  auto region = directional::geometry::SurfaceTopologyRegion::make(
      regionId.value(), component.value(),
      {{projection.face, sheet.value()}, {secondFace.value(), sheet.value()}},
      boundaryTopology, {}, 1, 1);
  if (!region.has_value()) {
    throw std::runtime_error("Failed to construct direct periodic-owner region.");
  }
  auto authority = directional::geometry::SourceTopologyRegions::make(
      {projection.face, secondFace.value()},
      {component.value(), component.value()},
      {sheet.value(), sheet.value()}, {std::move(region.value())});
  if (!authority.has_value()) {
    throw std::runtime_error("Failed to construct direct periodic-owner authority.");
  }

  const auto ownerCell = directional::authority::CellId::from_index(0, 1);
  if (!ownerCell) {
    throw std::runtime_error("Invalid direct periodic-owner cell ID.");
  }
  std::vector<directional::geometry::SurfacePhaseFrontCell> cells;
  cells.emplace_back(regionId.value(), ownerCell.value());
  cells.back().orientationValidated = true;

  const std::array<directional::authority::CanonicalRoute, 2> routes = {
      test_interior_route(0, 1, 0), test_interior_route(1, 2, 1)};
  const std::array<directional::authority::CanonicalRoute, 2> cuts = {
      test_interior_route(2, 0, 2), test_interior_route(0, 2, 3)};
  std::vector<directional::geometry::SurfacePeriodicHolonomy> relations;
  std::vector<directional::geometry::SurfaceFrontEdge> edges;
  for (int relationIndex = 0; relationIndex < 2; ++relationIndex) {
    const directional::authority::GridAutomorphism action{
        directional::authority::QuarterTurn{},
        relationIndex == 0 ? directional::authority::LatticeTranslation{4, 0}
                           : directional::authority::LatticeTranslation{0, 5}};
    auto relation = directional::geometry::SurfacePeriodicHolonomy::make(
        regionId.value(), action, routes[static_cast<std::size_t>(relationIndex)],
        cuts[static_cast<std::size_t>(relationIndex)]);
    auto *relationValue =
        std::get_if<directional::geometry::SurfacePeriodicHolonomy>(&relation);
    if (relationValue == nullptr) {
      throw std::runtime_error("Failed to construct direct periodic relation.");
    }
    const auto relationId = relationValue->id();
    relations.push_back(std::move(*relationValue));

    directional::geometry::SurfaceFrontEdge edge(regionId.value(),
                                                  ownerCell.value());
    edge.boundaryKind = SurfaceFrontBoundaryKind::PeriodicCut;
    edge.periodicRelation = relationId;
    edges.push_back(std::move(edge));
  }
  directional::TriMesh sourceMesh;
  Eigen::MatrixXd sourceVertices(4, 3);
  sourceVertices << 0.0, 0.0, 0.0,
                    1.0, 0.0, 0.0,
                    1.0, 1.0, 0.0,
                    0.0, 1.0, 0.0;
  Eigen::MatrixXi sourceFaces(2, 3);
  sourceFaces << 0, 1, 2,
                 0, 2, 3;
  sourceMesh.set_mesh(sourceVertices, sourceFaces);
  const auto sourceField = directional::pipeline::finalize_surface_cell_raw_cross_field(
      sourceMesh, constant_xy_field(2));
  auto sourceAtlas = directional::authority::FieldTransportAtlas::make(
      sourceMesh, authority.value(), {}, sourceField);
  if (!sourceAtlas) throw std::runtime_error("Direct periodic source A3 unavailable.");

  // Fix the local gauge representative from typed source faces, not row order.
  const auto firstRow = authority->row_for_topology(projection.face);
  const auto secondRow = authority->row_for_topology(secondFace.value());
  const auto diagonal = directional::authority::SourceEdgeTopologyKey::make(
      vertices[0], vertices[2]);
  if (!firstRow || !secondRow || !diagonal || *firstRow == *secondRow ||
      authority->face_count() != 2U ||
      authority->region_for_row(*firstRow) != regionId.value() ||
      authority->region_for_row(*secondRow) != regionId.value() ||
      std::find(boundaryTopology.begin(), boundaryTopology.end(),
                diagonal.value()) != boundaryTopology.end() ||
      !sourceAtlas.value().find_adjacency(diagonal.value())) {
    throw std::runtime_error("Invalid direct periodic-owner interior gauge edge.");
  }
  const auto forward = sourceAtlas.value().transition_value(
      diagonal.value(), *firstRow, *secondRow);
  const auto reverse = sourceAtlas.value().transition_value(
      diagonal.value(), *secondRow, *firstRow);
  if (!forward || !reverse ||
      reverse->transport != forward->transport.inverse()) {
    throw std::runtime_error("Invalid direct periodic-owner reciprocal A3 gauge.");
  }
  std::vector<int> faceGauge(authority->face_count(), -1);
  const auto firstGauge = directional::authority::QuarterTurn::from_integer(0);
  faceGauge[firstRow->index()] = static_cast<int>(firstGauge.value());
  faceGauge[secondRow->index()] = static_cast<int>(
      compose(forward->transport, firstGauge).value());

  auto product = directional::geometry::SurfacePhaseFrontProduct::make(
      0, 0, std::move(authority.value()), sourceFaces,
      static_cast<std::size_t>(sourceVertices.rows()), &sourceAtlas.value(),
      {}, std::move(relations), {},
      std::move(edges), {}, std::move(cells),
      std::nullopt, {}, std::move(faceGauge));
  auto *value =
      std::get_if<directional::geometry::SurfacePhaseFrontProduct>(&product);
  if (value == nullptr) {
    throw std::runtime_error(
        "Failed to construct direct periodic-owner product;" +
        describe_phase_front_product_error(
            std::get<directional::geometry::SurfacePhaseFrontProductError>(product)));
  }
  return {std::move(*value), std::move(sourceFaces),
          static_cast<std::size_t>(sourceVertices.rows()),
          std::move(sourceAtlas.value())};
}

struct PhaseFrontFixture {
  directional::TriMesh mesh;
  std::vector<int> components;
  std::vector<int> sheets;
  SurfaceCellNetwork network;
  // Observation-only independent A3 source for produced-witness assertions.
  // Not passed to A4/A5/A6 or used to construct an authoritative product.
  std::optional<directional::authority::FieldTransportAtlas> fieldTransportAtlas;
};

// Tests obtain A3 from their original mesh and source field, never from an
// A4 certificate under test. Preserve this independent copy for republication.
void bind_phase_front_fixture_atlas(
    PhaseFrontFixture &fixture,
    const directional::fields::CrossFieldResult &field,
    directional::geometry::SurfaceCellTracingOptions &options) {
  const auto authority = directional::geometry::surface_cell_tracing_detail::
      build_source_topology_regions(fixture.mesh.F, options);
  if (!authority) throw std::runtime_error("Test A2b source authority unavailable");
  auto atlas = directional::authority::FieldTransportAtlas::make(
      fixture.mesh, *authority, options.hardFeatureEdges, field);
  if (!atlas) throw std::runtime_error("Test A3 atlas unavailable");
  fixture.fieldTransportAtlas = std::move(atlas.value());
  options.fieldTransportAtlas = &*fixture.fieldTransportAtlas;
}

Eigen::MatrixXd constant_xy_field(const Eigen::Index faceCount) {
  Eigen::MatrixXd raw(faceCount, 12);
  for (int face = 0; face < faceCount; ++face) {
    raw.row(face) << 1.0, 0.0, 0.0, 0.0, 1.0, 0.0, -1.0, 0.0, 0.0,
        0.0, -1.0, 0.0;
  }
  return raw;
}

Eigen::MatrixXd read_rawfield(const std::filesystem::path &path,
                              const Eigen::Index expectedFaces) {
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
  Eigen::MatrixXd raw(faceCount, 3 * degree);
  for (int face = 0; face < faceCount; ++face) {
    for (int column = 0; column < raw.cols(); ++column) {
      if (!(stream >> raw(face, column))) {
        throw std::runtime_error("Invalid rawfield fixture payload: " +
                                 path.string());
      }
    }
  }
  return raw;
}

void require_produced(const PhaseFrontFixture &fixture,
                      const std::string &fixtureName) {
  if (fixture.network.phaseFront.disposition() !=
          SurfaceCellProducerDisposition::Produced ||
      !fixture.network.phaseFront.is_produced()) {
    std::string message =
        fixtureName + " producer failed: " +
        directional::geometry::surface_phase_front_failure_reason_name(
            fixture.network.phaseFront.rejection_reason());
    // This is test reporting only. Preserve A4's bounded first-rejected
    // source-topology predicate in the immutable test log rather than showing
    // only the generic InvalidHardRailRouteCertificate enum.
    if (const auto *failure = fixture.network.phaseFront.rejection();
        failure != nullptr && !failure->hardRailRouteDiagnostic.empty()) {
      message += " firstPredicate=" + failure->hardRailRouteDiagnostic;
    }
    if (const auto *failure = fixture.network.phaseFront.rejection();
        failure != nullptr &&
        failure->reason == directional::geometry::SurfacePhaseFrontFailureReason::PublishedProductRejected) {
      message += " product=" + std::to_string(failure->publishedProductError
                      ? static_cast<int>(*failure->publishedProductError) : -1);
      message += " detail=" + (failure->publishedProductSourceAuthorityDetail
                      ? std::to_string(static_cast<int>(
                            *failure->publishedProductSourceAuthorityDetail))
                      : std::string("none"));
      message += " site=" + failure->publishedProductSourceAuthoritySite;
    }
    throw std::runtime_error(message);
  }
}

// Report the immutable pipeline first-failure authority if a retained A2b/A3
// snapshot is unavailable. Otherwise that preflight throws before
// require_produced() can display A4's first-invalid HardRail predicate.
// Reporting only: this must not turn a rejected producer into a fixture.
std::string retained_pipeline_first_failure(
    const directional::pipeline::RemeshResult &result) {
  const auto &diagnostics = result.diagnostics;
  const auto present = [](const std::string &value) {
    return value.empty() ? std::string("unreported") : value;
  };
  return ";firstStage=" +
             present(diagnostics.surfaceCellFirstInvalidProducerStage) +
         ";firstReason=" +
             present(diagnostics.surfaceCellFirstInvalidProducerReason) +
         ";terminalStage=" + present(diagnostics.terminalFailureStage) +
         ";terminalCode=" + present(diagnostics.terminalFailureCode);
}

PhaseFrontFixture make_square_fixture(const bool splitIsolation,
                                      const bool overlappingComponents) {
  PhaseFrontFixture fixture;
  if (overlappingComponents) {
    Eigen::MatrixXd vertices(8, 3);
    vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0,
        1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0,
        1.0, 0.0;
    Eigen::MatrixXi faces(4, 3);
    faces << 0, 1, 2, 0, 2, 3, 4, 5, 6, 4, 6, 7;
    fixture.mesh.set_mesh(vertices, faces);
    fixture.components = {0, 0, 1, 1};
    fixture.sheets = {0, 0, 1, 1};
  } else {
    Eigen::MatrixXd vertices(4, 3);
    vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0,
        1.0, 0.0;
    Eigen::MatrixXi faces(2, 3);
    faces << 0, 1, 2, 0, 2, 3;
    fixture.mesh.set_mesh(vertices, faces);
    fixture.components = {0, 0};
    fixture.sheets = splitIsolation ? std::vector<int>{0, 1}
                                    : std::vector<int>{0, 0};
  }
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          fixture.mesh, constant_xy_field(fixture.mesh.F.rows()));
  directional::geometry::SurfaceCellTracingOptions options;
  options.defaultTargetSize = 0.5;
  options.sourceFaceComponents = fixture.components;
  options.sourceFaceSheets = fixture.sheets;
  const Eigen::VectorXd targetSize =
      Eigen::VectorXd::Constant(fixture.mesh.V.rows(), 0.5);
  bind_phase_front_fixture_atlas(fixture, crossField, options);
  fixture.network = directional::geometry::build_surface_cell_network(
      fixture.mesh.V, fixture.mesh.F, crossField, targetSize, options);
  require_produced(fixture, overlappingComponents
                                ? "overlapping disconnected squares"
                                : splitIsolation ? "split-isolation square"
                                                 : "square");
  return fixture;
}

PhaseFrontFixture make_square_fixture_with_reversed_source_face_rows() {
  PhaseFrontFixture fixture;
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0,
      1.0, 0.0;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 2, 3, 0, 1, 2;
  fixture.mesh.set_mesh(vertices, faces);
  fixture.components = {0, 0};
  fixture.sheets = {0, 0};

  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          fixture.mesh, constant_xy_field(fixture.mesh.F.rows()));
  directional::geometry::SurfaceCellTracingOptions options;
  options.defaultTargetSize = 0.5;
  options.sourceFaceComponents = fixture.components;
  options.sourceFaceSheets = fixture.sheets;
  bind_phase_front_fixture_atlas(fixture, crossField, options);
  fixture.network = directional::geometry::build_surface_cell_network(
      fixture.mesh.V, fixture.mesh.F, crossField,
      Eigen::VectorXd::Constant(fixture.mesh.V.rows(), 0.5), options);
  require_produced(fixture, "source-face-row-permuted square");
  return fixture;
}

PhaseFrontFixture make_split_isolation_fixture_with_reversed_source_face_rows() {
  PhaseFrontFixture fixture;
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0,
      1.0, 0.0;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 2, 3, 0, 1, 2;
  fixture.mesh.set_mesh(vertices, faces);
  fixture.components = {0, 0};
  fixture.sheets = {1, 0};

  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          fixture.mesh, constant_xy_field(fixture.mesh.F.rows()));
  directional::geometry::SurfaceCellTracingOptions options;
  options.defaultTargetSize = 0.5;
  options.sourceFaceComponents = fixture.components;
  options.sourceFaceSheets = fixture.sheets;
  bind_phase_front_fixture_atlas(fixture, crossField, options);
  fixture.network = directional::geometry::build_surface_cell_network(
      fixture.mesh.V, fixture.mesh.F, crossField,
      Eigen::VectorXd::Constant(fixture.mesh.V.rows(), 0.5), options);
  require_produced(fixture, "source-face-row-permuted split-isolation square");
  return fixture;
}

PhaseFrontFixture make_transition_domain_fixture() {
  PhaseFrontFixture fixture;
  Eigen::MatrixXd vertices(8, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0,
      1.0, 0.0, 2.0, 0.0, 0.0, 4.0, 0.0, 0.0, 4.0, 1.0, 0.0, 2.0,
      1.0, 0.0;
  Eigen::MatrixXi faces(4, 3);
  faces << 0, 1, 2, 0, 2, 3, 4, 5, 6, 4, 6, 7;
  fixture.mesh.set_mesh(vertices, faces);
  fixture.components = {0, 0, 1, 1};
  fixture.sheets = {0, 0, 1, 1};
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          fixture.mesh, constant_xy_field(fixture.mesh.F.rows()));
  directional::geometry::SurfaceCellTracingOptions options;
  options.defaultTargetSize = 0.5;
  options.sourceFaceComponents = fixture.components;
  options.sourceFaceSheets = fixture.sheets;
  bind_phase_front_fixture_atlas(fixture, crossField, options);
  fixture.network = directional::geometry::build_surface_cell_network(
      fixture.mesh.V, fixture.mesh.F, crossField,
      Eigen::VectorXd::Constant(vertices.rows(), 0.5), options);
  require_produced(fixture, "transition-domain rectangles");
  return fixture;
}

PhaseFrontFixture make_hard_rail_fixture() {
  PhaseFrontFixture fixture;
  Eigen::MatrixXd vertices(9, 3);
  int vertex = 0;
  for (int y = 0; y < 3; ++y) {
    for (int x = 0; x < 3; ++x) {
      vertices.row(vertex++) << static_cast<double>(x),
          static_cast<double>(y), 0.0;
    }
  }
  Eigen::MatrixXi faces(8, 3);
  int face = 0;
  for (int y = 0; y < 2; ++y) {
    for (int x = 0; x < 2; ++x) {
      const int lowerLeft = y * 3 + x;
      const int lowerRight = lowerLeft + 1;
      const int upperLeft = lowerLeft + 3;
      const int upperRight = upperLeft + 1;
      faces.row(face++) << lowerLeft, lowerRight, upperRight;
      faces.row(face++) << lowerLeft, upperRight, upperLeft;
    }
  }
  fixture.mesh.set_mesh(vertices, faces);

  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.surfaceCells.retainIntermediateGeometry = true;
  options.lengthRatio = 0.2;
  options.surfaceCells.featureMap.userHardEdges.insert({1, 4});
  options.surfaceCells.featureMap.userHardEdges.insert({4, 7});

  const auto result = directional::pipeline::remesh_from_raw_cross_field(
      fixture.mesh.V, fixture.mesh.F, constant_xy_field(faces.rows()), options);
  const auto &snapshots = result.surfaceCellContext.productSnapshots;
  if (!snapshots.hasSourceSurfaceLabels ||
      !snapshots.sourceTopologyRegions.has_value() ||
      !snapshots.fieldAlignedCurveNetwork.has_value() ||
      !snapshots.globalTopologyPlan.has_value() ||
      !snapshots.globalConformityBaseline.has_value() ||
      !snapshots.hasAuthoritativeRails ||
      !result.surfaceCellContext.hasTraceNetwork) {
    throw std::runtime_error(
        "Production hard-rail fixture did not retain A2b/A3 tracing authority" +
        retained_pipeline_first_failure(result));
  }

  fixture.components = snapshots.sourceSurfaceLabels.componentByFace;
  fixture.sheets = snapshots.sourceSurfaceLabels.localSheetByFace;
  fixture.network = snapshots.traceNetwork;
  fixture.fieldTransportAtlas = snapshots.fieldTransportAtlas;
  require_produced(fixture, "internal-midline hard-rail rectangle");
  return fixture;
}

PhaseFrontFixture make_committed_fixture(const std::string &name,
                                         const bool windingField = false) {
  PhaseFrontFixture fixture;
  const auto meshPath = directional::tests::benchmark_fixture_path(
      "milestone-g/" + name + ".obj");
  if (!directional::readOBJ(meshPath.string(), fixture.mesh)) {
    throw std::runtime_error("Failed to read committed fixture: " + name);
  }
  Eigen::MatrixXd raw;
  if (!windingField) {
    raw = read_rawfield(directional::tests::benchmark_fixture_path(
                            "milestone-g/" + name + ".rawfield"),
                        fixture.mesh.F.rows());
  } else {
    raw.resize(fixture.mesh.F.rows(), 12);
    for (int face = 0; face < fixture.mesh.F.rows(); ++face) {
      Eigen::Vector3d centroid = Eigen::Vector3d::Zero();
      for (int corner = 0; corner < 3; ++corner) {
        centroid += fixture.mesh.V.row(fixture.mesh.F(face, corner)).transpose();
      }
      centroid /= 3.0;
      double angle = std::atan2(centroid.y(), centroid.x());
      if (angle < 0.0) angle += 2.0 * std::numbers::pi;
      const Eigen::Vector3d circumferential(-std::sin(angle), std::cos(angle),
                                            0.0);
      const Eigen::Vector3d axial(0.0, 0.0, 1.0);
      const double fieldAngle = 0.25 * angle;
      const Eigen::Vector3d x = std::cos(fieldAngle) * circumferential +
                                std::sin(fieldAngle) * axial;
      const Eigen::Vector3d y = -std::sin(fieldAngle) * circumferential +
                                std::cos(fieldAngle) * axial;
      raw.row(face) << x.transpose(), y.transpose(), (-x).transpose(),
          (-y).transpose();
    }
  }
  const auto labels = directional::geometry::surface_cell_tracing_detail::
      classify_source_surface_labels(fixture.mesh.V, fixture.mesh.F);
  fixture.components = labels.componentByFace;
  fixture.sheets = labels.localSheetByFace;
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(fixture.mesh,
                                                                    raw);
  directional::geometry::SurfaceCellTracingOptions options;
  options.defaultTargetSize = 0.25;
  options.sourceFaceComponents = fixture.components;
  options.sourceFaceSheets = fixture.sheets;
  bind_phase_front_fixture_atlas(fixture, crossField, options);
  fixture.network = directional::geometry::build_surface_cell_network(
      fixture.mesh.V, fixture.mesh.F, crossField,
      Eigen::VectorXd::Constant(fixture.mesh.V.rows(), 0.25), options);
  require_produced(fixture, windingField ? name + " winding field" : name);
  return fixture;
}

PhaseFrontFixture make_torus_pipeline_fixture(
    const directional::geometry::SourceSurfaceClassifierOptions &classifier = {}) {
  PhaseFrontFixture fixture;
  const auto meshPath = directional::tests::benchmark_fixture_path(
      "milestone-g/torus.obj");
  const auto fieldPath = directional::tests::benchmark_fixture_path(
      "milestone-g/torus.rawfield");
  if (!directional::readOBJ(meshPath.string(), fixture.mesh)) {
    throw std::runtime_error("Failed to read committed torus fixture");
  }
  const Eigen::MatrixXd raw =
      read_rawfield(fieldPath, fixture.mesh.F.rows());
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
  options.surfaceCells.featureMap.cadAbsoluteLowDegrees = 179.0;
  options.surfaceCells.featureMap.cadAbsoluteHighDegrees = 180.0;
  options.surfaceCells.featureMap.organicAbsoluteLowDegrees = 179.0;
  options.surfaceCells.featureMap.organicAbsoluteHighDegrees = 180.0;
  const std::array<int, 7> minorCycle{{0, 3, 25, 37, 49, 61, 0}};
  const std::array<int, 13> majorCycle{
      {0, 1, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 0}};
  const auto addCycle = [&options](const auto &cycle) {
    for (std::size_t i = 1U; i < cycle.size(); ++i) {
      const int a = cycle[i - 1U];
      const int b = cycle[i];
      options.surfaceCells.featureMap.userHardEdges.insert(
          {std::min(a, b), std::max(a, b)});
    }
  };
  addCycle(minorCycle);
  addCycle(majorCycle);
  if (options.surfaceCells.featureMap.userHardEdges.size() != 18U) {
    throw std::runtime_error(
        "Torus pipeline requires the row408 18-edge hard-rail authority");
  }
  options.surfaceCells.sourceClassifier = classifier;
  const auto result = directional::pipeline::remesh_from_raw_cross_field(
      fixture.mesh.V, fixture.mesh.F, raw, options);
  if (!result.surfaceCellContext.hasTraceNetwork) {
    throw std::runtime_error("Torus pipeline did not retain trace authority" +
                             retained_pipeline_first_failure(result));
  }
  fixture.network = result.surfaceCellContext.productSnapshots.traceNetwork;
  fixture.fieldTransportAtlas = result.surfaceCellContext.productSnapshots.fieldTransportAtlas;
  require_produced(fixture, "torus pipeline");
  return fixture;
}

const PhaseFrontFixture &square_fixture() {
  static const PhaseFrontFixture fixture = make_square_fixture(false, false);
  return fixture;
}

const PhaseFrontFixture &split_isolation_fixture() {
  static const PhaseFrontFixture fixture = make_square_fixture(true, false);
  return fixture;
}

const PhaseFrontFixture &overlap_fixture() {
  static const PhaseFrontFixture fixture = make_square_fixture(false, true);
  return fixture;
}

const PhaseFrontFixture &transition_domain_fixture() {
  static const PhaseFrontFixture fixture = make_transition_domain_fixture();
  return fixture;
}

const PhaseFrontFixture &hard_rail_fixture() {
  static const PhaseFrontFixture fixture = make_hard_rail_fixture();
  return fixture;
}

PhaseFrontFixture make_nonconstant_hard_rail_fixture(
    const bool reverseSourceFaceRows = false) {
  PhaseFrontFixture fixture;
  Eigen::MatrixXd vertices(9, 3);
  int vertex = 0;
  for (int y = 0; y < 3; ++y) {
    for (int x = 0; x < 3; ++x) {
      vertices.row(vertex++) << static_cast<double>(x),
          static_cast<double>(y), 0.0;
    }
  }
  Eigen::MatrixXi faces(8, 3);
  int face = 0;
  for (int y = 0; y < 2; ++y) {
    for (int x = 0; x < 2; ++x) {
      const int lowerLeft = y * 3 + x;
      const int lowerRight = lowerLeft + 1;
      const int upperLeft = lowerLeft + 3;
      const int upperRight = upperLeft + 1;
      faces.row(face++) << lowerLeft, lowerRight, upperRight;
      faces.row(face++) << lowerLeft, upperRight, upperLeft;
    }
  }
  // Keep source vertices and hard-feature edge topology fixed while changing
  // only the input face-row order. Recompute the raw field from geometric
  // face positions below so the A3 field remains the same physical field.
  if (reverseSourceFaceRows) {
    const Eigen::MatrixXi originalFaces = faces;
    for (int row = 0; row < faces.rows(); ++row)
      faces.row(row) = originalFaces.row(faces.rows() - 1 - row);
  }
  fixture.mesh.set_mesh(vertices, faces);

  Eigen::MatrixXd raw = constant_xy_field(faces.rows());
  for (int row = 0; row < faces.rows(); ++row) {
    double centerX = 0.0;
    for (int corner = 0; corner < 3; ++corner) {
      centerX += vertices(faces(row, corner), 0);
    }
    centerX /= 3.0;
    if (centerX > 1.0) {
      raw.row(row) << 0.0, 1.0, 0.0, -1.0, 0.0, 0.0,
          0.0, -1.0, 0.0, 1.0, 0.0, 0.0;
    }
  }

  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.surfaceCells.retainIntermediateGeometry = true;
  options.lengthRatio = 0.2;
  options.surfaceCells.featureMap.userHardEdges.insert({1, 4});
  options.surfaceCells.featureMap.userHardEdges.insert({4, 7});

  const auto result = directional::pipeline::remesh_from_raw_cross_field(
      fixture.mesh.V, fixture.mesh.F, raw, options);
  const auto &snapshots = result.surfaceCellContext.productSnapshots;
  if (!snapshots.hasSourceSurfaceLabels ||
      !snapshots.sourceTopologyRegions.has_value() ||
      !snapshots.fieldAlignedCurveNetwork.has_value() ||
      !snapshots.globalTopologyPlan.has_value() ||
      !snapshots.globalConformityBaseline.has_value() ||
      !snapshots.hasAuthoritativeRails ||
      !result.surfaceCellContext.hasTraceNetwork) {
    throw std::runtime_error(
        "Non-constant hard-rail fixture did not retain A2b/A3 authority" +
        retained_pipeline_first_failure(result));
  }
  fixture.components = snapshots.sourceSurfaceLabels.componentByFace;
  fixture.sheets = snapshots.sourceSurfaceLabels.localSheetByFace;
  fixture.network = snapshots.traceNetwork;
  fixture.fieldTransportAtlas = snapshots.fieldTransportAtlas;
  require_produced(fixture, "non-constant internal-midline hard-rail rectangle");
  return fixture;
}

const PhaseFrontFixture &nonconstant_hard_rail_fixture() {
  static const PhaseFrontFixture fixture = make_nonconstant_hard_rail_fixture();
  return fixture;
}

const PhaseFrontFixture &cylinder_fixture() {
  static const PhaseFrontFixture fixture =
      make_committed_fixture("cylinder", false);
  return fixture;
}

const PhaseFrontFixture &direct_materializer_base_fixture() {
  static const PhaseFrontFixture fixture =
      make_committed_fixture("cylinder", false);
  return fixture;
}

const PhaseFrontFixture &torus_fixture() {
  static const PhaseFrontFixture fixture = make_torus_pipeline_fixture();
  return fixture;
}

// The committed torus with its bends counted as sharp. Adjacent faces whose normals
// have a cosine below 0.6, a turn of more than about 53 degrees, are sharp bends:
// a close-sheet route may not cross them, and opposing faces need a cosine below
// -0.6. The committed torus turns by 26 degrees across 48 edges and by 58 and 61
// degrees across 72 edges, so with these options the classifier splits it into
// five sheets. The default options keep it in one sheet.
directional::geometry::SourceSurfaceClassifierOptions
sharp_bend_torus_classifier_options() {
  directional::geometry::SourceSurfaceClassifierOptions options;
  options.normalCompatibility = 0.6;
  return options;
}

const PhaseFrontFixture &sharp_bend_torus_fixture() {
  static const PhaseFrontFixture fixture =
      make_torus_pipeline_fixture(sharp_bend_torus_classifier_options());
  return fixture;
}

struct ProducedTorusSourceWitness {
  directional::authority::SourceEdgeTopologyKey carrier;
  directional::authority::NetworkArcId span;
  directional::authority::NetworkRegionId networkRegion;
  directional::geometry::SurfaceBoundaryOccurrenceId fromOccurrence;
  directional::geometry::SurfaceBoundaryOccurrenceId toOccurrence;
  directional::authority::SourceFaceId fromFace;
  directional::authority::SourceFaceId toFace;
  directional::authority::QuarterTurn sourceRotation;
  directional::authority::QuarterTurn atlasRotation;
  directional::authority::Orientation sourcePathOrientation =
      directional::authority::Orientation::Forward;
  directional::authority::CanonicalRoute generatorRoute;
};

struct ProducedTorusWitnessFixture {
  PhaseFrontFixture fixture;
  ProducedTorusSourceWitness witness;
  std::string selectionReceipt;
};

std::set<directional::authority::SourceEdgeTopologyKey>
torus_row408_hard_edges(const directional::TriMesh &mesh) {
  const std::array<int, 7> minorCycle{{0, 3, 25, 37, 49, 61, 0}};
  const std::array<int, 13> majorCycle{
      {0, 1, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 0}};
  std::set<directional::authority::SourceEdgeTopologyKey> result;
  const auto append = [&](const auto &cycle) {
    for (std::size_t i = 1U; i < cycle.size(); ++i) {
      result.insert(test_source_edge_topology(
          cycle[i - 1U], cycle[i], static_cast<std::size_t>(mesh.V.rows())));
    }
  };
  append(minorCycle);
  append(majorCycle);
  if (result.size() != 18U) {
    throw std::runtime_error(
        "Torus witness requires the row408 18-edge hard-rail authority.");
  }
  return result;
}



directional::pipeline::RemeshResult run_retained_torus_pipeline() {
  const auto &fixture = torus_fixture();
  const Eigen::MatrixXd raw = read_rawfield(
      directional::tests::benchmark_fixture_path("milestone-g/torus.rawfield"),
      fixture.mesh.F.rows());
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
  options.surfaceCells.featureMap.cadAbsoluteLowDegrees = 179.0;
  options.surfaceCells.featureMap.cadAbsoluteHighDegrees = 180.0;
  options.surfaceCells.featureMap.organicAbsoluteLowDegrees = 179.0;
  options.surfaceCells.featureMap.organicAbsoluteHighDegrees = 180.0;
  for (const auto &edge : torus_row408_hard_edges(fixture.mesh)) {
    options.surfaceCells.featureMap.userHardEdges.insert(
        {static_cast<int>(edge.first().index()),
         static_cast<int>(edge.second().index())});
  }
  return directional::pipeline::remesh_from_raw_cross_field(
      fixture.mesh.V, fixture.mesh.F, raw, options);
}

std::string a5_rejection_message(
    const directional::pipeline::SurfaceOccurrenceComplexProducer::ConstructionResult
        &construction) {
  const auto *error =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplexError>(
          &construction);
  if (error == nullptr) return "A5:unexpected-disposition";
  std::string message = "A5:";
  message += directional::pipeline::surface_occurrence_complex_error_name(
      error->code);
  if (!error->isolationSite.empty()) message += ";site=" + error->isolationSite;
  return message;
}

std::optional<directional::pipeline::SurfaceQuotientClosedComplexView>
build_torus_closed_complex_view(
    const directional::TriMesh &mesh,
    const directional::geometry::SurfacePhaseFrontProduct &phaseFront,
    const std::set<directional::authority::SourceEdgeTopologyKey> &hardEdges,
    std::string *firstFailure = nullptr) {
  if (firstFailure != nullptr) firstFailure->clear();
  auto a5 = directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
      mesh.V, mesh.F, phaseFront);
  const auto *occurrences =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(&a5);
  if (occurrences == nullptr) {
    if (firstFailure != nullptr) {
      *firstFailure = a5_rejection_message(a5);
    }
    return std::nullopt;
  }
  auto a6 = directional::pipeline::SurfaceQuotientProducer::produce(
      *occurrences, hardEdges);
  const auto *quotient =
      std::get_if<directional::pipeline::SurfaceQuotientProduct>(&a6);
  if (quotient == nullptr) {
    if (firstFailure != nullptr) {
      const auto *error =
          std::get_if<directional::pipeline::SurfaceQuotientProductError>(&a6);
      *firstFailure = error == nullptr ? "A6:unexpected-disposition"
          : "A6:" + std::string(
                directional::pipeline::surface_quotient_product_error_name(
                    error->code));
    }
    return std::nullopt;
  }
  if (!quotient->closed_complex_view().has_value()) {
    if (firstFailure != nullptr)
      *firstFailure = "A6:closed-complex-view-unavailable";
    return std::nullopt;
  }
  return quotient->closed_complex_view().value();
}

Eigen::MatrixXd torus_nonzero_z4_raw_field(const directional::TriMesh &mesh) {
  Eigen::MatrixXd raw(mesh.F.rows(), 12);
  for (int face = 0; face < mesh.F.rows(); ++face) {
    Eigen::Vector3d centroid = Eigen::Vector3d::Zero();
    for (int corner = 0; corner < 3; ++corner) {
      centroid += mesh.V.row(mesh.F(face, corner)).transpose();
    }
    centroid /= 3.0;
    double majorAngle = std::atan2(centroid.y(), centroid.x());
    if (majorAngle < 0.0) majorAngle += 2.0 * std::numbers::pi;

    const Eigen::Vector3d normal = mesh.faceNormals.row(face).transpose();
    Eigen::Vector3d majorTangent(-std::sin(majorAngle),
                                 std::cos(majorAngle), 0.0);
    majorTangent -= majorTangent.dot(normal) * normal;
    if (!majorTangent.allFinite() || majorTangent.norm() <= 1.0e-12) {
      throw std::runtime_error("Degenerate torus major tangent.");
    }
    majorTangent.normalize();
    Eigen::Vector3d minorTangent = normal.cross(majorTangent);
    if (!minorTangent.allFinite() || minorTangent.norm() <= 1.0e-12) {
      throw std::runtime_error("Degenerate torus minor tangent.");
    }
    minorTangent.normalize();

    const double seamRampAngle = (std::numbers::pi - majorAngle) / 6.0;
    const Eigen::Vector3d x = std::cos(seamRampAngle) * majorTangent +
                              std::sin(seamRampAngle) * minorTangent;
    const Eigen::Vector3d y = -std::sin(seamRampAngle) * majorTangent +
                              std::cos(seamRampAngle) * minorTangent;
    raw.row(face) << x.transpose(), y.transpose(), (-x).transpose(),
        (-y).transpose();
  }
  return raw;
}

std::optional<directional::authority::FieldExactRational>
test_exact_edge_parameter(
    const directional::authority::ExactSourcePoint &point,
    const directional::authority::SourceEdgeTopologyKey &edge) {
  if (const auto *vertex =
          std::get_if<directional::authority::SourceVertexId>(&point)) {
    if (*vertex == edge.first()) {
      return directional::authority::FieldExactRational::from_integer(0);
    }
    if (*vertex == edge.second()) {
      return directional::authority::FieldExactRational::from_integer(1);
    }
    return std::nullopt;
  }
  const auto *edgePoint =
      std::get_if<directional::authority::ExactSourceEdgePoint>(&point);
  if (edgePoint == nullptr || edgePoint->edge != edge) return std::nullopt;
  return edgePoint->parameter;
}

const directional::fields::CrossFieldEdgeTransition *source_transition_for(
    const directional::TriMesh &mesh,
    const directional::fields::CrossFieldResult &crossField,
    const directional::authority::SourceEdgeTopologyKey &carrier) {
  const auto found = std::find_if(
      crossField.edgeTransitions.begin(), crossField.edgeTransitions.end(),
      [&](const auto &candidate) {
        return test_source_edge_topology(
                   candidate.sourceVertex0, candidate.sourceVertex1,
                   static_cast<std::size_t>(mesh.V.rows())) == carrier;
      });
  return found == crossField.edgeTransitions.end() ? nullptr : &*found;
}

std::optional<directional::authority::QuarterTurn>
directed_source_transition(
    const directional::TriMesh &mesh,
    const directional::fields::CrossFieldResult &crossField,
    const directional::authority::SourceEdgeTopologyKey &carrier,
    const directional::authority::SourceFaceId fromFace,
    const directional::authority::SourceFaceId toFace) {
  const auto *transition = source_transition_for(mesh, crossField, carrier);
  if (transition == nullptr) return std::nullopt;
  const auto firstFace = directional::authority::SourceFaceId::from_index(
      transition->firstFace, static_cast<std::size_t>(mesh.F.rows()));
  const auto secondFace = directional::authority::SourceFaceId::from_index(
      transition->secondFace, static_cast<std::size_t>(mesh.F.rows()));
  if (!firstFace || !secondFace) return std::nullopt;
  const auto forward = directional::authority::QuarterTurn::from_integer(
      transition->matching);
  if (fromFace == firstFace.value() && toFace == secondFace.value()) {
    return forward;
  }
  if (fromFace == secondFace.value() && toFace == firstFace.value()) {
    return forward.inverse();
  }
  return std::nullopt;
}

struct TorusChartAdmissibilityOracle {
  double minimumBoundaryAlignment = 1.0;
  std::vector<int> canonicalRunBranches;
  std::vector<double> runLengths;
  int signedQuarterTurnSum = 0;
  Eigen::Vector2d closureResidual = Eigen::Vector2d::Zero();
  double closureTolerance = 0.0;
};

int normalized_test_branch(const int branch) {
  return ((branch % 4) + 4) % 4;
}

TorusChartAdmissibilityOracle validate_nonzero_z4_torus_chart_subject(
    const directional::TriMesh &mesh, const Eigen::MatrixXd &raw,
    const directional::fields::CrossFieldResult &sourceCrossField,
    const std::set<directional::authority::SourceEdgeTopologyKey> &hardEdges) {
  constexpr double kBoundaryAlignment = 0.7;
  constexpr double kFrameTolerance = 1.0e-12;
  const std::array<int, 7> minorCycle{{0, 3, 25, 37, 49, 61, 0}};
  const std::array<int, 13> majorCycle{
      {0, 1, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 0}};

  if (hardEdges != torus_row408_hard_edges(mesh) || hardEdges.size() != 18U) {
    throw std::runtime_error(
        "Nonzero-Z4 torus chart oracle requires the exact 18 row408 hard edges.");
  }
  if (raw.rows() != mesh.F.rows() || raw.cols() != 12 ||
      sourceCrossField.primaryDirections.rows() != mesh.F.rows() ||
      sourceCrossField.primaryDirections.cols() != 3 ||
      sourceCrossField.secondaryDirections.rows() != mesh.F.rows() ||
      sourceCrossField.secondaryDirections.cols() != 3) {
    throw std::runtime_error(
        "Nonzero-Z4 torus chart oracle received incomplete field authority.");
  }

  // Re-derive the frozen source frame and exact seam ramp independently of
  // product output so a tuned or differently phased field fails before use.
  for (int face = 0; face < mesh.F.rows(); ++face) {
    Eigen::Vector3d centroid = Eigen::Vector3d::Zero();
    for (int corner = 0; corner < 3; ++corner) {
      centroid += mesh.V.row(mesh.F(face, corner)).transpose();
    }
    centroid /= 3.0;
    double majorAngle = std::atan2(centroid.y(), centroid.x());
    if (majorAngle < 0.0) majorAngle += 2.0 * std::numbers::pi;

    const Eigen::Vector3d normal = mesh.faceNormals.row(face).transpose();
    Eigen::Vector3d majorTangent(-std::sin(majorAngle),
                                 std::cos(majorAngle), 0.0);
    majorTangent -= majorTangent.dot(normal) * normal;
    if (!normal.allFinite() ||
        std::abs(normal.norm() - 1.0) > kFrameTolerance ||
        !majorTangent.allFinite() || majorTangent.norm() <= kFrameTolerance) {
      throw std::runtime_error(
          "Nonzero-Z4 torus chart oracle rejected the source frame.");
    }
    majorTangent.normalize();
    Eigen::Vector3d minorTangent = normal.cross(majorTangent);
    if (!minorTangent.allFinite() || minorTangent.norm() <= kFrameTolerance) {
      throw std::runtime_error(
          "Nonzero-Z4 torus chart oracle rejected the source frame.");
    }
    minorTangent.normalize();

    const double delta = (std::numbers::pi - majorAngle) / 6.0;
    const Eigen::Vector3d expectedX =
        std::cos(delta) * majorTangent + std::sin(delta) * minorTangent;
    const Eigen::Vector3d expectedY =
        -std::sin(delta) * majorTangent + std::cos(delta) * minorTangent;
    const Eigen::Vector3d authoredX = raw.block<1, 3>(face, 0).transpose();
    const Eigen::Vector3d authoredY = raw.block<1, 3>(face, 3).transpose();
    if (!expectedX.allFinite() || !expectedY.allFinite() ||
        std::abs(expectedX.norm() - 1.0) > kFrameTolerance ||
        std::abs(expectedY.norm() - 1.0) > kFrameTolerance ||
        std::abs(expectedX.dot(expectedY)) > kFrameTolerance ||
        expectedX.cross(expectedY).dot(normal) <= 1.0 - kFrameTolerance ||
        (authoredX - expectedX).norm() > kFrameTolerance ||
        (authoredY - expectedY).norm() > kFrameTolerance ||
        (raw.block<1, 3>(face, 6).transpose() + expectedX).norm() >
            kFrameTolerance ||
        (raw.block<1, 3>(face, 9).transpose() + expectedY).norm() >
            kFrameTolerance) {
      throw std::runtime_error(
          "Nonzero-Z4 torus chart oracle rejected the frozen seam-ramp frame.");
    }
  }

  struct FaceEdgeSide {
    int face = -1;
    int firstVertex = -1;
    int secondVertex = -1;
  };
  std::map<directional::authority::SourceEdgeTopologyKey,
           std::vector<FaceEdgeSide>> incidence;
  for (int face = 0; face < mesh.F.rows(); ++face) {
    for (int corner = 0; corner < 3; ++corner) {
      const int first = mesh.F(face, corner);
      const int second = mesh.F(face, (corner + 1) % 3);
      incidence[test_source_edge_topology(
                    first, second, static_cast<std::size_t>(mesh.V.rows()))]
          .push_back({face, first, second});
    }
  }
  if (std::any_of(incidence.begin(), incidence.end(), [](const auto &entry) {
        return entry.second.size() != 2U;
      })) {
    throw std::runtime_error(
        "Nonzero-Z4 torus chart oracle requires a closed two-sided source mesh.");
  }

  // Establish one global branch gauge over the cut disk from finalized source
  // matching. Hard edges are omitted from the dual exactly because they are
  // the frozen row408 cut authority.
  std::vector<std::vector<std::pair<int,
      directional::authority::SourceEdgeTopologyKey>>> dual(
          static_cast<std::size_t>(mesh.F.rows()));
  for (const auto &[edge, sides] : incidence) {
    if (hardEdges.count(edge) != 0U) continue;
    dual[static_cast<std::size_t>(sides[0].face)].push_back(
        {sides[1].face, edge});
    dual[static_cast<std::size_t>(sides[1].face)].push_back(
        {sides[0].face, edge});
  }
  for (auto &neighbors : dual) std::sort(neighbors.begin(), neighbors.end());

  std::vector<int> faceBranchRotation(static_cast<std::size_t>(mesh.F.rows()),
                                      -1);
  faceBranchRotation[0] = 0;
  std::vector<int> pending{0};
  for (std::size_t index = 0U; index < pending.size(); ++index) {
    const int sourceFace = pending[index];
    const auto typedSource = directional::authority::SourceFaceId::from_index(
        sourceFace, static_cast<std::size_t>(mesh.F.rows()));
    if (!typedSource) {
      throw std::runtime_error(
          "Nonzero-Z4 torus chart oracle could not type a source face.");
    }
    for (const auto &[targetFace, edge] :
         dual[static_cast<std::size_t>(sourceFace)]) {
      const auto typedTarget = directional::authority::SourceFaceId::from_index(
          targetFace, static_cast<std::size_t>(mesh.F.rows()));
      if (!typedTarget) {
        throw std::runtime_error(
            "Nonzero-Z4 torus chart oracle could not type a target face.");
      }
      const auto transport = directed_source_transition(
          mesh, sourceCrossField, edge, typedSource.value(),
          typedTarget.value());
      if (!transport.has_value()) {
        throw std::runtime_error(
            "Nonzero-Z4 torus chart oracle found missing interior transport.");
      }
      const int targetRotation = normalized_test_branch(
          faceBranchRotation[static_cast<std::size_t>(sourceFace)] +
          static_cast<int>(transport->value()));
      int &stored = faceBranchRotation[static_cast<std::size_t>(targetFace)];
      if (stored < 0) {
        stored = targetRotation;
        pending.push_back(targetFace);
      } else if (stored != targetRotation) {
        throw std::runtime_error(
            "Nonzero-Z4 torus chart oracle found inconsistent interior transport.");
      }
    }
  }
  if (std::any_of(faceBranchRotation.begin(), faceBranchRotation.end(),
                  [](const int value) { return value < 0; })) {
    throw std::runtime_error(
        "Nonzero-Z4 torus chart oracle found a disconnected cut-domain dual.");
  }

  TorusChartAdmissibilityOracle oracle;
  const auto classify_cycle = [&](const auto &cycle) {
    std::optional<int> forwardBranch;
    std::optional<int> reverseBranch;
    double cycleLength = 0.0;
    for (std::size_t edgeIndex = 1U; edgeIndex < cycle.size(); ++edgeIndex) {
      const int cycleFirst = cycle[edgeIndex - 1U];
      const int cycleSecond = cycle[edgeIndex];
      const auto edge = test_source_edge_topology(
          cycleFirst, cycleSecond, static_cast<std::size_t>(mesh.V.rows()));
      const auto found = incidence.find(edge);
      if (hardEdges.count(edge) == 0U || found == incidence.end() ||
          found->second.size() != 2U) {
        throw std::runtime_error(
            "Nonzero-Z4 torus chart oracle lost a frozen hard-edge side.");
      }
      cycleLength +=
          (mesh.V.row(cycleSecond) - mesh.V.row(cycleFirst)).norm();
      for (const auto &side : found->second) {
        const bool forward = side.firstVertex == cycleFirst &&
                             side.secondVertex == cycleSecond;
        const bool reverse = side.firstVertex == cycleSecond &&
                             side.secondVertex == cycleFirst;
        if (!forward && !reverse) {
          throw std::runtime_error(
              "Nonzero-Z4 torus chart oracle found inconsistent edge orientation.");
        }
        const Eigen::Vector3d normal =
            mesh.faceNormals.row(side.face).transpose();
        Eigen::Vector3d edgeDirection =
            mesh.V.row(side.secondVertex).transpose() -
            mesh.V.row(side.firstVertex).transpose();
        edgeDirection -= edgeDirection.dot(normal) * normal;
        if (!edgeDirection.allFinite() || edgeDirection.norm() <= 0.0) {
          throw std::runtime_error(
              "Nonzero-Z4 torus chart oracle found a degenerate boundary edge.");
        }
        edgeDirection.normalize();
        const Eigen::Vector3d x =
            sourceCrossField.primaryDirections.row(side.face).transpose();
        const Eigen::Vector3d y =
            sourceCrossField.secondaryDirections.row(side.face).transpose();
        const std::array<Eigen::Vector3d, 4> branches{{x, y, -x, -y}};
        double bestAlignment = -2.0;
        double secondAlignment = -2.0;
        int bestLocalBranch = -1;
        for (int branch = 0; branch < 4; ++branch) {
          Eigen::Vector3d direction = branches[static_cast<std::size_t>(branch)];
          direction -= direction.dot(normal) * normal;
          if (!direction.allFinite() || direction.norm() <= 0.0) continue;
          direction.normalize();
          const double alignment = direction.dot(edgeDirection);
          if (alignment > bestAlignment) {
            secondAlignment = bestAlignment;
            bestAlignment = alignment;
            bestLocalBranch = branch;
          } else if (alignment > secondAlignment) {
            secondAlignment = alignment;
          }
        }
        const double ambiguityTolerance =
            256.0 * std::numeric_limits<double>::epsilon() *
            std::max(1.0, std::abs(bestAlignment));
        if (bestLocalBranch < 0 || !(bestAlignment > kBoundaryAlignment) ||
            std::abs(bestAlignment - secondAlignment) <= ambiguityTolerance) {
          throw std::runtime_error(
              "Nonzero-Z4 torus chart oracle rejected boundary alignment.");
        }
        oracle.minimumBoundaryAlignment =
            std::min(oracle.minimumBoundaryAlignment, bestAlignment);
        const int globalBranch = normalized_test_branch(
            bestLocalBranch -
            faceBranchRotation[static_cast<std::size_t>(side.face)]);
        auto &ownedBranch = forward ? forwardBranch : reverseBranch;
        if (ownedBranch.has_value() && *ownedBranch != globalBranch) {
          throw std::runtime_error(
              "Nonzero-Z4 torus chart oracle found a split branch run.");
        }
        ownedBranch = globalBranch;
      }
    }
    if (!forwardBranch.has_value() || !reverseBranch.has_value() ||
        !(cycleLength > 0.0) || !std::isfinite(cycleLength)) {
      throw std::runtime_error(
          "Nonzero-Z4 torus chart oracle found an incomplete hard-edge cycle.");
    }
    return std::tuple<int, int, double>{*forwardBranch, *reverseBranch,
                                        cycleLength};
  };

  const auto [majorForward, majorReverse, majorLength] =
      classify_cycle(majorCycle);
  const auto [minorForward, minorReverse, minorLength] =
      classify_cycle(minorCycle);
  const int globalQuarterTurn = majorForward;
  oracle.canonicalRunBranches = {
      0, normalized_test_branch(minorForward - globalQuarterTurn),
      normalized_test_branch(majorReverse - globalQuarterTurn),
      normalized_test_branch(minorReverse - globalQuarterTurn)};
  oracle.runLengths = {majorLength, minorLength, majorLength, minorLength};
  if (oracle.canonicalRunBranches != std::vector<int>({0, 1, 2, 3})) {
    throw std::runtime_error(
        "Nonzero-Z4 torus chart oracle rejected the canonical [0,1,2,3] runs.");
  }

  for (std::size_t run = 0U; run < oracle.canonicalRunBranches.size(); ++run) {
    const int delta = normalized_test_branch(
        oracle.canonicalRunBranches[(run + 1U) % 4U] -
        oracle.canonicalRunBranches[run]);
    if (delta == 1) {
      ++oracle.signedQuarterTurnSum;
    } else if (delta == 3) {
      --oracle.signedQuarterTurnSum;
    } else {
      throw std::runtime_error(
          "Nonzero-Z4 torus chart oracle found a non-quarter boundary turn.");
    }
  }
  if (oracle.signedQuarterTurnSum != 4) {
    throw std::runtime_error(
        "Nonzero-Z4 torus chart oracle rejected the +4 boundary turn sum.");
  }

  const std::array<Eigen::Vector2d, 4> chartDirections{{
      Eigen::Vector2d(1.0, 0.0), Eigen::Vector2d(0.0, 1.0),
      Eigen::Vector2d(-1.0, 0.0), Eigen::Vector2d(0.0, -1.0)}};
  double totalIntrinsicLength = 0.0;
  for (std::size_t run = 0U; run < oracle.runLengths.size(); ++run) {
    oracle.closureResidual += oracle.runLengths[run] * chartDirections[run];
    totalIntrinsicLength += oracle.runLengths[run];
  }
  oracle.closureTolerance =
      1.0e-10 * std::max(1.0, totalIntrinsicLength);
  if (oracle.closureResidual.norm() > oracle.closureTolerance) {
    throw std::runtime_error(
        "Nonzero-Z4 torus chart oracle rejected orthogonal chart closure.");
  }
  return oracle;
}

std::optional<directional::authority::SourceFaceId>
source_face_for_boundary_occurrence(
    const directional::TriMesh &mesh,
    const directional::geometry::SourceTopologyRegions &sourceAuthority,
    const directional::geometry::GlobalTopologyPlan &plan,
    const directional::geometry::SurfaceBoundaryOccurrenceId &occurrence,
    const directional::authority::NetworkArcId span,
    const directional::authority::SourceEdgeTopologyKey &carrier) {
  const auto region = std::find_if(
      plan.regions().begin(), plan.regions().end(), [&](const auto &candidate) {
        return candidate.id == occurrence.region;
      });
  if (region == plan.regions().end() ||
      occurrence.canonicalBoundaryOccurrenceOrdinal >= region->boundary.size()) {
    return std::nullopt;
  }
  const auto &orientedArc =
      region->boundary[occurrence.canonicalBoundaryOccurrenceOrdinal];
  if (orientedArc.arc != span) return std::nullopt;
  const auto *arc = plan.find_arc(span);
  if (arc == nullptr || arc->kind != directional::geometry::GlobalTopologyArcKind::Mandatory ||
      arc->sourcePath.size() != 1U) {
    return std::nullopt;
  }
  const auto orientedPath = directional::authority::exact_source_path_for_orientation(
      arc->sourcePath, orientedArc.orientation);
  if (orientedPath.size() != 1U) return std::nullopt;
  const auto *pathCarrier =
      std::get_if<directional::authority::SourceEdgeSupport>(
          &orientedPath.front().carrier);
  const auto *first = std::get_if<directional::authority::SourceVertexId>(
      &orientedPath.front().first);
  const auto *second = std::get_if<directional::authority::SourceVertexId>(
      &orientedPath.front().second);
  if (pathCarrier == nullptr || pathCarrier->edge != carrier || first == nullptr ||
      second == nullptr || *first == *second) {
    return std::nullopt;
  }

  std::set<directional::authority::SourceFaceId> activeFaces;
  for (const auto &topology : region->sourceFaces) {
    const auto row = sourceAuthority.row_for_topology(topology);
    if (!row.has_value()) return std::nullopt;
    activeFaces.insert(*row);
  }

  std::optional<directional::authority::SourceFaceId> owner;
  for (const auto candidate : activeFaces) {
    const int face = static_cast<int>(candidate.index());
    bool oriented = false;
    for (int corner = 0; corner < 3; ++corner) {
      if (mesh.F(face, corner) == static_cast<int>(first->index()) &&
          mesh.F(face, (corner + 1) % 3) ==
              static_cast<int>(second->index())) {
        oriented = true;
        break;
      }
    }
    if (!oriented) continue;
    if (owner.has_value()) return std::nullopt;
    owner = candidate;
  }
  return owner;
}

std::vector<ProducedTorusSourceWitness> enumerate_torus_source_witnesses(
    const directional::TriMesh &mesh,
    const directional::fields::CrossFieldResult &sourceCrossField,
    const directional::authority::FieldTransportAtlas &atlas,
    const directional::geometry::SourceTopologyRegions &sourceAuthority,
    const directional::geometry::GlobalTopologyPlan &plan,
    const std::set<directional::authority::SourceEdgeTopologyKey>
        &nonzeroHardCarriers) {
  const auto sourceIncidence =
      directional::geometry::surface_cell_tracing_detail::edge_faces(mesh.F);
  const auto sourceMatchingIndices = directional::geometry::
      surface_cell_tracing_detail::edge_matching_indices(sourceIncidence);

  std::vector<ProducedTorusSourceWitness> candidates;
  for (const auto carrier : nonzeroHardCarriers) {
    for (const auto &region : plan.regions()) {
      std::map<directional::authority::NetworkArcId,
               std::vector<std::pair<std::size_t,
                                     directional::authority::Orientation>>>
          occurrences;
      for (std::size_t ordinal = 0U; ordinal < region.boundary.size(); ++ordinal) {
        const auto &incidence = region.boundary[ordinal];
        const auto *arc = plan.find_arc(incidence.arc);
        if (arc == nullptr ||
            arc->kind != directional::geometry::GlobalTopologyArcKind::Mandatory ||
            arc->sourcePath.size() != 1U) {
          continue;
        }
        const auto *pathCarrier =
            std::get_if<directional::authority::SourceEdgeSupport>(
                &arc->sourcePath.front().carrier);
        if (pathCarrier == nullptr || pathCarrier->edge != carrier) continue;
        occurrences[incidence.arc].push_back({ordinal, incidence.orientation});
      }

      for (const auto &[span, values] : occurrences) {
        if (values.size() != 2U) continue;
        std::optional<std::size_t> forwardOrdinal;
        std::optional<std::size_t> reverseOrdinal;
        for (const auto &[ordinal, orientation] : values) {
          if (orientation == directional::authority::Orientation::Forward) {
            if (forwardOrdinal.has_value()) {
              forwardOrdinal.reset();
              break;
            }
            forwardOrdinal = ordinal;
          } else {
            if (reverseOrdinal.has_value()) {
              reverseOrdinal.reset();
              break;
            }
            reverseOrdinal = ordinal;
          }
        }
        if (!forwardOrdinal.has_value() || !reverseOrdinal.has_value()) continue;

        const directional::geometry::SurfaceBoundaryOccurrenceId fromOccurrence{
            region.id, *forwardOrdinal};
        const directional::geometry::SurfaceBoundaryOccurrenceId toOccurrence{
            region.id, *reverseOrdinal};
        const auto fromFace = source_face_for_boundary_occurrence(
            mesh, sourceAuthority, plan, fromOccurrence, span, carrier);
        const auto toFace = source_face_for_boundary_occurrence(
            mesh, sourceAuthority, plan, toOccurrence, span, carrier);
        if (!fromFace.has_value() || !toFace.has_value() ||
            *fromFace == *toFace) {
          continue;
        }

        const auto sourceRotation = directed_source_transition(
            mesh, sourceCrossField, carrier, *fromFace, *toFace);
        const auto atlasValue =
            atlas.transition_value(carrier, *fromFace, *toFace);
        if (!sourceRotation.has_value() || !atlasValue.has_value() ||
            *sourceRotation == directional::authority::QuarterTurn{} ||
            atlasValue->transport != *sourceRotation) {
          continue;
        }

        const auto *arc = plan.find_arc(span);
        if (arc == nullptr || arc->sourcePath.size() != 1U) continue;
        const auto firstParameter = test_exact_edge_parameter(
            arc->sourcePath.front().first, carrier);
        const auto secondParameter = test_exact_edge_parameter(
            arc->sourcePath.front().second, carrier);
        if (!firstParameter.has_value() || !secondParameter.has_value() ||
            *firstParameter == *secondParameter) {
          continue;
        }
        const auto sourcePathOrientation =
            *firstParameter < *secondParameter
                ? directional::authority::Orientation::Forward
                : directional::authority::Orientation::Reverse;
        const auto transitionIndex = sourceMatchingIndices.find(carrier);
        if (transitionIndex == sourceMatchingIndices.end()) continue;
        const auto transitionId =
            directional::authority::InteriorTransitionId::from_index(
                transitionIndex->second, sourceMatchingIndices.size());
        if (!transitionId) continue;
        directional::authority::GridAutomorphism transport =
            directional::authority::GridAutomorphism::identity();
        transport.rotation = *sourceRotation;
        const auto step = directional::authority::TransitionStep::interior(
            carrier, transitionId.value(), transport, sourcePathOrientation);
        if (!step) continue;
        auto generatorRoute =
            directional::authority::CanonicalRoute::from_observed_steps(
                {step.value()});
        if (generatorRoute.empty() ||
            generatorRoute.composed_transport().value().rotation !=
                *sourceRotation) {
          continue;
        }
        candidates.push_back(ProducedTorusSourceWitness{
            carrier,
            span,
            region.id,
            fromOccurrence,
            toOccurrence,
            *fromFace,
            *toFace,
            *sourceRotation,
            atlasValue->transport,
            sourcePathOrientation,
            std::move(generatorRoute)});
      }
    }
  }
  return candidates;
}

ProducedTorusWitnessFixture make_nonzero_z4_torus_witness_fixture(
    const bool oddFaceGaugeRelabel = false,
    const directional::geometry::SourceSurfaceClassifierOptions &classifier = {}) {
  PhaseFrontFixture fixture;
  const auto meshPath = directional::tests::benchmark_fixture_path(
      "milestone-g/torus.obj");
  if (!directional::readOBJ(meshPath.string(), fixture.mesh)) {
    throw std::runtime_error("Failed to read committed torus fixture.");
  }
  const Eigen::MatrixXd frameRaw = torus_nonzero_z4_raw_field(fixture.mesh);
  // D1 odd face gauge (RA-167 G3): the same physical field with the arms of
  // the half torus at major angle [0, pi) relabelled one quarter turn. A3 and
  // A4 regenerate every transport and face gauge from this source input.
  Eigen::MatrixXd raw = frameRaw;
  if (oddFaceGaugeRelabel) {
    for (int face = 0; face < fixture.mesh.F.rows(); ++face) {
      Eigen::Vector3d centroid = Eigen::Vector3d::Zero();
      for (int corner = 0; corner < 3; ++corner) {
        centroid += fixture.mesh.V.row(fixture.mesh.F(face, corner)).transpose();
      }
      double majorAngle = std::atan2(centroid.y(), centroid.x());
      if (majorAngle < 0.0) majorAngle += 2.0 * std::numbers::pi;
      if (majorAngle >= std::numbers::pi) continue;
      const Eigen::RowVectorXd arms = frameRaw.row(face);
      raw.row(face) << arms.segment(3, 3), arms.segment(6, 3),
          arms.segment(9, 3), arms.segment(0, 3);
    }
  }
  const auto sourceCrossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(fixture.mesh,
                                                                    raw);
  const auto hardEdges = torus_row408_hard_edges(fixture.mesh);
  std::set<directional::authority::SourceEdgeTopologyKey> nonzeroHardCarriers;
  for (const auto &carrier : hardEdges) {
    const auto *transition =
        source_transition_for(fixture.mesh, sourceCrossField, carrier);
    if (transition != nullptr &&
        directional::authority::QuarterTurn::from_integer(
            transition->matching) != directional::authority::QuarterTurn{}) {
      nonzeroHardCarriers.insert(carrier);
    }
  }
  if (nonzeroHardCarriers.empty()) {
    throw std::runtime_error(
        "Torus winding field did not produce a nonzero-Z4 row408 hard edge.");
  }
  const TorusChartAdmissibilityOracle chartOracle =
      validate_nonzero_z4_torus_chart_subject(
          fixture.mesh, frameRaw,
          directional::pipeline::finalize_surface_cell_raw_cross_field(
              fixture.mesh, frameRaw),
          hardEdges);
  (void)chartOracle;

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
  options.surfaceCells.featureMap.cadAbsoluteLowDegrees = 179.0;
  options.surfaceCells.featureMap.cadAbsoluteHighDegrees = 180.0;
  options.surfaceCells.featureMap.organicAbsoluteLowDegrees = 179.0;
  options.surfaceCells.featureMap.organicAbsoluteHighDegrees = 180.0;
  for (const auto &edge : hardEdges) {
    options.surfaceCells.featureMap.userHardEdges.insert(
        {static_cast<int>(edge.first().index()),
         static_cast<int>(edge.second().index())});
  }

  options.surfaceCells.sourceClassifier = classifier;
  const auto result = directional::pipeline::remesh_from_raw_cross_field(
      fixture.mesh.V, fixture.mesh.F, raw, options);
  const auto &snapshots = result.surfaceCellContext.productSnapshots;
  if (!snapshots.hasCrossField || !snapshots.hasSourceSurfaceLabels ||
      !snapshots.fieldTransportAtlas.has_value() ||
      !snapshots.globalTopologyPlan.has_value() ||
      !snapshots.sourceTopologyRegions.has_value() ||
      !result.surfaceCellContext.hasTraceNetwork) {
    throw std::runtime_error(
        "Nonzero-Z4 torus pipeline did not retain source/A3 witness authority" +
        retained_pipeline_first_failure(result));
  }
  fixture.components = snapshots.sourceSurfaceLabels.componentByFace;
  fixture.sheets = snapshots.sourceSurfaceLabels.localSheetByFace;
  fixture.network = snapshots.traceNetwork;
  fixture.fieldTransportAtlas = snapshots.fieldTransportAtlas;
  require_produced(fixture, "torus nonzero-Z4 source witness");

  // D1: enumerate real source/A3 generators before selecting a reciprocal
  // tracer-produced Periodic relation. Source matching alone is insufficient.
  const auto candidates = enumerate_torus_source_witnesses(
      fixture.mesh, sourceCrossField, *snapshots.fieldTransportAtlas,
      *snapshots.sourceTopologyRegions, *snapshots.globalTopologyPlan,
      nonzeroHardCarriers);
  const auto &front = fixture.network.phaseFront.product();
  // Count independent predicates over every real source/A3 candidate.
  std::size_t gaugeFacePairs = 0U;
  std::size_t oddGaugePairs = 0U;
  std::size_t reciprocalTracerPairs = 0U;
  std::size_t holonomyMatchedPairs = 0U;
  std::optional<std::size_t> firstReciprocalHolonomy;
  std::optional<std::size_t> firstOddReciprocalHolonomy;
  std::string candidateReceipt;
  const auto &rotations = front.sourceFaceBranchRotations();
  for (std::size_t i = 0U; i < candidates.size(); ++i) {
    const auto &candidate = candidates[i];
    int delta = -1;
    if (candidate.fromFace.index() < rotations.size() &&
        candidate.toFace.index() < rotations.size()) {
      ++gaugeFacePairs;
      delta = (rotations[candidate.toFace.index()] -
               rotations[candidate.fromFace.index()] + 4) % 4;
      if (delta == 1 || delta == 3) ++oddGaugePairs;
    }

    const directional::geometry::SurfaceFrontEdge *forward = nullptr;
    const directional::geometry::SurfaceFrontEdge *reverse = nullptr;
    for (const auto &edge : front.edges()) {
      if (edge.boundaryKind != SurfaceFrontBoundaryKind::PeriodicCut ||
          !edge.periodicRelation.has_value() ||
          !edge.sharedBoundaryInterval.has_value() ||
          !edge.sharedBoundaryInterval->boundaryOccurrence.has_value() ||
          edge.sharedBoundaryInterval->span != candidate.span) {
        continue;
      }
      if (*edge.sharedBoundaryInterval->boundaryOccurrence ==
              candidate.fromOccurrence &&
          edge.sharedBoundaryInterval->orientation ==
              directional::authority::Orientation::Forward) {
        if (forward != nullptr) { forward = nullptr; break; }
        forward = &edge;
      } else if (*edge.sharedBoundaryInterval->boundaryOccurrence ==
                     candidate.toOccurrence &&
                 edge.sharedBoundaryInterval->orientation ==
                     directional::authority::Orientation::Reverse) {
        if (reverse != nullptr) { reverse = nullptr; break; }
        reverse = &edge;
      }
    }
    const bool reciprocal =
        forward != nullptr && reverse != nullptr &&
        forward->periodicRelation == reverse->periodicRelation &&
        reverse->route == forward->route.reversed();
    if (reciprocal) ++reciprocalTracerPairs;

    bool holonomyMatched = false;
    if (reciprocal) {
      const auto stored = std::find_if(
          front.periodicHolonomies().begin(), front.periodicHolonomies().end(),
          [&](const auto &relation) {
            return relation.id() == *forward->periodicRelation;
          });
      holonomyMatched =
          stored != front.periodicHolonomies().end() &&
          directional::geometry::resolve_periodic_relation_semantic_action(
              *stored, *forward, *reverse).has_value() &&
          (stored->cutRoute() == forward->route ||
           stored->cutRoute().reversed() == forward->route);
      if (holonomyMatched) ++holonomyMatchedPairs;
    }

    candidateReceipt += ";c" + std::to_string(i) + "=" +
        std::to_string(candidate.carrier.first().index()) + "-" +
        std::to_string(candidate.carrier.second().index()) +
        ":delta=" + std::to_string(delta) +
        ";recip=" + (reciprocal ? "1" : "0") +
        ";holo=" + (holonomyMatched ? "1" : "0");
    if (holonomyMatched) {
      if (!firstReciprocalHolonomy.has_value()) firstReciprocalHolonomy = i;
      if ((delta == 1 || delta == 3) &&
          !firstOddReciprocalHolonomy.has_value()) {
        firstOddReciprocalHolonomy = i;
      }
    }
  }
  const auto selected = firstOddReciprocalHolonomy.has_value()
      ? firstOddReciprocalHolonomy : firstReciprocalHolonomy;
  const std::string selectionReceipt =
      "sourceA3Candidates=" + std::to_string(candidates.size()) +
      ";sourceFaceGaugePairs=" + std::to_string(gaugeFacePairs) +
      ";oddFaceGaugePairs=" + std::to_string(oddGaugePairs) +
      ";reciprocalTracerPairs=" + std::to_string(reciprocalTracerPairs) +
      ";holonomyMatchedPairs=" + std::to_string(holonomyMatchedPairs) +
      ";publishedPeriodicHolonomies=" +
          std::to_string(front.periodicHolonomies().size()) +
      ";nonzeroHardCarriers=" + std::to_string(nonzeroHardCarriers.size()) +
      candidateReceipt + ";selected=" +
      (selected.has_value() ? "c" + std::to_string(*selected) : "none");
  if (!selected.has_value()) {
    throw std::runtime_error(
        "No tracer-produced reciprocal periodic torus witness with "
        "an exact source/A3 generator."
        " firstPredicate=periodic-organic-witness-not-found;" +
        selectionReceipt);
  }
  const auto &witness = candidates[*selected];

  const auto *pipelineTransition =
      source_transition_for(fixture.mesh, snapshots.crossField,
                            witness.carrier);
  const auto *sourceTransition =
      source_transition_for(fixture.mesh, sourceCrossField, witness.carrier);
  if (pipelineTransition == nullptr || sourceTransition == nullptr ||
      pipelineTransition->matching != sourceTransition->matching ||
      pipelineTransition->firstFace != sourceTransition->firstFace ||
      pipelineTransition->secondFace != sourceTransition->secondFace) {
    throw std::runtime_error(
        "Pipeline source transition diverged from the pre-finalized witness.");
  }
  return {std::move(fixture), witness, selectionReceipt};
}

const ProducedTorusWitnessFixture &odd_gauge_torus_witness_fixture() {
  static const ProducedTorusWitnessFixture fixture =
      make_nonzero_z4_torus_witness_fixture(true);
  return fixture;
}

const ProducedTorusWitnessFixture &nonzero_z4_torus_witness_fixture() {
  static const ProducedTorusWitnessFixture fixture =
      make_nonzero_z4_torus_witness_fixture();
  return fixture;
}

const ProducedTorusWitnessFixture &sharp_bend_nonzero_z4_torus_witness_fixture() {
  static const ProducedTorusWitnessFixture fixture =
      make_nonzero_z4_torus_witness_fixture(false,
                                            sharp_bend_torus_classifier_options());
  return fixture;
}

AuthoritativePhaseFrontMeshResult materialize(
    const PhaseFrontFixture &fixture, const SurfacePhaseFrontResult &phaseFront) {
  return directional::pipeline::build_authoritative_phase_front_mesh(
      fixture.mesh.V, fixture.mesh.F, phaseFront.product());
}

struct PhaseFrontDraft {
  int gridU = 0;
  int gridV = 0;
  directional::geometry::SourceTopologyRegions sourceAuthority;
  Eigen::MatrixXi sourceFaces;
  std::size_t sourceVertexCount = 0U;
  std::optional<directional::authority::FieldTransportAtlas> sourceAtlas;
  std::vector<directional::geometry::SurfaceIsolationSeamTransportCertificate>
      certificates;
  std::vector<directional::geometry::SurfacePeriodicHolonomy> periodicHolonomies;
  std::vector<directional::geometry::SurfaceBoundedDiskBoundaryPhase>
      boundedDiskBoundaryPhases;
  std::vector<directional::geometry::SurfaceFrontEdge> edges;
  std::vector<directional::geometry::SurfaceFrontEvent> events;
  std::vector<directional::geometry::SurfacePhaseFrontCell> cells;
  std::set<directional::authority::SourceEdgeTopologyKey> hardFeatureEdges;
  std::vector<int> sourceFaceBranchRotations;
  std::vector<directional::geometry::SurfaceHardRailFieldTransition>
      hardRailFieldTransitions;
  std::vector<directional::geometry::SurfaceHardRailRouteCertificate>
      hardRailRouteCertificates;
  // Preserve the complete checked-factory source contract when cloning a
  // produced front. Dropping these A2b/closed-rail inputs turns otherwise
  // meaningful mutation tests into unrelated early provenance failures.
  std::optional<directional::geometry::SurfaceConformityPlanReceipt>
      conformityPlanReceipt;
  directional::geometry::SurfaceHardRailTerminalContacts
      hardRailTerminalContacts;
  directional::geometry::SurfaceHardRailClosedChains hardRailClosedChains;
  directional::geometry::SurfaceHardRailOpenChains hardRailOpenChains;
};
PhaseFrontDraft direct_full_periodic_materializer_draft(); bool action_has_nonzero_turn(const directional::authority::GridAutomorphism &action);
PhaseFrontDraft phase_front_draft(
    const directional::geometry::SurfacePhaseFrontProduct &product) {
  return {product.gridU(),
          product.gridV(),
          product.sourceTopologyRegions(),
          {}, 0U, std::nullopt,
          product.isolationSeamTransportCertificates(),
          product.periodicHolonomies(),
          product.boundedDiskBoundaryPhases(),
          product.edges(),
          product.events(),
          product.cells(),
          product.hardFeatureEdges(),
          product.sourceFaceBranchRotations(),
          product.hardRailFieldTransitions(),
          product.hardRailRouteCertificates(),
          product.conformityPlanReceipt(),
          product.hardRailTerminalContacts(),
          product.hardRailClosedChains(),
          product.hardRailOpenChains()};
}

PhaseFrontDraft phase_front_draft(const SurfacePhaseFrontResult &phaseFront) {
  return phase_front_draft(phaseFront.product());
}

PhaseFrontDraft phase_front_draft(const PhaseFrontFixture &fixture) {
  PhaseFrontDraft draft = phase_front_draft(fixture.network.phaseFront);
  draft.sourceFaces = fixture.mesh.F;
  draft.sourceVertexCount = static_cast<std::size_t>(fixture.mesh.V.rows());
  draft.sourceAtlas = fixture.fieldTransportAtlas;
  return draft;
}

PhaseFrontDraft phase_front_draft(const DirectPeriodicOwnerFixture &fixture) {
  PhaseFrontDraft draft = phase_front_draft(fixture.product);
  draft.sourceFaces = fixture.sourceFaces;
  draft.sourceVertexCount = fixture.sourceVertexCount;
  draft.sourceAtlas = fixture.sourceAtlas;
  return draft;
}

directional::geometry::SurfacePhaseFrontProduct::ConstructionResult
construct_phase_front_product(PhaseFrontDraft draft) {
  return directional::geometry::SurfacePhaseFrontProduct::make(
      draft.gridU, draft.gridV, std::move(draft.sourceAuthority),
      draft.sourceFaces, draft.sourceVertexCount,
      draft.sourceAtlas ? &*draft.sourceAtlas : nullptr,
      std::move(draft.certificates), std::move(draft.periodicHolonomies),
      std::move(draft.boundedDiskBoundaryPhases), std::move(draft.edges),
      std::move(draft.events), std::move(draft.cells),
      std::move(draft.conformityPlanReceipt),
      std::move(draft.hardFeatureEdges),
      std::move(draft.sourceFaceBranchRotations),
      std::move(draft.hardRailFieldTransitions),
      std::move(draft.hardRailRouteCertificates),
      std::move(draft.hardRailTerminalContacts),
      std::move(draft.hardRailClosedChains),
      std::move(draft.hardRailOpenChains));
}

void expect_phase_front_product_error(
    const directional::geometry::SurfacePhaseFrontProduct::ConstructionResult
        &construction,
    const directional::geometry::SurfacePhaseFrontProductErrorCode expected,
    const std::optional<std::string> &expectedSite = std::nullopt) {
  const auto *error =
      std::get_if<directional::geometry::SurfacePhaseFrontProductError>(
          &construction);
  EXPECT_NE(nullptr, error);
  if (error != nullptr) {
    EXPECT_EQ(expected, error->code)
        << describe_phase_front_product_error(*error);
    if (expectedSite.has_value()) {
      EXPECT_EQ(*expectedSite, error->sourceAuthoritySite)
          << describe_phase_front_product_error(*error);
    }
  }
}

TEST(SurfaceCellFactoryRejectionSite, OneFaceGaugePinNamesSourceEdge) {
  const auto &fixture = hard_rail_fixture();
  auto unmodified = phase_front_draft(fixture);
  auto baseline = construct_phase_front_product(unmodified);
  ASSERT_NE(std::get_if<directional::geometry::SurfacePhaseFrontProduct>(&baseline),
            nullptr) << "Unmodified independently sourced draft must construct";

  // Source faces 0 and 1 share diagonal (0,4) inside the left topology region.
  // It is not the hard-rail carrier (1,4) or (4,7).
  const auto interior = test_source_edge_topology(0, 4, 9U);
  ASSERT_FALSE(unmodified.hardFeatureEdges.contains(interior));
  ASSERT_EQ(unmodified.sourceFaces.rows(), 8);
  ASSERT_EQ(unmodified.sourceFaceBranchRotations.size(), 8U);
  auto tampered = std::move(unmodified);
  tampered.sourceFaceBranchRotations[0] =
      (tampered.sourceFaceBranchRotations[0] + 1) % 4;
  auto rejected = construct_phase_front_product(std::move(tampered));
  const auto *error = std::get_if<
      directional::geometry::SurfacePhaseFrontProductError>(&rejected);
  ASSERT_NE(error, nullptr);
  EXPECT_EQ(error->code,
            directional::geometry::SurfacePhaseFrontProductErrorCode::InvalidSourceAuthority);
  EXPECT_EQ(error->sourceAuthoritySite, "gauge-pin-consistency;edge=0,4");
  // Both vertices of the rejected pin edge must lie on the modified face.
  const auto &site = error->sourceAuthoritySite;
  const auto edgePosition = site.find(";edge=");
  ASSERT_NE(edgePosition, std::string::npos) << site;
  const auto separator = site.find(',', edgePosition + 6U);
  ASSERT_NE(separator, std::string::npos) << site;
  const int first = std::stoi(site.substr(edgePosition + 6U,
                                          separator - (edgePosition + 6U)));
  const int second = std::stoi(site.substr(separator + 1U));
  bool firstIsCorner = false;
  bool secondIsCorner = false;
  for (int column = 0; column < 3; ++column) {
    firstIsCorner = firstIsCorner || fixture.mesh.F(0, column) == first;
    secondIsCorner = secondIsCorner || fixture.mesh.F(0, column) == second;
  }
  EXPECT_TRUE(firstIsCorner && secondIsCorner);
}

TEST(SurfaceCellFactoryRejectionSite, RegionGaugeShiftPassesPin) {
  const auto &fixture = hard_rail_fixture();
  auto draft = phase_front_draft(fixture);
  const std::size_t faceCount = draft.sourceAuthority.face_count();
  ASSERT_EQ(faceCount, draft.sourceFaceBranchRotations.size());
  const auto face0 =
      directional::authority::SourceFaceId::from_index(0U, faceCount);
  ASSERT_TRUE(face0.has_value());
  const auto firstRegion = draft.sourceAuthority.region_for_row(face0.value());
  std::size_t shifted = 0U;
  for (std::size_t row = 0U; row < faceCount; ++row) {
    const auto face =
        directional::authority::SourceFaceId::from_index(row, faceCount);
    ASSERT_TRUE(face.has_value());
    if (draft.sourceAuthority.region_for_row(face.value()) == firstRegion) continue;
    draft.sourceFaceBranchRotations[row] =
        (draft.sourceFaceBranchRotations[row] + 1) % 4;
    ++shifted;
  }
  ASSERT_GT(shifted, 0U);
  const auto result = construct_phase_front_product(std::move(draft));
  const auto *error = std::get_if<
      directional::geometry::SurfacePhaseFrontProductError>(&result);
  const auto *product =
      std::get_if<directional::geometry::SurfacePhaseFrontProduct>(&result);
  ASSERT_NE(product, nullptr)
      << (error == nullptr ? "" : error->sourceAuthoritySite);
}

TEST(SurfaceCellFactoryRejectionSite, HardEdgeIsolatingFaceRejectsAtSpan) {
  const auto &fixture = hard_rail_fixture();
  auto draft = phase_front_draft(fixture);
  const std::size_t faceCount = draft.sourceAuthority.face_count();
  const auto face0 =
      directional::authority::SourceFaceId::from_index(0U, faceCount);
  ASSERT_TRUE(face0.has_value());
  const std::size_t region = draft.sourceAuthority.region_for_row(face0.value()).index();
  std::size_t sameRegionPeers = 0U;
  for (std::size_t row = 1U; row < faceCount; ++row) {
    const auto face =
        directional::authority::SourceFaceId::from_index(row, faceCount);
    ASSERT_TRUE(face.has_value());
    sameRegionPeers += draft.sourceAuthority.region_for_row(face.value()) ==
                       draft.sourceAuthority.region_for_row(face0.value());
  }
  ASSERT_GT(sameRegionPeers, 0U) << "face 0 must not be its own region";
  std::size_t isolated = 0U;
  for (int corner = 0; corner < 3; ++corner) {
    const int a = draft.sourceFaces(0, corner);
    const int b = draft.sourceFaces(0, (corner + 1) % 3);
    const auto edge = test_source_edge_topology(a, b, draft.sourceVertexCount);
    if (draft.hardFeatureEdges.contains(edge)) continue;
    std::size_t incidence = 0U;
    for (int face = 0; face < draft.sourceFaces.rows(); ++face) {
      bool hasA = false;
      bool hasB = false;
      for (int col = 0; col < 3; ++col) {
        hasA = hasA || draft.sourceFaces(face, col) == a;
        hasB = hasB || draft.sourceFaces(face, col) == b;
      }
      incidence += hasA && hasB;
    }
    if (incidence == 2U) {
      draft.hardFeatureEdges.insert(edge);
      ++isolated;
    }
  }
  ASSERT_GT(isolated, 0U) << "face 0 must have a non-hard interior edge";
  const auto result = construct_phase_front_product(std::move(draft));
  const auto *error = std::get_if<
      directional::geometry::SurfacePhaseFrontProductError>(&result);
  ASSERT_NE(error, nullptr);
  EXPECT_EQ(error->code,
            directional::geometry::SurfacePhaseFrontProductErrorCode::InvalidSourceAuthority);
  EXPECT_EQ(error->sourceAuthoritySite,
            "gauge-pin-span;region=" + std::to_string(region));
}

TEST(SurfacePhaseFrontProductFactoryAuthority,
     HardRailTransitionNeedsExactlyTwoSourceFaceIncidences) {
  using namespace directional::authority;
  using namespace directional::geometry;
  const auto component = SourceComponentId::from_index(0, 1);
  const auto sheet = IsolationSheetId::from_index(0, 1);
  const auto regionId = TopologyRegionId::from_index(0, 1);
  ASSERT_TRUE(component.has_value());
  ASSERT_TRUE(sheet.has_value());
  ASSERT_TRUE(regionId.has_value());
  const auto hardEdge = test_source_edge_topology(0, 1, 5U);
  const auto absentEdge = test_source_edge_topology(3, 4, 5U);
  const auto railId = HardRailId::from_index(0, 1);
  ASSERT_TRUE(railId.has_value());

  // The checked authority factory accepts a complete row/member bijection
  // independently of a manifoldness check. Three distinct source triangles
  // may therefore share the same edge even when two published faces agree.
  const auto attempt = [&](const std::size_t count,
                           const bool reverseRows,
                           const bool publishTransition,
                           const bool absentRail) {
    std::vector<SourceFaceTopologyKey> rowFaces;
    std::vector<SourceRegionFaceAuthority> regionFaces;
    for (std::size_t index = 0U; index < count; ++index) {
      const auto a = SourceVertexId::from_index(0, 5U);
      const auto b = SourceVertexId::from_index(1, 5U);
      const auto c = SourceVertexId::from_index(
          static_cast<int>(index + 2U), 5U);
      EXPECT_TRUE(a.has_value());
      EXPECT_TRUE(b.has_value());
      EXPECT_TRUE(c.has_value());
      const auto face = SourceFaceTopologyKey::make(
          {a.value(), b.value(), c.value()});
      EXPECT_TRUE(face.has_value());
      rowFaces.push_back(face.value());
      regionFaces.push_back({face.value(), sheet.value()});
    }
    std::sort(regionFaces.begin(), regionFaces.end(),
              [](const auto &left, const auto &right) {
                return left.topology < right.topology;
              });
    const auto region = SurfaceTopologyRegion::make(
        regionId.value(), component.value(), std::move(regionFaces),
        {}, {}, 0, 0);
    EXPECT_TRUE(region.has_value());
    if (reverseRows) std::reverse(rowFaces.begin(), rowFaces.end());
    const auto firstFace = rowFaces.front();
    const auto secondFace = count > 1U
        ? std::optional<SourceFaceTopologyKey>{rowFaces.at(1U)}
        : std::nullopt;
    // Independent synthetic input mesh: the A3 atlas is produced from
    // source triangles and their cross field, never from a route certificate.
    Eigen::MatrixXi sourceFaces(static_cast<int>(count), 3);
    for (std::size_t row = 0U; row < count; ++row) {
      const auto &faceVertices = rowFaces[row].vertices();
      for (int corner = 0; corner < 3; ++corner)
        sourceFaces(static_cast<int>(row), corner) =
            static_cast<int>(faceVertices[static_cast<std::size_t>(corner)].index());
    }
    if (count > 1U) std::swap(sourceFaces(1, 0), sourceFaces(1, 1));
    Eigen::MatrixXd sourceVertices(5, 3);
    sourceVertices << 0.0, 0.0, 0.0,
                      1.0, 0.0, 0.0,
                      0.0, 1.0, 0.0,
                      0.0, -1.0, 0.0,
                      1.0, -1.0, 0.0;
    directional::TriMesh sourceMesh;
    sourceMesh.set_mesh(sourceVertices, sourceFaces);
    const auto sourceField = directional::pipeline::finalize_surface_cell_raw_cross_field(
        sourceMesh, constant_xy_field(static_cast<int>(count)));
    auto source = SourceTopologyRegions::make(
        std::move(rowFaces),
        std::vector<SourceComponentId>(count, component.value()),
        std::vector<IsolationSheetId>(count, sheet.value()),
        {region.value()});
    EXPECT_TRUE(source.has_value());
    auto sourceAtlas = directional::authority::FieldTransportAtlas::make(
        sourceMesh, source.value(), {hardEdge}, sourceField);
    // Positive one-/two-face controls must enter A4 with an independently
    // constructed source-bound A3 atlas, not a null authority pointer.
    if (count <= 2U) {
      EXPECT_TRUE(sourceAtlas.has_value())
          << "One-/two-face rail control requires independent A3";
    }
    std::vector<SurfaceHardRailFieldTransition> transitions;
    if (publishTransition) {
      EXPECT_TRUE(secondFace.has_value());
      if (sourceAtlas && secondFace) {
        const auto from = source.value().row_for_topology(firstFace);
        const auto to = source.value().row_for_topology(secondFace.value());
        if (from && to) {
          const auto transition = sourceAtlas.value().transition_value(
              hardEdge, *from, *to);
          if (transition) transitions.push_back(
              {hardEdge, firstFace, secondFace.value(), transition->transport});
        }
      }
    }
    // The published two-face case must really contain a source A3 carrier.
    // Otherwise it silently duplicates the unissued-carrier control.
    if (count == 2U && publishTransition) {
      EXPECT_EQ(transitions.size(), 1U)
          << "Published carrier requires exact source-bound A3 transport";
    }
    // A hard-feature edge must carry producer-owned open-rail terminals
    // even when no cross-edge transition is published. Without this receipt
    // the checked factory correctly fails at InvalidSourceAuthority before
    // the empty-cells sentinel, making the positive incidence cases vacuous.
    const auto &declaredEdge = absentRail ? absentEdge : hardEdge;
    SurfaceHardRailTerminalContacts terminalContacts;
    terminalContacts.emplace(railId.value(), SurfaceHardRailTerminalContact{
        0, {declaredEdge.first(), declaredEdge.second()}});
    SurfaceHardRailOpenChains openChains;
    openChains.emplace(railId.value(), SurfaceHardRailOpenChain{
        0, {declaredEdge.first(), declaredEdge.second()}});
    const auto construction = SurfacePhaseFrontProduct::make(
        0, 0, std::move(source.value()), sourceFaces,
        static_cast<std::size_t>(sourceVertices.rows()),
        sourceAtlas ? &sourceAtlas.value() : nullptr,
        {}, {}, {}, {}, {}, {},
        std::nullopt, {declaredEdge}, {},
        std::move(transitions), {}, std::move(terminalContacts), {},
        std::move(openChains));
    const auto *error = std::get_if<SurfacePhaseFrontProductError>(
        &construction);
    EXPECT_NE(error, nullptr);
    return error == nullptr ? SurfacePhaseFrontProductErrorCode::InvalidSourceAuthority
                            : error->code;
  };

  for (const bool reverseRows : {false, true}) {
    // A two-face rail passes the rail-authority preflight, reaching the
    // deliberately empty cell-list gate. This is NOT a produced front.
    EXPECT_EQ(attempt(1U, reverseRows, false, false),
              SurfacePhaseFrontProductErrorCode::EmptyCells)
        << "A boundary HardRail with no published cross-edge transition remains valid";
    EXPECT_EQ(attempt(2U, reverseRows, true, false),
              SurfacePhaseFrontProductErrorCode::EmptyCells);
    EXPECT_EQ(attempt(2U, reverseRows, false, false),
              SurfacePhaseFrontProductErrorCode::EmptyCells)
        << "An unissued interior HardRail has no transport to validate";
    // A third incident face must fail earlier at the rail authority gate,
    // regardless of the two faces named by the supplied transition.
    EXPECT_EQ(attempt(3U, reverseRows, true, false),
              SurfacePhaseFrontProductErrorCode::InvalidSourceAuthority);
    EXPECT_EQ(attempt(3U, reverseRows, false, false),
              SurfacePhaseFrontProductErrorCode::InvalidSourceAuthority)
        << "An overfull HardRail without a carrier must also fail closed";
    EXPECT_EQ(attempt(1U, reverseRows, false, true),
              SurfacePhaseFrontProductErrorCode::InvalidSourceAuthority)
        << "A declared but absent HardRail is not a source-owned boundary";
    EXPECT_EQ(attempt(2U, reverseRows, false, true),
              SurfacePhaseFrontProductErrorCode::InvalidSourceAuthority)
        << "An unissued nonexistent HardRail must not reach EmptyCells";
  }
}

TEST(SurfacePhaseFrontProductFactoryAuthority,
     EmptyCellsRejectAtCheckedFactory) {
  PhaseFrontDraft tampered = phase_front_draft(square_fixture());
  ASSERT_FALSE(tampered.cells.empty());
  tampered.cells.clear();
  const auto construction = construct_phase_front_product(std::move(tampered));
  expect_phase_front_product_error(
      construction,
      directional::geometry::SurfacePhaseFrontProductErrorCode::EmptyCells);
}

TEST(SurfacePhaseFrontProductFactoryAuthority,
     EmptyEdgesRejectAtCheckedFactory) {
  PhaseFrontDraft tampered = phase_front_draft(square_fixture());
  ASSERT_FALSE(tampered.cells.empty());
  ASSERT_FALSE(tampered.edges.empty());
  tampered.edges.clear();
  const auto construction = construct_phase_front_product(std::move(tampered));
  expect_phase_front_product_error(
      construction,
      directional::geometry::SurfacePhaseFrontProductErrorCode::EmptyEdges);
}

TEST(SurfacePhaseFrontProductFactoryAuthority,
     DuplicateCellIdentityRejectsAtCheckedFactory) {
  PhaseFrontDraft tampered = phase_front_draft(square_fixture());
  ASSERT_FALSE(tampered.cells.empty());
  tampered.cells.push_back(tampered.cells.front());
  const auto construction = construct_phase_front_product(std::move(tampered));
  expect_phase_front_product_error(
      construction,
      directional::geometry::SurfacePhaseFrontProductErrorCode::DuplicateCellId);
}

TEST(SurfacePhaseFrontProductFactoryAuthority,
     ReorderedCellStoragePreservesTypedEdgeOwnershipAtCheckedFactory) {
  PhaseFrontDraft reordered = phase_front_draft(square_fixture());
  ASSERT_GT(reordered.cells.size(), 1U);
  std::reverse(reordered.cells.begin(), reordered.cells.end());
  const auto construction = construct_phase_front_product(std::move(reordered));
  const auto *product =
      std::get_if<directional::geometry::SurfacePhaseFrontProduct>(&construction);
  ASSERT_NE(nullptr, product);
  EXPECT_EQ(square_fixture().network.phaseFront.product().cells().size(),
            product->cells().size());
  for (const auto &edge : product->edges()) {
    const auto owner = std::find_if(
        product->cells().begin(), product->cells().end(),
        [&](const auto &cell) { return cell.id == edge.filledCell; });
    EXPECT_NE(product->cells().end(), owner);
  }
}

TEST(SurfacePhaseFrontProductFactoryAuthority,
     ForeignEdgeCellRejectsAtCheckedFactory) {
  PhaseFrontDraft tampered = phase_front_draft(square_fixture());
  ASSERT_FALSE(tampered.cells.empty());
  ASSERT_FALSE(tampered.edges.empty());
  const auto foreign = directional::authority::CellId::from_index(
      static_cast<std::int64_t>(tampered.cells.size()),
      tampered.cells.size() + 1U);
  ASSERT_TRUE(foreign.has_value());
  tampered.edges.front().filledCell = foreign.value();
  const auto construction = construct_phase_front_product(std::move(tampered));
  expect_phase_front_product_error(
      construction,
      directional::geometry::SurfacePhaseFrontProductErrorCode::InvalidEdgeCell);
}

TEST(SurfacePhaseFrontProductFactoryAuthority,
     ForeignEventEdgeRejectsAtCheckedFactory) {
  PhaseFrontDraft tampered = phase_front_draft(square_fixture());
  ASSERT_FALSE(tampered.edges.empty());
  directional::geometry::SurfaceFrontEvent malformed;
  malformed.kind = directional::geometry::SurfaceFrontEventKind::BoundaryTermination;
  malformed.firstEdge = static_cast<int>(tampered.edges.size());
  malformed.secondEdge = -1;
  tampered.events.push_back(malformed);
  const auto construction = construct_phase_front_product(std::move(tampered));
  expect_phase_front_product_error(
      construction,
      directional::geometry::SurfacePhaseFrontProductErrorCode::InvalidEventEdge);
}

TEST(SurfacePhaseFrontProductFactoryAuthority,
     DuplicatePeriodicRelationIdentityRejectsAtCheckedFactory) {
  PhaseFrontDraft tampered = phase_front_draft(direct_periodic_owner_fixture());
  ASSERT_GE(tampered.periodicHolonomies.size(), 2U);
  const auto duplicate = tampered.periodicHolonomies.front();
  const auto expectedCarrier = independent_periodic_carrier_identity(
      duplicate.route(), duplicate.cutRoute());
  EXPECT_EQ(expectedCarrier.first, duplicate.id().generator_carrier());
  EXPECT_EQ(expectedCarrier.second, duplicate.id().cut_carrier());
  tampered.periodicHolonomies.push_back(duplicate);

  PhaseFrontDraft reordered = tampered;
  std::reverse(reordered.periodicHolonomies.begin(),
               reordered.periodicHolonomies.end());
  expect_phase_front_product_error(
      construct_phase_front_product(std::move(tampered)),
      directional::geometry::SurfacePhaseFrontProductErrorCode::
          DuplicatePeriodicRelationId);
  expect_phase_front_product_error(
      construct_phase_front_product(std::move(reordered)),
      directional::geometry::SurfacePhaseFrontProductErrorCode::
          DuplicatePeriodicRelationId);
}

TEST(SurfacePhaseFrontProductFactoryAuthority,
     ConflictingPeriodicRelationValueRejectsAtCheckedFactory) {
  PhaseFrontDraft tampered = phase_front_draft(direct_periodic_owner_fixture());
  ASSERT_FALSE(tampered.periodicHolonomies.empty());
  const auto &original = tampered.periodicHolonomies.front();
  const auto expectedCarrier = independent_periodic_carrier_identity(
      original.route(), original.cutRoute());
  EXPECT_EQ(expectedCarrier.first, original.id().generator_carrier());
  EXPECT_EQ(expectedCarrier.second, original.id().cut_carrier());

  auto action = original.action();
  ++action.shift.x;
  auto rebuilt = directional::geometry::SurfacePeriodicHolonomy::make(
      original.sourceTopologyRegion(), action, original.route(),
      original.cutRoute());
  const auto *conflicting =
      std::get_if<directional::geometry::SurfacePeriodicHolonomy>(&rebuilt);
  ASSERT_NE(nullptr, conflicting);
  ASSERT_EQ(original.id(), conflicting->id());
  ASSERT_NE(original.action(), conflicting->action());
  tampered.periodicHolonomies.push_back(*conflicting);

  PhaseFrontDraft reordered = tampered;
  std::reverse(reordered.periodicHolonomies.begin(),
               reordered.periodicHolonomies.end());
  expect_phase_front_product_error(
      construct_phase_front_product(std::move(tampered)),
      directional::geometry::SurfacePhaseFrontProductErrorCode::
          ConflictingPeriodicRelation);
  expect_phase_front_product_error(
      construct_phase_front_product(std::move(reordered)),
      directional::geometry::SurfacePhaseFrontProductErrorCode::
          ConflictingPeriodicRelation);
}

TEST(SurfacePhaseFrontProductFactoryAuthority,
     ForeignPeriodicRelationRegionRejectsAtCheckedFactory) {
  PhaseFrontDraft tampered = phase_front_draft(direct_periodic_owner_fixture());
  ASSERT_FALSE(tampered.periodicHolonomies.empty());
  const auto regionCount = tampered.sourceAuthority.regions().size();
  const auto foreignRegion = directional::authority::TopologyRegionId::from_index(
      static_cast<std::int64_t>(regionCount), regionCount + 1U);
  ASSERT_TRUE(foreignRegion.has_value());
  const auto &original = tampered.periodicHolonomies.front();
  auto rebuilt = directional::geometry::SurfacePeriodicHolonomy::make(
      foreignRegion.value(), original.action(), original.route(),
      original.cutRoute());
  auto *rebuiltValue =
      std::get_if<directional::geometry::SurfacePeriodicHolonomy>(&rebuilt);
  ASSERT_NE(nullptr, rebuiltValue);
  tampered.periodicHolonomies.front() = std::move(*rebuiltValue);
  const auto construction = construct_phase_front_product(std::move(tampered));
  expect_phase_front_product_error(
      construction,
      directional::geometry::SurfacePhaseFrontProductErrorCode::
          InvalidPeriodicRelationRegion);
}

TEST(SurfacePhaseFrontProductFactoryAuthority,
     UnknownPeriodicRelationOwnerRejectsAtCheckedFactory) {
  PhaseFrontDraft tampered = phase_front_draft(direct_periodic_owner_fixture());
  ASSERT_FALSE(tampered.periodicHolonomies.empty());
  ASSERT_FALSE(tampered.edges.empty());
  ASSERT_EQ(SurfaceFrontBoundaryKind::PeriodicCut,
            tampered.edges.front().boundaryKind);
  const auto unknownRoute = test_interior_route(40, 41, 40);
  const auto unknownCutRoute = test_interior_route(42, 43, 41);
  const auto unknownOwner = independent_periodic_relation_id(
      tampered.periodicHolonomies.front().sourceTopologyRegion(), unknownRoute,
      unknownCutRoute);
  ASSERT_TRUE(unknownOwner.has_value());
  const auto expectedCarrier =
      independent_periodic_carrier_identity(unknownRoute, unknownCutRoute);
  EXPECT_EQ(expectedCarrier.first, unknownOwner->generator_carrier());
  EXPECT_EQ(expectedCarrier.second, unknownOwner->cut_carrier());
  ASSERT_TRUE(std::none_of(
      tampered.periodicHolonomies.begin(), tampered.periodicHolonomies.end(),
      [&](const auto &relation) { return relation.id() == unknownOwner.value(); }));
  tampered.edges.front().periodicRelation = unknownOwner.value();
  const auto construction = construct_phase_front_product(std::move(tampered));
  expect_phase_front_product_error(
      construction,
      directional::geometry::SurfacePhaseFrontProductErrorCode::
          MissingPeriodicRelationOwner);
}

TEST(SurfacePhaseFrontProductFactoryAuthority,
     NonReciprocalPeriodicRelationRejectsAtCheckedFactory) {
  PhaseFrontDraft tampered = direct_full_periodic_materializer_draft();
  std::size_t firstIndex = tampered.edges.size();
  for (std::size_t edgeIndex = 0; edgeIndex < tampered.edges.size(); ++edgeIndex) {
    const auto &edge = tampered.edges[edgeIndex];
    if (edge.boundaryKind == SurfaceFrontBoundaryKind::PeriodicCut &&
        edge.oppositeEdge > static_cast<int>(edgeIndex)) {
      firstIndex = edgeIndex;
      break;
    }
  }
  ASSERT_LT(firstIndex, tampered.edges.size());
  const std::size_t secondIndex = static_cast<std::size_t>(
      tampered.edges[firstIndex].oppositeEdge);
  ASSERT_LT(secondIndex, tampered.edges.size());
  const auto &first = tampered.edges[firstIndex];
  const auto beforeCarrier =
      independent_periodic_route_carrier(tampered.edges[secondIndex].route);
  auto expectedReverseCarrier = independent_periodic_route_carrier(first.route);
  std::reverse(expectedReverseCarrier.begin(), expectedReverseCarrier.end());
  EXPECT_EQ(expectedReverseCarrier, beforeCarrier);
  EXPECT_EQ(independent_route_transport(first.route).checked_inverse().value(),
            independent_route_transport(tampered.edges[secondIndex].route));

  tampered.edges[secondIndex].route =
      tamper_route_transport_preserving_carrier(
          tampered.edges[secondIndex].route);
  EXPECT_EQ(beforeCarrier, independent_periodic_route_carrier(
                               tampered.edges[secondIndex].route));
  EXPECT_NE(independent_route_transport(first.route).checked_inverse().value(),
            independent_route_transport(tampered.edges[secondIndex].route));
  expect_phase_front_product_error(
      construct_phase_front_product(std::move(tampered)),
      directional::geometry::SurfacePhaseFrontProductErrorCode::
          NonReciprocalPeriodicRelation);
}

TEST(SurfacePhaseFrontProductFactoryAuthority,
     RepresentationRenumberedPeriodicRelationRejectsAtCheckedFactory) {
  PhaseFrontDraft baseline = direct_full_periodic_materializer_draft();
  std::size_t firstIndex = baseline.edges.size();
  for (std::size_t edgeIndex = 0; edgeIndex < baseline.edges.size(); ++edgeIndex) {
    const auto &edge = baseline.edges[edgeIndex];
    if (edge.boundaryKind == SurfaceFrontBoundaryKind::PeriodicCut &&
        edge.oppositeEdge > static_cast<int>(edgeIndex)) {
      firstIndex = edgeIndex;
      break;
    }
  }
  ASSERT_LT(firstIndex, baseline.edges.size());
  const std::size_t secondIndex =
      static_cast<std::size_t>(baseline.edges[firstIndex].oppositeEdge);
  ASSERT_LT(secondIndex, baseline.edges.size());
  ASSERT_TRUE(baseline.edges[firstIndex].periodicRelation.has_value());
  const auto originalId = *baseline.edges[firstIndex].periodicRelation;
  const auto owner = std::find_if(
      baseline.periodicHolonomies.begin(), baseline.periodicHolonomies.end(),
      [&](const auto &relation) { return relation.id() == originalId; });
  ASSERT_NE(baseline.periodicHolonomies.end(), owner);
  const auto expectedCarrier =
      independent_periodic_carrier_identity(owner->route(), owner->cutRoute());
  EXPECT_EQ(expectedCarrier.first, originalId.generator_carrier());
  EXPECT_EQ(expectedCarrier.second, originalId.cut_carrier());

  auto unusedConstruction = directional::geometry::SurfacePeriodicHolonomy::make(
      owner->sourceTopologyRegion(), owner->action(), owner->cutRoute(),
      owner->route());
  const auto *unused =
      std::get_if<directional::geometry::SurfacePeriodicHolonomy>(
          &unusedConstruction);
  ASSERT_NE(nullptr, unused);
  ASSERT_NE(originalId, unused->id());
  baseline.periodicHolonomies.push_back(*unused);
  const auto baselineConstruction = construct_phase_front_product(baseline);
  ASSERT_NE(nullptr,
            std::get_if<directional::geometry::SurfacePhaseFrontProduct>(
                &baselineConstruction));

  PhaseFrontDraft tampered = baseline;
  tampered.edges[firstIndex].periodicRelation = unused->id();
  tampered.edges[secondIndex].periodicRelation = unused->id();
  PhaseFrontDraft reordered = tampered;
  std::reverse(reordered.periodicHolonomies.begin(),
               reordered.periodicHolonomies.end());
  expect_phase_front_product_error(
      construct_phase_front_product(std::move(tampered)),
      directional::geometry::SurfacePhaseFrontProductErrorCode::
          RepresentationRenumberedPeriodicRelation);
  expect_phase_front_product_error(
      construct_phase_front_product(std::move(reordered)),
      directional::geometry::SurfacePhaseFrontProductErrorCode::
          RepresentationRenumberedPeriodicRelation);
}

SurfacePhaseFrontResult publish_phase_front_draft(PhaseFrontDraft draft) {
  auto construction = construct_phase_front_product(std::move(draft));
  auto *product = std::get_if<directional::geometry::SurfacePhaseFrontProduct>(
      &construction);
  if (product == nullptr) {
    throw std::runtime_error(
        "Malformed phase-front draft rejected at publication;" +
        describe_phase_front_product_error(
            std::get<directional::geometry::SurfacePhaseFrontProductError>(construction)));
  }
  return SurfacePhaseFrontResult::produced(std::move(*product));
}

AuthoritativePhaseFrontMeshResult materialize(
    const PhaseFrontFixture &fixture, PhaseFrontDraft draft) {
  auto construction = construct_phase_front_product(std::move(draft));
  auto *product = std::get_if<directional::geometry::SurfacePhaseFrontProduct>(
      &construction);
  if (product == nullptr) {
    AuthoritativePhaseFrontMeshResult result;
    result.failure = "InvalidPhaseFrontProduct";
    return result;
  }
  return directional::pipeline::build_authoritative_phase_front_mesh(
      fixture.mesh.V, fixture.mesh.F, *product);
}

std::vector<directional::geometry::SelectedRelationPathCertificate>
selected_relation_certificate_signature(
    const directional::geometry::PureQuadMesh &mesh) {
  std::vector<directional::geometry::SelectedRelationPathCertificate> result;
  for (const auto &lineage : mesh.vertexLineage) {
    result.insert(result.end(), lineage.selectedRelationPaths.begin(),
                  lineage.selectedRelationPaths.end());
  }
  std::sort(result.begin(), result.end());
  return result;
}

const directional::geometry::SurfacePeriodicHolonomy *
produced_relation_for_witness(const ProducedTorusWitnessFixture &fixture) {
  const auto &product = fixture.fixture.network.phaseFront.product();
  std::optional<directional::authority::PeriodicRelationId> ownerId;
  bool sawFrom = false;
  bool sawTo = false;
  for (const auto &edge : product.edges()) {
    if (!edge.sharedBoundaryInterval.has_value() ||
        !edge.sharedBoundaryInterval->boundaryOccurrence.has_value() ||
        edge.sharedBoundaryInterval->span != fixture.witness.span) {
      continue;
    }
    const auto occurrence =
        *edge.sharedBoundaryInterval->boundaryOccurrence;
    if (occurrence != fixture.witness.fromOccurrence &&
        occurrence != fixture.witness.toOccurrence) {
      continue;
    }
    if (edge.boundaryKind != SurfaceFrontBoundaryKind::PeriodicCut ||
        !edge.periodicRelation.has_value()) {
      return nullptr;
    }
    if (ownerId.has_value() && *ownerId != *edge.periodicRelation) {
      return nullptr;
    }
    ownerId = *edge.periodicRelation;
    sawFrom = sawFrom || occurrence == fixture.witness.fromOccurrence;
    sawTo = sawTo || occurrence == fixture.witness.toOccurrence;
  }
  if (!ownerId.has_value() || !sawFrom || !sawTo) return nullptr;
  const auto relation = std::find_if(
      product.periodicHolonomies().begin(), product.periodicHolonomies().end(),
      [&](const auto &candidate) { return candidate.id() == *ownerId; });
  return relation == product.periodicHolonomies().end() ? nullptr : &*relation;
}

struct ProducedTorusSemanticPeriodicRelation {
  const directional::geometry::SurfacePeriodicHolonomy *storedRelation = nullptr;
  const directional::geometry::SurfaceFrontEdge *forwardEdge = nullptr;
  const directional::geometry::SurfaceFrontEdge *reverseEdge = nullptr;
  directional::authority::GridAutomorphism semanticAction;
  directional::authority::CanonicalRoute semanticGeneratorRoute;
  bool storageInverted = false;
};

std::optional<ProducedTorusSemanticPeriodicRelation>
produced_semantic_relation_for_witness(
    const ProducedTorusWitnessFixture &fixture) {
  const auto *relation = produced_relation_for_witness(fixture);
  if (relation == nullptr) return std::nullopt;

  const auto &product = fixture.fixture.network.phaseFront.product();
  const directional::geometry::SurfaceFrontEdge *forwardEdge = nullptr;
  const directional::geometry::SurfaceFrontEdge *reverseEdge = nullptr;
  for (const auto &edge : product.edges()) {
    if (edge.periodicRelation != relation->id() ||
        !edge.sharedBoundaryInterval.has_value() ||
        !edge.sharedBoundaryInterval->boundaryOccurrence.has_value() ||
        edge.sharedBoundaryInterval->span != fixture.witness.span) {
      continue;
    }

    const auto occurrence =
        *edge.sharedBoundaryInterval->boundaryOccurrence;
    const auto orientation = edge.sharedBoundaryInterval->orientation;
    if (occurrence == fixture.witness.fromOccurrence &&
        orientation == directional::authority::Orientation::Forward) {
      if (forwardEdge != nullptr) return std::nullopt;
      forwardEdge = &edge;
    } else if (occurrence == fixture.witness.toOccurrence &&
               orientation == directional::authority::Orientation::Reverse) {
      if (reverseEdge != nullptr) return std::nullopt;
      reverseEdge = &edge;
    }
  }
  if (forwardEdge == nullptr || reverseEdge == nullptr) return std::nullopt;

  const auto semanticAction =
      directional::geometry::resolve_periodic_relation_semantic_action(
          *relation, *forwardEdge, *reverseEdge);
  if (!semanticAction.has_value()) return std::nullopt;

  if (relation->cutRoute() == forwardEdge->route) {
    return ProducedTorusSemanticPeriodicRelation{
        relation, forwardEdge, reverseEdge, *semanticAction, relation->route(),
        false};
  }
  if (relation->cutRoute().reversed() == forwardEdge->route) {
    return ProducedTorusSemanticPeriodicRelation{
        relation, forwardEdge, reverseEdge, *semanticAction,
        relation->route().reversed(), true};
  }
  return std::nullopt;
}

bool certificate_references_periodic_relation(
    const std::vector<directional::geometry::SelectedRelationPathCertificate>
        &certificates,
    const directional::authority::PeriodicRelationId id) {
  return std::any_of(
      certificates.begin(), certificates.end(), [&](const auto &certificate) {
        return std::any_of(
            certificate.orderedSteps.begin(), certificate.orderedSteps.end(),
            [&](const auto &step) { return step.periodicRelation == id; });
      });
}

TEST(SurfaceCellTransitionQuotient,
     CellStoragePermutationPreservesOccurrenceAndQuotientAuthority) {
  const auto &fixture = square_fixture();
  PhaseFrontDraft baselineDraft = phase_front_draft(fixture);
  PhaseFrontDraft reorderedDraft = phase_front_draft(fixture);
  ASSERT_GT(reorderedDraft.cells.size(), 1U);
  std::reverse(reorderedDraft.cells.begin(), reorderedDraft.cells.end());

  const auto baseline = materialize(fixture, std::move(baselineDraft));
  const auto reordered = materialize(fixture, std::move(reorderedDraft));
  ASSERT_TRUE(baseline.success) << baseline.failure;
  ASSERT_TRUE(reordered.success) << reordered.failure;

  const auto authoritySignature = [](const auto &result) {
    using Entry = std::pair<
        std::optional<directional::authority::QuotientClassId>,
        std::vector<directional::authority::OccurrenceId>>;
    std::vector<Entry> signature;
    signature.reserve(result.mesh.vertexLineage.size());
    for (const auto &lineage : result.mesh.vertexLineage) {
      signature.emplace_back(lineage.quotientClass, lineage.sourceOccurrences);
    }
    std::sort(signature.begin(), signature.end());
    return signature;
  };

  EXPECT_EQ(authoritySignature(baseline), authoritySignature(reordered));
}

namespace {

const directional::pipeline::SurfaceOccurrence *m6cp3_occurrence_by_id(
    const directional::pipeline::SurfaceOccurrenceComplex &product,
    const directional::authority::OccurrenceId id) {
  const auto found = std::find_if(
      product.occurrences().begin(), product.occurrences().end(),
      [&](const auto &candidate) { return candidate.id == id; });
  return found == product.occurrences().end() ? nullptr : &*found;
}

const directional::pipeline::SurfaceOccurrenceRelation *m6cp3_seam_ordinary(
    const directional::pipeline::SurfaceOccurrenceComplex &product) {
  const auto found = std::find_if(
      product.owned_relations().begin(), product.owned_relations().end(),
      [](const auto &relation) {
        return relation.id.kind ==
                   directional::pipeline::SurfaceOccurrenceRelationKind::OrdinaryFront &&
               relation.evidence.firstEndpointSpan.has_value() &&
               relation.evidence.secondEndpointSpan.has_value() &&
               relation.evidence.firstEndpointSpan->collinearEdge.has_value() &&
               relation.evidence.firstEndpointSpan->collinearEdge ==
                   relation.evidence.secondEndpointSpan->collinearEdge &&
               // Raw/global span sheet-label IDs are not A4's typed wedge
               // incidence proof; neither equality nor inequality selects it.
               relation.evidence.isolationSeamTransportCertificate.has_value();
      });
  return found == product.owned_relations().end() ? nullptr : &*found;
}

// This is a source-produced, axis-aligned seam family, not an A5 record
// constructor. A real reciprocal seam relation must exist before a test can
// select one; no hand-authored relation is accepted as positive evidence.
PhaseFrontFixture make_axis_aligned_isolation_seam_fixture(
    const double targetSize) {
  PhaseFrontFixture fixture;
  Eigen::MatrixXd vertices(6, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 2.0, 0.0, 0.0,
      0.0, 1.0, 0.0, 1.0, 1.0, 0.0, 2.0, 1.0, 0.0;
  Eigen::MatrixXi faces(4, 3);
  faces << 0, 1, 4, 0, 4, 3, 1, 2, 5, 1, 5, 4;
  fixture.mesh.set_mesh(vertices, faces);
  fixture.components = {0, 0, 0, 0};
  fixture.sheets = {0, 0, 1, 1};
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          fixture.mesh, constant_xy_field(faces.rows()));
  directional::geometry::SurfaceCellTracingOptions options;
  options.defaultTargetSize = targetSize;
  options.sourceFaceComponents = fixture.components;
  options.sourceFaceSheets = fixture.sheets;
  // A4 must consume A3 reconstructed from the original complete source field;
  // otherwise the seam-witness search can reject at the null-atlas gate.
  bind_phase_front_fixture_atlas(fixture, crossField, options);
  fixture.network = directional::geometry::build_surface_cell_network(
      fixture.mesh.V, fixture.mesh.F, crossField,
      Eigen::VectorXd::Constant(vertices.rows(), targetSize), options);
  return fixture;
}

std::unique_ptr<PhaseFrontFixture> m6cp3_produced_seam_fixture(
    std::string *searchDiagnostic = nullptr) {
  if (searchDiagnostic != nullptr) searchDiagnostic->clear();
  // Diagnostic only: retain the first missing producer stage for every
  // bounded candidate, instead of losing it in successive `continue`s.
  const auto record = [&](double size, const std::string &cause) {
    if (searchDiagnostic == nullptr) return;
    if (!searchDiagnostic->empty()) *searchDiagnostic += "; ";
    *searchDiagnostic += "size=" + std::to_string(size) + ":" + cause;
  };
  for (const double size : {0.25, 0.5, 1.0}) {
    auto fixture = std::make_unique<PhaseFrontFixture>(
        make_axis_aligned_isolation_seam_fixture(size));
    if (!fixture->network.phaseFront.is_produced()) {
      std::string cause = "A4:" + std::string(
          directional::geometry::surface_phase_front_failure_reason_name(
              fixture->network.phaseFront.rejection_reason()));
      if (const auto *failure = fixture->network.phaseFront.rejection();
          failure != nullptr && !failure->hardRailRouteDiagnostic.empty()) {
        cause += ":" + failure->hardRailRouteDiagnostic;
      }
      record(size, cause);
      continue;
    }
    const auto &front = fixture->network.phaseFront.product();
    const auto a5Construction =
        directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
            fixture->mesh.V, fixture->mesh.F, front);
    const auto *a5 =
        std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
            &a5Construction);
    if (a5 == nullptr) {
      record(size, a5_rejection_message(a5Construction));
      continue;
    }
    const auto *relation = m6cp3_seam_ordinary(*a5);
    if (relation == nullptr) {
      record(size, "A5:no-produced-certified-ordinary-seam");
      continue;
    }
    const auto *first = m6cp3_occurrence_by_id(*a5, relation->id.first);
    const auto *second = m6cp3_occurrence_by_id(*a5, relation->id.second);
    if (first == nullptr || second == nullptr ||
        !relation->evidence.isolationSeamTransportCertificate.has_value()) {
      record(size, "A5:missing-endpoint-or-typed-seam-certificate");
      continue;
    }
    std::vector<directional::authority::IsolationSheetId> shared;
    std::set_intersection(first->cornerWedgeSheets.begin(),
                          first->cornerWedgeSheets.end(),
                          second->cornerWedgeSheets.begin(),
                          second->cornerWedgeSheets.end(),
                          std::back_inserter(shared));
    if (!shared.empty()) {
      record(size, "A5:seam-endpoint-wedge-sheets-overlap");
      continue;
    }
    const auto a6Construction =
        directional::pipeline::SurfaceQuotientProducer::produce(*a5);
    const auto *a6 =
        std::get_if<directional::pipeline::SurfaceQuotientProduct>(
            &a6Construction);
    if (a6 == nullptr) {
      const auto *error = std::get_if<
          directional::pipeline::SurfaceQuotientProductError>(&a6Construction);
      record(size, error == nullptr ? "A6:unexpected-disposition"
          : "A6:" + std::string(
                directional::pipeline::surface_quotient_product_error_name(
                    error->code)));
      continue;
    }
    if (!std::any_of(a6->selected_forest().begin(),
                     a6->selected_forest().end(),
                     [&](const auto &edge) {
                       return edge.relation == relation->id;
                     })) {
      record(size, "A6:certified-seam-not-selected");
      continue;
    }
    const auto a7Construction =
        directional::pipeline::SourceAttachedGeometryProducer::produce(
            fixture->mesh.V, fixture->mesh.F, *a5, *a6);
    if (std::get_if<directional::pipeline::SourceAttachedGeometryProduct>(
            &a7Construction) != nullptr) {
      return fixture;
    }
    const auto *error =
        std::get_if<directional::pipeline::GeometryEmbeddingFailure>(
            &a7Construction);
    record(size, error == nullptr ? "A7:unexpected-disposition"
        : "A7:" + std::string(
              directional::pipeline::geometry_embedding_failure_name(error->code)) +
              ":" + error->site);
  }
  return nullptr;
}

} // namespace

TEST(M6CP3, PeriodicExactA3UnequalFaceGaugeUsesRelationAndOccurrenceAuthority) {
  const auto &fixture = odd_gauge_torus_witness_fixture();
  const auto semantic = produced_semantic_relation_for_witness(fixture);
  ASSERT_TRUE(semantic.has_value());
  ASSERT_NE(semantic->forwardEdge, nullptr);
  ASSERT_NE(semantic->reverseEdge, nullptr);
  const auto &front = fixture.fixture.network.phaseFront.product();
  ASSERT_EQ(front.sourceFaceBranchRotations().size(),
            static_cast<std::size_t>(fixture.fixture.mesh.F.rows()));
  const int fromGauge = front.sourceFaceBranchRotations().at(
      static_cast<std::size_t>(fixture.witness.fromFace.index()));
  const int toGauge = front.sourceFaceBranchRotations().at(
      static_cast<std::size_t>(fixture.witness.toFace.index()));
  const int gaugeDelta = (toGauge - fromGauge + 4) % 4;
  ASSERT_TRUE(gaugeDelta == 1 || gaugeDelta == 3)
      << "D1 requires unequal non-self-inverse face gauge authority"
      << " receipt=" << fixture.selectionReceipt
      << " fromGauge=" << fromGauge << " toGauge=" << toGauge;

  // RA-44 relational-pin negative on the *same* accepted torus product:
  // mutate one source face's chart gauge while preserving the source atlas,
  // transitions, periodic relation and all geometric/front authority.
  ASSERT_TRUE(fixture.fixture.fieldTransportAtlas.has_value());
  const auto checkedGauge = [&](std::vector<int> rotations) {
    return directional::geometry::SurfacePhaseFrontProduct::make(
        front.gridU(), front.gridV(), front.sourceTopologyRegions(),
        fixture.fixture.mesh.F,
        static_cast<std::size_t>(fixture.fixture.mesh.V.rows()),
        &*fixture.fixture.fieldTransportAtlas,
        front.isolationSeamTransportCertificates(), front.periodicHolonomies(),
        front.boundedDiskBoundaryPhases(), front.edges(), front.events(),
        front.cells(), front.conformityPlanReceipt(),
        front.hardFeatureEdges(), std::move(rotations),
        front.hardRailFieldTransitions(), front.hardRailRouteCertificates(),
        front.hardRailTerminalContacts(), front.hardRailClosedChains(), front.hardRailOpenChains());
  };
  const auto originalGaugeProduct = checkedGauge(front.sourceFaceBranchRotations());
  ASSERT_NE(nullptr,
      std::get_if<directional::geometry::SurfacePhaseFrontProduct>(
          &originalGaugeProduct));
  std::vector<int> gaugeTamper = front.sourceFaceBranchRotations();
  const std::size_t tamperedFace = fixture.witness.fromFace.index();
  gaugeTamper[tamperedFace] = (gaugeTamper[tamperedFace] + 1) % 4;
  expect_phase_front_product_error(
      checkedGauge(std::move(gaugeTamper)),
      directional::geometry::SurfacePhaseFrontProductErrorCode::InvalidSourceAuthority);

  const auto endpointGauge = [](const auto &placement, const auto &interval,
                                const auto relationRotation,
                                const auto &published)
      -> std::optional<directional::authority::GridAutomorphism> {
    const auto relationState =
        directional::geometry::make_periodic_relation_endpoint_state(
            placement, interval, relationRotation, published.branchAuthority);
    if (!relationState.has_value() || relationState.value() != published) {
      return std::nullopt;
    }
    // Lattice coordinates are gauge-free; only the branch label carries the
    // local source-face gauge, which must be stripped (RA-168 G3).
    const auto placementBranch = compose(
        published.branchAuthority.localFaceBranchRotation.inverse(),
        directional::authority::QuarterTurn::from_integer(
            placement.branchRotation));
    const auto rotation =
        compose(relationState->branchRotation, placementBranch.inverse());
    return directional::authority::GridAutomorphism{
        rotation,
        directional::authority::checked_subtract(
            relationState->latticeCoordinate,
            directional::authority::checked_rotate(rotation,
                                                   placement.latticeCoordinate)
                .value())
            .value()};
  };
  const auto *forward = semantic->forwardEdge;
  const auto *reverse = semantic->reverseEdge;
  ASSERT_TRUE(forward->sharedBoundaryInterval.has_value());
  ASSERT_TRUE(reverse->sharedBoundaryInterval.has_value());
  ASSERT_TRUE(forward->periodicFromLattice.has_value());
  ASSERT_TRUE(forward->periodicToLattice.has_value());
  ASSERT_TRUE(reverse->periodicFromLattice.has_value());
  ASSERT_TRUE(reverse->periodicToLattice.has_value());
  const auto gammaFrom = endpointGauge(
      forward->fromLattice, *forward->sharedBoundaryInterval,
      semantic->semanticAction.rotation, *forward->periodicFromLattice);
  const auto gammaTo = endpointGauge(
      reverse->toLattice, *reverse->sharedBoundaryInterval,
      semantic->semanticAction.rotation, *reverse->periodicToLattice);
  const auto gammaFromOther = endpointGauge(
      forward->toLattice, *forward->sharedBoundaryInterval,
      semantic->semanticAction.rotation, *forward->periodicToLattice);
  const auto gammaToOther = endpointGauge(
      reverse->fromLattice, *reverse->sharedBoundaryInterval,
      semantic->semanticAction.rotation, *reverse->periodicFromLattice);
  ASSERT_TRUE(gammaFrom.has_value());
  ASSERT_TRUE(gammaTo.has_value());
  ASSERT_TRUE(gammaFromOther.has_value());
  ASSERT_TRUE(gammaToOther.has_value());
  const auto expected = directional::authority::checked_compose(
                            gammaTo->checked_inverse().value(),
                            directional::authority::checked_compose(
                                semantic->semanticAction, *gammaFrom)
                                .value())
                            .value();
  const auto otherPairAction = directional::authority::checked_compose(
                                   gammaToOther->checked_inverse().value(),
                                   directional::authority::checked_compose(
                                       semantic->semanticAction, *gammaFromOther)
                                       .value())
                                   .value();
  EXPECT_EQ(expected, otherPairAction) << "G3 periodic endpoint pairs disagree";
  const auto wrongDirection = directional::authority::checked_compose(
                                  *gammaTo,
                                  directional::authority::checked_compose(
                                      semantic->semanticAction,
                                      gammaFrom->checked_inverse().value())
                                      .value())
                                  .value();
  EXPECT_NE(expected, wrongDirection)
      << "non-self-inverse gauges must kill the wrong Gamma direction";
  // Gauge-free oracle: the placement transport must carry both forward
  // regional-chart lattice coordinates onto their reverse partners.
  EXPECT_EQ(expected.checked_apply(forward->fromLattice.latticeCoordinate).value(),
            reverse->toLattice.latticeCoordinate)
      << "G3 placement transport must map the first endpoint pair";
  EXPECT_EQ(expected.checked_apply(forward->toLattice.latticeCoordinate).value(),
            reverse->fromLattice.latticeCoordinate)
      << "G3 placement transport must map the second endpoint pair";

  auto a5Result = directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
      fixture.fixture.mesh.V, fixture.fixture.mesh.F, front);
  const auto *a5 = std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
      &a5Result);
  ASSERT_NE(a5, nullptr);
  const auto relation = std::find_if(
      a5->owned_relations().begin(), a5->owned_relations().end(),
      [&](const auto &candidate) {
        return candidate.id.kind ==
                   directional::pipeline::SurfaceOccurrenceRelationKind::Periodic &&
               candidate.id.periodicRelation == semantic->storedRelation->id();
      });
  ASSERT_NE(relation, a5->owned_relations().end());
  ASSERT_TRUE(relation->evidence.canonicalTransport.has_value());
  EXPECT_TRUE(relation->evidence.canonicalTransport.value() == expected ||
              relation->evidence.canonicalTransport.value() ==
                  expected.checked_inverse().value());
}

// RA-45: the per-face +U choice is a relational gauge, not an absolute
// geometric observable. A uniform Z4 rotation must leave A6's exact
// relation decisions unchanged even though A4 preserves the input values.
TEST(M6CP3, A6UniformFaceGaugeRotationPreservesRelationOutcome) {
  const auto &fixture = torus_fixture();
  const auto &front = fixture.network.phaseFront.product();
  ASSERT_TRUE(fixture.fieldTransportAtlas.has_value());
  ASSERT_EQ(front.sourceFaceBranchRotations().size(),
            static_cast<std::size_t>(fixture.mesh.F.rows()));
  ASSERT_FALSE(front.sourceFaceBranchRotations().empty());

  auto rotatedGauge = front.sourceFaceBranchRotations();
  for (int &value : rotatedGauge) value = (value + 1) % 4;
  auto rebuilt = directional::geometry::SurfacePhaseFrontProduct::make(
      front.gridU(), front.gridV(), front.sourceTopologyRegions(),
      fixture.mesh.F, static_cast<std::size_t>(fixture.mesh.V.rows()),
      &*fixture.fieldTransportAtlas,
      front.isolationSeamTransportCertificates(), front.periodicHolonomies(),
      front.boundedDiskBoundaryPhases(), front.edges(), front.events(),
      front.cells(), front.conformityPlanReceipt(), front.hardFeatureEdges(),
      std::move(rotatedGauge), front.hardRailFieldTransitions(),
      front.hardRailRouteCertificates(), front.hardRailTerminalContacts(),
      front.hardRailClosedChains(), front.hardRailOpenChains());
  const auto *rotated =
      std::get_if<directional::geometry::SurfacePhaseFrontProduct>(&rebuilt);
  ASSERT_NE(rotated, nullptr) << "uniform Z4 gauge rotation must be accepted";

  const auto originalA5 =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, fixture.mesh.F, front);
  const auto rotatedA5 =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, fixture.mesh.F, *rotated);
  const auto *originalOccurrences =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(&originalA5);
  const auto *rotatedOccurrences =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(&rotatedA5);
  ASSERT_NE(originalOccurrences, nullptr);
  ASSERT_NE(rotatedOccurrences, nullptr);

  const auto hardEdges = torus_row408_hard_edges(fixture.mesh);
  const auto originalA6 =
      directional::pipeline::SurfaceQuotientProducer::produce(*originalOccurrences,
                                                              hardEdges);
  const auto rotatedA6 =
      directional::pipeline::SurfaceQuotientProducer::produce(*rotatedOccurrences,
                                                              hardEdges);
  const auto *originalQuotient =
      std::get_if<directional::pipeline::SurfaceQuotientProduct>(&originalA6);
  const auto *rotatedQuotient =
      std::get_if<directional::pipeline::SurfaceQuotientProduct>(&rotatedA6);
  ASSERT_NE(originalQuotient, nullptr);
  ASSERT_NE(rotatedQuotient, nullptr);
  ASSERT_FALSE(originalQuotient->relation_certificates().empty());
  EXPECT_EQ(originalQuotient->relation_certificates(),
            rotatedQuotient->relation_certificates());
  EXPECT_EQ(originalQuotient->relation_consumptions(),
            rotatedQuotient->relation_consumptions());
  EXPECT_EQ(originalQuotient->selected_forest(),
            rotatedQuotient->selected_forest());
  EXPECT_EQ(originalQuotient->selected_paths(),
            rotatedQuotient->selected_paths());
  EXPECT_EQ(originalQuotient->classed_cells(),
            rotatedQuotient->classed_cells());
}

TEST(M6CP3, HardRailPublishedTauRequiresIncidentSourceFaces) {
  const auto &fixture = nonconstant_hard_rail_fixture();
  PhaseFrontDraft draft = phase_front_draft(fixture);
  ASSERT_FALSE(draft.hardRailFieldTransitions.empty());
  auto &record = draft.hardRailFieldTransitions.front();
  std::optional<directional::authority::SourceFaceTopologyKey> unrelated;
  for (const auto &region : fixture.network.phaseFront.product().sourceTopologyRegions().regions()) {
    for (const auto &face : region.faces()) {
      const auto &vertices = face.topology.vertices();
      if (face.topology == record.secondFace ||
          std::find(vertices.begin(), vertices.end(), record.edge.first()) !=
              vertices.end() ||
          std::find(vertices.begin(), vertices.end(), record.edge.second()) !=
              vertices.end()) continue;
      unrelated = face.topology;
      break;
    }
    if (unrelated.has_value()) break;
  }
  ASSERT_TRUE(unrelated.has_value());
  record.firstFace = *unrelated;
  expect_phase_front_product_error(
      construct_phase_front_product(std::move(draft)),
      directional::geometry::SurfacePhaseFrontProductErrorCode::InvalidSourceAuthority);
}

TEST(M6CP3, HardRailCrossRegionBranchCertificateStripsEndpointFaceGauge) {
  const auto &fixture = nonconstant_hard_rail_fixture();
  const auto &front = fixture.network.phaseFront.product();
  ASSERT_FALSE(front.hardRailRouteCertificates().empty())
      << "D2 requires A4-produced paired route certificates";
  // RA-166 D2 / RA-168 E2: A4 ends each rail side at an interior rail
  // vertex, so the canonical midline representation at source vertex 4 is
  // the R-split: two single-carrier certificates of one rail on its two
  // incident carriers (1,4) and (4,7), each with an R endpoint at 4. A
  // stitched two-carrier route is forbidden; junctions stay unwitnessed (O9).
  namespace A = directional::authority;
  using RouteCertificate = directional::geometry::SurfaceHardRailRouteCertificate;
  using RouteEndpoint =
      directional::geometry::SurfaceHardRailRouteEndpointCertificate;
  using RailTransition = directional::geometry::SurfaceHardRailFieldTransition;
  struct RailVertexSplit {
    std::size_t railVertexEndpoints = 0U;
    std::size_t missingSpokeTransitions = 0U;
    const RouteCertificate *a = nullptr;
    const RouteEndpoint *ea = nullptr;
    const RouteCertificate *b = nullptr;
    const RouteEndpoint *eb = nullptr;
    std::optional<RailTransition> bCross;
    std::optional<A::QuarterTurn> s0;
    std::optional<A::QuarterTurn> s1;
    bool sectorsSeparated = false;
  };
  // The sector transports s0/s1 come from the independently retained A3
  // atlas over the non-hard spokes of vertex 4, never from A4 certificates.
  const auto rail_vertex_split = [](const PhaseFrontFixture &source) {
    RailVertexSplit split;
    const auto &sourceFront = source.network.phaseFront.product();
    const auto &regions = sourceFront.sourceTopologyRegions();
    const auto &F = source.mesh.F;
    const auto vertexCount = static_cast<std::size_t>(source.mesh.V.rows());
    const auto edge_key = [&](const int first, const int second) {
      return A::SourceEdgeTopologyKey::make(
                 A::SourceVertexId::from_index(first, vertexCount).value(),
                 A::SourceVertexId::from_index(second, vertexCount).value())
          .value();
    };
    const auto face_id = [&](const int row) {
      return A::SourceFaceId::from_index(row, static_cast<std::size_t>(F.rows()))
          .value();
    };
    constexpr int railVertex = 4;
    for (const auto &certificate : sourceFront.hardRailRouteCertificates()) {
      for (const auto &endpoint : certificate.endpoints) {
        if (!endpoint.railVertex.has_value() ||
            static_cast<int>(endpoint.railVertex->index()) != railVertex) {
          continue;
        }
        ++split.railVertexEndpoints;
        if (endpoint.terminalCarrier.edge == edge_key(1, 4)) {
          split.a = &certificate;
          split.ea = &endpoint;
        } else if (endpoint.terminalCarrier.edge == edge_key(4, 7)) {
          split.b = &certificate;
          split.eb = &endpoint;
        }
      }
    }
    if (split.ea == nullptr || split.eb == nullptr ||
        !source.fieldTransportAtlas.has_value()) {
      return split;
    }
    const auto &atlas = *source.fieldTransportAtlas;
    std::map<A::SourceFaceTopologyKey,
             std::vector<std::pair<A::SourceFaceTopologyKey, A::QuarterTurn>>>
        star;
    std::vector<int> around;
    for (int row = 0; row < F.rows(); ++row) {
      if (F(row, 0) == railVertex || F(row, 1) == railVertex ||
          F(row, 2) == railVertex) {
        around.push_back(row);
      }
    }
    for (const int i : around) {
      for (const int j : around) {
        if (i == j) continue;
        std::vector<int> shared;
        for (int c = 0; c < 3; ++c)
          for (int d = 0; d < 3; ++d)
            if (F(i, c) == F(j, d)) shared.push_back(F(i, c));
        if (shared.size() != 2U) continue;
        const auto spoke = edge_key(shared[0], shared[1]);
        if (sourceFront.hardFeatureEdges().contains(spoke)) continue;
        const auto transition =
            atlas.transition_value(spoke, face_id(i), face_id(j));
        if (!transition.has_value()) {
          ++split.missingSpokeTransitions;
          continue;
        }
        star[regions.topology_for_row(face_id(i))].push_back(
            {regions.topology_for_row(face_id(j)), transition->transport});
      }
    }
    const auto sector = [&](const A::SourceFaceTopologyKey &from,
                            const A::SourceFaceTopologyKey &to)
        -> std::optional<A::QuarterTurn> {
      std::map<A::SourceFaceTopologyKey, A::QuarterTurn> seen{
          {from, A::QuarterTurn::from_integer(0)}};
      std::vector<A::SourceFaceTopologyKey> pending{from};
      while (!pending.empty()) {
        const auto at = pending.back();
        pending.pop_back();
        for (const auto &[next, transport] : star[at]) {
          if (seen.contains(next)) continue;
          seen[next] = compose(transport, seen[at]);
          pending.push_back(next);
        }
      }
      const auto found = seen.find(to);
      if (found == seen.end()) return std::nullopt;
      return found->second;
    };
    RailTransition bCross = split.eb->terminalCarrier;
    auto s0 = sector(split.ea->terminalCarrier.firstFace, bCross.firstFace);
    if (!s0.has_value()) {
      bCross = RailTransition{bCross.edge, bCross.secondFace, bCross.firstFace,
                              bCross.firstToSecond.inverse()};
      s0 = sector(split.ea->terminalCarrier.firstFace, bCross.firstFace);
    }
    split.bCross = bCross;
    split.s0 = s0;
    split.s1 = sector(split.ea->terminalCarrier.secondFace, bCross.secondFace);
    split.sectorsSeparated =
        !sector(split.ea->terminalCarrier.firstFace, bCross.secondFace)
             .has_value();
    return split;
  };
  const auto require_rail_vertex_split = [](const RailVertexSplit &split) {
    EXPECT_EQ(2U, split.railVertexEndpoints)
        << "an interior rail vertex has exactly two R endpoints";
    ASSERT_NE(split.ea, nullptr)
        << "A4 must publish an R endpoint at 4 on carrier (1,4)";
    ASSERT_NE(split.eb, nullptr)
        << "A4 must publish an R endpoint at 4 on carrier (4,7)";
    EXPECT_NE(split.a, split.b);
    EXPECT_EQ(split.a->rail, split.b->rail)
        << "both R endpoints belong to the same open rail";
    for (const auto *certificate : {split.a, split.b}) {
      EXPECT_EQ(1U, certificate->route.steps().size())
          << "R-split certificates never stitch two carriers";
      EXPECT_TRUE(certificate->junctions.empty())
          << "junction certificates remain unwitnessed (O9)";
    }
    EXPECT_EQ(0U, split.missingSpokeTransitions)
        << "every non-hard spoke of 4 needs an independent A3 transition";
    ASSERT_TRUE(split.s0.has_value());
    ASSERT_TRUE(split.s1.has_value());
    EXPECT_TRUE(split.sectorsSeparated)
        << "the rail must separate the two A3 sectors of vertex 4";
    const auto aCross = split.ea->terminalCarrier.firstToSecond;
    EXPECT_EQ(compose(split.bCross->firstToSecond, *split.s0),
              compose(*split.s1, aCross))
        << "A3 sector paths must commute with both LOCAL rail crossings";
    EXPECT_NE(compose(compose(A::QuarterTurn::from_integer(1),
                              split.bCross->firstToSecond),
                      *split.s0),
              compose(*split.s1, aCross))
        << "a quarter-turn carrier mutation must break the square";
  };
  const auto midline = rail_vertex_split(fixture);
  require_rail_vertex_split(midline);
  if (HasFatalFailure()) return;

  // RA-38: face-row order is not a source-topology identity. Produce a
  // second A4 product from the same 3x3 hard rail with the eight input face
  // rows reversed; the R-split must be independently A4-published again.
  const auto permutedFixture = make_nonconstant_hard_rail_fixture(true);
  const auto &permutedFront = permutedFixture.network.phaseFront.product();
  const auto permutedMidline = rail_vertex_split(permutedFixture);
  require_rail_vertex_split(permutedMidline);
  if (HasFatalFailure()) return;
  const auto typed_crossing = [](const RailTransition &transition) {
    const bool reversed = transition.secondFace < transition.firstFace;
    return std::make_tuple(
        transition.edge,
        reversed ? transition.secondFace : transition.firstFace,
        reversed ? transition.firstFace : transition.secondFace,
        reversed ? transition.firstToSecond.inverse()
                 : transition.firstToSecond);
  };
  EXPECT_EQ(typed_crossing(permutedMidline.ea->terminalCarrier),
            typed_crossing(midline.ea->terminalCarrier));
  EXPECT_EQ(typed_crossing(permutedMidline.eb->terminalCarrier),
            typed_crossing(midline.eb->terminalCarrier))
      << "source-face-row permutation must preserve the typed R-split";

  // Terminal A2b paths are independently A3-authenticated source-star
  // transports, just like the interior radial paths. Canonicalize their
  // oriented typed edges before comparing the original and permuted A4
  // productions: row indices and endpoint route direction are not authority.
  using TerminalStep = std::tuple<
      directional::authority::SourceVertexId,
      directional::authority::SourceEdgeTopologyKey,
      directional::authority::SourceFaceTopologyKey,
      directional::authority::SourceFaceTopologyKey,
      directional::authority::QuarterTurn>;
  const auto collect_attested_terminal_steps = [](
      const PhaseFrontFixture &source, std::multiset<TerminalStep> &steps) {
    ASSERT_TRUE(source.fieldTransportAtlas.has_value());
    const auto &sourceFront = source.network.phaseFront.product();
    const auto &sourceFaces = sourceFront.sourceTopologyRegions();
    const auto &atlas = *source.fieldTransportAtlas;
    ASSERT_TRUE(atlas.matches_source_faces(
        source.mesh.F, sourceFaces,
        static_cast<std::size_t>(source.mesh.V.rows())));
    for (const auto &route : sourceFront.hardRailRouteCertificates()) {
      for (const auto &endpoint : route.endpoints) {
        // I endpoints own no source-star path. T (A2b terminal) and R
        // (interior rail vertex) star paths are both A3-attested (RA-168 E2).
        const auto starVertex = endpoint.terminalVertex.has_value()
                                    ? endpoint.terminalVertex
                                    : endpoint.railVertex;
        if (!starVertex.has_value()) continue;
        for (std::size_t side = 0U; side < 2U; ++side) {
          auto face = side == 0U ? endpoint.firstAttachment
                                 : endpoint.secondAttachment;
          for (const auto &step : endpoint.contactPaths[side]) {
            ASSERT_EQ(step.firstFace, face);
            ASSERT_FALSE(sourceFront.hardFeatureEdges().contains(step.edge));
            ASSERT_TRUE(step.edge.first() == *starVertex ||
                        step.edge.second() == *starVertex);
            const auto first = sourceFaces.row_for_topology(step.firstFace);
            const auto second = sourceFaces.row_for_topology(step.secondFace);
            ASSERT_TRUE(first.has_value());
            ASSERT_TRUE(second.has_value());
            const auto forward = atlas.transition_value(
                step.edge, first.value(), second.value());
            const auto reverse = atlas.transition_value(
                step.edge, second.value(), first.value());
            ASSERT_TRUE(forward.has_value())
                << "A2b nonrail path step is absent from the source A3 atlas";
            ASSERT_TRUE(reverse.has_value())
                << "A2b nonrail path has no reciprocal source A3 step";
            EXPECT_EQ(forward->transport, step.firstToSecond);
            EXPECT_EQ(reverse->transport, forward->transport.inverse());
            const bool inverted = step.secondFace < step.firstFace;
            steps.emplace(*starVertex, step.edge,
                          inverted ? step.secondFace : step.firstFace,
                          inverted ? step.firstFace : step.secondFace,
                          inverted ? step.firstToSecond.inverse()
                                   : step.firstToSecond);
            face = step.secondFace;
          }
          EXPECT_EQ(face, side == 0U ? endpoint.terminalCarrier.firstFace
                                    : endpoint.terminalCarrier.secondFace);
        }
      }
    }
  };
  std::multiset<TerminalStep> terminalSteps;
  std::multiset<TerminalStep> permutedTerminalSteps;
  collect_attested_terminal_steps(fixture, terminalSteps);
  collect_attested_terminal_steps(permutedFixture, permutedTerminalSteps);
  ASSERT_FALSE(terminalSteps.empty())
      << "D2 requires a produced non-direct terminal A2b source-star step";
  EXPECT_EQ(terminalSteps, permutedTerminalSteps)
      << "source-row permutations must preserve typed A2b/A3 terminal steps";

  // Reconstruct with the complete A4 terminal-contact / closed-chain
  // authority. Omitting these optional arguments would silently exercise the
  // legacy attachment==carrier validation instead of the produced A2b germs.
  ASSERT_FALSE(front.hardRailTerminalContacts().empty());
  const auto checkedFactory = [&](const auto &transitions,
                                  const auto &certificates,
                                  const directional::authority::FieldTransportAtlas *atlas) {
    return directional::geometry::SurfacePhaseFrontProduct::make(
        front.gridU(), front.gridV(), front.sourceTopologyRegions(),
        fixture.mesh.F, static_cast<std::size_t>(fixture.mesh.V.rows()), atlas,
        front.isolationSeamTransportCertificates(), front.periodicHolonomies(),
        front.boundedDiskBoundaryPhases(), front.edges(), front.events(),
        front.cells(), front.conformityPlanReceipt(), front.hardFeatureEdges(),
        front.sourceFaceBranchRotations(), transitions, certificates,
        front.hardRailTerminalContacts(), front.hardRailClosedChains(), front.hardRailOpenChains());
  };
  const auto &sourceAtlas = *fixture.fieldTransportAtlas;
  auto accepted = checkedFactory(front.hardRailFieldTransitions(),
                                front.hardRailRouteCertificates(), &sourceAtlas);
  EXPECT_NE(nullptr, std::get_if<directional::geometry::SurfacePhaseFrontProduct>(
                         &accepted))
      << "A4 genuinely produced certificate must survive checked A3 factory";
  // A quarter-turn on the published (4,7) R crossing is a source-authority
  // forgery: the checked factory authenticates it against unchanged A3.
  auto tamperedCertificates = front.hardRailRouteCertificates();
  std::size_t tamperedCrossings = 0U;
  for (auto &certificate : tamperedCertificates) {
    for (auto &endpoint : certificate.endpoints) {
      if (!endpoint.railVertex.has_value() ||
          endpoint.terminalCarrier.edge != midline.eb->terminalCarrier.edge) {
        continue;
      }
      endpoint.terminalCarrier.firstToSecond = compose(
          A::QuarterTurn::from_integer(1), endpoint.terminalCarrier.firstToSecond);
      ++tamperedCrossings;
    }
  }
  ASSERT_EQ(1U, tamperedCrossings);
  expect_phase_front_product_error(
      checkedFactory(front.hardRailFieldTransitions(), tamperedCertificates,
                     &sourceAtlas),
      directional::geometry::SurfacePhaseFrontProductErrorCode::InvalidSourceAuthority,
      "endpoint-carrier;certificate=5;rail=2;endpoint=0;kind=R");
  expect_phase_front_product_error(
      checkedFactory(front.hardRailFieldTransitions(),
                     front.hardRailRouteCertificates(), nullptr),
      directional::geometry::SurfacePhaseFrontProductErrorCode::InvalidSourceAuthority,
      "atlas-binding");
  ASSERT_TRUE(permutedFixture.fieldTransportAtlas.has_value());
  expect_phase_front_product_error(
      checkedFactory(front.hardRailFieldTransitions(),
                     front.hardRailRouteCertificates(),
                     &*permutedFixture.fieldTransportAtlas),
      directional::geometry::SurfacePhaseFrontProductErrorCode::InvalidSourceAuthority,
      "atlas-binding");
  auto tamperedCarriers = front.hardRailFieldTransitions();
  ASSERT_FALSE(tamperedCarriers.empty());
  tamperedCarriers.front().firstToSecond = compose(
      directional::authority::QuarterTurn::from_integer(1),
      tamperedCarriers.front().firstToSecond);
  expect_phase_front_product_error(
      checkedFactory(tamperedCarriers, front.hardRailRouteCertificates(),
                     &sourceAtlas),
      directional::geometry::SurfacePhaseFrontProductErrorCode::InvalidSourceAuthority,
      "rail-transition-a3");

  // The same physical source topology must retain exact owner HardRail chi.
  // Canonicalize each directed transition by its typed source-face topology
  // to avoid a spurious discrepancy when the opposite route orientation is
  // published.
  const auto typed_transport = [](const auto &transition) {
    const bool reversed = transition.secondFace < transition.firstFace;
    return std::make_tuple(
        reversed ? transition.secondFace : transition.firstFace,
        reversed ? transition.firstFace : transition.secondFace,
        reversed ? transition.firstToSecond.inverse()
                 : transition.firstToSecond);
  };
  const auto rail_transport = [&](const auto &published) {
    using Edge = directional::authority::SourceEdgeTopologyKey;
    using Face = directional::authority::SourceFaceTopologyKey;
    using Turn = directional::authority::QuarterTurn;
    std::map<Edge, std::tuple<Face, Face, Turn>> result;
    for (const auto &transition : published.hardRailFieldTransitions())
      result.emplace(transition.edge, typed_transport(transition));
    return result;
  };
  EXPECT_EQ(rail_transport(permutedFront), rail_transport(front))
      << "source-face-row permutation must not alter typed owner-rail chi";

  std::size_t attestedTerminalSteps = 0U;
  for (const auto &route : front.hardRailRouteCertificates()) {
    ASSERT_FALSE(route.route.empty());
    ASSERT_EQ(route.junctions.size() + 1U, route.route.steps().size());
    ASSERT_EQ(route.endpoints[0].terminalCarrier.edge,
              route.route.oriented_steps().front().topology());
    ASSERT_EQ(route.endpoints[1].terminalCarrier.edge,
              route.route.oriented_steps().back().topology());
    for (const auto &endpoint : route.endpoints) {
      // Source-attached endpoints need not lie on the immediate rail carrier
      // face: A2b authenticates the path from the source corner to each side
      // of that carrier. Verify the entire produced chain rather than
      // re-imposing the withdrawn direct-face coincidence assumption.
      for (std::size_t side = 0U; side < 2U; ++side) {
        auto at = side == 0U ? endpoint.firstAttachment
                             : endpoint.secondAttachment;
        for (const auto &step : endpoint.contactPaths[side]) {
          EXPECT_EQ(at, step.firstFace);
          EXPECT_FALSE(front.hardFeatureEdges().contains(step.edge));
          const auto vertex = endpoint.terminalVertex.has_value()
                                  ? endpoint.terminalVertex
                                  : endpoint.railVertex;
          ASSERT_TRUE(vertex.has_value())
              << "only T and R endpoints own source-star contact steps";
          if (endpoint.terminalVertex.has_value()) ++attestedTerminalSteps;
          EXPECT_TRUE(step.edge.first() == *vertex ||
                      step.edge.second() == *vertex);
          at = step.secondFace;
        }
        EXPECT_EQ(at, side == 0U ? endpoint.terminalCarrier.firstFace
                                : endpoint.terminalCarrier.secondFace);
      }
    }
    EXPECT_TRUE(route.junctions.empty())
        << "junction certificates remain unwitnessed (O9)";
  }
  EXPECT_GT(attestedTerminalSteps, 0U)
      << "D2 must certify a produced non-direct A2b terminal attachment";
  auto a5Result = directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
      fixture.mesh.V, fixture.mesh.F, front);
  if (const auto *a5Error =
          std::get_if<directional::pipeline::SurfaceOccurrenceComplexError>(
              &a5Result)) {
    ADD_FAILURE()
        << "unexpected A5 rejection before withdrawn-certificate assertions: "
        << "code="
        << directional::pipeline::surface_occurrence_complex_error_name(
               a5Error->code)
        << " site=SurfaceOccurrenceComplexProducer::produce"
        << " relationKind="
        << (a5Error->relation.has_value()
                ? static_cast<int>(a5Error->relation->kind)
                : -1)
        << " relationFirstCell="
        << (a5Error->relation.has_value()
                ? static_cast<long long>(a5Error->relation->first.cell().index())
                : -1LL)
        << " relationFirstCorner="
        << (a5Error->relation.has_value()
                ? static_cast<int>(
                      a5Error->relation->first.canonical_corner_role())
                : -1)
        << " relationSecondCell="
        << (a5Error->relation.has_value()
                ? static_cast<long long>(a5Error->relation->second.cell().index())
                : -1LL)
        << " relationSecondCorner="
        << (a5Error->relation.has_value()
                ? static_cast<int>(
                      a5Error->relation->second.canonical_corner_role())
                : -1)
        << " hardRail="
        << (a5Error->relation.has_value() &&
                    a5Error->relation->hardRail.has_value()
                ? static_cast<long long>(
                      a5Error->relation->hardRail->index())
                : -1LL);
  }
  const auto *a5 = std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
      &a5Result);
  ASSERT_NE(a5, nullptr);

  const directional::pipeline::SurfaceOccurrenceRelation *witness = nullptr;
  const directional::geometry::SurfaceHardRailRouteCertificate *witnessRoute = nullptr;
  std::size_t witnessEndpoint = 0U;
  std::optional<directional::authority::QuarterTurn> witnessTau;
  std::optional<directional::authority::QuarterTurn> witnessCarrierTau;
  for (const auto &relation : a5->owned_relations()) {
    if (relation.id.kind !=
            directional::pipeline::SurfaceOccurrenceRelationKind::HardRail ||
        !relation.id.hardRail.has_value() ||
        !relation.evidence.firstEndpointFaceGauge.has_value() ||
        !relation.evidence.secondEndpointFaceGauge.has_value() ||
        !relation.evidence.canonicalTransport.has_value()) continue;
    const auto fromFace = relation.evidence.firstEndpointFaceGauge->face;
    const auto toFace = relation.evidence.secondEndpointFaceGauge->face;
    for (const auto &certificate : front.hardRailRouteCertificates()) {
      if (certificate.rail != *relation.id.hardRail ||
          (relation.evidence.equivalence.route != certificate.route &&
           relation.evidence.equivalence.route != certificate.route.reversed()))
        continue;
      for (std::size_t endpointIndex = 0; endpointIndex < 2U; ++endpointIndex) {
        const auto &endpoint = certificate.endpoints[endpointIndex];
        const bool forward = endpoint.firstAttachment == fromFace &&
                             endpoint.secondAttachment == toFace;
        const bool reverse = endpoint.secondAttachment == fromFace &&
                             endpoint.firstAttachment == toFace;
        if (!forward && !reverse) continue;
        // The carrier chi is A4's independently mutable odd-rail witness,
        // whereas the A5 endpoint equation consumes the entire A2b germ:
        // phi(second)^-1 * chi * phi(first).  They need not be equal.
        const auto carrierTau = reverse
            ? endpoint.terminalCarrier.firstToSecond.inverse()
            : endpoint.terminalCarrier.firstToSecond;
        if (carrierTau != directional::authority::QuarterTurn::from_integer(1) &&
            carrierTau != directional::authority::QuarterTurn::from_integer(3))
          continue;
        const auto tau = reverse ? endpoint.attachmentTransport().inverse()
                                 : endpoint.attachmentTransport();
        const auto delta = compose(
            relation.evidence.secondEndpointFaceGauge->localFaceBranchRotation,
            relation.evidence.firstEndpointFaceGauge->localFaceBranchRotation.inverse());
        if (delta == tau) continue;
        witness = &relation;
        witnessRoute = &certificate;
        witnessEndpoint = endpointIndex;
        witnessTau = tau;
        witnessCarrierTau = carrierTau;
        break;
      }
      if (witness != nullptr) break;
    }
    if (witness != nullptr) break;
  }
  ASSERT_NE(witness, nullptr)
      << "D2 requires a produced odd carrier whose complete attached A2b "
         "transport differs from the regional F gauge difference";
  const auto *first = m6cp3_occurrence_by_id(*a5, witness->id.first);
  const auto *second = m6cp3_occurrence_by_id(*a5, witness->id.second);
  ASSERT_NE(first, nullptr);
  ASSERT_NE(second, nullptr);
  EXPECT_NE(first->topologyRegion, second->topologyRegion);
  SCOPED_TRACE("produced HardRail: F_a=" +
               std::to_string(witness->evidence.firstEndpointFaceGauge->localFaceBranchRotation.value()) +
               " F_b=" +
               std::to_string(witness->evidence.secondEndpointFaceGauge->localFaceBranchRotation.value()) +
               " attachedTau=" + std::to_string(witnessTau->value()) +
               " carrierTau=" + std::to_string(witnessCarrierTau->value()) +
               " R_coord=" +
               std::to_string(witness->evidence.canonicalTransport->rotation.value()) +
               " B_a=" + std::to_string(first->placement.lattice.branchRotation) +
               " B_b=" + std::to_string(second->placement.lattice.branchRotation));
  EXPECT_EQ(directional::authority::QuarterTurn::from_integer(
                second->placement.lattice.branchRotation -
                first->placement.lattice.branchRotation),
            compose(witness->evidence.canonicalTransport->rotation,
                    *witnessTau));

  ASSERT_NE(witnessRoute, nullptr);
  const auto &oddCarrier =
      witnessRoute->endpoints[witnessEndpoint].terminalCarrier;
  ASSERT_TRUE(witnessCarrierTau.has_value());
  ASSERT_TRUE(oddCarrier.firstToSecond ==
                  directional::authority::QuarterTurn::from_integer(1) ||
              oddCarrier.firstToSecond ==
                  directional::authority::QuarterTurn::from_integer(3));
  EXPECT_TRUE(witnessCarrierTau.value() == oddCarrier.firstToSecond ||
              witnessCarrierTau.value() == oddCarrier.firstToSecond.inverse());
  // This D2 mutation must start from a valid reconstruction with all A4
  // provenance retained; otherwise an unrelated missing-contact rejection
  // could make the negative appear to pass.
  const auto baselineRebuilt =
      construct_phase_front_product(phase_front_draft(fixture));
  ASSERT_NE(nullptr,
            std::get_if<directional::geometry::SurfacePhaseFrontProduct>(
                &baselineRebuilt))
      << "D2 must reconstruct the genuine producer-owned A2b product";
  PhaseFrontDraft tampered = phase_front_draft(fixture);
  const auto sourceEdge = oddCarrier.edge;
  auto entry = std::find_if(
      tampered.hardRailFieldTransitions.begin(),
      tampered.hardRailFieldTransitions.end(),
      [&](const directional::geometry::SurfaceHardRailFieldTransition &value) {
        return value.edge == sourceEdge;
      });
  ASSERT_NE(entry, tampered.hardRailFieldTransitions.end());
  entry->firstToSecond = entry->firstToSecond.inverse();
  // Preserve the declared route/edge consistency while changing only the
  // A4-owned odd tau. This is an A5 discriminant, not malformed product input.
  for (auto &certificate : tampered.hardRailRouteCertificates) {
    for (auto &endpoint : certificate.endpoints) {
      auto &carrier = endpoint.terminalCarrier;
      if (carrier.edge == sourceEdge)
        carrier.firstToSecond = carrier.firstToSecond.inverse();
    }
  }
  // The checked factory independently authenticates EVERY published rail
  // transition against the unchanged producer A3 atlas (including singleton
  // rails). Reversing an odd carrier is therefore a source-authority forgery
  // and MUST fail at A4, before A5 sees a product. The earlier singleton
  // expectation of an A5 rejection could never be reached under RA-40.
  // A5's positive branch equation is checked against the authentic product
  // above; a separate A5-reachable negative still needs a source-valid
  // witness instead of bypassing this factory gate.
  expect_phase_front_product_error(
      construct_phase_front_product(std::move(tampered)),
      directional::geometry::SurfacePhaseFrontProductErrorCode::InvalidSourceAuthority,
      "rail-transition-a3");

}

TEST(M6CP3, OrdinaryFrontIsolationSeamUsesCoordinateIdentityAndCertifiedSheetTransition) {
  std::string searchDiagnostic;
  const auto candidate = m6cp3_produced_seam_fixture(&searchDiagnostic);
  ASSERT_NE(candidate, nullptr)
      << "D3/D7: bounded axis-aligned real-tracer family produced no "
         "fully certified reciprocal cross-sheet OrdinaryFront: "
      << searchDiagnostic;
  const auto &fixture = *candidate;
  auto a5Result = directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
      fixture.mesh.V, fixture.mesh.F, fixture.network.phaseFront.product());
  const auto *a5 = std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
      &a5Result);
  const auto *a5Error = std::get_if<directional::pipeline::SurfaceOccurrenceComplexError>(
      &a5Result);
  ASSERT_NE(a5, nullptr)
      << "a5 first producer rejection=A5:"
      << (a5Error == nullptr ? "unexpected-disposition"
          : directional::pipeline::surface_occurrence_complex_error_name(a5Error->code));
  const auto *relation = m6cp3_seam_ordinary(*a5);
  ASSERT_NE(relation, nullptr)
      << "D3 requires a real-tracer seam-collinear OrdinaryFront";
  const auto *first = m6cp3_occurrence_by_id(*a5, relation->id.first);
  const auto *second = m6cp3_occurrence_by_id(*a5, relation->id.second);
  ASSERT_NE(first, nullptr);
  ASSERT_NE(second, nullptr);
  EXPECT_EQ(first->placement.lattice.latticeCoordinate,
            second->placement.lattice.latticeCoordinate);
  EXPECT_EQ(first->placement.lattice.scaleLevel,
            second->placement.lattice.scaleLevel);
  auto a6Result = directional::pipeline::SurfaceQuotientProducer::produce(*a5);
  const auto *a6 = std::get_if<directional::pipeline::SurfaceQuotientProduct>(
      &a6Result);
  const auto *a6Error = std::get_if<directional::pipeline::SurfaceQuotientProductError>(
      &a6Result);
  ASSERT_NE(a6, nullptr)
      << "a6 first producer rejection=A6:"
      << (a6Error == nullptr ? "unexpected-disposition"
          : directional::pipeline::surface_quotient_product_error_name(a6Error->code));

  auto records = a5->verification_records();
  auto altered = std::find_if(
      records.ownedRelations.begin(), records.ownedRelations.end(),
      [&](const auto &ownedRelation) { return ownedRelation.id == relation->id; });
  ASSERT_NE(altered, records.ownedRelations.end());
  ASSERT_TRUE(altered->evidence.secondEndpointFaceGauge.has_value());
  altered->evidence.secondEndpointFaceGauge->localFaceBranchRotation = compose(
      directional::authority::QuarterTurn::from_integer(1),
      altered->evidence.secondEndpointFaceGauge->localFaceBranchRotation);
  auto tamperedA5Result =
      directional::pipeline::SurfaceOccurrenceComplexProducer::
          publish_records_for_validation(std::move(records.cells),
                                         std::move(records.occurrences),
                                         std::move(records.ownedRelations));
  const auto *tamperedA5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &tamperedA5Result);
  ASSERT_NE(tamperedA5, nullptr);
  auto rejected = directional::pipeline::SurfaceQuotientProducer::produce(
      *tamperedA5);
  const auto *error =
      std::get_if<directional::pipeline::SurfaceQuotientProductError>(&rejected);
  ASSERT_NE(error, nullptr);
  EXPECT_EQ(error->code,
            directional::pipeline::SurfaceQuotientProductErrorCode::
                RelationCertificateConflict);
}

// A6 must consume the same source-face/wedge certificate direction as A5.
// These mutations preserve the produced seam's topology and transport; only
// the typed endpoint evidence is altered. No global sheet label can repair it.
TEST(M6CP3, A6SeamDirectionRejectsForeignFaceAndWedgeBindings) {
  std::string searchDiagnostic;
  const auto fixture = m6cp3_produced_seam_fixture(&searchDiagnostic);
  ASSERT_NE(fixture, nullptr)
      << "D3/D7 requires a real A4->A5->A6->A7 produced reciprocal seam: "
      << searchDiagnostic;
  auto a5Construction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture->mesh.V, fixture->mesh.F,
          fixture->network.phaseFront.product());
  const auto *a5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &a5Construction);
  ASSERT_NE(a5, nullptr);
  const auto *relation = m6cp3_seam_ordinary(*a5);
  ASSERT_NE(relation, nullptr);
  ASSERT_TRUE(relation->evidence.isolationSeamTransportCertificate.has_value());
  const auto &seam =
      relation->evidence.isolationSeamTransportCertificate.value();
  const auto baseline =
      directional::pipeline::SurfaceQuotientProducer::produce(*a5);
  ASSERT_NE(std::get_if<directional::pipeline::SurfaceQuotientProduct>(
                &baseline), nullptr);

  // A copied A5 relation must not gain a seam direction by passing a source
  // face from the other side, even if the sheet label remains unchanged.
  auto swappedRecords = a5->verification_records();
  auto swapped = std::find_if(
      swappedRecords.ownedRelations.begin(),
      swappedRecords.ownedRelations.end(),
      [&](const auto &candidate) { return candidate.id == relation->id; });
  ASSERT_NE(swapped, swappedRecords.ownedRelations.end());
  ASSERT_TRUE(swapped->evidence.firstEndpointSpan.has_value());
  auto &swappedFace =
      swapped->evidence.firstEndpointSpan->interiorBinding.face;
  ASSERT_TRUE(swappedFace == seam.firstFace() ||
              swappedFace == seam.secondFace());
  swappedFace = swappedFace == seam.firstFace() ? seam.secondFace()
                                                 : seam.firstFace();
  auto malformedFace = directional::pipeline::SurfaceOccurrenceComplexProducer::
      publish_records_for_validation(std::move(swappedRecords.cells),
                                     std::move(swappedRecords.occurrences),
                                     std::move(swappedRecords.ownedRelations));
  const auto *faceA5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &malformedFace);
  ASSERT_NE(faceA5, nullptr);
  auto faceResult =
      directional::pipeline::SurfaceQuotientProducer::produce(*faceA5);
  const auto *faceError =
      std::get_if<directional::pipeline::SurfaceQuotientProductError>(
          &faceResult);
  ASSERT_NE(faceError, nullptr);
  EXPECT_EQ(faceError->code,
            directional::pipeline::SurfaceQuotientProductErrorCode::
                InvalidIsolationEvidence);

  // A selected face that is absent from its own certified corner-wedge
  // bindings cannot be reinterpreted from a global/other-side sheet.
  auto missingWedgeRecords = a5->verification_records();
  const auto firstId = relation->id.first;
  const auto firstSpan = relation->evidence.firstEndpointSpan;
  ASSERT_TRUE(firstSpan.has_value());
  auto occurrence = std::find_if(
      missingWedgeRecords.occurrences.begin(),
      missingWedgeRecords.occurrences.end(),
      [&](const auto &candidate) { return candidate.id == firstId; });
  ASSERT_NE(occurrence, missingWedgeRecords.occurrences.end());
  const auto binding = firstSpan->interiorBinding;
  const auto entry = std::find(occurrence->cornerWedgeBindings.begin(),
                               occurrence->cornerWedgeBindings.end(), binding);
  ASSERT_NE(entry, occurrence->cornerWedgeBindings.end());
  occurrence->cornerWedgeBindings.erase(entry);
  auto missingWedge = directional::pipeline::SurfaceOccurrenceComplexProducer::
      publish_records_for_validation(std::move(missingWedgeRecords.cells),
                                     std::move(missingWedgeRecords.occurrences),
                                     std::move(missingWedgeRecords.ownedRelations));
  const auto *wedgeA5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &missingWedge);
  ASSERT_NE(wedgeA5, nullptr);
  auto wedgeResult =
      directional::pipeline::SurfaceQuotientProducer::produce(*wedgeA5);
  const auto *wedgeError =
      std::get_if<directional::pipeline::SurfaceQuotientProductError>(
          &wedgeResult);
  ASSERT_NE(wedgeError, nullptr);
  EXPECT_EQ(wedgeError->code,
            directional::pipeline::SurfaceQuotientProductErrorCode::
                InvalidIsolationEvidence);
}

TEST(M6CP3, A5ChartBarriersConsumeTypedHardFeatureAuthorityAcrossRelationKinds) {
  const auto hasTransitionAcross = [](const auto &graph, const auto &edge) {
    return std::any_of(graph.transitions().begin(), graph.transitions().end(),
                       [&](const auto &transition) {
                         return transition.sharedEntity.edge == edge;
                       });
  };
  const auto verifyBlocked = [&](const auto &graph, const auto &edge) {
    EXPECT_TRUE(graph.is_hard_edge(static_cast<int>(edge.first().index()),
                                   static_cast<int>(edge.second().index())));
    EXPECT_FALSE(hasTransitionAcross(graph, edge));
  };

  const auto &torus = torus_fixture();
  const auto expectedHard = torus_row408_hard_edges(torus.mesh);
  const auto &front = torus.network.phaseFront.product();
  EXPECT_EQ(front.hardFeatureEdges(), expectedHard);
  directional::geometry::SourceChartTransitionGraph torusGraph(
      torus.mesh.F, front.sourceTopologyRegions(), front.hardFeatureEdges());
  ASSERT_TRUE(torusGraph.available());
  ASSERT_EQ(expectedHard.size(), 18U);
  for (const auto &edge : expectedHard) verifyBlocked(torusGraph, edge);

  auto baselineResult =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          torus.mesh.V, torus.mesh.F, front);
  const auto *baseline =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &baselineResult);
  const auto *baselineError =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplexError>(
          &baselineResult);
  ASSERT_NE(baseline, nullptr)
      << "D5 torus A5 first rejection="
      << (baselineError != nullptr
              ? std::string(directional::pipeline::
                                surface_occurrence_complex_error_name(
                                    baselineError->code))
              : std::string("no-typed-A5-error"))
      << ";hardFeatureEdges=" << front.hardFeatureEdges().size()
      << ";periodicHolonomies=" << front.periodicHolonomies().size();

  const directional::pipeline::SurfaceOccurrenceRelation *periodicBarrier = nullptr;
  std::optional<directional::authority::SourceEdgeTopologyKey> removedCarrier;
  for (const auto &relation : baseline->owned_relations()) {
    if (relation.id.kind !=
            directional::pipeline::SurfaceOccurrenceRelationKind::Periodic ||
        !relation.evidence.firstEndpointSpan.has_value() ||
        !relation.evidence.firstEndpointSpan->collinearEdge.has_value()) {
      continue;
    }
    const auto carrier = relation.evidence.firstEndpointSpan->collinearEdge.value();
    if (expectedHard.contains(carrier)) {
      periodicBarrier = &relation;
      removedCarrier = carrier;
      break;
    }
  }
  ASSERT_NE(periodicBarrier, nullptr)
      << "D4 requires a produced PeriodicCut carrier that is also a typed hard feature";
  ASSERT_TRUE(removedCarrier.has_value());
  verifyBlocked(torusGraph, *removedCarrier);

  auto withoutPeriodicBarrier = front.hardFeatureEdges();
  ASSERT_EQ(withoutPeriodicBarrier.erase(*removedCarrier), 1U);
  directional::geometry::SourceChartTransitionGraph torusWithoutBarrier(
      torus.mesh.F, front.sourceTopologyRegions(), withoutPeriodicBarrier);
  ASSERT_TRUE(torusWithoutBarrier.available());
  EXPECT_FALSE(torusWithoutBarrier.is_hard_edge(
      static_cast<int>(removedCarrier->first().index()),
      static_cast<int>(removedCarrier->second().index())));
  EXPECT_TRUE(hasTransitionAcross(torusWithoutBarrier, *removedCarrier))
      << "removing the typed Periodic-carried barrier must restore the exact "
         "source-face transition across that carrier";

  const auto &rail = hard_rail_fixture();
  const auto &railFront = rail.network.phaseFront.product();
  directional::geometry::SourceChartTransitionGraph railGraph(
      rail.mesh.F, railFront.sourceTopologyRegions(), railFront.hardFeatureEdges());
  ASSERT_TRUE(railGraph.available());
  auto railA5Result =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          rail.mesh.V, rail.mesh.F, railFront);
  const auto *railA5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(&railA5Result);
  const auto *railA5Error = std::get_if<directional::pipeline::SurfaceOccurrenceComplexError>(
      &railA5Result);
  ASSERT_NE(railA5, nullptr)
      << "railA5 first producer rejection=A5:"
      << (railA5Error == nullptr ? "unexpected-disposition"
          : directional::pipeline::surface_occurrence_complex_error_name(railA5Error->code));
  std::size_t hardRailCarrierCount = 0U;
  for (const auto &relation : railA5->owned_relations()) {
    if (relation.id.kind !=
        directional::pipeline::SurfaceOccurrenceRelationKind::HardRail) {
      continue;
    }
    for (const auto *span : {relation.evidence.firstEndpointSpan.has_value()
                                 ? &relation.evidence.firstEndpointSpan.value()
                                 : nullptr,
                             relation.evidence.secondEndpointSpan.has_value()
                                 ? &relation.evidence.secondEndpointSpan.value()
                                 : nullptr}) {
      if (span == nullptr || !span->collinearEdge.has_value()) continue;
      ++hardRailCarrierCount;
      EXPECT_TRUE(railFront.hardFeatureEdges().contains(*span->collinearEdge));
      verifyBlocked(railGraph, *span->collinearEdge);
    }
  }
  ASSERT_GT(hardRailCarrierCount, 0U)
      << "every produced HardRail carrier must be represented by typed hard-feature authority";

  const auto validRailFrontResult =
      construct_phase_front_product(phase_front_draft(rail));
  ASSERT_TRUE(std::holds_alternative<directional::geometry::SurfacePhaseFrontProduct>(
      validRailFrontResult));
  PhaseFrontDraft missingRailAuthority = phase_front_draft(rail);
  missingRailAuthority.hardFeatureEdges.clear();
  auto missingRailFrontResult =
      construct_phase_front_product(std::move(missingRailAuthority));
  const auto *missingRailError =
      std::get_if<directional::geometry::SurfacePhaseFrontProductError>(
          &missingRailFrontResult);
  ASSERT_NE(missingRailError, nullptr);
  EXPECT_EQ(missingRailError->code,
            directional::geometry::SurfacePhaseFrontProductErrorCode::
                InvalidSourceAuthority);
  EXPECT_EQ(missingRailError->sourceAuthoritySite, "open-rail-chain");

  // D5 needs ordinary sides that cross a typed interior source transition;
  // the two-face square has none, so use the transition-domain fixture.
  const auto &square = transition_domain_fixture();
  const auto &squareFront = square.network.phaseFront.product();
  directional::geometry::SourceChartTransitionGraph squareGraph(
      square.mesh.F, squareFront.sourceTopologyRegions(),
      squareFront.hardFeatureEdges());
  ASSERT_TRUE(squareGraph.available());
  // D5 must select an A5-published reciprocal OrdinaryFront relation, not
  // merely an unpaired A4 side whose boundaryKind happens to be ordinary.
  const auto squareA5Result =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          square.mesh.V, square.mesh.F, squareFront);
  const auto *squareA5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &squareA5Result);
  const auto *squareA5Error = std::get_if<directional::pipeline::SurfaceOccurrenceComplexError>(
      &squareA5Result);
  ASSERT_NE(squareA5, nullptr)
      << "squareA5 first producer rejection=A5:"
      << (squareA5Error == nullptr ? "unexpected-disposition"
          : directional::pipeline::surface_occurrence_complex_error_name(squareA5Error->code));
  PhaseFrontDraft marked = phase_front_draft(square);
  std::optional<directional::authority::SourceEdgeTopologyKey> ordinaryCarrier;
  std::optional<directional::authority::SourceEdgeTopologyKey> unaffectedCarrier;
  for (const auto &relation : squareA5->owned_relations()) {
    if (relation.id.kind !=
            directional::pipeline::SurfaceOccurrenceRelationKind::OrdinaryFront ||
        relation.firstFrontEdge < 0 || relation.secondFrontEdge < 0 ||
        relation.firstFrontEdge >= static_cast<int>(marked.edges.size()) ||
        relation.secondFrontEdge >= static_cast<int>(marked.edges.size())) {
      continue;
    }
    const auto &edge = marked.edges[static_cast<std::size_t>(relation.firstFrontEdge)];
    const auto &reciprocal =
        marked.edges[static_cast<std::size_t>(relation.secondFrontEdge)];
    // A4/A5 contract: an OrdinaryInterior side has an empty boundary route;
    // its source crossings are the owner cell's boundary-path entry routes.
    if (edge.boundaryKind != SurfaceFrontBoundaryKind::OrdinaryInterior ||
        reciprocal.boundaryKind != SurfaceFrontBoundaryKind::OrdinaryInterior ||
        edge.oppositeEdge != relation.secondFrontEdge ||
        reciprocal.oppositeEdge != relation.firstFrontEdge ||
        !edge.route.empty() || !reciprocal.route.empty()) {
      continue;
    }
    const auto sideCrossings =
        [&](const directional::geometry::SurfaceFrontEdge &side) {
          std::multiset<directional::authority::SourceEdgeTopologyKey> keys;
          for (const auto &cell : marked.cells) {
            if (cell.id != side.filledCell) continue;
            for (const auto &segment :
                 cell.boundaryPaths[static_cast<std::size_t>(side.filledSide)])
              for (const auto &step : segment.entryRoute.oriented_steps())
                keys.insert(step.topology());
          }
          return keys;
        };
    const auto crossings = sideCrossings(edge);
    if (crossings.empty() || crossings != sideCrossings(reciprocal)) continue;
    for (const auto &carrier : crossings) {
      if (marked.hardFeatureEdges.contains(carrier) ||
          !hasTransitionAcross(squareGraph, carrier)) {
        continue;
      }
      for (const auto &transition : squareGraph.transitions()) {
        if (transition.sharedEntity.edge != carrier &&
            !marked.hardFeatureEdges.contains(transition.sharedEntity.edge)) {
          ordinaryCarrier = carrier;
          unaffectedCarrier = transition.sharedEntity.edge;
          break;
        }
      }
      if (ordinaryCarrier.has_value()) break;
    }
    if (ordinaryCarrier.has_value()) break;
  }
  ASSERT_TRUE(ordinaryCarrier.has_value())
      << "D5 requires a real reciprocal A5 OrdinaryFront whose A4 boundary "
         "paths cross an eligible interior source transition, plus an "
         "unrelated live carrier";
  ASSERT_TRUE(unaffectedCarrier.has_value());
  marked.hardFeatureEdges.insert(*ordinaryCarrier);
  directional::geometry::SourceChartTransitionGraph squareMarkedGraph(
      square.mesh.F, marked.sourceAuthority, marked.hardFeatureEdges);
  ASSERT_TRUE(squareMarkedGraph.available());
  verifyBlocked(squareMarkedGraph, *ordinaryCarrier);
  EXPECT_TRUE(hasTransitionAcross(squareMarkedGraph, *unaffectedCarrier));
}

TEST(M6CP3, ProducedSeamCollinearOrdinaryFrontRequiresExactCrossSheetTransition) {
  std::string searchDiagnostic;
  const auto candidate = m6cp3_produced_seam_fixture(&searchDiagnostic);
  ASSERT_NE(candidate, nullptr)
      << "D3/D7: bounded axis-aligned real-tracer family produced no "
         "fully certified reciprocal cross-sheet OrdinaryFront: "
      << searchDiagnostic;
  const auto &fixture = *candidate;
  auto a5Result = directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
      fixture.mesh.V, fixture.mesh.F, fixture.network.phaseFront.product());
  const auto *a5 = std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
      &a5Result);
  const auto *a5Error = std::get_if<directional::pipeline::SurfaceOccurrenceComplexError>(
      &a5Result);
  ASSERT_NE(a5, nullptr)
      << "a5 first producer rejection=A5:"
      << (a5Error == nullptr ? "unexpected-disposition"
          : directional::pipeline::surface_occurrence_complex_error_name(a5Error->code));
  const auto *relation = m6cp3_seam_ordinary(*a5);
  ASSERT_NE(relation, nullptr);
  const auto *first = m6cp3_occurrence_by_id(*a5, relation->id.first);
  const auto *second = m6cp3_occurrence_by_id(*a5, relation->id.second);
  ASSERT_NE(first, nullptr);
  ASSERT_NE(second, nullptr);
  std::vector<directional::authority::IsolationSheetId> shared;
  std::set_intersection(first->cornerWedgeSheets.begin(),
                        first->cornerWedgeSheets.end(),
                        second->cornerWedgeSheets.begin(),
                        second->cornerWedgeSheets.end(),
                        std::back_inserter(shared));
  ASSERT_TRUE(shared.empty())
      << "D7 witness must have disjoint endpoint sheet sets";

  auto a6Result = directional::pipeline::SurfaceQuotientProducer::produce(*a5);
  const auto *a6 = std::get_if<directional::pipeline::SurfaceQuotientProduct>(
      &a6Result);
  const auto *a6Error = std::get_if<directional::pipeline::SurfaceQuotientProductError>(
      &a6Result);
  ASSERT_NE(a6, nullptr)
      << "a6 first producer rejection=A6:"
      << (a6Error == nullptr ? "unexpected-disposition"
          : directional::pipeline::surface_quotient_product_error_name(a6Error->code));
  const bool selected = std::any_of(
      a6->selected_forest().begin(), a6->selected_forest().end(),
      [&](const auto &edge) { return edge.relation == relation->id; });
  ASSERT_TRUE(selected);
  auto a7Result = directional::pipeline::SourceAttachedGeometryProducer::produce(
      fixture.mesh.V, fixture.mesh.F, *a5, *a6);
  ASSERT_NE(std::get_if<directional::pipeline::SourceAttachedGeometryProduct>(
                &a7Result),
            nullptr);

  auto records = a5->verification_records();
  auto altered = std::find_if(
      records.ownedRelations.begin(), records.ownedRelations.end(),
      [&](const auto &ownedRelation) { return ownedRelation.id == relation->id; });
  ASSERT_NE(altered, records.ownedRelations.end());
  altered->evidence.firstSideIsolationEvidence.clear();
  altered->evidence.secondSideIsolationEvidence.clear();
  altered->evidence.equivalence.isolationTransitions.clear();
  auto tamperedA5Result =
      directional::pipeline::SurfaceOccurrenceComplexProducer::
          publish_records_for_validation(std::move(records.cells),
                                         std::move(records.occurrences),
                                         std::move(records.ownedRelations));
  const auto *tamperedA5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &tamperedA5Result);
  ASSERT_NE(tamperedA5, nullptr);
  auto rejected = directional::pipeline::SourceAttachedGeometryProducer::produce(
      fixture.mesh.V, fixture.mesh.F, *tamperedA5, *a6);
  const auto *failure =
      std::get_if<directional::pipeline::GeometryEmbeddingFailure>(&rejected);
  ASSERT_NE(failure, nullptr);
  EXPECT_EQ(failure->code,
            directional::pipeline::GeometryEmbeddingFailureCode::
                UncertifiedCrossSheetBinding);
  EXPECT_EQ(failure->site, "cross-sheet");
}

namespace {

// Every negative starts with an A5/A6/A7-produced D7 seam. A7 consumes the
// original immutable A6 forest, so its rejection is not masked by A6's earlier
// independent guards on the deliberately tampered A5 records.
template <typename Tamper, typename A6Oracle>
void check_d7_certified_seam_negative(const Tamper &tamper,
                                       const A6Oracle &checkA6,
                                       const char *expectedSite,
                                       bool expectRelationFirstLocus = false) {
  std::string searchDiagnostic;
  const auto fixture = m6cp3_produced_seam_fixture(&searchDiagnostic);
  ASSERT_NE(fixture, nullptr) << searchDiagnostic;
  const auto a5Construction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture->mesh.V, fixture->mesh.F,
          fixture->network.phaseFront.product());
  const auto *a5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &a5Construction);
  ASSERT_NE(a5, nullptr);
  const auto *relation = m6cp3_seam_ordinary(*a5);
  ASSERT_NE(relation, nullptr);
  ASSERT_TRUE(relation->evidence.isolationSeamTransportCertificate.has_value());
  const auto *first = m6cp3_occurrence_by_id(*a5, relation->id.first);
  const auto *second = m6cp3_occurrence_by_id(*a5, relation->id.second);
  ASSERT_NE(first, nullptr);
  ASSERT_NE(second, nullptr);
  const auto a6Construction =
      directional::pipeline::SurfaceQuotientProducer::produce(*a5);
  const auto *a6 =
      std::get_if<directional::pipeline::SurfaceQuotientProduct>(
          &a6Construction);
  ASSERT_NE(a6, nullptr);
  ASSERT_TRUE(std::any_of(a6->selected_forest().begin(),
                          a6->selected_forest().end(), [&](const auto &edge) {
                            return edge.relation == relation->id;
                          }));
  const auto positive =
      directional::pipeline::SourceAttachedGeometryProducer::produce(
          fixture->mesh.V, fixture->mesh.F, *a5, *a6);
  ASSERT_NE(std::get_if<directional::pipeline::SourceAttachedGeometryProduct>(
                &positive), nullptr);

  auto records = a5->verification_records();
  auto altered = std::find_if(records.ownedRelations.begin(),
                              records.ownedRelations.end(),
                              [&](const auto &entry) {
                                return entry.id == relation->id;
                              });
  ASSERT_NE(altered, records.ownedRelations.end());
  tamper(records, *altered, *relation, *first, *second);
  if (::testing::Test::HasFatalFailure()) return;
  const auto tamperedConstruction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::
          publish_records_for_validation(std::move(records.cells),
                                         std::move(records.occurrences),
                                         std::move(records.ownedRelations));
  const auto *tampered =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &tamperedConstruction);
  ASSERT_NE(tampered, nullptr);
  const auto a6Tampered =
      directional::pipeline::SurfaceQuotientProducer::produce(*tampered);
  checkA6(a6Tampered);
  if (::testing::Test::HasFatalFailure()) return;
  const auto rejected =
      directional::pipeline::SourceAttachedGeometryProducer::produce(
          fixture->mesh.V, fixture->mesh.F, *tampered, *a6);
  const auto *failure =
      std::get_if<directional::pipeline::GeometryEmbeddingFailure>(&rejected);
  ASSERT_NE(failure, nullptr);
  EXPECT_EQ(failure->code,
            directional::pipeline::GeometryEmbeddingFailureCode::
                UncertifiedCrossSheetBinding);
  EXPECT_EQ(failure->site, expectedSite);
  if (expectRelationFirstLocus) {
    EXPECT_EQ(failure->occurrence, relation->id.first);
  }
}

// A6 disposition is asserted independently of A7's original-forest check.
const auto a6_produced = [](const auto &result) {
  EXPECT_NE(std::get_if<directional::pipeline::SurfaceQuotientProduct>(&result),
            nullptr);
};
const auto a6_rejects = [](auto code) {
  return [code](const auto &result) {
    const auto *error =
        std::get_if<directional::pipeline::SurfaceQuotientProductError>(&result);
    ASSERT_NE(error, nullptr);
    EXPECT_EQ(error->code, code);
  };
};

}  // namespace

TEST(M6CP3, CertifiedSeamRejectsConnectingEvidenceOnUnrelatedSeam) {
  check_d7_certified_seam_negative(
      [](auto &, auto &altered, const auto &original, const auto &first,
         const auto &second) {
        const auto &certificate =
            *original.evidence.isolationSeamTransportCertificate;
        const auto unrelated = certificate.seam() ==
                                       test_source_edge_topology(0, 1, 6U)
                                   ? test_source_edge_topology(1, 2, 6U)
                                   : test_source_edge_topology(0, 1, 6U);
        auto changeSeam = [&](auto &transitions) {
          for (auto &transition : transitions) transition.seam = unrelated;
        };
        changeSeam(altered.evidence.firstSideIsolationEvidence);
        changeSeam(altered.evidence.secondSideIsolationEvidence);
        changeSeam(altered.evidence.equivalence.isolationTransitions);
        const auto connects = [&](const auto &transition) {
          const auto &a = first.cornerWedgeSheets;
          const auto &b = second.cornerWedgeSheets;
          return (std::find(a.begin(), a.end(), transition.fromSheet) != a.end() &&
                  std::find(b.begin(), b.end(), transition.toSheet) != b.end()) ||
                 (std::find(a.begin(), a.end(), transition.toSheet) != a.end() &&
                  std::find(b.begin(), b.end(), transition.fromSheet) != b.end());
        };
        bool connecting = false;
        for (const auto *transitions : {
                 &altered.evidence.firstSideIsolationEvidence,
                 &altered.evidence.secondSideIsolationEvidence,
                 &altered.evidence.equivalence.isolationTransitions}) {
          for (const auto &transition : *transitions) {
            ASSERT_NE(transition.seam, certificate.seam());
            connecting |= connects(transition);
          }
        }
        ASSERT_TRUE(connecting)
            << "B4 requires a connecting transition on an unrelated seam";
      },
      a6_produced, "cross-sheet");
}

TEST(M6CP3, CertifiedSeamRejectsMissingCertificate) {
  using Code = directional::pipeline::SurfaceQuotientProductErrorCode;
  Code expectedA6 = Code::RelationCertificateConflict;
  check_d7_certified_seam_negative(
      [&](auto &, auto &altered, const auto &original, const auto &first,
          const auto &second) {
        ASSERT_TRUE(original.evidence.isolationSeamTransportCertificate.has_value());
        ASSERT_TRUE(first.placement.lattice.sourceChart.has_value());
        ASSERT_TRUE(second.placement.lattice.sourceChart.has_value());
        const bool identicalRepresentation =
            first.placement.lattice.sourceChart ==
                second.placement.lattice.sourceChart &&
            first.placement.lattice.branchRotation ==
                second.placement.lattice.branchRotation;
        // A6 first checks the ordinary-front lattice identity. With no typed
        // seam, it then requires identical representations and equal span
        // sheets; derive the exact rejection from the source witness.
        const bool sameSpanSheet =
            altered.evidence.firstEndpointSpan->interiorBinding.sheet ==
            altered.evidence.secondEndpointSpan->interiorBinding.sheet;
        expectedA6 = !identicalRepresentation
                         ? Code::RelationCertificateConflict
                         : Code::ReciprocalSideAuthorityMismatch;
        ASSERT_FALSE(identicalRepresentation && sameSpanSheet)
            << "D7 no-certificate A6 should reject before admitting a seam";
        altered.evidence.isolationSeamTransportCertificate.reset();
        altered.evidence.firstSideIsolationEvidence.clear();
        altered.evidence.secondSideIsolationEvidence.clear();
        altered.evidence.equivalence.isolationTransitions.clear();
        ASSERT_FALSE(altered.evidence.isolationSeamTransportCertificate.has_value());
        ASSERT_TRUE(altered.evidence.firstSideIsolationEvidence.empty());
        ASSERT_TRUE(altered.evidence.secondSideIsolationEvidence.empty());
        ASSERT_TRUE(altered.evidence.equivalence.isolationTransitions.empty());
      },
      [&](const auto &result) {
        const auto *error =
            std::get_if<directional::pipeline::SurfaceQuotientProductError>(
                &result);
        ASSERT_NE(error, nullptr);
        EXPECT_EQ(error->code, expectedA6);
      },
      "cross-sheet:no-certificate");
}

TEST(M6CP3, CertifiedSeamSharedNodeRequiresSameLatticeCoordinate) {
  check_d7_certified_seam_negative(
      [](auto &records, auto &, const auto &relation, const auto &first,
         const auto &second) {
        ASSERT_EQ(first.support, second.support);
        ASSERT_EQ(first.placement.selectedFace, second.placement.selectedFace);
        ASSERT_EQ(first.placement.lattice.latticeCoordinate,
                  second.placement.lattice.latticeCoordinate);
        auto occurrence = std::find_if(records.occurrences.begin(),
                                        records.occurrences.end(),
                                        [&](const auto &entry) {
                                          return entry.id == relation.id.first;
                                        });
        ASSERT_NE(occurrence, records.occurrences.end());
        occurrence->placement.lattice.latticeCoordinate.x += 1;
        ASSERT_EQ(occurrence->support, second.support);
        ASSERT_EQ(occurrence->placement.selectedFace,
                  second.placement.selectedFace);
        ASSERT_NE(occurrence->placement.lattice.latticeCoordinate,
                  second.placement.lattice.latticeCoordinate);
      },
      a6_rejects(directional::pipeline::SurfaceQuotientProductErrorCode::
                     RelationCertificateConflict),
      "cross-sheet:seam-direction");
}

TEST(M6CP3, CertifiedSeamRejectsSpanBindingWithdrawnFromEndpointWedge) {
  check_d7_certified_seam_negative(
      [](auto &records, auto &altered, const auto &original,
         const auto &first, const auto &second) {
        ASSERT_TRUE(original.evidence.isolationSeamTransportCertificate.has_value());
        ASSERT_TRUE(altered.evidence.firstEndpointSpan.has_value());
        ASSERT_TRUE(altered.evidence.secondEndpointSpan.has_value());
        const auto &certificate =
            *original.evidence.isolationSeamTransportCertificate;
        const auto &firstBinding =
            altered.evidence.firstEndpointSpan->interiorBinding;
        const auto &secondBinding =
            altered.evidence.secondEndpointSpan->interiorBinding;
        const auto eligible = [](const auto &occurrence, const auto &binding) {
          const auto &wedge = occurrence.cornerWedgeBindings;
          return std::find(wedge.begin(), wedge.end(), binding) != wedge.end() &&
                 wedge.size() >= 2 &&
                 std::any_of(wedge.begin(), wedge.end(), [&](const auto &entry) {
                   return entry != binding && entry.sheet == binding.sheet;
                 });
        };
        // P1–P2: select the first eligible endpoint; D7's second endpoint
        // has a genuine same-sheet sibling while its first endpoint does not.
        const bool useFirst = eligible(first, firstBinding);
        const auto &originalOccurrence = useFirst ? first : second;
        const auto &binding = useFirst ? firstBinding : secondBinding;
        ASSERT_TRUE(eligible(originalOccurrence, binding));
        auto occurrence = std::find_if(
            records.occurrences.begin(), records.occurrences.end(),
            [&](const auto &entry) {
              return entry.id ==
                     (useFirst ? original.id.first : original.id.second);
            });
        ASSERT_NE(occurrence, records.occurrences.end());
        ASSERT_EQ(occurrence->cornerWedgeBindings,
                  originalOccurrence.cornerWedgeBindings);
        const auto sheets = [](const auto &wedge) {
          std::set<directional::authority::IsolationSheetId> result;
          for (const auto &entry : wedge) result.insert(entry.sheet);
          return result;
        };
        const auto before = sheets(occurrence->cornerWedgeBindings);
        ASSERT_EQ(before, std::set<directional::authority::IsolationSheetId>(
                              occurrence->cornerWedgeSheets.begin(),
                              occurrence->cornerWedgeSheets.end()));
        // P3: withdraw the full producer binding, retaining its sheet via
        // the sibling; do not change spans, certificate or placement.
        const auto entry = std::find(occurrence->cornerWedgeBindings.begin(),
                                     occurrence->cornerWedgeBindings.end(),
                                     binding);
        ASSERT_NE(entry, occurrence->cornerWedgeBindings.end());
        occurrence->cornerWedgeBindings.erase(entry);
        ASSERT_EQ(std::find(occurrence->cornerWedgeBindings.begin(),
                            occurrence->cornerWedgeBindings.end(), binding),
                  occurrence->cornerWedgeBindings.end());
        ASSERT_EQ(sheets(occurrence->cornerWedgeBindings), before);
        ASSERT_EQ(sheets(occurrence->cornerWedgeBindings),
                  std::set<directional::authority::IsolationSheetId>(
                      occurrence->cornerWedgeSheets.begin(),
                      occurrence->cornerWedgeSheets.end()));
        // P4: the shared-node exemption remains active.
        ASSERT_EQ(first.support, second.support);
        ASSERT_EQ(first.placement.selectedFace, second.placement.selectedFace);
        ASSERT_EQ(first.placement.lattice.latticeCoordinate,
                  second.placement.lattice.latticeCoordinate);
        // P5: face/sheet-only classification still returns opposite sides;
        // unlike A7's classification this deliberately does NOT read a wedge.
        const auto sideWithoutMembership = [&](const auto &wedgeBinding) {
          if (wedgeBinding.face == certificate.firstFace() &&
              wedgeBinding.sheet == certificate.firstSheet()) return 1;
          if (wedgeBinding.face == certificate.secondFace() &&
              wedgeBinding.sheet == certificate.secondSheet()) return 2;
          return 0;
        };
        const int firstSide = sideWithoutMembership(firstBinding);
        const int secondSide = sideWithoutMembership(secondBinding);
        ASSERT_NE(firstSide, 0);
        ASSERT_NE(secondSide, 0);
        ASSERT_EQ(firstSide + secondSide, 3);
        // P6: the exact seam certificate transition remains in the evidence.
        const auto matchesCertificate = [&](const auto &transition) {
          return transition.region == certificate.region() &&
                 transition.seam == certificate.seam() &&
                 ((transition.fromSheet == certificate.firstSheet() &&
                   transition.toSheet == certificate.secondSheet()) ||
                  (transition.fromSheet == certificate.secondSheet() &&
                   transition.toSheet == certificate.firstSheet()));
        };
        const auto containsCertificate = [&](const auto &transitions) {
          return std::any_of(transitions.begin(), transitions.end(),
                             matchesCertificate);
        };
        ASSERT_TRUE(containsCertificate(altered.evidence.firstSideIsolationEvidence) ||
                    containsCertificate(altered.evidence.secondSideIsolationEvidence) ||
                    containsCertificate(altered.evidence.equivalence.isolationTransitions));
      },
      a6_rejects(directional::pipeline::SurfaceQuotientProductErrorCode::
                     InvalidIsolationEvidence),
      "cross-sheet:seam-direction", true);
}

// Same-side wedge bindings cannot be constructed from D7 without an earlier
// invalid-wedge guard (RA-135.1): the endpoint sheets are disjoint and the
// certificate requires distinct sheets. Reassigning a side would first break
// wedge membership; the withdrawal negative above tests that guard alone.

TEST(M6CP3, HardRailCrossRegionBindingDoesNotCompareGlobalSheetLabels) {
  const auto &fixture = nonconstant_hard_rail_fixture();
  auto a5Result = directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
      fixture.mesh.V, fixture.mesh.F, fixture.network.phaseFront.product());
  if (const auto *a5Error =
          std::get_if<directional::pipeline::SurfaceOccurrenceComplexError>(
              &a5Result)) {
    ADD_FAILURE() << "identity 6 A5 rejection: code="
                  << directional::pipeline::surface_occurrence_complex_error_name(
                         a5Error->code)
                  << " site=SurfaceOccurrenceComplexProducer::produce"
                  << " relationKind="
                  << (a5Error->relation.has_value()
                          ? static_cast<int>(a5Error->relation->kind)
                          : -1)
                  << " relationFirstCell="
                  << (a5Error->relation.has_value()
                          ? static_cast<long long>(
                                a5Error->relation->first.cell().index())
                          : -1LL)
                  << " relationFirstCorner="
                  << (a5Error->relation.has_value()
                          ? static_cast<int>(a5Error->relation->first
                                                 .canonical_corner_role())
                          : -1)
                  << " relationSecondCell="
                  << (a5Error->relation.has_value()
                          ? static_cast<long long>(
                                a5Error->relation->second.cell().index())
                          : -1LL)
                  << " relationSecondCorner="
                  << (a5Error->relation.has_value()
                          ? static_cast<int>(a5Error->relation->second
                                                 .canonical_corner_role())
                          : -1)
                  << " hardRail="
                  << (a5Error->relation.has_value() &&
                              a5Error->relation->hardRail.has_value()
                          ? static_cast<long long>(
                                a5Error->relation->hardRail->index())
                          : -1LL);
  }
  const auto *a5 = std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
      &a5Result);
  ASSERT_NE(a5, nullptr);
  auto a6Result = directional::pipeline::SurfaceQuotientProducer::produce(*a5);
  const auto *a6 = std::get_if<directional::pipeline::SurfaceQuotientProduct>(
      &a6Result);
  ASSERT_NE(a6, nullptr);

  const directional::pipeline::QuotientForestEdge *hardRailEdge = nullptr;
  const directional::pipeline::SurfaceOccurrenceRelation *hardRailRelation = nullptr;
  for (const auto &edge : a6->selected_forest()) {
    const auto relation = std::find_if(
        a5->owned_relations().begin(), a5->owned_relations().end(),
        [&](const auto &candidate) { return candidate.id == edge.relation; });
    if (relation == a5->owned_relations().end() ||
        relation->id.kind !=
            directional::pipeline::SurfaceOccurrenceRelationKind::HardRail) {
      continue;
    }
    const auto *first = m6cp3_occurrence_by_id(*a5, edge.first);
    const auto *second = m6cp3_occurrence_by_id(*a5, edge.second);
    if (first != nullptr && second != nullptr &&
        first->topologyRegion != second->topologyRegion) {
      hardRailEdge = &edge;
      hardRailRelation = &*relation;
      break;
    }
  }
  ASSERT_NE(hardRailEdge, nullptr);
  ASSERT_NE(hardRailRelation, nullptr);
  auto baselineA7 = directional::pipeline::SourceAttachedGeometryProducer::produce(
      fixture.mesh.V, fixture.mesh.F, *a5, *a6);
  ASSERT_NE(std::get_if<directional::pipeline::SourceAttachedGeometryProduct>(
                &baselineA7),
            nullptr);

  auto records = a5->verification_records();
  auto altered = std::find_if(
      records.ownedRelations.begin(), records.ownedRelations.end(),
      [&](const auto &candidate) { return candidate.id == hardRailRelation->id; });
  ASSERT_NE(altered, records.ownedRelations.end());
  altered->evidence.firstEndpointFaceGauge.reset();
  auto tamperedA5Result =
      directional::pipeline::SurfaceOccurrenceComplexProducer::
          publish_records_for_validation(std::move(records.cells),
                                         std::move(records.occurrences),
                                         std::move(records.ownedRelations));
  const auto *tamperedA5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &tamperedA5Result);
  ASSERT_NE(tamperedA5, nullptr);
  auto rejected = directional::pipeline::SourceAttachedGeometryProducer::produce(
      fixture.mesh.V, fixture.mesh.F, *tamperedA5, *a6);
  const auto *failure =
      std::get_if<directional::pipeline::GeometryEmbeddingFailure>(&rejected);
  ASSERT_NE(failure, nullptr);
  EXPECT_EQ(failure->code,
            directional::pipeline::GeometryEmbeddingFailureCode::
                UncertifiedCrossSheetBinding);
  EXPECT_EQ(failure->site, "cross-sheet:hard-rail");
}

TEST(M6CP1, SurfaceOccurrenceComplexPublishesFourSemanticCornersPerCell) {
  const auto &fixture = square_fixture();
  auto construction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, fixture.mesh.F, fixture.network.phaseFront.product());
  const auto *product =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &construction);
  ASSERT_NE(product, nullptr);
  ASSERT_EQ(product->certificate().cellCount, product->cells().size());
  ASSERT_EQ(product->certificate().occurrenceCount,
            product->occurrences().size());
  EXPECT_EQ(product->occurrences().size(), product->cells().size() * 4U);
  EXPECT_TRUE(product->certificate().exactCellOwnership);
  EXPECT_TRUE(product->certificate().exactCornerOwnership);
  EXPECT_TRUE(product->certificate().exactDirectedSideCycles);
  EXPECT_TRUE(product->certificate().exactRelationEndpointOwnership);
  EXPECT_FALSE(product->certificate().geometricCoincidenceInferenceUsed);

  for (const auto &cell : product->cells()) {
    std::set<directional::authority::OccurrenceId> unique;
    for (std::size_t corner = 0; corner < 4U; ++corner) {
      const auto occurrence = cell.cornerOccurrences[corner];
      EXPECT_EQ(occurrence.cell(), cell.id);
      EXPECT_EQ(occurrence.canonical_corner_role(), corner);
      unique.insert(occurrence);
      EXPECT_EQ(cell.directedSides[corner].first, occurrence);
      EXPECT_EQ(cell.directedSides[corner].second,
                cell.cornerOccurrences[(corner + 1U) % 4U]);
    }
    EXPECT_EQ(unique.size(), 4U);
  }
}

TEST(M6CP1, CoincidentUnrelatedOccurrencesRemainDistinct) {
  const auto fixture = make_square_fixture(false, true);
  auto construction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, fixture.mesh.F, fixture.network.phaseFront.product());
  const auto *product =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &construction);
  ASSERT_NE(product, nullptr);

  bool found = false;
  for (std::size_t first = 0; first < product->occurrences().size(); ++first) {
    for (std::size_t second = first + 1U; second < product->occurrences().size();
         ++second) {
      const auto &a = product->occurrences()[first];
      const auto &b = product->occurrences()[second];
      if ((a.point.position - b.point.position).norm() > 1.0e-12 ||
          a.placement.lattice.latticeCoordinate !=
              b.placement.lattice.latticeCoordinate ||
          a.id == b.id) {
        continue;
      }
      const bool explicitlyRelated = std::any_of(
          product->owned_relations().begin(), product->owned_relations().end(),
          [&](const auto &relation) {
            return (relation.firstOccurrence == a.id &&
                    relation.secondOccurrence == b.id) ||
                   (relation.firstOccurrence == b.id &&
                    relation.secondOccurrence == a.id);
          });
      if (!explicitlyRelated) {
        found = true;
        break;
      }
    }
    if (found) break;
  }
  EXPECT_TRUE(found)
      << "equal lattice coordinates/positions must not imply A5 identity";
}

TEST(M6CP1, SourceFaceRowPermutationPreservesOccurrenceIdentity) {
  const auto &baselineFixture = square_fixture();
  const auto permutedFixture = make_square_fixture_with_reversed_source_face_rows();
  auto baselineConstruction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          baselineFixture.mesh.V, baselineFixture.mesh.F,
          baselineFixture.network.phaseFront.product());
  auto permutedConstruction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          permutedFixture.mesh.V, permutedFixture.mesh.F,
          permutedFixture.network.phaseFront.product());
  const auto *baseline =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &baselineConstruction);
  const auto *permuted =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &permutedConstruction);
  ASSERT_NE(baseline, nullptr);
  ASSERT_NE(permuted, nullptr);

  const auto occurrenceIds = [](const auto &product) {
    std::vector<directional::authority::OccurrenceId> ids;
    for (const auto &occurrence : product.occurrences()) ids.push_back(occurrence.id);
    return ids;
  };
  const auto cellIds = [](const auto &product) {
    std::vector<directional::authority::CellId> ids;
    for (const auto &cell : product.cells()) ids.push_back(cell.id);
    return ids;
  };
  const auto relationIds = [](const auto &product) {
    std::vector<directional::pipeline::SurfaceOccurrenceRelationId> ids;
    for (const auto &relation : product.owned_relations()) ids.push_back(relation.id);
    return ids;
  };
  EXPECT_EQ(cellIds(*baseline), cellIds(*permuted));
  EXPECT_EQ(occurrenceIds(*baseline), occurrenceIds(*permuted));
  EXPECT_EQ(relationIds(*baseline), relationIds(*permuted));
}

TEST(M6CP1, SeamEndpointOccurrencesPublishCompleteCornerWedgeSheetAuthority) {
  const auto &baselineFixture = split_isolation_fixture();
  const auto permutedFixture =
      make_split_isolation_fixture_with_reversed_source_face_rows();

  auto baselineConstruction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          baselineFixture.mesh.V, baselineFixture.mesh.F,
          baselineFixture.network.phaseFront.product());
  auto permutedConstruction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          permutedFixture.mesh.V, permutedFixture.mesh.F,
          permutedFixture.network.phaseFront.product());
  const auto *baselineOccurrences =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &baselineConstruction);
  const auto *permutedOccurrences =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &permutedConstruction);
  ASSERT_NE(baselineOccurrences, nullptr);
  ASSERT_NE(permutedOccurrences, nullptr);

  const auto occurrenceSignature = [](const auto &product) {
    using Entry = std::tuple<
        directional::authority::OccurrenceId,
        std::vector<directional::authority::IsolationSheetId>,
        std::vector<directional::geometry::CornerWedgeIsolationTransition>>;
    std::vector<Entry> signature;
    signature.reserve(product.occurrences().size());
    for (const auto &occurrence : product.occurrences()) {
      signature.emplace_back(occurrence.id, occurrence.cornerWedgeSheets,
                             occurrence.cornerWedgeIsolation);
    }
    std::sort(signature.begin(), signature.end());
    return signature;
  };
  EXPECT_EQ(occurrenceSignature(*baselineOccurrences),
            occurrenceSignature(*permutedOccurrences));

  const auto baseline =
      materialize(baselineFixture, baselineFixture.network.phaseFront);
  const auto permuted =
      materialize(permutedFixture, permutedFixture.network.phaseFront);
  ASSERT_TRUE(baseline.success) << baseline.failure;
  ASSERT_TRUE(permuted.success) << permuted.failure;

  const auto &sourceAuthority =
      baselineFixture.network.phaseFront.product().sourceTopologyRegions();
  ASSERT_EQ(1U, sourceAuthority.regions().size());
  const auto expectedSheets = sourceAuthority.regions().front().isolation_sheets();
  ASSERT_EQ(2U, expectedSheets.size());
  const auto &certificates = baselineFixture.network.phaseFront.product()
                                 .isolationSeamTransportCertificates();
  ASSERT_EQ(1U, certificates.size());
  const auto &certificate = certificates.front();

  const auto cornerIsolation = [](const auto &lineage) {
    std::vector<std::vector<directional::geometry::CornerWedgeIsolationTransition>>
        evidence;
    for (const auto &equivalence : lineage.equivalences) {
      if (equivalence.kind !=
          directional::geometry::PureQuadEquivalenceKind::CornerWedgeIsolation) {
        continue;
      }
      evidence.push_back(equivalence.isolationTransitions);
    }
    std::sort(evidence.begin(), evidence.end());
    return evidence;
  };
  const auto hasTransition = [](
                                 const auto &evidence,
                                 const directional::authority::TopologyRegionId region,
                                 const directional::authority::SourceEdgeTopologyKey seam,
                                 const directional::authority::IsolationSheetId from,
                                 const directional::authority::IsolationSheetId to) {
    return std::any_of(evidence.begin(), evidence.end(), [&](const auto &sequence) {
      return std::find(sequence.begin(), sequence.end(),
                       directional::geometry::CornerWedgeIsolationTransition{
                           region, seam, from, to}) != sequence.end();
    });
  };
  const auto findLineageAt = [](const auto &mesh, const Eigen::Vector3d &point)
      -> const directional::geometry::PureQuadVertexLineage * {
    for (const auto &lineage : mesh.vertexLineage) {
      if ((lineage.sourcePoint.position - point).norm() <= 1.0e-12) {
        return &lineage;
      }
    }
    return nullptr;
  };

  const auto *v0 = findLineageAt(baseline.mesh, Eigen::Vector3d(0.0, 0.0, 0.0));
  const auto *center =
      findLineageAt(baseline.mesh, Eigen::Vector3d(0.5, 0.5, 0.0));
  const auto *v2 = findLineageAt(baseline.mesh, Eigen::Vector3d(1.0, 1.0, 0.0));
  ASSERT_NE(v0, nullptr);
  ASSERT_NE(center, nullptr);
  ASSERT_NE(v2, nullptr);

  EXPECT_EQ(expectedSheets, v0->sourceIsolationSheets);
  EXPECT_EQ(expectedSheets, center->sourceIsolationSheets);
  EXPECT_EQ(expectedSheets, v2->sourceIsolationSheets);
  const auto v0Evidence = cornerIsolation(*v0);
  const auto centerEvidence = cornerIsolation(*center);
  const auto v2Evidence = cornerIsolation(*v2);
  EXPECT_FALSE(v0Evidence.empty());
  EXPECT_FALSE(centerEvidence.empty());
  EXPECT_FALSE(v2Evidence.empty());
  EXPECT_TRUE(hasTransition(v0Evidence, certificate.region(), certificate.seam(),
                            expectedSheets[1], expectedSheets[0]));
  EXPECT_TRUE(hasTransition(v2Evidence, certificate.region(), certificate.seam(),
                            expectedSheets[0], expectedSheets[1]));
  for (const auto &sequence : centerEvidence) {
    for (const auto &transition : sequence) {
      EXPECT_EQ(certificate.region(), transition.region);
      EXPECT_EQ(certificate.seam(), transition.seam);
      EXPECT_NE(transition.fromSheet, transition.toSheet);
      EXPECT_TRUE(std::binary_search(expectedSheets.begin(), expectedSheets.end(),
                                     transition.fromSheet));
      EXPECT_TRUE(std::binary_search(expectedSheets.begin(), expectedSheets.end(),
                                     transition.toSheet));
    }
  }

  for (const auto &lineage : baseline.mesh.vertexLineage) {
    const bool isSeamEndpointOrCenter =
        &lineage == v0 || &lineage == center || &lineage == v2;
    if (!isSeamEndpointOrCenter) {
      EXPECT_EQ(1U, lineage.sourceIsolationSheets.size());
    }
    EXPECT_TRUE(lineage.selectedRelationPaths.empty());
  }

  const auto classSignature = [&](const auto &mesh) {
    using Evidence =
        std::vector<std::vector<directional::geometry::CornerWedgeIsolationTransition>>;
    using Entry = std::tuple<
        std::vector<directional::authority::OccurrenceId>,
        std::vector<directional::authority::IsolationSheetId>, Evidence>;
    std::vector<Entry> signature;
    signature.reserve(mesh.vertexLineage.size());
    for (const auto &lineage : mesh.vertexLineage) {
      signature.emplace_back(lineage.sourceOccurrences,
                             lineage.sourceIsolationSheets,
                             cornerIsolation(lineage));
    }
    std::sort(signature.begin(), signature.end());
    return signature;
  };
  EXPECT_EQ(classSignature(baseline.mesh), classSignature(permuted.mesh));
}

TEST(M6CP1,
     SurfaceOccurrenceComplexRejectsMalformedMissingAndDuplicateRelationEndpoints) {
  const auto firstDraftEdgeOfKind =
      [](const PhaseFrontDraft &draft, const SurfaceFrontBoundaryKind kind) {
        for (std::size_t index = 0; index < draft.edges.size(); ++index) {
          if (draft.edges[index].boundaryKind == kind) {
            return static_cast<int>(index);
          }
        }
        return -1;
      };
  const auto &fixture = square_fixture();
  auto construction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, fixture.mesh.F, fixture.network.phaseFront.product());
  const auto *product =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &construction);
  ASSERT_NE(product, nullptr);
  ASSERT_FALSE(product->owned_relations().empty());

  auto missingRelations = product->owned_relations();
  const auto foreignCell = directional::authority::CellId::from_index(99, 100);
  ASSERT_TRUE(foreignCell.has_value());
  const auto foreignOccurrence =
      directional::authority::OccurrenceId::from_cell_corner(
          foreignCell.value(), 0);
  ASSERT_TRUE(foreignOccurrence.has_value());
  missingRelations.front().firstOccurrence = foreignOccurrence.value();
  auto missing =
      directional::pipeline::SurfaceOccurrenceComplexProducer::
          publish_records_for_validation(product->cells(), product->occurrences(),
                                         std::move(missingRelations));
  const auto *missingError =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplexError>(&missing);
  ASSERT_NE(missingError, nullptr);
  EXPECT_EQ(missingError->code,
            directional::pipeline::SurfaceOccurrenceComplexErrorCode::
                RelationEndpointMissing);

  auto duplicateEndpointRelations = product->owned_relations();
  duplicateEndpointRelations.front().secondOccurrence =
      duplicateEndpointRelations.front().firstOccurrence;
  auto duplicateEndpoint =
      directional::pipeline::SurfaceOccurrenceComplexProducer::
          publish_records_for_validation(product->cells(), product->occurrences(),
                                         std::move(duplicateEndpointRelations));
  const auto *duplicateEndpointError =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplexError>(
          &duplicateEndpoint);
  ASSERT_NE(duplicateEndpointError, nullptr);
  EXPECT_EQ(duplicateEndpointError->code,
            directional::pipeline::SurfaceOccurrenceComplexErrorCode::
                RelationEndpointMissing);

  auto malformedRelations = product->owned_relations();
  malformedRelations.front().id.first = malformedRelations.front().secondOccurrence;
  auto malformed =
      directional::pipeline::SurfaceOccurrenceComplexProducer::
          publish_records_for_validation(product->cells(), product->occurrences(),
                                         std::move(malformedRelations));
  const auto *malformedError =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplexError>(&malformed);
  ASSERT_NE(malformedError, nullptr);
  EXPECT_EQ(malformedError->code,
            directional::pipeline::SurfaceOccurrenceComplexErrorCode::
                UnownedRelation);

  auto duplicateRelations = product->owned_relations();
  duplicateRelations.push_back(duplicateRelations.front());
  auto duplicate =
      directional::pipeline::SurfaceOccurrenceComplexProducer::
          publish_records_for_validation(product->cells(), product->occurrences(),
                                         std::move(duplicateRelations));
  const auto *duplicateError =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplexError>(
          &duplicate);
  ASSERT_NE(duplicateError, nullptr);
  EXPECT_EQ(duplicateError->code,
            directional::pipeline::SurfaceOccurrenceComplexErrorCode::
                DuplicateRelationDeclaration);

  const auto &hardRailFixture = hard_rail_fixture();
  const auto produceHardRailOccurrences = [&](PhaseFrontDraft draft) {
    const auto front = publish_phase_front_draft(std::move(draft));
    return directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
        hardRailFixture.mesh.V, hardRailFixture.mesh.F, front.product());
  };

  PhaseFrontDraft invalidRoute =
      phase_front_draft(hardRailFixture);
  const int hardRail =
      firstDraftEdgeOfKind(invalidRoute, SurfaceFrontBoundaryKind::HardRail);
  ASSERT_GE(hardRail, 0);
  auto &invalidRouteEdge =
      invalidRoute.edges[static_cast<std::size_t>(hardRail)];
  ASSERT_TRUE(route_is_all_interior(invalidRouteEdge.route));
  const auto sourceIncidence = directional::geometry::
      surface_cell_tracing_detail::edge_faces(hardRailFixture.mesh.F);
  const auto sourceTransitions = directional::geometry::
      surface_cell_tracing_detail::edge_matching_indices(sourceIncidence);
  const int current = static_cast<int>(
      invalidRouteEdge.route.steps().front().interior()->index());
  int alternate = -1;
  for (const auto &[topology, compact] : sourceTransitions) {
    (void)topology;
    if (compact != current) {
      alternate = compact;
      break;
    }
  }
  ASSERT_GE(alternate, 0);
  const auto alternateId =
      directional::authority::InteriorTransitionId::from_index(
          alternate, sourceTransitions.size());
  ASSERT_TRUE(alternateId);
  std::vector<directional::authority::TransitionStep> steps(
      invalidRouteEdge.route.steps().begin(),
      invalidRouteEdge.route.steps().end());
  const auto replacement = directional::authority::TransitionStep::interior(
      steps.front().topology(), alternateId.value(),
      steps.front().transport(), steps.front().orientation());
  ASSERT_TRUE(replacement);
  steps.front() = replacement.value();
  invalidRouteEdge.route =
      directional::authority::CanonicalRoute::from_observed_steps(
          std::move(steps));
  const auto invalidRouteResult =
      produceHardRailOccurrences(std::move(invalidRoute));
  const auto *invalidRouteError =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplexError>(
          &invalidRouteResult);
  ASSERT_NE(invalidRouteError, nullptr);
  EXPECT_EQ(invalidRouteError->code,
            directional::pipeline::SurfaceOccurrenceComplexErrorCode::
                HardRailRouteAuthorityInvalid);

  PhaseFrontDraft sameOrientation =
      phase_front_draft(hardRailFixture);
  const int sameOrientationRail =
      firstDraftEdgeOfKind(sameOrientation, SurfaceFrontBoundaryKind::HardRail);
  ASSERT_GE(sameOrientationRail, 0);
  const int opposite = sameOrientation.edges[static_cast<std::size_t>(
      sameOrientationRail)].oppositeEdge;
  ASSERT_GE(opposite, 0);
  sameOrientation.edges[static_cast<std::size_t>(opposite)].route =
      sameOrientation.edges[static_cast<std::size_t>(sameOrientationRail)].route;
  const auto sameOrientationResult =
      produceHardRailOccurrences(std::move(sameOrientation));
  const auto *sameOrientationError =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplexError>(
          &sameOrientationResult);
  ASSERT_NE(sameOrientationError, nullptr);
  EXPECT_EQ(sameOrientationError->code,
            directional::pipeline::SurfaceOccurrenceComplexErrorCode::
                HardRailRouteMismatch);
}


TEST(M6CP1, QuotientClassIdIsSortedMemberSetAndStorageInvariant) {
  const auto &baselineFixture = square_fixture();
  const auto sourcePermutedFixture =
      make_square_fixture_with_reversed_source_face_rows();

  const auto produceQuotient = [](const PhaseFrontFixture &fixture,
                                  const directional::geometry::SurfacePhaseFrontProduct &front) {
    auto occurrenceConstruction =
        directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
            fixture.mesh.V, fixture.mesh.F, front);
    auto *occurrences =
        std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
            &occurrenceConstruction);
    if (occurrences == nullptr) {
      throw std::runtime_error("A5 occurrence production failed.");
    }
    return directional::pipeline::SurfaceQuotientProducer::produce(*occurrences);
  };
  const auto classSignature = [](const auto &product) {
    std::vector<directional::pipeline::SurfaceQuotientClassId> ids;
    for (const auto &quotient : product.classes()) {
      EXPECT_FALSE(quotient.id.members.empty());
      EXPECT_EQ(quotient.id.members, quotient.members);
      EXPECT_TRUE(std::is_sorted(quotient.id.members.begin(),
                                 quotient.id.members.end()));
      EXPECT_EQ(std::adjacent_find(quotient.id.members.begin(),
                                   quotient.id.members.end()),
                quotient.id.members.end());
      ids.push_back(quotient.id);
    }
    return ids;
  };
  const auto certificateSignature = [](const auto &product) {
    using Entry = std::tuple<
        directional::pipeline::SurfaceOccurrenceRelationId,
        directional::authority::OccurrenceId,
        directional::authority::OccurrenceId,
        directional::authority::GridAutomorphism>;
    std::vector<Entry> signature;
    for (const auto &certificate : product.relation_certificates()) {
      EXPECT_EQ(certificate.relation.first, certificate.first);
      EXPECT_EQ(certificate.relation.second, certificate.second);
      signature.emplace_back(certificate.relation, certificate.first,
                             certificate.second,
                             certificate.relationTransport);
    }
    return signature;
  };

  auto baselineConstruction = produceQuotient(
      baselineFixture, baselineFixture.network.phaseFront.product());
  auto sourcePermutedConstruction = produceQuotient(
      sourcePermutedFixture, sourcePermutedFixture.network.phaseFront.product());
  const auto *baseline =
      std::get_if<directional::pipeline::SurfaceQuotientProduct>(
          &baselineConstruction);
  const auto *sourcePermuted =
      std::get_if<directional::pipeline::SurfaceQuotientProduct>(
          &sourcePermutedConstruction);
  ASSERT_NE(baseline, nullptr);
  ASSERT_NE(sourcePermuted, nullptr);
  EXPECT_EQ(classSignature(*baseline), classSignature(*sourcePermuted));
  EXPECT_EQ(certificateSignature(*baseline),
            certificateSignature(*sourcePermuted));

  auto occurrenceConstruction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          baselineFixture.mesh.V, baselineFixture.mesh.F,
          baselineFixture.network.phaseFront.product());
  const auto *occurrenceProduct =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &occurrenceConstruction);
  ASSERT_NE(occurrenceProduct, nullptr);
  auto cells = occurrenceProduct->cells();
  auto occurrences = occurrenceProduct->occurrences();
  auto relations = occurrenceProduct->owned_relations();
  std::reverse(cells.begin(), cells.end());
  std::reverse(occurrences.begin(), occurrences.end());
  std::reverse(relations.begin(), relations.end());
  auto reorderedA5 =
      directional::pipeline::SurfaceOccurrenceComplexProducer::
          publish_records_for_validation(std::move(cells), std::move(occurrences),
                                         std::move(relations));
  const auto *reorderedOccurrences =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(&reorderedA5);
  ASSERT_NE(reorderedOccurrences, nullptr);
  auto reorderedConstruction =
      directional::pipeline::SurfaceQuotientProducer::produce(
          *reorderedOccurrences);
  const auto *reordered =
      std::get_if<directional::pipeline::SurfaceQuotientProduct>(
          &reorderedConstruction);
  ASSERT_NE(reordered, nullptr);
  EXPECT_EQ(classSignature(*baseline), classSignature(*reordered));
  EXPECT_EQ(certificateSignature(*baseline), certificateSignature(*reordered));

  PhaseFrontDraft swapped =
      phase_front_draft(baselineFixture);
  int firstEdge = -1;
  int secondEdge = -1;
  for (int edge = 0; edge < static_cast<int>(swapped.edges.size()); ++edge) {
    if (swapped.edges[static_cast<std::size_t>(edge)].oppositeEdge > edge) {
      firstEdge = edge;
      secondEdge = swapped.edges[static_cast<std::size_t>(edge)].oppositeEdge;
      break;
    }
  }
  ASSERT_GE(firstEdge, 0);
  ASSERT_GE(secondEdge, 0);
  std::swap(swapped.edges[static_cast<std::size_t>(firstEdge)],
            swapped.edges[static_cast<std::size_t>(secondEdge)]);
  swapped.edges[static_cast<std::size_t>(firstEdge)].oppositeEdge = secondEdge;
  swapped.edges[static_cast<std::size_t>(secondEdge)].oppositeEdge = firstEdge;
  for (auto &event : swapped.events) {
    if (event.firstEdge == firstEdge) event.firstEdge = secondEdge;
    else if (event.firstEdge == secondEdge) event.firstEdge = firstEdge;
    if (event.secondEdge == firstEdge) event.secondEdge = secondEdge;
    else if (event.secondEdge == secondEdge) event.secondEdge = firstEdge;
  }
  const auto swappedFront = publish_phase_front_draft(std::move(swapped));
  auto swappedConstruction =
      produceQuotient(baselineFixture, swappedFront.product());
  const auto *swappedProduct =
      std::get_if<directional::pipeline::SurfaceQuotientProduct>(
          &swappedConstruction);
  ASSERT_NE(swappedProduct, nullptr);
  EXPECT_EQ(classSignature(*baseline), classSignature(*swappedProduct));
  EXPECT_EQ(certificateSignature(*baseline),
            certificateSignature(*swappedProduct));
}

TEST(M6CP1, EveryOwnedRelationHasExactlyOneConsumptionRecord) {
  const auto &fixture = square_fixture();
  auto occurrenceConstruction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, fixture.mesh.F, fixture.network.phaseFront.product());
  const auto *occurrences =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &occurrenceConstruction);
  ASSERT_NE(occurrences, nullptr);
  auto quotientConstruction =
      directional::pipeline::SurfaceQuotientProducer::produce(*occurrences);
  const auto *quotient =
      std::get_if<directional::pipeline::SurfaceQuotientProduct>(
          &quotientConstruction);
  ASSERT_NE(quotient, nullptr);

  std::set<directional::pipeline::SurfaceOccurrenceRelationId> owned;
  std::set<directional::pipeline::SurfaceOccurrenceRelationId> certified;
  std::set<directional::pipeline::SurfaceOccurrenceRelationId> consumed;
  for (const auto &relation : occurrences->owned_relations()) owned.insert(relation.id);
  for (const auto &certificate : quotient->relation_certificates()) {
    certified.insert(certificate.relation);
    EXPECT_EQ(certificate.relation.first, certificate.first);
    EXPECT_EQ(certificate.relation.second, certificate.second);
  }
  std::size_t cycleClosing = 0U;
  for (const auto &row : quotient->relation_consumptions()) {
    consumed.insert(row.relation);
    if (row.disposition ==
        directional::pipeline::QuotientRelationDisposition::CycleClosing) {
      ++cycleClosing;
    }
  }
  EXPECT_EQ(owned, certified);
  EXPECT_EQ(owned, consumed);
  EXPECT_EQ(owned.size(), quotient->relation_certificates().size());
  EXPECT_EQ(owned.size(), quotient->relation_consumptions().size());
  EXPECT_GT(cycleClosing, 0U)
      << "fixture must non-vacuously exercise exact-once cycle consumption";
}

TEST(M6CP1, QuotientRejectsMissingDuplicateOrConflictingConsumption) {
  const auto &fixture = square_fixture();
  auto occurrenceConstruction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, fixture.mesh.F, fixture.network.phaseFront.product());
  const auto *occurrences =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &occurrenceConstruction);
  ASSERT_NE(occurrences, nullptr);
  auto quotientConstruction =
      directional::pipeline::SurfaceQuotientProducer::produce(*occurrences);
  const auto *quotient =
      std::get_if<directional::pipeline::SurfaceQuotientProduct>(
          &quotientConstruction);
  ASSERT_NE(quotient, nullptr);
  ASSERT_FALSE(quotient->relation_consumptions().empty());

  auto missingRecords = quotient->validation_records();
  missingRecords.relationConsumptions.pop_back();
  auto missing =
      directional::pipeline::SurfaceQuotientProducer::
          publish_records_for_validation(*occurrences, std::move(missingRecords));
  const auto *missingError =
      std::get_if<directional::pipeline::SurfaceQuotientProductError>(&missing);
  ASSERT_NE(missingError, nullptr);
  EXPECT_EQ(missingError->code,
            directional::pipeline::SurfaceQuotientProductErrorCode::
                RelationConsumptionMissing);

  auto duplicateRecords = quotient->validation_records();
  duplicateRecords.relationConsumptions.push_back(
      duplicateRecords.relationConsumptions.front());
  auto duplicate =
      directional::pipeline::SurfaceQuotientProducer::
          publish_records_for_validation(*occurrences,
                                         std::move(duplicateRecords));
  const auto *duplicateError =
      std::get_if<directional::pipeline::SurfaceQuotientProductError>(&duplicate);
  ASSERT_NE(duplicateError, nullptr);
  EXPECT_EQ(duplicateError->code,
            directional::pipeline::SurfaceQuotientProductErrorCode::
                RelationConsumptionDuplicate);

  auto conflictRecords = quotient->validation_records();
  conflictRecords.relationConsumptions.front().disposition =
      conflictRecords.relationConsumptions.front().disposition ==
              directional::pipeline::QuotientRelationDisposition::Joining
          ? directional::pipeline::QuotientRelationDisposition::CycleClosing
          : directional::pipeline::QuotientRelationDisposition::Joining;
  auto conflict =
      directional::pipeline::SurfaceQuotientProducer::
          publish_records_for_validation(*occurrences,
                                         std::move(conflictRecords));
  const auto *conflictError =
      std::get_if<directional::pipeline::SurfaceQuotientProductError>(&conflict);
  ASSERT_NE(conflictError, nullptr);
  EXPECT_EQ(conflictError->code,
            directional::pipeline::SurfaceQuotientProductErrorCode::
                RelationConsumptionConflict);

  auto certificateConflictRecords = quotient->validation_records();
  ASSERT_FALSE(certificateConflictRecords.relationCertificates.empty());
  certificateConflictRecords.relationCertificates.front().evidence.kind =
      directional::geometry::PureQuadEquivalenceKind::HardRail;
  auto certificateConflict =
      directional::pipeline::SurfaceQuotientProducer::
          publish_records_for_validation(*occurrences,
                                         std::move(certificateConflictRecords));
  const auto *certificateConflictError =
      std::get_if<directional::pipeline::SurfaceQuotientProductError>(
          &certificateConflict);
  ASSERT_NE(certificateConflictError, nullptr);
  EXPECT_EQ(certificateConflictError->code,
            directional::pipeline::SurfaceQuotientProductErrorCode::
                RelationCertificateConflict);
}

TEST(M6CP1, CycleClosingRelationTransportConflictRejected) {
  const auto &fixture = square_fixture();
  auto occurrenceConstruction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, fixture.mesh.F, fixture.network.phaseFront.product());
  const auto *baselineOccurrences =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &occurrenceConstruction);
  ASSERT_NE(baselineOccurrences, nullptr);
  auto baselineQuotientConstruction =
      directional::pipeline::SurfaceQuotientProducer::produce(
          *baselineOccurrences);
  const auto *baselineQuotient =
      std::get_if<directional::pipeline::SurfaceQuotientProduct>(
          &baselineQuotientConstruction);
  ASSERT_NE(baselineQuotient, nullptr);

  const auto cycle = std::find_if(
      baselineQuotient->relation_consumptions().begin(),
      baselineQuotient->relation_consumptions().end(), [](const auto &row) {
        return row.disposition ==
               directional::pipeline::QuotientRelationDisposition::CycleClosing;
      });
  ASSERT_NE(cycle, baselineQuotient->relation_consumptions().end());

  auto cells = baselineOccurrences->cells();
  auto occurrenceRows = baselineOccurrences->occurrences();
  auto relations = baselineOccurrences->owned_relations();
  auto relation = std::find_if(relations.begin(), relations.end(),
                               [&](const auto &candidate) {
                                 return candidate.id == cycle->relation;
                               });
  ASSERT_NE(relation, relations.end());
  const auto railId = directional::authority::HardRailId::from_index(0, 1);
  ASSERT_TRUE(railId.has_value());
  relation->id.kind = directional::pipeline::SurfaceOccurrenceRelationKind::HardRail;
  relation->id.hardRail = railId.value();
  relation->id.periodicRelation.reset();
  relation->evidence.canonicalTransport =
      directional::authority::GridAutomorphism::identity();
  relation->evidence.equivalence.kind =
      directional::geometry::PureQuadEquivalenceKind::HardRail;
  relation->evidence.equivalence.railId = railId.value();
  relation->evidence.equivalence.periodicRelation.reset();
  relation->evidence.equivalence.route = test_interior_route(0, 1, 0);
  relation->evidence.equivalence.action =
      directional::authority::GridAutomorphism::identity();
  ASSERT_TRUE(relation->evidence.firstEndpointSpan.has_value());
  ASSERT_TRUE(relation->evidence.secondEndpointSpan.has_value());
  const auto firstOccurrence = std::find_if(
      occurrenceRows.begin(), occurrenceRows.end(), [&](const auto &candidate) {
        return candidate.id == relation->id.first;
      });
  const auto secondOccurrence = std::find_if(
      occurrenceRows.begin(), occurrenceRows.end(), [&](const auto &candidate) {
        return candidate.id == relation->id.second;
      });
  ASSERT_NE(firstOccurrence, occurrenceRows.end());
  ASSERT_NE(secondOccurrence, occurrenceRows.end());
  directional::geometry::SelectedRelationStep step;
  step.relationKind = directional::geometry::SelectedRelationKind::HardRail;
  step.railId = railId.value();
  step.direction = directional::authority::Orientation::Forward;
  step.fromChart =
      relation->evidence.firstEndpointSpan->interiorBinding.chart;
  step.toChart = relation->evidence.secondEndpointSpan->interiorBinding.chart;
  step.fromChartComponent = firstOccurrence->chartComponent;
  step.toChartComponent = secondOccurrence->chartComponent;
  step.appliedTransport = directional::authority::GridAutomorphism::identity();
  ASSERT_TRUE(step.valid());
  relation->evidence.canonicalSelectedStep = step;

  auto syntheticA5 =
      directional::pipeline::SurfaceOccurrenceComplexProducer::
          publish_records_for_validation(std::move(cells),
                                         std::move(occurrenceRows),
                                         std::move(relations));
  const auto *cycleOccurrences =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(&syntheticA5);
  ASSERT_NE(cycleOccurrences, nullptr);
  auto validCycleConstruction =
      directional::pipeline::SurfaceQuotientProducer::produce(*cycleOccurrences);
  const auto *validCycle =
      std::get_if<directional::pipeline::SurfaceQuotientProduct>(
          &validCycleConstruction);
  ASSERT_NE(validCycle, nullptr);

  const auto hardRailCycle = std::find_if(
      validCycle->relation_consumptions().begin(),
      validCycle->relation_consumptions().end(), [&](const auto &row) {
        return row.relation.kind ==
                   directional::pipeline::SurfaceOccurrenceRelationKind::HardRail &&
               row.disposition ==
                   directional::pipeline::QuotientRelationDisposition::CycleClosing;
      });
  ASSERT_NE(hardRailCycle, validCycle->relation_consumptions().end());

  auto tampered = validCycle->validation_records();
  const directional::authority::GridAutomorphism conflictingTransport{
      directional::authority::QuarterTurn{}, {1, 0}};
  auto certificate = std::find_if(
      tampered.relationCertificates.begin(),
      tampered.relationCertificates.end(), [&](const auto &candidate) {
        return candidate.relation == hardRailCycle->relation;
      });
  ASSERT_NE(certificate, tampered.relationCertificates.end());
  certificate->relationTransport = conflictingTransport;
  ASSERT_TRUE(certificate->selectedRelationStep.has_value());
  certificate->selectedRelationStep->appliedTransport = conflictingTransport;
  certificate->evidence.action = conflictingTransport;

  auto rejected =
      directional::pipeline::SurfaceQuotientProducer::
          publish_records_for_validation(*cycleOccurrences, std::move(tampered));
  const auto *error =
      std::get_if<directional::pipeline::SurfaceQuotientProductError>(&rejected);
  ASSERT_NE(error, nullptr);
  EXPECT_EQ(error->code,
            directional::pipeline::SurfaceQuotientProductErrorCode::
                HolonomyConflict);
}

TEST(M6CP1, RelationPlacementTransportIsCoordinateRigidAndFaceGaugeInvariant) {
  const auto firstDraftEdgeOfKind =
      [](const PhaseFrontDraft &draft, const SurfaceFrontBoundaryKind kind) {
        for (std::size_t index = 0; index < draft.edges.size(); ++index) {
          if (draft.edges[index].boundaryKind == kind) {
            return static_cast<int>(index);
          }
        }
        return -1;
      };
  const auto produceA5 = [](const PhaseFrontFixture &fixture,
                            const directional::geometry::SurfacePhaseFrontProduct &front) {
    return directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
        fixture.mesh.V, fixture.mesh.F, front);
  };
  const auto occurrenceFor = [](const auto &occurrences,
                                const directional::authority::OccurrenceId id) {
    return std::find_if(occurrences.begin(), occurrences.end(),
                        [&](const auto &occurrence) {
                          return occurrence.id == id;
                        });
  };
  const auto classMemberSignature = [](const auto &quotient) {
    std::vector<std::vector<directional::authority::OccurrenceId>> members;
    members.reserve(quotient.classes().size());
    for (const auto &entry : quotient.classes()) members.push_back(entry.members);
    std::sort(members.begin(), members.end());
    return members;
  };

  const auto relationEndpointPairs = [](const auto &complex, const auto &front,
                                        const auto &relation)
      -> std::optional<std::array<
          std::pair<directional::authority::OccurrenceId,
                    directional::authority::OccurrenceId>,
          2>> {
    const int firstIndex = relation.evidence.equivalence.firstFrontEdge;
    const int secondIndex = relation.evidence.equivalence.secondFrontEdge;
    if (firstIndex < 0 || secondIndex < 0 ||
        firstIndex >= static_cast<int>(front.edges().size()) ||
        secondIndex >= static_cast<int>(front.edges().size())) {
      return std::nullopt;
    }
    const auto &firstEdge =
        front.edges()[static_cast<std::size_t>(firstIndex)];
    const auto &secondEdge =
        front.edges()[static_cast<std::size_t>(secondIndex)];
    if (firstEdge.filledSide < 0 || firstEdge.filledSide >= 4 ||
        secondEdge.filledSide < 0 || secondEdge.filledSide >= 4) {
      return std::nullopt;
    }
    const auto firstCell = std::find_if(
        complex.cells().begin(), complex.cells().end(), [&](const auto &cell) {
          return cell.id == firstEdge.filledCell;
        });
    const auto secondCell = std::find_if(
        complex.cells().begin(), complex.cells().end(), [&](const auto &cell) {
          return cell.id == secondEdge.filledCell;
        });
    if (firstCell == complex.cells().end() ||
        secondCell == complex.cells().end()) {
      return std::nullopt;
    }
    const std::size_t firstSide =
        static_cast<std::size_t>(firstEdge.filledSide);
    const std::size_t secondSide =
        static_cast<std::size_t>(secondEdge.filledSide);
    return std::array{
        std::pair{firstCell->cornerOccurrences[firstSide],
                  secondCell->cornerOccurrences[(secondSide + 1U) % 4U]},
        std::pair{firstCell->cornerOccurrences[(firstSide + 1U) % 4U],
                  secondCell->cornerOccurrences[secondSide]}};
  };

  const auto &hardRailFixture = hard_rail_fixture();
  auto baselineConstruction = produceA5(
      hardRailFixture, hardRailFixture.network.phaseFront.product());
  const auto *baseline =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &baselineConstruction);
  ASSERT_NE(baseline, nullptr);

  std::map<directional::pipeline::SurfaceOccurrenceRelationId,
           directional::authority::GridAutomorphism>
      hardRailTransportByRelation;
  std::size_t hardRailRelationCount = 0U;
  for (const auto &relation : baseline->owned_relations()) {
    if (relation.id.kind !=
        directional::pipeline::SurfaceOccurrenceRelationKind::HardRail) {
      continue;
    }
    ++hardRailRelationCount;
    ASSERT_TRUE(relation.evidence.canonicalTransport.has_value());
    ASSERT_TRUE(relation.evidence.canonicalRelationValue.has_value());
    ASSERT_TRUE(relation.evidence.canonicalSelectedStep.has_value());
    const auto endpointPairs = relationEndpointPairs(
        *baseline, hardRailFixture.network.phaseFront.product(), relation);
    ASSERT_TRUE(endpointPairs.has_value());
    const bool storageIsCanonical =
        relation.firstOccurrence == relation.id.first;
    for (const auto &[storageFirst, storageSecond] : endpointPairs.value()) {
      const auto fromId = storageIsCanonical ? storageFirst : storageSecond;
      const auto toId = storageIsCanonical ? storageSecond : storageFirst;
      const auto from = occurrenceFor(baseline->occurrences(), fromId);
      const auto to = occurrenceFor(baseline->occurrences(), toId);
      ASSERT_NE(from, baseline->occurrences().end());
      ASSERT_NE(to, baseline->occurrences().end());
      EXPECT_EQ(from->placement.lattice.scaleLevel,
                to->placement.lattice.scaleLevel);
      EXPECT_EQ(relation.evidence.canonicalTransport->checked_apply(
                    from->placement.lattice.latticeCoordinate).value(),
                to->placement.lattice.latticeCoordinate);
    }
    EXPECT_EQ(relation.evidence.equivalence.action,
              relation.evidence.equivalence.route.composed_transport().value());
    const auto storageRelationValue =
        relation.evidence.equivalence.route.composed_transport().value();
    const auto expectedRelationValue =
        relation.firstOccurrence == relation.id.first
            ? storageRelationValue
            : storageRelationValue.checked_inverse().value();
    EXPECT_EQ(relation.evidence.canonicalRelationValue.value(),
              expectedRelationValue);
    EXPECT_EQ(relation.evidence.canonicalSelectedStep->appliedTransport,
              expectedRelationValue);
    hardRailTransportByRelation.emplace(
        relation.id, relation.evidence.canonicalTransport.value());
  }
  ASSERT_GT(hardRailRelationCount, 0U);

  auto baselineQuotientConstruction =
      directional::pipeline::SurfaceQuotientProducer::produce(*baseline);
  const auto *baselineQuotient =
      std::get_if<directional::pipeline::SurfaceQuotientProduct>(
          &baselineQuotientConstruction);
  ASSERT_NE(baselineQuotient, nullptr);

  PhaseFrontDraft relabelled =
      phase_front_draft(hardRailFixture);
  const int firstHardRail =
      firstDraftEdgeOfKind(relabelled, SurfaceFrontBoundaryKind::HardRail);
  ASSERT_GE(firstHardRail, 0);
  const int opposite =
      relabelled.edges[static_cast<std::size_t>(firstHardRail)].oppositeEdge;
  ASSERT_GE(opposite, 0);
  const auto relabelRegion =
      relabelled.edges[static_cast<std::size_t>(opposite)].sourceTopologyRegion;
  std::size_t relabelledCells = 0U;
  std::size_t relabelledEdges = 0U;
  for (auto &cell : relabelled.cells) {
    if (cell.sourceTopologyRegion != relabelRegion) continue;
    ++relabelledCells;
    for (auto &state : cell.lattice) {
      state.branchRotation = (state.branchRotation + 1) % 4;
    }
  }
  for (auto &edge : relabelled.edges) {
    if (edge.sourceTopologyRegion != relabelRegion) continue;
    ++relabelledEdges;
    ASSERT_FALSE(edge.periodicFromLattice.has_value());
    ASSERT_FALSE(edge.periodicToLattice.has_value());
    edge.fromLattice.branchRotation = (edge.fromLattice.branchRotation + 1) % 4;
    edge.toLattice.branchRotation = (edge.toLattice.branchRotation + 1) % 4;
  }
  ASSERT_EQ(relabelled.sourceFaceBranchRotations.size(),
            static_cast<std::size_t>(hardRailFixture.mesh.F.rows()));
  std::size_t relabelledFaceGauges = 0U;
  for (const auto row : relabelled.sourceAuthority.rows_for_region(relabelRegion)) {
    auto &gauge =
        relabelled.sourceFaceBranchRotations.at(static_cast<std::size_t>(row.index()));
    ASSERT_GE(gauge, 0);
    ASSERT_LE(gauge, 3);
    gauge = (gauge + 1) % 4;
    ++relabelledFaceGauges;
  }
  ASSERT_GT(relabelledFaceGauges, 0U);
  ASSERT_GT(relabelledCells, 0U);
  ASSERT_GT(relabelledEdges, 0U);
  auto relabelledFrontConstruction =
      construct_phase_front_product(std::move(relabelled));
  const auto *relabelledFront =
      std::get_if<directional::geometry::SurfacePhaseFrontProduct>(
          &relabelledFrontConstruction);
  const auto *relabelledError = std::get_if<
      directional::geometry::SurfacePhaseFrontProductError>(
          &relabelledFrontConstruction);
  ASSERT_NE(relabelledFront, nullptr)
      << " product=" << (relabelledError
          ? std::to_string(static_cast<int>(relabelledError->code)) : "none")
      << " site=" << (relabelledError ? relabelledError->sourceAuthoritySite : "none");
  auto relabelledA5Construction = produceA5(hardRailFixture, *relabelledFront);
  const auto *relabelledA5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &relabelledA5Construction);
  // An unpaired relabel (branches and face gauges shifted in one region while
  // A3 and the A4 rail certificates keep their transport) is not a gauge
  // change of the source field; A5 must reject it at the HardRail endpoint
  // equation (RA-36).
  ASSERT_EQ(relabelledA5, nullptr);
  const auto *relabelledA5Error =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplexError>(
          &relabelledA5Construction);
  ASSERT_NE(relabelledA5Error, nullptr);
  EXPECT_EQ(relabelledA5Error->code,
            directional::pipeline::SurfaceOccurrenceComplexErrorCode::
                HardRailTransportMismatch);

  // A source-produced relabel: the same mesh and rail with the right-half raw
  // cross-field arms shifted one quarter turn, so A3 and A4 regenerate every
  // transport. HardRail relation transports and A6 classes must not change.
  const auto &sourceRelabelled = nonconstant_hard_rail_fixture();
  bool railTransportChanged = false;
  for (const auto &original :
       hardRailFixture.network.phaseFront.product().hardRailRouteCertificates()) {
    for (const auto &shifted : sourceRelabelled.network.phaseFront.product()
                                   .hardRailRouteCertificates()) {
      if (original.route == shifted.route &&
          original.endpoints[0].terminalCarrier.firstFace ==
              shifted.endpoints[0].terminalCarrier.firstFace &&
          original.endpoints[0].terminalCarrier.firstToSecond !=
              shifted.endpoints[0].terminalCarrier.firstToSecond) {
        railTransportChanged = true;
      }
    }
  }
  EXPECT_TRUE(railTransportChanged)
      << "the source relabel must change the A3 transport across the rail";
  auto sourceRelabelledA5Construction = produceA5(
      sourceRelabelled, sourceRelabelled.network.phaseFront.product());
  const auto *relabelledSourceA5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &sourceRelabelledA5Construction);
  ASSERT_NE(relabelledSourceA5, nullptr)
      << a5_rejection_message(sourceRelabelledA5Construction);
  std::size_t relabelledHardRailCount = 0U;
  for (const auto &relation : relabelledSourceA5->owned_relations()) {
    if (relation.id.kind !=
        directional::pipeline::SurfaceOccurrenceRelationKind::HardRail) {
      continue;
    }
    ++relabelledHardRailCount;
    const auto expected = hardRailTransportByRelation.find(relation.id);
    ASSERT_NE(expected, hardRailTransportByRelation.end());
    ASSERT_TRUE(relation.evidence.canonicalTransport.has_value());
    EXPECT_EQ(relation.evidence.canonicalTransport.value(), expected->second);
  }
  EXPECT_EQ(relabelledHardRailCount, hardRailRelationCount);
  auto relabelledQuotientConstruction =
      directional::pipeline::SurfaceQuotientProducer::produce(*relabelledSourceA5);
  const auto *relabelledQuotient =
      std::get_if<directional::pipeline::SurfaceQuotientProduct>(
          &relabelledQuotientConstruction);
  ASSERT_NE(relabelledQuotient, nullptr);
  EXPECT_EQ(classMemberSignature(*baselineQuotient),
            classMemberSignature(*relabelledQuotient));

  const auto &periodicWitness = nonzero_z4_torus_witness_fixture();
  const auto semanticRelation =
      produced_semantic_relation_for_witness(periodicWitness);
  ASSERT_TRUE(semanticRelation.has_value());
  const auto g = semanticRelation->semanticAction;
  ASSERT_NE(g.rotation, directional::authority::QuarterTurn{});
  const directional::authority::GridAutomorphism zeroGauge{
      g.rotation.inverse(), {0, 0}};
  const auto expectedPlacement =
      directional::authority::checked_compose(zeroGauge, g).value();

  auto periodicConstruction = produceA5(
      periodicWitness.fixture,
      periodicWitness.fixture.network.phaseFront.product());
  const auto *periodic =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &periodicConstruction);
  ASSERT_NE(periodic, nullptr);
  std::size_t witnessPeriodicRelations = 0U;
  for (const auto &relation : periodic->owned_relations()) {
    if (relation.id.kind !=
            directional::pipeline::SurfaceOccurrenceRelationKind::Periodic ||
        relation.id.periodicRelation != semanticRelation->storedRelation->id()) {
      continue;
    }
    ++witnessPeriodicRelations;
    ASSERT_TRUE(relation.evidence.canonicalTransport.has_value());
    ASSERT_TRUE(relation.evidence.canonicalRelationValue.has_value());
    ASSERT_TRUE(relation.evidence.canonicalSelectedStep.has_value());
    EXPECT_TRUE(relation.evidence.canonicalTransport.value() ==
                    expectedPlacement ||
                relation.evidence.canonicalTransport.value() ==
                    expectedPlacement.checked_inverse().value());
    const auto endpointPairs = relationEndpointPairs(
        *periodic, periodicWitness.fixture.network.phaseFront.product(), relation);
    ASSERT_TRUE(endpointPairs.has_value());
    const bool storageIsCanonical =
        relation.firstOccurrence == relation.id.first;
    for (const auto &[storageFirst, storageSecond] : endpointPairs.value()) {
      const auto fromId = storageIsCanonical ? storageFirst : storageSecond;
      const auto toId = storageIsCanonical ? storageSecond : storageFirst;
      const auto from = occurrenceFor(periodic->occurrences(), fromId);
      const auto to = occurrenceFor(periodic->occurrences(), toId);
      ASSERT_NE(from, periodic->occurrences().end());
      ASSERT_NE(to, periodic->occurrences().end());
      EXPECT_EQ(from->placement.lattice.scaleLevel,
                to->placement.lattice.scaleLevel);
      EXPECT_EQ(relation.evidence.canonicalTransport->checked_apply(
                    from->placement.lattice.latticeCoordinate).value(),
                to->placement.lattice.latticeCoordinate);
    }
    EXPECT_TRUE(relation.evidence.canonicalRelationValue.value() == g ||
                relation.evidence.canonicalRelationValue.value() == g.checked_inverse().value());
    EXPECT_EQ(relation.evidence.canonicalSelectedStep->appliedTransport,
              relation.evidence.canonicalRelationValue.value());
  }
  EXPECT_EQ(witnessPeriodicRelations, 2U);
}

// Turns the source region on the far side of the first hard rail a quarter
// turn: its lattice coordinates turn counter-clockwise and its branch labels
// turn clockwise, so every physical direction keeps its branch. Only the rigid
// lattice rotation R of that rail changes, by one quarter turn. Returns the
// index of the rail edge on the other side.
int turn_far_side_of_first_hard_rail(PhaseFrontDraft &draft,
                                     const bool relabelBranches = true) {
  const auto turn_state = [relabelBranches](auto &state) {
    const auto turned = directional::authority::checked_rotate(
        directional::authority::QuarterTurn::from_integer(1),
        state.latticeCoordinate);
    ASSERT_TRUE(turned.has_value());
    state.latticeCoordinate = turned.value();
    if (relabelBranches) state.branchRotation = (state.branchRotation + 3) % 4;
  };
  int nearRail = -1;
  for (std::size_t index = 0; index < draft.edges.size(); ++index) {
    const auto &edge = draft.edges[index];
    if (edge.boundaryKind == SurfaceFrontBoundaryKind::HardRail &&
        edge.oppositeEdge >= 0) {
      nearRail = static_cast<int>(index);
      break;
    }
  }
  if (nearRail < 0) return -1;
  const int farRail =
      draft.edges[static_cast<std::size_t>(nearRail)].oppositeEdge;
  const auto region =
      draft.edges[static_cast<std::size_t>(farRail)].sourceTopologyRegion;
  for (auto &cell : draft.cells) {
    if (cell.sourceTopologyRegion != region) continue;
    for (auto &state : cell.lattice) turn_state(state);
  }
  for (auto &edge : draft.edges) {
    if (edge.sourceTopologyRegion != region) continue;
    EXPECT_FALSE(edge.periodicFromLattice.has_value());
    EXPECT_FALSE(edge.periodicToLattice.has_value());
    turn_state(edge.fromLattice);
    turn_state(edge.toLattice);
    // The draft carries each edge's family and advance sign from the original
    // product. They are the lattice step's, so they turn with the coordinates
    // (the producer's table: (1,0) family 0 +1, (0,1) family 1 +1, (-1,0)
    // family 0 -1, (0,-1) family 1 -1).
    const auto step = directional::authority::checked_subtract(
        edge.toLattice.latticeCoordinate, edge.fromLattice.latticeCoordinate);
    EXPECT_TRUE(step.has_value());
    if (!step.has_value()) return -1;
    const auto delta = step.value();
    if (delta == directional::authority::LatticeTranslation{1, 0}) {
      edge.family = 0;
      edge.advanceSign = 1;
    } else if (delta == directional::authority::LatticeTranslation{0, 1}) {
      edge.family = 1;
      edge.advanceSign = 1;
    } else if (delta == directional::authority::LatticeTranslation{-1, 0}) {
      edge.family = 0;
      edge.advanceSign = -1;
    } else if (delta == directional::authority::LatticeTranslation{0, -1}) {
      edge.family = 1;
      edge.advanceSign = -1;
    } else {
      ADD_FAILURE() << "a turned edge is not a unit lattice step";
      return -1;
    }
  }
  return nearRail;
}

// Hand-built rigid-rotation cases for the endpoint relation b2 + R = b1 + tau
// (mod 4). The even-transport fixture has tau even and the non-constant
// fixture has an odd attachment transport; both get an odd R from the turn.
// An odd R is valid, so the producer must accept both and A5 must accept the
// endpoint relation.
TEST(SurfaceCellTransitionQuotient, HardRailRigidLatticeTurnAcceptsOddRotationRails) {
  const auto accept_turned_far_side =
      [](const PhaseFrontFixture &fixture, const bool expectOddTransport) {
        PhaseFrontDraft draft = phase_front_draft(fixture);
        ASSERT_GE(turn_far_side_of_first_hard_rail(draft), 0);
        auto constructed = construct_phase_front_product(std::move(draft));
        const auto *front =
            std::get_if<directional::geometry::SurfacePhaseFrontProduct>(
                &constructed);
        const auto *rejected = std::get_if<
            directional::geometry::SurfacePhaseFrontProductError>(&constructed);
        ASSERT_NE(front, nullptr)
            << "phase front rejected a turned rail: "
            << (rejected ? static_cast<int>(rejected->code) : -1);
        bool oddRotation = false;
        for (const auto &edge : front->edges()) {
          if (edge.boundaryKind != SurfaceFrontBoundaryKind::HardRail ||
              edge.oppositeEdge < 0) {
            continue;
          }
          const auto &opposite =
              front->edges()[static_cast<std::size_t>(edge.oppositeEdge)];
          if (edge.family != opposite.family) oddRotation = true;
        }
        EXPECT_TRUE(oddRotation)
            << "the turned rail must have an odd rigid rotation";
        bool oddTransport = false;
        for (const auto &record : front->hardRailRouteCertificates()) {
          for (const auto &endpoint : record.endpoints) {
            if (endpoint.attachmentTransport().value() % 2 == 1) {
              oddTransport = true;
            }
          }
        }
        EXPECT_EQ(oddTransport, expectOddTransport);
        const auto a5 =
            directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
                fixture.mesh.V, fixture.mesh.F, *front);
        const auto *complex =
            std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(&a5);
        const auto *error =
            std::get_if<directional::pipeline::SurfaceOccurrenceComplexError>(
                &a5);
        ASSERT_NE(complex, nullptr)
            << "A5 rejected a valid odd-rotation rail: code "
            << (error ? static_cast<int>(error->code) : -1);
      };
  {
    SCOPED_TRACE("transport even: hard_rail_fixture");
    accept_turned_far_side(hard_rail_fixture(), false);
  }
  {
    SCOPED_TRACE("transport odd: nonconstant_hard_rail_fixture");
    accept_turned_far_side(nonconstant_hard_rail_fixture(), true);
  }
}

// Strictness with an odd rigid rotation: a forged endpoint branch on the turned
// rail must still be refused by the endpoint relation.
TEST(SurfaceCellTransitionQuotient, HardRailRigidLatticeTurnRejectsForgedEndpointBranch) {
  const auto &fixture = nonconstant_hard_rail_fixture();
  PhaseFrontDraft draft = phase_front_draft(fixture);
  const int nearRail = turn_far_side_of_first_hard_rail(draft);
  ASSERT_GE(nearRail, 0);
  const auto &rail = draft.edges[static_cast<std::size_t>(nearRail)];
  const auto cell = std::find_if(
      draft.cells.begin(), draft.cells.end(),
      [&](const auto &candidate) { return candidate.id == rail.filledCell; });
  ASSERT_NE(cell, draft.cells.end());
  auto &corner = cell->lattice[static_cast<std::size_t>(rail.filledSide)];
  corner.branchRotation = (corner.branchRotation + 1) % 4;
  const auto rebuilt = construct_phase_front_product(std::move(draft));
  const auto *front =
      std::get_if<directional::geometry::SurfacePhaseFrontProduct>(&rebuilt);
  ASSERT_NE(front, nullptr)
      << "a cell-only branch mutation must preserve checked A4 source/A3";
  const auto result =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, fixture.mesh.F, *front);
  const auto *error =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplexError>(
          &result);
  ASSERT_NE(error, nullptr)
      << "A5 must reject a forged endpoint branch on an odd-rotation rail";
  EXPECT_EQ(error->code,
            directional::pipeline::SurfaceOccurrenceComplexErrorCode::
                HardRailTransportMismatch);
}

TEST(M6CP1, A7PublishesOneEmbeddedVertexPerA6Class) {
  const auto &fixture = square_fixture();
  auto a5Construction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, fixture.mesh.F, fixture.network.phaseFront.product());
  const auto *a5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &a5Construction);
  ASSERT_NE(a5, nullptr);
  auto a6Construction =
      directional::pipeline::SurfaceQuotientProducer::produce(*a5);
  const auto *a6 = std::get_if<directional::pipeline::SurfaceQuotientProduct>(
      &a6Construction);
  ASSERT_NE(a6, nullptr);
  auto a7Construction =
      directional::pipeline::SourceAttachedGeometryProducer::produce(
          fixture.mesh.V, fixture.mesh.F, *a5, *a6);
  const auto *a7 =
      std::get_if<directional::pipeline::SourceAttachedGeometryProduct>(
          &a7Construction);
  ASSERT_NE(a7, nullptr);

  EXPECT_EQ(a6->classes().size(), a7->vertices().size());
  EXPECT_EQ(a6->classes().size(), a7->source_support_certificates().size());
  EXPECT_EQ(a6->classed_cells().size(), a7->topology().size());
  EXPECT_EQ(a7->certificate().quotientClassCount, a7->vertices().size());
  EXPECT_EQ(a7->certificate().embeddedVertexCount, a7->vertices().size());
  EXPECT_TRUE(a7->certificate().exactClassBijection);
  EXPECT_TRUE(a7->certificate().exactCellTopologyCopy);
  EXPECT_TRUE(a7->certificate().completeSourceSupport);
  EXPECT_TRUE(a7->certificate().materializedMeshValid);
}

TEST(M6CP1, A7ExactSourceSupportAcceptsVertexEdgeAndFaceInteriorClasses) {
  std::set<directional::authority::SourceSupportKind> observedKinds;
  const auto consume = [&](const PhaseFrontFixture &fixture) {
    auto a5Construction =
        directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
            fixture.mesh.V, fixture.mesh.F,
            fixture.network.phaseFront.product());
    const auto *a5 =
        std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
            &a5Construction);
    ASSERT_NE(a5, nullptr);
    auto a6Construction =
        directional::pipeline::SurfaceQuotientProducer::produce(*a5);
    const auto *a6 =
        std::get_if<directional::pipeline::SurfaceQuotientProduct>(
            &a6Construction);
    ASSERT_NE(a6, nullptr);
    auto a7Construction =
        directional::pipeline::SourceAttachedGeometryProducer::produce(
            fixture.mesh.V, fixture.mesh.F, *a5, *a6);
    const auto *a7 =
        std::get_if<directional::pipeline::SourceAttachedGeometryProduct>(
            &a7Construction);
    ASSERT_NE(a7, nullptr);
    for (const auto &certificate : a7->source_support_certificates()) {
      EXPECT_TRUE(certificate.exactCommonSupport);
      EXPECT_TRUE(certificate.everyMemberFaceIncident);
      EXPECT_TRUE(certificate.sameSimplexPointCoincidence);
      observedKinds.insert(
          directional::authority::support_kind(certificate.publishedSupport));
    }
  };

  consume(square_fixture());
  consume(hard_rail_fixture());
  EXPECT_EQ(observedKinds,
            (std::set<directional::authority::SourceSupportKind>{
                directional::authority::SourceSupportKind::Vertex,
                directional::authority::SourceSupportKind::Edge,
                directional::authority::SourceSupportKind::FaceInterior}));
}

TEST(M6CP1, A7RejectsSupportKindIdentityAndSameSimplexPointMismatches) {
  const auto &fixture = hard_rail_fixture();
  auto baselineConstruction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, fixture.mesh.F, fixture.network.phaseFront.product());
  const auto *baseline =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &baselineConstruction);
  ASSERT_NE(baseline, nullptr);
  auto a6Construction =
      directional::pipeline::SurfaceQuotientProducer::produce(*baseline);
  const auto *a6 = std::get_if<directional::pipeline::SurfaceQuotientProduct>(
      &a6Construction);
  ASSERT_NE(a6, nullptr);
  auto baselineA7Construction =
      directional::pipeline::SourceAttachedGeometryProducer::produce(
          fixture.mesh.V, fixture.mesh.F, *baseline, *a6);
  const auto *baselineA7 =
      std::get_if<directional::pipeline::SourceAttachedGeometryProduct>(
          &baselineA7Construction);
  ASSERT_NE(baselineA7, nullptr);

  const auto occurrenceFor = [](auto &occurrences,
                                const directional::authority::OccurrenceId id) {
    return std::find_if(occurrences.begin(), occurrences.end(),
                        [&](const auto &occurrence) {
                          return occurrence.id == id;
                        });
  };
  const auto supportCertificateForKind = [&](const auto kind) {
    return std::find_if(
        baselineA7->source_support_certificates().begin(),
        baselineA7->source_support_certificates().end(),
        [&](const auto &certificate) {
          return certificate.members.size() > 1U &&
                 directional::authority::support_kind(
                     certificate.publishedSupport) == kind;
        });
  };
  const auto publishWithOccurrenceMutation = [&](const auto &mutate) {
    auto cells = baseline->cells();
    auto occurrences = baseline->occurrences();
    auto relations = baseline->owned_relations();
    mutate(occurrences);
    return directional::pipeline::SurfaceOccurrenceComplexProducer::
        publish_records_for_validation(std::move(cells), std::move(occurrences),
                                       std::move(relations));
  };
  const auto expectA7Failure = [&](auto a5Construction,
                                   const auto expectedCode,
                                   const std::string &expectedSite) {
    const auto *a5 =
        std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
            &a5Construction);
    ASSERT_NE(a5, nullptr);
    auto rejected =
        directional::pipeline::SourceAttachedGeometryProducer::produce(
            fixture.mesh.V, fixture.mesh.F, *a5, *a6);
    const auto *failure =
        std::get_if<directional::pipeline::GeometryEmbeddingFailure>(&rejected);
    ASSERT_NE(failure, nullptr);
    EXPECT_EQ(failure->code, expectedCode);
    EXPECT_EQ(failure->site, expectedSite);
  };

  const auto multiMember = std::find_if(
      baselineA7->source_support_certificates().begin(),
      baselineA7->source_support_certificates().end(),
      [](const auto &certificate) { return certificate.members.size() > 1U; });
  ASSERT_NE(multiMember, baselineA7->source_support_certificates().end());
  const auto kindTarget = *std::find_if(
      multiMember->members.begin(), multiMember->members.end(),
      [&](const auto member) { return member != multiMember->representative; });
  const auto kindMismatch = publishWithOccurrenceMutation([&](auto &occurrences) {
    auto target = occurrenceFor(occurrences, kindTarget);
    ASSERT_NE(target, occurrences.end());
    const int face = target->point.face;
    ASSERT_GE(face, 0);
    const auto vertex = directional::authority::SourceVertexId::from_index(
        fixture.mesh.F(face, 0),
        static_cast<std::size_t>(fixture.mesh.V.rows()));
    ASSERT_TRUE(vertex.has_value());
    if (directional::authority::support_kind(target->support) ==
        directional::authority::SourceSupportKind::Vertex) {
      const auto edge = directional::authority::SourceEdgeTopologyKey::
          from_indices(fixture.mesh.F(face, 0), fixture.mesh.F(face, 1),
                       static_cast<std::size_t>(fixture.mesh.V.rows()));
      ASSERT_TRUE(edge.has_value());
      target->support = directional::authority::SourceEdgeSupport{edge.value()};
    } else {
      target->support = directional::authority::SourceVertexSupport{vertex.value()};
    }
  });
  expectA7Failure(
      std::move(kindMismatch),
      directional::pipeline::GeometryEmbeddingFailureCode::
          SourceSupportKindMismatch,
      "support-kind");

  const auto exerciseIdentityMismatch =
      [&](const directional::authority::SourceSupportKind kind) {
        const auto certificate = supportCertificateForKind(kind);
        ASSERT_NE(certificate,
                  baselineA7->source_support_certificates().end());
        const auto targetId = *std::find_if(
            certificate->members.begin(), certificate->members.end(),
            [&](const auto member) {
              return member != certificate->representative;
            });
        auto identityMismatch =
            publishWithOccurrenceMutation([&](auto &occurrences) {
              auto target = occurrenceFor(occurrences, targetId);
              ASSERT_NE(target, occurrences.end());
              const int face = target->point.face;
              ASSERT_GE(face, 0);
              if (const auto *vertex =
                      std::get_if<directional::authority::SourceVertexSupport>(
                          &target->support)) {
                bool replaced = false;
                for (int corner = 0; corner < 3 && !replaced; ++corner) {
                  const auto alternate =
                      directional::authority::SourceVertexId::from_index(
                          fixture.mesh.F(face, corner),
                          static_cast<std::size_t>(fixture.mesh.V.rows()));
                  ASSERT_TRUE(alternate.has_value());
                  if (alternate.value() != vertex->vertex) {
                    target->support =
                        directional::authority::SourceVertexSupport{alternate.value()};
                    replaced = true;
                  }
                }
                ASSERT_TRUE(replaced);
              } else if (const auto *edge =
                             std::get_if<
                                 directional::authority::SourceEdgeSupport>(
                                 &target->support)) {
                bool replaced = false;
                for (int corner = 0; corner < 3 && !replaced; ++corner) {
                  const auto alternate =
                      directional::authority::SourceEdgeTopologyKey::
                          from_indices(
                              fixture.mesh.F(face, corner),
                              fixture.mesh.F(face, (corner + 1) % 3),
                              static_cast<std::size_t>(fixture.mesh.V.rows()));
                  ASSERT_TRUE(alternate.has_value());
                  if (alternate.value() != edge->edge) {
                    target->support =
                        directional::authority::SourceEdgeSupport{alternate.value()};
                    replaced = true;
                  }
                }
                ASSERT_TRUE(replaced);
              } else {
                const auto *faceSupport =
                    std::get_if<
                        directional::authority::SourceFaceInteriorSupport>(
                        &target->support);
                ASSERT_NE(faceSupport, nullptr);
                bool replaced = false;
                for (int row = 0;
                     row < fixture.mesh.F.rows() && !replaced; ++row) {
                  const auto first =
                      directional::authority::SourceVertexId::from_index(
                          fixture.mesh.F(row, 0),
                          static_cast<std::size_t>(fixture.mesh.V.rows()));
                  const auto second =
                      directional::authority::SourceVertexId::from_index(
                          fixture.mesh.F(row, 1),
                          static_cast<std::size_t>(fixture.mesh.V.rows()));
                  const auto third =
                      directional::authority::SourceVertexId::from_index(
                          fixture.mesh.F(row, 2),
                          static_cast<std::size_t>(fixture.mesh.V.rows()));
                  ASSERT_TRUE(first.has_value());
                  ASSERT_TRUE(second.has_value());
                  ASSERT_TRUE(third.has_value());
                  const std::array<directional::authority::SourceVertexId, 3>
                      vertices{first.value(), second.value(), third.value()};
                  const auto alternate =
                      directional::authority::SourceFaceTopologyKey::make(
                          vertices);
                  ASSERT_TRUE(alternate.has_value());
                  if (alternate.value() != faceSupport->face) {
                    target->support =
                        directional::authority::SourceFaceInteriorSupport{
                            alternate.value()};
                    replaced = true;
                  }
                }
                ASSERT_TRUE(replaced);
              }
            });
        expectA7Failure(
            std::move(identityMismatch),
            directional::pipeline::GeometryEmbeddingFailureCode::
                SourceSupportIdentityMismatch,
            "support-identity");
      };

  exerciseIdentityMismatch(
      directional::authority::SourceSupportKind::Vertex);
  exerciseIdentityMismatch(
      directional::authority::SourceSupportKind::Edge);
  exerciseIdentityMismatch(
      directional::authority::SourceSupportKind::FaceInterior);

  const auto edgeCertificate = supportCertificateForKind(
      directional::authority::SourceSupportKind::Edge);
  ASSERT_NE(edgeCertificate, baselineA7->source_support_certificates().end());
  const auto edgeTarget = *std::find_if(
      edgeCertificate->members.begin(), edgeCertificate->members.end(),
      [&](const auto member) { return member != edgeCertificate->representative; });
  const auto edgePointMismatch = publishWithOccurrenceMutation([&](auto &occurrences) {
    auto target = occurrenceFor(occurrences, edgeTarget);
    ASSERT_NE(target, occurrences.end());
    const auto *edge =
        std::get_if<directional::authority::SourceEdgeSupport>(&target->support);
    ASSERT_NE(edge, nullptr);
    int firstCorner = -1;
    int secondCorner = -1;
    for (int corner = 0; corner < 3; ++corner) {
      const auto id = directional::authority::SourceVertexId::from_index(
          fixture.mesh.F(target->point.face, corner),
          static_cast<std::size_t>(fixture.mesh.V.rows()));
      ASSERT_TRUE(id.has_value());
      if (id.value() == edge->edge.first()) firstCorner = corner;
      if (id.value() == edge->edge.second()) secondCorner = corner;
    }
    ASSERT_GE(firstCorner, 0);
    ASSERT_GE(secondCorner, 0);
    const double denominator =
        target->point.barycentric(firstCorner) +
        target->point.barycentric(secondCorner);
    ASSERT_NE(denominator, 0.0);
    const double currentParameter =
        target->point.barycentric(secondCorner) / denominator;
    const double changedParameter = currentParameter < 0.5 ? 0.8 : 0.2;
    ASSERT_GT(std::abs(changedParameter - currentParameter), 1.0e-8);
    target->point.barycentric.setZero();
    target->point.barycentric(firstCorner) = 1.0 - changedParameter;
    target->point.barycentric(secondCorner) = changedParameter;
    target->point.position = Eigen::Vector3d::Zero();
    for (int corner = 0; corner < 3; ++corner) {
      target->point.position +=
          target->point.barycentric(corner) *
          fixture.mesh.V.row(fixture.mesh.F(target->point.face, corner))
              .transpose();
    }
    target->point.squaredDistance = 0.0;
  });
  expectA7Failure(
      std::move(edgePointMismatch),
      directional::pipeline::GeometryEmbeddingFailureCode::
          SourceSupportPointMismatch,
      "support-point");

  const auto faceCertificate = supportCertificateForKind(
      directional::authority::SourceSupportKind::FaceInterior);
  ASSERT_NE(faceCertificate, baselineA7->source_support_certificates().end());
  const auto faceTarget = *std::find_if(
      faceCertificate->members.begin(), faceCertificate->members.end(),
      [&](const auto member) { return member != faceCertificate->representative; });
  const auto facePointMismatch = publishWithOccurrenceMutation([&](auto &occurrences) {
    auto target = occurrenceFor(occurrences, faceTarget);
    ASSERT_NE(target, occurrences.end());
    Eigen::Index largest = 0;
    target->point.barycentric.maxCoeff(&largest);
    const Eigen::Index destination = (largest + 1) % 3;
    const double delta = std::min(0.125, target->point.barycentric(largest) * 0.5);
    ASSERT_GT(delta, 1.0e-8);
    target->point.barycentric(largest) -= delta;
    target->point.barycentric(destination) += delta;
    target->point.position = Eigen::Vector3d::Zero();
    for (int corner = 0; corner < 3; ++corner) {
      target->point.position +=
          target->point.barycentric(corner) *
          fixture.mesh.V.row(fixture.mesh.F(target->point.face, corner))
              .transpose();
    }
    target->point.squaredDistance = 0.0;
  });
  expectA7Failure(
      std::move(facePointMismatch),
      directional::pipeline::GeometryEmbeddingFailureCode::
          SourceSupportPointMismatch,
      "support-point");
}

TEST(M6CP1, A7RepresentativeIsInvariantToOccurrenceAndSourceRowOrder) {
  const auto produce = [](const PhaseFrontFixture &fixture) {
    auto a5Construction =
        directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
            fixture.mesh.V, fixture.mesh.F,
            fixture.network.phaseFront.product());
    const auto *a5 =
        std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
            &a5Construction);
    if (a5 == nullptr) {
      throw std::runtime_error("A5 construction failed in A7 permutation test.");
    }
    auto a6Construction =
        directional::pipeline::SurfaceQuotientProducer::produce(*a5);
    const auto *a6 =
        std::get_if<directional::pipeline::SurfaceQuotientProduct>(
            &a6Construction);
    if (a6 == nullptr) {
      throw std::runtime_error("A6 construction failed in A7 permutation test.");
    }
    auto a7Construction =
        directional::pipeline::SourceAttachedGeometryProducer::produce(
            fixture.mesh.V, fixture.mesh.F, *a5, *a6);
    const auto *a7 =
        std::get_if<directional::pipeline::SourceAttachedGeometryProduct>(
            &a7Construction);
    if (a7 == nullptr) {
      throw std::runtime_error("A7 construction failed in A7 permutation test.");
    }
    return *a7;
  };

  const auto baseline = produce(square_fixture());
  const auto permuted = produce(make_square_fixture_with_reversed_source_face_rows());
  ASSERT_EQ(baseline.vertices().size(), permuted.vertices().size());
  for (std::size_t row = 0; row < baseline.vertices().size(); ++row) {
    const auto &first = baseline.vertices()[row];
    const auto match = std::find_if(
        permuted.vertices().begin(), permuted.vertices().end(),
        [&](const auto &candidate) {
          return candidate.quotientClass == first.quotientClass;
        });
    ASSERT_NE(match, permuted.vertices().end());
    EXPECT_EQ(first.representative, match->representative);
    EXPECT_EQ(first.support, match->support);
    EXPECT_TRUE(first.position.isApprox(match->position, 1.0e-12));
    EXPECT_EQ(first.sourceTopologyRegions, match->sourceTopologyRegions);
    EXPECT_EQ(first.sourceCharts, match->sourceCharts);
    EXPECT_EQ(first.sourceIsolationSheets, match->sourceIsolationSheets);
  }
}

TEST(M6CP1, A7ProjectsCompleteClassLineageAndSelectedRelationValues) {
  const auto &fixture = hard_rail_fixture();
  auto a5Construction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, fixture.mesh.F, fixture.network.phaseFront.product());
  const auto *a5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &a5Construction);
  ASSERT_NE(a5, nullptr) << a5_rejection_message(a5Construction);
  auto a6Construction =
      directional::pipeline::SurfaceQuotientProducer::produce(*a5);
  const auto *a6 = std::get_if<directional::pipeline::SurfaceQuotientProduct>(
      &a6Construction);
  ASSERT_NE(a6, nullptr);
  auto a7Construction =
      directional::pipeline::SourceAttachedGeometryProducer::produce(
          fixture.mesh.V, fixture.mesh.F, *a5, *a6);
  const auto *a7 =
      std::get_if<directional::pipeline::SourceAttachedGeometryProduct>(
          &a7Construction);
  ASSERT_NE(a7, nullptr);

  for (const auto &vertex : a7->vertices()) {
    const auto quotient = std::find_if(
        a6->classes().begin(), a6->classes().end(), [&](const auto &candidate) {
          return candidate.id == vertex.quotientClass;
        });
    ASSERT_NE(quotient, a6->classes().end());
    EXPECT_EQ(vertex.sourceOccurrences, quotient->members);
    EXPECT_EQ(vertex.equivalences, quotient->equivalences);

    std::set<directional::authority::TopologyRegionId> expectedRegions;
    std::set<directional::geometry::SourceProjectionChart> expectedCharts;
    std::set<directional::authority::IsolationSheetId> expectedSheets;
    for (const auto member : quotient->members) {
      const auto occurrence = std::find_if(
          a5->occurrences().begin(), a5->occurrences().end(),
          [&](const auto &candidate) { return candidate.id == member; });
      ASSERT_NE(occurrence, a5->occurrences().end());
      expectedRegions.insert(occurrence->topologyRegion);
      expectedSheets.insert(occurrence->cornerWedgeSheets.begin(),
                            occurrence->cornerWedgeSheets.end());
      for (const auto &binding : occurrence->cornerWedgeBindings) {
        expectedCharts.insert(binding.chart);
      }
    }
    EXPECT_EQ(vertex.sourceTopologyRegions,
              (std::vector<directional::authority::TopologyRegionId>(
                  expectedRegions.begin(), expectedRegions.end())));
    EXPECT_EQ(vertex.sourceCharts,
              (std::vector<directional::geometry::SourceProjectionChart>(
                  expectedCharts.begin(), expectedCharts.end())));
    EXPECT_EQ(vertex.sourceIsolationSheets,
              (std::vector<directional::authority::IsolationSheetId>(
                  expectedSheets.begin(), expectedSheets.end())));

    std::vector<directional::geometry::SelectedRelationPathCertificate>
        expectedPaths;
    for (const auto &path : a6->selected_paths()) {
      if (path.quotientClass == vertex.quotientClass &&
          path.legacyProjection.has_value()) {
        expectedPaths.push_back(*path.legacyProjection);
      }
    }
    std::sort(expectedPaths.begin(), expectedPaths.end());
    expectedPaths.erase(std::unique(expectedPaths.begin(), expectedPaths.end()),
                        expectedPaths.end());
    EXPECT_EQ(vertex.selectedRelationPaths, expectedPaths);
  }
}

TEST(M6CP1, A7NeverConsumesPlacementTransportForGeometryOrLineage) {
  const auto &fixture = hard_rail_fixture();
  auto baselineA5Construction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, fixture.mesh.F, fixture.network.phaseFront.product());
  const auto *baselineA5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &baselineA5Construction);
  ASSERT_NE(baselineA5, nullptr);
  auto baselineA6Construction =
      directional::pipeline::SurfaceQuotientProducer::produce(*baselineA5);
  const auto *baselineA6 =
      std::get_if<directional::pipeline::SurfaceQuotientProduct>(
          &baselineA6Construction);
  ASSERT_NE(baselineA6, nullptr);

  const auto joining = std::find_if(
      baselineA6->relation_consumptions().begin(),
      baselineA6->relation_consumptions().end(), [](const auto &consumption) {
        return consumption.disposition ==
               directional::pipeline::QuotientRelationDisposition::Joining;
      });
  ASSERT_NE(joining, baselineA6->relation_consumptions().end());

  auto cells = baselineA5->cells();
  auto occurrences = baselineA5->occurrences();
  auto relations = baselineA5->owned_relations();
  auto relation = std::find_if(relations.begin(), relations.end(),
                               [&](const auto &candidate) {
                                 return candidate.id == joining->relation;
                               });
  ASSERT_NE(relation, relations.end());
  ASSERT_TRUE(relation->evidence.canonicalTransport.has_value());
  relation->evidence.canonicalTransport->shift.x += 7;

  auto mutatedA5Construction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::
          publish_records_for_validation(std::move(cells),
                                         std::move(occurrences),
                                         std::move(relations));
  const auto *mutatedA5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &mutatedA5Construction);
  ASSERT_NE(mutatedA5, nullptr);
  auto baselineA7Construction =
      directional::pipeline::SourceAttachedGeometryProducer::produce(
          fixture.mesh.V, fixture.mesh.F, *baselineA5, *baselineA6);
  const auto *baselineA7 =
      std::get_if<directional::pipeline::SourceAttachedGeometryProduct>(
          &baselineA7Construction);
  ASSERT_NE(baselineA7, nullptr);
  auto mutatedA7Construction =
      directional::pipeline::SourceAttachedGeometryProducer::produce(
          fixture.mesh.V, fixture.mesh.F, *mutatedA5, *baselineA6);
  const auto *mutatedA7 =
      std::get_if<directional::pipeline::SourceAttachedGeometryProduct>(
          &mutatedA7Construction);
  ASSERT_NE(mutatedA7, nullptr);

  ASSERT_EQ(baselineA7->vertices().size(), mutatedA7->vertices().size());
  for (std::size_t row = 0; row < baselineA7->vertices().size(); ++row) {
    const auto &first = baselineA7->vertices()[row];
    const auto &second = mutatedA7->vertices()[row];
    EXPECT_EQ(first.quotientClass, second.quotientClass);
    EXPECT_EQ(first.representative, second.representative);
    EXPECT_EQ(first.support, second.support);
    EXPECT_EQ(first.sourceOccurrences, second.sourceOccurrences);
    EXPECT_TRUE(first.position.isApprox(second.position, 1.0e-12));
    EXPECT_EQ(first.sourceTopologyRegions, second.sourceTopologyRegions);
    EXPECT_EQ(first.sourceCharts, second.sourceCharts);
    EXPECT_EQ(first.sourceIsolationSheets, second.sourceIsolationSheets);
    EXPECT_EQ(first.equivalences, second.equivalences);
    EXPECT_EQ(first.selectedRelationPaths, second.selectedRelationPaths);
  }
  EXPECT_EQ(baselineA7->topology(), mutatedA7->topology());
  EXPECT_EQ(baselineA7->boundary_loops(), mutatedA7->boundary_loops());
  EXPECT_TRUE(baselineA7->certificate().noPlacementTransportConsumed);
  EXPECT_TRUE(mutatedA7->certificate().noPlacementTransportConsumed);
}

TEST(M6CP1, A7CopiesA6TopologyWithoutClassMutation) {
  const auto &fixture = square_fixture();
  auto a5Construction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, fixture.mesh.F, fixture.network.phaseFront.product());
  const auto *a5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &a5Construction);
  ASSERT_NE(a5, nullptr);
  auto a6Construction =
      directional::pipeline::SurfaceQuotientProducer::produce(*a5);
  const auto *a6 = std::get_if<directional::pipeline::SurfaceQuotientProduct>(
      &a6Construction);
  ASSERT_NE(a6, nullptr);
  auto a7Construction =
      directional::pipeline::SourceAttachedGeometryProducer::produce(
          fixture.mesh.V, fixture.mesh.F, *a5, *a6);
  const auto *a7 =
      std::get_if<directional::pipeline::SourceAttachedGeometryProduct>(
          &a7Construction);
  ASSERT_NE(a7, nullptr);

  EXPECT_EQ(a7->topology(), a6->classed_cells());
  EXPECT_TRUE(a7->certificate().exactCellTopologyCopy);
  std::vector<directional::pipeline::SurfaceQuotientClassId> a6Classes;
  std::vector<directional::pipeline::SurfaceQuotientClassId> a7Classes;
  for (const auto &quotient : a6->classes()) a6Classes.push_back(quotient.id);
  for (const auto &vertex : a7->vertices()) a7Classes.push_back(vertex.quotientClass);
  EXPECT_EQ(a7Classes, a6Classes);
}

TEST(M6CP1, NonzeroZ4WitnessPassesProductionCompletionOwnership) {
  const auto &witness = sharp_bend_nonzero_z4_torus_witness_fixture();
  const auto materialized =
      directional::pipeline::build_authoritative_phase_front_mesh(
          witness.fixture.mesh.V, witness.fixture.mesh.F,
          witness.fixture.network.phaseFront.product());
  ASSERT_TRUE(materialized.success) << materialized.failure;

  const auto hardEdges = torus_row408_hard_edges(witness.fixture.mesh);
  const auto &sourceAuthority =
      witness.fixture.network.phaseFront.product().sourceTopologyRegions();

  auto tampered = materialized.mesh;
  auto lineage = std::find_if(
      tampered.vertexLineage.begin(), tampered.vertexLineage.end(),
      [](const auto &candidate) {
        return !candidate.sourceOccurrences.empty() &&
               candidate.sourceIsolationSheets.size() >= 2U;
      });
  ASSERT_NE(lineage, tampered.vertexLineage.end());
  const auto representativeFace = directional::authority::SourceFaceId::from_index(
      lineage->sourcePoint.face, sourceAuthority.face_count());
  ASSERT_TRUE(representativeFace);
  const auto representativeSheet =
      sourceAuthority.sheet_for_row(representativeFace.value());
  const auto representativeSheetPosition =
      std::find(lineage->sourceIsolationSheets.begin(),
                lineage->sourceIsolationSheets.end(), representativeSheet);
  ASSERT_NE(representativeSheetPosition, lineage->sourceIsolationSheets.end());
  lineage->sourceIsolationSheets.erase(representativeSheetPosition);

  std::string failure;
  EXPECT_FALSE(directional::geometry::pure_quad_detail::
                   validate_materialized_completion_domain_ownership(
                       tampered, witness.fixture.mesh.F, &sourceAuthority,
                       &hardEdges, failure));
  EXPECT_EQ(
      "CompletionOwnershipInvalidRetainedSourceAuthority:representative-face",
      failure);

  auto mesh = materialized.mesh;
  failure.clear();
  EXPECT_TRUE(directional::geometry::pure_quad_detail::
                  validate_materialized_completion_domain_ownership(
                      mesh, witness.fixture.mesh.F, &sourceAuthority,
                      &hardEdges, failure))
      << failure;
  EXPECT_TRUE(failure.empty());
}


int first_edge_of_kind(const PhaseFrontDraft &phaseFront,
                       const SurfaceFrontBoundaryKind kind);

TEST(M6CP1, A5OwnsPhaseFrontRegionAndBoundaryValidationBeforeA6) {
  const auto &fixture = square_fixture();
  PhaseFrontDraft tampered = phase_front_draft(fixture);
  const int ordinary =
      first_edge_of_kind(tampered, SurfaceFrontBoundaryKind::OrdinaryInterior);
  ASSERT_GE(ordinary, 0);
  auto &edge = tampered.edges[static_cast<std::size_t>(ordinary)];
  const int opposite = edge.oppositeEdge;
  ASSERT_GE(opposite, 0);
  const auto interiorTopology = test_source_edge_topology(
      0, 2, static_cast<std::size_t>(fixture.mesh.V.rows()));
  edge.oppositeEdge = -1;
  edge.exterior = true;
  edge.boundaryKind = SurfaceFrontBoundaryKind::GenuineSourceBoundary;
  edge.route = boundary_route_from_topology(interiorTopology);
  auto &other = tampered.edges[static_cast<std::size_t>(opposite)];
  other.oppositeEdge = -1;
  other.exterior = true;
  other.boundaryKind = SurfaceFrontBoundaryKind::GenuineSourceBoundary;
  other.route = boundary_route_from_topology(interiorTopology);

  auto construction = construct_phase_front_product(std::move(tampered));
  const auto *front =
      std::get_if<directional::geometry::SurfacePhaseFrontProduct>(&construction);
  ASSERT_NE(front, nullptr);
  auto a5 = directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
      fixture.mesh.V, fixture.mesh.F, *front);
  const auto *error =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplexError>(&a5);
  ASSERT_NE(error, nullptr);
  EXPECT_EQ(directional::pipeline::SurfaceOccurrenceComplexErrorCode::
                FalseAuthoritativeSourceBoundary,
            error->code);
}

TEST(M6CP1, A5OwnsIsolationAndHardRailRouteValidationWithFrozenNames) {
  const auto &fixture = hard_rail_fixture();
  PhaseFrontDraft tampered = phase_front_draft(fixture);
  const int hardRail =
      first_edge_of_kind(tampered, SurfaceFrontBoundaryKind::HardRail);
  ASSERT_GE(hardRail, 0);
  auto &edge = tampered.edges[static_cast<std::size_t>(hardRail)];
  ASSERT_TRUE(route_is_all_interior(edge.route));
  std::vector<directional::authority::TransitionStep> steps(
      edge.route.steps().begin(), edge.route.steps().end());
  steps.push_back(steps.front());
  edge.route = directional::authority::CanonicalRoute::from_observed_steps(
      std::move(steps));

  auto construction = construct_phase_front_product(std::move(tampered));
  const auto *front =
      std::get_if<directional::geometry::SurfacePhaseFrontProduct>(&construction);
  ASSERT_NE(front, nullptr)
      << (std::get_if<directional::geometry::SurfacePhaseFrontProductError>(
              &construction)
              ? describe_phase_front_product_error(
                    std::get<directional::geometry::SurfacePhaseFrontProductError>(
                        construction))
              : "no factory error");
  auto a5 = directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
      fixture.mesh.V, fixture.mesh.F, *front);
  const auto *error =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplexError>(&a5);
  ASSERT_NE(error, nullptr);
  EXPECT_TRUE(
      error->code == directional::pipeline::SurfaceOccurrenceComplexErrorCode::
                         HardRailRouteAuthorityInvalid ||
      error->code == directional::pipeline::SurfaceOccurrenceComplexErrorCode::
                         InvalidHardRailAuthority);

  const auto adapter = directional::pipeline::build_authoritative_phase_front_mesh(
      fixture.mesh.V, fixture.mesh.F, *front);
  EXPECT_FALSE(adapter.success);
  EXPECT_EQ("InvalidHardRailAuthority", adapter.failure);

  auto splitA5 = directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
      split_isolation_fixture().mesh.V, split_isolation_fixture().mesh.F,
      split_isolation_fixture().network.phaseFront.product());
  EXPECT_NE(std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(&splitA5),
            nullptr);
}

TEST(M6CP1, A5ValidationPrecedencePreservesHardRailAuthorityBeforeTransport) {
  const auto &fixture = hard_rail_fixture();
  PhaseFrontDraft tampered = phase_front_draft(fixture);
  const int hardRail =
      first_edge_of_kind(tampered, SurfaceFrontBoundaryKind::HardRail);
  ASSERT_GE(hardRail, 0);
  auto &edge = tampered.edges[static_cast<std::size_t>(hardRail)];
  ASSERT_TRUE(route_is_all_interior(edge.route));
  std::vector<directional::authority::TransitionStep> steps(
      edge.route.steps().begin(), edge.route.steps().end());
  steps.push_back(steps.front());
  edge.route = directional::authority::CanonicalRoute::from_observed_steps(
      std::move(steps));

  auto construction = construct_phase_front_product(std::move(tampered));
  const auto *front =
      std::get_if<directional::geometry::SurfacePhaseFrontProduct>(&construction);
  ASSERT_NE(front, nullptr)
      << (std::get_if<directional::geometry::SurfacePhaseFrontProductError>(
              &construction)
              ? describe_phase_front_product_error(
                    std::get<directional::geometry::SurfacePhaseFrontProductError>(
                        construction))
              : "no factory error");
  auto a5 = directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
      fixture.mesh.V, fixture.mesh.F, *front);
  const auto *a5Error =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplexError>(&a5);
  ASSERT_NE(a5Error, nullptr)
      << "A5 must stop malformed HardRail authority before A6 transport";
  const auto adapter = directional::pipeline::build_authoritative_phase_front_mesh(
      fixture.mesh.V, fixture.mesh.F, *front);
  EXPECT_FALSE(adapter.success);
  EXPECT_EQ("InvalidHardRailAuthority", adapter.failure);
}


TEST(M6CP1, ThinAdapterOutputIsPureProjectionOfStageProducts) {
  const auto expect_surface_point_equal = [](const auto &actual,
                                             const auto &expected) {
    EXPECT_EQ(actual.face, expected.face);
    EXPECT_EQ(actual.component, expected.component);
    EXPECT_EQ(actual.sheet, expected.sheet);
    for (int axis = 0; axis < 3; ++axis) {
      EXPECT_EQ(actual.barycentric(axis), expected.barycentric(axis));
      EXPECT_EQ(actual.position(axis), expected.position(axis));
    }
    EXPECT_EQ(actual.squaredDistance, expected.squaredDistance);
  };

  const auto verify = [&](const auto &fixture) {
    const auto &front = fixture.network.phaseFront.product();
    auto a5Construction =
        directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
            fixture.mesh.V, fixture.mesh.F, front);
    const auto *a5 =
        std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
            &a5Construction);
    ASSERT_NE(a5, nullptr) << a5_rejection_message(a5Construction);
    auto a6Construction = directional::pipeline::SurfaceQuotientProducer::produce(*a5);
    const auto *a6 =
        std::get_if<directional::pipeline::SurfaceQuotientProduct>(
            &a6Construction);
    ASSERT_NE(a6, nullptr);
    auto a7Construction =
        directional::pipeline::SourceAttachedGeometryProducer::produce(
            fixture.mesh.V, fixture.mesh.F, *a5, *a6);
    const auto *a7 =
        std::get_if<directional::pipeline::SourceAttachedGeometryProduct>(
            &a7Construction);
    ASSERT_NE(a7, nullptr);

    const auto adapter =
        directional::pipeline::build_authoritative_phase_front_mesh(
            fixture.mesh.V, fixture.mesh.F, front);
    ASSERT_TRUE(adapter.success) << adapter.failure;
    EXPECT_TRUE(adapter.failure.empty());
    EXPECT_EQ(adapter.invalidCell, -1);
    EXPECT_EQ(adapter.invalidEdge, -1);
    EXPECT_EQ(adapter.connectedComponents,
              a7->certificate().connectedComponents);
    EXPECT_EQ(adapter.boundaryLoopCount,
              static_cast<int>(a7->certificate().boundaryLoopCount));
    EXPECT_EQ(adapter.eulerCharacteristic,
              a7->certificate().eulerCharacteristic);

    std::set<directional::authority::TopologyRegionId> expectedRegions;
    for (const auto &occurrence : a5->occurrences()) {
      expectedRegions.insert(occurrence.topologyRegion);
    }
    EXPECT_EQ(adapter.consumedTopologyRegions, expectedRegions.size());
    EXPECT_EQ(adapter.consumedInternalIsolationSeams,
              a5->certificate().validatedIsolationCertificateCount);
    std::set<directional::authority::PeriodicRelationId> expectedPeriodic;
    for (const auto &certificate : a6->relation_certificates()) {
      if (certificate.relation.periodicRelation.has_value()) {
        expectedPeriodic.insert(certificate.relation.periodicRelation.value());
      }
    }
    EXPECT_EQ(adapter.consumedPeriodicHolonomies, expectedPeriodic.size());

    EXPECT_EQ(adapter.mesh.sourcePatch, 0);
    EXPECT_EQ(adapter.mesh.domainIdentity,
              directional::geometry::SurfaceCellDomainIdentity{});
    EXPECT_EQ(adapter.mesh.backend,
              directional::geometry::PureQuadCompletionBackend::ClosedForm);
    EXPECT_FALSE(adapter.mesh.usesCenterFan);
    EXPECT_TRUE(adapter.mesh.boundaryNodeIdentities.empty());
    EXPECT_TRUE(adapter.mesh.sourceSideEdgeCounts.empty());

    const std::size_t vertexCount = a7->vertices().size();
    ASSERT_EQ(adapter.mesh.vertices.size(), vertexCount);
    ASSERT_EQ(adapter.mesh.vertexPositions.rows(),
              static_cast<int>(vertexCount));
    ASSERT_EQ(adapter.mesh.vertexPositions.cols(), 3);
    ASSERT_EQ(adapter.mesh.vertexProvenance.size(), vertexCount);
    ASSERT_EQ(adapter.mesh.vertexLineage.size(), vertexCount);

    std::map<directional::pipeline::SurfaceQuotientClassId, int> rowByClass;
    for (std::size_t row = 0; row < vertexCount; ++row) {
      const auto &expected = a7->vertices()[row];
      ASSERT_TRUE(rowByClass.emplace(expected.quotientClass,
                                     static_cast<int>(row)).second);
      EXPECT_EQ(adapter.mesh.vertices[row], static_cast<int>(row));
      for (int axis = 0; axis < 3; ++axis) {
        EXPECT_EQ(adapter.mesh.vertexPositions(static_cast<int>(row), axis),
                  expected.position(axis));
      }
      expect_surface_point_equal(adapter.mesh.vertexProvenance[row],
                                 expected.sourcePoint);

      const auto &lineage = adapter.mesh.vertexLineage[row];
      EXPECT_EQ(lineage.outputVertex, static_cast<int>(row));
      EXPECT_EQ(lineage.kind,
                directional::geometry::PureQuadVertexLineageKind::SourceTriangle);
      expect_surface_point_equal(lineage.sourcePoint, expected.sourcePoint);
      const directional::geometry::PureQuadFeatureIntervalLineage defaultFeature{};
      EXPECT_EQ(lineage.featureInterval.railId, defaultFeature.railId);
      EXPECT_EQ(lineage.featureInterval.curveId, defaultFeature.curveId);
      expect_surface_point_equal(lineage.featureInterval.start,
                                 defaultFeature.start);
      expect_surface_point_equal(lineage.featureInterval.end,
                                 defaultFeature.end);
      EXPECT_EQ(lineage.featureInterval.parameter, defaultFeature.parameter);
      EXPECT_EQ(lineage.stitchIdentity,
                directional::geometry::PureQuadStitchIdentity{});
      EXPECT_EQ(lineage.authoritativeIdentity,
                directional::geometry::PureQuadStitchIdentity{});
      EXPECT_EQ(lineage.sourcePatch, 0);
      EXPECT_EQ(lineage.localVertex, static_cast<int>(row));
      EXPECT_EQ(lineage.sourceTopologyRegions, expected.sourceTopologyRegions);
      EXPECT_EQ(lineage.sourceCharts, expected.sourceCharts);
      EXPECT_EQ(lineage.sourceIsolationSheets, expected.sourceIsolationSheets);
      EXPECT_EQ(lineage.sourceSupport, expected.support);
      const auto compatibilityId = directional::authority::QuotientClassId::from_index(
          row, vertexCount);
      ASSERT_TRUE(compatibilityId);
      EXPECT_EQ(lineage.quotientClass, compatibilityId.value());
      EXPECT_EQ(lineage.sourceOccurrences, expected.sourceOccurrences);
      EXPECT_EQ(lineage.equivalences, expected.equivalences);
      EXPECT_EQ(lineage.selectedRelationPaths, expected.selectedRelationPaths);
    }

    const auto canonical_cycle = [](const std::vector<int> &cycle) {
      std::vector<int> best;
      for (std::size_t offset = 0; offset < cycle.size(); ++offset) {
        std::vector<int> rotated;
        rotated.reserve(cycle.size());
        for (std::size_t index = 0; index < cycle.size(); ++index) {
          rotated.push_back(cycle[(offset + index) % cycle.size()]);
        }
        if (best.empty() || rotated < best) best = std::move(rotated);
      }
      return best;
    };
    struct ExpectedQuad {
      std::vector<int> vertices;
      std::vector<int> canonical;
      int cellIndex = -1;
    };
    std::vector<ExpectedQuad> expectedQuads;
    for (const auto &cell : a7->topology()) {
      ExpectedQuad expected;
      expected.cellIndex = static_cast<int>(cell.id.index());
      for (const auto &corner : cell.corners) {
        expected.vertices.push_back(rowByClass.at(corner));
      }
      expected.canonical = canonical_cycle(expected.vertices);
      expectedQuads.push_back(std::move(expected));
    }
    std::sort(expectedQuads.begin(), expectedQuads.end(),
              [](const auto &first, const auto &second) {
                return first.canonical < second.canonical;
              });
    ASSERT_EQ(adapter.mesh.quads.size(), expectedQuads.size());
    ASSERT_EQ(adapter.mesh.quadLineage.size(), expectedQuads.size());
    for (std::size_t row = 0; row < expectedQuads.size(); ++row) {
      EXPECT_EQ(adapter.mesh.quads[row], expectedQuads[row].vertices);
      const auto &lineage = adapter.mesh.quadLineage[row];
      EXPECT_EQ(lineage.outputQuad, static_cast<int>(row));
      EXPECT_EQ(lineage.sourcePatch, 0);
      EXPECT_EQ(lineage.operation,
                directional::geometry::PureQuadCompletionBackend::ClosedForm);
      EXPECT_EQ(lineage.operationLocalQuad, expectedQuads[row].cellIndex);
      EXPECT_EQ(lineage.completionVariant, 0);
      EXPECT_FALSE(lineage.boundaryOnly);
      EXPECT_EQ(lineage.canonicalStitchCycleHash, 0U);
      EXPECT_EQ(lineage.canonicalAuthoritativeCycleHash, 0U);
    }

    std::vector<std::vector<int>> expectedBoundaryLoops;
    for (const auto &classLoop : a7->boundary_loops()) {
      std::vector<int> loop;
      for (const auto &quotientClass : classLoop) {
        loop.push_back(rowByClass.at(quotientClass));
      }
      if (!loop.empty()) {
        const auto minimum = std::min_element(loop.begin(), loop.end());
        std::rotate(loop.begin(), minimum, loop.end());
      }
      expectedBoundaryLoops.push_back(std::move(loop));
    }
    std::sort(expectedBoundaryLoops.begin(), expectedBoundaryLoops.end());
    EXPECT_EQ(adapter.mesh.boundaryLoops, expectedBoundaryLoops);
    std::vector<int> expectedBoundaryVertices;
    for (const auto &loop : expectedBoundaryLoops) {
      expectedBoundaryVertices.insert(expectedBoundaryVertices.end(),
                                      loop.begin(), loop.end());
    }
    EXPECT_EQ(adapter.mesh.boundaryVertices, expectedBoundaryVertices);
  };

  verify(hard_rail_fixture());
  verify(split_isolation_fixture());
  verify(nonzero_z4_torus_witness_fixture().fixture);
}


// RA-169 C1: with open rails published, the checked factory requires the
// rail chains to cover every hard-feature edge. An interior non-hard edge
// away from every rail splits no gauge-pin region, so only cover can fire.
TEST(M6CP3, ProducedTorusOrphanHardFeatureEdgeRejectsAtCheckedFactoryCover) {
  const auto &torus = torus_fixture();
  const auto &front = torus.network.phaseFront.product();
  ASSERT_FALSE(front.hardRailTerminalContacts().empty());
  ASSERT_FALSE(front.hardRailOpenChains().empty());
  ASSERT_TRUE(std::holds_alternative<directional::geometry::SurfacePhaseFrontProduct>(
      construct_phase_front_product(phase_front_draft(torus))));
  std::set<directional::authority::SourceVertexId> railVertices;
  for (const auto &[rail, chain] : front.hardRailOpenChains()) {
    (void)rail;
    railVertices.insert(chain.vertices.begin(), chain.vertices.end());
  }
  for (const auto &[rail, chain] : front.hardRailClosedChains()) {
    (void)rail;
    railVertices.insert(chain.vertices.begin(), chain.vertices.end());
  }
  const auto vertexCount = static_cast<std::size_t>(torus.mesh.V.rows());
  std::map<directional::authority::SourceEdgeTopologyKey, int> incidence;
  for (int row = 0; row < torus.mesh.F.rows(); ++row) {
    for (int corner = 0; corner < 3; ++corner) {
      ++incidence[test_source_edge_topology(
          torus.mesh.F(row, corner), torus.mesh.F(row, (corner + 1) % 3),
          vertexCount)];
    }
  }
  std::optional<directional::authority::SourceEdgeTopologyKey> orphan;
  for (const auto &[edge, count] : incidence) {
    if (count == 2 && !front.hardFeatureEdges().contains(edge) &&
        !railVertices.contains(edge.first()) &&
        !railVertices.contains(edge.second())) {
      orphan = edge;
      break;
    }
  }
  ASSERT_TRUE(orphan.has_value())
      << "the witness requires an interior edge away from every rail";

  PhaseFrontDraft torn = phase_front_draft(torus);
  ASSERT_TRUE(torn.hardFeatureEdges.insert(*orphan).second);
  auto result = construct_phase_front_product(std::move(torn));
  const auto *error =
      std::get_if<directional::geometry::SurfacePhaseFrontProductError>(&result);
  ASSERT_NE(error, nullptr) << "the checked factory must reject an orphan hard edge";
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontProductErrorCode::
                InvalidSourceAuthority,
            error->code);
  EXPECT_EQ("open-rail-cover", error->sourceAuthoritySite);
}

TEST(M6CP1, A6ClosedComplexBoundaryIsCombinatoriallyEquivalentOnProducedTorus) {
  const auto &fixture = torus_fixture();
  const auto hardEdges = torus_row408_hard_edges(fixture.mesh);
  const auto run = run_retained_torus_pipeline();
  ASSERT_TRUE(run.surfaceCellContext.hasTraceNetwork);
  ASSERT_TRUE(run.surfaceCellContext.hasArrangement)
      << retained_pipeline_first_failure(run);
  const auto &network = run.surfaceCellContext.productSnapshots.traceNetwork;
  const auto &phaseFront = network.phaseFront.product();
  ASSERT_EQ(network.proposals.size(), phaseFront.cells().size());
  const auto samePoint = [](const directional::geometry::SurfaceTracePoint &first,
                            const directional::geometry::SurfaceTracePoint &second) {
    return first.face == second.face &&
           (first.barycentric.array() == second.barycentric.array()).all();
  };
  const auto sameSegment = [](
                               const directional::geometry::SurfaceTraceSegment &first,
                               const directional::geometry::SurfaceTraceSegment &second) {
    return first.face == second.face &&
           (first.startBarycentric.array() == second.startBarycentric.array()).all() &&
           (first.endBarycentric.array() == second.endBarycentric.array()).all() &&
           first.family == second.family && first.sign == second.sign &&
           first.entryEdge == second.entryEdge && first.exitEdge == second.exitEdge &&
           first.matching == second.matching &&
           first.matchingEffort == second.matchingEffort &&
           first.sourceChart == second.sourceChart &&
           first.entryRoute == second.entryRoute && first.railId == second.railId &&
           first.curveId == second.curveId &&
           first.railIntervalIndex == second.railIntervalIndex &&
           first.railSideSign == second.railSideSign && first.railT0 == second.railT0 &&
           first.railT1 == second.railT1;
  };
  for (std::size_t row = 0; row < network.proposals.size(); ++row) {
    for (std::size_t corner = 0; corner < 4U; ++corner) {
      EXPECT_TRUE(samePoint(network.proposals[row].corners[corner],
                            phaseFront.cells()[row].corners[corner]));
    }
    for (std::size_t side = 0; side < 4U; ++side) {
      const auto &proposalPath = network.proposals[row].boundaryPaths[side];
      const auto &cellPath = phaseFront.cells()[row].boundaryPaths[side];
      ASSERT_EQ(proposalPath.size(), cellPath.size());
      for (std::size_t segment = 0; segment < proposalPath.size(); ++segment) {
        EXPECT_TRUE(sameSegment(proposalPath[segment], cellPath[segment]));
      }
    }
  }

  std::string firstTorusClosedComplexFailure;
  const auto view = build_torus_closed_complex_view(
      fixture.mesh, phaseFront, hardEdges, &firstTorusClosedComplexFailure);
  ASSERT_TRUE(view.has_value()) << firstTorusClosedComplexFailure;
  ASSERT_TRUE(view->closed);
  ASSERT_TRUE(view->edgeIncidenceBijection);
  ASSERT_TRUE(view->protectionLabelsCertified);
  const auto &arrangement = run.surfaceCellContext.productSnapshots.arrangement;

  using ChainKey = std::pair<int, int>;
  std::map<ChainKey, std::set<int>> chainEdges;
  std::set<int> proposalOwnedEdges;
  for (const auto &halfedge : arrangement.halfedges) {
    if (halfedge.twin < 0 ||
        halfedge.twin >= static_cast<int>(arrangement.halfedges.size())) {
      continue;
    }
    const int canonical = std::min(halfedge.id, halfedge.twin);
    for (const auto &provenance : halfedge.provenance) {
      if (provenance.proposalId < 0 || provenance.proposalSide < 0) continue;
      ASSERT_LT(provenance.proposalId, static_cast<int>(network.proposals.size()));
      ASSERT_LT(provenance.proposalSide, 4);
      chainEdges[{provenance.proposalId, provenance.proposalSide}].insert(canonical);
      proposalOwnedEdges.insert(canonical);
    }
  }
  for (const auto &halfedge : arrangement.halfedges) {
    if (halfedge.twin < 0 || halfedge.id > halfedge.twin) continue;
    EXPECT_EQ(proposalOwnedEdges.count(halfedge.id), 1U)
        << "non-proposal arrangement edge " << halfedge.id;
  }

  struct ChainShape {
    std::set<int> edges;
    std::set<int> nodes;
    std::set<int> endpoints;
    bool hardFeature = false;
  };
  std::map<ChainKey, ChainShape> chains;
  for (const auto &[key, edgeIds] : chainEdges) {
    ChainShape shape;
    shape.edges = edgeIds;
    std::map<int, int> degree;
    std::optional<bool> hardFeature;
    for (const int edgeId : edgeIds) {
      ASSERT_GE(edgeId, 0);
      ASSERT_LT(edgeId, static_cast<int>(arrangement.halfedges.size()));
      const auto &edge = arrangement.halfedges[static_cast<std::size_t>(edgeId)];
      ASSERT_GE(edge.twin, 0);
      const auto &twin = arrangement.halfedges[static_cast<std::size_t>(edge.twin)];
      ++degree[edge.from];
      ++degree[edge.to];
      shape.nodes.insert(edge.from);
      shape.nodes.insert(edge.to);
      const bool edgeHardFeature = edge.hardFeature || twin.hardFeature;
      if (!hardFeature.has_value()) hardFeature = edgeHardFeature;
      EXPECT_EQ(edgeHardFeature, hardFeature.value());
    }
    for (const auto &[node, nodeDegree] : degree) {
      if (nodeDegree == 1) {
        shape.endpoints.insert(node);
      } else {
        EXPECT_EQ(nodeDegree, 2) << "chain interior node=" << node;
      }
    }
    EXPECT_EQ(shape.endpoints.size(), 2U);
    shape.hardFeature = hardFeature.value_or(false);
    chains.emplace(key, std::move(shape));
  }

  auto occurrenceConstruction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, fixture.mesh.F, phaseFront);
  const auto *occurrenceComplex =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &occurrenceConstruction);
  ASSERT_NE(occurrenceComplex, nullptr);

  std::map<directional::authority::CellId, int> rowByCell;
  std::map<directional::authority::CellId,
           const directional::pipeline::SurfaceOccurrenceCell *>
      occurrenceCellById;
  for (std::size_t row = 0; row < phaseFront.cells().size(); ++row) {
    rowByCell.emplace(phaseFront.cells()[row].id, static_cast<int>(row));
  }
  for (const auto &cell : occurrenceComplex->cells()) {
    occurrenceCellById.emplace(cell.id, &cell);
  }

  std::map<directional::authority::OccurrenceId, int> nodeByOccurrence;
  for (const auto &quad : view->quads) {
    const int row = rowByCell.at(quad.id);
    const auto *cell = occurrenceCellById.at(quad.id);
    for (int corner = 0; corner < 4; ++corner) {
      const auto &previous = chains.at({row, (corner + 3) % 4}).nodes;
      const auto &next = chains.at({row, corner}).nodes;
      std::vector<int> intersection;
      std::set_intersection(previous.begin(), previous.end(), next.begin(), next.end(),
                            std::back_inserter(intersection));
      ASSERT_EQ(intersection.size(), 1U);
      const auto occurrence = cell->cornerOccurrences[static_cast<std::size_t>(corner)];
      ASSERT_TRUE(nodeByOccurrence.emplace(occurrence, intersection.front()).second);
    }
  }
  EXPECT_EQ(nodeByOccurrence.size(), occurrenceComplex->occurrences().size());

  std::map<directional::pipeline::SurfaceOccurrenceRelationId,
           const directional::pipeline::SurfaceOccurrenceRelation *>
      relationById;
  for (const auto &relation : occurrenceComplex->owned_relations()) {
    ASSERT_TRUE(relationById.emplace(relation.id, &relation).second);
  }
  const auto relationHasIsolation = [](const auto &relation) {
    if (!relation.evidence.equivalence.isolationTransitions.empty() ||
        !relation.evidence.firstSideIsolationEvidence.empty() ||
        !relation.evidence.secondSideIsolationEvidence.empty()) {
      return true;
    }
    const auto spanHasIsolation = [](const auto &span) {
      return span.has_value() && !span->isolationTransitions.empty();
    };
    return spanHasIsolation(relation.evidence.firstEndpointSpan) ||
           spanHasIsolation(relation.evidence.secondEndpointSpan);
  };
  const auto sideHasIsolation = [&](const auto &side) {
    const auto *cell = occurrenceCellById.at(side.cell);
    const auto &authority =
        cell->directedSideAuthority[static_cast<std::size_t>(side.side)];
    if (!authority.isolationEvidence.empty()) return true;
    return std::any_of(authority.spans.begin(), authority.spans.end(),
                       [](const auto &span) {
                         return !span.isolationTransitions.empty();
                       });
  };

  std::map<directional::pipeline::SurfaceQuotientSideId, int> frontEdgeBySide;
  for (std::size_t edgeIndex = 0; edgeIndex < phaseFront.edges().size(); ++edgeIndex) {
    const auto &frontEdge = phaseFront.edges()[edgeIndex];
    if (frontEdge.filledSide < 0 || frontEdge.filledSide >= 4) continue;
    ASSERT_TRUE(frontEdgeBySide
                    .emplace(directional::pipeline::SurfaceQuotientSideId{
                                 frontEdge.filledCell,
                                 static_cast<std::uint8_t>(frontEdge.filledSide)},
                             static_cast<int>(edgeIndex))
                    .second);
  }

  for (const auto &edge : view->edges) {
    ASSERT_EQ(edge.id.incidentSides.size(), 2U);
    const auto firstSide = edge.id.incidentSides[0];
    const auto secondSide = edge.id.incidentSides[1];
    const auto *firstCell = occurrenceCellById.at(firstSide.cell);
    const auto *secondCell = occurrenceCellById.at(secondSide.cell);
    const auto firstDirected =
        firstCell->directedSides[static_cast<std::size_t>(firstSide.side)];
    const auto secondDirected =
        secondCell->directedSides[static_cast<std::size_t>(secondSide.side)];

    const auto &firstChain = chains.at(
        {rowByCell.at(firstSide.cell), static_cast<int>(firstSide.side)});
    const auto &secondChain = chains.at(
        {rowByCell.at(secondSide.cell), static_cast<int>(secondSide.side)});
    EXPECT_EQ(firstChain.hardFeature, edge.hardFeatureProtected);
    EXPECT_EQ(secondChain.hardFeature, edge.hardFeatureProtected);
    EXPECT_EQ(firstChain.endpoints,
              (std::set<int>{nodeByOccurrence.at(firstDirected.first),
                             nodeByOccurrence.at(firstDirected.second)}));
    EXPECT_EQ(secondChain.endpoints,
              (std::set<int>{nodeByOccurrence.at(secondDirected.first),
                             nodeByOccurrence.at(secondDirected.second)}));

    const int firstFront = frontEdgeBySide.at(firstSide);
    const int secondFront = frontEdgeBySide.at(secondSide);
    ASSERT_EQ(phaseFront.edges()[static_cast<std::size_t>(firstFront)].oppositeEdge,
              secondFront);
    ASSERT_EQ(phaseFront.edges()[static_cast<std::size_t>(secondFront)].oppositeEdge,
              firstFront);

    ASSERT_EQ(edge.evidence.size(), 2U);
    std::set<std::pair<directional::authority::OccurrenceId,
                       directional::authority::OccurrenceId>>
        expectedEndpointPairs;
    const auto canonicalPair = [](auto first, auto second) {
      if (second < first) std::swap(first, second);
      return std::pair{first, second};
    };
    expectedEndpointPairs.insert(
        canonicalPair(firstDirected.first, secondDirected.second));
    expectedEndpointPairs.insert(
        canonicalPair(firstDirected.second, secondDirected.first));
    std::set<std::pair<directional::authority::OccurrenceId,
                       directional::authority::OccurrenceId>>
        certifiedEndpointPairs;
    bool relationIsolation = false;
    for (const auto &relationId : edge.evidence) {
      const auto relation = relationById.find(relationId);
      ASSERT_NE(relation, relationById.end());
      certifiedEndpointPairs.insert(canonicalPair(
          relation->second->firstOccurrence, relation->second->secondOccurrence));
      relationIsolation = relationIsolation || relationHasIsolation(*relation->second);
      if (edge.relationKind ==
          directional::pipeline::SurfaceQuotientEdgeRelationKind::Ordinary) {
        EXPECT_EQ(relation->second->id.kind,
                  directional::pipeline::SurfaceOccurrenceRelationKind::OrdinaryFront);
      } else if (edge.relationKind ==
                 directional::pipeline::SurfaceQuotientEdgeRelationKind::HardRail) {
        EXPECT_EQ(relation->second->id.kind,
                  directional::pipeline::SurfaceOccurrenceRelationKind::HardRail);
        EXPECT_EQ(relation->second->id.hardRail, edge.hardRail);
      } else {
        EXPECT_EQ(relation->second->id.kind,
                  directional::pipeline::SurfaceOccurrenceRelationKind::Periodic);
        EXPECT_EQ(relation->second->id.periodicRelation, edge.periodicRelation);
      }
    }
    EXPECT_EQ(certifiedEndpointPairs, expectedEndpointPairs);

    const bool isolationSeam =
        relationIsolation || sideHasIsolation(firstSide) || sideHasIsolation(secondSide);
    const bool requiresExactSharedArrangement =
        edge.relationKind ==
            directional::pipeline::SurfaceQuotientEdgeRelationKind::Ordinary &&
        !isolationSeam;
    if (requiresExactSharedArrangement) {
      EXPECT_EQ(firstChain.edges, secondChain.edges);
      EXPECT_EQ(nodeByOccurrence.at(firstDirected.first),
                nodeByOccurrence.at(secondDirected.second));
      EXPECT_EQ(nodeByOccurrence.at(firstDirected.second),
                nodeByOccurrence.at(secondDirected.first));
    }
  }

}

TEST(M6CP1, A6ClosedComplexBoundaryPreservesHardRailAndPeriodicLabels) {
  const auto &fixture = torus_fixture();
  const auto hardEdges = torus_row408_hard_edges(fixture.mesh);
  auto a5Construction = directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
      fixture.mesh.V, fixture.mesh.F, fixture.network.phaseFront.product());
  const auto *a5 = std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
      &a5Construction);
  ASSERT_NE(a5, nullptr)
      << "torus downstream first rejection="
      << a5_rejection_message(a5Construction);
  auto a6Construction = directional::pipeline::SurfaceQuotientProducer::produce(
      *a5, hardEdges);
  const auto *a6 = std::get_if<directional::pipeline::SurfaceQuotientProduct>(
      &a6Construction);
  const auto *a6Error =
      std::get_if<directional::pipeline::SurfaceQuotientProductError>(
          &a6Construction);
  ASSERT_NE(a6, nullptr)
      << "torus downstream first rejection=A6:"
      << (a6Error == nullptr ? "unexpected-disposition"
                             : directional::pipeline::
                                   surface_quotient_product_error_name(
                                       a6Error->code));
  ASSERT_TRUE(a6->closed_complex_view().has_value())
      << "torus downstream first rejection=A6:closed-complex-view-unavailable";
  const auto &view = a6->closed_complex_view().value();

  std::map<directional::authority::CellId,
           const directional::pipeline::SurfaceOccurrenceCell *> cellById;
  for (const auto &cell : a5->cells()) cellById.emplace(cell.id, &cell);
  std::set<directional::authority::SourceEdgeTopologyKey> protectedCarriers;
  std::size_t periodicProtected = 0U;
  for (const auto &edge : view.edges) {
    if (edge.relationKind ==
        directional::pipeline::SurfaceQuotientEdgeRelationKind::HardRail) {
      EXPECT_TRUE(edge.hardRail.has_value());
      EXPECT_TRUE(edge.hardFeatureProtected);
      EXPECT_FALSE(edge.periodicRelation.has_value());
    } else if (edge.relationKind ==
               directional::pipeline::SurfaceQuotientEdgeRelationKind::Periodic) {
      EXPECT_TRUE(edge.periodicRelation.has_value());
      EXPECT_FALSE(edge.hardRail.has_value());
      if (edge.hardFeatureProtected) ++periodicProtected;
    } else {
      EXPECT_FALSE(edge.hardRail.has_value());
      EXPECT_FALSE(edge.periodicRelation.has_value());
    }
    if (!edge.hardFeatureProtected) continue;
    for (const auto &side : edge.id.incidentSides) {
      const auto &sourceCell = *cellById.at(side.cell);
      for (const auto &span :
           sourceCell.directedSideAuthority[static_cast<std::size_t>(side.side)].spans) {
        if (span.collinearEdge.has_value()) {
          protectedCarriers.insert(span.collinearEdge.value());
        } else if (const auto *support =
                       std::get_if<directional::authority::SourceEdgeSupport>(
                           &span.support)) {
          protectedCarriers.insert(support->edge);
        }
      }
    }
  }
  EXPECT_GT(periodicProtected, 0U)
      << "produced torus hard features are PeriodicCut carriers";
  EXPECT_EQ(protectedCarriers, hardEdges);
}

TEST(M6CP1, A6ClosedComplexBoundaryPreservesQuotientVertexLineage) {
  const auto &fixture = torus_fixture();
  auto a5Construction = directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
      fixture.mesh.V, fixture.mesh.F, fixture.network.phaseFront.product());
  const auto *a5 = std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
      &a5Construction);
  ASSERT_NE(a5, nullptr)
      << "torus downstream first rejection="
      << a5_rejection_message(a5Construction);
  auto a6Construction = directional::pipeline::SurfaceQuotientProducer::produce(
      *a5, torus_row408_hard_edges(fixture.mesh));
  const auto *a6 = std::get_if<directional::pipeline::SurfaceQuotientProduct>(
      &a6Construction);
  const auto *a6Error =
      std::get_if<directional::pipeline::SurfaceQuotientProductError>(
          &a6Construction);
  ASSERT_NE(a6, nullptr)
      << "torus downstream first rejection=A6:"
      << (a6Error == nullptr ? "unexpected-disposition"
                             : directional::pipeline::
                                   surface_quotient_product_error_name(
                                       a6Error->code));
  ASSERT_TRUE(a6->closed_complex_view().has_value())
      << "torus downstream first rejection=A6:closed-complex-view-unavailable";
  const auto &view = a6->closed_complex_view().value();
  ASSERT_EQ(view.vertices.size(), a6->classes().size());
  for (std::size_t row = 0; row < view.vertices.size(); ++row) {
    EXPECT_EQ(view.vertices[row], a6->classes()[row].id);
    EXPECT_EQ(view.vertices[row].members, a6->classes()[row].members);
    EXPECT_FALSE(view.vertices[row].members.empty());
  }
}

TEST(M6CP1, A6BoundaryCandidateExtractionHasIndependentEligibilityOracle) {
  const auto &fixture = torus_fixture();
  std::string firstTorusClosedComplexFailure;
  const auto view = build_torus_closed_complex_view(
      fixture.mesh, fixture.network.phaseFront.product(),
      torus_row408_hard_edges(fixture.mesh),
      &firstTorusClosedComplexFailure);
  ASSERT_TRUE(view.has_value()) << firstTorusClosedComplexFailure;

  std::map<directional::pipeline::SurfaceQuotientClassId,
           std::vector<std::size_t>> incidentEdges;
  std::map<directional::pipeline::SurfaceQuotientEdgeId, std::size_t> edgeIndexById;
  for (std::size_t edgeIndex = 0; edgeIndex < view->edges.size(); ++edgeIndex) {
    const auto &edge = view->edges[edgeIndex];
    incidentEdges[edge.first].push_back(edgeIndex);
    incidentEdges[edge.second].push_back(edgeIndex);
    ASSERT_TRUE(edgeIndexById.emplace(edge.id, edgeIndex).second);
  }

  std::vector<std::size_t> parent(view->edges.size());
  std::iota(parent.begin(), parent.end(), 0U);
  const auto findRoot = [&](std::size_t value) {
    std::size_t root = value;
    while (parent[root] != root) root = parent[root];
    while (parent[value] != value) {
      const std::size_t next = parent[value];
      parent[value] = root;
      value = next;
    }
    return root;
  };
  const auto unite = [&](const std::size_t first, const std::size_t second) {
    const std::size_t a = findRoot(first);
    const std::size_t b = findRoot(second);
    if (a != b) parent[b] = a;
  };
  for (const auto &[vertex, edges] : incidentEdges) {
    (void)vertex;
    if (edges.size() != 4U ||
        std::any_of(edges.begin(), edges.end(), [&](const std::size_t edgeIndex) {
          return view->edges[edgeIndex].id.incidentSides.size() != 2U;
        })) {
      continue;
    }
    for (const std::size_t first : edges) {
      std::vector<std::size_t> opposite;
      for (const std::size_t second : edges) {
        if (second == first) continue;
        bool sharesQuad = false;
        for (const auto &firstSide : view->edges[first].id.incidentSides) {
          for (const auto &secondSide : view->edges[second].id.incidentSides) {
            sharesQuad = sharesQuad || firstSide.cell == secondSide.cell;
          }
        }
        if (!sharesQuad) opposite.push_back(second);
      }
      ASSERT_EQ(opposite.size(), 1U)
          << "regular quotient vertex must have one edge-loop continuation";
      unite(first, opposite.front());
    }
  }

  std::map<std::size_t, directional::pipeline::SurfaceQuotientEdgeId> minimumByRoot;
  for (std::size_t edgeIndex = 0; edgeIndex < view->edges.size(); ++edgeIndex) {
    const std::size_t root = findRoot(edgeIndex);
    const auto found = minimumByRoot.find(root);
    if (found == minimumByRoot.end() || view->edges[edgeIndex].id < found->second) {
      minimumByRoot[root] = view->edges[edgeIndex].id;
    }
  }
  std::vector<std::pair<directional::pipeline::SurfaceQuotientEdgeId, std::size_t>>
      orderedRoots;
  for (const auto &[root, minimumEdge] : minimumByRoot) {
    orderedRoots.emplace_back(minimumEdge, root);
  }
  std::sort(orderedRoots.begin(), orderedRoots.end());
  std::map<std::size_t, std::uint32_t> ordinalByRoot;
  for (std::size_t ordinal = 0; ordinal < orderedRoots.size(); ++ordinal) {
    ordinalByRoot.emplace(orderedRoots[ordinal].second,
                          static_cast<std::uint32_t>(ordinal));
  }
  std::map<std::uint32_t,
           std::vector<directional::pipeline::SurfaceQuotientEdgeId>>
      independentlyGroupedEdges;
  for (std::size_t edgeIndex = 0; edgeIndex < view->edges.size(); ++edgeIndex) {
    const std::uint32_t expected = ordinalByRoot.at(findRoot(edgeIndex));
    EXPECT_EQ(view->edges[edgeIndex].stripOrdinal, expected);
    independentlyGroupedEdges[expected].push_back(view->edges[edgeIndex].id);
  }
  for (auto &[ordinal, edges] : independentlyGroupedEdges) {
    (void)ordinal;
    std::sort(edges.begin(), edges.end());
  }

  directional::geometry::SurfaceSimplificationCandidateExtractionOptions options;
  options.includeProtectedCandidatesForDiagnostics = false;
  const auto extracted =
      directional::pipeline::extract_surface_quotient_simplification_candidates(
          *view, options);
  const auto independentlyEligible = [&](const auto &candidate,
                                         const auto &subject) {
    const auto expectedGroup = independentlyGroupedEdges.find(candidate.stripOrdinal);
    if (expectedGroup == independentlyGroupedEdges.end() || candidate.edges.empty()) {
      return false;
    }
    auto candidateEdges = candidate.edges;
    std::sort(candidateEdges.begin(), candidateEdges.end());
    if (candidateEdges != expectedGroup->second) return false;

    std::map<directional::pipeline::SurfaceQuotientClassId, int> globalValence;
    std::set<directional::pipeline::SurfaceQuotientClassId> boundaryVertices;
    for (const auto &edge : subject.edges) {
      ++globalValence[edge.first];
      ++globalValence[edge.second];
      if (edge.id.incidentSides.size() == 1U) {
        boundaryVertices.insert(edge.first);
        boundaryVertices.insert(edge.second);
      }
    }

    std::map<directional::pipeline::SurfaceQuotientClassId, int> degree;
    std::set<directional::pipeline::SurfaceQuotientClassId> vertices;
    std::set<directional::authority::CellId> cells;
    std::set<directional::authority::PeriodicRelationId> periodicRelations;
    bool touchesHardFeature = false;
    bool touchesBoundary = false;
    for (const auto &edgeId : candidateEdges) {
      const auto edgeIndex = edgeIndexById.find(edgeId);
      if (edgeIndex == edgeIndexById.end()) return false;
      const auto &edge = subject.edges[edgeIndex->second];
      if (edge.stripOrdinal != candidate.stripOrdinal) return false;
      ++degree[edge.first];
      ++degree[edge.second];
      vertices.insert(edge.first);
      vertices.insert(edge.second);
      touchesHardFeature = touchesHardFeature || edge.hardFeatureProtected;
      touchesBoundary = touchesBoundary || edge.id.incidentSides.size() == 1U;
      if (edge.periodicRelation.has_value()) {
        periodicRelations.insert(edge.periodicRelation.value());
      }
      for (const auto &side : edge.id.incidentSides) cells.insert(side.cell);
    }
    bool touchesSingularity = false;
    for (const auto &vertex : vertices) {
      if (boundaryVertices.count(vertex) == 0U && globalValence[vertex] != 4) {
        touchesSingularity = true;
      }
    }
    if (candidate.touchesHardFeature != touchesHardFeature ||
        candidate.touchesBoundary != touchesBoundary ||
        candidate.touchesSingularity != touchesSingularity ||
        candidate.sideFeasible != !cells.empty() || touchesHardFeature ||
        touchesBoundary || touchesSingularity) {
      return false;
    }
    if (candidate.vertices !=
        std::vector<directional::pipeline::SurfaceQuotientClassId>(
            vertices.begin(), vertices.end()) ||
        candidate.cells != std::vector<directional::authority::CellId>(
                               cells.begin(), cells.end()) ||
        candidate.periodicRelations !=
            std::vector<directional::authority::PeriodicRelationId>(
                periodicRelations.begin(), periodicRelations.end())) {
      return false;
    }

    int degreeOne = 0;
    for (const auto &[vertex, value] : degree) {
      (void)vertex;
      if (value == 1) {
        ++degreeOne;
      } else if (value != 2) {
        return false;
      }
    }
    if (candidate.type ==
        directional::geometry::SurfaceSimplificationCandidateType::ClosedLoop) {
      return degreeOne == 0;
    }
    return candidate.type ==
               directional::geometry::SurfaceSimplificationCandidateType::OpenStrip &&
           degreeOne == 2;
  };

  ASSERT_FALSE(extracted.candidates.empty());
  for (const auto &candidate : extracted.candidates) {
    EXPECT_TRUE(independentlyEligible(candidate, *view));
  }
  const auto found = std::find_if(
      extracted.candidates.begin(), extracted.candidates.end(),
      [&](const auto &candidate) {
        return candidate.type ==
                   directional::geometry::SurfaceSimplificationCandidateType::ClosedLoop &&
               independentlyEligible(candidate, *view);
      });
  ASSERT_NE(found, extracted.candidates.end());
  const auto originalEdges = found->edges;
  ASSERT_FALSE(originalEdges.empty());

  auto tampered = *view;
  const auto tamperedEdge = std::find_if(
      tampered.edges.begin(), tampered.edges.end(),
      [&](const auto &edge) { return edge.id == originalEdges.front(); });
  ASSERT_NE(tamperedEdge, tampered.edges.end());
  tamperedEdge->hardFeatureProtected = true;
  const auto tamperedCandidates =
      directional::pipeline::extract_surface_quotient_simplification_candidates(
          tampered, options);
  const auto unchanged = std::find_if(
      tamperedCandidates.candidates.begin(), tamperedCandidates.candidates.end(),
      [&](const auto &candidate) { return candidate.edges == originalEdges; });
  EXPECT_EQ(unchanged, tamperedCandidates.candidates.end());
  EXPECT_FALSE(independentlyEligible(*found, tampered));
}

int first_edge_of_kind(const SurfacePhaseFrontResult &phaseFront,
                       const SurfaceFrontBoundaryKind kind) {
  for (int edge = 0; edge < static_cast<int>(phaseFront.product().edges().size()); ++edge) {
    if (phaseFront.product().edges()[static_cast<std::size_t>(edge)].boundaryKind == kind) {
      return edge;
    }
  }
  return -1;
}

int first_edge_of_kind(const PhaseFrontDraft &phaseFront,
                       const SurfaceFrontBoundaryKind kind) {
  for (int edge = 0; edge < static_cast<int>(phaseFront.edges.size()); ++edge) {
    if (phaseFront.edges[static_cast<std::size_t>(edge)].boundaryKind == kind) {
      return edge;
    }
  }
  return -1;
}

struct TransitionIndexDomainWitness {
  std::size_t cell = 0;
  std::size_t side = 0;
  std::size_t segment = 0;
  std::size_t route = 0;
  directional::authority::SourceEdgeTopologyKey topology;
  int sourceWideCompact = -1;
  int regionLocalCompact = -1;
  int fullEfRow = -1;
};

TransitionIndexDomainWitness transition_index_domain_witness() {
  const auto &fixture = transition_domain_fixture();
  const auto sourceIncidence = directional::geometry::
      surface_cell_tracing_detail::edge_faces(fixture.mesh.F);
  const auto sourceWide = directional::geometry::
      surface_cell_tracing_detail::edge_matching_indices(sourceIncidence);
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(
          fixture.mesh, constant_xy_field(fixture.mesh.F.rows()));

  for (std::size_t cellIndex = 0;
       cellIndex < fixture.network.phaseFront.product().cells().size(); ++cellIndex) {
    const auto &cell = fixture.network.phaseFront.product().cells()[cellIndex];
    const auto region = std::find_if(
        fixture.network.phaseFront.product().sourceTopologyRegions().regions().begin(),
        fixture.network.phaseFront.product().sourceTopologyRegions().regions().end(),
        [&](const auto &candidate) {
          return candidate.id() == cell.sourceTopologyRegion;
        });
    if (region == fixture.network.phaseFront.product().sourceTopologyRegions().regions().end() ||
        region->faces().empty()) {
      continue;
    }
    const auto regionalRows =
        fixture.network.phaseFront.product().sourceTopologyRegions().rows_for_region(
            region->id());
    Eigen::MatrixXi regionalFaces(
        static_cast<Eigen::Index>(regionalRows.size()), 3);
    for (std::size_t row = 0; row < regionalRows.size(); ++row) {
      regionalFaces.row(static_cast<Eigen::Index>(row)) =
          fixture.mesh.F.row(static_cast<Eigen::Index>(
              regionalRows[row].index()));
    }
    const auto regionalIncidence = directional::geometry::
        surface_cell_tracing_detail::edge_faces(regionalFaces);
    const auto regionLocal = directional::geometry::
        surface_cell_tracing_detail::edge_matching_indices(regionalIncidence);

    for (std::size_t side = 0; side < cell.boundaryPaths.size(); ++side) {
      const auto &path = cell.boundaryPaths[side];
      for (std::size_t segmentIndex = 0; segmentIndex < path.size();
           ++segmentIndex) {
        const auto &segment = path[segmentIndex];
        const auto routeSteps = segment.entryRoute.oriented_steps();
        for (std::size_t route = 0; route < routeSteps.size(); ++route) {
          const auto &step = routeSteps[route];
          if (step.kind() != directional::authority::TransitionStepKind::Interior ||
              !step.interior().has_value()) {
            continue;
          }
          const auto globalIndex = sourceWide.find(step.topology());
          const auto localIndex = regionLocal.find(step.topology());
          const auto incident = sourceIncidence.find(step.topology());
          if (globalIndex == sourceWide.end() ||
              localIndex == regionLocal.end() ||
              incident == sourceIncidence.end() || incident->second[0] < 0 ||
              incident->second[1] < 0 ||
              step.interior()->index() !=
                  static_cast<std::size_t>(globalIndex->second)) {
            continue;
          }
          const auto topology = globalIndex->first;

          int transitionCount = 0;
          int fullEfRow = -1;
          for (const auto &candidate : crossField.edgeTransitions) {
            const bool sameTopology =
                test_source_edge_topology(
                    candidate.sourceVertex0, candidate.sourceVertex1) ==
                topology;
            const bool reciprocalFaces =
                (candidate.firstFace == incident->second[0] &&
                 candidate.secondFace == incident->second[1]) ||
                (candidate.firstFace == incident->second[1] &&
                 candidate.secondFace == incident->second[0]);
            if (!sameTopology || !reciprocalFaces) continue;
            ++transitionCount;
            fullEfRow = candidate.sourceEdge;
          }
          if (transitionCount != 1 || fullEfRow < 0 ||
              fullEfRow >= fixture.mesh.EV.rows() ||
              test_source_edge_topology(
                  fixture.mesh.EV(fullEfRow, 0),
                  fixture.mesh.EV(fullEfRow, 1)) != topology) {
            continue;
          }
          const bool reciprocalEfFaces =
              (fixture.mesh.EF(fullEfRow, 0) == incident->second[0] &&
               fixture.mesh.EF(fullEfRow, 1) == incident->second[1]) ||
              (fixture.mesh.EF(fullEfRow, 0) == incident->second[1] &&
               fixture.mesh.EF(fullEfRow, 1) == incident->second[0]);
          if (!reciprocalEfFaces || globalIndex->second < 0 ||
              localIndex->second < 0 ||
              globalIndex->second == localIndex->second ||
              fullEfRow == globalIndex->second ||
              fullEfRow == localIndex->second) {
            continue;
          }
          return {cellIndex, side, segmentIndex, route, step.topology(),
                  globalIndex->second, localIndex->second, fullEfRow};
        }
      }
    }
  }
  throw std::runtime_error(
      "Missing serialized route topology with distinct source-wide, "
      "region-local, and EF transition indices");
}

bool replace_transition_index(PhaseFrontDraft &phaseFront,
                               const TransitionIndexDomainWitness &witness,
                               const int replacement) {
  if (witness.cell >= phaseFront.cells.size()) return false;
  auto &cell = phaseFront.cells[witness.cell];
  if (witness.side >= cell.boundaryPaths.size()) return false;
  auto &path = cell.boundaryPaths[witness.side];
  if (witness.segment >= path.size()) return false;
  auto &segment = path[witness.segment];
  auto steps = segment.entryRoute.oriented_steps();
  if (witness.route >= steps.size()) return false;
  const auto &original = steps[witness.route];
  if (original.kind() != directional::authority::TransitionStepKind::Interior ||
      !original.interior().has_value() || original.topology() != witness.topology ||
      original.interior()->index() !=
          static_cast<std::size_t>(witness.sourceWideCompact)) {
    return false;
  }
  const auto replacementId =
      directional::authority::InteriorTransitionId::from_index(
          replacement, static_cast<std::size_t>(replacement + 1));
  if (!replacementId) return false;
  const auto replacementStep = directional::authority::TransitionStep::interior(
      original.topology(), replacementId.value(), original.transport(),
      original.orientation());
  if (!replacementStep) return false;
  steps[witness.route] = replacementStep.value();
  segment.entryRoute =
      directional::authority::CanonicalRoute::from_observed_steps(
          std::move(steps));
  const auto mutated = segment.entryRoute.oriented_steps();
  return witness.route < mutated.size() && mutated[witness.route].interior() &&
         mutated[witness.route].interior()->index() ==
             static_cast<std::size_t>(replacement) &&
         mutated[witness.route].topology() == witness.topology;
}

directional::pipeline::RemeshResult semantic_two_component_result() {
  directional::pipeline::RemeshProduct result;
  result.vertices.resize(8, 3);
  result.vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0,
      0.0, 1.0, 0.0, 3.0, 0.0, 0.0, 4.0, 0.0, 0.0, 4.0, 1.0, 0.0,
      3.0, 1.0, 0.0;
  result.faces.resize(2, 4);
  result.faces << 0, 1, 2, 3, 4, 5, 6, 7;
  result.degrees = Eigen::VectorXi::Constant(2, 4);
  for (int vertex = 0; vertex < 8; ++vertex) {
    const int component = vertex / 4;
    directional::geometry::PureQuadVertexLineage lineage;
    lineage.outputVertex = vertex;
    lineage.sourcePoint.face = component;
    lineage.sourcePoint.component = component;
    lineage.sourcePoint.sheet = component;
    lineage.sourcePoint.barycentric = Eigen::Vector3d(1.0, 0.0, 0.0);
    lineage.sourcePoint.position = result.vertices.row(vertex).transpose();
    lineage.sourcePoint.squaredDistance = 0.0;
    lineage.sourceTopologyRegions = {test_topology_region_id(component)};
    lineage.sourceIsolationSheets = {test_isolation_sheet_id(component)};
    lineage.sourceCharts = {test_projection_chart(component, component)};
    lineage.sourceSupport = test_source_vertex_support(vertex % 4);
    result.outputVertexLineage.push_back(std::move(lineage));
  }
  for (int face = 0; face < 2; ++face) {
    directional::geometry::PureQuadFaceLineage lineage;
    lineage.outputQuad = face;
    lineage.sourcePatch = face;
    lineage.operationLocalQuad = face;
    result.outputQuadLineage.push_back(lineage);
  }
  return directional::pipeline::RemeshResult::produced(
      std::move(result), directional::pipeline::RemeshProductKind::Meshed,
      true);
}

directional::pipeline::RemeshResult permute_semantic_output_rows(
    const directional::pipeline::RemeshResult &source) {
  directional::pipeline::RemeshProduct permuted = source.product();
  const std::array<int, 8> newToOld{7, 6, 5, 4, 3, 2, 1, 0};
  std::array<int, 8> oldToNew{};
  for (int vertex = 0; vertex < 8; ++vertex) {
    oldToNew[static_cast<std::size_t>(
        newToOld[static_cast<std::size_t>(vertex)])] = vertex;
    permuted.vertices.row(vertex) =
        source.product().vertices.row(newToOld[static_cast<std::size_t>(vertex)]);
  }
  for (int face = 0; face < 2; ++face) {
    const int oldFace = 1 - face;
    for (int corner = 0; corner < 4; ++corner) {
      permuted.faces(face, corner) = oldToNew[static_cast<std::size_t>(
          source.product().faces(oldFace, corner))];
    }
  }
  permuted.outputVertexLineage.clear();
  for (int vertex = 0; vertex < 8; ++vertex) {
    auto lineage = source.product().outputVertexLineage[static_cast<std::size_t>(
        newToOld[static_cast<std::size_t>(vertex)])];
    lineage.outputVertex = vertex;
    permuted.outputVertexLineage.push_back(std::move(lineage));
  }
  permuted.outputQuadLineage.clear();
  for (int face = 0; face < 2; ++face) {
    auto lineage = source.product().outputQuadLineage[static_cast<std::size_t>(1 - face)];
    lineage.outputQuad = face;
    permuted.outputQuadLineage.push_back(std::move(lineage));
  }
  const auto *publication = source.produced_product();
  if (publication == nullptr) {
    throw std::invalid_argument("Permutation requires a produced remesh product.");
  }
  return directional::pipeline::RemeshResult::produced(
      std::move(permuted), publication->kind, publication->crossFieldAccepted,
      source.surfaceCellContext, source.diagnostics);
}

TEST(SurfaceCellTransitionQuotient,
     SourceWideCompactTransitionIndexIsIndependentOfRegionPartition) {
  const auto &fixture = transition_domain_fixture();
  const auto witness = transition_index_domain_witness();
  ASSERT_GE(witness.sourceWideCompact, 0);
  ASSERT_GE(witness.regionLocalCompact, 0);
  ASSERT_GE(witness.fullEfRow, 0);
  EXPECT_NE(witness.sourceWideCompact, witness.regionLocalCompact);
  EXPECT_NE(witness.sourceWideCompact, witness.fullEfRow);
  EXPECT_NE(witness.regionLocalCompact, witness.fullEfRow);

  ASSERT_LT(witness.cell, fixture.network.phaseFront.product().cells().size());
  const auto &witnessCell = fixture.network.phaseFront.product().cells()[witness.cell];
  ASSERT_LT(witness.side, witnessCell.boundaryPaths.size());
  const auto &witnessPath = witnessCell.boundaryPaths[witness.side];
  ASSERT_LT(witness.segment, witnessPath.size());
  const auto &witnessSegment = witnessPath[witness.segment];
  const auto witnessSteps = witnessSegment.entryRoute.oriented_steps();
  ASSERT_LT(witness.route, witnessSteps.size());
  ASSERT_TRUE(witnessSteps[witness.route].interior().has_value());
  EXPECT_EQ(static_cast<std::size_t>(witness.sourceWideCompact),
            witnessSteps[witness.route].interior()->index());
  EXPECT_EQ(witness.topology, witnessSteps[witness.route].topology());

  const auto sourceIncidence = directional::geometry::
      surface_cell_tracing_detail::edge_faces(fixture.mesh.F);
  const auto sourceWide = directional::geometry::
      surface_cell_tracing_detail::edge_matching_indices(sourceIncidence);
  for (const auto &cell : fixture.network.phaseFront.product().cells()) {
    for (const auto &path : cell.boundaryPaths) {
      for (const auto &segment : path) {
        for (const auto &step : segment.entryRoute.oriented_steps()) {
          ASSERT_EQ(directional::authority::TransitionStepKind::Interior,
                    step.kind());
          ASSERT_TRUE(step.interior().has_value());
          const auto expected = sourceWide.find(step.topology());
          ASSERT_NE(expected, sourceWide.end());
          EXPECT_EQ(static_cast<std::size_t>(expected->second),
                    step.interior()->index());
        }
      }
    }
  }

  bool observedGenuineBoundary = false;
  for (const auto &edge : fixture.network.phaseFront.product().edges()) {
    if (edge.boundaryKind != SurfaceFrontBoundaryKind::GenuineSourceBoundary) {
      continue;
    }
    observedGenuineBoundary = true;
    EXPECT_TRUE(route_is_all_boundary(edge.route));
  }
  EXPECT_TRUE(observedGenuineBoundary);

  const auto result = materialize(fixture, fixture.network.phaseFront);
  ASSERT_TRUE(result.success) << result.failure;
}

TEST(SurfaceCellTransitionQuotient,
     FullEfTransitionRowCannotReplaceSourceWideCompactIndex) {
  const auto &fixture = transition_domain_fixture();
  const auto witness = transition_index_domain_witness();
  PhaseFrontDraft tampered = phase_front_draft(fixture);
  ASSERT_TRUE(replace_transition_index(tampered, witness, witness.fullEfRow));
  const auto result = materialize(fixture, tampered);
  EXPECT_FALSE(result.success);
  EXPECT_EQ("InvalidAuthoritativeTransitionSourceEdge", result.failure);
}

TEST(SurfaceCellTransitionQuotient,
     RegionLocalCompactTransitionIndexCannotReplaceSourceWideIndex) {
  const auto &fixture = transition_domain_fixture();
  const auto witness = transition_index_domain_witness();
  PhaseFrontDraft tampered = phase_front_draft(fixture);
  ASSERT_TRUE(
      replace_transition_index(tampered, witness, witness.regionLocalCompact));
  const auto result = materialize(fixture, tampered);
  EXPECT_FALSE(result.success);
  EXPECT_EQ("InvalidAuthoritativeTransitionSourceEdge", result.failure);
}

TEST(SurfaceCellTransitionQuotient,
     TopologyOnlyGenuineBoundaryMaterializes) {
  const auto &fixture = square_fixture();
  std::size_t genuineBoundaries = 0U;
  for (const auto &edge : fixture.network.phaseFront.product().edges()) {
    if (edge.boundaryKind != SurfaceFrontBoundaryKind::GenuineSourceBoundary) {
      continue;
    }
    ++genuineBoundaries;
    EXPECT_TRUE(edge.exterior);
    EXPECT_LT(edge.oppositeEdge, 0);
    EXPECT_TRUE(route_is_all_boundary(edge.route));
  }
  EXPECT_GT(genuineBoundaries, 0U);
  const auto result = materialize(fixture, fixture.network.phaseFront);
  ASSERT_TRUE(result.success) << result.failure;
  EXPECT_EQ(1, result.connectedComponents);
  EXPECT_EQ(1, result.boundaryLoopCount);
  EXPECT_EQ(1, result.eulerCharacteristic);
}

TEST(SurfaceCellTransitionQuotient,
     GenuineBoundaryWithInventedInteriorIndexIsRejected) {
  const auto &fixture = square_fixture();
  PhaseFrontDraft tampered = phase_front_draft(fixture);
  const int boundary = first_edge_of_kind(
      tampered, SurfaceFrontBoundaryKind::GenuineSourceBoundary);
  ASSERT_GE(boundary, 0);
  auto &edge = tampered.edges[static_cast<std::size_t>(boundary)];
  ASSERT_TRUE(route_is_all_boundary(edge.route));
  const auto transition =
      directional::authority::InteriorTransitionId::from_index(0, 1);
  ASSERT_TRUE(transition);
  const auto step = directional::authority::TransitionStep::interior(
      edge.route.steps().front().topology(), transition.value(),
      directional::authority::GridAutomorphism::identity(),
      directional::authority::Orientation::Forward);
  ASSERT_TRUE(step);
  edge.route = directional::authority::CanonicalRoute::from_observed_steps(
      {step.value()});
  const auto result = materialize(fixture, tampered);
  EXPECT_FALSE(result.success);
  EXPECT_EQ("InvalidSourceBoundaryAuthority", result.failure);
}

TEST(SurfaceCellIsolationSeamCertificateAuthority,
     ReciprocalIsolationSeamCertificateMaterializes) {
  const auto &fixture = split_isolation_fixture();
  ASSERT_EQ(1U,
            fixture.network.phaseFront.product().isolationSeamTransportCertificates()
                .size());
  const auto &certificate =
      fixture.network.phaseFront.product().isolationSeamTransportCertificates().front();
  EXPECT_LT(certificate.transition().index(), fixture.mesh.EF.rows());
  EXPECT_NE(certificate.firstSheet(), certificate.secondSheet());
  EXPECT_EQ(certificate.forward().inverse(), certificate.reverse());
  EXPECT_NE(0U, directional::geometry::surface_cell_tracing_detail::
                    isolation_seam_transport_certificate_hash(certificate));
  const auto result = materialize(fixture, fixture.network.phaseFront);
  ASSERT_TRUE(result.success) << result.failure;
  EXPECT_EQ(1U, result.consumedInternalIsolationSeams);
}

TEST(SurfaceCellIsolationSeamCertificateAuthority,
     MissingIsolationSeamCertificateIsRejected) {
  const auto &fixture = split_isolation_fixture();
  PhaseFrontDraft tampered = phase_front_draft(fixture);
  ASSERT_FALSE(tampered.certificates.empty());
  tampered.certificates.clear();
  const auto construction = construct_phase_front_product(std::move(tampered));
  const auto *error =
      std::get_if<directional::geometry::SurfacePhaseFrontProductError>(
          &construction);
  ASSERT_NE(nullptr, error);
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontProductErrorCode::
                IsolationCertificateBijectionMismatch,
            error->code);
}

TEST(SurfaceCellIsolationSeamCertificateAuthority,
     DuplicateIsolationSeamCertificateIsRejected) {
  const auto &fixture = split_isolation_fixture();
  PhaseFrontDraft tampered = phase_front_draft(fixture);
  ASSERT_FALSE(tampered.certificates.empty());
  tampered.certificates.push_back(tampered.certificates.front());
  const auto construction = construct_phase_front_product(std::move(tampered));
  const auto *error =
      std::get_if<directional::geometry::SurfacePhaseFrontProductError>(
          &construction);
  ASSERT_NE(nullptr, error);
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontProductErrorCode::
                DuplicateIsolationCertificate,
            error->code);
}

TEST(SurfaceCellIsolationSeamCertificateAuthority,
     WrongOwnerIsolationSeamCertificateIsRejected) {
  const auto &fixture = split_isolation_fixture();
  const auto &product = fixture.network.phaseFront.product();
  ASSERT_FALSE(product.isolationSeamTransportCertificates().empty());
  const auto &certificate = product.isolationSeamTransportCertificates().front();
  const auto wrongRegion = directional::authority::TopologyRegionId::from_index(
      static_cast<std::int64_t>(product.sourceTopologyRegions().regions().size()),
      product.sourceTopologyRegions().regions().size() + 1U);
  ASSERT_TRUE(wrongRegion);
  const auto construction =
      directional::geometry::SurfaceIsolationSeamTransportCertificate::make(
          product.sourceTopologyRegions(), wrongRegion.value(),
          certificate.seam(), certificate.transition(), certificate.firstFace(),
          certificate.secondFace(), certificate.firstSheet(),
          certificate.secondSheet(), certificate.forward(),
          certificate.reverse());
  const auto *error = std::get_if<
      directional::geometry::SurfaceIsolationSeamTransportCertificateError>(
      &construction);
  ASSERT_NE(nullptr, error);
  EXPECT_EQ(directional::geometry::
                SurfaceIsolationSeamTransportCertificateErrorCode::UnknownRegion,
            error->code);
}

TEST(SurfaceCellIsolationSeamCertificateAuthority,
     WrongSheetIsolationSeamCertificateIsRejected) {
  const auto &fixture = split_isolation_fixture();
  const auto &product = fixture.network.phaseFront.product();
  ASSERT_FALSE(product.isolationSeamTransportCertificates().empty());
  const auto &certificate = product.isolationSeamTransportCertificates().front();
  const auto wrongSheet = directional::authority::IsolationSheetId::from_index(
      99, 100);
  ASSERT_TRUE(wrongSheet);
  const auto construction =
      directional::geometry::SurfaceIsolationSeamTransportCertificate::make(
          product.sourceTopologyRegions(), certificate.region(),
          certificate.seam(), certificate.transition(), certificate.firstFace(),
          certificate.secondFace(), wrongSheet.value(),
          certificate.secondSheet(), certificate.forward(),
          certificate.reverse());
  const auto *error = std::get_if<
      directional::geometry::SurfaceIsolationSeamTransportCertificateError>(
      &construction);
  ASSERT_NE(nullptr, error);
  EXPECT_EQ(directional::geometry::
                SurfaceIsolationSeamTransportCertificateErrorCode::
                    SheetOwnershipMismatch,
            error->code);
}

TEST(SurfaceCellIsolationSeamCertificateAuthority,
     NonreciprocalIsolationSeamCertificateIsRejected) {
  const auto &fixture = split_isolation_fixture();
  const auto &product = fixture.network.phaseFront.product();
  ASSERT_FALSE(product.isolationSeamTransportCertificates().empty());
  const auto &certificate = product.isolationSeamTransportCertificates().front();
  const auto wrongReverse = directional::authority::QuarterTurn::from_integer(
      static_cast<int>(certificate.reverse().value()) + 1);
  const auto construction =
      directional::geometry::SurfaceIsolationSeamTransportCertificate::make(
          product.sourceTopologyRegions(), certificate.region(),
          certificate.seam(), certificate.transition(), certificate.firstFace(),
          certificate.secondFace(), certificate.firstSheet(),
          certificate.secondSheet(), certificate.forward(), wrongReverse);
  const auto *error = std::get_if<
      directional::geometry::SurfaceIsolationSeamTransportCertificateError>(
      &construction);
  ASSERT_NE(nullptr, error);
  EXPECT_EQ(directional::geometry::
                SurfaceIsolationSeamTransportCertificateErrorCode::
                    NonReciprocalTransport,
            error->code);
}

TEST(SurfaceCellTransitionQuotient,
     MultiIsolationMaterializationRetainsAllLocalSheets) {
  const auto &fixture = split_isolation_fixture();
  const auto result = materialize(fixture, fixture.network.phaseFront);
  ASSERT_TRUE(result.success) << result.failure;
  bool foundMultiIsolationLineage = false;
  for (const auto &lineage : result.mesh.vertexLineage) {
    if (lineage.sourceIsolationSheets.size() <= 1U) continue;
    foundMultiIsolationLineage = true;
    EXPECT_TRUE(std::is_sorted(lineage.sourceIsolationSheets.begin(),
                               lineage.sourceIsolationSheets.end()));
    EXPECT_TRUE(std::is_sorted(lineage.sourceCharts.begin(),
                               lineage.sourceCharts.end()));
    EXPECT_FALSE(lineage.equivalences.empty());
  }
  EXPECT_TRUE(foundMultiIsolationLineage);
}

TEST(SurfaceCellTransitionQuotient,
     EqualLatticeAndPositionWithoutReciprocalConnectivityRemainDistinct) {
  const auto &fixture = overlap_fixture();
  const auto result = materialize(fixture, fixture.network.phaseFront);
  ASSERT_TRUE(result.success) << result.failure;
  EXPECT_EQ(2, result.connectedComponents);
  bool foundCoincidentDistinctVertices = false;
  for (int first = 0; first < result.mesh.vertexPositions.rows(); ++first) {
    for (int second = first + 1; second < result.mesh.vertexPositions.rows();
         ++second) {
      if ((result.mesh.vertexPositions.row(first) -
           result.mesh.vertexPositions.row(second))
              .norm() > 1.0e-12) {
        continue;
      }
      const auto &firstLineage =
          result.mesh.vertexLineage[static_cast<std::size_t>(first)];
      const auto &secondLineage =
          result.mesh.vertexLineage[static_cast<std::size_t>(second)];
      if (firstLineage.sourceTopologyRegions !=
          secondLineage.sourceTopologyRegions) {
        foundCoincidentDistinctVertices = true;
      }
    }
  }
  EXPECT_TRUE(foundCoincidentDistinctVertices);
}

TEST(SurfaceCellTransitionQuotient,
     OrdinaryReciprocalEndpointsMaterializeWithOrientedUnion) {
  const auto &fixture = square_fixture();
  const int ordinary = first_edge_of_kind(
      fixture.network.phaseFront, SurfaceFrontBoundaryKind::OrdinaryInterior);
  ASSERT_GE(ordinary, 0);
  const auto &edge =
      fixture.network.phaseFront.product().edges()[static_cast<std::size_t>(ordinary)];
  ASSERT_GE(edge.oppositeEdge, 0);
  const auto &opposite = fixture.network.phaseFront.product().edges()[
      static_cast<std::size_t>(edge.oppositeEdge)];
  const auto position = [&](const auto &point) {
    Eigen::Vector3d value = Eigen::Vector3d::Zero();
    for (int corner = 0; corner < 3; ++corner) {
      value += point.barycentric[corner] *
               fixture.mesh.V
                   .row(fixture.mesh.F(point.face, corner))
                   .transpose();
    }
    return value;
  };
  EXPECT_NEAR((position(edge.from) - position(opposite.to)).norm(), 0.0,
              1.0e-12);
  EXPECT_NEAR((position(edge.to) - position(opposite.from)).norm(), 0.0,
              1.0e-12);
  const auto result = materialize(fixture, fixture.network.phaseFront);
  ASSERT_TRUE(result.success) << result.failure;
}

TEST(SurfaceCellTransitionQuotient,
     OrdinaryReciprocalWrongEndpointStateIsRejected) {
  const auto &fixture = square_fixture();
  PhaseFrontDraft tampered = phase_front_draft(fixture);
  const int ordinary =
      first_edge_of_kind(tampered, SurfaceFrontBoundaryKind::OrdinaryInterior);
  ASSERT_GE(ordinary, 0);
  tampered.edges[static_cast<std::size_t>(ordinary)]
      .fromLattice.latticeCoordinate.x += 1;
  const auto result = materialize(fixture, tampered);
  EXPECT_FALSE(result.success);
  EXPECT_EQ("InvalidAuthoritativePhaseFrontSideAuthority", result.failure);
}

TEST(SurfaceCellTransitionQuotient,
     FullPeriodicRotationAndTranslationMaterialize) {
  const auto &fixture = direct_materializer_base_fixture();
  PhaseFrontDraft direct = direct_full_periodic_materializer_draft();
  const auto relation = std::find_if(
      direct.periodicHolonomies.begin(),
      direct.periodicHolonomies.end(),
      [](const auto &candidate) {
        return candidate.action().rotation != directional::authority::QuarterTurn{} &&
               (candidate.action().shift.x != 0 || candidate.action().shift.y != 0);
      });
  ASSERT_NE(direct.periodicHolonomies.end(), relation)
      << "direct typed authority must exercise a non-identity Z4 action";
  const auto result = materialize(fixture, direct);
  ASSERT_TRUE(result.success) << result.failure;
  EXPECT_EQ(direct.periodicHolonomies.size(),
            result.consumedPeriodicHolonomies);
}

TEST(M5CP1, SelectedRelationPathCertificateSurvivesRelationContainerPermutation) {
  const auto &fixture = direct_materializer_base_fixture();
  PhaseFrontDraft baselineDraft = direct_full_periodic_materializer_draft();
  ASSERT_FALSE(baselineDraft.periodicHolonomies.empty());
  const auto &owner = baselineDraft.periodicHolonomies.front();
  auto unusedConstruction = directional::geometry::SurfacePeriodicHolonomy::make(
      owner.sourceTopologyRegion(), owner.action(), owner.cutRoute(),
      owner.route());
  auto *unused =
      std::get_if<directional::geometry::SurfacePeriodicHolonomy>(
          &unusedConstruction);
  ASSERT_NE(nullptr, unused);
  ASSERT_TRUE(std::none_of(
      baselineDraft.periodicHolonomies.begin(),
      baselineDraft.periodicHolonomies.end(),
      [&](const auto &relation) { return relation.id() == unused->id(); }));
  baselineDraft.periodicHolonomies.push_back(*unused);

  PhaseFrontDraft reorderedDraft = baselineDraft;
  ASSERT_GE(reorderedDraft.periodicHolonomies.size(), 2U);
  const auto firstStoredRelationId =
      reorderedDraft.periodicHolonomies.front().id();
  const auto lastStoredRelationId =
      reorderedDraft.periodicHolonomies.back().id();
  ASSERT_NE(firstStoredRelationId, lastStoredRelationId);
  std::reverse(reorderedDraft.periodicHolonomies.begin(),
               reorderedDraft.periodicHolonomies.end());
  EXPECT_NE(firstStoredRelationId,
            reorderedDraft.periodicHolonomies.front().id());

  const auto baseline = materialize(fixture, std::move(baselineDraft));
  const auto reordered = materialize(fixture, std::move(reorderedDraft));
  ASSERT_TRUE(baseline.success) << baseline.failure;
  ASSERT_TRUE(reordered.success) << reordered.failure;
  const auto baselineCertificates =
      selected_relation_certificate_signature(baseline.mesh);
  const auto reorderedCertificates =
      selected_relation_certificate_signature(reordered.mesh);
  ASSERT_FALSE(baselineCertificates.empty());
  EXPECT_EQ(baselineCertificates, reorderedCertificates);
  EXPECT_EQ(directional::pipeline::hash_completion(baseline.mesh),
            directional::pipeline::hash_completion(reordered.mesh));
  EXPECT_EQ(baseline.consumedPeriodicHolonomies,
            reordered.consumedPeriodicHolonomies);
}

TEST(M5CP1, UnusedValidPeriodicRelationDoesNotChangeSelectedCertificate) {
  const auto &fixture = direct_materializer_base_fixture();
  PhaseFrontDraft baselineDraft = direct_full_periodic_materializer_draft();
  PhaseFrontDraft extendedDraft = baselineDraft;
  ASSERT_FALSE(extendedDraft.periodicHolonomies.empty());
  const auto &owner = extendedDraft.periodicHolonomies.front();
  auto unusedConstruction = directional::geometry::SurfacePeriodicHolonomy::make(
      owner.sourceTopologyRegion(), owner.action(), owner.cutRoute(),
      owner.route());
  auto *unused =
      std::get_if<directional::geometry::SurfacePeriodicHolonomy>(
          &unusedConstruction);
  ASSERT_NE(nullptr, unused);
  ASSERT_TRUE(std::none_of(
      extendedDraft.periodicHolonomies.begin(),
      extendedDraft.periodicHolonomies.end(),
      [&](const auto &relation) { return relation.id() == unused->id(); }));
  extendedDraft.periodicHolonomies.push_back(*unused);
  std::reverse(extendedDraft.periodicHolonomies.begin(),
               extendedDraft.periodicHolonomies.end());

  const auto baseline = materialize(fixture, std::move(baselineDraft));
  const auto extended = materialize(fixture, std::move(extendedDraft));
  ASSERT_TRUE(baseline.success) << baseline.failure;
  ASSERT_TRUE(extended.success) << extended.failure;
  const auto baselineCertificates =
      selected_relation_certificate_signature(baseline.mesh);
  ASSERT_FALSE(baselineCertificates.empty());
  EXPECT_EQ(baselineCertificates,
            selected_relation_certificate_signature(extended.mesh));
  EXPECT_EQ(directional::pipeline::hash_completion(baseline.mesh),
            directional::pipeline::hash_completion(extended.mesh));
  EXPECT_EQ(baseline.consumedPeriodicHolonomies,
            extended.consumedPeriodicHolonomies);
}

TEST(M5CP1, AlteredSelectedRelationTransformFailsCertificateValidation) {
  const auto &fixture = direct_materializer_base_fixture();
  const auto materialized =
      materialize(fixture, direct_full_periodic_materializer_draft());
  ASSERT_TRUE(materialized.success) << materialized.failure;

  auto tampered = materialized.mesh;
  auto lineage = std::find_if(
      tampered.vertexLineage.begin(), tampered.vertexLineage.end(),
      [](const auto &candidate) {
        return !candidate.selectedRelationPaths.empty() &&
               !candidate.selectedRelationPaths.front().orderedSteps.empty();
      });
  ASSERT_NE(tampered.vertexLineage.end(), lineage);
  auto &step = lineage->selectedRelationPaths.front().orderedSteps.front();
  step.appliedTransport.shift.x += 1;

  const auto noHardFeatures = directional::geometry::empty_hard_feature_edges();
  std::string failure;
  EXPECT_FALSE(directional::geometry::pure_quad_detail::
                   validate_materialized_completion_domain_ownership(
                       tampered, fixture.mesh.F,
                       &fixture.network.phaseFront.product().sourceTopologyRegions(),
                       &noHardFeatures, failure));
  EXPECT_EQ("CompletionOwnershipSelectedRelationValueMismatch", failure);
}

TEST(SurfaceCellTransitionQuotient,
     TamperedFullPeriodicTransformIsRejected) {
  PhaseFrontDraft tampered = direct_full_periodic_materializer_draft();
  const auto relation = std::find_if(
      tampered.periodicHolonomies.begin(), tampered.periodicHolonomies.end(),
      [](const auto &candidate) {
        return action_has_nonzero_turn(candidate.action()) && (candidate.action().shift.x != 0 || candidate.action().shift.y != 0);
      });
  ASSERT_NE(tampered.periodicHolonomies.end(), relation);
  auto action = relation->action(); const auto originalAction = action; ASSERT_TRUE(action_has_nonzero_turn(action));
  action.rotation = directional::authority::QuarterTurn::from_integer(
      static_cast<int>(action.rotation.value()) + 1);
  ASSERT_NE(originalAction, action);
  const auto originalId = relation->id();
  auto rebuilt = directional::geometry::SurfacePeriodicHolonomy::make(
      relation->sourceTopologyRegion(), action, relation->route(),
      relation->cutRoute());
  auto *value =
      std::get_if<directional::geometry::SurfacePeriodicHolonomy>(&rebuilt);
  ASSERT_NE(nullptr, value);
  EXPECT_EQ(originalId, value->id());
  *relation = std::move(*value);
  expect_phase_front_product_error(
      construct_phase_front_product(std::move(tampered)),
      directional::geometry::SurfacePhaseFrontProductErrorCode::
          NonReciprocalPeriodicRelation);
}

TEST(SurfaceCellTransitionQuotient,
     PeriodicRelationOwnersSurviveContainerReorderingBeforeMaterialization) {
  const auto source = direct_periodic_owner_fixture();
  const auto &original = source.product;
  ASSERT_EQ(2U, original.periodicHolonomies().size());
  ASSERT_EQ(2U, original.edges().size());

  std::map<directional::authority::PeriodicRelationId,
           directional::geometry::SurfacePeriodicHolonomy> ownerSnapshots;
  for (const auto &edge : original.edges()) {
    ASSERT_TRUE(edge.periodicRelation.has_value());
    const auto owner = std::find_if(
        original.periodicHolonomies().begin(), original.periodicHolonomies().end(),
        [&](const auto &relation) { return relation.id() == *edge.periodicRelation; });
    ASSERT_NE(original.periodicHolonomies().end(), owner);
    ownerSnapshots.emplace(*edge.periodicRelation, *owner);
  }
  ASSERT_EQ(2U, ownerSnapshots.size());
  EXPECT_NE(ownerSnapshots.begin()->second.route(),
            std::next(ownerSnapshots.begin())->second.route())
      << "relation owners must be semantically discriminating before reorder";

  PhaseFrontDraft reorderedDraft = phase_front_draft(source);
  std::reverse(reorderedDraft.periodicHolonomies.begin(),
               reorderedDraft.periodicHolonomies.end());
  auto construction = construct_phase_front_product(std::move(reorderedDraft));
  auto *reordered =
      std::get_if<directional::geometry::SurfacePhaseFrontProduct>(&construction);
  ASSERT_NE(nullptr, reordered);

  for (const auto &edge : reordered->edges()) {
    ASSERT_TRUE(edge.periodicRelation.has_value());
    const auto before = ownerSnapshots.find(*edge.periodicRelation);
    ASSERT_NE(ownerSnapshots.end(), before);
    const auto after = std::find_if(
        reordered->periodicHolonomies().begin(), reordered->periodicHolonomies().end(),
        [&](const auto &relation) { return relation.id() == *edge.periodicRelation; });
    ASSERT_NE(reordered->periodicHolonomies().end(), after);
    EXPECT_EQ(before->second.sourceTopologyRegion(), after->sourceTopologyRegion());
    EXPECT_EQ(before->second.action(), after->action());
    EXPECT_EQ(before->second.route(), after->route());
    EXPECT_EQ(before->second.cutRoute(), after->cutRoute());
  }
}

TEST(M4CP4, ProducedTorusPeriodicRelationOwnersSurviveContainerReordering) {
  const auto &fixture = torus_fixture();
  ASSERT_EQ(SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition());
  const auto &original = fixture.network.phaseFront.product();
  ASSERT_GT(original.periodicHolonomies().size(), 1U);

  std::map<directional::authority::PeriodicRelationId,
           directional::geometry::SurfacePeriodicHolonomy> owners;
  for (const auto &relation : original.periodicHolonomies()) {
    ASSERT_TRUE(owners.emplace(relation.id(), relation).second);
  }
  std::vector<std::size_t> periodicEdges;
  for (std::size_t edgeIndex = 0U; edgeIndex < original.edges().size(); ++edgeIndex) {
    const auto &edge = original.edges()[edgeIndex];
    if (!edge.periodicRelation.has_value()) continue;
    ASSERT_NE(owners.end(), owners.find(*edge.periodicRelation));
    periodicEdges.push_back(edgeIndex);
  }
  ASSERT_GE(periodicEdges.size(), 2U);

  std::size_t second = 1U;
  while (second < periodicEdges.size() &&
         original.edges()[periodicEdges.front()].periodicRelation ==
             original.edges()[periodicEdges[second]].periodicRelation) {
    ++second;
  }
  ASSERT_LT(second, periodicEdges.size());
  const auto firstOwnerId =
      *original.edges()[periodicEdges.front()].periodicRelation;
  const auto secondOwnerId =
      *original.edges()[periodicEdges[second]].periodicRelation;
  ASSERT_NE(firstOwnerId, secondOwnerId);
  const auto &firstOwner = owners.at(firstOwnerId);
  const auto &secondOwner = owners.at(secondOwnerId);
  EXPECT_TRUE(firstOwner.sourceTopologyRegion() != secondOwner.sourceTopologyRegion() ||
              firstOwner.action() != secondOwner.action() ||
              firstOwner.route() != secondOwner.route() ||
              firstOwner.cutRoute() != secondOwner.cutRoute());

  PhaseFrontDraft reorderedDraft = phase_front_draft(fixture);
  std::reverse(reorderedDraft.periodicHolonomies.begin(),
               reorderedDraft.periodicHolonomies.end());
  auto construction = construct_phase_front_product(std::move(reorderedDraft));
  auto *reordered =
      std::get_if<directional::geometry::SurfacePhaseFrontProduct>(&construction);
  ASSERT_NE(nullptr, reordered);
  for (const auto &edge : reordered->edges()) {
    if (!edge.periodicRelation.has_value()) continue;
    const auto before = owners.find(*edge.periodicRelation);
    ASSERT_NE(owners.end(), before);
    const auto after = std::find_if(
        reordered->periodicHolonomies().begin(),
        reordered->periodicHolonomies().end(), [&](const auto &relation) {
          return relation.id() == *edge.periodicRelation;
        });
    ASSERT_NE(reordered->periodicHolonomies().end(), after);
    EXPECT_EQ(before->second.sourceTopologyRegion(), after->sourceTopologyRegion());
    EXPECT_EQ(before->second.action(), after->action());
    EXPECT_EQ(before->second.route(), after->route());
    EXPECT_EQ(before->second.cutRoute(), after->cutRoute());
  }

  PhaseFrontDraft tampered = phase_front_draft(fixture);
  std::swap(tampered.edges[periodicEdges.front()].periodicRelation,
            tampered.edges[periodicEdges[second]].periodicRelation);
  expect_phase_front_product_error(
      construct_phase_front_product(std::move(tampered)),
      directional::geometry::SurfacePhaseFrontProductErrorCode::
          NonReciprocalPeriodicRelation);
}

TEST(M4CP4, ProducedTorusMissingPeriodicRelationOwnerIsRejected) {
  const auto &fixture = torus_fixture();
  ASSERT_EQ(SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition());
  const auto &original = fixture.network.phaseFront.product();
  std::set<directional::authority::PeriodicRelationId> relationIds;
  for (const auto &relation : original.periodicHolonomies()) {
    ASSERT_TRUE(relationIds.insert(relation.id()).second);
  }
  ASSERT_GE(relationIds.size(), 2U);
  std::size_t periodicEdgeCount = 0U;
  for (const auto &edge : original.edges()) {
    if (!edge.periodicRelation.has_value()) continue;
    ++periodicEdgeCount;
    ASSERT_NE(relationIds.end(), relationIds.find(*edge.periodicRelation));
  }
  ASSERT_GE(periodicEdgeCount, 2U);

  PhaseFrontDraft tampered = phase_front_draft(fixture);
  const int periodic = first_edge_of_kind(
      tampered, SurfaceFrontBoundaryKind::PeriodicCut);
  ASSERT_GE(periodic, 0);
  auto &periodicEdge = tampered.edges[static_cast<std::size_t>(periodic)];
  ASSERT_TRUE(periodicEdge.periodicRelation.has_value());
  const auto ownerId = *periodicEdge.periodicRelation;
  const auto owner = std::find_if(
      tampered.periodicHolonomies.begin(), tampered.periodicHolonomies.end(),
      [&](const auto &relation) { return relation.id() == ownerId; });
  ASSERT_NE(tampered.periodicHolonomies.end(), owner);
  EXPECT_EQ(ownerId, owner->id());
  EXPECT_FALSE(owner->route().empty());
  EXPECT_FALSE(owner->cutRoute().empty());

  periodicEdge.periodicRelation = std::nullopt;
  const auto construction = construct_phase_front_product(std::move(tampered));
  const auto *error =
      std::get_if<directional::geometry::SurfacePhaseFrontProductError>(
          &construction);
  ASSERT_NE(nullptr, error);
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontProductErrorCode::
                MissingPeriodicRelationOwner,
            error->code);
}

TEST(M5CP3, ProducedTorusPublishesTwoCanonicalPeriodicRelationsAndOwnedEdges) {
  const auto &fixture = torus_fixture();
  ASSERT_EQ(SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition());
  const auto &product = fixture.network.phaseFront.product();
  ASSERT_EQ(1U, product.sourceTopologyRegions().regions().size());

  std::map<directional::authority::PeriodicRelationId,
           const directional::geometry::SurfacePeriodicHolonomy *> owners;
  std::set<std::pair<
      std::vector<directional::authority::PeriodicCarrierStepIdentity>,
      std::vector<directional::authority::PeriodicCarrierStepIdentity>>>
      independentCarriers;
  for (const auto &relation : product.periodicHolonomies()) {
    const auto expected = independent_periodic_relation_id(
        relation.sourceTopologyRegion(), relation.route(), relation.cutRoute());
    ASSERT_TRUE(expected.has_value());
    EXPECT_EQ(relation.id(), *expected);
    const auto carriers = independent_periodic_carrier_identity(
        relation.route(), relation.cutRoute());
    EXPECT_EQ(carriers.first, relation.id().generator_carrier());
    EXPECT_EQ(carriers.second, relation.id().cut_carrier());
    ASSERT_TRUE(independentCarriers.insert(carriers).second);
    ASSERT_TRUE(owners.emplace(relation.id(), &relation).second);
  }
  ASSERT_GE(owners.size(), 2U);

  std::size_t ownedPeriodicEdges = 0U;
  std::size_t promotedIntervalEdges = 0U;
  for (std::size_t edgeIndex = 0U; edgeIndex < product.edges().size();
       ++edgeIndex) {
    const auto &edge = product.edges()[edgeIndex];
    if (edge.boundaryKind != SurfaceFrontBoundaryKind::PeriodicCut) continue;
    ++ownedPeriodicEdges;
    ASSERT_TRUE(edge.periodicRelation.has_value());
    const auto owner = owners.find(*edge.periodicRelation);
    ASSERT_NE(owners.end(), owner);
    EXPECT_EQ(edge.sourceTopologyRegion,
              owner->second->sourceTopologyRegion());
    if (!edge.sharedBoundaryInterval.has_value()) continue;
    ++promotedIntervalEdges;
    ASSERT_GE(edge.oppositeEdge, 0);
    ASSERT_LT(static_cast<std::size_t>(edge.oppositeEdge),
              product.edges().size());
    const auto &opposite =
        product.edges()[static_cast<std::size_t>(edge.oppositeEdge)];
    ASSERT_TRUE(opposite.sharedBoundaryInterval.has_value());
    EXPECT_EQ(edge.periodicRelation, opposite.periodicRelation);
    EXPECT_EQ(edge.route, opposite.route.reversed());
    EXPECT_EQ(edge.sharedBoundaryInterval->span,
              opposite.sharedBoundaryInterval->span);
    EXPECT_EQ(edge.sharedBoundaryInterval->firstOrdinal,
              opposite.sharedBoundaryInterval->secondOrdinal);
    EXPECT_EQ(edge.sharedBoundaryInterval->secondOrdinal,
              opposite.sharedBoundaryInterval->firstOrdinal);
    EXPECT_NE(edge.sharedBoundaryInterval->orientation,
              opposite.sharedBoundaryInterval->orientation);
    ASSERT_TRUE(edge.sharedBoundaryInterval->boundaryOccurrence.has_value());
    ASSERT_TRUE(opposite.sharedBoundaryInterval->boundaryOccurrence.has_value());
    EXPECT_NE(edge.sharedBoundaryInterval->boundaryOccurrence,
              opposite.sharedBoundaryInterval->boundaryOccurrence);
  }
  EXPECT_GE(ownedPeriodicEdges, 2U);
  EXPECT_GE(promotedIntervalEdges, 2U);
}

TEST(M5CP4, ProducedSharpBendTorusPeriodicRelationOwnsMultiIsolationRegion) {
  const auto &fixture = sharp_bend_torus_fixture();
  ASSERT_EQ(SurfaceCellProducerDisposition::Produced,
            fixture.network.phaseFront.disposition())
      << "fact 1: committed torus phase front is pipeline-produced";
  ASSERT_TRUE(fixture.network.phaseFront.is_produced())
      << "fact 1: committed torus phase front is pipeline-produced";

  const auto &product = fixture.network.phaseFront.product();
  const auto &sourceAuthority = product.sourceTopologyRegions();
  const directional::geometry::SurfaceTopologyRegion *witnessRegion = nullptr;
  std::set<directional::authority::IsolationSheetId> witnessSheets;
  for (const auto &candidate : sourceAuthority.regions()) {
    std::set<directional::authority::IsolationSheetId> candidateSheets;
    const auto rows = sourceAuthority.rows_for_region(candidate.id());
    if (rows.size() != candidate.faces().size()) continue;
    for (const auto row : rows) {
      candidateSheets.insert(sourceAuthority.sheet_for_row(row));
    }
    if (candidateSheets.size() < 2U) continue;
    witnessRegion = &candidate;
    witnessSheets = std::move(candidateSheets);
    break;
  }
  ASSERT_NE(nullptr, witnessRegion)
      << "fact 2: one authoritative region spans >=2 isolation sheets";
  ASSERT_GE(witnessSheets.size(), 2U)
      << "fact 2: one authoritative region spans >=2 isolation sheets";

  const auto &region = *witnessRegion;
  ASSERT_FALSE(region.isolation_seams().empty())
      << "fact 3: the same multi-isolation region owns an internal isolation seam";

  const auto certificate = std::find_if(
      product.isolationSeamTransportCertificates().begin(),
      product.isolationSeamTransportCertificates().end(), [&](const auto &entry) {
        return entry.region() == region.id() &&
               std::binary_search(region.isolation_seams().begin(),
                                  region.isolation_seams().end(), entry.seam());
      });
  ASSERT_NE(product.isolationSeamTransportCertificates().end(), certificate)
      << "fact 4: the region/seam owns a checked reciprocal transport certificate";
  const auto *firstFace = region.find_face(certificate->firstFace());
  const auto *secondFace = region.find_face(certificate->secondFace());
  ASSERT_NE(nullptr, firstFace)
      << "fact 4: certificate first face is owned by the witness region";
  ASSERT_NE(nullptr, secondFace)
      << "fact 4: certificate second face is owned by the witness region";
  ASSERT_EQ(firstFace->sheet, certificate->firstSheet())
      << "fact 4: certificate first sheet matches authoritative face ownership";
  ASSERT_EQ(secondFace->sheet, certificate->secondSheet())
      << "fact 4: certificate second sheet matches authoritative face ownership";
  ASSERT_NE(certificate->firstSheet(), certificate->secondSheet())
      << "fact 4: certificate endpoint sheets are distinct";
  ASSERT_EQ(certificate->forward().inverse(), certificate->reverse())
      << "fact 4: certificate quarter-turn transport is reciprocal";
  const auto sourceIncidence = directional::geometry::
      surface_cell_tracing_detail::edge_faces(fixture.mesh.F);
  const auto seamIncidence = sourceIncidence.find(certificate->seam());
  ASSERT_NE(sourceIncidence.end(), seamIncidence)
      << "fact 4: certificate source faces are incident to the owned seam";
  ASSERT_GE(seamIncidence->second[0], 0)
      << "fact 4: certificate seam has a first incident source face";
  ASSERT_GE(seamIncidence->second[1], 0)
      << "fact 4: certificate seam has a second incident source face";
  const auto firstRow = sourceAuthority.row_for_topology(certificate->firstFace());
  const auto secondRow =
      sourceAuthority.row_for_topology(certificate->secondFace());
  ASSERT_TRUE(firstRow.has_value())
      << "fact 4: certificate first face has an authoritative source row";
  ASSERT_TRUE(secondRow.has_value())
      << "fact 4: certificate second face has an authoritative source row";
  const std::set<std::size_t> certificateRows{firstRow->index(),
                                               secondRow->index()};
  const std::set<std::size_t> incidentRows{
      static_cast<std::size_t>(seamIncidence->second[0]),
      static_cast<std::size_t>(seamIncidence->second[1])};
  ASSERT_EQ(incidentRows, certificateRows)
      << "fact 4: certificate source faces exactly own the seam incidence";
  const auto sourceMatchingIndices = directional::geometry::
      surface_cell_tracing_detail::edge_matching_indices(sourceIncidence);
  const auto transition = sourceMatchingIndices.find(certificate->seam());
  ASSERT_NE(sourceMatchingIndices.end(), transition)
      << "fact 4: certificate seam has an explicit source transition";
  ASSERT_EQ(static_cast<std::size_t>(transition->second),
            certificate->transition().index())
      << "fact 4: certificate transition names the source-wide seam transition";

  std::map<directional::authority::PeriodicRelationId,
           const directional::geometry::SurfacePeriodicHolonomy *>
      canonicalRelations;
  for (const auto &relation : product.periodicHolonomies()) {
    if (relation.sourceTopologyRegion() != region.id()) continue;
    const auto expected = independent_periodic_relation_id(
        region.id(), relation.route(), relation.cutRoute());
    ASSERT_TRUE(expected.has_value())
        << "fact 5: same-region periodic relation has a canonical independent ID";
    ASSERT_EQ(relation.id(), *expected)
        << "fact 5: same-region periodic relation ID matches its canonical carriers";
    ASSERT_TRUE(canonicalRelations.emplace(relation.id(), &relation).second)
        << "fact 5: same-region periodic relation IDs are unique";
  }
  ASSERT_FALSE(canonicalRelations.empty())
      << "fact 5: the same multi-isolation region owns a canonical periodic relation";

  bool witnessedOwnedPeriodicPair = false;
  for (std::size_t edgeIndex = 0U; edgeIndex < product.edges().size();
       ++edgeIndex) {
    const auto &edge = product.edges()[edgeIndex];
    if (edge.boundaryKind != SurfaceFrontBoundaryKind::PeriodicCut ||
        edge.sourceTopologyRegion != region.id() ||
        !edge.periodicRelation.has_value() ||
        canonicalRelations.find(*edge.periodicRelation) == canonicalRelations.end() ||
        !edge.sharedBoundaryInterval.has_value()) {
      continue;
    }
    ASSERT_GE(edge.oppositeEdge, 0)
        << "fact 6: PeriodicCut owner has a reciprocal opposite edge";
    ASSERT_LT(static_cast<std::size_t>(edge.oppositeEdge), product.edges().size())
        << "fact 6: PeriodicCut reciprocal edge index is valid";
    const auto &opposite =
        product.edges()[static_cast<std::size_t>(edge.oppositeEdge)];
    ASSERT_EQ(SurfaceFrontBoundaryKind::PeriodicCut, opposite.boundaryKind)
        << "fact 6: reciprocal owner is also a PeriodicCut";
    ASSERT_EQ(static_cast<int>(edgeIndex), opposite.oppositeEdge)
        << "fact 6: PeriodicCut opposite ownership is reciprocal";
    ASSERT_EQ(region.id(), opposite.sourceTopologyRegion)
        << "fact 6: reciprocal PeriodicCut remains in the same topology region";
    ASSERT_EQ(edge.periodicRelation, opposite.periodicRelation)
        << "fact 6: reciprocal PeriodicCut names the exact same relation owner";
    ASSERT_TRUE(opposite.sharedBoundaryInterval.has_value())
        << "fact 6: reciprocal PeriodicCut retains shared-boundary provenance";
    ASSERT_EQ(edge.route, opposite.route.reversed())
        << "fact 6: reciprocal PeriodicCut source routes are reversed";
    ASSERT_EQ(edge.sharedBoundaryInterval->span,
              opposite.sharedBoundaryInterval->span)
        << "fact 6: reciprocal PeriodicCut provenance spans agree";
    ASSERT_EQ(edge.sharedBoundaryInterval->firstOrdinal,
              opposite.sharedBoundaryInterval->secondOrdinal)
        << "fact 6: reciprocal PeriodicCut provenance ordinals are reversed";
    ASSERT_EQ(edge.sharedBoundaryInterval->secondOrdinal,
              opposite.sharedBoundaryInterval->firstOrdinal)
        << "fact 6: reciprocal PeriodicCut provenance ordinals are reversed";
    ASSERT_NE(edge.sharedBoundaryInterval->orientation,
              opposite.sharedBoundaryInterval->orientation)
        << "fact 6: reciprocal PeriodicCut provenance orientations oppose";
    ASSERT_TRUE(edge.sharedBoundaryInterval->boundaryOccurrence.has_value())
        << "fact 6: forward PeriodicCut has an explicit boundary occurrence";
    ASSERT_TRUE(opposite.sharedBoundaryInterval->boundaryOccurrence.has_value())
        << "fact 6: reverse PeriodicCut has an explicit boundary occurrence";
    ASSERT_NE(edge.sharedBoundaryInterval->boundaryOccurrence,
              opposite.sharedBoundaryInterval->boundaryOccurrence)
        << "fact 6: reciprocal PeriodicCut occurrences are distinct";
    witnessedOwnedPeriodicPair = true;
    break;
  }
  ASSERT_TRUE(witnessedOwnedPeriodicPair)
      << "fact 6: reciprocal PeriodicCut pair names a canonical relation "
         "owned by the same region";
}

TEST(M5CP3,
     ProducedTorusPeriodicRelationStoragePermutationPreservesSelectedCertificate) {
  const auto &fixture = torus_fixture();
  const auto &product = fixture.network.phaseFront.product();
  ASSERT_GE(product.periodicHolonomies().size(), 2U);

  PhaseFrontDraft baselineDraft = phase_front_draft(fixture);
  PhaseFrontDraft reorderedDraft = baselineDraft;
  const auto firstStored = reorderedDraft.periodicHolonomies.front().id();
  const auto lastStored = reorderedDraft.periodicHolonomies.back().id();
  ASSERT_NE(firstStored, lastStored);
  std::reverse(reorderedDraft.periodicHolonomies.begin(),
               reorderedDraft.periodicHolonomies.end());
  EXPECT_NE(firstStored, reorderedDraft.periodicHolonomies.front().id());

  const auto baseline = materialize(fixture, std::move(baselineDraft));
  const auto reordered = materialize(fixture, std::move(reorderedDraft));
  ASSERT_TRUE(baseline.success) << baseline.failure;
  ASSERT_TRUE(reordered.success) << reordered.failure;
  const auto baselineCertificates =
      selected_relation_certificate_signature(baseline.mesh);
  const auto reorderedCertificates =
      selected_relation_certificate_signature(reordered.mesh);
  ASSERT_FALSE(baselineCertificates.empty());
  EXPECT_EQ(baselineCertificates, reorderedCertificates);
  EXPECT_EQ(directional::pipeline::hash_completion(baseline.mesh),
            directional::pipeline::hash_completion(reordered.mesh));
  EXPECT_EQ(baseline.consumedPeriodicHolonomies,
            reordered.consumedPeriodicHolonomies);
}

TEST(M5CP3, ProducedTorusMissingPeriodicRelationOwnerRejectsTyped) {
  const auto &fixture = torus_fixture();
  PhaseFrontDraft tampered = phase_front_draft(fixture);
  const int periodic =
      first_edge_of_kind(tampered, SurfaceFrontBoundaryKind::PeriodicCut);
  ASSERT_GE(periodic, 0);
  auto &edge = tampered.edges[static_cast<std::size_t>(periodic)];
  ASSERT_TRUE(edge.periodicRelation.has_value());
  edge.periodicRelation = std::nullopt;
  expect_phase_front_product_error(
      construct_phase_front_product(std::move(tampered)),
      directional::geometry::SurfacePhaseFrontProductErrorCode::
          MissingPeriodicRelationOwner);
}

TEST(M5CP3, PeriodicRelationRotationUsesBothAcceptedOccurrenceGauges) {
  const auto span = directional::authority::NetworkArcId::from_index(0U, 1U);
  const auto region =
      directional::authority::NetworkRegionId::from_index(0U, 1U);
  const auto forwardChart =
      directional::authority::FieldChartId::from_index(0U, 2U);
  const auto reverseChart =
      directional::authority::FieldChartId::from_index(1U, 2U);
  const auto forwardLocalFace =
      directional::authority::SourceFaceId::from_index(0U, 4U);
  const auto forwardOccurrenceFace =
      directional::authority::SourceFaceId::from_index(1U, 4U);
  const auto reverseLocalFace =
      directional::authority::SourceFaceId::from_index(2U, 4U);
  const auto reverseOccurrenceFace =
      directional::authority::SourceFaceId::from_index(3U, 4U);
  ASSERT_TRUE(span.has_value());
  ASSERT_TRUE(region.has_value());
  ASSERT_TRUE(forwardChart.has_value());
  ASSERT_TRUE(reverseChart.has_value());
  ASSERT_TRUE(forwardLocalFace.has_value());
  ASSERT_TRUE(forwardOccurrenceFace.has_value());
  ASSERT_TRUE(reverseLocalFace.has_value());
  ASSERT_TRUE(reverseOccurrenceFace.has_value());

  const directional::geometry::SurfaceSharedBoundaryInterval forwardInterval{
      span.value(),
      directional::authority::FieldExactRational::from_integer(0),
      directional::authority::FieldExactRational::from_integer(1),
      directional::authority::Orientation::Forward,
      directional::geometry::SurfaceBoundaryOccurrenceId{region.value(), 0U}};
  const directional::geometry::SurfaceSharedBoundaryInterval reverseInterval{
      span.value(),
      directional::authority::FieldExactRational::from_integer(1),
      directional::authority::FieldExactRational::from_integer(0),
      directional::authority::Orientation::Reverse,
      directional::geometry::SurfaceBoundaryOccurrenceId{region.value(), 1U}};

  directional::geometry::LocalLatticeState forward;
  forward.latticeCoordinate = {2, 1};
  forward.branchRotation = 3;
  forward.sourceChart = forwardChart.value();
  directional::geometry::LocalLatticeState reverse;
  reverse.latticeCoordinate = {5, -2};
  reverse.branchRotation = 1;
  reverse.sourceChart = reverseChart.value();

  const auto one = directional::authority::QuarterTurn::from_integer(1);
  const auto two = directional::authority::QuarterTurn::from_integer(2);
  const auto three = directional::authority::QuarterTurn::from_integer(3);
  const directional::geometry::SurfacePeriodicRelationEndpointBranchAuthority
      forwardAuthority{forwardLocalFace.value(), one,
                       forwardOccurrenceFace.value(), two};
  const directional::geometry::SurfacePeriodicRelationEndpointBranchAuthority
      reverseAuthority{reverseLocalFace.value(), three,
                       reverseOccurrenceFace.value(), one};

  const auto sourceTransport = one;
  const auto relationRotation =
      directional::geometry::periodic_relation_rotation(
          sourceTransport,
          forwardAuthority.occurrenceCarrierFaceBranchRotation,
          reverseAuthority.occurrenceCarrierFaceBranchRotation);
  const auto expectedRelationRotation = two;
  EXPECT_EQ(expectedRelationRotation, relationRotation);
  EXPECT_NE(sourceTransport, relationRotation);
  EXPECT_NE(
      relationRotation,
      compose(reverseAuthority.occurrenceCarrierFaceBranchRotation.inverse(),
              sourceTransport));
  EXPECT_NE(relationRotation,
            compose(sourceTransport,
                    forwardAuthority.occurrenceCarrierFaceBranchRotation));

  const auto forwardCutBranch = compose(
      forwardAuthority.localFaceBranchRotation.inverse(),
      directional::authority::QuarterTurn::from_integer(
          forward.branchRotation));
  const auto reverseCutBranch = compose(
      reverseAuthority.localFaceBranchRotation.inverse(),
      directional::authority::QuarterTurn::from_integer(
          reverse.branchRotation));
  ASSERT_EQ(two, forwardCutBranch);
  ASSERT_EQ(forwardCutBranch, reverseCutBranch);

  const auto forwardState =
      directional::geometry::make_periodic_relation_endpoint_state(
          forward, forwardInterval, relationRotation, forwardAuthority);
  const auto reverseState =
      directional::geometry::make_periodic_relation_endpoint_state(
          reverse, reverseInterval, relationRotation, reverseAuthority);
  ASSERT_TRUE(forwardState.has_value());
  ASSERT_TRUE(reverseState.has_value());
  EXPECT_EQ(forwardCutBranch, forwardState->branchRotation);
  EXPECT_EQ(compose(relationRotation, reverseCutBranch),
            reverseState->branchRotation);
  EXPECT_EQ(reverseState->branchRotation,
            compose(relationRotation, forwardState->branchRotation));
  EXPECT_EQ(forward.latticeCoordinate, forwardState->latticeCoordinate);
  EXPECT_EQ(directional::authority::checked_rotate(relationRotation,
                                                   reverse.latticeCoordinate)
                .value(),
            reverseState->latticeCoordinate);
  EXPECT_EQ(relationRotation, forwardState->relationRotation);
  EXPECT_EQ(relationRotation, reverseState->relationRotation);
}

namespace {

struct HalfTurnPairEndpoints {
  directional::geometry::SurfacePeriodicRelationEndpointState firstFrom;
  directional::geometry::SurfacePeriodicRelationEndpointState firstTo;
  directional::geometry::SurfacePeriodicRelationEndpointState secondFrom;
  directional::geometry::SurfacePeriodicRelationEndpointState secondTo;
};

// The half turn with shift (5, -3) maps first-from (1, 2) to second-to (4, -5)
// and first-to (2, 2) to second-from (3, -5). Forward endpoints lie on occurrence
// zero, reverse endpoints on occurrence one, and every endpoint carries the half turn
// as its relation rotation.
HalfTurnPairEndpoints make_half_turn_pair_endpoints() {
  const auto region =
      directional::authority::NetworkRegionId::from_index(0U, 1U).value();
  const auto chart =
      directional::authority::FieldChartId::from_index(0U, 2U).value();
  const auto half = directional::authority::QuarterTurn::from_integer(2);
  const auto none = directional::authority::QuarterTurn::from_integer(0);
  const auto localFace =
      directional::authority::SourceFaceId::from_index(0U, 4U).value();
  const auto occurrenceFace =
      directional::authority::SourceFaceId::from_index(1U, 4U).value();
  const directional::geometry::SurfaceBoundaryOccurrenceId forward{region, 0U};
  const directional::geometry::SurfaceBoundaryOccurrenceId reverse{region, 1U};
  const auto endpoint =
      [&](const directional::authority::LatticeTranslation lattice,
          const directional::authority::QuarterTurn branchRotation,
          const directional::geometry::SurfaceBoundaryOccurrenceId occurrence,
          const directional::authority::Orientation orientation) {
        return directional::geometry::SurfacePeriodicRelationEndpointState{
            .latticeCoordinate = lattice,
            .branchRotation = branchRotation,
            .sourceChart = chart,
            .branchAuthority = {localFace, none, occurrenceFace, none},
            .boundaryOccurrence = occurrence,
            .occurrenceOrientation = orientation,
            .relationRotation = half};
      };
  return {endpoint({1, 2}, none, forward,
                   directional::authority::Orientation::Forward),
          endpoint({2, 2}, none, forward,
                   directional::authority::Orientation::Forward),
          endpoint({3, -5}, half, reverse,
                   directional::authority::Orientation::Reverse),
          endpoint({4, -5}, half, reverse,
                   directional::authority::Orientation::Reverse)};
}

} // namespace

TEST(PeriodicActionForPair, AlignedPairYieldsTheHandDerivedHalfTurnAction) {
  const auto endpoints = make_half_turn_pair_endpoints();
  const auto result = directional::geometry::periodic_action_for_pair(
      endpoints.firstFrom, endpoints.firstTo, endpoints.secondFrom,
      endpoints.secondTo, directional::authority::QuarterTurn::from_integer(2));
  ASSERT_TRUE(result.action.has_value());
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontFailureReason::None,
            result.failureReason);
  EXPECT_EQ(directional::authority::QuarterTurn::from_integer(2),
            result.action->rotation);
  EXPECT_EQ((directional::authority::LatticeTranslation{5, -3}),
            result.action->shift);
}

TEST(PeriodicActionForPair, RefusesOccurrenceOrientationMismatch) {
  auto endpoints = make_half_turn_pair_endpoints();
  endpoints.firstFrom.occurrenceOrientation =
      directional::authority::Orientation::Reverse;
  const auto result = directional::geometry::periodic_action_for_pair(
      endpoints.firstFrom, endpoints.firstTo, endpoints.secondFrom,
      endpoints.secondTo, directional::authority::QuarterTurn::from_integer(2));
  EXPECT_FALSE(result.action.has_value());
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontFailureReason::
                PeriodicActionOccurrenceOrientationMismatch,
            result.failureReason);
}

TEST(PeriodicActionForPair, RefusesRelationRotationMismatch) {
  auto endpoints = make_half_turn_pair_endpoints();
  endpoints.secondTo.relationRotation =
      directional::authority::QuarterTurn::from_integer(0);
  const auto result = directional::geometry::periodic_action_for_pair(
      endpoints.firstFrom, endpoints.firstTo, endpoints.secondFrom,
      endpoints.secondTo, directional::authority::QuarterTurn::from_integer(2));
  EXPECT_FALSE(result.action.has_value());
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontFailureReason::
                PeriodicActionRelationRotationMismatch,
            result.failureReason);
}

TEST(M5CP3, StorageCanonicalPeriodicRelationResolvesSemanticForwardReverse) {
  const auto &fixture = torus_fixture();
  const auto &product = fixture.network.phaseFront.product();

  const directional::geometry::SurfacePeriodicHolonomy *storedRelation = nullptr;
  const directional::geometry::SurfaceFrontEdge *forwardEdge = nullptr;
  const directional::geometry::SurfaceFrontEdge *reverseEdge = nullptr;
  for (const auto &relation : product.periodicHolonomies()) {
    const directional::geometry::SurfaceFrontEdge *candidateForward = nullptr;
    const directional::geometry::SurfaceFrontEdge *candidateReverse = nullptr;
    for (const auto &edge : product.edges()) {
      if (edge.periodicRelation != relation.id() ||
          !edge.sharedBoundaryInterval.has_value() ||
          !edge.sharedBoundaryInterval->boundaryOccurrence.has_value()) {
        continue;
      }
      if (edge.sharedBoundaryInterval->orientation ==
          directional::authority::Orientation::Forward) {
        candidateForward = &edge;
      } else if (edge.sharedBoundaryInterval->orientation ==
                 directional::authority::Orientation::Reverse) {
        candidateReverse = &edge;
      }
    }
    if (candidateForward == nullptr || candidateReverse == nullptr) continue;
    if (relation.cutRoute().reversed() == candidateForward->route &&
        relation.cutRoute() == candidateReverse->route) {
      storedRelation = &relation;
      forwardEdge = candidateForward;
      reverseEdge = candidateReverse;
      break;
    }
  }

  ASSERT_NE(nullptr, storedRelation)
      << "ordinary torus must retain a relation whose storage-canonical "
         "representative is inverse to semantic A3 Forward -> Reverse";
  ASSERT_NE(nullptr, forwardEdge);
  ASSERT_NE(nullptr, reverseEdge);
  ASSERT_TRUE(forwardEdge->periodicFromLattice.has_value());
  ASSERT_TRUE(forwardEdge->periodicToLattice.has_value());
  ASSERT_TRUE(reverseEdge->periodicFromLattice.has_value());
  ASSERT_TRUE(reverseEdge->periodicToLattice.has_value());

  const auto canonical = directional::geometry::surface_cell_tracing_detail::
      canonicalize_periodic_holonomy(*storedRelation);
  EXPECT_EQ(storedRelation->id(), canonical.id());
  EXPECT_EQ(storedRelation->action(), canonical.action());
  EXPECT_EQ(storedRelation->route(), canonical.route());
  EXPECT_EQ(storedRelation->cutRoute(), canonical.cutRoute());

  const auto semanticAction =
      directional::geometry::resolve_periodic_relation_semantic_action(
          *storedRelation, *forwardEdge, *reverseEdge);
  ASSERT_TRUE(semanticAction.has_value());
  EXPECT_EQ(storedRelation->action().checked_inverse().value(), *semanticAction);
  EXPECT_NE(storedRelation->action(), *semanticAction);

  auto semanticRelation = directional::geometry::SurfacePeriodicHolonomy::make(
      storedRelation->sourceTopologyRegion(), *semanticAction,
      storedRelation->route().reversed(), storedRelation->cutRoute().reversed());
  const auto *semanticValue =
      std::get_if<directional::geometry::SurfacePeriodicHolonomy>(
          &semanticRelation);
  ASSERT_NE(nullptr, semanticValue);
  EXPECT_EQ(storedRelation->id(), semanticValue->id());
  const auto recanonicalized =
      directional::geometry::surface_cell_tracing_detail::
          canonicalize_periodic_holonomy(*semanticValue);
  EXPECT_EQ(storedRelation->id(), recanonicalized.id());
  EXPECT_EQ(storedRelation->action(), recanonicalized.action());
  EXPECT_EQ(storedRelation->route(), recanonicalized.route());
  EXPECT_EQ(storedRelation->cutRoute(), recanonicalized.cutRoute());

  const auto expectedForwardFrom =
      directional::geometry::make_periodic_relation_endpoint_state(
          forwardEdge->fromLattice, *forwardEdge->sharedBoundaryInterval,
          semanticAction->rotation,
          forwardEdge->periodicFromLattice->branchAuthority);
  const auto expectedForwardTo =
      directional::geometry::make_periodic_relation_endpoint_state(
          forwardEdge->toLattice, *forwardEdge->sharedBoundaryInterval,
          semanticAction->rotation,
          forwardEdge->periodicToLattice->branchAuthority);
  const auto expectedReverseFrom =
      directional::geometry::make_periodic_relation_endpoint_state(
          reverseEdge->fromLattice, *reverseEdge->sharedBoundaryInterval,
          semanticAction->rotation,
          reverseEdge->periodicFromLattice->branchAuthority);
  const auto expectedReverseTo =
      directional::geometry::make_periodic_relation_endpoint_state(
          reverseEdge->toLattice, *reverseEdge->sharedBoundaryInterval,
          semanticAction->rotation,
          reverseEdge->periodicToLattice->branchAuthority);
  ASSERT_TRUE(expectedForwardFrom.has_value());
  ASSERT_TRUE(expectedForwardTo.has_value());
  ASSERT_TRUE(expectedReverseFrom.has_value());
  ASSERT_TRUE(expectedReverseTo.has_value());
  EXPECT_EQ(*expectedForwardFrom, *forwardEdge->periodicFromLattice);
  EXPECT_EQ(*expectedForwardTo, *forwardEdge->periodicToLattice);
  EXPECT_EQ(*expectedReverseFrom, *reverseEdge->periodicFromLattice);
  EXPECT_EQ(*expectedReverseTo, *reverseEdge->periodicToLattice);
  EXPECT_EQ(reverseEdge->periodicToLattice->latticeCoordinate,
            semanticAction->checked_apply(
                forwardEdge->periodicFromLattice->latticeCoordinate).value());
  EXPECT_EQ(reverseEdge->periodicFromLattice->latticeCoordinate,
            semanticAction->checked_apply(
                forwardEdge->periodicToLattice->latticeCoordinate).value());
  EXPECT_EQ(
      reverseEdge->periodicToLattice->branchRotation,
      compose(semanticAction->rotation,
              forwardEdge->periodicFromLattice->branchRotation));
  EXPECT_EQ(
      reverseEdge->periodicFromLattice->branchRotation,
      compose(semanticAction->rotation,
              forwardEdge->periodicToLattice->branchRotation));

  EXPECT_FALSE(
      directional::geometry::resolve_periodic_relation_semantic_action(
          *storedRelation, *reverseEdge, *forwardEdge)
          .has_value());

  PhaseFrontDraft tampered = phase_front_draft(fixture);
  const auto relation = std::find_if(
      tampered.periodicHolonomies.begin(), tampered.periodicHolonomies.end(),
      [&](const auto &candidate) { return candidate.id() == storedRelation->id(); });
  ASSERT_NE(tampered.periodicHolonomies.end(), relation);
  auto tamperedAction = relation->action();
  ++tamperedAction.shift.x;
  ASSERT_NE(relation->action(), tamperedAction);
  auto rebuilt = directional::geometry::SurfacePeriodicHolonomy::make(
      relation->sourceTopologyRegion(), tamperedAction, relation->route(),
      relation->cutRoute());
  auto *rebuiltValue =
      std::get_if<directional::geometry::SurfacePeriodicHolonomy>(&rebuilt);
  ASSERT_NE(nullptr, rebuiltValue);
  ASSERT_EQ(relation->id(), rebuiltValue->id());
  *relation = std::move(*rebuiltValue);

  expect_phase_front_product_error(
      construct_phase_front_product(std::move(tampered)),
      directional::geometry::SurfacePhaseFrontProductErrorCode::
          NonReciprocalPeriodicRelation);
}

TEST(M5CP3, ProducedTorusNonzeroZ4RotationTranslationMaterializes) {
  const auto &witnessFixture = nonzero_z4_torus_witness_fixture();
  const auto &fixture = witnessFixture.fixture;
  const auto &witness = witnessFixture.witness;
  ASSERT_EQ(directional::authority::QuarterTurn::from_integer(3),
            witness.sourceRotation);
  ASSERT_EQ(witness.sourceRotation, witness.atlasRotation);

  const auto semanticRelation =
      produced_semantic_relation_for_witness(witnessFixture);
  ASSERT_TRUE(semanticRelation.has_value())
      << "source/A3-selected nonzero-Z4 hard-edge witness must publish a "
         "deterministically resolvable semantic relation";
  const auto *relation = semanticRelation->storedRelation;
  const auto *forwardEdge = semanticRelation->forwardEdge;
  const auto *reverseEdge = semanticRelation->reverseEdge;
  ASSERT_NE(nullptr, relation);
  ASSERT_NE(nullptr, forwardEdge);
  ASSERT_NE(nullptr, reverseEdge);

  ASSERT_TRUE(semanticRelation->storageInverted)
      << "committed torus witness must exercise inverse canonical storage";
  ASSERT_EQ(relation->cutRoute().reversed(), forwardEdge->route);
  ASSERT_EQ(relation->cutRoute(), reverseEdge->route);
  EXPECT_NE(relation->action(), semanticRelation->semanticAction);
  EXPECT_NE(relation->route(), semanticRelation->semanticGeneratorRoute);
  EXPECT_EQ(witness.generatorRoute, semanticRelation->semanticGeneratorRoute)
      << "resolved semantic generator route must preserve independent A3 "
         "Forward -> Reverse authority";

  const auto storedId = independent_periodic_relation_id(
      relation->sourceTopologyRegion(), relation->route(), relation->cutRoute());
  ASSERT_TRUE(storedId.has_value());
  EXPECT_EQ(relation->id(), *storedId);
  const auto semanticId = independent_periodic_relation_id(
      relation->sourceTopologyRegion(),
      semanticRelation->semanticGeneratorRoute, forwardEdge->route);
  ASSERT_TRUE(semanticId.has_value());
  EXPECT_EQ(relation->id(), *semanticId);

  EXPECT_EQ(witness.sourceRotation, semanticRelation->semanticAction.rotation);
  EXPECT_NE(directional::authority::QuarterTurn{},
            semanticRelation->semanticAction.rotation);
  EXPECT_NE((directional::authority::LatticeTranslation{0, 0}),
            semanticRelation->semanticAction.shift);
  ASSERT_TRUE(forwardEdge->periodicFromLattice.has_value());
  ASSERT_TRUE(forwardEdge->periodicToLattice.has_value());
  ASSERT_TRUE(reverseEdge->periodicFromLattice.has_value());
  ASSERT_TRUE(reverseEdge->periodicToLattice.has_value());

  const auto expectedForwardFrom =
      directional::geometry::make_periodic_relation_endpoint_state(
          forwardEdge->fromLattice, *forwardEdge->sharedBoundaryInterval,
          semanticRelation->semanticAction.rotation,
          forwardEdge->periodicFromLattice->branchAuthority);
  const auto expectedForwardTo =
      directional::geometry::make_periodic_relation_endpoint_state(
          forwardEdge->toLattice, *forwardEdge->sharedBoundaryInterval,
          semanticRelation->semanticAction.rotation,
          forwardEdge->periodicToLattice->branchAuthority);
  const auto expectedReverseFrom =
      directional::geometry::make_periodic_relation_endpoint_state(
          reverseEdge->fromLattice, *reverseEdge->sharedBoundaryInterval,
          semanticRelation->semanticAction.rotation,
          reverseEdge->periodicFromLattice->branchAuthority);
  const auto expectedReverseTo =
      directional::geometry::make_periodic_relation_endpoint_state(
          reverseEdge->toLattice, *reverseEdge->sharedBoundaryInterval,
          semanticRelation->semanticAction.rotation,
          reverseEdge->periodicToLattice->branchAuthority);
  ASSERT_TRUE(expectedForwardFrom.has_value());
  ASSERT_TRUE(expectedForwardTo.has_value());
  ASSERT_TRUE(expectedReverseFrom.has_value());
  ASSERT_TRUE(expectedReverseTo.has_value());
  EXPECT_EQ(*expectedForwardFrom, *forwardEdge->periodicFromLattice);
  EXPECT_EQ(*expectedForwardTo, *forwardEdge->periodicToLattice);
  EXPECT_EQ(*expectedReverseFrom, *reverseEdge->periodicFromLattice);
  EXPECT_EQ(*expectedReverseTo, *reverseEdge->periodicToLattice);
  EXPECT_EQ(reverseEdge->periodicToLattice->latticeCoordinate,
            semanticRelation->semanticAction.checked_apply(
                forwardEdge->periodicFromLattice->latticeCoordinate).value());
  EXPECT_EQ(reverseEdge->periodicFromLattice->latticeCoordinate,
            semanticRelation->semanticAction.checked_apply(
                forwardEdge->periodicToLattice->latticeCoordinate).value());
  EXPECT_EQ(
      reverseEdge->periodicToLattice->branchRotation,
      compose(semanticRelation->semanticAction.rotation,
              forwardEdge->periodicFromLattice->branchRotation));
  EXPECT_EQ(
      reverseEdge->periodicFromLattice->branchRotation,
      compose(semanticRelation->semanticAction.rotation,
              forwardEdge->periodicToLattice->branchRotation));

  const auto materialized = materialize(fixture, fixture.network.phaseFront);
  ASSERT_TRUE(materialized.success) << materialized.failure;
  const auto certificates =
      selected_relation_certificate_signature(materialized.mesh);
  ASSERT_FALSE(certificates.empty());
  const bool selected = std::any_of(
      certificates.begin(), certificates.end(), [&](const auto &certificate) {
        return std::any_of(
            certificate.orderedSteps.begin(), certificate.orderedSteps.end(),
            [&](const auto &step) {
              if (step.periodicRelation != relation->id()) return false;
              return step.appliedTransport == relation->action() ||
                     step.appliedTransport == relation->action().checked_inverse().value();
            });
      });
  EXPECT_TRUE(selected);
  EXPECT_GT(materialized.consumedPeriodicHolonomies, 0U);
}

TEST(M5CP3,
     ProducedTorusPeriodicPairStorageSwapPreservesSemanticDirection) {
  const auto &witnessFixture = nonzero_z4_torus_witness_fixture();
  const auto *relation = produced_relation_for_witness(witnessFixture);
  ASSERT_NE(nullptr, relation);

  PhaseFrontDraft baseline =
      phase_front_draft(witnessFixture.fixture);
  PhaseFrontDraft reordered = baseline;
  int firstIndex = -1;
  int secondIndex = -1;
  for (int edgeIndex = 0; edgeIndex < static_cast<int>(reordered.edges.size());
       ++edgeIndex) {
    const auto &edge = reordered.edges[static_cast<std::size_t>(edgeIndex)];
    if (edge.periodicRelation != relation->id() || edge.oppositeEdge < 0) {
      continue;
    }
    firstIndex = edgeIndex;
    secondIndex = edge.oppositeEdge;
    break;
  }
  ASSERT_GE(firstIndex, 0);
  ASSERT_GE(secondIndex, 0);
  ASSERT_NE(firstIndex, secondIndex);
  std::swap(reordered.edges[static_cast<std::size_t>(firstIndex)],
            reordered.edges[static_cast<std::size_t>(secondIndex)]);
  reordered.edges[static_cast<std::size_t>(firstIndex)].oppositeEdge =
      secondIndex;
  reordered.edges[static_cast<std::size_t>(secondIndex)].oppositeEdge =
      firstIndex;
  for (auto &event : reordered.events) {
    if (event.firstEdge == firstIndex) {
      event.firstEdge = secondIndex;
    } else if (event.firstEdge == secondIndex) {
      event.firstEdge = firstIndex;
    }
    if (event.secondEdge == firstIndex) {
      event.secondEdge = secondIndex;
    } else if (event.secondEdge == secondIndex) {
      event.secondEdge = firstIndex;
    }
  }

  const auto baselineResult = materialize(witnessFixture.fixture, baseline);
  const auto reorderedResult = materialize(witnessFixture.fixture, reordered);
  ASSERT_TRUE(baselineResult.success) << baselineResult.failure;
  ASSERT_TRUE(reorderedResult.success) << reorderedResult.failure;
  EXPECT_EQ(selected_relation_certificate_signature(baselineResult.mesh),
            selected_relation_certificate_signature(reorderedResult.mesh));
}

TEST(M5CP3, ProducedTorusTamperedNonzeroZ4TransformRejectsTyped) {
  const auto &witnessFixture = nonzero_z4_torus_witness_fixture();
  const auto &witness = witnessFixture.witness;
  ASSERT_EQ(directional::authority::QuarterTurn::from_integer(3),
            witness.sourceRotation);
  ASSERT_EQ(witness.sourceRotation, witness.atlasRotation);

  const auto semanticRelation =
      produced_semantic_relation_for_witness(witnessFixture);
  ASSERT_TRUE(semanticRelation.has_value())
      << "source/A3-selected nonzero-Z4 hard-edge witness must publish a "
         "deterministically resolvable semantic relation";
  const auto *published = semanticRelation->storedRelation;
  const auto *forwardEdge = semanticRelation->forwardEdge;
  const auto *reverseEdge = semanticRelation->reverseEdge;
  ASSERT_NE(nullptr, published);
  ASSERT_NE(nullptr, forwardEdge);
  ASSERT_NE(nullptr, reverseEdge);

  ASSERT_TRUE(semanticRelation->storageInverted)
      << "committed torus witness must exercise inverse canonical storage";
  ASSERT_EQ(published->cutRoute().reversed(), forwardEdge->route);
  ASSERT_EQ(published->cutRoute(), reverseEdge->route);
  EXPECT_NE(published->action(), semanticRelation->semanticAction);
  EXPECT_NE(published->route(), semanticRelation->semanticGeneratorRoute);
  EXPECT_EQ(witness.generatorRoute, semanticRelation->semanticGeneratorRoute);
  EXPECT_EQ(witness.sourceRotation, semanticRelation->semanticAction.rotation);
  EXPECT_NE(directional::authority::QuarterTurn{},
            semanticRelation->semanticAction.rotation);
  EXPECT_NE((directional::authority::LatticeTranslation{0, 0}),
            semanticRelation->semanticAction.shift);

  const auto semanticId = independent_periodic_relation_id(
      published->sourceTopologyRegion(),
      semanticRelation->semanticGeneratorRoute, forwardEdge->route);
  ASSERT_TRUE(semanticId.has_value());
  EXPECT_EQ(published->id(), *semanticId);

  PhaseFrontDraft tampered =
      phase_front_draft(witnessFixture.fixture);
  const auto relation = std::find_if(
      tampered.periodicHolonomies.begin(), tampered.periodicHolonomies.end(),
      [&](const auto &candidate) { return candidate.id() == published->id(); });
  ASSERT_NE(tampered.periodicHolonomies.end(), relation);
  const auto originalId = relation->id();
  const auto originalAction = relation->action();
  auto action = originalAction;
  action.rotation = directional::authority::QuarterTurn::from_integer(
      static_cast<int>(action.rotation.value()) + 1);
  ASSERT_NE(originalAction, action);
  auto rebuilt = directional::geometry::SurfacePeriodicHolonomy::make(
      relation->sourceTopologyRegion(), action, relation->route(),
      relation->cutRoute());
  auto *value =
      std::get_if<directional::geometry::SurfacePeriodicHolonomy>(&rebuilt);
  ASSERT_NE(nullptr, value);
  ASSERT_EQ(originalId, value->id());
  *relation = std::move(*value);

  expect_phase_front_product_error(
      construct_phase_front_product(std::move(tampered)),
      directional::geometry::SurfacePhaseFrontProductErrorCode::
          NonReciprocalPeriodicRelation);
}

TEST(M5CP3, ProducedTorusUnusedValidRelationDoesNotAlterSelectedCertificate) {
  const auto &fixture = torus_fixture();
  const auto &product = fixture.network.phaseFront.product();
  PhaseFrontDraft baselineDraft = phase_front_draft(fixture);
  const auto baseline = materialize(fixture, baselineDraft);
  ASSERT_TRUE(baseline.success) << baseline.failure;
  const auto baselineCertificates =
      selected_relation_certificate_signature(baseline.mesh);
  ASSERT_FALSE(baselineCertificates.empty());

  std::set<directional::authority::SourceEdgeTopologyKey> periodicCarriers;
  for (const auto &relation : product.periodicHolonomies()) {
    for (const auto &step : relation.route().carrier_identity()) {
      periodicCarriers.insert(step.topology);
    }
    for (const auto &step : relation.cutRoute().carrier_identity()) {
      periodicCarriers.insert(step.topology);
    }
  }

  const Eigen::MatrixXd raw = read_rawfield(
      directional::tests::benchmark_fixture_path("milestone-g/torus.rawfield"),
      fixture.mesh.F.rows());
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(fixture.mesh,
                                                                    raw);
  const auto sourceIncidence = directional::geometry::
      surface_cell_tracing_detail::edge_faces(fixture.mesh.F);
  const auto sourceMatchingIndices = directional::geometry::
      surface_cell_tracing_detail::edge_matching_indices(sourceIncidence);
  const auto &sourceAuthority = product.sourceTopologyRegions();
  std::map<directional::authority::TopologyRegionId,
           std::set<directional::authority::CanonicalRoute>>
      sourceRoutes;
  for (const auto &transition : crossField.edgeTransitions) {
    const auto carrier = test_source_edge_topology(
        transition.sourceVertex0, transition.sourceVertex1,
        static_cast<std::size_t>(fixture.mesh.V.rows()));
    if (periodicCarriers.count(carrier) != 0U) continue;
    const auto firstFace = directional::authority::SourceFaceId::from_index(
        transition.firstFace, static_cast<std::size_t>(fixture.mesh.F.rows()));
    const auto secondFace = directional::authority::SourceFaceId::from_index(
        transition.secondFace, static_cast<std::size_t>(fixture.mesh.F.rows()));
    if (!firstFace || !secondFace ||
        sourceAuthority.region_for_row(firstFace.value()) !=
            sourceAuthority.region_for_row(secondFace.value())) {
      continue;
    }
    const auto transitionIndex = sourceMatchingIndices.find(carrier);
    if (transitionIndex == sourceMatchingIndices.end()) continue;
    const auto transitionId =
        directional::authority::InteriorTransitionId::from_index(
            transitionIndex->second, sourceMatchingIndices.size());
    if (!transitionId) continue;
    directional::authority::GridAutomorphism transport =
        directional::authority::GridAutomorphism::identity();
    transport.rotation = directional::authority::QuarterTurn::from_integer(
        transition.matching);
    const auto step = directional::authority::TransitionStep::interior(
        carrier, transitionId.value(), transport,
        directional::authority::Orientation::Forward);
    if (!step) continue;
    sourceRoutes[sourceAuthority.region_for_row(firstFace.value())].insert(
        directional::authority::CanonicalRoute::from_observed_steps(
            {step.value()}));
  }

  std::optional<directional::authority::TopologyRegionId> unusedRegion;
  std::optional<directional::authority::CanonicalRoute> unusedGenerator;
  std::optional<directional::authority::CanonicalRoute> unusedCut;
  const directional::geometry::SurfacePeriodicHolonomy *actionOwner = nullptr;
  for (const auto &[region, routes] : sourceRoutes) {
    if (routes.size() < 2U) continue;
    const auto owner = std::find_if(
        product.periodicHolonomies().begin(), product.periodicHolonomies().end(),
        [&](const auto &relation) {
          return relation.sourceTopologyRegion() == region;
        });
    if (owner == product.periodicHolonomies().end()) continue;
    auto route = routes.begin();
    unusedRegion = region;
    unusedGenerator = *route++;
    unusedCut = *route;
    actionOwner = &*owner;
    break;
  }
  ASSERT_TRUE(unusedRegion.has_value());
  ASSERT_TRUE(unusedGenerator.has_value());
  ASSERT_TRUE(unusedCut.has_value());
  ASSERT_NE(nullptr, actionOwner);
  auto unusedConstruction = directional::geometry::SurfacePeriodicHolonomy::make(
      *unusedRegion, actionOwner->action(), *unusedGenerator, *unusedCut);
  const auto *unused =
      std::get_if<directional::geometry::SurfacePeriodicHolonomy>(
          &unusedConstruction);
  ASSERT_NE(nullptr, unused);

  ASSERT_TRUE(std::none_of(
      baselineDraft.periodicHolonomies.begin(),
      baselineDraft.periodicHolonomies.end(), [&](const auto &relation) {
        return relation.id() == unused->id();
      }));
  ASSERT_TRUE(std::none_of(
      baselineDraft.edges.begin(), baselineDraft.edges.end(),
      [&](const auto &edge) { return edge.periodicRelation == unused->id(); }));
  ASSERT_FALSE(
      certificate_references_periodic_relation(baselineCertificates,
                                               unused->id()));

  PhaseFrontDraft extendedDraft = baselineDraft;
  const auto unusedId = unused->id();
  extendedDraft.periodicHolonomies.push_back(*unused);
  std::reverse(extendedDraft.periodicHolonomies.begin(),
               extendedDraft.periodicHolonomies.end());

  const auto extended = materialize(fixture, std::move(extendedDraft));
  ASSERT_TRUE(extended.success) << extended.failure;
  const auto extendedCertificates =
      selected_relation_certificate_signature(extended.mesh);
  EXPECT_EQ(baselineCertificates, extendedCertificates);
  EXPECT_EQ(directional::pipeline::hash_completion(baseline.mesh),
            directional::pipeline::hash_completion(extended.mesh));
  EXPECT_EQ(baseline.consumedPeriodicHolonomies,
            extended.consumedPeriodicHolonomies);
  EXPECT_FALSE(
      certificate_references_periodic_relation(extendedCertificates, unusedId));
}

TEST(SurfaceCellTransitionQuotient,
     MultiplePeriodicRelationsSurviveRelationReorderingByExplicitOwner) {
  const auto &fixture = torus_fixture();
  PhaseFrontDraft reordered = phase_front_draft(fixture);
  ASSERT_GT(reordered.periodicHolonomies.size(), 1U);
  std::reverse(reordered.periodicHolonomies.begin(),
               reordered.periodicHolonomies.end());
  const auto result = materialize(fixture, reordered);
  ASSERT_TRUE(result.success) << result.failure;
  EXPECT_EQ(reordered.periodicHolonomies.size(),
            result.consumedPeriodicHolonomies);
}

TEST(SurfaceCellTransitionQuotient,
     SwappedPeriodicRelationOwnersAreRejected) {
  const auto &fixture = torus_fixture();
  PhaseFrontDraft tampered = phase_front_draft(fixture);
  ASSERT_GT(tampered.periodicHolonomies.size(), 1U);
  std::vector<std::size_t> periodicEdges;
  for (std::size_t edgeIndex = 0; edgeIndex < tampered.edges.size(); ++edgeIndex) {
    if (tampered.edges[edgeIndex].periodicRelation.has_value()) {
      periodicEdges.push_back(edgeIndex);
    }
  }
  ASSERT_GE(periodicEdges.size(), 2U);
  std::size_t second = 1U;
  while (second < periodicEdges.size() &&
         tampered.edges[periodicEdges[0]].periodicRelation ==
             tampered.edges[periodicEdges[second]].periodicRelation) {
    ++second;
  }
  ASSERT_LT(second, periodicEdges.size());
  std::swap(tampered.edges[periodicEdges[0]].periodicRelation,
            tampered.edges[periodicEdges[second]].periodicRelation);
  expect_phase_front_product_error(
      construct_phase_front_product(std::move(tampered)),
      directional::geometry::SurfacePhaseFrontProductErrorCode::
          NonReciprocalPeriodicRelation);
}

TEST(SurfacePhaseFrontProductFactoryAuthority,
     PeriodicOwnerFixtureMissingGaugeRejects) {
  const auto fixture = direct_periodic_owner_fixture();
  auto original = phase_front_draft(fixture);
  ASSERT_EQ(original.sourceAuthority.face_count(),
            original.sourceFaceBranchRotations.size());
  auto baseline = construct_phase_front_product(original);
  ASSERT_NE(nullptr, std::get_if<directional::geometry::SurfacePhaseFrontProduct>(
                         &baseline));

  original.sourceFaceBranchRotations.clear();
  const auto rejected = construct_phase_front_product(std::move(original));
  const auto *error =
      std::get_if<directional::geometry::SurfacePhaseFrontProductError>(&rejected);
  ASSERT_NE(nullptr, error);
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontProductErrorCode::
                InvalidSourceAuthority,
            error->code);
  EXPECT_EQ("face-gauge-missing", error->sourceAuthoritySite);
}

TEST(SurfacePhaseFrontProductFactoryAuthority,
     PeriodicOwnerFixtureOneFaceGaugeTamperRejects) {
  const auto fixture = direct_periodic_owner_fixture();
  auto original = phase_front_draft(fixture);
  auto baseline = construct_phase_front_product(original);
  ASSERT_NE(nullptr, std::get_if<directional::geometry::SurfacePhaseFrontProduct>(
                         &baseline));
  ASSERT_EQ(2U, original.sourceFaceBranchRotations.size());

  const auto &rowFaces = original.sourceAuthority;
  const auto faceId = directional::authority::SourceFaceId::from_index(
      0, rowFaces.face_count());
  ASSERT_TRUE(faceId.has_value());
  const auto &firstFace = rowFaces.topology_for_row(faceId.value());
  const auto &firstCorners = firstFace.vertices();
  const auto sharedEdge = test_source_edge_topology(0, 2, 4U);
  const auto *firstRegionFace = rowFaces.region(
      rowFaces.region_for_row(faceId.value())).find_face(firstFace);
  ASSERT_NE(nullptr, firstRegionFace);
  EXPECT_TRUE(std::find(firstCorners.begin(), firstCorners.end(),
                        sharedEdge.first()) != firstCorners.end());
  EXPECT_TRUE(std::find(firstCorners.begin(), firstCorners.end(),
                        sharedEdge.second()) != firstCorners.end());
  original.sourceFaceBranchRotations[faceId.value().index()] =
      (original.sourceFaceBranchRotations[faceId.value().index()] + 1) % 4;
  const auto rejected = construct_phase_front_product(std::move(original));
  const auto *error =
      std::get_if<directional::geometry::SurfacePhaseFrontProductError>(&rejected);
  ASSERT_NE(nullptr, error);
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontProductErrorCode::
                InvalidSourceAuthority,
            error->code);
  EXPECT_EQ("gauge-pin-consistency;edge=0,2", error->sourceAuthoritySite);
}

TEST(SurfacePhaseFrontProductFactoryAuthority,
     PeriodicOwnerFixtureUniformGaugeShiftPreservesOwners) {
  const auto fixture = direct_periodic_owner_fixture();
  auto original = phase_front_draft(fixture);
  auto baseline = construct_phase_front_product(original);
  const auto *before =
      std::get_if<directional::geometry::SurfacePhaseFrontProduct>(&baseline);
  ASSERT_NE(nullptr, before);
  ASSERT_EQ(2U, original.sourceFaceBranchRotations.size());
  ASSERT_EQ(2U, before->periodicHolonomies().size());

  for (int &gauge : original.sourceFaceBranchRotations) {
    gauge = (gauge + 1) % 4;
  }
  const auto shiftedGauge = original.sourceFaceBranchRotations;
  auto shifted = construct_phase_front_product(std::move(original));
  const auto *after =
      std::get_if<directional::geometry::SurfacePhaseFrontProduct>(&shifted);
  ASSERT_NE(nullptr, after);
  EXPECT_EQ(shiftedGauge, after->sourceFaceBranchRotations());
  ASSERT_EQ(before->periodicHolonomies().size(),
            after->periodicHolonomies().size());
  ASSERT_EQ(before->edges().size(), after->edges().size());
  std::map<directional::authority::PeriodicRelationId,
           directional::geometry::SurfacePeriodicHolonomy> owners;
  for (const auto &owner : before->periodicHolonomies()) {
    ASSERT_TRUE(owners.emplace(owner.id(), owner).second);
  }
  for (const auto &owner : after->periodicHolonomies()) {
    const auto it = owners.find(owner.id());
    ASSERT_NE(owners.end(), it);
    EXPECT_EQ(it->second, owner);
  }
  for (std::size_t index = 0; index < before->edges().size(); ++index) {
    EXPECT_EQ(before->edges()[index].periodicRelation,
              after->edges()[index].periodicRelation);
  }
}

// Independent oracle for the planar odd-arm witness. Unlike the A3 matching
// producer this uses the oriented source-edge incidence and the signed cross
// product of the literal *raw* first arms. In this fixture their separation is
// exactly a quarter-turn: the target's branch that matches the source's first
// arm is the inverse of that directed raw rotation. No A3 value enters the
// expected transport or the topology-keyed gauge assignment.
int independent_odd_raw_transport(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const Eigen::MatrixXd &raw,
    const directional::authority::SourceFaceTopologyKey &fromTopology,
    const directional::authority::SourceFaceTopologyKey &toTopology) {
  const auto find_row = [&](const auto &topology) {
    std::array<int, 3> sought{};
    for (int corner = 0; corner < 3; ++corner)
      sought[static_cast<std::size_t>(corner)] =
          static_cast<int>(topology.vertices()[static_cast<std::size_t>(corner)].index());
    std::sort(sought.begin(), sought.end());
    int selected = -1;
    for (int row = 0; row < faces.rows(); ++row) {
      std::array<int, 3> actual{faces(row, 0), faces(row, 1), faces(row, 2)};
      std::sort(actual.begin(), actual.end());
      if (actual == sought) {
        if (selected >= 0) throw std::runtime_error("CB32 duplicate topology face");
        selected = row;
      }
    }
    if (selected < 0) throw std::runtime_error("CB32 source topology face missing");
    return selected;
  };
  const int from = find_row(fromTopology);
  const int to = find_row(toTopology);
  if (from == to || faces.rows() != 2 || raw.rows() != faces.rows() ||
      raw.cols() != 12)
    throw std::runtime_error("CB32 invalid independent raw-transport domain");

  // Both charts must traverse the actual shared source edge in opposite
  // directions; an arbitrary row number does not provide its orientation.
  const auto edge_sign = [&](const int row) {
    for (int corner = 0; corner < 3; ++corner) {
      const int a = faces(row, corner);
      const int b = faces(row, (corner + 1) % 3);
      if (a == 0 && b == 2) return 1;
      if (a == 2 && b == 0) return -1;
    }
    return 0;
  };
  if (edge_sign(from) == 0 || edge_sign(from) != -edge_sign(to))
    throw std::runtime_error("CB32 shared source edge is not reciprocal");
  const auto normal_for = [&](const int row) {
    const Eigen::Vector3d p = vertices.row(faces(row, 0)).transpose();
    const Eigen::Vector3d q = vertices.row(faces(row, 1)).transpose();
    const Eigen::Vector3d r = vertices.row(faces(row, 2)).transpose();
    return (q - p).cross(r - p).normalized().eval();
  };
  const Eigen::Vector3d normal = normal_for(from);
  if (!normal.allFinite() || normal.dot(normal_for(to)) < 1.0 - 1.0e-12)
    throw std::runtime_error("CB32 raw charts have incompatible orientations");
  const Eigen::Vector3d first = raw.block<1, 3>(from, 0).transpose();
  const Eigen::Vector3d second = raw.block<1, 3>(to, 0).transpose();
  const double cosine = first.dot(second);
  const double sine = normal.dot(first.cross(second));
  if (std::abs(cosine) > 1.0e-12 ||
      std::abs(std::abs(sine) - 1.0) > 1.0e-12)
    throw std::runtime_error("CB32 witness is not a signed odd quarter-turn");
  // Positive raw rotation maps arm 0 to target arm 3, negative to arm 1.
  return sine > 0.0 ? 3 : 1;
}

// CB31: rebuild the two-face checked-factory witness from actual raw-field A3
// ingress. The second semantic face selects the next (or previous) cross arm;
// no transition or atlas record is constructed by the test.
PhaseFrontDraft odd_atlas_owner_draft(const bool swapRows,
                                     const bool cycleCorners,
                                     const bool inverseArm = false,
                                     int *independentTurn = nullptr) {
  const auto fixture = direct_periodic_owner_fixture();
  auto draft = phase_front_draft(fixture);
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0,
              1.0, 1.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi faces = fixture.sourceFaces;
  auto raw = constant_xy_field(2);
  if (inverseArm) {
    raw.row(1) << 0.0, -1.0, 0.0, 1.0, 0.0, 0.0,
                  0.0, 1.0, 0.0, -1.0, 0.0, 0.0;
  } else {
    raw.row(1) << 0.0, 1.0, 0.0, -1.0, 0.0, 0.0,
                  0.0, -1.0, 0.0, 1.0, 0.0, 0.0;
  }
  if (swapRows) {
    faces.row(0).swap(faces.row(1));
    raw.row(0).swap(raw.row(1));
  }
  if (cycleCorners) {
    const auto originalFaces = faces.eval();
    for (int face = 0; face < faces.rows(); ++face) {
      for (int corner = 0; corner < 3; ++corner)
        faces(face, corner) = originalFaces(face, (corner + 1) % 3);
    }
  }

  const auto &original = fixture.product.sourceTopologyRegions();
  const auto row0 = directional::authority::SourceFaceId::from_index(0, 2);
  const auto row1 = directional::authority::SourceFaceId::from_index(1, 2);
  if (!row0 || !row1) throw std::runtime_error("CB31 invalid face IDs");
  const auto firstTopology = original.topology_for_row(row0.value());
  const auto secondTopology = original.topology_for_row(row1.value());
  const std::vector<directional::authority::SourceFaceTopologyKey> topology =
      swapRows ? std::vector{secondTopology, firstTopology}
               : std::vector{firstTopology, secondTopology};
  const auto component = original.component_for_row(row0.value());
  const auto sheet = original.sheet_for_row(row0.value());
  auto authority = directional::geometry::SourceTopologyRegions::make(
      topology, {component, component}, {sheet, sheet}, original.regions());
  if (!authority || !authority->matches_source_faces(faces, 4U))
    throw std::runtime_error("CB31 topology-keyed authority remap failed");

  const int predictedTurn = independent_odd_raw_transport(
      vertices, faces, raw, firstTopology, secondTopology);
  if (independentTurn != nullptr) *independentTurn = predictedTurn;

  directional::TriMesh mesh;
  mesh.set_mesh(vertices, faces);
  const auto crossField =
      directional::pipeline::finalize_surface_cell_raw_cross_field(mesh, raw);
  auto atlas = directional::authority::FieldTransportAtlas::make(
      mesh, *authority, {}, crossField);
  if (!atlas) throw std::runtime_error("CB31 actual raw-field A3 rejected");
  const auto from = authority->row_for_topology(firstTopology);
  const auto to = authority->row_for_topology(secondTopology);
  const auto edge = test_source_edge_topology(0, 2, 4U);
  if (!from || !to || *from == *to ||
      !atlas.value().find_adjacency(edge))
    throw std::runtime_error("CB31 shared admissible source edge absent");
  const auto forward = atlas.value().transition_value(edge, *from, *to);
  const auto reverse = atlas.value().transition_value(edge, *to, *from);
  if (!forward || !reverse ||
      reverse->transport != forward->transport.inverse())
    throw std::runtime_error("CB31 nonreciprocal real A3 ingress");
  if (static_cast<int>(forward->transport.value()) != predictedTurn ||
      static_cast<int>(reverse->transport.value()) !=
          (4 - predictedTurn) % 4)
    throw std::runtime_error("CB32 independent signed raw-to-A3 oracle failed");
  draft.sourceFaceBranchRotations.assign(2, -1);
  draft.sourceFaceBranchRotations[from->index()] = 0;
  draft.sourceFaceBranchRotations[to->index()] = predictedTurn;
  draft.sourceAuthority = std::move(*authority);
  draft.sourceFaces = faces;
  draft.sourceAtlas = std::move(atlas.value());
  return draft;
}

TEST(SurfacePhaseFrontProductFactoryAuthority,
     OddAtlasTransportAndCanonicalOwnersSurviveTopologyPermutations) {
  int expectedTurn = -1;
  const auto original = odd_atlas_owner_draft(false, false, false, &expectedTurn);
  ASSERT_EQ(3, expectedTurn); // +90-degree raw arm change -> -1 branch.
  const auto edge = test_source_edge_topology(0, 2, 4U);
  const auto sourceRow = directional::authority::SourceFaceId::from_index(0, 2);
  const auto other = directional::authority::SourceFaceId::from_index(1, 2);
  ASSERT_TRUE(sourceRow.has_value());
  ASSERT_TRUE(other.has_value());
  ASSERT_TRUE(original.sourceAtlas.has_value());
  ASSERT_EQ(original.sourceAuthority.component_for_row(sourceRow.value()),
            original.sourceAuthority.component_for_row(other.value()));
  ASSERT_EQ(original.sourceAuthority.sheet_for_row(sourceRow.value()),
            original.sourceAuthority.sheet_for_row(other.value()));
  ASSERT_FALSE(original.hardFeatureEdges.contains(edge));
  const auto directed = original.sourceAtlas->transition_value(
      edge, sourceRow.value(), other.value());
  const auto reciprocal = original.sourceAtlas->transition_value(
      edge, other.value(), sourceRow.value());
  ASSERT_TRUE(directed.has_value());
  ASSERT_TRUE(reciprocal.has_value());
  ASSERT_TRUE(directed->transport.value() == 1 ||
              directed->transport.value() == 3);
  EXPECT_EQ(directed->transport.inverse(), reciprocal->transport);
  EXPECT_NE(original.sourceFaceBranchRotations[0],
            original.sourceFaceBranchRotations[1]);
  auto baseline = construct_phase_front_product(original);
  const auto *before =
      std::get_if<directional::geometry::SurfacePhaseFrontProduct>(&baseline);
  ASSERT_NE(nullptr, before);
  ASSERT_EQ(2U, before->periodicHolonomies().size());

  for (const auto [swapRows, cycleCorners] :
       {std::pair{true, false}, std::pair{false, true},
        std::pair{true, true}}) {
    int permutedTurn = -1;
    const auto permuted = odd_atlas_owner_draft(
        swapRows, cycleCorners, false, &permutedTurn);
    ASSERT_EQ(3, permutedTurn);
    ASSERT_TRUE(permuted.sourceAtlas.has_value());
    // Independent raw expectation is keyed by *semantic source triangles*,
    // not by their row positions or the cyclic starting corner.
    for (int semantic = 0; semantic < 2; ++semantic) {
      const auto key = original.sourceAuthority.topology_for_row(
          directional::authority::SourceFaceId::from_index(semantic, 2).value());
      const auto mapped = permuted.sourceAuthority.row_for_topology(key);
      ASSERT_TRUE(mapped.has_value());
      EXPECT_EQ(semantic == 0 ? 0 : 3,
                permuted.sourceFaceBranchRotations[mapped->index()]);
    }
    const auto semanticFirst = permuted.sourceAuthority.row_for_topology(
        original.sourceAuthority.topology_for_row(sourceRow.value()));
    const auto semanticSecond = permuted.sourceAuthority.row_for_topology(
        original.sourceAuthority.topology_for_row(other.value()));
    ASSERT_TRUE(semanticFirst.has_value());
    ASSERT_TRUE(semanticSecond.has_value());
    const auto mappedForward = permuted.sourceAtlas->transition_value(
        edge, *semanticFirst, *semanticSecond);
    const auto mappedReverse = permuted.sourceAtlas->transition_value(
        edge, *semanticSecond, *semanticFirst);
    ASSERT_TRUE(mappedForward.has_value());
    ASSERT_TRUE(mappedReverse.has_value());
    EXPECT_EQ(3, mappedForward->transport.value());
    EXPECT_EQ(1, mappedReverse->transport.value());
    if (swapRows) {
      EXPECT_NE(original.sourceFaceBranchRotations,
                permuted.sourceFaceBranchRotations);
    } else {
      EXPECT_EQ(original.sourceFaceBranchRotations,
                permuted.sourceFaceBranchRotations);
    }
    auto checked = construct_phase_front_product(permuted);
    const auto *after =
        std::get_if<directional::geometry::SurfacePhaseFrontProduct>(&checked);
    ASSERT_NE(nullptr, after) << "valid topology-keyed remap rejected: "
                              << swapRows << "," << cycleCorners;
    EXPECT_EQ(permuted.sourceFaceBranchRotations,
              after->sourceFaceBranchRotations());
    EXPECT_EQ(before->periodicHolonomies(), after->periodicHolonomies());
    ASSERT_EQ(before->edges().size(), after->edges().size());
    for (std::size_t i = 0; i < before->edges().size(); ++i)
      EXPECT_EQ(before->edges()[i].periodicRelation,
                after->edges()[i].periodicRelation);
  }
}

TEST(SurfacePhaseFrontProductFactoryAuthority,
     OddAtlasStaleFaceGaugeVectorRejectsAtCanonicalEdge) {
  int baselineTurn = -1;
  int permutedTurn = -1;
  const auto baseline = odd_atlas_owner_draft(false, false, false, &baselineTurn);
  auto permuted = odd_atlas_owner_draft(true, true, false, &permutedTurn);
  ASSERT_EQ(3, baselineTurn);
  ASSERT_EQ(baselineTurn, permutedTurn);
  const auto admittedBaseline = construct_phase_front_product(baseline);
  ASSERT_NE(nullptr, std::get_if<directional::geometry::SurfacePhaseFrontProduct>(
                         &admittedBaseline));
  ASSERT_NE(baseline.sourceFaceBranchRotations,
            permuted.sourceFaceBranchRotations);
  auto positive = construct_phase_front_product(permuted);
  ASSERT_NE(nullptr, std::get_if<directional::geometry::SurfacePhaseFrontProduct>(
                         &positive));
  permuted.sourceFaceBranchRotations = baseline.sourceFaceBranchRotations;
  auto rejected = construct_phase_front_product(std::move(permuted));
  const auto *error =
      std::get_if<directional::geometry::SurfacePhaseFrontProductError>(&rejected);
  ASSERT_NE(nullptr, error);
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontProductErrorCode::
                InvalidSourceAuthority, error->code);
  EXPECT_EQ("gauge-pin-consistency;edge=0,2", error->sourceAuthoritySite);
}

TEST(SurfacePhaseFrontProductFactoryAuthority,
     OddAtlasWrongDirectedInverseRejectsAtCanonicalEdge) {
  int baselineTurn = -1;
  int inverseTurn = -1;
  const auto baseline = odd_atlas_owner_draft(false, false, false, &baselineTurn);
  auto invertedIngress = odd_atlas_owner_draft(false, false, true, &inverseTurn);
  ASSERT_EQ(3, baselineTurn);
  ASSERT_EQ(1, inverseTurn);
  ASSERT_EQ((4 - baselineTurn) % 4, inverseTurn);
  const auto admittedBaseline = construct_phase_front_product(baseline);
  ASSERT_NE(nullptr, std::get_if<directional::geometry::SurfacePhaseFrontProduct>(
                         &admittedBaseline));
  ASSERT_TRUE(baseline.sourceAtlas.has_value());
  ASSERT_TRUE(invertedIngress.sourceAtlas.has_value());
  const auto row0 = directional::authority::SourceFaceId::from_index(0, 2);
  const auto row1 = directional::authority::SourceFaceId::from_index(1, 2);
  ASSERT_TRUE(row0.has_value());
  ASSERT_TRUE(row1.has_value());
  const auto edge = test_source_edge_topology(0, 2, 4U);
  const auto forward = baseline.sourceAtlas->transition_value(edge, row0.value(), row1.value());
  const auto inverse = invertedIngress.sourceAtlas->transition_value(
      edge, row0.value(), row1.value());
  ASSERT_TRUE(forward.has_value());
  ASSERT_TRUE(inverse.has_value());
  ASSERT_TRUE(forward->transport.value() == 1 ||
              forward->transport.value() == 3);
  ASSERT_EQ(forward->transport.inverse(), inverse->transport);
  ASSERT_NE(forward->transport, inverse->transport);
  auto admitted = construct_phase_front_product(invertedIngress);
  ASSERT_NE(nullptr, std::get_if<directional::geometry::SurfacePhaseFrontProduct>(
                         &admitted));
  invertedIngress.sourceFaceBranchRotations =
      baseline.sourceFaceBranchRotations;
  auto rejected = construct_phase_front_product(std::move(invertedIngress));
  const auto *error =
      std::get_if<directional::geometry::SurfacePhaseFrontProductError>(&rejected);
  ASSERT_NE(nullptr, error);
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontProductErrorCode::
                InvalidSourceAuthority, error->code);
  EXPECT_EQ("gauge-pin-consistency;edge=0,2", error->sourceAuthoritySite);
}

TEST(SurfaceCellTransitionQuotient,
     MissingPeriodicRelationOwnerIsRejected) {
  PhaseFrontDraft tampered = phase_front_draft(direct_periodic_owner_fixture());
  const int periodic =
      first_edge_of_kind(tampered, SurfaceFrontBoundaryKind::PeriodicCut);
  ASSERT_GE(periodic, 0);
  auto &periodicEdge = tampered.edges[static_cast<std::size_t>(periodic)];
  ASSERT_TRUE(periodicEdge.periodicRelation.has_value());
  const auto owner = periodicEdge.periodicRelation.value();
  const auto ownerRelation = std::find_if(
      tampered.periodicHolonomies.begin(), tampered.periodicHolonomies.end(),
      [&](const auto &relation) { return relation.id() == owner; });
  ASSERT_NE(tampered.periodicHolonomies.end(), ownerRelation);
  periodicEdge.periodicRelation = std::nullopt;
  const auto construction = construct_phase_front_product(std::move(tampered));
  const auto *error =
      std::get_if<directional::geometry::SurfacePhaseFrontProductError>(
          &construction);
  ASSERT_NE(nullptr, error);
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontProductErrorCode::
                MissingPeriodicRelationOwner,
            error->code);
}

TEST(SurfaceCellTransitionQuotient,
     ExactHardRailCounterpartsStitchAcrossTopologyRegions) {
  const auto &fixture = hard_rail_fixture();
  const int hardRail = first_edge_of_kind(fixture.network.phaseFront,
                                          SurfaceFrontBoundaryKind::HardRail);
  ASSERT_GE(hardRail, 0);
  const auto &edge =
      fixture.network.phaseFront.product().edges()[static_cast<std::size_t>(hardRail)];
  ASSERT_GE(edge.oppositeEdge, 0);
  const auto &opposite = fixture.network.phaseFront.product().edges()[
      static_cast<std::size_t>(edge.oppositeEdge)];
  EXPECT_NE(edge.sourceTopologyRegion, opposite.sourceTopologyRegion);
  EXPECT_TRUE(route_is_all_interior(edge.route));
  EXPECT_TRUE(route_is_all_interior(opposite.route));
  const auto result = materialize(fixture, fixture.network.phaseFront);
  ASSERT_TRUE(result.success) << result.failure;
  EXPECT_EQ(1, result.connectedComponents);
}

TEST(SurfaceCellTransitionQuotient,
     MissingHardRailCounterpartIsRejected) {
  const auto &fixture = hard_rail_fixture();
  PhaseFrontDraft tampered = phase_front_draft(fixture);
  const int hardRail =
      first_edge_of_kind(tampered, SurfaceFrontBoundaryKind::HardRail);
  ASSERT_GE(hardRail, 0);
  tampered.edges[static_cast<std::size_t>(hardRail)].oppositeEdge = -1;
  const auto construction = construct_phase_front_product(std::move(tampered));
  const auto *error =
      std::get_if<directional::geometry::SurfacePhaseFrontProductError>(
          &construction);
  ASSERT_NE(nullptr, error);
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontProductErrorCode::
                InvalidOppositeEdge,
            error->code);
}

TEST(SurfaceCellTransitionQuotient,
     AmbiguousHardRailCounterpartIsRejected) {
  const auto &fixture = hard_rail_fixture();
  PhaseFrontDraft tampered = phase_front_draft(fixture);
  const int hardRail =
      first_edge_of_kind(tampered, SurfaceFrontBoundaryKind::HardRail);
  ASSERT_GE(hardRail, 0);
  const int opposite =
      tampered.edges[static_cast<std::size_t>(hardRail)].oppositeEdge;
  ASSERT_GE(opposite, 0);
  tampered.edges[static_cast<std::size_t>(opposite)].oppositeEdge = opposite;
  const auto construction = construct_phase_front_product(std::move(tampered));
  const auto *error =
      std::get_if<directional::geometry::SurfacePhaseFrontProductError>(
          &construction);
  ASSERT_NE(nullptr, error);
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontProductErrorCode::
                InvalidOppositeEdge,
            error->code);
}

TEST(SurfaceCellTransitionQuotient,
     QuotientLineageRetainsScalarPointAndCompleteSortedAuthority) {
  const auto &fixture = split_isolation_fixture();
  const auto result = materialize(fixture, fixture.network.phaseFront);
  ASSERT_TRUE(result.success) << result.failure;
  ASSERT_FALSE(result.mesh.vertexLineage.empty());
  bool foundSeamEquivalence = false;
  for (const auto &lineage : result.mesh.vertexLineage) {
    EXPECT_TRUE(lineage.sourcePoint.valid());
    EXPECT_TRUE(lineage.sourceSupport.has_value());
    EXPECT_TRUE(lineage.quotientClass.has_value());
    EXPECT_FALSE(lineage.sourceOccurrences.empty());
    EXPECT_TRUE(std::is_sorted(lineage.sourceOccurrences.begin(),
                               lineage.sourceOccurrences.end()));
    EXPECT_FALSE(lineage.sourceTopologyRegions.empty());
    EXPECT_FALSE(lineage.sourceIsolationSheets.empty());
    EXPECT_FALSE(lineage.sourceCharts.empty());
    EXPECT_TRUE(std::is_sorted(lineage.sourceTopologyRegions.begin(),
                               lineage.sourceTopologyRegions.end()));
    EXPECT_TRUE(std::is_sorted(lineage.sourceIsolationSheets.begin(),
                               lineage.sourceIsolationSheets.end()));
    EXPECT_TRUE(
        std::is_sorted(lineage.sourceCharts.begin(), lineage.sourceCharts.end()));
    EXPECT_TRUE(
        std::is_sorted(lineage.equivalences.begin(), lineage.equivalences.end()));
    for (const auto &equivalence : lineage.equivalences) {
      foundSeamEquivalence |= !equivalence.route.empty();
    }
  }
  EXPECT_TRUE(foundSeamEquivalence);
}

TEST(SurfaceCellTransitionQuotient,
     RepeatedAuthoritativeCellCornerIsRejected) {
  const auto &fixture = square_fixture();
  PhaseFrontDraft tampered = phase_front_draft(fixture);
  ASSERT_FALSE(tampered.cells.empty());
  tampered.cells.front().corners[1] = tampered.cells.front().corners[0];
  const auto result = materialize(fixture, tampered);
  EXPECT_FALSE(result.success);
}

TEST(SurfaceCellTransitionQuotient,
     NonmanifoldSourceEdgeIsRejectedBeforeQuotient) {
  Eigen::MatrixXd vertices(5, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0,
      -1.0, 0.0, 0.0, 0.0, 1.0;
  Eigen::MatrixXi faces(3, 3);
  faces << 0, 1, 2, 1, 0, 3, 0, 1, 4;
  const auto validation =
      directional::validation::MeshValidator::validate_surface_mesh(vertices,
                                                                    faces);
  EXPECT_FALSE(validation.accepted);
}

TEST(SurfaceCellTransitionQuotient,
     NonmanifoldSourceVertexFanIsRejectedBeforeQuotient) {
  Eigen::MatrixXd vertices(5, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0, -1.0,
      0.0, 0.0, 0.0, -1.0, 0.0;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2, 0, 3, 4;
  const auto validation =
      directional::validation::MeshValidator::validate_surface_mesh(vertices,
                                                                    faces);
  EXPECT_FALSE(validation.accepted);
}

TEST(SurfaceCellTransitionQuotient,
     ArtificialInteriorBoundaryIsRejected) {
  const auto &fixture = square_fixture();
  PhaseFrontDraft tampered = phase_front_draft(fixture);
  const int ordinary =
      first_edge_of_kind(tampered, SurfaceFrontBoundaryKind::OrdinaryInterior);
  ASSERT_GE(ordinary, 0);
  auto &edge = tampered.edges[static_cast<std::size_t>(ordinary)];
  const int opposite = edge.oppositeEdge;
  ASSERT_GE(opposite, 0);
  const auto interiorTopology = test_source_edge_topology(
      0, 2, static_cast<std::size_t>(fixture.mesh.V.rows()));
  edge.oppositeEdge = -1;
  edge.exterior = true;
  edge.boundaryKind = SurfaceFrontBoundaryKind::GenuineSourceBoundary;
  edge.route = boundary_route_from_topology(interiorTopology);
  auto &other = tampered.edges[static_cast<std::size_t>(opposite)];
  other.oppositeEdge = -1;
  other.exterior = true;
  other.boundaryKind = SurfaceFrontBoundaryKind::GenuineSourceBoundary;
  other.route = boundary_route_from_topology(interiorTopology);
  const auto result = materialize(fixture, tampered);
  EXPECT_FALSE(result.success);
  EXPECT_EQ("FalseAuthoritativeSourceBoundary", result.failure);
}

TEST(SurfaceCellTransitionQuotient,
     ComponentBoundaryAndEulerFactsAreComputedFromIncidence) {
  const auto square = materialize(square_fixture(),
                                  square_fixture().network.phaseFront);
  const auto overlap = materialize(overlap_fixture(),
                                   overlap_fixture().network.phaseFront);
  const auto cylinder = materialize(cylinder_fixture(),
                                    cylinder_fixture().network.phaseFront);
  ASSERT_TRUE(square.success) << square.failure;
  ASSERT_TRUE(overlap.success) << overlap.failure;
  ASSERT_TRUE(cylinder.success) << cylinder.failure;
  EXPECT_EQ((std::array<int, 3>{1, 1, 1}),
            (std::array<int, 3>{square.connectedComponents,
                                square.boundaryLoopCount,
                                square.eulerCharacteristic}));
  EXPECT_EQ((std::array<int, 3>{2, 2, 2}),
            (std::array<int, 3>{overlap.connectedComponents,
                                overlap.boundaryLoopCount,
                                overlap.eulerCharacteristic}));
  EXPECT_EQ((std::array<int, 3>{1, 2, 0}),
            (std::array<int, 3>{cylinder.connectedComponents,
                                cylinder.boundaryLoopCount,
                                cylinder.eulerCharacteristic}));
}

TEST(SurfaceCellTransitionQuotient,
     DeterministicTracingFailureRetainsAuthorityIfAndOnlyIfRequested) {
  const auto meshPath = directional::tests::benchmark_fixture_path(
      "milestone-g/plane.obj");
  const auto fieldPath = directional::tests::benchmark_fixture_path(
      "milestone-g/plane.rawfield");
  directional::TriMesh mesh;
  ASSERT_TRUE(directional::readOBJ(meshPath.string(), mesh));
  const Eigen::MatrixXd raw = read_rawfield(fieldPath, mesh.F.rows());
  const auto run = [&](const bool retain) {
    directional::pipeline::RemeshOptions options;
    options.lengthRatio = 0.2;
    options.integralSeamless = false;
    options.roundSeams = false;
    options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
    options.surfaceCells.enabled = true;
    options.surfaceCells.fallbackPolicy =
        directional::pipeline::SurfaceCellFallbackPolicy::Fail;
    options.surfaceCells.allowSourceGridRecovery = false;
    options.surfaceCells.retainIntermediateGeometry = retain;
    options.surfaceCells.injectFailureAfterStage = 3;
    return directional::pipeline::remesh_from_raw_cross_field(
        mesh.V, mesh.F, raw, options);
  };
  const auto retained = run(true);
  const auto released = run(false);
  EXPECT_TRUE(retained.is_rejected());
  EXPECT_TRUE(released.is_rejected());
  EXPECT_EQ(retained.diagnostics.terminalFailureCode,
            released.diagnostics.terminalFailureCode);
  EXPECT_EQ(retained.diagnostics.terminalFailureStage,
            released.diagnostics.terminalFailureStage);
  EXPECT_EQ("InjectedStageFailure", retained.diagnostics.terminalFailureCode);
  EXPECT_EQ("tracing", retained.diagnostics.terminalFailureStage);
  EXPECT_TRUE(retained.surfaceCellContext.hasTraceNetwork);
  EXPECT_FALSE(released.surfaceCellContext.hasTraceNetwork);
  ASSERT_TRUE(retained.surfaceCellContext.productSnapshots.traceNetwork.phaseFront.is_produced());
  EXPECT_FALSE(
      retained.surfaceCellContext.productSnapshots.traceNetwork.phaseFront.product().cells().empty());
  EXPECT_EQ(nullptr,
            released.surfaceCellContext.productSnapshots.traceNetwork.phaseFront.produced_product());
}

// DIAG-RETAIN (RA-184): the A5-A7 materialization products are retained as
// one-way snapshots iff intermediate geometry is requested, without changing
// the outcome.
TEST(SurfaceCellTransitionQuotient,
     MaterializationProductsAreRetainedIfAndOnlyIfRequested) {
  const auto meshPath = directional::tests::benchmark_fixture_path(
      "milestone-g/plane.obj");
  const auto fieldPath = directional::tests::benchmark_fixture_path(
      "milestone-g/plane.rawfield");
  directional::TriMesh mesh;
  ASSERT_TRUE(directional::readOBJ(meshPath.string(), mesh));
  const Eigen::MatrixXd raw = read_rawfield(fieldPath, mesh.F.rows());
  const auto run = [&](const bool retain) {
    directional::pipeline::RemeshOptions options;
    options.lengthRatio = 0.2;
    options.integralSeamless = false;
    options.roundSeams = false;
    options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
    options.surfaceCells.enabled = true;
    options.surfaceCells.fallbackPolicy =
        directional::pipeline::SurfaceCellFallbackPolicy::Fail;
    options.surfaceCells.allowSourceGridRecovery = false;
    options.surfaceCells.retainIntermediateGeometry = retain;
    options.surfaceCells.injectFailureAfterStage = 3;
    return directional::pipeline::remesh_from_raw_cross_field(
        mesh.V, mesh.F, raw, options);
  };
  const auto retained = run(true);
  const auto released = run(false);
  EXPECT_EQ(retained.diagnostics.terminalFailureCode,
            released.diagnostics.terminalFailureCode);
  EXPECT_EQ(retained.diagnostics.terminalFailureStage,
            released.diagnostics.terminalFailureStage);
  const auto &kept = retained.surfaceCellContext.productSnapshots;
  const auto &dropped = released.surfaceCellContext.productSnapshots;
  ASSERT_NE(nullptr, kept.occurrenceComplex);
  ASSERT_NE(nullptr, kept.quotientProduct);
  ASSERT_NE(nullptr, kept.sourceAttachedGeometry);
  EXPECT_EQ(kept.occurrenceComplex->cells().size(),
            kept.quotientProduct->classed_cells().size());
  EXPECT_EQ(kept.quotientProduct->classes().size(),
            kept.sourceAttachedGeometry->vertices().size());
  EXPECT_EQ(nullptr, dropped.occurrenceComplex);
  EXPECT_EQ(nullptr, dropped.quotientProduct);
  EXPECT_EQ(nullptr, dropped.sourceAttachedGeometry);
}

TEST(SurfaceCellTransitionQuotient,
     SemanticDigestIsInvariantToVertexFaceAndComponentRowPermutation) {
  const auto baseline = semantic_two_component_result();
  const auto permuted = permute_semantic_output_rows(baseline);
  const std::uint64_t baselineHash =
      directional::bench::benchmark_output_semantic_hash(baseline);
  ASSERT_NE(0U, baselineHash);
  EXPECT_EQ(baselineHash,
            directional::bench::benchmark_output_semantic_hash(permuted));
  EXPECT_NE(directional::bench::benchmark_output_structural_hash(baseline),
            directional::bench::benchmark_output_structural_hash(permuted));
}

TEST(SurfaceCellTransitionQuotient,
     SemanticDigestDetectsConnectivityMutation) {
  const auto baseline = semantic_two_component_result();
  auto mutation = baseline;
  std::swap(mutation.product().faces(0, 3),
            mutation.product().faces(1, 3));
  EXPECT_NE(directional::bench::benchmark_output_semantic_hash(baseline),
            directional::bench::benchmark_output_semantic_hash(mutation));
}

TEST(SurfaceCellTransitionQuotient,
     SemanticDigestDetectsWindingMutation) {
  const auto baseline = semantic_two_component_result();
  auto mutation = baseline;
  std::swap(mutation.product().faces(0, 1),
            mutation.product().faces(0, 3));
  EXPECT_NE(directional::bench::benchmark_output_semantic_hash(baseline),
            directional::bench::benchmark_output_semantic_hash(mutation));
}

TEST(SurfaceCellTransitionQuotient,
     SemanticDigestDetectsSourceSupportMutation) {
  const auto baseline = semantic_two_component_result();
  auto mutation = baseline;
  mutation.product().outputVertexLineage.front().sourceSupport =
      test_source_vertex_support(1);
  EXPECT_NE(directional::bench::benchmark_output_semantic_hash(baseline),
            directional::bench::benchmark_output_semantic_hash(mutation));
}

TEST(SurfaceCellTransitionQuotient,
     SemanticDigestDetectsComponentSeparationMutation) {
  const auto baseline = semantic_two_component_result();
  auto mutation = baseline;
  for (std::size_t vertex = 4;
       vertex < mutation.product().outputVertexLineage.size(); ++vertex) {
    auto &lineage = mutation.product().outputVertexLineage[vertex];
    lineage.sourcePoint.component = 0;
    lineage.sourcePoint.sheet = 0;
    lineage.sourceTopologyRegions = {test_topology_region_id(0)};
    lineage.sourceIsolationSheets = {test_isolation_sheet_id(0)};
    lineage.sourceCharts = {test_projection_chart(0, 0)};
  }
  EXPECT_NE(directional::bench::benchmark_output_semantic_hash(baseline),
            directional::bench::benchmark_output_semantic_hash(mutation));
}

TEST(SurfaceCellTransitionQuotient,
     SemanticDigestDetectsLineageMutation) {
  const auto baseline = semantic_two_component_result();
  auto mutation = baseline;
  directional::geometry::PureQuadEquivalenceProvenance equivalence;
  equivalence.kind =
      directional::geometry::PureQuadEquivalenceKind::PeriodicHolonomy;
  equivalence.firstFrontEdge = 3;
  equivalence.secondFrontEdge = 7;
  equivalence.action = {directional::authority::QuarterTurn::from_integer(1),
                        {2, -1}};
  equivalence.route = test_interior_route(0, 1, 0);
  equivalence.cutRoute = test_interior_route(1, 2, 1);
  const auto relationId = directional::authority::periodic_relation_id(
      test_topology_region_id(0), equivalence.route, equivalence.cutRoute);
  ASSERT_TRUE(relationId);
  equivalence.periodicRelation = relationId.value();
  mutation.product().outputVertexLineage.front().equivalences.push_back(
      equivalence);
  EXPECT_NE(directional::bench::benchmark_output_semantic_hash(baseline),
            directional::bench::benchmark_output_semantic_hash(mutation));
}

TEST(SurfaceCellTransitionQuotient,
     SemanticDigestDetectsFaceLineageRegion) {
  const auto baseline = semantic_two_component_result();
  ASSERT_EQ(-1, baseline.product().outputQuadLineage.front().region);
  auto first = baseline;
  first.product().outputQuadLineage.front().region = 0;
  auto second = baseline;
  second.product().outputQuadLineage.front().region = 1;
  const std::uint64_t firstHash =
      directional::bench::benchmark_output_semantic_hash(first);
  ASSERT_NE(0U, firstHash);
  EXPECT_NE(directional::bench::benchmark_output_semantic_hash(baseline),
            firstHash);
  EXPECT_NE(firstHash,
            directional::bench::benchmark_output_semantic_hash(second));
}


TEST(SurfaceCellTypedTransportAuthority,
     ValidHardRailRouteUsesTypedIdentity) {
  const auto &fixture = hard_rail_fixture();
  const int hardRail = first_edge_of_kind(fixture.network.phaseFront,
                                          SurfaceFrontBoundaryKind::HardRail);
  ASSERT_GE(hardRail, 0);
  const auto &edge =
      fixture.network.phaseFront.product().edges()[static_cast<std::size_t>(hardRail)];
  ASSERT_TRUE(route_is_all_interior(edge.route));

  const auto sourceIncidence = directional::geometry::
      surface_cell_tracing_detail::edge_faces(fixture.mesh.F);
  const auto sourceTransitions = directional::geometry::
      surface_cell_tracing_detail::edge_matching_indices(sourceIncidence);
  for (const auto &step : edge.route.steps()) {
    ASSERT_TRUE(step.interior().has_value());
    const auto expected = sourceTransitions.find(step.topology());
    ASSERT_NE(sourceTransitions.end(), expected);
    EXPECT_EQ(static_cast<std::size_t>(expected->second),
              step.interior()->index());
  }

  const auto result = materialize(fixture, fixture.network.phaseFront);
  ASSERT_TRUE(result.success) << result.failure;
  EXPECT_EQ(1, result.connectedComponents);
}

TEST(M6CP3, TerminalRailContactPathsUseTypedSourceStarA3) {
  const auto &fixture = nonconstant_hard_rail_fixture();
  const auto &front = fixture.network.phaseFront.product();
  ASSERT_TRUE(fixture.fieldTransportAtlas.has_value());
  const auto &atlas = *fixture.fieldTransportAtlas;
  const auto &topology = front.sourceTopologyRegions();
  // RA-84 endpoint classes: T is a chain terminal, R a strict interior chain
  // vertex, I an interior carrier point. T and R own an A2b source-star germ
  // around their vertex; I owns none.
  int terminalPaths = 0;
  int railVertexPaths = 0;
  int interiorEndpoints = 0;
  for (const auto &route : front.hardRailRouteCertificates()) {
    const auto found = front.hardRailTerminalContacts().find(route.rail);
    if (found == front.hardRailTerminalContacts().end()) continue;
    const auto chain = front.hardRailOpenChains().find(route.rail);
    ASSERT_NE(chain, front.hardRailOpenChains().end());
    ASSERT_EQ(route.junctions.size() + 1U, route.route.oriented_steps().size());
    for (const auto &endpoint : route.endpoints) {
      ASSERT_FALSE(endpoint.terminalVertex && endpoint.railVertex);
      if (!endpoint.terminalVertex && !endpoint.railVertex) {
        EXPECT_TRUE(endpoint.contactPaths[0].empty());
        EXPECT_TRUE(endpoint.contactPaths[1].empty());
        EXPECT_EQ(endpoint.terminalCarrier.firstFace, endpoint.firstAttachment);
        EXPECT_EQ(endpoint.terminalCarrier.secondFace, endpoint.secondAttachment);
        ++interiorEndpoints;
        continue;
      }
      const auto vertex = endpoint.terminalVertex ? *endpoint.terminalVertex
                                                  : *endpoint.railVertex;
      EXPECT_EQ(endpoint.terminalVertex.has_value(),
                vertex == found->second.endpoints[0] ||
                    vertex == found->second.endpoints[1]);
      if (endpoint.railVertex) {
        const auto &vertices = chain->second.vertices;
        const auto position = std::find(vertices.begin(), vertices.end(), vertex);
        EXPECT_TRUE(position != vertices.end() && position != vertices.begin() &&
                    position + 1 != vertices.end());
      }
      EXPECT_TRUE(endpoint.terminalCarrier.edge.first() == vertex ||
                  endpoint.terminalCarrier.edge.second() == vertex);
      for (std::size_t side = 0U; side < 2U; ++side) {
        auto at = side == 0U ? endpoint.firstAttachment : endpoint.secondAttachment;
        const auto &steps = endpoint.contactPaths[side];
        if (!steps.empty())
          ++(endpoint.terminalVertex ? terminalPaths : railVertexPaths);
        for (const auto &step : steps) {
          EXPECT_EQ(at, step.firstFace);
          EXPECT_TRUE(step.edge.first() == vertex || step.edge.second() == vertex);
          EXPECT_FALSE(front.hardFeatureEdges().contains(step.edge));
          const auto from = topology.row_for_topology(step.firstFace);
          const auto to = topology.row_for_topology(step.secondFace);
          ASSERT_TRUE(from.has_value());
          ASSERT_TRUE(to.has_value());
          const auto transport = atlas.transition_value(
              step.edge, from.value(), to.value());
          ASSERT_TRUE(transport.has_value());
          EXPECT_EQ(step.firstToSecond, transport->transport);
          at = step.secondFace;
        }
        EXPECT_EQ(at, side == 0U ? endpoint.terminalCarrier.firstFace
                                  : endpoint.terminalCarrier.secondFace);
      }
    }
  }
  EXPECT_GT(terminalPaths, 0) << "A2b must transport a nonrail germ at a T endpoint";
  EXPECT_GT(railVertexPaths, 0) << "A2b must transport a nonrail germ at an R endpoint";
  EXPECT_GT(interiorEndpoints, 0) << "the fixture must produce an I endpoint";
}

TEST(M6CP3, CheckedFactoryReconstructsProducedTerminalA2bStarUniqueness) {
  const auto &fixture = nonconstant_hard_rail_fixture();
  const auto &front = fixture.network.phaseFront.product();
  ASSERT_TRUE(fixture.fieldTransportAtlas.has_value());
  ASSERT_FALSE(front.hardRailTerminalContacts().empty());
  std::size_t realTerminalPaths = 0U;
  for (const auto &route : front.hardRailRouteCertificates())
    for (const auto &endpoint : route.endpoints)
      for (const auto &path : endpoint.contactPaths)
        realTerminalPaths += !path.empty();
  ASSERT_GT(realTerminalPaths, 0U) << "must exercise a real source-star path";

  // The checked factory independently enumerates every nonhard source-star
  // route and rejects ambiguity; not merely the chosen A4 path receipt.
  const auto checked = directional::geometry::SurfacePhaseFrontProduct::make(
      front.gridU(), front.gridV(), front.sourceTopologyRegions(),
      fixture.mesh.F, static_cast<std::size_t>(fixture.mesh.V.rows()),
      &*fixture.fieldTransportAtlas,
      front.isolationSeamTransportCertificates(), front.periodicHolonomies(),
      front.boundedDiskBoundaryPhases(), front.edges(), front.events(),
      front.cells(), front.conformityPlanReceipt(), front.hardFeatureEdges(),
      front.sourceFaceBranchRotations(), front.hardRailFieldTransitions(),
      front.hardRailRouteCertificates(), front.hardRailTerminalContacts(),
      front.hardRailClosedChains(), front.hardRailOpenChains());
  EXPECT_NE(nullptr, std::get_if<directional::geometry::SurfacePhaseFrontProduct>(
                         &checked));
}

// A4 authenticates source-star route and carrier A3, whereas A5 owns the
// relational lattice branch at each hard-rail endpoint occurrence. Mutate
// only a produced cell's endpoint gauge; keep every A2b/A3 input unchanged.
TEST(M6CP3, A5RejectsA4AcceptedHardRailEndpointBranchForgery) {
  const auto &fixture = hard_rail_fixture();
  const auto &front = fixture.network.phaseFront.product();
  const auto baseline =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, fixture.mesh.F, front);
  ASSERT_NE(nullptr,
            std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
                &baseline))
      << "a real hard-rail A4 product must first reach A5 successfully";

  PhaseFrontDraft draft = phase_front_draft(fixture);
  const auto rail = std::find_if(
      draft.edges.begin(), draft.edges.end(), [](const auto &edge) {
        return edge.boundaryKind == SurfaceFrontBoundaryKind::HardRail &&
               edge.oppositeEdge >= 0 && edge.filledSide >= 0 &&
               edge.filledSide < 4;
      });
  ASSERT_NE(rail, draft.edges.end())
      << "A5 regression requires a genuinely produced hard-rail relation";
  const auto cell = std::find_if(
      draft.cells.begin(), draft.cells.end(),
      [&](const auto &candidate) { return candidate.id == rail->filledCell; });
  ASSERT_NE(cell, draft.cells.end());
  const std::size_t corner = static_cast<std::size_t>(rail->filledSide);
  ASSERT_GE(cell->lattice[corner].branchRotation, 0);
  ASSERT_LT(cell->lattice[corner].branchRotation, 4);
  cell->lattice[corner].branchRotation =
      (cell->lattice[corner].branchRotation + 1) % 4;

  const auto rebuilt = construct_phase_front_product(std::move(draft));
  const auto *acceptedA4 =
      std::get_if<directional::geometry::SurfacePhaseFrontProduct>(&rebuilt);
  ASSERT_NE(acceptedA4, nullptr)
      << "cell-only lattice mutation must preserve checked A4 source/A3";
  const auto result =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, fixture.mesh.F, *acceptedA4);
  const auto *error =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplexError>(
          &result);
  ASSERT_NE(error, nullptr)
      << "A5 must reject a forged endpoint lattice branch";
  EXPECT_EQ(error->code,
            directional::pipeline::SurfaceOccurrenceComplexErrorCode::
                HardRailTransportMismatch);
}

// RA-50 R4-SID-01: a side-symmetric A2b certificate is not an
// independent owner of A4's filled-cell side. Check the external A4 trace
// attachment pin even when inverting the certificate preserves tau (0 or 2).
// Code + Build only: executing the oracle is deferred to the TB turn.
TEST(M6CP3, CheckedA4RejectsGlobalHardRailSideSwapWithSelfInverseTau) {
  const auto &fixture = hard_rail_fixture();
  const auto &front = fixture.network.phaseFront.product();
  ASSERT_TRUE(fixture.fieldTransportAtlas.has_value());
  auto routes = front.hardRailRouteCertificates();
  ASSERT_FALSE(routes.empty());

  bool foundSelfInversePair = false;
  for (auto &route : routes) {
    const bool suitable = std::all_of(
        route.endpoints.begin(), route.endpoints.end(), [](const auto &endpoint) {
          const auto tau = endpoint.attachmentTransport();
          return endpoint.firstAttachment != endpoint.secondAttachment &&
                 tau == tau.inverse();
        });
    if (!suitable) continue;
    foundSelfInversePair = true;
    for (auto &endpoint : route.endpoints) {
      const auto originalTau = endpoint.attachmentTransport();
      std::swap(endpoint.firstAttachment, endpoint.secondAttachment);
      std::swap(endpoint.contactPaths[0], endpoint.contactPaths[1]);
      std::swap(endpoint.terminalCarrier.firstFace,
                endpoint.terminalCarrier.secondFace);
      endpoint.terminalCarrier.firstToSecond =
          endpoint.terminalCarrier.firstToSecond.inverse();
      EXPECT_EQ(originalTau, endpoint.attachmentTransport())
          << "self-inverse transport must not accidentally detect the swap";
    }
    break;
  }
  ASSERT_TRUE(foundSelfInversePair)
      << "a real A4 hard rail with two source faces and tau=0/2 is required";

  const auto rebuilt = directional::geometry::SurfacePhaseFrontProduct::make(
      front.gridU(), front.gridV(), front.sourceTopologyRegions(),
      fixture.mesh.F, static_cast<std::size_t>(fixture.mesh.V.rows()),
      &*fixture.fieldTransportAtlas,
      front.isolationSeamTransportCertificates(), front.periodicHolonomies(),
      front.boundedDiskBoundaryPhases(), front.edges(), front.events(),
      front.cells(), front.conformityPlanReceipt(), front.hardFeatureEdges(),
      front.sourceFaceBranchRotations(), front.hardRailFieldTransitions(),
      routes, front.hardRailTerminalContacts(), front.hardRailClosedChains(), front.hardRailOpenChains());
  const auto *error =
      std::get_if<directional::geometry::SurfacePhaseFrontProductError>(&rebuilt);
  ASSERT_NE(error, nullptr)
      << "A4 must not accept a globally swapped side authority";
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontProductErrorCode::
                InvalidSourceAuthority,
            error->code);
}

// RA-50 R4-SID-01: A4 certifies the trace/carrier attachment, but A5
// independently binds the selected source face of the owned cell occurrence.
// A source-equivalent corner recharts without changing A4's route or tau;
// self-inverse tau cannot detect that side-identity mismatch by itself.
// Code + Build: the test is authored, not executed, in this turn.
TEST(M6CP3, A5RejectsSourceEquivalentHardRailSelectedFaceRechart) {
  const auto &fixture = hard_rail_fixture();
  const auto &front = fixture.network.phaseFront.product();
  const auto baseline = directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
      fixture.mesh.V, fixture.mesh.F, front);
  ASSERT_NE(nullptr,
            std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
                &baseline))
      << "the unmodified produced hard rail must first pass A5";

  PhaseFrontDraft draft = phase_front_draft(fixture);
  bool foundRechart = false;
  for (const auto &certificate : draft.hardRailRouteCertificates) {
    if (foundRechart) break;
    if (!std::all_of(certificate.endpoints.begin(),
                     certificate.endpoints.end(), [](const auto &endpoint) {
          const auto tau = endpoint.attachmentTransport();
          return endpoint.firstAttachment != endpoint.secondAttachment &&
                 tau == tau.inverse();
        })) {
      continue;
    }
    for (int side = 0; side < 2 && !foundRechart; ++side) {
      const int index = side == 0 ? certificate.firstFrontEdge
                                  : certificate.secondFrontEdge;
      ASSERT_GE(index, 0);
      ASSERT_LT(static_cast<std::size_t>(index), draft.edges.size());
      const auto &edge = draft.edges[static_cast<std::size_t>(index)];
      ASSERT_GE(edge.filledSide, 0);
      ASSERT_LT(edge.filledSide, 4);
      auto cell = std::find_if(draft.cells.begin(), draft.cells.end(),
                               [&](const auto &value) {
                                 return value.id == edge.filledCell;
                               });
      ASSERT_NE(cell, draft.cells.end());
      for (int endpoint = 0; endpoint < 2 && !foundRechart; ++endpoint) {
        // The reciprocal HardRail side traverses its endpoint pair backward.
        const std::size_t corner = static_cast<std::size_t>(
            (edge.filledSide + (side == 0 ? endpoint : 1 - endpoint)) % 4);
        auto &point = cell->corners[corner];
        const auto originalRow = directional::authority::SourceFaceId::from_index(
            point.face, static_cast<std::size_t>(fixture.mesh.F.rows()));
        if (!originalRow ||
            draft.sourceAuthority.region_for_row(originalRow.value()) !=
                cell->sourceTopologyRegion) {
          continue;
        }
        const auto &attachment = certificate.endpoints[endpoint];
        const auto &expectedFace = side == 0 ? attachment.firstAttachment
                                              : attachment.secondAttachment;
        if (draft.sourceAuthority.topology_for_row(originalRow.value()) != expectedFace)
          continue;
        for (const auto alternative :
             draft.sourceAuthority.rows_for_region(cell->sourceTopologyRegion)) {
          if (alternative == originalRow.value() ||
              draft.sourceAuthority.sheet_for_row(alternative) !=
                  draft.sourceAuthority.sheet_for_row(originalRow.value())) {
            continue;
          }
          Eigen::RowVector3d rebased = Eigen::RowVector3d::Zero();
          bool sourceEquivalent = true;
          int supportCorners = 0;
          for (int old = 0; old < 3; ++old) {
            const double weight = point.barycentric(old);
            if (weight == 0.0) continue;
            ++supportCorners;
            const int vertex = fixture.mesh.F(point.face, old);
            int newCorner = -1;
            for (int col = 0; col < 3; ++col) {
              if (fixture.mesh.F(static_cast<int>(alternative.index()), col) ==
                  vertex) {
                newCorner = col;
                break;
              }
            }
            if (newCorner < 0) {
              sourceEquivalent = false;
              break;
            }
            rebased(newCorner) = weight;
          }
          if (!sourceEquivalent || supportCorners == 0 || supportCorners > 2 ||
              rebased.sum() != point.barycentric.sum()) {
            continue;
          }
          point.face = static_cast<int>(alternative.index());
          point.barycentric = rebased;
          EXPECT_NE(draft.sourceAuthority.topology_for_row(alternative),
                    expectedFace);
          foundRechart = true;
          break;
        }
      }
    }
  }
  ASSERT_TRUE(foundRechart)
      << "requires an actual hard-rail endpoint corner on a shared source "
         "entity with a same-region, same-sheet alternate triangle";

  const auto checked = construct_phase_front_product(std::move(draft));
  const auto *acceptedA4 =
      std::get_if<directional::geometry::SurfacePhaseFrontProduct>(&checked);
  ASSERT_NE(acceptedA4, nullptr)
      << "source-equivalent cell-only recharts must preserve A4 authority";
  const auto result = directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
      fixture.mesh.V, fixture.mesh.F, *acceptedA4);
  const auto *error =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplexError>(&result);
  ASSERT_NE(error, nullptr)
      << "A5 must not accept a wrong occurrence selected-face side";
  EXPECT_EQ(directional::pipeline::SurfaceOccurrenceComplexErrorCode::
                HardRailRouteAuthorityInvalid,
            error->code);
}

TEST(M6CP3, CheckedFactoryRejectsForgedTerminalA2bSideGerm) {
  const auto &fixture = nonconstant_hard_rail_fixture();
  const auto &front = fixture.network.phaseFront.product();
  ASSERT_TRUE(fixture.fieldTransportAtlas.has_value());
  ASSERT_FALSE(front.hardRailTerminalContacts().empty());

  const auto checked_with_routes_and_contacts =
      [&](const auto &routes, const auto &contacts,
          const auto &hardEdges, const bool useAtlas = true) {
        return directional::geometry::SurfacePhaseFrontProduct::make(
            front.gridU(), front.gridV(), front.sourceTopologyRegions(),
            fixture.mesh.F, static_cast<std::size_t>(fixture.mesh.V.rows()),
            useAtlas ? &*fixture.fieldTransportAtlas : nullptr,
            front.isolationSeamTransportCertificates(), front.periodicHolonomies(),
            front.boundedDiskBoundaryPhases(), front.edges(), front.events(),
            front.cells(), front.conformityPlanReceipt(), hardEdges,
            front.sourceFaceBranchRotations(), front.hardRailFieldTransitions(),
            routes, contacts, front.hardRailClosedChains(), front.hardRailOpenChains());
      };
  const auto checked_with_routes = [&](const auto &routes) {
    return checked_with_routes_and_contacts(
        routes, front.hardRailTerminalContacts(), front.hardFeatureEdges());
  };
  auto original = front.hardRailRouteCertificates();
  const auto baseline = checked_with_routes(original);
  ASSERT_NE(nullptr, std::get_if<directional::geometry::SurfacePhaseFrontProduct>(
                         &baseline))
      << "independent checked factory must accept original A4 production";

  // Select a genuinely produced nonempty A2b side germ; never let this
  // regression pass vacuously on a direct attachment/carrier coincidence.
  std::optional<std::tuple<std::size_t, std::size_t, std::size_t>> selected;
  for (std::size_t route = 0U; route < original.size() && !selected; ++route)
    for (std::size_t endpoint = 0U; endpoint < 2U && !selected; ++endpoint)
      for (std::size_t side = 0U; side < 2U; ++side)
        if (!original[route].endpoints[endpoint].contactPaths[side].empty()) {
          selected = std::make_tuple(route, endpoint, side);
          break;
        }
  ASSERT_TRUE(selected.has_value())
      << "the source-star tamper oracle requires a real nonrail A2b step";
  const auto [route, endpoint, side] = *selected;
  const auto expected =
      directional::geometry::SurfacePhaseFrontProductErrorCode::InvalidSourceAuthority;
  using Detail = directional::geometry::SurfacePhaseFrontSourceAuthorityDetail;
  const auto missingAtlas = checked_with_routes_and_contacts(
      original, front.hardRailTerminalContacts(), front.hardFeatureEdges(), false);
  const auto *atlasError = std::get_if<
      directional::geometry::SurfacePhaseFrontProductError>(&missingAtlas);
  ASSERT_NE(nullptr, atlasError);
  EXPECT_EQ(expected, atlasError->code);
  EXPECT_EQ(Detail::AtlasSourceMismatch, atlasError->sourceAuthorityDetail);

  // The two vertices exist, but their nonadjacent pair is not a source edge.
  const auto first = directional::authority::SourceVertexId::from_index(
      0, static_cast<std::size_t>(fixture.mesh.V.rows()));
  const auto last = directional::authority::SourceVertexId::from_index(
      8, static_cast<std::size_t>(fixture.mesh.V.rows()));
  ASSERT_TRUE(first.has_value());
  ASSERT_TRUE(last.has_value());
  const auto absentEdge =
      directional::authority::SourceEdgeTopologyKey::make(first.value(), last.value());
  ASSERT_TRUE(absentEdge.has_value());
  auto withAbsentEdge = front.hardFeatureEdges();
  ASSERT_FALSE(withAbsentEdge.contains(absentEdge.value()));
  withAbsentEdge.insert(absentEdge.value());
  const auto missingIncidence = checked_with_routes_and_contacts(
      original, front.hardRailTerminalContacts(), withAbsentEdge);
  const auto *incidenceError = std::get_if<
      directional::geometry::SurfacePhaseFrontProductError>(&missingIncidence);
  ASSERT_NE(nullptr, incidenceError);
  EXPECT_EQ(expected, incidenceError->code);
  EXPECT_EQ(Detail::AbsentHardFeatureIncidence,
            incidenceError->sourceAuthorityDetail);

  ASSERT_TRUE(front.hardRailClosedChains().empty());
  auto noContacts = front.hardRailTerminalContacts();
  noContacts.clear();
  const auto missingContacts = checked_with_routes_and_contacts(
      original, noContacts, front.hardFeatureEdges());
  const auto *contactError = std::get_if<
      directional::geometry::SurfacePhaseFrontProductError>(&missingContacts);
  ASSERT_NE(nullptr, contactError);
  EXPECT_EQ(expected, contactError->code);
  EXPECT_EQ(Detail::MissingRailTerminalContact,
            contactError->sourceAuthorityDetail);

  // A4 must not accept the same source-bound A3 and unmodified germ after
  // the producer-owned open-rail terminal receipt is removed. The genuine
  // baseline above makes this a fail-closed contact-authority negative rather
  // than a test that merely starts with a broken fixture.
  auto missingContact = front.hardRailTerminalContacts();
  ASSERT_FALSE(missingContact.empty());
  missingContact.erase(missingContact.begin());
  expect_phase_front_product_error(
      checked_with_routes_and_contacts(original, missingContact, front.hardFeatureEdges()), expected);

  // Vertex 0 is an actual vertex in this 3x3 source mesh, but it is not an
  // endpoint of either hard-feature spoke (1,4) or (4,7). A foreign contact
  // must be rejected on source ownership, not inferred from a nearby trace
  // coordinate or accepted merely because its ID is within vertex extent.
  const auto unrelatedVertex = directional::authority::SourceVertexId::from_index(
      0, static_cast<std::size_t>(fixture.mesh.V.rows()));
  ASSERT_TRUE(unrelatedVertex.has_value());
  const auto hardEdges = front.hardFeatureEdges();
  ASSERT_TRUE(std::none_of(hardEdges.begin(), hardEdges.end(),
                           [&](const auto &edge) {
                             return edge.first() == unrelatedVertex.value() ||
                                    edge.second() == unrelatedVertex.value();
                           }));
  auto foreignContact = front.hardRailTerminalContacts();
  foreignContact.begin()->second.endpoints[0] = unrelatedVertex.value();
  expect_phase_front_product_error(
      checked_with_routes_and_contacts(original, foreignContact, front.hardFeatureEdges()), expected);

  // A required non-hard spoke promoted to a barrier is not a C1-valid
  // stimulus. On this 3x3 source each region's non-hard dual graph is a tree,
  // so the checked factory rejects the torn gauge span before any source-star
  // path check (RA-178).
  const auto blockedSpoke =
      original[route].endpoints[endpoint].contactPaths[side].front().edge;
  auto blockedHardEdges = front.hardFeatureEdges();
  ASSERT_FALSE(blockedHardEdges.contains(blockedSpoke));
  blockedHardEdges.insert(blockedSpoke);
  const auto tornResult = checked_with_routes_and_contacts(
      original, front.hardRailTerminalContacts(), blockedHardEdges);
  const auto *tornError = std::get_if<
      directional::geometry::SurfacePhaseFrontProductError>(&tornResult);
  ASSERT_NE(nullptr, tornError);
  EXPECT_EQ(expected, tornError->code);
  EXPECT_FALSE(tornError->sourceAuthorityDetail.has_value());
  EXPECT_EQ(0U, tornError->sourceAuthoritySite.rfind("gauge-pin-span;", 0))
      << describe_phase_front_product_error(*tornError);

  // Keep every hard edge, chain and contact intact; move one T-endpoint trace
  // attachment to the source face across the hard carrier at the same exact
  // terminal vertex. Only the A2b sector is wrong, and the non-hard star has
  // no path back to that side's carrier face.
  const auto &terminal = original[route].endpoints[endpoint];
  ASSERT_TRUE(terminal.terminalVertex.has_value())
      << "the wrong-sector oracle requires a produced T endpoint";
  const auto across = side == 0U ? terminal.terminalCarrier.secondFace
                                 : terminal.terminalCarrier.firstFace;
  const auto acrossRow = front.sourceTopologyRegions().row_for_topology(across);
  ASSERT_TRUE(acrossRow.has_value());
  const int acrossFace = static_cast<int>(acrossRow->index());
  int corner = -1;
  for (int i = 0; i < 3; ++i)
    if (fixture.mesh.F(acrossFace, i) ==
        static_cast<int>(terminal.terminalVertex->index()))
      corner = i;
  ASSERT_GE(corner, 0);
  auto wrongSectorEdges = front.edges();
  auto &traceEdge = wrongSectorEdges[static_cast<std::size_t>(
      side == 0U ? original[route].firstFrontEdge
                 : original[route].secondFrontEdge)];
  auto &attachment = endpoint == side ? traceEdge.from : traceEdge.to;
  attachment.face = acrossFace;
  attachment.barycentric = Eigen::RowVector3d::Zero();
  attachment.barycentric[corner] = 1.0;
  auto wrongSector = original;
  auto &moved = wrongSector[route].endpoints[endpoint];
  (side == 0U ? moved.firstAttachment : moved.secondAttachment) = across;
  const auto unreachableResult =
      directional::geometry::SurfacePhaseFrontProduct::make(
          front.gridU(), front.gridV(), front.sourceTopologyRegions(),
          fixture.mesh.F, static_cast<std::size_t>(fixture.mesh.V.rows()),
          &*fixture.fieldTransportAtlas,
          front.isolationSeamTransportCertificates(), front.periodicHolonomies(),
          front.boundedDiskBoundaryPhases(), wrongSectorEdges, front.events(),
          front.cells(), front.conformityPlanReceipt(), front.hardFeatureEdges(),
          front.sourceFaceBranchRotations(), front.hardRailFieldTransitions(),
          wrongSector, front.hardRailTerminalContacts(),
          front.hardRailClosedChains(), front.hardRailOpenChains());
  const auto *unreachableError = std::get_if<
      directional::geometry::SurfacePhaseFrontProductError>(&unreachableResult);
  ASSERT_NE(nullptr, unreachableError);
  EXPECT_EQ(expected, unreachableError->code);
  EXPECT_EQ(0U, unreachableError->sourceAuthoritySite.rfind("endpoint-a3-path;", 0))
      << describe_phase_front_product_error(*unreachableError);
  ASSERT_TRUE(unreachableError->sourceAuthorityDetail.has_value());
  EXPECT_EQ(directional::geometry::SurfacePhaseFrontSourceAuthorityDetail::
                MissingTerminalA3Path,
            *unreachableError->sourceAuthorityDetail);

  // A false 'direct' germ omits an independently required source-star step.
  auto omitted = original;
  omitted[route].endpoints[endpoint].contactPaths[side].clear();
  expect_phase_front_product_error(checked_with_routes(omitted), expected);

  // A forged transported germ must fail independent A3 authentication even
  // when the typed source-edge path and all other factory inputs are intact.
  auto forged = original;
  auto &step = forged[route].endpoints[endpoint].contactPaths[side].front();
  step.firstToSecond = compose(
      directional::authority::QuarterTurn::from_integer(1),
      step.firstToSecond);
  expect_phase_front_product_error(checked_with_routes(forged), expected);
}

TEST(SurfaceCellTypedTransportAuthority,
     ValidPeriodicCutRouteUsesTypedIdentity) {
  const auto &fixture = cylinder_fixture();
  const int periodic = first_edge_of_kind(fixture.network.phaseFront,
                                          SurfaceFrontBoundaryKind::PeriodicCut);
  ASSERT_GE(periodic, 0);
  const auto &edge =
      fixture.network.phaseFront.product().edges()[static_cast<std::size_t>(periodic)];
  ASSERT_TRUE(route_is_all_interior(edge.route));
  ASSERT_TRUE(edge.periodicRelation.has_value());
  const auto owner = std::find_if(
      fixture.network.phaseFront.product().periodicHolonomies().begin(),
      fixture.network.phaseFront.product().periodicHolonomies().end(),
      [&](const auto &relation) {
        return relation.id() == *edge.periodicRelation;
      });
  ASSERT_NE(fixture.network.phaseFront.product().periodicHolonomies().end(),
            owner);
  EXPECT_EQ(edge.sourceTopologyRegion, owner->sourceTopologyRegion());

  const auto result = materialize(fixture, fixture.network.phaseFront);
  ASSERT_TRUE(result.success) << result.failure;
  EXPECT_EQ(fixture.network.phaseFront.product().periodicHolonomies().size(),
            result.consumedPeriodicHolonomies);
}

TEST(SurfaceCellTypedTransportAuthority,
     MissingInteriorTransitionIsRejectedByTypedFactory) {
  constexpr std::size_t vertexExtent = 9U;
  const auto first = directional::authority::SourceVertexId::from_index(
      1, vertexExtent);
  const auto second = directional::authority::SourceVertexId::from_index(
      4, vertexExtent);
  ASSERT_TRUE(first);
  ASSERT_TRUE(second);
  const auto topology = directional::authority::SourceEdgeTopologyKey::make(
      first.value(), second.value());
  ASSERT_TRUE(topology);
  const auto invalid = directional::authority::TransitionStep::interior(
      topology.value(), std::nullopt,
      directional::authority::GridAutomorphism::identity(),
      directional::authority::Orientation::Forward);
  ASSERT_FALSE(invalid);
  EXPECT_EQ(directional::authority::DomainErrorCode::MissingInteriorTransition,
            invalid.error().code);
}

TEST(SurfaceCellTransitionQuotient,
     MaterializedCompletionHashIgnoresRawProjectionLabels) {
  const auto &fixture = split_isolation_fixture();
  const auto materialized = materialize(fixture, fixture.network.phaseFront);
  ASSERT_TRUE(materialized.success) << materialized.failure;

  auto tampered = materialized.mesh;
  for (auto &point : tampered.vertexProvenance) {
    point.component = 401;
    point.sheet = 402;
  }
  for (auto &lineage : tampered.vertexLineage) {
    lineage.sourcePoint.component = 403;
    lineage.sourcePoint.sheet = 404;
    lineage.featureInterval.start.component = 405;
    lineage.featureInterval.start.sheet = 406;
    lineage.featureInterval.end.component = 407;
    lineage.featureInterval.end.sheet = 408;
  }

  EXPECT_EQ(directional::pipeline::hash_completion(materialized.mesh),
            directional::pipeline::hash_completion(tampered));
}


TEST(SurfaceCellTransitionQuotient,
     ComponentTypedAuthorityDomainComesFromPublishedSourceAuthority) {
  const auto &fixture = split_isolation_fixture();
  const auto components = directional::geometry::compact_face_components(
      fixture.mesh.V, fixture.mesh.F, nullptr);
  ASSERT_EQ(1U, components.size());
  const auto &sourceAuthority =
      fixture.network.phaseFront.product().sourceTopologyRegions();

  const auto domain = directional::pipeline::
      make_component_typed_authority_remap_domain(
          components.front(), sourceAuthority,
          directional::geometry::empty_hard_feature_edges(), 7U, 11U, 13U);
  ASSERT_TRUE(domain.has_value());
  EXPECT_TRUE(domain->complete());
  EXPECT_EQ(7U + sourceAuthority.regions().size(),
            domain->nextTopologyRegion);
  EXPECT_GT(domain->nextIsolationSheet, 11U);
  EXPECT_GT(domain->nextFieldChart, 13U);
  ASSERT_EQ(static_cast<std::size_t>(fixture.mesh.F.rows()),
            domain->localChartsByFace.size());

  const auto materialized = materialize(fixture, fixture.network.phaseFront);
  ASSERT_TRUE(materialized.success) << materialized.failure;
  ASSERT_FALSE(materialized.mesh.vertexLineage.empty());
  auto lineage = materialized.mesh.vertexLineage.front();
  ASSERT_TRUE(directional::pipeline::remap_component_typed_lineage_authority(
      lineage, components.front(),
      static_cast<std::size_t>(fixture.mesh.V.rows()),
      static_cast<std::size_t>(fixture.mesh.F.rows()), domain.value()));
  for (const auto region : lineage.sourceTopologyRegions) {
    EXPECT_TRUE(std::any_of(
        domain->topologyRegions.begin(), domain->topologyRegions.end(),
        [&](const auto &entry) { return entry.second == region; }));
  }
  for (const auto sheet : lineage.sourceIsolationSheets) {
    EXPECT_TRUE(std::any_of(
        domain->isolationSheets.begin(), domain->isolationSheets.end(),
        [&](const auto &entry) { return entry.second == sheet; }));
  }
  for (const auto &chart : lineage.sourceCharts) {
    EXPECT_TRUE(std::any_of(
        domain->fieldCharts.begin(), domain->fieldCharts.end(),
        [&](const auto &entry) { return entry.second == chart.chart; }));
  }
}

TEST(SurfaceCellTransitionQuotient,
     ComponentTypedAuthorityRemapRejectsUnownedLocalIdsAndSupport) {
  const auto &fixture = split_isolation_fixture();
  const auto components = directional::geometry::compact_face_components(
      fixture.mesh.V, fixture.mesh.F, nullptr);
  ASSERT_EQ(1U, components.size());
  const auto &sourceAuthority =
      fixture.network.phaseFront.product().sourceTopologyRegions();
  const auto domain = directional::pipeline::
      make_component_typed_authority_remap_domain(
          components.front(), sourceAuthority,
          directional::geometry::empty_hard_feature_edges(), 3U, 5U, 7U);
  ASSERT_TRUE(domain.has_value());

  directional::geometry::PureQuadVertexLineage baseline;
  baseline.sourceTopologyRegions = {domain->localRegionsByFace.front()};
  baseline.sourceIsolationSheets = {domain->localSheetsByFace.front()};
  baseline.sourceCharts = {domain->localChartsByFace.front()};
  baseline.sourceSupport =
      directional::authority::SourceFaceInteriorSupport{
          domain->localChartsByFace.front().face};

  auto valid = baseline;
  EXPECT_TRUE(directional::pipeline::remap_component_typed_lineage_authority(
      valid, components.front(),
      static_cast<std::size_t>(fixture.mesh.V.rows()),
      static_cast<std::size_t>(fixture.mesh.F.rows()), domain.value()));

  auto unownedRegion = baseline;
  const auto sparseRegion = directional::authority::TopologyRegionId::from_index(
      99, 128);
  ASSERT_TRUE(sparseRegion);
  unownedRegion.sourceTopologyRegions = {sparseRegion.value()};
  EXPECT_FALSE(directional::pipeline::remap_component_typed_lineage_authority(
      unownedRegion, components.front(),
      static_cast<std::size_t>(fixture.mesh.V.rows()),
      static_cast<std::size_t>(fixture.mesh.F.rows()), domain.value()));

  auto unownedSheet = baseline;
  const auto sparseSheet = directional::authority::IsolationSheetId::from_index(
      99, 128);
  ASSERT_TRUE(sparseSheet);
  unownedSheet.sourceIsolationSheets = {sparseSheet.value()};
  EXPECT_FALSE(directional::pipeline::remap_component_typed_lineage_authority(
      unownedSheet, components.front(),
      static_cast<std::size_t>(fixture.mesh.V.rows()),
      static_cast<std::size_t>(fixture.mesh.F.rows()), domain.value()));

  auto wrongChart = baseline;
  const auto sparseChart = directional::authority::FieldChartId::from_index(
      99, 128);
  ASSERT_TRUE(sparseChart);
  wrongChart.sourceCharts = {directional::geometry::SourceProjectionChart(
      sparseChart.value(), domain->localChartsByFace.front().face)};
  EXPECT_FALSE(directional::pipeline::remap_component_typed_lineage_authority(
      wrongChart, components.front(),
      static_cast<std::size_t>(fixture.mesh.V.rows()),
      static_cast<std::size_t>(fixture.mesh.F.rows()), domain.value()));

  if (domain->localChartsByFace.size() > 1U) {
    auto wrongFaceSupport = baseline;
    wrongFaceSupport.sourceSupport =
        directional::authority::SourceFaceInteriorSupport{
            domain->localChartsByFace[1].face};
    EXPECT_FALSE(
        directional::pipeline::remap_component_typed_lineage_authority(
            wrongFaceSupport, components.front(),
            static_cast<std::size_t>(fixture.mesh.V.rows()),
            static_cast<std::size_t>(fixture.mesh.F.rows()), domain.value()));
  }

  auto incomplete = baseline;
  incomplete.sourceSupport.reset();
  EXPECT_FALSE(directional::pipeline::remap_component_typed_lineage_authority(
      incomplete, components.front(),
      static_cast<std::size_t>(fixture.mesh.V.rows()),
      static_cast<std::size_t>(fixture.mesh.F.rows()), domain.value()));
}

TEST(SurfaceCellTransitionQuotient,
     ComponentTypedAuthorityRemapRequiresCapturedHardFeatureChartDomain) {
  Eigen::MatrixXd vertices(9, 3);
  int vertex = 0;
  for (int y = 0; y < 3; ++y) {
    for (int x = 0; x < 3; ++x) {
      vertices.row(vertex++) << static_cast<double>(x),
          static_cast<double>(y), 0.0;
    }
  }
  Eigen::MatrixXi faces(8, 3);
  int face = 0;
  for (int y = 0; y < 2; ++y) {
    for (int x = 0; x < 2; ++x) {
      const int lowerLeft = y * 3 + x;
      const int lowerRight = lowerLeft + 1;
      const int upperLeft = lowerLeft + 3;
      const int upperRight = upperLeft + 1;
      faces.row(face++) << lowerLeft, lowerRight, upperRight;
      faces.row(face++) << lowerLeft, upperRight, upperLeft;
    }
  }
  directional::TriMesh mesh;
  mesh.set_mesh(vertices, faces);
  const auto components = directional::geometry::compact_face_components(
      mesh.V, mesh.F, nullptr);
  ASSERT_EQ(1U, components.size());
  const auto &component = components.front();
  ASSERT_EQ(9U, component.originalVertices.size());

  std::array<int, 9> localVertexByOriginal;
  localVertexByOriginal.fill(-1);
  for (std::size_t localVertex = 0;
       localVertex < component.originalVertices.size(); ++localVertex) {
    const int originalVertex = component.originalVertices[localVertex];
    ASSERT_GE(originalVertex, 0);
    ASSERT_LT(originalVertex, static_cast<int>(localVertexByOriginal.size()));
    localVertexByOriginal[static_cast<std::size_t>(originalVertex)] =
        static_cast<int>(localVertex);
  }
  ASSERT_GE(localVertexByOriginal[1], 0);
  ASSERT_GE(localVertexByOriginal[4], 0);
  ASSERT_GE(localVertexByOriginal[7], 0);

  const std::set<directional::authority::SourceEdgeTopologyKey> localHardFeatureEdges = {
      test_source_edge_topology(
          localVertexByOriginal[1], localVertexByOriginal[4],
          component.originalVertices.size()),
      test_source_edge_topology(
          localVertexByOriginal[4], localVertexByOriginal[7],
          component.originalVertices.size()),
  };
  ASSERT_EQ(2U, localHardFeatureEdges.size());

  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents.assign(
      static_cast<std::size_t>(component.faces.rows()), 0);
  options.sourceFaceSheets.assign(
      static_cast<std::size_t>(component.faces.rows()), 0);
  options.hardFeatureEdges = localHardFeatureEdges;
  const auto sourceAuthority = directional::geometry::
      surface_cell_tracing_detail::build_source_topology_regions(component.faces, options);
  ASSERT_TRUE(sourceAuthority.has_value());
  ASSERT_TRUE(sourceAuthority->matches_source_faces(component.faces, component.originalVertices.size()))
      << "direct remap witness authority must match compact component topology";
  ASSERT_EQ(2U, sourceAuthority->regions().size())
      << "direct remap witness requires two HardRail-separated topology regions";
  std::set<directional::authority::IsolationSheetId> sourceSheetIds;
  for (const auto &region : sourceAuthority->regions()) {
    for (const auto &ownedFace : region.faces()) {
      sourceSheetIds.insert(ownedFace.sheet);
    }
  }
  ASSERT_EQ(1U, sourceSheetIds.size())
      << "direct remap witness requires exactly one isolation sheet";

  const auto hardAwareDomain = directional::pipeline::
      make_component_typed_authority_remap_domain(
          component, sourceAuthority.value(), localHardFeatureEdges,
          3U, 5U, 7U);
  const auto barrierlessDomain = directional::pipeline::
      make_component_typed_authority_remap_domain(
          component, sourceAuthority.value(),
          directional::geometry::empty_hard_feature_edges(),
          3U, 5U, 7U);
  ASSERT_TRUE(hardAwareDomain.has_value());
  ASSERT_TRUE(barrierlessDomain.has_value());

  std::size_t witnessFace = hardAwareDomain->localChartsByFace.size();
  for (std::size_t sourceFace = 0;
       sourceFace < hardAwareDomain->localChartsByFace.size();
       ++sourceFace) {
    if (hardAwareDomain->localChartsByFace[sourceFace] !=
        barrierlessDomain->localChartsByFace[sourceFace]) {
      witnessFace = sourceFace;
      break;
    }
  }
  ASSERT_LT(witnessFace, hardAwareDomain->localChartsByFace.size())
      << "direct HardRail source authority must expose barrier-sensitive canonical charts";

  directional::geometry::PureQuadVertexLineage lineage;
  lineage.sourceTopologyRegions = {
      hardAwareDomain->localRegionsByFace[witnessFace]};
  lineage.sourceIsolationSheets = {
      hardAwareDomain->localSheetsByFace[witnessFace]};
  lineage.sourceCharts = {
      hardAwareDomain->localChartsByFace[witnessFace]};
  lineage.sourceSupport =
      directional::authority::SourceFaceInteriorSupport{
          hardAwareDomain->localChartsByFace[witnessFace].face};

  auto valid = lineage;
  EXPECT_TRUE(directional::pipeline::remap_component_typed_lineage_authority(
      valid, component,
      static_cast<std::size_t>(mesh.V.rows()),
      static_cast<std::size_t>(mesh.F.rows()), hardAwareDomain.value()));

  auto barrierless = lineage;
  EXPECT_FALSE(directional::pipeline::remap_component_typed_lineage_authority(
      barrierless, component,
      static_cast<std::size_t>(mesh.V.rows()),
      static_cast<std::size_t>(mesh.F.rows()), barrierlessDomain.value()));
}

TEST(SurfaceCellTypedTransportAuthority,
     OutOfDomainSourceVertexIsRejectedAtIngress) {
  constexpr std::size_t vertexExtent = 9U;
  const auto invalid = directional::authority::SourceVertexId::from_index(
      static_cast<std::int64_t>(vertexExtent), vertexExtent);
  ASSERT_FALSE(invalid);
  EXPECT_EQ(directional::authority::DomainErrorCode::IndexOutOfRange,
            invalid.error().code);
}

TEST(SurfaceCellTypedTransportAuthority,
     RouteTopologyTransitionMismatchFailsClosed) {
  const auto &fixture = hard_rail_fixture();
  PhaseFrontDraft tampered = phase_front_draft(fixture);
  const int hardRail =
      first_edge_of_kind(tampered, SurfaceFrontBoundaryKind::HardRail);
  ASSERT_GE(hardRail, 0);
  auto &edge = tampered.edges[static_cast<std::size_t>(hardRail)];
  ASSERT_TRUE(route_is_all_interior(edge.route));

  const auto sourceIncidence = directional::geometry::
      surface_cell_tracing_detail::edge_faces(fixture.mesh.F);
  const auto sourceTransitions = directional::geometry::
      surface_cell_tracing_detail::edge_matching_indices(sourceIncidence);
  const int current = static_cast<int>(edge.route.steps().front().interior()->index());
  int alternate = -1;
  for (const auto &[topology, compact] : sourceTransitions) {
    (void)topology;
    if (compact != current) {
      alternate = compact;
      break;
    }
  }
  ASSERT_GE(alternate, 0)
      << "hard-rail fixture must expose two valid compact transitions";
  const auto alternateId = directional::authority::InteriorTransitionId::from_index(
      alternate, sourceTransitions.size());
  ASSERT_TRUE(alternateId);
  std::vector<directional::authority::TransitionStep> steps(
      edge.route.steps().begin(), edge.route.steps().end());
  const auto replacement = directional::authority::TransitionStep::interior(
      steps.front().topology(), alternateId.value(), steps.front().transport(),
      steps.front().orientation());
  ASSERT_TRUE(replacement);
  steps.front() = replacement.value();
  edge.route = directional::authority::CanonicalRoute::from_observed_steps(
      std::move(steps));

  const auto result = materialize(fixture, tampered);
  EXPECT_FALSE(result.success);
  EXPECT_EQ("InvalidHardRailAuthority", result.failure);
}

TEST(SurfaceCellTypedTransportAuthority,
     DuplicateSemanticRouteTopologyFailsClosed) {
  const auto &fixture = hard_rail_fixture();
  PhaseFrontDraft tampered = phase_front_draft(fixture);
  const int hardRail =
      first_edge_of_kind(tampered, SurfaceFrontBoundaryKind::HardRail);
  ASSERT_GE(hardRail, 0);
  auto &edge = tampered.edges[static_cast<std::size_t>(hardRail)];
  ASSERT_TRUE(route_is_all_interior(edge.route));
  std::vector<directional::authority::TransitionStep> steps(
      edge.route.steps().begin(), edge.route.steps().end());
  steps.push_back(steps.front());
  edge.route = directional::authority::CanonicalRoute::from_observed_steps(
      std::move(steps));

  const auto result = materialize(fixture, tampered);
  EXPECT_FALSE(result.success);
  EXPECT_EQ("InvalidHardRailAuthority", result.failure);
}


bool same_materializer_state(
    const directional::geometry::LocalLatticeState &left,
    const directional::geometry::LocalLatticeState &right) {
  const auto &[leftPhase, leftCoordinate, leftBranch, leftScale, leftChart] = left;
  const auto &[rightPhase, rightCoordinate, rightBranch, rightScale, rightChart] = right;
  return leftCoordinate == rightCoordinate && leftBranch == rightBranch &&
         leftScale == rightScale && leftChart == rightChart &&
         (leftPhase - rightPhase).norm() <= 1.0e-12;
}

bool action_has_nonzero_turn(
    const directional::authority::GridAutomorphism &action) {
  const auto [turn, shift] = action;
  (void)shift;
  return turn != decltype(turn){};
}

directional::authority::GridAutomorphism action_with_nonzero_turn(
    const directional::authority::GridAutomorphism &action) {
  auto [turn, shift] = action;
  turn = decltype(turn)::from_integer(1);
  return {turn, shift};
}

int action_turn_step(const directional::authority::GridAutomorphism &action) {
  const auto origin = action.checked_apply({0, 0}).value();
  const auto basis =
      directional::authority::checked_subtract(action.checked_apply({1, 0}).value(),
                                               origin)
          .value();
  if (basis == directional::authority::LatticeTranslation{1, 0}) return 0;
  if (basis == directional::authority::LatticeTranslation{0, 1}) return 1;
  if (basis == directional::authority::LatticeTranslation{-1, 0}) return 2;
  if (basis == directional::authority::LatticeTranslation{0, -1}) return 3;
  throw std::runtime_error("Invalid direct materializer action basis.");
}

directional::geometry::LocalLatticeState apply_materializer_action(
    const directional::geometry::LocalLatticeState &source,
    const directional::geometry::LocalLatticeState &targetTemplate,
    const directional::authority::GridAutomorphism &action) {
  const auto &[sourcePhase, sourceCoordinate, sourceBranch, sourceScale,
               sourceChart] = source;
  const auto &[targetPhase, targetCoordinate, targetBranch, targetScale,
               targetChart] = targetTemplate;
  (void)sourcePhase;
  (void)sourceChart;
  (void)targetCoordinate;
  (void)targetBranch;
  if (sourceScale != targetScale) {
    throw std::runtime_error("Direct materializer scale precondition failed.");
  }
  int branch = sourceBranch + action_turn_step(action);
  while (branch >= 4) branch -= 4;
  while (branch < 0) branch += 4;
  return {targetPhase, action.checked_apply(sourceCoordinate).value(), branch, targetScale,
          targetChart};
}

struct MaterializerStateReplacement {
  directional::geometry::LocalLatticeState before;
  directional::geometry::LocalLatticeState after;
};

void add_materializer_replacement(
    std::vector<MaterializerStateReplacement> &replacements,
    const directional::geometry::LocalLatticeState &before,
    const directional::geometry::LocalLatticeState &after) {
  for (const auto &replacement : replacements) {
    if (!same_materializer_state(replacement.before, before)) continue;
    if (!same_materializer_state(replacement.after, after)) {
      throw std::runtime_error("Conflicting direct materializer state map.");
    }
    return;
  }
  replacements.push_back({before, after});
}

int apply_materializer_replacements(
    directional::geometry::LocalLatticeState &state,
    const std::vector<MaterializerStateReplacement> &replacements) {
  for (const auto &replacement : replacements) {
    if (!same_materializer_state(state, replacement.before)) continue;
    state = replacement.after;
    return 1;
  }
  return 0;
}

PhaseFrontDraft direct_full_periodic_materializer_draft() {
  PhaseFrontDraft draft =
      phase_front_draft(direct_materializer_base_fixture());
  std::vector<MaterializerStateReplacement> replacements;
  bool transformed = false;

  for (auto &relation : draft.periodicHolonomies) {
    const auto baselineAction = relation.action();
    const auto [turn, shift] = baselineAction;
    if (turn != decltype(turn){} || (shift.x == 0 && shift.y == 0)) continue;

    const auto action = action_with_nonzero_turn(baselineAction);
    bool paired = false;
    for (int edgeIndex = 0; edgeIndex < static_cast<int>(draft.edges.size());
         ++edgeIndex) {
      const auto &first = draft.edges[static_cast<std::size_t>(edgeIndex)];
      if (first.boundaryKind != SurfaceFrontBoundaryKind::PeriodicCut ||
          !first.periodicRelation.has_value() ||
          first.periodicRelation.value() != relation.id() ||
          first.oppositeEdge <= edgeIndex) {
        continue;
      }
      if (first.oppositeEdge < 0 ||
          first.oppositeEdge >= static_cast<int>(draft.edges.size())) {
        throw std::runtime_error("Invalid direct materializer opposite edge.");
      }
      const auto &second =
          draft.edges[static_cast<std::size_t>(first.oppositeEdge)];
      if (second.oppositeEdge != edgeIndex ||
          second.boundaryKind != SurfaceFrontBoundaryKind::PeriodicCut ||
          second.periodicRelation != first.periodicRelation) {
        throw std::runtime_error("Invalid direct materializer pair authority.");
      }
      add_materializer_replacement(
          replacements, second.fromLattice,
          apply_materializer_action(first.toLattice, second.fromLattice, action));
      add_materializer_replacement(
          replacements, second.toLattice,
          apply_materializer_action(first.fromLattice, second.toLattice, action));
      paired = true;
    }
    if (!paired) {
      throw std::runtime_error("Direct materializer relation has no owned pair.");
    }

    auto rebuilt = directional::geometry::SurfacePeriodicHolonomy::make(
        relation.sourceTopologyRegion(), action, relation.route(),
        relation.cutRoute());
    auto *value =
        std::get_if<directional::geometry::SurfacePeriodicHolonomy>(&rebuilt);
    if (value == nullptr) {
      throw std::runtime_error("Direct materializer relation factory rejected.");
    }
    relation = std::move(*value);
    transformed = true;
    break;
  }

  if (!transformed || replacements.empty()) {
    throw std::runtime_error("No direct materializer transform candidate.");
  }

  int rewritten = 0;
  for (auto &cell : draft.cells) {
    for (auto &state : cell.lattice) {
      rewritten += apply_materializer_replacements(state, replacements);
    }
  }
  for (auto &edge : draft.edges) {
    rewritten += apply_materializer_replacements(edge.fromLattice, replacements);
    rewritten += apply_materializer_replacements(edge.toLattice, replacements);
  }
  if (rewritten == 0) {
    throw std::runtime_error("Direct materializer state map was unreachable.");
  }

  auto construction = construct_phase_front_product(std::move(draft));
  auto *product = std::get_if<directional::geometry::SurfacePhaseFrontProduct>(
      &construction);
  if (product == nullptr) {
    throw std::runtime_error("Direct materializer authority factory rejected.");
  }
  PhaseFrontDraft result = phase_front_draft(*product);
  const auto &fixture = direct_materializer_base_fixture();
  result.sourceFaces = fixture.mesh.F;
  result.sourceVertexCount = static_cast<std::size_t>(fixture.mesh.V.rows());
  result.sourceAtlas = fixture.fieldTransportAtlas;
  return result;
}


TEST(M6CP1, A7CrossSheetBindingRequiresConnectingIsolationTransition) {
  const auto &fixture = split_isolation_fixture();
  auto a5Construction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, fixture.mesh.F,
          fixture.network.phaseFront.product());
  const auto *a5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &a5Construction);
  ASSERT_NE(a5, nullptr);
  auto a6Construction =
      directional::pipeline::SurfaceQuotientProducer::produce(*a5);
  const auto *a6 =
      std::get_if<directional::pipeline::SurfaceQuotientProduct>(
          &a6Construction);
  ASSERT_NE(a6, nullptr);

  auto baseline =
      directional::pipeline::SourceAttachedGeometryProducer::produce(
          fixture.mesh.V, fixture.mesh.F, *a5, *a6);
  ASSERT_NE(std::get_if<directional::pipeline::SourceAttachedGeometryProduct>(
                &baseline),
            nullptr);

  auto cells = a5->cells();
  auto occurrences = a5->occurrences();
  auto relations = a5->owned_relations();
  const auto bridge = std::find_if(
      occurrences.begin(), occurrences.end(), [](const auto &occurrence) {
        return occurrence.cornerWedgeSheets.size() > 1U;
      });
  ASSERT_NE(bridge, occurrences.end())
      << "split-isolation witness must contain a bridge occurrence";
  ASSERT_FALSE(bridge->cornerWedgeIsolation.empty());

  const auto unrelatedFirst = test_isolation_sheet_id(99);
  const auto unrelatedSecond = test_isolation_sheet_id(100);
  ASSERT_NE(unrelatedFirst, unrelatedSecond);
  for (auto &transition : bridge->cornerWedgeIsolation) {
    transition.fromSheet = unrelatedFirst;
    transition.toSheet = unrelatedSecond;
  }

  auto tampered = directional::pipeline::SurfaceOccurrenceComplexProducer::
      publish_records_for_validation(std::move(cells), std::move(occurrences),
                                     std::move(relations));
  const auto *tamperedA5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(&tampered);
  ASSERT_NE(tamperedA5, nullptr);
  auto tamperedA6Construction =
      directional::pipeline::SurfaceQuotientProducer::produce(*tamperedA5);
  const auto *tamperedA6 =
      std::get_if<directional::pipeline::SurfaceQuotientProduct>(
          &tamperedA6Construction);
  ASSERT_NE(tamperedA6, nullptr);

  auto rejected =
      directional::pipeline::SourceAttachedGeometryProducer::produce(
          fixture.mesh.V, fixture.mesh.F, *tamperedA5, *tamperedA6);
  const auto *failure =
      std::get_if<directional::pipeline::GeometryEmbeddingFailure>(&rejected);
  ASSERT_NE(failure, nullptr);
  EXPECT_EQ(failure->code,
            directional::pipeline::GeometryEmbeddingFailureCode::
                UncertifiedCrossSheetBinding);
  EXPECT_EQ(failure->site, "cross-sheet:wedge");
}


struct M6CP2VerificationFixture {
  const PhaseFrontFixture *fixture = nullptr;
  directional::pipeline::SurfaceOccurrenceVerificationRecords a5;
  directional::pipeline::SurfaceQuotientVerificationRecords a6;
  directional::pipeline::SourceAttachedGeometryVerificationRecords a7;
};

M6CP2VerificationFixture make_m6cp2_verification_fixture(
    const PhaseFrontFixture &fixture) {
  auto a5Construction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, fixture.mesh.F, fixture.network.phaseFront.product());
  const auto *a5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &a5Construction);
  if (a5 == nullptr) throw std::runtime_error("M6 CP2 A5 fixture failed.");
  auto a6Construction =
      directional::pipeline::SurfaceQuotientProducer::produce(*a5);
  const auto *a6 =
      std::get_if<directional::pipeline::SurfaceQuotientProduct>(
          &a6Construction);
  if (a6 == nullptr) throw std::runtime_error("M6 CP2 A6 fixture failed.");
  auto a7Construction =
      directional::pipeline::SourceAttachedGeometryProducer::produce(
          fixture.mesh.V, fixture.mesh.F, *a5, *a6);
  const auto *a7 =
      std::get_if<directional::pipeline::SourceAttachedGeometryProduct>(
          &a7Construction);
  if (a7 == nullptr) throw std::runtime_error("M6 CP2 A7 fixture failed.");
  return {&fixture, a5->verification_records(), a6->verification_records(),
          a7->verification_records()};
}

directional::pipeline::VerificationReport verify_m6cp2_records(
    const M6CP2VerificationFixture &records) {
  return directional::pipeline::SurfaceProductVerifier::verify_records(
      records.fixture->mesh.V, records.fixture->mesh.F,
      records.fixture->network.phaseFront.product(),
      records.a5, records.a6, records.a7);
}

bool has_m6cp2_finding(
    const directional::pipeline::VerificationReport &report,
    const directional::pipeline::VerificationFailureCode code,
    const std::string &site = {}) {
  return std::any_of(report.findings.begin(), report.findings.end(),
                     [&](const auto &finding) {
                       return finding.code == code &&
                              (site.empty() || finding.locus.site == site);
                     });
}

template <typename A5>
concept M6CP2VerifierAcceptsA5 = requires(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const directional::geometry::SurfacePhaseFrontProduct &phaseFront,
    const A5 &a5, const directional::pipeline::SurfaceQuotientProduct &a6,
    const directional::pipeline::SourceAttachedGeometryProduct &a7) {
  directional::pipeline::SurfaceProductVerifier::verify(
      vertices, faces, phaseFront, a5, a6, a7);
};

template <typename Product>
concept M6CP2ProjectionAccepts = requires(const Product &product) {
  directional::pipeline::project_verified_surface_products(product);
};

template <typename Signature>
concept M6CP2VerifierHasRecordSignature = requires {
  static_cast<Signature>(
      &directional::pipeline::SurfaceProductVerifier::verify_records);
};

using M6CP2MutableRecordVerifier =
    directional::pipeline::VerificationReport (*)(
        Eigen::MatrixXd &, Eigen::MatrixXi &,
        directional::geometry::SurfacePhaseFrontProduct &,
        directional::pipeline::SurfaceOccurrenceVerificationRecords &,
        directional::pipeline::SurfaceQuotientVerificationRecords &,
        directional::pipeline::SourceAttachedGeometryVerificationRecords &);

static_assert(!M6CP2VerifierHasRecordSignature<M6CP2MutableRecordVerifier>);

using M6CP2LegacyRecordVerifier =
    directional::pipeline::VerificationReport (*)(
        const Eigen::MatrixXd &, const Eigen::MatrixXi &,
        const directional::geometry::SourceTopologyRegions &,
        const std::set<directional::authority::SourceEdgeTopologyKey> &,
        const directional::pipeline::SurfaceOccurrenceVerificationRecords &,
        const directional::pipeline::SurfaceQuotientVerificationRecords &,
        const directional::pipeline::SourceAttachedGeometryVerificationRecords &);
static_assert(!M6CP2VerifierHasRecordSignature<M6CP2LegacyRecordVerifier>);
static_assert(M6CP2VerifierAcceptsA5<directional::pipeline::SurfaceOccurrenceComplex>);

static_assert(M6CP2ProjectionAccepts<
              directional::pipeline::VerifiedSurfaceProducts>);
static_assert(!M6CP2ProjectionAccepts<
              directional::pipeline::SurfaceOccurrenceComplex>);
static_assert(!M6CP2ProjectionAccepts<
              directional::pipeline::SurfaceQuotientProduct>);
static_assert(!M6CP2ProjectionAccepts<
              directional::pipeline::SourceAttachedGeometryProduct>);
static_assert(!M6CP2VerifierAcceptsA5<
              directional::pipeline::SurfaceOccurrenceComplexError>);

TEST(M6CP2, VerificationReportUsesSemanticFindingOrderAndIsPermutationInvariant) {
  auto records = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_FALSE(records.a5.cells.empty());
  auto &cell = records.a5.cells.front();
  cell.directedSides[0] = {cell.cornerOccurrences[0], cell.cornerOccurrences[2]};
  const auto baseline = verify_m6cp2_records(records);
  ASSERT_FALSE(baseline.verified());
  ASSERT_TRUE(has_m6cp2_finding(
      baseline,
      directional::pipeline::VerificationFailureCode::DirectedSideCycleMismatch));

  auto reordered = records;
  std::reverse(reordered.a5.cells.begin(), reordered.a5.cells.end());
  std::reverse(reordered.a5.occurrences.begin(), reordered.a5.occurrences.end());
  std::reverse(reordered.a5.ownedRelations.begin(), reordered.a5.ownedRelations.end());
  std::reverse(reordered.a6.records.relationCertificates.begin(),
               reordered.a6.records.relationCertificates.end());
  std::reverse(reordered.a6.records.relationConsumptions.begin(),
               reordered.a6.records.relationConsumptions.end());
  std::reverse(reordered.a6.records.selectedForest.begin(),
               reordered.a6.records.selectedForest.end());
  std::reverse(reordered.a6.records.selectedPaths.begin(),
               reordered.a6.records.selectedPaths.end());
  std::reverse(reordered.a6.records.classes.begin(),
               reordered.a6.records.classes.end());
  std::reverse(reordered.a6.records.classedCells.begin(),
               reordered.a6.records.classedCells.end());
  std::reverse(reordered.a7.vertices.begin(), reordered.a7.vertices.end());
  std::reverse(reordered.a7.topology.begin(), reordered.a7.topology.end());
  std::reverse(reordered.a7.sourceSupportCertificates.begin(),
               reordered.a7.sourceSupportCertificates.end());
  EXPECT_EQ(baseline.findings, verify_m6cp2_records(reordered).findings);
}

TEST(M6CP2, VerifierRecomputesA0AndA5ElementaryIncidenceIndependently) {
  auto records = make_m6cp2_verification_fixture(split_isolation_fixture());
  ASSERT_TRUE(verify_m6cp2_records(records).verified());
  auto occurrence = std::find_if(
      records.a5.occurrences.begin(), records.a5.occurrences.end(),
      [](const auto &value) { return !value.cornerWedgeBindings.empty(); });
  ASSERT_NE(occurrence, records.a5.occurrences.end());
  occurrence->cornerWedgeBindings.front().sheet = test_isolation_sheet_id(1000);
  const auto report = verify_m6cp2_records(records);
  EXPECT_TRUE(has_m6cp2_finding(
      report, directional::pipeline::VerificationFailureCode::SourceIncidenceMismatch,
      "a5:wedge-bindings"));

  auto supportMismatch = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_GE(supportMismatch.a5.occurrences.size(), 2U);
  auto firstSupport = supportMismatch.a5.occurrences.begin();
  auto secondSupport = std::find_if(
      std::next(firstSupport), supportMismatch.a5.occurrences.end(),
      [&](const auto &candidate) { return candidate.support != firstSupport->support; });
  ASSERT_NE(secondSupport, supportMismatch.a5.occurrences.end());
  firstSupport->support = secondSupport->support;
  EXPECT_TRUE(has_m6cp2_finding(
      verify_m6cp2_records(supportMismatch),
      directional::pipeline::VerificationFailureCode::SourceSupportIncidenceMismatch,
      "a5:support-resolver"));

  auto sourceMismatch = make_m6cp2_verification_fixture(square_fixture());
  Eigen::MatrixXi faces = sourceMismatch.fixture->mesh.F;
  faces(0, 2) = 3;
  ASSERT_FALSE(sourceMismatch.fixture->network.phaseFront.product()
                   .sourceTopologyRegions()
                   .matches_source_faces(
                       faces,
                       static_cast<std::size_t>(sourceMismatch.fixture->mesh.V.rows())));
  static const std::set<directional::authority::SourceEdgeTopologyKey> noHardFeatures;
  const auto a0Report = directional::pipeline::SurfaceProductVerifier::verify_records_with_diagnostic_authority(
      sourceMismatch.fixture->mesh.V, faces,
      sourceMismatch.fixture->network.phaseFront.product(),
      sourceMismatch.fixture->network.phaseFront.product().sourceTopologyRegions(),
      noHardFeatures, sourceMismatch.a5, sourceMismatch.a6, sourceMismatch.a7);
  EXPECT_TRUE(has_m6cp2_finding(
      a0Report,
      directional::pipeline::VerificationFailureCode::SourceIncidenceMismatch,
      "a0:source-faces"));

  auto hardFeature = make_m6cp2_verification_fixture(square_fixture());
  const std::set<directional::authority::SourceEdgeTopologyKey> invalidHardFeature{
      test_source_edge_topology(1, 3,
          static_cast<std::size_t>(hardFeature.fixture->mesh.V.rows()))};
  const auto hardFeatureReport =
      directional::pipeline::SurfaceProductVerifier::verify_records_with_diagnostic_authority(
          hardFeature.fixture->mesh.V, hardFeature.fixture->mesh.F,
          hardFeature.fixture->network.phaseFront.product(),
          hardFeature.fixture->network.phaseFront.product().sourceTopologyRegions(),
          invalidHardFeature, hardFeature.a5, hardFeature.a6, hardFeature.a7);
  EXPECT_TRUE(has_m6cp2_finding(
      hardFeatureReport,
      directional::pipeline::VerificationFailureCode::SourceIncidenceMismatch,
      "a0:hard-feature-edge"));

  auto duplicateOwner = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_FALSE(duplicateOwner.a5.cells.empty());
  const auto ownerBefore = duplicateOwner.a5.cells.front().cornerOccurrences[1];
  duplicateOwner.a5.cells.front().cornerOccurrences[1] =
      duplicateOwner.a5.cells.front().cornerOccurrences[0];
  ASSERT_NE(ownerBefore, duplicateOwner.a5.cells.front().cornerOccurrences[1]);
  EXPECT_TRUE(has_m6cp2_finding(
      verify_m6cp2_records(duplicateOwner),
      directional::pipeline::VerificationFailureCode::OccurrenceOwnershipMismatch,
      "a5:corner-owner"));

  auto sideCycle = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_FALSE(sideCycle.a5.cells.empty());
  const auto sideBefore = sideCycle.a5.cells.front().directedSides[0];
  std::swap(sideCycle.a5.cells.front().directedSides[0].first,
            sideCycle.a5.cells.front().directedSides[0].second);
  ASSERT_NE(sideBefore, sideCycle.a5.cells.front().directedSides[0]);
  EXPECT_TRUE(has_m6cp2_finding(
      verify_m6cp2_records(sideCycle),
      directional::pipeline::VerificationFailureCode::DirectedSideCycleMismatch,
      "a5:directed-side-cycle"));

  auto isolation = make_m6cp2_verification_fixture(split_isolation_fixture());
  auto isolatedOccurrence = std::find_if(
      isolation.a5.occurrences.begin(), isolation.a5.occurrences.end(),
      [](const auto &candidate) { return !candidate.cornerWedgeIsolation.empty(); });
  ASSERT_NE(isolatedOccurrence, isolation.a5.occurrences.end());
  const auto seamBefore = isolatedOccurrence->cornerWedgeIsolation.front().seam;
  bool replacedSeam = false;
  for (int face = 0; face < isolation.fixture->mesh.F.rows() && !replacedSeam; ++face) {
    for (int side = 0; side < 3 && !replacedSeam; ++side) {
      const auto candidate = test_source_edge_topology(
          isolation.fixture->mesh.F(face, side),
          isolation.fixture->mesh.F(face, (side + 1) % 3),
          static_cast<std::size_t>(isolation.fixture->mesh.V.rows()));
      const auto &region = isolation.fixture->network.phaseFront.product()
                               .sourceTopologyRegions()
                               .region(isolatedOccurrence->topologyRegion);
      if (candidate != seamBefore &&
          std::find(region.isolation_seams().begin(), region.isolation_seams().end(),
                    candidate) == region.isolation_seams().end()) {
        isolatedOccurrence->cornerWedgeIsolation.front().seam = candidate;
        replacedSeam = true;
      }
    }
  }
  ASSERT_TRUE(replacedSeam);
  EXPECT_TRUE(has_m6cp2_finding(
      verify_m6cp2_records(isolation),
      directional::pipeline::VerificationFailureCode::SourceIncidenceMismatch,
      "a5:wedge-isolation"));
}

TEST(M6CP2, VerifierRecomputesA6TopologyAndMembershipIndependently) {
  auto records = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_TRUE(verify_m6cp2_records(records).verified());
  ASSERT_FALSE(records.a6.records.classedCells.empty());
  records.a6.records.classedCells.front().corners[0] =
      records.a6.records.classedCells.front().corners[1];
  const auto report = verify_m6cp2_records(records);
  EXPECT_TRUE(has_m6cp2_finding(
      report,
      directional::pipeline::VerificationFailureCode::QuadIncidenceMismatch));
  EXPECT_TRUE(has_m6cp2_finding(
      report,
      directional::pipeline::VerificationFailureCode::QuotientMembershipMismatch));

  auto splitRecords = make_m6cp2_verification_fixture(overlap_fixture());
  ASSERT_TRUE(verify_m6cp2_records(splitRecords).verified());
  auto joining = std::find_if(
      splitRecords.a6.records.relationConsumptions.begin(),
      splitRecords.a6.records.relationConsumptions.end(), [](const auto &row) {
        return row.disposition ==
               directional::pipeline::QuotientRelationDisposition::Joining;
      });
  ASSERT_NE(joining, splitRecords.a6.records.relationConsumptions.end());
  auto firstClass = std::find_if(
      splitRecords.a6.records.classes.begin(), splitRecords.a6.records.classes.end(),
      [&](const auto &row) {
        return std::find(row.members.begin(), row.members.end(),
                         joining->relation.second) != row.members.end();
      });
  ASSERT_NE(firstClass, splitRecords.a6.records.classes.end());
  auto otherClass = std::find_if(
      splitRecords.a6.records.classes.begin(), splitRecords.a6.records.classes.end(),
      [&](const auto &row) {
        return &row != &*firstClass && !row.members.empty() &&
               std::find(row.members.begin(), row.members.end(), joining->relation.first) ==
                   row.members.end();
      });
  ASSERT_NE(otherClass, splitRecords.a6.records.classes.end());
  auto secondMember = std::find(firstClass->members.begin(), firstClass->members.end(),
                                joining->relation.second);
  ASSERT_NE(secondMember, firstClass->members.end());
  std::swap(*secondMember, otherClass->members.front());
  std::sort(firstClass->members.begin(), firstClass->members.end());
  std::sort(otherClass->members.begin(), otherClass->members.end());
  firstClass->id.members = firstClass->members;
  otherClass->id.members = otherClass->members;
  EXPECT_TRUE(has_m6cp2_finding(
      verify_m6cp2_records(splitRecords),
      directional::pipeline::VerificationFailureCode::QuotientMembershipMismatch,
      "a6:relation-class"));

  auto missingConsumption = make_m6cp2_verification_fixture(overlap_fixture());
  ASSERT_FALSE(missingConsumption.a6.records.relationConsumptions.empty());
  missingConsumption.a6.records.relationConsumptions.pop_back();
  EXPECT_TRUE(has_m6cp2_finding(
      verify_m6cp2_records(missingConsumption),
      directional::pipeline::VerificationFailureCode::QuotientMembershipMismatch,
      "a6:exact-once-ledger"));

  auto duplicateCertificate = make_m6cp2_verification_fixture(overlap_fixture());
  ASSERT_FALSE(duplicateCertificate.a6.records.relationCertificates.empty());
  duplicateCertificate.a6.records.relationCertificates.push_back(
      duplicateCertificate.a6.records.relationCertificates.front());
  EXPECT_TRUE(has_m6cp2_finding(
      verify_m6cp2_records(duplicateCertificate),
      directional::pipeline::VerificationFailureCode::QuotientMembershipMismatch,
      "a6:duplicate-certificate"));

  auto joiningMismatch = make_m6cp2_verification_fixture(overlap_fixture());
  auto joiningConsumption = std::find_if(
      joiningMismatch.a6.records.relationConsumptions.begin(),
      joiningMismatch.a6.records.relationConsumptions.end(), [](const auto &row) {
        return row.disposition ==
               directional::pipeline::QuotientRelationDisposition::Joining;
      });
  ASSERT_NE(joiningConsumption,
            joiningMismatch.a6.records.relationConsumptions.end());
  joiningConsumption->disposition =
      directional::pipeline::QuotientRelationDisposition::CycleClosing;
  EXPECT_TRUE(has_m6cp2_finding(
      verify_m6cp2_records(joiningMismatch),
      directional::pipeline::VerificationFailureCode::QuotientMembershipMismatch,
      "a6:forest-joining-set"));

  auto forestMismatch = make_m6cp2_verification_fixture(overlap_fixture());
  ASSERT_FALSE(forestMismatch.a6.records.selectedForest.empty());
  forestMismatch.a6.records.selectedForest.pop_back();
  const auto forestReport = verify_m6cp2_records(forestMismatch);
  EXPECT_TRUE(has_m6cp2_finding(
      forestReport,
      directional::pipeline::VerificationFailureCode::QuotientMembershipMismatch,
      "a6:forest-cardinality"));

  auto edgeManifoldness = make_m6cp2_verification_fixture(overlap_fixture());
  ASSERT_GE(edgeManifoldness.a6.records.classedCells.size(), 3U);
  using QuotientEdge = std::pair<
      directional::pipeline::SurfaceQuotientClassId,
      directional::pipeline::SurfaceQuotientClassId>;
  const auto canonicalEdge = [](auto first, auto second) {
    if (second < first) std::swap(first, second);
    return QuotientEdge{first, second};
  };
  std::map<QuotientEdge, std::vector<std::size_t>> edgeOwners;
  for (std::size_t cell = 0;
       cell < edgeManifoldness.a6.records.classedCells.size(); ++cell) {
    const auto &corners = edgeManifoldness.a6.records.classedCells[cell].corners;
    for (std::size_t side = 0; side < 4U; ++side) {
      edgeOwners[canonicalEdge(corners[side], corners[(side + 1U) % 4U])]
          .push_back(cell);
    }
  }
  const auto sharedEdge = std::find_if(
      edgeOwners.begin(), edgeOwners.end(),
      [](const auto &entry) { return entry.second.size() == 2U; });
  ASSERT_NE(sharedEdge, edgeOwners.end());
  const auto thirdCell = std::find_if(
      edgeManifoldness.a6.records.classedCells.begin(),
      edgeManifoldness.a6.records.classedCells.end(), [&](const auto &cell) {
        const auto index = static_cast<std::size_t>(
            &cell - edgeManifoldness.a6.records.classedCells.data());
        return std::find(sharedEdge->second.begin(), sharedEdge->second.end(),
                         index) == sharedEdge->second.end();
      });
  ASSERT_NE(thirdCell, edgeManifoldness.a6.records.classedCells.end());
  const auto thirdBefore = thirdCell->corners;
  thirdCell->corners[0] = sharedEdge->first.first;
  thirdCell->corners[1] = sharedEdge->first.second;
  ASSERT_NE(thirdBefore, thirdCell->corners);
  EXPECT_TRUE(has_m6cp2_finding(
      verify_m6cp2_records(edgeManifoldness),
      directional::pipeline::VerificationFailureCode::NonManifoldTopology,
      "a6:edge-manifoldness"));

  auto componentMismatch = make_m6cp2_verification_fixture(square_fixture());
  ++componentMismatch.a7.certificate.connectedComponents;
  EXPECT_TRUE(has_m6cp2_finding(
      verify_m6cp2_records(componentMismatch),
      directional::pipeline::VerificationFailureCode::BoundaryOrEulerMismatch,
      "a6:components"));

  auto boundaryMismatch = make_m6cp2_verification_fixture(square_fixture());
  ++boundaryMismatch.a7.certificate.boundaryLoopCount;
  EXPECT_TRUE(has_m6cp2_finding(
      verify_m6cp2_records(boundaryMismatch),
      directional::pipeline::VerificationFailureCode::BoundaryOrEulerMismatch,
      "a6:boundary-loops"));

  auto eulerMismatch = make_m6cp2_verification_fixture(square_fixture());
  ++eulerMismatch.a7.certificate.eulerCharacteristic;
  EXPECT_TRUE(has_m6cp2_finding(
      verify_m6cp2_records(eulerMismatch),
      directional::pipeline::VerificationFailureCode::BoundaryOrEulerMismatch,
      "a6:euler"));
}

TEST(M6CP2, VerifierRecomputesA7SupportAndCertificatePayloadsIndependently) {
  auto supportRecords = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_TRUE(verify_m6cp2_records(supportRecords).verified());
  ASSERT_FALSE(supportRecords.a7.sourceSupportCertificates.empty());
  supportRecords.a7.sourceSupportCertificates.front().members.clear();
  EXPECT_TRUE(has_m6cp2_finding(
      verify_m6cp2_records(supportRecords),
      directional::pipeline::VerificationFailureCode::SourceSupportIncidenceMismatch));

  auto certificateRecords = make_m6cp2_verification_fixture(square_fixture());
  ++certificateRecords.a7.certificate.embeddedVertexCount;
  EXPECT_TRUE(has_m6cp2_finding(
      verify_m6cp2_records(certificateRecords),
      directional::pipeline::VerificationFailureCode::CertificatePayloadMismatch,
      "certificate:a7"));

  const auto expectVertexBinding = [](M6CP2VerificationFixture records) {
    const auto report = verify_m6cp2_records(records);
    EXPECT_TRUE(has_m6cp2_finding(
        report,
        directional::pipeline::VerificationFailureCode::SourceSupportIncidenceMismatch,
        "a7:vertex-binding"));
  };

  auto nonMember = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_FALSE(nonMember.a7.vertices.empty());
  auto &nonMemberVertex = nonMember.a7.vertices.front();
  const auto quotientClass = std::find_if(
      nonMember.a6.records.classes.begin(), nonMember.a6.records.classes.end(),
      [&](const auto &candidate) { return candidate.id == nonMemberVertex.quotientClass; });
  ASSERT_NE(quotientClass, nonMember.a6.records.classes.end());
  const auto outsider = std::find_if(
      nonMember.a5.occurrences.begin(), nonMember.a5.occurrences.end(),
      [&](const auto &candidate) {
        return std::find(quotientClass->members.begin(), quotientClass->members.end(),
                         candidate.id) == quotientClass->members.end();
      });
  ASSERT_NE(outsider, nonMember.a5.occurrences.end());
  nonMemberVertex.representative = outsider->id;
  expectVertexBinding(std::move(nonMember));

  auto movedPoint = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_FALSE(movedPoint.a7.vertices.empty());
  movedPoint.a7.vertices.front().sourcePoint.position.x() += 1.0;
  movedPoint.a7.vertices.front().position =
      movedPoint.a7.vertices.front().sourcePoint.position.transpose();
  expectVertexBinding(std::move(movedPoint));

  auto movedPosition = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_FALSE(movedPosition.a7.vertices.empty());
  movedPosition.a7.vertices.front().position.x() += 1.0;
  expectVertexBinding(std::move(movedPosition));

  auto mismatchedSupport = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_FALSE(mismatchedSupport.a7.vertices.empty());
  const auto alternateSupport = std::find_if(
      mismatchedSupport.a5.occurrences.begin(),
      mismatchedSupport.a5.occurrences.end(), [&](const auto &candidate) {
        return candidate.support != mismatchedSupport.a7.vertices.front().support;
      });
  ASSERT_NE(alternateSupport, mismatchedSupport.a5.occurrences.end());
  mismatchedSupport.a7.vertices.front().support = alternateSupport->support;
  expectVertexBinding(std::move(mismatchedSupport));

  auto supportCover = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_FALSE(supportCover.a7.sourceSupportCertificates.empty());
  supportCover.a7.sourceSupportCertificates.pop_back();
  EXPECT_TRUE(has_m6cp2_finding(
      verify_m6cp2_records(supportCover),
      directional::pipeline::VerificationFailureCode::SourceSupportIncidenceMismatch,
      "a7:support-cover"));

  auto topologyCopy = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_FALSE(topologyCopy.a7.topology.empty());
  std::swap(topologyCopy.a7.topology.front().corners[0],
            topologyCopy.a7.topology.front().corners[1]);
  EXPECT_TRUE(has_m6cp2_finding(
      verify_m6cp2_records(topologyCopy),
      directional::pipeline::VerificationFailureCode::QuadIncidenceMismatch,
      "a7:topology-copy"));

  auto a5Certificate = make_m6cp2_verification_fixture(square_fixture());
  ++a5Certificate.a5.certificate.cellCount;
  EXPECT_TRUE(has_m6cp2_finding(
      verify_m6cp2_records(a5Certificate),
      directional::pipeline::VerificationFailureCode::CertificatePayloadMismatch,
      "certificate:a5"));

  auto a6Certificate = make_m6cp2_verification_fixture(square_fixture());
  ++a6Certificate.a6.quotientCertificate.ownedRelationCount;
  EXPECT_TRUE(has_m6cp2_finding(
      verify_m6cp2_records(a6Certificate),
      directional::pipeline::VerificationFailureCode::CertificatePayloadMismatch,
      "certificate:a6"));
}

TEST(M6CP2, VerifierRejectsEveryForbiddenRepairClassWithoutMutation) {
  struct ForbiddenClassWitness {
    const char *name;
    void (*run)();
  };

  const std::array<ForbiddenClassWitness, 10> witnesses{{
      {"create-or-renumber-ids", [] {
         auto records = make_m6cp2_verification_fixture(square_fixture());
         ASSERT_TRUE(verify_m6cp2_records(records).verified());
         ASSERT_GE(records.a5.occurrences.size(), 2U);
         const auto original = records.a5.occurrences.front().id;
         records.a5.occurrences.front().id = records.a5.occurrences[1].id;
         ASSERT_NE(records.a5.occurrences.front().id, original);
         EXPECT_TRUE(has_m6cp2_finding(
             verify_m6cp2_records(records),
             directional::pipeline::VerificationFailureCode::
                 OccurrenceOwnershipMismatch,
             "a5:duplicate-occurrence"));
       }},
      {"union-or-replace-representative", [] {
         auto records = make_m6cp2_verification_fixture(square_fixture());
         ASSERT_TRUE(verify_m6cp2_records(records).verified());
         ASSERT_FALSE(records.a7.vertices.empty());
         auto &vertex = records.a7.vertices.front();
         const auto quotientClass = std::find_if(
             records.a6.records.classes.begin(), records.a6.records.classes.end(),
             [&](const auto &candidate) {
               return candidate.id == vertex.quotientClass;
             });
         ASSERT_NE(quotientClass, records.a6.records.classes.end());
         const auto outsider = std::find_if(
             records.a5.occurrences.begin(), records.a5.occurrences.end(),
             [&](const auto &candidate) {
               return std::find(quotientClass->members.begin(),
                                quotientClass->members.end(), candidate.id) ==
                      quotientClass->members.end();
             });
         ASSERT_NE(outsider, records.a5.occurrences.end());
         const auto representativeBefore = vertex.representative;
         vertex.representative = outsider->id;
         ASSERT_NE(vertex.representative, representativeBefore);
         EXPECT_TRUE(has_m6cp2_finding(
             verify_m6cp2_records(records),
             directional::pipeline::VerificationFailureCode::
                 SourceSupportIncidenceMismatch,
             "a7:vertex-binding"));
       }},
      {"search-or-replace-route", [] {
         auto records = make_m6cp2_verification_fixture(hard_rail_fixture());
         ASSERT_TRUE(verify_m6cp2_records(records).verified());
         auto path = std::find_if(
             records.a6.records.selectedPaths.begin(),
             records.a6.records.selectedPaths.end(), [](const auto &candidate) {
               return candidate.orderedRelations.size() >= 2U;
             });
         ASSERT_NE(path, records.a6.records.selectedPaths.end());
         const auto before = path->orderedRelations;
         std::swap(path->orderedRelations[0], path->orderedRelations[1]);
         ASSERT_NE(path->orderedRelations, before);
         EXPECT_TRUE(has_m6cp2_finding(
             verify_m6cp2_records(records),
             directional::pipeline::VerificationFailureCode::NamedTransportMismatch,
             "a6:selected-path-structure"));
       }},
      {"infer-missing-authority", [] {
         auto records = make_m6cp2_verification_fixture(overlap_fixture());
         ASSERT_TRUE(verify_m6cp2_records(records).verified());
         ASSERT_FALSE(records.a5.ownedRelations.empty());
         const auto removed = records.a5.ownedRelations.front().id;
         records.a5.ownedRelations.erase(records.a5.ownedRelations.begin());
         ASSERT_TRUE(std::none_of(
             records.a5.ownedRelations.begin(), records.a5.ownedRelations.end(),
             [&](const auto &candidate) { return candidate.id == removed; }));
         EXPECT_TRUE(has_m6cp2_finding(
             verify_m6cp2_records(records),
             directional::pipeline::VerificationFailureCode::MissingPublishedAuthority,
             "a6:a5-relation"));
       }},
      {"canonicalize-malformed-state", [] {
         auto records = make_m6cp2_verification_fixture(square_fixture());
         ASSERT_TRUE(verify_m6cp2_records(records).verified());
         ASSERT_FALSE(records.a6.records.classes.empty());
         auto &members = records.a6.records.classes.front().members;
         ASSERT_FALSE(members.empty());
         members.push_back(members.front());
         const auto malformed = records.a6.records.classes;
         const auto report = verify_m6cp2_records(records);
         EXPECT_TRUE(has_m6cp2_finding(
             report,
             directional::pipeline::VerificationFailureCode::SemanticIdentityMismatch,
             "a6:class-identity"));
         EXPECT_EQ(records.a6.records.classes, malformed)
             << "the verifier must reject, never canonicalize producer state";
       }},
      {"substitute-equivalent-or-reverse-relation", [] {
         auto records = make_m6cp2_verification_fixture(overlap_fixture());
         ASSERT_TRUE(verify_m6cp2_records(records).verified());
         ASSERT_FALSE(records.a6.records.relationCertificates.empty());
         auto &certificate = records.a6.records.relationCertificates.front();
         const auto before = certificate.relation;
         const directional::pipeline::SurfaceOccurrenceRelationId reverse{
             before.kind, before.second, before.first, before.hardRail,
             before.periodicRelation};
         ASSERT_NE(reverse, before);
         ASSERT_TRUE(std::none_of(
             records.a5.ownedRelations.begin(), records.a5.ownedRelations.end(),
             [&](const auto &candidate) { return candidate.id == reverse; }));
         certificate.relation = reverse;
         ASSERT_NE(certificate.relation, before);
         EXPECT_TRUE(has_m6cp2_finding(
             verify_m6cp2_records(records),
             directional::pipeline::VerificationFailureCode::MissingPublishedAuthority,
             "a6:a5-relation"));
       }},
      {"weld", [] {
         auto pinched = make_m6cp2_verification_fixture(overlap_fixture());
         ASSERT_TRUE(verify_m6cp2_records(pinched).verified());
         auto &cells = pinched.a6.records.classedCells;
         ASSERT_GE(cells.size(), 2U);
         bool tampered = false;
         for (std::size_t first = 0; first < cells.size() && !tampered; ++first) {
           for (std::size_t second = first + 1U;
                second < cells.size() && !tampered; ++second) {
             std::set<directional::pipeline::SurfaceQuotientClassId> firstVertices(
                 cells[first].corners.begin(), cells[first].corners.end());
             const bool disjoint = std::none_of(
                 cells[second].corners.begin(), cells[second].corners.end(),
                 [&](const auto &corner) {
                   return firstVertices.contains(corner);
                 });
             if (!disjoint) continue;
             cells[second].corners[0] = cells[first].corners[0];
             tampered = true;
           }
         }
         ASSERT_TRUE(tampered);
         EXPECT_TRUE(has_m6cp2_finding(
             verify_m6cp2_records(pinched),
             directional::pipeline::VerificationFailureCode::NonManifoldTopology,
             "a6:vertex-link"));

         auto movedPoint = make_m6cp2_verification_fixture(square_fixture());
         ASSERT_TRUE(verify_m6cp2_records(movedPoint).verified());
         ASSERT_FALSE(movedPoint.a7.vertices.empty());
         const double before =
             movedPoint.a7.vertices.front().sourcePoint.position.x();
         movedPoint.a7.vertices.front().sourcePoint.position.x() += 1.0;
         movedPoint.a7.vertices.front().position =
             movedPoint.a7.vertices.front().sourcePoint.position.transpose();
         ASSERT_NE(movedPoint.a7.vertices.front().sourcePoint.position.x(), before);
         EXPECT_TRUE(has_m6cp2_finding(
             verify_m6cp2_records(movedPoint),
             directional::pipeline::VerificationFailureCode::
                 SourceSupportIncidenceMismatch,
             "a7:vertex-binding"));
       }},
      {"repair", [] {
         auto records = make_m6cp2_verification_fixture(square_fixture());
         ASSERT_TRUE(verify_m6cp2_records(records).verified());
         ASSERT_FALSE(records.a5.cells.empty());
         const auto before = records.a5.cells.front().directedSides[0];
         std::swap(records.a5.cells.front().directedSides[0].first,
                   records.a5.cells.front().directedSides[0].second);
         ASSERT_NE(records.a5.cells.front().directedSides[0], before);
         EXPECT_TRUE(has_m6cp2_finding(
             verify_m6cp2_records(records),
             directional::pipeline::VerificationFailureCode::DirectedSideCycleMismatch,
             "a5:directed-side-cycle"));
       }},
      {"mutate-products", [] {
         EXPECT_FALSE((M6CP2VerifierHasRecordSignature<
                       M6CP2MutableRecordVerifier>));
       }},
      {"upstream-failure", [] {
         EXPECT_FALSE((M6CP2VerifierAcceptsA5<
                       directional::pipeline::SurfaceOccurrenceComplexError>));
       }},
  }};

  for (const auto &witness : witnesses) {
    SCOPED_TRACE(witness.name);
    witness.run();
  }
}

TEST(M6CP2, CertificateChainRequiresExactA5A6A7PayloadBinding) {
  auto records = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_TRUE(verify_m6cp2_records(records).verified());
  ASSERT_FALSE(records.a6.records.relationCertificates.empty());
  auto &certificate = records.a6.records.relationCertificates.front();
  const auto relation = std::find_if(
      records.a5.ownedRelations.begin(), records.a5.ownedRelations.end(),
      [&](const auto &candidate) { return candidate.id == certificate.relation; });
  ASSERT_NE(relation, records.a5.ownedRelations.end());
  ASSERT_TRUE(relation->evidence.canonicalTransport.has_value());
  ASSERT_EQ(certificate.relationTransport,
            relation->evidence.canonicalTransport.value());
  certificate.relationTransport.shift.x += 1;
  ASSERT_NE(certificate.relationTransport,
            relation->evidence.canonicalTransport.value());
  const auto bindingReport = verify_m6cp2_records(records);
  EXPECT_TRUE(has_m6cp2_finding(
      bindingReport,
      directional::pipeline::VerificationFailureCode::CertificatePayloadMismatch,
      "a6:a5-binding"));

  auto a7StepRecords = make_m6cp2_verification_fixture(hard_rail_fixture());
  ASSERT_TRUE(verify_m6cp2_records(a7StepRecords).verified());
  auto a7Vertex = std::find_if(
      a7StepRecords.a7.vertices.begin(), a7StepRecords.a7.vertices.end(),
      [](const auto &vertex) {
        return std::any_of(vertex.selectedRelationPaths.begin(),
                           vertex.selectedRelationPaths.end(),
                           [](const auto &path) {
                             return !path.orderedSteps.empty();
                           });
      });
  ASSERT_NE(a7Vertex, a7StepRecords.a7.vertices.end());
  auto a7Path = std::find_if(
      a7Vertex->selectedRelationPaths.begin(), a7Vertex->selectedRelationPaths.end(),
      [](const auto &path) { return !path.orderedSteps.empty(); });
  ASSERT_NE(a7Path, a7Vertex->selectedRelationPaths.end());
  const auto a7StepBefore = a7Path->orderedSteps.front().appliedTransport;
  a7Path->orderedSteps.front().appliedTransport.shift.x += 1;
  ASSERT_NE(a7Path->orderedSteps.front().appliedTransport, a7StepBefore);
  EXPECT_TRUE(has_m6cp2_finding(
      verify_m6cp2_records(a7StepRecords),
      directional::pipeline::VerificationFailureCode::CertificatePayloadMismatch,
      "a7:selected-paths"));

  auto a6LegacyRecords = make_m6cp2_verification_fixture(hard_rail_fixture());
  ASSERT_TRUE(verify_m6cp2_records(a6LegacyRecords).verified());
  auto a6LegacyPath = std::find_if(
      a6LegacyRecords.a6.records.selectedPaths.begin(),
      a6LegacyRecords.a6.records.selectedPaths.end(), [](const auto &path) {
        return path.legacyProjection.has_value() &&
               !path.legacyProjection->orderedSteps.empty();
      });
  ASSERT_NE(a6LegacyPath, a6LegacyRecords.a6.records.selectedPaths.end());
  const auto a6StepBefore =
      a6LegacyPath->legacyProjection->orderedSteps.front().appliedTransport;
  a6LegacyPath->legacyProjection->orderedSteps.front().appliedTransport.shift.x += 1;
  ASSERT_NE(a6LegacyPath->legacyProjection->orderedSteps.front().appliedTransport,
            a6StepBefore);
  EXPECT_TRUE(has_m6cp2_finding(
      verify_m6cp2_records(a6LegacyRecords),
      directional::pipeline::VerificationFailureCode::CertificatePayloadMismatch,
      "a6:legacy-projection"));

  auto a5ValueRecords = make_m6cp2_verification_fixture(hard_rail_fixture());
  ASSERT_TRUE(verify_m6cp2_records(a5ValueRecords).verified());
  auto a5ValueRelation = std::find_if(
      a5ValueRecords.a5.ownedRelations.begin(),
      a5ValueRecords.a5.ownedRelations.end(), [](const auto &row) {
        return row.evidence.canonicalSelectedStep.has_value() &&
               row.evidence.canonicalRelationValue.has_value();
      });
  ASSERT_NE(a5ValueRelation, a5ValueRecords.a5.ownedRelations.end());
  const auto a5ValueBefore = a5ValueRelation->evidence.canonicalRelationValue.value();
  a5ValueRelation->evidence.canonicalRelationValue->shift.x += 1;
  ASSERT_NE(a5ValueRelation->evidence.canonicalRelationValue.value(), a5ValueBefore);
  EXPECT_TRUE(has_m6cp2_finding(
      verify_m6cp2_records(a5ValueRecords),
      directional::pipeline::VerificationFailureCode::CertificatePayloadMismatch,
      "a5:selected-step-value"));

  auto pathRecords = make_m6cp2_verification_fixture(hard_rail_fixture());
  ASSERT_TRUE(verify_m6cp2_records(pathRecords).verified());
  auto multiStepPath = std::find_if(
      pathRecords.a6.records.selectedPaths.begin(),
      pathRecords.a6.records.selectedPaths.end(), [](const auto &path) {
        return path.orderedRelations.size() >= 2U;
      });
  ASSERT_NE(multiStepPath, pathRecords.a6.records.selectedPaths.end());
  ASSERT_EQ(multiStepPath->orderedRelations.size(),
            multiStepPath->traversalOrientations.size());
  std::swap(multiStepPath->orderedRelations[0], multiStepPath->orderedRelations[1]);
  EXPECT_TRUE(has_m6cp2_finding(
      verify_m6cp2_records(pathRecords),
      directional::pipeline::VerificationFailureCode::NamedTransportMismatch,
      "a6:selected-path-structure"));

  auto cycleRecords = make_m6cp2_verification_fixture(square_fixture());
  auto cycle = std::find_if(
      cycleRecords.a6.records.relationConsumptions.begin(),
      cycleRecords.a6.records.relationConsumptions.end(), [](const auto &row) {
        return row.disposition ==
               directional::pipeline::QuotientRelationDisposition::CycleClosing;
      });
  ASSERT_NE(cycle, cycleRecords.a6.records.relationConsumptions.end());
  cycle->selectedPathTransport.shift.x += 1;
  EXPECT_TRUE(has_m6cp2_finding(
      verify_m6cp2_records(cycleRecords),
      directional::pipeline::VerificationFailureCode::NamedTransportMismatch,
      "a6:cycle-closure"));
}

TEST(M6CP2, WeldPinchedRecordViewFailsIndependentManifoldness) {
  auto records = make_m6cp2_verification_fixture(overlap_fixture());
  ASSERT_TRUE(verify_m6cp2_records(records).verified());
  const auto classesBefore = records.a6.records.classes;
  const auto forestBefore = records.a6.records.selectedForest;
  const auto consumptionsBefore = records.a6.records.relationConsumptions;
  auto &cells = records.a6.records.classedCells;
  ASSERT_GE(cells.size(), 2U);
  bool tampered = false;
  for (std::size_t first = 0; first < cells.size() && !tampered; ++first) {
    for (std::size_t second = first + 1U; second < cells.size() && !tampered;
         ++second) {
      std::set<directional::pipeline::SurfaceQuotientClassId> firstVertices(
          cells[first].corners.begin(), cells[first].corners.end());
      const bool disjoint = std::none_of(
          cells[second].corners.begin(), cells[second].corners.end(),
          [&](const auto &corner) { return firstVertices.contains(corner); });
      if (!disjoint) continue;
      cells[second].corners[0] = cells[first].corners[0];
      tampered = true;
    }
  }
  ASSERT_TRUE(tampered);
  EXPECT_EQ(records.a6.records.classes, classesBefore);
  EXPECT_EQ(records.a6.records.selectedForest, forestBefore);
  EXPECT_EQ(records.a6.records.relationConsumptions, consumptionsBefore);
  EXPECT_TRUE(has_m6cp2_finding(
      verify_m6cp2_records(records),
      directional::pipeline::VerificationFailureCode::NonManifoldTopology,
      "a6:vertex-link"));
}

TEST(M6CP2, PipelineRunsVerifierAfterA7BeforeAdapterProjection) {
  const auto &fixture = square_fixture();
  auto a5Construction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, fixture.mesh.F, fixture.network.phaseFront.product());
  const auto *a5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(&a5Construction);
  ASSERT_NE(a5, nullptr);
  auto a6Construction = directional::pipeline::SurfaceQuotientProducer::produce(*a5);
  const auto *a6 =
      std::get_if<directional::pipeline::SurfaceQuotientProduct>(&a6Construction);
  ASSERT_NE(a6, nullptr);
  auto a7Construction = directional::pipeline::SourceAttachedGeometryProducer::produce(
      fixture.mesh.V, fixture.mesh.F, *a5, *a6);
  const auto *a7 =
      std::get_if<directional::pipeline::SourceAttachedGeometryProduct>(&a7Construction);
  ASSERT_NE(a7, nullptr);
  static const std::set<directional::authority::SourceEdgeTopologyKey> noHardFeatures;
  auto verifiedConstruction = directional::pipeline::produce_verified_surface_products(
      fixture.mesh.V, fixture.mesh.F,
      fixture.network.phaseFront.product(), *a5, *a6, *a7);
  const auto *verified =
      std::get_if<directional::pipeline::VerifiedSurfaceProducts>(
          &verifiedConstruction);
  ASSERT_NE(verified, nullptr);
  EXPECT_TRUE(verified->report().verified());
  EXPECT_NE(&verified->occurrences(), a5);
  EXPECT_NE(&verified->quotient(), a6);
  EXPECT_NE(&verified->geometry(), a7);

  const auto originalA5 = a5->verification_records();
  const auto ownedA5 = verified->occurrences().verification_records();
  ASSERT_EQ(ownedA5.cells.size(), originalA5.cells.size());
  ASSERT_EQ(ownedA5.occurrences.size(), originalA5.occurrences.size());
  ASSERT_EQ(ownedA5.ownedRelations.size(), originalA5.ownedRelations.size());
  for (std::size_t i = 0; i < originalA5.cells.size(); ++i) {
    EXPECT_EQ(ownedA5.cells[i].id, originalA5.cells[i].id);
    EXPECT_EQ(ownedA5.cells[i].cornerOccurrences,
              originalA5.cells[i].cornerOccurrences);
    EXPECT_EQ(ownedA5.cells[i].directedSides, originalA5.cells[i].directedSides);
    EXPECT_EQ(ownedA5.cells[i].directedSideAuthority,
              originalA5.cells[i].directedSideAuthority);
  }
  for (std::size_t i = 0; i < originalA5.occurrences.size(); ++i) {
    const auto &actual = ownedA5.occurrences[i];
    const auto &expected = originalA5.occurrences[i];
    EXPECT_EQ(actual.id, expected.id);
    EXPECT_EQ(actual.point.face, expected.point.face);
    EXPECT_EQ(actual.point.component, expected.point.component);
    EXPECT_EQ(actual.point.sheet, expected.point.sheet);
    EXPECT_TRUE(actual.point.barycentric.isApprox(expected.point.barycentric, 0.0));
    EXPECT_TRUE(actual.point.position.isApprox(expected.point.position, 0.0));
    EXPECT_EQ(actual.point.squaredDistance, expected.point.squaredDistance);
    EXPECT_EQ(actual.support, expected.support);
    EXPECT_EQ(actual.chartComponent, expected.chartComponent);
    EXPECT_EQ(actual.topologyRegion, expected.topologyRegion);
    EXPECT_EQ(actual.cornerWedgeSheets, expected.cornerWedgeSheets);
    EXPECT_EQ(actual.cornerWedgeBindings, expected.cornerWedgeBindings);
    EXPECT_EQ(actual.placement.selectedFace, expected.placement.selectedFace);
    EXPECT_TRUE(actual.placement.lattice.phase.isApprox(
        expected.placement.lattice.phase, 0.0));
    EXPECT_EQ(actual.placement.lattice.latticeCoordinate,
              expected.placement.lattice.latticeCoordinate);
    EXPECT_EQ(actual.placement.lattice.branchRotation,
              expected.placement.lattice.branchRotation);
    EXPECT_EQ(actual.placement.lattice.scaleLevel,
              expected.placement.lattice.scaleLevel);
    EXPECT_EQ(actual.placement.lattice.sourceChart,
              expected.placement.lattice.sourceChart);
    EXPECT_EQ(actual.cornerWedgeIsolation, expected.cornerWedgeIsolation);
  }
  for (std::size_t i = 0; i < originalA5.ownedRelations.size(); ++i) {
    const auto &actual = ownedA5.ownedRelations[i];
    const auto &expected = originalA5.ownedRelations[i];
    EXPECT_EQ(actual.id, expected.id);
    EXPECT_EQ(actual.firstOccurrence, expected.firstOccurrence);
    EXPECT_EQ(actual.secondOccurrence, expected.secondOccurrence);
    EXPECT_EQ(actual.firstFrontEdge, expected.firstFrontEdge);
    EXPECT_EQ(actual.secondFrontEdge, expected.secondFrontEdge);
    EXPECT_EQ(actual.evidence.canonicalTransport, expected.evidence.canonicalTransport);
    EXPECT_EQ(actual.evidence.canonicalRelationValue,
              expected.evidence.canonicalRelationValue);
    EXPECT_EQ(actual.evidence.equivalence, expected.evidence.equivalence);
    EXPECT_EQ(actual.evidence.canonicalSelectedStep,
              expected.evidence.canonicalSelectedStep);
    EXPECT_EQ(actual.evidence.firstEndpointSpan, expected.evidence.firstEndpointSpan);
    EXPECT_EQ(actual.evidence.secondEndpointSpan, expected.evidence.secondEndpointSpan);
    EXPECT_EQ(actual.evidence.firstSideIsolationEvidence,
              expected.evidence.firstSideIsolationEvidence);
    EXPECT_EQ(actual.evidence.secondSideIsolationEvidence,
              expected.evidence.secondSideIsolationEvidence);
  }
  EXPECT_EQ(ownedA5.certificate.cellCount, originalA5.certificate.cellCount);
  EXPECT_EQ(ownedA5.certificate.occurrenceCount,
            originalA5.certificate.occurrenceCount);
  EXPECT_EQ(ownedA5.certificate.directedSideCount,
            originalA5.certificate.directedSideCount);
  EXPECT_EQ(ownedA5.certificate.ownedRelationCount,
            originalA5.certificate.ownedRelationCount);
  EXPECT_EQ(ownedA5.certificate.validatedIsolationCertificateCount,
            originalA5.certificate.validatedIsolationCertificateCount);
  EXPECT_EQ(ownedA5.certificate.exactCellOwnership,
            originalA5.certificate.exactCellOwnership);
  EXPECT_EQ(ownedA5.certificate.exactCornerOwnership,
            originalA5.certificate.exactCornerOwnership);
  EXPECT_EQ(ownedA5.certificate.exactDirectedSideCycles,
            originalA5.certificate.exactDirectedSideCycles);
  EXPECT_EQ(ownedA5.certificate.exactRelationEndpointOwnership,
            originalA5.certificate.exactRelationEndpointOwnership);
  EXPECT_EQ(ownedA5.certificate.geometricCoincidenceInferenceUsed,
            originalA5.certificate.geometricCoincidenceInferenceUsed);

  const auto originalA6 = a6->verification_records();
  const auto ownedA6 = verified->quotient().verification_records();
  EXPECT_EQ(ownedA6.records.relationCertificates,
            originalA6.records.relationCertificates);
  EXPECT_EQ(ownedA6.records.relationConsumptions,
            originalA6.records.relationConsumptions);
  EXPECT_EQ(ownedA6.records.selectedForest, originalA6.records.selectedForest);
  EXPECT_EQ(ownedA6.records.selectedPaths, originalA6.records.selectedPaths);
  EXPECT_EQ(ownedA6.records.classes, originalA6.records.classes);
  EXPECT_EQ(ownedA6.records.classedCells, originalA6.records.classedCells);
  EXPECT_EQ(ownedA6.quotientCertificate.ownedRelationCount,
            originalA6.quotientCertificate.ownedRelationCount);
  EXPECT_EQ(ownedA6.quotientCertificate.relationCertificateCount,
            originalA6.quotientCertificate.relationCertificateCount);
  EXPECT_EQ(ownedA6.quotientCertificate.consumptionCount,
            originalA6.quotientCertificate.consumptionCount);
  EXPECT_EQ(ownedA6.quotientCertificate.joiningCount,
            originalA6.quotientCertificate.joiningCount);
  EXPECT_EQ(ownedA6.quotientCertificate.cycleClosingCount,
            originalA6.quotientCertificate.cycleClosingCount);
  EXPECT_EQ(ownedA6.quotientCertificate.relationBijection,
            originalA6.quotientCertificate.relationBijection);
  EXPECT_EQ(ownedA6.quotientCertificate.exactForest,
            originalA6.quotientCertificate.exactForest);
  EXPECT_EQ(ownedA6.quotientCertificate.exactCycleConsistency,
            originalA6.quotientCertificate.exactCycleConsistency);
  EXPECT_EQ(ownedA6.quotientCertificate.exactTransitivePartition,
            originalA6.quotientCertificate.exactTransitivePartition);
  EXPECT_EQ(ownedA6.materializationCertificate.sourceCellCount,
            originalA6.materializationCertificate.sourceCellCount);
  EXPECT_EQ(ownedA6.materializationCertificate.classedCellCount,
            originalA6.materializationCertificate.classedCellCount);
  EXPECT_EQ(ownedA6.materializationCertificate.sourceOccurrenceCount,
            originalA6.materializationCertificate.sourceOccurrenceCount);
  EXPECT_EQ(ownedA6.materializationCertificate.classMemberCount,
            originalA6.materializationCertificate.classMemberCount);
  EXPECT_EQ(ownedA6.materializationCertificate.exactCellBijection,
            originalA6.materializationCertificate.exactCellBijection);
  EXPECT_EQ(ownedA6.materializationCertificate.exactOccurrencePartition,
            originalA6.materializationCertificate.exactOccurrencePartition);
  EXPECT_EQ(ownedA6.materializationCertificate.noDegenerateClassedQuad,
            originalA6.materializationCertificate.noDegenerateClassedQuad);
  ASSERT_EQ(ownedA6.closedComplexView.has_value(),
            originalA6.closedComplexView.has_value());
  if (ownedA6.closedComplexView.has_value()) {
    EXPECT_EQ(ownedA6.closedComplexView->vertices,
              originalA6.closedComplexView->vertices);
    EXPECT_EQ(ownedA6.closedComplexView->quads, originalA6.closedComplexView->quads);
    EXPECT_EQ(ownedA6.closedComplexView->edges, originalA6.closedComplexView->edges);
    EXPECT_EQ(ownedA6.closedComplexView->closed, originalA6.closedComplexView->closed);
    EXPECT_EQ(ownedA6.closedComplexView->edgeIncidenceBijection,
              originalA6.closedComplexView->edgeIncidenceBijection);
    EXPECT_EQ(ownedA6.closedComplexView->protectionLabelsCertified,
              originalA6.closedComplexView->protectionLabelsCertified);
  }

  const auto originalA7 = a7->verification_records();
  const auto ownedA7 = verified->geometry().verification_records();
  ASSERT_EQ(ownedA7.vertices.size(), originalA7.vertices.size());
  for (std::size_t i = 0; i < originalA7.vertices.size(); ++i) {
    const auto &actual = ownedA7.vertices[i];
    const auto &expected = originalA7.vertices[i];
    EXPECT_EQ(actual.quotientClass, expected.quotientClass);
    EXPECT_EQ(actual.representative, expected.representative);
    EXPECT_EQ(actual.sourcePoint.face, expected.sourcePoint.face);
    EXPECT_TRUE(actual.sourcePoint.barycentric.isApprox(
        expected.sourcePoint.barycentric, 0.0));
    EXPECT_TRUE(actual.sourcePoint.position.isApprox(expected.sourcePoint.position, 0.0));
    EXPECT_TRUE(actual.position.isApprox(expected.position, 0.0));
    EXPECT_EQ(actual.support, expected.support);
    EXPECT_EQ(actual.sourceOccurrences, expected.sourceOccurrences);
    EXPECT_EQ(actual.sourceTopologyRegions, expected.sourceTopologyRegions);
    EXPECT_EQ(actual.sourceCharts, expected.sourceCharts);
    EXPECT_EQ(actual.sourceIsolationSheets, expected.sourceIsolationSheets);
    EXPECT_EQ(actual.equivalences, expected.equivalences);
    EXPECT_EQ(actual.selectedRelationPaths, expected.selectedRelationPaths);
  }
  EXPECT_EQ(ownedA7.topology, originalA7.topology);
  EXPECT_EQ(ownedA7.sourceSupportCertificates,
            originalA7.sourceSupportCertificates);
  EXPECT_EQ(ownedA7.boundaryLoops, originalA7.boundaryLoops);
  EXPECT_EQ(ownedA7.certificate, originalA7.certificate);

  const auto projected =
      directional::pipeline::project_verified_surface_products(*verified);
  EXPECT_TRUE(projected.success);
  ASSERT_TRUE(projected.verificationReport.has_value());
  EXPECT_TRUE(projected.verificationReport->verified());
  EXPECT_EQ(projected.verificationReport->findings, verified->report().findings);

  const auto pipelineResult =
      directional::pipeline::build_authoritative_phase_front_mesh(
          fixture.mesh.V, fixture.mesh.F, fixture.network.phaseFront.product());
  ASSERT_TRUE(pipelineResult.success) << pipelineResult.failure;
  ASSERT_TRUE(pipelineResult.verificationReport.has_value());
  EXPECT_TRUE(pipelineResult.verificationReport->verified());

  auto records = a5->verification_records();
  records.cells.front().directedSides[0] =
      {records.cells.front().cornerOccurrences[0],
       records.cells.front().cornerOccurrences[2]};
  const auto rejected = directional::pipeline::SurfaceProductVerifier::verify_records_with_diagnostic_authority(
      fixture.mesh.V, fixture.mesh.F, fixture.network.phaseFront.product(),
      fixture.network.phaseFront.product().sourceTopologyRegions(), noHardFeatures,
      records, a6->verification_records(), a7->verification_records());
  EXPECT_EQ(directional::pipeline::verification_failure_message(rejected),
            "VerificationFailed:DirectedSideCycleMismatch:a5:directed-side-cycle");
}

TEST(M6CP2, AuthoritativeOptimizerProjectionStaysOnRepresentativeScope) {
  const auto &fixture = square_fixture();
  const auto produced = directional::pipeline::build_authoritative_phase_front_mesh(
      fixture.mesh.V, fixture.mesh.F, fixture.network.phaseFront.product());
  ASSERT_TRUE(produced.success) << produced.failure;
  ASSERT_EQ(produced.mesh.vertexPositions.rows(),
            static_cast<int>(produced.mesh.vertexProvenance.size()));

  directional::geometry::SurfaceOptimizationConstraints constraints;
  constraints.sourceVertices = fixture.mesh.V;
  constraints.sourceFaces = fixture.mesh.F;
  constraints.sourceNormals = fixture.mesh.faceNormals;
  constraints.sourceFieldX = Eigen::MatrixXd::Zero(fixture.mesh.F.rows(), 3);
  constraints.sourceFieldY = Eigen::MatrixXd::Zero(fixture.mesh.F.rows(), 3);
  for (int face = 0; face < fixture.mesh.F.rows(); ++face) {
    constraints.sourceFieldX.row(face) = Eigen::RowVector3d(1.0, 0.0, 0.0);
    constraints.sourceFieldY.row(face) = Eigen::RowVector3d(0.0, 1.0, 0.0);
  }
  constraints.sourceAuthority =
      &fixture.network.phaseFront.product().sourceTopologyRegions();
  constraints.constrainVerticesToProvenanceEntities = true;
  constraints.vertexProvenance = produced.mesh.vertexProvenance;
  constraints.localTargetSize = Eigen::VectorXd::Constant(fixture.mesh.V.rows(), 0.5);
  constraints.sourceVertexFaces.resize(static_cast<std::size_t>(fixture.mesh.V.rows()));
  for (int face = 0; face < fixture.mesh.F.rows(); ++face) {
    for (int corner = 0; corner < 3; ++corner) {
      const int first = fixture.mesh.F(face, corner);
      const int second = fixture.mesh.F(face, (corner + 1) % 3);
      constraints.sourceVertexFaces[static_cast<std::size_t>(first)].push_back(face);
      constraints.sourceEdgeFaces[std::minmax(first, second)].push_back(face);
    }
  }
  ASSERT_TRUE(directional::pipeline::project_surface_cell_vertex_chart_authority(
      produced.mesh.vertexLineage, static_cast<int>(produced.mesh.vertexPositions.rows()), 0U,
      constraints.vertexChartAuthority));

  int vertexSupportSeeds = 0;
  int edgeSupportSeeds = 0;
  for (const auto &lineage : produced.mesh.vertexLineage) {
    if (!lineage.sourceSupport.has_value()) continue;
    if (std::holds_alternative<directional::authority::SourceVertexSupport>(
            *lineage.sourceSupport)) ++vertexSupportSeeds;
    if (std::holds_alternative<directional::authority::SourceEdgeSupport>(
            *lineage.sourceSupport)) ++edgeSupportSeeds;
  }
  ASSERT_GT(vertexSupportSeeds, 0);
  ASSERT_GT(edgeSupportSeeds, 0);

  Eigen::MatrixXd candidates = produced.mesh.vertexPositions;
  for (int vertex = 0; vertex < candidates.rows(); ++vertex)
    candidates.row(vertex) += Eigen::RowVector3d(0.031, -0.019, 0.007);
  bool componentsOk = true;
  bool sheetsOk = true;
  std::vector<directional::geometry::SurfacePoint> projected;
  directional::geometry::surface_optimizer_detail::project_vertices(
      candidates, constraints, nullptr, nullptr, &componentsOk, &sheetsOk,
      nullptr, &projected);
  ASSERT_EQ(projected.size(), constraints.vertexProvenance.size());
  EXPECT_TRUE(componentsOk);
  EXPECT_TRUE(sheetsOk);
  for (std::size_t vertex = 0; vertex < projected.size(); ++vertex) {
    const auto &seed = constraints.vertexProvenance[vertex];
    if (!seed.valid()) continue;
    EXPECT_EQ(projected[vertex].face, seed.face);
    const auto &chartAuthority = constraints.vertexChartAuthority[vertex];
    if (!chartAuthority.retained) continue;
    const auto seedRow = directional::authority::SourceFaceId::from_index(
        seed.face, static_cast<std::size_t>(fixture.mesh.F.rows()));
    ASSERT_TRUE(seedRow.has_value());
    const auto seedSheet = constraints.sourceAuthority->sheet_for_row(seedRow.value());
    bool foundSheet = false;
    for (const auto &chart : chartAuthority.sourceCharts) {
      const auto row = constraints.sourceAuthority->row_for_topology(chart.face);
      ASSERT_TRUE(row.has_value());
      foundSheet = foundSheet ||
                   constraints.sourceAuthority->sheet_for_row(row.value()) == seedSheet;
    }
    EXPECT_TRUE(foundSheet);
  }
}

TEST(M6CP2, A7WedgeTransitionWrongRegionRejects) {
  const auto &fixture = split_isolation_fixture();
  auto a5Construction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, fixture.mesh.F, fixture.network.phaseFront.product());
  const auto *a5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &a5Construction);
  ASSERT_NE(a5, nullptr);
  auto a6Construction =
      directional::pipeline::SurfaceQuotientProducer::produce(*a5);
  ASSERT_NE(std::get_if<directional::pipeline::SurfaceQuotientProduct>(
                &a6Construction),
            nullptr);
  auto baseline = directional::pipeline::SourceAttachedGeometryProducer::produce(
      fixture.mesh.V, fixture.mesh.F, *a5,
      std::get<directional::pipeline::SurfaceQuotientProduct>(a6Construction));
  ASSERT_NE(std::get_if<directional::pipeline::SourceAttachedGeometryProduct>(
                &baseline),
            nullptr);

  auto cells = a5->cells();
  auto occurrences = a5->occurrences();
  auto relations = a5->owned_relations();
  auto bridge = std::find_if(occurrences.begin(), occurrences.end(),
                             [](const auto &occurrence) {
                               return occurrence.cornerWedgeSheets.size() > 1U;
                             });
  ASSERT_NE(bridge, occurrences.end());
  ASSERT_FALSE(bridge->cornerWedgeIsolation.empty());
  const auto wrongRegion = test_topology_region_id(
      static_cast<int>(bridge->topologyRegion.index()) + 1);
  ASSERT_NE(wrongRegion, bridge->topologyRegion);
  for (auto &transition : bridge->cornerWedgeIsolation) {
    transition.region = wrongRegion;
  }

  auto tampered = directional::pipeline::SurfaceOccurrenceComplexProducer::
      publish_records_for_validation(std::move(cells), std::move(occurrences),
                                     std::move(relations));
  const auto *tamperedA5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(&tampered);
  ASSERT_NE(tamperedA5, nullptr);
  auto tamperedA6Construction =
      directional::pipeline::SurfaceQuotientProducer::produce(*tamperedA5);
  const auto *tamperedA6 =
      std::get_if<directional::pipeline::SurfaceQuotientProduct>(
          &tamperedA6Construction);
  ASSERT_NE(tamperedA6, nullptr);
  auto rejected = directional::pipeline::SourceAttachedGeometryProducer::produce(
      fixture.mesh.V, fixture.mesh.F, *tamperedA5, *tamperedA6);
  const auto *failure =
      std::get_if<directional::pipeline::GeometryEmbeddingFailure>(&rejected);
  ASSERT_NE(failure, nullptr);
  EXPECT_EQ(failure->code,
            directional::pipeline::GeometryEmbeddingFailureCode::
                UncertifiedCrossSheetBinding);
  EXPECT_EQ(failure->site, "cross-sheet:wedge");
}

TEST(M6CP2, A7WedgeTransitionTouchWithoutConnectivityRejects) {
  const auto &fixture = split_isolation_fixture();
  auto a5Construction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, fixture.mesh.F, fixture.network.phaseFront.product());
  const auto *a5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &a5Construction);
  ASSERT_NE(a5, nullptr);
  auto a6Construction =
      directional::pipeline::SurfaceQuotientProducer::produce(*a5);
  ASSERT_NE(std::get_if<directional::pipeline::SurfaceQuotientProduct>(
                &a6Construction),
            nullptr);
  auto baseline = directional::pipeline::SourceAttachedGeometryProducer::produce(
      fixture.mesh.V, fixture.mesh.F, *a5,
      std::get<directional::pipeline::SurfaceQuotientProduct>(a6Construction));
  ASSERT_NE(std::get_if<directional::pipeline::SourceAttachedGeometryProduct>(
                &baseline),
            nullptr);

  auto cells = a5->cells();
  auto occurrences = a5->occurrences();
  auto relations = a5->owned_relations();
  auto bridge = std::find_if(occurrences.begin(), occurrences.end(),
                             [](const auto &occurrence) {
                               return occurrence.cornerWedgeSheets.size() > 1U;
                             });
  ASSERT_NE(bridge, occurrences.end());
  ASSERT_FALSE(bridge->cornerWedgeIsolation.empty());
  const auto inSet = bridge->cornerWedgeSheets.front();
  const auto outOfSet = test_isolation_sheet_id(1000);
  ASSERT_EQ(std::find(bridge->cornerWedgeSheets.begin(),
                      bridge->cornerWedgeSheets.end(), outOfSet),
            bridge->cornerWedgeSheets.end());
  for (auto &transition : bridge->cornerWedgeIsolation) {
    transition.fromSheet = inSet;
    transition.toSheet = outOfSet;
  }

  auto tampered = directional::pipeline::SurfaceOccurrenceComplexProducer::
      publish_records_for_validation(std::move(cells), std::move(occurrences),
                                     std::move(relations));
  const auto *tamperedA5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(&tampered);
  ASSERT_NE(tamperedA5, nullptr);
  auto tamperedA6Construction =
      directional::pipeline::SurfaceQuotientProducer::produce(*tamperedA5);
  const auto *tamperedA6 =
      std::get_if<directional::pipeline::SurfaceQuotientProduct>(
          &tamperedA6Construction);
  ASSERT_NE(tamperedA6, nullptr);
  auto rejected = directional::pipeline::SourceAttachedGeometryProducer::produce(
      fixture.mesh.V, fixture.mesh.F, *tamperedA5, *tamperedA6);
  const auto *failure =
      std::get_if<directional::pipeline::GeometryEmbeddingFailure>(&rejected);
  ASSERT_NE(failure, nullptr);
  EXPECT_EQ(failure->code,
            directional::pipeline::GeometryEmbeddingFailureCode::
                UncertifiedCrossSheetBinding);
  EXPECT_EQ(failure->site, "cross-sheet:wedge");
}

TEST(M6CP2, A7ThreeSheetPartialConnectivityRejects) {
  const auto &fixture = split_isolation_fixture();
  auto a5Construction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, fixture.mesh.F, fixture.network.phaseFront.product());
  const auto *a5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &a5Construction);
  ASSERT_NE(a5, nullptr);
  auto a6Construction =
      directional::pipeline::SurfaceQuotientProducer::produce(*a5);
  ASSERT_NE(std::get_if<directional::pipeline::SurfaceQuotientProduct>(
                &a6Construction),
            nullptr);
  auto baseline = directional::pipeline::SourceAttachedGeometryProducer::produce(
      fixture.mesh.V, fixture.mesh.F, *a5,
      std::get<directional::pipeline::SurfaceQuotientProduct>(a6Construction));
  ASSERT_NE(std::get_if<directional::pipeline::SourceAttachedGeometryProduct>(
                &baseline),
            nullptr);

  auto cells = a5->cells();
  auto occurrences = a5->occurrences();
  auto relations = a5->owned_relations();
  auto bridge = std::find_if(occurrences.begin(), occurrences.end(),
                             [](const auto &occurrence) {
                               return occurrence.cornerWedgeSheets.size() > 1U;
                             });
  ASSERT_NE(bridge, occurrences.end());
  ASSERT_FALSE(bridge->cornerWedgeIsolation.empty());
  const auto phantomSheet = test_isolation_sheet_id(1000);
  ASSERT_EQ(std::find(bridge->cornerWedgeSheets.begin(),
                      bridge->cornerWedgeSheets.end(), phantomSheet),
            bridge->cornerWedgeSheets.end());
  bridge->cornerWedgeSheets.push_back(phantomSheet);
  std::sort(bridge->cornerWedgeSheets.begin(), bridge->cornerWedgeSheets.end());

  auto tampered = directional::pipeline::SurfaceOccurrenceComplexProducer::
      publish_records_for_validation(std::move(cells), std::move(occurrences),
                                     std::move(relations));
  const auto *tamperedA5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(&tampered);
  ASSERT_NE(tamperedA5, nullptr);
  auto tamperedA6Construction =
      directional::pipeline::SurfaceQuotientProducer::produce(*tamperedA5);
  const auto *tamperedA6 =
      std::get_if<directional::pipeline::SurfaceQuotientProduct>(
          &tamperedA6Construction);
  ASSERT_NE(tamperedA6, nullptr);
  auto rejected = directional::pipeline::SourceAttachedGeometryProducer::produce(
      fixture.mesh.V, fixture.mesh.F, *tamperedA5, *tamperedA6);
  const auto *failure =
      std::get_if<directional::pipeline::GeometryEmbeddingFailure>(&rejected);
  ASSERT_NE(failure, nullptr);
  EXPECT_EQ(failure->code,
            directional::pipeline::GeometryEmbeddingFailureCode::
                UncertifiedCrossSheetBinding);
  EXPECT_EQ(failure->site, "cross-sheet:wedge");
}

TEST(M6CP3, A7TypedWedgeSheetMismatchRejectsCachedMembership) {
  const auto &fixture = split_isolation_fixture();
  auto a5Construction =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, fixture.mesh.F,
          fixture.network.phaseFront.product());
  const auto *a5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(
          &a5Construction);
  ASSERT_NE(a5, nullptr);
  auto a6Construction =
      directional::pipeline::SurfaceQuotientProducer::produce(*a5);
  const auto *a6 =
      std::get_if<directional::pipeline::SurfaceQuotientProduct>(
          &a6Construction);
  ASSERT_NE(a6, nullptr);
  auto baseline =
      directional::pipeline::SourceAttachedGeometryProducer::produce(
          fixture.mesh.V, fixture.mesh.F, *a5, *a6);
  ASSERT_NE(std::get_if<directional::pipeline::SourceAttachedGeometryProduct>(
                &baseline),
            nullptr);

  auto cells = a5->cells();
  auto occurrences = a5->occurrences();
  auto relations = a5->owned_relations();
  auto bridge = std::find_if(
      occurrences.begin(), occurrences.end(), [](const auto &occurrence) {
        return occurrence.cornerWedgeSheets.size() > 1U &&
               !occurrence.cornerWedgeBindings.empty();
      });
  ASSERT_NE(bridge, occurrences.end());
  const auto phantom = test_isolation_sheet_id(1000);
  ASSERT_EQ(std::find(bridge->cornerWedgeSheets.begin(),
                      bridge->cornerWedgeSheets.end(), phantom),
            bridge->cornerWedgeSheets.end());
  // The flattened cache is left unchanged. A7 must use the A5-owned face
  // binding and reject this disagreement rather than accept the cache.
  bridge->cornerWedgeBindings.front().sheet = phantom;

  auto tampered = directional::pipeline::SurfaceOccurrenceComplexProducer::
      publish_records_for_validation(std::move(cells), std::move(occurrences),
                                     std::move(relations));
  const auto *tamperedA5 =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplex>(&tampered);
  ASSERT_NE(tamperedA5, nullptr);
  auto tamperedA6Construction =
      directional::pipeline::SurfaceQuotientProducer::produce(*tamperedA5);
  const auto *tamperedA6 =
      std::get_if<directional::pipeline::SurfaceQuotientProduct>(
          &tamperedA6Construction);
  ASSERT_NE(tamperedA6, nullptr);
  const auto rejected =
      directional::pipeline::SourceAttachedGeometryProducer::produce(
          fixture.mesh.V, fixture.mesh.F, *tamperedA5, *tamperedA6);
  const auto *failure =
      std::get_if<directional::pipeline::GeometryEmbeddingFailure>(&rejected);
  ASSERT_NE(failure, nullptr);
  EXPECT_EQ(failure->code,
            directional::pipeline::GeometryEmbeddingFailureCode::
                UncertifiedCrossSheetBinding);
  EXPECT_EQ(failure->site, "cross-sheet:wedge");
}

TEST(M6CP1, A5PhaseFrontSourceFailuresKeepDistinctDiagnostics) {
  const auto &fixture = square_fixture();
  const auto &front = fixture.network.phaseFront.product();

  // SurfacePhaseFrontProduct itself rejects an empty edge set, so the A5
  // defensive empty-front branch is not constructible through public product
  // authority. Pin both the upstream fact and the preserved A5 diagnostic.
  PhaseFrontDraft emptyEdges = phase_front_draft(fixture);
  emptyEdges.edges.clear();
  const auto emptyConstruction =
      construct_phase_front_product(std::move(emptyEdges));
  const auto *emptyError =
      std::get_if<directional::geometry::SurfacePhaseFrontProductError>(
          &emptyConstruction);
  ASSERT_NE(emptyError, nullptr);
  EXPECT_EQ(emptyError->code,
            directional::geometry::SurfacePhaseFrontProductErrorCode::
                EmptyEdges);
  EXPECT_STREQ(
      directional::pipeline::surface_occurrence_complex_error_name(
          directional::pipeline::SurfaceOccurrenceComplexErrorCode::
              MissingAuthoritativePhaseFront),
      "MissingAuthoritativePhaseFront");

  Eigen::MatrixXi wrongFaceCount =
      fixture.mesh.F.topRows(fixture.mesh.F.rows() - 1);
  auto sourceRejected =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, wrongFaceCount, front);
  const auto *sourceError =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplexError>(
          &sourceRejected);
  ASSERT_NE(sourceError, nullptr);
  EXPECT_EQ(sourceError->code,
            directional::pipeline::SurfaceOccurrenceComplexErrorCode::
                InvalidAuthoritativePhaseFrontSource);
  const auto sourceAdapter =
      directional::pipeline::build_authoritative_phase_front_mesh(
          fixture.mesh.V, wrongFaceCount, front);
  EXPECT_FALSE(sourceAdapter.success);
  EXPECT_EQ(sourceAdapter.failure, "InvalidAuthoritativePhaseFrontSource");

  Eigen::MatrixXi reorderedFaces = fixture.mesh.F;
  ASSERT_GE(reorderedFaces.rows(), 2);
  const Eigen::RowVectorXi firstFace = reorderedFaces.row(0);
  reorderedFaces.row(0) = reorderedFaces.row(1);
  reorderedFaces.row(1) = firstFace;
  auto chartRejected =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, reorderedFaces, front);
  const auto *chartError =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplexError>(
          &chartRejected);
  ASSERT_NE(chartError, nullptr);
  EXPECT_EQ(chartError->code,
            directional::pipeline::SurfaceOccurrenceComplexErrorCode::
                InvalidAuthoritativeSourceChartTransitions);
  const auto chartAdapter =
      directional::pipeline::build_authoritative_phase_front_mesh(
          fixture.mesh.V, reorderedFaces, front);
  EXPECT_FALSE(chartAdapter.success);
  EXPECT_EQ(chartAdapter.failure,
            "InvalidAuthoritativeSourceChartTransitions");
}

} // namespace

namespace {

directional::pipeline::VerificationFailure m6cp3_wedge_region_owner_failure(
    const directional::authority::OccurrenceId occurrence) {
  directional::pipeline::VerificationFailure expected;
  expected.code =
      directional::pipeline::VerificationFailureCode::SourceIncidenceMismatch;
  expected.locus.stage = directional::pipeline::VerificationStage::A5;
  expected.locus.cell = occurrence.cell();
  expected.locus.occurrence = occurrence;
  expected.locus.site = "a5:wedge-region-owner";
  return expected;
}

TEST(M6CP3, VerifierRejectsOccurrenceRegionOwnerMismatch) {
  auto records = make_m6cp2_verification_fixture(overlap_fixture());
  ASSERT_TRUE(verify_m6cp2_records(records).verified());
  const auto &source =
      records.fixture->network.phaseFront.product().sourceTopologyRegions();
  ASSERT_GE(source.regions().size(), 2U);
  ASSERT_GT(records.a5.occurrences.size(), 1U);
  auto occurrence = std::find_if(
      records.a5.occurrences.begin(), records.a5.occurrences.end(),
      [](const auto &candidate) {
        return !candidate.cornerWedgeBindings.empty() &&
               candidate.cornerWedgeIsolation.empty();
      });
  ASSERT_NE(occurrence, records.a5.occurrences.end());
  const auto originalRegion = occurrence->topologyRegion;
  ASSERT_LT(originalRegion.index(), source.regions().size());
  ASSERT_EQ(source.regions()[originalRegion.index()].id(), originalRegion);
  for (const auto &binding : occurrence->cornerWedgeBindings) {
    const auto row = source.row_for_topology(binding.face);
    ASSERT_TRUE(row.has_value());
    ASSERT_EQ(source.region_for_row(row.value()), originalRegion);
  }
  const auto wrongOwner = std::find_if(
      source.regions().begin(), source.regions().end(),
      [&](const auto &region) { return region.id() != originalRegion; });
  ASSERT_NE(wrongOwner, source.regions().end());
  ASSERT_LT(wrongOwner->id().index(), source.regions().size());
  ASSERT_NE(wrongOwner->id(), originalRegion);
  const auto expected = m6cp3_wedge_region_owner_failure(occurrence->id);

  // Change one record field: all source, support, wedge, A6 and A7 bytes remain
  // those of the producer-built positive control.
  occurrence->topologyRegion = wrongOwner->id();
  const auto rejected = verify_m6cp2_records(records);
  ASSERT_EQ(rejected.findings.size(), 1U);
  EXPECT_EQ(rejected.findings.front(), expected);

  const auto firstId = records.a5.occurrences.front().id;
  std::reverse(records.a5.occurrences.begin(), records.a5.occurrences.end());
  ASSERT_NE(records.a5.occurrences.front().id, firstId);
  EXPECT_EQ(verify_m6cp2_records(records).findings, rejected.findings);
}

TEST(M6CP3, VerifierRejectsOutOfRangeOccurrenceRegionOwner) {
  auto records = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_TRUE(verify_m6cp2_records(records).verified());
  const auto &source =
      records.fixture->network.phaseFront.product().sourceTopologyRegions();
  ASSERT_FALSE(source.regions().empty());
  ASSERT_FALSE(records.a5.occurrences.empty());
  auto occurrence = std::find_if(
      records.a5.occurrences.begin(), records.a5.occurrences.end(),
      [](const auto &candidate) {
        return !candidate.cornerWedgeBindings.empty() &&
               candidate.cornerWedgeIsolation.empty();
      });
  ASSERT_NE(occurrence, records.a5.occurrences.end());
  ASSERT_LT(occurrence->topologyRegion.index(), source.regions().size());
  for (const auto &binding : occurrence->cornerWedgeBindings) {
    const auto row = source.row_for_topology(binding.face);
    ASSERT_TRUE(row.has_value());
    ASSERT_EQ(source.region_for_row(row.value()), occurrence->topologyRegion);
  }
  ASSERT_LT(source.regions().size(),
            static_cast<std::size_t>(std::numeric_limits<int>::max()));
  const auto missingOwner =
      test_topology_region_id(static_cast<int>(source.regions().size()));
  ASSERT_GE(missingOwner.index(), source.regions().size());
  ASSERT_NE(missingOwner, occurrence->topologyRegion);
  const auto expected = m6cp3_wedge_region_owner_failure(occurrence->id);

  occurrence->topologyRegion = missingOwner;
  directional::pipeline::VerificationReport rejected;
  ASSERT_NO_THROW(rejected = verify_m6cp2_records(records));
  ASSERT_EQ(rejected.findings.size(), 1U);
  EXPECT_EQ(rejected.findings.front(), expected);
}

TEST(M6CP3, VerifierRejectsEmptyCornerWedgeAuthority) {
  auto records = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_TRUE(verify_m6cp2_records(records).verified());
  const auto &source =
      records.fixture->network.phaseFront.product().sourceTopologyRegions();
  ASSERT_FALSE(records.a5.occurrences.empty());
  auto occurrence = std::find_if(
      records.a5.occurrences.begin(), records.a5.occurrences.end(),
      [](const auto &candidate) {
        return !candidate.cornerWedgeBindings.empty() &&
               !candidate.cornerWedgeSheets.empty() &&
               candidate.cornerWedgeIsolation.empty();
      });
  ASSERT_NE(occurrence, records.a5.occurrences.end());
  ASSERT_LT(occurrence->topologyRegion.index(), source.regions().size());
  for (const auto &binding : occurrence->cornerWedgeBindings) {
    const auto row = source.row_for_topology(binding.face);
    ASSERT_TRUE(row.has_value());
    ASSERT_EQ(source.region_for_row(row.value()), occurrence->topologyRegion);
  }
  const auto expected = m6cp3_wedge_region_owner_failure(occurrence->id);

  // Clear both projections to expose the empty/empty equality that previously
  // passed a5:wedge-bindings. No source, support, owner, A6 or A7 record changes.
  occurrence->cornerWedgeBindings.clear();
  occurrence->cornerWedgeSheets.clear();
  const auto rejected = verify_m6cp2_records(records);
  ASSERT_EQ(rejected.findings.size(), 1U);
  EXPECT_EQ(rejected.findings.front(), expected);
}

TEST(M6CP3, VerifierPreservesRegionBindingUnderSourceFacePermutation) {
  const auto &baselineFixture = square_fixture();
  const auto permutedFixture = make_square_fixture_with_reversed_source_face_rows();
  ASSERT_EQ(baselineFixture.mesh.V.rows(), permutedFixture.mesh.V.rows());
  ASSERT_EQ(baselineFixture.mesh.V.cols(), permutedFixture.mesh.V.cols());
  ASSERT_TRUE((baselineFixture.mesh.V.array() ==
               permutedFixture.mesh.V.array()).all());
  ASSERT_EQ(baselineFixture.mesh.F.rows(), permutedFixture.mesh.F.rows());
  ASSERT_EQ(baselineFixture.mesh.F.cols(), permutedFixture.mesh.F.cols());
  ASSERT_GE(baselineFixture.mesh.F.rows(), 2);
  int movedRows = 0;
  for (int row = 0; row < baselineFixture.mesh.F.rows(); ++row) {
    const Eigen::Index originalRow = baselineFixture.mesh.F.rows() - row - 1;
    ASSERT_TRUE((permutedFixture.mesh.F.row(row).array() ==
                 baselineFixture.mesh.F.row(originalRow).array()).all());
    if (!(permutedFixture.mesh.F.row(row).array() ==
          baselineFixture.mesh.F.row(row).array()).all()) ++movedRows;
  }
  ASSERT_EQ(movedRows, baselineFixture.mesh.F.rows());

  const auto baseline = make_m6cp2_verification_fixture(baselineFixture);
  const auto permuted = make_m6cp2_verification_fixture(permutedFixture);
  ASSERT_TRUE(verify_m6cp2_records(baseline).verified());
  ASSERT_TRUE(verify_m6cp2_records(permuted).verified());

  // This independently compares source support and wedge ownership, including
  // multiplicity. It is not a claim of complete vertex/quotient identity.
  using SignatureEntry = std::tuple<
      directional::authority::SourceSupport,
      directional::authority::TopologyRegionId,
      std::vector<directional::authority::SourceFaceTopologyKey>>;
  std::array<std::vector<SignatureEntry>, 2> signatures;
  const std::array<const M6CP2VerificationFixture *, 2> runs{
      &baseline, &permuted};
  for (std::size_t run = 0; run < runs.size(); ++run) {
    const auto &records = *runs[run];
    const auto &source =
        records.fixture->network.phaseFront.product().sourceTopologyRegions();
    ASSERT_FALSE(source.regions().empty());
    ASSERT_FALSE(records.a5.occurrences.empty());
    for (const auto &occurrence : records.a5.occurrences) {
      ASSERT_FALSE(occurrence.cornerWedgeBindings.empty());
      ASSERT_LT(occurrence.topologyRegion.index(), source.regions().size());
      ASSERT_EQ(source.regions()[occurrence.topologyRegion.index()].id(),
                occurrence.topologyRegion);
      std::vector<directional::authority::SourceFaceTopologyKey> wedgeFaces;
      for (const auto &binding : occurrence.cornerWedgeBindings) {
        const auto row = source.row_for_topology(binding.face);
        ASSERT_TRUE(row.has_value());
        ASSERT_EQ(source.region_for_row(row.value()), occurrence.topologyRegion);
        wedgeFaces.push_back(binding.face);
      }
      std::sort(wedgeFaces.begin(), wedgeFaces.end());
      signatures[run].emplace_back(occurrence.support, occurrence.topologyRegion,
                                   std::move(wedgeFaces));
    }
    ASSERT_EQ(signatures[run].size(), records.a5.occurrences.size());
    std::sort(signatures[run].begin(), signatures[run].end());
  }
  ASSERT_FALSE(signatures[0].empty());
  ASSERT_EQ(signatures[0].size(), signatures[1].size());
  EXPECT_EQ(signatures[0], signatures[1]);
}


TEST(M6CP3, VerifierRejectsForeignRegionAfterValidWedgeBinding) {
  auto records = make_m6cp2_verification_fixture(hard_rail_fixture());
  ASSERT_TRUE(verify_m6cp2_records(records).verified());
  const auto &source =
      records.fixture->network.phaseFront.product().sourceTopologyRegions();
  ASSERT_GE(source.regions().size(), 2U);
  ASSERT_FALSE(records.a6.records.classes.empty());
  std::map<directional::authority::OccurrenceId,
           directional::pipeline::SurfaceOccurrence *> byId;
  for (auto &occurrence : records.a5.occurrences) {
    ASSERT_TRUE(byId.emplace(occurrence.id, &occurrence).second);
  }

  directional::pipeline::SurfaceOccurrence *victim = nullptr;
  const directional::pipeline::SurfaceOccurrence *donor = nullptr;
  const directional::pipeline::SurfaceQuotientClass *owningClass = nullptr;
  for (const auto &quotientClass : records.a6.records.classes) {
    for (const auto first : quotientClass.members) {
      const auto firstEntry = byId.find(first);
      ASSERT_NE(firstEntry, byId.end());
      auto *candidate = firstEntry->second;
      if (candidate->cornerWedgeBindings.empty() ||
          !candidate->cornerWedgeIsolation.empty()) continue;
      for (const auto second : quotientClass.members) {
        const auto secondEntry = byId.find(second);
        ASSERT_NE(secondEntry, byId.end());
        const auto *other = secondEntry->second;
        if (other->topologyRegion == candidate->topologyRegion ||
            other->support != candidate->support ||
            other->cornerWedgeBindings.empty()) continue;
        victim = candidate;
        donor = other;
        owningClass = &quotientClass;
        break;
      }
      if (victim != nullptr) break;
    }
    if (victim != nullptr) break;
  }
  ASSERT_NE(victim, nullptr);
  ASSERT_NE(donor, nullptr);
  ASSERT_NE(owningClass, nullptr);
  ASSERT_NE(victim->id, donor->id);
  ASSERT_EQ(victim->support, donor->support);
  ASSERT_NE(victim->topologyRegion, donor->topologyRegion);
  ASSERT_LT(victim->topologyRegion.index(), source.regions().size());
  ASSERT_LT(donor->topologyRegion.index(), source.regions().size());
  ASSERT_NE(std::find(owningClass->members.begin(), owningClass->members.end(),
                      victim->id), owningClass->members.end());
  ASSERT_NE(std::find(owningClass->members.begin(), owningClass->members.end(),
                      donor->id), owningClass->members.end());
  ASSERT_TRUE(victim->cornerWedgeIsolation.empty());
  const auto originalBindings = victim->cornerWedgeBindings;
  ASSERT_FALSE(originalBindings.empty());
  for (const auto &binding : originalBindings) {
    const auto row = source.row_for_topology(binding.face);
    ASSERT_TRUE(row.has_value());
    ASSERT_EQ(source.region_for_row(row.value()), victim->topologyRegion);
    ASSERT_EQ(source.sheet_for_row(row.value()), binding.sheet);
  }
  const auto foreignBinding = donor->cornerWedgeBindings.front();
  const auto foreignRow = source.row_for_topology(foreignBinding.face);
  ASSERT_TRUE(foreignRow.has_value());
  ASSERT_EQ(source.region_for_row(foreignRow.value()), donor->topologyRegion);
  ASSERT_NE(source.region_for_row(foreignRow.value()), victim->topologyRegion);
  ASSERT_EQ(source.sheet_for_row(foreignRow.value()), foreignBinding.sheet);

  // Independently establish elementary support incidence for the copied face.
  const auto &faceVertices = foreignBinding.face.vertices();
  const auto contains = [&](const directional::authority::SourceVertexId vertex) {
    return std::find(faceVertices.begin(), faceVertices.end(), vertex) !=
           faceVertices.end();
  };
  bool supportIncident = false;
  if (const auto *vertex =
          std::get_if<directional::authority::SourceVertexSupport>(&victim->support)) {
    supportIncident = contains(vertex->vertex);
  } else if (const auto *edge =
                 std::get_if<directional::authority::SourceEdgeSupport>(
                     &victim->support)) {
    supportIncident = contains(edge->edge.first()) && contains(edge->edge.second());
  } else if (const auto *face =
                 std::get_if<directional::authority::SourceFaceInteriorSupport>(
                     &victim->support)) {
    supportIncident = face->face == foreignBinding.face;
  }
  ASSERT_TRUE(supportIncident);
  const auto expected = m6cp3_wedge_region_owner_failure(victim->id);

  // Keep the valid first binding and its entire prefix. Only the appended
  // foreign binding and the corresponding sheet projection change; all A6/A7
  // records and the occurrence's claimed region remain the positive control.
  victim->cornerWedgeBindings.push_back(foreignBinding);
  victim->cornerWedgeSheets.clear();
  for (const auto &binding : victim->cornerWedgeBindings) {
    victim->cornerWedgeSheets.push_back(binding.sheet);
  }
  std::sort(victim->cornerWedgeSheets.begin(), victim->cornerWedgeSheets.end());
  victim->cornerWedgeSheets.erase(
      std::unique(victim->cornerWedgeSheets.begin(), victim->cornerWedgeSheets.end()),
      victim->cornerWedgeSheets.end());
  ASSERT_EQ(victim->cornerWedgeBindings.size(), originalBindings.size() + 1U);
  ASSERT_TRUE(std::equal(originalBindings.begin(), originalBindings.end(),
                         victim->cornerWedgeBindings.begin()));
  ASSERT_EQ(victim->cornerWedgeBindings.front(), originalBindings.front());
  ASSERT_EQ(victim->cornerWedgeBindings.back(), foreignBinding);
  const auto rejected = verify_m6cp2_records(records);
  ASSERT_EQ(rejected.findings.size(), 1U);
  EXPECT_EQ(rejected.findings.front(), expected);
}

} // namespace

namespace {

directional::pipeline::VerificationFailure m6cp3_wedge_chart_owner_failure(
    const directional::authority::OccurrenceId occurrence) {
  directional::pipeline::VerificationFailure expected;
  expected.code =
      directional::pipeline::VerificationFailureCode::SourceIncidenceMismatch;
  expected.locus.stage = directional::pipeline::VerificationStage::A5;
  expected.locus.cell = occurrence.cell();
  expected.locus.occurrence = occurrence;
  expected.locus.site = "a5:wedge-chart-owner";
  return expected;
}

TEST(M6CP3, VerifierRejectsWedgeChartIdSubstitution) {
  const auto baseline = make_m6cp2_verification_fixture(hard_rail_fixture());
  ASSERT_TRUE(verify_m6cp2_records(baseline).verified());
  ASSERT_FALSE(baseline.a5.occurrences.empty());
  std::set<directional::authority::FieldChartId> actualCharts;
  for (const auto &occurrence : baseline.a5.occurrences)
    for (const auto &binding : occurrence.cornerWedgeBindings)
      actualCharts.insert(binding.chart.chart);
  ASSERT_EQ(actualCharts.size(), 2U);
  const auto victim = std::find_if(
      baseline.a5.occurrences.begin(), baseline.a5.occurrences.end(),
      [](const auto &occurrence) { return !occurrence.cornerWedgeBindings.empty(); });
  ASSERT_NE(victim, baseline.a5.occurrences.end());
  const auto original = victim->cornerWedgeBindings.front();
  const auto other = std::find_if(actualCharts.begin(), actualCharts.end(),
      [&](const auto chart) { return chart != original.chart.chart; });
  ASSERT_NE(other, actualCharts.end());
  const auto absent = directional::authority::FieldChartId::from_index(2, 3U);
  ASSERT_TRUE(absent.has_value());
  ASSERT_FALSE(actualCharts.contains(absent.value()));
  const auto victimIndex = static_cast<std::size_t>(
      std::distance(baseline.a5.occurrences.begin(), victim));
  const auto expected = m6cp3_wedge_chart_owner_failure(victim->id);

  for (const auto wrongChart : {*other, absent.value()}) {
    auto records = baseline;
    auto &binding = records.a5.occurrences[victimIndex].cornerWedgeBindings.front();
    binding.chart.chart = wrongChart;
    ASSERT_EQ(binding.face, original.face);
    ASSERT_EQ(binding.sheet, original.sheet);
    ASSERT_EQ(binding.chart.face, original.chart.face);
    const auto rejected = verify_m6cp2_records(records);
    ASSERT_EQ(rejected.findings.size(), 1U);
    EXPECT_EQ(rejected.findings.front(), expected);
    std::reverse(records.a5.occurrences.begin(), records.a5.occurrences.end());
    EXPECT_EQ(verify_m6cp2_records(records).findings, rejected.findings);
  }
}

TEST(M6CP3, VerifierRejectsWedgeChartFaceSubstitution) {
  auto records = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_TRUE(verify_m6cp2_records(records).verified());
  const auto &source =
      records.fixture->network.phaseFront.product().sourceTopologyRegions();
  ASSERT_EQ(source.face_count(), 2U);
  const auto occurrence = std::find_if(
      records.a5.occurrences.begin(), records.a5.occurrences.end(),
      [](const auto &candidate) { return !candidate.cornerWedgeBindings.empty(); });
  ASSERT_NE(occurrence, records.a5.occurrences.end());
  const auto original = occurrence->cornerWedgeBindings.front();
  const auto row = source.row_for_topology(original.face);
  ASSERT_TRUE(row.has_value());
  const auto otherRow = directional::authority::SourceFaceId::from_index(
      row->index() == 0U ? 1 : 0, source.face_count());
  ASSERT_TRUE(otherRow.has_value());
  const auto otherFace = source.topology_for_row(otherRow.value());
  ASSERT_NE(otherFace, original.face);
  ASSERT_EQ(source.region_for_row(otherRow.value()), occurrence->topologyRegion);
  const auto expected = m6cp3_wedge_chart_owner_failure(occurrence->id);

  // A different actual source face in the same chart is still the wrong
  // projection chart for this binding. No support, sheet, owner or face changes.
  occurrence->cornerWedgeBindings.front().chart.face = otherFace;
  ASSERT_EQ(occurrence->cornerWedgeBindings.front().face, original.face);
  ASSERT_EQ(occurrence->cornerWedgeBindings.front().chart.chart, original.chart.chart);
  const auto rejected = verify_m6cp2_records(records);
  ASSERT_EQ(rejected.findings.size(), 1U);
  EXPECT_EQ(rejected.findings.front(), expected);
}

TEST(M6CP3, VerifierRejectsLaterWedgeChartAfterValidPrefix) {
  auto records = make_m6cp2_verification_fixture(split_isolation_fixture());
  ASSERT_TRUE(verify_m6cp2_records(records).verified());
  const auto occurrence = std::find_if(
      records.a5.occurrences.begin(), records.a5.occurrences.end(),
      [](const auto &candidate) {
        return candidate.cornerWedgeBindings.size() >= 2U &&
               candidate.cornerWedgeSheets.size() >= 2U;
      });
  ASSERT_NE(occurrence, records.a5.occurrences.end());
  const auto originalBindings = occurrence->cornerWedgeBindings;
  const auto &source =
      records.fixture->network.phaseFront.product().sourceTopologyRegions();
  const auto onlyChart = directional::authority::FieldChartId::from_index(0, 1U);
  const auto absentChart = directional::authority::FieldChartId::from_index(1, 2U);
  ASSERT_TRUE(onlyChart.has_value());
  ASSERT_TRUE(absentChart.has_value());
  for (const auto &binding : originalBindings) {
    const auto row = source.row_for_topology(binding.face);
    ASSERT_TRUE(row.has_value());
    ASSERT_EQ(source.region_for_row(row.value()), occurrence->topologyRegion);
    ASSERT_EQ(source.sheet_for_row(row.value()), binding.sheet);
    ASSERT_EQ(binding.chart.face, binding.face);
    ASSERT_EQ(binding.chart.chart, onlyChart.value());
  }
  const auto expected = m6cp3_wedge_chart_owner_failure(occurrence->id);
  occurrence->cornerWedgeBindings.back().chart.chart = absentChart.value();
  ASSERT_TRUE(std::equal(originalBindings.begin(), std::prev(originalBindings.end()),
                         occurrence->cornerWedgeBindings.begin()));
  ASSERT_EQ(occurrence->cornerWedgeBindings.front(), originalBindings.front());
  const auto rejected = verify_m6cp2_records(records);
  ASSERT_EQ(rejected.findings.size(), 1U);
  EXPECT_EQ(rejected.findings.front(), expected);
}

TEST(M6CP3, VerifierPreservesWedgeChartsUnderSourceFacePermutation) {
  const auto &baselineFixture = square_fixture();
  const auto permutedFixture = make_square_fixture_with_reversed_source_face_rows();
  ASSERT_EQ(baselineFixture.mesh.F.rows(), 2);
  ASSERT_EQ(permutedFixture.mesh.F.rows(), 2);
  ASSERT_TRUE((baselineFixture.mesh.V.array() == permutedFixture.mesh.V.array()).all());
  for (int row = 0; row < 2; ++row) {
    ASSERT_TRUE((permutedFixture.mesh.F.row(row).array() ==
                 baselineFixture.mesh.F.row(1 - row).array()).all());
    ASSERT_FALSE((permutedFixture.mesh.F.row(row).array() ==
                  baselineFixture.mesh.F.row(row).array()).all());
  }
  const auto baseline = make_m6cp2_verification_fixture(baselineFixture);
  const auto permuted = make_m6cp2_verification_fixture(permutedFixture);
  const auto onlyChart = directional::authority::FieldChartId::from_index(0, 1U);
  ASSERT_TRUE(onlyChart.has_value());
  using Entry = std::tuple<directional::authority::SourceSupport,
      directional::authority::TopologyRegionId,
      std::vector<directional::geometry::SourceProjectionChart>>;
  std::array<std::vector<Entry>, 2> signatures;
  const std::array<const M6CP2VerificationFixture *, 2> runs{&baseline, &permuted};
  for (std::size_t run = 0; run < runs.size(); ++run) {
    const auto &records = *runs[run];
    ASSERT_TRUE(records.fixture->network.phaseFront.product().hardFeatureEdges().empty());
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    ASSERT_FALSE(records.a5.occurrences.empty());
    bool multiFaceWedge = false;
    for (const auto &occurrence : records.a5.occurrences) {
      ASSERT_FALSE(occurrence.cornerWedgeBindings.empty());
      std::vector<directional::geometry::SourceProjectionChart> charts;
      for (const auto &binding : occurrence.cornerWedgeBindings) {
        EXPECT_EQ(binding.chart,
            directional::geometry::SourceProjectionChart(onlyChart.value(), binding.face));
        charts.push_back(binding.chart);
      }
      multiFaceWedge = multiFaceWedge || charts.size() > 1U;
      std::sort(charts.begin(), charts.end());
      signatures[run].emplace_back(occurrence.support, occurrence.topologyRegion,
                                   std::move(charts));
    }
    EXPECT_TRUE(multiFaceWedge);
    std::sort(signatures[run].begin(), signatures[run].end());
  }
  EXPECT_EQ(signatures[0], signatures[1]);
}

TEST(M6CP3, VerifierUsesPhaseFrontChartBarriersAcrossCallRoutes) {
  const auto &fixture = hard_rail_fixture();
  const auto &front = fixture.network.phaseFront.product();
  const auto &source = front.sourceTopologyRegions();
  const std::set<directional::authority::SourceEdgeTopologyKey> expectedHard{
      test_source_edge_topology(1, 4, 9U), test_source_edge_topology(4, 7, 9U)};
  ASSERT_EQ(front.hardFeatureEdges(), expectedHard);
  ASSERT_EQ(fixture.mesh.F.rows(), 8);
  ASSERT_EQ(source.face_count(), 8U);
  const auto baseline = make_m6cp2_verification_fixture(fixture);

  // Independent fixture oracle: the two midline barriers separate the exact
  // left and right four-triangle sets. No graph or A5 chart label supplies them.
  const std::array<std::set<std::array<int, 3>>, 2> faceTriples{
      std::set<std::array<int, 3>>{
          {{0, 1, 4}}, {{0, 3, 4}}, {{3, 4, 7}}, {{3, 6, 7}}},
      std::set<std::array<int, 3>>{
          {{1, 2, 5}}, {{1, 4, 5}}, {{4, 5, 8}}, {{4, 7, 8}}}};
  std::array<std::vector<directional::geometry::SourceChartComponentMemberIdentity>, 2>
      members;
  for (int face = 0; face < fixture.mesh.F.rows(); ++face) {
    std::array<int, 3> vertices{{fixture.mesh.F(face, 0), fixture.mesh.F(face, 1),
                                fixture.mesh.F(face, 2)}};
    std::sort(vertices.begin(), vertices.end());
    const bool left = faceTriples[0].contains(vertices);
    const bool right = faceTriples[1].contains(vertices);
    ASSERT_NE(left, right);
    const auto row = directional::authority::SourceFaceId::from_index(face, source.face_count());
    ASSERT_TRUE(row.has_value());
    members[left ? 0U : 1U].push_back({source.component_for_row(row.value()),
        source.sheet_for_row(row.value()), source.topology_for_row(row.value())});
  }
  for (auto &component : members) {
    ASSERT_EQ(component.size(), 4U);
    std::sort(component.begin(), component.end());
    ASSERT_EQ(std::adjacent_find(component.begin(), component.end()), component.end());
  }
  // Both sides are in one connected source component; barriers alone split
  // their charts. FieldChartId ordering is the frozen lexicographic member order.
  const auto sourceComponent = members.front().front().component;
  for (const auto &component : members)
    for (const auto &member : component) ASSERT_EQ(member.component, sourceComponent);
  std::sort(members.begin(), members.end());
  std::map<directional::authority::SourceFaceTopologyKey,
           directional::authority::FieldChartId> expectedChartByFace;
  for (std::size_t chart = 0; chart < members.size(); ++chart) {
    const auto id = directional::authority::FieldChartId::from_index(
        static_cast<int>(chart), members.size());
    ASSERT_TRUE(id.has_value());
    for (const auto &member : members[chart])
      ASSERT_TRUE(expectedChartByFace.emplace(member.face, id.value()).second);
  }
  std::set<directional::authority::FieldChartId> consumedCharts;
  std::vector<directional::pipeline::VerificationFailure> expectedEmptyFailures;
  const auto emptyFeatureChart = directional::authority::FieldChartId::from_index(0, 1U);
  ASSERT_TRUE(emptyFeatureChart.has_value());
  for (const auto &occurrence : baseline.a5.occurrences) {
    ASSERT_FALSE(occurrence.cornerWedgeBindings.empty());
    bool differsWithoutBarriers = false;
    for (const auto &binding : occurrence.cornerWedgeBindings) {
      const auto expected = expectedChartByFace.find(binding.face);
      ASSERT_NE(expected, expectedChartByFace.end());
      EXPECT_EQ(binding.chart,
          directional::geometry::SourceProjectionChart(expected->second, binding.face));
      consumedCharts.insert(expected->second);
      differsWithoutBarriers = differsWithoutBarriers || expected->second != emptyFeatureChart.value();
    }
    if (differsWithoutBarriers)
      expectedEmptyFailures.push_back(m6cp3_wedge_chart_owner_failure(occurrence.id));
  }
  ASSERT_EQ(consumedCharts.size(), 2U);
  ASSERT_FALSE(expectedEmptyFailures.empty());
  std::sort(expectedEmptyFailures.begin(), expectedEmptyFailures.end());

  directional::geometry::SourceChartTransitionBuildTally tally;
  directional::pipeline::VerificationReport direct;
  {
    directional::geometry::ScopedSourceChartTransitionBuildTally scoped(tally);
    direct = verify_m6cp2_records(baseline);
  }
  ASSERT_TRUE(direct.verified());
  EXPECT_EQ(tally.boundBuilds, 1U);
  EXPECT_EQ(tally.faceRows, 8U);
  EXPECT_EQ(tally.distinctEdges, 16U);
  const std::set<directional::authority::SourceEdgeTopologyKey> noHardFeatures;
  const auto omitted = directional::pipeline::SurfaceProductVerifier::verify_records_with_diagnostic_authority(
      fixture.mesh.V, fixture.mesh.F, front, source, noHardFeatures,
      baseline.a5, baseline.a6, baseline.a7);
  EXPECT_EQ(omitted.findings, expectedEmptyFailures);

  const auto publicResult = directional::pipeline::build_authoritative_phase_front_mesh(
      fixture.mesh.V, fixture.mesh.F, front);
  ASSERT_TRUE(publicResult.success) << publicResult.failure;
  ASSERT_TRUE(publicResult.verificationReport.has_value());
  EXPECT_TRUE(publicResult.verificationReport->verified());
  directional::pipeline::AuthoritativePhaseFrontDiagnostics diagnostics;
  const auto diagnosticResult =
      directional::pipeline::build_authoritative_phase_front_mesh_with_diagnostics(
          fixture.mesh.V, fixture.mesh.F, front, diagnostics);
  ASSERT_TRUE(diagnosticResult.success) << diagnosticResult.failure;
  ASSERT_TRUE(diagnosticResult.verificationReport.has_value());
  EXPECT_TRUE(diagnosticResult.verificationReport->verified());
  ASSERT_NE(diagnostics.occurrenceComplex, nullptr);
  ASSERT_NE(diagnostics.quotientProduct, nullptr);
  ASSERT_NE(diagnostics.sourceAttachedGeometry, nullptr);
  EXPECT_EQ(publicResult.mesh.quads, diagnosticResult.mesh.quads);
  ASSERT_EQ(publicResult.mesh.vertexPositions.rows(), diagnosticResult.mesh.vertexPositions.rows());
  ASSERT_EQ(publicResult.mesh.vertexPositions.cols(), diagnosticResult.mesh.vertexPositions.cols());
  EXPECT_TRUE((publicResult.mesh.vertexPositions.array() ==
               diagnosticResult.mesh.vertexPositions.array()).all());
}

} // namespace

namespace {

directional::pipeline::VerificationFailure m6cp3_wedge_chart_component_failure(
    const directional::authority::OccurrenceId occurrence) {
  auto expected = m6cp3_wedge_chart_owner_failure(occurrence);
  expected.locus.site = "a5:wedge-chart-component";
  return expected;
}

TEST(M6CP3, VerifierRejectsMalformedWedgeChartComponentIdentity) {
  const auto baseline = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_TRUE(verify_m6cp2_records(baseline).verified());
  ASSERT_FALSE(baseline.a5.occurrences.empty());
  const auto &victim = baseline.a5.occurrences.front();
  const auto original = victim.chartComponent;
  ASSERT_TRUE(original.valid);
  ASSERT_EQ(original.members.size(), 2U);
  ASSERT_TRUE(std::is_sorted(original.members.begin(), original.members.end()));
  ASSERT_NE(original.members.front(), original.members.back());
  const auto wrongComponent = directional::authority::SourceComponentId::from_index(1, 2U);
  const auto wrongSheet = directional::authority::IsolationSheetId::from_index(1, 2U);
  const auto v1 = directional::authority::SourceVertexId::from_index(1, 4U);
  const auto v2 = directional::authority::SourceVertexId::from_index(2, 4U);
  const auto v3 = directional::authority::SourceVertexId::from_index(3, 4U);
  ASSERT_TRUE(wrongComponent.has_value());
  ASSERT_TRUE(wrongSheet.has_value());
  ASSERT_TRUE(v1.has_value());
  ASSERT_TRUE(v2.has_value());
  ASSERT_TRUE(v3.has_value());
  const auto absentFace = directional::authority::SourceFaceTopologyKey::make(
      {v1.value(), v2.value(), v3.value()});
  ASSERT_TRUE(absentFace.has_value());
  const auto &source = baseline.fixture->network.phaseFront.product().sourceTopologyRegions();
  ASSERT_FALSE(source.row_for_topology(absentFace.value()).has_value());
  for (const auto &member : original.members) {
    ASSERT_NE(member.component, wrongComponent.value());
    ASSERT_NE(member.sheet, wrongSheet.value());
  }

  std::vector<directional::geometry::SourceChartComponentIdentity> mutations(8U, original);
  const std::array<const char *, 8> names{
      "invalid-flag", "empty", "omitted-member", "duplicate-member",
      "reordered-members", "wrong-source-component", "wrong-sheet", "wrong-face"};
  mutations[0].valid = false;
  mutations[1].members.clear();
  mutations[2].members.pop_back();
  mutations[3].members.push_back(original.members.back());
  std::reverse(mutations[4].members.begin(), mutations[4].members.end());
  mutations[5].members.back().component = wrongComponent.value();
  mutations[6].members.back().sheet = wrongSheet.value();
  mutations[7].members.back().face = absentFace.value();
  const auto expected = m6cp3_wedge_chart_component_failure(victim.id);
  for (std::size_t i = 0; i < mutations.size(); ++i) {
    SCOPED_TRACE(names[i]);
    ASSERT_NE(mutations[i], original);
    if (i >= 5U) {
      ASSERT_EQ(mutations[i].members.size(), original.members.size());
      ASSERT_EQ(mutations[i].members.front(), original.members.front());
      ASSERT_TRUE(std::is_sorted(mutations[i].members.begin(), mutations[i].members.end()));
      ASSERT_NE(mutations[i].members.front(), mutations[i].members.back());
    }
    // Only the component identity changes; binding, support, owner, A6 and A7
    // stay those of the verified real producer baseline.
    auto records = baseline;
    records.a5.occurrences.front().chartComponent = mutations[i];
    const auto rejected = verify_m6cp2_records(records);
    ASSERT_EQ(rejected.findings.size(), 1U);
    EXPECT_EQ(rejected.findings.front(), expected);
    std::reverse(records.a5.occurrences.begin(), records.a5.occurrences.end());
    EXPECT_EQ(verify_m6cp2_records(records).findings, rejected.findings);
  }
}

TEST(M6CP3, VerifierBindsWedgeComponentToIndependentHardRailMembership) {
  const auto &fixture = hard_rail_fixture();
  const auto &front = fixture.network.phaseFront.product();
  const auto &source = front.sourceTopologyRegions();
  const std::set<directional::authority::SourceEdgeTopologyKey> expectedHard{
      test_source_edge_topology(1, 4, 9U), test_source_edge_topology(4, 7, 9U)};
  ASSERT_EQ(front.hardFeatureEdges(), expectedHard);
  ASSERT_EQ(fixture.mesh.F.rows(), 8);
  ASSERT_EQ(source.face_count(), 8U);
  const auto baseline = make_m6cp2_verification_fixture(fixture);
  ASSERT_TRUE(verify_m6cp2_records(baseline).verified());
  ASSERT_FALSE(baseline.a5.occurrences.empty());

  // Literal source topology and the actual two midline barriers define these
  // complete components independently of graph queries and A5 member labels.
  const std::array<std::set<std::array<int, 3>>, 2> faceTriples{
      std::set<std::array<int, 3>>{
          {{0, 1, 4}}, {{0, 3, 4}}, {{3, 4, 7}}, {{3, 6, 7}}},
      std::set<std::array<int, 3>>{
          {{1, 2, 5}}, {{1, 4, 5}}, {{4, 5, 8}}, {{4, 7, 8}}}};
  std::array<directional::geometry::SourceChartComponentIdentity, 2> expectedComponents;
  std::map<directional::authority::SourceFaceTopologyKey, std::size_t> componentByFace;
  for (int face = 0; face < fixture.mesh.F.rows(); ++face) {
    std::array<int, 3> vertices{{fixture.mesh.F(face, 0), fixture.mesh.F(face, 1),
                                fixture.mesh.F(face, 2)}};
    std::sort(vertices.begin(), vertices.end());
    const bool left = faceTriples[0].contains(vertices);
    const bool right = faceTriples[1].contains(vertices);
    ASSERT_NE(left, right);
    const std::size_t component = left ? 0U : 1U;
    const auto row = directional::authority::SourceFaceId::from_index(face, source.face_count());
    ASSERT_TRUE(row.has_value());
    const auto topology = source.topology_for_row(row.value());
    expectedComponents[component].members.push_back({source.component_for_row(row.value()),
        source.sheet_for_row(row.value()), topology});
    ASSERT_TRUE(componentByFace.emplace(topology, component).second);
  }
  for (auto &component : expectedComponents) {
    ASSERT_EQ(component.members.size(), 4U);
    std::sort(component.members.begin(), component.members.end());
    ASSERT_EQ(std::adjacent_find(component.members.begin(), component.members.end()),
              component.members.end());
    component.valid = true;
  }
  ASSERT_NE(expectedComponents[0], expectedComponents[1]);
  const auto sourceComponent = expectedComponents[0].members.front().component;
  for (const auto &component : expectedComponents)
    for (const auto &member : component.members) ASSERT_EQ(member.component, sourceComponent);
  std::array<bool, 2> consumed{false, false};
  for (const auto &occurrence : baseline.a5.occurrences) {
    ASSERT_FALSE(occurrence.cornerWedgeBindings.empty());
    const auto first = componentByFace.find(occurrence.cornerWedgeBindings.front().face);
    ASSERT_NE(first, componentByFace.end());
    consumed[first->second] = true;
    for (const auto &binding : occurrence.cornerWedgeBindings) {
      const auto owner = componentByFace.find(binding.face);
      ASSERT_NE(owner, componentByFace.end());
      ASSERT_EQ(owner->second, first->second);
      EXPECT_EQ(occurrence.chartComponent, expectedComponents[owner->second]);
    }
  }
  ASSERT_TRUE(consumed[0]);
  ASSERT_TRUE(consumed[1]);

  auto records = baseline;
  auto &victim = records.a5.occurrences.front();
  const auto owner = componentByFace.find(victim.cornerWedgeBindings.front().face);
  ASSERT_NE(owner, componentByFace.end());
  const auto &foreign = expectedComponents[1U - owner->second];
  ASSERT_TRUE(foreign.valid);
  ASSERT_EQ(foreign.members.size(), victim.chartComponent.members.size());
  ASSERT_NE(foreign, victim.chartComponent);
  const auto expected = m6cp3_wedge_chart_component_failure(victim.id);
  // The complete other component is authentic, equally large and in the same
  // A0 source component. All individual wedge bindings remain unchanged.
  victim.chartComponent = foreign;
  const auto rejected = verify_m6cp2_records(records);
  ASSERT_EQ(rejected.findings.size(), 1U);
  EXPECT_EQ(rejected.findings.front(), expected);
}

TEST(M6CP3, VerifierPreservesWedgeComponentsUnderSourceFacePermutation) {
  const auto &square = square_fixture();
  const auto permutedFixture = make_square_fixture_with_reversed_source_face_rows();
  const auto &split = split_isolation_fixture();
  ASSERT_EQ(square.mesh.F.rows(), 2);
  ASSERT_EQ(permutedFixture.mesh.F.rows(), 2);
  ASSERT_TRUE((square.mesh.V.array() == permutedFixture.mesh.V.array()).all());
  ASSERT_TRUE((square.mesh.F.array() == split.mesh.F.array()).all());
  for (int row = 0; row < 2; ++row) {
    ASSERT_TRUE((permutedFixture.mesh.F.row(row).array() ==
                 square.mesh.F.row(1 - row).array()).all());
    ASSERT_FALSE((permutedFixture.mesh.F.row(row).array() ==
                  square.mesh.F.row(row).array()).all());
  }
  using Entry = std::tuple<directional::authority::SourceSupport,
      directional::authority::TopologyRegionId,
      directional::geometry::SourceChartComponentIdentity>;
  std::array<std::vector<Entry>, 2> signatures;
  const std::array<const PhaseFrontFixture *, 3> fixtures{&square, &permutedFixture, &split};
  for (std::size_t run = 0; run < fixtures.size(); ++run) {
    const auto &fixture = *fixtures[run];
    const auto &front = fixture.network.phaseFront.product();
    const auto &source = front.sourceTopologyRegions();
    ASSERT_TRUE(front.hardFeatureEdges().empty());
    ASSERT_EQ(source.face_count(), 2U);
    // The two adjacent square faces form one component even when an isolation
    // seam gives them distinct sheets. Use all typed source rows, not A5 labels.
    directional::geometry::SourceChartComponentIdentity expected;
    for (int face = 0; face < 2; ++face) {
      const auto row = directional::authority::SourceFaceId::from_index(face, 2U);
      ASSERT_TRUE(row.has_value());
      expected.members.push_back({source.component_for_row(row.value()),
          source.sheet_for_row(row.value()), source.topology_for_row(row.value())});
    }
    ASSERT_EQ(expected.members[0].component, expected.members[1].component);
    std::sort(expected.members.begin(), expected.members.end());
    ASSERT_NE(expected.members[0], expected.members[1]);
    if (run == 2U) { ASSERT_NE(expected.members[0].sheet, expected.members[1].sheet); }
    expected.valid = true;
    const auto records = make_m6cp2_verification_fixture(fixture);
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    ASSERT_FALSE(records.a5.occurrences.empty());
    bool multiFaceWedge = false;
    bool multiSheetWedge = false;
    for (const auto &occurrence : records.a5.occurrences) {
      ASSERT_FALSE(occurrence.cornerWedgeBindings.empty());
      EXPECT_EQ(occurrence.chartComponent, expected);
      multiFaceWedge = multiFaceWedge || occurrence.cornerWedgeBindings.size() > 1U;
      multiSheetWedge = multiSheetWedge || occurrence.cornerWedgeSheets.size() > 1U;
      if (run < signatures.size())
        signatures[run].emplace_back(occurrence.support, occurrence.topologyRegion,
                                     occurrence.chartComponent);
    }
    EXPECT_TRUE(multiFaceWedge);
    if (run == 2U) { EXPECT_TRUE(multiSheetWedge); }
    if (run < signatures.size()) std::sort(signatures[run].begin(), signatures[run].end());
  }
  EXPECT_EQ(signatures[0], signatures[1]);
}

TEST(M6CP3, VerifierPreservesPriorFailuresBeforeWedgeChartComponent) {
  const auto square = make_m6cp2_verification_fixture(square_fixture());
  const auto split = make_m6cp2_verification_fixture(split_isolation_fixture());
  ASSERT_TRUE(verify_m6cp2_records(square).verified());
  ASSERT_TRUE(verify_m6cp2_records(split).verified());
  ASSERT_FALSE(square.a5.occurrences.empty());
  ASSERT_FALSE(square.a5.occurrences.front().cornerWedgeBindings.empty());
  const auto differentSupport = std::find_if(square.a5.occurrences.begin(),
      square.a5.occurrences.end(), [&](const auto &occurrence) {
        return occurrence.support != square.a5.occurrences.front().support;
      });
  ASSERT_NE(differentSupport, square.a5.occurrences.end());
  const auto seamOccurrence = std::find_if(split.a5.occurrences.begin(),
      split.a5.occurrences.end(), [](const auto &occurrence) {
        return occurrence.cornerWedgeBindings.size() >= 2U &&
               occurrence.cornerWedgeSheets.size() >= 2U &&
               !occurrence.cornerWedgeIsolation.empty();
      });
  ASSERT_NE(seamOccurrence, split.a5.occurrences.end());
  const auto seamIndex = static_cast<std::size_t>(
      std::distance(split.a5.occurrences.begin(), seamOccurrence));
  ASSERT_NE(seamOccurrence->cornerWedgeIsolation.front().fromSheet,
            seamOccurrence->cornerWedgeIsolation.front().toSheet);
  const auto absentChart = directional::authority::FieldChartId::from_index(1, 2U);
  ASSERT_TRUE(absentChart.has_value());
  for (const auto &binding : seamOccurrence->cornerWedgeBindings)
    ASSERT_NE(binding.chart.chart, absentChart.value());
  const std::array<const char *, 6> names{
      "support", "sheet", "region", "isolation", "later-chart",
      "other-occurrence-chart"};
  for (std::size_t test = 0; test < names.size(); ++test) {
    SCOPED_TRACE(names[test]);
    auto records = test < 3U ? square : split;
    auto &victim = records.a5.occurrences[test < 3U ? 0U : seamIndex];
    ASSERT_TRUE(victim.chartComponent.valid);
    if (test == 5U) {
      const auto other = std::find_if(records.a5.occurrences.begin(),
          records.a5.occurrences.end(), [&](const auto &occurrence) {
            return occurrence.id != victim.id;
          });
      ASSERT_NE(other, records.a5.occurrences.end());
      ASSERT_TRUE(other->chartComponent.valid);
      other->chartComponent.valid = false;
    } else {
      victim.chartComponent.valid = false;
    }
    auto expected = m6cp3_wedge_chart_component_failure(victim.id);
    if (test == 0U) {
      victim.support = differentSupport->support;
      expected.code = directional::pipeline::VerificationFailureCode::SourceSupportIncidenceMismatch;
      expected.locus.site = "a5:support-resolver";
    } else if (test == 1U) {
      const auto wrongSheet = test_isolation_sheet_id(1);
      ASSERT_NE(victim.cornerWedgeBindings.front().sheet, wrongSheet);
      victim.cornerWedgeBindings.front().sheet = wrongSheet;
      expected.locus.site = "a5:wedge-bindings";
    } else if (test == 2U) {
      const auto &source = records.fixture->network.phaseFront.product().sourceTopologyRegions();
      victim.topologyRegion = test_topology_region_id(static_cast<int>(source.regions().size()));
      ASSERT_GE(victim.topologyRegion.index(), source.regions().size());
      expected.locus.site = "a5:wedge-region-owner";
    } else if (test == 3U) {
      victim.cornerWedgeIsolation.front().fromSheet = victim.cornerWedgeIsolation.front().toSheet;
      expected.locus.site = "a5:wedge-isolation";
    } else {
      const auto originalBindings = victim.cornerWedgeBindings;
      victim.cornerWedgeBindings.back().chart.chart = absentChart.value();
      ASSERT_TRUE(std::equal(originalBindings.begin(), std::prev(originalBindings.end()),
                             victim.cornerWedgeBindings.begin()));
      expected.locus.site = "a5:wedge-chart-owner";
    }
    // The complete pre-existing source-incidence partition owns refusal before
    // the component partition, including faults on distinct occurrences.
    const auto rejected = verify_m6cp2_records(records);
    ASSERT_EQ(rejected.findings.size(), 1U);
    EXPECT_EQ(rejected.findings.front(), expected);
  }
}

} // namespace

namespace {

using BF1Cell = directional::authority::CellId;
using BF1Occurrence = directional::authority::OccurrenceId;
using BF1Class = directional::pipeline::SurfaceQuotientClassId;
using BF1Region = directional::authority::TopologyRegionId;
using BF1Failure = directional::pipeline::VerificationFailure;
using BF1Code = directional::pipeline::VerificationFailureCode;
using BF1Stage = directional::pipeline::VerificationStage;

std::map<BF1Cell, BF1Region> bf1_actual_owners(
    const directional::geometry::SurfacePhaseFrontProduct &front) {
  std::map<BF1Cell, BF1Region> owners;
  for (const auto &cell : front.cells())
    owners.emplace(cell.id, cell.sourceTopologyRegion);
  return owners;
}

BF1Failure bf1_finding(const char *site, std::optional<BF1Cell> cell = {},
                       std::optional<BF1Occurrence> occurrence = {},
                       BF1Stage stage = BF1Stage::A5,
                       BF1Code code = BF1Code::OccurrenceOwnershipMismatch) {
  BF1Failure failure;
  failure.code = code;
  failure.locus.stage = stage;
  failure.locus.cell = cell;
  failure.locus.occurrence = occurrence;
  failure.locus.site = site;
  return failure;
}

void bf1_expect_findings(M6CP2VerificationFixture records,
                         const std::vector<BF1Failure> &expected) {
  ASSERT_EQ(verify_m6cp2_records(records).findings, expected);
  std::reverse(records.a5.cells.begin(), records.a5.cells.end());
  std::reverse(records.a5.occurrences.begin(), records.a5.occurrences.end());
  std::reverse(records.a5.ownedRelations.begin(), records.a5.ownedRelations.end());
  EXPECT_EQ(verify_m6cp2_records(records).findings, expected);
}

TEST(M6CP3, VerifierRejectsAuthenticA4ForeignRegionTuple) {
  auto records = make_m6cp2_verification_fixture(hard_rail_fixture());
  ASSERT_TRUE(verify_m6cp2_records(records).verified());
  const auto &front = records.fixture->network.phaseFront.product();
  const auto owners = bf1_actual_owners(front);
  ASSERT_EQ(owners.size(), front.cells().size());
  std::map<BF1Occurrence, directional::pipeline::SurfaceOccurrence *> byId;
  for (auto &occurrence : records.a5.occurrences) {
    ASSERT_TRUE(byId.emplace(occurrence.id, &occurrence).second);
    ASSERT_TRUE(owners.contains(occurrence.id.cell()));
    ASSERT_EQ(owners.at(occurrence.id.cell()), occurrence.topologyRegion);
  }
  directional::pipeline::SurfaceOccurrence *victim = nullptr;
  const directional::pipeline::SurfaceOccurrence *donor = nullptr;
  for (const auto &quotientClass : records.a6.records.classes) {
    for (const auto first : quotientClass.members) {
      for (const auto second : quotientClass.members) {
        const auto *other = byId.at(second);
        auto *candidate = byId.at(first);
        if (candidate->support == other->support &&
            candidate->topologyRegion != other->topologyRegion &&
            !candidate->cornerWedgeBindings.empty() &&
            candidate->cornerWedgeIsolation.empty() &&
            !other->cornerWedgeBindings.empty()) {
          victim = candidate;
          donor = other;
          break;
        }
      }
      if (victim != nullptr) break;
    }
    if (victim != nullptr) break;
  }
  ASSERT_NE(victim, nullptr);
  ASSERT_NE(donor, nullptr);
  ASSERT_NE(victim->id.cell(), donor->id.cell());
  ASSERT_EQ(victim->support, donor->support);
  ASSERT_NE(owners.at(victim->id.cell()), owners.at(donor->id.cell()));
  // Both tuples are genuine, independently checked above. Equal support makes
  // all donor binding/isolation incidence predicates transferable. Keep the
  // victim point, support, placement, ID, cell cycle and downstream records.
  const auto id = victim->id;
  victim->topologyRegion = donor->topologyRegion;
  victim->chartComponent = donor->chartComponent;
  victim->cornerWedgeBindings = donor->cornerWedgeBindings;
  victim->cornerWedgeSheets = donor->cornerWedgeSheets;
  victim->cornerWedgeIsolation = donor->cornerWedgeIsolation;
  bf1_expect_findings(records, {bf1_finding("a5:a4-cell-region", id.cell(), id)});
  // A different occurrence's earlier component failure owns the whole refusal.
  const auto otherId = donor->id;
  byId.at(otherId)->chartComponent.valid = false;
  bf1_expect_findings(records, {m6cp3_wedge_chart_component_failure(otherId)});
}

TEST(M6CP3, VerifierRejectsForeignA4CellId) {
  auto records = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_TRUE(verify_m6cp2_records(records).verified());
  const auto &front = records.fixture->network.phaseFront.product();
  const auto owners = bf1_actual_owners(front);
  ASSERT_EQ(owners.size(), front.cells().size());
  ASSERT_FALSE(records.a5.cells.empty());
  const auto foreign = BF1Cell::from_index(99, 100);
  ASSERT_TRUE(foreign.has_value());
  ASSERT_FALSE(owners.contains(foreign.value()));
  auto cell = records.a5.cells.front();
  const auto originalCorners = cell.cornerOccurrences;
  cell.id = foreign.value();
  for (std::size_t i = 0; i < 4U; ++i) {
    const auto found = std::find_if(records.a5.occurrences.begin(),
        records.a5.occurrences.end(), [&](const auto &o) { return o.id == originalCorners[i]; });
    ASSERT_NE(found, records.a5.occurrences.end());
    auto occurrence = *found;
    const auto id = BF1Occurrence::from_cell_corner(cell.id, static_cast<std::int64_t>(i));
    ASSERT_TRUE(id.has_value());
    occurrence.id = id.value();
    cell.cornerOccurrences[i] = id.value();
    records.a5.occurrences.push_back(std::move(occurrence));
  }
  for (std::size_t i = 0; i < 4U; ++i)
    cell.directedSides[i] = {cell.cornerOccurrences[i], cell.cornerOccurrences[(i + 1U) % 4U]};
  records.a5.cells.push_back(std::move(cell));
  ++records.a5.certificate.cellCount;
  records.a5.certificate.occurrenceCount += 4U;
  records.a5.certificate.directedSideCount += 4U;
  bf1_expect_findings(records, {bf1_finding("a5:a4-foreign-cell", foreign.value())});
}

// Recount only aggregate certificate fields. Never rebuild or renumber any
// semantic survivor; compute Euler/components from the retained quad incidence.
void bf1_recount(M6CP2VerificationFixture &r) {
  auto &a = r.a5.certificate;
  auto &q = r.a6.quotientCertificate;
  auto &m = r.a6.materializationCertificate;
  auto &g = r.a7.certificate;
  auto &v = r.a6.records;
  a.cellCount = r.a5.cells.size();
  a.occurrenceCount = r.a5.occurrences.size();
  a.directedSideCount = 4U * a.cellCount;
  a.ownedRelationCount = r.a5.ownedRelations.size();
  a.validatedIsolationCertificateCount = 0U;
  q.ownedRelationCount = a.ownedRelationCount;
  q.relationCertificateCount = v.relationCertificates.size();
  q.consumptionCount = v.relationConsumptions.size();
  q.joiningCount = std::count_if(v.relationConsumptions.begin(), v.relationConsumptions.end(),
      [](const auto &c) { return c.disposition == directional::pipeline::QuotientRelationDisposition::Joining; });
  q.cycleClosingCount = q.consumptionCount - q.joiningCount;
  m.sourceCellCount = a.cellCount;
  m.classedCellCount = v.classedCells.size();
  m.sourceOccurrenceCount = a.occurrenceCount;
  m.classMemberCount = 0U;
  for (const auto &c : v.classes) m.classMemberCount += c.members.size();
  g.quotientClassCount = v.classes.size();
  g.embeddedVertexCount = r.a7.vertices.size();
  g.classedCellCount = r.a7.topology.size();
  g.boundaryLoopCount = r.a7.boundaryLoops.size();
  std::map<std::pair<BF1Class, BF1Class>, std::vector<BF1Cell>> edges;
  std::set<BF1Class> vertices;
  std::map<BF1Cell, std::set<BF1Cell>> adjacency;
  for (const auto &cell : r.a7.topology) {
    adjacency[cell.id];
    for (std::size_t i = 0; i < 4U; ++i) {
      auto first = cell.corners[i];
      auto second = cell.corners[(i + 1U) % 4U];
      vertices.insert(first);
      if (second < first) std::swap(first, second);
      edges[{first, second}].push_back(cell.id);
    }
  }
  for (const auto &[edge, cells] : edges) {
    for (auto first : cells)
      for (auto second : cells) adjacency.at(first).insert(second);
  }
  std::set<BF1Cell> visited;
  g.connectedComponents = 0;
  for (const auto &[id, neighbors] : adjacency) {
    if (!visited.insert(id).second) continue;
    ++g.connectedComponents;
    std::vector<BF1Cell> pending{id};
    while (!pending.empty()) {
      const auto current = pending.back();
      pending.pop_back();
      for (auto next : adjacency.at(current))
        if (visited.insert(next).second) pending.push_back(next);
    }
  }
  g.eulerCharacteristic = static_cast<int>(vertices.size()) - static_cast<int>(edges.size()) +
                          static_cast<int>(r.a7.topology.size());
}

TEST(M6CP3, VerifierRejectsWholeA4ComponentOmission) {
  auto records = make_m6cp2_verification_fixture(overlap_fixture());
  ASSERT_TRUE(verify_m6cp2_records(records).verified());
  const auto &front = records.fixture->network.phaseFront.product();
  const auto &source = front.sourceTopologyRegions();
  const auto owners = bf1_actual_owners(front);
  ASSERT_EQ(owners.size(), front.cells().size());
  ASSERT_EQ(records.a7.certificate.connectedComponents, 2);
  ASSERT_EQ(records.a7.certificate.boundaryLoopCount, 2U);
  ASSERT_EQ(records.a7.certificate.eulerCharacteristic, 2);
  ASSERT_FALSE(records.a6.closedComplexView.has_value());
  ASSERT_TRUE(front.isolationSeamTransportCertificates().empty());
  ASSERT_EQ(records.a5.certificate.validatedIsolationCertificateCount, 0U);
  ASSERT_EQ(source.regions().size(), 2U);
  std::set<BF1Cell> omitted, kept;
  for (const auto &[id, region] : owners) {
    const auto &authority = source.region(region);
    const auto component = authority.component().index();
    ASSERT_LT(component, 2U);
    for (const auto &face : authority.faces())
      for (auto vertex : face.topology.vertices())
        ASSERT_EQ(vertex.index() / 4U, component);
    (component == 0U ? omitted : kept).insert(id);
  }
  ASSERT_FALSE(omitted.empty());
  ASSERT_FALSE(kept.empty());
  const auto omitCell = [&](BF1Cell id) { return omitted.contains(id); };
  const auto omitOccurrence = [&](BF1Occurrence id) { return omitCell(id.cell()); };
  const auto omitClass = [&](const BF1Class &id) { return omitOccurrence(id.members.front()); };
  const auto omitRelation = [&](const auto &id) { return omitOccurrence(id.first); };
  const auto allMembers = [&](const auto &members, bool omit) {
    return !members.empty() && std::all_of(members.begin(), members.end(), [&](auto id) {
      return owners.contains(id.cell()) && omitOccurrence(id) == omit;
    });
  };
  for (const auto &c : records.a5.cells) {
    ASSERT_TRUE(owners.contains(c.id));
    ASSERT_TRUE(allMembers(c.cornerOccurrences, omitCell(c.id)));
    for (const auto &[a, b] : c.directedSides) {
      ASSERT_EQ(omitOccurrence(a), omitCell(c.id));
      ASSERT_EQ(omitOccurrence(b), omitCell(c.id));
    }
  }
  const auto faceInComponent = [](const auto &face, bool omit) {
    const auto vertices = face.vertices();
    return std::all_of(vertices.begin(), vertices.end(),
        [&](auto vertex) { return (vertex.index() < 4U) == omit; });
  };
  const auto supportInComponent = [&](const directional::authority::SourceSupport &support, bool omit) {
    if (const auto *v = std::get_if<directional::authority::SourceVertexSupport>(&support))
      return (v->vertex.index() < 4U) == omit;
    if (const auto *e = std::get_if<directional::authority::SourceEdgeSupport>(&support))
      return (e->edge.first().index() < 4U) == omit && (e->edge.second().index() < 4U) == omit;
    if (const auto *f = std::get_if<directional::authority::SourceFaceInteriorSupport>(&support))
      return faceInComponent(f->face, omit);
    return false;
  };
  for (const auto &o : records.a5.occurrences) {
    ASSERT_TRUE(owners.contains(o.id.cell()));
    ASSERT_EQ(owners.at(o.id.cell()), o.topologyRegion);
    const bool omit = omitOccurrence(o.id);
    ASSERT_TRUE(supportInComponent(o.support, omit));
    ASSERT_EQ(o.point.face < 2, omit);
    for (const auto &binding : o.cornerWedgeBindings)
      ASSERT_TRUE(faceInComponent(binding.face, omit));
    for (const auto &member : o.chartComponent.members)
      ASSERT_TRUE(faceInComponent(member.face, omit));
  }
  for (const auto &r : records.a5.ownedRelations) {
    // Storage endpoint orientation is not canonical ID orientation.
    ASSERT_EQ(omitOccurrence(r.firstOccurrence), omitRelation(r.id));
    ASSERT_EQ(omitOccurrence(r.secondOccurrence), omitRelation(r.id));
    ASSERT_EQ(omitOccurrence(r.id.first), omitOccurrence(r.id.second));
    ASSERT_FALSE(r.id.hardRail.has_value());
    ASSERT_FALSE(r.id.periodicRelation.has_value());
  }
  auto &v = records.a6.records;
  for (const auto &c : v.relationCertificates) {
    ASSERT_EQ(omitOccurrence(c.first), omitRelation(c.relation));
    ASSERT_EQ(omitOccurrence(c.second), omitRelation(c.relation));
    ASSERT_EQ(omitOccurrence(c.relation.first), omitOccurrence(c.relation.second));
  }
  for (const auto &c : v.relationConsumptions)
    ASSERT_EQ(omitOccurrence(c.relation.first), omitOccurrence(c.relation.second));
  for (const auto &e : v.selectedForest) {
    ASSERT_EQ(omitOccurrence(e.first), omitRelation(e.relation));
    ASSERT_EQ(omitOccurrence(e.second), omitRelation(e.relation));
  }
  for (const auto &c : v.classes) {
    ASSERT_FALSE(c.id.members.empty());
    ASSERT_EQ(c.id.members, c.members);
    ASSERT_TRUE(allMembers(c.members, omitClass(c.id)));
  }
  for (const auto &p : v.selectedPaths) {
    ASSERT_FALSE(p.quotientClass.members.empty());
    const bool omit = omitClass(p.quotientClass);
    ASSERT_EQ(omitOccurrence(p.root), omit);
    ASSERT_EQ(omitOccurrence(p.target), omit);
    for (const auto &id : p.orderedRelations) {
      ASSERT_EQ(omitOccurrence(id.first), omit);
      ASSERT_EQ(omitOccurrence(id.second), omit);
    }
  }
  for (const auto &cell : v.classedCells)
    for (const auto &c : cell.corners) {
      ASSERT_FALSE(c.members.empty());
      ASSERT_TRUE(allMembers(c.members, omitCell(cell.id)));
    }
  for (const auto &vertex : records.a7.vertices) {
    ASSERT_FALSE(vertex.quotientClass.members.empty());
    const bool omit = omitClass(vertex.quotientClass);
    ASSERT_EQ(omitOccurrence(vertex.representative), omit);
    ASSERT_TRUE(allMembers(vertex.sourceOccurrences, omit));
    ASSERT_EQ(vertex.sourcePoint.face < 2, omit);
    ASSERT_TRUE(supportInComponent(vertex.support, omit));
    for (const auto &chart : vertex.sourceCharts)
      ASSERT_TRUE(faceInComponent(chart.face, omit));
    for (const auto &path : vertex.selectedRelationPaths) {
      ASSERT_TRUE(path.sourceSupport.has_value());
      ASSERT_TRUE(supportInComponent(path.sourceSupport.value(), omit));
    }
    for (const auto region : vertex.sourceTopologyRegions)
      ASSERT_EQ(source.region(region).component().index() == 0U, omit);
  }
  for (const auto &cert : records.a7.sourceSupportCertificates) {
    ASSERT_FALSE(cert.quotientClass.members.empty());
    const bool omit = omitClass(cert.quotientClass);
    ASSERT_EQ(omitOccurrence(cert.representative), omit);
    ASSERT_TRUE(allMembers(cert.members, omit));
    ASSERT_TRUE(supportInComponent(cert.publishedSupport, omit));
  }
  for (const auto &cell : records.a7.topology)
    for (const auto &c : cell.corners) {
      ASSERT_FALSE(c.members.empty());
      ASSERT_TRUE(allMembers(c.members, omitCell(cell.id)));
    }
  for (const auto &loop : records.a7.boundaryLoops) {
    ASSERT_FALSE(loop.empty());
    ASSERT_FALSE(loop.front().members.empty());
    for (const auto &c : loop) {
      ASSERT_FALSE(c.members.empty());
      ASSERT_EQ(omitClass(c), omitClass(loop.front()));
    }
  }
  // Erase whole typed records only. The surviving IDs, certificates, payloads
  // and all source authority are unchanged; no subset A4 is constructed.
  std::erase_if(records.a5.cells, [&](const auto &c) { return omitCell(c.id); });
  std::erase_if(records.a5.occurrences, [&](const auto &o) { return omitOccurrence(o.id); });
  std::erase_if(records.a5.ownedRelations, [&](const auto &r) { return omitRelation(r.id); });
  std::erase_if(v.relationCertificates, [&](const auto &c) { return omitRelation(c.relation); });
  std::erase_if(v.relationConsumptions, [&](const auto &c) { return omitRelation(c.relation); });
  std::erase_if(v.selectedForest, [&](const auto &e) { return omitRelation(e.relation); });
  std::erase_if(v.selectedPaths, [&](const auto &p) { return omitClass(p.quotientClass); });
  std::erase_if(v.classes, [&](const auto &c) { return omitClass(c.id); });
  std::erase_if(v.classedCells, [&](const auto &c) { return omitCell(c.id); });
  std::erase_if(records.a7.vertices, [&](const auto &g) { return omitClass(g.quotientClass); });
  std::erase_if(records.a7.sourceSupportCertificates, [&](const auto &c) { return omitClass(c.quotientClass); });
  std::erase_if(records.a7.topology, [&](const auto &c) { return omitCell(c.id); });
  std::erase_if(records.a7.boundaryLoops, [&](const auto &l) { return omitClass(l.front()); });
  bf1_recount(records);
  std::set<BF1Cell> surviving;
  for (const auto &cell : records.a5.cells) ASSERT_TRUE(surviving.insert(cell.id).second);
  ASSERT_EQ(surviving, kept);
  ASSERT_EQ(records.a7.certificate.connectedComponents, 1);
  ASSERT_EQ(records.a7.certificate.boundaryLoopCount, 1U);
  ASSERT_EQ(records.a7.certificate.eulerCharacteristic, 1);
  std::vector<BF1Failure> expected;
  for (auto cell : omitted) expected.push_back(bf1_finding("a5:a4-omitted-cell", cell));
  bf1_expect_findings(records, expected);
}

TEST(M6CP3, VerifierRejectsEmptyA5CellDomain) {
  auto records = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_TRUE(verify_m6cp2_records(records).verified());
  const auto &front = records.fixture->network.phaseFront.product();
  const auto owners = bf1_actual_owners(front);
  ASSERT_EQ(owners.size(), front.cells().size());
  ASSERT_FALSE(owners.empty());
  ASSERT_FALSE(records.a6.closedComplexView.has_value());
  ASSERT_TRUE(front.isolationSeamTransportCertificates().empty());
  records.a5.cells.clear();
  records.a5.occurrences.clear();
  records.a5.ownedRelations.clear();
  records.a6.records = {};
  records.a7.vertices.clear();
  records.a7.sourceSupportCertificates.clear();
  records.a7.topology.clear();
  records.a7.boundaryLoops.clear();
  bf1_recount(records);
  ASSERT_EQ(records.a7.certificate.connectedComponents, 0);
  ASSERT_EQ(records.a7.certificate.eulerCharacteristic, 0);
  std::vector<BF1Failure> expected;
  for (const auto &[cell, region] : owners)
    expected.push_back(bf1_finding("a5:a4-omitted-cell", cell));
  bf1_expect_findings(records, expected);
}

TEST(M6CP3, VerifierRejectsSplitA4SourceAuthority) {
  const auto ordinary = make_m6cp2_verification_fixture(square_fixture());
  auto split = make_m6cp2_verification_fixture(split_isolation_fixture());
  ASSERT_TRUE(verify_m6cp2_records(ordinary).verified());
  ASSERT_TRUE(verify_m6cp2_records(split).verified());
  const auto &ordinaryFront = ordinary.fixture->network.phaseFront.product();
  const auto &splitFront = split.fixture->network.phaseFront.product();
  const auto &ordinarySource = ordinaryFront.sourceTopologyRegions();
  const auto &splitSource = splitFront.sourceTopologyRegions();
  ASSERT_TRUE((ordinary.fixture->mesh.V.array() == split.fixture->mesh.V.array()).all());
  ASSERT_TRUE((ordinary.fixture->mesh.F.array() == split.fixture->mesh.F.array()).all());
  const auto ordinaryOwners = bf1_actual_owners(ordinaryFront);
  const auto splitOwners = bf1_actual_owners(splitFront);
  ASSERT_FALSE(ordinaryOwners.empty());
  ASSERT_EQ(ordinaryOwners.size(), ordinaryFront.cells().size());
  ASSERT_EQ(splitOwners.size(), splitFront.cells().size());
  ASSERT_EQ(ordinaryOwners, splitOwners);
  ASSERT_EQ(ordinaryFront.hardFeatureEdges(), splitFront.hardFeatureEdges());
  ASSERT_EQ(ordinarySource.face_count(), 2U);
  ASSERT_EQ(splitSource.face_count(), 2U);
  ASSERT_EQ(ordinarySource.regions().size(), 1U);
  ASSERT_EQ(splitSource.regions().size(), 1U);
  const auto row = directional::authority::SourceFaceId::from_index(1, 2U);
  ASSERT_TRUE(row.has_value());
  ASSERT_EQ(ordinarySource.topology_for_row(row.value()), splitSource.topology_for_row(row.value()));
  ASSERT_EQ(ordinarySource.region_for_row(row.value()), splitSource.region_for_row(row.value()));
  ASSERT_NE(ordinarySource.sheet_for_row(row.value()), splitSource.sheet_for_row(row.value()));
  ASSERT_TRUE(ordinarySource.regions().front().isolation_seams().empty());
  ASSERT_FALSE(splitSource.regions().front().isolation_seams().empty());
  const auto diagnostic = [&]() {
    return directional::pipeline::SurfaceProductVerifier::verify_records_with_diagnostic_authority(
        split.fixture->mesh.V, split.fixture->mesh.F, ordinaryFront, splitSource,
        splitFront.hardFeatureEdges(), split.a5, split.a6, split.a7);
  };
  const std::vector<BF1Failure> expected{bf1_finding("a0:a4-source-authority", {}, {},
      BF1Stage::A0, BF1Code::SourceIncidenceMismatch)};
  ASSERT_EQ(diagnostic().findings, expected);
  std::reverse(split.a5.occurrences.begin(), split.a5.occurrences.end());
  EXPECT_EQ(diagnostic().findings, expected);
  ASSERT_FALSE(split.a5.occurrences.empty());
  auto &victim = split.a5.occurrences.front();
  victim.chartComponent.valid = false;
  const std::vector<BF1Failure> earlier{m6cp3_wedge_chart_component_failure(victim.id)};
  EXPECT_EQ(diagnostic().findings, earlier);
  // A real boundary edge has valid incidence and cannot alter a two-face
  // chart transition. It is nevertheless not an A4-owned hard feature.
  ASSERT_TRUE(ordinaryFront.hardFeatureEdges().empty());
  auto foreignFeatures = ordinaryFront.hardFeatureEdges();
  ASSERT_TRUE(foreignFeatures.insert(test_source_edge_topology(0, 1, 4U)).second);
  const std::vector<BF1Failure> featureExpected{bf1_finding("a0:a4-hard-feature-authority", {}, {},
      BF1Stage::A0, BF1Code::SourceIncidenceMismatch)};
  EXPECT_EQ(directional::pipeline::SurfaceProductVerifier::verify_records_with_diagnostic_authority(
      ordinary.fixture->mesh.V, ordinary.fixture->mesh.F, ordinaryFront, ordinarySource,
      foreignFeatures, ordinary.a5, ordinary.a6, ordinary.a7).findings, featureExpected);
}

} // namespace

namespace {

directional::pipeline::VerificationFailure bf2_wedge_face_failure(
    const directional::authority::OccurrenceId occurrence) {
  auto expected = m6cp3_wedge_region_owner_failure(occurrence);
  expected.locus.site = "a5:wedge-face-uniqueness";
  return expected;
}

void bf2_repeat_first_binding(directional::pipeline::SurfaceOccurrence &occurrence) {
  ASSERT_FALSE(occurrence.cornerWedgeBindings.empty());
  const auto original = occurrence.cornerWedgeBindings;
  const auto repeated = original.front();
  occurrence.cornerWedgeBindings.push_back(repeated);
  ASSERT_EQ(occurrence.cornerWedgeBindings.size(), original.size() + 1U);
  ASSERT_TRUE(std::equal(original.begin(), original.end(),
                         occurrence.cornerWedgeBindings.begin()));
  ASSERT_EQ(occurrence.cornerWedgeBindings.back(), repeated);
}

TEST(M6CP3, VerifierRejectsRepeatedGenuineWedgeFace) {
  auto records = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_TRUE(verify_m6cp2_records(records).verified());
  const auto &front = records.fixture->network.phaseFront.product();
  const auto &source = front.sourceTopologyRegions();
  ASSERT_FALSE(front.cells().empty());
  const auto victim = std::find_if(records.a5.occurrences.begin(),
      records.a5.occurrences.end(), [](const auto &occurrence) {
        return !occurrence.cornerWedgeBindings.empty() &&
               !occurrence.cornerWedgeSheets.empty() &&
               occurrence.cornerWedgeIsolation.empty();
      });
  ASSERT_NE(victim, records.a5.occurrences.end());
  const auto id = victim->id;
  const auto originalSheets = victim->cornerWedgeSheets;
  const auto originalBindings = victim->cornerWedgeBindings;
  for (std::size_t i = 0; i < originalBindings.size(); ++i) {
    const auto &binding = originalBindings[i];
    const auto row = source.row_for_topology(binding.face);
    ASSERT_TRUE(row.has_value());
    ASSERT_EQ(source.region_for_row(row.value()), victim->topologyRegion);
    ASSERT_EQ(source.sheet_for_row(row.value()), binding.sheet);
    ASSERT_EQ(binding.chart.face, binding.face);
    for (std::size_t j = 0; j < i; ++j)
      ASSERT_NE(originalBindings[j].face, binding.face);
  }
  const std::vector<BF1Failure> expected{bf2_wedge_face_failure(id)};
  // Only this ordered binding vector changes. Every appended tuple is genuine;
  // the earlier incidence/owner/chart/component and actual-A4 checks stay true.
  ASSERT_NO_FATAL_FAILURE(bf2_repeat_first_binding(*victim));
  EXPECT_EQ(victim->cornerWedgeSheets, originalSheets);
  ASSERT_NO_FATAL_FAILURE(bf1_expect_findings(records, expected));
  // Multiplicity changes neither the number of affected occurrences nor its
  // deterministic locus: exactly one finding for this occurrence.
  ASSERT_NO_FATAL_FAILURE(bf2_repeat_first_binding(*victim));
  ASSERT_NO_FATAL_FAILURE(bf2_repeat_first_binding(*victim));
  EXPECT_EQ(victim->cornerWedgeSheets, originalSheets);
  bf1_expect_findings(records, expected);
}

TEST(M6CP3, VerifierReportsAllRepeatedWedgeFaces) {
  auto records = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_TRUE(verify_m6cp2_records(records).verified());
  const auto multi = std::find_if(records.a5.occurrences.begin(),
      records.a5.occurrences.end(), [](const auto &occurrence) {
        return occurrence.cornerWedgeBindings.size() >= 2U &&
               occurrence.cornerWedgeIsolation.empty();
      });
  ASSERT_NE(multi, records.a5.occurrences.end());
  const auto other = std::find_if(records.a5.occurrences.begin(),
      records.a5.occurrences.end(), [&](const auto &occurrence) {
        return occurrence.id != multi->id &&
               !occurrence.cornerWedgeBindings.empty() &&
               occurrence.cornerWedgeIsolation.empty();
      });
  ASSERT_NE(other, records.a5.occurrences.end());
  const auto original = multi->cornerWedgeBindings;
  for (std::size_t i = 0; i < original.size(); ++i)
    for (std::size_t j = 0; j < i; ++j)
      ASSERT_NE(original[i].face, original[j].face);
  ASSERT_NO_FATAL_FAILURE(bf2_repeat_first_binding(*multi));
  ASSERT_NE(multi->cornerWedgeBindings[multi->cornerWedgeBindings.size() - 2U].face,
            multi->cornerWedgeBindings.back().face);
  ASSERT_EQ(multi->cornerWedgeBindings.front().face,
            multi->cornerWedgeBindings.back().face);
  // The first repeat is separated by a genuine distinct face, defeating an
  // adjacent-only test. Repeats on another occurrence must also be reported.
  ASSERT_NO_FATAL_FAILURE(bf2_repeat_first_binding(*other));
  ASSERT_NO_FATAL_FAILURE(bf2_repeat_first_binding(*other));
  std::vector<BF1Failure> expected{
      bf2_wedge_face_failure(multi->id), bf2_wedge_face_failure(other->id)};
  std::sort(expected.begin(), expected.end());
  ASSERT_EQ(expected.size(), 2U);
  ASSERT_NE(expected.front(), expected.back());
  bf1_expect_findings(records, expected);
}

TEST(M6CP3, VerifierPreservesDistinctWedgeFacesUnderSourceFacePermutation) {
  const auto &square = square_fixture();
  const auto permutedFixture = make_square_fixture_with_reversed_source_face_rows();
  const auto &split = split_isolation_fixture();
  ASSERT_EQ(square.mesh.F.rows(), 2);
  ASSERT_EQ(permutedFixture.mesh.F.rows(), 2);
  ASSERT_TRUE((square.mesh.V.array() == permutedFixture.mesh.V.array()).all());
  ASSERT_TRUE((square.mesh.F.array() == split.mesh.F.array()).all());
  for (int row = 0; row < 2; ++row) {
    ASSERT_TRUE((permutedFixture.mesh.F.row(row).array() ==
                 square.mesh.F.row(1 - row).array()).all());
    ASSERT_FALSE((permutedFixture.mesh.F.row(row).array() ==
                  square.mesh.F.row(row).array()).all());
  }
  using Face = directional::authority::SourceFaceTopologyKey;
  using Signature = std::map<BF1Occurrence, std::vector<Face>>;
  std::array<Signature, 2> signatures;
  std::array<std::vector<BF1Failure>, 2> duplicateReports;
  const std::array<const PhaseFrontFixture *, 3> fixtures{
      &square, &permutedFixture, &split};
  for (std::size_t run = 0; run < fixtures.size(); ++run) {
    const auto &fixture = *fixtures[run];
    auto records = make_m6cp2_verification_fixture(fixture);
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    const auto &front = fixture.network.phaseFront.product();
    const auto &source = front.sourceTopologyRegions();
    ASSERT_TRUE(front.hardFeatureEdges().empty());
    ASSERT_EQ(source.face_count(), 2U);
    ASSERT_GT(records.a5.occurrences.size(), 1U);
    bool multiFace = false;
    bool sameSheetAndChartOrdinal = false;
    bool multiSheet = false;
    std::map<Face, std::size_t> uses;
    for (const auto &occurrence : records.a5.occurrences) {
      const auto &bindings = occurrence.cornerWedgeBindings;
      ASSERT_FALSE(bindings.empty());
      std::vector<Face> faces;
      bool sameSheetAndChart = true;
      for (std::size_t i = 0; i < bindings.size(); ++i) {
        const auto &binding = bindings[i];
        const auto row = source.row_for_topology(binding.face);
        ASSERT_TRUE(row.has_value());
        EXPECT_EQ(source.region_for_row(row.value()), occurrence.topologyRegion);
        EXPECT_EQ(source.sheet_for_row(row.value()), binding.sheet);
        EXPECT_EQ(binding.chart.face, binding.face);
        for (std::size_t j = 0; j < i; ++j)
          EXPECT_NE(bindings[j].face, binding.face);
        sameSheetAndChart = sameSheetAndChart &&
            binding.sheet == bindings.front().sheet &&
            binding.chart.chart == bindings.front().chart.chart;
        faces.push_back(binding.face);
        ++uses[binding.face];
      }
      multiFace = multiFace || faces.size() > 1U;
      sameSheetAndChartOrdinal = sameSheetAndChartOrdinal ||
          (faces.size() > 1U && sameSheetAndChart);
      multiSheet = multiSheet || occurrence.cornerWedgeSheets.size() > 1U;
      if (run < signatures.size()) {
        // Compare only the uniqueness domain; sorted copies make no claim
        // about the separate BF-2b ordered-fan verification obligation.
        std::sort(faces.begin(), faces.end());
        ASSERT_TRUE(signatures[run].emplace(occurrence.id, std::move(faces)).second);
      }
    }
    ASSERT_TRUE(multiFace);
    ASSERT_TRUE(std::any_of(uses.begin(), uses.end(),
        [](const auto &entry) { return entry.second > 1U; }));
    if (run < signatures.size()) ASSERT_TRUE(sameSheetAndChartOrdinal);
    else ASSERT_TRUE(multiSheet);
    // Sharing a source face across different occurrences is legal, as are
    // distinct faces sharing a FieldChartId and sheet inside one occurrence.
    ASSERT_NO_FATAL_FAILURE(bf1_expect_findings(records, {}));
    if (run < duplicateReports.size()) {
      const auto id = signatures[run].begin()->first;
      const auto victim = std::find_if(records.a5.occurrences.begin(),
          records.a5.occurrences.end(), [&](const auto &occurrence) {
            return occurrence.id == id;
          });
      ASSERT_NE(victim, records.a5.occurrences.end());
      ASSERT_TRUE(victim->cornerWedgeIsolation.empty());
      ASSERT_NO_FATAL_FAILURE(bf2_repeat_first_binding(*victim));
      duplicateReports[run] = {bf2_wedge_face_failure(id)};
      bf1_expect_findings(records, duplicateReports[run]);
    }
  }
  ASSERT_FALSE(signatures[0].empty());
  EXPECT_EQ(signatures[0], signatures[1]);
  EXPECT_EQ(duplicateReports[0], duplicateReports[1]);
}

TEST(M6CP3, VerifierPreservesPriorPartitionsBeforeWedgeUniqueness) {
  const auto square = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_TRUE(verify_m6cp2_records(square).verified());
  ASSERT_GE(square.a5.occurrences.size(), 3U);
  ASSERT_LT(square.a5.occurrences.front().id, square.a5.occurrences.back().id);
  const auto absentChart = directional::authority::FieldChartId::from_index(1, 2U);
  ASSERT_TRUE(absentChart.has_value());
  const std::array<const char *, 7> controls{
      "support", "sheet", "region", "chart", "component",
      "complete-source-partition", "identity"};
  for (std::size_t control = 0; control < controls.size(); ++control) {
    SCOPED_TRACE(controls[control]);
    auto records = square;
    auto &duplicate = records.a5.occurrences.front();
    auto &earlier = records.a5.occurrences.back();
    ASSERT_NE(duplicate.id, earlier.id);
    ASSERT_FALSE(earlier.cornerWedgeBindings.empty());
    ASSERT_NO_FATAL_FAILURE(bf2_repeat_first_binding(duplicate));
    auto expected = m6cp3_wedge_region_owner_failure(earlier.id);
    std::vector<BF1Failure> findings;
    if (control == 0U) {
      const auto donor = std::find_if(square.a5.occurrences.begin(),
          square.a5.occurrences.end(), [&](const auto &occurrence) {
            return occurrence.support != earlier.support;
          });
      ASSERT_NE(donor, square.a5.occurrences.end());
      earlier.support = donor->support;
      expected.code = BF1Code::SourceSupportIncidenceMismatch;
      expected.locus.site = "a5:support-resolver";
    } else if (control == 1U || control == 5U) {
      auto &sheetVictim = control == 5U ? records.a5.occurrences[1] : earlier;
      const auto wrongSheet = test_isolation_sheet_id(1);
      ASSERT_NE(sheetVictim.cornerWedgeBindings.front().sheet, wrongSheet);
      sheetVictim.cornerWedgeBindings.front().sheet = wrongSheet;
      expected = m6cp3_wedge_region_owner_failure(sheetVictim.id);
      expected.locus.site = "a5:wedge-bindings";
      if (control == 5U) {
        ASSERT_NE(sheetVictim.id, duplicate.id);
        ASSERT_NE(sheetVictim.id, earlier.id);
        ASSERT_NE(earlier.cornerWedgeBindings.back().chart.chart, absentChart.value());
        earlier.cornerWedgeBindings.back().chart.chart = absentChart.value();
        findings.push_back(m6cp3_wedge_chart_owner_failure(earlier.id));
      }
    } else if (control == 2U) {
      const auto &source = records.fixture->network.phaseFront.product().sourceTopologyRegions();
      earlier.topologyRegion = test_topology_region_id(static_cast<int>(source.regions().size()));
      ASSERT_GE(earlier.topologyRegion.index(), source.regions().size());
    } else if (control == 3U) {
      ASSERT_NE(earlier.cornerWedgeBindings.back().chart.chart, absentChart.value());
      earlier.cornerWedgeBindings.back().chart.chart = absentChart.value();
      expected = m6cp3_wedge_chart_owner_failure(earlier.id);
    } else if (control == 4U) {
      ASSERT_TRUE(earlier.chartComponent.valid);
      earlier.chartComponent.valid = false;
      expected = m6cp3_wedge_chart_component_failure(earlier.id);
    } else {
      expected = bf1_finding("a5:duplicate-occurrence", {}, earlier.id);
      const auto repeatedOccurrence = earlier;
      records.a5.occurrences.push_back(repeatedOccurrence);
    }
    findings.push_back(expected);
    std::sort(findings.begin(), findings.end());
    ASSERT_EQ(findings.size(), control == 5U ? 2U : 1U);
    // The duplicate is on the lowest ID; the earlier fault is on a distinct
    // later ID. A fused per-occurrence pass cannot hide its duplicate finding.
    bf1_expect_findings(records, findings);
  }
  auto sourceMismatch = square;
  ASSERT_NO_FATAL_FAILURE(bf2_repeat_first_binding(sourceMismatch.a5.occurrences.front()));
  Eigen::MatrixXi invalidFaces = sourceMismatch.fixture->mesh.F;
  invalidFaces(0, 0) = invalidFaces(0, 1);
  const std::vector<BF1Failure> sourceExpected{bf1_finding("a0:source-faces", {}, {},
      BF1Stage::A0, BF1Code::SourceIncidenceMismatch)};
  const auto invalidSource = [&]() {
    return directional::pipeline::SurfaceProductVerifier::verify_records(
        sourceMismatch.fixture->mesh.V, invalidFaces,
        sourceMismatch.fixture->network.phaseFront.product(), sourceMismatch.a5,
        sourceMismatch.a6, sourceMismatch.a7);
  };
  EXPECT_EQ(invalidSource().findings, sourceExpected);
  std::reverse(sourceMismatch.a5.occurrences.begin(), sourceMismatch.a5.occurrences.end());
  EXPECT_EQ(invalidSource().findings, sourceExpected);

  auto isolation = make_m6cp2_verification_fixture(split_isolation_fixture());
  ASSERT_TRUE(verify_m6cp2_records(isolation).verified());
  const auto seam = std::find_if(isolation.a5.occurrences.begin(),
      isolation.a5.occurrences.end(), [](const auto &occurrence) {
        return occurrence.cornerWedgeBindings.size() >= 2U &&
               !occurrence.cornerWedgeIsolation.empty();
      });
  ASSERT_NE(seam, isolation.a5.occurrences.end());
  const auto separate = std::find_if(isolation.a5.occurrences.begin(),
      isolation.a5.occurrences.end(), [&](const auto &occurrence) {
        return occurrence.id != seam->id && !occurrence.cornerWedgeBindings.empty();
      });
  ASSERT_NE(separate, isolation.a5.occurrences.end());
  ASSERT_NO_FATAL_FAILURE(bf2_repeat_first_binding(*separate));
  auto &transition = seam->cornerWedgeIsolation.front();
  ASSERT_NE(transition.fromSheet, transition.toSheet);
  transition.fromSheet = transition.toSheet;
  auto isolationExpected = m6cp3_wedge_region_owner_failure(seam->id);
  isolationExpected.locus.site = "a5:wedge-isolation";
  ASSERT_NO_FATAL_FAILURE(bf1_expect_findings(isolation, {isolationExpected}));

  auto selected = make_m6cp2_verification_fixture(hard_rail_fixture());
  ASSERT_TRUE(verify_m6cp2_records(selected).verified());
  ASSERT_FALSE(selected.a5.occurrences.empty());
  const auto relation = std::find_if(selected.a5.ownedRelations.begin(),
      selected.a5.ownedRelations.end(), [](const auto &candidate) {
        return candidate.evidence.canonicalSelectedStep.has_value() &&
               candidate.evidence.canonicalRelationValue.has_value();
      });
  ASSERT_NE(relation, selected.a5.ownedRelations.end());
  const auto originalValue = relation->evidence.canonicalRelationValue.value();
  ASSERT_NO_FATAL_FAILURE(bf2_repeat_first_binding(selected.a5.occurrences.front()));
  relation->evidence.canonicalRelationValue->shift.x += 1;
  ASSERT_NE(relation->evidence.canonicalRelationValue.value(), originalValue);
  BF1Failure selectedExpected;
  selectedExpected.code = BF1Code::CertificatePayloadMismatch;
  selectedExpected.locus.stage = BF1Stage::A5;
  selectedExpected.locus.relation = relation->id;
  selectedExpected.locus.site = "a5:selected-step-value";
  bf1_expect_findings(selected, {selectedExpected});
}

TEST(M6CP3, VerifierPreservesA4PartitionsBeforeWedgeUniqueness) {
  const auto ordinary = make_m6cp2_verification_fixture(square_fixture());
  auto split = make_m6cp2_verification_fixture(split_isolation_fixture());
  ASSERT_TRUE(verify_m6cp2_records(ordinary).verified());
  ASSERT_TRUE(verify_m6cp2_records(split).verified());
  const auto &ordinaryFront = ordinary.fixture->network.phaseFront.product();
  const auto &splitFront = split.fixture->network.phaseFront.product();
  ASSERT_TRUE((ordinary.fixture->mesh.V.array() == split.fixture->mesh.V.array()).all());
  ASSERT_TRUE((ordinary.fixture->mesh.F.array() == split.fixture->mesh.F.array()).all());
  ASSERT_EQ(bf1_actual_owners(ordinaryFront), bf1_actual_owners(splitFront));
  ASSERT_EQ(ordinaryFront.hardFeatureEdges(), splitFront.hardFeatureEdges());
  ASSERT_TRUE(ordinaryFront.sourceTopologyRegions().regions().front().isolation_seams().empty());
  ASSERT_FALSE(splitFront.sourceTopologyRegions().regions().front().isolation_seams().empty());
  ASSERT_FALSE(split.a5.occurrences.empty());
  ASSERT_NO_FATAL_FAILURE(bf2_repeat_first_binding(split.a5.occurrences.front()));
  const auto splitAuthority = [&]() {
    return directional::pipeline::SurfaceProductVerifier::verify_records_with_diagnostic_authority(
        split.fixture->mesh.V, split.fixture->mesh.F, ordinaryFront,
        splitFront.sourceTopologyRegions(), splitFront.hardFeatureEdges(),
        split.a5, split.a6, split.a7);
  };
  const std::vector<BF1Failure> sourceExpected{bf1_finding("a0:a4-source-authority", {}, {},
      BF1Stage::A0, BF1Code::SourceIncidenceMismatch)};
  EXPECT_EQ(splitAuthority().findings, sourceExpected);
  std::reverse(split.a5.occurrences.begin(), split.a5.occurrences.end());
  EXPECT_EQ(splitAuthority().findings, sourceExpected);

  auto feature = ordinary;
  ASSERT_FALSE(feature.a5.occurrences.empty());
  ASSERT_NO_FATAL_FAILURE(bf2_repeat_first_binding(feature.a5.occurrences.front()));
  auto foreignFeatures = ordinaryFront.hardFeatureEdges();
  ASSERT_TRUE(foreignFeatures.empty());
  ASSERT_TRUE(foreignFeatures.insert(test_source_edge_topology(0, 1, 4U)).second);
  const std::vector<BF1Failure> featureExpected{bf1_finding("a0:a4-hard-feature-authority", {}, {},
      BF1Stage::A0, BF1Code::SourceIncidenceMismatch)};
  const auto featureAuthority = [&]() {
    return directional::pipeline::SurfaceProductVerifier::verify_records_with_diagnostic_authority(
        feature.fixture->mesh.V, feature.fixture->mesh.F, ordinaryFront,
        ordinaryFront.sourceTopologyRegions(), foreignFeatures,
        feature.a5, feature.a6, feature.a7);
  };
  EXPECT_EQ(featureAuthority().findings, featureExpected);
  std::reverse(feature.a5.occurrences.begin(), feature.a5.occurrences.end());
  EXPECT_EQ(featureAuthority().findings, featureExpected);

  auto domain = ordinary;
  ASSERT_GT(domain.a5.cells.size(), 1U);
  const auto omittedCell = domain.a5.cells.back();
  const auto duplicate = std::find_if(domain.a5.occurrences.begin(),
      domain.a5.occurrences.end(), [&](const auto &occurrence) {
        return occurrence.id.cell() != omittedCell.id;
      });
  ASSERT_NE(duplicate, domain.a5.occurrences.end());
  ASSERT_NO_FATAL_FAILURE(bf2_repeat_first_binding(*duplicate));
  const auto foreign = BF1Cell::from_index(99, 100);
  ASSERT_TRUE(foreign.has_value());
  ASSERT_FALSE(bf1_actual_owners(ordinaryFront).contains(foreign.value()));
  auto replacement = omittedCell;
  replacement.id = foreign.value();
  for (std::size_t i = 0; i < 4U; ++i) {
    const auto original = std::find_if(ordinary.a5.occurrences.begin(),
        ordinary.a5.occurrences.end(), [&](const auto &occurrence) {
          return occurrence.id == omittedCell.cornerOccurrences[i];
        });
    ASSERT_NE(original, ordinary.a5.occurrences.end());
    auto occurrence = *original;
    const auto id = BF1Occurrence::from_cell_corner(replacement.id, static_cast<std::int64_t>(i));
    ASSERT_TRUE(id.has_value());
    occurrence.id = id.value();
    replacement.cornerOccurrences[i] = id.value();
    domain.a5.occurrences.push_back(std::move(occurrence));
  }
  for (std::size_t i = 0; i < 4U; ++i)
    replacement.directedSides[i] = {replacement.cornerOccurrences[i],
        replacement.cornerOccurrences[(i + 1U) % 4U]};
  std::erase_if(domain.a5.cells, [&](const auto &cell) { return cell.id == omittedCell.id; });
  std::erase_if(domain.a5.occurrences, [&](const auto &occurrence) {
    return occurrence.id.cell() == omittedCell.id;
  });
  domain.a5.cells.push_back(std::move(replacement));
  ASSERT_EQ(domain.a5.cells.size(), ordinary.a5.cells.size());
  ASSERT_EQ(domain.a5.occurrences.size(), ordinary.a5.occurrences.size());
  std::vector<BF1Failure> domainExpected{
      bf1_finding("a5:a4-foreign-cell", foreign.value()),
      bf1_finding("a5:a4-omitted-cell", omittedCell.id)};
  std::sort(domainExpected.begin(), domainExpected.end());
  ASSERT_NO_FATAL_FAILURE(bf1_expect_findings(domain, domainExpected));

  auto owner = make_m6cp2_verification_fixture(hard_rail_fixture());
  ASSERT_TRUE(verify_m6cp2_records(owner).verified());
  const auto owners = bf1_actual_owners(owner.fixture->network.phaseFront.product());
  std::map<BF1Occurrence, directional::pipeline::SurfaceOccurrence *> byId;
  for (auto &occurrence : owner.a5.occurrences) {
    ASSERT_TRUE(byId.emplace(occurrence.id, &occurrence).second);
    ASSERT_TRUE(owners.contains(occurrence.id.cell()));
    ASSERT_EQ(owners.at(occurrence.id.cell()), occurrence.topologyRegion);
  }
  directional::pipeline::SurfaceOccurrence *victim = nullptr;
  const directional::pipeline::SurfaceOccurrence *donor = nullptr;
  for (const auto &quotientClass : owner.a6.records.classes) {
    for (const auto first : quotientClass.members) {
      for (const auto second : quotientClass.members) {
        auto *candidate = byId.at(first);
        const auto *other = byId.at(second);
        if (candidate->support == other->support &&
            candidate->topologyRegion != other->topologyRegion &&
            !candidate->cornerWedgeBindings.empty() &&
            candidate->cornerWedgeIsolation.empty() &&
            !other->cornerWedgeBindings.empty()) {
          victim = candidate;
          donor = other;
          break;
        }
      }
      if (victim != nullptr) break;
    }
    if (victim != nullptr) break;
  }
  ASSERT_NE(victim, nullptr);
  ASSERT_NE(donor, nullptr);
  ASSERT_NE(victim->id.cell(), donor->id.cell());
  ASSERT_EQ(victim->support, donor->support);
  ASSERT_NE(owners.at(victim->id.cell()), owners.at(donor->id.cell()));
  const auto id = victim->id;
  victim->topologyRegion = donor->topologyRegion;
  victim->chartComponent = donor->chartComponent;
  victim->cornerWedgeBindings = donor->cornerWedgeBindings;
  victim->cornerWedgeSheets = donor->cornerWedgeSheets;
  victim->cornerWedgeIsolation = donor->cornerWedgeIsolation;
  ASSERT_NO_FATAL_FAILURE(bf2_repeat_first_binding(*victim));
  bf1_expect_findings(owner, {bf1_finding("a5:a4-cell-region", id.cell(), id)});
}

} // namespace

namespace {

BF1Failure bf2b1_corner_support_failure(const BF1Occurrence occurrence) {
  return bf1_finding("a5:a4-corner-support", occurrence.cell(), occurrence,
                     BF1Stage::A5, BF1Code::SourceSupportIncidenceMismatch);
}

template <typename Cells>
auto bf2b1_cell_by_id(Cells &cells, const BF1Cell id) {
  return std::find_if(cells.begin(), cells.end(),
                      [&](const auto &cell) { return cell.id == id; });
}

// A genuine baseline supplies both the typed support and its original trace.
// The modified checked-factory A4 is diagnostic input, never a claim that the
// A4/A5 producers accept this altered geometric cell.
void bf2b1_copy_foreign_support_corner(PhaseFrontDraft &draft,
                                      const M6CP2VerificationFixture &records,
                                      const BF1Occurrence victimId) {
  const auto &original = records.fixture->network.phaseFront.product();
  const auto victim = std::find_if(records.a5.occurrences.begin(),
      records.a5.occurrences.end(),
      [&](const auto &occurrence) { return occurrence.id == victimId; });
  ASSERT_NE(victim, records.a5.occurrences.end());
  const auto donor = std::find_if(records.a5.occurrences.begin(),
      records.a5.occurrences.end(), [&](const auto &occurrence) {
        return occurrence.topologyRegion == victim->topologyRegion &&
               occurrence.support != victim->support;
      });
  ASSERT_NE(donor, records.a5.occurrences.end());
  const auto donorCell = bf2b1_cell_by_id(original.cells(), donor->id.cell());
  ASSERT_NE(donorCell, original.cells().end());
  const auto &donorTrace =
      donorCell->corners[donor->id.canonical_corner_role()];
  ASSERT_EQ(donorTrace.face, donor->point.face);
  ASSERT_TRUE((donorTrace.barycentric.transpose().array() ==
               donor->point.barycentric.array()).all());
  const auto target = bf2b1_cell_by_id(draft.cells, victimId.cell());
  ASSERT_NE(target, draft.cells.end());
  auto &corner = target->corners[victimId.canonical_corner_role()];
  ASSERT_EQ(corner.face, victim->point.face);
  ASSERT_TRUE((corner.barycentric.transpose().array() ==
               victim->point.barycentric.array()).all());
  corner = donorTrace;
}

// Complete finding vectors under both actual-A4 and downstream A5 storage
// reversal. Rebuilding through the existing checked factory preserves A0/A3
// inputs, cell IDs/regions, sides and certificates; no producer is an oracle.
void bf2b1_expect_findings(M6CP2VerificationFixture records,
                           PhaseFrontDraft draft,
                           const std::vector<BF1Failure> &expected) {
  const auto check = [&]() {
    const auto construction = construct_phase_front_product(draft);
    const auto *front =
        std::get_if<directional::geometry::SurfacePhaseFrontProduct>(
            &construction);
    ASSERT_NE(front, nullptr);
    const auto report =
        directional::pipeline::SurfaceProductVerifier::verify_records(
            records.fixture->mesh.V, records.fixture->mesh.F, *front,
            records.a5, records.a6, records.a7);
    EXPECT_EQ(report.findings, expected);
  };
  ASSERT_NO_FATAL_FAILURE(check());
  std::reverse(draft.cells.begin(), draft.cells.end());
  std::reverse(records.a5.cells.begin(), records.a5.cells.end());
  std::reverse(records.a5.occurrences.begin(), records.a5.occurrences.end());
  std::reverse(records.a5.ownedRelations.begin(), records.a5.ownedRelations.end());
  ASSERT_NO_FATAL_FAILURE(check());
}

TEST(M6CP3, VerifierRejectsA4CornerRoleSupportPermutation) {
  const auto records = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_TRUE(verify_m6cp2_records(records).verified());
  auto draft = phase_front_draft(*records.fixture);
  ASSERT_FALSE(draft.cells.empty());
  auto &cell = draft.cells.front();
  std::array<const directional::pipeline::SurfaceOccurrence *, 4> roles{};
  for (std::size_t role = 0U; role < roles.size(); ++role) {
    const auto id = BF1Occurrence::from_cell_corner(cell.id, role);
    ASSERT_TRUE(id.has_value());
    const auto found = std::find_if(records.a5.occurrences.begin(),
        records.a5.occurrences.end(),
        [&](const auto &occurrence) { return occurrence.id == id.value(); });
    ASSERT_NE(found, records.a5.occurrences.end());
    roles[role] = &*found;
    ASSERT_EQ(cell.corners[role].face, found->point.face);
    ASSERT_TRUE((cell.corners[role].barycentric.transpose().array() ==
                 found->point.barycentric.array()).all());
  }
  std::vector<BF1Failure> expected;
  for (std::size_t role = 0U; role < roles.size(); ++role) {
    if (roles[role]->support != roles[(role + 1U) % roles.size()]->support)
      expected.push_back(bf2b1_corner_support_failure(roles[role]->id));
  }
  ASSERT_GE(expected.size(), 2U);
  std::sort(expected.begin(), expected.end());
  // A cell-level support multiset is unchanged. Only the role binding is
  // wrong, so a set-only check or a check of one representative cannot pass.
  std::rotate(cell.corners.begin(), std::next(cell.corners.begin()),
               cell.corners.end());
  bf2b1_expect_findings(records, draft, expected);
}

TEST(M6CP3, VerifierRejectsInvalidActualA4CornerSupport) {
  const auto records = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_TRUE(verify_m6cp2_records(records).verified());
  ASSERT_FALSE(records.a5.occurrences.empty());
  const auto victim = records.a5.occurrences.front().id;
  const std::array<const char *, 5> cases{
      "negative-face", "out-of-range-face", "nonfinite-barycentric",
      "zero-barycentric-sum", "out-of-range-barycentric"};
  for (std::size_t test = 0U; test < cases.size(); ++test) {
    SCOPED_TRACE(cases[test]);
    auto draft = phase_front_draft(*records.fixture);
    const auto cell = bf2b1_cell_by_id(draft.cells, victim.cell());
    ASSERT_NE(cell, draft.cells.end());
    auto &corner = cell->corners[victim.canonical_corner_role()];
    if (test == 0U) corner.face = -1;
    else if (test == 1U) corner.face = static_cast<int>(records.fixture->mesh.F.rows());
    else if (test == 2U)
      corner.barycentric(0) = std::numeric_limits<double>::quiet_NaN();
    else if (test == 3U) corner.barycentric.setZero();
    else corner.barycentric << -0.25, 0.5, 0.75;
    // The checked A4 factory currently admits these cell payloads. The helper
    // asserts that premise instead of skipping an unreachable negative.
    bf2b1_expect_findings(records, draft,
                          {bf2b1_corner_support_failure(victim)});
  }
}

TEST(M6CP3, VerifierReportsAllActualA4CornerSupportMismatches) {
  const auto permutedFixture = make_square_fixture_with_reversed_source_face_rows();
  const auto original = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_TRUE(verify_m6cp2_records(original).verified());
  ASSERT_GT(original.a5.cells.size(), 1U);
  ASSERT_FALSE(original.a5.occurrences.empty());
  const auto first = original.a5.occurrences.front().id;
  const auto last = original.a5.occurrences.back().id;
  ASSERT_NE(first.cell(), last.cell());
  std::vector<BF1Failure> expected{
      bf2b1_corner_support_failure(first), bf2b1_corner_support_failure(last)};
  std::sort(expected.begin(), expected.end());
  const std::array<const PhaseFrontFixture *, 2> fixtures{
      &square_fixture(), &permutedFixture};
  for (const auto *fixture : fixtures) {
    const auto records = make_m6cp2_verification_fixture(*fixture);
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    auto draft = phase_front_draft(*fixture);
    ASSERT_NO_FATAL_FAILURE(
        bf2b1_copy_foreign_support_corner(draft, records, first));
    ASSERT_NO_FATAL_FAILURE(
        bf2b1_copy_foreign_support_corner(draft, records, last));
    bf2b1_expect_findings(records, draft, expected);
  }
}

TEST(M6CP3, VerifierPreservesGenuineAndReexpressedA4CornerSupports) {
  const auto reversed = make_square_fixture_with_reversed_source_face_rows();
  const auto reversedSplit =
      make_split_isolation_fixture_with_reversed_source_face_rows();
  const std::array<const PhaseFrontFixture *, 5> fixtures{
      &square_fixture(), &reversed, &split_isolation_fixture(),
      &reversedSplit, &hard_rail_fixture()};
  using Kind = directional::authority::SourceSupportKind;
  using Signature = std::map<BF1Occurrence, directional::authority::SourceSupport>;
  std::array<Signature, 4> signatures;
  std::set<Kind> observedKinds;
  for (std::size_t run = 0U; run < fixtures.size(); ++run) {
    const auto records = make_m6cp2_verification_fixture(*fixtures[run]);
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    for (const auto &occurrence : records.a5.occurrences) {
      observedKinds.insert(directional::authority::support_kind(occurrence.support));
      if (run < signatures.size()) {
        ASSERT_TRUE(signatures[run].emplace(occurrence.id, occurrence.support).second); }
    }
    bf2b1_expect_findings(records, phase_front_draft(*fixtures[run]), {});
  }
  EXPECT_EQ(observedKinds, (std::set<Kind>{
      Kind::Vertex, Kind::Edge, Kind::FaceInterior}));
  EXPECT_EQ(signatures[0], signatures[1]);
  EXPECT_EQ(signatures[2], signatures[3]);

  // These are support-boundary metamorphic controls, not regenerated A4/A5
  // producer acceptance: re-express the same source point through its other
  // incident source face, while leaving the genuine downstream records fixed.
  // Typed vertex/edge support must survive; a point-face equality rule would
  // reject it. No same-edge/face coordinate displacement is accepted here.
  const std::array<const PhaseFrontFixture *, 2> reexpress{
      &square_fixture(), &split_isolation_fixture()};
  for (const auto *fixture : reexpress) {
    const auto records = make_m6cp2_verification_fixture(*fixture);
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    for (const Kind kind : {Kind::Vertex, Kind::Edge}) {
      auto draft = phase_front_draft(*fixture);
      bool changed = false;
      for (const auto &occurrence : records.a5.occurrences) {
        if (directional::authority::support_kind(occurrence.support) != kind)
          continue;
        const auto cell = bf2b1_cell_by_id(draft.cells, occurrence.id.cell());
        ASSERT_NE(cell, draft.cells.end());
        auto &corner = cell->corners[occurrence.id.canonical_corner_role()];
        ASSERT_EQ(corner.face, occurrence.point.face);
        for (int row = 0; row < fixture->mesh.F.rows() && !changed; ++row) {
          if (row == corner.face) continue;
          Eigen::RowVector3d weights = Eigen::RowVector3d::Zero();
          bool samePoint = true;
          for (int old = 0; old < 3; ++old) {
            if (corner.barycentric(old) == 0.0) continue;
            const int vertex = fixture->mesh.F(corner.face, old);
            int target = -1;
            for (int next = 0; next < 3; ++next)
              if (fixture->mesh.F(row, next) == vertex) target = next;
            if (target < 0) { samePoint = false; break; }
            weights(target) = corner.barycentric(old);
          }
          if (!samePoint) continue;
          const int before = corner.face;
          corner.face = row;
          corner.barycentric = weights;
          ASSERT_NE(corner.face, before);
          changed = true;
        }
        if (changed) break;
      }
      ASSERT_TRUE(changed);
      bf2b1_expect_findings(records, draft, {});
    }
  }
}

TEST(M6CP3, VerifierPreservesEarlierPartitionsBeforeA4CornerSupport) {
  const auto baseline = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_TRUE(verify_m6cp2_records(baseline).verified());
  ASSERT_GE(baseline.a5.occurrences.size(), 3U);
  const auto cornerVictim = baseline.a5.occurrences.front().id;
  auto badCorner = phase_front_draft(*baseline.fixture);
  ASSERT_NO_FATAL_FAILURE(
      bf2b1_copy_foreign_support_corner(badCorner, baseline, cornerVictim));
  ASSERT_NO_FATAL_FAILURE(bf2b1_expect_findings(baseline, badCorner,
      {bf2b1_corner_support_failure(cornerVictim)}));

  const std::array<const char *, 6> cases{
      "identity", "complete-source-incidence", "chart-component",
      "omitted-actual-cell-domain", "duplicate-face", "all-duplicate-faces"};
  for (std::size_t test = 0U; test < cases.size(); ++test) {
    SCOPED_TRACE(cases[test]);
    auto records = baseline;
    auto &last = records.a5.occurrences.back();
    ASSERT_NE(last.id, cornerVictim);
    std::vector<BF1Failure> expected;
    if (test == 0U) {
      expected.push_back(bf1_finding("a5:duplicate-occurrence", {}, last.id));
      const auto repeated = last;
      records.a5.occurrences.push_back(repeated);
    } else if (test == 1U) {
      const auto donor = std::find_if(records.a5.occurrences.begin(),
          records.a5.occurrences.end(), [&](const auto &occurrence) {
            return occurrence.support != last.support;
          });
      ASSERT_NE(donor, records.a5.occurrences.end());
      last.support = donor->support;
      expected.push_back(bf1_finding("a5:support-resolver", last.id.cell(),
          last.id, BF1Stage::A5, BF1Code::SourceSupportIncidenceMismatch));
      auto &sheet = records.a5.occurrences[1];
      ASSERT_NE(sheet.id, cornerVictim);
      ASSERT_NE(sheet.id, last.id);
      const auto wrong = test_isolation_sheet_id(1);
      ASSERT_NE(sheet.cornerWedgeBindings.front().sheet, wrong);
      sheet.cornerWedgeBindings.front().sheet = wrong;
      auto finding = m6cp3_wedge_region_owner_failure(sheet.id);
      finding.locus.site = "a5:wedge-bindings";
      expected.push_back(finding);
    } else if (test == 2U) {
      ASSERT_TRUE(last.chartComponent.valid);
      last.chartComponent.valid = false;
      expected.push_back(m6cp3_wedge_chart_component_failure(last.id));
    } else if (test == 3U) {
      records.a5.cells.clear();
      records.a5.occurrences.clear();
      for (const auto &cell : badCorner.cells)
        expected.push_back(bf1_finding("a5:a4-omitted-cell", cell.id));
    } else {
      ASSERT_NO_FATAL_FAILURE(bf2_repeat_first_binding(last));
      expected.push_back(bf2_wedge_face_failure(last.id));
      if (test == 5U) {
        auto &second = records.a5.occurrences[1];
        ASSERT_NE(second.id, cornerVictim);
        ASSERT_NE(second.id, last.id);
        ASSERT_NO_FATAL_FAILURE(bf2_repeat_first_binding(second));
        expected.push_back(bf2_wedge_face_failure(second.id));
      }
    }
    std::sort(expected.begin(), expected.end());
    bf2b1_expect_findings(records, badCorner, expected);
  }

  // A0 source binding owns refusal before the new corner-support partition.
  const auto construction = construct_phase_front_product(badCorner);
  const auto *front =
      std::get_if<directional::geometry::SurfacePhaseFrontProduct>(&construction);
  ASSERT_NE(front, nullptr);
  auto invalidFaces = baseline.fixture->mesh.F;
  invalidFaces(0, 0) = invalidFaces(0, 1);
  EXPECT_EQ(directional::pipeline::SurfaceProductVerifier::verify_records(
      baseline.fixture->mesh.V, invalidFaces, *front, baseline.a5,
      baseline.a6, baseline.a7).findings,
      (std::vector<BF1Failure>{bf1_finding("a0:source-faces", {}, {},
          BF1Stage::A0, BF1Code::SourceIncidenceMismatch)}));

  // Diagnostic source authority is still authenticated against the actual A4.
  const auto split = make_m6cp2_verification_fixture(split_isolation_fixture());
  ASSERT_TRUE(verify_m6cp2_records(split).verified());
  EXPECT_EQ(directional::pipeline::SurfaceProductVerifier::
      verify_records_with_diagnostic_authority(
          split.fixture->mesh.V, split.fixture->mesh.F, *front,
          split.fixture->network.phaseFront.product().sourceTopologyRegions(),
          split.fixture->network.phaseFront.product().hardFeatureEdges(),
          split.a5, split.a6, split.a7).findings,
      (std::vector<BF1Failure>{bf1_finding("a0:a4-source-authority", {}, {},
          BF1Stage::A0, BF1Code::SourceIncidenceMismatch)}));

  const auto hard = make_m6cp2_verification_fixture(hard_rail_fixture());
  ASSERT_TRUE(verify_m6cp2_records(hard).verified());
  auto hardDraft = phase_front_draft(*hard.fixture);
  ASSERT_NO_FATAL_FAILURE(bf2b1_copy_foreign_support_corner(
      hardDraft, hard, hard.a5.occurrences.front().id));
  auto selected = hard;
  const auto relation = std::find_if(selected.a5.ownedRelations.begin(),
      selected.a5.ownedRelations.end(), [](const auto &value) {
        return value.evidence.canonicalSelectedStep.has_value() &&
               value.evidence.canonicalRelationValue.has_value();
      });
  ASSERT_NE(relation, selected.a5.ownedRelations.end());
  relation->evidence.canonicalRelationValue->shift.x += 1;
  BF1Failure selectedFailure;
  selectedFailure.code = BF1Code::CertificatePayloadMismatch;
  selectedFailure.locus.stage = BF1Stage::A5;
  selectedFailure.locus.relation = relation->id;
  selectedFailure.locus.site = "a5:selected-step-value";
  bf2b1_expect_findings(selected, hardDraft, {selectedFailure});
}

} // namespace

namespace {

BF1Failure bf2b2_anchor_failure(const BF1Cell cell, const std::size_t corner,
                               const bool outgoing) {
  const auto id = BF1Occurrence::from_cell_corner(cell, corner).value();
  return bf1_finding(outgoing ? "a5:a4-outgoing-anchor" : "a5:a4-incoming-anchor",
                     cell, id, BF1Stage::A5, BF1Code::SourceIncidenceMismatch);
}

std::vector<BF1Failure> bf2b2_side_failures(const BF1Cell cell,
                                          const std::size_t side) {
  std::vector<BF1Failure> failures{
      bf2b2_anchor_failure(cell, side, true),
      bf2b2_anchor_failure(cell, (side + 1U) % 4U, false)};
  std::sort(failures.begin(), failures.end());
  return failures;
}

TEST(M6CP3, VerifierRejectsMissingAndZeroOnlyA4SidePaths) {
  const auto reversed = make_square_fixture_with_reversed_source_face_rows();
  for (const auto *fixture : {&square_fixture(), &reversed}) {
    const auto records = make_m6cp2_verification_fixture(*fixture);
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    for (int mode = 0; mode < 3; ++mode) {
      auto draft = phase_front_draft(*fixture);
      ASSERT_GT(draft.cells.size(), 1U);
      auto &first = draft.cells.front();
      ASSERT_FALSE(first.boundaryPaths[0].empty());
      auto expected = bf2b2_side_failures(first.id, 0U);
      if (mode == 1) {
        for (auto &segment : first.boundaryPaths[0])
          segment.endBarycentric = segment.startBarycentric;
      } else {
        first.boundaryPaths[0].clear();
      }
      if (mode == 2) {
        auto &last = draft.cells.back();
        ASSERT_NE(first.id, last.id);
        last.boundaryPaths[2].clear();
        const auto more = bf2b2_side_failures(last.id, 2U);
        expected.insert(expected.end(), more.begin(), more.end());
        std::sort(expected.begin(), expected.end());
      }
      bf2b1_expect_findings(records, draft, expected);
    }
  }
}

TEST(M6CP3, VerifierRejectsInvalidA4SideAnchorInputs) {
  const auto records = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_TRUE(verify_m6cp2_records(records).verified());
  for (int mode = 0; mode < 6; ++mode) {
    auto draft = phase_front_draft(*records.fixture);
    ASSERT_FALSE(draft.cells.empty());
    auto &cell = draft.cells.front();
    ASSERT_FALSE(cell.boundaryPaths[0].empty());
    auto expected = bf2b2_side_failures(cell.id, 0U);
    auto &segment = cell.boundaryPaths[0].front();
    if (mode == 0) segment.face = -1;
    else if (mode == 1) segment.face = static_cast<int>(records.fixture->mesh.F.rows());
    else if (mode == 2)
      segment.startBarycentric(0) = std::numeric_limits<double>::quiet_NaN();
    else if (mode == 3) segment.startBarycentric.setZero();
    else if (mode == 4) segment.startBarycentric << -0.25, 0.5, 0.75;
    else {
      cell.orientationValidated = false;
      expected = {bf1_finding("a5:a4-cell-orientation", cell.id, {},
          BF1Stage::A5, BF1Code::SourceIncidenceMismatch)};
    }
    bf2b1_expect_findings(records, draft, expected);
  }
}

TEST(M6CP3, VerifierBindsIncomingAndOutgoingWedgeAnchors) {
  const auto baseline = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_TRUE(verify_m6cp2_records(baseline).verified());
  const auto witness = std::find_if(baseline.a5.occurrences.begin(),
      baseline.a5.occurrences.end(), [](const auto &value) {
        return value.cornerWedgeBindings.size() == 2U;
      });
  ASSERT_NE(witness, baseline.a5.occurrences.end());
  ASSERT_NE(witness->cornerWedgeBindings.front(), witness->cornerWedgeBindings.back());
  ASSERT_EQ(witness->cornerWedgeSheets.size(), 1U);
  for (int mode = 0; mode < 3; ++mode) {
    auto records = baseline;
    auto target = std::find_if(records.a5.occurrences.begin(),
        records.a5.occurrences.end(),
        [&](const auto &value) { return value.id == witness->id; });
    ASSERT_NE(target, records.a5.occurrences.end());
    std::vector<BF1Failure> expected;
    if (mode == 0) target->cornerWedgeBindings.erase(target->cornerWedgeBindings.begin());
    else if (mode == 1) target->cornerWedgeBindings.pop_back();
    else std::reverse(target->cornerWedgeBindings.begin(), target->cornerWedgeBindings.end());
    if (mode != 1) expected.push_back(bf2b2_anchor_failure(
        target->id.cell(), target->id.canonical_corner_role(), true));
    if (mode != 0) expected.push_back(bf2b2_anchor_failure(
        target->id.cell(), target->id.canonical_corner_role(), false));
    std::sort(expected.begin(), expected.end());
    // Two distinct same-sheet faces satisfy every earlier source/uniqueness
    // predicate. No repeated face or foreign chart hides the endpoint check.
    bf2b1_expect_findings(records, phase_front_draft(*records.fixture), expected);
  }
}

TEST(M6CP3, VerifierBindsPublishedSideEndpointAnchors) {
  const auto baseline = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_TRUE(verify_m6cp2_records(baseline).verified());
  ASSERT_FALSE(baseline.a5.cells.empty());
  for (int mode = 0; mode < 5; ++mode) {
    auto records = baseline;
    auto &cell = records.a5.cells.front();
    auto &spans = cell.directedSideAuthority[0].spans;
    ASSERT_FALSE(spans.empty());
    std::vector<BF1Failure> expected;
    if (mode == 4) {
      spans.clear();
      expected = bf2b2_side_failures(cell.id, 0U);
    } else {
      const bool outgoing = mode < 2;
      auto &binding = outgoing ? spans.front().interiorBinding : spans.back().interiorBinding;
      if (mode % 2 == 0) {
        const auto wrong = test_isolation_sheet_id(1000);
        ASSERT_NE(binding.sheet, wrong);
        binding.sheet = wrong;
      } else {
        const auto wrong = test_projection_chart(1000, 1000);
        ASSERT_NE(binding.chart, wrong);
        binding.chart = wrong;
      }
      expected.push_back(bf2b2_anchor_failure(cell.id, outgoing ? 0U : 1U, outgoing));
      if (spans.size() == 1U)
        expected.push_back(bf2b2_anchor_failure(cell.id, outgoing ? 1U : 0U, !outgoing));
      std::sort(expected.begin(), expected.end());
    }
    bf2b1_expect_findings(records, phase_front_draft(*records.fixture), expected);
  }
}

TEST(M6CP3, VerifierUsesActualA4SidePathAndSourceWinding) {
  const auto reversed = make_square_fixture_with_reversed_source_face_rows();
  const std::array<const PhaseFrontFixture *, 3> fixtures{
      &square_fixture(), &reversed, &hard_rail_fixture()};
  for (std::size_t run = 0U; run < fixtures.size(); ++run) {
    const auto &fixture = *fixtures[run];
    const auto records = make_m6cp2_verification_fixture(fixture);
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    auto draft = phase_front_draft(fixture);
    const auto boundary = std::find_if(draft.edges.begin(), draft.edges.end(),
        [&](const auto &edge) {
          return edge.filledSide >= 0 && edge.filledSide < 4 &&
                 edge.boundaryKind == (run == 2U
              ? SurfaceFrontBoundaryKind::HardRail
              : SurfaceFrontBoundaryKind::GenuineSourceBoundary);
        });
    ASSERT_NE(boundary, draft.edges.end());
    ASSERT_GE(boundary->filledSide, 0);
    ASSERT_LT(boundary->filledSide, 4);
    const auto cell = bf2b1_cell_by_id(draft.cells, boundary->filledCell);
    ASSERT_NE(cell, draft.cells.end());
    const auto side = static_cast<std::size_t>(boundary->filledSide);
    auto &path = cell->boundaryPaths[side];
    ASSERT_FALSE(path.empty());
    // Confirm the genuine path is source-edge-collinear directly from its
    // A4 midpoint and source topology, without an A5 span as expected input.
    const directional::geometry::SurfacePointSourceSupportResolver resolver(fixture.mesh.F);
    std::size_t nonzeroSegments = 0U;
    for (const auto &segment : path) {
      const auto position = [&](const Eigen::RowVector3d &weights) {
        return Eigen::Vector3d(
            weights(0) * fixture.mesh.V.row(fixture.mesh.F(segment.face, 0)).transpose() +
            weights(1) * fixture.mesh.V.row(fixture.mesh.F(segment.face, 1)).transpose() +
            weights(2) * fixture.mesh.V.row(fixture.mesh.F(segment.face, 2)).transpose());
      };
      const auto start = position(segment.startBarycentric);
      const auto end = position(segment.endBarycentric);
      ASSERT_TRUE(start.allFinite());
      ASSERT_TRUE(end.allFinite());
      if ((end - start).squaredNorm() == 0.0) continue;
      ++nonzeroSegments;
      directional::geometry::SurfacePoint midpoint;
      midpoint.face = segment.face;
      midpoint.barycentric = (0.5 * (segment.startBarycentric + segment.endBarycentric)).transpose();
      const auto resolved = resolver.resolve(midpoint);
      ASSERT_TRUE(resolved.valid());
      ASSERT_TRUE(std::holds_alternative<directional::authority::SourceEdgeSupport>(
          resolved.identity.value()));
    }
    ASSERT_GT(nonzeroSegments, 0U);
    std::reverse(path.begin(), path.end());
    for (auto &segment : path) std::swap(segment.startBarycentric, segment.endBarycentric);
    // Corner support, submitted sides and submitted wedge endpoints remain
    // genuine. Only actual A4 direction changed: source-boundary winding is
    // absent, or hard-rail winding names the opposite region.
    bf2b1_expect_findings(records, draft, bf2b2_side_failures(cell->id, side));
  }
}

TEST(M6CP3, VerifierPreservesGenuineSideAnchorsAndZeroSegments) {
  const auto reversed = make_square_fixture_with_reversed_source_face_rows();
  const auto reversedSplit = make_split_isolation_fixture_with_reversed_source_face_rows();
  const std::array<const PhaseFrontFixture *, 5> fixtures{
      &square_fixture(), &reversed, &split_isolation_fixture(), &reversedSplit,
      &hard_rail_fixture()};
  for (const auto *fixture : fixtures) {
    const auto records = make_m6cp2_verification_fixture(*fixture);
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    bf2b1_expect_findings(records, phase_front_draft(*fixture), {});
    auto draft = phase_front_draft(*fixture);
    ASSERT_FALSE(draft.cells.empty());
    for (auto &cell : draft.cells) {
      for (auto &path : cell.boundaryPaths) {
        ASSERT_FALSE(path.empty());
        auto firstZero = path.front();
        firstZero.endBarycentric = firstZero.startBarycentric;
        auto lastZero = path.back();
        lastZero.startBarycentric = lastZero.endBarycentric;
        path.insert(path.begin(), firstZero);
        path.push_back(lastZero);
      }
    }
    // Diagnostic representation control: added zero segments cannot replace
    // the first/last genuine positive segment or manufacture a new anchor.
    bf2b1_expect_findings(records, draft, {});
  }
}

TEST(M6CP3, VerifierPreservesSideAnchorBinary64ZeroPredicate) {
  const auto records = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_TRUE(verify_m6cp2_records(records).verified());
  const auto &vertices = records.fixture->mesh.V;
  const auto &faces = records.fixture->mesh.F;
  ASSERT_EQ(faces(0, 0), 0);
  ASSERT_EQ(faces(0, 1), 1);
  ASSERT_TRUE(vertices.row(0).isZero());
  ASSERT_EQ(vertices(1, 0), 1.0);
  directional::geometry::SurfaceTraceSegment underflow;
  underflow.face = 0;
  underflow.startBarycentric << 1.0, 0.0, 0.0;
  underflow.endBarycentric << 1.0, 1.0e-200, 0.0;
  ASSERT_FALSE((underflow.startBarycentric.array() ==
                underflow.endBarycentric.array()).all());
  ASSERT_EQ(underflow.startBarycentric.sum(), 1.0);
  ASSERT_EQ(underflow.endBarycentric.sum(), 1.0);
  const Eigen::Vector3d start =
      underflow.startBarycentric(0) * vertices.row(faces(0, 0)).transpose() +
      underflow.startBarycentric(1) * vertices.row(faces(0, 1)).transpose() +
      underflow.startBarycentric(2) * vertices.row(faces(0, 2)).transpose();
  const Eigen::Vector3d end =
      underflow.endBarycentric(0) * vertices.row(faces(0, 0)).transpose() +
      underflow.endBarycentric(1) * vertices.row(faces(0, 1)).transpose() +
      underflow.endBarycentric(2) * vertices.row(faces(0, 2)).transpose();
  ASSERT_TRUE(start.allFinite());
  ASSERT_TRUE(end.allFinite());
  ASSERT_NE(start.x(), end.x());
  ASSERT_EQ((end - start).squaredNorm(), 0.0);
  const auto row = directional::authority::SourceFaceId::from_index(0, 2U);
  ASSERT_TRUE(row.has_value());
  const auto face = records.fixture->network.phaseFront.product()
                        .sourceTopologyRegions().topology_for_row(row.value());
  ASSERT_TRUE(std::any_of(records.a5.occurrences.begin(), records.a5.occurrences.end(),
      [&](const auto &value) { return value.cornerWedgeBindings.front().face != face; }));
  auto draft = phase_front_draft(*records.fixture);
  for (auto &cell : draft.cells)
    for (auto &path : cell.boundaryPaths) {
      ASSERT_FALSE(path.empty());
      path.insert(path.begin(), underflow);
      path.push_back(underflow);
    }
  // Scoped zero-segment representation control on unchanged genuine source
  // coordinates. Treating distinct barycentrics as positive would choose
  // face0 for every anchor and fail the independently asserted face1 premise.
  bf2b1_expect_findings(records, draft, {});
}

TEST(M6CP3, VerifierPreservesEarlierPartitionsBeforeSideAnchors) {
  const auto baseline = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_TRUE(verify_m6cp2_records(baseline).verified());
  ASSERT_GE(baseline.a5.occurrences.size(), 3U);
  auto badPath = phase_front_draft(*baseline.fixture);
  ASSERT_FALSE(badPath.cells.empty());
  const auto pathCell = badPath.cells.front().id;
  badPath.cells.front().boundaryPaths[0].clear();
  bf2b1_expect_findings(baseline, badPath, bf2b2_side_failures(pathCell, 0U));
  for (int mode = 0; mode < 7; ++mode) {
    auto records = baseline;
    auto draft = badPath;
    auto &last = records.a5.occurrences.back();
    auto &other = records.a5.occurrences[1];
    ASSERT_NE(last.id, other.id);
    std::vector<BF1Failure> expected;
    if (mode == 0) {
      expected = {bf1_finding("a5:duplicate-occurrence", {}, last.id)};
      const auto repeated = last;
      records.a5.occurrences.push_back(repeated);
    } else if (mode == 1) {
      for (auto *target : {&last, &other}) {
        target->cornerWedgeBindings.front().sheet = test_isolation_sheet_id(1000);
        expected.push_back(bf1_finding("a5:wedge-bindings", target->id.cell(),
            target->id, BF1Stage::A5, BF1Code::SourceIncidenceMismatch));
      }
    } else if (mode == 2) {
      last.chartComponent.valid = false;
      expected = {m6cp3_wedge_chart_component_failure(last.id)};
    } else if (mode == 3) {
      records.a5.cells.clear();
      records.a5.occurrences.clear();
      for (const auto &cell : draft.cells)
        expected.push_back(bf1_finding("a5:a4-omitted-cell", cell.id));
    } else if (mode == 4) {
      for (auto *target : {&last, &other}) {
        ASSERT_NO_FATAL_FAILURE(bf2_repeat_first_binding(*target));
        expected.push_back(bf2_wedge_face_failure(target->id));
      }
    } else if (mode == 5) {
      for (const auto id : {last.id, other.id}) {
        ASSERT_NO_FATAL_FAILURE(bf2b1_copy_foreign_support_corner(draft, records, id));
        expected.push_back(bf2b1_corner_support_failure(id));
      }
    } else {
      const auto wrong = test_topology_region_id(1000);
      last.topologyRegion = wrong;
      expected = {m6cp3_wedge_region_owner_failure(last.id)};
    }
    std::sort(expected.begin(), expected.end());
    bf2b1_expect_findings(records, draft, expected);
  }
  const auto construction = construct_phase_front_product(badPath);
  const auto *front = std::get_if<directional::geometry::SurfacePhaseFrontProduct>(&construction);
  ASSERT_NE(front, nullptr);
  auto invalidFaces = baseline.fixture->mesh.F;
  invalidFaces(0, 0) = invalidFaces(0, 1);
  EXPECT_EQ(directional::pipeline::SurfaceProductVerifier::verify_records(
      baseline.fixture->mesh.V, invalidFaces, *front, baseline.a5, baseline.a6,
      baseline.a7).findings, (std::vector<BF1Failure>{bf1_finding(
          "a0:source-faces", {}, {}, BF1Stage::A0, BF1Code::SourceIncidenceMismatch)}));
  const auto split = make_m6cp2_verification_fixture(split_isolation_fixture());
  ASSERT_TRUE(verify_m6cp2_records(split).verified());
  EXPECT_EQ(directional::pipeline::SurfaceProductVerifier::verify_records_with_diagnostic_authority(
      split.fixture->mesh.V, split.fixture->mesh.F, *front,
      split.fixture->network.phaseFront.product().sourceTopologyRegions(),
      split.fixture->network.phaseFront.product().hardFeatureEdges(), split.a5,
      split.a6, split.a7).findings,
      (std::vector<BF1Failure>{bf1_finding("a0:a4-source-authority", {}, {},
          BF1Stage::A0, BF1Code::SourceIncidenceMismatch)}));
  auto hard = make_m6cp2_verification_fixture(hard_rail_fixture());
  ASSERT_TRUE(verify_m6cp2_records(hard).verified());
  auto hardDraft = phase_front_draft(*hard.fixture);
  hardDraft.cells.front().boundaryPaths[0].clear();
  const auto relation = std::find_if(hard.a5.ownedRelations.begin(),
      hard.a5.ownedRelations.end(), [](const auto &value) {
        return value.evidence.canonicalSelectedStep.has_value() &&
               value.evidence.canonicalRelationValue.has_value();
      });
  ASSERT_NE(relation, hard.a5.ownedRelations.end());
  relation->evidence.canonicalRelationValue->shift.x += 1;
  BF1Failure selected;
  selected.code = BF1Code::CertificatePayloadMismatch;
  selected.locus.stage = BF1Stage::A5;
  selected.locus.relation = relation->id;
  selected.locus.site = "a5:selected-step-value";
  bf2b1_expect_findings(hard, hardDraft, {selected});
}

} // namespace

namespace {

enum class CornerFanDomain { BoundaryVertex, InteriorVertex };

PhaseFrontFixture make_ordered_corner_fan_fixture(
    const CornerFanDomain domain, const bool reverseSourceFaceRows = false,
    const bool twoComponents = false, const bool splitIsolation = false) {
  const std::vector<Eigen::Vector2d> points =
      domain == CornerFanDomain::BoundaryVertex
          ? std::vector<Eigen::Vector2d>{
                {0.0, 0.0}, {1.0, 0.0}, {1.0, 0.25}, {1.0, 0.5},
                {1.0, 0.75}, {1.0, 1.0}, {0.75, 1.0}, {0.5, 1.0},
                {0.25, 1.0}, {0.0, 1.0}}
          : std::vector<Eigen::Vector2d>{
                {0.5, 0.5}, {0.0, 0.0}, {0.5, 0.0}, {1.0, 0.0},
                {1.0, 0.5}, {1.0, 1.0}, {0.5, 1.0}, {0.0, 1.0},
                {0.0, 0.5}};
  const int copies = twoComponents ? 2 : 1;
  const int vertexCount = static_cast<int>(points.size());
  Eigen::MatrixXd vertices(copies * vertexCount, 3);
  Eigen::MatrixXi faces(copies * 8, 3);
  PhaseFrontFixture fixture;
  for (int copy = 0; copy < copies; ++copy) {
    const int offset = copy * vertexCount;
    for (int vertex = 0; vertex < vertexCount; ++vertex)
      vertices.row(offset + vertex) << points[vertex].x() + 2.0 * copy,
          points[vertex].y(), 0.0;
    for (int face = 0; face < 8; ++face) {
      const int next = domain == CornerFanDomain::InteriorVertex && face == 7
                           ? 1 : face + 2;
      faces.row(copy * 8 + face) << offset, offset + face + 1, offset + next;
      fixture.components.push_back(copy);
      fixture.sheets.push_back(splitIsolation ? 4 * copy + face / 2 : copy);
    }
  }
  if (reverseSourceFaceRows) {
    const Eigen::MatrixXi original = faces;
    for (int row = 0; row < faces.rows(); ++row)
      faces.row(row) = original.row(faces.rows() - 1 - row);
    std::reverse(fixture.components.begin(), fixture.components.end());
    std::reverse(fixture.sheets.begin(), fixture.sheets.end());
  }
  fixture.mesh.set_mesh(vertices, faces);
  const auto field = directional::pipeline::finalize_surface_cell_raw_cross_field(
      fixture.mesh, constant_xy_field(faces.rows()));
  directional::geometry::SurfaceCellTracingOptions options;
  options.defaultTargetSize = 0.5;
  options.sourceFaceComponents = fixture.components;
  options.sourceFaceSheets = fixture.sheets;
  bind_phase_front_fixture_atlas(fixture, field, options);
  fixture.network = directional::geometry::build_surface_cell_network(
      fixture.mesh.V, fixture.mesh.F, field,
      Eigen::VectorXd::Constant(vertices.rows(), 0.5), options);
  require_produced(fixture, "ordered corner fan");
  return fixture;
}

directional::authority::SourceFaceTopologyKey corner_fan_face(
    const int first, const int second, const int third, const std::size_t extent) {
  using directional::authority::SourceVertexId;
  return directional::authority::SourceFaceTopologyKey::make({
      SourceVertexId::from_index(first, extent).value(),
      SourceVertexId::from_index(second, extent).value(),
      SourceVertexId::from_index(third, extent).value()}).value();
}

template <typename Records>
auto boundary_corner_fan(Records &records, const std::size_t vertex) {
  return std::find_if(records.a5.occurrences.begin(), records.a5.occurrences.end(),
      [&](const auto &occurrence) {
        const auto *support =
            std::get_if<directional::authority::SourceVertexSupport>(
                &occurrence.support);
        return support != nullptr && support->vertex.index() == vertex;
      });
}

void expect_complete_boundary_corner_fan(
    const M6CP2VerificationFixture &records, const int vertex) {
  const auto found = boundary_corner_fan(records, vertex);
  ASSERT_NE(found, records.a5.occurrences.end());
  ASSERT_EQ(found->cornerWedgeBindings.size(), 8U);
  const auto &front = records.fixture->network.phaseFront.product();
  const auto owner = std::find_if(front.cells().begin(), front.cells().end(),
      [&](const auto &cell) { return cell.id == found->id.cell(); });
  ASSERT_NE(owner, front.cells().end());
  ASSERT_TRUE(owner->orientationValidated);
  ASSERT_EQ(owner->sourceTopologyRegion, found->topologyRegion);
  const auto role = found->id.canonical_corner_role();
  const auto &corner = owner->corners[role];
  bool exactVertex = false;
  for (int local = 0; local < 3; ++local)
    exactVertex = exactVertex ||
        (records.fixture->mesh.F(corner.face, local) == vertex &&
         corner.barycentric(local) == 1.0);
  ASSERT_TRUE(exactVertex);
  const auto extent = static_cast<std::size_t>(records.fixture->mesh.V.rows());
  for (int index = 0; index < 8; ++index)
    EXPECT_EQ(found->cornerWedgeBindings[index].face,
              corner_fan_face(vertex, vertex + index + 1,
                              vertex + index + 2, extent));
  const auto cell = std::find_if(records.a5.cells.begin(), records.a5.cells.end(),
      [&](const auto &item) { return item.id == found->id.cell(); });
  ASSERT_NE(cell, records.a5.cells.end());
  ASSERT_FALSE(cell->directedSideAuthority[role].spans.empty());
  ASSERT_FALSE(cell->directedSideAuthority[(role + 3U) % 4U].spans.empty());
  EXPECT_EQ(cell->directedSideAuthority[role].spans.front().interiorBinding,
            found->cornerWedgeBindings.front());
  EXPECT_EQ(cell->directedSideAuthority[(role + 3U) % 4U].spans.back().interiorBinding,
            found->cornerWedgeBindings.back());
  ASSERT_EQ(found->cornerWedgeSheets.size(), 1U);
  ASSERT_TRUE(found->cornerWedgeIsolation.empty());
}

directional::pipeline::VerificationFailure ordered_corner_fan_failure(
    const directional::authority::OccurrenceId id) {
  directional::pipeline::VerificationFailure failure;
  failure.code = directional::pipeline::VerificationFailureCode::SourceIncidenceMismatch;
  failure.locus.stage = directional::pipeline::VerificationStage::A5;
  failure.locus.cell = id.cell();
  failure.locus.occurrence = id;
  failure.locus.site = "a5:ordered-corner-fan";
  return failure;
}

void expect_unchanged_corner_fan_anchors(
    const directional::pipeline::SurfaceOccurrence &original,
    const directional::pipeline::SurfaceOccurrence &changed) {
  ASSERT_FALSE(changed.cornerWedgeBindings.empty());
  EXPECT_EQ(changed.cornerWedgeBindings.front(), original.cornerWedgeBindings.front());
  EXPECT_EQ(changed.cornerWedgeBindings.back(), original.cornerWedgeBindings.back());
  EXPECT_EQ(changed.support, original.support);
  EXPECT_EQ(changed.topologyRegion, original.topologyRegion);
  EXPECT_EQ(changed.chartComponent, original.chartComponent);
  EXPECT_EQ(changed.cornerWedgeSheets, original.cornerWedgeSheets);
  EXPECT_EQ(changed.cornerWedgeIsolation, original.cornerWedgeIsolation);
  std::set<directional::authority::SourceFaceTopologyKey> uniqueFaces;
  for (const auto &binding : changed.cornerWedgeBindings)
    ASSERT_TRUE(uniqueFaces.insert(binding.face).second);
}

TEST(SurfaceProductVerifier, PreservesCompleteOrderedCornerFans) {
  using Signature = std::map<directional::authority::OccurrenceId,
      std::vector<directional::pipeline::CornerWedgeFaceBinding>>;
  for (const bool twoComponents : {false, true}) {
    Signature baseline;
    for (const bool reversed : {false, true}) {
      const auto fixture = make_ordered_corner_fan_fixture(
          CornerFanDomain::BoundaryVertex, reversed, twoComponents);
      const auto records = make_m6cp2_verification_fixture(fixture);
      ASSERT_TRUE(verify_m6cp2_records(records).verified());
      ASSERT_EQ(fixture.network.phaseFront.product().cells().size(),
                twoComponents ? 8U : 4U);
      ASSERT_NO_FATAL_FAILURE(expect_complete_boundary_corner_fan(records, 0));
      if (twoComponents) {
        ASSERT_NO_FATAL_FAILURE(expect_complete_boundary_corner_fan(records, 10)); }
      Signature actual;
      for (const auto &occurrence : records.a5.occurrences)
        ASSERT_TRUE(actual.emplace(occurrence.id, occurrence.cornerWedgeBindings).second);
      if (reversed) EXPECT_EQ(actual, baseline);
      else baseline = actual;
      bf2b1_expect_findings(records, phase_front_draft(fixture), {});
    }
  }
  bool hasVertex = false;
  bool hasEdge = false;
  bool hasFace = false;
  for (const auto *fixture : {&square_fixture(), &split_isolation_fixture(),
                              &hard_rail_fixture()}) {
    const auto records = make_m6cp2_verification_fixture(*fixture);
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    for (const auto &occurrence : records.a5.occurrences) {
      hasVertex = hasVertex || std::holds_alternative<
          directional::authority::SourceVertexSupport>(occurrence.support);
      hasEdge = hasEdge || std::holds_alternative<
          directional::authority::SourceEdgeSupport>(occurrence.support);
      hasFace = hasFace || std::holds_alternative<
          directional::authority::SourceFaceInteriorSupport>(occurrence.support);
    }
    bf2b1_expect_findings(records, phase_front_draft(*fixture), {});
  }
  EXPECT_TRUE(hasVertex);
  EXPECT_TRUE(hasEdge);
  EXPECT_TRUE(hasFace);
}

TEST(SurfaceProductVerifier, RejectsOmittedInteriorCornerFanFace) {
  for (const bool reversed : {false, true}) {
    const auto fixture = make_ordered_corner_fan_fixture(
        CornerFanDomain::BoundaryVertex, reversed);
    auto records = make_m6cp2_verification_fixture(fixture);
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    ASSERT_NO_FATAL_FAILURE(expect_complete_boundary_corner_fan(records, 0));
    auto victim = boundary_corner_fan(records, 0);
    ASSERT_NE(victim, records.a5.occurrences.end());
    const auto original = *victim;
    victim->cornerWedgeBindings.erase(victim->cornerWedgeBindings.begin() + 3);
    ASSERT_EQ(victim->cornerWedgeBindings.size(), 7U);
    ASSERT_NO_FATAL_FAILURE(expect_unchanged_corner_fan_anchors(original, *victim));
    bf2b1_expect_findings(records, phase_front_draft(fixture),
        {ordered_corner_fan_failure(victim->id)});
  }
}

TEST(SurfaceProductVerifier, RejectsInteriorCornerFanReversal) {
  for (const bool reversed : {false, true}) {
    const auto fixture = make_ordered_corner_fan_fixture(
        CornerFanDomain::BoundaryVertex, reversed);
    auto records = make_m6cp2_verification_fixture(fixture);
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    ASSERT_NO_FATAL_FAILURE(expect_complete_boundary_corner_fan(records, 0));
    auto victim = boundary_corner_fan(records, 0);
    ASSERT_NE(victim, records.a5.occurrences.end());
    const auto original = *victim;
    std::reverse(victim->cornerWedgeBindings.begin() + 1,
                 victim->cornerWedgeBindings.end() - 1);
    ASSERT_EQ(victim->cornerWedgeBindings.size(), 8U);
    ASSERT_NE(victim->cornerWedgeBindings, original.cornerWedgeBindings);
    ASSERT_NO_FATAL_FAILURE(expect_unchanged_corner_fan_anchors(original, *victim));
    bf2b1_expect_findings(records, phase_front_draft(fixture),
        {ordered_corner_fan_failure(victim->id)});
  }
}

TEST(SurfaceProductVerifier, RejectsDisconnectedCornerFanSubchains) {
  for (const bool reversed : {false, true}) {
    const auto fixture = make_ordered_corner_fan_fixture(
        CornerFanDomain::BoundaryVertex, reversed);
    auto records = make_m6cp2_verification_fixture(fixture);
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    ASSERT_NO_FATAL_FAILURE(expect_complete_boundary_corner_fan(records, 0));
    auto victim = boundary_corner_fan(records, 0);
    ASSERT_NE(victim, records.a5.occurrences.end());
    const auto original = *victim;
    victim->cornerWedgeBindings = {original.cornerWedgeBindings[0],
        original.cornerWedgeBindings[1], original.cornerWedgeBindings[6],
        original.cornerWedgeBindings[7]};
    ASSERT_NO_FATAL_FAILURE(expect_unchanged_corner_fan_anchors(original, *victim));
    const auto &left = victim->cornerWedgeBindings[1].face.vertices();
    const auto &right = victim->cornerWedgeBindings[2].face.vertices();
    std::size_t commonVertices = 0U;
    for (const auto vertex : left)
      commonVertices += std::find(right.begin(), right.end(), vertex) != right.end();
    ASSERT_EQ(commonVertices, 1U);
    bf2b1_expect_findings(records, phase_front_draft(fixture),
        {ordered_corner_fan_failure(victim->id)});
  }
}

TEST(SurfaceProductVerifier, RejectsOppositeWindingCornerFanArc) {
  for (const bool reversed : {false, true}) {
    const auto fixture = make_ordered_corner_fan_fixture(
        CornerFanDomain::InteriorVertex, reversed);
    auto records = make_m6cp2_verification_fixture(fixture);
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    ASSERT_EQ(fixture.network.phaseFront.product().cells().size(), 4U);
    const auto first = corner_fan_face(0, 8, 1, 9U);
    const auto last = corner_fan_face(0, 1, 2, 9U);
    auto victim = std::find_if(records.a5.occurrences.begin(),
        records.a5.occurrences.end(), [&](const auto &occurrence) {
          const auto *support =
              std::get_if<directional::authority::SourceVertexSupport>(
                  &occurrence.support);
          return support != nullptr && support->vertex.index() == 0U &&
                 occurrence.cornerWedgeBindings.size() == 2U &&
                 occurrence.cornerWedgeBindings.front().face == first &&
                 occurrence.cornerWedgeBindings.back().face == last;
        });
    ASSERT_NE(victim, records.a5.occurrences.end());
    const auto original = *victim;
    std::map<directional::authority::SourceFaceTopologyKey,
             directional::pipeline::CornerWedgeFaceBinding> genuine;
    std::size_t centerOccurrences = 0U;
    for (const auto &occurrence : records.a5.occurrences) {
      const auto *support =
          std::get_if<directional::authority::SourceVertexSupport>(&occurrence.support);
      if (support == nullptr || support->vertex.index() != 0U) continue;
      ++centerOccurrences;
      ASSERT_EQ(occurrence.cornerWedgeBindings.size(), 2U);
      for (const auto &binding : occurrence.cornerWedgeBindings) {
        const auto found = genuine.emplace(binding.face, binding).first;
        EXPECT_EQ(found->second, binding);
      }
    }
    ASSERT_EQ(centerOccurrences, 4U);
    ASSERT_EQ(genuine.size(), 8U);
    victim->cornerWedgeBindings.clear();
    for (int face = 8; face >= 1; --face) {
      const auto key = corner_fan_face(0, face, face == 8 ? 1 : face + 1, 9U);
      ASSERT_TRUE(genuine.contains(key));
      victim->cornerWedgeBindings.push_back(genuine.at(key));
    }
    ASSERT_EQ(victim->cornerWedgeBindings.size(), 8U);
    ASSERT_NO_FATAL_FAILURE(expect_unchanged_corner_fan_anchors(original, *victim));
    for (std::size_t index = 1U; index < victim->cornerWedgeBindings.size(); ++index) {
      const auto &left = victim->cornerWedgeBindings[index - 1U].face.vertices();
      const auto &right = victim->cornerWedgeBindings[index].face.vertices();
      std::size_t commonVertices = 0U;
      for (const auto vertex : left)
        commonVertices += std::find(right.begin(), right.end(), vertex) != right.end();
      ASSERT_EQ(commonVertices, 2U);
    }
    bf2b1_expect_findings(records, phase_front_draft(fixture),
        {ordered_corner_fan_failure(victim->id)});
  }
}

TEST(SurfaceProductVerifier, ReportsEveryInvalidCornerFan) {
  for (const bool reversed : {false, true}) {
    const auto fixture = make_ordered_corner_fan_fixture(
        CornerFanDomain::BoundaryVertex, reversed, true);
    auto records = make_m6cp2_verification_fixture(fixture);
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    std::vector<directional::pipeline::VerificationFailure> expected;
    for (const int vertex : {0, 10}) {
      ASSERT_NO_FATAL_FAILURE(expect_complete_boundary_corner_fan(records, vertex));
      auto victim = boundary_corner_fan(records, vertex);
      ASSERT_NE(victim, records.a5.occurrences.end());
      const auto original = *victim;
      victim->cornerWedgeBindings.erase(victim->cornerWedgeBindings.begin() + 3);
      ASSERT_NO_FATAL_FAILURE(expect_unchanged_corner_fan_anchors(original, *victim));
      expected.push_back(ordered_corner_fan_failure(victim->id));
    }
    ASSERT_EQ(expected.size(), 2U);
    std::sort(expected.begin(), expected.end());
    bf2b1_expect_findings(records, phase_front_draft(fixture), expected);
  }
}

TEST(SurfaceProductVerifier, PreservesEarlierPartitionsBeforeCornerFan) {
  const auto fixture = make_ordered_corner_fan_fixture(CornerFanDomain::BoundaryVertex);
  const auto baseline = make_m6cp2_verification_fixture(fixture);
  ASSERT_TRUE(verify_m6cp2_records(baseline).verified());
  ASSERT_NO_FATAL_FAILURE(expect_complete_boundary_corner_fan(baseline, 0));
  const std::array<const char *, 7> cases{
      "identity", "source-incidence", "chart-component", "actual-cell-domain",
      "face-uniqueness", "actual-corner-support", "side-anchors"};
  for (std::size_t test = 0U; test < cases.size(); ++test) {
    SCOPED_TRACE(cases[test]);
    auto records = baseline;
    auto draft = phase_front_draft(fixture);
    auto victim = boundary_corner_fan(records, 0);
    ASSERT_NE(victim, records.a5.occurrences.end());
    const auto victimId = victim->id;
    victim->cornerWedgeBindings.erase(victim->cornerWedgeBindings.begin() + 3);
    ASSERT_NO_FATAL_FAILURE(bf2b1_expect_findings(records, draft,
        {ordered_corner_fan_failure(victimId)}));
    auto &other = records.a5.occurrences.back();
    ASSERT_NE(other.id.cell(), victimId.cell());
    std::vector<directional::pipeline::VerificationFailure> expected;
    auto earlier = ordered_corner_fan_failure(other.id);
    if (test == 0U) {
      earlier.code = directional::pipeline::VerificationFailureCode::OccurrenceOwnershipMismatch;
      earlier.locus.cell.reset();
      earlier.locus.site = "a5:duplicate-occurrence";
      const auto duplicate = other;
      records.a5.occurrences.push_back(duplicate);
    } else if (test == 1U) {
      ASSERT_NE(other.support, victim->support);
      other.support = victim->support;
      earlier.code = directional::pipeline::VerificationFailureCode::SourceSupportIncidenceMismatch;
      earlier.locus.site = "a5:support-resolver";
    } else if (test == 2U) {
      ASSERT_TRUE(other.chartComponent.valid);
      other.chartComponent.valid = false;
      earlier.locus.site = "a5:wedge-chart-component";
    } else if (test == 3U) {
      const auto omitted = other.id.cell();
      std::erase_if(records.a5.cells, [&](const auto &cell) { return cell.id == omitted; });
      std::erase_if(records.a5.occurrences,
          [&](const auto &occurrence) { return occurrence.id.cell() == omitted; });
      earlier.code = directional::pipeline::VerificationFailureCode::OccurrenceOwnershipMismatch;
      earlier.locus.occurrence.reset();
      earlier.locus.site = "a5:a4-omitted-cell";
    } else if (test == 4U) {
      const auto repeated = other.cornerWedgeBindings.front();
      other.cornerWedgeBindings.push_back(repeated);
      earlier.locus.site = "a5:wedge-face-uniqueness";
    } else if (test == 5U) {
      ASSERT_NE(other.support, victim->support);
      const auto found = std::find_if(draft.cells.begin(), draft.cells.end(),
          [&](const auto &cell) { return cell.id == other.id.cell(); });
      ASSERT_NE(found, draft.cells.end());
      auto &corner = found->corners[other.id.canonical_corner_role()];
      corner.face = victim->point.face;
      corner.barycentric = victim->point.barycentric.transpose();
      earlier.code = directional::pipeline::VerificationFailureCode::SourceSupportIncidenceMismatch;
      earlier.locus.site = "a5:a4-corner-support";
    } else {
      const auto found = std::find_if(draft.cells.begin(), draft.cells.end(),
          [&](const auto &cell) { return cell.id == victimId.cell(); });
      ASSERT_NE(found, draft.cells.end());
      const std::size_t side = victimId.canonical_corner_role();
      found->boundaryPaths[side].clear();
      earlier = ordered_corner_fan_failure(victimId);
      earlier.locus.site = "a5:a4-outgoing-anchor";
      auto incoming = ordered_corner_fan_failure(
          directional::authority::OccurrenceId::from_cell_corner(
              victimId.cell(), (side + 1U) % 4U).value());
      incoming.locus.site = "a5:a4-incoming-anchor";
      expected.push_back(incoming);
    }
    expected.push_back(earlier);
    std::sort(expected.begin(), expected.end());
    bf2b1_expect_findings(records, draft, expected);
  }
  auto records = baseline;
  auto victim = boundary_corner_fan(records, 0);
  ASSERT_NE(victim, records.a5.occurrences.end());
  victim->cornerWedgeBindings.erase(victim->cornerWedgeBindings.begin() + 3);
  auto invalidFaces = fixture.mesh.F;
  invalidFaces(0, 0) = invalidFaces(0, 1);
  auto expected = ordered_corner_fan_failure(victim->id);
  expected.locus.stage = directional::pipeline::VerificationStage::A0;
  expected.locus.cell.reset();
  expected.locus.occurrence.reset();
  expected.locus.site = "a0:source-faces";
  EXPECT_EQ(directional::pipeline::SurfaceProductVerifier::verify_records(
      fixture.mesh.V, invalidFaces, fixture.network.phaseFront.product(),
      records.a5, records.a6, records.a7).findings,
      (std::vector<directional::pipeline::VerificationFailure>{expected}));
}

}

namespace {

using WedgeSeamTransition = directional::geometry::CornerWedgeIsolationTransition;

template <typename Records>
auto seam_corner_fan(Records &records, const CornerFanDomain domain,
                     const int copy = 0) {
  const int offset = copy * (domain == CornerFanDomain::BoundaryVertex ? 10 : 9);
  const auto extent = static_cast<std::size_t>(records.fixture->mesh.V.rows());
  return std::find_if(records.a5.occurrences.begin(), records.a5.occurrences.end(),
      [&](const auto &occurrence) {
        const auto *support =
            std::get_if<directional::authority::SourceVertexSupport>(
                &occurrence.support);
        if (support == nullptr || support->vertex.index() !=
                static_cast<std::size_t>(offset)) return false;
        if (domain == CornerFanDomain::BoundaryVertex) return true;
        return occurrence.cornerWedgeBindings.size() == 2U &&
            occurrence.cornerWedgeBindings.front().face ==
                corner_fan_face(offset, offset + 8, offset + 1, extent) &&
            occurrence.cornerWedgeBindings.back().face ==
                corner_fan_face(offset, offset + 1, offset + 2, extent);
      });
}

void expect_source_seam_certificate(
    const M6CP2VerificationFixture &records,
    const WedgeSeamTransition &expected,
    const directional::authority::SourceFaceTopologyKey &fromFace,
    const directional::authority::SourceFaceTopologyKey &toFace) {
  const auto &front = records.fixture->network.phaseFront.product();
  const auto &region = front.sourceTopologyRegions().region(expected.region);
  ASSERT_NE(std::find(region.isolation_seams().begin(),
                      region.isolation_seams().end(), expected.seam),
            region.isolation_seams().end());
  EXPECT_FALSE(front.hardFeatureEdges().contains(expected.seam));
  const auto &certificates = front.isolationSeamTransportCertificates();
  ASSERT_EQ(std::count_if(certificates.begin(), certificates.end(),
      [&](const auto &certificate) {
        return certificate.region() == expected.region &&
               certificate.seam() == expected.seam;
      }), 1);
  const auto found = std::find_if(certificates.begin(), certificates.end(),
      [&](const auto &certificate) {
        return certificate.region() == expected.region &&
               certificate.seam() == expected.seam;
      });
  ASSERT_NE(found, certificates.end());
  EXPECT_TRUE((found->firstFace() == fromFace && found->secondFace() == toFace &&
               found->firstSheet() == expected.fromSheet &&
               found->secondSheet() == expected.toSheet) ||
              (found->firstFace() == toFace && found->secondFace() == fromFace &&
               found->firstSheet() == expected.toSheet &&
               found->secondSheet() == expected.fromSheet));
}

void expect_genuine_seam_corner_fan(
    const M6CP2VerificationFixture &records, const CornerFanDomain domain,
    const int copy = 0) {
  const int offset = copy * (domain == CornerFanDomain::BoundaryVertex ? 10 : 9);
  const int sheetOffset = 4 * copy;
  const auto extent = static_cast<std::size_t>(records.fixture->mesh.V.rows());
  const auto expectedRegion = test_topology_region_id(copy);
  const auto &front = records.fixture->network.phaseFront.product();
  const auto &authority = front.sourceTopologyRegions();
  const auto found = seam_corner_fan(records, domain, copy);
  ASSERT_NE(found, records.a5.occurrences.end());
  ASSERT_EQ(found->topologyRegion, expectedRegion);
  std::vector<directional::authority::SourceFaceTopologyKey> faces;
  for (int face = 0; face < 8; ++face) {
    const int next = domain == CornerFanDomain::InteriorVertex && face == 7
                         ? 1 : face + 2;
    const auto key = corner_fan_face(offset, offset + face + 1,
                                     offset + next, extent);
    faces.push_back(key);
    const auto row = authority.row_for_topology(key);
    ASSERT_TRUE(row.has_value());
    EXPECT_EQ(authority.region_for_row(row.value()), expectedRegion);
    EXPECT_EQ(authority.sheet_for_row(row.value()),
              test_isolation_sheet_id(sheetOffset + face / 2));
  }
  std::vector<directional::authority::SourceEdgeTopologyKey> expectedSeams;
  for (const int endpoint : {3, 5, 7})
    expectedSeams.push_back(test_source_edge_topology(
        offset, offset + endpoint, extent));
  if (domain == CornerFanDomain::InteriorVertex)
    expectedSeams.push_back(test_source_edge_topology(offset, offset + 1, extent));
  std::sort(expectedSeams.begin(), expectedSeams.end());
  EXPECT_EQ(authority.region(expectedRegion).isolation_seams(), expectedSeams);
  const auto owner = std::find_if(front.cells().begin(), front.cells().end(),
      [&](const auto &cell) { return cell.id == found->id.cell(); });
  ASSERT_NE(owner, front.cells().end());
  ASSERT_TRUE(owner->orientationValidated);
  ASSERT_EQ(owner->sourceTopologyRegion, expectedRegion);
  const auto role = found->id.canonical_corner_role();
  const auto &corner = owner->corners[role];
  bool exactVertex = false;
  for (int local = 0; local < 3; ++local)
    exactVertex = exactVertex ||
        (records.fixture->mesh.F(corner.face, local) == offset &&
         corner.barycentric(local) == 1.0);
  ASSERT_TRUE(exactVertex);
  std::vector<WedgeSeamTransition> expected;
  if (domain == CornerFanDomain::BoundaryVertex) {
    ASSERT_EQ(found->cornerWedgeBindings.size(), 8U);
    for (std::size_t index = 0U; index < faces.size(); ++index)
      EXPECT_EQ(found->cornerWedgeBindings[index].face, faces[index]);
    for (int boundary = 6; boundary >= 2; boundary -= 2) {
      const WedgeSeamTransition transition{
          expectedRegion,
          test_source_edge_topology(offset, offset + boundary + 1, extent),
          test_isolation_sheet_id(sheetOffset + boundary / 2),
          test_isolation_sheet_id(sheetOffset + boundary / 2 - 1)};
      expected.push_back(transition);
      ASSERT_NO_FATAL_FAILURE(expect_source_seam_certificate(
          records, transition, faces[static_cast<std::size_t>(boundary)],
          faces[static_cast<std::size_t>(boundary - 1)]));
    }
    EXPECT_EQ(found->cornerWedgeSheets,
        (std::vector<directional::authority::IsolationSheetId>{
            test_isolation_sheet_id(sheetOffset),
            test_isolation_sheet_id(sheetOffset + 1),
            test_isolation_sheet_id(sheetOffset + 2),
            test_isolation_sheet_id(sheetOffset + 3)}));
  } else {
    ASSERT_EQ(found->cornerWedgeBindings.size(), 2U);
    EXPECT_EQ(found->cornerWedgeBindings.front().face, faces[7]);
    EXPECT_EQ(found->cornerWedgeBindings.back().face, faces[0]);
    expected.push_back({expectedRegion,
        test_source_edge_topology(offset, offset + 1, extent),
        test_isolation_sheet_id(sheetOffset),
        test_isolation_sheet_id(sheetOffset + 3)});
    ASSERT_NO_FATAL_FAILURE(expect_source_seam_certificate(
        records, expected.front(), faces[0], faces[7]));
  }
  EXPECT_EQ(found->cornerWedgeIsolation, expected);
}

directional::pipeline::VerificationFailure wedge_seam_inventory_failure(
    const directional::authority::OccurrenceId id) {
  auto failure = ordered_corner_fan_failure(id);
  failure.locus.site = "a5:wedge-seam-inventory";
  return failure;
}

TEST(SurfaceProductVerifier, PreservesExactCornerWedgeSeamInventories) {
  const auto zero = make_m6cp2_verification_fixture(square_fixture());
  ASSERT_TRUE(verify_m6cp2_records(zero).verified());
  for (const auto &occurrence : zero.a5.occurrences)
    EXPECT_TRUE(occurrence.cornerWedgeIsolation.empty());
  bf2b1_expect_findings(zero, phase_front_draft(*zero.fixture), {});
  for (const bool reversed : {false, true}) {
    const auto fixture = reversed
        ? make_split_isolation_fixture_with_reversed_source_face_rows()
        : make_square_fixture(true, false);
    const auto records = make_m6cp2_verification_fixture(fixture);
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    const auto first = boundary_corner_fan(records, 0);
    const auto last = boundary_corner_fan(records, 2);
    ASSERT_NE(first, records.a5.occurrences.end());
    ASSERT_NE(last, records.a5.occurrences.end());
    const auto seam = test_source_edge_topology(0, 2, 4U);
    const WedgeSeamTransition forward{test_topology_region_id(0), seam,
        test_isolation_sheet_id(1), test_isolation_sheet_id(0)};
    auto reverse = forward;
    std::swap(reverse.fromSheet, reverse.toSheet);
    EXPECT_EQ(first->cornerWedgeIsolation,
              (std::vector<WedgeSeamTransition>{forward}));
    EXPECT_EQ(last->cornerWedgeIsolation,
              (std::vector<WedgeSeamTransition>{reverse}));
    ASSERT_NO_FATAL_FAILURE(expect_source_seam_certificate(records, forward,
        corner_fan_face(0, 2, 3, 4U), corner_fan_face(0, 1, 2, 4U)));
    EXPECT_TRUE(std::any_of(records.a5.occurrences.begin(), records.a5.occurrences.end(),
        [](const auto &occurrence) {
          return std::holds_alternative<directional::authority::SourceEdgeSupport>(
                     occurrence.support) && occurrence.cornerWedgeIsolation.size() == 1U;
        }));
    bf2b1_expect_findings(records, phase_front_draft(fixture), {});
  }
  using Signature = std::map<directional::authority::OccurrenceId,
                             std::vector<WedgeSeamTransition>>;
  for (const auto domain : {CornerFanDomain::BoundaryVertex,
                            CornerFanDomain::InteriorVertex}) {
    for (const bool twoComponents : {false, true}) {
      Signature baseline;
      for (const bool reversed : {false, true}) {
        const auto fixture = make_ordered_corner_fan_fixture(
            domain, reversed, twoComponents, true);
        const auto records = make_m6cp2_verification_fixture(fixture);
        ASSERT_TRUE(verify_m6cp2_records(records).verified());
        ASSERT_EQ(fixture.network.phaseFront.product().cells().size(),
                  twoComponents ? 8U : 4U);
        ASSERT_EQ(fixture.network.phaseFront.product().sourceTopologyRegions().regions().size(),
                  twoComponents ? 2U : 1U);
        ASSERT_NO_FATAL_FAILURE(expect_genuine_seam_corner_fan(records, domain));
        if (twoComponents) {
          ASSERT_NO_FATAL_FAILURE(expect_genuine_seam_corner_fan(records, domain, 1)); }
        Signature actual;
        for (const auto &occurrence : records.a5.occurrences)
          ASSERT_TRUE(actual.emplace(occurrence.id, occurrence.cornerWedgeIsolation).second);
        if (reversed) EXPECT_EQ(actual, baseline);
        else baseline = actual;
        bf2b1_expect_findings(records, phase_front_draft(fixture), {});
      }
    }
  }
}

TEST(SurfaceProductVerifier, RejectsMissingCornerWedgeSeam) {
  for (const auto domain : {CornerFanDomain::BoundaryVertex,
                            CornerFanDomain::InteriorVertex}) {
    for (const bool reversed : {false, true}) {
      const auto fixture = make_ordered_corner_fan_fixture(domain, reversed, false, true);
      auto records = make_m6cp2_verification_fixture(fixture);
      ASSERT_TRUE(verify_m6cp2_records(records).verified());
      ASSERT_NO_FATAL_FAILURE(expect_genuine_seam_corner_fan(records, domain));
      auto victim = seam_corner_fan(records, domain);
      ASSERT_NE(victim, records.a5.occurrences.end());
      ASSERT_FALSE(victim->cornerWedgeIsolation.empty());
      victim->cornerWedgeIsolation.erase(victim->cornerWedgeIsolation.begin());
      bf2b1_expect_findings(records, phase_front_draft(fixture),
          {wedge_seam_inventory_failure(victim->id)});
    }
  }
}

TEST(SurfaceProductVerifier, RejectsDuplicateCornerWedgeSeam) {
  for (const auto domain : {CornerFanDomain::BoundaryVertex,
                            CornerFanDomain::InteriorVertex}) {
    for (const bool reversed : {false, true}) {
      const auto fixture = make_ordered_corner_fan_fixture(domain, reversed, false, true);
      auto records = make_m6cp2_verification_fixture(fixture);
      ASSERT_TRUE(verify_m6cp2_records(records).verified());
      ASSERT_NO_FATAL_FAILURE(expect_genuine_seam_corner_fan(records, domain));
      auto victim = seam_corner_fan(records, domain);
      ASSERT_NE(victim, records.a5.occurrences.end());
      ASSERT_FALSE(victim->cornerWedgeIsolation.empty());
      const auto duplicate = victim->cornerWedgeIsolation.front();
      victim->cornerWedgeIsolation.push_back(duplicate);
      bf2b1_expect_findings(records, phase_front_draft(fixture),
          {wedge_seam_inventory_failure(victim->id)});
    }
  }
}

TEST(SurfaceProductVerifier, RejectsReversedCornerWedgeSeam) {
  for (const auto domain : {CornerFanDomain::BoundaryVertex,
                            CornerFanDomain::InteriorVertex}) {
    for (const bool reversed : {false, true}) {
      const auto fixture = make_ordered_corner_fan_fixture(domain, reversed, false, true);
      auto records = make_m6cp2_verification_fixture(fixture);
      ASSERT_TRUE(verify_m6cp2_records(records).verified());
      ASSERT_NO_FATAL_FAILURE(expect_genuine_seam_corner_fan(records, domain));
      auto victim = seam_corner_fan(records, domain);
      ASSERT_NE(victim, records.a5.occurrences.end());
      ASSERT_FALSE(victim->cornerWedgeIsolation.empty());
      auto &transition = victim->cornerWedgeIsolation.front();
      ASSERT_NE(transition.fromSheet, transition.toSheet);
      std::swap(transition.fromSheet, transition.toSheet);
      bf2b1_expect_findings(records, phase_front_draft(fixture),
          {wedge_seam_inventory_failure(victim->id)});
    }
  }
}

TEST(SurfaceProductVerifier, RejectsReorderedCornerWedgeSeams) {
  for (const bool reversed : {false, true}) {
    const auto fixture = make_ordered_corner_fan_fixture(
        CornerFanDomain::BoundaryVertex, reversed, false, true);
    auto records = make_m6cp2_verification_fixture(fixture);
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    ASSERT_NO_FATAL_FAILURE(expect_genuine_seam_corner_fan(records, CornerFanDomain::BoundaryVertex));
    auto victim = seam_corner_fan(records, CornerFanDomain::BoundaryVertex);
    ASSERT_NE(victim, records.a5.occurrences.end());
    ASSERT_EQ(victim->cornerWedgeIsolation.size(), 3U);
    const auto original = victim->cornerWedgeIsolation;
    std::swap(victim->cornerWedgeIsolation.front(), victim->cornerWedgeIsolation.back());
    ASSERT_NE(victim->cornerWedgeIsolation, original);
    auto sortedOriginal = original;
    auto sortedChanged = victim->cornerWedgeIsolation;
    std::sort(sortedOriginal.begin(), sortedOriginal.end());
    std::sort(sortedChanged.begin(), sortedChanged.end());
    ASSERT_EQ(sortedChanged, sortedOriginal);
    bf2b1_expect_findings(records, phase_front_draft(fixture),
        {wedge_seam_inventory_failure(victim->id)});
  }
}

void expect_genuine_seam_outside_center_fan(
    const M6CP2VerificationFixture &records,
    const WedgeSeamTransition &transition) {
  ASSERT_NO_FATAL_FAILURE(expect_source_seam_certificate(records, transition,
      corner_fan_face(0, 3, 4, 9U), corner_fan_face(0, 2, 3, 9U)));
  ASSERT_TRUE(std::any_of(records.a5.occurrences.begin(), records.a5.occurrences.end(),
      [&](const auto &occurrence) {
        const auto *support = std::get_if<directional::authority::SourceVertexSupport>(
            &occurrence.support);
        return support != nullptr && support->vertex.index() == 0U &&
            std::find(occurrence.cornerWedgeIsolation.begin(),
                      occurrence.cornerWedgeIsolation.end(), transition) !=
                occurrence.cornerWedgeIsolation.end();
      }));
  const auto victim = seam_corner_fan(records, CornerFanDomain::InteriorVertex);
  ASSERT_NE(victim, records.a5.occurrences.end());
  ASSERT_EQ(std::find(victim->cornerWedgeIsolation.begin(),
                      victim->cornerWedgeIsolation.end(), transition),
            victim->cornerWedgeIsolation.end());
}

TEST(SurfaceProductVerifier, RejectsExtraCornerWedgeSeam) {
  for (const bool reversed : {false, true}) {
    const auto fixture = make_ordered_corner_fan_fixture(
        CornerFanDomain::InteriorVertex, reversed, false, true);
    auto records = make_m6cp2_verification_fixture(fixture);
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    ASSERT_NO_FATAL_FAILURE(expect_genuine_seam_corner_fan(records, CornerFanDomain::InteriorVertex));
    const WedgeSeamTransition extra{test_topology_region_id(0),
        test_source_edge_topology(0, 3, 9U), test_isolation_sheet_id(1),
        test_isolation_sheet_id(0)};
    ASSERT_NO_FATAL_FAILURE(expect_genuine_seam_outside_center_fan(records, extra));
    auto victim = seam_corner_fan(records, CornerFanDomain::InteriorVertex);
    ASSERT_NE(victim, records.a5.occurrences.end());
    ASSERT_EQ(victim->cornerWedgeIsolation.size(), 1U);
    victim->cornerWedgeIsolation.push_back(extra);
    bf2b1_expect_findings(records, phase_front_draft(fixture),
        {wedge_seam_inventory_failure(victim->id)});
  }
}

TEST(SurfaceProductVerifier, RejectsForeignCornerWedgeSeam) {
  for (const bool reversed : {false, true}) {
    const auto fixture = make_ordered_corner_fan_fixture(
        CornerFanDomain::InteriorVertex, reversed, false, true);
    auto records = make_m6cp2_verification_fixture(fixture);
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    ASSERT_NO_FATAL_FAILURE(expect_genuine_seam_corner_fan(records, CornerFanDomain::InteriorVertex));
    const WedgeSeamTransition foreign{test_topology_region_id(0),
        test_source_edge_topology(0, 3, 9U), test_isolation_sheet_id(1),
        test_isolation_sheet_id(0)};
    ASSERT_NO_FATAL_FAILURE(expect_genuine_seam_outside_center_fan(records, foreign));
    auto victim = seam_corner_fan(records, CornerFanDomain::InteriorVertex);
    ASSERT_NE(victim, records.a5.occurrences.end());
    ASSERT_EQ(victim->cornerWedgeIsolation.size(), 1U);
    victim->cornerWedgeIsolation.front() = foreign;
    bf2b1_expect_findings(records, phase_front_draft(fixture),
        {wedge_seam_inventory_failure(victim->id)});
  }
}

TEST(SurfaceProductVerifier, ReportsEveryCornerWedgeSeamMismatch) {
  for (const bool reversed : {false, true}) {
    const auto fixture = make_ordered_corner_fan_fixture(
        CornerFanDomain::BoundaryVertex, reversed, true, true);
    auto records = make_m6cp2_verification_fixture(fixture);
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    std::vector<directional::pipeline::VerificationFailure> expected;
    for (const int copy : {0, 1}) {
      ASSERT_NO_FATAL_FAILURE(expect_genuine_seam_corner_fan(
          records, CornerFanDomain::BoundaryVertex, copy));
      auto victim = seam_corner_fan(records, CornerFanDomain::BoundaryVertex, copy);
      ASSERT_NE(victim, records.a5.occurrences.end());
      ASSERT_EQ(victim->cornerWedgeIsolation.size(), 3U);
      victim->cornerWedgeIsolation.erase(victim->cornerWedgeIsolation.begin() + 1);
      expected.push_back(wedge_seam_inventory_failure(victim->id));
    }
    ASSERT_EQ(expected.size(), 2U);
    std::sort(expected.begin(), expected.end());
    bf2b1_expect_findings(records, phase_front_draft(fixture), expected);
  }
}

TEST(SurfaceProductVerifier, PreservesEarlierPartitionsBeforeWedgeSeamInventory) {
  const auto fixture = make_ordered_corner_fan_fixture(
      CornerFanDomain::BoundaryVertex, false, true, true);
  const auto baseline = make_m6cp2_verification_fixture(fixture);
  ASSERT_TRUE(verify_m6cp2_records(baseline).verified());
  ASSERT_NO_FATAL_FAILURE(expect_genuine_seam_corner_fan(
      baseline, CornerFanDomain::BoundaryVertex, 0));
  ASSERT_NO_FATAL_FAILURE(expect_genuine_seam_corner_fan(
      baseline, CornerFanDomain::BoundaryVertex, 1));
  const std::array<const char *, 11> cases{
      "identity", "source-incidence", "old-isolation", "chart-component",
      "selected-step", "actual-cell-domain", "face-uniqueness",
      "actual-corner-support", "orientation", "side-anchors", "ordered-fan"};
  for (std::size_t test = 0U; test < cases.size(); ++test) {
    SCOPED_TRACE(cases[test]);
    auto records = baseline;
    auto draft = phase_front_draft(fixture);
    auto victim = seam_corner_fan(records, CornerFanDomain::BoundaryVertex, 0);
    auto other = seam_corner_fan(records, CornerFanDomain::BoundaryVertex, 1);
    ASSERT_NE(victim, records.a5.occurrences.end());
    ASSERT_NE(other, records.a5.occurrences.end());
    ASSERT_NE(victim->id.cell(), other->id.cell());
    const auto victimId = victim->id;
    const auto otherId = other->id;
    victim->cornerWedgeIsolation.erase(victim->cornerWedgeIsolation.begin() + 1);
    ASSERT_NO_FATAL_FAILURE(bf2b1_expect_findings(records, draft,
        {wedge_seam_inventory_failure(victimId)}));
    auto earlier = ordered_corner_fan_failure(otherId);
    std::vector<directional::pipeline::VerificationFailure> expected;
    if (test == 0U) {
      earlier.code = directional::pipeline::VerificationFailureCode::OccurrenceOwnershipMismatch;
      earlier.locus.cell.reset();
      earlier.locus.site = "a5:duplicate-occurrence";
      const auto duplicate = *other;
      records.a5.occurrences.push_back(duplicate);
    } else if (test == 1U) {
      other->support = victim->support;
      earlier.code = directional::pipeline::VerificationFailureCode::SourceSupportIncidenceMismatch;
      earlier.locus.site = "a5:support-resolver";
    } else if (test == 2U) {
      other->cornerWedgeIsolation.front().region = victim->topologyRegion;
      earlier.locus.site = "a5:wedge-isolation";
    } else if (test == 3U) {
      other->chartComponent.valid = false;
      earlier.locus.site = "a5:wedge-chart-component";
    } else if (test == 4U) {
      const auto hard = make_m6cp2_verification_fixture(hard_rail_fixture());
      ASSERT_TRUE(verify_m6cp2_records(hard).verified());
      const auto selected = std::find_if(hard.a5.ownedRelations.begin(),
          hard.a5.ownedRelations.end(), [](const auto &relation) {
            return relation.evidence.canonicalSelectedStep.has_value();
          });
      ASSERT_NE(selected, hard.a5.ownedRelations.end());
      ASSERT_FALSE(records.a5.ownedRelations.empty());
      auto &relation = records.a5.ownedRelations.front();
      relation.evidence.canonicalSelectedStep = selected->evidence.canonicalSelectedStep;
      relation.evidence.canonicalRelationValue.reset();
      earlier.code = directional::pipeline::VerificationFailureCode::CertificatePayloadMismatch;
      earlier.locus.cell.reset();
      earlier.locus.occurrence.reset();
      earlier.locus.relation = relation.id;
      earlier.locus.site = "a5:selected-step-value";
    } else if (test == 5U) {
      std::erase_if(records.a5.cells,
          [&](const auto &cell) { return cell.id == otherId.cell(); });
      std::erase_if(records.a5.occurrences,
          [&](const auto &occurrence) { return occurrence.id.cell() == otherId.cell(); });
      earlier.code = directional::pipeline::VerificationFailureCode::OccurrenceOwnershipMismatch;
      earlier.locus.occurrence.reset();
      earlier.locus.site = "a5:a4-omitted-cell";
    } else if (test == 6U) {
      const auto repeated = other->cornerWedgeBindings.front();
      other->cornerWedgeBindings.push_back(repeated);
      earlier.locus.site = "a5:wedge-face-uniqueness";
    } else if (test == 7U) {
      const auto found = std::find_if(draft.cells.begin(), draft.cells.end(),
          [&](const auto &cell) { return cell.id == otherId.cell(); });
      ASSERT_NE(found, draft.cells.end());
      auto &corner = found->corners[otherId.canonical_corner_role()];
      corner.face = victim->point.face;
      corner.barycentric = victim->point.barycentric.transpose();
      earlier.code = directional::pipeline::VerificationFailureCode::SourceSupportIncidenceMismatch;
      earlier.locus.site = "a5:a4-corner-support";
    } else if (test == 8U) {
      const auto found = std::find_if(draft.cells.begin(), draft.cells.end(),
          [&](const auto &cell) { return cell.id == otherId.cell(); });
      ASSERT_NE(found, draft.cells.end());
      found->orientationValidated = false;
      earlier.locus.occurrence.reset();
      earlier.locus.site = "a5:a4-cell-orientation";
    } else if (test == 9U) {
      const auto found = std::find_if(draft.cells.begin(), draft.cells.end(),
          [&](const auto &cell) { return cell.id == otherId.cell(); });
      ASSERT_NE(found, draft.cells.end());
      const auto side = otherId.canonical_corner_role();
      found->boundaryPaths[side].clear();
      earlier.locus.site = "a5:a4-outgoing-anchor";
      auto incoming = ordered_corner_fan_failure(
          directional::authority::OccurrenceId::from_cell_corner(
              otherId.cell(), (side + 1U) % 4U).value());
      incoming.locus.site = "a5:a4-incoming-anchor";
      expected.push_back(incoming);
    } else {
      other->cornerWedgeBindings.erase(other->cornerWedgeBindings.begin() + 3);
      earlier.locus.site = "a5:ordered-corner-fan";
    }
    expected.push_back(earlier);
    std::sort(expected.begin(), expected.end());
    bf2b1_expect_findings(records, draft, expected);
  }
  auto records = baseline;
  auto victim = seam_corner_fan(records, CornerFanDomain::BoundaryVertex);
  ASSERT_NE(victim, records.a5.occurrences.end());
  victim->cornerWedgeIsolation.clear();
  auto invalidFaces = fixture.mesh.F;
  invalidFaces(0, 0) = invalidFaces(0, 1);
  auto expected = wedge_seam_inventory_failure(victim->id);
  expected.locus.stage = directional::pipeline::VerificationStage::A0;
  expected.locus.cell.reset();
  expected.locus.occurrence.reset();
  expected.locus.site = "a0:source-faces";
  EXPECT_EQ(directional::pipeline::SurfaceProductVerifier::verify_records(
      fixture.mesh.V, invalidFaces, fixture.network.phaseFront.product(),
      records.a5, records.a6, records.a7).findings,
      (std::vector<directional::pipeline::VerificationFailure>{expected}));
}

directional::pipeline::VerificationFailure side_span_carrier_failure(
    const directional::authority::CellId cell, const std::size_t side) {
  return bf1_finding("a5:side-span-carrier", cell,
      directional::authority::OccurrenceId::from_cell_corner(cell, side).value(),
      directional::pipeline::VerificationStage::A5,
      directional::pipeline::VerificationFailureCode::SourceSupportIncidenceMismatch);
}

std::pair<directional::authority::CellId, std::size_t> interior_fan_side(
    const M6CP2VerificationFixture &records, const int copy = 0) {
  const auto corner = boundary_corner_fan(records, 10 * copy);
  if (corner == records.a5.occurrences.end())
    throw std::runtime_error("Missing source vertex corner for side witness.");
  return {corner->id.cell(), (corner->id.canonical_corner_role() + 1U) % 4U};
}

Eigen::Vector3d side_segment_position(const PhaseFrontFixture &fixture,
                                     const int face,
                                     const Eigen::RowVector3d &weights) {
  return weights(0) * fixture.mesh.V.row(fixture.mesh.F(face, 0)).transpose() +
         weights(1) * fixture.mesh.V.row(fixture.mesh.F(face, 1)).transpose() +
         weights(2) * fixture.mesh.V.row(fixture.mesh.F(face, 2)).transpose();
}

void expect_four_face_side(const M6CP2VerificationFixture &records,
                           const int copy = 0) {
  const auto [id, side] = interior_fan_side(records, copy);
  const auto cell = bf2b1_cell_by_id(records.a5.cells, id);
  ASSERT_NE(cell, records.a5.cells.end());
  const auto &front = records.fixture->network.phaseFront.product();
  const auto actual = bf2b1_cell_by_id(front.cells(), id);
  ASSERT_NE(actual, front.cells().end());
  ASSERT_TRUE(actual->orientationValidated);
  const auto &spans = cell->directedSideAuthority[side].spans;
  ASSERT_EQ(spans.size(), 4U);
  const int offset = 10 * copy;
  const auto extent = static_cast<std::size_t>(records.fixture->mesh.V.rows());
  std::vector<directional::authority::SourceFaceTopologyKey> expected;
  for (int index = 0; index < 4; ++index) {
    const auto face = corner_fan_face(offset, offset + index + 1,
                                    offset + index + 2, extent);
    expected.push_back(face);
    const auto *support =
        std::get_if<directional::authority::SourceFaceInteriorSupport>(
            &spans[index].support);
    ASSERT_NE(support, nullptr);
    EXPECT_EQ(support->face, face);
    EXPECT_EQ(spans[index].interiorBinding.face, face);
    EXPECT_FALSE(spans[index].collinearEdge.has_value());
  }
  std::vector<directional::authority::SourceFaceTopologyKey> observed;
  Eigen::Vector3d previous(0.5 + 2.0 * copy, 0.0, 0.0);
  for (const auto &segment : actual->boundaryPaths[side]) {
    ASSERT_GE(segment.face, 0);
    ASSERT_LT(segment.face, records.fixture->mesh.F.rows());
    const auto start = side_segment_position(*records.fixture, segment.face,
                                             segment.startBarycentric);
    const auto end = side_segment_position(*records.fixture, segment.face,
                                           segment.endBarycentric);
    if ((end - start).squaredNorm() == 0.0) continue;
    EXPECT_NEAR((start - previous).norm(), 0.0, 1.0e-12);
    EXPECT_NEAR(start.x(), 0.5 + 2.0 * copy, 1.0e-12);
    EXPECT_NEAR(end.x(), 0.5 + 2.0 * copy, 1.0e-12);
    EXPECT_GT(end.y(), start.y());
    const Eigen::RowVector3d midpoint =
        0.5 * (segment.startBarycentric + segment.endBarycentric);
    EXPECT_GT(midpoint.minCoeff(), 1.0e-8);
    const auto row = directional::authority::SourceFaceId::from_index(
        segment.face, static_cast<std::size_t>(records.fixture->mesh.F.rows()));
    ASSERT_TRUE(row.has_value());
    const auto face = front.sourceTopologyRegions().topology_for_row(row.value());
    if (observed.empty() || observed.back() != face) observed.push_back(face);
    previous = end;
  }
  EXPECT_EQ(observed, expected);
  EXPECT_NEAR(previous.y(), 0.5, 1.0e-12);
}

void expect_unchanged_side_anchors(
    const directional::pipeline::SurfaceOccurrenceDirectedSideAuthority &before,
    const directional::pipeline::SurfaceOccurrenceDirectedSideAuthority &after) {
  ASSERT_FALSE(before.spans.empty());
  ASSERT_FALSE(after.spans.empty());
  EXPECT_EQ(before.spans.front().interiorBinding, after.spans.front().interiorBinding);
  EXPECT_EQ(before.spans.back().interiorBinding, after.spans.back().interiorBinding);
  EXPECT_EQ(before.isolationEvidence, after.isolationEvidence);
}

void expect_genuine_source_side(const M6CP2VerificationFixture &records,
                                const SurfaceFrontBoundaryKind kind,
                                const directional::authority::CellId id,
                                const std::size_t side) {
  const auto &front = records.fixture->network.phaseFront.product();
  const auto edge = std::find_if(front.edges().begin(), front.edges().end(),
      [&](const auto &value) {
        return value.filledCell == id && value.filledSide == static_cast<int>(side) &&
               value.boundaryKind == kind;
      });
  ASSERT_NE(edge, front.edges().end());
  const auto actual = bf2b1_cell_by_id(front.cells(), id);
  const auto published = bf2b1_cell_by_id(records.a5.cells, id);
  ASSERT_NE(actual, front.cells().end());
  ASSERT_NE(published, records.a5.cells.end());
  const auto &spans = published->directedSideAuthority[side].spans;
  ASSERT_FALSE(spans.empty());
  std::set<directional::authority::SourceEdgeTopologyKey> expected;
  for (const auto &segment : actual->boundaryPaths[side]) {
    const auto start = side_segment_position(*records.fixture, segment.face,
                                             segment.startBarycentric);
    const auto end = side_segment_position(*records.fixture, segment.face,
                                           segment.endBarycentric);
    if ((end - start).squaredNorm() == 0.0) continue;
    const Eigen::RowVector3d midpoint =
        0.5 * (segment.startBarycentric + segment.endBarycentric);
    std::vector<int> columns;
    for (int local = 0; local < 3; ++local) {
      if (midpoint(local) > 1.0e-8) columns.push_back(local);
      else {
        EXPECT_NEAR(segment.startBarycentric(local), 0.0, 1.0e-12);
        EXPECT_NEAR(segment.endBarycentric(local), 0.0, 1.0e-12);
      }
    }
    ASSERT_EQ(columns.size(), 2U);
    const auto carrier = test_source_edge_topology(
        records.fixture->mesh.F(segment.face, columns[0]),
        records.fixture->mesh.F(segment.face, columns[1]),
        static_cast<std::size_t>(records.fixture->mesh.V.rows()));
    std::size_t incidence = 0U;
    for (int row = 0; row < records.fixture->mesh.F.rows(); ++row) {
      bool first = false;
      bool second = false;
      for (int local = 0; local < 3; ++local) {
        first = first || records.fixture->mesh.F(row, local) ==
                            static_cast<int>(carrier.first().index());
        second = second || records.fixture->mesh.F(row, local) ==
                              static_cast<int>(carrier.second().index());
      }
      incidence += first && second;
    }
    if (kind == SurfaceFrontBoundaryKind::GenuineSourceBoundary) {
      EXPECT_EQ(incidence, 1U);
    } else {
      EXPECT_EQ(kind, SurfaceFrontBoundaryKind::HardRail);
      EXPECT_EQ(incidence, 2U);
      EXPECT_TRUE(front.hardFeatureEdges().contains(carrier));
    }
    expected.insert(carrier);
  }
  ASSERT_FALSE(expected.empty());
  std::set<directional::authority::SourceEdgeTopologyKey> publishedCarriers;
  for (const auto &span : spans) {
    ASSERT_TRUE(span.collinearEdge.has_value());
    const auto *support = std::get_if<directional::authority::SourceEdgeSupport>(&span.support);
    ASSERT_NE(support, nullptr);
    EXPECT_EQ(support->edge, span.collinearEdge.value());
    EXPECT_TRUE(expected.contains(span.collinearEdge.value()));
    publishedCarriers.insert(span.collinearEdge.value());
  }
  EXPECT_EQ(publishedCarriers, expected);
}

TEST(SurfaceProductVerifier, PreservesCompleteSideSpanCarriers) {
  const auto reversed = make_square_fixture_with_reversed_source_face_rows();
  for (const auto *fixture : {&square_fixture(), &reversed, &hard_rail_fixture()}) {
    const auto records = make_m6cp2_verification_fixture(*fixture);
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    const auto kind = fixture == &hard_rail_fixture()
                          ? SurfaceFrontBoundaryKind::HardRail
                          : SurfaceFrontBoundaryKind::GenuineSourceBoundary;
    const auto &edges = fixture->network.phaseFront.product().edges();
    const auto edge = std::find_if(edges.begin(), edges.end(), [&](const auto &value) {
      return value.filledSide >= 0 && value.filledSide < 4 && value.boundaryKind == kind;
    });
    ASSERT_NE(edge, edges.end());
    ASSERT_NO_FATAL_FAILURE(expect_genuine_source_side(
        records, kind, edge->filledCell, static_cast<std::size_t>(edge->filledSide)));
    bf2b1_expect_findings(records, phase_front_draft(*fixture), {});
  }
  for (const bool reversedRows : {false, true}) {
    const auto fixture = make_ordered_corner_fan_fixture(
        CornerFanDomain::BoundaryVertex, reversedRows, true, true);
    const auto records = make_m6cp2_verification_fixture(fixture);
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    ASSERT_NO_FATAL_FAILURE(expect_four_face_side(records, 0));
    ASSERT_NO_FATAL_FAILURE(expect_four_face_side(records, 1));
    bf2b1_expect_findings(records, phase_front_draft(fixture), {});
  }
}

TEST(SurfaceProductVerifier, RejectsIncorrectSourceSideCarriers) {
  const auto reversed = make_square_fixture_with_reversed_source_face_rows();
  for (const auto *fixture : {&square_fixture(), &reversed, &hard_rail_fixture()}) {
    const auto baseline = make_m6cp2_verification_fixture(*fixture);
    ASSERT_TRUE(verify_m6cp2_records(baseline).verified());
    const auto kind = fixture == &hard_rail_fixture()
                          ? SurfaceFrontBoundaryKind::HardRail
                          : SurfaceFrontBoundaryKind::GenuineSourceBoundary;
    const auto &edges = fixture->network.phaseFront.product().edges();
    const auto edge = std::find_if(edges.begin(), edges.end(), [&](const auto &value) {
      return value.filledSide >= 0 && value.filledSide < 4 && value.boundaryKind == kind;
    });
    ASSERT_NE(edge, edges.end());
    const auto side = static_cast<std::size_t>(edge->filledSide);
    ASSERT_NO_FATAL_FAILURE(expect_genuine_source_side(baseline, kind, edge->filledCell, side));
    for (const bool clear : {false, true}) {
      auto records = baseline;
      auto cell = bf2b1_cell_by_id(records.a5.cells, edge->filledCell);
      ASSERT_NE(cell, records.a5.cells.end());
      auto &authority = cell->directedSideAuthority[side];
      const auto original = authority;
      auto &carrier = authority.spans.front().collinearEdge;
      ASSERT_TRUE(carrier.has_value());
      if (clear) carrier.reset();
      else {
        const auto donor = std::find_if(records.a5.cells.begin(), records.a5.cells.end(),
            [&](const auto &candidate) {
              return std::any_of(candidate.directedSideAuthority.begin(),
                  candidate.directedSideAuthority.end(), [&](const auto &candidateSide) {
                    return std::any_of(candidateSide.spans.begin(), candidateSide.spans.end(),
                        [&](const auto &span) {
                          return span.collinearEdge.has_value() && span.collinearEdge != carrier;
                        });
                  });
            });
        ASSERT_NE(donor, records.a5.cells.end());
        std::optional<directional::authority::SourceEdgeTopologyKey> other;
        for (const auto &candidateSide : donor->directedSideAuthority)
          for (const auto &span : candidateSide.spans)
            if (span.collinearEdge.has_value() && span.collinearEdge != carrier)
              other = span.collinearEdge;
        ASSERT_TRUE(other.has_value());
        carrier = other;
      }
      ASSERT_NO_FATAL_FAILURE(expect_unchanged_side_anchors(original, authority));
      bf2b1_expect_findings(records, phase_front_draft(*fixture),
          {side_span_carrier_failure(cell->id, side)});
    }
  }
}

TEST(SurfaceProductVerifier, RejectsSideSpanSupportSubstitution) {
  for (const bool reversed : {false, true}) {
    const auto fixture = make_ordered_corner_fan_fixture(
        CornerFanDomain::BoundaryVertex, reversed);
    const auto baseline = make_m6cp2_verification_fixture(fixture);
    ASSERT_TRUE(verify_m6cp2_records(baseline).verified());
    ASSERT_NO_FATAL_FAILURE(expect_four_face_side(baseline));
    const auto [id, side] = interior_fan_side(baseline);
    for (const std::size_t index : {0U, 1U, 3U}) {
      auto records = baseline;
      auto cell = bf2b1_cell_by_id(records.a5.cells, id);
      auto &authority = cell->directedSideAuthority[side];
      const auto original = authority;
      ASSERT_NE(authority.spans[index].support, authority.spans[2].support);
      authority.spans[index].support = authority.spans[2].support;
      ASSERT_NO_FATAL_FAILURE(expect_unchanged_side_anchors(original, authority));
      bf2b1_expect_findings(records, phase_front_draft(fixture),
          {side_span_carrier_failure(id, side)});
    }
  }
}

TEST(SurfaceProductVerifier, RejectsMissingInteriorSideSpan) {
  for (const bool reversed : {false, true}) {
    const auto fixture = make_ordered_corner_fan_fixture(
        CornerFanDomain::BoundaryVertex, reversed);
    auto records = make_m6cp2_verification_fixture(fixture);
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    ASSERT_NO_FATAL_FAILURE(expect_four_face_side(records));
    const auto [id, side] = interior_fan_side(records);
    auto cell = bf2b1_cell_by_id(records.a5.cells, id);
    auto &authority = cell->directedSideAuthority[side];
    const auto original = authority;
    authority.spans.erase(authority.spans.begin() + 1);
    ASSERT_NO_FATAL_FAILURE(expect_unchanged_side_anchors(original, authority));
    bf2b1_expect_findings(records, phase_front_draft(fixture),
        {side_span_carrier_failure(id, side)});
  }
}

TEST(SurfaceProductVerifier, RejectsDuplicateInteriorSideSpan) {
  for (const bool reversed : {false, true}) {
    const auto fixture = make_ordered_corner_fan_fixture(
        CornerFanDomain::BoundaryVertex, reversed);
    const auto baseline = make_m6cp2_verification_fixture(fixture);
    ASSERT_TRUE(verify_m6cp2_records(baseline).verified());
    ASSERT_NO_FATAL_FAILURE(expect_four_face_side(baseline));
    const auto [id, side] = interior_fan_side(baseline);
    for (const std::size_t index : {0U, 1U, 3U}) {
      auto records = baseline;
      auto cell = bf2b1_cell_by_id(records.a5.cells, id);
      auto &authority = cell->directedSideAuthority[side];
      const auto original = authority;
      const auto duplicate = authority.spans[index];
      authority.spans.insert(authority.spans.begin() + index, duplicate);
      ASSERT_NO_FATAL_FAILURE(expect_unchanged_side_anchors(original, authority));
      bf2b1_expect_findings(records, phase_front_draft(fixture),
          {side_span_carrier_failure(id, side)});
    }
  }
}

TEST(SurfaceProductVerifier, RejectsSubstitutedInteriorSideSpan) {
  for (const bool reversed : {false, true}) {
    const auto fixture = make_ordered_corner_fan_fixture(
        CornerFanDomain::BoundaryVertex, reversed);
    auto records = make_m6cp2_verification_fixture(fixture);
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    ASSERT_NO_FATAL_FAILURE(expect_four_face_side(records));
    const auto [id, side] = interior_fan_side(records);
    auto cell = bf2b1_cell_by_id(records.a5.cells, id);
    auto &authority = cell->directedSideAuthority[side];
    const auto original = authority;
    std::swap(authority.spans[1], authority.spans[2]);
    ASSERT_NE(authority.spans, original.spans);
    ASSERT_NO_FATAL_FAILURE(expect_unchanged_side_anchors(original, authority));
    bf2b1_expect_findings(records, phase_front_draft(fixture),
        {side_span_carrier_failure(id, side)});
  }
}

TEST(SurfaceProductVerifier, RejectsInteriorSideSpanBinding) {
  for (const bool reversed : {false, true}) {
    const auto fixture = make_ordered_corner_fan_fixture(
        CornerFanDomain::BoundaryVertex, reversed, false, true);
    const auto baseline = make_m6cp2_verification_fixture(fixture);
    ASSERT_TRUE(verify_m6cp2_records(baseline).verified());
    ASSERT_NO_FATAL_FAILURE(expect_four_face_side(baseline));
    const auto [id, side] = interior_fan_side(baseline);
    for (int mode = 0; mode < 3; ++mode) {
      auto records = baseline;
      auto cell = bf2b1_cell_by_id(records.a5.cells, id);
      auto &authority = cell->directedSideAuthority[side];
      const auto original = authority;
      auto &binding = authority.spans[1].interiorBinding;
      if (mode == 0) binding.face = authority.spans[2].interiorBinding.face;
      else if (mode == 1) binding.sheet = test_isolation_sheet_id(1000);
      else binding.chart = test_projection_chart(1000, 1000);
      ASSERT_NE(binding, original.spans[1].interiorBinding);
      ASSERT_NO_FATAL_FAILURE(expect_unchanged_side_anchors(original, authority));
      bf2b1_expect_findings(records, phase_front_draft(fixture),
          {side_span_carrier_failure(id, side)});
    }
  }
}

TEST(SurfaceProductVerifier, RejectsInteriorSideSpanCarrier) {
  for (const bool reversed : {false, true}) {
    const auto fixture = make_ordered_corner_fan_fixture(
        CornerFanDomain::BoundaryVertex, reversed);
    auto records = make_m6cp2_verification_fixture(fixture);
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    ASSERT_NO_FATAL_FAILURE(expect_four_face_side(records));
    const auto [id, side] = interior_fan_side(records);
    auto cell = bf2b1_cell_by_id(records.a5.cells, id);
    auto &authority = cell->directedSideAuthority[side];
    const auto original = authority;
    ASSERT_FALSE(authority.spans[1].collinearEdge.has_value());
    authority.spans[1].collinearEdge = test_source_edge_topology(0, 2, 10U);
    ASSERT_NO_FATAL_FAILURE(expect_unchanged_side_anchors(original, authority));
    bf2b1_expect_findings(records, phase_front_draft(fixture),
        {side_span_carrier_failure(id, side)});
  }
}

TEST(SurfaceProductVerifier, RejectsChangedInteriorA4Segment) {
  for (const bool reversed : {false, true}) {
    const auto fixture = make_ordered_corner_fan_fixture(
        CornerFanDomain::BoundaryVertex, reversed);
    const auto records = make_m6cp2_verification_fixture(fixture);
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    ASSERT_NO_FATAL_FAILURE(expect_four_face_side(records));
    const auto [id, side] = interior_fan_side(records);
    auto draft = phase_front_draft(fixture);
    auto actual = bf2b1_cell_by_id(draft.cells, id);
    auto &path = actual->boundaryPaths[side];
    ASSERT_GE(path.size(), 4U);
    const auto originalFirst = path.front();
    const auto originalLast = path.back();
    const auto &source = fixture.network.phaseFront.product().sourceTopologyRegions();
    const auto firstFace = corner_fan_face(0, 2, 3, 10U);
    const auto secondFace = corner_fan_face(0, 3, 4, 10U);
    const auto firstRow = source.row_for_topology(firstFace);
    const auto secondRow = source.row_for_topology(secondFace);
    ASSERT_TRUE(firstRow.has_value());
    ASSERT_TRUE(secondRow.has_value());
    auto first = std::find_if(path.begin() + 1, path.end() - 1,
        [&](const auto &segment) {
          return segment.face == static_cast<int>(firstRow->index()) &&
              (side_segment_position(fixture, segment.face, segment.endBarycentric) -
               side_segment_position(fixture, segment.face, segment.startBarycentric)).squaredNorm() != 0.0;
        });
    auto second = std::find_if(path.begin() + 1, path.end() - 1,
        [&](const auto &segment) {
          return segment.face == static_cast<int>(secondRow->index()) &&
              (side_segment_position(fixture, segment.face, segment.endBarycentric) -
               side_segment_position(fixture, segment.face, segment.startBarycentric)).squaredNorm() != 0.0;
        });
    ASSERT_NE(first, path.end() - 1);
    ASSERT_NE(second, path.end() - 1);
    ASSERT_NE(first, second);
    *first = *second;
    EXPECT_EQ(path.front().face, originalFirst.face);
    EXPECT_EQ(path.back().face, originalLast.face);
    EXPECT_TRUE((path.front().startBarycentric.array() == originalFirst.startBarycentric.array()).all());
    EXPECT_TRUE((path.back().endBarycentric.array() == originalLast.endBarycentric.array()).all());
    EXPECT_TRUE((path.front().endBarycentric.array() == originalFirst.endBarycentric.array()).all());
    EXPECT_TRUE((path.back().startBarycentric.array() == originalLast.startBarycentric.array()).all());
    bf2b1_expect_findings(records, draft, {side_span_carrier_failure(id, side)});
  }
}

TEST(SurfaceProductVerifier, PreservesSideSpanSubdivision) {
  for (const bool reversed : {false, true}) {
    const auto fixture = make_ordered_corner_fan_fixture(
        CornerFanDomain::BoundaryVertex, reversed);
    const auto records = make_m6cp2_verification_fixture(fixture);
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    ASSERT_NO_FATAL_FAILURE(expect_four_face_side(records));
    const auto [id, side] = interior_fan_side(records);
    auto draft = phase_front_draft(fixture);
    auto actual = bf2b1_cell_by_id(draft.cells, id);
    auto &path = actual->boundaryPaths[side];
    const auto source = fixture.network.phaseFront.product().sourceTopologyRegions()
        .row_for_topology(corner_fan_face(0, 2, 3, 10U));
    ASSERT_TRUE(source.has_value());
    const auto found = std::find_if(path.begin(), path.end(), [&](const auto &segment) {
      return segment.face == static_cast<int>(source->index()) &&
             (side_segment_position(fixture, segment.face, segment.endBarycentric) -
              side_segment_position(fixture, segment.face, segment.startBarycentric)).squaredNorm() > 0.0;
    });
    ASSERT_NE(found, path.end());
    const auto index = static_cast<std::size_t>(found - path.begin());
    auto second = *found;
    const Eigen::RowVector3d midpoint =
        0.5 * (found->startBarycentric + found->endBarycentric);
    ASSERT_GT(midpoint.minCoeff(), 1.0e-8);
    found->endBarycentric = midpoint;
    found->exitEdge = -1;
    second.startBarycentric = midpoint;
    second.entryEdge = -1;
    second.entryRoute = directional::authority::CanonicalRoute{};
    second.matching = 0;
    second.matchingEffort = 0.0;
    path.insert(path.begin() + index + 1U, second);
    const auto firstLength = (side_segment_position(fixture, path[index].face, path[index].endBarycentric) -
        side_segment_position(fixture, path[index].face, path[index].startBarycentric)).squaredNorm();
    const auto secondLength = (side_segment_position(fixture, second.face, second.endBarycentric) -
        side_segment_position(fixture, second.face, second.startBarycentric)).squaredNorm();
    ASSERT_GT(firstLength, 0.0);
    ASSERT_GT(secondLength, 0.0);
    ASSERT_EQ(path[index].face, path[index + 1U].face);
    ASSERT_GT((0.5 * (path[index].startBarycentric + path[index].endBarycentric)).minCoeff(), 1.0e-8);
    ASSERT_GT((0.5 * (path[index + 1U].startBarycentric + path[index + 1U].endBarycentric)).minCoeff(), 1.0e-8);
    ASSERT_TRUE((path[index].endBarycentric.array() == path[index + 1U].startBarycentric.array()).all());
    bf2b1_expect_findings(records, draft, {});
  }
}

TEST(SurfaceProductVerifier, ReportsEverySideSpanCarrierMismatch) {
  for (const bool reversed : {false, true}) {
    const auto fixture = make_ordered_corner_fan_fixture(
        CornerFanDomain::BoundaryVertex, reversed, true);
    auto records = make_m6cp2_verification_fixture(fixture);
    ASSERT_TRUE(verify_m6cp2_records(records).verified());
    std::vector<directional::pipeline::VerificationFailure> expected;
    for (const int copy : {0, 1}) {
      ASSERT_NO_FATAL_FAILURE(expect_four_face_side(records, copy));
      const auto [id, side] = interior_fan_side(records, copy);
      auto cell = bf2b1_cell_by_id(records.a5.cells, id);
      auto &authority = cell->directedSideAuthority[side];
      const auto original = authority;
      authority.spans.erase(authority.spans.begin() + 1);
      ASSERT_NO_FATAL_FAILURE(expect_unchanged_side_anchors(original, authority));
      expected.push_back(side_span_carrier_failure(id, side));
    }
    ASSERT_EQ(expected.size(), 2U);
    std::sort(expected.begin(), expected.end());
    bf2b1_expect_findings(records, phase_front_draft(fixture), expected);
  }
}

TEST(SurfaceProductVerifier, PreservesEarlierPartitionsBeforeSideSpanCarriers) {
  const auto fixture = make_ordered_corner_fan_fixture(
      CornerFanDomain::BoundaryVertex, false, true, true);
  const auto baseline = make_m6cp2_verification_fixture(fixture);
  ASSERT_TRUE(verify_m6cp2_records(baseline).verified());
  ASSERT_NO_FATAL_FAILURE(expect_four_face_side(baseline));
  ASSERT_NO_FATAL_FAILURE(expect_genuine_seam_corner_fan(
      baseline, CornerFanDomain::BoundaryVertex, 1));
  const auto [victimCell, victimSide] = interior_fan_side(baseline);
  const std::array<const char *, 12> cases{
      "identity", "source-incidence", "old-isolation", "chart-component",
      "selected-step", "actual-cell-domain", "face-uniqueness",
      "actual-corner-support", "orientation", "side-anchors", "ordered-fan",
      "wedge-seam-inventory"};
  for (std::size_t test = 0U; test < cases.size(); ++test) {
    SCOPED_TRACE(cases[test]);
    auto records = baseline;
    auto draft = phase_front_draft(fixture);
    auto cell = bf2b1_cell_by_id(records.a5.cells, victimCell);
    cell->directedSideAuthority[victimSide].spans.erase(
        cell->directedSideAuthority[victimSide].spans.begin() + 1);
    ASSERT_NO_FATAL_FAILURE(bf2b1_expect_findings(records, draft,
        {side_span_carrier_failure(victimCell, victimSide)}));
    const auto victim = seam_corner_fan(records, CornerFanDomain::BoundaryVertex, 0);
    auto other = seam_corner_fan(records, CornerFanDomain::BoundaryVertex, 1);
    ASSERT_NE(victim, records.a5.occurrences.end());
    ASSERT_NE(other, records.a5.occurrences.end());
    ASSERT_NE(victim->id.cell(), other->id.cell());
    const auto otherId = other->id;
    auto earlier = ordered_corner_fan_failure(otherId);
    std::vector<directional::pipeline::VerificationFailure> expected;
    if (test == 0U) {
      earlier.code = directional::pipeline::VerificationFailureCode::OccurrenceOwnershipMismatch;
      earlier.locus.cell.reset();
      earlier.locus.site = "a5:duplicate-occurrence";
      const auto duplicate = *other;
      records.a5.occurrences.push_back(duplicate);
    } else if (test == 1U) {
      other->support = victim->support;
      earlier.code = directional::pipeline::VerificationFailureCode::SourceSupportIncidenceMismatch;
      earlier.locus.site = "a5:support-resolver";
    } else if (test == 2U) {
      other->cornerWedgeIsolation.front().region = victim->topologyRegion;
      earlier.locus.site = "a5:wedge-isolation";
    } else if (test == 3U) {
      other->chartComponent.valid = false;
      earlier.locus.site = "a5:wedge-chart-component";
    } else if (test == 4U) {
      const auto hard = make_m6cp2_verification_fixture(hard_rail_fixture());
      ASSERT_TRUE(verify_m6cp2_records(hard).verified());
      const auto selected = std::find_if(hard.a5.ownedRelations.begin(),
          hard.a5.ownedRelations.end(), [](const auto &relation) {
            return relation.evidence.canonicalSelectedStep.has_value();
          });
      ASSERT_NE(selected, hard.a5.ownedRelations.end());
      ASSERT_FALSE(records.a5.ownedRelations.empty());
      auto &relation = records.a5.ownedRelations.front();
      relation.evidence.canonicalSelectedStep = selected->evidence.canonicalSelectedStep;
      relation.evidence.canonicalRelationValue.reset();
      earlier.code = directional::pipeline::VerificationFailureCode::CertificatePayloadMismatch;
      earlier.locus.cell.reset();
      earlier.locus.occurrence.reset();
      earlier.locus.relation = relation.id;
      earlier.locus.site = "a5:selected-step-value";
    } else if (test == 5U) {
      std::erase_if(records.a5.cells,
          [&](const auto &value) { return value.id == otherId.cell(); });
      std::erase_if(records.a5.occurrences,
          [&](const auto &value) { return value.id.cell() == otherId.cell(); });
      earlier.code = directional::pipeline::VerificationFailureCode::OccurrenceOwnershipMismatch;
      earlier.locus.occurrence.reset();
      earlier.locus.site = "a5:a4-omitted-cell";
    } else if (test == 6U) {
      const auto repeated = other->cornerWedgeBindings.front();
      other->cornerWedgeBindings.push_back(repeated);
      earlier.locus.site = "a5:wedge-face-uniqueness";
    } else if (test == 7U) {
      const auto actual = bf2b1_cell_by_id(draft.cells, otherId.cell());
      ASSERT_NE(actual, draft.cells.end());
      auto &corner = actual->corners[otherId.canonical_corner_role()];
      corner.face = victim->point.face;
      corner.barycentric = victim->point.barycentric.transpose();
      earlier.code = directional::pipeline::VerificationFailureCode::SourceSupportIncidenceMismatch;
      earlier.locus.site = "a5:a4-corner-support";
    } else if (test == 8U) {
      const auto actual = bf2b1_cell_by_id(draft.cells, otherId.cell());
      ASSERT_NE(actual, draft.cells.end());
      actual->orientationValidated = false;
      earlier.locus.occurrence.reset();
      earlier.locus.site = "a5:a4-cell-orientation";
    } else if (test == 9U) {
      const auto actual = bf2b1_cell_by_id(draft.cells, otherId.cell());
      ASSERT_NE(actual, draft.cells.end());
      const auto side = otherId.canonical_corner_role();
      actual->boundaryPaths[side].clear();
      earlier.locus.site = "a5:a4-outgoing-anchor";
      auto incoming = ordered_corner_fan_failure(
          directional::authority::OccurrenceId::from_cell_corner(
              otherId.cell(), (side + 1U) % 4U).value());
      incoming.locus.site = "a5:a4-incoming-anchor";
      expected.push_back(incoming);
    } else if (test == 10U) {
      other->cornerWedgeBindings.erase(other->cornerWedgeBindings.begin() + 3);
      earlier.locus.site = "a5:ordered-corner-fan";
    } else {
      other->cornerWedgeIsolation.erase(other->cornerWedgeIsolation.begin() + 1);
      earlier = wedge_seam_inventory_failure(otherId);
    }
    expected.push_back(earlier);
    std::sort(expected.begin(), expected.end());
    bf2b1_expect_findings(records, draft, expected);
  }
  auto later = baseline;
  ASSERT_FALSE(later.a6.records.relationCertificates.empty());
  const auto duplicate = later.a6.records.relationCertificates.front();
  later.a6.records.relationCertificates.push_back(duplicate);
  auto expected = side_span_carrier_failure(victimCell, victimSide);
  expected.code = directional::pipeline::VerificationFailureCode::QuotientMembershipMismatch;
  expected.locus.stage = directional::pipeline::VerificationStage::A6;
  expected.locus.cell.reset();
  expected.locus.occurrence.reset();
  expected.locus.relation = duplicate.relation;
  expected.locus.site = "a6:duplicate-certificate";
  ASSERT_NO_FATAL_FAILURE(bf2b1_expect_findings(later, phase_front_draft(fixture), {expected}));
  auto cell = bf2b1_cell_by_id(later.a5.cells, victimCell);
  cell->directedSideAuthority[victimSide].spans.erase(
      cell->directedSideAuthority[victimSide].spans.begin() + 1);
  bf2b1_expect_findings(later, phase_front_draft(fixture),
      {side_span_carrier_failure(victimCell, victimSide)});
  auto invalidFaces = fixture.mesh.F;
  invalidFaces(0, 0) = invalidFaces(0, 1);
  expected.code = directional::pipeline::VerificationFailureCode::SourceIncidenceMismatch;
  expected.locus.stage = directional::pipeline::VerificationStage::A0;
  expected.locus.relation.reset();
  expected.locus.site = "a0:source-faces";
  EXPECT_EQ(directional::pipeline::SurfaceProductVerifier::verify_records(
      fixture.mesh.V, invalidFaces, fixture.network.phaseFront.product(),
      later.a5, later.a6, later.a7).findings,
      (std::vector<directional::pipeline::VerificationFailure>{expected}));
}

}

// Index of the first hard-rail edge that has an opposite edge in the draft.
int first_paired_hard_rail(const PhaseFrontDraft &draft) {
  for (std::size_t index = 0; index < draft.edges.size(); ++index) {
    const auto &edge = draft.edges[index];
    if (edge.boundaryKind == SurfaceFrontBoundaryKind::HardRail &&
        edge.oppositeEdge >= 0) {
      return static_cast<int>(index);
    }
  }
  return -1;
}

// The front product refuses a hard-rail edge whose family or advance sign is
// not the one of its own unit lattice step, at the product validation site.
void expect_hard_rail_label_refusal(PhaseFrontDraft draft) {
  const auto rebuilt = construct_phase_front_product(std::move(draft));
  const auto *error =
      std::get_if<directional::geometry::SurfacePhaseFrontProductError>(
          &rebuilt);
  ASSERT_NE(error, nullptr)
      << "the front product accepted a mislabelled hard-rail edge";
  EXPECT_EQ(error->code,
            directional::geometry::SurfacePhaseFrontProductErrorCode::
                InvalidSourceAuthority);
  EXPECT_EQ(error->sourceAuthoritySite, "hard-rail-step-label");
}

TEST(SurfaceCellTransitionQuotient, HardRailWrongFamilyLabelRefusedAtFrontProduct) {
  PhaseFrontDraft draft = phase_front_draft(nonconstant_hard_rail_fixture());
  const int rail = first_paired_hard_rail(draft);
  ASSERT_GE(rail, 0);
  auto &edge = draft.edges[static_cast<std::size_t>(rail)];
  edge.family = 1 - edge.family;
  expect_hard_rail_label_refusal(std::move(draft));
}

TEST(SurfaceCellTransitionQuotient, HardRailWrongAdvanceLabelRefusedAtFrontProduct) {
  PhaseFrontDraft draft = phase_front_draft(nonconstant_hard_rail_fixture());
  const int rail = first_paired_hard_rail(draft);
  ASSERT_GE(rail, 0);
  auto &edge = draft.edges[static_cast<std::size_t>(rail)];
  edge.advanceSign = -edge.advanceSign;
  expect_hard_rail_label_refusal(std::move(draft));
}

TEST(SurfaceCellTransitionQuotient, HardRailNonUnitLatticeStepRefusedAtFrontProduct) {
  PhaseFrontDraft draft = phase_front_draft(nonconstant_hard_rail_fixture());
  const int rail = first_paired_hard_rail(draft);
  ASSERT_GE(rail, 0);
  auto &edge = draft.edges[static_cast<std::size_t>(rail)];
  const auto to = edge.toLattice.latticeCoordinate;
  edge.toLattice.latticeCoordinate =
      directional::authority::LatticeTranslation{to.x + 1, to.y};
  expect_hard_rail_label_refusal(std::move(draft));
}

// A region turned on its lattice while its branch labels stay put changes only
// the rigid rotation of its rails. Its labels still match its steps, so the
// front product accepts it, and the occurrence stage refuses the endpoint
// relation b2 + R = b1 + tau.
TEST(SurfaceCellTransitionQuotient,
     HardRailTurnedRegionWithUnchangedBranchesRefusedAtOccurrenceStage) {
  const auto &fixture = nonconstant_hard_rail_fixture();
  PhaseFrontDraft draft = phase_front_draft(fixture);
  ASSERT_GE(turn_far_side_of_first_hard_rail(draft, /*relabelBranches=*/false),
            0);
  auto constructed = construct_phase_front_product(std::move(draft));
  const auto *front =
      std::get_if<directional::geometry::SurfacePhaseFrontProduct>(&constructed);
  ASSERT_NE(front, nullptr)
      << "the front product refused a turned region whose labels match its steps";
  const auto result =
      directional::pipeline::SurfaceOccurrenceComplexProducer::produce(
          fixture.mesh.V, fixture.mesh.F, *front);
  const auto *error =
      std::get_if<directional::pipeline::SurfaceOccurrenceComplexError>(
          &result);
  ASSERT_NE(error, nullptr)
      << "A5 accepted a turned region whose branch labels did not turn";
  EXPECT_EQ(error->code,
            directional::pipeline::SurfaceOccurrenceComplexErrorCode::
                HardRailTransportMismatch);
}

// The open tube of eight segments and six rows, as the raw-field route receives
// it: unit circle rings at heights j/6, two triangles per quad, and for each
// triangle the tube frame (tangent, axis, and their negatives) as the four
// cross-field directions.
struct TubeRawInput {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
  Eigen::MatrixXd rawField;
};

TubeRawInput eight_sided_tube_raw_input() {
  constexpr int kSegments = 8;
  constexpr int kRows = 6;
  const auto ring_vertex = [](int segment, int row) {
    return row * kSegments + (segment % kSegments);
  };
  TubeRawInput input;
  input.vertices.resize(kSegments * (kRows + 1), 3);
  for (int row = 0; row <= kRows; ++row) {
    for (int segment = 0; segment < kSegments; ++segment) {
      const double theta = 2.0 * std::numbers::pi * segment / kSegments;
      input.vertices.row(ring_vertex(segment, row))
          << std::cos(theta), std::sin(theta), static_cast<double>(row) / kRows;
    }
  }
  input.faces.resize(2 * kSegments * kRows, 3);
  input.rawField.resize(2 * kSegments * kRows, 12);
  int face = 0;
  for (int row = 0; row < kRows; ++row) {
    for (int segment = 0; segment < kSegments; ++segment) {
      const int a = ring_vertex(segment, row);
      const int b = ring_vertex(segment + 1, row);
      const int c = ring_vertex(segment + 1, row + 1);
      const int d = ring_vertex(segment, row + 1);
      const double theta = 2.0 * std::numbers::pi * (segment + 0.5) / kSegments;
      const Eigen::RowVector3d tangent(-std::sin(theta), std::cos(theta), 0.0);
      const Eigen::RowVector3d axis(0.0, 0.0, 1.0);
      for (const Eigen::RowVector3i corners :
           {Eigen::RowVector3i(a, b, c), Eigen::RowVector3i(a, c, d)}) {
        input.faces.row(face) = corners;
        input.rawField.block<1, 3>(face, 0) = tangent;
        input.rawField.block<1, 3>(face, 3) = axis;
        input.rawField.block<1, 3>(face, 6) = -tangent;
        input.rawField.block<1, 3>(face, 9) = -axis;
        ++face;
      }
    }
  }
  return input;
}

// Quads with four distinct corners; every edge in at most two faces; around
// every vertex the faces form one fan; the boundary is exactly two loops; and
// V - E + F = 0.
void expect_annulus_of_quads(const directional::pipeline::RemeshProduct &output) {
  const Eigen::Index faceCount = output.faces.rows();
  ASSERT_GT(faceCount, 0);
  ASSERT_EQ(output.faces.cols(), 4) << "every output face must be a quad";
  std::map<std::pair<int, int>, int> edgeUses;
  std::set<int> vertices;
  // Per vertex, one entry per incident face: its two neighbours on that face.
  std::map<int, std::vector<std::pair<int, int>>> fans;
  for (Eigen::Index f = 0; f < faceCount; ++f) {
    std::array<int, 4> corner{};
    for (std::size_t i = 0; i < 4; ++i) {
      corner[i] = output.faces(f, static_cast<Eigen::Index>(i));
    }
    for (std::size_t i = 0; i < 4; ++i) {
      for (std::size_t j = i + 1; j < 4; ++j) {
        EXPECT_NE(corner[i], corner[j]) << "face " << f << " repeats a corner";
      }
      const int a = corner[i];
      const int b = corner[(i + 1) % 4];
      ++edgeUses[{std::min(a, b), std::max(a, b)}];
      vertices.insert(a);
      fans[a].emplace_back(corner[(i + 3) % 4], b);
    }
  }
  int maxEdgeUses = 0;
  for (const auto &entry : edgeUses) {
    maxEdgeUses = std::max(maxEdgeUses, entry.second);
  }
  EXPECT_LE(maxEdgeUses, 2) << "an edge is shared by more than two faces";

  // Around a vertex the faces form one fan exactly when the graph whose nodes
  // are the neighbours and whose edges are the faces is connected with every
  // node on at most two faces.
  for (const auto &entry : fans) {
    std::map<int, std::vector<int>> adjacency;
    for (const auto &[p, q] : entry.second) {
      adjacency[p].push_back(q);
      adjacency[q].push_back(p);
    }
    bool degreesOk = true;
    for (const auto &node : adjacency) {
      degreesOk = degreesOk && node.second.size() <= 2;
    }
    std::set<int> reached{adjacency.begin()->first};
    std::vector<int> frontier{adjacency.begin()->first};
    while (!frontier.empty()) {
      const int node = frontier.back();
      frontier.pop_back();
      for (const int next : adjacency[node]) {
        if (reached.insert(next).second) frontier.push_back(next);
      }
    }
    EXPECT_TRUE(degreesOk && reached.size() == adjacency.size())
        << "vertex " << entry.first << " has more than one fan";
  }

  std::map<int, std::vector<int>> boundary;
  for (const auto &entry : edgeUses) {
    if (entry.second == 1) {
      boundary[entry.first.first].push_back(entry.first.second);
      boundary[entry.first.second].push_back(entry.first.first);
    }
  }
  for (const auto &node : boundary) {
    EXPECT_EQ(node.second.size(), 2U)
        << "boundary vertex " << node.first << " is not on one loop";
  }
  std::set<int> unvisited;
  for (const auto &node : boundary) unvisited.insert(node.first);
  int loops = 0;
  while (!unvisited.empty()) {
    ++loops;
    std::vector<int> frontier{*unvisited.begin()};
    unvisited.erase(unvisited.begin());
    while (!frontier.empty()) {
      const int node = frontier.back();
      frontier.pop_back();
      for (const int next : boundary[node]) {
        if (unvisited.erase(next) > 0) frontier.push_back(next);
      }
    }
  }
  EXPECT_EQ(loops, 2) << "the boundary of a tube is two loops";

  const long long euler = static_cast<long long>(vertices.size()) -
                          static_cast<long long>(edgeUses.size()) +
                          static_cast<long long>(faceCount);
  EXPECT_EQ(euler, 0LL) << "the Euler characteristic of an annulus is zero";
}

TEST(SurfaceCellTransitionQuotient,
     EightSidedTubeWithOddRailRotationProducesAnnulusOfQuads) {
  const TubeRawInput input = eight_sided_tube_raw_input();
  directional::pipeline::RemeshOptions options;
  options.lengthRatio = 0.14;
  options.integralSeamless = false;
  options.roundSeams = false;
  options.parallelizeComponents = false;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.surfaceCells.retainIntermediateGeometry = true;
  const auto result = directional::pipeline::remesh_from_raw_cross_field(
      input.vertices, input.faces, input.rawField, options);
  const auto *refusal = result.rejection();
  ASSERT_TRUE(result.is_produced())
      << "the tube was refused at stage "
      << (refusal != nullptr ? refusal->stage : std::string("none"));
  expect_annulus_of_quads(result.product());

  const auto &occurrences =
      result.surfaceCellContext.productSnapshots.occurrenceComplex;
  ASSERT_NE(occurrences, nullptr)
      << "the occurrence complex is retained with intermediate geometry";
  bool oddRailRotation = false;
  for (const auto &relation : occurrences->owned_relations()) {
    const auto &transport = relation.evidence.canonicalTransport;
    if (relation.id.kind ==
            directional::pipeline::SurfaceOccurrenceRelationKind::HardRail &&
        transport.has_value() && transport->rotation.value() % 2 == 1) {
      oddRailRotation = true;
    }
  }
  EXPECT_TRUE(oddRailRotation)
      << "no hard-rail relation turns its region by an odd quarter turn";
}
