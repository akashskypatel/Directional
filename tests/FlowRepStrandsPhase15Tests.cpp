#include <directional/geometry/FlowRepCoverageTracker.h>
#include <directional/geometry/FlowRepStrands.h>
#include <directional/geometry/SurfaceArrangement.h>
#include <directional/pipeline/RemeshPipeline.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <map>
#include <queue>
#include <set>
#include <vector>

#include <gtest/gtest.h>
#include "TestAuthorityIds.h"

namespace {

using directional::geometry::FlowRepArc;
using directional::geometry::FlowRepCoverageSample;
using directional::geometry::FlowRepCycleInput;
using directional::geometry::FlowRepSelectionFailureCode;
using directional::geometry::FlowRepSparseNetwork;
using directional::geometry::FlowRepSparseOptions;

auto test_topology_region_id(const int value) {
  const auto id = directional::authority::TopologyRegionId::from_index(
      value, static_cast<std::size_t>(value + 1));
  if (!id) {
    throw std::runtime_error("Invalid test topology-region ID.");
  }
  return id.value();
}

auto test_isolation_sheet_id(const int value) {
  const auto id = directional::authority::IsolationSheetId::from_index(
      value, static_cast<std::size_t>(value + 1));
  if (!id) {
    throw std::runtime_error("Invalid test isolation-sheet ID.");
  }
  return id.value();
}

directional::authority::SourceEdgeTopologyKey test_source_edge_topology(
    const int firstVertex, const int secondVertex) {
  const auto topology = directional::authority::SourceEdgeTopologyKey::from_indices(
      firstVertex, secondVertex, static_cast<std::size_t>(
          std::max({firstVertex + 1, secondVertex + 1, 1})));
  if (!topology) throw std::runtime_error("Invalid test source-edge topology.");
  return topology.value();
}

directional::geometry::SourceTopologyRegions test_source_authority(
    const Eigen::MatrixXi &faces, const std::vector<int> &components,
    const std::vector<int> &sheets) {
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents = components;
  options.sourceFaceSheets = sheets;
  auto authority = directional::geometry::surface_cell_tracing_detail::
      build_source_topology_regions(faces, options);
  if (!authority.has_value()) {
    throw std::runtime_error("Failed to construct typed test source authority.");
  }
  return std::move(*authority);
}

void attach_source_authority(
    directional::geometry::SurfaceCellNetwork &network,
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const std::vector<int> &components,
    const std::vector<int> &sheets) {
  auto sourceAuthority = test_source_authority(faces, components, sheets);
  directional::TriMesh sourceMesh;
  sourceMesh.set_mesh(vertices, faces);
  Eigen::MatrixXd raw(faces.rows(), 12);
  for (int face = 0; face < faces.rows(); ++face) {
    const Eigen::RowVector3d a = vertices.row(faces(face, 0));
    const Eigen::RowVector3d edge1 = vertices.row(faces(face, 1)) - a;
    const Eigen::RowVector3d edge2 = vertices.row(faces(face, 2)) - a;
    const Eigen::RowVector3d x = edge1.normalized();
    const Eigen::RowVector3d normal = edge1.cross(edge2).normalized();
    const Eigen::RowVector3d y = normal.cross(x);
    raw.row(face) << x, y, -x, -y;
  }
  const auto field = directional::pipeline::finalize_surface_cell_raw_cross_field(
      sourceMesh, raw);
  auto sourceAtlas = directional::authority::FieldTransportAtlas::make(
      sourceMesh, sourceAuthority, {}, field);
  if (!sourceAtlas) throw std::runtime_error("FlowRep test A3 atlas unavailable");
  if (sourceAuthority.regions().empty()) {
    throw std::runtime_error("Typed test source authority has no regions.");
  }
  const auto owner = sourceAuthority.regions().front().id();
  const auto cell = directional::authority::CellId::from_index(0, 1);
  if (!cell) {
    throw std::runtime_error("Failed to construct typed test cell ID.");
  }
  std::vector<directional::geometry::SurfacePhaseFrontCell> cells;
  cells.emplace_back(owner, cell.value());
  cells.back().orientationValidated = true;
  std::vector<directional::geometry::SurfaceFrontEdge> edges;
  edges.emplace_back(owner, cell.value());
  edges.back().filledSide = 0;
  edges.back().exterior = true;
  auto product = directional::geometry::SurfacePhaseFrontProduct::make(
      0, 0, std::move(sourceAuthority), faces,
      static_cast<std::size_t>(vertices.rows()), &sourceAtlas.value(),
      {}, {}, {}, std::move(edges), {},
      std::move(cells));
  auto *value =
      std::get_if<directional::geometry::SurfacePhaseFrontProduct>(&product);
  if (value == nullptr) {
    throw std::runtime_error("Failed to construct typed test phase-front product.");
  }
  network.phaseFront = directional::geometry::SurfacePhaseFrontResult::produced(
      std::move(*value));
}

directional::geometry::FlowRepArc arc(const int id, const double x0,
                                      const double y0, const double x1,
                                      const double y1, const int family = 0) {
  directional::geometry::FlowRepArc a;
  a.id = id;
  a.start << x0, y0, 0.0;
  a.end << x1, y1, 0.0;
  a.family = family;
  return a;
}

directional::geometry::FlowRepArc embedded_arc(
    const int id, const Eigen::RowVector3d &start,
    const Eigen::RowVector3d &end) {
  auto a = arc(id, start[1], start[2], end[1], end[2]);
  a.sourceFace = 0;
  a.startBarycentric = start;
  a.endBarycentric = end;
  a.sourceTopologyRegion = test_topology_region_id(3);
  a.sourceIsolationSheet = test_isolation_sheet_id(5);
  a.strandProvenance = 7;
  a.featureProvenance = 11;
  return a;
}

directional::geometry::FlowRepCycleInput feasible_cycle() {
  directional::geometry::FlowRepCycleInput cycle;
  cycle.targetSize = 1.0;
  cycle.sideCounts = {2, 2, 2, 2};
  for (int i = 0; i < 9; ++i) {
    cycle.normals.push_back(Eigen::RowVector3d(0.0, 0.0, 1.0));
    cycle.boundaryNormalA.push_back(Eigen::RowVector3d(0.0, 0.0, 1.0));
    cycle.boundaryNormalB.push_back(Eigen::RowVector3d(0.0, 0.0, 1.0));
    cycle.distanceA.push_back(1.0);
    cycle.distanceB.push_back(1.0);
    cycle.surfaceDistances.push_back(0.01);
  }
  return cycle;
}

FlowRepArc selection_arc(const int id, const Eigen::RowVector3d &start,
                         const Eigen::RowVector3d &end, const int side,
                         const int segment = 0) {
  FlowRepArc value = arc(id, start.x(), start.y(), end.x(), end.y(), side % 2);
  value.sourceFace = 0;
  value.startBarycentric =
      side == 0   ? Eigen::RowVector3d(1.0, 0.0, 0.0)
      : side == 1 ? Eigen::RowVector3d(0.0, 1.0, 0.0)
      : side == 2 ? Eigen::RowVector3d(0.0, 0.0, 1.0)
                  : Eigen::RowVector3d(0.5, 0.5, 0.0);
  value.endBarycentric =
      side == 0   ? Eigen::RowVector3d(0.0, 1.0, 0.0)
      : side == 1 ? Eigen::RowVector3d(0.0, 0.0, 1.0)
      : side == 2 ? Eigen::RowVector3d(0.5, 0.5, 0.0)
                  : Eigen::RowVector3d(1.0, 0.0, 0.0);
  value.sourceTopologyRegion = test_topology_region_id(3);
  value.sourceIsolationSheet = test_isolation_sheet_id(5);
  value.strandProvenance = 0;
  value.proposalId = 0;
  value.proposalSeedId = 23;
  value.proposalSide = side;
  value.proposalBoundarySegment = segment;
  return value;
}

std::vector<FlowRepArc> square_selection_arcs() {
  return {
      selection_arc(0, {0.0, 0.0, 0.0}, {1.0, 0.0, 0.0}, 0),
      selection_arc(1, {1.0, 0.0, 0.0}, {1.0, 1.0, 0.0}, 1),
      selection_arc(2, {1.0, 1.0, 0.0}, {0.0, 1.0, 0.0}, 2),
      selection_arc(3, {0.0, 1.0, 0.0}, {0.0, 0.0, 0.0}, 3),
  };
}

FlowRepCoverageSample coverage_sample(const FlowRepArc &sourceArc,
                                      const double targetSize = 1.0,
                                      const Eigen::RowVector3d *position =
                                          nullptr) {
  FlowRepCoverageSample sample;
  sample.position =
      position == nullptr ? 0.5 * (sourceArc.start + sourceArc.end) : *position;
  sample.sourceFace = sourceArc.sourceFace;
  sample.barycentric =
      0.5 * (sourceArc.startBarycentric + sourceArc.endBarycentric);
  sample.sourceTopologyRegion = sourceArc.sourceTopologyRegion;
  sample.sourceIsolationSheet = sourceArc.sourceIsolationSheet;
  sample.targetSize = targetSize;
  sample.sourceArcId = sourceArc.id;
  return sample;
}

std::vector<FlowRepCoverageSample>
coverage_for_active_arcs(const std::vector<FlowRepArc> &arcs,
                         const double targetSize = 1.0) {
  std::vector<FlowRepCoverageSample> samples;
  for (const FlowRepArc &value : arcs) {
    if (value.initiallyActive) {
      samples.push_back(coverage_sample(value, targetSize));
    }
  }
  return samples;
}

struct TetrahedralSingularityFixture {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
  Eigen::VectorXd targetSize;
  directional::geometry::SurfaceCellNetwork network;
};

TetrahedralSingularityFixture tetrahedral_singularity_fixture() {
  TetrahedralSingularityFixture fixture;
  fixture.vertices.resize(4, 3);
  fixture.vertices << 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, -0.5,
      0.8660254037844386, 0.0, -0.5, -0.8660254037844386, 0.0;
  fixture.faces.resize(4, 3);
  fixture.faces << 0, 1, 2, 0, 2, 3, 0, 3, 1, 1, 3, 2;
  fixture.targetSize = Eigen::VectorXd::Constant(4, 0.5);
  attach_source_authority(fixture.network, fixture.vertices, fixture.faces, {0, 0, 0, 0},
                          {0, 0, 0, 0});
  for (int branch = 0; branch < 3; ++branch) {
    directional::geometry::SurfaceSingularitySeparatrix separatrix;
    separatrix.sourceVertex = 0;
    separatrix.singularityIndexNumerator = 1;
    separatrix.expectedValence = 3;
    separatrix.branch = branch;
    separatrix.initialFace = branch;
    separatrix.family = branch % 2;
    separatrix.sign = branch == 1 ? -1 : 1;
    separatrix.trace.termination =
        directional::geometry::TraceTerminationReason::Budget;
    directional::geometry::SurfaceTraceSegment segment;
    segment.face = branch;
    segment.startBarycentric << 1.0, 0.0, 0.0;
    segment.endBarycentric << 0.20, 0.40, 0.40;
    segment.family = separatrix.family;
    segment.sign = separatrix.sign;
    separatrix.trace.segments.push_back(segment);
    separatrix.trace.length =
        (directional::geometry::surface_cell_tracing_detail::point_position(
             fixture.vertices, fixture.faces,
             directional::geometry::SurfaceTracePoint{
                 branch, segment.endBarycentric, std::nullopt}) -
         fixture.vertices.row(0))
            .norm();
    fixture.network.singularSeparatrices.push_back(std::move(separatrix));
  }
  return fixture;
}

std::vector<directional::geometry::SurfaceArrangementArc>
arrangement_arcs(const std::vector<FlowRepArc> &arcs) {
  std::vector<directional::geometry::SurfaceArrangementArc> result;
  result.reserve(arcs.size());
  for (const FlowRepArc &arc : arcs) {
    directional::geometry::SurfaceArrangementArc embedded;
    embedded.id = static_cast<int>(result.size());
    embedded.sourceFace = arc.sourceFace;
    embedded.startBarycentric = arc.startBarycentric;
    embedded.endBarycentric = arc.endBarycentric;
    embedded.family = arc.family;
    embedded.strand = arc.strandProvenance;
    embedded.featureClass = arc.featureClass;
    embedded.hardFeature = arc.hardFeatureRail || arc.mandatoryRail;
    embedded.provenance = arc.id;
    embedded.sourceTopologyRegion = arc.sourceTopologyRegion;
    embedded.layoutSupport = arc.layoutSupport;
    embedded.singularitySupport = arc.singularitySupport;
    result.push_back(std::move(embedded));
  }
  return result;
}

bool node_is_source_vertex(
    const directional::geometry::SurfaceArrangementNode &node,
    const Eigen::MatrixXi &faces, const int sourceVertex) {
  for (const auto &occurrence : node.occurrences) {
    if (occurrence.sourceFace < 0 || occurrence.sourceFace >= faces.rows()) {
      continue;
    }
    for (int corner = 0; corner < 3; ++corner) {
      if (faces(occurrence.sourceFace, corner) == sourceVertex &&
          std::abs(occurrence.barycentric[corner] - 1.0) <= 1.0e-10) {
        return true;
      }
    }
  }
  return false;
}

FlowRepCycleInput square_cycle() {
  FlowRepCycleInput cycle = feasible_cycle();
  cycle.id = 0;
  cycle.proposalId = 0;
  cycle.sideArcIds = {{0}, {1}, {2}, {3}};
  cycle.boundaryArcIds = {0, 1, 2, 3};
  cycle.sideCounts = {1, 1, 1, 1};
  return cycle;
}

FlowRepArc mandatory_rail(const int id, const double y,
                          const int sourceSheet = 5) {
  FlowRepArc value = arc(id, 0.0, y, 1.0, y, -1);
  value.sourceFace = 0;
  value.startBarycentric << 1.0, 0.0, 0.0;
  value.endBarycentric << 0.0, 1.0, 0.0;
  value.sourceTopologyRegion = test_topology_region_id(3);
  value.sourceIsolationSheet = test_isolation_sheet_id(sourceSheet);
  value.mandatoryRail = true;
  value.boundaryRail = true;
  value.strandProvenance = id;
  value.featureProvenance = id;
  value.railId = directional::tests::test_hard_rail_id(id);
  value.curveId = id;
  return value;
}

std::uint64_t sparse_hash(
    const directional::geometry::FlowRepSparseNetwork &network) {
  std::uint64_t hash = 1469598103934665603ULL;
  const auto mix = [&](const std::int64_t value) {
    hash ^= static_cast<std::uint64_t>(value);
    hash *= 1099511628211ULL;
  };
  mix(network.selectionSucceeded ? 1 : 0);
  mix(static_cast<int>(network.failureCode));
  for (const int id : network.retainedArcIds) {
    mix(id);
  }
  mix(-1);
  for (const int id : network.removedArcIds) {
    mix(id);
  }
  mix(network.mandatoryRails);
  mix(network.retainedMandatoryRails);
  mix(network.cycleRebuilds);
  mix(network.acceptedTransactions);
  mix(network.attemptedStrandTransactions);
  mix(network.rejectedStrandTransactions);
  mix(network.retainedFlowlines);
  mix(network.removedFlowlines);
  for (const auto tag : network.endpointTags) {
    mix(static_cast<int>(tag));
  }
  return hash;
}

directional::fields::CrossFieldResult constant_cross_field(
    const int faceCount) {
  directional::fields::CrossFieldResult field;
  field.primaryDirections.resize(faceCount, 3);
  field.secondaryDirections.resize(faceCount, 3);
  for (int face = 0; face < faceCount; ++face) {
    field.primaryDirections.row(face) << 1.0, 0.0, 0.0;
    field.secondaryDirections.row(face) << 0.0, 1.0, 0.0;
  }
  field.matching.resize(0);
  field.effort.resize(0);
  return field;
}

FlowRepArc endpoint_completion_arc(
    const int id, const int sourceFace,
    const Eigen::RowVector3d &startBarycentric,
    const Eigen::RowVector3d &endBarycentric, const int sourceComponent,
    const int sourceSheet, const bool mandatory = false) {
  FlowRepArc value;
  value.id = id;
  value.start << startBarycentric[1], startBarycentric[2], 0.0;
  value.end << endBarycentric[1], endBarycentric[2], 0.0;
  value.sourceFace = sourceFace;
  value.startBarycentric = startBarycentric;
  value.endBarycentric = endBarycentric;
  value.sourceTopologyRegion = test_topology_region_id(sourceComponent);
  value.sourceIsolationSheet = test_isolation_sheet_id(sourceSheet);
  value.family = 0;
  value.strandProvenance = id;
  value.featureProvenance = id;
  value.layoutSupport = !mandatory;
  value.supportTraceId = mandatory ? -1 : id;
  value.supportSeedId = mandatory ? -1 : id;
  value.supportSegment = 0;
  value.sameStrandHint = id;
  value.mandatoryRail = mandatory;
  value.boundaryRail = mandatory;
  value.railId = mandatory
                     ? std::optional(directional::tests::test_hard_rail_id(id))
                     : std::nullopt;
  value.curveId = mandatory ? id : -1;
  return value;
}

} // namespace

TEST(FlowRepStrandsPhase15,
     EndpointCompletionExtendsToRetainedSameSheetNetwork) {
  Eigen::MatrixXd vertices(3, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi faces(1, 3);
  faces << 0, 1, 2;

  std::vector<FlowRepArc> arcs;
  arcs.push_back(endpoint_completion_arc(
      0, 0, {0.60, 0.25, 0.15}, {0.40, 0.45, 0.15}, 3, 5));
  arcs.push_back(endpoint_completion_arc(
      1, 0, {0.85, 0.10, 0.05}, {0.50, 0.10, 0.40}, 3, 5, true));
  arcs.push_back(endpoint_completion_arc(
      2, 0, {0.20, 0.75, 0.05}, {0.05, 0.75, 0.20}, 3, 5, true));

  directional::geometry::SurfaceCellTracingOptions tracing;
  tracing.maxTraceLength = 2.0;
  tracing.maxTraceSegments = 16;
  tracing.sourceFaceComponents = {3};
  tracing.sourceFaceSheets = {5};
  const auto sourceAuthority = test_source_authority(
      faces, tracing.sourceFaceComponents, tracing.sourceFaceSheets);
  tracing.sourceAuthority = &sourceAuthority;
  directional::geometry::FlowRepEndpointCompletionOptions completion;
  completion.requireAllEndpointsResolved = true;
  // Force generated connector insertion to reallocate the arc vector.
  // Committed diagnostics must reacquire the source by stable identity.
  arcs.shrink_to_fit();

  const auto result = directional::geometry::complete_flow_rep_endpoints(
      vertices, faces, constant_cross_field(1), tracing, arcs, {0, 1, 2},
      completion);

  ASSERT_TRUE(result.is_produced());
  EXPECT_EQ(result.openEndpointsBefore, 2);
  EXPECT_EQ(result.resolvedEndpoints, 2);
  EXPECT_EQ(result.unresolvedEndpoints, 0);
  EXPECT_GE(result.addedArcs, 2);
  ASSERT_EQ(result.product().arcs.size(), arcs.size() + result.addedArcs);
  for (std::size_t index = arcs.size(); index < result.product().arcs.size(); ++index) {
    const FlowRepArc &added = result.product().arcs[index];
    EXPECT_EQ(added.sourceFace, 0);
    ASSERT_TRUE(added.sourceTopologyRegion.has_value());
    ASSERT_TRUE(added.sourceIsolationSheet.has_value());
    EXPECT_EQ(*added.sourceTopologyRegion, test_topology_region_id(3));
    EXPECT_EQ(*added.sourceIsolationSheet, test_isolation_sheet_id(5));
    EXPECT_TRUE(added.layoutSupport);
    EXPECT_TRUE(added.startBarycentric.allFinite());
    EXPECT_TRUE(added.endBarycentric.allFinite());
  }
}

TEST(FlowRepStrandsPhase15,
     EndpointCompletionIgnoresSubToleranceIntersectionAtTraceOrigin) {
  Eigen::MatrixXd vertices(3, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi faces(1, 3);
  faces << 0, 1, 2;

  std::vector<FlowRepArc> arcs;
  arcs.push_back(endpoint_completion_arc(
      0, 0, {0.60, 0.25, 0.15}, {0.40, 0.45, 0.15}, 3, 5));
  arcs.push_back(endpoint_completion_arc(
      1, 0, {0.85, 0.10, 0.05}, {0.50, 0.10, 0.40}, 3, 5, true));
  arcs.push_back(endpoint_completion_arc(
      2, 0, {0.20, 0.75, 0.05}, {0.05, 0.75, 0.20}, 3, 5, true));
  // This retained segment crosses the outgoing trace only 5e-10 source units
  // from its origin. Treating the dimensionless trace parameter as a spatial
  // tolerance clips the connector to a non-representable zero-length arc and
  // discards the valid continuation to arc 2.
  arcs.push_back(endpoint_completion_arc(
      3, 0, {0.4499999995, 0.4500000005, 0.10},
      {0.3499999995, 0.4500000005, 0.20}, 3, 5, true));

  directional::geometry::SurfaceCellTracingOptions tracing;
  tracing.maxTraceLength = 2.0;
  tracing.maxTraceSegments = 16;
  tracing.sourceFaceComponents = {3};
  tracing.sourceFaceSheets = {5};
  const auto sourceAuthority = test_source_authority(
      faces, tracing.sourceFaceComponents, tracing.sourceFaceSheets);
  tracing.sourceAuthority = &sourceAuthority;
  directional::geometry::FlowRepEndpointCompletionOptions completion;
  completion.requireAllEndpointsResolved = true;
  completion.intersectionTolerance = 1.0e-9;

  const auto result = directional::geometry::complete_flow_rep_endpoints(
      vertices, faces, constant_cross_field(1), tracing, arcs, {0, 1, 2, 3},
      completion);

  ASSERT_TRUE(result.is_produced());
  EXPECT_EQ(result.openEndpointsBefore, 2);
  EXPECT_EQ(result.resolvedEndpoints, 2);
  EXPECT_EQ(result.unresolvedEndpoints, 0);
  ASSERT_GT(result.addedArcs, 0);
  for (std::size_t index = arcs.size(); index < result.product().arcs.size(); ++index) {
    EXPECT_GT((result.product().arcs[index].end - result.product().arcs[index].start).norm(),
              completion.intersectionTolerance);
  }
}

TEST(FlowRepStrandsPhase15,
     EndpointCompletionOnlyCommitsArrangementReproducibleIntersections) {
  Eigen::MatrixXd vertices(3, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi faces(1, 3);
  faces << 0, 1, 2;

  const FlowRepArc source = endpoint_completion_arc(
      0, 0, {0.60, 0.25, 0.15}, {0.40, 0.45, 0.15}, 3, 5);
  std::vector<FlowRepArc> arcs = {
      source,
      endpoint_completion_arc(1, 0, {0.85, 0.10, 0.05},
                              {0.50, 0.10, 0.40}, 3, 5, true),
      endpoint_completion_arc(2, 0, {0.20, 0.75, 0.05},
                              {0.05, 0.75, 0.20}, 3, 5, true),
      // This segment is 5e-10 source units above the outgoing trace. The
      // endpoint-completion tolerance is intentionally looser than the exact
      // arrangement predicate. It is not an intersection and must not be
      // accepted as network ownership merely because the lines are nearly
      // parallel.
      endpoint_completion_arc(3, 0, {0.2999999995, 0.55, 0.1500000005},
                              {0.2499999995, 0.60, 0.1500000005}, 3, 5,
                              true)};

  directional::geometry::SurfaceCellTracingOptions tracing;
  tracing.maxTraceLength = 2.0;
  tracing.maxTraceSegments = 16;
  tracing.sourceFaceComponents = {3};
  tracing.sourceFaceSheets = {5};
  const auto sourceAuthority = test_source_authority(
      faces, tracing.sourceFaceComponents, tracing.sourceFaceSheets);
  tracing.sourceAuthority = &sourceAuthority;
  directional::geometry::FlowRepEndpointCompletionOptions completion;
  completion.requireAllEndpointsResolved = true;
  completion.intersectionTolerance = 1.0e-9;

  const auto result = directional::geometry::complete_flow_rep_endpoints(
      vertices, faces, constant_cross_field(1), tracing, arcs, {0, 1, 2, 3},
      completion);

  ASSERT_TRUE(result.is_produced());
  const auto added = std::find_if(
      result.product().arcs.begin() + static_cast<std::ptrdiff_t>(arcs.size()),
      result.product().arcs.end(), [&](const FlowRepArc &arc) {
        return (arc.startBarycentric - source.endBarycentric).norm() < 1.0e-12;
      });
  ASSERT_NE(added, result.product().arcs.end());
  EXPECT_TRUE(added->endEmbeddedAnchor);
  EXPECT_NEAR(added->endBarycentric[1], 0.75, 1.0e-12);
  EXPECT_NEAR(added->endBarycentric[2], 0.15, 1.0e-12);
  const auto diagnostic = std::find_if(
      result.diagnostics.begin(), result.diagnostics.end(),
      [&](const auto &candidate) {
        return candidate.sourceArcId == source.id &&
               !candidate.startEndpoint;
      });
  ASSERT_NE(diagnostic, result.diagnostics.end());
  EXPECT_EQ(diagnostic->captureTargetArcId, 2);
  EXPECT_EQ(diagnostic->captureTraceSegment, 0);
  EXPECT_EQ(diagnostic->captureTargetSourceFace, 0);
  EXPECT_NEAR(diagnostic->captureBarycentric[1], 0.75, 1.0e-12);
  EXPECT_NEAR(diagnostic->captureBarycentric[2], 0.15, 1.0e-12);

  std::set<int> retained(result.product().retainedArcIds.begin(),
                         result.product().retainedArcIds.end());
  std::vector<directional::geometry::SurfaceArrangementArc> arrangementArcs;
  for (const FlowRepArc &arc : result.product().arcs) {
    if (retained.count(arc.id) == 0) {
      continue;
    }
    directional::geometry::SurfaceArrangementArc arrangementArc;
    arrangementArc.id = static_cast<int>(arrangementArcs.size());
    arrangementArc.sourceFace = arc.sourceFace;
    arrangementArc.startBarycentric = arc.startBarycentric;
    arrangementArc.endBarycentric = arc.endBarycentric;
    arrangementArc.family = arc.family;
    arrangementArc.provenance = arc.id;
    arrangementArc.sourceTopologyRegion = arc.sourceTopologyRegion;
    arrangementArcs.push_back(arrangementArc);
  }
  directional::geometry::SurfaceArrangementOptions arrangementOptions;
  arrangementOptions.insertBoundaryRails = false;
  arrangementOptions.sourceAuthority = &sourceAuthority;
  const auto complex = directional::geometry::build_surface_cell_complex(
      vertices, faces, arrangementArcs, arrangementOptions);

  const auto endpointKey =
      directional::geometry::surface_arrangement_detail::make_node_key(
          faces, added->sourceFace,
          directional::geometry::surface_arrangement_detail::bary_to_uv(
              added->endBarycentric));
  int endpointNode = -1;
  for (std::size_t nodeIndex = 0; nodeIndex < complex.nodes.size();
       ++nodeIndex) {
    const auto &node = complex.nodes[nodeIndex];
    const auto matches = [&](const int sourceFace,
                             const Eigen::RowVector3d &barycentric) {
      const auto candidate =
          directional::geometry::surface_arrangement_detail::make_node_key(
              faces, sourceFace,
              directional::geometry::surface_arrangement_detail::bary_to_uv(
                  barycentric));
      return !(candidate < endpointKey) && !(endpointKey < candidate);
    };
    if (matches(node.sourceFace, node.barycentric) ||
        std::any_of(node.occurrences.begin(), node.occurrences.end(),
                    [&](const auto &occurrence) {
                      return matches(occurrence.sourceFace,
                                     occurrence.barycentric);
                    })) {
      endpointNode = static_cast<int>(nodeIndex);
      break;
    }
  }
  ASSERT_GE(endpointNode, 0);
  const int endpointDegree = static_cast<int>(std::count_if(
      complex.halfedges.begin(), complex.halfedges.end(),
      [&](const auto &halfedge) { return halfedge.from == endpointNode; }));
  EXPECT_GE(endpointDegree, 3);
}

TEST(FlowRepStrandsPhase15,
     SubToleranceIntrinsicCaptureReconcilesOpenEndpointWithoutTinyArc) {
  Eigen::MatrixXd vertices(3, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi faces(1, 3);
  faces << 0, 1, 2;

  constexpr double epsilon = 5.0e-10;
  FlowRepArc source = endpoint_completion_arc(
      0, 0, {0.40 - epsilon, 0.10 + epsilon, 0.50},
      {0.50 - epsilon, epsilon, 0.50}, 3, 5);
  source.startEmbeddedAnchor = true;
  source.singularitySupport = true;

  FlowRepArc target = endpoint_completion_arc(
      1, 0, {0.50, 0.0, 0.50}, {0.0, 0.0, 1.0}, 3, 5, true);
  target.startEmbeddedAnchor = true;
  target.endEmbeddedAnchor = true;

  directional::geometry::SurfaceCellTracingOptions tracing;
  tracing.maxTraceLength = 2.0;
  tracing.maxTraceSegments = 16;
  tracing.sourceFaceComponents = {3};
  tracing.sourceFaceSheets = {5};
  const auto sourceAuthority = test_source_authority(
      faces, tracing.sourceFaceComponents, tracing.sourceFaceSheets);
  tracing.sourceAuthority = &sourceAuthority;
  directional::geometry::FlowRepEndpointCompletionOptions completion;
  completion.requireAllEndpointsResolved = true;
  completion.intersectionTolerance = 1.0e-9;

  const auto result = directional::geometry::complete_flow_rep_endpoints(
      vertices, faces, constant_cross_field(1), tracing, {source, target},
      {0, 1}, completion);

  ASSERT_TRUE(result.is_produced());
  EXPECT_EQ(result.openEndpointsBefore, 1);
  EXPECT_EQ(result.resolvedEndpoints, 1);
  EXPECT_EQ(result.unresolvedEndpoints, 0);
  EXPECT_EQ(result.unresolvedRequiredEndpoints, 0);
  EXPECT_EQ(result.addedArcs, 0);
  ASSERT_EQ(result.product().arcs.size(), 2U);
  EXPECT_TRUE(result.product().arcs[0].endEmbeddedAnchor);
  EXPECT_NEAR((result.product().arcs[0].end - target.start).norm(), 0.0, 1.0e-15);
  EXPECT_NEAR((result.product().arcs[0].endBarycentric - target.startBarycentric).norm(),
              0.0, 1.0e-15);
  ASSERT_EQ(result.diagnostics.size(), 1U);
  EXPECT_EQ(result.diagnostics.front().resolution,
            directional::geometry::FlowRepEndpointResolution::IntrinsicNode);
  EXPECT_EQ(result.diagnostics.front().skippedDegenerateSegments, 1);
}

TEST(FlowRepStrandsPhase15,
     AdjacentFaceFanCanonicalizesSubToleranceEndpointsToSourceVertex) {
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0,
      0.0, -1.0, 0.0;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2, 1, 0, 3;

  constexpr double epsilon = 5.0e-10;
  FlowRepArc source = endpoint_completion_arc(
      0, 0, {0.40, 0.30, 0.30}, {1.0 - epsilon, epsilon, 0.0}, 3, 5);
  source.startEmbeddedAnchor = true;
  source.singularitySupport = true;

  FlowRepArc chartTransition = endpoint_completion_arc(
      1, 1, {epsilon, 1.0 - epsilon, 0.0},
      {0.0, 1.0 - epsilon, epsilon}, 3, 6, true);
  chartTransition.start =
      chartTransition.startBarycentric[0] * vertices.row(faces(1, 0)) +
      chartTransition.startBarycentric[1] * vertices.row(faces(1, 1)) +
      chartTransition.startBarycentric[2] * vertices.row(faces(1, 2));
  chartTransition.end =
      chartTransition.endBarycentric[0] * vertices.row(faces(1, 0)) +
      chartTransition.endBarycentric[1] * vertices.row(faces(1, 1)) +
      chartTransition.endBarycentric[2] * vertices.row(faces(1, 2));
  chartTransition.layoutSupport = true;
  chartTransition.singularitySupport = true;

  FlowRepArc continuation = endpoint_completion_arc(
      2, 1, {0.0, 1.0 - epsilon, epsilon}, {0.10, 0.60, 0.30}, 3, 6,
      true);
  continuation.start =
      continuation.startBarycentric[0] * vertices.row(faces(1, 0)) +
      continuation.startBarycentric[1] * vertices.row(faces(1, 1)) +
      continuation.startBarycentric[2] * vertices.row(faces(1, 2));
  continuation.end =
      continuation.endBarycentric[0] * vertices.row(faces(1, 0)) +
      continuation.endBarycentric[1] * vertices.row(faces(1, 1)) +
      continuation.endBarycentric[2] * vertices.row(faces(1, 2));
  continuation.layoutSupport = true;
  continuation.singularitySupport = true;
  continuation.endEmbeddedAnchor = true;

  directional::geometry::SurfaceCellTracingOptions tracing;
  tracing.maxTraceLength = 2.0;
  tracing.maxTraceSegments = 16;
  tracing.sourceFaceComponents = {3, 3};
  tracing.sourceFaceSheets = {5, 6};
  const auto sourceAuthority = test_source_authority(
      faces, tracing.sourceFaceComponents, tracing.sourceFaceSheets);
  tracing.sourceAuthority = &sourceAuthority;
  directional::geometry::FlowRepEndpointCompletionOptions completion;
  completion.requireAllEndpointsResolved = true;
  completion.intersectionTolerance = 1.0e-9;

  const auto result = directional::geometry::complete_flow_rep_endpoints(
      vertices, faces, constant_cross_field(2), tracing,
      {source, chartTransition, continuation}, {0, 1, 2}, completion);

  ASSERT_TRUE(result.is_produced());
  EXPECT_EQ(result.openEndpointsBefore, 0);
  EXPECT_EQ(result.addedArcs, 0);
  ASSERT_EQ(result.product().arcs.size(), 3U);
  const Eigen::RowVector3d vertex0 = vertices.row(0);
  EXPECT_NEAR((result.product().arcs[0].end - vertex0).norm(), 0.0, 1.0e-15);
  EXPECT_NEAR((result.product().arcs[1].start - vertex0).norm(), 0.0, 1.0e-15);
  EXPECT_NEAR((result.product().arcs[1].end - vertex0).norm(), 0.0, 1.0e-15);
  EXPECT_NEAR((result.product().arcs[2].start - vertex0).norm(), 0.0, 1.0e-15);
  EXPECT_TRUE(result.product().arcs[0].endEmbeddedAnchor);
  EXPECT_TRUE(result.product().arcs[1].startEmbeddedAnchor);
  EXPECT_TRUE(result.product().arcs[1].endEmbeddedAnchor);
  EXPECT_TRUE(result.product().arcs[2].startEmbeddedAnchor);

  std::vector<directional::geometry::SurfaceArrangementArc> arrangementArcs;
  for (const FlowRepArc &arc : result.product().arcs) {
    directional::geometry::SurfaceArrangementArc arrangementArc;
    arrangementArc.id = static_cast<int>(arrangementArcs.size());
    arrangementArc.sourceFace = arc.sourceFace;
    arrangementArc.startBarycentric = arc.startBarycentric;
    arrangementArc.endBarycentric = arc.endBarycentric;
    arrangementArc.family = arc.family;
    arrangementArc.provenance = arc.id;
    arrangementArc.sourceTopologyRegion = arc.sourceTopologyRegion;
    arrangementArcs.push_back(arrangementArc);
  }
  directional::geometry::SurfaceArrangementOptions arrangementOptions;
  arrangementOptions.insertBoundaryRails = false;
  arrangementOptions.sourceAuthority = &sourceAuthority;
  const auto complex = directional::geometry::build_surface_cell_complex(
      vertices, faces, arrangementArcs, arrangementOptions);

  const auto vertexKey =
      directional::geometry::surface_arrangement_detail::make_node_key(
          faces, 0, Eigen::Vector2d(0.0, 0.0));
  int vertexNode = -1;
  for (std::size_t nodeIndex = 0; nodeIndex < complex.nodes.size();
       ++nodeIndex) {
    const auto &node = complex.nodes[nodeIndex];
    const auto matches = [&](const int sourceFace,
                             const Eigen::RowVector3d &barycentric) {
      const auto candidate =
          directional::geometry::surface_arrangement_detail::make_node_key(
              faces, sourceFace,
              directional::geometry::surface_arrangement_detail::bary_to_uv(
                  barycentric));
      return !(candidate < vertexKey) && !(vertexKey < candidate);
    };
    if (matches(node.sourceFace, node.barycentric) ||
        std::any_of(node.occurrences.begin(), node.occurrences.end(),
                    [&](const auto &occurrence) {
                      return matches(occurrence.sourceFace,
                                     occurrence.barycentric);
                    })) {
      vertexNode = static_cast<int>(nodeIndex);
      break;
    }
  }
  ASSERT_GE(vertexNode, 0);
  const int vertexDegree = static_cast<int>(std::count_if(
      complex.halfedges.begin(), complex.halfedges.end(),
      [&](const auto &halfedge) { return halfedge.from == vertexNode; }));
  EXPECT_EQ(vertexDegree, 2);
}

TEST(FlowRepStrandsPhase15,
     EndpointCompletionCapturesCanonicalVertexOwnedByAnotherFace) {
  Eigen::MatrixXd vertices(5, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0,
      -1.0, 0.0, 0.0, 0.0, -1.0, 0.0;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2, 0, 3, 4;

  directional::fields::CrossFieldResult field;
  field.primaryDirections.resize(2, 3);
  field.secondaryDirections.resize(2, 3);
  field.primaryDirections.row(0) << 1.0, 1.0, 0.0;
  field.secondaryDirections.row(0) << -1.0, 1.0, 0.0;
  field.primaryDirections.row(1) << 1.0, 0.0, 0.0;
  field.secondaryDirections.row(1) << 0.0, 1.0, 0.0;
  for (int face = 0; face < 2; ++face) {
    field.primaryDirections.row(face).normalize();
    field.secondaryDirections.row(face).normalize();
  }

  FlowRepArc source = endpoint_completion_arc(
      0, 0, {0.40, 0.30, 0.30}, {0.50, 0.25, 0.25}, 0, 5);
  source.startEmbeddedAnchor = true;
  FlowRepArc target = endpoint_completion_arc(
      1, 1, {1.0, 0.0, 0.0}, {0.80, 0.10, 0.10}, 0, 5, true);

  directional::geometry::SurfaceCellTracingOptions tracing;
  tracing.maxTraceLength = 2.0;
  tracing.maxTraceSegments = 16;
  tracing.sourceFaceComponents = {0, 0};
  tracing.sourceFaceSheets = {5, 5};
  const auto sourceAuthority = test_source_authority(
      faces, tracing.sourceFaceComponents, tracing.sourceFaceSheets);
  tracing.sourceAuthority = &sourceAuthority;
  directional::geometry::FlowRepEndpointCompletionOptions completion;
  completion.requireAllEndpointsResolved = true;

  const auto result = directional::geometry::complete_flow_rep_endpoints(
      vertices, faces, field, tracing, {source, target}, {0, 1}, completion);

  ASSERT_TRUE(result.is_produced());
  EXPECT_EQ(result.openEndpointsBefore, 1);
  EXPECT_EQ(result.resolvedEndpoints, 1);
  EXPECT_EQ(result.unresolvedEndpoints, 0);
  EXPECT_EQ(result.unresolvedRequiredEndpoints, 0);
  ASSERT_EQ(result.diagnostics.size(), 1U);
  EXPECT_EQ(result.diagnostics.front().resolution,
            directional::geometry::FlowRepEndpointResolution::IntrinsicNode);
  EXPECT_GE(result.addedArcs, 1);
  EXPECT_TRUE(result.product().arcs.back().endEmbeddedAnchor);
}

TEST(FlowRepStrandsPhase15,
     CanonicalVertexCaptureRemainsSeparatedAcrossSourceSheets) {
  Eigen::MatrixXd vertices(5, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0,
      -1.0, 0.0, 0.0, 0.0, -1.0, 0.0;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2, 0, 3, 4;

  directional::fields::CrossFieldResult field;
  field.primaryDirections.resize(2, 3);
  field.secondaryDirections.resize(2, 3);
  field.primaryDirections.row(0) << 1.0, 1.0, 0.0;
  field.secondaryDirections.row(0) << -1.0, 1.0, 0.0;
  field.primaryDirections.row(1) << 1.0, 0.0, 0.0;
  field.secondaryDirections.row(1) << 0.0, 1.0, 0.0;
  for (int face = 0; face < 2; ++face) {
    field.primaryDirections.row(face).normalize();
    field.secondaryDirections.row(face).normalize();
  }

  FlowRepArc source = endpoint_completion_arc(
      0, 0, {0.40, 0.30, 0.30}, {0.50, 0.25, 0.25}, 0, 5);
  source.startEmbeddedAnchor = true;
  FlowRepArc otherSheet = endpoint_completion_arc(
      1, 1, {1.0, 0.0, 0.0}, {0.80, 0.10, 0.10}, 0, 6, true);

  directional::geometry::SurfaceCellTracingOptions tracing;
  tracing.maxTraceLength = 2.0;
  tracing.maxTraceSegments = 16;
  tracing.sourceFaceComponents = {0, 0};
  tracing.sourceFaceSheets = {5, 6};
  const auto sourceAuthority = test_source_authority(
      faces, tracing.sourceFaceComponents, tracing.sourceFaceSheets);
  tracing.sourceAuthority = &sourceAuthority;
  directional::geometry::FlowRepEndpointCompletionOptions completion;
  completion.requireAllEndpointsResolved = true;

  const auto result = directional::geometry::complete_flow_rep_endpoints(
      vertices, faces, field, tracing, {source, otherSheet}, {0, 1},
      completion);

  EXPECT_FALSE(result.is_produced());
  ASSERT_NE(nullptr, result.rejection());
  EXPECT_EQ(result.rejection()->detail, "UnresolvedFlowlineEndpoints");
  ASSERT_NE(nullptr, result.rejection());
  EXPECT_EQ(
      directional::geometry::FlowRepEndpointCompletionFailureKind::
          UnresolvedRequiredEndpoints,
      result.rejection()->kind);
  EXPECT_EQ(result.openEndpointsBefore, 1);
  EXPECT_EQ(result.resolvedEndpoints, 0);
  EXPECT_EQ(result.unresolvedEndpoints, 1);
  ASSERT_EQ(result.diagnostics.size(), 1U);
  EXPECT_EQ(result.diagnostics.front().resolution,
            directional::geometry::FlowRepEndpointResolution::NoNetworkCapture);
  EXPECT_EQ(result.addedArcs, 0);
}

TEST(FlowRepStrandsPhase15,
     FeatureTerminationCapturesRailIntervalInAdjacentFaceChart) {
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0,
      1.0, 1.0, 0.0;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2, 1, 3, 2;

  directional::fields::CrossFieldResult field;
  field.primaryDirections.resize(2, 3);
  field.secondaryDirections.resize(2, 3);
  field.primaryDirections.row(0) << 1.0, 1.0, 0.0;
  field.secondaryDirections.row(0) << -1.0, 1.0, 0.0;
  field.primaryDirections.row(1) << 1.0, 0.0, 0.0;
  field.secondaryDirections.row(1) << 0.0, 1.0, 0.0;
  for (int face = 0; face < 2; ++face) {
    field.primaryDirections.row(face).normalize();
    field.secondaryDirections.row(face).normalize();
  }

  FlowRepArc source = endpoint_completion_arc(
      0, 0, {0.60, 0.20, 0.20}, {0.40, 0.30, 0.30}, 0, 5);
  source.startEmbeddedAnchor = true;
  source.singularitySupport = true;
  FlowRepArc rail = endpoint_completion_arc(
      1, 1, {0.25, 0.0, 0.75}, {0.75, 0.0, 0.25}, 0, 5, true);
  rail.boundaryRail = false;
  rail.hardFeatureRail = true;
  rail.startEmbeddedAnchor = true;
  rail.endEmbeddedAnchor = true;
  rail.start = directional::geometry::surface_cell_tracing_detail::point_position(
      vertices, faces,
      directional::geometry::SurfaceTracePoint{rail.sourceFace,
                                                rail.startBarycentric, std::nullopt});
  rail.end = directional::geometry::surface_cell_tracing_detail::point_position(
      vertices, faces,
      directional::geometry::SurfaceTracePoint{rail.sourceFace,
                                                rail.endBarycentric, std::nullopt});

  directional::geometry::SurfaceCellTracingOptions tracing;
  tracing.maxTraceLength = 2.0;
  tracing.maxTraceSegments = 16;
  tracing.followCompatibleHardFeatureRails = false;
  tracing.hardFeatureEdges.insert(
      test_source_edge_topology(1, 2));
  tracing.sourceFaceComponents = {0, 0};
  tracing.sourceFaceSheets = {5, 5};
  const auto sourceAuthority = test_source_authority(
      faces, tracing.sourceFaceComponents, tracing.sourceFaceSheets);
  tracing.sourceAuthority = &sourceAuthority;
  directional::geometry::FlowRepEndpointCompletionOptions completion;
  completion.requireAllEndpointsResolved = true;

  const auto result = directional::geometry::complete_flow_rep_endpoints(
      vertices, faces, field, tracing, {source, rail}, {0, 1}, completion);

  ASSERT_TRUE(result.is_produced());
  EXPECT_EQ(result.openEndpointsBefore, 1);
  EXPECT_EQ(result.resolvedEndpoints, 1);
  EXPECT_EQ(result.unresolvedEndpoints, 0);
  EXPECT_EQ(result.unresolvedRequiredEndpoints, 0);
  ASSERT_EQ(result.diagnostics.size(), 1U);
  EXPECT_EQ(result.diagnostics.front().termination,
            directional::geometry::TraceTerminationReason::Feature);
  EXPECT_EQ(result.diagnostics.front().resolution,
            directional::geometry::FlowRepEndpointResolution::IntrinsicNode);
  EXPECT_GE(result.addedArcs, 1);
  EXPECT_TRUE(result.product().arcs.back().endEmbeddedAnchor);
}

TEST(FlowRepStrandsPhase15,
     FeatureTerminationNearVertexCapturesIncidentAuthoritativeRail) {
  Eigen::MatrixXd vertices(3, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi faces(1, 3);
  faces << 0, 1, 2;

  constexpr double epsilon = 5.0e-10;
  const Eigen::Vector2d endpoint(0.20, 0.20);
  const Eigen::Vector2d terminal(epsilon, 1.0 - epsilon);
  Eigen::Vector2d direction = terminal - endpoint;
  direction.normalize();

  directional::fields::CrossFieldResult field;
  field.primaryDirections.resize(1, 3);
  field.secondaryDirections.resize(1, 3);
  field.primaryDirections.row(0) << direction.x(), direction.y(), 0.0;
  field.secondaryDirections.row(0) << -direction.y(), direction.x(), 0.0;

  const Eigen::Vector2d start = endpoint - 0.10 * (terminal - endpoint);
  FlowRepArc source = endpoint_completion_arc(
      0, 0, {1.0 - start.x() - start.y(), start.x(), start.y()},
      {0.60, endpoint.x(), endpoint.y()}, 0, 5);
  source.startEmbeddedAnchor = true;
  source.singularitySupport = true;

  // The trace terminates on feature edge (1,2), within the spatial endpoint
  // tolerance of vertex 2. The authoritative retained rail leaves vertex 2
  // through the other incident edge (0,2), so ownership must transfer through
  // the canonical source vertex rather than by matching the terminal edge.
  FlowRepArc rail = endpoint_completion_arc(
      1, 0, {1.0, 0.0, 0.0}, {0.0, 0.0, 1.0}, 0, 5, true);
  rail.boundaryRail = false;
  rail.hardFeatureRail = true;
  rail.startEmbeddedAnchor = true;
  rail.endEmbeddedAnchor = true;

  directional::geometry::SurfaceCellTracingOptions tracing;
  tracing.maxTraceLength = 2.0;
  tracing.maxTraceSegments = 16;
  tracing.followCompatibleHardFeatureRails = false;
  tracing.hardFeatureEdges.insert(
      test_source_edge_topology(1, 2));
  tracing.sourceFaceComponents = {0};
  tracing.sourceFaceSheets = {5};
  const auto sourceAuthority = test_source_authority(
      faces, tracing.sourceFaceComponents, tracing.sourceFaceSheets);
  tracing.sourceAuthority = &sourceAuthority;
  directional::geometry::FlowRepEndpointCompletionOptions completion;
  completion.requireAllEndpointsResolved = true;
  completion.intersectionTolerance = 1.0e-9;

  const auto result = directional::geometry::complete_flow_rep_endpoints(
      vertices, faces, field, tracing, {source, rail}, {0, 1}, completion);

  ASSERT_TRUE(result.is_produced());
  EXPECT_EQ(result.openEndpointsBefore, 1);
  EXPECT_EQ(result.resolvedEndpoints, 1);
  EXPECT_EQ(result.unresolvedEndpoints, 0);
  EXPECT_EQ(result.unresolvedRequiredEndpoints, 0);
  ASSERT_EQ(result.diagnostics.size(), 1U);
  EXPECT_EQ(result.diagnostics.front().termination,
            directional::geometry::TraceTerminationReason::Feature);
  EXPECT_EQ(result.diagnostics.front().resolution,
            directional::geometry::FlowRepEndpointResolution::IntrinsicNode);
  EXPECT_GT(result.diagnostics.front().terminalFeatureRailCandidates, 0);
  EXPECT_GT(result.diagnostics.front().terminalCompatibleFeatureRailCandidates,
            0);
}

TEST(FlowRepStrandsPhase15,
     FeatureTerminationNearVertexRejectsIncidentRailFromAnotherComponent) {
  Eigen::MatrixXd vertices(3, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi faces(1, 3);
  faces << 0, 1, 2;

  constexpr double epsilon = 5.0e-10;
  const Eigen::Vector2d endpoint(0.20, 0.20);
  const Eigen::Vector2d terminal(epsilon, 1.0 - epsilon);
  Eigen::Vector2d direction = terminal - endpoint;
  direction.normalize();

  directional::fields::CrossFieldResult field;
  field.primaryDirections.resize(1, 3);
  field.secondaryDirections.resize(1, 3);
  field.primaryDirections.row(0) << direction.x(), direction.y(), 0.0;
  field.secondaryDirections.row(0) << -direction.y(), direction.x(), 0.0;

  const Eigen::Vector2d start = endpoint - 0.10 * (terminal - endpoint);
  FlowRepArc source = endpoint_completion_arc(
      0, 0, {1.0 - start.x() - start.y(), start.x(), start.y()},
      {0.60, endpoint.x(), endpoint.y()}, 0, 5);
  source.startEmbeddedAnchor = true;
  source.singularitySupport = true;

  FlowRepArc otherComponentRail = endpoint_completion_arc(
      1, 0, {1.0, 0.0, 0.0}, {0.0, 0.0, 1.0}, 1, 5, true);
  otherComponentRail.boundaryRail = false;
  otherComponentRail.hardFeatureRail = true;
  otherComponentRail.startEmbeddedAnchor = true;
  otherComponentRail.endEmbeddedAnchor = true;

  directional::geometry::SurfaceCellTracingOptions tracing;
  tracing.maxTraceLength = 2.0;
  tracing.maxTraceSegments = 16;
  tracing.followCompatibleHardFeatureRails = false;
  tracing.hardFeatureEdges.insert(
      test_source_edge_topology(1, 2));
  tracing.sourceFaceComponents = {0};
  tracing.sourceFaceSheets = {5};
  const auto sourceAuthority = test_source_authority(
      faces, tracing.sourceFaceComponents, tracing.sourceFaceSheets);
  tracing.sourceAuthority = &sourceAuthority;
  directional::geometry::FlowRepEndpointCompletionOptions completion;
  completion.requireAllEndpointsResolved = true;
  completion.intersectionTolerance = 1.0e-9;

  const auto result = directional::geometry::complete_flow_rep_endpoints(
      vertices, faces, field, tracing, {source, otherComponentRail}, {0, 1},
      completion);

  EXPECT_FALSE(result.is_produced());
  ASSERT_NE(nullptr, result.rejection());
  EXPECT_EQ(result.rejection()->detail, "UnresolvedFlowlineEndpoints");
  ASSERT_NE(nullptr, result.rejection());
  EXPECT_EQ(
      directional::geometry::FlowRepEndpointCompletionFailureKind::
          UnresolvedRequiredEndpoints,
      result.rejection()->kind);
  EXPECT_EQ(result.resolvedEndpoints, 0);
  EXPECT_EQ(result.unresolvedEndpoints, 1);
  EXPECT_EQ(result.unresolvedRequiredEndpoints, 1);
  ASSERT_EQ(result.diagnostics.size(), 1U);
  EXPECT_EQ(result.diagnostics.front().termination,
            directional::geometry::TraceTerminationReason::Feature);
  EXPECT_EQ(result.diagnostics.front().resolution,
            directional::geometry::FlowRepEndpointResolution::NoNetworkCapture);
  EXPECT_GT(result.diagnostics.front().terminalFeatureRailCandidates, 0);
  EXPECT_EQ(result.diagnostics.front().terminalCompatibleFeatureRailCandidates,
            0);
}

TEST(FlowRepStrandsPhase15,
     FeatureTerminationAcceptsEitherIncidentLocalSheetOfAuthoritativeRail) {
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0,
      1.0, 1.0, 0.0;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2, 1, 3, 2;

  directional::fields::CrossFieldResult field;
  field.primaryDirections.resize(2, 3);
  field.secondaryDirections.resize(2, 3);
  field.primaryDirections.row(0) << 1.0, 1.0, 0.0;
  field.secondaryDirections.row(0) << -1.0, 1.0, 0.0;
  field.primaryDirections.row(1) << 1.0, 0.0, 0.0;
  field.secondaryDirections.row(1) << 0.0, 1.0, 0.0;
  for (int face = 0; face < 2; ++face) {
    field.primaryDirections.row(face).normalize();
    field.secondaryDirections.row(face).normalize();
  }

  FlowRepArc source = endpoint_completion_arc(
      0, 0, {0.60, 0.20, 0.20}, {0.40, 0.30, 0.30}, 0, 5);
  source.startEmbeddedAnchor = true;
  source.singularitySupport = true;
  FlowRepArc otherSheetRail = endpoint_completion_arc(
      1, 1, {0.25, 0.0, 0.75}, {0.75, 0.0, 0.25}, 0, 6, true);
  otherSheetRail.boundaryRail = false;
  otherSheetRail.hardFeatureRail = true;
  otherSheetRail.startEmbeddedAnchor = true;
  otherSheetRail.endEmbeddedAnchor = true;

  directional::geometry::SurfaceCellTracingOptions tracing;
  tracing.maxTraceLength = 2.0;
  tracing.maxTraceSegments = 16;
  tracing.followCompatibleHardFeatureRails = false;
  tracing.hardFeatureEdges.insert(
      test_source_edge_topology(1, 2));
  tracing.sourceFaceComponents = {0, 0};
  tracing.sourceFaceSheets = {5, 6};
  const auto sourceAuthority = test_source_authority(
      faces, tracing.sourceFaceComponents, tracing.sourceFaceSheets);
  tracing.sourceAuthority = &sourceAuthority;
  directional::geometry::FlowRepEndpointCompletionOptions completion;
  completion.requireAllEndpointsResolved = true;

  const auto result = directional::geometry::complete_flow_rep_endpoints(
      vertices, faces, field, tracing, {source, otherSheetRail}, {0, 1},
      completion);

  ASSERT_TRUE(result.is_produced());
  EXPECT_EQ(result.openEndpointsBefore, 1);
  EXPECT_EQ(result.resolvedEndpoints, 1);
  EXPECT_EQ(result.unresolvedEndpoints, 0);
  EXPECT_EQ(result.unresolvedRequiredEndpoints, 0);
  ASSERT_EQ(result.diagnostics.size(), 1U);
  EXPECT_EQ(result.diagnostics.front().termination,
            directional::geometry::TraceTerminationReason::Feature);
  EXPECT_EQ(result.diagnostics.front().resolution,
            directional::geometry::FlowRepEndpointResolution::IntrinsicNode);
  EXPECT_GE(result.addedArcs, 1);
}

TEST(FlowRepStrandsPhase15,
     FeatureTerminationRejectsAuthoritativeRailFromAnotherComponent) {
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0,
      1.0, 1.0, 0.0;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2, 1, 3, 2;

  directional::fields::CrossFieldResult field;
  field.primaryDirections.resize(2, 3);
  field.secondaryDirections.resize(2, 3);
  field.primaryDirections.row(0) << 1.0, 1.0, 0.0;
  field.secondaryDirections.row(0) << -1.0, 1.0, 0.0;
  field.primaryDirections.row(1) << 1.0, 0.0, 0.0;
  field.secondaryDirections.row(1) << 0.0, 1.0, 0.0;
  for (int face = 0; face < 2; ++face) {
    field.primaryDirections.row(face).normalize();
    field.secondaryDirections.row(face).normalize();
  }

  FlowRepArc source = endpoint_completion_arc(
      0, 0, {0.60, 0.20, 0.20}, {0.40, 0.30, 0.30}, 0, 5);
  source.startEmbeddedAnchor = true;
  source.singularitySupport = true;
  FlowRepArc otherComponentRail = endpoint_completion_arc(
      1, 1, {0.25, 0.0, 0.75}, {0.75, 0.0, 0.25}, 1, 6, true);
  otherComponentRail.boundaryRail = false;
  otherComponentRail.hardFeatureRail = true;
  otherComponentRail.startEmbeddedAnchor = true;
  otherComponentRail.endEmbeddedAnchor = true;

  directional::geometry::SurfaceCellTracingOptions tracing;
  tracing.maxTraceLength = 2.0;
  tracing.maxTraceSegments = 16;
  tracing.followCompatibleHardFeatureRails = false;
  tracing.hardFeatureEdges.insert(
      test_source_edge_topology(1, 2));
  tracing.sourceFaceComponents = {0, 1};
  tracing.sourceFaceSheets = {5, 6};
  const auto sourceAuthority = test_source_authority(
      faces, tracing.sourceFaceComponents, tracing.sourceFaceSheets);
  tracing.sourceAuthority = &sourceAuthority;
  directional::geometry::FlowRepEndpointCompletionOptions completion;
  completion.requireAllEndpointsResolved = true;

  const auto result = directional::geometry::complete_flow_rep_endpoints(
      vertices, faces, field, tracing, {source, otherComponentRail}, {0, 1},
      completion);

  EXPECT_FALSE(result.is_produced());
  ASSERT_NE(nullptr, result.rejection());
  EXPECT_EQ(result.rejection()->detail, "UnresolvedFlowlineEndpoints");
  ASSERT_NE(nullptr, result.rejection());
  EXPECT_EQ(
      directional::geometry::FlowRepEndpointCompletionFailureKind::
          UnresolvedRequiredEndpoints,
      result.rejection()->kind);
  EXPECT_EQ(result.openEndpointsBefore, 1);
  EXPECT_EQ(result.resolvedEndpoints, 0);
  EXPECT_EQ(result.unresolvedEndpoints, 1);
  EXPECT_EQ(result.unresolvedRequiredEndpoints, 1);
  ASSERT_EQ(result.diagnostics.size(), 1U);
  EXPECT_EQ(result.diagnostics.front().termination,
            directional::geometry::TraceTerminationReason::Feature);
  EXPECT_EQ(result.diagnostics.front().resolution,
            directional::geometry::FlowRepEndpointResolution::NoNetworkCapture);
  EXPECT_EQ(result.addedArcs, 0);
}

TEST(FlowRepStrandsPhase15,
     DegenerateEdgeTipReorientsMatchedFamilyAndReachesRetainedNetwork) {
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0,
      1.0, 1.0, 0.0;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2, 1, 3, 2;

  directional::fields::CrossFieldResult field;
  field.primaryDirections.resize(2, 3);
  field.secondaryDirections.resize(2, 3);
  field.primaryDirections.row(0) << 1.0, 0.1, 0.0;
  field.secondaryDirections.row(0) << -0.1, 1.0, 0.0;
  field.primaryDirections.row(1) << 1.0, -1.2, 0.0;
  field.secondaryDirections.row(1) << 1.2, 1.0, 0.0;
  for (int face = 0; face < 2; ++face) {
    field.primaryDirections.row(face).normalize();
    field.secondaryDirections.row(face).normalize();
  }
  directional::fields::CrossFieldEdgeTransition transition;
  transition.sourceVertex0 = 1;
  transition.sourceVertex1 = 2;
  transition.firstFace = 0;
  transition.secondFace = 1;
  transition.matching = 0;
  transition.effort = 0.4;
  field.edgeTransitions.push_back(transition);

  std::vector<FlowRepArc> arcs;
  FlowRepArc required = endpoint_completion_arc(
      0, 0, {0.22, 0.30, 0.48}, {0.0, 0.5, 0.5}, 0, 5);
  required.start =
      directional::geometry::surface_cell_tracing_detail::point_position(
          vertices, faces,
          directional::geometry::SurfaceTracePoint{
              required.sourceFace, required.startBarycentric, std::nullopt});
  required.end =
      directional::geometry::surface_cell_tracing_detail::point_position(
          vertices, faces,
          directional::geometry::SurfaceTracePoint{
              required.sourceFace, required.endBarycentric, std::nullopt});
  required.startEmbeddedAnchor = true;
  required.singularitySupport = true;
  arcs.push_back(required);

  FlowRepArc retained = endpoint_completion_arc(
      1, 1, {0.32, 0.02, 0.66}, {0.22, 0.12, 0.66}, 0, 6, true);
  retained.start =
      directional::geometry::surface_cell_tracing_detail::point_position(
          vertices, faces,
          directional::geometry::SurfaceTracePoint{
              retained.sourceFace, retained.startBarycentric, std::nullopt});
  retained.end =
      directional::geometry::surface_cell_tracing_detail::point_position(
          vertices, faces,
          directional::geometry::SurfaceTracePoint{
              retained.sourceFace, retained.endBarycentric, std::nullopt});
  arcs.push_back(retained);

  directional::geometry::SurfaceCellTracingOptions tracing;
  tracing.maxTraceLength = 2.0;
  tracing.maxTraceSegments = 16;
  tracing.sourceFaceComponents = {0, 0};
  tracing.sourceFaceSheets = {5, 6};
  const auto sourceAuthority = test_source_authority(
      faces, tracing.sourceFaceComponents, tracing.sourceFaceSheets);
  tracing.sourceAuthority = &sourceAuthority;
  directional::geometry::FlowRepEndpointCompletionOptions completion;
  completion.requireAllEndpointsResolved = true;

  const auto result = directional::geometry::complete_flow_rep_endpoints(
      vertices, faces, field, tracing, arcs, {0, 1}, completion);

  ASSERT_TRUE(result.is_produced());
  EXPECT_EQ(result.openEndpointsBefore, 1);
  EXPECT_EQ(result.resolvedEndpoints, 1);
  EXPECT_EQ(result.unresolvedEndpoints, 0);
  ASSERT_EQ(result.addedArcs, 1);
  ASSERT_EQ(result.product().arcs.size(), 3U);
  const FlowRepArc &connector = result.product().arcs.back();
  EXPECT_EQ(connector.sourceFace, 1);
  EXPECT_EQ(connector.family, 0);
  EXPECT_TRUE(connector.singularitySupport);
  EXPECT_TRUE(connector.endEmbeddedAnchor);
  EXPECT_TRUE(directional::geometry::flow_rep_detail::
                  arc_has_complete_provenance(connector));
}

TEST(FlowRepStrandsPhase15,
     OpenHardFeatureEndpointsExtendWithoutRemovingAuthoritativeRail) {
  Eigen::MatrixXd vertices(3, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi faces(1, 3);
  faces << 0, 1, 2;

  std::vector<FlowRepArc> arcs;
  auto feature = endpoint_completion_arc(
      0, 0, {0.60, 0.25, 0.15}, {0.40, 0.45, 0.15}, 3, 5, true);
  feature.boundaryRail = false;
  feature.hardFeatureRail = true;
  feature.family = -1;
  arcs.push_back(feature);
  arcs.push_back(endpoint_completion_arc(
      1, 0, {0.85, 0.10, 0.05}, {0.50, 0.10, 0.40}, 3, 5, true));
  arcs.push_back(endpoint_completion_arc(
      2, 0, {0.20, 0.75, 0.05}, {0.05, 0.75, 0.20}, 3, 5, true));

  directional::geometry::SurfaceCellTracingOptions tracing;
  tracing.maxTraceLength = 2.0;
  tracing.maxTraceSegments = 16;
  tracing.sourceFaceComponents = {3};
  tracing.sourceFaceSheets = {5};
  const auto sourceAuthority = test_source_authority(
      faces, tracing.sourceFaceComponents, tracing.sourceFaceSheets);
  tracing.sourceAuthority = &sourceAuthority;
  directional::geometry::FlowRepEndpointCompletionOptions completion;
  completion.requireAllEndpointsResolved = true;
  const auto result = directional::geometry::complete_flow_rep_endpoints(
      vertices, faces, constant_cross_field(1), tracing, arcs, {0, 1, 2},
      completion);

  ASSERT_TRUE(result.is_produced());
  EXPECT_EQ(result.openEndpointsBefore, 2);
  EXPECT_EQ(result.resolvedEndpoints, 2);
  EXPECT_EQ(result.unresolvedEndpoints, 0);
  EXPECT_GE(result.addedArcs, 2);
  ASSERT_LT(0, static_cast<int>(result.product().retainedArcIds.size()));
  EXPECT_EQ(result.product().retainedArcIds.front(), 0);
  EXPECT_TRUE(result.product().arcs.front().mandatoryRail);
  EXPECT_TRUE(result.product().arcs.front().hardFeatureRail);
  EXPECT_EQ(result.product().arcs.front().railId, feature.railId);
  for (std::size_t index = arcs.size(); index < result.product().arcs.size(); ++index) {
    EXPECT_TRUE(result.product().arcs[index].layoutSupport);
    EXPECT_FALSE(result.product().arcs[index].mandatoryRail);
    EXPECT_FALSE(result.product().arcs[index].singularitySupport);
    EXPECT_EQ(result.product().arcs[index].family, 0);
  }
}

TEST(FlowRepStrandsPhase15,
     EndpointCompletionDoesNotCaptureCoincidentOtherSheet) {
  Eigen::MatrixXd vertices(6, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0,
      0.0, 0.0, 1.0e-6, 1.0, 0.0, 1.0e-6, 0.0, 1.0, 1.0e-6;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2, 3, 4, 5;

  std::vector<FlowRepArc> arcs;
  arcs.push_back(endpoint_completion_arc(
      0, 0, {0.60, 0.25, 0.15}, {0.40, 0.45, 0.15}, 3, 5));
  arcs.push_back(endpoint_completion_arc(
      1, 1, {0.85, 0.10, 0.05}, {0.50, 0.10, 0.40}, 4, 6, true));
  arcs.push_back(endpoint_completion_arc(
      2, 1, {0.20, 0.75, 0.05}, {0.05, 0.75, 0.20}, 4, 6, true));

  directional::geometry::SurfaceCellTracingOptions tracing;
  tracing.maxTraceLength = 2.0;
  tracing.maxTraceSegments = 16;
  tracing.sourceFaceComponents = {3, 4};
  tracing.sourceFaceSheets = {5, 6};
  const auto sourceAuthority = test_source_authority(
      faces, tracing.sourceFaceComponents, tracing.sourceFaceSheets);
  tracing.sourceAuthority = &sourceAuthority;
  directional::geometry::FlowRepEndpointCompletionOptions completion;
  completion.requireAllEndpointsResolved = true;
  const auto result = directional::geometry::complete_flow_rep_endpoints(
      vertices, faces, constant_cross_field(2), tracing, arcs, {0, 1, 2},
      completion);

  EXPECT_FALSE(result.is_produced());
  ASSERT_NE(nullptr, result.rejection());
  EXPECT_EQ(result.rejection()->detail, "UnresolvedFlowlineEndpoints");
  ASSERT_NE(nullptr, result.rejection());
  EXPECT_EQ(
      directional::geometry::FlowRepEndpointCompletionFailureKind::
          UnresolvedRequiredEndpoints,
      result.rejection()->kind);
  EXPECT_EQ(result.openEndpointsBefore, 2);
  EXPECT_EQ(result.resolvedEndpoints, 0);
  EXPECT_EQ(result.unresolvedEndpoints, 2);
  EXPECT_EQ(result.addedArcs, 0);
  EXPECT_EQ(nullptr, result.produced_product());
}

TEST(FlowRepStrandsPhase15,
     RailTruncatedGenericSupportDoesNotInheritLaterTerminalAnchor) {
  // Preserve face 0 and its support geometry on a DCEL-valid two-face disk.
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0,
              1.0, 0.0, 0.0,
              0.0, 1.0, 0.0,
             -1.0, 0.0, 0.0;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2,
           0, 2, 3;

  directional::geometry::SurfaceCellNetwork network;
  attach_source_authority(network, vertices, faces, {3, 3}, {5, 5});

  directional::geometry::SurfaceCellRail rail(directional::tests::test_hard_rail_id(7));
  rail.kind = directional::geometry::SurfaceCellRailKind::HardFeature;
  rail.curveId = 11;
  rail.component = 3;
  directional::geometry::SurfaceCellRailSample railStart;
  railStart.sourceFace = 0;
  railStart.sourceEdge = 0;
  railStart.railParameter = 0.0;
  railStart.barycentric << 0.0, 0.5, 0.5;
  railStart.position = 0.5 * (vertices.row(1) + vertices.row(2));
  directional::geometry::SurfaceCellRailSample railEnd = railStart;
  railEnd.railParameter = 1.0;
  railEnd.barycentric << 0.0, 1.0, 0.0;
  railEnd.position = vertices.row(1);
  rail.samples = {railStart, railEnd};
  network.authoritativeRails.push_back(rail);

  directional::geometry::SurfaceTraceSeed seed;
  seed.id = 0;
  seed.hardRailId = rail.id;
  seed.provenance = directional::geometry::SurfaceSeedProvenance::Boundary;
  seed.point.face = 0;
  seed.point.barycentric << 1.0, 0.0, 0.0;
  network.seeds.push_back(seed);
  network.traces.resize(4);
  directional::geometry::SurfaceTraceResult &trace = network.traces.front();
  trace.termination = directional::geometry::TraceTerminationReason::Boundary;
  directional::geometry::SurfaceTraceSegment prefix;
  prefix.face = 0;
  prefix.startBarycentric << 1.0, 0.0, 0.0;
  prefix.endBarycentric = railStart.barycentric;
  prefix.family = 0;
  prefix.sign = 1;
  directional::geometry::SurfaceTraceSegment railSuffix;
  railSuffix.face = 0;
  railSuffix.startBarycentric = railStart.barycentric;
  railSuffix.endBarycentric = railEnd.barycentric;
  railSuffix.family = 0;
  railSuffix.sign = 1;
  railSuffix.railId = rail.id;
  railSuffix.curveId = rail.curveId;
  railSuffix.railT0 = 0.0;
  railSuffix.railT1 = 1.0;
  trace.segments = {prefix, railSuffix};

  const auto arcs = directional::geometry::build_flow_rep_arcs_from_network(
      vertices, faces, network);

  ASSERT_EQ(arcs.size(), 2U);
  const FlowRepArc &railArc = arcs[0];
  const FlowRepArc &support = arcs[1];
  EXPECT_TRUE(railArc.mandatoryRail);
  EXPECT_TRUE(railArc.hardFeatureRail);
  EXPECT_TRUE(support.layoutSupport);
  EXPECT_FALSE(support.singularitySupport);
  EXPECT_TRUE(support.startEmbeddedAnchor);
  EXPECT_FALSE(support.endEmbeddedAnchor);
  EXPECT_EQ(support.supportSegment, 0);
  EXPECT_EQ(directional::geometry::flow_rep_detail::embedded_endpoint_key(
                support, false),
            directional::geometry::flow_rep_detail::embedded_endpoint_key(
                railArc, true));
}

TEST(FlowRepStrandsPhase15,
     RailTruncatedSingularitySupportDoesNotInheritLaterTerminalAnchor) {
  // Preserve the original face-0 rail and singularity coordinates on a
  // consistently oriented two-face disk. The source-authority helper creates
  // a real TriMesh and A3 atlas, which must have DCEL-valid provenance.
  Eigen::MatrixXd vertices(4, 3);
  vertices << 0.0, 0.0, 0.0,
              1.0, 0.0, 0.0,
              0.0, 1.0, 0.0,
             -1.0, 0.0, 0.0;
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2,
           0, 2, 3;

  directional::geometry::SurfaceCellNetwork network;
  attach_source_authority(network, vertices, faces, {3, 3}, {5, 5});

  directional::geometry::SurfaceCellRail rail(directional::tests::test_hard_rail_id(7));
  rail.kind = directional::geometry::SurfaceCellRailKind::HardFeature;
  rail.curveId = 11;
  rail.component = 3;
  directional::geometry::SurfaceCellRailSample railStart;
  railStart.sourceFace = 0;
  railStart.sourceEdge = 0;
  railStart.railParameter = 0.0;
  railStart.barycentric << 0.0, 0.5, 0.5;
  railStart.position = 0.5 * (vertices.row(1) + vertices.row(2));
  directional::geometry::SurfaceCellRailSample railEnd = railStart;
  railEnd.railParameter = 1.0;
  railEnd.barycentric << 0.0, 1.0, 0.0;
  railEnd.position = vertices.row(1);
  rail.samples = {railStart, railEnd};
  network.authoritativeRails.push_back(rail);

  directional::geometry::SurfaceSingularitySeparatrix separatrix;
  separatrix.sourceVertex = 0;
  separatrix.singularityIndexNumerator = 1;
  separatrix.expectedValence = 3;
  separatrix.branch = 0;
  separatrix.initialFace = 0;
  separatrix.family = 0;
  separatrix.sign = 1;
  separatrix.trace.termination =
      directional::geometry::TraceTerminationReason::Feature;
  directional::geometry::SurfaceTraceSegment prefix;
  prefix.face = 0;
  prefix.startBarycentric << 1.0, 0.0, 0.0;
  prefix.endBarycentric = railStart.barycentric;
  prefix.family = 0;
  prefix.sign = 1;
  directional::geometry::SurfaceTraceSegment railSuffix;
  railSuffix.face = 0;
  railSuffix.startBarycentric = railStart.barycentric;
  railSuffix.endBarycentric = railEnd.barycentric;
  railSuffix.family = 0;
  railSuffix.sign = 1;
  railSuffix.railId = rail.id;
  railSuffix.curveId = rail.curveId;
  railSuffix.railT0 = 0.0;
  railSuffix.railT1 = 1.0;
  separatrix.trace.segments = {prefix, railSuffix};
  network.singularSeparatrices.push_back(separatrix);

  const auto arcs = directional::geometry::build_flow_rep_arcs_from_network(
      vertices, faces, network);

  ASSERT_EQ(arcs.size(), 2U);
  const FlowRepArc &railArc = arcs[0];
  const FlowRepArc &support = arcs[1];
  EXPECT_TRUE(railArc.mandatoryRail);
  EXPECT_TRUE(railArc.hardFeatureRail);
  EXPECT_TRUE(support.layoutSupport);
  EXPECT_TRUE(support.singularitySupport);
  EXPECT_TRUE(support.startEmbeddedAnchor);
  EXPECT_FALSE(support.endEmbeddedAnchor);
  EXPECT_EQ(support.supportSegment, 0);
  EXPECT_EQ(directional::geometry::flow_rep_detail::embedded_endpoint_key(
                support, false),
            directional::geometry::flow_rep_detail::embedded_endpoint_key(
                railArc, true));
}

TEST(FlowRepStrandsPhase15,
     IntraRingRailPrefixUsesCanonicalSingularitySpokeInsteadOfMicroLoop) {
  TetrahedralSingularityFixture fixture =
      tetrahedral_singularity_fixture();

  directional::geometry::SurfaceCellRail rail(directional::tests::test_hard_rail_id(7));
  rail.kind = directional::geometry::SurfaceCellRailKind::HardFeature;
  rail.curveId = 11;
  rail.component = 0;
  directional::geometry::SurfaceCellRailSample railStart;
  railStart.sourceFace = 0;
  railStart.sourceEdge = 2;
  railStart.railParameter = 0.0;
  railStart.barycentric << 1.0, 0.0, 0.0;
  railStart.position = fixture.vertices.row(0);
  directional::geometry::SurfaceCellRailSample railEnd = railStart;
  railEnd.railParameter = 1.0;
  railEnd.barycentric << 0.0, 1.0, 0.0;
  railEnd.position = fixture.vertices.row(1);
  rail.samples = {railStart, railEnd};
  fixture.network.authoritativeRails.push_back(rail);

  auto &trace = fixture.network.singularSeparatrices.front().trace;
  directional::geometry::SurfaceTraceSegment prefix;
  prefix.face = 0;
  prefix.startBarycentric << 1.0, 0.0, 0.0;
  prefix.endBarycentric << 1.0 - 1.0e-6, 1.0e-6, 0.0;
  prefix.family = 0;
  prefix.sign = 1;
  directional::geometry::SurfaceTraceSegment suffix;
  suffix.face = 0;
  suffix.startBarycentric = prefix.endBarycentric;
  suffix.endBarycentric = railEnd.barycentric;
  suffix.family = 0;
  suffix.sign = 1;
  suffix.railId = rail.id;
  suffix.curveId = rail.curveId;
  suffix.railT0 = 1.0e-6;
  suffix.railT1 = 1.0;
  trace.segments = {prefix, suffix};
  trace.termination =
      directional::geometry::TraceTerminationReason::Feature;

  const auto input = directional::geometry::build_flow_rep_selection_input(
      fixture.vertices, fixture.faces, fixture.targetSize, fixture.network,
      0.5);

  std::vector<const FlowRepArc *> branchArcs;
  for (const FlowRepArc &arc : input.arcs) {
    if (arc.singularitySupport && arc.family >= 0 &&
        arc.supportTraceId == 0) {
      branchArcs.push_back(&arc);
    }
  }
  ASSERT_EQ(branchArcs.size(), 2U);
  const FlowRepArc *inactivePrefix = nullptr;
  const FlowRepArc *canonicalSpoke = nullptr;
  for (const FlowRepArc *arc : branchArcs) {
    if (arc->initiallyActive) {
      canonicalSpoke = arc;
    } else {
      inactivePrefix = arc;
    }
  }
  ASSERT_NE(inactivePrefix, nullptr);
  ASSERT_NE(canonicalSpoke, nullptr);
  EXPECT_LT((inactivePrefix->end - inactivePrefix->start).norm(), 1.0e-4);
  EXPECT_GT((canonicalSpoke->end - canonicalSpoke->start).norm(), 1.0e-3);
  EXPECT_TRUE(canonicalSpoke->startEmbeddedAnchor);
  EXPECT_TRUE(canonicalSpoke->endEmbeddedAnchor);
  EXPECT_TRUE(canonicalSpoke->startBarycentric.isApprox(
      Eigen::RowVector3d(1.0, 0.0, 0.0), 0.0));

  std::vector<FlowRepArc> active;
  for (const FlowRepArc &arc : input.arcs) {
    if (arc.initiallyActive) {
      active.push_back(arc);
    }
  }
  directional::geometry::SurfaceArrangementOptions options;
  options.insertBoundaryRails = false;
  const auto complex = directional::geometry::build_surface_cell_complex(
      fixture.vertices, fixture.faces, arrangement_arcs(active), options);

  int center = -1;
  for (const auto &node : complex.nodes) {
    if (node_is_source_vertex(node, fixture.faces, 0)) {
      center = node.id;
      break;
    }
  }
  ASSERT_GE(center, 0);
  int radialEdges = 0;
  for (const auto &halfedge : complex.halfedges) {
    if (halfedge.twin >= 0 && halfedge.id < halfedge.twin &&
        halfedge.singularitySupport &&
        (halfedge.from == center || halfedge.to == center)) {
      ++radialEdges;
    }
  }
  EXPECT_EQ(radialEdges, 3);
  for (const auto &cell : complex.cells) {
    bool touchesCenter = false;
    for (const int halfedgeId : cell.halfedges) {
      const auto &halfedge =
          complex.halfedges[static_cast<std::size_t>(halfedgeId)];
      touchesCenter = touchesCenter || halfedge.from == center ||
                      halfedge.to == center;
    }
    if (!cell.boundaryCycle && touchesCenter) {
      EXPECT_TRUE(cell.disk);
      EXPECT_EQ(cell.eulerCharacteristic, 1);
    }
  }
}

TEST(FlowRepStrandsPhase15,
     PreRingReturnRerootsRetainedSingularityContinuation) {
  TetrahedralSingularityFixture fixture =
      tetrahedral_singularity_fixture();

  auto &trace = fixture.network.singularSeparatrices.front().trace;
  directional::geometry::SurfaceTraceSegment outbound;
  outbound.face = 0;
  outbound.startBarycentric << 1.0, 0.0, 0.0;
  outbound.endBarycentric << 1.0 - 3.0e-6, 2.4e-6, 6.0e-7;
  outbound.family = 0;
  outbound.sign = 1;

  directional::geometry::SurfaceTraceSegment returning = outbound;
  returning.startBarycentric = outbound.endBarycentric;
  returning.endBarycentric << 1.0 - 2.0e-7, 1.6e-7, 4.0e-8;

  directional::geometry::SurfaceTraceSegment continuation = outbound;
  continuation.startBarycentric = returning.endBarycentric;
  continuation.endBarycentric << 0.20, 0.40, 0.40;

  trace.segments = {outbound, returning, continuation};
  trace.termination = directional::geometry::TraceTerminationReason::Budget;
  trace.length = 0.0;
  for (const auto &segment : trace.segments) {
    const auto start =
        directional::geometry::surface_cell_tracing_detail::point_position(
            fixture.vertices, fixture.faces,
            directional::geometry::SurfaceTracePoint{
                segment.face, segment.startBarycentric, std::nullopt});
    const auto end =
        directional::geometry::surface_cell_tracing_detail::point_position(
            fixture.vertices, fixture.faces,
            directional::geometry::SurfaceTracePoint{
                segment.face, segment.endBarycentric, std::nullopt});
    trace.length += (end - start).norm();
  }

  const auto input = directional::geometry::build_flow_rep_selection_input(
      fixture.vertices, fixture.faces, fixture.targetSize, fixture.network,
      0.5);

  std::vector<const FlowRepArc *> branchArcs;
  for (const FlowRepArc &arc : input.arcs) {
    if (arc.singularitySupport && arc.family >= 0 &&
        arc.supportTraceId == 0) {
      branchArcs.push_back(&arc);
    }
  }
  ASSERT_EQ(branchArcs.size(), 3U);
  std::sort(branchArcs.begin(), branchArcs.end(),
            [](const FlowRepArc *first, const FlowRepArc *second) {
              return first->supportSegment < second->supportSegment;
            });
  EXPECT_FALSE(branchArcs[0]->initiallyActive);
  EXPECT_FALSE(branchArcs[1]->initiallyActive);
  ASSERT_TRUE(branchArcs[2]->initiallyActive);
  EXPECT_EQ(branchArcs[2]->supportSegment, 2);
  EXPECT_TRUE(branchArcs[2]->startEmbeddedAnchor);
  EXPECT_TRUE(branchArcs[2]->start.isApprox(fixture.vertices.row(0), 0.0));
  EXPECT_TRUE(branchArcs[2]->startBarycentric.isApprox(
      Eigen::RowVector3d(1.0, 0.0, 0.0), 0.0));
  EXPECT_TRUE(branchArcs[2]->endBarycentric.isApprox(
      continuation.endBarycentric, 0.0));

  std::vector<FlowRepArc> active;
  for (const FlowRepArc &arc : input.arcs) {
    if (arc.initiallyActive) {
      active.push_back(arc);
    }
  }
  directional::geometry::SurfaceArrangementOptions options;
  options.insertBoundaryRails = false;
  const auto complex = directional::geometry::build_surface_cell_complex(
      fixture.vertices, fixture.faces, arrangement_arcs(active), options);

  int center = -1;
  for (const auto &node : complex.nodes) {
    if (node_is_source_vertex(node, fixture.faces, 0)) {
      ASSERT_EQ(center, -1);
      center = node.id;
    }
  }
  ASSERT_GE(center, 0);

  int radialEdges = 0;
  for (const auto &halfedge : complex.halfedges) {
    if (halfedge.twin >= 0 && halfedge.id < halfedge.twin &&
        halfedge.singularitySupport &&
        (halfedge.from == center || halfedge.to == center)) {
      ++radialEdges;
    }
  }
  EXPECT_EQ(radialEdges, 3);

  for (const auto &cell : complex.cells) {
    bool touchesCenter = false;
    for (std::size_t index = 0; index < cell.halfedges.size(); ++index) {
      const int halfedgeId = cell.halfedges[index];
      const auto &halfedge =
          complex.halfedges[static_cast<std::size_t>(halfedgeId)];
      touchesCenter = touchesCenter || halfedge.from == center ||
                      halfedge.to == center;
      if (!cell.boundaryCycle && !cell.halfedges.empty()) {
        const int nextId =
            cell.halfedges[(index + 1) % cell.halfedges.size()];
        EXPECT_NE(halfedge.twin, nextId);
      }
    }
    if (!cell.boundaryCycle && touchesCenter) {
      EXPECT_TRUE(cell.disk);
      EXPECT_EQ(cell.eulerCharacteristic, 1);
    }
  }
}

TEST(FlowRepStrandsPhase15,
     IndexAwareSingularitySeparatrixBecomesEmbeddedLayoutSupport) {
  Eigen::MatrixXd vertices(3, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi faces(1, 3);
  faces << 0, 1, 2;
  directional::geometry::SurfaceCellNetwork network;
  attach_source_authority(network, vertices, faces, {3}, {5});
  directional::geometry::SurfaceTraceSeed seed;
  seed.id = 0;
  seed.sourceId = 0;
  seed.provenance = directional::geometry::SurfaceSeedProvenance::Singularity;
  seed.point.face = 0;
  seed.point.barycentric << 1.0, 0.0, 0.0;
  network.seeds.push_back(seed);
  network.traces.resize(4);
  directional::geometry::SurfaceSingularitySeparatrix separatrix;
  separatrix.sourceVertex = 0;
  separatrix.singularityIndexNumerator = -1;
  separatrix.expectedValence = 5;
  separatrix.branch = 0;
  separatrix.initialFace = 0;
  separatrix.family = 0;
  separatrix.sign = 1;
  separatrix.trace.termination =
      directional::geometry::TraceTerminationReason::Budget;
  directional::geometry::SurfaceTraceSegment segment;
  segment.face = 0;
  segment.startBarycentric << 1.0, 0.0, 0.0;
  segment.endBarycentric << 0.5, 0.5, 0.0;
  segment.family = 0;
  segment.sign = 1;
  separatrix.trace.segments.push_back(segment);
  separatrix.trace.length = 0.5;
  network.singularSeparatrices.push_back(separatrix);

  const auto arcs = directional::geometry::build_flow_rep_arcs_from_network(
      vertices, faces, network);

  ASSERT_EQ(arcs.size(), 1U);
  EXPECT_TRUE(arcs.front().layoutSupport);
  EXPECT_TRUE(arcs.front().singularitySupport);
  EXPECT_TRUE(arcs.front().startEmbeddedAnchor);
  EXPECT_FALSE(arcs.front().endEmbeddedAnchor);
  EXPECT_FALSE(arcs.front().mandatoryRail);
  EXPECT_EQ(arcs.front().supportSeedId, 0);
  EXPECT_EQ(arcs.front().sourceFace, 0);
  ASSERT_TRUE(arcs.front().sourceTopologyRegion.has_value());
  ASSERT_TRUE(arcs.front().sourceIsolationSheet.has_value());
  EXPECT_EQ(*arcs.front().sourceTopologyRegion, test_topology_region_id(3));
  EXPECT_EQ(*arcs.front().sourceIsolationSheet, test_isolation_sheet_id(5));
  EXPECT_NEAR((arcs.front().start - vertices.row(0)).norm(), 0.0, 1.0e-12);
}

TEST(FlowRepStrandsPhase15,
     NonemptyDegenerateSingularitySeparatrixRemainsCompletionObligation) {
  Eigen::MatrixXd vertices(3, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi faces(1, 3);
  faces << 0, 1, 2;

  directional::geometry::SurfaceCellNetwork network;
  attach_source_authority(network, vertices, faces, {3}, {5});

  directional::geometry::SurfaceSingularitySeparatrix separatrix;
  separatrix.sourceVertex = 0;
  separatrix.singularityIndexNumerator = 1;
  separatrix.expectedValence = 3;
  separatrix.branch = 0;
  separatrix.initialFace = 0;
  separatrix.family = 0;
  separatrix.sign = 1;
  separatrix.trace.termination =
      directional::geometry::TraceTerminationReason::Degenerate;

  directional::geometry::SurfaceTraceSegment segment;
  segment.face = 0;
  segment.startBarycentric << 1.0, 0.0, 0.0;
  segment.endBarycentric << 0.25, 0.50, 0.25;
  segment.family = 0;
  segment.sign = 1;
  separatrix.trace.segments.push_back(segment);
  separatrix.trace.length =
      (directional::geometry::surface_cell_tracing_detail::point_position(
           vertices, faces,
           directional::geometry::SurfaceTracePoint{
               0, segment.endBarycentric, std::nullopt}) -
       vertices.row(0))
          .norm();
  network.singularSeparatrices.push_back(separatrix);

  const auto arcs = directional::geometry::build_flow_rep_arcs_from_network(
      vertices, faces, network);

  ASSERT_EQ(arcs.size(), 1U);
  EXPECT_TRUE(arcs.front().layoutSupport);
  EXPECT_TRUE(arcs.front().singularitySupport);
  EXPECT_TRUE(arcs.front().startEmbeddedAnchor);
  EXPECT_FALSE(arcs.front().endEmbeddedAnchor);
  EXPECT_EQ(arcs.front().supportSeedId, 0);
  EXPECT_EQ(arcs.front().sourceFace, 0);
  ASSERT_TRUE(arcs.front().sourceTopologyRegion.has_value());
  ASSERT_TRUE(arcs.front().sourceIsolationSheet.has_value());
  EXPECT_EQ(*arcs.front().sourceTopologyRegion, test_topology_region_id(3));
  EXPECT_EQ(*arcs.front().sourceIsolationSheet, test_isolation_sheet_id(5));
}

TEST(FlowRepStrandsPhase15,
     InvalidSingularitySeparatrixMetadataStillFailsClosed) {
  Eigen::MatrixXd vertices(3, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi faces(1, 3);
  faces << 0, 1, 2;

  directional::geometry::SurfaceSingularitySeparatrix separatrix;
  separatrix.sourceVertex = 0;
  separatrix.singularityIndexNumerator = 1;
  separatrix.expectedValence = 3;
  separatrix.branch = 0;
  separatrix.initialFace = 0;
  separatrix.family = 0;
  separatrix.sign = 1;
  directional::geometry::SurfaceTraceSegment segment;
  segment.face = 0;
  segment.startBarycentric << 1.0, 0.0, 0.0;
  segment.endBarycentric << 0.25, 0.50, 0.25;
  segment.family = 0;
  segment.sign = 1;
  separatrix.trace.segments.push_back(segment);

  for (const auto termination :
       {directional::geometry::TraceTerminationReason::FieldMetadata,
        directional::geometry::TraceTerminationReason::SourceSheet}) {
    directional::geometry::SurfaceCellNetwork network;
    attach_source_authority(network, vertices, faces, {3}, {5});
    separatrix.trace.termination = termination;
    network.singularSeparatrices = {separatrix};

    const auto arcs = directional::geometry::build_flow_rep_arcs_from_network(
        vertices, faces, network);
    EXPECT_TRUE(arcs.empty());
  }
}

TEST(FlowRepStrandsPhase15,
     SingularityTransitionRingIsIntrinsicClosedAndDeterministic) {
  const TetrahedralSingularityFixture fixture =
      tetrahedral_singularity_fixture();

  const auto first = directional::geometry::build_flow_rep_selection_input(
      fixture.vertices, fixture.faces, fixture.targetSize, fixture.network,
      0.5);
  const auto second = directional::geometry::build_flow_rep_selection_input(
      fixture.vertices, fixture.faces, fixture.targetSize, fixture.network,
      0.5);

  ASSERT_EQ(first.arcs.size(), 6U);
  ASSERT_EQ(first.arcs.size(), second.arcs.size());
  std::vector<int> ringArcIds;
  std::map<std::uint64_t, int> ringEndpointDegree;
  int ringTraceId = -1;
  for (std::size_t index = 0; index < first.arcs.size(); ++index) {
    const FlowRepArc &arc = first.arcs[index];
    const FlowRepArc &repeat = second.arcs[index];
    EXPECT_EQ(arc.id, repeat.id);
    EXPECT_EQ(arc.sourceFace, repeat.sourceFace);
    EXPECT_EQ(arc.supportTraceId, repeat.supportTraceId);
    EXPECT_EQ(arc.supportSegment, repeat.supportSegment);
    EXPECT_TRUE(arc.startBarycentric.isApprox(repeat.startBarycentric, 0.0));
    EXPECT_TRUE(arc.endBarycentric.isApprox(repeat.endBarycentric, 0.0));
    if (!arc.singularitySupport || arc.family >= 0) {
      continue;
    }
    ringArcIds.push_back(arc.id);
    ringTraceId = ringTraceId < 0 ? arc.supportTraceId : ringTraceId;
    EXPECT_EQ(arc.supportTraceId, ringTraceId);
    EXPECT_EQ(arc.sameStrandHint, ringTraceId);
    EXPECT_EQ(arc.supportSeedId, 0);
    EXPECT_TRUE(arc.layoutSupport);
    EXPECT_FALSE(arc.mandatoryRail);
    EXPECT_TRUE(arc.startEmbeddedAnchor);
    EXPECT_TRUE(arc.endEmbeddedAnchor);
    EXPECT_TRUE(directional::geometry::flow_rep_detail::
                    arc_has_complete_provenance(arc));
    ++ringEndpointDegree[directional::geometry::flow_rep_detail::point_key(
        arc.start)];
    ++ringEndpointDegree[directional::geometry::flow_rep_detail::point_key(
        arc.end)];
  }
  ASSERT_EQ(ringArcIds.size(), 3U);
  ASSERT_EQ(ringEndpointDegree.size(), 3U);
  for (const auto &[endpoint, degree] : ringEndpointDegree) {
    (void)endpoint;
    EXPECT_EQ(degree, 2);
  }

  const FlowRepSparseNetwork selected =
      directional::geometry::select_sparse_flow_rep_network(
          first.arcs, first.coverageSamples, first.cycles);
  ASSERT_TRUE(selected.selectionSucceeded);
  const std::set<int> retained(selected.retainedArcIds.begin(),
                               selected.retainedArcIds.end());
  for (const int arcId : ringArcIds) {
    EXPECT_EQ(retained.count(arcId), 1U);
  }
}

TEST(FlowRepStrandsPhase15,
     SingularityTransitionRingMakesRadialSectorsNonBridgingDisks) {
  const TetrahedralSingularityFixture fixture =
      tetrahedral_singularity_fixture();
  const auto input = directional::geometry::build_flow_rep_selection_input(
      fixture.vertices, fixture.faces, fixture.targetSize, fixture.network,
      0.5);
  directional::geometry::SurfaceArrangementOptions options;
  options.insertBoundaryRails = false;
  const auto complex = directional::geometry::build_surface_cell_complex(
      fixture.vertices, fixture.faces, arrangement_arcs(input.arcs), options);

  int center = -1;
  for (const auto &node : complex.nodes) {
    if (node_is_source_vertex(node, fixture.faces, 0)) {
      ASSERT_EQ(center, -1);
      center = node.id;
    }
  }
  ASSERT_GE(center, 0);

  std::vector<std::vector<std::pair<int, int>>> adjacency(
      complex.nodes.size());
  for (const auto &halfedge : complex.halfedges) {
    if (halfedge.twin < 0 || halfedge.id > halfedge.twin) {
      continue;
    }
    adjacency[static_cast<std::size_t>(halfedge.from)].push_back(
        {halfedge.to, halfedge.id});
    adjacency[static_cast<std::size_t>(halfedge.to)].push_back(
        {halfedge.from, halfedge.id});
  }

  int radialEdges = 0;
  for (const auto &halfedge : complex.halfedges) {
    if (halfedge.twin < 0 || halfedge.id > halfedge.twin ||
        !halfedge.singularitySupport ||
        (halfedge.from != center && halfedge.to != center)) {
      continue;
    }
    ++radialEdges;
    const int destination =
        halfedge.from == center ? halfedge.to : halfedge.from;
    std::vector<unsigned char> visited(complex.nodes.size(), 0);
    std::queue<int> queue;
    visited[static_cast<std::size_t>(center)] = 1;
    queue.push(center);
    while (!queue.empty()) {
      const int node = queue.front();
      queue.pop();
      for (const auto &[next, edgeId] :
           adjacency[static_cast<std::size_t>(node)]) {
        if (edgeId == halfedge.id ||
            visited[static_cast<std::size_t>(next)] != 0) {
          continue;
        }
        visited[static_cast<std::size_t>(next)] = 1;
        queue.push(next);
      }
    }
    EXPECT_NE(visited[static_cast<std::size_t>(destination)], 0)
        << "radial singularity support must be part of a local cycle";
  }
  EXPECT_EQ(radialEdges, 3);

  int centerCells = 0;
  for (const auto &cell : complex.cells) {
    bool touchesCenter = false;
    for (const int halfedgeId : cell.halfedges) {
      const auto &halfedge =
          complex.halfedges[static_cast<std::size_t>(halfedgeId)];
      touchesCenter = touchesCenter || halfedge.from == center ||
                      halfedge.to == center;
    }
    if (!cell.boundaryCycle && touchesCenter) {
      ++centerCells;
      EXPECT_TRUE(cell.disk);
      EXPECT_EQ(cell.boundaryComponentCount, 1);
      EXPECT_EQ(cell.eulerCharacteristic, 1);
    }
  }
  EXPECT_EQ(centerCells, 3);
}


TEST(FlowRepStrandsPhase15,
     IntrinsicEndpointKeyMatchesSharedSourceEdgeAcrossFaceCharts) {
  Eigen::MatrixXi faces(2, 3);
  faces << 0, 1, 2,
           1, 0, 3;

  FlowRepArc first;
  first.sourceFace = 0;
  first.sourceTopologyRegion = test_topology_region_id(7);
  first.startBarycentric << 0.25, 0.75, 0.0;
  first.endBarycentric << 0.10, 0.90, 0.0;

  FlowRepArc second;
  second.sourceFace = 1;
  second.sourceTopologyRegion = test_topology_region_id(7);
  second.startBarycentric << 0.75, 0.25, 0.0;
  second.endBarycentric << 0.90, 0.10, 0.0;

  directional::geometry::flow_rep_detail::assign_intrinsic_endpoint_keys(
      first, faces);
  directional::geometry::flow_rep_detail::assign_intrinsic_endpoint_keys(
      second, faces);

  ASSERT_TRUE(first.startIntrinsicEndpointKeyValid);
  ASSERT_TRUE(second.startIntrinsicEndpointKeyValid);
  EXPECT_EQ(directional::geometry::flow_rep_detail::embedded_endpoint_key(
                first, true),
            directional::geometry::flow_rep_detail::embedded_endpoint_key(
                second, true));
  EXPECT_EQ(directional::geometry::flow_rep_detail::embedded_endpoint_key(
                first, false),
            directional::geometry::flow_rep_detail::embedded_endpoint_key(
                second, false));
}

TEST(FlowRepStrandsPhase15,
     IntrinsicEndpointKeySeparatesWorldCloseSurfacePoints) {
  Eigen::MatrixXi faces(1, 3);
  faces << 0, 1, 2;

  FlowRepArc first;
  first.sourceFace = 0;
  first.sourceTopologyRegion = test_topology_region_id(2);
  first.start << 0.0, 0.0, 0.0;
  first.end << 1.0, 0.0, 0.0;
  first.startBarycentric << 1.0 - 1.0e-8, 1.0e-8, 0.0;
  first.endBarycentric << 0.0, 1.0, 0.0;

  FlowRepArc second = first;
  second.start << 4.0e-10, 0.0, 0.0;
  second.startBarycentric << 1.0 - 2.0e-8, 2.0e-8, 0.0;

  // The legacy world-space key rounds these distinct intrinsic points into
  // one endpoint. Production arcs must instead use their source-mesh key.
  EXPECT_EQ(directional::geometry::flow_rep_detail::embedded_endpoint_key(
                first, true),
            directional::geometry::flow_rep_detail::embedded_endpoint_key(
                second, true));

  directional::geometry::flow_rep_detail::assign_intrinsic_endpoint_keys(
      first, faces);
  directional::geometry::flow_rep_detail::assign_intrinsic_endpoint_keys(
      second, faces);

  ASSERT_TRUE(first.startIntrinsicEndpointKeyValid);
  ASSERT_TRUE(second.startIntrinsicEndpointKeyValid);
  EXPECT_NE(directional::geometry::flow_rep_detail::embedded_endpoint_key(
                first, true),
            directional::geometry::flow_rep_detail::embedded_endpoint_key(
                second, true));
}

TEST(FlowRepStrandsPhase15,
     ManualArcEndpointKeyRetainsWorldSpaceFallback) {
  FlowRepArc first = arc(0, 1.0, 2.0, 3.0, 4.0);
  FlowRepArc second = first;
  first.sourceTopologyRegion = test_topology_region_id(5);
  second.sourceTopologyRegion = test_topology_region_id(5);

  EXPECT_FALSE(first.startIntrinsicEndpointKeyValid);
  EXPECT_EQ(directional::geometry::flow_rep_detail::embedded_endpoint_key(
                first, true),
            directional::geometry::flow_rep_detail::embedded_endpoint_key(
                second, true));

  second.sourceTopologyRegion = test_topology_region_id(6);
  EXPECT_NE(directional::geometry::flow_rep_detail::embedded_endpoint_key(
                first, true),
            directional::geometry::flow_rep_detail::embedded_endpoint_key(
                second, true));
}

TEST(FlowRepStrandsPhase15, SignedAffinityCuesAreDeterministic) {
  directional::geometry::FlowRepSparseOptions options;
  const auto a = arc(0, 0.0, 0.0, 1.0, 0.0, 0);
  const auto b = arc(1, 1.0, 0.0, 2.0, 0.0, 0);
  const auto c = arc(2, 1.0, 0.0, 1.0, 1.0, 1);
  const auto d = arc(3, 0.5, -1.0, 0.5, 1.0, 1);
  auto f0 = arc(4, 3.0, 0.0, 4.0, 0.0, 0);
  auto f1 = arc(5, 4.0, 0.0, 5.0, 0.0, 0);
  f0.hardFeatureRail = true;
  f1.hardFeatureRail = true;
  f0.featureClass = 1;
  f1.featureClass = 2;

  const auto parallel =
      directional::geometry::compute_flow_rep_affinity(a, b, options);
  EXPECT_GT(parallel.score, 0.0);
  EXPECT_EQ(parallel.cue,
            directional::geometry::FlowRepAffinityCue::ParallelAdjacent);

  const auto orthogonal =
      directional::geometry::compute_flow_rep_affinity(a, c, options);
  EXPECT_LT(orthogonal.score, 0.0);
  EXPECT_EQ(orthogonal.cue,
            directional::geometry::FlowRepAffinityCue::OrthogonalJunction);

  const auto crossing =
      directional::geometry::compute_flow_rep_affinity(a, d, options);
  EXPECT_LT(crossing.score, 0.0);
  EXPECT_EQ(crossing.cue,
            directional::geometry::FlowRepAffinityCue::GeometricCrossing);

  const auto conflict =
      directional::geometry::compute_flow_rep_affinity(f0, f1, options);
  EXPECT_LT(conflict.score, 0.0);
  EXPECT_EQ(conflict.cue,
            directional::geometry::FlowRepAffinityCue::FeatureConflict);
}

TEST(FlowRepStrandsPhase15, GreedyMergeTieBreaksByClusterIds) {
  std::vector<directional::geometry::FlowRepArc> arcs = {
      arc(0, 0.0, 0.0, 1.0, 0.0), arc(1, 1.0, 0.0, 2.0, 0.0),
      arc(2, 0.0, 1.0, 1.0, 1.0), arc(3, 1.0, 1.0, 2.0, 1.0)};

  const auto strands = directional::geometry::cluster_flow_rep_strands(arcs);

  ASSERT_EQ(strands.size(), 2U);
  ASSERT_EQ(strands[0].arcIds.size(), 2U);
  EXPECT_EQ(strands[0].arcIds[0], 0);
  EXPECT_EQ(strands[0].arcIds[1], 1);
}

TEST(FlowRepStrandsPhase15, SameStrandCrossingBlocksMerge) {
  std::vector<directional::geometry::FlowRepArc> arcs = {
      arc(0, 0.0, 0.0, 1.0, 1.0), arc(1, 0.0, 1.0, 1.0, 0.0)};

  const auto strands = directional::geometry::cluster_flow_rep_strands(arcs);

  EXPECT_EQ(strands.size(), 2U);
}

TEST(FlowRepStrandsPhase15, ClosedLoopsArePreferredOverOpenLines) {
  std::vector<directional::geometry::FlowRepArc> arcs = {
      arc(0, 0.0, 0.0, 1.0, 0.0), arc(1, 1.0, 0.0, 1.0, 1.0),
      arc(2, 1.0, 1.0, 0.0, 1.0), arc(3, 0.0, 1.0, 0.0, 0.0),
      arc(4, 2.0, 0.0, 3.0, 0.0), arc(5, 3.0, 0.0, 4.0, 0.0)};
  for (int i = 0; i < 4; ++i) {
    arcs[static_cast<std::size_t>(i)].family = i % 2;
    arcs[static_cast<std::size_t>(i)].sameStrandHint = 10;
  }

  const auto strands = directional::geometry::cluster_flow_rep_strands(arcs);

  ASSERT_FALSE(strands.empty());
  EXPECT_TRUE(strands.front().closed);
}

TEST(FlowRepStrandsPhase15, ExtractsMaximalFlowlinesFromStrands) {
  std::vector<directional::geometry::FlowRepArc> arcs = {
      arc(0, 0.0, 0.0, 1.0, 0.0), arc(1, 1.0, 0.0, 2.0, 0.0),
      arc(2, 2.0, 0.0, 3.0, 0.0)};

  const auto strands = directional::geometry::cluster_flow_rep_strands(arcs);
  const auto flowlines =
      directional::geometry::extract_flow_rep_flowlines(arcs, strands);

  ASSERT_EQ(flowlines.size(), 1U);
  EXPECT_EQ(flowlines.front().arcIds.size(), 3U);
  EXPECT_FALSE(flowlines.front().closed);
  EXPECT_NEAR(flowlines.front().length, 3.0, 1.0e-12);
}

TEST(FlowRepStrandsPhase15, NetworkConversionUsesOnlyAcceptedClosedBoundaries) {
  directional::geometry::SurfaceCellNetwork network;
  directional::geometry::SurfaceTraceSegment halfTraceSegment;
  halfTraceSegment.face = 0;
  halfTraceSegment.startBarycentric << 0.5, 0.5, 0.0;
  halfTraceSegment.endBarycentric << 0.25, 0.25, 0.5;
  directional::geometry::SurfaceTraceResult halfTrace;
  halfTrace.segments.push_back(halfTraceSegment);
  network.traces.push_back(halfTrace);

  directional::geometry::SurfaceTraceSegment boundarySegment;
  boundarySegment.face = 0;
  boundarySegment.startBarycentric << 0.8, 0.2, 0.0;
  boundarySegment.endBarycentric << 0.6, 0.2, 0.2;
  boundarySegment.family = 1;
  directional::geometry::SurfaceCellProposal accepted;
  accepted.seedId = 17;
  accepted.accepted = true;
  accepted.rejection = directional::geometry::CellRejectionReason::Accepted;
  accepted.boundaryPaths[0].push_back(boundarySegment);
  network.proposals.push_back(accepted);

  directional::geometry::SurfaceCellProposal rejected = accepted;
  rejected.accepted = false;
  rejected.rejection = directional::geometry::CellRejectionReason::Closure;
  rejected.boundaryPaths[0][0].family = 0;
  network.proposals.push_back(rejected);

  Eigen::MatrixXd vertices(3, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi faces(1, 3);
  faces << 0, 1, 2;
  attach_source_authority(network, vertices, faces, {3}, {5});

  const auto arcs =
      directional::geometry::build_flow_rep_arcs_from_network(vertices, faces,
                                                              network);

  ASSERT_EQ(arcs.size(), 1U);
  EXPECT_EQ(arcs[0].sourceFace, 0);
  EXPECT_EQ(arcs[0].family, 1);
  EXPECT_FALSE(arcs[0].mandatoryRail);
  EXPECT_FALSE(arcs[0].hardFeatureRail);
  ASSERT_TRUE(arcs[0].sourceTopologyRegion.has_value());
  ASSERT_TRUE(arcs[0].sourceIsolationSheet.has_value());
  EXPECT_EQ(*arcs[0].sourceTopologyRegion, test_topology_region_id(3));
  EXPECT_EQ(*arcs[0].sourceIsolationSheet, test_isolation_sheet_id(5));
  EXPECT_EQ(arcs[0].proposalId, 0);
  EXPECT_EQ(arcs[0].proposalSeedId, 17);
  EXPECT_EQ(arcs[0].proposalSide, 0);
  EXPECT_EQ(arcs[0].proposalBoundarySegment, 0);
  EXPECT_NEAR((arcs[0].startBarycentric - boundarySegment.startBarycentric)
                  .norm(),
              0.0, 1.0e-12);
  EXPECT_NEAR((arcs[0].endBarycentric - boundarySegment.endBarycentric).norm(),
              0.0, 1.0e-12);
}

TEST(FlowRepStrandsPhase15,
     RailEndpointTracesBecomeDeduplicatedOptionalLayoutSupport) {
  directional::geometry::SurfaceCellNetwork network;

  const Eigen::RowVector3d edge01Mid(0.5, 0.5, 0.0);
  const Eigen::RowVector3d edge12Mid(0.0, 0.5, 0.5);
  const auto make_rail = [&](const int id, const int curve,
                             const Eigen::RowVector3d &start,
                             const Eigen::RowVector3d &end) {
    directional::geometry::SurfaceCellRail rail(directional::tests::test_hard_rail_id(id));
    rail.curveId = curve;
    rail.component = 3;
    rail.kind = directional::geometry::SurfaceCellRailKind::HardFeature;
    directional::geometry::SurfaceCellRailSample a;
    a.sourceFace = 0;
    a.barycentric = start;
    a.position = Eigen::RowVector3d(start[1], start[2], 0.0);
    a.railParameter = 0.0;
    directional::geometry::SurfaceCellRailSample b = a;
    b.barycentric = end;
    b.position = Eigen::RowVector3d(end[1], end[2], 0.0);
    b.railParameter = 1.0;
    rail.samples = {a, b};
    return rail;
  };
  network.authoritativeRails.push_back(
      make_rail(7, 17, Eigen::RowVector3d(1.0, 0.0, 0.0),
                Eigen::RowVector3d(0.0, 1.0, 0.0)));
  network.authoritativeRails.push_back(
      make_rail(8, 18, Eigen::RowVector3d(0.0, 1.0, 0.0),
                Eigen::RowVector3d(0.0, 0.0, 1.0)));

  directional::geometry::SurfaceTraceSeed firstSeed;
  firstSeed.id = 41;
  firstSeed.point = {0, edge01Mid, std::nullopt};
  firstSeed.provenance =
      directional::geometry::SurfaceSeedProvenance::Feature;
  directional::geometry::SurfaceTraceSeed secondSeed;
  secondSeed.id = 42;
  secondSeed.point = {0, edge12Mid, std::nullopt};
  secondSeed.provenance =
      directional::geometry::SurfaceSeedProvenance::Feature;
  network.seeds = {firstSeed, secondSeed};
  network.traces.resize(8);

  directional::geometry::SurfaceTraceSegment forward;
  forward.face = 0;
  forward.startBarycentric = edge01Mid;
  forward.endBarycentric = edge12Mid;
  forward.family = 1;
  network.traces[0].segments = {forward};
  network.traces[0].termination =
      directional::geometry::TraceTerminationReason::Feature;
  directional::geometry::SurfaceTraceSegment reverse = forward;
  std::swap(reverse.startBarycentric, reverse.endBarycentric);
  reverse.sign = -1;
  network.traces[4].segments = {reverse};
  network.traces[4].termination =
      directional::geometry::TraceTerminationReason::Feature;

  directional::geometry::SurfaceTraceSegment unresolved = forward;
  unresolved.endBarycentric << 0.2, 0.4, 0.4;
  network.traces[1].segments = {unresolved};
  network.traces[1].termination =
      directional::geometry::TraceTerminationReason::Budget;

  Eigen::MatrixXd vertices(3, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi faces(1, 3);
  faces << 0, 1, 2;
  attach_source_authority(network, vertices, faces, {3}, {5});
  const auto arcs = directional::geometry::build_flow_rep_arcs_from_network(
      vertices, faces, network);

  ASSERT_EQ(3U, arcs.size());
  const FlowRepArc &support = arcs.back();
  EXPECT_TRUE(support.layoutSupport);
  EXPECT_FALSE(support.mandatoryRail);
  EXPECT_FALSE(support.hardFeatureRail);
  EXPECT_FALSE(support.boundaryRail);
  EXPECT_EQ(0, support.supportTraceId);
  EXPECT_EQ(41, support.supportSeedId);
  EXPECT_EQ(0, support.supportSegment);
  EXPECT_EQ(support.supportTraceId, support.sameStrandHint);
  EXPECT_LT(support.strandProvenance, -1);
  EXPECT_TRUE(directional::geometry::flow_rep_detail::
                  arc_has_complete_provenance(support));
  EXPECT_TRUE(std::none_of(arcs.begin(), arcs.end(), [](const FlowRepArc &value) {
    return value.layoutSupport && value.supportTraceId == 1;
  }));

  const Eigen::VectorXd targetSize = Eigen::VectorXd::Ones(3);
  const auto selectionInput =
      directional::geometry::build_flow_rep_selection_input(
          vertices, faces, targetSize, network, 1.0);
  const FlowRepSparseNetwork selected =
      directional::geometry::select_sparse_flow_rep_network(
          selectionInput.arcs, selectionInput.coverageSamples,
          selectionInput.cycles);
  ASSERT_TRUE(selected.selectionSucceeded);
  EXPECT_EQ(FlowRepSelectionFailureCode::None, selected.failureCode);
  EXPECT_EQ(arcs.size(), selected.retainedArcIds.size());
  EXPECT_FALSE(selected.cycleEvidenceUsed);
  EXPECT_EQ(0, selected.cycleEvidenceCount);
}

TEST(FlowRepStrandsPhase15,
     SelectionInputBuildsNormalizedCoverageAndClosedCycleEvidence) {
  directional::geometry::SurfaceCellNetwork network;
  directional::geometry::SurfaceCellProposal proposal;
  proposal.seedId = 23;
  proposal.accepted = true;
  proposal.rejection = directional::geometry::CellRejectionReason::Accepted;
  for (int side = 0; side < 4; ++side) {
    directional::geometry::SurfaceTraceSegment segment;
    segment.face = 0;
    segment.family = side % 2;
    segment.startBarycentric =
        side == 0   ? Eigen::RowVector3d(1.0, 0.0, 0.0)
        : side == 1 ? Eigen::RowVector3d(0.0, 1.0, 0.0)
        : side == 2 ? Eigen::RowVector3d(0.0, 0.0, 1.0)
                    : Eigen::RowVector3d(0.5, 0.5, 0.0);
    segment.endBarycentric =
        side == 0   ? Eigen::RowVector3d(0.0, 1.0, 0.0)
        : side == 1 ? Eigen::RowVector3d(0.0, 0.0, 1.0)
        : side == 2 ? Eigen::RowVector3d(0.5, 0.5, 0.0)
                    : Eigen::RowVector3d(1.0, 0.0, 0.0);
    proposal.boundaryPaths[static_cast<std::size_t>(side)].push_back(segment);
  }
  network.proposals.push_back(proposal);

  Eigen::MatrixXd vertices(3, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi faces(1, 3);
  faces << 0, 1, 2;
  attach_source_authority(network, vertices, faces, {3}, {5});
  Eigen::VectorXd targetSize(3);
  targetSize << 0.25, 0.5, 1.0;

  const auto input = directional::geometry::build_flow_rep_selection_input(
      vertices, faces, targetSize, network);

  ASSERT_EQ(input.arcs.size(), 4U);
  ASSERT_GT(input.coverageSamples.size(), input.arcs.size());
  ASSERT_EQ(input.cycles.size(), 1U);
  EXPECT_EQ(input.cycles[0].sideArcIds,
            (std::vector<std::vector<int>>{{0}, {1}, {2}, {3}}));
  EXPECT_EQ(input.cycles[0].boundaryArcIds, (std::vector<int>{0, 1, 2, 3}));
  std::set<int> sampledArcIds;
  for (const auto &sample : input.coverageSamples) {
    EXPECT_GT(sample.targetSize, 0.0);
    EXPECT_EQ(sample.sourceFace, 0);
    ASSERT_TRUE(sample.sourceTopologyRegion.has_value());
    ASSERT_TRUE(sample.sourceIsolationSheet.has_value());
    EXPECT_EQ(*sample.sourceTopologyRegion, test_topology_region_id(3));
    EXPECT_EQ(*sample.sourceIsolationSheet, test_isolation_sheet_id(5));
    sampledArcIds.insert(sample.sourceArcId);
  }
  EXPECT_EQ(sampledArcIds, (std::set<int>{0, 1, 2, 3}));
  const auto selected = directional::geometry::select_sparse_flow_rep_network(
      input.arcs, input.coverageSamples, input.cycles);
  EXPECT_TRUE(selected.selectionSucceeded);
  EXPECT_EQ(selected.failureCode, FlowRepSelectionFailureCode::None);
}

TEST(FlowRepStrandsPhase15,
     ProposalRailSegmentsRemainMandatoryCycleEvidence) {
  directional::geometry::SurfaceCellNetwork network;
  directional::geometry::SurfaceCellProposal proposal;
  proposal.seedId = 31;
  proposal.accepted = true;
  proposal.rejection = directional::geometry::CellRejectionReason::Accepted;
  for (int side = 0; side < 4; ++side) {
    directional::geometry::SurfaceTraceSegment segment;
    segment.face = 0;
    segment.family = side % 2;
    segment.startBarycentric =
        side == 0   ? Eigen::RowVector3d(1.0, 0.0, 0.0)
        : side == 1 ? Eigen::RowVector3d(0.0, 1.0, 0.0)
        : side == 2 ? Eigen::RowVector3d(0.0, 0.0, 1.0)
                    : Eigen::RowVector3d(0.5, 0.5, 0.0);
    segment.endBarycentric =
        side == 0   ? Eigen::RowVector3d(0.0, 1.0, 0.0)
        : side == 1 ? Eigen::RowVector3d(0.0, 0.0, 1.0)
        : side == 2 ? Eigen::RowVector3d(0.5, 0.5, 0.0)
                    : Eigen::RowVector3d(1.0, 0.0, 0.0);
    if (side == 0) {
      segment.railId = directional::tests::test_hard_rail_id(8);
      segment.curveId = 9;
      segment.railT0 = 0.0;
      segment.railT1 = 1.0;
    }
    proposal.boundaryPaths[static_cast<std::size_t>(side)].push_back(segment);
  }
  network.proposals.push_back(proposal);

  Eigen::MatrixXd vertices(3, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi faces(1, 3);
  faces << 0, 1, 2;
  attach_source_authority(network, vertices, faces, {3}, {5});
  const Eigen::VectorXd targetSize = Eigen::VectorXd::Ones(3);

  const auto input = directional::geometry::build_flow_rep_selection_input(
      vertices, faces, targetSize, network);
  ASSERT_EQ(input.cycles.size(), 1U);
  ASSERT_EQ(input.cycles[0].sideArcIds[0].size(), 1U);
  const int railArcId = input.cycles[0].sideArcIds[0][0];
  ASSERT_GE(railArcId, 0);
  ASSERT_LT(railArcId, static_cast<int>(input.arcs.size()));
  EXPECT_TRUE(input.arcs[static_cast<std::size_t>(railArcId)].mandatoryRail);
  EXPECT_EQ(input.arcs[static_cast<std::size_t>(railArcId)].proposalId, 0);

  const auto selected = directional::geometry::select_sparse_flow_rep_network(
      input.arcs, input.coverageSamples, input.cycles);
  EXPECT_TRUE(selected.selectionSucceeded);
  EXPECT_EQ(selected.retainedMandatoryRails, selected.mandatoryRails);
}

TEST(FlowRepStrandsPhase15,
     SourceTriangleSplitsRemainOneLogicalCycleSide) {
  std::vector<FlowRepArc> arcs = square_selection_arcs();
  FlowRepArc secondSegment = arcs[0];
  secondSegment.id = 4;
  secondSegment.proposalBoundarySegment = 1;
  secondSegment.start = arcs[0].end;
  secondSegment.end << 2.0, 0.0, 0.0;
  secondSegment.startBarycentric = arcs[0].endBarycentric;
  secondSegment.endBarycentric << 0.0, 0.0, 1.0;
  arcs.push_back(secondSegment);

  FlowRepCycleInput cycle = square_cycle();
  cycle.sideArcIds[0] = {0, 4};
  cycle.boundaryArcIds = {0, 1, 2, 3, 4};
  cycle.sideCounts = {1, 1, 1, 1};
  cycle.normals.push_back(Eigen::RowVector3d(0.0, 0.0, 1.0));
  cycle.boundaryNormalA.push_back(Eigen::RowVector3d(0.0, 0.0, 1.0));
  cycle.boundaryNormalB.push_back(Eigen::RowVector3d(0.0, 0.0, 1.0));
  cycle.distanceA.push_back(0.5);
  cycle.distanceB.push_back(0.5);
  cycle.surfaceDistances.push_back(0.0);

  const auto selected = directional::geometry::select_sparse_flow_rep_network(
      arcs, coverage_for_active_arcs(arcs), {cycle});
  ASSERT_TRUE(selected.selectionSucceeded);
  ASSERT_EQ(selected.cycleEvaluations.size(), 1U);
  EXPECT_EQ(selected.cycleEvaluations[0].patchClass,
            directional::geometry::FlowRepPatchClass::FourSided);
  EXPECT_TRUE(selected.cycleEvaluations[0].quadrangulable);
}

TEST(FlowRepStrandsPhase15, CrossingPredicateUsesSourceTriangleCoordinates) {
  auto a = embedded_arc(0, Eigen::RowVector3d(0.50, 0.50, 0.00),
                        Eigen::RowVector3d(0.25, 0.25, 0.50));
  auto b = embedded_arc(1, Eigen::RowVector3d(0.50, 0.00, 0.50),
                        Eigen::RowVector3d(0.25, 0.50, 0.25));
  a.start << 0.0, 0.0, 0.0;
  a.end << 0.0, 0.0, 1.0;
  b.start << 1.0, 0.0, 0.0;
  b.end << 1.0, 0.0, 1.0;

  const auto affinity = directional::geometry::compute_flow_rep_affinity(a, b);

  EXPECT_LT(affinity.score, 0.0);
  EXPECT_EQ(affinity.cue,
            directional::geometry::FlowRepAffinityCue::GeometricCrossing);
}

TEST(FlowRepStrandsPhase15, FlowlinesSplitAtJunctions) {
  std::vector<directional::geometry::FlowRepArc> arcs = {
      arc(0, 0.0, 0.0, 1.0, 0.0), arc(1, 1.0, 0.0, 2.0, 0.0),
      arc(2, 1.0, 0.0, 1.0, 1.0)};
  for (auto &a : arcs) {
    a.sameStrandHint = 1;
  }

  directional::geometry::FlowRepStrand strand;
  strand.id = 0;
  strand.arcIds = {0, 1, 2};
  const auto flowlines =
      directional::geometry::extract_flow_rep_flowlines(arcs, {strand});

  EXPECT_EQ(flowlines.size(), 3U);
  for (const auto &flowline : flowlines) {
    EXPECT_EQ(flowline.arcIds.size(), 1U);
  }
}

TEST(FlowRepStrandsPhase15, InvalidArcIdentityFailsWithoutDroppingDenseArcs) {
  std::vector<FlowRepArc> arcs = square_selection_arcs();
  arcs[2].id = 17;

  const auto network = directional::geometry::select_sparse_flow_rep_network(
      arcs, coverage_for_active_arcs(arcs), {square_cycle()});

  EXPECT_FALSE(network.selectionSucceeded);
  EXPECT_EQ(network.failureCode,
            FlowRepSelectionFailureCode::InvalidArcIdentity);
  EXPECT_EQ(network.retainedArcIds, (std::vector<int>{0, 1, 2, 3}));
  EXPECT_TRUE(network.removedArcIds.empty());
}

TEST(FlowRepStrandsPhase15, EmptyEvidenceFailsClosedAndRetainsDenseNetwork) {
  const std::vector<FlowRepArc> arcs = square_selection_arcs();

  const auto network =
      directional::geometry::select_sparse_flow_rep_network(arcs);

  EXPECT_FALSE(network.selectionSucceeded);
  EXPECT_EQ(network.failureCode,
            FlowRepSelectionFailureCode::MissingCoverageEvidence);
  EXPECT_EQ(network.retainedArcIds, (std::vector<int>{0, 1, 2, 3}));
  EXPECT_TRUE(network.removedArcIds.empty());
  EXPECT_EQ(network.acceptedTransactions, 0);
}

TEST(FlowRepStrandsPhase15, MissingCycleEvidenceFailsAfterCoverageValidation) {
  const std::vector<FlowRepArc> arcs = square_selection_arcs();
  const auto samples = coverage_for_active_arcs(arcs);

  const auto network = directional::geometry::select_sparse_flow_rep_network(
      arcs, samples, {});

  EXPECT_FALSE(network.selectionSucceeded);
  EXPECT_TRUE(network.coverageEvidenceUsed);
  EXPECT_EQ(network.failureCode,
            FlowRepSelectionFailureCode::MissingCycleEvidence);
  EXPECT_EQ(network.retainedArcIds, (std::vector<int>{0, 1, 2, 3}));
}

TEST(FlowRepStrandsPhase15, IncompleteEmbeddedProvenanceFailsClosed) {
  std::vector<FlowRepArc> arcs = square_selection_arcs();
  arcs[2].sourceIsolationSheet.reset();
  auto samples = coverage_for_active_arcs(arcs);

  const auto network = directional::geometry::select_sparse_flow_rep_network(
      arcs, samples, {square_cycle()});

  EXPECT_FALSE(network.selectionSucceeded);
  EXPECT_EQ(network.failureCode,
            FlowRepSelectionFailureCode::IncompleteArcProvenance);
  EXPECT_EQ(network.retainedArcIds, (std::vector<int>{0, 1, 2, 3}));
}

TEST(FlowRepStrandsPhase15,
     CoverageIsSameSheetIntrinsicAndNormalizedByLocalTargetSize) {
  std::vector<FlowRepArc> arcs = square_selection_arcs();
  FlowRepArc decoy = mandatory_rail(4, 0.02, 9);
  arcs.push_back(decoy);
  auto samples = coverage_for_active_arcs(arcs);
  const Eigen::RowVector3d offsetPosition(0.5, 0.02, 0.0);
  samples[0] = coverage_sample(arcs[0], 0.1, &offsetPosition);

  const auto network = directional::geometry::select_sparse_flow_rep_network(
      arcs, samples, {square_cycle()});

  ASSERT_TRUE(network.selectionSucceeded)
      << directional::geometry::flow_rep_selection_failure_name(
             network.failureCode);
  EXPECT_TRUE(network.coverageEvidenceUsed);
  EXPECT_NEAR(network.denseCoverageMax, 0.2, 1.0e-12);
  EXPECT_NEAR(network.sparseCoverageMax, 0.2, 1.0e-12);
}

TEST(FlowRepStrandsPhase15, RejectedRemovalsRebuildAffectedCycles) {
  const std::vector<FlowRepArc> arcs = square_selection_arcs();
  const auto samples = coverage_for_active_arcs(arcs);

  const auto network = directional::geometry::select_sparse_flow_rep_network(
      arcs, samples, {square_cycle()});

  ASSERT_TRUE(network.selectionSucceeded);
  EXPECT_EQ(network.acceptedTransactions, 0);
  EXPECT_EQ(network.cycleRebuilds, 4);
  EXPECT_EQ(network.retainedArcIds, (std::vector<int>{0, 1, 2, 3}));
  ASSERT_EQ(network.cycleEvaluations.size(), 1U);
  EXPECT_TRUE(network.cycleEvaluations.front().descriptive);
  EXPECT_TRUE(network.cycleEvaluations.front().quadrangulable);
}

TEST(FlowRepStrandsPhase15,
     CyclePreservingSubstitutionRebuildsAndCommitsTransactionally) {
  std::vector<FlowRepArc> arcs = square_selection_arcs();
  FlowRepArc substitute = arcs[0];
  substitute.id = 4;
  substitute.initiallyActive = false;
  substitute.dominance = 0.1;
  substitute.alignmentCost = 0.1;
  arcs.push_back(substitute);
  arcs[0].dominance = 2.0;
  arcs[0].alignmentCost = 2.0;
  arcs[0].substitutions = {4};
  const auto samples = coverage_for_active_arcs(arcs);

  const auto network = directional::geometry::select_sparse_flow_rep_network(
      arcs, samples, {square_cycle()});

  ASSERT_TRUE(network.selectionSucceeded);
  EXPECT_EQ(network.acceptedTransactions, 1);
  EXPECT_GT(network.cycleRebuilds, 4);
  EXPECT_EQ(network.retainedArcIds, (std::vector<int>{1, 2, 3, 4}));
  EXPECT_EQ(network.removedArcIds, (std::vector<int>{0}));
  ASSERT_EQ(network.cycleEvaluations.size(), 1U);
  EXPECT_TRUE(network.cycleEvaluations.front().descriptive);
  EXPECT_TRUE(network.cycleEvaluations.front().quadrangulable);
}


TEST(FlowRepStrandsPhase15,
     MultiArcProposalSideIsRemovedOrRolledBackAsOneTransaction) {
  std::vector<FlowRepArc> arcs = {
      selection_arc(0, {0.0, 0.0, 0.0}, {0.5, 0.0, 0.0}, 0, 0),
      selection_arc(1, {0.5, 0.0, 0.0}, {1.0, 0.0, 0.0}, 0, 1),
      selection_arc(2, {1.0, 0.0, 0.0}, {1.0, 1.0, 0.0}, 1),
      selection_arc(3, {1.0, 1.0, 0.0}, {0.0, 1.0, 0.0}, 2),
      selection_arc(4, {0.0, 1.0, 0.0}, {0.0, 0.0, 0.0}, 3),
  };
  FlowRepCycleInput cycle = feasible_cycle();
  cycle.id = 0;
  cycle.proposalId = 0;
  cycle.sideArcIds = {{0, 1}, {2}, {3}, {4}};
  cycle.boundaryArcIds = {0, 1, 2, 3, 4};
  cycle.sideCounts = {1, 1, 1, 1};

  const auto network = directional::geometry::select_sparse_flow_rep_network(
      arcs, coverage_for_active_arcs(arcs), {cycle});

  ASSERT_TRUE(network.selectionSucceeded);
  EXPECT_EQ(network.retainedArcIds, (std::vector<int>{0, 1, 2, 3, 4}));
  EXPECT_EQ(network.acceptedTransactions, 0);
  EXPECT_EQ(network.attemptedStrandTransactions, 4);
  EXPECT_EQ(network.rejectedStrandTransactions, 4);
  EXPECT_EQ(network.cycleRebuilds, 4);
  EXPECT_EQ(network.retainedFlowlines, 4);
  EXPECT_EQ(network.removedFlowlines, 0);
}

TEST(FlowRepStrandsPhase15,
     MultiArcStrandSubstitutionCommitsAllSegmentsAtomically) {
  std::vector<FlowRepArc> arcs = {
      selection_arc(0, {0.0, 0.0, 0.0}, {0.5, 0.0, 0.0}, 0, 0),
      selection_arc(1, {0.5, 0.0, 0.0}, {1.0, 0.0, 0.0}, 0, 1),
      selection_arc(2, {1.0, 0.0, 0.0}, {1.0, 1.0, 0.0}, 1),
      selection_arc(3, {1.0, 1.0, 0.0}, {0.0, 1.0, 0.0}, 2),
      selection_arc(4, {0.0, 1.0, 0.0}, {0.0, 0.0, 0.0}, 3),
  };
  for (int original = 0; original < 2; ++original) {
    FlowRepArc substitute = arcs[static_cast<std::size_t>(original)];
    substitute.id = static_cast<int>(arcs.size());
    substitute.initiallyActive = false;
    substitute.dominance = 0.05;
    substitute.alignmentCost = 0.05;
    arcs[static_cast<std::size_t>(original)].dominance = 2.0;
    arcs[static_cast<std::size_t>(original)].alignmentCost = 2.0;
    arcs[static_cast<std::size_t>(original)].substitutions = {substitute.id};
    arcs.push_back(substitute);
  }
  FlowRepCycleInput cycle = feasible_cycle();
  cycle.id = 0;
  cycle.proposalId = 0;
  cycle.sideArcIds = {{0, 1}, {2}, {3}, {4}};
  cycle.boundaryArcIds = {0, 1, 2, 3, 4};
  cycle.sideCounts = {1, 1, 1, 1};

  const auto network = directional::geometry::select_sparse_flow_rep_network(
      arcs, coverage_for_active_arcs(arcs), {cycle});

  ASSERT_TRUE(network.selectionSucceeded);
  EXPECT_EQ(network.acceptedTransactions, 1);
  EXPECT_EQ(network.retainedArcIds, (std::vector<int>{2, 3, 4, 5, 6}));
  EXPECT_EQ(network.removedArcIds, (std::vector<int>{0, 1}));
  EXPECT_EQ(network.retainedFlowlines, 4);
  EXPECT_EQ(network.removedFlowlines, 1);
}

TEST(FlowRepStrandsPhase15,
     TransactionalFlowlinesSplitAtNetworkJunctionsAcrossSourceFaces) {
  std::vector<FlowRepArc> arcs = {
      selection_arc(0, {0.0, 0.0, 0.0}, {1.0, 0.0, 0.0}, 0, 0),
      selection_arc(1, {1.0, 0.0, 0.0}, {2.0, 0.0, 0.0}, 0, 1),
      selection_arc(2, {1.0, 0.0, 0.0}, {1.0, 1.0, 0.0}, 1, 0),
  };
  arcs[1].sourceFace = 1;
  arcs[1].sourceTopologyRegion = arcs[0].sourceTopologyRegion;
  arcs[1].sourceIsolationSheet = arcs[0].sourceIsolationSheet;
  arcs[1].startBarycentric << 1.0, 0.0, 0.0;
  arcs[1].endBarycentric << 0.0, 1.0, 0.0;

  const auto flowlines =
      directional::geometry::flow_rep_detail::extract_transactional_flowlines(
          arcs, {0, 1, 2});

  ASSERT_EQ(flowlines.size(), 3U);
  for (const auto &flowline : flowlines) {
    EXPECT_EQ(flowline.arcIds.size(), 1U);
  }
}

TEST(FlowRepStrandsPhase15, CycleNormalInterpolationAndP90IgnoreOutlier) {
  auto cycle = feasible_cycle();
  cycle.normals.push_back(Eigen::RowVector3d(0.0, 0.0, -1.0));
  cycle.boundaryNormalA.push_back(Eigen::RowVector3d(0.0, 0.0, 1.0));
  cycle.boundaryNormalB.push_back(Eigen::RowVector3d(0.0, 0.0, 1.0));
  cycle.distanceA.push_back(1.0);
  cycle.distanceB.push_back(1.0);
  cycle.surfaceDistances.push_back(0.01);

  const auto evaluation = directional::geometry::evaluate_flow_rep_cycle(cycle);

  EXPECT_TRUE(evaluation.descriptive);
  EXPECT_TRUE(evaluation.quadrangulable);
  EXPECT_NEAR(evaluation.normalP90, 0.0, 1.0e-12);
  EXPECT_EQ(evaluation.patchClass,
            directional::geometry::FlowRepPatchClass::FourSided);
}

TEST(FlowRepStrandsPhase15, InfeasibleCycleRejectsOddBoundaryAndForbiddenTurn) {
  auto odd = feasible_cycle();
  odd.sideCounts = {1, 2, 2, 2};
  const auto oddEvaluation =
      directional::geometry::evaluate_flow_rep_cycle(odd);
  EXPECT_FALSE(oddEvaluation.quadrangulable);

  auto forbidden = feasible_cycle();
  forbidden.forbiddenTurn = true;
  const auto forbiddenEvaluation =
      directional::geometry::evaluate_flow_rep_cycle(forbidden);
  EXPECT_FALSE(forbiddenEvaluation.quadrangulable);
}

TEST(FlowRepStrandsPhase15, MandatoryRailsAreRetainedDuringSelection) {
  std::vector<FlowRepArc> arcs = square_selection_arcs();
  arcs.push_back(mandatory_rail(4, -0.1));
  FlowRepArc hard = mandatory_rail(5, 1.1);
  hard.boundaryRail = false;
  hard.hardFeatureRail = true;
  arcs.push_back(hard);
  const auto samples = coverage_for_active_arcs(arcs);

  const auto network = directional::geometry::select_sparse_flow_rep_network(
      arcs, samples, {square_cycle()});

  ASSERT_TRUE(network.selectionSucceeded);
  EXPECT_EQ(network.mandatoryRails, 2);
  EXPECT_EQ(network.retainedMandatoryRails, 2);
  EXPECT_NE(std::find(network.retainedArcIds.begin(),
                      network.retainedArcIds.end(), 4),
            network.retainedArcIds.end());
  EXPECT_NE(std::find(network.retainedArcIds.begin(),
                      network.retainedArcIds.end(), 5),
            network.retainedArcIds.end());
}

TEST(FlowRepStrandsPhase15, IncompleteCycleCoverageFailsClosed) {
  std::vector<FlowRepArc> arcs = square_selection_arcs();
  const auto samples = coverage_for_active_arcs(arcs);
  FlowRepCycleInput cycle = square_cycle();
  cycle.sideArcIds = {{0}, {1}, {2}};
  cycle.sideCounts = {1, 1, 1};
  cycle.boundaryArcIds = {0, 1, 2};

  const auto network = directional::geometry::select_sparse_flow_rep_network(
      arcs, samples, {cycle});

  EXPECT_FALSE(network.selectionSucceeded);
  EXPECT_EQ(network.failureCode,
            FlowRepSelectionFailureCode::IncompleteCycleCoverage);
  EXPECT_EQ(network.retainedArcIds, (std::vector<int>{0, 1, 2, 3}));
}

TEST(FlowRepStrandsPhase15,
     OverlayExposesRawRetainedRemovedAndPatchChannels) {
  const std::vector<FlowRepArc> arcs = square_selection_arcs();
  const auto strands = directional::geometry::cluster_flow_rep_strands(arcs);
  const auto samples = coverage_for_active_arcs(arcs);
  const auto network = directional::geometry::select_sparse_flow_rep_network(
      arcs, samples, {square_cycle()});
  ASSERT_TRUE(network.selectionSucceeded);

  const auto overlay =
      directional::geometry::make_flow_rep_overlay(arcs, strands, network);

  EXPECT_EQ(overlay.rawArcStarts.rows(), 4);
  EXPECT_EQ(overlay.rawArcEnds.rows(), 4);
  EXPECT_EQ(overlay.strandColor.size(), 4);
  EXPECT_EQ(overlay.retained.size(), 4);
  EXPECT_EQ(overlay.removed.size(), 4);
  EXPECT_EQ(overlay.cycleEnergy.size(), 1);
  EXPECT_EQ(overlay.patchClass.size(), 1);
}

TEST(FlowRepStrandsPhase15, TenRunSparseNetworkHashIsIdentical) {
  const std::vector<FlowRepArc> arcs = square_selection_arcs();
  const auto samples = coverage_for_active_arcs(arcs);
  const auto first = directional::geometry::select_sparse_flow_rep_network(
      arcs, samples, {square_cycle()});
  ASSERT_TRUE(first.selectionSucceeded);
  const std::uint64_t hash = sparse_hash(first);

  for (int run = 0; run < 9; ++run) {
    const auto repeated = directional::geometry::select_sparse_flow_rep_network(
        arcs, samples, {square_cycle()});
    EXPECT_EQ(sparse_hash(repeated), hash);
  }
}

namespace {

// Two triangles over (0,0)-(2,0)-(1,1). Boundary rail 1 runs along the
// bottom (0-1-2) and rail 2 along the two upper sides (2-3-0).
struct SupportChordFixture {
  Eigen::MatrixXd vertices = Eigen::MatrixXd(4, 3);
  Eigen::MatrixXi faces = Eigen::MatrixXi(2, 3);
  directional::geometry::SurfaceCellNetwork network;
  Eigen::VectorXd targetSize = Eigen::VectorXd::Constant(4, 0.5);

  SupportChordFixture() {
    vertices << 0.0, 0.0, 0.0,
                1.0, 0.0, 0.0,
                2.0, 0.0, 0.0,
                1.0, 1.0, 0.0;
    faces << 0, 1, 3,
             1, 2, 3;
    attach_source_authority(network, vertices, faces, {0, 0}, {0, 0});
    add_rail(1, {{0, {1.0, 0.0, 0.0}}, {0, {0.0, 1.0, 0.0}},
                 {1, {1.0, 0.0, 0.0}}, {1, {0.0, 1.0, 0.0}}});
    add_rail(2, {{1, {0.0, 1.0, 0.0}}, {1, {0.0, 0.0, 1.0}},
                 {0, {0.0, 0.0, 1.0}}, {0, {1.0, 0.0, 0.0}}});
  }

  void add_rail(const int id,
                const std::vector<std::pair<int, Eigen::RowVector3d>> &points) {
    directional::geometry::SurfaceCellRail rail(
        directional::tests::test_hard_rail_id(id));
    rail.kind = directional::geometry::SurfaceCellRailKind::Boundary;
    rail.curveId = id;
    for (int index = 0; index < static_cast<int>(points.size()); ++index) {
      directional::geometry::SurfaceCellRailSample sample;
      sample.sourceFace = points[static_cast<std::size_t>(index)].first;
      sample.barycentric = points[static_cast<std::size_t>(index)].second;
      sample.railParameter = static_cast<double>(index);
      sample.position = Eigen::RowVector3d::Zero();
      for (int corner = 0; corner < 3; ++corner) {
        sample.position += sample.barycentric[corner] *
                           vertices.row(faces(sample.sourceFace, corner));
      }
      rail.samples.push_back(sample);
    }
    network.authoritativeRails.push_back(rail);
  }

  // A boundary seed on `rail` at `point`; branch 0 traces `segments`.
  void add_support(const int rail,
                   const directional::geometry::SurfaceTracePoint &point,
                   const std::vector<std::tuple<int, Eigen::RowVector3d,
                                                Eigen::RowVector3d>> &segments) {
    directional::geometry::SurfaceTraceSeed seed;
    seed.id = static_cast<int>(network.seeds.size());
    seed.hardRailId = directional::tests::test_hard_rail_id(rail);
    seed.provenance = directional::geometry::SurfaceSeedProvenance::Boundary;
    seed.point = point;
    network.seeds.push_back(seed);
    network.traces.resize(4U * network.seeds.size());
    directional::geometry::SurfaceTraceResult &trace =
        network.traces[4U * static_cast<std::size_t>(seed.id)];
    trace.termination = directional::geometry::TraceTerminationReason::Boundary;
    for (const auto &[face, from, to] : segments) {
      directional::geometry::SurfaceTraceSegment segment;
      segment.face = face;
      segment.startBarycentric = from;
      segment.endBarycentric = to;
      segment.family = 0;
      segment.sign = 1;
      trace.segments.push_back(segment);
    }
  }

  // From vertex 0 across edge 1-3 near vertex 1 back to rail 1 at (1.5, 0).
  void add_bottom_chord() {
    add_support(1, {0, Eigen::RowVector3d(1.0, 0.0, 0.0), std::nullopt},
                {{0, Eigen::RowVector3d(1.0, 0.0, 0.0),
                  Eigen::RowVector3d(0.0, 0.9, 0.1)},
                 {1, Eigen::RowVector3d(0.9, 0.0, 0.1),
                  Eigen::RowVector3d(0.5, 0.5, 0.0)}});
  }
};

std::vector<const FlowRepArc *> support_arcs(
    const directional::geometry::FlowRepSelectionInput &input,
    const int traceId) {
  std::vector<const FlowRepArc *> result;
  for (const FlowRepArc &arc : input.arcs) {
    if (arc.layoutSupport && arc.supportTraceId == traceId) {
      result.push_back(&arc);
    }
  }
  return result;
}

} // namespace

TEST(FlowRepStrandsPhase15, UnmetSupportChordIsNotAdmittedToSelection) {
  SupportChordFixture fixture;
  fixture.add_bottom_chord();
  // From vertex 3 on rail 2 down to rail 1 at (1.75, 0): it meets nothing
  // either, but it joins two rails.
  fixture.add_support(2, {1, Eigen::RowVector3d(0.0, 0.0, 1.0), std::nullopt},
                      {{1, Eigen::RowVector3d(0.0, 0.0, 1.0),
                        Eigen::RowVector3d(0.25, 0.75, 0.0)}});

  const auto input = directional::geometry::build_flow_rep_selection_input(
      fixture.vertices, fixture.faces, fixture.targetSize, fixture.network,
      0.5);

  const auto chord = support_arcs(input, 0);
  const auto connector = support_arcs(input, 4);
  ASSERT_EQ(chord.size(), 2U);
  ASSERT_EQ(connector.size(), 1U);
  EXPECT_FALSE(chord[0]->initiallyActive);
  EXPECT_FALSE(chord[1]->initiallyActive);
  EXPECT_TRUE(connector[0]->initiallyActive);
  int activeRails = 0;
  for (const FlowRepArc &arc : input.arcs) {
    activeRails += arc.boundaryRail && arc.initiallyActive ? 1 : 0;
  }
  EXPECT_EQ(activeRails, 4);
  for (const auto &sample : input.coverageSamples) {
    EXPECT_NE(sample.sourceArcId, chord[0]->id);
    EXPECT_NE(sample.sourceArcId, chord[1]->id);
  }
}

TEST(FlowRepStrandsPhase15, CrossingSupportChordsRemainAdmitted) {
  SupportChordFixture fixture;
  fixture.add_bottom_chord();
  // From vertex 2 through the midpoint of edge 1-3 back to rail 1 at
  // (0.5, 0); it crosses the first chord in face 0.
  fixture.add_support(1, {1, Eigen::RowVector3d(0.0, 1.0, 0.0), std::nullopt},
                      {{1, Eigen::RowVector3d(0.0, 1.0, 0.0),
                        Eigen::RowVector3d(0.5, 0.0, 0.5)},
                       {0, Eigen::RowVector3d(0.0, 0.5, 0.5),
                        Eigen::RowVector3d(0.5, 0.5, 0.0)}});

  const auto input = directional::geometry::build_flow_rep_selection_input(
      fixture.vertices, fixture.faces, fixture.targetSize, fixture.network,
      0.5);

  const auto first = support_arcs(input, 0);
  const auto second = support_arcs(input, 4);
  ASSERT_EQ(first.size(), 2U);
  ASSERT_EQ(second.size(), 2U);
  for (const FlowRepArc *arc : first) {
    EXPECT_TRUE(arc->initiallyActive);
  }
  for (const FlowRepArc *arc : second) {
    EXPECT_TRUE(arc->initiallyActive);
  }
}

TEST(FlowRepStrandsPhase15,
     TransactionKeepsProtectedEndpointDegreesByNetChange) {
  // Three arcs meet at the origin, a protected endpoint of degree 3. Arc 3
  // is detached; arc 4 has the same ends as arc 0 (RA-202).
  const std::vector<FlowRepArc> arcs = {
      arc(0, 0.0, 0.0, 1.0, 0.0), arc(1, 0.0, 0.0, 0.0, 1.0),
      arc(2, 0.0, 0.0, -1.0, 0.0), arc(3, 2.0, 2.0, 3.0, 2.0),
      arc(4, 0.0, 0.0, 1.0, 0.0)};
  using directional::geometry::flow_rep_detail::FlowRepNodeKeys;
  using directional::geometry::flow_rep_detail::
      resolve_flow_rep_node_keys;
  using directional::geometry::flow_rep_detail::
      transaction_keeps_protected_endpoint_degrees;
  FlowRepNodeKeys nodeKeys;
  ASSERT_EQ(directional::geometry::FlowRepSelectionFailureCode::None,
            resolve_flow_rep_node_keys(
                arcs, {0, 1, 2, 3, 4},
                directional::geometry::flow_rep_detail::embedded_endpoint_key,
                nodeKeys));
  const auto protectedDegrees =
      directional::geometry::flow_rep_detail::protected_endpoint_degrees(
          arcs, {0, 1, 2, 3}, nodeKeys);
  ASSERT_EQ(1U, protectedDegrees.size());
  EXPECT_FALSE(transaction_keeps_protected_endpoint_degrees(
      {0}, {}, protectedDegrees, nodeKeys));
  EXPECT_TRUE(transaction_keeps_protected_endpoint_degrees(
      {3}, {}, protectedDegrees, nodeKeys));
  EXPECT_TRUE(transaction_keeps_protected_endpoint_degrees(
      {0}, {4}, protectedDegrees, nodeKeys));
  EXPECT_FALSE(transaction_keeps_protected_endpoint_degrees(
      {}, {4}, protectedDegrees, nodeKeys));
  EXPECT_FALSE(transaction_keeps_protected_endpoint_degrees(
      {3}, {4}, protectedDegrees, nodeKeys));
}

TEST(FlowRepStrandsPhase15,
     SelectionChecksEndpointDegreesOfTheTransactionOnly) {
  // 2,000 three-arm stars and 2,000 detached arcs: 8,000 transactions.
  // Recounting the endpoint degrees of the whole active network for each
  // transaction reads about 10^8 endpoints; the net change of a transaction
  // reads two (RA-202).
  constexpr int stars = 2000;
  std::vector<FlowRepArc> arcs;
  for (int star = 0; star < stars; ++star) {
    const double x = 10.0 * star;
    arcs.push_back(arc(static_cast<int>(arcs.size()), x, 0.0, x + 1.0, 0.0));
    arcs.push_back(arc(static_cast<int>(arcs.size()), x, 0.0, x, 1.0));
    arcs.push_back(arc(static_cast<int>(arcs.size()), x, 0.0, x - 1.0, 0.0));
    arcs.push_back(
        arc(static_cast<int>(arcs.size()), x + 3.0, 5.0, x + 4.0, 5.0));
  }
  FlowRepSparseOptions options;
  options.requireCoverageEvidence = false;
  options.requireCycleEvidence = false;
  options.requireCompleteProvenance = false;

  const auto start = std::chrono::steady_clock::now();
  const FlowRepSparseNetwork network =
      directional::geometry::select_sparse_flow_rep_network(arcs, {}, {},
                                                            options);
  const double seconds =
      std::chrono::duration<double>(std::chrono::steady_clock::now() - start)
          .count();

  EXPECT_EQ(4 * stars, network.attemptedStrandTransactions);
  EXPECT_EQ(3 * stars, network.rejectedStrandTransactions);
  EXPECT_LT(seconds, 2.0);
}

namespace {

using directional::authority::ExactSourceEdgePoint;
using directional::authority::ExactSourceFacePoint;
using directional::authority::ExactSourcePoint;
using directional::authority::FieldExactRational;

ExactSourcePoint exact_provenance_edge_point(const int first, const int second,
                                             const FieldExactRational &parameter) {
  const std::size_t extent = 16U;
  const auto a = directional::authority::SourceVertexId::from_index(first, extent);
  const auto b = directional::authority::SourceVertexId::from_index(second, extent);
  return ExactSourceEdgePoint{
      directional::authority::SourceEdgeTopologyKey::make(a.value(), b.value())
          .value(),
      parameter};
}

FieldExactRational exact_ratio(const std::int64_t numerator,
                               const std::int64_t denominator) {
  return FieldExactRational::from_ratio(numerator, denominator).value();
}

FieldExactRational exact_binary64_value(const double value) {
  return FieldExactRational::from_double_exact(value).value();
}

FlowRepArc exact_provenance_arc(const Eigen::RowVector3d &startBarycentric,
                                const Eigen::RowVector3d &endBarycentric) {
  FlowRepArc arc;
  arc.id = 0;
  arc.sourceFace = 9;
  arc.sourceTopologyRegion = test_topology_region_id(3);
  arc.sourceIsolationSheet = test_isolation_sheet_id(5);
  arc.proposalId = 0;
  arc.proposalSide = 0;
  arc.proposalBoundarySegment = 0;
  arc.startBarycentric = startBarycentric;
  arc.endBarycentric = endBarycentric;
  return arc;
}

} // namespace

TEST(FlowRepExactProvenance, NearZeroExactDistinctEndpointsAreValid) {
  // Edge points 3 * 2^-55 apart whose binary64 positions are identical.
  FlowRepArc arc = exact_provenance_arc({0.5, 0.5, 0.0}, {0.5, 0.5, 0.0});
  arc.start = Eigen::RowVector3d(0.5, 0.5, 0.0);
  arc.end = arc.start;
  const FieldExactRational half = exact_ratio(1, 2);
  const FieldExactRational nudged =
      half + exact_binary64_value(std::ldexp(3.0, -55));
  arc.startExactPoint = exact_provenance_edge_point(3, 10, half);
  arc.endExactPoint = exact_provenance_edge_point(3, 10, nudged);
  ASSERT_NE(*arc.startExactPoint, *arc.endExactPoint);
  EXPECT_TRUE(directional::geometry::flow_rep_detail::arc_has_complete_provenance(arc));
}

TEST(FlowRepExactProvenance, TrulyCoincidentExactEndpointsAreRefused) {
  // Both exact points are the same edge point. The binary64 positions differ,
  // so only the exact comparison can refuse the arc.
  FlowRepArc arc = exact_provenance_arc({0.5, 0.5, 0.0}, {0.4, 0.6, 0.0});
  arc.start = Eigen::RowVector3d(0.0, 0.0, 0.0);
  arc.end = Eigen::RowVector3d(1.0, 0.0, 0.0);
  arc.startExactPoint = exact_provenance_edge_point(3, 10, exact_ratio(1, 2));
  arc.endExactPoint = exact_provenance_edge_point(3, 10, exact_ratio(1, 2));
  EXPECT_FALSE(directional::geometry::flow_rep_detail::arc_has_complete_provenance(arc));
}

TEST(FlowRepExactProvenance, FloatingOnlyCoincidentEndpointsAreRefused) {
  FlowRepArc arc = exact_provenance_arc({0.5, 0.5, 0.0}, {0.5, 0.5, 0.0});
  arc.start = Eigen::RowVector3d(0.5, 0.5, 0.0);
  arc.end = arc.start;
  EXPECT_FALSE(directional::geometry::flow_rep_detail::arc_has_complete_provenance(arc));
}

TEST(FlowRepExactProvenance, FloatingOnlyEndpointsOneUlpApartAreValid) {
  const double next = std::nextafter(0.5, 1.0);
  FlowRepArc arc = exact_provenance_arc({0.5, 0.5, 0.0}, {next, 0.5, 0.0});
  arc.start = Eigen::RowVector3d(0.5, 0.5, 0.0);
  arc.end = Eigen::RowVector3d(next, 0.5, 0.0);
  EXPECT_TRUE(directional::geometry::flow_rep_detail::arc_has_complete_provenance(arc));
}

TEST(FlowRepExactProvenance, ExactEdgeParameterOutsideRangeIsRefused) {
  // The binary64 barycentric of the end point is valid. Only the exact
  // parameter 3/2 lies outside the edge, so only the exact check can refuse.
  FlowRepArc arc = exact_provenance_arc({0.5, 0.5, 0.0}, {0.0, 1.0, 0.0});
  arc.start = Eigen::RowVector3d(0.5, 0.5, 0.0);
  arc.end = Eigen::RowVector3d(0.0, 1.0, 0.0);
  arc.startExactPoint = exact_provenance_edge_point(3, 10, exact_ratio(1, 2));
  arc.endExactPoint = exact_provenance_edge_point(3, 10, exact_ratio(3, 2));
  EXPECT_FALSE(directional::geometry::flow_rep_detail::arc_has_complete_provenance(arc));
}

TEST(FlowRepExactProvenance, ExactFaceWeightSumOffOneIsRefused) {
  // The binary64 weights sum to one, but the exact weights sum to 1 + 2^-60.
  const auto face = directional::authority::SourceFaceTopologyKey::make(
      {directional::authority::SourceVertexId::from_index(3, 16U).value(),
       directional::authority::SourceVertexId::from_index(10, 16U).value(),
       directional::authority::SourceVertexId::from_index(11, 16U).value()});
  const FieldExactRational half = exact_ratio(1, 2);
  const FieldExactRational tiny = exact_binary64_value(std::ldexp(1.0, -60));
  FlowRepArc arc = exact_provenance_arc({0.5, 0.5, 0.0},
                                        {0.5, 0.5, std::ldexp(1.0, -60)});
  arc.start = Eigen::RowVector3d(0.5, 0.5, 0.0);
  arc.end = arc.start;
  arc.startExactPoint = exact_provenance_edge_point(3, 10, half);
  arc.endExactPoint = ExactSourceFacePoint{face.value(), {half, half, tiny}};
  EXPECT_FALSE(directional::geometry::flow_rep_detail::arc_has_complete_provenance(arc));
}

namespace {

// Same-face arc whose chart points (x, y) are the exact binary64 values of the
// given coordinates; barycentric is (1 - x - y, x, y) in corner order.
FlowRepArc exact_chart_crossing_arc(const double x0, const double y0,
                                    const double x1, const double y1) {
  const auto exact_bary = [](const double x, const double y) {
    const FieldExactRational one = FieldExactRational::from_integer(1);
    return std::array<FieldExactRational, 3>{
        one - exact_binary64_value(x) - exact_binary64_value(y),
        exact_binary64_value(x), exact_binary64_value(y)};
  };
  FlowRepArc arc = exact_provenance_arc({1.0 - x0 - y0, x0, y0},
                                        {1.0 - x1 - y1, x1, y1});
  arc.startExactBarycentric = exact_bary(x0, y0);
  arc.endExactBarycentric = exact_bary(x1, y1);
  return arc;
}

// The same arc with exact carriers removed, so the binary64 rule decides.
FlowRepArc without_exact_carriers(FlowRepArc arc) {
  arc.startExactBarycentric.reset();
  arc.endExactBarycentric.reset();
  return arc;
}

} // namespace

TEST(FlowRepExactProvenance, ExactChartCrossingIsDetectedWhereBinary64Misses) {
  // b crosses a at x = 0.2 + 1e-9, which is 2.5e-9 along a. The binary64 rule
  // uses a 1e-8 parameter band and misses it; the exact chart does not.
  const FlowRepArc a = exact_chart_crossing_arc(0.2, 0.2, 0.6, 0.2);
  const FlowRepArc b = exact_chart_crossing_arc(0.2 + 1.0e-9, 0.1,
                                                0.2 + 1.0e-9, 0.3);
  EXPECT_FALSE(directional::geometry::flow_rep_detail::segments_cross_2d(
      without_exact_carriers(a), without_exact_carriers(b)));
  EXPECT_TRUE(directional::geometry::flow_rep_detail::segments_cross_2d(a, b));
  EXPECT_TRUE(directional::geometry::flow_rep_detail::segments_cross_2d(b, a));
  EXPECT_TRUE(directional::geometry::flow_rep_detail::segments_cross_2d(a, b, true));
}

TEST(FlowRepExactProvenance, ExactChartCrossingNearEndpointIsDetected) {
  // b straddles a at y = 0.2 - 1e-9 to 0.5 near x = 0.4: an interior crossing
  // whose parameter on b, about 3.3e-9, lies inside the binary64 1e-8 band.
  const FlowRepArc a = exact_chart_crossing_arc(0.2, 0.2, 0.6, 0.2);
  const FlowRepArc b = exact_chart_crossing_arc(0.4, 0.2 - 1.0e-9, 0.4, 0.5);
  EXPECT_FALSE(directional::geometry::flow_rep_detail::segments_cross_2d(
      without_exact_carriers(a), without_exact_carriers(b)));
  EXPECT_TRUE(directional::geometry::flow_rep_detail::segments_cross_2d(a, b));
}

TEST(FlowRepExactProvenance, ExactTJunctionIsNotACrossing) {
  // Interior endpoint of b lies exactly on a: not a proper crossing.
  const FlowRepArc a = exact_chart_crossing_arc(0.2, 0.2, 0.6, 0.2);
  const FlowRepArc b = exact_chart_crossing_arc(0.4, 0.2, 0.4, 0.5);
  EXPECT_FALSE(directional::geometry::flow_rep_detail::segments_cross_2d(a, b));
  EXPECT_FALSE(directional::geometry::flow_rep_detail::segments_cross_2d(a, b, true));
  EXPECT_FALSE(directional::geometry::flow_rep_detail::segments_cross_2d(b, a));
}

TEST(FlowRepExactProvenance, ExactCollinearSharedEndpointFollowsCountFlag) {
  // Touching at the shared endpoint 0.4: excluded by the shared-endpoint guard
  // when shared endpoints are not counted, and a closed-segment contact when
  // they are.
  const FlowRepArc a = exact_chart_crossing_arc(0.2, 0.2, 0.4, 0.2);
  const FlowRepArc b = exact_chart_crossing_arc(0.4, 0.2, 0.6, 0.2);
  EXPECT_FALSE(directional::geometry::flow_rep_detail::segments_cross_2d(a, b, false));
  EXPECT_TRUE(directional::geometry::flow_rep_detail::segments_cross_2d(a, b, true));
}

TEST(FlowRepExactProvenance, ExactCollinearOverlapAndGapAreClassified) {
  const FlowRepArc a = exact_chart_crossing_arc(0.2, 0.2, 0.6, 0.2);
  const FlowRepArc overlap = exact_chart_crossing_arc(0.4, 0.2, 0.8, 0.2);
  const FlowRepArc gap = exact_chart_crossing_arc(0.7, 0.2, 0.9, 0.2);
  const FlowRepArc parallel = exact_chart_crossing_arc(0.2, 0.3, 0.6, 0.3);
  EXPECT_TRUE(directional::geometry::flow_rep_detail::segments_cross_2d(a, overlap));
  EXPECT_TRUE(directional::geometry::flow_rep_detail::segments_cross_2d(a, overlap, true));
  EXPECT_FALSE(directional::geometry::flow_rep_detail::segments_cross_2d(a, gap));
  EXPECT_FALSE(directional::geometry::flow_rep_detail::segments_cross_2d(a, parallel));
}

TEST(FlowRepExactProvenance, MixedCarriedPairUsesBinary64Rule) {
  // Only one arc carries exact barycentrics: the pair keeps the binary64 rule.
  const FlowRepArc a = exact_chart_crossing_arc(0.2, 0.2, 0.6, 0.2);
  const FlowRepArc b = without_exact_carriers(exact_chart_crossing_arc(
      0.2 + 1.0e-9, 0.1, 0.2 + 1.0e-9, 0.3));
  EXPECT_FALSE(directional::geometry::flow_rep_detail::segments_cross_2d(a, b));
}

namespace {

using directional::geometry::FlowRepAffinityCue;

// Faces 0 = (origin, a, c0) and 1 = (origin, b, c1). An arc from corner 0 to
// corner 1 of a face has exact world tangent a on face 0 and b on face 1.
struct TangentPairMesh {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
};

TangentPairMesh tangent_pair_mesh(const std::array<double, 3> &a,
                                  const std::array<double, 3> &b) {
  TangentPairMesh mesh;
  mesh.vertices.resize(5, 3);
  mesh.vertices << 0.0, 0.0, 0.0, a[0], a[1], a[2], 0.0, 0.0, 1.0, b[0], b[1],
      b[2], 1.0, 0.0, 0.0;
  mesh.faces.resize(2, 3);
  mesh.faces << 0, 1, 2, 0, 3, 4;
  return mesh;
}

// Arc from corner 0 to corner 1 of a tangent-pair face, ending at the binary64
// point end, with exact barycentrics (1, 0, 0) and (0, 1, 0).
FlowRepArc tangent_pair_arc(const int id, const int face, const int family,
                            const std::array<double, 3> &end) {
  const FieldExactRational zero = FieldExactRational::from_integer(0);
  const FieldExactRational one = FieldExactRational::from_integer(1);
  FlowRepArc arc;
  arc.id = id;
  arc.sourceFace = face;
  arc.family = family;
  arc.start = Eigen::RowVector3d::Zero();
  arc.end = Eigen::RowVector3d(end[0], end[1], end[2]);
  arc.startBarycentric = Eigen::RowVector3d(1.0, 0.0, 0.0);
  arc.endBarycentric = Eigen::RowVector3d(0.0, 1.0, 0.0);
  arc.startExactBarycentric =
      std::array<FieldExactRational, 3>{one, zero, zero};
  arc.endExactBarycentric = std::array<FieldExactRational, 3>{zero, one, zero};
  return arc;
}

} // namespace

// The exact tie at 1/4 cannot occur for nonzero tangents: 16 (a.b)^2 = |a|^2 |b|^2
// would give |a x b|^2 = 15 (a.b)^2, and 15 k^2 is never a sum of three
// integer squares. The 1/4 tests therefore use pairs one exact step either side.

TEST(FlowRepExactProvenance, ExactQuarterThresholdOneStepBelowIsOrthogonal) {
  // |a|^2 = 13, |b|^2 = 5, a.b = 2: 16 * 2^2 - 13 * 5 = -1, so |cos| < 1/4.
  const TangentPairMesh mesh =
      tangent_pair_mesh({-3.0, -2.0, 0.0}, {0.0, -1.0, -2.0});
  const FlowRepArc a = tangent_pair_arc(0, 0, 0, {-3.0, -2.0, 0.0});
  const FlowRepArc b = tangent_pair_arc(1, 1, 1, {0.0, -1.0, -2.0});
  const auto affinity = directional::geometry::compute_flow_rep_affinity(
      a, b, mesh.vertices, mesh.faces);
  EXPECT_EQ(FlowRepAffinityCue::OrthogonalJunction, affinity.cue);
  EXPECT_DOUBLE_EQ(-2.0, affinity.score);
}

TEST(FlowRepExactProvenance, ExactQuarterThresholdOneStepAboveIsNotOrthogonal) {
  // |a|^2 = 13, |b|^2 = 11, a.b = -3: 16 * 3^2 - 13 * 11 = +1, so |cos| > 1/4.
  const TangentPairMesh mesh =
      tangent_pair_mesh({-3.0, -2.0, 0.0}, {-1.0, 3.0, -1.0});
  const FlowRepArc a = tangent_pair_arc(0, 0, 0, {-3.0, -2.0, 0.0});
  const FlowRepArc b = tangent_pair_arc(1, 1, 1, {-1.0, 3.0, -1.0});
  const auto affinity = directional::geometry::compute_flow_rep_affinity(
      a, b, mesh.vertices, mesh.faces);
  EXPECT_EQ(FlowRepAffinityCue::None, affinity.cue);
  EXPECT_DOUBLE_EQ(0.0, affinity.score);
}

TEST(FlowRepExactProvenance, FloatingOnlyQuarterTieIsNotOrthogonal) {
  // Without exact carriers the binary64 rule decides. The computed parallelism
  // of (1, 0, 0) and (1, sqrt(15) rounded, 0) is exactly 0.25, which is not
  // below 0.25.
  FlowRepArc a;
  a.id = 0;
  a.family = 0;
  a.end = Eigen::RowVector3d(1.0, 0.0, 0.0);
  FlowRepArc b;
  b.id = 1;
  b.family = 1;
  b.end = Eigen::RowVector3d(1.0, 3.872983346207417, 0.0);
  EXPECT_EQ(FlowRepAffinityCue::None,
            directional::geometry::compute_flow_rep_affinity(a, b).cue);
}

TEST(FlowRepExactProvenance, ExactHalfThresholdTieIsParallel) {
  // a = (-4, -4, 0), b = (-4, 0, -4): |a|^2 = |b|^2 = 32, a.b = 16, so
  // 4 * 16^2 = 32 * 32 and |cos| is exactly 1/2, the threshold. The binary64
  // value is 0.4999999999999999, below the threshold: the exact decision
  // differs from the binary64 rule (see MixedCarriedTangentPairUsesBinary64Rule).
  const TangentPairMesh mesh =
      tangent_pair_mesh({-4.0, -4.0, 0.0}, {-4.0, 0.0, -4.0});
  const FlowRepArc a = tangent_pair_arc(0, 0, 0, {-4.0, -4.0, 0.0});
  const FlowRepArc b = tangent_pair_arc(1, 1, 0, {-4.0, 0.0, -4.0});
  directional::geometry::FlowRepSparseOptions options;
  options.parallelDotThreshold = 0.5;
  const auto affinity = directional::geometry::compute_flow_rep_affinity(
      a, b, mesh.vertices, mesh.faces, options);
  EXPECT_EQ(FlowRepAffinityCue::ParallelAdjacent, affinity.cue);
  EXPECT_NEAR(1.5, affinity.score, 1.0e-12);
}

TEST(FlowRepExactProvenance, ExactHalfThresholdOneStepAboveIsParallel) {
  // a = (-1, -1, -1), b = (-1, 0, 0): |a|^2 = 3, |b|^2 = 1, a.b = 1:
  // 4 * 1^2 - 3 * 1 = +1, so |cos| > 1/2.
  const TangentPairMesh mesh =
      tangent_pair_mesh({-1.0, -1.0, -1.0}, {-1.0, 0.0, 0.0});
  const FlowRepArc a = tangent_pair_arc(0, 0, 0, {-1.0, -1.0, -1.0});
  const FlowRepArc b = tangent_pair_arc(1, 1, 0, {-1.0, 0.0, 0.0});
  directional::geometry::FlowRepSparseOptions options;
  options.parallelDotThreshold = 0.5;
  EXPECT_EQ(FlowRepAffinityCue::ParallelAdjacent,
            directional::geometry::compute_flow_rep_affinity(
                a, b, mesh.vertices, mesh.faces, options)
                .cue);
}

TEST(FlowRepExactProvenance, ExactHalfThresholdOneStepBelowIsNotParallel) {
  // a = (-2, -1, 0), b = (0, -1, 0): |a|^2 = 5, |b|^2 = 1, a.b = 1:
  // 4 * 1^2 - 5 * 1 = -1, so |cos| < 1/2.
  const TangentPairMesh mesh =
      tangent_pair_mesh({-2.0, -1.0, 0.0}, {0.0, -1.0, 0.0});
  const FlowRepArc a = tangent_pair_arc(0, 0, 0, {-2.0, -1.0, 0.0});
  const FlowRepArc b = tangent_pair_arc(1, 1, 0, {0.0, -1.0, 0.0});
  directional::geometry::FlowRepSparseOptions options;
  options.parallelDotThreshold = 0.5;
  EXPECT_EQ(FlowRepAffinityCue::None,
            directional::geometry::compute_flow_rep_affinity(
                a, b, mesh.vertices, mesh.faces, options)
                .cue);
}

TEST(FlowRepExactProvenance, MixedCarriedTangentPairUsesBinary64Rule) {
  // Only the first arc carries exact barycentrics, so the binary64 value
  // 0.4999999999999999 decides and is below 1/2.
  const TangentPairMesh mesh =
      tangent_pair_mesh({-4.0, -4.0, 0.0}, {-4.0, 0.0, -4.0});
  const FlowRepArc a = tangent_pair_arc(0, 0, 0, {-4.0, -4.0, 0.0});
  const FlowRepArc b =
      without_exact_carriers(tangent_pair_arc(1, 1, 0, {-4.0, 0.0, -4.0}));
  directional::geometry::FlowRepSparseOptions options;
  options.parallelDotThreshold = 0.5;
  EXPECT_EQ(FlowRepAffinityCue::None,
            directional::geometry::compute_flow_rep_affinity(
                a, b, mesh.vertices, mesh.faces, options)
                .cue);
}

TEST(FlowRepExactProvenance, ExactZeroTangentKeepsZeroParallelism) {
  // The first arc's endpoints share one exact barycentric, so its exact tangent
  // is zero. Its parallelism is 0, which is below 1/4 as in the binary64 rule.
  const TangentPairMesh mesh = tangent_pair_mesh({1.0, 0.0, 0.0}, {0.0, 0.0, 1.0});
  FlowRepArc a = tangent_pair_arc(0, 0, 0, {0.0, 0.0, 0.0});
  a.endBarycentric = Eigen::RowVector3d(1.0, 0.0, 0.0);
  a.endExactBarycentric = std::array<FieldExactRational, 3>{
      FieldExactRational::from_integer(1), FieldExactRational::from_integer(0),
      FieldExactRational::from_integer(0)};
  const FlowRepArc b = tangent_pair_arc(1, 1, 1, {0.0, 0.0, 1.0});
  EXPECT_EQ(FlowRepAffinityCue::OrthogonalJunction,
            directional::geometry::compute_flow_rep_affinity(
                a, b, mesh.vertices, mesh.faces)
                .cue);
}

TEST(FlowRepExactProvenance, AllPairsOverloadDecidesThresholdsExactly) {
  const TangentPairMesh mesh =
      tangent_pair_mesh({-4.0, -4.0, 0.0}, {-4.0, 0.0, -4.0});
  const std::vector<FlowRepArc> arcs = {
      tangent_pair_arc(0, 0, 0, {-4.0, -4.0, 0.0}),
      tangent_pair_arc(1, 1, 0, {-4.0, 0.0, -4.0})};
  directional::geometry::FlowRepSparseOptions options;
  options.parallelDotThreshold = 0.5;
  const auto affinities = directional::geometry::compute_flow_rep_affinities(
      arcs, mesh.vertices, mesh.faces, options);
  ASSERT_EQ(1U, affinities.size());
  EXPECT_EQ(FlowRepAffinityCue::ParallelAdjacent, affinities[0].cue);
}

namespace {

// An arc whose endpoints carry exact points; the binary64 coordinates are the
// given start coordinate and an end at x = 1.
FlowRepArc endpoint_identity_arc(const ExactSourcePoint &start,
                                 const ExactSourcePoint &end,
                                 const double startCoordinate,
                                 const int sourceFace) {
  FlowRepArc arc = exact_provenance_arc(Eigen::RowVector3d(0.5, 0.5, 0.0),
                                        Eigen::RowVector3d(0.0, 0.5, 0.5));
  arc.sourceFace = sourceFace;
  arc.start = Eigen::RowVector3d(startCoordinate, 0.0, 0.0);
  arc.end = Eigen::RowVector3d(1.0, 0.0, 0.0);
  arc.startExactPoint = start;
  arc.endExactPoint = end;
  return arc;
}

} // namespace

TEST(FlowRepExactProvenance, ThreeExactNodesWithIdenticalBinary64StayDistinctEndpoints) {
  using directional::geometry::flow_rep_detail::arcs_adjacent;
  using directional::geometry::flow_rep_detail::endpoints_meet;
  // 0.5 - 2^-55, 0.5 and 0.5 + 2^-54 are pairwise 2^-55 and 2^-54 apart and all
  // round to the same binary64 value 0.5.
  ASSERT_EQ(0.5, 0.5 - std::ldexp(1.0, -55));
  ASSERT_EQ(0.5, 0.5 + std::ldexp(1.0, -54));
  const FieldExactRational center = exact_binary64_value(0.5);
  const FlowRepArc low = endpoint_identity_arc(
      exact_provenance_edge_point(3, 10, center - exact_ratio(1, 1LL << 55)),
      exact_provenance_edge_point(12, 13, exact_ratio(1, 8)), 0.5, 9);
  const FlowRepArc mid = endpoint_identity_arc(
      exact_provenance_edge_point(3, 10, center),
      exact_provenance_edge_point(12, 13, exact_ratio(1, 4)), 0.5, 9);
  const FlowRepArc high = endpoint_identity_arc(
      exact_provenance_edge_point(3, 10, center + exact_ratio(1, 1LL << 54)),
      exact_provenance_edge_point(12, 13, exact_ratio(1, 2)), 0.5, 9);
  EXPECT_FALSE(endpoints_meet(low, true, mid, true));
  EXPECT_FALSE(endpoints_meet(mid, true, high, true));
  EXPECT_FALSE(endpoints_meet(low, true, high, true));
  EXPECT_FALSE(arcs_adjacent(low, mid, 1.0e-8));
  EXPECT_FALSE(arcs_adjacent(mid, high, 1.0e-8));
  EXPECT_FALSE(arcs_adjacent(low, high, 1.0e-8));
  EXPECT_TRUE(endpoints_meet(mid, true, mid, true));
}

TEST(FlowRepExactProvenance, SameEdgePointFromTwoFacesIsOneEndpointWithoutDistance) {
  using directional::geometry::flow_rep_detail::arcs_adjacent;
  using directional::geometry::flow_rep_detail::endpoints_meet;
  // The starts are 1e-6 apart in binary64 but are the same exact edge point
  // reached from two faces: one endpoint, no distance threshold.
  const ExactSourcePoint shared = exact_provenance_edge_point(3, 10, exact_ratio(1, 3));
  const FlowRepArc a = endpoint_identity_arc(
      shared, exact_provenance_edge_point(12, 13, exact_ratio(1, 8)), 0.3333, 9);
  const FlowRepArc b = endpoint_identity_arc(
      shared, exact_provenance_edge_point(12, 13, exact_ratio(1, 4)), 0.3333 + 1.0e-6, 10);
  // Far binary64 ends: the end pair cannot supply the adjacency.
  FlowRepArc farEnd = b;
  farEnd.end = Eigen::RowVector3d(5.0, 0.0, 0.0);
  EXPECT_TRUE(endpoints_meet(a, true, farEnd, true));
  EXPECT_TRUE(arcs_adjacent(a, farEnd, 1.0e-8));
  EXPECT_TRUE(endpoints_meet(a, true, b, true));
  EXPECT_TRUE(arcs_adjacent(a, b, 1.0e-8));
}

TEST(FlowRepExactProvenance, ExactlyDistinctCarriedEndpointsWithinDistanceAreNotAdjacent) {
  using directional::geometry::flow_rep_detail::arcs_adjacent;
  using directional::geometry::flow_rep_detail::endpoints_meet;
  // Exactly 1e-9 apart: inside the 1e-8 distance rule, but exactly distinct.
  const FlowRepArc a = endpoint_identity_arc(
      exact_provenance_edge_point(3, 10, exact_ratio(1, 3)),
      exact_provenance_edge_point(12, 13, exact_ratio(1, 8)), 0.3333333333, 9);
  const FlowRepArc b = endpoint_identity_arc(
      exact_provenance_edge_point(3, 10,
                                  exact_ratio(1, 3) + exact_ratio(1, 1000000000)),
      exact_provenance_edge_point(12, 13, exact_ratio(1, 4)), 0.3333333343, 9);
  EXPECT_FALSE(endpoints_meet(a, true, b, true));
  EXPECT_FALSE(arcs_adjacent(a, b, 1.0e-8));
}

TEST(FlowRepExactProvenance, FloatingOnlyEndpointsKeepTheDistanceRule) {
  using directional::geometry::flow_rep_detail::arcs_adjacent;
  FlowRepArc a = exact_provenance_arc(Eigen::RowVector3d(0.5, 0.5, 0.0),
                                      Eigen::RowVector3d(0.0, 0.5, 0.5));
  a.start = Eigen::RowVector3d(0.3, 0.0, 0.0);
  a.end = Eigen::RowVector3d(1.0, 0.0, 0.0);
  FlowRepArc near = a;
  near.start = Eigen::RowVector3d(0.3 + 1.0e-9, 0.0, 0.0);
  FlowRepArc far = a;
  far.start = Eigen::RowVector3d(0.3 + 1.0e-6, 0.0, 0.0);
  far.end = Eigen::RowVector3d(5.0, 0.0, 0.0);
  EXPECT_TRUE(arcs_adjacent(a, near, 1.0e-8));
  EXPECT_FALSE(arcs_adjacent(a, far, 1.0e-8));
}

TEST(FlowRepExactProvenance, MixedCarriedEndpointPairKeepsTheDistanceRule) {
  using directional::geometry::flow_rep_detail::arcs_adjacent;
  const FlowRepArc carried = endpoint_identity_arc(
      exact_provenance_edge_point(3, 10, exact_ratio(1, 3)),
      exact_provenance_edge_point(12, 13, exact_ratio(1, 8)), 0.3333, 9);
  FlowRepArc floating = exact_provenance_arc(Eigen::RowVector3d(0.5, 0.5, 0.0),
                                             Eigen::RowVector3d(0.0, 0.5, 0.5));
  floating.start = Eigen::RowVector3d(0.3333 + 1.0e-9, 0.0, 0.0);
  floating.end = Eigen::RowVector3d(5.0, 0.0, 0.0);
  FlowRepArc farFloating = floating;
  farFloating.start = Eigen::RowVector3d(0.3333 + 1.0e-6, 0.0, 0.0);
  EXPECT_TRUE(arcs_adjacent(carried, floating, 1.0e-8));
  EXPECT_FALSE(arcs_adjacent(carried, farFloating, 1.0e-8));
}

TEST(FlowRepExactProvenance, ExactNonzeroBarycentricIsNotOnEdgeAtBinary64Zero) {
  using directional::geometry::flow_rep_detail::hard_rail_local_edge;
  // The start's edge-0 barycentric is exactly 2^-60, which binary64 stores as
  // 0.0 and the tolerance rule would classify as on edge 0.
  FlowRepArc arc = exact_provenance_arc(Eigen::RowVector3d(0.0, 0.5, 0.5),
                                        Eigen::RowVector3d(0.0, 0.25, 0.75));
  const FieldExactRational half = exact_binary64_value(0.5);
  arc.startExactBarycentric = std::array<FieldExactRational, 3>{
      exact_ratio(1, 1LL << 60), half, half - exact_ratio(1, 1LL << 60)};
  arc.endExactBarycentric = std::array<FieldExactRational, 3>{
      exact_ratio(0, 1), exact_ratio(1, 4), exact_ratio(3, 4)};
  EXPECT_EQ(-1, hard_rail_local_edge(arc));
}

TEST(FlowRepExactProvenance, ExactZeroBarycentricIsOnEdgeAboveBinary64Tolerance) {
  using directional::geometry::flow_rep_detail::hard_rail_local_edge;
  // Edge-1 barycentrics are exactly zero at both ends, but the binary64 start
  // value 1e-8 is beyond the 1e-10 tolerance rule.
  FlowRepArc arc = exact_provenance_arc(Eigen::RowVector3d(0.5, 1.0e-8, 0.5 - 1.0e-8),
                                        Eigen::RowVector3d(0.5, 0.0, 0.5));
  const FieldExactRational half = exact_binary64_value(0.5);
  arc.startExactBarycentric = std::array<FieldExactRational, 3>{
      half, exact_ratio(0, 1), half};
  arc.endExactBarycentric = std::array<FieldExactRational, 3>{
      half, exact_ratio(0, 1), half};
  EXPECT_EQ(1, hard_rail_local_edge(arc));
}

TEST(FlowRepExactProvenance, FloatingOnlyLocalEdgeKeepsTheToleranceRule) {
  using directional::geometry::flow_rep_detail::hard_rail_local_edge;
  FlowRepArc arc = exact_provenance_arc(Eigen::RowVector3d(1.0e-11, 0.5, 0.5),
                                        Eigen::RowVector3d(0.0, 0.25, 0.75));
  EXPECT_EQ(0, hard_rail_local_edge(arc));
  arc.startBarycentric = Eigen::RowVector3d(1.0e-9, 0.5, 0.5 - 1.0e-9);
  EXPECT_EQ(-1, hard_rail_local_edge(arc));
}

TEST(FlowRepExactProvenance, ExactlyDistinctEndpointsWithEqualBinary64AreNotDegenerate) {
  using directional::geometry::flow_rep_detail::arc_endpoints_degenerate;
  // One triangle with corners (0,0,0), (1,0,0), (0,1,0). The two exact
  // barycentrics differ by 2^-60 along the edge, far below the 1e-8 tolerance,
  // and their binary64 positions are identical.
  const Eigen::MatrixXi faces = (Eigen::MatrixXi(1, 3) << 0, 1, 2).finished();
  const Eigen::MatrixXd vertices =
      (Eigen::MatrixXd(3, 3) << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0)
          .finished();
  FlowRepArc arc = exact_provenance_arc(Eigen::RowVector3d(0.5, 0.5, 0.0),
                                        Eigen::RowVector3d(0.5, 0.5, 0.0));
  arc.sourceFace = 0;
  arc.start = Eigen::RowVector3d(0.5, 0.5, 0.0);
  arc.end = Eigen::RowVector3d(0.5, 0.5, 0.0);
  const FieldExactRational half = exact_binary64_value(0.5);
  const FieldExactRational sliver = exact_ratio(1, 1LL << 60);
  arc.startExactBarycentric = std::array<FieldExactRational, 3>{
      half, half, exact_ratio(0, 1)};
  arc.endExactBarycentric = std::array<FieldExactRational, 3>{
      half, half - sliver, sliver};
  EXPECT_FALSE(arc_endpoints_degenerate(arc, faces, vertices, 1.0e-8));
  arc.endExactBarycentric = arc.startExactBarycentric;
  EXPECT_TRUE(arc_endpoints_degenerate(arc, faces, vertices, 1.0e-8));
}

TEST(FlowRepExactProvenance, FloatingOnlyEndpointsKeepTheToleranceDegeneracy) {
  using directional::geometry::flow_rep_detail::arc_endpoints_degenerate;
  const Eigen::MatrixXi faces = (Eigen::MatrixXi(1, 3) << 0, 1, 2).finished();
  const Eigen::MatrixXd vertices =
      (Eigen::MatrixXd(3, 3) << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0)
          .finished();
  FlowRepArc arc = exact_provenance_arc(Eigen::RowVector3d(0.5, 0.5, 0.0),
                                        Eigen::RowVector3d(0.5, 0.5, 0.0));
  arc.sourceFace = 0;
  arc.start = Eigen::RowVector3d(0.5, 0.5, 0.0);
  arc.end = Eigen::RowVector3d(0.5, 0.5, 0.0);
  EXPECT_TRUE(arc_endpoints_degenerate(arc, faces, vertices, 1.0e-8));
  arc.end = Eigen::RowVector3d(0.5 + 1.0e-6, 0.5, 0.0);
  EXPECT_FALSE(arc_endpoints_degenerate(arc, faces, vertices, 1.0e-8));
}

TEST(FlowRepExactProvenance, ExactDistanceBeyondToleranceIsNotNearVertex) {
  using directional::geometry::flow_rep_detail::nearest_face_corner_vertex;
  // Corners (0,0,0), (1,0,0), (0,1,0). The exact endpoint (tolerance + 2^-90,
  // 0, 0) is beyond the tolerance, while its binary64 position (tolerance, 0,
  // 0) lies exactly on it.
  const Eigen::MatrixXi faces = (Eigen::MatrixXi(1, 3) << 0, 1, 2).finished();
  const Eigen::MatrixXd vertices =
      (Eigen::MatrixXd(3, 3) << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0)
          .finished();
  const double tolerance = 1.0e-8;
  FlowRepArc arc = exact_provenance_arc(Eigen::RowVector3d(1.0 - tolerance, tolerance, 0.0),
                                        Eigen::RowVector3d(0.5, 0.5, 0.0));
  arc.sourceFace = 0;
  arc.start = Eigen::RowVector3d(tolerance, 0.0, 0.0);
  const FieldExactRational edge =
      exact_binary64_value(tolerance) + exact_binary64_value(std::ldexp(1.0, -90));
  arc.startExactBarycentric = std::array<FieldExactRational, 3>{
      exact_ratio(1, 1) - edge, edge, exact_ratio(0, 1)};
  EXPECT_EQ(-1, nearest_face_corner_vertex(arc, true, faces, vertices, tolerance));
  // Exactly at the tolerance the gate is inclusive.
  const FieldExactRational onTolerance = exact_binary64_value(tolerance);
  arc.startExactBarycentric = std::array<FieldExactRational, 3>{
      exact_ratio(1, 1) - onTolerance, onTolerance, exact_ratio(0, 1)};
  EXPECT_EQ(0, nearest_face_corner_vertex(arc, true, faces, vertices, tolerance));
}

TEST(FlowRepExactProvenance, ExactDistanceTieGoesToSmallerExactCorner) {
  using directional::geometry::flow_rep_detail::nearest_face_corner_vertex;
  // The midpoint (0.5, 0.5, 0) is exactly equidistant from corners 1 (1,0,0)
  // and 2 (0,1,0). Binary64 keeps the first corner in numbering order (1); the
  // exact tie goes to the smaller exact corner coordinates, (0,1,0), vertex 2.
  const Eigen::MatrixXi faces = (Eigen::MatrixXi(1, 3) << 0, 1, 2).finished();
  const Eigen::MatrixXd vertices =
      (Eigen::MatrixXd(3, 3) << 5.0, 5.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0)
          .finished();
  FlowRepArc arc = exact_provenance_arc(Eigen::RowVector3d(0.0, 0.5, 0.5),
                                        Eigen::RowVector3d(0.0, 0.5, 0.5));
  arc.sourceFace = 0;
  arc.start = Eigen::RowVector3d(0.5, 0.5, 0.0);
  arc.startExactBarycentric = std::array<FieldExactRational, 3>{
      exact_ratio(0, 1), exact_ratio(1, 2), exact_ratio(1, 2)};
  EXPECT_EQ(2, nearest_face_corner_vertex(arc, true, faces, vertices, 1.0));
  arc.startExactBarycentric.reset();
  EXPECT_EQ(1, nearest_face_corner_vertex(arc, true, faces, vertices, 1.0));
}

namespace {

using directional::geometry::FlowRepSelectionFailureCode;
using directional::geometry::flow_rep_detail::FlowRepNodeKey;
using directional::geometry::flow_rep_detail::FlowRepNodeKeys;
using directional::geometry::flow_rep_detail::embedded_endpoint_key;
using directional::geometry::flow_rep_detail::resolve_flow_rep_node_keys;
using directional::geometry::flow_rep_detail::endpoint_occurrence;
using directional::geometry::flow_rep_detail::FlowRepEndpointNodeTable;

// Arc whose binary64 start is (0.5, 0.5, 0) for every arc of a test, so the
// legacy endpoint key is shared and only the exact points can tell nodes apart.
FlowRepArc exact_node_arc(const int id, const int face) {
  FlowRepArc arc = exact_provenance_arc({0.5, 0.5, 0.0}, {0.25, 0.75, 0.0});
  arc.id = id;
  arc.sourceFace = face;
  arc.start = Eigen::RowVector3d(0.5, 0.5, 0.0);
  arc.end = Eigen::RowVector3d(0.25, 0.75, 0.0);
  return arc;
}

ExactSourcePoint exact_node_point(const double offsetUnits) {
  return exact_provenance_edge_point(
      3, 10,
      exact_ratio(1, 2) +
          exact_binary64_value(std::ldexp(offsetUnits, -55)));
}

} // namespace

TEST(FlowRepExactProvenance, ExactNodesThreeTimesTwoToMinus55ApartStayDistinct) {
  // Start points at offsets 0, 3 * 2^-55 and 6 * 2^-55 share one binary64
  // position. Their common end point is one exact node.
  std::vector<FlowRepArc> arcs;
  for (int index = 0; index < 3; ++index) {
    arcs.push_back(exact_node_arc(index, 9));
    arcs.back().startExactPoint = exact_node_point(3.0 * index);
    arcs.back().endExactPoint = exact_provenance_edge_point(7, 12, exact_ratio(1, 4));
  }
  FlowRepNodeKeys keys;
  ASSERT_EQ(FlowRepSelectionFailureCode::None,
            resolve_flow_rep_node_keys(arcs, {0, 1, 2}, embedded_endpoint_key,
                                       keys));
  std::set<FlowRepNodeKey> starts;
  for (int index = 0; index < 3; ++index) {
    starts.insert(keys.at({index, true}));
    EXPECT_EQ(keys.at({0, false}), keys.at({index, false}));
  }
  EXPECT_EQ(3U, starts.size());
}

TEST(FlowRepExactProvenance, SameEdgePointFromTwoFacesIsOneNode) {
  std::vector<FlowRepArc> arcs = {exact_node_arc(0, 9), exact_node_arc(1, 4)};
  for (FlowRepArc &arc : arcs) {
    arc.startExactPoint = exact_node_point(0.0);
    arc.endExactPoint = exact_provenance_edge_point(7, 12, exact_ratio(1, 4));
  }
  FlowRepNodeKeys keys;
  ASSERT_EQ(FlowRepSelectionFailureCode::None,
            resolve_flow_rep_node_keys(arcs, {0, 1}, embedded_endpoint_key,
                                       keys));
  EXPECT_EQ(keys.at({0, true}), keys.at({1, true}));
}

TEST(FlowRepExactProvenance, UncarriedEndpointJoinsTheOnlyCarriedNodeAtItsKey) {
  std::vector<FlowRepArc> arcs = {exact_node_arc(0, 9), exact_node_arc(1, 9)};
  arcs[0].startExactPoint = exact_node_point(0.0);
  FlowRepNodeKeys keys;
  ASSERT_EQ(FlowRepSelectionFailureCode::None,
            resolve_flow_rep_node_keys(arcs, {0, 1}, embedded_endpoint_key,
                                       keys));
  EXPECT_EQ(keys.at({0, true}), keys.at({1, true}));
  EXPECT_TRUE(keys.at({1, true}).exact.has_value());
}

TEST(FlowRepExactProvenance, UncarriedEndpointAtTwoCarriedNodesIsRefused) {
  // Two distinct exact nodes share the uncarried endpoint's legacy key, so the
  // uncarried endpoint cannot be assigned to either one.
  std::vector<FlowRepArc> arcs = {exact_node_arc(0, 9), exact_node_arc(1, 9),
                                  exact_node_arc(2, 9)};
  arcs[0].startExactPoint = exact_node_point(0.0);
  arcs[1].startExactPoint = exact_node_point(3.0);
  FlowRepNodeKeys keys;
  EXPECT_EQ(FlowRepSelectionFailureCode::InvalidArcIdentity,
            resolve_flow_rep_node_keys(arcs, {0, 1, 2}, embedded_endpoint_key,
                                       keys));
}

namespace {

FlowRepArc identity_arc(const int id,
                        const std::optional<ExactSourcePoint> &startExact) {
  FlowRepArc arc = exact_node_arc(id, 9);
  arc.startExactPoint = startExact;
  return arc;
}

} // namespace

TEST(FlowRepExactProvenance, ExactNodesThreeTimesTwoToMinus55ApartHaveSeparateDegrees) {
  // The two starts share one binary64 position and legacy key but are distinct
  // exact nodes, so each has degree one. The shared exact end has degree two.
  std::vector<FlowRepArc> arcs = {identity_arc(0, exact_node_point(0.0)),
                                  identity_arc(1, exact_node_point(3.0))};
  for (FlowRepArc &arc : arcs) {
    arc.endExactPoint = exact_provenance_edge_point(7, 12, exact_ratio(1, 4));
  }
  FlowRepEndpointNodeTable table;
  for (const FlowRepArc &arc : arcs) {
    table.add(endpoint_occurrence(arc, true));
    table.add(endpoint_occurrence(arc, false));
  }
  int degree = -1;
  ASSERT_EQ(FlowRepSelectionFailureCode::None,
            table.degree(endpoint_occurrence(arcs[0], true), degree));
  EXPECT_EQ(1, degree);
  ASSERT_EQ(FlowRepSelectionFailureCode::None,
            table.degree(endpoint_occurrence(arcs[1], true), degree));
  EXPECT_EQ(1, degree);
  ASSERT_EQ(FlowRepSelectionFailureCode::None,
            table.degree(endpoint_occurrence(arcs[0], false), degree));
  EXPECT_EQ(2, degree);
}

TEST(FlowRepExactProvenance, CarriedAndUncarriedEndpointJoinInEitherOrder) {
  // The uncarried start has the carried start's legacy key and joins its node
  // whichever occurrence is inserted first.
  for (const auto &order :
       {std::vector<int>{0, 1}, std::vector<int>{1, 0}}) {
    const std::vector<FlowRepArc> arcs = {identity_arc(0, exact_node_point(0.0)),
                                          identity_arc(1, std::nullopt)};
    FlowRepEndpointNodeTable table;
    for (const int index : order) {
      table.add(endpoint_occurrence(arcs[static_cast<std::size_t>(index)], true));
    }
    FlowRepNodeKey carriedNode;
    FlowRepNodeKey uncarriedNode;
    ASSERT_EQ(FlowRepSelectionFailureCode::None,
              table.node(endpoint_occurrence(arcs[0], true), carriedNode));
    ASSERT_EQ(FlowRepSelectionFailureCode::None,
              table.node(endpoint_occurrence(arcs[1], true), uncarriedNode));
    EXPECT_TRUE(uncarriedNode.exact.has_value());
    EXPECT_EQ(carriedNode, uncarriedNode);
    int carriedDegree = -1;
    int uncarriedDegree = -1;
    ASSERT_EQ(FlowRepSelectionFailureCode::None,
              table.degree(endpoint_occurrence(arcs[0], true), carriedDegree));
    ASSERT_EQ(FlowRepSelectionFailureCode::None,
              table.degree(endpoint_occurrence(arcs[1], true), uncarriedDegree));
    EXPECT_EQ(2, carriedDegree);
    EXPECT_EQ(2, uncarriedDegree);
  }
}

TEST(FlowRepExactProvenance, TwoCarriedAndOneUncarriedEndpointIsRefusedInEveryOrder) {
  // The uncarried start cannot join either of two exact nodes behind one legacy
  // key, so every query refuses whatever the insertion order.
  std::vector<int> order = {0, 1, 2};
  do {
    const std::vector<FlowRepArc> arcs = {identity_arc(0, exact_node_point(0.0)),
                                          identity_arc(1, exact_node_point(3.0)),
                                          identity_arc(2, std::nullopt)};
    FlowRepEndpointNodeTable table;
    for (const int index : order) {
      table.add(endpoint_occurrence(arcs[static_cast<std::size_t>(index)], true));
    }
    for (const FlowRepArc &arc : arcs) {
      FlowRepNodeKey key;
      int count = -1;
      EXPECT_EQ(FlowRepSelectionFailureCode::InvalidArcIdentity,
                table.node(endpoint_occurrence(arc, true), key));
      EXPECT_EQ(FlowRepSelectionFailureCode::InvalidArcIdentity,
                table.degree(endpoint_occurrence(arc, true), count));
    }
  } while (std::next_permutation(order.begin(), order.end()));
}

TEST(FlowRepExactProvenance, UncarriedOnlyDegreesMatchLegacyCounting) {
  // Three starts share one legacy key and the fourth starts elsewhere; all four
  // ends share one legacy key. Hand-derived: start degrees 3, 3, 3, 1 and end
  // degree 4, which the legacy per-key count also gives.
  std::vector<FlowRepArc> arcs = {identity_arc(0, std::nullopt),
                                  identity_arc(1, std::nullopt),
                                  identity_arc(2, std::nullopt),
                                  identity_arc(3, std::nullopt)};
  arcs[3].start = Eigen::RowVector3d(0.1, 0.2, 0.7);
  std::map<std::uint64_t, int> legacyCount;
  FlowRepEndpointNodeTable table;
  for (const FlowRepArc &arc : arcs) {
    for (const bool start : {true, false}) {
      ++legacyCount[embedded_endpoint_key(arc, start)];
      table.add(endpoint_occurrence(arc, start));
    }
  }
  const std::vector<int> expectedStartDegrees = {3, 3, 3, 1};
  for (std::size_t index = 0; index < arcs.size(); ++index) {
    int startDegree = -1;
    ASSERT_EQ(FlowRepSelectionFailureCode::None,
              table.degree(endpoint_occurrence(arcs[index], true), startDegree));
    EXPECT_EQ(expectedStartDegrees[index], startDegree);
    EXPECT_EQ(legacyCount.at(embedded_endpoint_key(arcs[index], true)),
              startDegree);
    int endDegree = -1;
    ASSERT_EQ(FlowRepSelectionFailureCode::None,
              table.degree(endpoint_occurrence(arcs[index], false), endDegree));
    EXPECT_EQ(4, endDegree);
  }
}

// The coverage tracker must equal the brute-force coverage maximum after every
// activation change, including rollbacks of multi-update transactions. Arc and
// sample classes (face, region) leave each sample a few compatible arcs, so
// toggling can empty a sample's candidates (infinite maximum) and refill it
// (finite maximum). The test requires both kinds of state to occur.
TEST(FlowRepStrandsPhase15, CoverageMaxTrackerMatchesBruteForceAcrossTransactions) {
  using directional::geometry::flow_rep_detail::CoverageMaxTracker;
  using directional::geometry::flow_rep_detail::build_coverage_index;
  using directional::geometry::flow_rep_detail::coverage_max_distance;

  std::uint64_t state = 0x9E3779B97F4A7C15ULL;
  const auto next = [&state]() {
    state ^= state << 13U;
    state ^= state >> 7U;
    state ^= state << 17U;
    return state;
  };
  const auto unit = [&next]() {
    return static_cast<double>(next() % 1000000U) / 1000000.0;
  };

  constexpr int arcCount = 48;
  constexpr int sampleCount = 40;
  std::vector<FlowRepArc> arcs;
  for (int id = 0; id < arcCount; ++id) {
    const double x0 = unit();
    const double y0 = unit();
    const double x1 = unit();
    const double y1 = unit();
    FlowRepArc value = arc(id, x0, y0, x1, y1, 0);
    value.sourceFace = id % 3;
    value.sourceTopologyRegion = test_topology_region_id(1 + (id / 3) % 3);
    value.sourceIsolationSheet = test_isolation_sheet_id(2);
    arcs.push_back(value);
  }
  std::vector<FlowRepCoverageSample> samples;
  for (int index = 0; index < sampleCount; ++index) {
    const double x = unit();
    const double y = unit();
    FlowRepCoverageSample sample;
    sample.position << x, y, 0.0;
    sample.sourceFace = index % 3;
    sample.sourceTopologyRegion = test_topology_region_id(1 + (index / 3) % 3);
    sample.sourceIsolationSheet = test_isolation_sheet_id(2);
    sample.targetSize = 0.2 + unit();
    samples.push_back(sample);
  }

  const auto brute = [&](const std::vector<unsigned char> &flags) {
    std::vector<int> activeIds;
    for (int id = 0; id < arcCount; ++id) {
      if (flags[static_cast<std::size_t>(id)] != 0) {
        activeIds.push_back(id);
      }
    }
    return coverage_max_distance(arcs, activeIds, samples);
  };

  std::vector<unsigned char> flags(arcCount, 0);
  for (int id = 0; id < arcCount; ++id) {
    flags[static_cast<std::size_t>(id)] = next() % 5U < 3U ? 1 : 0;
  }
  const auto index = build_coverage_index(arcs, samples);
  CoverageMaxTracker tracker(index, flags);
  int finiteStates = 0;
  int infiniteStates = 0;
  const auto check_state = [&](const std::string &label) {
    const double expected = brute(flags);
    EXPECT_EQ(expected, coverage_max_distance(index, flags)) << label;
    EXPECT_EQ(expected, tracker.maximum()) << label;
    (std::isfinite(expected) ? finiteStates : infiniteStates) += 1;
  };
  check_state("initial");
  for (int step = 0; step < 300; ++step) {
    const std::vector<unsigned char> before = flags;
    const int updates = 1 + static_cast<int>(next() % 2U);
    for (int update = 0; update < updates; ++update) {
      std::vector<int> changed;
      const int toggles = 1 + static_cast<int>(next() % 4U);
      for (int toggle = 0; toggle < toggles; ++toggle) {
        const int id = static_cast<int>(next() % arcCount);
        flags[static_cast<std::size_t>(id)] =
            flags[static_cast<std::size_t>(id)] != 0 ? 0 : 1;
        changed.push_back(id);
      }
      tracker.update(flags, changed);
      check_state("update at step " + std::to_string(step));
    }
    if (next() % 2U == 0U) {
      tracker.commit();
    } else {
      flags = before;
      tracker.rollback();
      check_state("rollback at step " + std::to_string(step));
    }
  }
  EXPECT_GT(finiteStates, 0);
  EXPECT_GT(infiniteStates, 0);
}

TEST(FlowRepStrandsPhase15, CoverageMaxTrackerWithoutSamplesIsZero) {
  using directional::geometry::flow_rep_detail::CoverageMaxTracker;
  using directional::geometry::flow_rep_detail::build_coverage_index;

  const std::vector<FlowRepArc> arcs = {arc(0, 0.0, 0.0, 1.0, 1.0, 0)};
  std::vector<unsigned char> flags = {1};
  const auto index = build_coverage_index(arcs, {});
  CoverageMaxTracker tracker(index, flags);
  EXPECT_EQ(0.0, tracker.maximum());
  flags[0] = 0;
  tracker.update(flags, {0});
  EXPECT_EQ(0.0, tracker.maximum());
}
