#include <directional/core/TriMesh.h>
#include <directional/geometry/RegionFillFragments.h>
#include <directional/geometry/RegionFillTriangulation.h>
#include <directional/geometry/RegionQuadSupport.h>
#include <directional/geometry/SeamReciprocityCertificate.h>
#include <directional/geometry/AssembledQuadMeshGeometry.h>
#include <directional/geometry/RegionQuadMeshChain.h>
#include <directional/geometry/CertifiedQuadComplexAssembly.h>
#include <directional/geometry/RegionSquareMap.h>
#include <directional/geometry/SurfaceCellTracing.h>
#include <directional/io/ReadOBJ.h>
#include <directional/pipeline/RemeshPipeline.h>
#include <directional/validation/MeshValidator.h>
#include <directional/visualization/SurfaceCellTracingDisplay.h>

#include <Eigen/Eigenvalues>

#include "TestFixturePaths.h"
#include "../src/geometry/GlobalConformityBaselineSupport.h"

#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <numbers>
#include <numeric>
#include <optional>
#include <random>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <thread>
#include <tuple>
#include <utility>
#include <variant>
#include <vector>

namespace {

directional::pipeline::RemeshOptions surface_cell_options(const int stopAfterStage) {
  directional::pipeline::RemeshOptions options;
  options.backend = directional::pipeline::RemeshBackend::SurfaceCells;
  options.surfaceCells.enabled = true;
  options.surfaceCells.fallbackPolicy =
      directional::pipeline::SurfaceCellFallbackPolicy::Fail;
  options.surfaceCells.allowSourceGridRecovery = false;
  options.surfaceCells.retainIntermediateGeometry = true;
  options.surfaceCells.injectFailureAfterStage = stopAfterStage;
  options.parallelizeComponents = false;
  return options;
}

struct FixtureRun {
  directional::TriMesh mesh;
  directional::pipeline::RemeshResult result;
};

// chainRimSchedules keeps the pipeline's rail facts. A positive perturbation turns each
// face's cross by up to that many degrees, smoothly over x, a field that differs from the upload.
FixtureRun run_fixture(const std::string &name, const bool chainRimSchedules = false,
                       const double perturbationDegrees = 0.0) {
  FixtureRun run;
  const auto stem = directional::tests::benchmark_fixture_path("milestone-g/" + name);
  if (!directional::readOBJ(stem.string() + ".obj", run.mesh)) {
    throw std::runtime_error("Failed to read fixture " + name);
  }
  std::ifstream stream(stem.string() + ".rawfield");
  int degree = 0;
  int faces = 0;
  if (!(stream >> degree >> faces) || degree != 4 || faces != run.mesh.F.rows()) {
    throw std::runtime_error("Invalid rawfield for " + name);
  }
  Eigen::MatrixXd raw(faces, 12);
  for (int face = 0; face < faces; ++face) {
    for (int column = 0; column < 12; ++column) stream >> raw(face, column);
  }
  if (perturbationDegrees != 0.0) {
    const double minX = run.mesh.V.col(0).minCoeff();
    const double extentX = run.mesh.V.col(0).maxCoeff() - minX;
    for (int face = 0; face < faces; ++face) {
      const Eigen::Vector3d a = run.mesh.V.row(run.mesh.F(face, 0)).transpose();
      const Eigen::Vector3d b = run.mesh.V.row(run.mesh.F(face, 1)).transpose();
      const Eigen::Vector3d c = run.mesh.V.row(run.mesh.F(face, 2)).transpose();
      const Eigen::Vector3d normal = (b - a).cross(c - a).normalized();
      const double centroidX = (a.x() + b.x() + c.x()) / 3.0;
      const double angle = perturbationDegrees * std::numbers::pi / 180.0 *
                           std::sin(2.0 * std::numbers::pi * (centroidX - minX) / extentX);
      for (int branch = 0; branch < 4; ++branch) {
        const Eigen::Vector3d v = raw.block<1, 3>(face, 3 * branch).transpose();
        const Eigen::Vector3d turned =
            std::cos(angle) * v + std::sin(angle) * normal.cross(v);
        raw.block<1, 3>(face, 3 * branch) = turned.transpose();
      }
    }
  }
  auto options = surface_cell_options(-1);
  options.surfaceCells.chainRimSchedules = chainRimSchedules;
  run.result = directional::pipeline::remesh_from_raw_cross_field(
      run.mesh.V, run.mesh.F, raw, options);
  return run;
}

// An eight-triangle fan whose cross turns by half a turn around vertex 0: a
// +1/2 singularity, outside the index range that A3 singularity ports cover.
FixtureRun run_half_index_singularity_fan() {
  constexpr int ring = 8;
  FixtureRun run;
  Eigen::MatrixXd vertices(ring + 1, 3);
  vertices.row(0) << 0.0, 0.0, 0.0;
  for (int i = 0; i < ring; ++i) {
    const double angle = 2.0 * std::numbers::pi * i / ring;
    vertices.row(i + 1) << std::cos(angle), std::sin(angle), 0.0;
  }
  Eigen::MatrixXi faces(ring, 3);
  for (int i = 0; i < ring; ++i) faces.row(i) << 0, 1 + i, 1 + (i + 1) % ring;
  run.mesh.set_mesh(vertices, faces);
  Eigen::MatrixXd raw(ring, 12);
  for (int face = 0; face < ring; ++face) {
    const Eigen::RowVector3d center =
        (vertices.row(faces(face, 0)) + vertices.row(faces(face, 1)) +
         vertices.row(faces(face, 2))) / 3.0;
    const double turn = 0.5 * std::atan2(center[1], center[0]);
    for (int branch = 0; branch < 4; ++branch) {
      const double angle = turn + branch * std::numbers::pi / 2.0;
      raw(face, 3 * branch) = std::cos(angle);
      raw(face, 3 * branch + 1) = std::sin(angle);
      raw(face, 3 * branch + 2) = 0.0;
    }
  }
  run.result = directional::pipeline::remesh_from_raw_cross_field(
      run.mesh.V, run.mesh.F, raw, surface_cell_options(-1));
  return run;
}

directional::visualization::SurfaceCellTracingDisplay display_of(const FixtureRun &run) {
  const auto &context = run.result.surfaceCellContext;
  return directional::visualization::surface_cell_tracing_display(
      run.mesh.V, run.mesh.F, run.result.diagnostics,
      context.hasTraceNetwork ? &context.productSnapshots.traceNetwork : nullptr);
}

bool has_face(const directional::visualization::SurfaceCellTracingDisplay &display,
              const Eigen::MatrixXd &V, const Eigen::MatrixXi &F,
              const Eigen::Index row) {
  for (Eigen::Index face = 0; face < display.stopFaces.rows(); ++face) {
    bool same = true;
    for (int corner = 0; corner < 3; ++corner) {
      same = same && display.stopFaceVertices.row(display.stopFaces(face, corner)) ==
                         V.row(F(row, corner));
    }
    if (same) return true;
  }
  return false;
}

bool has_vertex(const directional::visualization::SurfaceCellTracingDisplay &display,
                const Eigen::RowVector3d &point) {
  for (Eigen::Index row = 0; row < display.stopVertices.rows(); ++row) {
    if (display.stopVertices.row(row) == point) return true;
  }
  return false;
}

Eigen::Index face_row_of(const Eigen::MatrixXi &F, std::array<std::size_t, 3> corners) {
  std::sort(corners.begin(), corners.end());
  for (Eigen::Index face = 0; face < F.rows(); ++face) {
    std::array<std::size_t, 3> key{static_cast<std::size_t>(F(face, 0)),
                                   static_cast<std::size_t>(F(face, 1)),
                                   static_cast<std::size_t>(F(face, 2))};
    std::sort(key.begin(), key.end());
    if (key == corners) return face;
  }
  return -1;
}

bool has_edge(const directional::visualization::SurfaceCellTracingDisplay &display,
              const Eigen::MatrixXd &V, std::size_t a, std::size_t b) {
  const Eigen::RowVector3d pa = V.row(static_cast<Eigen::Index>(a));
  const Eigen::RowVector3d pb = V.row(static_cast<Eigen::Index>(b));
  for (Eigen::Index edge = 0; edge < display.stopEdges.rows(); ++edge) {
    const Eigen::RowVector3d start = display.stopEdgePoints.row(display.stopEdges(edge, 0));
    const Eigen::RowVector3d end = display.stopEdgePoints.row(display.stopEdges(edge, 1));
    if ((start == pa && end == pb) || (start == pb && end == pa)) return true;
  }
  return false;
}

template <std::size_t N>
std::string indices_or_dash(const std::optional<std::array<std::size_t, N>> &value) {
  if (!value.has_value()) return "-";
  std::string text;
  for (std::size_t i = 0; i < N; ++i) {
    if (i > 0) text += ",";
    text += std::to_string((*value)[i]);
  }
  return text;
}

} // namespace

TEST(SurfaceCellTracingDisplay, StopLocationShowsWhatEachStageReported) {
  // Quad tracing (A4) rejects genus_two at a face.
  const FixtureRun genus = run_fixture("genus_two");
  const auto *failure =
      genus.result.surfaceCellContext.productSnapshots.traceNetwork.phaseFront.rejection();
  ASSERT_NE(nullptr, failure) << genus.result.diagnostics.terminalFailureStage;
  ASSERT_GE(failure->face, 0);
  const auto genusDisplay = display_of(genus);
  EXPECT_TRUE(has_face(genusDisplay, genus.mesh.V, genus.mesh.F, failure->face));
  const std::string reason =
      directional::geometry::surface_phase_front_failure_reason_name(failure->reason);
  EXPECT_TRUE(std::any_of(genusDisplay.stopNotes.begin(), genusDisplay.stopNotes.end(),
                          [&](const std::string &note) {
                            return note.find(reason) != std::string::npos;
                          }));

  // The field-transport atlas rejects a +1/2 singularity at its source vertex.
  // (mechanical_feature passes the atlas once A3 decides exact ties exactly.)
  const FixtureRun singular = run_half_index_singularity_fan();
  const auto &vertexLocus = singular.result.diagnostics.terminalFailureLocus;
  ASSERT_TRUE(vertexLocus.sourceVertex.has_value())
      << singular.result.diagnostics.terminalFailureStage;
  EXPECT_EQ(0U, *vertexLocus.sourceVertex);
  EXPECT_EQ("InvalidSingularityMetadata",
            singular.result.diagnostics.terminalFailureDetailCode);
  const auto singularDisplay = display_of(singular);
  EXPECT_TRUE(has_vertex(singularDisplay,
                         singular.mesh.V.row(static_cast<Eigen::Index>(
                             *vertexLocus.sourceVertex))));

  // Whichever stage stops sphere_prescribed, the display shows every source
  // locus that stage reported.
  const FixtureRun sphere = run_fixture("sphere_prescribed");
  const auto &sphereDiagnostics = sphere.result.diagnostics;
  const auto &sphereLocus = sphereDiagnostics.terminalFailureLocus;
  ASSERT_NE("None", sphereDiagnostics.terminalFailureCode)
      << sphereDiagnostics.terminalFailureStage;
  std::cout << "SphereDisplayStop stage=" << sphereDiagnostics.terminalFailureStage
            << " code=" << sphereDiagnostics.terminalFailureCode
            << " sourceFace=" << indices_or_dash(sphereLocus.sourceFace)
            << " relatedSourceFace=" << indices_or_dash(sphereLocus.relatedSourceFace)
            << " sourceEdge=" << indices_or_dash(sphereLocus.sourceEdge)
            << " sourceVertex="
            << (sphereLocus.sourceVertex ? std::to_string(*sphereLocus.sourceVertex)
                                         : std::string("-"))
            << '\n';
  std::cout << "SphereDisplayStopDetail detail=" << sphereDiagnostics.terminalFailureDetailCode
            << " firstInvalidStage=" << sphereDiagnostics.surfaceCellFirstInvalidProducerStage
            << " firstInvalidReason=" << sphereDiagnostics.surfaceCellFirstInvalidProducerReason
            << '\n';
  std::cout << "SphereCompletionFailure detail="
            << sphere.result.surfaceCellContext.completionFailure << '\n';
  {
    // Recorded witness of the route the sphere took after its plan was built:
    // the authoritative phase-front outcome and the plan regions it was
    // offered. Output only; nothing here is asserted.
    const auto &context = sphere.result.surfaceCellContext;
    const auto flag = [](const bool value) { return value ? 1 : 0; };
    std::string phaseFront = "NotRetained";
    if (context.hasTraceNetwork) {
      const auto &front = context.productSnapshots.traceNetwork.phaseFront;
      if (front.is_not_applicable()) {
        phaseFront = "NotApplicable";
      } else if (front.produced_product() != nullptr) {
        phaseFront = "Produced";
      } else if (const auto *rejection = front.rejection(); rejection != nullptr) {
        phaseFront = std::string("Rejected:") +
                     directional::geometry::surface_phase_front_failure_reason_name(
                         rejection->reason);
      }
    }
    std::cout << "SphereRoute producerDisposition="
              << sphereDiagnostics.surfaceCellAuthoritativeProducerDisposition
              << " phaseFront=" << phaseFront << " uniformDeclined="
              << flag(sphereDiagnostics.surfaceCellUniformPhaseFrontProducerDeclined)
              << " periodicDeclined="
              << flag(sphereDiagnostics.surfaceCellPeriodicPhaseFrontProducerDeclined)
              << " boundedDiskDeclined="
              << flag(sphereDiagnostics.surfaceCellBoundedDiskPhaseFrontProducerDeclined)
              << " seeds=" << context.productSnapshots.traceNetwork.seeds.size()
              << " traces=" << context.productSnapshots.traceNetwork.traces.size()
              << '\n';
    const auto &plan = context.productSnapshots.globalTopologyPlan;
    if (!plan.has_value()) {
      std::cout << "SpherePlan retained=0\n";
    } else {
      std::array<int, 3> arcKinds{0, 0, 0};
      for (const auto &arc : plan->arcs()) {
        const auto kind = static_cast<std::size_t>(arc.kind);
        if (kind < arcKinds.size()) ++arcKinds[kind];
      }
      std::cout << "SpherePlan retained=1 arcs=" << plan->arcs().size()
                << " mandatory=" << arcKinds[0] << " trace=" << arcKinds[1]
                << " cut=" << arcKinds[2] << " regions=" << plan->regions().size()
                << " certificates=" << plan->region_certificates().size() << '\n';
      for (const auto &region : plan->regions()) {
        std::set<std::size_t> walkNodes;
        std::map<std::size_t, int> arcUses;
        std::array<int, 3> kinds{0, 0, 0};
        int missingArcs = 0;
        for (const auto &oriented : region.boundary) {
          const auto *arc = plan->find_arc(oriented.arc);
          if (arc == nullptr) {
            ++missingArcs;
            continue;
          }
          ++arcUses[oriented.arc.index()];
          walkNodes.insert(
              (oriented.orientation == directional::authority::Orientation::Forward
                   ? arc->firstNode
                   : arc->secondNode)
                  .index());
          const auto kind = static_cast<std::size_t>(arc->kind);
          if (kind < kinds.size()) ++kinds[kind];
        }
        int repeatedArcs = 0;
        for (const auto &use : arcUses) repeatedArcs += flag(use.second > 1);
        std::cout << "SpherePlanRegion region=" << region.id.index()
                  << " boundaryArcs=" << region.boundary.size()
                  << " walkNodes=" << walkNodes.size() << " repeatedArcs=" << repeatedArcs
                  << " missingArcs=" << missingArcs << " mandatory=" << kinds[0]
                  << " trace=" << kinds[1] << " cut=" << kinds[2]
                  << " sourceFaces=" << region.sourceFaces.size();
        const auto *certificate = plan->find_region_certificate(region.id);
        if (certificate == nullptr) {
          std::cout << " certificate=-";
        } else {
          std::cout << " disc=" << flag(certificate->proves_disc_topology())
                    << " interiorSingularityFree="
                    << flag(certificate->interiorSingularityFree)
                    << " boundarySingularities="
                    << certificate->boundarySingularities.size();
        }
        std::cout << '\n';
      }
    }
  }
  {
    // Recorded census of the complex the completion stage received (the
    // retained simplification output) and of the arrangement before it, plus
    // the input cell named by the first rejecting boundary audit. Output
    // only; nothing here is asserted.
    const auto &context = sphere.result.surfaceCellContext;
    const auto flag = [](const bool value) { return value ? 1 : 0; };
    const auto census = [&](const char *name, const bool retained,
                            const directional::geometry::SurfaceCellComplex &complex) {
      int closed = 0, disk = 0, cutCellDisk = 0, bridgeExcursion = 0, supportOnly = 0;
      int multiCycle = 0, oddBounded = 0, repeatedNode = 0, sameCellTwin = 0;
      int diskWithRepeatedNode = 0, invalidHalfedges = 0;
      const auto halfedgeCount = static_cast<int>(complex.halfedges.size());
      for (const auto &cell : complex.cells) {
        closed += flag(cell.closed);
        disk += flag(cell.disk);
        cutCellDisk += flag(cell.cutCellDisk);
        bridgeExcursion += flag(cell.bridgeExcursion);
        supportOnly += flag(cell.supportOnlyCycle);
        multiCycle += flag(cell.boundaryComponentCount > 1);
        oddBounded += flag(!cell.boundaryCycle && cell.halfedges.size() % 2U != 0U);
        std::set<int> nodes;
        bool repeated = false;
        bool twinInCell = false;
        for (const int id : cell.halfedges) {
          if (id < 0 || id >= halfedgeCount) {
            ++invalidHalfedges;
            continue;
          }
          const auto &edge = complex.halfedges[static_cast<std::size_t>(id)];
          repeated = !nodes.insert(edge.from).second || repeated;
          twinInCell = twinInCell ||
                       (edge.twin >= 0 && edge.twin < halfedgeCount &&
                        complex.halfedges[static_cast<std::size_t>(edge.twin)].cell ==
                            edge.cell);
        }
        repeatedNode += flag(repeated);
        sameCellTwin += flag(twinInCell);
        diskWithRepeatedNode += flag(cell.disk && repeated);
      }
      std::cout << "SphereCompletionInput complex=" << name
                << " retained=" << flag(retained) << " nodes=" << complex.nodes.size()
                << " halfedges=" << complex.halfedges.size()
                << " cells=" << complex.cells.size() << " closed=" << closed
                << " disk=" << disk << " cutCellDisk=" << cutCellDisk
                << " bridgeExcursion=" << bridgeExcursion
                << " supportOnlyCycle=" << supportOnly << " multiCycle=" << multiCycle
                << " oddBounded=" << oddBounded << " repeatedNodeCells=" << repeatedNode
                << " sameCellTwinCells=" << sameCellTwin
                << " diskWithRepeatedNode=" << diskWithRepeatedNode
                << " invalidHalfedges=" << invalidHalfedges << '\n';
    };
    census("arrangement", context.hasArrangement, context.productSnapshots.arrangement);
    census("simplified", context.hasSimplifiedComplex, context.simplifiedComplex);
    std::cout << "SphereSimplification candidates=" << context.simplificationCandidateCount
              << " healingCandidates="
              << context.simplificationTopologyHealingCandidateCount
              << " committed=" << context.simplificationCommitted
              << " rejected=" << context.simplificationRejected
              << " transactions=" << context.simplificationTransactions.size()
              << " oddBeforeRepair=" << context.completionOddCellsBeforeRepair << '\n';
    const auto &audit = context.completionDomainIdentityAudit;
    std::cout << "SphereCompletionAudit present="
              << flag(context.hasCompletionDomainIdentityAudit) << " failure="
              << directional::geometry::surface_cell_domain_identity_failure_name(
                     audit.failure)
              << " cell=" << audit.cellId << " halfedge=" << audit.halfedgeId
              << " node=" << audit.nodeId << " sourceFace=" << audit.sourceFace << '\n';
    const auto &input = context.simplifiedComplex;
    if (context.hasCompletionDomainIdentityAudit && context.hasSimplifiedComplex &&
        audit.cellId >= 0 && audit.cellId < static_cast<int>(input.cells.size()) &&
        input.cells[static_cast<std::size_t>(audit.cellId)].id == audit.cellId) {
      const auto &cell = input.cells[static_cast<std::size_t>(audit.cellId)];
      const auto halfedgeCount = static_cast<int>(input.halfedges.size());
      const auto bridgeTwin = [&](const int id) {
        const auto &edge = input.halfedges[static_cast<std::size_t>(id)];
        return edge.twin >= 0 && edge.twin < halfedgeCount &&
               input.halfedges[static_cast<std::size_t>(edge.twin)].cell == cell.id;
      };
      std::set<int> nodes;
      int auditedNodeOccurrences = 0;
      int sameCellTwinHalfedges = 0;
      for (const int id : cell.halfedges) {
        if (id < 0 || id >= halfedgeCount) continue;
        const auto &edge = input.halfedges[static_cast<std::size_t>(id)];
        nodes.insert(edge.from);
        auditedNodeOccurrences += flag(edge.from == audit.nodeId);
        sameCellTwinHalfedges += flag(bridgeTwin(id));
      }
      std::cout << "SphereAuditedInputCell cell=" << cell.id
                << " halfedges=" << cell.halfedges.size()
                << " distinctNodes=" << nodes.size()
                << " auditedNodeOccurrences=" << auditedNodeOccurrences
                << " boundaryCycle=" << flag(cell.boundaryCycle)
                << " closed=" << flag(cell.closed) << " disk=" << flag(cell.disk)
                << " cutCellDisk=" << flag(cell.cutCellDisk)
                << " bridgeExcursion=" << flag(cell.bridgeExcursion)
                << " supportOnlyCycle=" << flag(cell.supportOnlyCycle)
                << " components=" << cell.boundaryComponentCount
                << " cycleOffsets=" << cell.boundaryCycleOffsets.size()
                << " euler=" << cell.eulerCharacteristic
                << " sameCellTwinHalfedges=" << sameCellTwinHalfedges << " region="
                << (cell.sourceTopologyRegion.has_value()
                        ? std::to_string(cell.sourceTopologyRegion->index())
                        : std::string("-"))
                << '\n';
      for (const int id : cell.halfedges) {
        if (id < 0 || id >= halfedgeCount || !bridgeTwin(id)) continue;
        const auto &edge = input.halfedges[static_cast<std::size_t>(id)];
        if (edge.twin < id) continue;
        std::cout << "SphereAuditedBridge halfedge=" << id << " twin=" << edge.twin
                  << " from=" << edge.from << " to=" << edge.to
                  << " family=" << edge.family
                  << " layoutSupport=" << flag(edge.layoutSupport)
                  << " singularitySupport=" << flag(edge.singularitySupport)
                  << " hardFeature=" << flag(edge.hardFeature)
                  << " sourceArc=" << edge.sourceArc << " curve=" << edge.curveId << '\n';
      }
    } else {
      std::cout << "SphereAuditedInputCell unavailable\n";
    }
  }
  {
    // The A4 input of each certified plan region: its walk bound to A3.
    const auto print_schedules = [](const char *label, const FixtureRun &run,
                                    bool perRegion) {
      const auto &snapshots = run.result.surfaceCellContext.productSnapshots;
      if (!snapshots.globalTopologyPlan || !snapshots.globalConformityBaseline) {
        std::cout << label << "RegionBoundarySchedules unavailable\n";
        return;
      }
      const auto built = directional::geometry::build_region_boundary_schedules(
          *snapshots.globalTopologyPlan, *snapshots.globalConformityBaseline);
      if (const auto *scheduleFailure =
              std::get_if<directional::geometry::RegionBoundaryScheduleFailure>(
                  &built)) {
        std::cout << label << "RegionBoundarySchedules built=0 failure="
                  << directional::geometry::region_boundary_schedule_failure_reason_name(
                         scheduleFailure->reason)
                  << " region="
                  << (scheduleFailure->region ? std::to_string(scheduleFailure->region->index()) : "-")
                  << " ordinal="
                  << (scheduleFailure->boundaryOrdinal
                          ? std::to_string(*scheduleFailure->boundaryOrdinal)
                          : "-")
                  << '\n';
        return;
      }
      const auto &schedules =
          std::get<std::vector<directional::geometry::RegionBoundarySchedule>>(built);
      std::map<std::size_t, std::vector<std::pair<bool, std::string>>> uses;
      std::size_t sides = 0U;
      for (const auto &schedule : schedules) {
        sides += schedule.sides.size();
        for (const auto &side : schedule.sides) {
          uses[side.arc.arc.index()].push_back(
              {side.arc.orientation == directional::authority::Orientation::Forward,
               side.spanCount.to_string()});
        }
      }
      std::size_t paired = 0U;
      for (const auto &[arc, occurrences] : uses) {
        (void)arc;
        if (occurrences.size() == 2U &&
            occurrences[0].first != occurrences[1].first &&
            occurrences[0].second == occurrences[1].second) {
          ++paired;
        }
      }
      std::cout << label << "RegionBoundarySchedules built=1 regions="
                << schedules.size() << " sides=" << sides
                << " arcs=" << uses.size() << " pairedArcs=" << paired
                << " otherArcs=" << uses.size() - paired << '\n';
      if (!perRegion) return;
      for (const auto &schedule : schedules) {
        std::cout << label << "RegionBoundarySchedule region="
                  << schedule.region.index() << " sides=" << schedule.sides.size()
                  << " boundaryCount=" << schedule.boundaryCount.to_string()
                  << " even="
                  << (schedule.boundaryCount % EInt(2) == EInt(0) ? 1 : 0)
                  << " counts=";
        for (const auto &side : schedule.sides) {
          std::cout << side.spanCount.to_string() << ',';
        }
        std::cout << " nodes=";
        for (const auto &side : schedule.sides) {
          std::cout << side.startNode.index() << ',';
        }
        std::cout << '\n';
      }
    };
    print_schedules("Sphere", sphere, true);
    print_schedules("Genus", genus, false);
  }
  {
    // Each trace that ends at a singularity and the separatrix class of that
    // singularity its last piece realizes.
    const auto print_arrivals = [](const char *label, const FixtureRun &run,
                                   bool perArrival) {
      const auto &snapshots = run.result.surfaceCellContext.productSnapshots;
      if (!snapshots.fieldAlignedCurveNetwork || !snapshots.fieldTransportAtlas) {
        std::cout << label << "SingularityArrivals unavailable\n";
        return;
      }
      const auto arrivals =
          directional::geometry::classify_field_aligned_singularity_arrivals(
              *snapshots.fieldAlignedCurveNetwork, *snapshots.fieldTransportAtlas);
      if (!arrivals) {
        std::cout << label << "SingularityArrivals classified=0\n";
        return;
      }
      std::size_t radialEdge = 0U;
      std::size_t matched = 0U;
      std::size_t portTraced = 0U;
      for (const auto &arrival : *arrivals) {
        if (arrival.approach ==
            directional::geometry::FieldAlignedArrivalApproach::RadialEdge) {
          ++radialEdge;
        }
        if (arrival.port) ++matched;
        if (arrival.portTraced) ++portTraced;
      }
      std::cout << label << "SingularityArrivals classified=1 arrivals="
                << arrivals->size() << " radialEdge=" << radialEdge
                << " faceInterior=" << arrivals->size() - radialEdge
                << " matched=" << matched << " portTraced=" << portTraced << '\n';
      if (!perArrival) return;
      for (const auto &arrival : *arrivals) {
        std::cout << label << "SingularityArrival trace=" << arrival.trace.index()
                  << " node=" << arrival.node.index() << " approach="
                  << directional::geometry::field_aligned_arrival_approach_name(
                         arrival.approach)
                  << " edge="
                  << (arrival.radialEdge
                          ? std::to_string(arrival.radialEdge->first().index()) +
                                "-" +
                                std::to_string(arrival.radialEdge->second().index())
                          : std::string("-"))
                  << " port="
                  << (arrival.port ? std::to_string(arrival.port->index())
                                   : std::string("-"))
                  << " portTraced=" << (arrival.portTraced ? 1 : 0) << '\n';
      }
    };
    print_arrivals("Sphere", sphere, true);
    print_arrivals("Genus", genus, false);
  }
  {
    // The corners of each region boundary from the field's turning at its walk
    // nodes, and the schedule sides between them.
    const auto print_corner_sides = [](const char *label, const FixtureRun &run,
                                       bool perRegion) {
      const auto &snapshots = run.result.surfaceCellContext.productSnapshots;
      if (!snapshots.fieldAlignedCurveNetwork || !snapshots.globalTopologyPlan ||
          !snapshots.globalConformityBaseline) {
        std::cout << label << "RegionCornerSides unavailable\n";
        return;
      }
      const auto schedules = directional::geometry::build_region_boundary_schedules(
          *snapshots.globalTopologyPlan, *snapshots.globalConformityBaseline);
      const auto *bound =
          std::get_if<std::vector<directional::geometry::RegionBoundarySchedule>>(
              &schedules);
      if (bound == nullptr) {
        std::cout << label << "RegionCornerSides unavailable\n";
        return;
      }
      const auto built = directional::geometry::build_region_corner_sides(
          *snapshots.globalTopologyPlan, *snapshots.fieldAlignedCurveNetwork, *bound);
      if (const auto *cornerSidesFailure =
              std::get_if<directional::geometry::RegionCornerSidesFailure>(&built)) {
        std::cout << label << "RegionCornerSides built=0 failure="
                  << directional::geometry::region_corner_sides_failure_reason_name(
                         cornerSidesFailure->reason)
                  << '\n';
        return;
      }
      const auto &regions =
          std::get<std::vector<directional::geometry::RegionCornerSides>>(built);
      std::size_t corners = 0U;
      std::size_t sides = 0U;
      for (const auto &region : regions) {
        corners += region.corners.size();
        sides += region.sides.size();
      }
      std::cout << label << "RegionCornerSides built=1 regions=" << regions.size()
                << " corners=" << corners << " sides=" << sides << '\n';
      if (!perRegion) return;
      for (const auto &region : regions) {
        std::cout << label << "RegionCornerSide region=" << region.region.index()
                  << " corners=";
        for (std::size_t index = 0U; index < region.corners.size(); ++index) {
          std::cout << (index == 0U ? "" : ";") << region.corners[index].node.index()
                    << ',' << region.corners[index].quarterTurns;
        }
        std::cout << " sides=";
        for (std::size_t index = 0U; index < region.sides.size(); ++index) {
          std::cout << (index == 0U ? "" : ",") << region.sides[index].count.to_string();
        }
        std::cout << '\n';
      }
    };
    print_corner_sides("Sphere", sphere, true);
    print_corner_sides("Genus", genus, false);
  }
  const auto sphereDisplay = display_of(sphere);
  for (const auto *face : {&sphereLocus.sourceFace, &sphereLocus.relatedSourceFace,
                          &sphereLocus.edgeTraceFaceCorners}) {
    if (!face->has_value()) continue;
    const Eigen::Index row = face_row_of(sphere.mesh.F, **face);
    ASSERT_GE(row, 0);
    EXPECT_TRUE(has_face(sphereDisplay, sphere.mesh.V, sphere.mesh.F, row));
  }
  for (const auto *edge : {&sphereLocus.sourceEdge, &sphereLocus.traceIncomingCarrier,
                          &sphereLocus.traceOutgoingCarrier, &sphereLocus.edgeTraceOtherCarrier}) {
    if (!edge->has_value()) continue;
    const auto &e = **edge;
    EXPECT_TRUE(has_edge(sphereDisplay, sphere.mesh.V, e[0], e[1]));
  }
  if (sphereLocus.sourceVertex.has_value()) {
    const auto v = *sphereLocus.sourceVertex;
    EXPECT_TRUE(has_vertex(sphereDisplay,
                           sphere.mesh.V.row(static_cast<Eigen::Index>(v))));
  }
  // Completion can reject without naming a source entity. In that case the
  // display must report the stop in text, not invent a geometric location.
  const auto &sphereContext = sphere.result.surfaceCellContext;
  const bool hasSourceLocus =
      sphereLocus.sourceFace || sphereLocus.relatedSourceFace ||
      sphereLocus.edgeTraceFaceCorners || sphereLocus.sourceEdge ||
      sphereLocus.traceIncomingCarrier || sphereLocus.traceOutgoingCarrier ||
      sphereLocus.edgeTraceOtherCarrier || sphereLocus.sourceVertex;
  const bool hasPhaseFrontRejection =
      sphereContext.hasTraceNetwork &&
      sphereContext.productSnapshots.traceNetwork.phaseFront.rejection() != nullptr;
  if (!hasSourceLocus && !hasPhaseFrontRejection &&
      sphereDiagnostics.terminalFailureStage == "completion" &&
      sphereDiagnostics.terminalFailureCode == "NotProductionReady") {
    EXPECT_FALSE(sphereDisplay.has_stop_location());
    EXPECT_EQ(0, sphereDisplay.stopFaces.rows());
    EXPECT_EQ(0, sphereDisplay.stopEdges.rows());
    EXPECT_EQ(0, sphereDisplay.stopVertices.rows());
  } else {
    EXPECT_TRUE(sphereDisplay.has_stop_location());
  }
  for (const auto &note : {"stage: " + sphereDiagnostics.terminalFailureStage,
                           "code: " + sphereDiagnostics.terminalFailureCode}) {
    EXPECT_NE(sphereDisplay.stopNotes.end(),
              std::find(sphereDisplay.stopNotes.begin(), sphereDisplay.stopNotes.end(), note));
  }
  EXPECT_FALSE(sphere.result.is_produced());
  EXPECT_EQ(0U, sphereDisplay.cellCount);
  for (const auto *display : {&genusDisplay, &singularDisplay}) {
    EXPECT_TRUE(display->has_stop_location());
    EXPECT_EQ(0U, display->cellCount);
  }
}

TEST(SurfaceCellTracingDisplay, RequestedStopShowsTracedCells) {
  // A flat 2 x 2 square grid with a constant cross field traces quickly.
  Eigen::MatrixXd V(9, 3);
  for (int y = 0, vertex = 0; y < 3; ++y) {
    for (int x = 0; x < 3; ++x) V.row(vertex++) << x, y, 0.0;
  }
  Eigen::MatrixXi F(8, 3);
  for (int y = 0, face = 0; y < 2; ++y) {
    for (int x = 0; x < 2; ++x) {
      const int lowerLeft = 3 * y + x;
      F.row(face++) << lowerLeft, lowerLeft + 1, lowerLeft + 4;
      F.row(face++) << lowerLeft, lowerLeft + 4, lowerLeft + 3;
    }
  }
  Eigen::MatrixXd raw(F.rows(), 12);
  for (Eigen::Index face = 0; face < F.rows(); ++face) {
    raw.row(face) << 1, 0, 0, 0, 1, 0, -1, 0, 0, 0, -1, 0;
  }
  auto options = surface_cell_options(3);
  options.lengthRatio = 0.2;
  const auto result =
      directional::pipeline::remesh_from_raw_cross_field(V, F, raw, options);
  ASSERT_EQ("InjectedStageFailure", result.diagnostics.terminalFailureCode)
      << result.diagnostics.terminalFailureStage;
  const auto &network = result.surfaceCellContext.productSnapshots.traceNetwork;
  const auto *product = network.phaseFront.produced_product();
  ASSERT_NE(nullptr, product);

  const auto display = directional::visualization::surface_cell_tracing_display(
      V, F, result.diagnostics, &network);
  EXPECT_FALSE(display.has_stop_location());  // a requested stop names no place
  EXPECT_EQ(product->cells().size(), display.cellCount);
  ASSERT_GT(display.cellCount, 0U);

  // Independent reconstruction of every boundary segment, in cell order.
  Eigen::Index row = 0;
  for (const auto &cell : product->cells()) {
    for (const auto &path : cell.boundaryPaths) {
      for (const auto &segment : path) {
        ASSERT_LT(row, display.cellEdges.rows());
        Eigen::RowVector3d start = Eigen::RowVector3d::Zero();
        Eigen::RowVector3d end = Eigen::RowVector3d::Zero();
        for (int corner = 0; corner < 3; ++corner) {
          start += segment.startBarycentric(corner) * V.row(F(segment.face, corner));
          end += segment.endBarycentric(corner) * V.row(F(segment.face, corner));
        }
        EXPECT_LE((display.cellPoints.row(display.cellEdges(row, 0)) - start).norm(), 1e-12);
        EXPECT_LE((display.cellPoints.row(display.cellEdges(row, 1)) - end).norm(), 1e-12);
        ++row;
      }
    }
  }
  EXPECT_EQ(row, display.cellEdges.rows());

  // Every traced point lies on the flat square.
  for (const auto *points : {&display.cellPoints, &display.cellCorners}) {
    ASSERT_GT(points->rows(), 0);
    EXPECT_LE(points->col(2).cwiseAbs().maxCoeff(), 1e-12);
    EXPECT_GE(points->leftCols(2).minCoeff(), -1e-9);
    EXPECT_LE(points->leftCols(2).maxCoeff(), 2.0 + 1e-9);
  }
  RecordProperty("cells", static_cast<int>(display.cellCount));
}

TEST(SurfaceCellTracingDisplay, RejectsMalformedMatrices) {
  const directional::RemeshDiagnostics diagnostics;
  EXPECT_THROW(directional::visualization::surface_cell_tracing_display(
                   Eigen::MatrixXd(3, 2), Eigen::MatrixXi(1, 3), diagnostics, nullptr),
               std::invalid_argument);
  EXPECT_THROW(directional::visualization::surface_cell_tracing_display(
                   Eigen::MatrixXd(3, 3), Eigen::MatrixXi(1, 4), diagnostics, nullptr),
               std::invalid_argument);
}

TEST(SurfaceCellTracingDisplay, TerminalFaceLocusIsShownByItsCorners) {
  Eigen::MatrixXd V(4, 3);
  V << 0, 0, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0;
  Eigen::MatrixXi F(2, 3);
  F << 0, 1, 2, 0, 2, 3;
  directional::RemeshDiagnostics diagnostics;
  diagnostics.terminalFailureStage = "surface-cut-graph";
  diagnostics.terminalFailureCode = "CutSearchExhaustedBeforeCellularity";
  diagnostics.terminalFailureLocus.sourceFace = std::array<std::size_t, 3>{3, 0, 2};

  const auto display =
      directional::visualization::surface_cell_tracing_display(V, F, diagnostics, nullptr);
  EXPECT_TRUE(display.has_stop_location());
  ASSERT_EQ(1, display.stopFaces.rows());
  EXPECT_TRUE(has_face(display, V, F, 1));
  EXPECT_FALSE(has_face(display, V, F, 0));
  EXPECT_EQ(0, display.stopEdges.rows());
  EXPECT_EQ(0, display.stopVertices.rows());
  EXPECT_TRUE(std::any_of(display.stopNotes.begin(), display.stopNotes.end(),
                          [](const std::string &note) {
                            return note == "code: CutSearchExhaustedBeforeCellularity";
                          }));
}

namespace {

const FixtureRun &prescribed_sphere_run() {
  static const FixtureRun run = run_fixture("sphere_prescribed");
  return run;
}

// Names a node without its number: a singular node by its source vertex, a
// contact node by the port of the trace that stops at it.
std::string sphere_node_name(const directional::geometry::FieldAlignedCurveNetwork &net,
                             const directional::authority::NetworkNodeId node) {
  for (const auto &port : net.singularity_ports()) {
    if (port.node == node) return "vertex " + std::to_string(port.sourceVertex.index());
  }
  for (const auto &event : net.events()) {
    if (event.node != node) continue;
    for (const auto &incidence : event.incidences) {
      if (incidence.role != directional::geometry::FieldAlignedTraceEventRole::Terminal) {
        continue;
      }
      for (const auto &candidate : net.candidate_traces()) {
        if (candidate.id != incidence.trace) continue;
        for (const auto &port : net.singularity_ports()) {
          if (port.id == candidate.port) {
            return "stop " + std::to_string(port.sourceVertex.index()) + ":" +
                   std::to_string(port.ordinal);
          }
        }
      }
    }
  }
  return "unnamed";
}

} // namespace

// Every region of the prescribed sphere's production plan turns through four
// one-quarter-turn corners, and the corners delimit the sides measured from
// its A3 schedule. A T-node is flat where one trace continues through it.
// Corners are named by sphere_node_name, so the table does not depend on
// node numbering.
TEST(RegionCornerSides, PrescribedSphereRegionsTurnAtFourQuarterTurnCorners) {
  const auto &snapshots =
      prescribed_sphere_run().result.surfaceCellContext.productSnapshots;
  ASSERT_TRUE(snapshots.fieldAlignedCurveNetwork.has_value());
  ASSERT_TRUE(snapshots.globalTopologyPlan.has_value());
  ASSERT_TRUE(snapshots.globalConformityBaseline.has_value());
  const auto schedules = directional::geometry::build_region_boundary_schedules(
      *snapshots.globalTopologyPlan, *snapshots.globalConformityBaseline);
  const auto *bound =
      std::get_if<std::vector<directional::geometry::RegionBoundarySchedule>>(
          &schedules);
  ASSERT_NE(nullptr, bound);
  const auto built = directional::geometry::build_region_corner_sides(
      *snapshots.globalTopologyPlan, *snapshots.fieldAlignedCurveNetwork, *bound);
  const auto *regions =
      std::get_if<std::vector<directional::geometry::RegionCornerSides>>(&built);
  ASSERT_NE(nullptr, regions)
      << directional::geometry::region_corner_sides_failure_reason_name(
             std::get<directional::geometry::RegionCornerSidesFailure>(built)
                 .reason);

  const auto &network = *snapshots.fieldAlignedCurveNetwork;
  struct Expected {
    std::vector<std::string> corners;
    std::vector<std::size_t> sides;
    std::set<std::string> flat;
  };
  const std::map<std::size_t, Expected> expected{
      {0U, {{"stop 34:2", "vertex 0", "vertex 25", "vertex 34"}, {30U, 35U, 35U, 32U}, {}}},
      {1U, {{"vertex 0", "vertex 8", "vertex 24", "vertex 21"}, {31U, 35U, 35U, 31U},
            {"stop 34:2", "stop 45:2"}}},
      {2U, {{"vertex 8", "stop 34:2", "vertex 34", "stop 8:2"}, {1U, 32U, 1U, 32U}, {}}},
      {3U, {{"vertex 0", "stop 45:2", "vertex 45", "vertex 25"}, {30U, 32U, 35U, 35U}, {}}},
      {4U, {{"stop 45:2", "vertex 21", "stop 21:2", "vertex 45"}, {1U, 32U, 1U, 32U}, {}}},
      {5U, {{"vertex 8", "stop 8:2", "vertex 49", "vertex 24"}, {32U, 30U, 35U, 35U}, {}}},
      {6U, {{"stop 21:2", "vertex 21", "vertex 24", "vertex 49"}, {32U, 35U, 35U, 30U}, {}}},
      {7U, {{"vertex 25", "vertex 45", "vertex 49", "vertex 34"}, {35U, 31U, 31U, 35U},
            {"stop 8:2", "stop 21:2"}}}};
  ASSERT_EQ(bound->size(), regions->size());
  ASSERT_EQ(expected.size(), regions->size());
  for (std::size_t index = 0U; index < regions->size(); ++index) {
    const auto &region = (*regions)[index];
    const auto &schedule = (*bound)[index];
    SCOPED_TRACE(::testing::Message() << "region=" << region.region.index());
    ASSERT_EQ(schedule.region, region.region);
    const auto found = expected.find(region.region.index());
    ASSERT_NE(expected.end(), found);
    const Expected &want = found->second;
    ASSERT_EQ(want.corners.size(), region.corners.size());
    ASSERT_EQ(want.sides.size(), region.sides.size());
    std::set<std::string> flat;
    for (const auto &side : schedule.sides) {
      flat.insert(sphere_node_name(network, side.startNode));
    }
    std::size_t covered = 0U;
    for (std::size_t k = 0U; k < region.corners.size(); ++k) {
      const auto &corner = region.corners[k];
      const auto name = sphere_node_name(network, corner.node);
      EXPECT_EQ(want.corners[k], name);
      EXPECT_EQ(1, corner.quarterTurns);
      ASSERT_LT(corner.scheduleSide, schedule.sides.size());
      EXPECT_EQ(corner.node, schedule.sides[corner.scheduleSide].startNode);
      flat.erase(name);
      const auto &side = region.sides[k];
      EXPECT_EQ(corner.scheduleSide, side.firstScheduleSide);
      EXPECT_EQ(std::to_string(want.sides[k]), side.count.to_string());
      covered += side.scheduleSideCount;
    }
    EXPECT_EQ(schedule.sides.size(), covered);
    EXPECT_EQ(want.flat, flat);
  }
}

// A walk run backwards keeps its arcs and nodes but puts the region on the
// other side: each one-quarter-turn singular corner reads as the remaining
// two of its node's three sectors, so the region does not turn by four
// quarter turns.
TEST(RegionCornerSides, ReversedPrescribedSphereWalkIsRejectedByItsTurning) {
  using directional::geometry::RegionCornerSidesFailure;
  using directional::geometry::RegionCornerSidesFailureReason;
  const auto &snapshots =
      prescribed_sphere_run().result.surfaceCellContext.productSnapshots;
  ASSERT_TRUE(snapshots.fieldAlignedCurveNetwork.has_value());
  ASSERT_TRUE(snapshots.globalTopologyPlan.has_value());
  ASSERT_TRUE(snapshots.globalConformityBaseline.has_value());
  const auto schedules = directional::geometry::build_region_boundary_schedules(
      *snapshots.globalTopologyPlan, *snapshots.globalConformityBaseline);
  const auto *bound =
      std::get_if<std::vector<directional::geometry::RegionBoundarySchedule>>(
          &schedules);
  ASSERT_NE(nullptr, bound);
  ASSERT_FALSE(bound->empty());
  ASSERT_TRUE(std::holds_alternative<
              std::vector<directional::geometry::RegionCornerSides>>(
      directional::geometry::build_region_corner_sides(
          *snapshots.globalTopologyPlan, *snapshots.fieldAlignedCurveNetwork,
          *bound)));

  auto reversed = *bound;
  auto &walk = reversed.front().sides;
  std::reverse(walk.begin(), walk.end());
  for (auto &side : walk) {
    side.arc.orientation =
        side.arc.orientation == directional::authority::Orientation::Forward
            ? directional::authority::Orientation::Reverse
            : directional::authority::Orientation::Forward;
    std::swap(side.startNode, side.endNode);
  }
  const auto built = directional::geometry::build_region_corner_sides(
      *snapshots.globalTopologyPlan, *snapshots.fieldAlignedCurveNetwork,
      reversed);
  const auto *failure = std::get_if<RegionCornerSidesFailure>(&built);
  ASSERT_NE(nullptr, failure);
  EXPECT_EQ(RegionCornerSidesFailureReason::TurningNotFourQuarterTurns,
            failure->reason);
  ASSERT_TRUE(failure->region.has_value());
  EXPECT_EQ(reversed.front().region, *failure->region);
  EXPECT_FALSE(failure->scheduleSide.has_value());
}

namespace {

using directional::authority::ExactSourcePoint;
using ExactRational = directional::authority::FieldExactRational;

const FixtureRun &genus_two_run() {
  static const FixtureRun run = run_fixture("genus_two");
  return run;
}

// The coordinates of `point` on `piece`'s carrier, computed here rather than
// by the product: barycentric (face key order) on a face piece, the edge
// parameter on an edge piece.
std::optional<std::vector<ExactRational>> carrier_coordinates(
    const directional::geometry::ConformitySupportPiece &piece,
    const ExactSourcePoint &point) {
  const auto zero = ExactRational::from_integer(0);
  const auto one = ExactRational::from_integer(1);
  if (const auto *edge =
          std::get_if<directional::authority::SourceEdgeSupport>(&piece.carrier)) {
    if (const auto *vertex = std::get_if<directional::authority::SourceVertexId>(&point)) {
      if (*vertex == edge->edge.first()) return std::vector<ExactRational>{zero};
      if (*vertex == edge->edge.second()) return std::vector<ExactRational>{one};
      return std::nullopt;
    }
    const auto *edgePoint = std::get_if<directional::authority::ExactSourceEdgePoint>(&point);
    if (edgePoint == nullptr || edgePoint->edge != edge->edge) return std::nullopt;
    return std::vector<ExactRational>{edgePoint->parameter};
  }
  const auto *face =
      std::get_if<directional::authority::SourceFaceInteriorSupport>(&piece.carrier);
  if (face == nullptr) return std::nullopt;
  const auto &vertices = face->face.vertices();
  std::vector<ExactRational> coordinates(3U, zero);
  const auto corner = [&](const directional::authority::SourceVertexId vertex) {
    return static_cast<std::size_t>(
        std::find(vertices.begin(), vertices.end(), vertex) - vertices.begin());
  };
  if (const auto *vertex = std::get_if<directional::authority::SourceVertexId>(&point)) {
    if (corner(*vertex) >= 3U) return std::nullopt;
    coordinates[corner(*vertex)] = one;
  } else if (const auto *edgePoint =
                 std::get_if<directional::authority::ExactSourceEdgePoint>(&point)) {
    if (corner(edgePoint->edge.first()) >= 3U || corner(edgePoint->edge.second()) >= 3U) {
      return std::nullopt;
    }
    coordinates[corner(edgePoint->edge.first())] = one - edgePoint->parameter;
    coordinates[corner(edgePoint->edge.second())] = edgePoint->parameter;
  } else {
    const auto &facePoint = std::get<directional::authority::ExactSourceFacePoint>(point);
    if (facePoint.face != face->face) return std::nullopt;
    coordinates.assign(facePoint.barycentric.begin(), facePoint.barycentric.end());
  }
  return coordinates;
}

// s with point = first + s (second - first) and 0 <= s <= 1, or nothing.
std::optional<ExactRational> fraction_along_piece(
    const directional::geometry::ConformitySupportPiece &piece,
    const ExactSourcePoint &point) {
  const auto at = carrier_coordinates(piece, point);
  const auto first = carrier_coordinates(piece, piece.first);
  const auto second = carrier_coordinates(piece, piece.second);
  if (!at || !first || !second) return std::nullopt;
  std::optional<ExactRational> fraction;
  for (std::size_t k = 0U; k < at->size(); ++k) {
    if ((*second)[k] == (*first)[k]) continue;
    fraction = ((*at)[k] - (*first)[k]) / ((*second)[k] - (*first)[k]);
    break;
  }
  if (!fraction || *fraction < ExactRational::from_integer(0) ||
      *fraction > ExactRational::from_integer(1)) {
    return std::nullopt;
  }
  for (std::size_t k = 0U; k < at->size(); ++k) {
    if ((*at)[k] != (*first)[k] + *fraction * ((*second)[k] - (*first)[k])) {
      return std::nullopt;
    }
  }
  return fraction;
}

void expect_span_breakpoints_on_their_supports(const FixtureRun &run) {
  using directional::geometry::breakpoint_source_point;
  namespace baseline_detail = directional::geometry::global_conformity_baseline_detail;
  const auto &snapshots = run.result.surfaceCellContext.productSnapshots;
  ASSERT_TRUE(snapshots.globalConformityBaseline.has_value());
  ASSERT_TRUE(run.result.surfaceCellContext.hasMetricField);
  const auto &baseline = *snapshots.globalConformityBaseline;
  const auto &targetSize = run.result.surfaceCellContext.metricField.targetSize;
  ASSERT_FALSE(baseline.schedule().empty());
  for (const auto &entry : baseline.schedule()) {
    SCOPED_TRACE(::testing::Message()
                 << "span=" << entry.span.network_arc().index());
    const auto &support = entry.supportPieces;
    ASSERT_FALSE(support.empty());
    const std::size_t count = std::stoull(entry.count.to_string());
    // The span's runs, re-derived from the plan's inputs, forward and with
    // the support reversed.
    const auto reversedSupport = directional::authority::reverse_exact_source_path(support);
    const auto forwardRuns = baseline_detail::derive_partition_stable_metric_runs(
        {entry.span, support}, run.mesh.V, targetSize);
    const auto reversedRuns = baseline_detail::derive_partition_stable_metric_runs(
        {entry.span, reversedSupport}, run.mesh.V, targetSize);
    ASSERT_TRUE(forwardRuns.has_value());
    ASSERT_TRUE(reversedRuns.has_value());
    std::optional<std::pair<std::size_t, ExactRational>> previous;
    for (std::size_t j = 0U; j <= count; ++j) {
      SCOPED_TRACE(::testing::Message() << "ordinal=" << j);
      const EInt ordinal(static_cast<long long>(j));
      const auto result = breakpoint_source_point(baseline, entry.span, ordinal);
      const auto *point = std::get_if<ExactSourcePoint>(&result);
      ASSERT_NE(nullptr, point);
      const auto location = baseline.breakpoint_location(entry.span, ordinal);
      ASSERT_TRUE(location.has_value());
      if (j == 0U) { EXPECT_TRUE(*point == support.front().first); }
      if (j == count) { EXPECT_TRUE(*point == support.back().second); }

      ASSERT_LT(location->supportPieceIndex, support.size());
      const auto &piece = support[location->supportPieceIndex];
      EXPECT_TRUE(directional::authority::exact_source_support_contains_point(
          piece.carrier, *point));
      const auto fraction = fraction_along_piece(piece, *point);
      ASSERT_TRUE(fraction.has_value());
      std::pair<std::size_t, ExactRational> key{location->supportPieceIndex, *fraction};
      if (key.second == ExactRational::from_integer(1) &&
          key.first + 1U < support.size()) {
        key = {key.first + 1U, ExactRational::from_integer(0)};
      }
      if (previous) { EXPECT_TRUE(*previous < key); }
      previous = key;

      if (const auto *edge =
              std::get_if<directional::authority::SourceEdgeSupport>(&piece.carrier)) {
        // The edge reading of the legacy accepted-cut schedule: piece start
        // plus the local fraction of the piece's parameter interval.
        const auto local = ExactRational::from_exact_fraction(location->localNumerator,
                                                              location->localDenominator);
        const auto start = carrier_coordinates(piece, piece.first);
        const auto end = carrier_coordinates(piece, piece.second);
        const auto at = carrier_coordinates(piece, *point);
        ASSERT_TRUE(local && start && end && at);
        (void)edge;
        EXPECT_TRUE(at->front() ==
                    start->front() + *local * (end->front() - start->front()));
      }

      const auto forwardLocation = baseline_detail::derive_metric_breakpoint_location(
          entry.span, support.size(), *forwardRuns, entry.count, ordinal);
      ASSERT_TRUE(forwardLocation.has_value());
      const auto rederived = breakpoint_source_point(support, *forwardLocation);
      ASSERT_TRUE(std::holds_alternative<ExactSourcePoint>(rederived));
      ASSERT_TRUE(std::get<ExactSourcePoint>(rederived) == *point)
          << "re-derived runs do not reproduce the plan's breakpoint";

      const auto reversedLocation = baseline_detail::derive_metric_breakpoint_location(
          entry.span, reversedSupport.size(), *reversedRuns, entry.count,
          EInt(static_cast<long long>(count - j)));
      ASSERT_TRUE(reversedLocation.has_value());
      const auto reversed = breakpoint_source_point(reversedSupport, *reversedLocation);
      ASSERT_TRUE(std::holds_alternative<ExactSourcePoint>(reversed));
      EXPECT_TRUE(std::get<ExactSourcePoint>(reversed) == *point);
    }
  }
}

} // namespace

// Every breakpoint of every span of the sphere and genus_two plans is an
// exact source point on its own support piece, in order along the span, with
// the span's ends at ordinals 0 and n and the reversed span's ordinal n - j at
// the same point as ordinal j.
TEST(BreakpointSourcePoint, EverySphereAndGenusSpanBreakpointLiesInOrderOnItsSupport) {
  {
    SCOPED_TRACE("sphere_prescribed");
    expect_span_breakpoints_on_their_supports(prescribed_sphere_run());
  }
  {
    SCOPED_TRACE("genus_two");
    expect_span_breakpoints_on_their_supports(genus_two_run());
  }
}

TEST(BreakpointSourcePoint, RejectsAnOrdinalOutsideTheSpanAndAnUnknownSpan) {
  using directional::geometry::BreakpointSourcePointFailureReason;
  using directional::geometry::breakpoint_source_point;
  const auto &snapshots =
      prescribed_sphere_run().result.surfaceCellContext.productSnapshots;
  ASSERT_TRUE(snapshots.globalConformityBaseline.has_value());
  ASSERT_TRUE(snapshots.globalTopologyPlan.has_value());
  const auto &baseline = *snapshots.globalConformityBaseline;
  ASSERT_FALSE(baseline.schedule().empty());
  const auto &entry = baseline.schedule().front();
  const auto failure_of_point = [](const auto &result)
      -> std::optional<BreakpointSourcePointFailureReason> {
    const auto *failure = std::get_if<BreakpointSourcePointFailureReason>(&result);
    return failure != nullptr ? std::optional{*failure} : std::nullopt;
  };
  EXPECT_EQ(std::optional{BreakpointSourcePointFailureReason::OrdinalOutOfRange},
            failure_of_point(breakpoint_source_point(baseline, entry.span,
                                                     entry.count + EInt(1))));
  EXPECT_EQ(std::optional{BreakpointSourcePointFailureReason::OrdinalOutOfRange},
            failure_of_point(breakpoint_source_point(baseline, entry.span, EInt(-1))));
  const std::size_t arcCount = snapshots.globalTopologyPlan->arcs().size();
  const auto unknownArc = directional::authority::NetworkArcId::from_index(
      static_cast<std::int64_t>(arcCount), arcCount + 1U);
  ASSERT_TRUE(unknownArc.has_value());
  EXPECT_EQ(std::optional{BreakpointSourcePointFailureReason::SpanNotScheduled},
            failure_of_point(breakpoint_source_point(
                baseline,
                directional::geometry::ConformitySpanId::from_network_arc(
                    unknownArc.value()),
                EInt(0))));
  const auto location = baseline.breakpoint_location(entry.span, EInt(0));
  ASSERT_TRUE(location.has_value());
  auto beyond = *location;
  beyond.supportPieceIndex = entry.supportPieces.size();
  EXPECT_EQ(std::optional{BreakpointSourcePointFailureReason::SupportPieceUnreadable},
            failure_of_point(breakpoint_source_point(entry.supportPieces, beyond)));
}

namespace {

using directional::geometry::RegionFillDomain;
using directional::geometry::RegionFillFragmentsFailure;
using directional::geometry::RegionFillFragmentsResult;
using FaceCorners = std::array<int, 3>;
using DirectedFacePiece =
    std::tuple<directional::authority::SourceFaceTopologyKey, ExactSourcePoint,
               ExactSourcePoint>;

RegionFillFragmentsResult build_fill_fragments(const FixtureRun &run) {
  const auto &snapshots = run.result.surfaceCellContext.productSnapshots;
  if (!snapshots.sourceTopologyRegions || !snapshots.globalTopologyPlan) {
    // Missing pipeline products read as an unavailable source index.
    return RegionFillFragmentsFailure{};
  }
  return directional::geometry::build_region_fill_fragments(
      run.mesh.F, static_cast<std::size_t>(run.mesh.V.rows()),
      *snapshots.sourceTopologyRegions, *snapshots.globalTopologyPlan);
}

const RegionFillFragmentsResult &sphere_fill_fragments() {
  static const RegionFillFragmentsResult result =
      build_fill_fragments(prescribed_sphere_run());
  return result;
}

const RegionFillFragmentsResult &genus_fill_fragments() {
  static const RegionFillFragmentsResult result = build_fill_fragments(genus_two_run());
  return result;
}

std::string fill_failure_text(const RegionFillFragmentsResult &result) {
  const auto *failure = std::get_if<RegionFillFragmentsFailure>(&result);
  if (failure == nullptr) return "built";
  std::string face = "-";
  if (failure->sourceFace) {
    const auto &vertices = failure->sourceFace->vertices();
    face = std::to_string(vertices[0].index()) + "-" + std::to_string(vertices[1].index()) +
           "-" + std::to_string(vertices[2].index());
  }
  return std::string(directional::geometry::region_fill_fragments_failure_reason_name(
             failure->reason)) +
         " face=" + face +
         " region=" + (failure->region ? std::to_string(failure->region->index()) : "-");
}

FaceCorners sorted_corners(const std::array<int, 3> &corners) {
  FaceCorners sorted = corners;
  std::sort(sorted.begin(), sorted.end());
  return sorted;
}

FaceCorners key_corners(const directional::authority::SourceFaceTopologyKey &face) {
  const auto &vertices = face.vertices();
  return sorted_corners({static_cast<int>(vertices[0].index()),
                         static_cast<int>(vertices[1].index()),
                         static_cast<int>(vertices[2].index())});
}

// Barycentric coordinates of `point` in the face whose source row lists
// `corners`, computed here and not by the builder.
std::optional<std::array<ExactRational, 3>> row_barycentric(
    const std::array<int, 3> &corners, const ExactSourcePoint &point) {
  const auto zero = ExactRational::from_integer(0);
  const auto one = ExactRational::from_integer(1);
  const auto at = [&](const std::size_t vertex) -> std::optional<std::size_t> {
    for (std::size_t k = 0U; k < 3U; ++k) {
      if (static_cast<std::size_t>(corners[k]) == vertex) return k;
    }
    return std::nullopt;
  };
  std::array<ExactRational, 3> barycentric{zero, zero, zero};
  if (const auto *vertex = std::get_if<directional::authority::SourceVertexId>(&point)) {
    const auto k = at(vertex->index());
    if (!k) return std::nullopt;
    barycentric[*k] = one;
  } else if (const auto *edgePoint =
                 std::get_if<directional::authority::ExactSourceEdgePoint>(&point)) {
    const auto first = at(edgePoint->edge.first().index());
    const auto second = at(edgePoint->edge.second().index());
    if (!first || !second) return std::nullopt;
    barycentric[*first] = one - edgePoint->parameter;
    barycentric[*second] = edgePoint->parameter;
  } else {
    const auto &facePoint = std::get<directional::authority::ExactSourceFacePoint>(point);
    for (std::size_t k = 0U; k < 3U; ++k) {
      const auto row = at(facePoint.face.vertices()[k].index());
      if (!row) return std::nullopt;
      barycentric[*row] = facePoint.barycentric[k];
    }
  }
  return barycentric;
}

ExactRational turn(const std::array<ExactRational, 3> &a,
                   const std::array<ExactRational, 3> &b,
                   const std::array<ExactRational, 3> &c) {
  return (b[1] - a[1]) * (c[2] - a[2]) - (b[2] - a[2]) * (c[1] - a[1]);
}

bool closed_segments_meet(const std::array<ExactRational, 3> &a,
                          const std::array<ExactRational, 3> &b,
                          const std::array<ExactRational, 3> &c,
                          const std::array<ExactRational, 3> &d) {
  const auto zero = ExactRational::from_integer(0);
  const auto sign = [&](const ExactRational &value) {
    return value < zero ? -1 : value > zero ? 1 : 0;
  };
  const auto within = [](const auto &p, const auto &q, const auto &r) {
    return std::min(p[1], q[1]) <= r[1] && r[1] <= std::max(p[1], q[1]) &&
           std::min(p[2], q[2]) <= r[2] && r[2] <= std::max(p[2], q[2]);
  };
  const int s1 = sign(turn(a, b, c)), s2 = sign(turn(a, b, d));
  const int s3 = sign(turn(c, d, a)), s4 = sign(turn(c, d, b));
  if (s1 != 0 && s2 != 0 && s3 != 0 && s4 != 0) return s1 != s2 && s3 != s4;
  return (s1 == 0 && within(a, b, c)) || (s2 == 0 && within(a, b, d)) ||
         (s3 == 0 && within(c, d, a)) || (s4 == 0 && within(c, d, b));
}

// The independent coverage oracle: per source face, the fragments of all
// regions have rings that are closed, counter-clockwise and simple in the
// face's source orientation, and their signed areas add up to the face's.
void expect_fragments_tile_every_face(const FixtureRun &run,
                                      const std::vector<RegionFillDomain> &domains) {
  const auto zero = ExactRational::from_integer(0);
  std::map<FaceCorners, std::array<int, 3>> rowByCorners;
  for (Eigen::Index row = 0; row < run.mesh.F.rows(); ++row) {
    const std::array<int, 3> corners{run.mesh.F(row, 0), run.mesh.F(row, 1),
                                     run.mesh.F(row, 2)};
    ASSERT_TRUE(rowByCorners.emplace(sorted_corners(corners), corners).second);
  }
  std::map<FaceCorners, ExactRational> twiceArea;
  for (const auto &[key, corners] : rowByCorners) {
    (void)corners;
    twiceArea.emplace(key, zero);
  }
  for (const auto &domain : domains) {
    for (const auto &fragment : domain.fragments) {
      const auto key = key_corners(fragment.face);
      const auto row = rowByCorners.find(key);
      ASSERT_NE(rowByCorners.end(), row) << "region=" << domain.region.index();
      SCOPED_TRACE(::testing::Message()
                   << "region=" << domain.region.index() << " face=" << key[0] << ','
                   << key[1] << ',' << key[2]);
      const auto &ring = fragment.ring;
      ASSERT_GE(ring.size(), 3U);
      std::vector<std::array<ExactRational, 3>> coordinates;
      for (const auto &vertex : ring) {
        const auto barycentric = row_barycentric(row->second, vertex.point);
        ASSERT_TRUE(barycentric.has_value());
        EXPECT_TRUE(*barycentric == vertex.barycentric);
        coordinates.push_back(*barycentric);
      }
      ExactRational area = zero;
      for (std::size_t k = 0U; k < coordinates.size(); ++k) {
        const auto &a = coordinates[k];
        const auto &b = coordinates[(k + 1U) % coordinates.size()];
        area = area + a[1] * b[2] - a[2] * b[1];
      }
      EXPECT_TRUE(area > zero) << "ring is not counter-clockwise";
      std::set<ExactSourcePoint> distinct;
      for (const auto &vertex : ring) distinct.insert(vertex.point);
      EXPECT_EQ(ring.size(), distinct.size()) << "ring repeats a point";
      const std::size_t n = coordinates.size();
      for (std::size_t i = 0U; i < n; ++i) {
        for (std::size_t j = i + 2U; j < n; ++j) {
          if (i == 0U && j + 1U == n) continue;
          EXPECT_FALSE(closed_segments_meet(coordinates[i], coordinates[(i + 1U) % n],
                                            coordinates[j], coordinates[(j + 1U) % n]))
              << "ring edges " << i << " and " << j << " meet";
        }
      }
      twiceArea[key] = twiceArea[key] + area;
    }
  }
  const auto one = ExactRational::from_integer(1);
  for (const auto &[key, area] : twiceArea) {
    EXPECT_TRUE(area == one) << "face " << key[0] << ',' << key[1] << ',' << key[2]
                             << " is not covered exactly once";
  }
}

std::set<DirectedFacePiece> face_pieces_of(
    const directional::geometry::GlobalTopologyArc &arc,
    const directional::authority::Orientation orientation) {
  std::set<DirectedFacePiece> pieces;
  for (const auto &piece :
       directional::authority::exact_source_path_for_orientation(arc.sourcePath, orientation)) {
    if (const auto *face =
            std::get_if<directional::authority::SourceFaceInteriorSupport>(&piece.carrier)) {
      pieces.insert({face->face, piece.first, piece.second});
    }
  }
  return pieces;
}

// Each region's fragments cover exactly the faces it lists, and the arc
// pieces their rings run along are exactly the face pieces of the region's
// walk, in the walk's direction. Edge pieces (slides, rails, cuts) lie on face
// edges and are not separated from the face edge intervals, so this compares
// face pieces only.
void expect_fragments_follow_region_walks(
    const directional::geometry::GlobalTopologyPlan &plan,
    const std::vector<RegionFillDomain> &domains) {
  ASSERT_EQ(plan.regions().size(), domains.size());
  std::set<DirectedFacePiece> anyPiece;
  for (const auto &arc : plan.arcs()) {
    for (const auto orientation : {directional::authority::Orientation::Forward,
                                   directional::authority::Orientation::Reverse}) {
      const auto pieces = face_pieces_of(arc, orientation);
      anyPiece.insert(pieces.begin(), pieces.end());
    }
  }
  for (std::size_t r = 0U; r < domains.size(); ++r) {
    const auto &region = plan.regions()[r];
    const auto &domain = domains[r];
    SCOPED_TRACE(::testing::Message() << "region=" << region.id.index());
    EXPECT_EQ(region.id, domain.region);
    EXPECT_FALSE(domain.fragments.empty());
    std::set<directional::authority::SourceFaceTopologyKey> faces;
    std::set<DirectedFacePiece> ringPieces;
    for (const auto &fragment : domain.fragments) {
      faces.insert(fragment.face);
      for (std::size_t k = 0U; k < fragment.ring.size(); ++k) {
        DirectedFacePiece edge{fragment.face, fragment.ring[k].point,
                               fragment.ring[(k + 1U) % fragment.ring.size()].point};
        if (anyPiece.count(edge) != 0U) ringPieces.insert(std::move(edge));
      }
    }
    EXPECT_TRUE(faces == std::set<directional::authority::SourceFaceTopologyKey>(
                             region.sourceFaces.begin(), region.sourceFaces.end()))
        << "fragment faces=" << faces.size() << " listed=" << region.sourceFaces.size();
    std::set<DirectedFacePiece> walkPieces;
    for (const auto &oriented : region.boundary) {
      const auto *arc = plan.find_arc(oriented.arc);
      ASSERT_NE(nullptr, arc);
      const auto pieces = face_pieces_of(*arc, oriented.orientation);
      walkPieces.insert(pieces.begin(), pieces.end());
    }
    EXPECT_TRUE(ringPieces == walkPieces)
        << "ring pieces=" << ringPieces.size() << " walk pieces=" << walkPieces.size();
  }
}

std::optional<ExactRational> parameter_on(
    const directional::authority::SourceEdgeTopologyKey &edge, const ExactSourcePoint &point) {
  if (const auto *vertex = std::get_if<directional::authority::SourceVertexId>(&point)) {
    if (*vertex == edge.first()) return ExactRational::from_integer(0);
    if (*vertex == edge.second()) return ExactRational::from_integer(1);
    return std::nullopt;
  }
  const auto *edgePoint = std::get_if<directional::authority::ExactSourceEdgePoint>(&point);
  if (edgePoint == nullptr || edgePoint->edge != edge) return std::nullopt;
  return edgePoint->parameter;
}

void print_fill_fragment_receipt(const char *label, const FixtureRun &run,
                                 const RegionFillFragmentsResult &result) {
  const auto *domains = std::get_if<std::vector<RegionFillDomain>>(&result);
  const auto &snapshots = run.result.surfaceCellContext.productSnapshots;
  if (domains == nullptr || !snapshots.globalTopologyPlan) {
    std::cout << label << "RegionFillFragments built=0 failure=" << fill_failure_text(result)
              << '\n';
    return;
  }
  const auto &plan = *snapshots.globalTopologyPlan;
  const auto zero = ExactRational::from_integer(0);
  // Trace pieces along a source edge: (edge, low, high).
  std::vector<std::tuple<directional::authority::SourceEdgeTopologyKey, ExactRational,
                         ExactRational>>
      slides;
  std::map<std::size_t, ExactSourcePoint> nodePoints;
  for (const auto &arc : plan.arcs()) {
    if (arc.sourcePath.empty()) continue;
    nodePoints.emplace(arc.firstNode.index(), arc.sourcePath.front().first);
    nodePoints.emplace(arc.secondNode.index(), arc.sourcePath.back().second);
    if (arc.kind != directional::geometry::GlobalTopologyArcKind::Trace) continue;
    for (const auto &piece : arc.sourcePath) {
      const auto *edge = std::get_if<directional::authority::SourceEdgeSupport>(&piece.carrier);
      if (edge == nullptr) continue;
      const auto first = parameter_on(edge->edge, piece.first);
      const auto second = parameter_on(edge->edge, piece.second);
      if (!first || !second) continue;
      slides.emplace_back(edge->edge, std::min(*first, *second), std::max(*first, *second));
    }
  }
  std::size_t fragments = 0U, zeroArea = 0U, collinear = 0U, slideTouching = 0U;
  std::ostringstream perRegion;
  for (const auto &domain : *domains) {
    perRegion << (perRegion.tellp() > 0 ? "," : "") << domain.fragments.size();
    for (const auto &fragment : domain.fragments) {
      ++fragments;
      const auto &ring = fragment.ring;
      ExactRational area = zero;
      bool allCollinear = ring.size() >= 2U;
      bool touchesSlide = false;
      for (std::size_t k = 0U; k < ring.size(); ++k) {
        const auto &a = ring[k];
        const auto &b = ring[(k + 1U) % ring.size()];
        area = area + a.barycentric[1] * b.barycentric[2] -
               a.barycentric[2] * b.barycentric[1];
        if (ring.size() >= 2U &&
            turn(ring[0].barycentric, ring[1].barycentric, ring[k].barycentric) != zero) {
          allCollinear = false;
        }
        for (const auto &[edge, low, high] : slides) {
          const auto p = parameter_on(edge, a.point);
          const auto q = parameter_on(edge, b.point);
          if (p && q && low <= std::min(*p, *q) && std::max(*p, *q) <= high) {
            touchesSlide = true;
          }
        }
      }
      zeroArea += area == zero ? 1U : 0U;
      collinear += allCollinear ? 1U : 0U;
      slideTouching += touchesSlide ? 1U : 0U;
    }
  }
  std::size_t faceInteriorNodes = 0U;
  for (const auto &[node, point] : nodePoints) {
    (void)node;
    faceInteriorNodes +=
        std::holds_alternative<directional::authority::ExactSourceFacePoint>(point) ? 1U : 0U;
  }
  std::cout << label << "RegionFillFragments built=1 regions=" << domains->size()
            << " fragments=" << fragments << " perRegion=" << perRegion.str()
            << " zeroArea=" << zeroArea << " collinear=" << collinear
            << " slideTouching=" << slideTouching
            << " faceInteriorWalkNodes=" << faceInteriorNodes << '\n';
}

} // namespace

TEST(RegionFillFragments, BuildsTheFragmentsOfEveryRegionOnTheSphereAndGenusPlans) {
  for (const auto *result : {&sphere_fill_fragments(), &genus_fill_fragments()}) {
    const auto *domains = std::get_if<std::vector<RegionFillDomain>>(result);
    EXPECT_NE(nullptr, domains) << fill_failure_text(*result);
  }
  const auto &sphere = prescribed_sphere_run();
  EXPECT_EQ(98, sphere.mesh.V.rows());
  EXPECT_EQ(192, sphere.mesh.F.rows());
}

TEST(RegionFillFragments, FragmentsTileEverySourceFaceExactlyOnce) {
  const std::array<std::pair<const FixtureRun *, const RegionFillFragmentsResult *>, 2>
      fixtures{{{&prescribed_sphere_run(), &sphere_fill_fragments()},
                {&genus_two_run(), &genus_fill_fragments()}}};
  for (const auto &[run, result] : fixtures) {
    const auto *domains = std::get_if<std::vector<RegionFillDomain>>(result);
    ASSERT_NE(nullptr, domains) << fill_failure_text(*result);
    expect_fragments_tile_every_face(*run, *domains);
  }
}

TEST(RegionFillFragments, FragmentsCoverEachRegionsFacesAndFollowItsWalk) {
  const std::array<std::pair<const FixtureRun *, const RegionFillFragmentsResult *>, 2>
      fixtures{{{&prescribed_sphere_run(), &sphere_fill_fragments()},
                {&genus_two_run(), &genus_fill_fragments()}}};
  for (const auto &[run, result] : fixtures) {
    const auto *domains = std::get_if<std::vector<RegionFillDomain>>(result);
    ASSERT_NE(nullptr, domains) << fill_failure_text(*result);
    const auto &plan = run->result.surfaceCellContext.productSnapshots.globalTopologyPlan;
    ASSERT_TRUE(plan.has_value());
    expect_fragments_follow_region_walks(*plan, *domains);
  }
}

// Printed, not asserted: degenerate fragments are measurements.
TEST(RegionFillFragments, FragmentReceiptIsPublished) {
  print_fill_fragment_receipt("Sphere", prescribed_sphere_run(), sphere_fill_fragments());
  print_fill_fragment_receipt("Genus", genus_two_run(), genus_fill_fragments());
}

TEST(RegionFillFragments, RepeatedBuildsGiveEqualFragments) {
  EXPECT_TRUE(build_fill_fragments(prescribed_sphere_run()) == sphere_fill_fragments());
  EXPECT_TRUE(build_fill_fragments(genus_two_run()) == genus_fill_fragments());
}

namespace {

using Barycentric = std::array<ExactRational, 3>;
using BarycentricSegment = std::pair<Barycentric, Barycentric>;

enum class FacePartitionDefect {
  InteriorIncidence,
  OuterCoverage,
  ProperCrossing,
};

const char *face_partition_defect_name(const FacePartitionDefect defect) {
  switch (defect) {
  case FacePartitionDefect::InteriorIncidence:
    return "interior-incidence";
  case FacePartitionDefect::OuterCoverage:
    return "outer-coverage";
  case FacePartitionDefect::ProperCrossing:
    return "proper-crossing";
  }
  return "unknown";
}

// The fraction s of `r` strictly inside the segment p -> q, if it lies there.
std::optional<ExactRational> strictly_inside(const Barycentric &p, const Barycentric &q,
                                             const Barycentric &r) {
  const auto zero = ExactRational::from_integer(0);
  const auto one = ExactRational::from_integer(1);
  if (r == p || r == q) return std::nullopt;
  std::optional<ExactRational> s;
  for (std::size_t k = 0U; k < 3U; ++k) {
    if (q[k] != p[k]) {
      s = (r[k] - p[k]) / (q[k] - p[k]);
      break;
    }
  }
  if (!s || !(*s > zero) || !(*s < one)) return std::nullopt;
  for (std::size_t k = 0U; k < 3U; ++k) {
    if (r[k] != p[k] + *s * (q[k] - p[k])) return std::nullopt;
  }
  return s;
}

// Exact partition check of one source face by the rings of all its
// fragments (barycentric in the face's source orientation). Every ring edge
// is split at every ring vertex on it; each resulting interior segment must
// be used exactly once in each direction, the face's three edges must be
// covered exactly once in the face's orientation, and no two segments may
// cross properly.
std::optional<FacePartitionDefect> face_partition_defect(
    const std::vector<std::vector<Barycentric>> &rings) {
  const auto zero = ExactRational::from_integer(0);
  const auto one = ExactRational::from_integer(1);
  std::set<Barycentric> vertices;
  for (const auto &ring : rings) vertices.insert(ring.begin(), ring.end());
  std::map<BarycentricSegment, std::size_t> directed;
  std::vector<BarycentricSegment> segments;
  for (const auto &ring : rings) {
    for (std::size_t k = 0U; k < ring.size(); ++k) {
      const Barycentric &p = ring[k];
      const Barycentric &q = ring[(k + 1U) % ring.size()];
      std::vector<std::pair<ExactRational, Barycentric>> cuts{{zero, p}, {one, q}};
      for (const auto &r : vertices) {
        if (const auto s = strictly_inside(p, q, r)) cuts.push_back({*s, r});
      }
      std::sort(cuts.begin(), cuts.end());
      for (std::size_t i = 0U; i + 1U < cuts.size(); ++i) {
        const BarycentricSegment segment{cuts[i].second, cuts[i + 1U].second};
        ++directed[segment];
        segments.push_back(segment);
      }
    }
  }
  // The face edge a segment lies on: the corner coordinate opposite it is
  // zero at both ends.
  const auto outer_edge = [&](const BarycentricSegment &segment) -> std::optional<std::size_t> {
    for (std::size_t k = 0U; k < 3U; ++k) {
      if (segment.first[k] == zero && segment.second[k] == zero) return k;
    }
    return std::nullopt;
  };
  for (const auto &[segment, count] : directed) {
    if (outer_edge(segment)) continue;
    const auto reverse = directed.find({segment.second, segment.first});
    if (count != 1U || reverse == directed.end() || reverse->second != 1U) {
      return FacePartitionDefect::InteriorIncidence;
    }
  }
  // The edge opposite corner k runs from corner k + 1 to corner k + 2, along
  // which the coordinate of corner k + 2 grows from 0 to 1.
  for (std::size_t k = 0U; k < 3U; ++k) {
    const std::size_t to = (k + 2U) % 3U;
    std::vector<std::pair<ExactRational, ExactRational>> covered;
    for (const auto &[segment, count] : directed) {
      if (outer_edge(segment) != std::optional<std::size_t>{k}) continue;
      if (!(segment.first[to] < segment.second[to])) return FacePartitionDefect::OuterCoverage;
      for (std::size_t copy = 0U; copy < count; ++copy) {
        covered.push_back({segment.first[to], segment.second[to]});
      }
    }
    std::sort(covered.begin(), covered.end());
    ExactRational at = zero;
    for (const auto &[low, high] : covered) {
      if (low != at) return FacePartitionDefect::OuterCoverage;
      at = high;
    }
    if (at != one) return FacePartitionDefect::OuterCoverage;
  }
  const auto sign = [&](const ExactRational &value) { return value < zero ? -1 : value > zero ? 1 : 0; };
  for (std::size_t i = 0U; i < segments.size(); ++i) {
    for (std::size_t j = i + 1U; j < segments.size(); ++j) {
      const auto &[a, b] = segments[i];
      const auto &[c, d] = segments[j];
      if (a == c || a == d || b == c || b == d) continue;
      if (sign(turn(a, b, c)) * sign(turn(a, b, d)) < 0 &&
          sign(turn(c, d, a)) * sign(turn(c, d, b)) < 0) {
        return FacePartitionDefect::ProperCrossing;
      }
    }
  }
  return std::nullopt;
}

void expect_fragments_partition_every_face(const FixtureRun &run,
                                           const std::vector<RegionFillDomain> &domains) {
  std::map<FaceCorners, std::array<int, 3>> rowByCorners;
  for (Eigen::Index row = 0; row < run.mesh.F.rows(); ++row) {
    const std::array<int, 3> corners{run.mesh.F(row, 0), run.mesh.F(row, 1),
                                     run.mesh.F(row, 2)};
    rowByCorners.emplace(sorted_corners(corners), corners);
  }
  std::map<FaceCorners, std::vector<std::vector<Barycentric>>> ringsByFace;
  for (const auto &[key, corners] : rowByCorners) {
    (void)corners;
    ringsByFace[key];
  }
  for (const auto &domain : domains) {
    for (const auto &fragment : domain.fragments) {
      const auto key = key_corners(fragment.face);
      const auto row = rowByCorners.find(key);
      ASSERT_NE(rowByCorners.end(), row);
      std::vector<Barycentric> ring;
      for (const auto &vertex : fragment.ring) {
        const auto barycentric = row_barycentric(row->second, vertex.point);
        ASSERT_TRUE(barycentric.has_value());
        ring.push_back(*barycentric);
      }
      ringsByFace[key].push_back(std::move(ring));
    }
  }
  for (const auto &[key, rings] : ringsByFace) {
    const auto defect = face_partition_defect(rings);
    EXPECT_FALSE(defect.has_value())
        << "face " << key[0] << ',' << key[1] << ',' << key[2] << ": "
        << (defect ? face_partition_defect_name(*defect) : "");
  }
}

// The face-barycentric point a face-piece breakpoint must be: the piece's
// first end plus the scheduled fraction numerator/denominator of the way to
// its second end, computed here from the schedule alone.
bool face_piece_point_follows_schedule(
    const directional::geometry::ConformitySupportPiece &piece,
    const directional::geometry::ConformityBreakpointLocation &location,
    const ExactSourcePoint &point) {
  const auto fraction =
      ExactRational::from_exact_fraction(location.localNumerator, location.localDenominator);
  const auto first = carrier_coordinates(piece, piece.first);
  const auto second = carrier_coordinates(piece, piece.second);
  const auto at = carrier_coordinates(piece, point);
  if (!fraction || !first || !second || !at || at->size() != 3U) return false;
  for (std::size_t k = 0U; k < 3U; ++k) {
    if ((*at)[k] != (*first)[k] + *fraction * ((*second)[k] - (*first)[k])) return false;
  }
  return true;
}

using OccurrenceCounts = std::map<DirectedFacePiece, std::size_t>;

enum class OccurrenceMismatchKind {
  /** Planned but never observed. */
  Missing,
  /** Observed but not planned. */
  Unplanned,
  /** Planned and observed, a different number of times. */
  Multiplicity,
};

const char *occurrence_mismatch_kind_name(const OccurrenceMismatchKind kind) {
  switch (kind) {
  case OccurrenceMismatchKind::Missing:
    return "missing";
  case OccurrenceMismatchKind::Unplanned:
    return "unplanned";
  case OccurrenceMismatchKind::Multiplicity:
    return "multiplicity";
  }
  return "unknown";
}

// The first directed occurrence, in key order, whose planned and observed
// counts differ.
struct OccurrenceMismatch {
  OccurrenceMismatchKind kind = OccurrenceMismatchKind::Missing;
  DirectedFacePiece occurrence;
  std::size_t planned = 0U;
  std::size_t observed = 0U;
};

std::optional<OccurrenceMismatch> occurrence_mismatch(const OccurrenceCounts &planned,
                                                      const OccurrenceCounts &observed) {
  std::set<DirectedFacePiece> keys;
  for (const auto &[occurrence, count] : planned) {
    (void)count;
    keys.insert(occurrence);
  }
  for (const auto &[occurrence, count] : observed) {
    (void)count;
    keys.insert(occurrence);
  }
  for (const auto &key : keys) {
    const auto plannedAt = planned.find(key);
    const auto observedAt = observed.find(key);
    const std::size_t wanted = plannedAt == planned.end() ? 0U : plannedAt->second;
    const std::size_t seen = observedAt == observed.end() ? 0U : observedAt->second;
    if (wanted == seen) continue;
    const auto kind = seen == 0U     ? OccurrenceMismatchKind::Missing
                      : wanted == 0U ? OccurrenceMismatchKind::Unplanned
                                     : OccurrenceMismatchKind::Multiplicity;
    return OccurrenceMismatch{kind, key, wanted, seen};
  }
  return std::nullopt;
}

std::string occurrence_mismatch_text(const std::optional<OccurrenceMismatch> &mismatch) {
  if (!mismatch) return "";
  return std::string(occurrence_mismatch_kind_name(mismatch->kind)) +
         " planned=" + std::to_string(mismatch->planned) +
         " observed=" + std::to_string(mismatch->observed);
}

// Source faces keyed by their corners, and the face whose source orientation
// runs each directed mesh edge.
struct FaceOrientation {
  std::map<FaceCorners, directional::authority::SourceFaceTopologyKey> faceByCorners;
  std::map<std::pair<int, int>, FaceCorners> faceByDirectedEdge;
};

FaceOrientation face_orientation_of(const FixtureRun &run,
                                    const std::vector<RegionFillDomain> &domains) {
  FaceOrientation orientation;
  for (const auto &domain : domains) {
    for (const auto &fragment : domain.fragments) {
      orientation.faceByCorners.emplace(key_corners(fragment.face), fragment.face);
    }
  }
  for (Eigen::Index row = 0; row < run.mesh.F.rows(); ++row) {
    const std::array<int, 3> corners{run.mesh.F(row, 0), run.mesh.F(row, 1),
                                     run.mesh.F(row, 2)};
    for (std::size_t k = 0U; k < 3U; ++k) {
      orientation.faceByDirectedEdge.emplace(
          std::pair<int, int>{corners[k], corners[(k + 1U) % 3U]}, sorted_corners(corners));
    }
  }
  return orientation;
}

// The walk's occurrences: each face piece in its face, and each edge piece
// in the face its direction keeps on the left, both in walk direction.
std::variant<OccurrenceCounts, std::string> planned_occurrences(
    const directional::geometry::GlobalTopologyPlan &plan,
    const directional::geometry::GlobalTopologyRegion &region,
    const FaceOrientation &orientation) {
  OccurrenceCounts counts;
  for (const auto &oriented : region.boundary) {
    const auto *arc = plan.find_arc(oriented.arc);
    if (arc == nullptr) return std::string("walk arc missing");
    for (const auto &piece : directional::authority::exact_source_path_for_orientation(
             arc->sourcePath, oriented.orientation)) {
      if (const auto *face =
              std::get_if<directional::authority::SourceFaceInteriorSupport>(&piece.carrier)) {
        ++counts[{face->face, piece.first, piece.second}];
        continue;
      }
      const auto *edge = std::get_if<directional::authority::SourceEdgeSupport>(&piece.carrier);
      if (edge == nullptr) return std::string("walk piece on a vertex carrier");
      const auto first = parameter_on(edge->edge, piece.first);
      const auto second = parameter_on(edge->edge, piece.second);
      if (!first || !second || *first == *second) return std::string("edge piece off its edge");
      const int low = static_cast<int>(edge->edge.first().index());
      const int high = static_cast<int>(edge->edge.second().index());
      const auto directedEdge = *first < *second ? std::pair{low, high} : std::pair{high, low};
      const auto leftFace = orientation.faceByDirectedEdge.find(directedEdge);
      if (leftFace == orientation.faceByDirectedEdge.end()) return std::string("no left face");
      const auto face = orientation.faceByCorners.find(leftFace->second);
      if (face == orientation.faceByCorners.end()) return std::string("left face has no fragment");
      ++counts[{face->second, piece.first, piece.second}];
    }
  }
  return counts;
}

// The rings' occurrences: a ring edge that is an arc's face piece counts once;
// ring edges on a mesh edge are attributed to the one arc edge piece whose
// interval holds them, and count once per piece they tile exactly in one
// direction. A ring edge held by two edge pieces cannot be attributed.
std::variant<OccurrenceCounts, std::string> observed_occurrences(
    const directional::geometry::GlobalTopologyPlan &plan, const RegionFillDomain &domain) {
  struct EdgePiece {
    directional::authority::SourceEdgeTopologyKey edge;
    ExactRational low;
    ExactRational high;
    ExactSourcePoint lowPoint;
    ExactSourcePoint highPoint;
  };
  std::set<DirectedFacePiece> facePieces;
  std::vector<EdgePiece> edgePieces;
  for (const auto &arc : plan.arcs()) {
    for (const auto &piece : arc.sourcePath) {
      if (const auto *face =
              std::get_if<directional::authority::SourceFaceInteriorSupport>(&piece.carrier)) {
        facePieces.insert({face->face, piece.first, piece.second});
        facePieces.insert({face->face, piece.second, piece.first});
      } else if (const auto *edge =
                     std::get_if<directional::authority::SourceEdgeSupport>(&piece.carrier)) {
        const auto first = parameter_on(edge->edge, piece.first);
        const auto second = parameter_on(edge->edge, piece.second);
        if (!first || !second) return std::string("edge piece off its edge");
        if (*first < *second) {
          edgePieces.push_back({edge->edge, *first, *second, piece.first, piece.second});
        } else {
          edgePieces.push_back({edge->edge, *second, *first, piece.second, piece.first});
        }
      }
    }
  }
  OccurrenceCounts counts;
  // (face, edge piece, rising) -> covered intervals.
  std::map<std::tuple<directional::authority::SourceFaceTopologyKey, std::size_t, bool>,
           std::vector<std::pair<ExactRational, ExactRational>>>
      covered;
  for (const auto &fragment : domain.fragments) {
    const auto &ring = fragment.ring;
    for (std::size_t k = 0U; k < ring.size(); ++k) {
      const auto &u = ring[k].point;
      const auto &v = ring[(k + 1U) % ring.size()].point;
      if (facePieces.count({fragment.face, u, v}) != 0U) {
        ++counts[{fragment.face, u, v}];
        continue;
      }
      std::optional<std::size_t> holder;
      bool rising = false;
      std::pair<ExactRational, ExactRational> interval;
      for (std::size_t p = 0U; p < edgePieces.size(); ++p) {
        const auto &piece = edgePieces[p];
        const auto pu = parameter_on(piece.edge, u);
        const auto pv = parameter_on(piece.edge, v);
        if (!pu || !pv) continue;
        const auto &low = std::min(*pu, *pv);
        const auto &high = std::max(*pu, *pv);
        if (!(piece.low <= low && high <= piece.high)) continue;
        if (holder) return std::string("ring edge held by two edge pieces");
        holder = p;
        rising = *pu < *pv;
        interval = {low, high};
      }
      if (holder) covered[{fragment.face, *holder, rising}].push_back(interval);
    }
  }
  for (auto &[key, intervals] : covered) {
    const auto &[face, index, rising] = key;
    const auto &piece = edgePieces[index];
    std::sort(intervals.begin(), intervals.end());
    ExactRational at = piece.low;
    for (const auto &[low, high] : intervals) {
      if (low != at) return std::string("edge piece not tiled by ring edges");
      at = high;
    }
    if (at != piece.high) return std::string("edge piece not tiled by ring edges");
    if (rising) {
      ++counts[{face, piece.lowPoint, piece.highPoint}];
    } else {
      ++counts[{face, piece.highPoint, piece.lowPoint}];
    }
  }
  return counts;
}

void expect_ring_occurrences_match_walks(const FixtureRun &run,
                                         const std::vector<RegionFillDomain> &domains) {
  const auto &plan = run.result.surfaceCellContext.productSnapshots.globalTopologyPlan;
  ASSERT_TRUE(plan.has_value());
  ASSERT_EQ(plan->regions().size(), domains.size());
  const auto orientation = face_orientation_of(run, domains);
  std::size_t edgeOccurrences = 0U;
  for (std::size_t r = 0U; r < domains.size(); ++r) {
    SCOPED_TRACE(::testing::Message() << "region=" << domains[r].region.index());
    const auto planned = planned_occurrences(*plan, plan->regions()[r], orientation);
    const auto observed = observed_occurrences(*plan, domains[r]);
    ASSERT_TRUE(std::holds_alternative<OccurrenceCounts>(planned))
        << std::get<std::string>(planned);
    ASSERT_TRUE(std::holds_alternative<OccurrenceCounts>(observed))
        << std::get<std::string>(observed);
    const auto mismatch = occurrence_mismatch(std::get<OccurrenceCounts>(planned),
                                              std::get<OccurrenceCounts>(observed));
    EXPECT_FALSE(mismatch.has_value()) << occurrence_mismatch_text(mismatch);
    for (const auto &oriented : plan->regions()[r].boundary) {
      const auto *arc = plan->find_arc(oriented.arc);
      ASSERT_NE(nullptr, arc);
      for (const auto &piece : arc->sourcePath) {
        edgeOccurrences +=
            std::holds_alternative<directional::authority::SourceEdgeSupport>(piece.carrier)
                ? 1U
                : 0U;
      }
    }
  }
  std::cout << "RegionFillOccurrences regions=" << domains.size()
            << " walkEdgePieces=" << edgeOccurrences << '\n';
}

const std::vector<RegionFillDomain> &built_domains(const RegionFillFragmentsResult &result) {
  return std::get<std::vector<RegionFillDomain>>(result);
}

} // namespace

// KK1: the fragments of all regions partition every source face exactly.
TEST(RegionFillFragments, FragmentsPartitionEverySourceFaceByExactSegmentIncidence) {
  const std::array<std::pair<const FixtureRun *, const RegionFillFragmentsResult *>, 2>
      fixtures{{{&prescribed_sphere_run(), &sphere_fill_fragments()},
                {&genus_two_run(), &genus_fill_fragments()}}};
  for (const auto &[run, result] : fixtures) {
    ASSERT_TRUE(std::holds_alternative<std::vector<RegionFillDomain>>(*result))
        << fill_failure_text(*result);
    expect_fragments_partition_every_face(*run, built_domains(*result));
  }
}

// Two copies of a half-face ring have the face's total area and are each
// simple and counter-clockwise, yet leave half the face uncovered.
TEST(RegionFillFragments, FacePartitionOracleRejectsTwoCopiesOfAHalfFace) {
  const auto zero = ExactRational::from_integer(0);
  const auto one = ExactRational::from_integer(1);
  const auto half = *ExactRational::from_exact_fraction(EInt(1), EInt(2));
  const std::vector<Barycentric> halfFace{{one, zero, zero}, {zero, one, zero}, {half, zero, half}};
  ExactRational twiceArea = zero;
  for (std::size_t k = 0U; k < halfFace.size(); ++k) {
    const auto &a = halfFace[k];
    const auto &b = halfFace[(k + 1U) % halfFace.size()];
    twiceArea = twiceArea + a[1] * b[2] - a[2] * b[1];
  }
  EXPECT_TRUE(twiceArea + twiceArea == one) << "the copies must have the face's area";
  // The checks of FragmentsTileEverySourceFaceExactlyOnce all pass on each
  // copy: counter-clockwise, no repeated point, no meeting non-adjacent ring
  // edges; and the two copies' areas add up to the face's.
  EXPECT_TRUE(twiceArea > zero) << "ring is not counter-clockwise";
  EXPECT_EQ(halfFace.size(), std::set<Barycentric>(halfFace.begin(), halfFace.end()).size());
  for (std::size_t i = 0U; i < halfFace.size(); ++i) {
    for (std::size_t j = i + 2U; j < halfFace.size(); ++j) {
      if (i == 0U && j + 1U == halfFace.size()) continue;
      EXPECT_FALSE(closed_segments_meet(halfFace[i], halfFace[(i + 1U) % halfFace.size()],
                                        halfFace[j], halfFace[(j + 1U) % halfFace.size()]));
    }
  }
  const auto defect = face_partition_defect({halfFace, halfFace});
  ASSERT_TRUE(defect.has_value());
  EXPECT_EQ(FacePartitionDefect::InteriorIncidence, *defect)
      << face_partition_defect_name(*defect);
  EXPECT_FALSE(face_partition_defect({{{one, zero, zero}, {zero, one, zero}, {zero, zero, one}}})
                   .has_value());
}

// KK2: every breakpoint is its scheduled fraction of its piece, on a face
// piece in face-barycentric coordinates and on an edge piece in the edge
// parameter. The sphere must supply interior non-midpoint face witnesses;
// genus_two's boundary runs along mesh edges only, so it has none.
TEST(BreakpointSourcePoint, EveryFacePieceBreakpointIsItsScheduledFraction) {
  const auto zero = ExactRational::from_integer(0);
  const auto one = ExactRational::from_integer(1);
  const auto half = *ExactRational::from_exact_fraction(EInt(1), EInt(2));
  const std::array<std::pair<const char *, const FixtureRun *>, 2> fixtures{
      {{"sphere_prescribed", &prescribed_sphere_run()}, {"genus_two", &genus_two_run()}}};
  for (const auto &[fixture, run] : fixtures) {
    const auto &baseline = run->result.surfaceCellContext.productSnapshots.globalConformityBaseline;
    ASSERT_TRUE(baseline.has_value()) << fixture;
    std::size_t reached = 0U, faceReached = 0U, interiorNotMidpoint = 0U, edgeReached = 0U;
    for (const auto &entry : baseline->schedule()) {
      const std::size_t count = std::stoull(entry.count.to_string());
      for (std::size_t j = 0U; j <= count; ++j) {
        const auto where = [&](const char *carrier) {
          return ::testing::Message() << "fixture=" << fixture
                                      << " span=" << entry.span.network_arc().index()
                                      << " ordinal=" << j << " carrier=" << carrier;
        };
        const EInt ordinal(static_cast<long long>(j));
        const auto location = baseline->breakpoint_location(entry.span, ordinal);
        ASSERT_TRUE(location.has_value()) << where("unresolved");
        ASSERT_LT(location->supportPieceIndex, entry.supportPieces.size())
            << where("out-of-range");
        ++reached;
        const auto &piece = entry.supportPieces[location->supportPieceIndex];
        const bool onFace =
            std::holds_alternative<directional::authority::SourceFaceInteriorSupport>(
                piece.carrier);
        const bool onEdge =
            std::holds_alternative<directional::authority::SourceEdgeSupport>(piece.carrier);
        if (!onFace && !onEdge) {
          ADD_FAILURE() << where("vertex") << ": a breakpoint piece has a vertex carrier";
          continue;
        }
        const char *carrier = onFace ? "face" : "edge";
        const auto result =
            directional::geometry::breakpoint_source_point(*baseline, entry.span, ordinal);
        ASSERT_TRUE(std::holds_alternative<ExactSourcePoint>(result)) << where(carrier);
        const auto &point = std::get<ExactSourcePoint>(result);
        const auto fraction = ExactRational::from_exact_fraction(location->localNumerator,
                                                                 location->localDenominator);
        ASSERT_TRUE(fraction.has_value()) << where(carrier);
        if (onFace) {
          EXPECT_TRUE(face_piece_point_follows_schedule(piece, *location, point))
              << where(carrier);
          ++faceReached;
          if (*fraction > zero && *fraction < one && *fraction != half) ++interiorNotMidpoint;
          continue;
        }
        // The edge parameter: piece start plus the scheduled fraction of the
        // piece's parameter interval, computed here from the schedule alone.
        const auto start = carrier_coordinates(piece, piece.first);
        const auto end = carrier_coordinates(piece, piece.second);
        const auto at = carrier_coordinates(piece, point);
        ASSERT_TRUE(start && end && at) << where(carrier);
        EXPECT_TRUE(at->front() == start->front() + *fraction * (end->front() - start->front()))
            << where(carrier);
        ++edgeReached;
      }
    }
    EXPECT_GT(reached, 0U) << "fixture=" << fixture;
    if (std::string(fixture) == "sphere_prescribed") {
      EXPECT_GT(faceReached, 0U) << "fixture=" << fixture << " carrier=face";
      EXPECT_GT(interiorNotMidpoint, 0U) << "fixture=" << fixture << " carrier=face";
    } else {
      EXPECT_EQ(0U, faceReached)
          << "fixture=" << fixture << " carrier=face: genus_two's boundary arcs run "
          << "along mesh edges only (its fragments are its 244 whole faces, row 1029; "
          << "the per-face partition holds, row 1031; 184 edge-piece occurrences, row "
          << "1035), so a face-supported breakpoint needs review";
      EXPECT_GT(edgeReached, 0U) << "fixture=" << fixture << " carrier=edge";
    }
  }
}

// t -> 3t^2 - 2t^3 keeps both ends, the midpoint, order and reversal, but it
// is not the scheduled fraction. Applied to every breakpoint of one sphere
// span, it passes each check of
// EverySphereAndGenusSpanBreakpointLiesInOrderOnItsSupport (ends, on its
// piece, strict order, reversal), and only the scheduled-fraction check
// rejects it.
TEST(BreakpointSourcePoint, ScheduledFractionOracleRejectsASymmetricWarp) {
  namespace baseline_detail = directional::geometry::global_conformity_baseline_detail;
  const auto zero = ExactRational::from_integer(0);
  const auto one = ExactRational::from_integer(1);
  const auto half = *ExactRational::from_exact_fraction(EInt(1), EInt(2));
  const auto &run = prescribed_sphere_run();
  const auto &baseline = run.result.surfaceCellContext.productSnapshots.globalConformityBaseline;
  ASSERT_TRUE(baseline.has_value());
  ASSERT_TRUE(run.result.surfaceCellContext.hasMetricField);
  const auto &targetSize = run.result.surfaceCellContext.metricField.targetSize;
  const auto local_fraction = [](const directional::geometry::ConformityBreakpointLocation &l) {
    return ExactRational::from_exact_fraction(l.localNumerator, l.localDenominator);
  };
  const auto is_face = [](const directional::geometry::ConformitySupportPiece &piece) {
    return std::holds_alternative<directional::authority::SourceFaceInteriorSupport>(
        piece.carrier);
  };
  // The breakpoint at fraction 3t^2 - 2t^3 of its piece instead of t.
  const auto warped_point = [&](const directional::geometry::ConformitySupportPiece &piece,
                                const directional::geometry::ConformityBreakpointLocation &l)
      -> std::optional<ExactSourcePoint> {
    const auto t = local_fraction(l);
    const auto first = carrier_coordinates(piece, piece.first);
    const auto second = carrier_coordinates(piece, piece.second);
    if (!t || !first || !second) return std::nullopt;
    const auto w = ExactRational::from_integer(3) * *t * *t -
                   ExactRational::from_integer(2) * *t * *t * *t;
    if (const auto *face =
            std::get_if<directional::authority::SourceFaceInteriorSupport>(&piece.carrier)) {
      std::array<ExactRational, 3> barycentric{zero, zero, zero};
      for (std::size_t k = 0U; k < 3U; ++k) {
        barycentric[k] = (*first)[k] + w * ((*second)[k] - (*first)[k]);
      }
      return directional::authority::canonical_exact_source_face_point(face->face, barycentric).to_optional();
    }
    const auto *edge = std::get_if<directional::authority::SourceEdgeSupport>(&piece.carrier);
    if (edge == nullptr) return std::nullopt;
    return directional::authority::canonical_exact_source_edge_point(
        edge->edge, first->front() + w * (second->front() - first->front())).to_optional();
  };
  for (const auto &entry : baseline->schedule()) {
    const auto &support = entry.supportPieces;
    const std::size_t count = std::stoull(entry.count.to_string());
    bool hasWitness = false;
    for (std::size_t j = 1U; j < count && !hasWitness; ++j) {
      const auto location = baseline->breakpoint_location(entry.span, EInt(static_cast<long long>(j)));
      ASSERT_TRUE(location.has_value());
      const auto t = local_fraction(*location);
      hasWitness = is_face(support[location->supportPieceIndex]) && t && *t > zero &&
                   *t < one && *t != half;
    }
    if (!hasWitness) continue;
    SCOPED_TRACE(::testing::Message() << "span=" << entry.span.network_arc().index());
    const auto reversedSupport = directional::authority::reverse_exact_source_path(support);
    const auto reversedRuns = baseline_detail::derive_partition_stable_metric_runs(
        {entry.span, reversedSupport}, run.mesh.V, targetSize);
    ASSERT_TRUE(reversedRuns.has_value());
    std::size_t rejected = 0U;
    std::optional<std::pair<std::size_t, ExactRational>> previous;
    for (std::size_t j = 0U; j <= count; ++j) {
      SCOPED_TRACE(::testing::Message() << "ordinal=" << j);
      const EInt ordinal(static_cast<long long>(j));
      const auto location = baseline->breakpoint_location(entry.span, ordinal);
      ASSERT_TRUE(location.has_value());
      const auto &piece = support[location->supportPieceIndex];
      const auto warped = warped_point(piece, *location);
      ASSERT_TRUE(warped.has_value());
      // The old checks: ends, on its piece, strict order, reversal.
      if (j == 0U) { EXPECT_TRUE(*warped == support.front().first); }
      if (j == count) { EXPECT_TRUE(*warped == support.back().second); }
      EXPECT_TRUE(directional::authority::exact_source_support_contains_point(piece.carrier,
                                                                              *warped));
      const auto fraction = fraction_along_piece(piece, *warped);
      ASSERT_TRUE(fraction.has_value());
      std::pair<std::size_t, ExactRational> key{location->supportPieceIndex, *fraction};
      if (key.second == one && key.first + 1U < support.size()) key = {key.first + 1U, zero};
      if (previous) { EXPECT_TRUE(*previous < key); }
      previous = key;
      const auto reversedLocation = baseline_detail::derive_metric_breakpoint_location(
          entry.span, reversedSupport.size(), *reversedRuns, entry.count,
          EInt(static_cast<long long>(count - j)));
      ASSERT_TRUE(reversedLocation.has_value());
      const auto reversed =
          warped_point(reversedSupport[reversedLocation->supportPieceIndex], *reversedLocation);
      ASSERT_TRUE(reversed.has_value());
      EXPECT_TRUE(*reversed == *warped);
      // The scheduled-fraction check: it accepts the product's point and
      // rejects the warped one exactly where the warp moves it.
      if (!is_face(piece)) continue;
      const auto actual =
          directional::geometry::breakpoint_source_point(*baseline, entry.span, ordinal);
      ASSERT_TRUE(std::holds_alternative<ExactSourcePoint>(actual));
      EXPECT_TRUE(face_piece_point_follows_schedule(piece, *location,
                                                    std::get<ExactSourcePoint>(actual)));
      const auto t = local_fraction(*location);
      ASSERT_TRUE(t.has_value());
      const bool moved = *t > zero && *t < one && *t != half;
      EXPECT_EQ(!moved, face_piece_point_follows_schedule(piece, *location, *warped));
      rejected += moved ? 1U : 0U;
    }
    EXPECT_GT(rejected, 0U);
    return;
  }
  FAIL() << "no sphere span with an interior non-midpoint face-piece breakpoint";
}

// KK3: each region's ring edges, counted and directed, are exactly the
// walk's face and edge pieces (slides, rails, cuts).
TEST(RegionFillFragments, RingOccurrencesMatchTheWalkWithMultiplicityIncludingEdgePieces) {
  const std::array<std::pair<const FixtureRun *, const RegionFillFragmentsResult *>, 2>
      fixtures{{{&prescribed_sphere_run(), &sphere_fill_fragments()},
                {&genus_two_run(), &genus_fill_fragments()}}};
  for (const auto &[run, result] : fixtures) {
    ASSERT_TRUE(std::holds_alternative<std::vector<RegionFillDomain>>(*result))
        << fill_failure_text(*result);
    expect_ring_occurrences_match_walks(*run, built_domains(*result));
  }
}

TEST(RegionFillFragments, OccurrenceOracleRejectsADuplicatedOccurrence) {
  const auto &run = prescribed_sphere_run();
  ASSERT_TRUE(std::holds_alternative<std::vector<RegionFillDomain>>(sphere_fill_fragments()));
  const auto &domains = built_domains(sphere_fill_fragments());
  const auto &plan = run.result.surfaceCellContext.productSnapshots.globalTopologyPlan;
  ASSERT_TRUE(plan.has_value());
  ASSERT_FALSE(domains.empty());
  const auto planned =
      planned_occurrences(*plan, plan->regions().front(), face_orientation_of(run, domains));
  const auto observed = observed_occurrences(*plan, domains.front());
  ASSERT_TRUE(std::holds_alternative<OccurrenceCounts>(planned));
  ASSERT_TRUE(std::holds_alternative<OccurrenceCounts>(observed));
  auto duplicated = std::get<OccurrenceCounts>(observed);
  ASSERT_FALSE(duplicated.empty());
  const DirectedFacePiece duplicate = duplicated.begin()->first;
  const std::size_t once = duplicated.begin()->second;
  ++duplicated.begin()->second;
  // The oracle names the duplicated occurrence and its two counts.
  const auto mismatch = occurrence_mismatch(std::get<OccurrenceCounts>(planned), duplicated);
  ASSERT_TRUE(mismatch.has_value());
  EXPECT_EQ(OccurrenceMismatchKind::Multiplicity, mismatch->kind)
      << occurrence_mismatch_text(mismatch);
  EXPECT_TRUE(mismatch->occurrence == duplicate);
  EXPECT_EQ(once, mismatch->planned);
  EXPECT_EQ(once + 1U, mismatch->observed);
  EXPECT_FALSE(occurrence_mismatch(std::get<OccurrenceCounts>(planned),
                                   std::get<OccurrenceCounts>(observed))
                   .has_value());
  EXPECT_TRUE(occurrence_mismatch(std::get<OccurrenceCounts>(planned), duplicated).has_value());
}

namespace {

using directional::geometry::RegionFillTriangulation;
using directional::geometry::RegionFillTriangulationFailure;
using directional::geometry::RegionFillTriangulationFailureReason;
using directional::geometry::RegionFillTriangulationResult;

struct FillInputs {
  std::vector<directional::geometry::RegionBoundarySchedule> schedules;
  directional::geometry::RegionCornerSidesResult cornerSides;
};

std::optional<FillInputs> fill_inputs_of(const FixtureRun &run) {
  const auto &snapshots = run.result.surfaceCellContext.productSnapshots;
  if (!snapshots.globalTopologyPlan || !snapshots.globalConformityBaseline ||
      !snapshots.fieldAlignedCurveNetwork) {
    return std::nullopt;
  }
  const auto built = directional::geometry::build_region_boundary_schedules(
      *snapshots.globalTopologyPlan, *snapshots.globalConformityBaseline);
  const auto *schedules =
      std::get_if<std::vector<directional::geometry::RegionBoundarySchedule>>(&built);
  if (schedules == nullptr) return std::nullopt;
  return FillInputs{*schedules, directional::geometry::build_region_corner_sides(
                                    *snapshots.globalTopologyPlan,
                                    *snapshots.fieldAlignedCurveNetwork, *schedules)};
}

std::optional<std::vector<RegionFillTriangulationResult>> triangulate_fill(
    const FixtureRun &run, const RegionFillFragmentsResult &fragments,
    const std::size_t workLimit = directional::geometry::kRegionFillTriangulationWorkLimit) {
  const auto inputs = fill_inputs_of(run);
  const auto *domains = std::get_if<std::vector<RegionFillDomain>>(&fragments);
  if (!inputs || domains == nullptr) return std::nullopt;
  const auto &snapshots = run.result.surfaceCellContext.productSnapshots;
  return directional::geometry::triangulate_region_fill_domains(
      *snapshots.globalTopologyPlan, *snapshots.globalConformityBaseline, inputs->schedules,
      inputs->cornerSides, *domains, workLimit);
}

const std::optional<std::vector<RegionFillTriangulationResult>> &sphere_triangulations() {
  static const auto result = triangulate_fill(prescribed_sphere_run(), sphere_fill_fragments());
  return result;
}

std::string triangulation_failure_text(const RegionFillTriangulationResult &result) {
  const auto *failure = std::get_if<RegionFillTriangulationFailure>(&result);
  if (failure == nullptr) return "built";
  return std::string(
             directional::geometry::region_fill_triangulation_failure_reason_name(failure->reason)) +
         " region=" + (failure->region ? std::to_string(failure->region->index()) : "-");
}

// The walk's expected boundary: every piece end and every breakpoint inside
// a piece, in walk order from the start corner of side 0, each with its
// logical side (a corner on the side it starts) and corner flag.
struct ExpectedBoundaryVertex {
  ExactSourcePoint point;
  std::size_t side = 0U;
  bool corner = false;
};

std::optional<std::vector<ExpectedBoundaryVertex>> expected_boundary(
    const directional::geometry::GlobalTopologyPlan &plan,
    const directional::geometry::GlobalConformityBaselinePlan &baseline,
    const directional::geometry::RegionBoundarySchedule &schedule,
    const directional::geometry::RegionCornerSides &sides) {
  if (sides.corners.empty()) return std::nullopt;
  const std::size_t walkSize = schedule.sides.size();
  std::vector<ExpectedBoundaryVertex> expected;
  std::size_t side = 0U;
  for (std::size_t step = 0U; step < walkSize; ++step) {
    const std::size_t index = (sides.corners.front().scheduleSide + step) % walkSize;
    const auto &walkSide = schedule.sides[index];
    if (side + 1U < sides.corners.size() &&
        index == sides.corners[side + 1U].scheduleSide) {
      ++side;
    }
    const bool cornerHere = index == sides.corners[side].scheduleSide;
    const auto *arc = plan.find_arc(walkSide.arc.arc);
    const auto *entry = baseline.find_schedule(walkSide.span);
    if (arc == nullptr || entry == nullptr) return std::nullopt;
    std::vector<ExactSourcePoint> breakpoints;
    for (EInt ordinal(0); ordinal <= entry->count; ordinal += EInt(1)) {
      const auto point =
          directional::geometry::breakpoint_source_point(baseline, walkSide.span, ordinal);
      if (!std::holds_alternative<ExactSourcePoint>(point)) return std::nullopt;
      breakpoints.push_back(std::get<ExactSourcePoint>(point));
    }
    const auto path = directional::authority::exact_source_path_for_orientation(
        arc->sourcePath, walkSide.arc.orientation);
    for (std::size_t p = 0U; p < path.size(); ++p) {
      const auto &piece = path[p];
      expected.push_back({piece.first, side, p == 0U && cornerHere});
      std::vector<std::pair<ExactRational, ExactSourcePoint>> inside;
      for (const auto &point : breakpoints) {
        const auto fraction = fraction_along_piece(piece, point);
        if (fraction && *fraction > ExactRational::from_integer(0) &&
            *fraction < ExactRational::from_integer(1)) {
          inside.push_back({*fraction, point});
        }
      }
      std::sort(inside.begin(), inside.end());
      for (const auto &[fraction, point] : inside) {
        (void)fraction;
        expected.push_back({point, side, false});
      }
    }
  }
  return expected;
}

struct TriangulationCensus {
  std::size_t interiorVertices = 0U;
  std::size_t sameSideEdges = 0U;
  std::size_t differentSideEdges = 0U;
};

// Disc topology, positive triangles, area per face, boundary order and
// breakpoint binding, checked from the triangles and the plan alone.
void expect_region_triangulation_is_bound_disc(
    const FixtureRun &run, const directional::geometry::GlobalTopologyPlan &plan,
    const directional::geometry::GlobalConformityBaselinePlan &baseline,
    const directional::geometry::RegionBoundarySchedule &schedule,
    const directional::geometry::RegionCornerSides &sides, const RegionFillDomain &domain,
    const RegionFillTriangulation &triangulation, TriangulationCensus &census) {
  const auto zero = ExactRational::from_integer(0);
  const auto &vertices = triangulation.vertices;
  const auto &triangles = triangulation.triangles;
  ASSERT_FALSE(triangles.empty());
  // Disc topology.
  std::map<std::pair<std::size_t, std::size_t>, std::size_t> directed;
  std::set<std::size_t> used;
  for (const auto &triangle : triangles) {
    for (std::size_t k = 0U; k < 3U; ++k) {
      ASSERT_LT(triangle.vertices[k], vertices.size());
      used.insert(triangle.vertices[k]);
      ++directed[{triangle.vertices[k], triangle.vertices[(k + 1U) % 3U]}];
    }
  }
  EXPECT_EQ(vertices.size(), used.size()) << "a vertex is in no triangle";
  std::set<std::pair<std::size_t, std::size_t>> undirected;
  std::map<std::size_t, std::size_t> next;
  for (const auto &[edge, count] : directed) {
    EXPECT_EQ(1U, count) << "directed edge used twice";
    undirected.insert(std::minmax(edge.first, edge.second));
    if (directed.count({edge.second, edge.first}) == 0U) {
      EXPECT_TRUE(next.emplace(edge.first, edge.second).second) << "boundary branches";
    }
  }
  EXPECT_EQ(1, static_cast<long long>(used.size()) -
                   static_cast<long long>(undirected.size()) +
                   static_cast<long long>(triangles.size()));
  ASSERT_FALSE(next.empty());
  ASSERT_EQ(next.size(), triangulation.boundary.size());
  for (std::size_t k = 0U; k < triangulation.boundary.size(); ++k) {
    const auto found = next.find(triangulation.boundary[k].vertex);
    ASSERT_NE(next.end(), found);
    EXPECT_EQ(triangulation.boundary[(k + 1U) % triangulation.boundary.size()].vertex,
              found->second)
        << "boundary cycle breaks at " << k;
  }
  // The cycle is the walk, with its corners and sides.
  const auto expected = expected_boundary(plan, baseline, schedule, sides);
  ASSERT_TRUE(expected.has_value());
  ASSERT_EQ(expected->size(), triangulation.boundary.size());
  for (std::size_t k = 0U; k < expected->size(); ++k) {
    const auto &have = triangulation.boundary[k];
    const auto &want = (*expected)[k];
    EXPECT_TRUE(vertices[have.vertex] == want.point) << "boundary point " << k;
    EXPECT_EQ(want.side, have.side) << "boundary side " << k;
    EXPECT_EQ(want.corner, have.corner) << "boundary corner " << k;
  }
  // Positive triangles and area per face.
  std::map<FaceCorners, std::array<int, 3>> rowByCorners;
  for (Eigen::Index row = 0; row < run.mesh.F.rows(); ++row) {
    const std::array<int, 3> corners{run.mesh.F(row, 0), run.mesh.F(row, 1),
                                     run.mesh.F(row, 2)};
    rowByCorners.emplace(sorted_corners(corners), corners);
  }
  std::map<FaceCorners, ExactRational> triangleArea;
  std::map<FaceCorners, ExactRational> fragmentArea;
  for (const auto &triangle : triangles) {
    const auto key = key_corners(triangle.face);
    const auto row = rowByCorners.find(key);
    ASSERT_NE(rowByCorners.end(), row);
    std::array<std::array<ExactRational, 3>, 3> coordinates;
    for (std::size_t k = 0U; k < 3U; ++k) {
      const auto barycentric = row_barycentric(row->second, vertices[triangle.vertices[k]]);
      ASSERT_TRUE(barycentric.has_value());
      coordinates[k] = *barycentric;
    }
    const auto area = turn(coordinates[0], coordinates[1], coordinates[2]);
    EXPECT_TRUE(area > zero) << "triangle not strictly positive";
    auto &sum = triangleArea.emplace(key, zero).first->second;
    sum = sum + area;
  }
  for (const auto &fragment : domain.fragments) {
    const auto key = key_corners(fragment.face);
    ExactRational area = zero;
    for (std::size_t k = 0U; k < fragment.ring.size(); ++k) {
      const auto &a = fragment.ring[k].barycentric;
      const auto &b = fragment.ring[(k + 1U) % fragment.ring.size()].barycentric;
      area = area + a[1] * b[2] - a[2] * b[1];
    }
    auto &sum = fragmentArea.emplace(key, zero).first->second;
    sum = sum + area;
  }
  EXPECT_TRUE(triangleArea == fragmentArea) << "triangle area differs from fragment area";
  // Breakpoints: each exactly once, in walk order, and count_k per side.
  std::map<ExactSourcePoint, std::vector<std::size_t>> boundaryAt;
  for (std::size_t k = 0U; k < triangulation.boundary.size(); ++k) {
    boundaryAt[vertices[triangulation.boundary[k].vertex]].push_back(k);
  }
  const std::size_t n = triangulation.boundary.size();
  for (const auto &walkSide : schedule.sides) {
    const auto *entry = baseline.find_schedule(walkSide.span);
    ASSERT_NE(nullptr, entry);
    std::vector<std::size_t> positions;
    for (EInt ordinal(0); ordinal <= entry->count; ordinal += EInt(1)) {
      const auto point =
          directional::geometry::breakpoint_source_point(baseline, walkSide.span, ordinal);
      ASSERT_TRUE(std::holds_alternative<ExactSourcePoint>(point));
      const auto found = boundaryAt.find(std::get<ExactSourcePoint>(point));
      ASSERT_NE(boundaryAt.end(), found) << "breakpoint missing from the boundary";
      ASSERT_EQ(1U, found->second.size()) << "breakpoint on the boundary twice";
      const auto &ids = triangulation.boundary[found->second.front()].breakpoints;
      EXPECT_TRUE(std::find(ids.begin(), ids.end(),
                            directional::geometry::ConformityBreakpointId{walkSide.span,
                                                                          ordinal}) != ids.end())
          << "breakpoint id not recorded";
      positions.push_back(found->second.front());
    }
    if (!walkSide.alongSpan) std::reverse(positions.begin(), positions.end());
    for (std::size_t k = 1U; k < positions.size(); ++k) {
      const std::size_t previous = (positions[k - 1U] + n - positions.front()) % n;
      std::size_t current = (positions[k] + n - positions.front()) % n;
      if (current == 0U) current = n;
      EXPECT_LT(previous, current) << "breakpoints out of walk order";
    }
  }
  for (std::size_t k = 0U; k < sides.sides.size(); ++k) {
    std::size_t onSide = 0U;
    for (const auto &vertex : triangulation.boundary) {
      onSide += vertex.side == k && !vertex.breakpoints.empty() ? 1U : 0U;
    }
    EXPECT_EQ(sides.sides[k].count.to_string(), std::to_string(onSide)) << "side " << k;
  }
  // No interior edge joins two vertices of one logical side.
  std::map<std::size_t, const directional::geometry::RegionFillBoundaryVertex *> onBoundary;
  for (const auto &vertex : triangulation.boundary) onBoundary[vertex.vertex] = &vertex;
  const std::size_t sideCount = sides.corners.size();
  const auto sides_of = [&](const directional::geometry::RegionFillBoundaryVertex &vertex) {
    std::set<std::size_t> logical{vertex.side};
    if (vertex.corner) logical.insert((vertex.side + sideCount - 1U) % sideCount);
    return logical;
  };
  for (const auto &[u, v] : undirected) {
    if (directed.count({u, v}) == 0U || directed.count({v, u}) == 0U) continue;
    const auto first = onBoundary.find(u);
    const auto second = onBoundary.find(v);
    if (first == onBoundary.end() || second == onBoundary.end()) continue;
    const auto a = sides_of(*first->second);
    const auto b = sides_of(*second->second);
    const bool same = std::any_of(a.begin(), a.end(),
                                  [&](const std::size_t value) { return b.count(value) != 0U; });
    EXPECT_FALSE(same) << "interior edge " << u << '-' << v << " on one side";
    (same ? census.sameSideEdges : census.differentSideEdges) += 1U;
  }
  census.interiorVertices = vertices.size() - onBoundary.size();
}

// Counts for the receipt only; asserts nothing.
TriangulationCensus count_triangulation(const RegionFillTriangulation &triangulation,
                                        const std::size_t sideCount) {
  TriangulationCensus census;
  std::set<std::pair<std::size_t, std::size_t>> directed;
  for (const auto &triangle : triangulation.triangles) {
    for (std::size_t k = 0U; k < 3U; ++k) {
      directed.insert({triangle.vertices[k], triangle.vertices[(k + 1U) % 3U]});
    }
  }
  std::map<std::size_t, std::set<std::size_t>> sidesOf;
  for (const auto &vertex : triangulation.boundary) {
    auto &logical = sidesOf[vertex.vertex];
    logical.insert(vertex.side);
    if (vertex.corner && sideCount > 0U) {
      logical.insert((vertex.side + sideCount - 1U) % sideCount);
    }
  }
  for (const auto &[u, v] : directed) {
    if (u > v || directed.count({v, u}) == 0U) continue;
    const auto a = sidesOf.find(u);
    const auto b = sidesOf.find(v);
    if (a == sidesOf.end() || b == sidesOf.end()) continue;
    const bool same = std::any_of(a->second.begin(), a->second.end(),
                                  [&](const std::size_t value) { return b->second.count(value) != 0U; });
    (same ? census.sameSideEdges : census.differentSideEdges) += 1U;
  }
  census.interiorVertices = triangulation.vertices.size() - sidesOf.size();
  return census;
}

} // namespace

TEST(RegionFillTriangulation, EverySphereRegionIsABoundExactTriangulatedDisc) {
  const auto &run = prescribed_sphere_run();
  const auto &results = sphere_triangulations();
  ASSERT_TRUE(results.has_value());
  const auto inputs = fill_inputs_of(run);
  ASSERT_TRUE(inputs.has_value());
  const auto *sides =
      std::get_if<std::vector<directional::geometry::RegionCornerSides>>(&inputs->cornerSides);
  ASSERT_NE(nullptr, sides);
  const auto &snapshots = run.result.surfaceCellContext.productSnapshots;
  const auto &domains = built_domains(sphere_fill_fragments());
  ASSERT_EQ(snapshots.globalTopologyPlan->regions().size(), results->size());
  for (std::size_t r = 0U; r < results->size(); ++r) {
    SCOPED_TRACE(::testing::Message() << "region=" << r);
    const auto *triangulation = std::get_if<RegionFillTriangulation>(&(*results)[r]);
    ASSERT_NE(nullptr, triangulation) << triangulation_failure_text((*results)[r]);
    TriangulationCensus census;
    expect_region_triangulation_is_bound_disc(run, *snapshots.globalTopologyPlan,
                                              *snapshots.globalConformityBaseline,
                                              inputs->schedules[r], (*sides)[r], domains[r],
                                              *triangulation, census);
  }
}

// genus_two has rail corners that no corner rule covers yet, so no region has
// corner sides and every region is refused for that reason.
TEST(RegionFillTriangulation, GenusRegionsWithoutCornerSidesAreRefused) {
  const auto inputs = fill_inputs_of(genus_two_run());
  ASSERT_TRUE(inputs.has_value());
  EXPECT_TRUE(std::holds_alternative<directional::geometry::RegionCornerSidesFailure>(
      inputs->cornerSides));
  const auto results = triangulate_fill(genus_two_run(), genus_fill_fragments());
  ASSERT_TRUE(results.has_value());
  ASSERT_FALSE(results->empty());
  for (const auto &result : *results) {
    const auto *failure = std::get_if<RegionFillTriangulationFailure>(&result);
    ASSERT_NE(nullptr, failure);
    EXPECT_EQ(RegionFillTriangulationFailureReason::NoCornerSides, failure->reason);
  }
}

TEST(RegionFillTriangulation, RepeatedTriangulationsAreEqual) {
  const auto again = triangulate_fill(prescribed_sphere_run(), sphere_fill_fragments());
  ASSERT_TRUE(again.has_value());
  ASSERT_TRUE(sphere_triangulations().has_value());
  EXPECT_TRUE(*again == *sphere_triangulations());
}

// Printed, not asserted.
TEST(RegionFillTriangulation, TriangulationReceiptIsPublished) {
  const auto &results = sphere_triangulations();
  const auto inputs = fill_inputs_of(prescribed_sphere_run());
  const auto *sides =
      inputs ? std::get_if<std::vector<directional::geometry::RegionCornerSides>>(
                   &inputs->cornerSides)
             : nullptr;
  if (!results || sides == nullptr) {
    std::cout << "SphereRegionFillTriangulation unavailable\n";
    return;
  }
  for (std::size_t r = 0U; r < results->size(); ++r) {
    const auto *triangulation = std::get_if<RegionFillTriangulation>(&(*results)[r]);
    if (triangulation == nullptr) {
      std::cout << "SphereRegionFillTriangulation region=" << r
                << " built=0 failure=" << triangulation_failure_text((*results)[r]) << '\n';
      continue;
    }
    const auto census = count_triangulation(
        *triangulation, r < sides->size() ? (*sides)[r].corners.size() : 0U);
    std::cout << "SphereRegionFillTriangulation region=" << r << " built=1"
              << " triangles=" << triangulation->triangles.size()
              << " vertices=" << triangulation->vertices.size()
              << " interiorVertices=" << census.interiorVertices
              << " midpointSplits=" << triangulation->midpointSplits
              << " boundaryEndedInteriorEdges=sameSide:" << census.sameSideEdges
              << ",differentSides:" << census.differentSideEdges << '\n';
  }
}

// A work limit of one exact evaluation refuses every sphere region.
TEST(RegionFillTriangulation, RefusesPastTheWorkLimit) {
  const auto results = triangulate_fill(prescribed_sphere_run(), sphere_fill_fragments(), 1U);
  ASSERT_TRUE(results.has_value());
  ASSERT_FALSE(results->empty());
  for (const auto &result : *results) {
    const auto *failure = std::get_if<RegionFillTriangulationFailure>(&result);
    ASSERT_NE(nullptr, failure);
    EXPECT_EQ(RegionFillTriangulationFailureReason::WorkLimitExceeded, failure->reason);
  }
}

namespace {

// Each fragment's corners rotated one place, with every vertex's coordinates
// moved to match: the same exact points on the same faces, in a corner order
// that is mostly not the vertex key order.
std::vector<RegionFillDomain> with_rotated_fragment_corners(
    const std::vector<RegionFillDomain> &domains) {
  std::vector<RegionFillDomain> rotated = domains;
  for (RegionFillDomain &domain : rotated) {
    for (directional::geometry::RegionFillFragment &fragment : domain.fragments) {
      const auto corners = fragment.corners;
      fragment.corners = {corners[1], corners[2], corners[0]};
      for (directional::geometry::RegionFillVertex &vertex : fragment.ring) {
        const auto weights = vertex.barycentric;
        vertex.barycentric = {weights[1], weights[2], weights[0]};
      }
    }
  }
  return rotated;
}

std::size_t fragments_with_unsorted_corners(const std::vector<RegionFillDomain> &domains) {
  std::size_t count = 0U;
  for (const RegionFillDomain &domain : domains) {
    for (const directional::geometry::RegionFillFragment &fragment : domain.fragments) {
      auto sorted = fragment.corners;
      std::sort(sorted.begin(), sorted.end());
      if (sorted != fragment.corners) ++count;
    }
  }
  return count;
}

} // namespace

// A midpoint is taken in its host's corner order, so the exact triangulation
// must not depend on that order: rotating every fragment's corners, with its
// coordinates, leaves each region's triangulation equal.
TEST(RegionFillTriangulation, RotatedFragmentCornersTriangulateToTheSameExactDisc) {
  const auto *domains = std::get_if<std::vector<RegionFillDomain>>(&sphere_fill_fragments());
  ASSERT_NE(nullptr, domains);
  const std::vector<RegionFillDomain> rotated = with_rotated_fragment_corners(*domains);
  // Premise: most corners are out of key order.
  ASSERT_GT(fragments_with_unsorted_corners(rotated), 0U);
  const auto actual =
      triangulate_fill(prescribed_sphere_run(), RegionFillFragmentsResult{rotated});
  const auto &expected = sphere_triangulations();
  ASSERT_TRUE(actual.has_value());
  ASSERT_TRUE(expected.has_value());
  ASSERT_EQ(expected->size(), actual->size());
  // Premise: the midpoint path runs.
  std::size_t midpointSplits = 0U;
  for (const RegionFillTriangulationResult &result : *actual) {
    if (const auto *triangulation = std::get_if<RegionFillTriangulation>(&result)) {
      midpointSplits += triangulation->midpointSplits;
    }
  }
  ASSERT_GT(midpointSplits, 0U);
  for (std::size_t r = 0U; r < expected->size(); ++r) {
    SCOPED_TRACE(::testing::Message() << "region=" << r);
    const auto *want = std::get_if<RegionFillTriangulation>(&(*expected)[r]);
    const auto *got = std::get_if<RegionFillTriangulation>(&(*actual)[r]);
    ASSERT_NE(nullptr, want) << triangulation_failure_text((*expected)[r]);
    ASSERT_NE(nullptr, got) << triangulation_failure_text((*actual)[r]);
    EXPECT_TRUE(*got == *want);
  }
}

namespace {

using directional::geometry::FourSidedDiscPoint;
using directional::geometry::RegionSquareMap;
using directional::geometry::RegionSquareMapFailure;
using directional::geometry::RegionSquareMapFailureReason;
using directional::geometry::RegionSquareMapResult;

// The sphere's triangulated regions with their schedules and corner sides.
struct SphereRegionInputs {
  std::vector<directional::geometry::RegionBoundarySchedule> schedules;
  std::vector<directional::geometry::RegionCornerSides> sides;
  std::vector<RegionFillTriangulation> triangulations;
};

std::optional<SphereRegionInputs> sphere_region_inputs() {
  const auto &triangulations = sphere_triangulations();
  const auto inputs = fill_inputs_of(prescribed_sphere_run());
  if (!triangulations || !inputs) return std::nullopt;
  const auto *sides =
      std::get_if<std::vector<directional::geometry::RegionCornerSides>>(&inputs->cornerSides);
  if (sides == nullptr) return std::nullopt;
  SphereRegionInputs region{inputs->schedules, *sides, {}};
  for (const auto &result : *triangulations) {
    const auto *triangulation = std::get_if<RegionFillTriangulation>(&result);
    if (triangulation == nullptr) return std::nullopt;
    region.triangulations.push_back(*triangulation);
  }
  return region;
}

std::vector<RegionSquareMapResult> map_sphere_regions(
    const SphereRegionInputs &inputs,
    const std::size_t workLimit = directional::geometry::kRegionSquareMapWorkLimit) {
  std::vector<RegionSquareMapResult> maps;
  for (std::size_t r = 0U; r < inputs.triangulations.size(); ++r) {
    maps.push_back(directional::geometry::map_region_to_unit_square(
        inputs.schedules[r], inputs.sides[r], inputs.triangulations[r],
        prescribed_sphere_run().mesh.V, workLimit));
  }
  return maps;
}

const std::optional<std::vector<RegionSquareMapResult>> &sphere_square_maps() {
  static const auto maps = []() -> std::optional<std::vector<RegionSquareMapResult>> {
    const auto inputs = sphere_region_inputs();
    if (!inputs) return std::nullopt;
    return map_sphere_regions(*inputs);
  }();
  return maps;
}

std::string square_map_failure_text(const RegionSquareMapResult &result) {
  const auto *failure = std::get_if<RegionSquareMapFailure>(&result);
  if (failure == nullptr) return "built";
  return std::string(directional::geometry::region_square_map_failure_reason_name(
             failure->reason)) +
         " triangle=" + (failure->triangle ? std::to_string(*failure->triangle) : "-");
}

FourSidedDiscPoint unit_corner(const std::size_t k) {
  return {ENumber(EInt(k == 1U || k == 2U ? 1 : 0)), ENumber(EInt(k >= 2U ? 1 : 0))};
}

FourSidedDiscPoint along_unit_side(const std::size_t k, const ENumber &t) {
  const auto from = unit_corner(k);
  const auto to = unit_corner((k + 1U) % 4U);
  return {from.x + t * (to.x - from.x), from.y + t * (to.y - from.y)};
}

ENumber image_orientation(const FourSidedDiscPoint &a, const FourSidedDiscPoint &b,
                          const FourSidedDiscPoint &c) {
  return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

// Side k index j of every breakpoint, counted over the side's spans in walk
// order, computed here from the schedule and the corner sides.
std::map<std::pair<directional::geometry::ConformitySpanId, EInt>, std::pair<std::size_t, EInt>>
side_breakpoint_index(const directional::geometry::RegionBoundarySchedule &schedule,
                      const directional::geometry::RegionCornerSides &sides) {
  std::map<std::pair<directional::geometry::ConformitySpanId, EInt>,
           std::pair<std::size_t, EInt>>
      index;
  for (std::size_t k = 0U; k < sides.sides.size(); ++k) {
    EInt offset(0);
    std::set<std::size_t> seen;
    for (std::size_t t = 0U; t < sides.sides[k].scheduleSideCount; ++t) {
      const auto &walkSide =
          schedule.sides[(sides.sides[k].firstScheduleSide + t) % schedule.sides.size()];
      if (!seen.insert(walkSide.incidence.canonicalBoundaryOccurrenceOrdinal).second) continue;
      for (EInt ordinal(0); ordinal <= walkSide.spanCount; ordinal += EInt(1)) {
        index.emplace(std::pair{walkSide.span, ordinal},
                      std::pair{k, offset + (walkSide.alongSpan ? ordinal
                                                                : walkSide.spanCount - ordinal)});
      }
      offset += walkSide.spanCount;
    }
  }
  return index;
}

// The map's certificate, re-checked here: strictly counter-clockwise images,
// exact corners, breakpoints at j / n_k, strictly ordered sides.
void expect_square_map_certified(const directional::geometry::RegionBoundarySchedule &schedule,
                                 const directional::geometry::RegionCornerSides &sides,
                                 const RegionFillTriangulation &triangulation,
                                 const RegionSquareMap &map) {
  const ENumber zero(EInt(0));
  ASSERT_EQ(triangulation.vertices.size(), map.positions.size());
  for (std::size_t t = 0U; t < triangulation.triangles.size(); ++t) {
    const auto &v = triangulation.triangles[t].vertices;
    EXPECT_TRUE(image_orientation(map.positions[v[0]], map.positions[v[1]],
                                  map.positions[v[2]]) > zero)
        << "triangle " << t;
  }
  const auto index = side_breakpoint_index(schedule, sides);
  std::optional<ENumber> previous;
  std::size_t previousSide = 0U;
  for (std::size_t b = 0U; b < triangulation.boundary.size(); ++b) {
    const auto &vertex = triangulation.boundary[b];
    const auto &p = map.positions[vertex.vertex];
    ASSERT_LT(vertex.side, 4U);
    if (vertex.corner) { EXPECT_TRUE(p == unit_corner(vertex.side)) << "corner " << b; }
    for (const auto &id : vertex.breakpoints) {
      const auto found = index.find({id.span, id.exactOrdinal});
      ASSERT_NE(index.end(), found) << "boundary vertex " << b;
      if (found->second.first != vertex.side) continue;
      EXPECT_TRUE(p == along_unit_side(vertex.side, ENumber(found->second.second) /
                                                        ENumber(sides.sides[vertex.side].count)))
          << "breakpoint at boundary vertex " << b;
    }
    const auto from = unit_corner(vertex.side);
    const auto to = unit_corner((vertex.side + 1U) % 4U);
    const ENumber t = to.x != from.x ? (p.x - from.x) / (to.x - from.x)
                                     : (p.y - from.y) / (to.y - from.y);
    EXPECT_TRUE(p == along_unit_side(vertex.side, t)) << "off its side: " << b;
    if (previous && previousSide == vertex.side) {
      EXPECT_TRUE(*previous < t) << "side order broken at " << b;
    }
    previous = t;
    previousSide = vertex.side;
  }
}

} // namespace

TEST(RegionSquareMap, EverySphereRegionMapsOntoTheUnitSquareWithACertifiedImage) {
  const auto inputs = sphere_region_inputs();
  ASSERT_TRUE(inputs.has_value());
  const auto &maps = sphere_square_maps();
  ASSERT_TRUE(maps.has_value());
  ASSERT_EQ(8U, maps->size());
  for (std::size_t r = 0U; r < maps->size(); ++r) {
    SCOPED_TRACE(::testing::Message() << "region=" << r);
    const auto *map = std::get_if<RegionSquareMap>(&(*maps)[r]);
    ASSERT_NE(nullptr, map) << square_map_failure_text((*maps)[r]);
    expect_square_map_certified(inputs->schedules[r], inputs->sides[r],
                                inputs->triangulations[r], *map);
  }
}

// genus_two is refused before the map: no region has corner sides, so no
// triangulation exists for the map to read.
TEST(RegionSquareMap, NoGenusRegionReachesTheMap) {
  const auto results = triangulate_fill(genus_two_run(), genus_fill_fragments());
  ASSERT_TRUE(results.has_value());
  ASSERT_FALSE(results->empty());
  for (const auto &result : *results) {
    const auto *failure = std::get_if<RegionFillTriangulationFailure>(&result);
    ASSERT_NE(nullptr, failure);
    EXPECT_EQ(RegionFillTriangulationFailureReason::NoCornerSides, failure->reason);
  }
}

TEST(RegionSquareMap, RepeatedMapsAreEqual) {
  const auto inputs = sphere_region_inputs();
  ASSERT_TRUE(inputs.has_value());
  ASSERT_TRUE(sphere_square_maps().has_value());
  EXPECT_TRUE(map_sphere_regions(*inputs) == *sphere_square_maps());
}

// Every sphere region maps, to the same positions, within a sixteenth of the
// default work limit: the sphere keeps at least a sixteenfold margin.
TEST(RegionSquareMap, EverySphereRegionMapsWithinASixteenthOfTheWorkLimit) {
  const auto inputs = sphere_region_inputs();
  ASSERT_TRUE(inputs.has_value());
  ASSERT_TRUE(sphere_square_maps().has_value());
  const auto maps =
      map_sphere_regions(*inputs, directional::geometry::kRegionSquareMapWorkLimit / 16U);
  ASSERT_EQ(8U, maps.size());
  for (std::size_t r = 0U; r < maps.size(); ++r) {
    SCOPED_TRACE(::testing::Message() << "region=" << r);
    ASSERT_TRUE(std::holds_alternative<RegionSquareMap>(maps[r]))
        << square_map_failure_text(maps[r]);
  }
  EXPECT_TRUE(maps == *sphere_square_maps());
}

// Printed, not asserted.
TEST(RegionSquareMap, SquareMapReceiptIsPublished) {
  const auto inputs = sphere_region_inputs();
  const auto &maps = sphere_square_maps();
  if (!inputs || !maps) {
    std::cout << "SphereRegionSquareMap unavailable\n";
    return;
  }
  for (std::size_t r = 0U; r < maps->size(); ++r) {
    const auto *map = std::get_if<RegionSquareMap>(&(*maps)[r]);
    if (map == nullptr) {
      std::cout << "SphereRegionSquareMap region=" << r
                << " built=0 failure=" << square_map_failure_text((*maps)[r]) << '\n';
      continue;
    }
    std::optional<ENumber> minimum;
    for (const auto &triangle : inputs->triangulations[r].triangles) {
      const auto &v = triangle.vertices;
      const auto area = image_orientation(map->positions[v[0]], map->positions[v[1]],
                                          map->positions[v[2]]);
      if (!minimum || area < *minimum) minimum = area;
    }
    std::size_t denominatorBits = 0U;
    for (const auto &p : map->positions) {
      for (const ENumber *coordinate : {&p.x, &p.y}) {
        denominatorBits = std::max(
            denominatorBits, mpz_sizeinbase(coordinate->raw().get_den().get_mpz_t(), 2));
      }
    }
    std::cout << "SphereRegionSquareMap region=" << r << " built=1"
              << " freeVertices=" << map->freeVertices << " minTwiceArea="
              << (minimum ? std::to_string(static_cast<double>(minimum->to_double())) : "-")
              << " maxDenominatorBits=" << denominatorBits << '\n';
  }
}

// Each tamper of a real region is refused for its own reason, while the
// triangulation's own structure (its vertices and triangles, or its edges)
// is unchanged, so nothing before the map can see it.
TEST(RegionSquareMap, RefusesEachTamperForItsOwnReason) {
  const auto inputs = sphere_region_inputs();
  ASSERT_TRUE(inputs.has_value());
  ASSERT_FALSE(inputs->triangulations.empty());
  const auto &schedule = inputs->schedules.front();
  const auto &sides = inputs->sides.front();
  const auto &original = inputs->triangulations.front();
  const Eigen::MatrixXd &sourceVertices = prescribed_sphere_run().mesh.V;
  const auto reason_of = [](const RegionSquareMapResult &result)
      -> std::optional<RegionSquareMapFailureReason> {
    const auto *failure = std::get_if<RegionSquareMapFailure>(&result);
    return failure != nullptr ? std::optional{failure->reason} : std::nullopt;
  };
  ASSERT_TRUE(std::holds_alternative<RegionSquareMap>(
      directional::geometry::map_region_to_unit_square(schedule, sides, original, sourceVertices)));
  {
    // A breakpoint vertex takes the next breakpoint's tags: its side index
    // repeats, and the boundary is no longer homeomorphic to the square's.
    auto tampered = original;
    std::optional<std::size_t> first, second;
    for (std::size_t b = 0U; b < tampered.boundary.size(); ++b) {
      const auto &vertex = tampered.boundary[b];
      if (vertex.corner || vertex.breakpoints.empty()) continue;
      if (!first) {
        first = b;
      } else if (tampered.boundary[*first].side == vertex.side) {
        second = b;
        break;
      } else {
        first = b;
      }
    }
    ASSERT_TRUE(first && second);
    tampered.boundary[*first].breakpoints = tampered.boundary[*second].breakpoints;
    EXPECT_TRUE(tampered.vertices == original.vertices);
    EXPECT_TRUE(tampered.triangles == original.triangles);
    EXPECT_EQ(std::optional{RegionSquareMapFailureReason::BoundaryNotHomeomorphic},
              reason_of(directional::geometry::map_region_to_unit_square(
                  schedule, sides, tampered, sourceVertices)));
  }
  {
    // One triangle listed clockwise: the system, read from undirected edges,
    // is unchanged; only the image certificate sees it.
    auto tampered = original;
    std::swap(tampered.triangles.front().vertices[1], tampered.triangles.front().vertices[2]);
    const auto edges_of = [](const RegionFillTriangulation &triangulation) {
      std::set<std::pair<std::size_t, std::size_t>> edges;
      for (const auto &triangle : triangulation.triangles) {
        for (std::size_t k = 0U; k < 3U; ++k) {
          edges.insert(std::minmax(triangle.vertices[k], triangle.vertices[(k + 1U) % 3U]));
        }
      }
      return edges;
    };
    EXPECT_TRUE(edges_of(tampered) == edges_of(original));
    const auto result =
        directional::geometry::map_region_to_unit_square(schedule, sides, tampered, sourceVertices);
    const auto *failure = std::get_if<RegionSquareMapFailure>(&result);
    ASSERT_NE(nullptr, failure);
    EXPECT_EQ(RegionSquareMapFailureReason::ImageNotStrictlyPositive, failure->reason);
    EXPECT_EQ(std::optional<std::size_t>{0U}, failure->triangle);
  }
  EXPECT_EQ(std::optional{RegionSquareMapFailureReason::WorkLimitExceeded},
            reason_of(directional::geometry::map_region_to_unit_square(schedule, sides, original,
                                                                       sourceVertices, 1U)));
}

namespace {

using directional::geometry::QuadVertexSupportFailure;
using directional::geometry::QuadVertexSupportFailureReason;
using directional::geometry::RegionQuadSupport;
using directional::geometry::RegionQuadSupportResult;

std::optional<directional::geometry::EmbeddedFourSidedDisc> region_embedding(
    const directional::geometry::RegionCornerSides &sides) {
  if (sides.sides.size() != 4U) return std::nullopt;
  std::array<std::size_t, 4> counts{};
  for (std::size_t k = 0U; k < 4U; ++k) counts[k] = std::stoull(sides.sides[k].count.to_string());
  const auto embedded = directional::geometry::embed_four_sided_disc_in_unit_square(counts);
  const auto *disc = std::get_if<directional::geometry::EmbeddedFourSidedDisc>(&embedded);
  if (disc == nullptr) return std::nullopt;
  return *disc;
}

// The prescribed sphere's source points, which every sphere locate call reads.
directional::geometry::SourcePointPublisher sphere_source_publisher() {
  const auto &mesh = prescribed_sphere_run().mesh;
  return directional::geometry::SourcePointPublisher(mesh.V, mesh.F);
}

std::optional<std::vector<RegionQuadSupportResult>> support_sphere_regions(
    const SphereRegionInputs &inputs, const std::vector<RegionSquareMapResult> &maps,
    const std::size_t workLimit = directional::geometry::kRegionQuadSupportWorkLimit) {
  const auto &snapshots = prescribed_sphere_run().result.surfaceCellContext.productSnapshots;
  const directional::geometry::SourcePointPublisher publisher(
      prescribed_sphere_run().mesh.V, prescribed_sphere_run().mesh.F);
  std::vector<RegionQuadSupportResult> supports;
  for (std::size_t r = 0U; r < inputs.triangulations.size(); ++r) {
    const auto *map = std::get_if<RegionSquareMap>(&maps[r]);
    const auto embedded = region_embedding(inputs.sides[r]);
    if (map == nullptr || !embedded) return std::nullopt;
    supports.push_back(directional::geometry::locate_region_quad_vertices(
        *snapshots.globalTopologyPlan, *snapshots.globalConformityBaseline,
        inputs.schedules[r], inputs.sides[r], inputs.triangulations[r], *map, *embedded,
        publisher, workLimit));
  }
  return supports;
}

const std::optional<std::vector<RegionQuadSupportResult>> &sphere_quad_supports() {
  static const auto supports = []() -> std::optional<std::vector<RegionQuadSupportResult>> {
    const auto inputs = sphere_region_inputs();
    const auto &maps = sphere_square_maps();
    if (!inputs || !maps) return std::nullopt;
    return support_sphere_regions(*inputs, *maps);
  }();
  return supports;
}

std::string quad_support_failure_text(const RegionQuadSupportResult &result) {
  const auto *failure = std::get_if<QuadVertexSupportFailure>(&result);
  if (failure == nullptr) return "built";
  return std::string(directional::geometry::quad_vertex_support_failure_reason_name(
             failure->reason)) +
         " quadVertex=" + (failure->quadVertex ? std::to_string(*failure->quadVertex) : "-");
}

// `point` in `face`'s barycentric coordinates in face.vertices() order,
// computed here.
std::optional<std::array<ExactRational, 3>> key_barycentric(
    const directional::authority::SourceFaceTopologyKey &face, const ExactSourcePoint &point) {
  const auto &vertices = face.vertices();
  std::array<int, 3> corners{static_cast<int>(vertices[0].index()),
                             static_cast<int>(vertices[1].index()),
                             static_cast<int>(vertices[2].index())};
  return row_barycentric(corners, point);
}

// Every triangle image holding `position`, read independently as a
// canonical source point.
std::vector<ExactSourcePoint> source_points_at(const RegionFillTriangulation &triangulation,
                                               const RegionSquareMap &map,
                                               const FourSidedDiscPoint &position) {
  const ENumber zero(EInt(0));
  std::vector<ExactSourcePoint> points;
  for (const auto &triangle : triangulation.triangles) {
    const auto &v = triangle.vertices;
    const auto &a = map.positions[v[0]];
    const auto &b = map.positions[v[1]];
    const auto &c = map.positions[v[2]];
    const ENumber area = image_orientation(a, b, c);
    const std::array<ENumber, 3> weights{image_orientation(position, b, c),
                                         image_orientation(a, position, c),
                                         image_orientation(a, b, position)};
    if (!(area > zero) || weights[0] < zero || weights[1] < zero || weights[2] < zero) continue;
    std::array<ExactRational, 3> source{ExactRational::from_integer(0),
                                        ExactRational::from_integer(0),
                                        ExactRational::from_integer(0)};
    bool readable = true;
    for (std::size_t k = 0U; k < 3U && readable; ++k) {
      const ENumber lambda = weights[k] / area;
      const auto exact = ExactRational::from_exact_fraction(lambda.num(), lambda.den());
      const auto corner = key_barycentric(triangle.face, triangulation.vertices[v[k]]);
      readable = exact && corner;
      if (!readable) break;
      for (std::size_t i = 0U; i < 3U; ++i) source[i] = source[i] + *exact * (*corner)[i];
    }
    if (!readable) continue;
    const auto point =
        directional::authority::canonical_exact_source_face_point(triangle.face, source).to_optional();
    if (point) points.push_back(*point);
  }
  return points;
}

ExactSourcePoint corner_node_point(const directional::geometry::GlobalTopologyPlan &plan,
                                   const directional::geometry::RegionBoundaryScheduleSide &side) {
  const auto *arc = plan.find_arc(side.arc.arc);
  return side.arc.orientation == directional::authority::Orientation::Forward
             ? arc->sourcePath.front().first
             : arc->sourcePath.back().second;
}

} // namespace

// Every quad vertex is located, and every boundary and corner quad vertex is
// exactly its breakpoint's or corner node's source point, re-checked here.
TEST(RegionQuadSupport, EverySphereQuadVertexHasAnExactConformingSourcePoint) {
  const auto inputs = sphere_region_inputs();
  ASSERT_TRUE(inputs.has_value());
  const auto &supports = sphere_quad_supports();
  ASSERT_TRUE(supports.has_value());
  ASSERT_EQ(8U, supports->size());
  const auto &snapshots = prescribed_sphere_run().result.surfaceCellContext.productSnapshots;
  for (std::size_t r = 0U; r < supports->size(); ++r) {
    SCOPED_TRACE(::testing::Message() << "region=" << r);
    const auto *support = std::get_if<RegionQuadSupport>(&(*supports)[r]);
    ASSERT_NE(nullptr, support) << quad_support_failure_text((*supports)[r]);
    const auto &disc = support->disc;
    ASSERT_EQ(disc.vertexCount, support->sourcePoints.size());
    const auto &sides = inputs->sides[r];
    const auto index = side_breakpoint_index(inputs->schedules[r], sides);
    for (std::size_t k = 0U; k < 4U; ++k) {
      const std::size_t first = disc.sideStarts[k];
      const std::size_t end = k == 3U ? disc.boundary.size() : disc.sideStarts[k + 1U];
      EXPECT_TRUE(support->sourcePoints[disc.boundary[first]] ==
                  corner_node_point(*snapshots.globalTopologyPlan,
                                    inputs->schedules[r].sides[sides.corners[k].scheduleSide]))
          << "corner " << k;
      for (std::size_t j = 1U; j < end - first; ++j) {
        const EInt at(static_cast<long long>(j));
        const auto found = std::find_if(index.begin(), index.end(), [&](const auto &entry) {
          return entry.second.first == k && entry.second.second == at;
        });
        ASSERT_NE(index.end(), found) << "side " << k << " index " << j;
        const auto expected = directional::geometry::breakpoint_source_point(
            *snapshots.globalConformityBaseline, found->first.first, found->first.second);
        ASSERT_TRUE(std::holds_alternative<ExactSourcePoint>(expected));
        EXPECT_TRUE(support->sourcePoints[disc.boundary[first + j]] ==
                    std::get<ExactSourcePoint>(expected))
            << "side " << k << " index " << j;
      }
    }
  }
}

// Every quad vertex reads the same canonical point through every triangle
// image that holds it, and some lie on shared image edges or vertices.
TEST(RegionQuadSupport, QuadVerticesOnSharedImageEdgesReadTheSamePointThroughEveryTriangle) {
  const auto inputs = sphere_region_inputs();
  ASSERT_TRUE(inputs.has_value());
  const auto &maps = sphere_square_maps();
  const auto &supports = sphere_quad_supports();
  ASSERT_TRUE(maps.has_value());
  ASSERT_TRUE(supports.has_value());
  std::size_t shared = 0U;
  for (std::size_t r = 0U; r < supports->size(); ++r) {
    SCOPED_TRACE(::testing::Message() << "region=" << r);
    const auto *support = std::get_if<RegionQuadSupport>(&(*supports)[r]);
    const auto *map = std::get_if<RegionSquareMap>(&(*maps)[r]);
    const auto embedded = region_embedding(inputs->sides[r]);
    ASSERT_TRUE(support != nullptr && map != nullptr && embedded.has_value());
    for (std::size_t q = 0U; q < embedded->positions.size(); ++q) {
      const auto points =
          source_points_at(inputs->triangulations[r], *map, embedded->positions[q]);
      ASSERT_FALSE(points.empty()) << "quad vertex " << q;
      for (const auto &point : points) {
        EXPECT_TRUE(point == support->sourcePoints[q]) << "quad vertex " << q;
      }
      shared += points.size() > 1U ? 1U : 0U;
    }
  }
  EXPECT_GT(shared, 0U);
}

TEST(RegionQuadSupport, RepeatedSupportsAreEqual) {
  const auto inputs = sphere_region_inputs();
  ASSERT_TRUE(inputs.has_value());
  ASSERT_TRUE(sphere_square_maps().has_value());
  ASSERT_TRUE(sphere_quad_supports().has_value());
  const auto again = support_sphere_regions(*inputs, *sphere_square_maps());
  ASSERT_TRUE(again.has_value());
  EXPECT_TRUE(*again == *sphere_quad_supports());
}

// Printed, not asserted.
TEST(RegionQuadSupport, QuadSupportReceiptIsPublished) {
  const auto inputs = sphere_region_inputs();
  const auto &maps = sphere_square_maps();
  const auto &supports = sphere_quad_supports();
  if (!inputs || !maps || !supports) {
    std::cout << "SphereRegionQuadSupport unavailable\n";
    return;
  }
  for (std::size_t r = 0U; r < supports->size(); ++r) {
    const auto *support = std::get_if<RegionQuadSupport>(&(*supports)[r]);
    const auto *map = std::get_if<RegionSquareMap>(&(*maps)[r]);
    if (support == nullptr || map == nullptr) {
      std::cout << "SphereRegionQuadSupport region=" << r
                << " built=0 failure=" << quad_support_failure_text((*supports)[r]) << '\n';
      continue;
    }
    const auto embedded = region_embedding(inputs->sides[r]);
    std::size_t shared = 0U, facePoints = 0U;
    for (std::size_t q = 0U; embedded && q < embedded->positions.size(); ++q) {
      shared += source_points_at(inputs->triangulations[r], *map, embedded->positions[q]).size() > 1U
                    ? 1U
                    : 0U;
      facePoints += std::holds_alternative<directional::authority::ExactSourceFacePoint>(
                        support->sourcePoints[q])
                        ? 1U
                        : 0U;
    }
    std::cout << "SphereRegionQuadSupport region=" << r << " built=1"
              << " quads=" << support->disc.quads.size()
              << " quadVertices=" << support->disc.vertexCount
              << " boundaryVertices=" << support->disc.boundary.size()
              << " onSharedImageEdgeOrVertex=" << shared << " faceInterior=" << facePoints
              << '\n';
  }
}

// A work limit of one, and a breakpoint vertex moved along its own piece in
// the triangulation: the map is still built and its boundary, which reads no
// source point, stays the same, and only the boundary conformity check
// refuses it. The free positions do read the source points: moving the first
// face-point corner beside a free vertex, halfway to that vertex, changes a
// free position or is refused as a degenerate source neighbourhood, and the
// boundary again stays the same.
TEST(RegionQuadSupport, RefusesEachTamperForItsOwnReason) {
  const auto inputs = sphere_region_inputs();
  ASSERT_TRUE(inputs.has_value());
  const auto &maps = sphere_square_maps();
  ASSERT_TRUE(maps.has_value());
  const auto &snapshots = prescribed_sphere_run().result.surfaceCellContext.productSnapshots;
  const directional::geometry::SourcePointPublisher publisher(
      prescribed_sphere_run().mesh.V, prescribed_sphere_run().mesh.F);
  const auto limited = support_sphere_regions(*inputs, *maps, 1U);
  ASSERT_TRUE(limited.has_value());
  for (const auto &result : *limited) {
    const auto *failure = std::get_if<QuadVertexSupportFailure>(&result);
    ASSERT_NE(nullptr, failure);
    EXPECT_EQ(QuadVertexSupportFailureReason::WorkLimitExceeded, failure->reason);
  }

  for (std::size_t r = 0U; r < inputs->triangulations.size(); ++r) {
    const auto &original = inputs->triangulations[r];
    const auto &sides = inputs->sides[r];
    const auto index = side_breakpoint_index(inputs->schedules[r], sides);
    // A non-corner breakpoint vertex inside a face, its boundary successor,
    // and the triangle on their boundary edge.
    for (std::size_t b = 0U; b < original.boundary.size(); ++b) {
      const auto &vertex = original.boundary[b];
      if (vertex.corner || vertex.breakpoints.empty() ||
          !std::holds_alternative<directional::authority::ExactSourceFacePoint>(
              original.vertices[vertex.vertex])) {
        continue;
      }
      std::optional<EInt> at;
      for (const auto &id : vertex.breakpoints) {
        const auto found = index.find({id.span, id.exactOrdinal});
        if (found != index.end() && found->second.first == vertex.side) at = found->second.second;
      }
      const std::size_t next = original.boundary[(b + 1U) % original.boundary.size()].vertex;
      const auto host = std::find_if(
          original.triangles.begin(), original.triangles.end(), [&](const auto &triangle) {
            for (std::size_t k = 0U; k < 3U; ++k) {
              if (triangle.vertices[k] == vertex.vertex &&
                  triangle.vertices[(k + 1U) % 3U] == next) {
                return true;
              }
            }
            return false;
          });
      ASSERT_TRUE(at.has_value());
      ASSERT_NE(original.triangles.end(), host);
      const auto from = key_barycentric(host->face, original.vertices[vertex.vertex]);
      const auto to = key_barycentric(host->face, original.vertices[next]);
      ASSERT_TRUE(from && to);
      const auto half = *ExactRational::from_exact_fraction(EInt(1), EInt(2));
      std::array<ExactRational, 3> middle{ExactRational::from_integer(0),
                                          ExactRational::from_integer(0),
                                          ExactRational::from_integer(0)};
      for (std::size_t k = 0U; k < 3U; ++k) middle[k] = ((*from)[k] + (*to)[k]) * half;
      const auto moved = directional::authority::canonical_exact_source_face_point(host->face, middle).to_optional();
      ASSERT_TRUE(moved.has_value());
      auto tampered = original;
      tampered.vertices[vertex.vertex] = *moved;
      const auto tamperedMap = directional::geometry::map_region_to_unit_square(
          inputs->schedules[r], sides, tampered, prescribed_sphere_run().mesh.V);
      ASSERT_TRUE(std::holds_alternative<RegionSquareMap>(tamperedMap));
      const auto &tamperedPositions = std::get<RegionSquareMap>(tamperedMap).positions;
      const auto &originalPositions = std::get<RegionSquareMap>((*maps)[r]).positions;
      ASSERT_EQ(originalPositions.size(), tamperedPositions.size());
      for (const auto &boundaryVertex : original.boundary) {
        EXPECT_TRUE(tamperedPositions[boundaryVertex.vertex] ==
                    originalPositions[boundaryVertex.vertex])
            << "the boundary reads no source point";
      }
      const auto embedded = region_embedding(sides);
      ASSERT_TRUE(embedded.has_value());
      const auto result = directional::geometry::locate_region_quad_vertices(
          *snapshots.globalTopologyPlan, *snapshots.globalConformityBaseline,
          inputs->schedules[r], sides, tampered, std::get<RegionSquareMap>(tamperedMap),
          *embedded, publisher);
      const auto *failure = std::get_if<QuadVertexSupportFailure>(&result);
      ASSERT_NE(nullptr, failure);
      EXPECT_EQ(QuadVertexSupportFailureReason::BoundaryNotConforming, failure->reason)
          << quad_support_failure_text(result);
      const std::size_t j = std::stoull(at->to_string());
      EXPECT_EQ(std::optional<std::size_t>{
                    embedded->disc.boundary[embedded->disc.sideStarts[vertex.side] + j]},
                failure->quadVertex);

      std::vector<bool> onBoundary(original.vertices.size(), false);
      for (const auto &boundaryVertex : original.boundary) onBoundary[boundaryVertex.vertex] = true;
      for (const auto &triangle : original.triangles) {
        std::optional<std::size_t> freeCorner;
        for (std::size_t k = 0U; k < 3U && !freeCorner; ++k) {
          if (!onBoundary[triangle.vertices[k]]) freeCorner = k;
        }
        if (!freeCorner) continue;
        const std::size_t freeVertex = triangle.vertices[*freeCorner];
        std::optional<std::size_t> corner;
        for (std::size_t step = 1U; step < 3U && !corner; ++step) {
          const std::size_t c = triangle.vertices[(*freeCorner + step) % 3U];
          if (std::holds_alternative<directional::authority::ExactSourceFacePoint>(
                  original.vertices[c])) {
            corner = c;
          }
        }
        if (!corner) continue;
        const auto cornerAt = key_barycentric(triangle.face, original.vertices[*corner]);
        const auto freeAt = key_barycentric(triangle.face, original.vertices[freeVertex]);
        ASSERT_TRUE(cornerAt && freeAt);
        std::array<ExactRational, 3> halfway{ExactRational::from_integer(0),
                                             ExactRational::from_integer(0),
                                             ExactRational::from_integer(0)};
        for (std::size_t k = 0U; k < 3U; ++k) halfway[k] = ((*cornerAt)[k] + (*freeAt)[k]) * half;
        const auto shifted =
            directional::authority::canonical_exact_source_face_point(triangle.face, halfway).to_optional();
        ASSERT_TRUE(shifted.has_value());
        auto reshaped = original;
        reshaped.vertices[*corner] = *shifted;
        const auto reshapedMap = directional::geometry::map_region_to_unit_square(
            inputs->schedules[r], sides, reshaped, prescribed_sphere_run().mesh.V);
        if (const auto *refusal = std::get_if<RegionSquareMapFailure>(&reshapedMap)) {
          EXPECT_EQ(RegionSquareMapFailureReason::DegenerateSourceNeighbourhood, refusal->reason)
              << square_map_failure_text(reshapedMap);
          return;
        }
        const auto &reshapedPositions = std::get<RegionSquareMap>(reshapedMap).positions;
        ASSERT_EQ(originalPositions.size(), reshapedPositions.size());
        bool freeMoved = false;
        for (std::size_t v = 0U; v < reshapedPositions.size(); ++v) {
          if (onBoundary[v]) {
            EXPECT_TRUE(reshapedPositions[v] == originalPositions[v])
                << "the boundary reads no source point";
          } else {
            freeMoved = freeMoved || !(reshapedPositions[v] == originalPositions[v]);
          }
        }
        EXPECT_TRUE(freeMoved) << "the free positions read the source points";
        return;
      }
      FAIL() << "no face-point corner beside a free vertex in region " << r;
    }
  }
  FAIL() << "no sphere breakpoint vertex inside a face";
}

namespace {

using directional::geometry::CertifiedSeam;
using directional::geometry::SeamReciprocityFailure;
using directional::geometry::SeamReciprocityFailureReason;
using directional::geometry::SeamReciprocityResult;

std::optional<std::vector<RegionQuadSupport>> sphere_support_list() {
  const auto &supports = sphere_quad_supports();
  if (!supports) return std::nullopt;
  std::vector<RegionQuadSupport> list;
  for (const auto &result : *supports) {
    const auto *support = std::get_if<RegionQuadSupport>(&result);
    if (support == nullptr) return std::nullopt;
    list.push_back(*support);
  }
  return list;
}

SeamReciprocityResult certify_sphere_seams(
    const std::vector<directional::geometry::RegionBoundarySchedule> &schedules,
    const std::vector<directional::geometry::RegionCornerSides> &sides,
    const std::vector<RegionQuadSupport> &supports) {
  const auto &snapshots = prescribed_sphere_run().result.surfaceCellContext.productSnapshots;
  return directional::geometry::certify_seam_reciprocity(*snapshots.globalTopologyPlan,
                                                         schedules, sides, supports);
}

std::string seam_failure_text(const SeamReciprocityResult &result) {
  const auto *failure = std::get_if<SeamReciprocityFailure>(&result);
  if (failure == nullptr) return "certified";
  return std::string(directional::geometry::seam_reciprocity_failure_reason_name(
             failure->reason)) +
         " span=" + (failure->span ? std::to_string(failure->span->network_arc().index()) : "-") +
         " ordinal=" + (failure->ordinal ? failure->ordinal->to_string() : "-");
}

// The source point a support gives at walk index i of an occurrence.
const ExactSourcePoint &seam_point(const RegionQuadSupport &support,
                                   const directional::geometry::SeamOccurrence &occurrence,
                                   const std::size_t i) {
  const auto &disc = support.disc;
  return support.sourcePoints[disc.boundary[(disc.sideStarts[occurrence.side] +
                                             occurrence.startIndex + i) %
                                            disc.boundary.size()]];
}

} // namespace

TEST(SeamReciprocity, EverySharedSphereSpanIsCertified) {
  const auto inputs = sphere_region_inputs();
  const auto supports = sphere_support_list();
  ASSERT_TRUE(inputs.has_value());
  ASSERT_TRUE(supports.has_value());
  const auto result = certify_sphere_seams(inputs->schedules, inputs->sides, *supports);
  ASSERT_TRUE(std::holds_alternative<std::vector<CertifiedSeam>>(result))
      << seam_failure_text(result);
  EXPECT_FALSE(std::get<std::vector<CertifiedSeam>>(result).empty());
}

// One certified seam per trace arc that two region walks use, counted here
// from the plan alone.
TEST(SeamReciprocity, CertifiedSeamsAreTheTraceArcsTwoRegionsShare) {
  const auto inputs = sphere_region_inputs();
  const auto supports = sphere_support_list();
  ASSERT_TRUE(inputs.has_value());
  ASSERT_TRUE(supports.has_value());
  const auto &plan = *prescribed_sphere_run().result.surfaceCellContext.productSnapshots
                          .globalTopologyPlan;
  std::map<directional::authority::NetworkArcId, std::size_t> uses;
  for (const auto &region : plan.regions()) {
    for (const auto &oriented : region.boundary) ++uses[oriented.arc];
  }
  std::size_t shared = 0U;
  for (const auto &arc : plan.arcs()) {
    shared += arc.kind == directional::geometry::GlobalTopologyArcKind::Trace &&
                      uses[arc.id] == 2U
                  ? 1U
                  : 0U;
  }
  const auto result = certify_sphere_seams(inputs->schedules, inputs->sides, *supports);
  ASSERT_TRUE(std::holds_alternative<std::vector<CertifiedSeam>>(result))
      << seam_failure_text(result);
  EXPECT_GT(shared, 0U);
  EXPECT_EQ(shared, std::get<std::vector<CertifiedSeam>>(result).size());
}

// Each seam's two occurrences sit where the schedule puts the span, and give
// the span's breakpoint points in reversed walk order, re-checked here.
TEST(SeamReciprocity, CertifiedSeamPointsAreTheSpanBreakpointsInReversedWalkOrder) {
  const auto inputs = sphere_region_inputs();
  const auto supports = sphere_support_list();
  ASSERT_TRUE(inputs.has_value());
  ASSERT_TRUE(supports.has_value());
  const auto &baseline = *prescribed_sphere_run().result.surfaceCellContext.productSnapshots
                              .globalConformityBaseline;
  const auto result = certify_sphere_seams(inputs->schedules, inputs->sides, *supports);
  ASSERT_TRUE(std::holds_alternative<std::vector<CertifiedSeam>>(result))
      << seam_failure_text(result);
  for (const auto &seam : std::get<std::vector<CertifiedSeam>>(result)) {
    SCOPED_TRACE(::testing::Message() << "span=" << seam.span.network_arc().index());
    const std::size_t n = std::stoull(seam.count.to_string());
    EXPECT_NE(seam.occurrences[0].alongSpan, seam.occurrences[1].alongSpan);
    std::array<const RegionQuadSupport *, 2> owners{nullptr, nullptr};
    for (std::size_t o = 0U; o < 2U; ++o) {
      const auto &occurrence = seam.occurrences[o];
      std::size_t r = 0U;
      while (r < supports->size() && (*supports)[r].region != occurrence.region) ++r;
      ASSERT_LT(r, supports->size());
      owners[o] = &(*supports)[r];
      const auto index = side_breakpoint_index(inputs->schedules[r], inputs->sides[r]);
      const auto start = index.find({seam.span, occurrence.alongSpan ? EInt(0) : seam.count});
      ASSERT_NE(index.end(), start);
      EXPECT_EQ(start->second.first, occurrence.side);
      EXPECT_EQ(start->second.second.to_string(), std::to_string(occurrence.startIndex));
      for (std::size_t i = 0U; i <= n; ++i) {
        const EInt ordinal(static_cast<long long>(occurrence.alongSpan ? i : n - i));
        const auto expected =
            directional::geometry::breakpoint_source_point(baseline, seam.span, ordinal);
        ASSERT_TRUE(std::holds_alternative<ExactSourcePoint>(expected));
        EXPECT_TRUE(seam_point(*owners[o], occurrence, i) == std::get<ExactSourcePoint>(expected))
            << "occurrence " << o << " walk index " << i;
      }
    }
    for (std::size_t i = 0U; i <= n; ++i) {
      EXPECT_TRUE(seam_point(*owners[0], seam.occurrences[0], i) ==
                  seam_point(*owners[1], seam.occurrences[1], n - i))
          << "walk index " << i;
    }
  }
}

TEST(SeamReciprocity, RepeatedCertificatesAreEqual) {
  const auto inputs = sphere_region_inputs();
  const auto supports = sphere_support_list();
  ASSERT_TRUE(inputs.has_value());
  ASSERT_TRUE(supports.has_value());
  EXPECT_TRUE(certify_sphere_seams(inputs->schedules, inputs->sides, *supports) ==
              certify_sphere_seams(inputs->schedules, inputs->sides, *supports));
}

// Printed, not asserted.
TEST(SeamReciprocity, SeamReceiptIsPublished) {
  const auto inputs = sphere_region_inputs();
  const auto supports = sphere_support_list();
  if (!inputs || !supports) {
    std::cout << "SphereSeamReciprocity unavailable\n";
    return;
  }
  const auto result = certify_sphere_seams(inputs->schedules, inputs->sides, *supports);
  const auto *seams = std::get_if<std::vector<CertifiedSeam>>(&result);
  if (seams == nullptr) {
    std::cout << "SphereSeamReciprocity certified=0 failure=" << seam_failure_text(result)
              << '\n';
    return;
  }
  std::size_t points = 0U, chained = 0U;
  for (const auto &seam : *seams) points += std::stoull(seam.count.to_string()) + 1U;
  for (const auto &schedule : inputs->schedules) {
    for (const auto &walkSide : schedule.sides) chained += walkSide.chainOrdinal != 0U ? 1U : 0U;
  }
  std::cout << "SphereSeamReciprocity certified=1 seams=" << seams->size()
            << " seamPoints=" << points << " chainedSpanArcs=" << chained << '\n';
}

// Each tamper is refused for its own reason. The supports given are the
// accepted per-region supports, unchanged except where stated, so the
// per-region checks that produced them do not see the tamper.
TEST(SeamReciprocity, RefusesEachTamperForItsOwnReason) {
  const auto inputs = sphere_region_inputs();
  const auto supports = sphere_support_list();
  ASSERT_TRUE(inputs.has_value());
  ASSERT_TRUE(supports.has_value());
  ASSERT_GE(supports->size(), 2U);
  const auto reason_of = [](const SeamReciprocityResult &result)
      -> std::optional<SeamReciprocityFailureReason> {
    const auto *failure = std::get_if<SeamReciprocityFailure>(&result);
    return failure != nullptr ? std::optional{failure->reason} : std::nullopt;
  };
  {
    // One region's support dropped: the others are the accepted supports.
    std::vector<RegionQuadSupport> dropped(supports->begin() + 1, supports->end());
    for (std::size_t r = 0U; r < dropped.size(); ++r) {
      EXPECT_TRUE(dropped[r] == (*supports)[r + 1U]);
    }
    EXPECT_EQ(std::optional{SeamReciprocityFailureReason::MissingReciprocalOccurrence},
              reason_of(certify_sphere_seams(inputs->schedules, inputs->sides, dropped)));
  }
  {
    // One walk side's orientation flipped: its arc, span, count and the
    // region's boundary total are unchanged.
    auto schedules = inputs->schedules;
    auto &walkSide = schedules.front().sides.front();
    walkSide.alongSpan = !walkSide.alongSpan;
    EXPECT_TRUE(walkSide.arc == inputs->schedules.front().sides.front().arc);
    EXPECT_TRUE(walkSide.spanCount == inputs->schedules.front().sides.front().spanCount);
    EXPECT_TRUE(schedules.front().boundaryCount == inputs->schedules.front().boundaryCount);
    const auto result = certify_sphere_seams(schedules, inputs->sides, *supports);
    const auto *failure = std::get_if<SeamReciprocityFailure>(&result);
    ASSERT_NE(nullptr, failure);
    EXPECT_EQ(SeamReciprocityFailureReason::OrientationNotOpposite, failure->reason);
    EXPECT_TRUE(failure->span == std::optional{walkSide.span});
  }
  {
    // One interior seam point of the first region moved onto its neighbour.
    // The support's own conformity check is bypassed by editing its output;
    // its quads and every other point are unchanged.
    const auto certified = certify_sphere_seams(inputs->schedules, inputs->sides, *supports);
    ASSERT_TRUE(std::holds_alternative<std::vector<CertifiedSeam>>(certified));
    std::optional<std::pair<CertifiedSeam, std::size_t>> target;
    for (const auto &seam : std::get<std::vector<CertifiedSeam>>(certified)) {
      for (std::size_t o = 0U; o < 2U && !target; ++o) {
        if (seam.occurrences[o].region == supports->front().region &&
            std::stoull(seam.count.to_string()) >= 2U) {
          target = std::pair{seam, o};
        }
      }
      if (target) break;
    }
    ASSERT_TRUE(target.has_value());
    const auto &[seam, which] = *target;
    const auto &occurrence = seam.occurrences[which];
    auto tampered = *supports;
    auto &support = tampered.front();
    const auto &disc = support.disc;
    const std::size_t vertex =
        disc.boundary[(disc.sideStarts[occurrence.side] + occurrence.startIndex + 1U) %
                      disc.boundary.size()];
    const std::size_t neighbour =
        disc.boundary[(disc.sideStarts[occurrence.side] + occurrence.startIndex + 2U) %
                      disc.boundary.size()];
    support.sourcePoints[vertex] = support.sourcePoints[neighbour];
    EXPECT_TRUE(support.disc == supports->front().disc);
    std::size_t changed = 0U;
    for (std::size_t q = 0U; q < support.sourcePoints.size(); ++q) {
      changed += support.sourcePoints[q] == supports->front().sourcePoints[q] ? 0U : 1U;
    }
    EXPECT_EQ(1U, changed);
    const auto result = certify_sphere_seams(inputs->schedules, inputs->sides, tampered);
    const auto *failure = std::get_if<SeamReciprocityFailure>(&result);
    ASSERT_NE(nullptr, failure);
    EXPECT_EQ(SeamReciprocityFailureReason::SeamPointMismatch, failure->reason)
        << seam_failure_text(result);
    EXPECT_TRUE(failure->span == std::optional{seam.span});
    const std::size_t n = std::stoull(seam.count.to_string());
    ASSERT_TRUE(failure->ordinal.has_value());
    EXPECT_EQ(std::to_string(occurrence.alongSpan ? 1U : n - 1U), failure->ordinal->to_string());
  }
}

namespace {

// The first sphere region's inputs to locate_region_quad_vertices.
struct FirstRegionLocation {
  SphereRegionInputs inputs;
  RegionSquareMap map;
  directional::geometry::EmbeddedFourSidedDisc embedded;
};

std::optional<FirstRegionLocation> first_region_location() {
  auto inputs = sphere_region_inputs();
  const auto &maps = sphere_square_maps();
  if (!inputs || !maps || maps->empty() || inputs->triangulations.empty()) return std::nullopt;
  const auto *map = std::get_if<RegionSquareMap>(&maps->front());
  const auto embedded = region_embedding(inputs->sides.front());
  if (map == nullptr || !embedded) return std::nullopt;
  return FirstRegionLocation{std::move(*inputs), *map, *embedded};
}

RegionQuadSupportResult locate_first_region(
    const FirstRegionLocation &location,
    const directional::geometry::RegionBoundarySchedule &schedule,
    const RegionFillTriangulation &triangulation,
    const std::size_t workLimit = directional::geometry::kRegionQuadSupportWorkLimit) {
  const auto &snapshots = prescribed_sphere_run().result.surfaceCellContext.productSnapshots;
  return directional::geometry::locate_region_quad_vertices(
      *snapshots.globalTopologyPlan, *snapshots.globalConformityBaseline, schedule,
      location.inputs.sides.front(), triangulation, location.map, location.embedded, sphere_source_publisher(), workLimit);
}

// Sphere region r's arithmetic of locate_region_quad_vertices: its triangle
// areas, box tests, orientations and source points, charged with the square
// map's unit. Given by an exact replay of that charge rule at commit c5c59a790,
// whose sphere regions are those of 7f5d0b66a (E02-T10, exact branch exits);
// the same replay reproduced the earlier pins at 9a6f8be2e. Each pin plus the
// region's unit steps is the program's work threshold for its support.
std::size_t replayed_support_arithmetic(const std::size_t r) {
  constexpr std::array<std::size_t, 8> charges{115327918U, 49914148U, 1090186U,   86725446U,
                                               1058439U,   126298186U, 110889931U, 48137947U};
  return charges.at(r);
}

// The unit steps that support location takes besides its arithmetic: one per
// walk side of each logical side in the schedule check, and, in the boundary
// check, one per enumerated breakpoint, per boundary index and per comparison
// of that index's search.
std::size_t support_unit_steps(const directional::geometry::RegionBoundarySchedule &schedule,
                               const directional::geometry::RegionCornerSides &sides,
                               const directional::geometry::FourSidedDiscQuadrangulation &disc) {
  std::size_t steps = 0U;
  for (const auto &side : sides.sides) steps += side.scheduleSideCount;
  for (std::size_t k = 0U; k < 4U; ++k) {
    EInt offset(0);
    std::set<std::size_t> counted;
    std::vector<EInt> indexed;
    for (std::size_t t = 0U; t < sides.sides[k].scheduleSideCount; ++t) {
      const auto &walkSide =
          schedule.sides[(sides.sides[k].firstScheduleSide + t) % schedule.sides.size()];
      if (!counted.insert(walkSide.incidence.canonicalBoundaryOccurrenceOrdinal).second) continue;
      for (EInt ordinal(0); ordinal <= walkSide.spanCount; ordinal += EInt(1)) {
        ++steps;
        indexed.push_back(offset + (walkSide.alongSpan ? ordinal : walkSide.spanCount - ordinal));
      }
      offset += walkSide.spanCount;
    }
    const std::size_t end = k == 3U ? disc.boundary.size() : disc.sideStarts[k + 1U];
    for (std::size_t j = 1U; j < end - disc.sideStarts[k]; ++j) {
      const auto found =
          std::find(indexed.begin(), indexed.end(), EInt(static_cast<long long>(j)));
      steps += 1U + static_cast<std::size_t>(std::distance(indexed.begin(), found)) +
               (found == indexed.end() ? 0U : 1U);
    }
  }
  return steps;
}

} // namespace

// A duplicated triangle holding a quad vertex strictly inside gives the same
// point through both copies, so the ambiguity check passes it; only the
// overlap check refuses it. Shared-edge positions stay accepted.
TEST(RegionQuadSupport, AQuadVertexStrictlyInsideTwoImagesIsRefusedButASharedEdgeIsNot) {
  const auto location = first_region_location();
  ASSERT_TRUE(location.has_value());
  const auto &schedule = location->inputs.schedules.front();
  const auto &original = location->inputs.triangulations.front();
  const ENumber zero(EInt(0));
  ASSERT_TRUE(std::holds_alternative<RegionQuadSupport>(
      locate_first_region(*location, schedule, original)));
  std::size_t shared = 0U;
  for (const auto &position : location->embedded.positions) {
    shared += source_points_at(original, location->map, position).size() > 1U ? 1U : 0U;
  }
  EXPECT_GT(shared, 0U) << "no quad vertex on a shared image edge or vertex";

  std::optional<std::pair<std::size_t, std::size_t>> inside;
  for (std::size_t t = 0U; t < original.triangles.size() && !inside; ++t) {
    const auto &v = original.triangles[t].vertices;
    const auto &a = location->map.positions[v[0]];
    const auto &b = location->map.positions[v[1]];
    const auto &c = location->map.positions[v[2]];
    for (std::size_t q = 0U; q < location->embedded.positions.size(); ++q) {
      const auto &p = location->embedded.positions[q];
      if (image_orientation(p, b, c) > zero && image_orientation(a, p, c) > zero &&
          image_orientation(a, b, p) > zero) {
        inside = std::pair{t, q};
        break;
      }
    }
  }
  ASSERT_TRUE(inside.has_value());
  auto tampered = original;
  tampered.triangles.push_back(original.triangles[inside->first]);
  const auto points = source_points_at(tampered, location->map,
                                       location->embedded.positions[inside->second]);
  ASSERT_EQ(2U, points.size());
  EXPECT_TRUE(points[0] == points[1]) << "both copies give the same point";
  const auto result = locate_first_region(*location, schedule, tampered);
  const auto *failure = std::get_if<QuadVertexSupportFailure>(&result);
  ASSERT_NE(nullptr, failure);
  EXPECT_EQ(QuadVertexSupportFailureReason::InsideSeveralImages, failure->reason)
      << quad_support_failure_text(result);
  EXPECT_EQ(std::optional<std::size_t>{inside->second}, failure->quadVertex);
}

TEST(RegionQuadSupport, AnInflatedSpanCountIsRefusedBeforeEnumeration) {
  const auto location = first_region_location();
  ASSERT_TRUE(location.has_value());
  auto schedule = location->inputs.schedules.front();
  ASSERT_FALSE(schedule.sides.empty());
  schedule.sides.front().spanCount += EInt(1);
  const auto result =
      locate_first_region(*location, schedule, location->inputs.triangulations.front());
  const auto *failure = std::get_if<QuadVertexSupportFailure>(&result);
  ASSERT_NE(nullptr, failure);
  EXPECT_EQ(QuadVertexSupportFailureReason::ScheduleInconsistent, failure->reason)
      << quad_support_failure_text(result);
  EXPECT_FALSE(failure->quadVertex.has_value());
}

// The charged steps before location are one per walk side of each logical
// side; then come the triangle images' and the location's arithmetic, which
// for the first sphere region is its replayed charge. Its last charge is
// spent at the last quad vertex, so a budget one short of both is refused
// there, and a budget of both is refused in the boundary check, at no quad
// vertex.
TEST(RegionQuadSupport, ABudgetSpentPartwayThroughLocationIsRefused) {
  const auto location = first_region_location();
  ASSERT_TRUE(location.has_value());
  const auto &schedule = location->inputs.schedules.front();
  const auto &triangulation = location->inputs.triangulations.front();
  std::size_t scheduleSteps = 0U;
  for (const auto &side : location->inputs.sides.front().sides) {
    scheduleSteps += side.scheduleSideCount;
  }
  const std::size_t quadVertices = location->embedded.disc.vertexCount;
  ASSERT_GE(quadVertices, 2U);
  const std::size_t budget = scheduleSteps + replayed_support_arithmetic(0U);
  const auto limited = locate_first_region(*location, schedule, triangulation, budget - 1U);
  const auto *failure = std::get_if<QuadVertexSupportFailure>(&limited);
  ASSERT_NE(nullptr, failure);
  EXPECT_EQ(QuadVertexSupportFailureReason::WorkLimitExceeded, failure->reason);
  EXPECT_EQ(std::optional<std::size_t>{quadVertices - 1U}, failure->quadVertex);
  const auto located = locate_first_region(*location, schedule, triangulation, budget);
  const auto *boundary = std::get_if<QuadVertexSupportFailure>(&located);
  ASSERT_NE(nullptr, boundary);
  EXPECT_EQ(QuadVertexSupportFailureReason::WorkLimitExceeded, boundary->reason);
  EXPECT_FALSE(boundary->quadVertex.has_value());
  EXPECT_TRUE(std::holds_alternative<RegionQuadSupport>(
      locate_first_region(*location, schedule, triangulation)));
}

// No pre-hardening build exists in this binary, so the hardened supports are
// compared exactly with an independent computation of what they must be: the
// quadrangulation of the region's side counts, and at every quad vertex the
// one point every holding triangle image gives.
TEST(RegionQuadSupport, HardenedSphereSupportsEqualAnIndependentLocation) {
  const auto inputs = sphere_region_inputs();
  const auto &maps = sphere_square_maps();
  const auto &supports = sphere_quad_supports();
  ASSERT_TRUE(inputs && maps && supports);
  for (std::size_t r = 0U; r < supports->size(); ++r) {
    SCOPED_TRACE(::testing::Message() << "region=" << r);
    const auto *support = std::get_if<RegionQuadSupport>(&(*supports)[r]);
    const auto *map = std::get_if<RegionSquareMap>(&(*maps)[r]);
    ASSERT_TRUE(support != nullptr && map != nullptr) << quad_support_failure_text((*supports)[r]);
    std::array<std::size_t, 4> counts{};
    for (std::size_t k = 0U; k < 4U; ++k) {
      counts[k] = std::stoull(inputs->sides[r].sides[k].count.to_string());
    }
    const auto quadrangulated = directional::geometry::quadrangulate_four_sided_disc(counts);
    using directional::geometry::FourSidedDiscQuadrangulation;
    ASSERT_TRUE(std::holds_alternative<FourSidedDiscQuadrangulation>(quadrangulated));
    EXPECT_TRUE(support->disc == std::get<FourSidedDiscQuadrangulation>(quadrangulated));
    const auto embedded = region_embedding(inputs->sides[r]);
    ASSERT_TRUE(embedded.has_value());
    ASSERT_EQ(embedded->positions.size(), support->sourcePoints.size());
    for (std::size_t q = 0U; q < embedded->positions.size(); ++q) {
      const auto points = source_points_at(inputs->triangulations[r], *map, embedded->positions[q]);
      ASSERT_FALSE(points.empty()) << "quad vertex " << q;
      EXPECT_TRUE(std::all_of(points.begin(), points.end(),
                              [&](const auto &point) { return point == points.front(); }))
          << "quad vertex " << q;
      EXPECT_TRUE(support->sourcePoints[q] == points.front()) << "quad vertex " << q;
    }
  }
}

namespace {

// Whether `p` lies in the closed axis-aligned box of the triangle a, b, c.
bool in_closed_image_box(const FourSidedDiscPoint &p, const FourSidedDiscPoint &a,
                         const FourSidedDiscPoint &b, const FourSidedDiscPoint &c) {
  const auto low = [](const ENumber &u, const ENumber &v, const ENumber &w) {
    return std::min({u, v, w}, [](const ENumber &l, const ENumber &r) { return l < r; });
  };
  const auto high = [](const ENumber &u, const ENumber &v, const ENumber &w) {
    return std::max({u, v, w}, [](const ENumber &l, const ENumber &r) { return l < r; });
  };
  return !(p.x < low(a.x, b.x, c.x) || high(a.x, b.x, c.x) < p.x ||
           p.y < low(a.y, b.y, c.y) || high(a.y, b.y, c.y) < p.y);
}

} // namespace

// Every (quad vertex, triangle) pair of the first sphere region whose vertex
// lies outside the triangle image's closed box has a negative weight, so the
// location discards it with or without the box; some pairs are outside.
TEST(RegionQuadSupport, APairOutsideItsImageBoxHasANegativeWeight) {
  const auto location = first_region_location();
  ASSERT_TRUE(location.has_value());
  const auto &triangulation = location->inputs.triangulations.front();
  const ENumber zero(EInt(0));
  std::size_t outside = 0U;
  for (const auto &p : location->embedded.positions) {
    for (const auto &triangle : triangulation.triangles) {
      const auto &a = location->map.positions[triangle.vertices[0]];
      const auto &b = location->map.positions[triangle.vertices[1]];
      const auto &c = location->map.positions[triangle.vertices[2]];
      if (in_closed_image_box(p, a, b, c)) continue;
      ++outside;
      EXPECT_TRUE(image_orientation(p, b, c) < zero || image_orientation(a, p, c) < zero ||
                  image_orientation(a, b, p) < zero);
    }
  }
  EXPECT_GT(outside, 0U);
}

// Quad vertices of the first sphere region that lie on the boundary of a
// holding triangle image's box (the square's corners and sides among them)
// are located, and read the same point through every holding image. A box
// that excluded its own boundary would drop them.
TEST(RegionQuadSupport, AQuadVertexOnItsImageBoxBoundaryIsLocated) {
  const auto location = first_region_location();
  ASSERT_TRUE(location.has_value());
  const auto &schedule = location->inputs.schedules.front();
  const auto &triangulation = location->inputs.triangulations.front();
  const auto result = locate_first_region(*location, schedule, triangulation);
  const auto *support = std::get_if<RegionQuadSupport>(&result);
  ASSERT_NE(nullptr, support) << quad_support_failure_text(result);
  const ENumber zero(EInt(0));
  std::size_t onBoundary = 0U;
  for (std::size_t q = 0U; q < location->embedded.positions.size(); ++q) {
    const auto &p = location->embedded.positions[q];
    bool held = false;
    for (const auto &triangle : triangulation.triangles) {
      const auto &a = location->map.positions[triangle.vertices[0]];
      const auto &b = location->map.positions[triangle.vertices[1]];
      const auto &c = location->map.positions[triangle.vertices[2]];
      if (image_orientation(p, b, c) < zero || image_orientation(a, p, c) < zero ||
          image_orientation(a, b, p) < zero) {
        continue;
      }
      // `value` equals the least or the greatest of u, v and w.
      const auto onEdgeOf = [](const ENumber &value, const ENumber &u, const ENumber &v,
                               const ENumber &w) {
        return (!(u < value) && !(v < value) && !(w < value)) ||
               (!(value < u) && !(value < v) && !(value < w));
      };
      held = held || onEdgeOf(p.x, a.x, b.x, c.x) || onEdgeOf(p.y, a.y, b.y, c.y);
    }
    if (!held) continue;
    ++onBoundary;
    const auto points = source_points_at(triangulation, location->map, p);
    ASSERT_FALSE(points.empty()) << "quad vertex " << q;
    for (const auto &point : points) {
      EXPECT_TRUE(point == support->sourcePoints[q]) << "quad vertex " << q;
    }
  }
  EXPECT_GT(onBoundary, 0U);
}

namespace {

using directional::geometry::AssembledQuadComplex;
using directional::geometry::QuadComplexAssemblyFailure;
using directional::geometry::QuadComplexAssemblyFailureReason;
using directional::geometry::QuadComplexAssemblyResult;

struct SphereAssemblyInputs {
  SphereRegionInputs regions;
  std::vector<RegionQuadSupport> supports;
  std::vector<CertifiedSeam> seams;
};

std::optional<SphereAssemblyInputs> sphere_assembly_inputs() {
  auto regions = sphere_region_inputs();
  auto supports = sphere_support_list();
  if (!regions || !supports) return std::nullopt;
  const auto certified = certify_sphere_seams(regions->schedules, regions->sides, *supports);
  const auto *seams = std::get_if<std::vector<CertifiedSeam>>(&certified);
  if (seams == nullptr) return std::nullopt;
  return SphereAssemblyInputs{std::move(*regions), std::move(*supports), *seams};
}

QuadComplexAssemblyResult assemble_sphere(const SphereAssemblyInputs &inputs,
                                          const std::vector<RegionQuadSupport> &supports,
                                          const std::vector<CertifiedSeam> &seams) {
  const auto &snapshots = prescribed_sphere_run().result.surfaceCellContext.productSnapshots;
  return directional::geometry::assemble_certified_quad_complex(
      *snapshots.globalTopologyPlan, inputs.regions.schedules, inputs.regions.sides, supports,
      seams);
}

const std::optional<QuadComplexAssemblyResult> &sphere_assembly() {
  static const auto assembly = []() -> std::optional<QuadComplexAssemblyResult> {
    const auto inputs = sphere_assembly_inputs();
    if (!inputs) return std::nullopt;
    return assemble_sphere(*inputs, inputs->supports, inputs->seams);
  }();
  return assembly;
}

std::string assembly_failure_text(const QuadComplexAssemblyResult &result) {
  const auto *failure = std::get_if<QuadComplexAssemblyFailure>(&result);
  if (failure == nullptr) return "assembled";
  return std::string(directional::geometry::quad_complex_assembly_failure_reason_name(
             failure->reason)) +
         " region=" + (failure->region ? std::to_string(failure->region->index()) : "-") +
         " localVertex=" + (failure->localVertex ? std::to_string(*failure->localVertex) : "-");
}

// Counts read from the quads alone.
struct ComplexCensus {
  std::size_t vertices = 0U;
  std::size_t edges = 0U;
  std::size_t faces = 0U;
  std::map<std::size_t, std::size_t> valences;
  std::size_t components = 0U;
};

ComplexCensus census_of(const AssembledQuadComplex &complex) {
  ComplexCensus census;
  census.faces = complex.quads.size();
  std::set<std::pair<std::size_t, std::size_t>> edges;
  std::map<std::size_t, std::set<std::size_t>> neighbours;
  for (const auto &quad : complex.quads) {
    for (std::size_t c = 0U; c < 4U; ++c) {
      const std::size_t a = quad[c];
      const std::size_t b = quad[(c + 1U) % 4U];
      edges.insert(std::minmax(a, b));
      neighbours[a].insert(b);
      neighbours[b].insert(a);
    }
  }
  census.vertices = neighbours.size();
  census.edges = edges.size();
  for (const auto &[vertex, around] : neighbours) {
    (void)vertex;
    ++census.valences[around.size()];
  }
  std::set<std::size_t> seen;
  for (const auto &[start, around] : neighbours) {
    (void)around;
    if (!seen.insert(start).second) continue;
    ++census.components;
    std::vector<std::size_t> pending{start};
    while (!pending.empty()) {
      const std::size_t vertex = pending.back();
      pending.pop_back();
      for (const std::size_t next : neighbours[vertex]) {
        if (seen.insert(next).second) pending.push_back(next);
      }
    }
  }
  return census;
}

// Walk node point, read from the plan's arc paths.
std::map<std::size_t, ExactSourcePoint> plan_node_points(
    const directional::geometry::GlobalTopologyPlan &plan) {
  std::map<std::size_t, ExactSourcePoint> points;
  for (const auto &arc : plan.arcs()) {
    if (arc.sourcePath.empty()) continue;
    points.emplace(arc.firstNode.index(), arc.sourcePath.front().first);
    points.emplace(arc.secondNode.index(), arc.sourcePath.back().second);
  }
  return points;
}

} // namespace

TEST(CertifiedQuadComplexAssembly, AssemblesEverySphereRegionIntoOneClosedComplex) {
  const auto inputs = sphere_assembly_inputs();
  ASSERT_TRUE(inputs.has_value());
  ASSERT_EQ(8U, inputs->supports.size());
  const auto &assembly = sphere_assembly();
  ASSERT_TRUE(assembly.has_value());
  ASSERT_TRUE(std::holds_alternative<AssembledQuadComplex>(*assembly))
      << assembly_failure_text(*assembly);
}

// The predicted counts, from independent counters over the quads. Six discs
// of 985 quads and two of 32 give F = 6 * 985 + 2 * 32 = 5974 faces; a closed
// pure-quad sphere has E = 2 F = 11948 edges and V = F + 2 = 5976 vertices.
// Each pentagon-triangle disc adds one valence-3 and one valence-5 hub, and
// the eight sphere corners have valence 3.
TEST(CertifiedQuadComplexAssembly, SphereComplexHasThePredictedCountsAndValences) {
  const auto &assembly = sphere_assembly();
  ASSERT_TRUE(assembly.has_value());
  const auto *complex = std::get_if<AssembledQuadComplex>(&*assembly);
  ASSERT_NE(nullptr, complex) << assembly_failure_text(*assembly);
  auto census = census_of(*complex);
  EXPECT_EQ(5974U, census.faces);
  EXPECT_EQ(11948U, census.edges);
  EXPECT_EQ(5976U, census.vertices);
  EXPECT_EQ(complex->vertices.size(), census.vertices);
  EXPECT_EQ(14U, census.valences[3U]);
  EXPECT_EQ(6U, census.valences[5U]);
  EXPECT_EQ(census.vertices - 20U, census.valences[4U]);
  EXPECT_EQ(3U, census.valences.size()) << "a valence other than 3, 4 or 5";
  EXPECT_EQ(2, static_cast<long long>(census.vertices) - static_cast<long long>(census.edges) +
                   static_cast<long long>(census.faces));
  EXPECT_EQ(1U, census.components);
}

TEST(CertifiedQuadComplexAssembly, EveryVertexPointEqualsItsProvenancePoints) {
  const auto inputs = sphere_assembly_inputs();
  const auto &assembly = sphere_assembly();
  ASSERT_TRUE(inputs && assembly);
  const auto *complex = std::get_if<AssembledQuadComplex>(&*assembly);
  ASSERT_NE(nullptr, complex);
  std::size_t origins = 0U;
  for (std::size_t v = 0U; v < complex->vertices.size(); ++v) {
    const auto &vertex = complex->vertices[v];
    ASSERT_FALSE(vertex.origins.empty()) << "vertex " << v;
    for (const auto &origin : vertex.origins) {
      const auto found =
          std::find_if(inputs->supports.begin(), inputs->supports.end(),
                       [&](const RegionQuadSupport &item) { return item.region == origin.region; });
      ASSERT_NE(inputs->supports.end(), found);
      const auto &support = *found;
      ASSERT_LT(origin.localVertex, support.sourcePoints.size());
      EXPECT_TRUE(support.sourcePoints[origin.localVertex] == vertex.point) << "vertex " << v;
      ++origins;
    }
  }
  std::size_t local = 0U;
  for (const auto &support : inputs->supports) local += support.disc.vertexCount;
  EXPECT_EQ(local, origins) << "every region-local vertex has exactly one global vertex";
}

// Each region's span ends sit on the plan's walk nodes, and every region at
// a node shares one global vertex there, whose point is the node's.
TEST(CertifiedQuadComplexAssembly, WalkNodeVerticesAreThePlanNodePoints) {
  const auto inputs = sphere_assembly_inputs();
  const auto &assembly = sphere_assembly();
  ASSERT_TRUE(inputs && assembly);
  const auto *complex = std::get_if<AssembledQuadComplex>(&*assembly);
  ASSERT_NE(nullptr, complex);
  const auto &plan =
      *prescribed_sphere_run().result.surfaceCellContext.productSnapshots.globalTopologyPlan;
  const auto nodePoints = plan_node_points(plan);
  std::map<std::pair<std::size_t, std::size_t>, std::size_t> globalOf;
  for (std::size_t v = 0U; v < complex->vertices.size(); ++v) {
    for (const auto &origin : complex->vertices[v].origins) {
      globalOf[{origin.region.index(), origin.localVertex}] = v;
    }
  }
  std::map<std::size_t, std::size_t> vertexAtNode;
  for (std::size_t r = 0U; r < inputs->supports.size(); ++r) {
    const auto &schedule = inputs->regions.schedules[r];
    const auto index = side_breakpoint_index(schedule, inputs->regions.sides[r]);
    const auto &disc = inputs->supports[r].disc;
    const std::size_t region = inputs->supports[r].region.index();
    for (const auto &walkSide : schedule.sides) {
      // Every sphere span is one arc, so its ends are this side's nodes.
      ASSERT_EQ(0U, walkSide.chainOrdinal);
      for (const auto &[node, ordinal] :
           {std::pair{walkSide.startNode, walkSide.alongSpan ? EInt(0) : walkSide.spanCount},
            std::pair{walkSide.endNode, walkSide.alongSpan ? walkSide.spanCount : EInt(0)}}) {
        const auto at = index.find({walkSide.span, ordinal});
        ASSERT_NE(index.end(), at);
        const std::size_t j = std::stoull(at->second.second.to_string());
        const std::size_t local =
            disc.boundary[(disc.sideStarts[at->second.first] + j) % disc.boundary.size()];
        const auto global = globalOf.find({region, local});
        ASSERT_NE(globalOf.end(), global);
        const auto point = nodePoints.find(node.index());
        ASSERT_NE(nodePoints.end(), point);
        EXPECT_TRUE(complex->vertices[global->second].point == point->second)
            << "node " << node.index();
        const auto [shared, inserted] = vertexAtNode.emplace(node.index(), global->second);
        if (!inserted) { EXPECT_EQ(shared->second, global->second) << "node " << node.index(); }
      }
    }
  }
  EXPECT_EQ(12U, vertexAtNode.size());
}

TEST(CertifiedQuadComplexAssembly, RepeatedAssembliesAreEqual) {
  const auto inputs = sphere_assembly_inputs();
  ASSERT_TRUE(inputs.has_value());
  ASSERT_TRUE(sphere_assembly().has_value());
  EXPECT_TRUE(assemble_sphere(*inputs, inputs->supports, inputs->seams) == *sphere_assembly());
}

// Printed, not asserted.
TEST(CertifiedQuadComplexAssembly, AssemblyReceiptIsPublished) {
  const auto &assembly = sphere_assembly();
  if (!assembly) {
    std::cout << "SphereQuadComplexAssembly unavailable\n";
    return;
  }
  const auto *complex = std::get_if<AssembledQuadComplex>(&*assembly);
  if (complex == nullptr) {
    std::cout << "SphereQuadComplexAssembly built=0 failure=" << assembly_failure_text(*assembly)
              << '\n';
    return;
  }
  const auto census = census_of(*complex);
  std::map<std::size_t, std::size_t> classSizes;
  for (const auto &vertex : complex->vertices) ++classSizes[vertex.origins.size()];
  std::cout << "SphereQuadComplexAssembly built=1 V=" << census.vertices
            << " E=" << census.edges << " F=" << census.faces
            << " chi=" << static_cast<long long>(census.vertices) -
                              static_cast<long long>(census.edges) +
                              static_cast<long long>(census.faces)
            << " components=" << census.components << " valences=";
  for (const auto &[valence, count] : census.valences) std::cout << valence << ':' << count << ',';
  std::cout << " originsPerVertex=";
  for (const auto &[size, count] : classSizes) std::cout << size << ':' << count << ',';
  std::cout << '\n';
}

TEST(CertifiedQuadComplexAssembly, RefusesEachTamperForItsOwnReason) {
  const auto inputs = sphere_assembly_inputs();
  ASSERT_TRUE(inputs.has_value());
  const auto reason_of = [](const QuadComplexAssemblyResult &result)
      -> std::optional<QuadComplexAssemblyFailureReason> {
    const auto *failure = std::get_if<QuadComplexAssemblyFailure>(&result);
    return failure != nullptr ? std::optional{failure->reason} : std::nullopt;
  };
  {
    // One certified seam with interior ordinals dropped: they stay apart.
    const auto withInterior =
        std::find_if(inputs->seams.begin(), inputs->seams.end(),
                     [](const CertifiedSeam &seam) { return seam.count >= EInt(2); });
    ASSERT_NE(inputs->seams.end(), withInterior);
    std::vector<CertifiedSeam> dropped = inputs->seams;
    dropped.erase(dropped.begin() + std::distance(inputs->seams.begin(), withInterior));
    EXPECT_EQ(std::optional{QuadComplexAssemblyFailureReason::OpenOrNonManifoldEdge},
              reason_of(assemble_sphere(*inputs, inputs->supports, dropped)));
  }
  // A seam of the first region with an interior ordinal, and its local vertex
  // at walk index 1.
  std::optional<std::pair<std::size_t, std::size_t>> seamVertex;
  for (const auto &seam : inputs->seams) {
    for (const auto &occurrence : seam.occurrences) {
      if (occurrence.region != inputs->supports.front().region ||
          std::stoull(seam.count.to_string()) < 2U) {
        continue;
      }
      const auto &disc = inputs->supports.front().disc;
      const auto at = [&](const std::size_t i) {
        return disc.boundary[(disc.sideStarts[occurrence.side] + occurrence.startIndex + i) %
                             disc.boundary.size()];
      };
      seamVertex = std::pair{at(1U), at(2U)};
      break;
    }
    if (seamVertex) break;
  }
  ASSERT_TRUE(seamVertex.has_value());
  const auto [vertex, neighbour] = *seamVertex;
  {
    // One seam point of the first region moved onto its neighbour's.
    auto supports = inputs->supports;
    ASSERT_FALSE(supports.front().sourcePoints[vertex] ==
                 supports.front().sourcePoints[neighbour]);
    supports.front().sourcePoints[vertex] = supports.front().sourcePoints[neighbour];
    const auto result = assemble_sphere(*inputs, supports, inputs->seams);
    const auto *failure = std::get_if<QuadComplexAssemblyFailure>(&result);
    ASSERT_NE(nullptr, failure);
    EXPECT_EQ(QuadComplexAssemblyFailureReason::IdentifiedPointsDiffer, failure->reason)
        << assembly_failure_text(result);
  }
  {
    // An extra local vertex with the same point as a certified seam vertex
    // takes that vertex's place in the first region's quads. The seam still
    // pairs the original boundary vertex; nothing certifies the extra one, so
    // it is not merged although its point is equal, and the edges around it
    // are left open.
    auto supports = inputs->supports;
    auto &support = supports.front();
    const std::size_t extra = support.disc.vertexCount;
    support.sourcePoints.push_back(support.sourcePoints[vertex]);
    ++support.disc.vertexCount;
    std::size_t replaced = 0U;
    for (auto &quad : support.disc.quads) {
      for (auto &corner : quad) {
        if (corner == vertex) {
          corner = extra;
          ++replaced;
        }
      }
    }
    ASSERT_GT(replaced, 0U);
    EXPECT_TRUE(support.sourcePoints[extra] == inputs->supports.front().sourcePoints[vertex]);
    EXPECT_EQ(std::optional{QuadComplexAssemblyFailureReason::OpenOrNonManifoldEdge},
              reason_of(assemble_sphere(*inputs, supports, inputs->seams)));
  }
}

namespace {

// The rational a finite double represents, from its binary decomposition.
mpq_class dyadic_rational_of(const double value) {
  int exponent = 0;
  const double fraction = std::frexp(value, &exponent);
  mpz_class mantissa(static_cast<long>(std::ldexp(fraction, 53)));
  mpq_class result(mantissa);
  if (exponent >= 53) {
    mpz_class scale(1);
    scale <<= static_cast<mp_bitcnt_t>(exponent - 53);
    result *= scale;
  } else {
    mpz_class scale(1);
    scale <<= static_cast<mp_bitcnt_t>(53 - exponent);
    result /= scale;
  }
  return result;
}

mpq_class rational_of(const directional::authority::FieldExactRational &value) {
  return mpq_class(value.exact_numerator().raw(), value.exact_denominator().raw());
}

// (source vertex, weight) pairs of an exact source point.
std::vector<std::pair<std::size_t, mpq_class>> source_weights(const ExactSourcePoint &point) {
  if (const auto *vertex = std::get_if<directional::authority::SourceVertexId>(&point)) {
    return {{vertex->index(), mpq_class(1)}};
  }
  if (const auto *edge = std::get_if<directional::authority::ExactSourceEdgePoint>(&point)) {
    const mpq_class t = rational_of(edge->parameter);
    return {{edge->edge.first().index(), mpq_class(1) - t}, {edge->edge.second().index(), t}};
  }
  const auto &face = std::get<directional::authority::ExactSourceFacePoint>(point);
  std::vector<std::pair<std::size_t, mpq_class>> weights;
  for (std::size_t k = 0U; k < 3U; ++k) {
    weights.push_back({face.face.vertices()[k].index(), rational_of(face.barycentric[k])});
  }
  return weights;
}

const AssembledQuadComplex *sphere_complex() {
  const auto &assembly = sphere_assembly();
  return assembly ? std::get_if<AssembledQuadComplex>(&*assembly) : nullptr;
}

} // namespace

// One face-point vertex, recomputed here with rationals: the evaluated
// coordinate is a double nearest the exact weighted sum.
TEST(AssembledQuadMeshGeometry, EvaluationRoundsTheExactSumOnce) {
  const auto *complex = sphere_complex();
  ASSERT_NE(nullptr, complex);
  const Eigen::MatrixXd &sourceVertices = prescribed_sphere_run().mesh.V;
  const auto faceVertex = std::find_if(
      complex->vertices.begin(), complex->vertices.end(), [](const auto &vertex) {
        const auto *face = std::get_if<directional::authority::ExactSourceFacePoint>(&vertex.point);
        return face != nullptr &&
               std::all_of(face->barycentric.begin(), face->barycentric.end(),
                           [](const auto &weight) { return weight.exact_denominator() != EInt(1); });
      });
  ASSERT_NE(complex->vertices.end(), faceVertex);
  const auto position = directional::geometry::evaluate_exact_source_point(sourceVertices,
                                                                            faceVertex->point);
  ASSERT_TRUE(position.has_value());
  const auto again = directional::geometry::evaluate_exact_source_point(sourceVertices,
                                                                         faceVertex->point);
  ASSERT_TRUE(again.has_value());
  for (Eigen::Index axis = 0; axis < 3; ++axis) {
    mpq_class exact(0);
    for (const auto &[vertex, weight] : source_weights(faceVertex->point)) {
      exact += weight * dyadic_rational_of(sourceVertices(static_cast<Eigen::Index>(vertex), axis));
    }
    const double rounded = (*position)(axis);
    EXPECT_EQ(std::bit_cast<std::uint64_t>(rounded), std::bit_cast<std::uint64_t>((*again)(axis)));
    const mpq_class error = abs(exact - dyadic_rational_of(rounded));
    for (const double toward : {std::numeric_limits<double>::infinity(),
                                -std::numeric_limits<double>::infinity()}) {
      const double neighbour = std::nextafter(rounded, toward);
      EXPECT_LE(error, abs(exact - dyadic_rational_of(neighbour))) << "axis " << axis;
    }
  }
}

TEST(AssembledQuadMeshGeometry, RepeatedMeshesAreBitEqualAndMatchTheEvaluator) {
  const auto *complex = sphere_complex();
  ASSERT_NE(nullptr, complex);
  const Eigen::MatrixXd &sourceVertices = prescribed_sphere_run().mesh.V;
  const auto mesh = directional::geometry::assembled_quad_mesh(*complex, sourceVertices);
  const auto again = directional::geometry::assembled_quad_mesh(*complex, sourceVertices);
  ASSERT_TRUE(mesh && again);
  ASSERT_EQ(static_cast<Eigen::Index>(complex->vertices.size()), mesh->vertexPositions.rows());
  ASSERT_EQ(mesh->vertexPositions.rows(), again->vertexPositions.rows());
  EXPECT_EQ(mesh->quads, again->quads);
  EXPECT_EQ(mesh->vertices, again->vertices);
  for (Eigen::Index v = 0; v < mesh->vertexPositions.rows(); ++v) {
    const auto position = directional::geometry::evaluate_exact_source_point(
        sourceVertices, complex->vertices[static_cast<std::size_t>(v)].point);
    ASSERT_TRUE(position.has_value()) << "vertex " << v;
    for (Eigen::Index axis = 0; axis < 3; ++axis) {
      ASSERT_EQ(std::bit_cast<std::uint64_t>(mesh->vertexPositions(v, axis)),
                std::bit_cast<std::uint64_t>(again->vertexPositions(v, axis)));
      ASSERT_EQ(std::bit_cast<std::uint64_t>(mesh->vertexPositions(v, axis)),
                std::bit_cast<std::uint64_t>((*position)(axis)));
    }
  }
}

TEST(AssembledQuadMeshGeometry, SphereMeshValidatesAsClosedManifoldPureQuads) {
  const auto *complex = sphere_complex();
  ASSERT_NE(nullptr, complex);
  const auto mesh =
      directional::geometry::assembled_quad_mesh(*complex, prescribed_sphere_run().mesh.V);
  ASSERT_TRUE(mesh.has_value());
  // The validator checks the edges only when every quad id has a position row.
  ASSERT_EQ(static_cast<Eigen::Index>(mesh->vertices.size()), mesh->vertexPositions.rows());
  for (const auto &quad : mesh->quads) {
    for (const int vertex : quad) {
      ASSERT_TRUE(vertex >= 0 && vertex < static_cast<int>(mesh->vertices.size()) &&
                  mesh->vertices[static_cast<std::size_t>(vertex)] == vertex);
    }
  }
  const auto report = directional::geometry::validate_pure_quad_completion(*mesh);
  EXPECT_TRUE(report.pureQuads);
  EXPECT_EQ(0, report.nonManifoldElements);
  EXPECT_EQ(2, directional::geometry::pure_quad_detail::mesh_euler_characteristic(mesh->quads));
}

// Printed, not asserted.
TEST(AssembledQuadMeshGeometry, GeometryReceiptIsPublished) {
  const auto *complex = sphere_complex();
  const auto &source = prescribed_sphere_run().mesh;
  const auto mesh =
      complex != nullptr ? directional::geometry::assembled_quad_mesh(*complex, source.V)
                         : std::nullopt;
  if (!mesh) {
    std::cout << "SphereQuadMeshGeometry unavailable\n";
    return;
  }
  const auto report = directional::geometry::validate_pure_quad_completion(*mesh);
  // Area-weighted source vertex normals, interpolated at each quad corner's
  // exact source point; the quad centroid is not located on the source.
  Eigen::MatrixXd sourceNormals = Eigen::MatrixXd::Zero(source.V.rows(), 3);
  for (Eigen::Index f = 0; f < source.F.rows(); ++f) {
    const Eigen::Vector3d a = source.V.row(source.F(f, 0)).transpose();
    const Eigen::Vector3d b = source.V.row(source.F(f, 1)).transpose();
    const Eigen::Vector3d c = source.V.row(source.F(f, 2)).transpose();
    const Eigen::Vector3d normal = (b - a).cross(c - a);
    for (Eigen::Index k = 0; k < 3; ++k) sourceNormals.row(source.F(f, k)) += normal.transpose();
  }
  const auto normal_at = [&](const ExactSourcePoint &point) {
    Eigen::Vector3d normal = Eigen::Vector3d::Zero();
    for (const auto &[vertex, weight] : source_weights(point)) {
      normal += weight.get_d() * sourceNormals.row(static_cast<Eigen::Index>(vertex)).transpose();
    }
    return normal;
  };
  double minEdge = std::numeric_limits<double>::infinity();
  double maxEdge = 0.0;
  double minArea = std::numeric_limits<double>::infinity();
  double maxArea = 0.0;
  std::size_t opposed = 0U;
  for (std::size_t q = 0U; q < mesh->quads.size(); ++q) {
    const auto &quad = mesh->quads[q];
    std::array<Eigen::Vector3d, 4> corner;
    Eigen::Vector3d sourceNormal = Eigen::Vector3d::Zero();
    for (std::size_t c = 0U; c < 4U; ++c) {
      corner[c] = mesh->vertexPositions.row(quad[c]).transpose();
      sourceNormal += normal_at(complex->vertices[static_cast<std::size_t>(quad[c])].point);
    }
    for (std::size_t c = 0U; c < 4U; ++c) {
      const double length = (corner[(c + 1U) % 4U] - corner[c]).norm();
      minEdge = std::min(minEdge, length);
      maxEdge = std::max(maxEdge, length);
    }
    const Eigen::Vector3d vectorArea = 0.5 * (corner[2] - corner[0]).cross(corner[3] - corner[1]);
    minArea = std::min(minArea, vectorArea.norm());
    maxArea = std::max(maxArea, vectorArea.norm());
    if (vectorArea.dot(sourceNormal) <= 0.0) ++opposed;
  }
  // Coordinates where plain double arithmetic differs from the exact sum
  // rounded once.
  std::size_t doubleArithmeticDiffers = 0U;
  for (Eigen::Index v = 0; v < mesh->vertexPositions.rows(); ++v) {
    for (Eigen::Index axis = 0; axis < 3; ++axis) {
      double plain = 0.0;
      for (const auto &[vertex, weight] :
           source_weights(complex->vertices[static_cast<std::size_t>(v)].point)) {
        plain += weight.get_d() * source.V(static_cast<Eigen::Index>(vertex), axis);
      }
      if (plain != mesh->vertexPositions(v, axis)) ++doubleArithmeticDiffers;
    }
  }
  std::cout << "SphereQuadMeshGeometry pureQuads=" << report.pureQuads
            << " nonManifold=" << report.nonManifoldElements
            << " inverted=" << report.invertedElements
            << " degenerate=" << report.degenerateElements
            << " tJunctions=" << report.tJunctions
            << " selfIntersecting=" << report.selfIntersectingElements
            << " chi=" << directional::geometry::pure_quad_detail::mesh_euler_characteristic(mesh->quads)
            << " edgeLength=[" << minEdge << ',' << maxEdge << "] quadArea=[" << minArea << ','
            << maxArea << "] quadsOpposingSourceNormal=" << opposed
            << " doubleArithmeticDiffers=" << doubleArithmeticDiffers << '\n';
}

namespace {

// Where the plan's walks use each arc: (region position, walk ordinal).
std::map<directional::authority::NetworkArcId, std::vector<std::pair<std::size_t, std::size_t>>>
plan_arc_uses(const directional::geometry::GlobalTopologyPlan &plan) {
  std::map<directional::authority::NetworkArcId, std::vector<std::pair<std::size_t, std::size_t>>>
      uses;
  for (std::size_t r = 0U; r < plan.regions().size(); ++r) {
    const auto &walk = plan.regions()[r].boundary;
    for (std::size_t i = 0U; i < walk.size(); ++i) uses[walk[i].arc].push_back({r, i});
  }
  return uses;
}

std::optional<SeamReciprocityFailureReason> seam_reason_of(const SeamReciprocityResult &result) {
  const auto *failure = std::get_if<SeamReciprocityFailure>(&result);
  return failure != nullptr ? std::optional{failure->reason} : std::nullopt;
}

} // namespace

// The expected seams come from the plan's walks: a shared arc that both
// schedules omit is still expected and refused, though no schedule names it.
TEST(SeamReciprocity, RefusesASharedArcBothSchedulesOmit) {
  const auto inputs = sphere_region_inputs();
  const auto supports = sphere_support_list();
  ASSERT_TRUE(inputs && supports);
  ASSERT_TRUE(std::holds_alternative<std::vector<CertifiedSeam>>(
      certify_sphere_seams(inputs->schedules, inputs->sides, *supports)));
  const auto &plan =
      *prescribed_sphere_run().result.surfaceCellContext.productSnapshots.globalTopologyPlan;
  const auto uses = plan_arc_uses(plan);
  const auto shared = std::find_if(uses.begin(), uses.end(), [](const auto &entry) {
    return entry.second.size() == 2U && entry.second[0].first != entry.second[1].first;
  });
  ASSERT_NE(uses.end(), shared);
  auto schedules = inputs->schedules;
  std::size_t erased = 0U;
  for (const auto &[r, ordinal] : shared->second) {
    (void)ordinal;
    auto &sides = schedules[r].sides;
    const auto before = sides.size();
    sides.erase(std::remove_if(sides.begin(), sides.end(),
                               [&](const auto &walkSide) {
                                 return walkSide.arc.arc == shared->first;
                               }),
                sides.end());
    erased += before - sides.size();
  }
  ASSERT_EQ(2U, erased);
  for (const auto &schedule : schedules) {
    for (const auto &walkSide : schedule.sides) ASSERT_FALSE(walkSide.arc.arc == shared->first);
  }
  const auto result = certify_sphere_seams(schedules, inputs->sides, *supports);
  EXPECT_EQ(std::optional{SeamReciprocityFailureReason::MissingExpectedSeam},
            seam_reason_of(result))
      << seam_failure_text(result);
}

// One owner's schedule side is moved onto another seam's arc and span: that
// seam then names a region the plan's walks do not use it with.
TEST(SeamReciprocity, RefusesASeamNamedForAWrongOwner) {
  const auto inputs = sphere_region_inputs();
  const auto supports = sphere_support_list();
  ASSERT_TRUE(inputs && supports);
  const auto &plan =
      *prescribed_sphere_run().result.surfaceCellContext.productSnapshots.globalTopologyPlan;
  const auto uses = plan_arc_uses(plan);
  // Arc s of regions A and B, and arc t whose owners do not include B.
  std::optional<std::tuple<std::size_t, std::size_t, directional::authority::NetworkArcId>> moved;
  for (const auto &[s, sUses] : uses) {
    if (sUses.size() != 2U) continue;
    for (const auto &[t, tUses] : uses) {
      if (tUses.size() != 2U || t == s) continue;
      const std::size_t b = sUses[1].first;
      if (tUses[0].first != b && tUses[1].first != b) {
        moved = std::tuple{b, sUses[1].second, t};
        break;
      }
    }
    if (moved) break;
  }
  ASSERT_TRUE(moved.has_value());
  const auto &[b, ordinal, t] = *moved;
  const auto &tUses = uses.at(t);
  const auto &tSide = inputs->schedules[tUses[0].first].sides[tUses[0].second];
  ASSERT_TRUE(tSide.arc.arc == t);
  auto schedules = inputs->schedules;
  auto &walkSide = schedules[b].sides[ordinal];
  walkSide.arc = tSide.arc;
  walkSide.span = tSide.span;
  const auto result = certify_sphere_seams(schedules, inputs->sides, *supports);
  const auto *failure = std::get_if<SeamReciprocityFailure>(&result);
  ASSERT_NE(nullptr, failure);
  EXPECT_EQ(SeamReciprocityFailureReason::WrongOwner, failure->reason)
      << seam_failure_text(result);
  EXPECT_TRUE(failure->region == std::optional{plan.regions()[b].id});
}

// A logical side that stops one span short: every span it enumerates fits,
// and the schedules are unchanged.
TEST(SeamReciprocity, RefusesAnUnderConsumedSide) {
  const auto inputs = sphere_region_inputs();
  const auto supports = sphere_support_list();
  ASSERT_TRUE(inputs && supports);
  std::optional<std::pair<std::size_t, std::size_t>> shortened;
  for (std::size_t r = 0U; r < inputs->sides.size() && !shortened; ++r) {
    for (std::size_t k = 0U; k < inputs->sides[r].sides.size(); ++k) {
      if (inputs->sides[r].sides[k].scheduleSideCount >= 2U) {
        shortened = std::pair{r, k};
        break;
      }
    }
  }
  ASSERT_TRUE(shortened.has_value());
  const auto [r, k] = *shortened;
  auto sides = inputs->sides;
  --sides[r].sides[k].scheduleSideCount;
  EXPECT_TRUE(sides[r].sides[k].count == inputs->sides[r].sides[k].count);
  const auto result = certify_sphere_seams(inputs->schedules, sides, *supports);
  const auto *failure = std::get_if<SeamReciprocityFailure>(&result);
  ASSERT_NE(nullptr, failure);
  EXPECT_EQ(SeamReciprocityFailureReason::UnderConsumedSide, failure->reason)
      << seam_failure_text(result);
  EXPECT_TRUE(failure->region == std::optional{inputs->sides[r].region});
}

// The audit accepts the assembled complex and refuses a duplicate that an
// omission cancels, which equal origin totals cannot see.
TEST(CertifiedQuadComplexAssembly, OriginAuditRefusesADuplicateThatCancelsAnOmission) {
  const auto inputs = sphere_assembly_inputs();
  const auto &assembly = sphere_assembly();
  ASSERT_TRUE(inputs && assembly);
  const auto *complex = std::get_if<AssembledQuadComplex>(&*assembly);
  ASSERT_NE(nullptr, complex);
  EXPECT_FALSE(
      directional::geometry::audit_assembled_vertex_origins(inputs->supports, *complex));
  const auto total = [](const AssembledQuadComplex &value) {
    std::size_t origins = 0U;
    for (const auto &vertex : value.vertices) origins += vertex.origins.size();
    return origins;
  };
  {
    // Across classes: vertex 1's first origin replaced by vertex 0's.
    ASSERT_GE(complex->vertices.size(), 2U);
    auto tampered = *complex;
    const auto omitted = tampered.vertices[1].origins.front();
    tampered.vertices[1].origins.front() = tampered.vertices[0].origins.front();
    EXPECT_EQ(total(*complex), total(tampered));
    EXPECT_FALSE(omitted == tampered.vertices[0].origins.front());
    const auto failure =
        directional::geometry::audit_assembled_vertex_origins(inputs->supports, tampered);
    ASSERT_TRUE(failure.has_value());
    EXPECT_EQ(QuadComplexAssemblyFailureReason::OriginNotExactlyOnce, failure->reason);
  }
  {
    // Within one class: a seam vertex naming its first origin twice.
    const auto seamVertex =
        std::find_if(complex->vertices.begin(), complex->vertices.end(),
                     [](const auto &vertex) { return vertex.origins.size() >= 2U; });
    ASSERT_NE(complex->vertices.end(), seamVertex);
    auto tampered = *complex;
    auto &origins =
        tampered.vertices[static_cast<std::size_t>(seamVertex - complex->vertices.begin())]
            .origins;
    origins[1] = origins[0];
    EXPECT_EQ(total(*complex), total(tampered));
    const auto failure =
        directional::geometry::audit_assembled_vertex_origins(inputs->supports, tampered);
    ASSERT_TRUE(failure.has_value());
    EXPECT_EQ(QuadComplexAssemblyFailureReason::OriginNotExactlyOnce, failure->reason);
  }
}

// One region's quads reversed, each consistently: the complex stays closed,
// but every edge that region shares runs the same way in both quads.
TEST(CertifiedQuadComplexAssembly, RefusesARegionWithReversedOrientation) {
  const auto inputs = sphere_assembly_inputs();
  ASSERT_TRUE(inputs.has_value());
  ASSERT_TRUE(std::holds_alternative<AssembledQuadComplex>(
      assemble_sphere(*inputs, inputs->supports, inputs->seams)));
  auto supports = inputs->supports;
  for (auto &quad : supports.front().disc.quads) std::reverse(quad.begin(), quad.end());
  EXPECT_FALSE(supports.front().disc.quads == inputs->supports.front().disc.quads);
  const auto result = assemble_sphere(*inputs, supports, inputs->seams);
  const auto *failure = std::get_if<QuadComplexAssemblyFailure>(&result);
  ASSERT_NE(nullptr, failure);
  EXPECT_EQ(QuadComplexAssemblyFailureReason::InconsistentOrientation, failure->reason)
      << assembly_failure_text(result);
}

namespace {

// The fixture with its source face rows reordered: row i of the run is
// original row order[i], where order = rowOrder(face count) is a permutation.
// Each row keeps its vertex order, and the raw field rows move with their
// faces.
template <typename RowOrder>
FixtureRun run_fixture_with_face_row_order(const std::string &name, RowOrder rowOrder) {
  directional::TriMesh source;
  const auto stem = directional::tests::benchmark_fixture_path("milestone-g/" + name);
  if (!directional::readOBJ(stem.string() + ".obj", source)) {
    throw std::runtime_error("Failed to read fixture " + name);
  }
  std::ifstream stream(stem.string() + ".rawfield");
  int degree = 0;
  int faces = 0;
  if (!(stream >> degree >> faces) || degree != 4 || faces != source.F.rows()) {
    throw std::runtime_error("Invalid rawfield for " + name);
  }
  Eigen::MatrixXd raw(faces, 12);
  for (int face = 0; face < faces; ++face) {
    for (int column = 0; column < 12; ++column) stream >> raw(face, column);
  }
  const std::vector<int> order = rowOrder(faces);
  if (static_cast<int>(order.size()) != faces) {
    throw std::runtime_error("Row order does not cover " + name);
  }
  Eigen::MatrixXi permutedFaces(faces, 3);
  Eigen::MatrixXd permutedRaw(faces, 12);
  for (int row = 0; row < faces; ++row) {
    const int original = order[static_cast<std::size_t>(row)];
    permutedFaces.row(row) = source.F.row(original);
    permutedRaw.row(row) = raw.row(original);
  }
  FixtureRun run;
  run.mesh.set_mesh(source.V, permutedFaces);
  run.result = directional::pipeline::remesh_from_raw_cross_field(
      run.mesh.V, run.mesh.F, permutedRaw, surface_cell_options(-1));
  return run;
}

// Row i of the permuted faces is original row n - 1 - ((i + n / 3) mod n):
// the rows reversed, then rotated by a third.
FixtureRun run_fixture_with_permuted_face_rows(const std::string &name) {
  return run_fixture_with_face_row_order(name, [](const int faces) {
    std::vector<int> order(static_cast<std::size_t>(faces));
    for (int row = 0; row < faces; ++row) {
      order[static_cast<std::size_t>(row)] = faces - 1 - (row + faces / 3) % faces;
    }
    return order;
  });
}

// The whole region chain of a run, from its fill fragments to the assembly.
struct RunAssembly {
  std::vector<RegionQuadSupport> supports;
  std::vector<CertifiedSeam> seams;
  AssembledQuadComplex complex;
};

std::variant<RunAssembly, std::string> assemble_run(const FixtureRun &run) {
  const auto &snapshots = run.result.surfaceCellContext.productSnapshots;
  const auto triangulations = triangulate_fill(run, build_fill_fragments(run));
  const auto inputs = fill_inputs_of(run);
  if (!triangulations || !inputs || !snapshots.globalConformityBaseline) return "fill inputs";
  const auto *sides =
      std::get_if<std::vector<directional::geometry::RegionCornerSides>>(&inputs->cornerSides);
  if (sides == nullptr || sides->size() != triangulations->size()) return "corner sides";
  RunAssembly assembly;
  for (std::size_t r = 0U; r < triangulations->size(); ++r) {
    const auto *triangulation = std::get_if<RegionFillTriangulation>(&(*triangulations)[r]);
    if (triangulation == nullptr) return "triangulation " + triangulation_failure_text((*triangulations)[r]);
    const auto map = directional::geometry::map_region_to_unit_square(
        inputs->schedules[r], (*sides)[r], *triangulation, run.mesh.V);
    const auto *square = std::get_if<RegionSquareMap>(&map);
    const auto embedded = region_embedding((*sides)[r]);
    if (square == nullptr || !embedded) return "square map " + square_map_failure_text(map);
    const auto support = directional::geometry::locate_region_quad_vertices(
        *snapshots.globalTopologyPlan, *snapshots.globalConformityBaseline, inputs->schedules[r],
        (*sides)[r], *triangulation, *square, *embedded,
        directional::geometry::SourcePointPublisher(run.mesh.V, run.mesh.F));
    const auto *located = std::get_if<RegionQuadSupport>(&support);
    if (located == nullptr) return "quad support " + quad_support_failure_text(support);
    assembly.supports.push_back(*located);
  }
  const auto certified = directional::geometry::certify_seam_reciprocity(
      *snapshots.globalTopologyPlan, inputs->schedules, *sides, assembly.supports);
  const auto *seams = std::get_if<std::vector<CertifiedSeam>>(&certified);
  if (seams == nullptr) return "seams " + seam_failure_text(certified);
  assembly.seams = *seams;
  const auto assembled = directional::geometry::assemble_certified_quad_complex(
      *snapshots.globalTopologyPlan, inputs->schedules, *sides, assembly.supports,
      assembly.seams);
  const auto *complex = std::get_if<AssembledQuadComplex>(&assembled);
  if (complex == nullptr) return "assembly " + assembly_failure_text(assembled);
  assembly.complex = *complex;
  return assembly;
}

// Identity-free forms of an assembly: sorted exact vertex points, quads as
// point cycles started at their least rotation, and seams as point runs read
// in their lesser direction.
std::vector<ExactSourcePoint> vertex_point_multiset(const AssembledQuadComplex &complex) {
  std::vector<ExactSourcePoint> points;
  for (const auto &vertex : complex.vertices) points.push_back(vertex.point);
  std::sort(points.begin(), points.end());
  return points;
}

std::vector<std::array<ExactSourcePoint, 4>> quad_point_cycles(
    const AssembledQuadComplex &complex) {
  std::vector<std::array<ExactSourcePoint, 4>> cycles;
  for (const auto &quad : complex.quads) {
    std::optional<std::array<ExactSourcePoint, 4>> least;
    for (std::size_t start = 0U; start < 4U; ++start) {
      std::array<ExactSourcePoint, 4> cycle{complex.vertices[quad[start]].point,
                                            complex.vertices[quad[(start + 1U) % 4U]].point,
                                            complex.vertices[quad[(start + 2U) % 4U]].point,
                                            complex.vertices[quad[(start + 3U) % 4U]].point};
      if (!least || cycle < *least) least = cycle;
    }
    cycles.push_back(*least);
  }
  std::sort(cycles.begin(), cycles.end());
  return cycles;
}

std::vector<std::vector<ExactSourcePoint>> seam_point_runs(const RunAssembly &assembly) {
  std::vector<std::vector<ExactSourcePoint>> runs;
  for (const auto &seam : assembly.seams) {
    const auto &occurrence = seam.occurrences[0];
    const auto support =
        std::find_if(assembly.supports.begin(), assembly.supports.end(),
                     [&](const RegionQuadSupport &item) { return item.region == occurrence.region; });
    if (support == assembly.supports.end()) return {};
    const auto &disc = support->disc;
    std::vector<ExactSourcePoint> run;
    for (std::size_t i = 0U; i <= std::stoull(seam.count.to_string()); ++i) {
      run.push_back(support->sourcePoints[disc.boundary[(disc.sideStarts[occurrence.side] +
                                                         occurrence.startIndex + i) %
                                                        disc.boundary.size()]]);
    }
    std::vector<ExactSourcePoint> reversed(run.rbegin(), run.rend());
    runs.push_back(std::min(run, reversed));
  }
  std::sort(runs.begin(), runs.end());
  return runs;
}

std::map<std::size_t, std::size_t> origins_per_vertex(const AssembledQuadComplex &complex) {
  std::map<std::size_t, std::size_t> sizes;
  for (const auto &vertex : complex.vertices) ++sizes[vertex.origins.size()];
  return sizes;
}

} // namespace

// The sphere with its source face rows permuted assembles into the same
// complex up to canonical identity, with no tolerance.
TEST(CertifiedQuadComplexAssembly, SourceFaceRowPermutationLeavesTheComplexUnchanged) {
  const auto original = assemble_run(prescribed_sphere_run());
  const auto *expected = std::get_if<RunAssembly>(&original);
  ASSERT_NE(nullptr, expected) << std::get<std::string>(original);
  const FixtureRun permuted = run_fixture_with_permuted_face_rows("sphere_prescribed");
  const auto &sourceFaces = prescribed_sphere_run().mesh.F;
  ASSERT_EQ(sourceFaces.rows(), permuted.mesh.F.rows());
  ASSERT_TRUE(permuted.mesh.V == prescribed_sphere_run().mesh.V);
  Eigen::Index moved = 0;
  for (Eigen::Index row = 0; row < sourceFaces.rows(); ++row) {
    moved += permuted.mesh.F.row(row) == sourceFaces.row(row) ? 0 : 1;
  }
  EXPECT_GT(moved, sourceFaces.rows() / 2) << "the permutation moves most rows";
  const auto reordered = assemble_run(permuted);
  const auto *actual = std::get_if<RunAssembly>(&reordered);
  ASSERT_NE(nullptr, actual) << std::get<std::string>(reordered);
  EXPECT_TRUE(vertex_point_multiset(expected->complex) == vertex_point_multiset(actual->complex))
      << "vertex points";
  EXPECT_TRUE(quad_point_cycles(expected->complex) == quad_point_cycles(actual->complex))
      << "quad cycles";
  const auto expectedSeams = seam_point_runs(*expected);
  EXPECT_EQ(expected->seams.size(), expectedSeams.size());
  EXPECT_TRUE(expectedSeams == seam_point_runs(*actual)) << "seam classes";
  const auto before = census_of(expected->complex);
  const auto after = census_of(actual->complex);
  EXPECT_EQ(before.vertices, after.vertices);
  EXPECT_EQ(before.edges, after.edges);
  EXPECT_EQ(before.faces, after.faces);
  EXPECT_EQ(before.valences, after.valences);
  EXPECT_EQ(before.components, after.components);
  EXPECT_EQ(origins_per_vertex(expected->complex), origins_per_vertex(actual->complex));
}

namespace {

using directional::geometry::QuadAssemblyResources;
using directional::geometry::ResourceAdmissionFailure;
using directional::geometry::ResourceAdmissionResult;

std::optional<ResourceAdmissionFailure> admission_failure_of(const ResourceAdmissionResult &result) {
  const auto *failure = std::get_if<ResourceAdmissionFailure>(&result);
  return failure != nullptr ? std::optional{*failure} : std::nullopt;
}

// `budget` with its first non-zero count lowered by one.
QuadAssemblyResources one_short(QuadAssemblyResources budget) {
  for (std::size_t *count :
       {&budget.vertices, &budget.quads, &budget.triangles, &budget.exactNumbers}) {
    if (*count != 0U) {
      --*count;
      break;
    }
  }
  return budget;
}

std::array<std::size_t, 4> side_counts_of(const directional::geometry::RegionCornerSides &sides) {
  std::array<std::size_t, 4> counts{};
  for (std::size_t k = 0U; k < 4U; ++k) counts[k] = std::stoull(sides.sides[k].count.to_string());
  return counts;
}

} // namespace

// The disc demand is the construction's exact size, for the sphere's regions
// and for both families elsewhere.
// The support of the first sphere region holds, at once, three barycentric
// coordinates per source point and, per triangle image, its area and its
// three corners' three source weights; its image box refers to map positions
// and holds no exact number. The support demand is that count, a budget of
// exactly that many exact numbers locates the region, and one fewer is
// refused before location.
TEST(QuadAssemblyResourceAdmission, SupportDemandIsTheExactNumbersTheSupportHolds) {
  const auto location = first_region_location();
  ASSERT_TRUE(location.has_value());
  const auto &schedule = location->inputs.schedules.front();
  const auto &triangulation = location->inputs.triangulations.front();
  const std::size_t sourcePoints = location->embedded.disc.vertexCount;
  const std::size_t images = triangulation.triangles.size();
  const std::size_t held = 3U * sourcePoints + (1U + 3U * 3U) * images;
  EXPECT_EQ(5096U, held);
  const auto demand = std::get<QuadAssemblyResources>(
      directional::geometry::region_quad_support_resources(
          sourcePoints, location->embedded.disc.quads.size(), images));
  EXPECT_EQ(held, demand.exactNumbers);

  const auto &snapshots = prescribed_sphere_run().result.surfaceCellContext.productSnapshots;
  const auto locate = [&](const QuadAssemblyResources &budget) {
    return directional::geometry::locate_region_quad_vertices(
        *snapshots.globalTopologyPlan, *snapshots.globalConformityBaseline, schedule,
        location->inputs.sides.front(), triangulation, location->map, location->embedded,
        sphere_source_publisher(), directional::geometry::kRegionQuadSupportWorkLimit, budget);
  };
  QuadAssemblyResources exact = demand;
  exact.exactNumbers = held;
  const auto at = locate(exact);
  ASSERT_TRUE(std::holds_alternative<RegionQuadSupport>(at)) << quad_support_failure_text(at);
  EXPECT_TRUE(at == locate_first_region(*location, schedule, triangulation));
  QuadAssemblyResources fewer = exact;
  --fewer.exactNumbers;
  const auto below = locate(fewer);
  const auto *failure = std::get_if<QuadVertexSupportFailure>(&below);
  ASSERT_NE(nullptr, failure);
  EXPECT_EQ(QuadVertexSupportFailureReason::ResourceBudgetExceeded, failure->reason);
}

TEST(QuadAssemblyResourceAdmission, DiscDemandIsTheConstructionsExactSize) {
  const auto inputs = sphere_region_inputs();
  ASSERT_TRUE(inputs.has_value());
  std::vector<std::array<std::size_t, 4>> cases{
      {3U, 3U, 3U, 3U}, {2U, 5U, 2U, 5U}, {4U, 4U, 6U, 6U}, {30U, 35U, 35U, 32U},
      {31U, 35U, 35U, 31U}, {32U, 30U, 35U, 35U}};
  for (const auto &sides : inputs->sides) cases.push_back(side_counts_of(sides));
  for (const auto &counts : cases) {
    const auto embedded = directional::geometry::embed_four_sided_disc_in_unit_square(counts);
    const auto *disc = std::get_if<directional::geometry::EmbeddedFourSidedDisc>(&embedded);
    ASSERT_NE(nullptr, disc) << counts[0] << ',' << counts[1] << ',' << counts[2] << ','
                             << counts[3];
    const auto demand = directional::geometry::four_sided_disc_resources(counts, true);
    const auto *need = std::get_if<QuadAssemblyResources>(&demand);
    ASSERT_NE(nullptr, need);
    EXPECT_EQ(disc->disc.vertexCount, need->vertices);
    EXPECT_EQ(disc->disc.quads.size(), need->quads);
    EXPECT_EQ(2U * disc->positions.size(), need->exactNumbers);
    const auto plain = directional::geometry::four_sided_disc_resources(counts, false);
    ASSERT_TRUE(std::holds_alternative<QuadAssemblyResources>(plain));
    EXPECT_EQ(0U, std::get<QuadAssemblyResources>(plain).exactNumbers);
  }
}

// The EInt constructor and the size conversion are exact above the width of
// signed and unsigned long, which is 32 bits on LLP64 (Windows). A cast through
// either type would turn 2^32 + 5 into 5 and 2^62 into 0.
TEST(EIntExactConversion, RoundTripsAboveTheWidthOfLong) {
  const std::array<long long, 11> values{
      0LL,          1LL,          -1LL,         1LL << 31,
      -(1LL << 31) - 1, 1LL << 32, (1LL << 32) + 5, 1LL << 62,
      -(1LL << 62), std::numeric_limits<long long>::max(),
      std::numeric_limits<long long>::min()};
  for (const long long value : values) {
    EXPECT_EQ(value, EInt(value).convert()) << value;
    if (value < 0) {
      EXPECT_FALSE(EInt(value).to_size().has_value()) << value;
    } else {
      EXPECT_EQ(std::optional{static_cast<std::size_t>(value)}, EInt(value).to_size()) << value;
    }
  }
  const std::size_t maximum = std::numeric_limits<std::size_t>::max();
  EXPECT_EQ(std::optional{maximum},
            EInt(mpz_class(std::to_string(maximum))).to_size());
  EXPECT_FALSE(EInt(mpz_class(mpz_class(std::to_string(maximum)) + 1)).to_size().has_value());
}

// Side counts near the size_t cap overflow the size product; the admission
// refuses them by arithmetic alone, before any stage runs or allocates.
TEST(QuadAssemblyResourceAdmission, RefusesAnOverflowingSizeProductBeforeAllocating) {
  constexpr std::size_t maximum = std::numeric_limits<std::size_t>::max();
  {
    // The size product alone overflows: four equal sides k = 2^(digits / 2),
    // whose boundary 4k (and the embedding's 2 (2k + 1) = 4k + 2) is
    // representable, positive and even, while the grid's k * k is not. Only
    // the product guard can refuse this: a wrapped k * k is 0 (mod 2^digits),
    // after which every later count (2k + 1 vertices, 4k + 2 exact numbers)
    // fits and the demand would be returned.
    const std::size_t k = std::size_t{1} << (std::numeric_limits<std::size_t>::digits / 2);
    ASSERT_GT(k, 0U);
    ASSERT_LE(k, (maximum - 2U) / 4U) << "4k + 2 must be representable";
    ASSERT_EQ(0U, (4U * k) % 2U);
    ASSERT_GT(k, maximum / k) << "k * k must not be representable";
    EXPECT_EQ(std::optional{ResourceAdmissionFailure::CountOverflow},
              admission_failure_of(directional::geometry::four_sided_disc_resources(
                  {k, k, k, k}, true)));
  }
  // Four sides of maximum / 4 + 1: their boundary sum overflows before any
  // product is formed, so this case is refused by the checked addition.
  const std::size_t quarterPastCap = maximum / 4U + 1U;
  ASSERT_GT(quarterPastCap, maximum - 3U * quarterPastCap) << "the four-side sum must overflow";
  EXPECT_EQ(std::optional{ResourceAdmissionFailure::CountOverflow},
            admission_failure_of(directional::geometry::four_sided_disc_resources(
                {quarterPastCap, quarterPastCap, quarterPastCap, quarterPastCap}, true)));
  const auto inputs = sphere_region_inputs();
  ASSERT_TRUE(inputs.has_value());
  ASSERT_TRUE(std::holds_alternative<QuadAssemblyResources>(
      directional::geometry::admit_region_quad_assembly(inputs->sides, inputs->triangulations)));
  ASSERT_LE(quarterPastCap,
            static_cast<std::size_t>(std::numeric_limits<long long>::max()));
  {
    // The same overflowing boundary through the aggregate admission, by
    // arithmetic alone: no stage runs and nothing is allocated. (Where
    // unsigned long is narrower than std::size_t the count conversion
    // refuses it first, with the same reason.)
    auto sides = inputs->sides;
    for (auto &side : sides.front().sides) {
      side.count = EInt(static_cast<long long>(quarterPastCap));
    }
    EXPECT_EQ(std::optional{ResourceAdmissionFailure::CountOverflow},
              admission_failure_of(directional::geometry::admit_region_quad_assembly(
                  sides, inputs->triangulations)));
  }
  {
    // A count that does not fit in std::size_t at all: refused when it is
    // converted, before any demand is computed.
    auto sides = inputs->sides;
    sides.front().sides.front().count = EInt(static_cast<long long>(quarterPastCap)) *
                                        EInt(static_cast<long long>(quarterPastCap));
    EXPECT_EQ(std::optional{ResourceAdmissionFailure::CountOverflow},
              admission_failure_of(directional::geometry::admit_region_quad_assembly(
                  sides, inputs->triangulations)));
  }
}

// The sphere's aggregate demand is admitted at exactly its own size and
// refused one count below it; each stage's entry refuses its own demand one
// below and builds the accepted output at it.
TEST(QuadAssemblyResourceAdmission, RefusesOverBudgetAggregatesAndStages) {
  const auto inputs = sphere_region_inputs();
  const auto &maps = sphere_square_maps();
  const auto supports = sphere_support_list();
  ASSERT_TRUE(inputs && maps && supports);
  const auto aggregate =
      directional::geometry::admit_region_quad_assembly(inputs->sides, inputs->triangulations);
  const auto *demand = std::get_if<QuadAssemblyResources>(&aggregate);
  ASSERT_NE(nullptr, demand);
  EXPECT_TRUE(directional::geometry::admit_region_quad_assembly(
                  inputs->sides, inputs->triangulations, *demand) == aggregate);
  for (const auto lower : {&QuadAssemblyResources::vertices, &QuadAssemblyResources::quads,
                           &QuadAssemblyResources::triangles,
                           &QuadAssemblyResources::exactNumbers}) {
    auto budget = *demand;
    ASSERT_GT(budget.*lower, 0U);
    --(budget.*lower);
    EXPECT_EQ(std::optional{ResourceAdmissionFailure::BudgetExceeded},
              admission_failure_of(directional::geometry::admit_region_quad_assembly(
                  inputs->sides, inputs->triangulations, budget)));
  }

  // A disc at the side cap is refused by the default budget before it is
  // built.
  const std::size_t cap = directional::geometry::kFourSidedDiscMaxSideCount;
  const auto atCap = directional::geometry::quadrangulate_four_sided_disc({cap, cap, cap, cap});
  const auto *capFailure =
      std::get_if<directional::geometry::FourSidedDiscQuadrangulationFailure>(&atCap);
  ASSERT_NE(nullptr, capFailure);
  EXPECT_TRUE(*capFailure ==
              directional::geometry::FourSidedDiscQuadrangulationFailure::ResourceBudgetExceeded);

  // Region 0's stages, each at its own demand and one below it.
  const auto &triangulation = inputs->triangulations.front();
  const auto counts = side_counts_of(inputs->sides.front());
  const auto discDemand = std::get<QuadAssemblyResources>(
      directional::geometry::four_sided_disc_resources(counts, true));
  const auto embedded = directional::geometry::embed_four_sided_disc_in_unit_square(counts, discDemand);
  ASSERT_TRUE(std::holds_alternative<directional::geometry::EmbeddedFourSidedDisc>(embedded));
  EXPECT_TRUE(
      std::get<directional::geometry::FourSidedDiscQuadrangulationFailure>(
          directional::geometry::embed_four_sided_disc_in_unit_square(counts,
                                                                      one_short(discDemand))) ==
      directional::geometry::FourSidedDiscQuadrangulationFailure::ResourceBudgetExceeded);

  const auto mapDemand = std::get<QuadAssemblyResources>(
      directional::geometry::region_square_map_resources(triangulation.vertices.size(),
                                                         triangulation.boundary.size(),
                                                         triangulation.triangles.size()));
  const auto mapAt = directional::geometry::map_region_to_unit_square(
      inputs->schedules.front(), inputs->sides.front(), triangulation,
      prescribed_sphere_run().mesh.V, directional::geometry::kRegionSquareMapWorkLimit, mapDemand);
  EXPECT_TRUE(mapAt == maps->front());
  const auto mapBelow = directional::geometry::map_region_to_unit_square(
      inputs->schedules.front(), inputs->sides.front(), triangulation,
      prescribed_sphere_run().mesh.V, directional::geometry::kRegionSquareMapWorkLimit,
      one_short(mapDemand));
  const auto *mapFailure = std::get_if<RegionSquareMapFailure>(&mapBelow);
  ASSERT_NE(nullptr, mapFailure);
  EXPECT_EQ(RegionSquareMapFailureReason::ResourceBudgetExceeded, mapFailure->reason);

  const auto *map = std::get_if<RegionSquareMap>(&maps->front());
  ASSERT_NE(nullptr, map);
  const auto &disc = std::get<directional::geometry::EmbeddedFourSidedDisc>(embedded);
  const auto supportDemand = std::get<QuadAssemblyResources>(
      directional::geometry::region_quad_support_resources(
          disc.disc.vertexCount, disc.disc.quads.size(), triangulation.triangles.size()));
  const auto &snapshots = prescribed_sphere_run().result.surfaceCellContext.productSnapshots;
  const auto locate = [&](const QuadAssemblyResources &budget) {
    return directional::geometry::locate_region_quad_vertices(
        *snapshots.globalTopologyPlan, *snapshots.globalConformityBaseline,
        inputs->schedules.front(), inputs->sides.front(), triangulation, *map, disc,
        sphere_source_publisher(), directional::geometry::kRegionQuadSupportWorkLimit, budget);
  };
  const auto supportAt = locate(supportDemand);
  ASSERT_TRUE(std::holds_alternative<RegionQuadSupport>(supportAt));
  EXPECT_TRUE(std::get<RegionQuadSupport>(supportAt) == supports->front());
  const auto supportBelow = locate(one_short(supportDemand));
  const auto *supportFailure = std::get_if<QuadVertexSupportFailure>(&supportBelow);
  ASSERT_NE(nullptr, supportFailure);
  EXPECT_EQ(QuadVertexSupportFailureReason::ResourceBudgetExceeded, supportFailure->reason);

  const auto assemblyInputs = sphere_assembly_inputs();
  ASSERT_TRUE(assemblyInputs.has_value());
  std::size_t localVertices = 0U;
  std::size_t quads = 0U;
  for (const auto &support : assemblyInputs->supports) {
    localVertices += support.disc.vertexCount;
    quads += support.disc.quads.size();
  }
  const auto assemblyDemand = std::get<QuadAssemblyResources>(
      directional::geometry::quad_complex_assembly_resources(localVertices, quads));
  const auto assemble = [&](const QuadAssemblyResources &budget) {
    return directional::geometry::assemble_certified_quad_complex(
        *snapshots.globalTopologyPlan, assemblyInputs->regions.schedules,
        assemblyInputs->regions.sides, assemblyInputs->supports, assemblyInputs->seams,
        directional::geometry::kQuadComplexAssemblyWorkLimit, budget);
  };
  ASSERT_TRUE(sphere_assembly().has_value());
  EXPECT_TRUE(assemble(assemblyDemand) == *sphere_assembly());
  const auto assemblyBelow = assemble(one_short(assemblyDemand));
  const auto *assemblyFailure = std::get_if<QuadComplexAssemblyFailure>(&assemblyBelow);
  ASSERT_NE(nullptr, assemblyFailure);
  EXPECT_EQ(QuadComplexAssemblyFailureReason::ResourceBudgetExceeded, assemblyFailure->reason);
}

// The assembly's charged steps, counted here from its inputs: one per walk
// side of every logical side, two per span occurrence (its end nodes), one
// per seam interior ordinal, one per local vertex and four per quad. The exact
// count assembles; one less, or a limit inside the quad pass, runs out there.
TEST(CertifiedQuadComplexAssembly, ExhaustsItsWorkLimitPartWayThroughAssembly) {
  const auto inputs = sphere_assembly_inputs();
  ASSERT_TRUE(inputs.has_value());
  std::size_t walkSides = 0U;
  std::size_t occurrences = 0U;
  for (std::size_t r = 0U; r < inputs->regions.sides.size(); ++r) {
    const auto &schedule = inputs->regions.schedules[r];
    for (const auto &side : inputs->regions.sides[r].sides) {
      std::set<std::size_t> incidences;
      for (std::size_t t = 0U; t < side.scheduleSideCount; ++t) {
        incidences.insert(schedule.sides[(side.firstScheduleSide + t) % schedule.sides.size()]
                              .incidence.canonicalBoundaryOccurrenceOrdinal);
      }
      walkSides += side.scheduleSideCount;
      occurrences += incidences.size();
    }
  }
  std::size_t seamInterior = 0U;
  for (const auto &seam : inputs->seams) seamInterior += std::stoull(seam.count.to_string()) - 1U;
  std::size_t localVertices = 0U;
  std::size_t quads = 0U;
  for (const auto &support : inputs->supports) {
    localVertices += support.disc.vertexCount;
    quads += support.disc.quads.size();
  }
  const std::size_t beforeQuads = walkSides + 2U * occurrences + seamInterior + localVertices;
  const std::size_t steps = beforeQuads + 4U * quads;
  const auto &plan =
      *prescribed_sphere_run().result.surfaceCellContext.productSnapshots.globalTopologyPlan;
  const auto assemble = [&](const std::size_t workLimit) {
    return directional::geometry::assemble_certified_quad_complex(
        plan, inputs->regions.schedules, inputs->regions.sides, inputs->supports, inputs->seams,
        workLimit);
  };
  const auto reason_of = [](const QuadComplexAssemblyResult &result)
      -> std::optional<QuadComplexAssemblyFailureReason> {
    const auto *failure = std::get_if<QuadComplexAssemblyFailure>(&result);
    return failure != nullptr ? std::optional{failure->reason} : std::nullopt;
  };
  ASSERT_TRUE(sphere_assembly().has_value());
  ASSERT_TRUE(std::holds_alternative<AssembledQuadComplex>(*sphere_assembly()));
  EXPECT_TRUE(assemble(steps) == *sphere_assembly());
  EXPECT_EQ(std::optional{QuadComplexAssemblyFailureReason::WorkLimitExceeded},
            reason_of(assemble(steps - 1U)));
  EXPECT_EQ(std::optional{QuadComplexAssemblyFailureReason::WorkLimitExceeded},
            reason_of(assemble(beforeQuads + 2U * quads)));
}

namespace {

std::size_t exact_rationals_in(const ExactSourcePoint &point) {
  if (std::holds_alternative<directional::authority::ExactSourceEdgePoint>(point)) return 1U;
  if (std::holds_alternative<directional::authority::ExactSourceFacePoint>(point)) return 3U;
  return 0U;
}

std::size_t sphere_source_face_count() {
  return static_cast<std::size_t>(prescribed_sphere_run().mesh.F.rows());
}

const directional::geometry::GlobalTopologyPlan &sphere_plan() {
  return *prescribed_sphere_run().result.surfaceCellContext.productSnapshots.globalTopologyPlan;
}

const directional::geometry::GlobalConformityBaselinePlan &sphere_baseline() {
  return *prescribed_sphere_run().result.surfaceCellContext.productSnapshots
              .globalConformityBaseline;
}

ResourceAdmissionResult sphere_triangulation_admission(
    const SphereRegionInputs &inputs, const std::vector<RegionFillDomain> &domains,
    const std::vector<directional::geometry::RegionBoundarySchedule> &schedules,
    const QuadAssemblyResources &budget = directional::geometry::kQuadAssemblyResourceBudget) {
  return directional::geometry::admit_region_triangulation(sphere_plan(), sphere_baseline(),
                                                           schedules, inputs.sides, domains,
                                                           budget);
}

} // namespace

// Each stage's demand is at least what that stage's outputs hold on the
// sphere. Fragments, read before they are built: their ring vertices as
// vertex records, the source faces as triangle records, and each ring
// vertex's point and barycentric rationals. Triangulation, read from the
// built fragments: fill vertices, boundary vertices and their breakpoint ids
// as vertex records, fill triangles, and fill vertex point rationals. One
// receipt line per region and one per stage with demand / actual.
TEST(QuadAssemblyResourceAdmission, FillDemandBoundsTheBuiltSphereFill) {
  const auto inputs = sphere_region_inputs();
  ASSERT_TRUE(inputs.has_value());
  const auto *domains = std::get_if<std::vector<RegionFillDomain>>(&sphere_fill_fragments());
  ASSERT_NE(nullptr, domains);
  ASSERT_EQ(domains->size(), inputs->triangulations.size());
  const auto fragmentShape =
      directional::geometry::region_fragment_shape(sphere_source_face_count(), sphere_plan());
  const auto *shape = std::get_if<directional::geometry::RegionFragmentShape>(&fragmentShape);
  ASSERT_NE(nullptr, shape);
  const auto fragmentResult = directional::geometry::region_fragment_resources(*shape);
  const auto *fragmentDemand = std::get_if<QuadAssemblyResources>(&fragmentResult);
  ASSERT_NE(nullptr, fragmentDemand);
  const auto triangulationResult =
      sphere_triangulation_admission(*inputs, *domains, inputs->schedules);
  const auto *triangulationDemand = std::get_if<QuadAssemblyResources>(&triangulationResult);
  ASSERT_NE(nullptr, triangulationDemand);

  std::size_t ringVertices = 0U;
  std::size_t ringRationals = 0U;
  std::size_t fillVertexRecords = 0U;
  std::size_t fillTriangles = 0U;
  std::size_t fillRationals = 0U;
  for (std::size_t r = 0U; r < domains->size(); ++r) {
    std::size_t regionRing = 0U;
    for (const auto &fragment : (*domains)[r].fragments) {
      regionRing += fragment.ring.size();
      for (const auto &vertex : fragment.ring) ringRationals += exact_rationals_in(vertex.point) + 3U;
    }
    ringVertices += regionRing;
    const auto &triangulation = inputs->triangulations[r];
    std::size_t breakpointIds = 0U;
    for (const auto &vertex : triangulation.boundary) breakpointIds += vertex.breakpoints.size();
    for (const auto &point : triangulation.vertices) fillRationals += exact_rationals_in(point);
    fillVertexRecords +=
        triangulation.vertices.size() + triangulation.boundary.size() + breakpointIds;
    fillTriangles += triangulation.triangles.size();
    std::cout << "SphereFillAdmission region=" << triangulation.region.index()
              << " ringVertices=" << regionRing
              << " fillVertices=" << triangulation.vertices.size()
              << " fillTriangles=" << triangulation.triangles.size()
              << " boundary=" << triangulation.boundary.size()
              << " breakpointIds=" << breakpointIds << '\n';
  }
  const auto ratio = [](const std::size_t demand, const std::size_t actual) {
    return actual == 0U ? 0.0 : static_cast<double>(demand) / static_cast<double>(actual);
  };
  std::cout << "SphereFragmentAdmission demand vertices=" << fragmentDemand->vertices
            << " triangles=" << fragmentDemand->triangles
            << " exactNumbers=" << fragmentDemand->exactNumbers << " actual vertices="
            << ringVertices << " triangles=" << sphere_source_face_count()
            << " exactNumbers=" << ringRationals
            << " ratio vertices=" << ratio(fragmentDemand->vertices, ringVertices)
            << " triangles=" << ratio(fragmentDemand->triangles, sphere_source_face_count())
            << " exactNumbers=" << ratio(fragmentDemand->exactNumbers, ringRationals)
            << " shape sourceFaces=" << shape->sourceFaces << " pathPieces=" << shape->pathPieces
            << " largestFacePieces=" << shape->largestFacePieces
            << " largestEdgePoints=" << shape->largestEdgePoints << '\n';
  std::cout << "SphereTriangulationAdmission demand vertices=" << triangulationDemand->vertices
            << " triangles=" << triangulationDemand->triangles
            << " exactNumbers=" << triangulationDemand->exactNumbers
            << " actual vertices=" << fillVertexRecords << " triangles=" << fillTriangles
            << " exactNumbers=" << fillRationals
            << " ratio vertices=" << ratio(triangulationDemand->vertices, fillVertexRecords)
            << " triangles=" << ratio(triangulationDemand->triangles, fillTriangles)
            << " exactNumbers=" << ratio(triangulationDemand->exactNumbers, fillRationals) << '\n';
  EXPECT_GE(fragmentDemand->vertices, ringVertices);
  EXPECT_GE(fragmentDemand->triangles, sphere_source_face_count());
  EXPECT_GE(fragmentDemand->exactNumbers, ringRationals);
  EXPECT_GE(triangulationDemand->vertices, fillVertexRecords);
  EXPECT_GE(triangulationDemand->triangles, fillTriangles);
  EXPECT_GE(triangulationDemand->exactNumbers, fillRationals);
  // The slack target: every printed demand / actual ratio is at most 10, in
  // exact integers (demand <= 10 * actual) with a non-zero actual.
  const auto within_slack = [](const std::size_t demand, const std::size_t actual) {
    return actual != 0U && actual <= std::numeric_limits<std::size_t>::max() / 10U &&
           demand <= 10U * actual;
  };
  EXPECT_TRUE(within_slack(fragmentDemand->vertices, ringVertices))
      << fragmentDemand->vertices << " vs " << ringVertices;
  EXPECT_TRUE(within_slack(fragmentDemand->triangles, sphere_source_face_count()))
      << fragmentDemand->triangles << " vs " << sphere_source_face_count();
  EXPECT_TRUE(within_slack(fragmentDemand->exactNumbers, ringRationals))
      << fragmentDemand->exactNumbers << " vs " << ringRationals;
  EXPECT_TRUE(within_slack(triangulationDemand->vertices, fillVertexRecords))
      << triangulationDemand->vertices << " vs " << fillVertexRecords;
  EXPECT_TRUE(within_slack(triangulationDemand->triangles, fillTriangles))
      << triangulationDemand->triangles << " vs " << fillTriangles;
  EXPECT_TRUE(within_slack(triangulationDemand->exactNumbers, fillRationals))
      << triangulationDemand->exactNumbers << " vs " << fillRationals;
}

// Typed refusals by arithmetic alone. The fragment stage: one below its
// demand in each count, and an overflowing shape. The triangulation stage:
// schedules that are not one per plan region refuse as mismatched.
TEST(QuadAssemblyResourceAdmission, RefusesFillDemandOverBudgetOverflowingOrMismatched) {
  const auto inputs = sphere_region_inputs();
  const auto *domains = std::get_if<std::vector<RegionFillDomain>>(&sphere_fill_fragments());
  ASSERT_TRUE(inputs.has_value() && domains != nullptr);
  const auto admitFragments = [&](const QuadAssemblyResources &budget) {
    return directional::geometry::admit_region_fragments(sphere_source_face_count(),
                                                         sphere_plan(), budget);
  };
  const auto admitted = admitFragments(directional::geometry::kQuadAssemblyResourceBudget);
  const auto *demand = std::get_if<QuadAssemblyResources>(&admitted);
  ASSERT_NE(nullptr, demand);
  EXPECT_TRUE(admitFragments(*demand) == admitted);
  for (const auto lower : {&QuadAssemblyResources::vertices, &QuadAssemblyResources::triangles,
                           &QuadAssemblyResources::exactNumbers}) {
    auto budget = *demand;
    ASSERT_GT(budget.*lower, 0U);
    --(budget.*lower);
    EXPECT_EQ(std::optional{ResourceAdmissionFailure::BudgetExceeded},
              admission_failure_of(admitFragments(budget)));
  }
  EXPECT_EQ(0U, demand->quads) << "the fragment stage holds no quads";
  {
    // A shape whose path pieces fill std::size_t: 5P overflows.
    auto shape = std::get<directional::geometry::RegionFragmentShape>(
        directional::geometry::region_fragment_shape(sphere_source_face_count(), sphere_plan()));
    shape.pathPieces = std::numeric_limits<std::size_t>::max() / 4U;
    EXPECT_EQ(std::optional{ResourceAdmissionFailure::CountOverflow},
              admission_failure_of(directional::geometry::region_fragment_resources(shape)));
  }
  {
    auto schedules = inputs->schedules;
    schedules.pop_back();
    EXPECT_EQ(std::optional{ResourceAdmissionFailure::InputMismatch},
              admission_failure_of(sphere_triangulation_admission(*inputs, *domains, schedules)));
  }
  {
    auto schedules = inputs->schedules;
    std::swap(schedules.front(), schedules.back());
    EXPECT_EQ(std::optional{ResourceAdmissionFailure::InputMismatch},
              admission_failure_of(sphere_triangulation_admission(*inputs, *domains, schedules)));
  }
}

// The triangulation stage's typed refusals: one below its demand in each
// count, an overflowing shape, and domains that are not one per plan region.
TEST(QuadAssemblyResourceAdmission, RefusesTriangulationDemandOverBudgetOverflowingOrMismatched) {
  const auto inputs = sphere_region_inputs();
  const auto *domains = std::get_if<std::vector<RegionFillDomain>>(&sphere_fill_fragments());
  ASSERT_TRUE(inputs.has_value() && domains != nullptr);
  const auto admitted = sphere_triangulation_admission(*inputs, *domains, inputs->schedules);
  const auto *demand = std::get_if<QuadAssemblyResources>(&admitted);
  ASSERT_NE(nullptr, demand);
  EXPECT_TRUE(sphere_triangulation_admission(*inputs, *domains, inputs->schedules, *demand) ==
              admitted);
  for (const auto lower : {&QuadAssemblyResources::vertices, &QuadAssemblyResources::triangles,
                           &QuadAssemblyResources::exactNumbers}) {
    auto budget = *demand;
    ASSERT_GT(budget.*lower, 0U);
    --(budget.*lower);
    EXPECT_EQ(std::optional{ResourceAdmissionFailure::BudgetExceeded},
              admission_failure_of(
                  sphere_triangulation_admission(*inputs, *domains, inputs->schedules, budget)));
  }
  EXPECT_EQ(0U, demand->quads) << "the triangulation stage holds no quads";
  {
    // One region whose breakpoints fill std::size_t: 3 T0 overflows.
    const auto shapes = directional::geometry::region_triangulation_shapes(
        sphere_plan(), sphere_baseline(), inputs->schedules, inputs->sides, *domains);
    ASSERT_TRUE(std::holds_alternative<std::vector<directional::geometry::RegionTriangulationShape>>(
        shapes));
    auto overflowing = std::get<std::vector<directional::geometry::RegionTriangulationShape>>(shapes);
    ASSERT_FALSE(overflowing.empty());
    overflowing.front().breakpoints = std::numeric_limits<std::size_t>::max() / 2U;
    EXPECT_EQ(std::optional{ResourceAdmissionFailure::CountOverflow},
              admission_failure_of(
                  directional::geometry::region_triangulation_resources(overflowing)));
  }
  {
    auto fewer = *domains;
    fewer.pop_back();
    EXPECT_EQ(std::optional{ResourceAdmissionFailure::InputMismatch},
              admission_failure_of(sphere_triangulation_admission(*inputs, fewer, inputs->schedules)));
  }
  {
    auto swapped = *domains;
    std::swap(swapped.front(), swapped.back());
    EXPECT_EQ(std::optional{ResourceAdmissionFailure::InputMismatch},
              admission_failure_of(
                  sphere_triangulation_admission(*inputs, swapped, inputs->schedules)));
  }
}

// Under the default budget the fragment, triangulation and aggregate stages
// each admit, and so does their sum against the one budget.
TEST(QuadAssemblyResourceAdmission, SphereFillAndAggregateAdmitUnderTheDefaultBudget) {
  const auto inputs = sphere_region_inputs();
  const auto *domains = std::get_if<std::vector<RegionFillDomain>>(&sphere_fill_fragments());
  ASSERT_TRUE(inputs.has_value() && domains != nullptr);
  const auto fragments =
      directional::geometry::admit_region_fragments(sphere_source_face_count(), sphere_plan());
  const auto triangulation = sphere_triangulation_admission(*inputs, *domains, inputs->schedules);
  const auto aggregate =
      directional::geometry::admit_region_quad_assembly(inputs->sides, inputs->triangulations);
  EXPECT_TRUE(std::holds_alternative<QuadAssemblyResources>(fragments));
  EXPECT_TRUE(std::holds_alternative<QuadAssemblyResources>(triangulation));
  EXPECT_TRUE(std::holds_alternative<QuadAssemblyResources>(aggregate));
  EXPECT_FALSE(directional::geometry::admit_resources(
                   directional::geometry::add_resources(
                       directional::geometry::add_resources(fragments, triangulation), aggregate),
                   directional::geometry::kQuadAssemblyResourceBudget)
                   .has_value());
}

namespace {

using directional::validation::MeshValidationFailureCode;
using directional::validation::MeshValidator;

// How many SelfIntersectingFace issues the validator reports against `face`
// of a small mesh. The mesh is passed through the validator's public entry,
// so the verdict is its own quad_self_intersects / triangles_intersect3 at its
// own tolerance; copying the face's coordinates bit for bit into a compact
// vertex matrix leaves every predicate input unchanged.
std::size_t self_intersection_issues(const Eigen::MatrixXd &vertices,
                                     const Eigen::MatrixXi &faces, const int face) {
  const auto result = MeshValidator::validate_surface_mesh(vertices, faces);
  std::size_t count = 0U;
  for (const auto &issue : result.issues) {
    if (issue.code == MeshValidationFailureCode::SelfIntersectingFace && issue.face == face) {
      ++count;
    }
  }
  return count;
}

// Whether every triangle of the face's fan from its first corner (the fan the
// validator's pair test uses) is well conditioned: twice its area at least
// 1/1000 of its longest edge squared.
bool fan_is_well_conditioned(const Eigen::MatrixXd &vertices, const std::vector<int> &quad) {
  for (std::size_t i = 1U; i + 1U < quad.size(); ++i) {
    const Eigen::Vector3d a = vertices.row(quad[0]).transpose();
    const Eigen::Vector3d b = vertices.row(quad[i]).transpose();
    const Eigen::Vector3d c = vertices.row(quad[i + 1U]).transpose();
    const double longest = std::max({(b - a).norm(), (c - a).norm(), (c - b).norm()});
    if (!((b - a).cross(c - a).norm() >= 1.0e-3 * longest * longest)) return false;
  }
  return true;
}

} // namespace

// Every face of the assembled sphere tested by the validator's own predicates:
// each quad for self-intersection, every pair of faces sharing no vertex for
// a triangle intersection (no early return), and each quad's vector area
// against the receipt's interpolated source normal. Every hit is printed with
// the regions its corners come from. Nothing is asserted about quality; the
// census must contain every face the whole-mesh validator reports.
//
// Pair pruning is conservative. A pair the validator flags has a point P that
// its computed t keeps within the first face's box widened by tol * D_A, and
// whose computed barycentrics (>= -tol) and plane distance (<= tol * scale)
// keep it within the second face's box widened by 2 (tol + d) D_B + tol * D_B,
// where d bounds the barycentric rounding error. For a fan triangle with twice
// its area >= 1e-3 * longest^2 the Gram system's condition is <= ~1e6, so d is
// below 1e-9 for coordinates near 1. Faces whose fan fails that bound are
// never pruned; every other pair is skipped only when the boxes, each widened
// by 1e-6 * max(1, mesh extent) >> 4 tol * extent + rounding, are disjoint.
// Cost: ~2.6e7 box tests, one validator call per face for the quad test and
// one per surviving pair (a few per face for a sphere, plus every pair of an
// unprunable face): seconds to about a minute.
TEST(AssembledQuadMeshGeometry, SphereQualityCensusNamesEveryHit) {
  const auto *complex = sphere_complex();
  ASSERT_NE(nullptr, complex);
  const auto &source = prescribed_sphere_run().mesh;
  const auto mesh = directional::geometry::assembled_quad_mesh(*complex, source.V);
  ASSERT_TRUE(mesh.has_value());
  const Eigen::MatrixXd &V = mesh->vertexPositions;
  const auto faceCount = static_cast<int>(mesh->quads.size());
  Eigen::MatrixXi faces(faceCount, 4);
  for (int f = 0; f < faceCount; ++f) {
    ASSERT_EQ(4U, mesh->quads[static_cast<std::size_t>(f)].size());
    for (int c = 0; c < 4; ++c) faces(f, c) = mesh->quads[static_cast<std::size_t>(f)][c];
  }
  const auto regions_of = [&](const std::vector<int> &faceIds) {
    std::set<std::size_t> regions;
    for (const int f : faceIds) {
      for (const int v : mesh->quads[static_cast<std::size_t>(f)]) {
        for (const auto &origin : complex->vertices[static_cast<std::size_t>(v)].origins) {
          regions.insert(origin.region.index());
        }
      }
    }
    std::string text;
    for (const std::size_t region : regions) text += (text.empty() ? "" : ",") + std::to_string(region);
    return "{" + text + "}";
  };

  // (a) Each quad alone.
  std::vector<bool> quadHit(static_cast<std::size_t>(faceCount), false);
  std::size_t quadHits = 0U;
  for (int f = 0; f < faceCount; ++f) {
    Eigen::MatrixXd corners(4, 3);
    for (int c = 0; c < 4; ++c) corners.row(c) = V.row(faces(f, c));
    Eigen::MatrixXi single(1, 4);
    single << 0, 1, 2, 3;
    if (self_intersection_issues(corners, single, 0) != 0U) {
      quadHit[static_cast<std::size_t>(f)] = true;
      ++quadHits;
      std::cout << "SphereQualityHit predicate=quad_self_intersects face=" << f
                << " regions=" << regions_of({f}) << '\n';
    }
  }

  // (b) Every pair sharing no vertex.
  const double extent = (V.colwise().maxCoeff() - V.colwise().minCoeff()).maxCoeff();
  const double margin = 1.0e-6 * std::max(1.0, extent);
  std::vector<Eigen::Vector3d> low(static_cast<std::size_t>(faceCount));
  std::vector<Eigen::Vector3d> high(static_cast<std::size_t>(faceCount));
  std::vector<bool> prunable(static_cast<std::size_t>(faceCount), true);
  std::size_t unprunable = 0U;
  for (int f = 0; f < faceCount; ++f) {
    const auto &quad = mesh->quads[static_cast<std::size_t>(f)];
    low[static_cast<std::size_t>(f)] = V.row(quad[0]).transpose();
    high[static_cast<std::size_t>(f)] = low[static_cast<std::size_t>(f)];
    for (const int v : quad) {
      low[static_cast<std::size_t>(f)] = low[static_cast<std::size_t>(f)].cwiseMin(V.row(v).transpose());
      high[static_cast<std::size_t>(f)] = high[static_cast<std::size_t>(f)].cwiseMax(V.row(v).transpose());
    }
    low[static_cast<std::size_t>(f)].array() -= margin;
    high[static_cast<std::size_t>(f)].array() += margin;
    if (!fan_is_well_conditioned(V, quad)) {
      prunable[static_cast<std::size_t>(f)] = false;
      ++unprunable;
    }
  }
  std::vector<std::pair<int, int>> pairHits;
  std::size_t pairsTested = 0U;
  std::size_t pairsDisjoint = 0U;
  std::size_t pairsSharing = 0U;
  for (int first = 0; first < faceCount; ++first) {
    const auto &a = mesh->quads[static_cast<std::size_t>(first)];
    for (int second = first + 1; second < faceCount; ++second) {
      const auto &b = mesh->quads[static_cast<std::size_t>(second)];
      if (std::any_of(a.begin(), a.end(), [&](const int v) {
            return std::find(b.begin(), b.end(), v) != b.end();
          })) {
        ++pairsSharing;
        continue;
      }
      const auto fs = static_cast<std::size_t>(first);
      const auto ss = static_cast<std::size_t>(second);
      if (prunable[fs] && prunable[ss] &&
          ((low[fs].array() > high[ss].array()).any() ||
           (low[ss].array() > high[fs].array()).any())) {
        ++pairsDisjoint;
        continue;
      }
      ++pairsTested;
      Eigen::MatrixXd corners(8, 3);
      for (int c = 0; c < 4; ++c) {
        corners.row(c) = V.row(a[static_cast<std::size_t>(c)]);
        corners.row(4 + c) = V.row(b[static_cast<std::size_t>(c)]);
      }
      Eigen::MatrixXi pair(2, 4);
      pair << 0, 1, 2, 3, 4, 5, 6, 7;
      // Face 1's own quad test reports against it too; a pair hit is one more.
      if (self_intersection_issues(corners, pair, 1) > (quadHit[ss] ? 1U : 0U)) {
        pairHits.push_back({first, second});
        std::cout << "SphereQualityHit predicate=triangles_intersect3 faces=" << first << ','
                  << second << " regions=" << regions_of({first, second}) << '\n';
      }
    }
  }

  // (c) Vector area against the receipt's interpolated source normal.
  Eigen::MatrixXd sourceNormals = Eigen::MatrixXd::Zero(source.V.rows(), 3);
  for (Eigen::Index f = 0; f < source.F.rows(); ++f) {
    const Eigen::Vector3d a = source.V.row(source.F(f, 0)).transpose();
    const Eigen::Vector3d b = source.V.row(source.F(f, 1)).transpose();
    const Eigen::Vector3d c = source.V.row(source.F(f, 2)).transpose();
    const Eigen::Vector3d normal = (b - a).cross(c - a);
    for (Eigen::Index k = 0; k < 3; ++k) sourceNormals.row(source.F(f, k)) += normal.transpose();
  }
  std::size_t opposed = 0U;
  for (int f = 0; f < faceCount; ++f) {
    const auto &quad = mesh->quads[static_cast<std::size_t>(f)];
    std::array<Eigen::Vector3d, 4> corner;
    Eigen::Vector3d sourceNormal = Eigen::Vector3d::Zero();
    for (std::size_t c = 0U; c < 4U; ++c) {
      corner[c] = V.row(quad[c]).transpose();
      for (const auto &[vertex, weight] :
           source_weights(complex->vertices[static_cast<std::size_t>(quad[c])].point)) {
        sourceNormal +=
            weight.get_d() * sourceNormals.row(static_cast<Eigen::Index>(vertex)).transpose();
      }
    }
    const Eigen::Vector3d vectorArea = 0.5 * (corner[2] - corner[0]).cross(corner[3] - corner[1]);
    if (vectorArea.dot(sourceNormal) <= 0.0) {
      ++opposed;
      std::cout << "SphereQualityHit predicate=opposes_source_normal face=" << f
                << " regions=" << regions_of({f}) << '\n';
    }
  }

  // The whole-mesh validator's self-intersection reports, face for face.
  const auto whole = MeshValidator::validate_surface_mesh(V, faces);
  std::set<int> censusFaces;
  for (int f = 0; f < faceCount; ++f) {
    if (quadHit[static_cast<std::size_t>(f)]) censusFaces.insert(f);
  }
  for (const auto &[first, second] : pairHits) censusFaces.insert(second);
  std::size_t validatorReports = 0U;
  for (const auto &issue : whole.issues) {
    if (issue.code != MeshValidationFailureCode::SelfIntersectingFace) continue;
    ++validatorReports;
    EXPECT_EQ(1U, censusFaces.count(issue.face)) << "validator face " << issue.face;
  }
  EXPECT_GE(quadHits + pairHits.size(), validatorReports);
  std::cout << "SphereQualityCensus faces=" << faceCount << " quadSelfIntersecting=" << quadHits
            << " pairsSharingVertex=" << pairsSharing << " pairsPrunedDisjoint=" << pairsDisjoint
            << " pairsTested=" << pairsTested << " unprunableFaces=" << unprunable
            << " pairIntersecting=" << pairHits.size() << " opposedSourceNormal=" << opposed
            << " validatorSelfIntersecting=" << validatorReports << '\n';
}

namespace {

// The quality census of an assembled quad complex, as the sphere census
// computes it: the validator's own quad and pair tests through its public
// entry (with the same conservative box pruning) and the receipt's source
// normal opposition. Nothing is printed.
struct QualityCensus {
  std::vector<int> quadHits;
  std::vector<std::pair<int, int>> pairHits;
  std::vector<int> opposed;
  std::size_t pairsTested = 0U;

  [[nodiscard]] std::set<int> implicated() const {
    std::set<int> faces(quadHits.begin(), quadHits.end());
    for (const auto &[first, second] : pairHits) {
      faces.insert(first);
      faces.insert(second);
    }
    faces.insert(opposed.begin(), opposed.end());
    return faces;
  }
};

QualityCensus quality_census(const AssembledQuadComplex &complex,
                             const directional::geometry::PureQuadMesh &mesh,
                             const directional::TriMesh &source) {
  QualityCensus census;
  const Eigen::MatrixXd &V = mesh.vertexPositions;
  const auto faceCount = static_cast<int>(mesh.quads.size());
  std::vector<bool> quadHit(static_cast<std::size_t>(faceCount), false);
  for (int f = 0; f < faceCount; ++f) {
    Eigen::MatrixXd corners(4, 3);
    for (int c = 0; c < 4; ++c) corners.row(c) = V.row(mesh.quads[static_cast<std::size_t>(f)][c]);
    Eigen::MatrixXi single(1, 4);
    single << 0, 1, 2, 3;
    if (self_intersection_issues(corners, single, 0) != 0U) {
      quadHit[static_cast<std::size_t>(f)] = true;
      census.quadHits.push_back(f);
    }
  }
  const double extent = (V.colwise().maxCoeff() - V.colwise().minCoeff()).maxCoeff();
  const double margin = 1.0e-6 * std::max(1.0, extent);
  std::vector<Eigen::Vector3d> low(static_cast<std::size_t>(faceCount));
  std::vector<Eigen::Vector3d> high(static_cast<std::size_t>(faceCount));
  std::vector<bool> prunable(static_cast<std::size_t>(faceCount), true);
  for (int f = 0; f < faceCount; ++f) {
    const auto fs = static_cast<std::size_t>(f);
    const auto &quad = mesh.quads[fs];
    low[fs] = V.row(quad[0]).transpose();
    high[fs] = low[fs];
    for (const int v : quad) {
      low[fs] = low[fs].cwiseMin(V.row(v).transpose());
      high[fs] = high[fs].cwiseMax(V.row(v).transpose());
    }
    low[fs].array() -= margin;
    high[fs].array() += margin;
    prunable[fs] = fan_is_well_conditioned(V, quad);
  }
  for (int first = 0; first < faceCount; ++first) {
    const auto &a = mesh.quads[static_cast<std::size_t>(first)];
    for (int second = first + 1; second < faceCount; ++second) {
      const auto &b = mesh.quads[static_cast<std::size_t>(second)];
      if (std::any_of(a.begin(), a.end(), [&](const int v) {
            return std::find(b.begin(), b.end(), v) != b.end();
          })) {
        continue;
      }
      const auto fs = static_cast<std::size_t>(first);
      const auto ss = static_cast<std::size_t>(second);
      if (prunable[fs] && prunable[ss] &&
          ((low[fs].array() > high[ss].array()).any() ||
           (low[ss].array() > high[fs].array()).any())) {
        continue;
      }
      ++census.pairsTested;
      Eigen::MatrixXd corners(8, 3);
      for (int c = 0; c < 4; ++c) {
        corners.row(c) = V.row(a[static_cast<std::size_t>(c)]);
        corners.row(4 + c) = V.row(b[static_cast<std::size_t>(c)]);
      }
      Eigen::MatrixXi pair(2, 4);
      pair << 0, 1, 2, 3, 4, 5, 6, 7;
      if (self_intersection_issues(corners, pair, 1) > (quadHit[ss] ? 1U : 0U)) {
        census.pairHits.push_back({first, second});
      }
    }
  }
  Eigen::MatrixXd sourceNormals = Eigen::MatrixXd::Zero(source.V.rows(), 3);
  for (Eigen::Index f = 0; f < source.F.rows(); ++f) {
    const Eigen::Vector3d a = source.V.row(source.F(f, 0)).transpose();
    const Eigen::Vector3d b = source.V.row(source.F(f, 1)).transpose();
    const Eigen::Vector3d c = source.V.row(source.F(f, 2)).transpose();
    const Eigen::Vector3d normal = (b - a).cross(c - a);
    for (Eigen::Index k = 0; k < 3; ++k) sourceNormals.row(source.F(f, k)) += normal.transpose();
  }
  for (int f = 0; f < faceCount; ++f) {
    const auto &quad = mesh.quads[static_cast<std::size_t>(f)];
    std::array<Eigen::Vector3d, 4> corner;
    Eigen::Vector3d sourceNormal = Eigen::Vector3d::Zero();
    for (std::size_t c = 0U; c < 4U; ++c) {
      corner[c] = V.row(quad[c]).transpose();
      for (const auto &[vertex, weight] :
           source_weights(complex.vertices[static_cast<std::size_t>(quad[c])].point)) {
        sourceNormal +=
            weight.get_d() * sourceNormals.row(static_cast<Eigen::Index>(vertex)).transpose();
      }
    }
    const Eigen::Vector3d vectorArea = 0.5 * (corner[2] - corner[0]).cross(corner[3] - corner[1]);
    if (vectorArea.dot(sourceNormal) <= 0.0) census.opposed.push_back(f);
  }
  return census;
}

// Twice the exact signed area of a quad of the unit-square disc.
ENumber twice_square_area(const std::vector<FourSidedDiscPoint> &positions,
                          const std::array<std::size_t, 4> &quad) {
  ENumber sum(EInt(0));
  for (std::size_t c = 0U; c < 4U; ++c) {
    const auto &p = positions[quad[c]];
    const auto &q = positions[quad[(c + 1U) % 4U]];
    sum = sum + (p.x * q.y - q.x * p.y);
  }
  return sum;
}

double min_square_corner_angle(const std::vector<FourSidedDiscPoint> &positions,
                               const std::array<std::size_t, 4> &quad) {
  double least = std::numeric_limits<double>::infinity();
  for (std::size_t c = 0U; c < 4U; ++c) {
    const auto &p = positions[quad[(c + 3U) % 4U]];
    const auto &o = positions[quad[c]];
    const auto &q = positions[quad[(c + 1U) % 4U]];
    const Eigen::Vector2d u((p.x - o.x).raw().get_d(), (p.y - o.y).raw().get_d());
    const Eigen::Vector2d w((q.x - o.x).raw().get_d(), (q.y - o.y).raw().get_d());
    least = std::min(least, std::atan2(std::abs(u.x() * w.y() - u.y() * w.x()), u.dot(w)));
  }
  return least * 180.0 / std::numbers::pi;
}

double rank_quantile(std::vector<double> sorted, const double q) {
  std::sort(sorted.begin(), sorted.end());
  if (sorted.empty()) return std::numeric_limits<double>::quiet_NaN();
  const auto index = static_cast<std::size_t>(q * static_cast<double>(sorted.size() - 1U));
  return sorted[index];
}

} // namespace

namespace {

// A map of a triangulated region onto the unit square with the given
// neighbour weights: the product map's boundary positions kept, and every
// other vertex v the weights[v]-weighted average of its neighbours, each
// weight read as the exact rational its double represents and the system
// solved exactly. Nothing when a weight of a free vertex is not positive and
// finite, or the system is singular.
std::optional<RegionSquareMap> weighted_square_map(
    const RegionFillTriangulation &triangulation, const RegionSquareMap &productMap,
    const std::vector<std::map<std::size_t, double>> &weights) {
  const std::size_t count = triangulation.vertices.size();
  if (productMap.positions.size() != count || weights.size() != count) return std::nullopt;
  std::vector<bool> fixed(count, false);
  for (const auto &vertex : triangulation.boundary) {
    if (vertex.vertex >= count) return std::nullopt;
    fixed[vertex.vertex] = true;
  }
  std::vector<std::size_t> freeIndex(count, count);
  std::vector<std::size_t> freeVertices;
  for (std::size_t v = 0U; v < count; ++v) {
    if (!fixed[v]) {
      freeIndex[v] = freeVertices.size();
      freeVertices.push_back(v);
    }
  }
  const std::size_t n = freeVertices.size();
  const ENumber zero(EInt(0));
  std::vector<std::vector<ENumber>> matrix(n, std::vector<ENumber>(n, zero));
  std::vector<ENumber> rightX(n, zero);
  std::vector<ENumber> rightY(n, zero);
  for (std::size_t row = 0U; row < n; ++row) {
    const std::size_t v = freeVertices[row];
    for (const auto &[u, weight] : weights[v]) {
      if (!(weight > 0.0) || !std::isfinite(weight) || u >= count) return std::nullopt;
      const ENumber w{mpq_class(weight)};
      matrix[row][row] = matrix[row][row] + w;
      if (!fixed[u]) {
        matrix[row][freeIndex[u]] = matrix[row][freeIndex[u]] - w;
      } else {
        rightX[row] = rightX[row] + w * productMap.positions[u].x;
        rightY[row] = rightY[row] + w * productMap.positions[u].y;
      }
    }
  }
  for (std::size_t column = 0U; column < n; ++column) {
    std::size_t pivot = column;
    while (pivot < n && matrix[pivot][column] == zero) ++pivot;
    if (pivot == n) return std::nullopt;
    std::swap(matrix[pivot], matrix[column]);
    std::swap(rightX[pivot], rightX[column]);
    std::swap(rightY[pivot], rightY[column]);
    for (std::size_t row = column + 1U; row < n; ++row) {
      if (matrix[row][column] == zero) continue;
      const ENumber factor = matrix[row][column] / matrix[column][column];
      for (std::size_t k = column; k < n; ++k) {
        matrix[row][k] = matrix[row][k] - factor * matrix[column][k];
      }
      rightX[row] = rightX[row] - factor * rightX[column];
      rightY[row] = rightY[row] - factor * rightY[column];
    }
  }
  RegionSquareMap map{productMap.region, productMap.positions, n};
  std::vector<ENumber> x(n, zero);
  std::vector<ENumber> y(n, zero);
  for (std::size_t r = n; r-- > 0U;) {
    ENumber sumX = rightX[r];
    ENumber sumY = rightY[r];
    for (std::size_t k = r + 1U; k < n; ++k) {
      sumX = sumX - matrix[r][k] * x[k];
      sumY = sumY - matrix[r][k] * y[k];
    }
    x[r] = sumX / matrix[r][r];
    y[r] = sumY / matrix[r][r];
    map.positions[freeVertices[r]] = FourSidedDiscPoint{x[r], y[r]};
  }
  return map;
}

// The uniform-weight map: every edge weight 1, so each free vertex is the
// plain average of its distinct neighbours. With the product's boundary
// positions this is the system the product solved before it took source
// geometry (diagonal = neighbour count, off-diagonal -1).
std::optional<RegionSquareMap> uniform_square_map(const RegionFillTriangulation &triangulation,
                                                  const RegionSquareMap &productMap) {
  std::vector<std::map<std::size_t, double>> weights(triangulation.vertices.size());
  for (const auto &triangle : triangulation.triangles) {
    for (std::size_t k = 0U; k < 3U; ++k) {
      const std::size_t v = triangle.vertices[k];
      if (v >= weights.size()) return std::nullopt;
      weights[v][triangle.vertices[(k + 1U) % 3U]] = 1.0;
      weights[v][triangle.vertices[(k + 2U) % 3U]] = 1.0;
    }
  }
  return weighted_square_map(triangulation, productMap, weights);
}

// The mean-value (Floater 2003) map, computed here in doubles: each weight
// tan(a/2) / |x_j - x_i| sums half-angle tangents of 3D corner angles in
// (0, pi), so it is positive. It is an independent double-precision
// computation, not the product's exactly rounded weights. Nothing when a
// position cannot be evaluated or the weighted map gives nothing.
std::optional<RegionSquareMap> mean_value_square_map(const RegionFillTriangulation &triangulation,
                                                     const RegionSquareMap &productMap,
                                                     const Eigen::MatrixXd &sourceVertices) {
  const std::size_t count = triangulation.vertices.size();
  std::vector<Eigen::Vector3d> space(count);
  for (std::size_t v = 0U; v < count; ++v) {
    const auto position =
        directional::geometry::evaluate_exact_source_point(sourceVertices, triangulation.vertices[v]);
    if (!position) return std::nullopt;
    space[v] = *position;
  }
  std::vector<std::map<std::size_t, double>> weights(count);
  for (const auto &triangle : triangulation.triangles) {
    for (std::size_t k = 0U; k < 3U; ++k) {
      const std::size_t v = triangle.vertices[k];
      const std::size_t a = triangle.vertices[(k + 1U) % 3U];
      const std::size_t b = triangle.vertices[(k + 2U) % 3U];
      if (v >= count || a >= count || b >= count) return std::nullopt;
      const Eigen::Vector3d ea = space[a] - space[v];
      const Eigen::Vector3d eb = space[b] - space[v];
      const double halfTangent = std::tan(0.5 * std::atan2(ea.cross(eb).norm(), ea.dot(eb)));
      weights[v][a] += halfTangent / ea.norm();
      weights[v][b] += halfTangent / eb.norm();
    }
  }
  return weighted_square_map(triangulation, productMap, weights);
}

} // namespace

// Binds every face the sphere quality census implicates to its region-local
// quad, and measures how much the region's map phi compresses it.
//
// phi is the uniform-weight map, rebuilt here for all eight regions with the
// product's boundary positions; each free vertex is checked to be exactly the
// average of its distinct neighbours, which fixes it as the map the product
// built before it took source geometry. The rebuilt maps go through the
// product's quad support, seam, assembly and mesh stages, so this diagnosis of
// the uniform-weight map does not depend on the product's current weights.
//
// phi sends the region onto the unit square and the quad disc is laid out
// there by the fixed embedding, so phi's compression shows as a small square
// area per unit 3D area. The "phi area ratio" of a local quad is
// (square area / 3D area) divided by its region's median of the same; small
// values are compressed. Non-planarity is the distance between the lines of
// the two 3D diagonals.
//
// Falsifier (not asserted; this is a receipt): if the implicated faces are not
// in their region's compression tail -- not below that region's p5 phi area
// ratio -- the uniform-weight compression hypothesis is rejected.
TEST(AssembledQuadMeshGeometry, SphereQualityDiagnosisBindsImplicatedFacesToPhi) {
  const auto regions = sphere_region_inputs();
  const auto &maps = sphere_square_maps();
  ASSERT_TRUE(regions && maps);
  std::vector<RegionSquareMapResult> uniformMaps;
  for (std::size_t r = 0U; r < regions->triangulations.size(); ++r) {
    const auto &triangulation = regions->triangulations[r];
    const auto *product = std::get_if<RegionSquareMap>(&(*maps)[r]);
    ASSERT_NE(nullptr, product);
    const auto map = uniform_square_map(triangulation, *product);
    ASSERT_TRUE(map.has_value()) << "region " << triangulation.region.index();
    std::vector<std::set<std::size_t>> neighbours(triangulation.vertices.size());
    for (const auto &triangle : triangulation.triangles) {
      for (std::size_t k = 0U; k < 3U; ++k) {
        neighbours[triangle.vertices[k]].insert(triangle.vertices[(k + 1U) % 3U]);
        neighbours[triangle.vertices[(k + 1U) % 3U]].insert(triangle.vertices[k]);
      }
    }
    std::vector<bool> onBoundary(triangulation.vertices.size(), false);
    for (const auto &vertex : triangulation.boundary) onBoundary[vertex.vertex] = true;
    for (std::size_t v = 0U; v < map->positions.size(); ++v) {
      if (onBoundary[v]) continue;
      const ENumber degree(EInt(static_cast<long long>(neighbours[v].size())));
      ENumber sumX(EInt(0));
      ENumber sumY(EInt(0));
      for (const std::size_t u : neighbours[v]) {
        sumX = sumX + map->positions[u].x;
        sumY = sumY + map->positions[u].y;
      }
      ASSERT_TRUE(degree * map->positions[v].x == sumX && degree * map->positions[v].y == sumY)
          << "region " << triangulation.region.index() << " vertex " << v;
    }
    uniformMaps.push_back(*map);
  }
  const auto located = support_sphere_regions(*regions, uniformMaps);
  ASSERT_TRUE(located.has_value());
  std::vector<RegionQuadSupport> supports;
  for (const auto &result : *located) {
    const auto *support = std::get_if<RegionQuadSupport>(&result);
    ASSERT_NE(nullptr, support) << quad_support_failure_text(result);
    supports.push_back(*support);
  }
  const auto certified = certify_sphere_seams(regions->schedules, regions->sides, supports);
  const auto *seams = std::get_if<std::vector<CertifiedSeam>>(&certified);
  ASSERT_NE(nullptr, seams) << seam_failure_text(certified);
  const SphereAssemblyInputs assembly{*regions, supports, *seams};
  const auto *inputs = &assembly;
  const auto assembled = assemble_sphere(assembly, assembly.supports, assembly.seams);
  const auto *complex = std::get_if<AssembledQuadComplex>(&assembled);
  ASSERT_NE(nullptr, complex) << assembly_failure_text(assembled);
  const auto &source = prescribed_sphere_run().mesh;
  const auto mesh = directional::geometry::assembled_quad_mesh(*complex, source.V);
  ASSERT_TRUE(mesh.has_value());
  const auto census = quality_census(*complex, *mesh, source);
  const auto implicated = census.implicated();
  ASSERT_FALSE(implicated.empty());
  std::cout << "SphereDiagnosisImplicated faces=";
  for (const int f : implicated) std::cout << f << ',';
  std::cout << " quadHits=" << census.quadHits.size() << " pairHits=" << census.pairHits.size()
            << " opposed=" << census.opposed.size() << '\n';

  // Global vertex of every region-local vertex.
  std::map<std::pair<std::size_t, std::size_t>, std::size_t> globalOf;
  for (std::size_t v = 0U; v < complex->vertices.size(); ++v) {
    for (const auto &origin : complex->vertices[v].origins) {
      globalOf[{origin.region.index(), origin.localVertex}] = v;
    }
  }
  struct LocalQuad {
    std::size_t support = 0U;
    std::size_t quad = 0U;
    double squareArea = 0.0;
    double minAngle = 0.0;
    double spaceArea = 0.0;
    double ratio = 0.0;
  };
  std::map<std::set<std::size_t>, std::vector<LocalQuad>> byVertices;
  std::vector<std::vector<double>> ratios(inputs->supports.size());
  std::vector<std::vector<double>> squareAreas(inputs->supports.size());
  const Eigen::MatrixXd &V = mesh->vertexPositions;
  for (std::size_t s = 0U; s < inputs->supports.size(); ++s) {
    const auto &support = inputs->supports[s];
    const auto embedded = region_embedding(inputs->regions.sides[s]);
    ASSERT_TRUE(embedded.has_value());
    ASSERT_TRUE(embedded->disc == support.disc) << "support " << s;
    for (std::size_t q = 0U; q < support.disc.quads.size(); ++q) {
      const auto &quad = support.disc.quads[q];
      std::array<std::size_t, 4> global{};
      for (std::size_t c = 0U; c < 4U; ++c) {
        const auto found = globalOf.find({support.region.index(), quad[c]});
        ASSERT_NE(globalOf.end(), found);
        global[c] = found->second;
      }
      const Eigen::Vector3d d1 = (V.row(global[2]) - V.row(global[0])).transpose();
      const Eigen::Vector3d d2 = (V.row(global[3]) - V.row(global[1])).transpose();
      LocalQuad entry{s, q, 0.5 * twice_square_area(embedded->positions, quad).raw().get_d(),
                      min_square_corner_angle(embedded->positions, quad), 0.5 * d1.cross(d2).norm(),
                      0.0};
      entry.ratio = entry.squareArea / entry.spaceArea;
      ratios[s].push_back(entry.ratio);
      squareAreas[s].push_back(entry.squareArea);
      byVertices[std::set<std::size_t>(global.begin(), global.end())].push_back(entry);
    }
  }
  std::vector<double> medianRatio(inputs->supports.size());
  std::vector<double> medianSquare(inputs->supports.size());
  for (std::size_t s = 0U; s < inputs->supports.size(); ++s) {
    medianRatio[s] = rank_quantile(ratios[s], 0.5);
    medianSquare[s] = rank_quantile(squareAreas[s], 0.5);
    std::vector<double> normalized;
    for (const double ratio : ratios[s]) normalized.push_back(ratio / medianRatio[s]);
    std::cout << "SphereDiagnosisRegion region=" << inputs->supports[s].region.index()
              << " quads=" << normalized.size()
              << " phiAreaRatio min=" << rank_quantile(normalized, 0.0)
              << " p1=" << rank_quantile(normalized, 0.01)
              << " p5=" << rank_quantile(normalized, 0.05)
              << " median=" << rank_quantile(normalized, 0.5)
              << " max=" << rank_quantile(normalized, 1.0) << '\n';
  }

  for (const int f : implicated) {
    const auto &quad = mesh->quads[static_cast<std::size_t>(f)];
    const auto bound = byVertices.find(std::set<std::size_t>(quad.begin(), quad.end()));
    ASSERT_NE(byVertices.end(), bound) << "face " << f << " binds to no region-local quad";
    ASSERT_FALSE(bound->second.empty()) << "face " << f;
    std::array<Eigen::Vector3d, 4> corner;
    for (std::size_t c = 0U; c < 4U; ++c) corner[c] = V.row(quad[c]).transpose();
    const Eigen::Vector3d d1 = corner[2] - corner[0];
    const Eigen::Vector3d d2 = corner[3] - corner[1];
    const Eigen::Vector3d across = d1.cross(d2);
    const double nonPlanarity =
        across.norm() > 0.0 ? std::abs((corner[1] - corner[0]).dot(across)) / across.norm() : 0.0;
    for (const LocalQuad &local : bound->second) {
      const double normalized = local.ratio / medianRatio[local.support];
      const auto &all = ratios[local.support];
      const auto below = static_cast<double>(std::count_if(
          all.begin(), all.end(), [&](const double ratio) { return ratio <= local.ratio; }));
      std::cout << "SphereDiagnosisFace face=" << f
                << " region=" << inputs->supports[local.support].region.index()
                << " localQuad=" << local.quad << " phiSignedArea=" << local.squareArea
                << " phiMinAngleDeg=" << local.minAngle
                << " phiAreaToRegionMedian=" << local.squareArea / medianSquare[local.support]
                << " area3d=" << local.spaceArea << " edges3d=" << (corner[1] - corner[0]).norm()
                << ',' << (corner[2] - corner[1]).norm() << ',' << (corner[3] - corner[2]).norm()
                << ',' << (corner[0] - corner[3]).norm() << " diagonalLineDistance=" << nonPlanarity
                << " phiAreaRatio=" << normalized
                << " percentileInRegion=" << 100.0 * below / static_cast<double>(all.size())
                << '\n';
    }
  }
}

// Counterfactual: regions 1 and 7 (the most compressed by the uniform-weight
// map) re-mapped with this test's double-precision mean-value weights, the
// other regions keeping the product's maps; then quad support, seams,
// assembly, mesh and the quality census, as for the product sphere. Only
// structural success and non-vacuity are asserted; the census receipt is a
// measurement, not a quality claim.
TEST(AssembledQuadMeshGeometry, PositiveWeightPhiCounterfactualCensusIsPublished) {
  const auto inputs = sphere_region_inputs();
  const auto &maps = sphere_square_maps();
  auto supports = sphere_support_list();
  ASSERT_TRUE(inputs && maps && supports);
  const auto &source = prescribed_sphere_run().mesh;
  const auto &snapshots = prescribed_sphere_run().result.surfaceCellContext.productSnapshots;
  std::size_t remapped = 0U;
  for (std::size_t r = 0U; r < inputs->triangulations.size(); ++r) {
    const auto region = inputs->triangulations[r].region.index();
    if (region != 1U && region != 7U) continue;
    const auto *product = std::get_if<RegionSquareMap>(&(*maps)[r]);
    ASSERT_NE(nullptr, product);
    const auto map = mean_value_square_map(inputs->triangulations[r], *product, source.V);
    ASSERT_TRUE(map.has_value()) << "region " << region;
    std::size_t moved = 0U;
    for (std::size_t v = 0U; v < map->positions.size(); ++v) {
      moved += map->positions[v] == product->positions[v] ? 0U : 1U;
    }
    const auto embedded = region_embedding(inputs->sides[r]);
    ASSERT_TRUE(embedded.has_value());
    const auto located = directional::geometry::locate_region_quad_vertices(
        *snapshots.globalTopologyPlan, *snapshots.globalConformityBaseline, inputs->schedules[r],
        inputs->sides[r], inputs->triangulations[r], *map, *embedded,
        sphere_source_publisher());
    const auto *support = std::get_if<RegionQuadSupport>(&located);
    ASSERT_NE(nullptr, support) << "region " << region << ' ' << quad_support_failure_text(located);
    std::cout << "PositiveWeightPhiRegion region=" << region << " freeVertices=" << map->freeVertices
              << " movedVertices=" << moved << '\n';
    (*supports)[r] = *support;
    ++remapped;
  }
  ASSERT_EQ(2U, remapped);
  const auto certified = certify_sphere_seams(inputs->schedules, inputs->sides, *supports);
  const auto *seams = std::get_if<std::vector<CertifiedSeam>>(&certified);
  ASSERT_NE(nullptr, seams) << seam_failure_text(certified);
  const auto assembled = directional::geometry::assemble_certified_quad_complex(
      *snapshots.globalTopologyPlan, inputs->schedules, inputs->sides, *supports, *seams);
  const auto *complex = std::get_if<AssembledQuadComplex>(&assembled);
  ASSERT_NE(nullptr, complex) << assembly_failure_text(assembled);
  const auto mesh = directional::geometry::assembled_quad_mesh(*complex, source.V);
  ASSERT_TRUE(mesh.has_value());
  ASSERT_FALSE(mesh->quads.empty());
  const auto census = quality_census(*complex, *mesh, source);
  const auto counts = census_of(*complex);
  std::cout << "PositiveWeightPhiCensus V=" << counts.vertices << " E=" << counts.edges
            << " F=" << counts.faces << " quadSelfIntersecting=" << census.quadHits.size()
            << " pairsTested=" << census.pairsTested
            << " pairIntersecting=" << census.pairHits.size()
            << " opposedSourceNormal=" << census.opposed.size() << " implicated=";
  for (const int f : census.implicated()) std::cout << f << ',';
  std::cout << '\n';
}

namespace {

using directional::geometry::ResourceAdmissionStage;
using directional::geometry::StagedAdmissionRefusal;
using directional::geometry::StagedResourceAdmission;

// The sphere's three stage demands with their scratch, computed here from the
// staged functions: fragments (+3P records, +2P rationals), triangulation (+1
// record per region), aggregate (embedded discs).
struct SphereStageDemands {
  QuadAssemblyResources fragments;
  QuadAssemblyResources triangulation;
  QuadAssemblyResources aggregate;
};

std::optional<SphereStageDemands> sphere_stage_demands(const SphereRegionInputs &inputs,
                                                       const std::vector<RegionFillDomain> &domains,
                                                       const bool embedded) {
  const auto shape = std::get<directional::geometry::RegionFragmentShape>(
      directional::geometry::region_fragment_shape(sphere_source_face_count(), sphere_plan()));
  const auto fragments = directional::geometry::region_fragment_resources(shape);
  const auto shapes = directional::geometry::region_triangulation_shapes(
      sphere_plan(), sphere_baseline(), inputs.schedules, inputs.sides, domains);
  const auto *regionShapes =
      std::get_if<std::vector<directional::geometry::RegionTriangulationShape>>(&shapes);
  if (regionShapes == nullptr) return std::nullopt;
  const auto triangulation = directional::geometry::region_triangulation_resources(*regionShapes);
  const auto aggregate = directional::geometry::admit_region_quad_assembly(
      inputs.sides, inputs.triangulations, directional::geometry::kQuadAssemblyResourceBudget,
      embedded);
  const auto *f = std::get_if<QuadAssemblyResources>(&fragments);
  const auto *t = std::get_if<QuadAssemblyResources>(&triangulation);
  const auto *a = std::get_if<QuadAssemblyResources>(&aggregate);
  if (f == nullptr || t == nullptr || a == nullptr) return std::nullopt;
  SphereStageDemands demands{*f, *t, *a};
  demands.fragments.vertices += 3U * shape.pathPieces;
  demands.fragments.exactNumbers += 2U * shape.pathPieces;
  demands.triangulation.vertices += regionShapes->size();
  return demands;
}

std::optional<StagedAdmissionRefusal> refused_at(const ResourceAdmissionStage stage,
                                                 const ResourceAdmissionFailure failure) {
  return StagedAdmissionRefusal{stage, failure};
}

QuadAssemblyResources plus(QuadAssemblyResources a, const QuadAssemblyResources &b) {
  a.vertices += b.vertices;
  a.quads += b.quads;
  a.triangles += b.triangles;
  a.exactNumbers += b.exactNumbers;
  return a;
}

} // namespace

// The sphere's stages are admitted in order against the default budget, and
// after each the admitted total is exactly the running sum of the stage
// demands and the admission's scratch.
TEST(QuadAssemblyResourceAdmission, StagedAdmissionAdmitsTheSphereStagesInOrderAgainstOneBudget) {
  const auto inputs = sphere_region_inputs();
  const auto *domains = std::get_if<std::vector<RegionFillDomain>>(&sphere_fill_fragments());
  ASSERT_TRUE(inputs.has_value() && domains != nullptr);
  const auto demands = sphere_stage_demands(*inputs, *domains, true);
  ASSERT_TRUE(demands.has_value());
  StagedResourceAdmission admission;
  EXPECT_EQ(0U, admission.admitted_stages());
  ASSERT_FALSE(admission.admit_fragments(sphere_source_face_count(), sphere_plan()).has_value());
  EXPECT_TRUE(admission.admitted() == demands->fragments);
  ASSERT_FALSE(admission
                   .admit_triangulation(sphere_plan(), sphere_baseline(), inputs->schedules,
                                        inputs->sides, *domains)
                   .has_value());
  EXPECT_TRUE(admission.admitted() == plus(demands->fragments, demands->triangulation));
  ASSERT_FALSE(admission.admit_aggregate(inputs->sides, inputs->triangulations, true).has_value());
  const auto total = plus(plus(demands->fragments, demands->triangulation), demands->aggregate);
  EXPECT_TRUE(admission.admitted() == total);
  EXPECT_EQ(3U, admission.admitted_stages());
  EXPECT_FALSE(directional::geometry::admit_resources(
                   total, directional::geometry::kQuadAssemblyResourceBudget)
                   .has_value());
}

// A refusal names its stage and leaves the admitted total and the admitted
// stage count unchanged; a stage asked for out of order is refused for that
// stage. On every refusal path both values are checked immediately before and
// after the refusing call against values computed here (the stage demands or
// the empty total), never read back from the admission.
TEST(QuadAssemblyResourceAdmission, StagedAdmissionRefusalNamesItsStage) {
  const auto inputs = sphere_region_inputs();
  const auto *domains = std::get_if<std::vector<RegionFillDomain>>(&sphere_fill_fragments());
  ASSERT_TRUE(inputs.has_value() && domains != nullptr);
  const auto demands = sphere_stage_demands(*inputs, *domains, true);
  ASSERT_TRUE(demands.has_value());
  {
    auto budget = demands->fragments;
    --budget.vertices;
    StagedResourceAdmission admission(budget);
    EXPECT_TRUE(admission.admitted() == QuadAssemblyResources{});
    EXPECT_EQ(0U, admission.admitted_stages());
    EXPECT_TRUE(admission.admit_fragments(sphere_source_face_count(), sphere_plan()) ==
                refused_at(ResourceAdmissionStage::Fragments, ResourceAdmissionFailure::BudgetExceeded));
    EXPECT_TRUE(admission.admitted() == QuadAssemblyResources{});
    EXPECT_EQ(0U, admission.admitted_stages());
  }
  {
    StagedResourceAdmission admission(demands->fragments);
    ASSERT_FALSE(admission.admit_fragments(sphere_source_face_count(), sphere_plan()).has_value());
    EXPECT_TRUE(admission.admitted() == demands->fragments);
    EXPECT_EQ(1U, admission.admitted_stages());
    EXPECT_TRUE(admission.admit_triangulation(sphere_plan(), sphere_baseline(), inputs->schedules,
                                              inputs->sides, *domains) ==
                refused_at(ResourceAdmissionStage::Triangulation, ResourceAdmissionFailure::BudgetExceeded));
    EXPECT_TRUE(admission.admitted() == demands->fragments);
    EXPECT_EQ(1U, admission.admitted_stages());
    EXPECT_TRUE(admission.admit_aggregate(inputs->sides, inputs->triangulations, true) ==
                refused_at(ResourceAdmissionStage::Aggregate, ResourceAdmissionFailure::InputMismatch));
    EXPECT_TRUE(admission.admitted() == demands->fragments);
    EXPECT_EQ(1U, admission.admitted_stages());
  }
  {
    StagedResourceAdmission admission(plus(demands->fragments, demands->triangulation));
    ASSERT_FALSE(admission.admit_fragments(sphere_source_face_count(), sphere_plan()).has_value());
    ASSERT_FALSE(admission
                     .admit_triangulation(sphere_plan(), sphere_baseline(), inputs->schedules,
                                          inputs->sides, *domains)
                     .has_value());
    EXPECT_TRUE(admission.admitted() == plus(demands->fragments, demands->triangulation));
    EXPECT_EQ(2U, admission.admitted_stages());
    EXPECT_TRUE(admission.admit_aggregate(inputs->sides, inputs->triangulations, true) ==
                refused_at(ResourceAdmissionStage::Aggregate, ResourceAdmissionFailure::BudgetExceeded));
    EXPECT_TRUE(admission.admitted() == plus(demands->fragments, demands->triangulation));
    EXPECT_EQ(2U, admission.admitted_stages());
  }
  {
    StagedResourceAdmission admission;
    EXPECT_TRUE(admission.admitted() == QuadAssemblyResources{});
    EXPECT_EQ(0U, admission.admitted_stages());
    EXPECT_TRUE(admission.admit_triangulation(sphere_plan(), sphere_baseline(), inputs->schedules,
                                              inputs->sides, *domains) ==
                refused_at(ResourceAdmissionStage::Triangulation, ResourceAdmissionFailure::InputMismatch));
    EXPECT_TRUE(admission.admitted() == QuadAssemblyResources{});
    EXPECT_EQ(0U, admission.admitted_stages());
  }
}

// The aggregate stage uses the embeds flag it is given: unembedded discs hold
// two fewer rationals per disc vertex, and nothing else changes.
TEST(QuadAssemblyResourceAdmission, StagedAdmissionUsesTheActualEmbedsFlag) {
  const auto inputs = sphere_region_inputs();
  const auto *domains = std::get_if<std::vector<RegionFillDomain>>(&sphere_fill_fragments());
  ASSERT_TRUE(inputs.has_value() && domains != nullptr);
  const auto admitted = [&](const bool embedded) {
    StagedResourceAdmission admission;
    EXPECT_FALSE(admission.admit_fragments(sphere_source_face_count(), sphere_plan()).has_value());
    EXPECT_FALSE(admission
                     .admit_triangulation(sphere_plan(), sphere_baseline(), inputs->schedules,
                                          inputs->sides, *domains)
                     .has_value());
    EXPECT_FALSE(
        admission.admit_aggregate(inputs->sides, inputs->triangulations, embedded).has_value());
    return admission.admitted();
  };
  const auto embedded = admitted(true);
  const auto plain = admitted(false);
  std::size_t discVertices = 0U;
  for (const auto &sides : inputs->sides) {
    const auto disc = directional::geometry::four_sided_disc_resources(side_counts_of(sides), false);
    ASSERT_TRUE(std::holds_alternative<QuadAssemblyResources>(disc));
    discVertices += std::get<QuadAssemblyResources>(disc).vertices;
  }
  ASSERT_GT(discVertices, 0U);
  EXPECT_EQ(embedded.vertices, plain.vertices);
  EXPECT_EQ(embedded.quads, plain.quads);
  EXPECT_EQ(embedded.triangles, plain.triangles);
  EXPECT_EQ(embedded.exactNumbers, plain.exactNumbers + 2U * discVertices);
}

namespace {

using directional::geometry::RegionQuadChainFailure;
using directional::geometry::RegionQuadChainProducts;
using directional::geometry::RegionQuadChainStage;

directional::geometry::RegionQuadChainResult sphere_region_quad_chain(
    const QuadAssemblyResources &budget) {
  const auto &run = prescribed_sphere_run();
  const auto &snapshots = run.result.surfaceCellContext.productSnapshots;
  return directional::geometry::build_region_quad_mesh(
      run.mesh.V, run.mesh.F, *snapshots.sourceTopologyRegions,
      *snapshots.fieldAlignedCurveNetwork, *snapshots.globalTopologyPlan,
      *snapshots.globalConformityBaseline, budget);
}

} // namespace

// The product chain on the sphere's snapshots builds exactly what the test
// helpers compose stage by stage: equal fragments, triangulations, square
// maps, supports, seams and complex, and a mesh equal bit for bit; and it
// admits exactly the staged admission's total over all four stages.
TEST(RegionQuadMeshChain, SphereChainEqualsTheStageByStageComposition) {
  const auto inputs = sphere_region_inputs();
  const auto *domains = std::get_if<std::vector<RegionFillDomain>>(&sphere_fill_fragments());
  const auto &maps = sphere_square_maps();
  const auto supports = sphere_support_list();
  const auto *complex = sphere_complex();
  ASSERT_TRUE(inputs && domains && maps && supports && complex);
  const auto certified = certify_sphere_seams(inputs->schedules, inputs->sides, *supports);
  const auto *seams = std::get_if<std::vector<CertifiedSeam>>(&certified);
  ASSERT_NE(nullptr, seams);
  const auto expectedMesh =
      directional::geometry::assembled_quad_mesh(*complex, prescribed_sphere_run().mesh.V);
  ASSERT_TRUE(expectedMesh.has_value());
  const auto demands = sphere_stage_demands(*inputs, *domains, true);
  ASSERT_TRUE(demands.has_value());

  const auto result = sphere_region_quad_chain(directional::geometry::kQuadAssemblyResourceBudget);
  const auto *chain = std::get_if<RegionQuadChainProducts>(&result);
  ASSERT_NE(nullptr, chain) << directional::geometry::region_quad_chain_stage_name(
                                   std::get<RegionQuadChainFailure>(result).stage)
                            << ' ' << std::get<RegionQuadChainFailure>(result).reason;
  EXPECT_TRUE(chain->domains == *domains);
  EXPECT_TRUE(chain->triangulations == inputs->triangulations);
  ASSERT_EQ(maps->size(), chain->maps.size());
  for (std::size_t r = 0U; r < maps->size(); ++r) {
    const auto *map = std::get_if<RegionSquareMap>(&(*maps)[r]);
    ASSERT_NE(nullptr, map);
    EXPECT_TRUE(chain->maps[r] == *map) << "region " << r;
  }
  EXPECT_TRUE(chain->supports == *supports);
  EXPECT_TRUE(chain->seams == *seams);
  EXPECT_TRUE(chain->complex == *complex);
  EXPECT_EQ(expectedMesh->vertices, chain->mesh.vertices);
  EXPECT_EQ(expectedMesh->quads, chain->mesh.quads);
  ASSERT_EQ(expectedMesh->vertexPositions.rows(), chain->mesh.vertexPositions.rows());
  ASSERT_EQ(expectedMesh->vertexPositions.cols(), chain->mesh.vertexPositions.cols());
  for (Eigen::Index v = 0; v < expectedMesh->vertexPositions.rows(); ++v) {
    for (Eigen::Index c = 0; c < expectedMesh->vertexPositions.cols(); ++c) {
      ASSERT_EQ(std::bit_cast<std::uint64_t>(expectedMesh->vertexPositions(v, c)),
                std::bit_cast<std::uint64_t>(chain->mesh.vertexPositions(v, c)))
          << "vertex " << v << " coordinate " << c;
    }
  }
  EXPECT_TRUE(chain->admitted ==
              plus(plus(plus(demands->fragments, demands->triangulation), demands->aggregate),
                   std::get<QuadAssemblyResources>(directional::geometry::seam_mesh_resources(
                       std::get<directional::geometry::SeamMeshShape>(
                           directional::geometry::region_seam_mesh_shape(
                               sphere_plan(), inputs->schedules, inputs->sides, *supports))))));
}

// Every certified seam contributes one seam edge per ordinal of its span, and
// each seam edge is the shared edge of exactly the two quads it names.
TEST(RegionQuadMeshChain, SphereSeamEdgesAreTheEdgesOfEveryCertifiedSeam) {
  const auto inputs = sphere_region_inputs();
  const auto supports = sphere_support_list();
  const auto *complex = sphere_complex();
  ASSERT_TRUE(inputs && supports && complex);
  const auto certified = certify_sphere_seams(inputs->schedules, inputs->sides, *supports);
  const auto *seams = std::get_if<std::vector<CertifiedSeam>>(&certified);
  ASSERT_NE(nullptr, seams);
  std::size_t expected = 0U;
  for (const CertifiedSeam &seam : *seams) {
    const auto count = seam.count.to_size();
    ASSERT_TRUE(count.has_value());
    expected += *count;
  }
  ASSERT_GT(expected, 0U);
  EXPECT_EQ(expected, complex->seamEdges.size());
  for (const directional::geometry::AssembledSeamEdge &edge : complex->seamEdges) {
    EXPECT_LT(edge.vertices[0], edge.vertices[1]);
    EXPECT_NE(edge.quadSides[0].first, edge.quadSides[1].first);
    for (const auto &[quad, corner] : edge.quadSides) {
      ASSERT_LT(quad, complex->quads.size());
      ASSERT_LT(corner, 4U);
      const auto &q = complex->quads[quad];
      const std::size_t a = q[corner];
      const std::size_t b = q[(corner + 1U) % 4U];
      EXPECT_EQ(edge.vertices, (std::array<std::size_t, 2>{std::min(a, b), std::max(a, b)}));
    }
  }
}

// A budget that admits the stages before X but not X stops the chain at X
// with the summed admission's typed refusal naming X, and `completed` holds
// exactly the stages before X. Each budget is the exact sum of the earlier
// stages' demands, computed here from the staged functions, so X's admission
// must refuse it. This detects a removed check (the chain would run on, since
// each stage's own entry admission uses the default budget, and return
// products) and a wrong or untyped refusal. It does not detect a check moved
// after X's allocation but before X is recorded complete: that the check
// precedes the allocation is established by static review of
// build_region_quad_mesh, where each admission precedes its stage's call,
// not by this test.
TEST(RegionQuadMeshChain, RefusesEachStageBeforeItRunsWhenTheBudgetIsShort) {
  const auto inputs = sphere_region_inputs();
  const auto *domains = std::get_if<std::vector<RegionFillDomain>>(&sphere_fill_fragments());
  ASSERT_TRUE(inputs.has_value() && domains != nullptr);
  const auto demands = sphere_stage_demands(*inputs, *domains, true);
  ASSERT_TRUE(demands.has_value());
  using Stage = RegionQuadChainStage;
  const auto expect_refused = [&](const QuadAssemblyResources &budget, const Stage stage,
                                  const ResourceAdmissionStage admissionStage,
                                  const std::vector<Stage> &completed) {
    const auto result = sphere_region_quad_chain(budget);
    const auto *failure = std::get_if<RegionQuadChainFailure>(&result);
    ASSERT_NE(nullptr, failure) << "stage " << directional::geometry::region_quad_chain_stage_name(stage);
    EXPECT_EQ(stage, failure->stage);
    EXPECT_TRUE(failure->admission == refused_at(admissionStage,
                                                 ResourceAdmissionFailure::BudgetExceeded));
    EXPECT_EQ(completed, failure->completed);
  };
  auto shortOfFragments = demands->fragments;
  --shortOfFragments.vertices;
  expect_refused(shortOfFragments, Stage::Fragments, ResourceAdmissionStage::Fragments,
                 {Stage::Schedules, Stage::CornerSides});
  expect_refused(demands->fragments, Stage::Triangulation, ResourceAdmissionStage::Triangulation,
                 {Stage::Schedules, Stage::CornerSides, Stage::Fragments});
  expect_refused(plus(demands->fragments, demands->triangulation), Stage::SquareMaps,
                 ResourceAdmissionStage::Aggregate,
                 {Stage::Schedules, Stage::CornerSides, Stage::Fragments, Stage::Triangulation});
}

namespace {

// The sphere's seam and mesh demand, from the staged functions on the built
// schedules, corner sides and quad supports.
std::optional<QuadAssemblyResources> sphere_seam_mesh_demand(
    const SphereRegionInputs &inputs, const std::vector<RegionQuadSupport> &supports) {
  const auto shape = directional::geometry::region_seam_mesh_shape(
      sphere_plan(), inputs.schedules, inputs.sides, supports);
  const auto *seamMeshShape = std::get_if<directional::geometry::SeamMeshShape>(&shape);
  if (seamMeshShape == nullptr) return std::nullopt;
  const auto demand = directional::geometry::seam_mesh_resources(*seamMeshShape);
  const auto *need = std::get_if<QuadAssemblyResources>(&demand);
  return need != nullptr ? std::optional{*need} : std::nullopt;
}

} // namespace

// A non-vacuity lower-bound check on the built sphere: the seam and mesh
// demand is at least one position row and one id per mesh vertex plus one
// record per seam, one quad per mesh quad, and one count per seam. It does
// not establish soundness term by term; that rests on the static derivation
// in seam_mesh_resources, which cites each allocation.
TEST(QuadAssemblyResourceAdmission, SeamMeshDemandBoundsTheBuiltSeamsAndMesh) {
  const auto inputs = sphere_region_inputs();
  const auto supports = sphere_support_list();
  const auto *complex = sphere_complex();
  ASSERT_TRUE(inputs && supports && complex);
  const auto certified = certify_sphere_seams(inputs->schedules, inputs->sides, *supports);
  const auto *seams = std::get_if<std::vector<CertifiedSeam>>(&certified);
  ASSERT_NE(nullptr, seams);
  const auto mesh =
      directional::geometry::assembled_quad_mesh(*complex, prescribed_sphere_run().mesh.V);
  ASSERT_TRUE(mesh.has_value());
  const auto demand = sphere_seam_mesh_demand(*inputs, *supports);
  ASSERT_TRUE(demand.has_value());
  EXPECT_GE(demand->vertices,
            2U * static_cast<std::size_t>(mesh->vertexPositions.rows()) + seams->size());
  EXPECT_GE(demand->quads, mesh->quads.size());
  EXPECT_GE(demand->exactNumbers, seams->size());
  EXPECT_EQ(0U, demand->triangles);
}

// The fourth stage is admitted after the aggregate against the same budget.
// A budget of exactly the first three stages' demands refuses it, typed as
// the seams-and-mesh stage, and leaves the admitted total and stage count as
// they were; the exact four-stage budget admits it; asked for first, it is
// refused as out of order with nothing admitted. Fails if a refusal records
// its demand or count, if the stage skips the order check, or if the refusal
// names another stage.
TEST(QuadAssemblyResourceAdmission, SeamMeshRefusalLeavesTheAdmittedTotalUnchanged) {
  const auto inputs = sphere_region_inputs();
  const auto *domains = std::get_if<std::vector<RegionFillDomain>>(&sphere_fill_fragments());
  const auto supports = sphere_support_list();
  ASSERT_TRUE(inputs.has_value() && domains != nullptr && supports.has_value());
  const auto demands = sphere_stage_demands(*inputs, *domains, true);
  const auto seamMesh = sphere_seam_mesh_demand(*inputs, *supports);
  ASSERT_TRUE(demands.has_value() && seamMesh.has_value());
  const auto threeStages =
      plus(plus(demands->fragments, demands->triangulation), demands->aggregate);
  const auto fourStages = plus(threeStages, *seamMesh);
  const auto admit_first_three = [&](StagedResourceAdmission &admission) {
    ASSERT_FALSE(admission.admit_fragments(sphere_source_face_count(), sphere_plan()).has_value());
    ASSERT_FALSE(admission
                     .admit_triangulation(sphere_plan(), sphere_baseline(), inputs->schedules,
                                          inputs->sides, *domains)
                     .has_value());
    ASSERT_FALSE(
        admission.admit_aggregate(inputs->sides, inputs->triangulations, true).has_value());
  };
  {
    StagedResourceAdmission admission(threeStages);
    admit_first_three(admission);
    EXPECT_TRUE(admission.admitted() == threeStages);
    EXPECT_EQ(3U, admission.admitted_stages());
    EXPECT_TRUE(admission.admit_seams_and_mesh(sphere_plan(), inputs->schedules, inputs->sides,
                                               *supports) ==
                refused_at(ResourceAdmissionStage::SeamsAndMesh,
                           ResourceAdmissionFailure::BudgetExceeded));
    EXPECT_TRUE(admission.admitted() == threeStages);
    EXPECT_EQ(3U, admission.admitted_stages());
  }
  {
    StagedResourceAdmission admission(fourStages);
    admit_first_three(admission);
    EXPECT_FALSE(admission
                     .admit_seams_and_mesh(sphere_plan(), inputs->schedules, inputs->sides,
                                           *supports)
                     .has_value());
    EXPECT_TRUE(admission.admitted() == fourStages);
    EXPECT_EQ(4U, admission.admitted_stages());
  }
  {
    StagedResourceAdmission admission;
    EXPECT_TRUE(admission.admitted() == QuadAssemblyResources{});
    EXPECT_EQ(0U, admission.admitted_stages());
    EXPECT_TRUE(admission.admit_seams_and_mesh(sphere_plan(), inputs->schedules, inputs->sides,
                                               *supports) ==
                refused_at(ResourceAdmissionStage::SeamsAndMesh,
                           ResourceAdmissionFailure::InputMismatch));
    EXPECT_TRUE(admission.admitted() == QuadAssemblyResources{});
    EXPECT_EQ(0U, admission.admitted_stages());
  }
}

// A chain budget of exactly the first three stages' demands stops the chain
// at the seams with the seams-and-mesh admission's typed refusal, and
// `completed` ends at the quad supports. Fails if the check is removed (the
// chain would complete: the seams have no entry admission of their own) or if
// the refusal names another stage. That the check precedes
// certify_seam_reciprocity is established by static review of
// build_region_quad_mesh, not by this test.
TEST(RegionQuadMeshChain, RefusesSeamsAndMeshWhenTheBudgetCoversOnlyTheEarlierStages) {
  const auto inputs = sphere_region_inputs();
  const auto *domains = std::get_if<std::vector<RegionFillDomain>>(&sphere_fill_fragments());
  ASSERT_TRUE(inputs.has_value() && domains != nullptr);
  const auto demands = sphere_stage_demands(*inputs, *domains, true);
  ASSERT_TRUE(demands.has_value());
  const auto result = sphere_region_quad_chain(
      plus(plus(demands->fragments, demands->triangulation), demands->aggregate));
  const auto *failure = std::get_if<RegionQuadChainFailure>(&result);
  ASSERT_NE(nullptr, failure);
  using Stage = RegionQuadChainStage;
  EXPECT_EQ(Stage::Seams, failure->stage);
  EXPECT_TRUE(failure->admission == refused_at(ResourceAdmissionStage::SeamsAndMesh,
                                               ResourceAdmissionFailure::BudgetExceeded));
  EXPECT_EQ((std::vector<Stage>{Stage::Schedules, Stage::CornerSides, Stage::Fragments,
                                Stage::Triangulation, Stage::SquareMaps, Stage::Discs,
                                Stage::QuadSupports}),
            failure->completed);
}

// At exactly the four-stage budget the sphere chain completes, its seams,
// complex and mesh equal the stage-by-stage composition (the mesh bit for
// bit), and it admits exactly the four-stage sum. Fails if the chain admits
// the fourth stage twice or with a larger demand (the exact budget would
// refuse it), or not at all (the admitted total would fall short).
TEST(RegionQuadMeshChain, SphereChainCompletesAtTheExactFourStageBudget) {
  const auto inputs = sphere_region_inputs();
  const auto *domains = std::get_if<std::vector<RegionFillDomain>>(&sphere_fill_fragments());
  const auto supports = sphere_support_list();
  const auto *complex = sphere_complex();
  ASSERT_TRUE(inputs && domains && supports && complex);
  const auto demands = sphere_stage_demands(*inputs, *domains, true);
  const auto seamMesh = sphere_seam_mesh_demand(*inputs, *supports);
  ASSERT_TRUE(demands.has_value() && seamMesh.has_value());
  const auto fourStages =
      plus(plus(plus(demands->fragments, demands->triangulation), demands->aggregate), *seamMesh);
  const auto certified = certify_sphere_seams(inputs->schedules, inputs->sides, *supports);
  const auto *seams = std::get_if<std::vector<CertifiedSeam>>(&certified);
  ASSERT_NE(nullptr, seams);
  const auto expectedMesh =
      directional::geometry::assembled_quad_mesh(*complex, prescribed_sphere_run().mesh.V);
  ASSERT_TRUE(expectedMesh.has_value());

  const auto result = sphere_region_quad_chain(fourStages);
  const auto *chain = std::get_if<RegionQuadChainProducts>(&result);
  ASSERT_NE(nullptr, chain) << directional::geometry::region_quad_chain_stage_name(
                                   std::get<RegionQuadChainFailure>(result).stage);
  EXPECT_TRUE(chain->admitted == fourStages);
  EXPECT_TRUE(chain->seams == *seams);
  EXPECT_TRUE(chain->complex == *complex);
  EXPECT_EQ(expectedMesh->vertices, chain->mesh.vertices);
  EXPECT_EQ(expectedMesh->quads, chain->mesh.quads);
  ASSERT_EQ(expectedMesh->vertexPositions.rows(), chain->mesh.vertexPositions.rows());
  ASSERT_EQ(expectedMesh->vertexPositions.cols(), chain->mesh.vertexPositions.cols());
  for (Eigen::Index v = 0; v < expectedMesh->vertexPositions.rows(); ++v) {
    for (Eigen::Index c = 0; c < expectedMesh->vertexPositions.cols(); ++c) {
      ASSERT_EQ(std::bit_cast<std::uint64_t>(expectedMesh->vertexPositions(v, c)),
                std::bit_cast<std::uint64_t>(chain->mesh.vertexPositions(v, c)))
          << "vertex " << v << " coordinate " << c;
    }
  }
}

namespace {

using directional::geometry::RegionQuadChainOutcomeKind;

// Every name a failure-reason name function returns over the whole range of
// its enum's underlying values, sorted; "unknown" is the out-of-range name.
template <typename Enum, typename NameOf>
std::vector<std::string> emitted_reason_names(const NameOf &name_of) {
  std::vector<std::string> names;
  for (int value = 0; value < 256; ++value) {
    const std::string name = name_of(static_cast<Enum>(value));
    if (name != "unknown") names.push_back(name);
  }
  std::sort(names.begin(), names.end());
  return names;
}

std::vector<std::string> sorted_names(std::vector<std::string> names) {
  std::sort(names.begin(), names.end());
  return names;
}

} // namespace

// Every reason each chain stage can carry, read from the stages' own
// failure-reason name functions over their whole enum ranges (plus the
// chain's own names for the disc and mesh stages), maps to the declared
// outcome: NotApplicable exactly for the listed domain declines, Rejected
// otherwise, with stage, reason and region kept. Fails if a stage gains or
// loses a reason without this list being updated, if a domain decline is
// dropped from or added to the classifier, or if the outcome loses the
// failure's stage, reason or region.
TEST(RegionQuadMeshChain, ClassifiesEveryStageReasonAsTheDeclaredOutcome) {
  namespace g = directional::geometry;
  using Stage = RegionQuadChainStage;
  struct StageReasons {
    Stage stage;
    std::vector<std::string> emitted;
    std::vector<std::string> expected;
    std::vector<std::string> notApplicable;
  };
  const std::vector<StageReasons> table{
      {Stage::Schedules,
       emitted_reason_names<g::RegionBoundaryScheduleFailureReason>(
           g::region_boundary_schedule_failure_reason_name),
       {"topology-plan-mismatch", "arc-not-scheduled", "incidence-not-found"},
       {}},
      {Stage::CornerSides,
       emitted_reason_names<g::RegionCornerSidesFailureReason>(
           g::region_corner_sides_failure_reason_name),
       {"topology-plan-mismatch", "network-mismatch", "unsupported-arc-kind",
        "unsupported-contact-node", "port-not-found", "turning-not-four-quarter-turns",
        "rail-node-incidences", "rail-node-different-rails", "rail-node-field-corner",
        "rail-node-feature-vertex", "rail-node-singular-vertex", "cut-junction-incidences",
        "cut-junction-vertex-unknown", "cut-junction-singular-vertex",
        "cut-junction-field-corner", "cut-junction-feature-vertex"},
       {"unsupported-arc-kind", "unsupported-contact-node", "turning-not-four-quarter-turns",
        "rail-node-incidences", "rail-node-different-rails", "rail-node-field-corner",
        "rail-node-feature-vertex", "rail-node-singular-vertex", "cut-junction-incidences",
        "cut-junction-vertex-unknown", "cut-junction-singular-vertex",
        "cut-junction-field-corner", "cut-junction-feature-vertex"}},
      {Stage::Fragments,
       emitted_reason_names<g::RegionFillFragmentsFailureReason>(
           g::region_fill_fragments_failure_reason_name),
       {"source-index-unavailable", "piece-point-not-on-carrier", "face-graph-not-planar",
        "face-graph-disconnected", "fragment-not-simple", "fragment-region-ambiguous",
        "fragment-not-listed-by-region", "region-face-without-fragment", "arc-piece-not-covered",
        "arc-piece-overlap"},
       {}},
      {Stage::Triangulation,
       emitted_reason_names<g::RegionFillTriangulationFailureReason>(
           g::region_fill_triangulation_failure_reason_name),
       {"no-corner-sides", "input-mismatch", "breakpoint-not-on-region-boundary",
        "fragment-not-triangulable", "boundary-not-one-cycle", "dividing-edge-on-one-side",
        "work-limit-exceeded"},
       {"no-corner-sides"}},
      {Stage::SquareMaps,
       emitted_reason_names<g::RegionSquareMapFailureReason>(
           g::region_square_map_failure_reason_name),
       {"input-mismatch", "boundary-not-homeomorphic", "singular-system",
        "image-not-strictly-positive", "work-limit-exceeded", "resource-budget-exceeded",
        "degenerate-source-neighbourhood"},
       {}},
      {Stage::QuadSupports,
       emitted_reason_names<g::QuadVertexSupportFailureReason>(
           g::quad_vertex_support_failure_reason_name),
       {"input-mismatch", "missing-location", "ambiguous-location", "boundary-not-conforming",
        "work-limit-exceeded", "schedule-inconsistent", "inside-several-images",
        "resource-budget-exceeded", "lifted-quad-not-positive", "lifted-quad-self-intersecting",
        "interior-snap-on-boundary", "interior-snap-coincident"},
       {}},
      {Stage::Seams,
       emitted_reason_names<g::SeamReciprocityFailureReason>(
           g::seam_reciprocity_failure_reason_name),
       {"input-mismatch", "missing-reciprocal-occurrence", "duplicate-occurrence",
        "orientation-not-opposite", "count-mismatch", "seam-point-mismatch",
        "missing-expected-seam", "wrong-owner", "under-consumed-side"},
       {}},
      {Stage::Assembly,
       emitted_reason_names<g::QuadComplexAssemblyFailureReason>(
           g::quad_complex_assembly_failure_reason_name),
       {"input-mismatch", "identified-points-differ", "open-or-non-manifold-edge",
        "inconsistent-orientation", "disconnected", "work-limit-exceeded",
        "origin-not-exactly-once", "resource-budget-exceeded"},
       {}},
      {Stage::Mesh,
       emitted_reason_names<g::RegionQuadSeparationFailureReason>(
           g::region_quad_separation_failure_reason_name),
       {"input-mismatch", "work-limit-exceeded", "quads-intersect"},
       {}},
  };
  // The disc stage's names: the quadrangulation's, plus the chain's own.
  auto discNames = emitted_reason_names<g::FourSidedDiscQuadrangulationFailure>(
      g::four_sided_disc_quadrangulation_failure_name);
  EXPECT_EQ(sorted_names({"odd-boundary", "non-positive-side", "side-beyond-size-bound",
                          "outside-construction-domain", "resource-budget-exceeded"}),
            discNames);
  discNames.push_back("input-mismatch");
  discNames.push_back("count-overflow");
  const std::vector<std::string> discDeclines{"outside-construction-domain", "odd-boundary",
                                              "non-positive-side", "side-beyond-size-bound"};

  const auto region = directional::authority::NetworkRegionId::from_index(3, 8U).value();
  const auto expect_outcome = [&](const Stage stage, const std::string &reason,
                                  const bool notApplicable) {
    RegionQuadChainFailure failure;
    failure.stage = stage;
    failure.reason = reason.c_str();
    failure.region = region;
    const auto outcome = g::classify_region_quad_chain_failure(failure);
    EXPECT_EQ(notApplicable ? RegionQuadChainOutcomeKind::NotApplicable
                            : RegionQuadChainOutcomeKind::Rejected,
              outcome.kind)
        << g::region_quad_chain_stage_name(stage) << ' ' << reason;
    EXPECT_EQ(stage, outcome.stage);
    EXPECT_EQ(reason, std::string(outcome.reason));
    EXPECT_TRUE(outcome.region == std::optional{region});
    EXPECT_FALSE(outcome.admission.has_value());
  };
  std::size_t declines = 0U;
  for (const auto &entry : table) {
    EXPECT_EQ(sorted_names(entry.expected), entry.emitted)
        << g::region_quad_chain_stage_name(entry.stage);
    for (const std::string &reason : entry.emitted) {
      const bool notApplicable = std::find(entry.notApplicable.begin(), entry.notApplicable.end(),
                                           reason) != entry.notApplicable.end();
      declines += notApplicable ? 1U : 0U;
      expect_outcome(entry.stage, reason, notApplicable);
    }
  }
  for (const std::string &reason : discNames) {
    const bool notApplicable =
        std::find(discDeclines.begin(), discDeclines.end(), reason) != discDeclines.end();
    declines += notApplicable ? 1U : 0U;
    expect_outcome(Stage::Discs, reason, notApplicable);
  }
  expect_outcome(Stage::Mesh, "mesh-unavailable", false);
  EXPECT_EQ(18U, declines) << "every listed domain decline is emitted by its stage";

  // Never NotApplicable: a decline name at another stage, an unlisted name,
  // and a missing reason.
  expect_outcome(Stage::CornerSides, "no-corner-sides", false);
  expect_outcome(Stage::QuadSupports, "odd-boundary", false);
  expect_outcome(Stage::Triangulation, "unsupported-arc-kind", false);
  expect_outcome(Stage::CornerSides, "unsupported-arc-kind-extra", false);
  RegionQuadChainFailure missing;
  missing.stage = Stage::Discs;
  missing.reason = nullptr;
  EXPECT_EQ(RegionQuadChainOutcomeKind::Rejected,
            g::classify_region_quad_chain_failure(missing).kind);
}

// Every admission refusal (each admission stage at the chain stage that
// reports it, each failure) is Rejected and keeps its typed refusal, even
// when its reason text matches a domain decline. Fails if an admission
// refusal is classified by its reason text, loses its admission stage or
// failure, or if the admission enums gain an unlisted value.
TEST(RegionQuadMeshChain, ClassifiesEveryAdmissionRefusalAsRejectedWithItsStage) {
  namespace g = directional::geometry;
  using Stage = RegionQuadChainStage;
  EXPECT_EQ(sorted_names({"count-overflow", "budget-exceeded", "input-mismatch"}),
            emitted_reason_names<ResourceAdmissionFailure>(g::resource_admission_failure_name));
  EXPECT_EQ(sorted_names({"fragments", "triangulation", "aggregate", "seams-and-mesh"}),
            emitted_reason_names<ResourceAdmissionStage>(g::resource_admission_stage_name));
  const std::vector<std::pair<ResourceAdmissionStage, Stage>> reported{
      {ResourceAdmissionStage::Fragments, Stage::Fragments},
      {ResourceAdmissionStage::Triangulation, Stage::Triangulation},
      {ResourceAdmissionStage::Aggregate, Stage::SquareMaps},
      {ResourceAdmissionStage::SeamsAndMesh, Stage::Seams}};
  for (const auto &[admissionStage, stage] : reported) {
    for (const auto failure :
         {ResourceAdmissionFailure::BudgetExceeded, ResourceAdmissionFailure::CountOverflow,
          ResourceAdmissionFailure::InputMismatch}) {
      RegionQuadChainFailure refused;
      refused.stage = stage;
      refused.admission = StagedAdmissionRefusal{admissionStage, failure};
      refused.reason = g::resource_admission_failure_name(failure);
      const auto outcome = g::classify_region_quad_chain_failure(refused);
      EXPECT_EQ(RegionQuadChainOutcomeKind::Rejected, outcome.kind);
      EXPECT_EQ(stage, outcome.stage);
      EXPECT_TRUE(outcome.admission == refused_at(admissionStage, failure));
      EXPECT_EQ(std::string(g::resource_admission_failure_name(failure)),
                std::string(outcome.reason));
      EXPECT_FALSE(outcome.region.has_value());
    }
  }
  RegionQuadChainFailure declineText;
  declineText.stage = Stage::Discs;
  declineText.admission =
      StagedAdmissionRefusal{ResourceAdmissionStage::Aggregate,
                             ResourceAdmissionFailure::BudgetExceeded};
  declineText.reason = "odd-boundary";
  EXPECT_EQ(RegionQuadChainOutcomeKind::Rejected,
            g::classify_region_quad_chain_failure(declineText).kind);
}

// The sphere chain's refusal at a budget of exactly the first three stages'
// demands classifies as Rejected, carrying the seams-and-mesh admission
// refusal at the seams stage. Fails if a real admission refusal is not
// carried into the outcome or is classified as a decline.
TEST(RegionQuadMeshChain, ClassifiesTheSphereSeamsAndMeshRefusalAsRejected) {
  const auto inputs = sphere_region_inputs();
  const auto *domains = std::get_if<std::vector<RegionFillDomain>>(&sphere_fill_fragments());
  ASSERT_TRUE(inputs.has_value() && domains != nullptr);
  const auto demands = sphere_stage_demands(*inputs, *domains, true);
  ASSERT_TRUE(demands.has_value());
  const auto result = sphere_region_quad_chain(
      plus(plus(demands->fragments, demands->triangulation), demands->aggregate));
  const auto *failure = std::get_if<RegionQuadChainFailure>(&result);
  ASSERT_NE(nullptr, failure);
  const auto outcome = directional::geometry::classify_region_quad_chain_failure(*failure);
  EXPECT_EQ(RegionQuadChainOutcomeKind::Rejected, outcome.kind);
  EXPECT_EQ(RegionQuadChainStage::Seams, outcome.stage);
  EXPECT_TRUE(outcome.admission == refused_at(ResourceAdmissionStage::SeamsAndMesh,
                                              ResourceAdmissionFailure::BudgetExceeded));
}

namespace {

// The sphere chain at the full resource budget, built once per process.
const RegionQuadChainProducts *sphere_chain_products() {
  static const directional::geometry::RegionQuadChainResult result =
      sphere_region_quad_chain(directional::geometry::kQuadAssemblyResourceBudget);
  return std::get_if<RegionQuadChainProducts>(&result);
}

// The source vertex indices of an exact point's support.
std::vector<std::size_t> exact_support_vertices(
    const directional::authority::ExactSourcePoint &point) {
  if (const auto *vertex = std::get_if<directional::authority::SourceVertexId>(&point)) {
    return {vertex->index()};
  }
  if (const auto *edge = std::get_if<directional::authority::ExactSourceEdgePoint>(&point)) {
    return {edge->edge.first().index(), edge->edge.second().index()};
  }
  const auto &face = std::get<directional::authority::ExactSourceFacePoint>(point);
  return {face.face.vertices()[0].index(), face.face.vertices()[1].index(),
          face.face.vertices()[2].index()};
}

// The support an exact point names, read independently of the conversion.
directional::authority::SourceSupport exact_point_support(
    const directional::authority::ExactSourcePoint &point) {
  if (const auto *vertex = std::get_if<directional::authority::SourceVertexId>(&point)) {
    return directional::authority::SourceVertexSupport{*vertex};
  }
  if (const auto *edge = std::get_if<directional::authority::ExactSourceEdgePoint>(&point)) {
    return directional::authority::SourceEdgeSupport{edge->edge};
  }
  return directional::authority::SourceFaceInteriorSupport{
      std::get<directional::authority::ExactSourceFacePoint>(point).face};
}

// Whether a provenance point's weights, applied to its face row's corners in
// row order, give its position. Weights left in the sorted key order fail it
// on a row whose corners are not in ascending vertex order.
bool weights_give_position(const Eigen::MatrixXd &V, const Eigen::MatrixXi &F,
                           const directional::geometry::SurfacePoint &point) {
  if (point.face < 0 || point.face >= F.rows()) return false;
  Eigen::Vector3d sum = Eigen::Vector3d::Zero();
  for (int corner = 0; corner < 3; ++corner) {
    sum += point.barycentric(corner) * V.row(F(point.face, corner)).transpose();
  }
  const double scale = std::max(1.0, point.position.cwiseAbs().maxCoeff());
  return (sum - point.position).cwiseAbs().maxCoeff() <= 1.0e-12 * scale;
}

// Source authority over hand-built faces with the given per-face labels.
std::optional<directional::geometry::SourceTopologyRegions> labelled_regions(
    const Eigen::MatrixXi &F, std::vector<int> components, std::vector<int> sheets) {
  directional::geometry::SurfaceCellTracingOptions options;
  options.sourceFaceComponents = std::move(components);
  options.sourceFaceSheets = std::move(sheets);
  return directional::geometry::surface_cell_tracing_detail::build_source_topology_regions(
      F, options);
}

directional::authority::FieldExactRational exact_ratio(const std::int64_t numerator,
                                                       const std::int64_t denominator) {
  return directional::authority::FieldExactRational::from_ratio(numerator, denominator).value();
}

directional::authority::SourceVertexId source_vertex(const std::size_t index,
                                                     const std::size_t extent) {
  return directional::authority::SourceVertexId::from_index(
             static_cast<std::int64_t>(index), extent)
      .value();
}

// A complex holding the given points and no quads, with its mesh. Point i
// stands for local vertex i of one region, as every assembled vertex stands
// for at least one region-local vertex.
struct PointComplex {
  AssembledQuadComplex complex;
  directional::geometry::PureQuadMesh mesh;
};

std::optional<PointComplex> point_complex(
    const std::vector<directional::authority::ExactSourcePoint> &points,
    const Eigen::MatrixXd &V) {
  PointComplex built;
  const auto region = directional::authority::NetworkRegionId::from_index(0, 1U).value();
  for (std::size_t i = 0U; i < points.size(); ++i) {
    built.complex.vertices.push_back({points[i], {{region, i}}});
  }
  auto mesh = directional::geometry::assembled_quad_mesh(built.complex, V);
  if (!mesh) return std::nullopt;
  built.mesh = std::move(*mesh);
  return built;
}

std::string provenance_refusal(const directional::geometry::AssembledMeshProvenanceResult &result) {
  const auto *failure =
      std::get_if<directional::geometry::AssembledMeshProvenanceFailure>(&result);
  if (failure == nullptr) return "produced";
  return std::string(directional::geometry::assembled_mesh_provenance_failure_reason_name(
             failure->reason)) +
         " at " + (failure->vertex ? std::to_string(*failure->vertex) : std::string("-"));
}

} // namespace

// Two triangles 0-1-2 and 0-2-3 over the unit square share edge (0, 2). The
// complex has a face point on each triangle (vertices 0 and 1) and an edge
// point on the shared edge (vertex 2); the point on the edge has rows in both
// triangles.
std::optional<PointComplex> shared_edge_complex(const Eigen::MatrixXd &square) {
  namespace a = directional::authority;
  const auto first = a::SourceFaceTopologyKey::make(
                         {source_vertex(0, 4), source_vertex(1, 4), source_vertex(2, 4)})
                         .value();
  const auto second = a::SourceFaceTopologyKey::make(
                          {source_vertex(0, 4), source_vertex(2, 4), source_vertex(3, 4)})
                          .value();
  const auto sharedEdge =
      a::SourceEdgeTopologyKey::make(source_vertex(0, 4), source_vertex(2, 4)).value();
  return point_complex(
      {a::ExactSourceFacePoint{first, {exact_ratio(1, 3), exact_ratio(1, 3), exact_ratio(1, 3)}},
       a::ExactSourceFacePoint{second, {exact_ratio(1, 3), exact_ratio(1, 3), exact_ratio(1, 3)}},
       a::ExactSourceEdgePoint{sharedEdge, exact_ratio(1, 2)}},
      square);
}

// A point whose rows differ in sheet across a sharp edge passes the row rule.
// With no quad at the point, its occurrences cannot be bound, which is the
// refusal that follows. Fails if the sharp edge does not excuse the difference
// (AmbiguousSourceSheet), or if the binding is not reached.
TEST(AssembledQuadMeshProvenance, SharpEdgeRowsMayDifferAcrossASharpEdge) {
  namespace g = directional::geometry;
  namespace a = directional::authority;
  Eigen::MatrixXd square(4, 3);
  square << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi twoFaces(2, 3);
  twoFaces << 0, 1, 2, 0, 2, 3;
  const auto shared = shared_edge_complex(square);
  ASSERT_TRUE(shared.has_value());
  const auto sheets = labelled_regions(twoFaces, {0, 0}, {0, 1});
  ASSERT_TRUE(sheets.has_value());
  const auto sharedEdge =
      a::SourceEdgeTopologyKey::make(source_vertex(0, 4), source_vertex(2, 4)).value();
  const std::set<a::SourceEdgeTopologyKey> sharp{sharedEdge};
  EXPECT_EQ("corner-band-unresolved at 2",
            provenance_refusal(g::assembled_mesh_source_provenance(
                shared->mesh, shared->complex, square, twoFaces, *sheets, &sharp)));
}

// The same rows, when the shared edge is not a sharp edge, are the old
// AmbiguousSourceSheet refusal at the edge point. Fails if a sharp edge
// elsewhere excuses a difference across a different edge.
TEST(AssembledQuadMeshProvenance, RowsDifferingAcrossANonSharpEdgeAreAmbiguous) {
  namespace g = directional::geometry;
  namespace a = directional::authority;
  Eigen::MatrixXd square(4, 3);
  square << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi twoFaces(2, 3);
  twoFaces << 0, 1, 2, 0, 2, 3;
  const auto shared = shared_edge_complex(square);
  ASSERT_TRUE(shared.has_value());
  const auto sheets = labelled_regions(twoFaces, {0, 0}, {0, 1});
  ASSERT_TRUE(sheets.has_value());
  const auto otherEdge =
      a::SourceEdgeTopologyKey::make(source_vertex(0, 4), source_vertex(1, 4)).value();
  const std::set<a::SourceEdgeTopologyKey> sharp{otherEdge};
  EXPECT_EQ("ambiguous-source-sheet at 2",
            provenance_refusal(g::assembled_mesh_source_provenance(
                shared->mesh, shared->complex, square, twoFaces, *sheets, &sharp)));
}

// Rows that differ in component lie in different components even when they
// form one fan across a sharp edge. Fails if the component check is lost.
TEST(AssembledQuadMeshProvenance, SharpEdgeRowsInDifferentComponentsAreRefused) {
  namespace g = directional::geometry;
  namespace a = directional::authority;
  Eigen::MatrixXd square(4, 3);
  square << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi twoFaces(2, 3);
  twoFaces << 0, 1, 2, 0, 2, 3;
  const auto shared = shared_edge_complex(square);
  ASSERT_TRUE(shared.has_value());
  const auto components = labelled_regions(twoFaces, {0, 1}, {0, 0});
  ASSERT_TRUE(components.has_value());
  const auto sharedEdge =
      a::SourceEdgeTopologyKey::make(source_vertex(0, 4), source_vertex(2, 4)).value();
  const std::set<a::SourceEdgeTopologyKey> sharp{sharedEdge};
  EXPECT_EQ("rows-across-components at 2",
            provenance_refusal(g::assembled_mesh_source_provenance(
                shared->mesh, shared->complex, square, twoFaces, *components, &sharp)));
}

// Two triangles 0-1-2 and 0-3-4 meet only at vertex 0, so the rows of that
// point share no edge: they are not one fan. Fails if disjoint rows are
// accepted at a point.
TEST(AssembledQuadMeshProvenance, SharpEdgeRowsThatAreNotOneFanAreRefused) {
  namespace g = directional::geometry;
  namespace a = directional::authority;
  Eigen::MatrixXd pentagon(5, 3);
  pentagon << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, -1.0, 0.0, 0.0, -1.0, -1.0, 0.0;
  Eigen::MatrixXi bowtie(2, 3);
  bowtie << 0, 1, 2, 0, 3, 4;
  const auto point = point_complex({a::ExactSourcePoint{source_vertex(0, 5)}}, pentagon);
  ASSERT_TRUE(point.has_value());
  const auto sheets = labelled_regions(bowtie, {0, 0}, {0, 1});
  ASSERT_TRUE(sheets.has_value());
  const auto sharedEdge =
      a::SourceEdgeTopologyKey::make(source_vertex(1, 5), source_vertex(2, 5)).value();
  const std::set<a::SourceEdgeTopologyKey> sharp{sharedEdge};
  EXPECT_EQ("rows-not-one-fan at 0",
            provenance_refusal(g::assembled_mesh_source_provenance(
                point->mesh, point->complex, pentagon, bowtie, *sheets, &sharp)));
}

// Three triangles around vertex 0, each in its own sheet, and the two shared
// edges at vertex 0 both sharp: the point lies in three bands, one more than
// the fan limit of two. Fails if the limit is lost or moved to another point.
TEST(AssembledQuadMeshProvenance, SharpEdgePointsInMoreThanTwoBandsAreRefused) {
  namespace g = directional::geometry;
  namespace a = directional::authority;
  Eigen::MatrixXd pentagon(5, 3);
  pentagon << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, -1.0, 0.0, 0.0, -1.0, -1.0, 0.0;
  Eigen::MatrixXi fan(3, 3);
  fan << 0, 1, 2, 0, 2, 3, 0, 3, 4;
  const auto point = point_complex({a::ExactSourcePoint{source_vertex(0, 5)}}, pentagon);
  ASSERT_TRUE(point.has_value());
  const auto sheets = labelled_regions(fan, {0, 0, 0}, {0, 1, 2});
  ASSERT_TRUE(sheets.has_value());
  const std::set<a::SourceEdgeTopologyKey> sharp{
      a::SourceEdgeTopologyKey::make(source_vertex(0, 5), source_vertex(2, 5)).value(),
      a::SourceEdgeTopologyKey::make(source_vertex(0, 5), source_vertex(3, 5)).value()};
  EXPECT_EQ("point-band-limit at 0",
            provenance_refusal(g::assembled_mesh_source_provenance(
                point->mesh, point->complex, pentagon, fan, *sheets, &sharp)));
}

// A quad whose corners at the edge point have no band in common. The quad is
// injected into the mesh, since the binding reads the mesh's quads only.
TEST(AssembledQuadMeshProvenance, SharpEdgeQuadWithNoCommonBandIsRefused) {
  namespace g = directional::geometry;
  namespace a = directional::authority;
  Eigen::MatrixXd square(4, 3);
  square << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi twoFaces(2, 3);
  twoFaces << 0, 1, 2, 0, 2, 3;
  auto shared = shared_edge_complex(square);
  ASSERT_TRUE(shared.has_value());
  const auto sheets = labelled_regions(twoFaces, {0, 0}, {0, 1});
  ASSERT_TRUE(sheets.has_value());
  const auto sharedEdge =
      a::SourceEdgeTopologyKey::make(source_vertex(0, 4), source_vertex(2, 4)).value();
  const std::set<a::SourceEdgeTopologyKey> sharp{sharedEdge};
  // Corners: band of vertex 0 (first triangle), the edge point, band of
  // vertex 1 (second triangle), the edge point: the first and third corners
  // share no band.
  shared->mesh.quads = {{0, 2, 1, 2}};
  EXPECT_EQ("corner-band-conflict at 2",
            provenance_refusal(g::assembled_mesh_source_provenance(
                shared->mesh, shared->complex, square, twoFaces, *sheets, &sharp)));
}

// A quad at the edge point whose corners share one band, with no canonical
// ordinal (the mesh has no quad lineage). Fails if the lineage is not required
// before the quad is bound.
TEST(AssembledQuadMeshProvenance, SharpEdgeQuadWithoutLineageIsRefused) {
  namespace g = directional::geometry;
  namespace a = directional::authority;
  Eigen::MatrixXd square(4, 3);
  square << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi twoFaces(2, 3);
  twoFaces << 0, 1, 2, 0, 2, 3;
  auto shared = shared_edge_complex(square);
  ASSERT_TRUE(shared.has_value());
  const auto sheets = labelled_regions(twoFaces, {0, 0}, {0, 1});
  ASSERT_TRUE(sheets.has_value());
  const auto sharedEdge =
      a::SourceEdgeTopologyKey::make(source_vertex(0, 4), source_vertex(2, 4)).value();
  const std::set<a::SourceEdgeTopologyKey> sharp{sharedEdge};
  shared->mesh.quads = {{0, 2, 0, 0}};
  EXPECT_EQ("quad-lineage-missing at 2",
            provenance_refusal(g::assembled_mesh_source_provenance(
                shared->mesh, shared->complex, square, twoFaces, *sheets, &sharp)));
}

// Every vertex of the sphere chain's mesh gets the provenance its exact
// source point fixes: a face row that contains the point's support (the
// point's own row for a face point), that row's component and sheet, weights
// that give the vertex position in row order, the chain's position bit for
// bit, squared distance zero, and SourceTriangle lineage that repeats the
// point and names the exact support, with that row's topology region and
// isolation sheet and at least one source chart from the ownership closure,
// and no quotient fields. Mesh ids, positions and quads are unchanged. Fails
// if a row that does not contain the support is chosen, if component or sheet
// come from another row, if weights are written in another corner order on a
// row whose order differs, if the position is re-derived from rounded
// weights, or if lineage disagrees with the provenance or the exact support.
// Consistency only: whether the sphere has face points whose key order
// differs from their row order is not asserted (the next test carries that).
TEST(AssembledQuadMeshProvenance, SphereChainVerticesCarryTheirExactSourcePoints) {
  namespace g = directional::geometry;
  const auto *chain = sphere_chain_products();
  ASSERT_NE(nullptr, chain);
  const auto &run = prescribed_sphere_run();
  const auto &snapshots = run.result.surfaceCellContext.productSnapshots;
  ASSERT_TRUE(snapshots.sourceTopologyRegions.has_value());
  const auto &regions = *snapshots.sourceTopologyRegions;
  const auto converted = g::assembled_mesh_source_provenance(
      chain->mesh, chain->complex, run.mesh.V, run.mesh.F, regions);
  const auto *mesh = std::get_if<g::PureQuadMesh>(&converted);
  ASSERT_NE(nullptr, mesh) << provenance_refusal(converted);
  const std::size_t count = chain->complex.vertices.size();
  ASSERT_GT(count, 0U);
  ASSERT_EQ(count, mesh->vertexProvenance.size());
  ASSERT_EQ(count, mesh->vertexLineage.size());
  EXPECT_EQ(chain->mesh.vertices, mesh->vertices);
  EXPECT_EQ(chain->mesh.quads, mesh->quads);
  EXPECT_TRUE(chain->mesh.vertexPositions == mesh->vertexPositions);
  const auto faceCount = static_cast<std::size_t>(run.mesh.F.rows());
  for (std::size_t v = 0U; v < count; ++v) {
    const auto &point = chain->complex.vertices[v].point;
    const g::SurfacePoint &provenance = mesh->vertexProvenance[v];
    ASSERT_TRUE(provenance.face >= 0 && provenance.face < run.mesh.F.rows()) << v;
    const auto row =
        directional::authority::SourceFaceId::from_index(provenance.face, faceCount).value();
    for (const std::size_t vertex : exact_support_vertices(point)) {
      bool contained = false;
      for (int corner = 0; corner < 3; ++corner) {
        contained = contained ||
                    run.mesh.F(provenance.face, corner) == static_cast<int>(vertex);
      }
      EXPECT_TRUE(contained) << v;
    }
    if (const auto *face = std::get_if<directional::authority::ExactSourceFacePoint>(&point)) {
      EXPECT_TRUE(regions.topology_for_row(row) == face->face) << v;
    }
    EXPECT_EQ(static_cast<int>(regions.component_for_row(row).index()), provenance.component) << v;
    EXPECT_EQ(static_cast<int>(regions.sheet_for_row(row).index()), provenance.sheet) << v;
    EXPECT_EQ(0.0, provenance.squaredDistance) << v;
    const Eigen::Vector3d chainPosition =
        chain->mesh.vertexPositions.row(static_cast<Eigen::Index>(v)).transpose();
    EXPECT_TRUE(provenance.position == chainPosition) << v;
    EXPECT_TRUE(weights_give_position(run.mesh.V, run.mesh.F, provenance)) << v;

    const g::PureQuadVertexLineage &lineage = mesh->vertexLineage[v];
    EXPECT_EQ(static_cast<int>(v), lineage.outputVertex);
    EXPECT_EQ(static_cast<int>(v), lineage.localVertex);
    EXPECT_EQ(g::PureQuadVertexLineageKind::SourceTriangle, lineage.kind);
    EXPECT_EQ(provenance.face, lineage.sourcePoint.face);
    EXPECT_TRUE(provenance.barycentric == lineage.sourcePoint.barycentric) << v;
    EXPECT_TRUE(provenance.position == lineage.sourcePoint.position) << v;
    EXPECT_EQ(chain->mesh.sourcePatch, lineage.sourcePatch);
    ASSERT_TRUE(lineage.sourceSupport.has_value()) << v;
    EXPECT_TRUE(*lineage.sourceSupport == exact_point_support(point)) << v;
    EXPECT_FALSE(lineage.sourceCharts.empty()) << v;
    EXPECT_TRUE(lineage.sourceTopologyRegions ==
                std::vector<directional::authority::TopologyRegionId>{regions.region_for_row(row)})
        << v;
    EXPECT_TRUE(lineage.sourceIsolationSheets ==
                std::vector<directional::authority::IsolationSheetId>{regions.sheet_for_row(row)})
        << v;
    EXPECT_FALSE(lineage.quotientClass.has_value()) << v;
    EXPECT_TRUE(lineage.sourceOccurrences.empty()) << v;
  }
}

// On a triangle whose row lists its corners as (2, 0, 1), a face point's
// weights are written in row order, not in the sorted key order (0, 1, 2) the
// exact point carries, and likewise for an edge point; a vertex point gets
// its unit weight at its own corner. The row-order weights give the exact
// position rounded once; the same weights in key order (the named falsifier)
// fail the position check that the sphere test applies.
TEST(AssembledQuadMeshProvenance, FacePointWeightsFollowTheFaceRowNotTheSortedKey) {
  namespace g = directional::geometry;
  namespace a = directional::authority;
  Eigen::MatrixXd V(3, 3);
  V << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi F(1, 3);
  F << 2, 0, 1;
  ASSERT_FALSE(F(0, 0) < F(0, 1) && F(0, 1) < F(0, 2));
  const auto regions = labelled_regions(F, {0}, {0});
  ASSERT_TRUE(regions.has_value());
  const auto key =
      a::SourceFaceTopologyKey::make({source_vertex(0, 3), source_vertex(1, 3), source_vertex(2, 3)})
          .value();
  const auto edge = a::SourceEdgeTopologyKey::make(source_vertex(0, 3), source_vertex(1, 3)).value();
  const std::vector<a::ExactSourcePoint> points{
      a::ExactSourceFacePoint{key, {exact_ratio(1, 2), exact_ratio(1, 3), exact_ratio(1, 6)}},
      a::ExactSourceEdgePoint{edge, exact_ratio(1, 4)}, source_vertex(2, 3)};
  for (const auto &point : points) ASSERT_TRUE(a::exact_source_point_is_canonical(point));
  const auto built = point_complex(points, V);
  ASSERT_TRUE(built.has_value());
  const auto converted =
      g::assembled_mesh_source_provenance(built->mesh, built->complex, V, F, *regions);
  const auto *mesh = std::get_if<g::PureQuadMesh>(&converted);
  ASSERT_NE(nullptr, mesh) << provenance_refusal(converted);
  ASSERT_EQ(3U, mesh->vertexProvenance.size());

  const g::SurfacePoint &facePoint = mesh->vertexProvenance[0];
  EXPECT_EQ(0, facePoint.face);
  EXPECT_TRUE(facePoint.barycentric == Eigen::Vector3d(1.0 / 6.0, 0.5, 1.0 / 3.0));
  EXPECT_TRUE(facePoint.position == Eigen::Vector3d(1.0 / 3.0, 1.0 / 6.0, 0.0));
  EXPECT_TRUE(weights_give_position(V, F, facePoint));
  g::SurfacePoint faceKeyOrder = facePoint;
  faceKeyOrder.barycentric = Eigen::Vector3d(0.5, 1.0 / 3.0, 1.0 / 6.0);
  EXPECT_FALSE(weights_give_position(V, F, faceKeyOrder));

  const g::SurfacePoint &edgePoint = mesh->vertexProvenance[1];
  EXPECT_EQ(0, edgePoint.face);
  EXPECT_TRUE(edgePoint.barycentric == Eigen::Vector3d(0.0, 0.75, 0.25));
  EXPECT_TRUE(edgePoint.position == Eigen::Vector3d(0.25, 0.0, 0.0));
  EXPECT_TRUE(weights_give_position(V, F, edgePoint));
  g::SurfacePoint edgeKeyOrder = edgePoint;
  edgeKeyOrder.barycentric = Eigen::Vector3d(0.75, 0.25, 0.0);
  EXPECT_FALSE(weights_give_position(V, F, edgeKeyOrder));

  const g::SurfacePoint &vertexPoint = mesh->vertexProvenance[2];
  EXPECT_EQ(0, vertexPoint.face);
  EXPECT_TRUE(vertexPoint.barycentric == Eigen::Vector3d(1.0, 0.0, 0.0));
  EXPECT_TRUE(vertexPoint.position == Eigen::Vector3d(0.0, 1.0, 0.0));
  EXPECT_TRUE(weights_give_position(V, F, vertexPoint));

  for (std::size_t v = 0U; v < 3U; ++v) {
    const g::SurfacePoint &provenance = mesh->vertexProvenance[v];
    EXPECT_EQ(0, provenance.component);
    EXPECT_EQ(0, provenance.sheet);
    EXPECT_EQ(0.0, provenance.squaredDistance);
    ASSERT_TRUE(mesh->vertexLineage[v].sourceSupport.has_value());
    EXPECT_TRUE(*mesh->vertexLineage[v].sourceSupport == exact_point_support(points[v])) << v;
  }
}

// The sphere chain's converted mesh passes the materialized-completion
// ownership validator with no hard-feature edges, and the validator's closure
// gives every vertex at least one source chart and exactly one region and
// sheet, those of its provenance row. Falsifiers: dropping one vertex's
// source support fails it as InvalidMaterializedSourceSupport, and a local
// vertex other than the output vertex fails it as InvalidMaterializedVertexOwner.
TEST(AssembledQuadMeshProvenance, SphereChainLineagePassesTheOwnershipValidator) {
  namespace g = directional::geometry;
  const auto *chain = sphere_chain_products();
  ASSERT_NE(nullptr, chain);
  const auto &run = prescribed_sphere_run();
  const auto &snapshots = run.result.surfaceCellContext.productSnapshots;
  ASSERT_TRUE(snapshots.sourceTopologyRegions.has_value());
  const auto &regions = *snapshots.sourceTopologyRegions;
  ASSERT_TRUE(std::none_of(snapshots.authoritativeRails.begin(),
                           snapshots.authoritativeRails.end(), [](const auto &rail) {
                             return rail.kind == g::SurfaceCellRailKind::HardFeature;
                           }));
  const auto converted = g::assembled_mesh_source_provenance(
      chain->mesh, chain->complex, run.mesh.V, run.mesh.F, regions);
  const auto *mesh = std::get_if<g::PureQuadMesh>(&converted);
  ASSERT_NE(nullptr, mesh) << provenance_refusal(converted);
  ASSERT_GE(mesh->vertexLineage.size(), 2U);
  const std::set<directional::authority::SourceEdgeTopologyKey> noHardFeatureEdges;

  g::PureQuadMesh closed = *mesh;
  std::string failure;
  ASSERT_TRUE(g::pure_quad_detail::validate_materialized_completion_domain_ownership(
      closed, run.mesh.F, &regions, &noHardFeatureEdges, failure))
      << failure;
  EXPECT_TRUE(failure.empty()) << failure;
  const auto faceCount = static_cast<std::size_t>(run.mesh.F.rows());
  for (std::size_t v = 0U; v < closed.vertexLineage.size(); ++v) {
    const g::PureQuadVertexLineage &lineage = closed.vertexLineage[v];
    const auto row = directional::authority::SourceFaceId::from_index(
                         closed.vertexProvenance[v].face, faceCount)
                         .value();
    EXPECT_FALSE(lineage.sourceCharts.empty()) << v;
    ASSERT_EQ(1U, lineage.sourceTopologyRegions.size()) << v;
    ASSERT_EQ(1U, lineage.sourceIsolationSheets.size()) << v;
    EXPECT_TRUE(lineage.sourceTopologyRegions.front() == regions.region_for_row(row)) << v;
    EXPECT_TRUE(lineage.sourceIsolationSheets.front() == regions.sheet_for_row(row)) << v;
  }

  g::PureQuadMesh withoutSupport = *mesh;
  withoutSupport.vertexLineage[0].sourceSupport.reset();
  std::string supportFailure;
  EXPECT_FALSE(g::pure_quad_detail::validate_materialized_completion_domain_ownership(
      withoutSupport, run.mesh.F, &regions, &noHardFeatureEdges, supportFailure));
  EXPECT_EQ("CompletionOwnershipInvalidMaterializedSourceSupport", supportFailure);

  g::PureQuadMesh wrongOwner = *mesh;
  wrongOwner.vertexLineage[0].localVertex = 1;
  std::string ownerFailure;
  EXPECT_FALSE(g::pure_quad_detail::validate_materialized_completion_domain_ownership(
      wrongOwner, run.mesh.F, &regions, &noHardFeatureEdges, ownerFailure));
  EXPECT_EQ("CompletionOwnershipInvalidMaterializedVertexOwner", ownerFailure);
}

// The sphere chain's mesh before source provenance is written (the name
// describes this pre-writer mesh, assembled_quad_mesh of the chain complex),
// given to the remesh pipeline's completed-output lineage gate exactly as the
// pipeline passes it (lineage vectors, position rows, quad rows, the mesh and
// the source faces), is rejected: it carries no vertex lineage for its 5976
// vertices and no quad lineage for its 5974 quads, so both mapping conditions
// fail and the reported reason is the first, MissingOutputVertexLineage. Fails
// if that mesh passes the gate, a count differs, or the reason or its order
// changes.
TEST(AssembledQuadMeshProvenance, SphereChainMeshFailsTheCompletedOutputLineageGate) {
  namespace g = directional::geometry;
  const auto *chain = sphere_chain_products();
  ASSERT_NE(nullptr, chain);
  const auto &run = prescribed_sphere_run();
  const auto unwritten = g::assembled_quad_mesh(chain->complex, run.mesh.V);
  ASSERT_TRUE(unwritten.has_value());
  const g::PureQuadMesh &mesh = *unwritten;
  ASSERT_EQ(5976, mesh.vertexPositions.rows());
  ASSERT_EQ(5974U, mesh.quads.size());
  EXPECT_EQ(0U, mesh.vertexLineage.size());
  EXPECT_EQ(0U, mesh.quadLineage.size());
  const auto validation = g::validate_completed_output_lineage(
      mesh.vertexLineage, mesh.vertexPositions.rows(), mesh.quadLineage,
      static_cast<Eigen::Index>(mesh.quads.size()), mesh, run.mesh.F);
  EXPECT_FALSE(validation.allVerticesMapped);
  EXPECT_FALSE(validation.allQuadsMapped);
  EXPECT_FALSE(validation.solelyPairedSourceTriangleBoundaries);
  EXPECT_FALSE(validation.valid);
  EXPECT_EQ("MissingOutputVertexLineage", validation.failure);
}

// Controls on the same pre-writer mesh (assembled_quad_mesh of the chain
// complex, before the chain writes any lineage). With the source provenance
// writer's vertex lineage (one valid SourceTriangle record per vertex) and
// still no quad lineage, the gate maps every vertex and rejects on the second
// condition, MissingOutputQuadLineage. Adding one valid quad lineage record
// per quad makes the gate accept with no failure. Fails if the gate does not
// read vertex and quad lineage in that order, or rejects complete lineage.
TEST(AssembledQuadMeshProvenance, SphereChainLineageGateReadsVertexThenQuadLineage) {
  namespace g = directional::geometry;
  const auto *chain = sphere_chain_products();
  ASSERT_NE(nullptr, chain);
  const auto &run = prescribed_sphere_run();
  const auto &snapshots = run.result.surfaceCellContext.productSnapshots;
  ASSERT_TRUE(snapshots.sourceTopologyRegions.has_value());
  const auto unwritten = g::assembled_quad_mesh(chain->complex, run.mesh.V);
  ASSERT_TRUE(unwritten.has_value());
  const auto converted = g::assembled_mesh_source_provenance(
      *unwritten, chain->complex, run.mesh.V, run.mesh.F, *snapshots.sourceTopologyRegions);
  const auto *withVertexLineage = std::get_if<g::PureQuadMesh>(&converted);
  ASSERT_NE(nullptr, withVertexLineage) << provenance_refusal(converted);
  g::PureQuadMesh mesh = *withVertexLineage;
  ASSERT_EQ(5976U, mesh.vertexLineage.size());
  ASSERT_TRUE(mesh.quadLineage.empty());
  const auto gate = [&] {
    return g::validate_completed_output_lineage(
        mesh.vertexLineage, mesh.vertexPositions.rows(), mesh.quadLineage,
        static_cast<Eigen::Index>(mesh.quads.size()), mesh, run.mesh.F);
  };
  const auto vertexOnly = gate();
  EXPECT_TRUE(vertexOnly.allVerticesMapped);
  EXPECT_FALSE(vertexOnly.allQuadsMapped);
  EXPECT_FALSE(vertexOnly.valid);
  EXPECT_EQ("MissingOutputQuadLineage", vertexOnly.failure);

  for (int q = 0; q < static_cast<int>(mesh.quads.size()); ++q) {
    mesh.quadLineage.push_back({q, 0, g::PureQuadCompletionBackend::Pattern, q});
  }
  const auto complete = gate();
  EXPECT_TRUE(complete.allVerticesMapped);
  EXPECT_TRUE(complete.allQuadsMapped);
  EXPECT_FALSE(complete.solelyPairedSourceTriangleBoundaries);
  EXPECT_TRUE(complete.valid);
  EXPECT_TRUE(complete.failure.empty()) << complete.failure;
}

// The product chain mesh carries one vertex lineage record per vertex, each
// matching a reference read from the chain complex's exact source point and
// the source authority, independently of the writer: output and local vertex
// v, SourceTriangle, the point's support, the lowest source row containing
// that support (every containing row with the same region and sheet), zero
// weight on corners outside the support and weight one on a vertex point's
// corner, source patch 0. It also carries one quad lineage record per quad,
// checked against an oracle read only from the supports and the complex's
// vertex origins (never from support offsets): the record's region names
// exactly one support, its local quad q is in that support, every corner c
// of its output quad has origin {region, local quad q corner c}, each
// (region, q) occurs once, and the fields are row, source patch 0,
// CertifiedRegionAssembly, variant 0, not boundary-only and nonzero cycle
// hashes; the supports hold six regions of 985 quads and two of 32. Given to
// the completed-output lineage gate as the pipeline passes it, and to the
// patch lineage gate, the mesh maps every vertex and quad, is not solely
// paired source-triangle boundaries, and is accepted. Fails if any record is
// missing, invalid or names another row, support, face, owner, region or
// local quad, or if a gate outcome differs.
TEST(AssembledQuadMeshProvenance, SphereChainProductMeshCarriesReferenceVertexLineage) {
  namespace g = directional::geometry;
  namespace a = directional::authority;
  const auto *chain = sphere_chain_products();
  ASSERT_NE(nullptr, chain);
  const auto &run = prescribed_sphere_run();
  const auto &snapshots = run.result.surfaceCellContext.productSnapshots;
  ASSERT_TRUE(snapshots.sourceTopologyRegions.has_value());
  const auto &regions = *snapshots.sourceTopologyRegions;
  const g::PureQuadMesh &mesh = chain->mesh;
  const Eigen::MatrixXi &F = run.mesh.F;
  const auto faceCount = static_cast<std::size_t>(F.rows());
  ASSERT_EQ(5976U, chain->complex.vertices.size());
  ASSERT_EQ(5976, mesh.vertexPositions.rows());
  ASSERT_EQ(5974U, mesh.quads.size());
  ASSERT_EQ(5976U, mesh.vertexLineage.size());
  ASSERT_EQ(5976U, mesh.vertexProvenance.size());
  ASSERT_EQ(5974U, mesh.quadLineage.size());
  EXPECT_EQ(0, mesh.sourcePatch);
  EXPECT_EQ(g::PureQuadCompletionBackend::CertifiedRegionAssembly, mesh.backend);

  const auto contains = [&](const int row, const std::vector<std::size_t> &support) {
    return std::all_of(support.begin(), support.end(), [&](const std::size_t vertex) {
      return F(row, 0) == static_cast<int>(vertex) || F(row, 1) == static_cast<int>(vertex) ||
             F(row, 2) == static_cast<int>(vertex);
    });
  };
  std::size_t matching = 0U;
  for (std::size_t v = 0U; v < chain->complex.vertices.size(); ++v) {
    const auto &point = chain->complex.vertices[v].point;
    const auto support = exact_support_vertices(point);
    int lowest = -1;
    bool oneOwner = true;
    for (int row = 0; row < F.rows(); ++row) {
      if (!contains(row, support)) continue;
      if (lowest < 0) {
        lowest = row;
        continue;
      }
      const auto first = a::SourceFaceId::from_index(lowest, faceCount).value();
      const auto other = a::SourceFaceId::from_index(row, faceCount).value();
      oneOwner = oneOwner && regions.region_for_row(first) == regions.region_for_row(other) &&
                 regions.sheet_for_row(first) == regions.sheet_for_row(other);
    }
    const g::PureQuadVertexLineage &lineage = mesh.vertexLineage[v];
    bool weights = lowest >= 0 && lineage.sourcePoint.face == lowest;
    for (int corner = 0; weights && corner < 3; ++corner) {
      const auto vertex = static_cast<std::size_t>(F(lowest, corner));
      const bool inSupport = std::find(support.begin(), support.end(), vertex) != support.end();
      const double weight = lineage.sourcePoint.barycentric(corner);
      weights = inSupport ? (support.size() != 1U || weight == 1.0) : weight == 0.0;
    }
    const bool matches = oneOwner && weights && lineage.valid() &&
                         lineage.outputVertex == static_cast<int>(v) &&
                         lineage.localVertex == static_cast<int>(v) &&
                         lineage.kind == g::PureQuadVertexLineageKind::SourceTriangle &&
                         lineage.sourcePatch == 0 && lineage.sourceSupport.has_value() &&
                         *lineage.sourceSupport == exact_point_support(point) &&
                         mesh.vertexProvenance[v].face == lowest;
    EXPECT_TRUE(matches) << "vertex " << v;
    if (matches) ++matching;
  }
  EXPECT_EQ(5976U, matching);

  std::set<std::pair<int, int>> regionQuads;
  std::size_t bound = 0U;
  for (std::size_t o = 0U; o < mesh.quadLineage.size(); ++o) {
    const g::PureQuadFaceLineage &record = mesh.quadLineage[o];
    const auto region = g::face_lineage_network_region(record.region, chain->supports.size());
    const auto names = [&](const g::RegionQuadSupport &s) { return region && s.region == *region; };
    const auto support = std::find_if(chain->supports.begin(), chain->supports.end(), names);
    bool matches = std::count_if(chain->supports.begin(), chain->supports.end(), names) == 1 &&
                   record.operationLocalQuad >= 0 &&
                   static_cast<std::size_t>(record.operationLocalQuad) <
                       support->disc.quads.size() &&
                   mesh.quads[o].size() == 4U;
    for (std::size_t c = 0U; matches && c < 4U; ++c) {
      const int vertex = mesh.quads[o][c];
      const auto local =
          support->disc.quads[static_cast<std::size_t>(record.operationLocalQuad)][c];
      matches = vertex >= 0 && static_cast<std::size_t>(vertex) < chain->complex.vertices.size();
      if (!matches) break;
      const auto &origins = chain->complex.vertices[static_cast<std::size_t>(vertex)].origins;
      matches = std::find(origins.begin(), origins.end(),
                          g::AssembledVertexOrigin{*region, local}) != origins.end();
    }
    matches = matches && record.outputQuad == static_cast<int>(o) && record.sourcePatch == 0 &&
              record.operation == g::PureQuadCompletionBackend::CertifiedRegionAssembly &&
              record.completionVariant == 0 && !record.boundaryOnly &&
              record.canonicalStitchCycleHash != 0U &&
              record.canonicalAuthoritativeCycleHash != 0U &&
              regionQuads.emplace(record.region, record.operationLocalQuad).second;
    EXPECT_TRUE(matches) << "quad " << o;
    if (matches) ++bound;
  }
  EXPECT_EQ(5974U, bound);
  std::map<std::size_t, std::size_t> regionsOfQuadCount;
  for (const auto &support : chain->supports) ++regionsOfQuadCount[support.disc.quads.size()];
  EXPECT_EQ((std::map<std::size_t, std::size_t>{{32U, 2U}, {985U, 6U}}), regionsOfQuadCount);

  const auto validation = g::validate_completed_output_lineage(
      mesh.vertexLineage, mesh.vertexPositions.rows(), mesh.quadLineage,
      static_cast<Eigen::Index>(mesh.quads.size()), mesh, F);
  EXPECT_TRUE(validation.allVerticesMapped);
  EXPECT_TRUE(validation.allQuadsMapped);
  EXPECT_FALSE(validation.solelyPairedSourceTriangleBoundaries);
  EXPECT_TRUE(validation.valid);
  EXPECT_TRUE(validation.failure.empty()) << validation.failure;
  const auto patchValidation = g::validate_pure_quad_output_lineage(mesh, F, true);
  EXPECT_TRUE(patchValidation.allVerticesMapped);
  EXPECT_TRUE(patchValidation.allQuadsMapped);
  EXPECT_FALSE(patchValidation.solelyPairedSourceTriangleBoundaries);
  EXPECT_TRUE(patchValidation.valid);
  EXPECT_TRUE(patchValidation.failure.empty()) << patchValidation.failure;
}

// Out-of-scope inputs are refused with their typed reason at the first
// offending vertex, and the same points are accepted when the input is in
// scope: on two triangles sharing edge (0, 2), an edge point on the shared
// edge takes the lower row when both rows have one region and sheet, and is
// AmbiguousSourceSheet when the rows' sheets or regions differ; a point
// whose support no row carries is MissingSourceFace; a mesh that is not the
// complex's mesh, a non-canonical point, or an authority bound to other faces
// is InputMismatch. Fails if any refusal is lost, retyped or moved to another
// vertex, or if the in-scope control is refused.
TEST(AssembledQuadMeshProvenance, RefusesOutOfScopeInputsAtTheFirstOffendingVertex) {
  namespace g = directional::geometry;
  namespace a = directional::authority;
  using Reason = g::AssembledMeshProvenanceFailureReason;
  const auto refusal = [](const g::AssembledMeshProvenanceResult &result) {
    const auto *failure = std::get_if<g::AssembledMeshProvenanceFailure>(&result);
    return failure == nullptr ? std::optional<g::AssembledMeshProvenanceFailure>()
                              : std::optional<g::AssembledMeshProvenanceFailure>(*failure);
  };
  const auto refused = [](const Reason reason, const std::optional<std::size_t> vertex) {
    return std::optional<g::AssembledMeshProvenanceFailure>(
        g::AssembledMeshProvenanceFailure{reason, vertex});
  };

  Eigen::MatrixXd square(4, 3);
  square << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 0.0;
  Eigen::MatrixXi twoFaces(2, 3);
  twoFaces << 0, 1, 2, 0, 2, 3;
  const auto faceKey = a::SourceFaceTopologyKey::make(
                           {source_vertex(0, 4), source_vertex(2, 4), source_vertex(3, 4)})
                           .value();
  const auto sharedEdge =
      a::SourceEdgeTopologyKey::make(source_vertex(0, 4), source_vertex(2, 4)).value();
  const std::vector<a::ExactSourcePoint> sharedPoints{
      a::ExactSourceFacePoint{faceKey, {exact_ratio(1, 3), exact_ratio(1, 3), exact_ratio(1, 3)}},
      a::ExactSourceEdgePoint{sharedEdge, exact_ratio(1, 2)}};
  const auto shared = point_complex(sharedPoints, square);
  ASSERT_TRUE(shared.has_value());

  const auto oneSheet = labelled_regions(twoFaces, {0, 0}, {0, 0});
  ASSERT_TRUE(oneSheet.has_value());
  const auto control = g::assembled_mesh_source_provenance(shared->mesh, shared->complex, square,
                                                           twoFaces, *oneSheet);
  const auto *controlMesh = std::get_if<g::PureQuadMesh>(&control);
  ASSERT_NE(nullptr, controlMesh) << provenance_refusal(control);
  EXPECT_EQ(1, controlMesh->vertexProvenance[0].face);
  EXPECT_EQ(0, controlMesh->vertexProvenance[1].face);

  const auto twoSheets = labelled_regions(twoFaces, {0, 0}, {0, 1});
  ASSERT_TRUE(twoSheets.has_value());
  ASSERT_FALSE(twoSheets->sheet_for_row(a::SourceFaceId::from_index(0, 2).value()) ==
               twoSheets->sheet_for_row(a::SourceFaceId::from_index(1, 2).value()));
  EXPECT_EQ(refused(Reason::AmbiguousSourceSheet, 1U),
            refusal(g::assembled_mesh_source_provenance(shared->mesh, shared->complex, square,
                                                        twoFaces, *twoSheets)));

  const auto twoRegions = labelled_regions(twoFaces, {0, 1}, {0, 0});
  ASSERT_TRUE(twoRegions.has_value());
  ASSERT_FALSE(twoRegions->region_for_row(a::SourceFaceId::from_index(0, 2).value()) ==
               twoRegions->region_for_row(a::SourceFaceId::from_index(1, 2).value()));
  EXPECT_EQ(refused(Reason::AmbiguousSourceSheet, 1U),
            refusal(g::assembled_mesh_source_provenance(shared->mesh, shared->complex, square,
                                                        twoFaces, *twoRegions)));

  // One triangle over four source vertices: vertex 3 lies on no face.
  Eigen::MatrixXi oneFace(1, 3);
  oneFace << 0, 1, 2;
  const auto oneFaceRegions = labelled_regions(oneFace, {0}, {0});
  ASSERT_TRUE(oneFaceRegions.has_value());
  const auto missingFaceKey = a::SourceFaceTopologyKey::make(
                                  {source_vertex(0, 4), source_vertex(1, 4), source_vertex(3, 4)})
                                  .value();
  const auto missingEdge =
      a::SourceEdgeTopologyKey::make(source_vertex(1, 4), source_vertex(3, 4)).value();
  for (const a::ExactSourcePoint &missing :
       {a::ExactSourcePoint{source_vertex(3, 4)},
        a::ExactSourcePoint{a::ExactSourceEdgePoint{missingEdge, exact_ratio(1, 2)}},
        a::ExactSourcePoint{a::ExactSourceFacePoint{
            missingFaceKey, {exact_ratio(1, 3), exact_ratio(1, 3), exact_ratio(1, 3)}}}}) {
    const auto built = point_complex({a::ExactSourcePoint{source_vertex(0, 4)}, missing}, square);
    ASSERT_TRUE(built.has_value());
    EXPECT_EQ(refused(Reason::MissingSourceFace, 1U),
              refusal(g::assembled_mesh_source_provenance(built->mesh, built->complex, square,
                                                          oneFace, *oneFaceRegions)));
  }

  const auto shortMesh = point_complex({sharedPoints.front()}, square);
  ASSERT_TRUE(shortMesh.has_value());
  EXPECT_EQ(refused(Reason::InputMismatch, std::nullopt),
            refusal(g::assembled_mesh_source_provenance(shortMesh->mesh, shared->complex, square,
                                                        twoFaces, *oneSheet)));

  g::PureQuadMesh moved = shared->mesh;
  moved.vertexPositions(1, 0) = std::nextafter(moved.vertexPositions(1, 0), 2.0);
  EXPECT_EQ(refused(Reason::InputMismatch, 1U),
            refusal(g::assembled_mesh_source_provenance(moved, shared->complex, square, twoFaces,
                                                        *oneSheet)));

  const auto endpoint = point_complex(
      {sharedPoints.front(), a::ExactSourceEdgePoint{sharedEdge, exact_ratio(0, 1)}}, square);
  ASSERT_TRUE(endpoint.has_value());
  ASSERT_FALSE(a::exact_source_point_is_canonical(endpoint->complex.vertices[1].point));
  EXPECT_EQ(refused(Reason::InputMismatch, 1U),
            refusal(g::assembled_mesh_source_provenance(endpoint->mesh, endpoint->complex, square,
                                                        twoFaces, *oneSheet)));

  EXPECT_EQ(refused(Reason::InputMismatch, std::nullopt),
            refusal(g::assembled_mesh_source_provenance(shared->mesh, shared->complex, square,
                                                        oneFace, *oneSheet)));
}

namespace {

// The final source-authority validator's inputs for the sphere chain mesh,
// each produced by the function the pipeline uses for it, before the
// optimizer (as the phase-front closure-to-validator test does). The
// constraints are built as the per-component capture builds them
// (RemeshPipeline.cpp:17587-17611).
struct SphereChainFinalValidationInputs {
  directional::geometry::PureQuadMesh mesh;
  directional::geometry::SurfaceOptimizationConstraints constraints;
  Eigen::MatrixXi quads;
};

// Fills `inputs`; returns the first failed premise or step, or "" when all
// inputs were built.
std::string build_sphere_chain_final_validation_inputs(
    SphereChainFinalValidationInputs &inputs) {
  namespace g = directional::geometry;
  namespace p = directional::pipeline;
  const auto *chain = sphere_chain_products();
  if (chain == nullptr) return "the sphere chain did not complete";
  const auto &run = prescribed_sphere_run();
  const auto &snapshots = run.result.surfaceCellContext.productSnapshots;
  if (!snapshots.sourceTopologyRegions.has_value()) {
    return "the sphere run kept no source topology regions";
  }
  if (!snapshots.hasAuthoritativeRails) {
    return "premise failed: the sphere run kept its authoritative rails";
  }
  const auto &rails = snapshots.authoritativeRails;
  for (const g::SurfaceCellRail &rail : rails) {
    if (rail.kind == g::SurfaceCellRailKind::HardFeature) {
      return "premise failed: the sphere run has no hard-feature rail";
    }
    if (rail.kind == g::SurfaceCellRailKind::Boundary) {
      return "premise failed: the sphere run has no boundary rail";
    }
  }
  const auto &regions = *snapshots.sourceTopologyRegions;
  g::SurfaceOptimizationConstraints &constraints = inputs.constraints;
  constraints.sourceVertices = run.mesh.V;
  constraints.sourceFaces = run.mesh.F;
  constraints.sourceAuthority = &regions;
  // As the pipeline derives the hard-feature edges it hands the ownership
  // closure and the capture (RemeshPipeline.cpp:12616, :17592).
  constraints.sourceHardFeatureEdges = p::hard_feature_edge_keys_from_rails(
      rails, static_cast<std::size_t>(run.mesh.V.rows()));
  auto converted = g::assembled_mesh_source_provenance(chain->mesh, chain->complex, run.mesh.V,
                                                       run.mesh.F, regions);
  auto *mesh = std::get_if<g::PureQuadMesh>(&converted);
  if (mesh == nullptr) return "source provenance refused: " + provenance_refusal(converted);
  inputs.mesh = std::move(*mesh);
  if (!inputs.mesh.boundaryLoops.empty()) {
    return "premise failed: the chain mesh has no boundary loops";
  }
  std::string ownershipFailure;
  if (!g::pure_quad_detail::validate_materialized_completion_domain_ownership(
          inputs.mesh, run.mesh.F, &regions, &constraints.sourceHardFeatureEdges,
          ownershipFailure)) {
    return "ownership closure refused: " + ownershipFailure;
  }
  for (const g::PureQuadVertexLineage &lineage : inputs.mesh.vertexLineage) {
    if (lineage.quotientClass.has_value()) {
      return "premise failed: no chain lineage carries a quotient class";
    }
  }
  const auto vertexCount = static_cast<std::size_t>(inputs.mesh.vertexPositions.rows());
  if (inputs.mesh.vertexProvenance.size() != vertexCount ||
      inputs.mesh.vertexLineage.size() != vertexCount) {
    return "premise failed: one provenance point and one lineage record per vertex";
  }
  constraints.vertexProvenance = inputs.mesh.vertexProvenance;
  // The pipeline's own per-quad source faces: -1 for every quad, so each
  // quad's chart comes from its vertex provenance (RemeshPipeline.cpp:17596,
  // kept by the merge at :18488-18491).
  constraints.outputQuadSourceFaces.assign(inputs.mesh.quads.size(), -1);
  // As the per-component capture projects chart authority and fills rail and
  // boundary authority (RemeshPipeline.cpp:17598, :17603); without a quotient
  // class the lineage rail projection there (:17606) does not run.
  if (!p::project_surface_cell_vertex_chart_authority(
          inputs.mesh.vertexLineage, static_cast<int>(inputs.mesh.vertexPositions.rows()),
          rails.size(), constraints.vertexChartAuthority)) {
    return "chart authority projection refused";
  }
  p::fill_surface_cell_rail_constraints(rails, inputs.mesh.vertexPositions,
                                        inputs.mesh.vertexProvenance, constraints);
  // The capture keeps the authority only when the source authority is
  // complete (RemeshPipeline.cpp:17639-17640), and the final validation runs
  // only with one chart record per vertex, one source face per quad and the
  // feature-rail authority provided (:19235-19243).
  if (!g::source_optimization_has_complete_authority(constraints)) {
    return "premise failed: the constraints carry complete source authority";
  }
  if (constraints.vertexChartAuthority.size() != vertexCount ||
      constraints.outputQuadSourceFaces.size() != inputs.mesh.quads.size() ||
      !constraints.featureRailAuthorityProvided) {
    return "premise failed: the final validation authority is complete";
  }
  inputs.quads.resize(static_cast<Eigen::Index>(inputs.mesh.quads.size()), 4);
  for (std::size_t q = 0U; q < inputs.mesh.quads.size(); ++q) {
    if (inputs.mesh.quads[q].size() != 4U) return "a chain face is not a quad";
    for (std::size_t c = 0U; c < 4U; ++c) {
      inputs.quads(static_cast<Eigen::Index>(q), static_cast<Eigen::Index>(c)) =
          inputs.mesh.quads[q][c];
    }
  }
  return {};
}

// The options the pipeline's final validation sets (RemeshPipeline.cpp:19270-19291),
// filled from `inputs`, with every requirement on.
directional::validation::SourceAuthoritativeMeshValidatorOptions
sphere_chain_final_validation_options(const SphereChainFinalValidationInputs &inputs) {
  const auto &run = prescribed_sphere_run();
  directional::validation::SourceAuthoritativeMeshValidatorOptions options;
  options.sourceVertices = &run.mesh.V;
  options.sourceFaces = &run.mesh.F;
  options.sourceAuthority = &*run.result.surfaceCellContext.productSnapshots.sourceTopologyRegions;
  options.vertexProvenance = &inputs.mesh.vertexProvenance;
  options.vertexChartAuthority = &inputs.constraints.vertexChartAuthority;
  options.outputQuadSourceFaces = &inputs.constraints.outputQuadSourceFaces;
  options.sourceHardFeatureEdges = inputs.constraints.sourceHardFeatureEdges;
  options.authoritativeBoundaryEdges = inputs.constraints.authoritativeBoundaryEdges;
  options.authoritativeBoundaryLoops = inputs.constraints.authoritativeBoundaryLoops;
  options.authoritativeFeatureRails = inputs.constraints.authoritativeFeatureRails;
  options.expectedFeatureRailCount = inputs.constraints.requiredFeatureRailCount;
  options.requireBoundaryAuthority = true;
  options.requireFeatureRailAuthority = true;
  options.requireLocalSheetCompatibility = true;
  return options;
}

std::string validation_issue_names(
    const directional::validation::SourceAuthoritativeMeshValidationResult &result) {
  std::string names;
  std::size_t listed = 0U;
  for (const auto &issue : result.issues) {
    if (++listed > 20U) {
      names += "...";
      break;
    }
    names += std::string(directional::validation::mesh_validation_failure_name(issue.code)) +
             "(vertex " + std::to_string(issue.vertex) + ", face " + std::to_string(issue.face) +
             ") ";
  }
  return names;
}

bool has_validation_issue(
    const directional::validation::SourceAuthoritativeMeshValidationResult &result,
    const directional::validation::MeshValidationFailureCode code, const int vertex,
    const int face) {
  return std::any_of(result.issues.begin(), result.issues.end(), [&](const auto &issue) {
    return issue.code == code && issue.vertex == vertex && issue.face == face;
  });
}

} // namespace

// Hypothesis: the sphere chain's mesh, with source provenance, the ownership
// closure's charts projected as the pipeline projects them, the pipeline's
// rail and boundary authority and its all -1 per-quad source faces, passes the
// final source-authority validator with every requirement on. Premises (a
// kept rail list with no hard-feature or boundary rail, no quotient class,
// no mesh boundary loops, complete source authority in the constraints and
// complete final validation authority, a closed source) fail with a named
// message. A RED
// past the premises falsifies the hypothesis; it is not weakened. Scope: the
// materialized mesh before the optimizer.
TEST(AssembledQuadMeshProvenance, SphereChainMeshPassesTheFinalSourceAuthorityValidator) {
  SphereChainFinalValidationInputs inputs;
  const std::string premise = build_sphere_chain_final_validation_inputs(inputs);
  ASSERT_TRUE(premise.empty()) << premise;
  ASSERT_GT(inputs.quads.rows(), 0);
  const auto result = directional::validation::validate_source_authoritative_surface_mesh(
      inputs.mesh.vertexPositions, inputs.quads, sphere_chain_final_validation_options(inputs));
  ASSERT_TRUE(result.sourceAuthorityUsed) << validation_issue_names(result);
  ASSERT_EQ(0, result.sourceTopology.boundaryLoopCount)
      << "premise failed: the source sphere is closed";
  EXPECT_TRUE(result.strictValidationUsed);
  EXPECT_TRUE(result.provenanceValidationUsed);
  EXPECT_TRUE(result.featureRailAuthorityUsed);
  EXPECT_EQ(static_cast<int>(inputs.quads.rows()), result.outputTopology.faces);
  EXPECT_TRUE(result.accepted) << validation_issue_names(result);
  EXPECT_TRUE(result.issues.empty()) << validation_issue_names(result);
  EXPECT_TRUE(result.provenanceCoverageComplete);
  EXPECT_TRUE(result.localSheetCompatibilityPassed);
  EXPECT_TRUE(result.orderedBoundaryCyclesPassed);
  EXPECT_TRUE(result.featureRailsPassed);
}

// The same validator inputs, each broken once, are refused with the issue
// the validator's own checks name, whether or not the unbroken inputs pass:
// - vertex 0's provenance moved to a source face whose reconstruction of its
//   weights lies 1e-3 of the source diagonal away (32e-9 of it is the
//   tolerance): SourcePositionMismatch at vertex 0;
// - chart authority one entry short: LocalSheetMismatch with no vertex or face;
// - one more expected feature rail than given: MissingFeatureRail;
// - quad 0's corners declared a boundary loop although its four edges are
//   interior: ChangedBoundaryLoop, whatever the source boundary count.
TEST(AssembledQuadMeshProvenance, FinalSourceAuthorityValidatorRejectsBrokenAuthority) {
  namespace v = directional::validation;
  using Code = v::MeshValidationFailureCode;
  SphereChainFinalValidationInputs inputs;
  const std::string premise = build_sphere_chain_final_validation_inputs(inputs);
  ASSERT_TRUE(premise.empty()) << premise;
  ASSERT_GT(inputs.quads.rows(), 0);
  ASSERT_GE(inputs.constraints.vertexChartAuthority.size(), 1U);
  const auto &run = prescribed_sphere_run();
  const auto validate = [&](const v::SourceAuthoritativeMeshValidatorOptions &options) {
    return v::validate_source_authoritative_surface_mesh(inputs.mesh.vertexPositions,
                                                         inputs.quads, options);
  };

  // Vertex 0 moved to a far source face.
  const Eigen::MatrixXd &V = run.mesh.V;
  const Eigen::MatrixXi &F = run.mesh.F;
  const double diagonal = (V.colwise().maxCoeff() - V.colwise().minCoeff()).norm();
  ASSERT_GT(diagonal, 0.0);
  const Eigen::Vector3d position = inputs.mesh.vertexPositions.row(0).transpose();
  const Eigen::Vector3d weights = inputs.mesh.vertexProvenance[0].barycentric;
  int farFace = -1;
  for (int face = 0; face < F.rows() && farFace < 0; ++face) {
    const Eigen::Vector3d reconstructed = weights(0) * V.row(F(face, 0)).transpose() +
                                          weights(1) * V.row(F(face, 1)).transpose() +
                                          weights(2) * V.row(F(face, 2)).transpose();
    if ((position - reconstructed).norm() > 1.0e-3 * diagonal) farFace = face;
  }
  ASSERT_GE(farFace, 0);
  auto movedProvenance = inputs.mesh.vertexProvenance;
  movedProvenance[0].face = farFace;
  auto movedOptions = sphere_chain_final_validation_options(inputs);
  movedOptions.vertexProvenance = &movedProvenance;
  const auto moved = validate(movedOptions);
  EXPECT_FALSE(moved.accepted);
  EXPECT_TRUE(has_validation_issue(moved, Code::SourcePositionMismatch, 0, -1))
      << validation_issue_names(moved);

  // Chart authority one entry short.
  auto shortCharts = inputs.constraints.vertexChartAuthority;
  shortCharts.pop_back();
  auto shortOptions = sphere_chain_final_validation_options(inputs);
  shortOptions.vertexChartAuthority = &shortCharts;
  const auto shortened = validate(shortOptions);
  EXPECT_TRUE(shortened.sourceAuthorityUsed);
  EXPECT_FALSE(shortened.accepted);
  EXPECT_FALSE(shortened.localSheetCompatibilityPassed);
  EXPECT_TRUE(has_validation_issue(shortened, Code::LocalSheetMismatch, -1, -1))
      << validation_issue_names(shortened);

  // One more expected feature rail than given.
  auto railOptions = sphere_chain_final_validation_options(inputs);
  railOptions.expectedFeatureRailCount = railOptions.authoritativeFeatureRails.size() + 1U;
  const auto missingRail = validate(railOptions);
  EXPECT_FALSE(missingRail.accepted);
  EXPECT_FALSE(missingRail.featureRailsPassed);
  EXPECT_TRUE(has_validation_issue(missingRail, Code::MissingFeatureRail, -1, -1))
      << validation_issue_names(missingRail);

  // Quad 0's corners declared a boundary loop; its edges are interior.
  std::map<std::pair<int, int>, int> edgeQuads;
  for (Eigen::Index q = 0; q < inputs.quads.rows(); ++q) {
    for (Eigen::Index c = 0; c < 4; ++c) {
      ++edgeQuads[std::minmax(inputs.quads(q, c), inputs.quads(q, (c + 1) % 4))];
    }
  }
  std::vector<int> forgedLoop;
  for (Eigen::Index c = 0; c < 4; ++c) {
    forgedLoop.push_back(inputs.quads(0, c));
    ASSERT_EQ(2, (edgeQuads[std::minmax(inputs.quads(0, c), inputs.quads(0, (c + 1) % 4))]))
        << "premise failed: quad 0's edges are interior";
  }
  auto loopOptions = sphere_chain_final_validation_options(inputs);
  loopOptions.authoritativeBoundaryLoops.push_back(forgedLoop);
  const auto forged = validate(loopOptions);
  EXPECT_FALSE(forged.accepted);
  EXPECT_FALSE(forged.orderedBoundaryCyclesPassed);
  EXPECT_TRUE(has_validation_issue(forged, Code::ChangedBoundaryLoop, -1, -1))
      << validation_issue_names(forged);
}

namespace {

std::string face_list(const std::vector<int> &faces) {
  std::string text;
  for (const int face : faces) text += std::to_string(face) + ',';
  return text;
}

} // namespace

// The sphere chain is produced, and its mesh has none of the quality census's
// hits: no quad that intersects itself, no two quads sharing no vertex that
// intersect, and no quad whose vector area opposes the interpolated source
// normal. Fails if the chain is refused, the pair test is vacuous, or any hit
// remains.
TEST(RegionQuadMeshChain, SphereChainMeshHasNoSelfIntersectingOrOpposedQuad) {
  const auto *chain = sphere_chain_products();
  ASSERT_NE(nullptr, chain);
  ASSERT_FALSE(chain->mesh.quads.empty());
  const auto census = quality_census(chain->complex, chain->mesh, prescribed_sphere_run().mesh);
  EXPECT_GT(census.pairsTested, 0U);
  EXPECT_TRUE(census.quadHits.empty()) << "self-intersecting quads " << face_list(census.quadHits);
  std::vector<int> pairFaces;
  for (const auto &[first, second] : census.pairHits) {
    pairFaces.push_back(first);
    pairFaces.push_back(second);
  }
  EXPECT_TRUE(census.pairHits.empty()) << "intersecting quad pairs " << face_list(pairFaces);
  EXPECT_TRUE(census.opposed.empty()) << "quads opposing the source normal "
                                      << face_list(census.opposed);
}

// A source face collapsed to one point puts every fill vertex on it at one
// position. The map is refused at the first triangle with a free corner whose
// evaluated positions are collinear, found here with exact cross products,
// which is the first triangle with a free corner, on that face; nothing is
// built with other weights. The source as given maps.
TEST(RegionSquareMap, RefusesADegenerateSourceNeighbourhood) {
  const auto inputs = sphere_region_inputs();
  ASSERT_TRUE(inputs.has_value());
  ASSERT_FALSE(inputs->triangulations.empty());
  const auto &schedule = inputs->schedules.front();
  const auto &sides = inputs->sides.front();
  const auto &triangulation = inputs->triangulations.front();
  const Eigen::MatrixXd &V = prescribed_sphere_run().mesh.V;
  ASSERT_TRUE(std::holds_alternative<RegionSquareMap>(
      directional::geometry::map_region_to_unit_square(schedule, sides, triangulation, V)));

  std::vector<bool> onBoundary(triangulation.vertices.size(), false);
  for (const auto &vertex : triangulation.boundary) onBoundary[vertex.vertex] = true;
  const auto has_free_corner = [&](const directional::geometry::RegionFillTriangle &triangle) {
    return std::any_of(triangle.vertices.begin(), triangle.vertices.end(),
                       [&](const std::size_t v) { return !onBoundary[v]; });
  };
  const auto first = std::find_if(triangulation.triangles.begin(), triangulation.triangles.end(),
                                  has_free_corner);
  ASSERT_NE(triangulation.triangles.end(), first);
  Eigen::MatrixXd collapsed = V;
  const auto &corners = first->face.vertices();
  for (const auto &corner : corners) {
    collapsed.row(static_cast<Eigen::Index>(corner.index())) =
        V.row(static_cast<Eigen::Index>(corners[0].index()));
  }

  std::optional<std::size_t> expected;
  for (std::size_t t = 0U; t < triangulation.triangles.size() && !expected; ++t) {
    const auto &triangle = triangulation.triangles[t];
    if (!has_free_corner(triangle)) continue;
    std::array<std::array<mpq_class, 3>, 3> p;
    for (std::size_t k = 0U; k < 3U; ++k) {
      const auto position = directional::geometry::evaluate_exact_source_point(
          collapsed, triangulation.vertices[triangle.vertices[k]]);
      ASSERT_TRUE(position.has_value()) << "triangle " << t;
      for (Eigen::Index axis = 0; axis < 3; ++axis) {
        p[k][static_cast<std::size_t>(axis)] = mpq_class((*position)(axis));
      }
    }
    std::array<mpq_class, 3> a, b;
    for (std::size_t axis = 0U; axis < 3U; ++axis) {
      a[axis] = p[1][axis] - p[0][axis];
      b[axis] = p[2][axis] - p[0][axis];
    }
    if (a[1] * b[2] - a[2] * b[1] == 0 && a[2] * b[0] - a[0] * b[2] == 0 &&
        a[0] * b[1] - a[1] * b[0] == 0) {
      expected = t;
    }
  }
  ASSERT_TRUE(expected.has_value());
  EXPECT_EQ(static_cast<std::size_t>(first - triangulation.triangles.begin()), *expected);
  const auto result =
      directional::geometry::map_region_to_unit_square(schedule, sides, triangulation, collapsed);
  const auto *failure = std::get_if<RegionSquareMapFailure>(&result);
  ASSERT_NE(nullptr, failure) << "a map was built over a degenerate neighbourhood";
  EXPECT_EQ(RegionSquareMapFailureReason::DegenerateSourceNeighbourhood, failure->reason)
      << square_map_failure_text(result);
  EXPECT_EQ(expected, failure->triangle);
}

// The sphere with its source face rows permuted maps its regions to the same
// exact positions: the multiset of (canonical source point, position) over
// every region's triangulation vertices, free vertices included, is equal
// with no tolerance.
TEST(RegionSquareMap, SourceFaceRowPermutationLeavesTheMapPositionsUnchanged) {
  using Placed = std::tuple<ExactSourcePoint, mpq_class, mpq_class>;
  struct Placement {
    std::vector<Placed> points;
    std::size_t freeVertices = 0U;
  };
  const auto place = [](const FixtureRun &run) -> std::optional<Placement> {
    const auto triangulations = triangulate_fill(run, build_fill_fragments(run));
    const auto inputs = fill_inputs_of(run);
    if (!triangulations || !inputs) return std::nullopt;
    const auto *sides =
        std::get_if<std::vector<directional::geometry::RegionCornerSides>>(&inputs->cornerSides);
    if (sides == nullptr || sides->size() != triangulations->size()) return std::nullopt;
    Placement placement;
    for (std::size_t r = 0U; r < triangulations->size(); ++r) {
      const auto *triangulation = std::get_if<RegionFillTriangulation>(&(*triangulations)[r]);
      if (triangulation == nullptr) return std::nullopt;
      const auto map = directional::geometry::map_region_to_unit_square(
          inputs->schedules[r], (*sides)[r], *triangulation, run.mesh.V);
      const auto *square = std::get_if<RegionSquareMap>(&map);
      if (square == nullptr) return std::nullopt;
      placement.freeVertices += square->freeVertices;
      for (std::size_t v = 0U; v < triangulation->vertices.size(); ++v) {
        placement.points.emplace_back(triangulation->vertices[v], square->positions[v].x.raw(),
                                      square->positions[v].y.raw());
      }
    }
    std::sort(placement.points.begin(), placement.points.end());
    return placement;
  };
  const auto expected = place(prescribed_sphere_run());
  ASSERT_TRUE(expected.has_value());
  EXPECT_GT(expected->freeVertices, 0U);
  const FixtureRun permuted = run_fixture_with_permuted_face_rows("sphere_prescribed");
  const auto &sourceFaces = prescribed_sphere_run().mesh.F;
  ASSERT_EQ(sourceFaces.rows(), permuted.mesh.F.rows());
  ASSERT_TRUE(permuted.mesh.V == prescribed_sphere_run().mesh.V);
  Eigen::Index moved = 0;
  for (Eigen::Index row = 0; row < sourceFaces.rows(); ++row) {
    moved += permuted.mesh.F.row(row) == sourceFaces.row(row) ? 0 : 1;
  }
  EXPECT_GT(moved, sourceFaces.rows() / 2) << "the permutation moves most rows";
  const auto actual = place(permuted);
  ASSERT_TRUE(actual.has_value());
  EXPECT_EQ(expected->freeVertices, actual->freeVertices);
  EXPECT_EQ(expected->points.size(), actual->points.size());
  EXPECT_TRUE(expected->points == actual->points) << "map positions";
}

namespace {

// The lifted-quad certificate of `support` on the sphere's source.
std::optional<QuadVertexSupportFailure> sphere_lift_certificate(const RegionQuadSupport &support) {
  const auto &run = prescribed_sphere_run();
  return directional::geometry::certify_region_quad_lift(
      support, run.mesh.V, run.mesh.F,
      *run.result.surfaceCellContext.productSnapshots.sourceTopologyRegions);
}

// `support` with only `quads` in its disc.
RegionQuadSupport with_quads(RegionQuadSupport support,
                             std::vector<std::array<std::size_t, 4>> quads) {
  support.disc.quads = std::move(quads);
  return support;
}

std::string lift_text(const std::optional<QuadVertexSupportFailure> &failure) {
  if (!failure) return "certified";
  return std::string(directional::geometry::quad_vertex_support_failure_reason_name(
             failure->reason)) +
         " quad=" + (failure->quad ? std::to_string(*failure->quad) : "-");
}

bool is_lift_refusal(const QuadVertexSupportFailureReason reason) {
  return reason == QuadVertexSupportFailureReason::LiftedQuadNotPositive ||
         reason == QuadVertexSupportFailureReason::LiftedQuadSelfIntersecting;
}

// Region 0's first product quad whose four corners are face points, so that
// every corner adds its face's normal to the quad's source support normal.
std::optional<std::array<std::size_t, 4>> first_face_point_quad(const RegionQuadSupport &support) {
  for (const auto &quad : support.disc.quads) {
    if (std::all_of(quad.begin(), quad.end(), [&](const std::size_t vertex) {
          return std::holds_alternative<directional::authority::ExactSourceFacePoint>(
              support.sourcePoints[vertex]);
        })) {
      return quad;
    }
  }
  return std::nullopt;
}

} // namespace

// Every product support of the sphere passes the lifted-quad certificate. The
// certificate evaluates the support's source points with the same evaluator the
// mesh uses; assembly copies those points into the emitted vertices
// (CertifiedQuadComplexAssembly refuses IdentifiedPointsDiffer otherwise).
TEST(RegionQuadSupport, EverySphereSupportPassesTheLiftedQuadCertificate) {
  const auto supports = sphere_support_list();
  ASSERT_TRUE(supports.has_value());
  ASSERT_EQ(8U, supports->size());
  for (const auto &support : *supports) {
    const auto failure = sphere_lift_certificate(support);
    EXPECT_FALSE(failure.has_value())
        << "region " << support.region.index() << ' ' << lift_text(failure);
  }
}

namespace {

using ExactVector = std::array<mpq_class, 3>;

std::size_t rational_limbs(const mpq_class &value) {
  return mpz_size(value.get_num_mpz_t()) + mpz_size(value.get_den_mpz_t());
}

mpq_class rational_value(const ExactRational &value) {
  return mpq_class(value.exact_numerator().raw(), value.exact_denominator().raw());
}

// The square map's work unit applied to arithmetic replayed here: every sum,
// difference, product, quotient or ordering comparison of rationals u and v
// adds (1 + |u|)(1 + |v|), where |w| is the limbs of w's numerator plus those
// of its denominator, and putting a fraction in lowest terms adds (1 + n)(1 + d)
// for its numerator's n and denominator's d limbs. A FieldExactRational result
// and an ENumber built from a numerator and a denominator are put in lowest
// terms again. Sign tests, comparisons with 1 and equality tests add nothing.
class ChargedArithmetic {
public:
  mpq_class sum(const mpq_class &u, const mpq_class &v) {
    charge(u, v);
    return u + v;
  }
  mpq_class difference(const mpq_class &u, const mpq_class &v) {
    charge(u, v);
    return u - v;
  }
  mpq_class product(const mpq_class &u, const mpq_class &v) {
    charge(u, v);
    return u * v;
  }
  mpq_class quotient(const mpq_class &u, const mpq_class &v) {
    charge(u, v);
    return u / v;
  }
  bool less(const mpq_class &u, const mpq_class &v) {
    charge(u, v);
    return u < v;
  }
  void lowest_terms(const mpq_class &w) {
    units_ += (1U + mpz_size(w.get_num_mpz_t())) * (1U + mpz_size(w.get_den_mpz_t()));
  }
  mpq_class reduced(const mpq_class &w) {
    lowest_terms(w);
    return w;
  }
  [[nodiscard]] std::size_t units() const { return units_; }

private:
  void charge(const mpq_class &u, const mpq_class &v) {
    units_ += (1U + rational_limbs(u)) * (1U + rational_limbs(v));
  }
  std::size_t units_ = 0U;
};

mpq_class charged_orientation(ChargedArithmetic &arithmetic, const FourSidedDiscPoint &a,
                              const FourSidedDiscPoint &b, const FourSidedDiscPoint &c) {
  const mpq_class first = arithmetic.product(arithmetic.difference(b.x.raw(), a.x.raw()),
                                             arithmetic.difference(c.y.raw(), a.y.raw()));
  const mpq_class second = arithmetic.product(arithmetic.difference(b.y.raw(), a.y.raw()),
                                              arithmetic.difference(c.x.raw(), a.x.raw()));
  return arithmetic.difference(first, second);
}

// The closed axis-aligned box of a triangle image.
struct ImageBox {
  mpq_class minX, maxX, minY, maxY;
};

ImageBox charged_image_box(ChargedArithmetic &arithmetic,
                           const std::array<const FourSidedDiscPoint *, 3> &corners) {
  ImageBox box{corners[0]->x.raw(), corners[0]->x.raw(), corners[0]->y.raw(),
               corners[0]->y.raw()};
  for (std::size_t k = 1U; k < 3U; ++k) {
    const mpq_class &x = corners[k]->x.raw();
    const mpq_class &y = corners[k]->y.raw();
    if (arithmetic.less(x, box.minX)) box.minX = x;
    if (arithmetic.less(box.maxX, x)) box.maxX = x;
    if (arithmetic.less(y, box.minY)) box.minY = y;
    if (arithmetic.less(box.maxY, y)) box.maxY = y;
  }
  return box;
}

bool charged_box_holds(ChargedArithmetic &arithmetic, const ImageBox &box,
                       const FourSidedDiscPoint &p) {
  return !(arithmetic.less(p.x.raw(), box.minX) || arithmetic.less(box.maxX, p.x.raw()) ||
           arithmetic.less(p.y.raw(), box.minY) || arithmetic.less(box.maxY, p.y.raw()));
}

ExactVector charged_minus(ChargedArithmetic &arithmetic, const ExactVector &a,
                          const ExactVector &b) {
  return {arithmetic.difference(a[0], b[0]), arithmetic.difference(a[1], b[1]),
          arithmetic.difference(a[2], b[2])};
}

ExactVector charged_cross(ChargedArithmetic &arithmetic, const ExactVector &a,
                          const ExactVector &b) {
  return {arithmetic.difference(arithmetic.product(a[1], b[2]), arithmetic.product(a[2], b[1])),
          arithmetic.difference(arithmetic.product(a[2], b[0]), arithmetic.product(a[0], b[2])),
          arithmetic.difference(arithmetic.product(a[0], b[1]), arithmetic.product(a[1], b[0]))};
}

mpq_class charged_dot(ChargedArithmetic &arithmetic, const ExactVector &a, const ExactVector &b) {
  return arithmetic.sum(arithmetic.sum(arithmetic.product(a[0], b[0]),
                                       arithmetic.product(a[1], b[1])),
                        arithmetic.product(a[2], b[2]));
}

// The double nearest to `value`, ties to even, as evaluate_exact_source_point
// rounds it.
double charged_nearest_double(ChargedArithmetic &arithmetic, const mpq_class &value) {
  const double toward = value.get_d();
  if (mpq_class(toward) == value) return toward;
  const double infinity = std::numeric_limits<double>::infinity();
  const double away = std::nextafter(toward, value > 0 ? infinity : -infinity);
  const mpq_class towardError = abs(arithmetic.difference(value, mpq_class(toward)));
  const mpq_class awayError = abs(arithmetic.difference(value, mpq_class(away)));
  if (arithmetic.less(towardError, awayError)) return toward;
  if (arithmetic.less(awayError, towardError)) return away;
  return (std::bit_cast<std::uint64_t>(toward) & 1U) == 0U ? toward : away;
}

// evaluate_exact_source_point's arithmetic on `point`.
std::array<double, 3> charged_source_position(ChargedArithmetic &arithmetic,
                                              const Eigen::MatrixXd &sourceVertices,
                                              const ExactSourcePoint &point) {
  std::vector<std::pair<Eigen::Index, mpq_class>> weights;
  if (const auto *vertex = std::get_if<directional::authority::SourceVertexId>(&point)) {
    weights.push_back({static_cast<Eigen::Index>(vertex->index()), mpq_class(1)});
  } else if (const auto *edge =
                 std::get_if<directional::authority::ExactSourceEdgePoint>(&point)) {
    const mpq_class parameter = rational_value(edge->parameter);
    weights.push_back({static_cast<Eigen::Index>(edge->edge.first().index()),
                       arithmetic.reduced(arithmetic.difference(mpq_class(1), parameter))});
    weights.push_back({static_cast<Eigen::Index>(edge->edge.second().index()), parameter});
  } else {
    const auto &face = std::get<directional::authority::ExactSourceFacePoint>(point);
    for (std::size_t k = 0U; k < 3U; ++k) {
      weights.push_back({static_cast<Eigen::Index>(face.face.vertices()[k].index()),
                         rational_value(face.barycentric[k])});
    }
  }
  std::array<double, 3> position{};
  for (Eigen::Index axis = 0; axis < 3; ++axis) {
    mpq_class sum(0);
    for (const auto &[vertex, weight] : weights) {
      arithmetic.lowest_terms(weight);
      const mpq_class coordinate(sourceVertices(vertex, axis));
      sum = arithmetic.sum(sum, arithmetic.product(weight, coordinate));
    }
    position[static_cast<std::size_t>(axis)] = charged_nearest_double(arithmetic, sum);
  }
  return position;
}

// certify_region_quad_lift's normal (b - a) x (c - a) of `face`'s source row.
std::optional<ExactVector> charged_face_normal(
    ChargedArithmetic &arithmetic, const directional::authority::SourceFaceTopologyKey &face) {
  const auto &run = prescribed_sphere_run();
  const auto row =
      run.result.surfaceCellContext.productSnapshots.sourceTopologyRegions->row_for_topology(face);
  if (!row) return std::nullopt;
  std::array<ExactVector, 3> corner;
  for (Eigen::Index k = 0; k < 3; ++k) {
    const int vertex = run.mesh.F(static_cast<Eigen::Index>(row->index()), k);
    for (Eigen::Index axis = 0; axis < 3; ++axis) {
      corner[static_cast<std::size_t>(k)][static_cast<std::size_t>(axis)] =
          mpq_class(run.mesh.V(vertex, axis));
    }
  }
  return charged_cross(arithmetic, charged_minus(arithmetic, corner[1], corner[0]),
                       charged_minus(arithmetic, corner[2], corner[0]));
}

// Sphere region `r`'s quad support, located and certified again here with
// every exact operation of locate_region_quad_vertices and
// certify_region_quad_lift on the same values charged by the square map's
// work unit. The replay must give the product's source points, evaluated
// corners and certificate; the charges, by phase, are printed, not asserted.
// Also printed: how many (quad vertex, triangle) pairs have the vertex in the
// triangle image's closed box, which every image holding the vertex does, and
// what the box tests and the location of only those pairs would be charged.
void publish_sphere_support_charge(const std::size_t r) {
  const auto inputs = sphere_region_inputs();
  const auto &maps = sphere_square_maps();
  ASSERT_TRUE(inputs && maps);
  ASSERT_LT(r, maps->size());
  const auto *map = std::get_if<RegionSquareMap>(&(*maps)[r]);
  const auto embedded = region_embedding(inputs->sides[r]);
  ASSERT_TRUE(map != nullptr && embedded.has_value());
  const auto &run = prescribed_sphere_run();
  const auto &snapshots = run.result.surfaceCellContext.productSnapshots;
  const auto &triangulation = inputs->triangulations[r];
  const auto located = directional::geometry::locate_region_quad_vertices(
      *snapshots.globalTopologyPlan, *snapshots.globalConformityBaseline, inputs->schedules[r],
      inputs->sides[r], triangulation, *map, *embedded,
      sphere_source_publisher());
  const auto *support = std::get_if<RegionQuadSupport>(&located);
  ASSERT_NE(nullptr, support) << quad_support_failure_text(located);
  ASSERT_EQ(embedded->positions.size(), support->sourcePoints.size());

  ChargedArithmetic area, location, lift, certificate, boxTests;
  std::vector<mpq_class> areas;
  std::vector<ImageBox> boxes;
  std::vector<std::array<ExactVector, 3>> corners;
  for (const auto &triangle : triangulation.triangles) {
    const auto &v = triangle.vertices;
    const std::array<const FourSidedDiscPoint *, 3> image{
        &map->positions[v[0]], &map->positions[v[1]], &map->positions[v[2]]};
    areas.push_back(charged_orientation(area, *image[0], *image[1], *image[2]));
    boxes.push_back(charged_image_box(boxTests, image));
    std::array<ExactVector, 3> barycentric;
    for (std::size_t k = 0U; k < 3U; ++k) {
      const ExactSourcePoint &vertex = triangulation.vertices[v[k]];
      if (const auto *edge = std::get_if<directional::authority::ExactSourceEdgePoint>(&vertex)) {
        area.reduced(area.difference(mpq_class(1), rational_value(edge->parameter)));
      }
      const auto at = key_barycentric(triangle.face, vertex);
      ASSERT_TRUE(at.has_value());
      for (std::size_t i = 0U; i < 3U; ++i) barycentric[k][i] = rational_value((*at)[i]);
    }
    corners.push_back(barycentric);
  }

  std::size_t boxedPairs = 0U, liftPairs = 0U, boxedLocation = 0U;
  for (std::size_t q = 0U; q < embedded->positions.size(); ++q) {
    const FourSidedDiscPoint &p = embedded->positions[q];
    std::optional<ExactSourcePoint> point;
    for (std::size_t t = 0U; t < triangulation.triangles.size(); ++t) {
      const auto &v = triangulation.triangles[t].vertices;
      const auto &a = map->positions[v[0]];
      const auto &b = map->positions[v[1]];
      const auto &c = map->positions[v[2]];
      const bool boxed = charged_box_holds(boxTests, boxes[t], p);
      const std::size_t before = location.units();
      const ExactVector weights{charged_orientation(location, p, b, c),
                                charged_orientation(location, a, p, c),
                                charged_orientation(location, a, b, p)};
      if (boxed) {
        ++boxedPairs;
        boxedLocation += location.units() - before;
      }
      if (sgn(weights[0]) < 0 || sgn(weights[1]) < 0 || sgn(weights[2]) < 0) continue;
      ++liftPairs;
      EXPECT_TRUE(boxed) << "quad vertex " << q << " triangle " << t;
      ExactVector source{mpq_class(0), mpq_class(0), mpq_class(0)};
      for (std::size_t k = 0U; k < 3U; ++k) {
        // In lowest terms as an ENumber and again as a FieldExactRational.
        const mpq_class lambda = lift.reduced(lift.reduced(lift.quotient(weights[k], areas[t])));
        for (std::size_t i = 0U; i < 3U; ++i) {
          const mpq_class term = lift.reduced(lift.product(lambda, corners[t][k][i]));
          source[i] = lift.reduced(lift.sum(source[i], term));
        }
      }
      // canonical_exact_source_face_point adds the coordinates up.
      mpq_class total(0);
      std::array<ExactRational, 3> barycentric;
      for (std::size_t i = 0U; i < 3U; ++i) {
        total = lift.reduced(lift.sum(total, source[i]));
        barycentric[i] = *ExactRational::from_exact_fraction(EInt(source[i].get_num()),
                                                             EInt(source[i].get_den()));
      }
      const auto canonical = directional::authority::canonical_exact_source_face_point(
          triangulation.triangles[t].face, barycentric).to_optional();
      ASSERT_TRUE(canonical.has_value()) << "quad vertex " << q << " triangle " << t;
      if (point) {
        ASSERT_TRUE(*point == *canonical) << "quad vertex " << q << " triangle " << t;
      }
      point = *canonical;
    }
    ASSERT_TRUE(point.has_value()) << "quad vertex " << q;
    ASSERT_TRUE(*point == support->sourcePoints[q]) << "quad vertex " << q;
  }

  for (const auto &quad : support->disc.quads) {
    std::array<ExactVector, 4> corner;
    ExactVector normal{mpq_class(0), mpq_class(0), mpq_class(0)};
    for (std::size_t c = 0U; c < 4U; ++c) {
      const ExactSourcePoint &point = support->sourcePoints[quad[c]];
      const auto position = charged_source_position(certificate, run.mesh.V, point);
      const auto expected = directional::geometry::evaluate_exact_source_point(run.mesh.V, point);
      ASSERT_TRUE(expected.has_value());
      for (std::size_t axis = 0U; axis < 3U; ++axis) {
        ASSERT_EQ(std::bit_cast<std::uint64_t>((*expected)(static_cast<Eigen::Index>(axis))),
                  std::bit_cast<std::uint64_t>(position[axis]));
        corner[c][axis] = mpq_class(position[axis]);
      }
      if (const auto *facePoint =
              std::get_if<directional::authority::ExactSourceFacePoint>(&point)) {
        const auto faceNormal = charged_face_normal(certificate, facePoint->face);
        ASSERT_TRUE(faceNormal.has_value());
        for (std::size_t k = 0U; k < 3U; ++k) {
          normal[k] = certificate.sum(normal[k], (*faceNormal)[k]);
        }
      }
    }
    for (std::size_t c = 0U; c < 4U; ++c) {
      const ExactVector turn =
          charged_cross(certificate, charged_minus(certificate, corner[c], corner[(c + 3U) % 4U]),
                        charged_minus(certificate, corner[(c + 1U) % 4U], corner[c]));
      ASSERT_GT(sgn(charged_dot(certificate, turn, normal)), 0);
    }
  }
  ASSERT_FALSE(sphere_lift_certificate(*support).has_value());

  std::size_t mapLimbs = 0U, discLimbs = 0U, sourceLimbs = 0U;
  for (const auto &position : map->positions) {
    mapLimbs = std::max(
        {mapLimbs, rational_limbs(position.x.raw()), rational_limbs(position.y.raw())});
  }
  for (const auto &position : embedded->positions) {
    discLimbs = std::max(
        {discLimbs, rational_limbs(position.x.raw()), rational_limbs(position.y.raw())});
  }
  for (const auto &point : support->sourcePoints) {
    if (const auto *edge = std::get_if<directional::authority::ExactSourceEdgePoint>(&point)) {
      sourceLimbs = std::max(sourceLimbs, rational_limbs(rational_value(edge->parameter)));
    } else if (const auto *face =
                   std::get_if<directional::authority::ExactSourceFacePoint>(&point)) {
      for (const auto &coordinate : face->barycentric) {
        sourceLimbs = std::max(sourceLimbs, rational_limbs(rational_value(coordinate)));
      }
    }
  }
  const std::size_t quadVertices = embedded->positions.size();
  const std::size_t triangles = triangulation.triangles.size();
  std::cout << "SphereRegionSupportCharge region=" << r << " quadVertices=" << quadVertices
            << " triangles=" << triangles << " pairs=" << quadVertices * triangles
            << " boxedPairs=" << boxedPairs << " liftPairs=" << liftPairs
            << " mapLimbs=" << mapLimbs << " discLimbs=" << discLimbs
            << " sourceLimbs=" << sourceLimbs << " area=" << area.units()
            << " location=" << location.units() << " lift=" << lift.units()
            << " certificate=" << certificate.units()
            << " total=" << area.units() + location.units() + lift.units() + certificate.units()
            << " boxTests=" << boxTests.units() << " boxedLocation=" << boxedLocation << '\n';
}

} // namespace

TEST(RegionQuadSupportCharge, SphereRegion0IsPublished) { publish_sphere_support_charge(0U); }
TEST(RegionQuadSupportCharge, SphereRegion1IsPublished) { publish_sphere_support_charge(1U); }
TEST(RegionQuadSupportCharge, SphereRegion2IsPublished) { publish_sphere_support_charge(2U); }
TEST(RegionQuadSupportCharge, SphereRegion3IsPublished) { publish_sphere_support_charge(3U); }
TEST(RegionQuadSupportCharge, SphereRegion4IsPublished) { publish_sphere_support_charge(4U); }
TEST(RegionQuadSupportCharge, SphereRegion5IsPublished) { publish_sphere_support_charge(5U); }
TEST(RegionQuadSupportCharge, SphereRegion6IsPublished) { publish_sphere_support_charge(6U); }
TEST(RegionQuadSupportCharge, SphereRegion7IsPublished) { publish_sphere_support_charge(7U); }

// Every sphere region's support is charged its schedule steps, then exactly
// the arithmetic its replay is charged, then its boundary steps. With W the
// sum, the support is built at W and refused as over the work limit at W - 1
// in the boundary check; with the schedule steps and the replayed charge
// alone it is refused in the boundary check, and one short of them at the
// last quad vertex.
TEST(RegionQuadSupport, EverySphereRegionIsChargedItsReplayedArithmetic) {
  const auto inputs = sphere_region_inputs();
  const auto &maps = sphere_square_maps();
  const auto &supports = sphere_quad_supports();
  ASSERT_TRUE(inputs && maps && supports);
  ASSERT_EQ(8U, inputs->triangulations.size());
  const auto &snapshots = prescribed_sphere_run().result.surfaceCellContext.productSnapshots;
  for (std::size_t r = 0U; r < inputs->triangulations.size(); ++r) {
    const auto *map = std::get_if<RegionSquareMap>(&(*maps)[r]);
    const auto embedded = region_embedding(inputs->sides[r]);
    ASSERT_TRUE(map != nullptr && embedded.has_value()) << "region " << r;
    const auto locate = [&](const std::size_t workLimit) {
      return directional::geometry::locate_region_quad_vertices(
          *snapshots.globalTopologyPlan, *snapshots.globalConformityBaseline,
          inputs->schedules[r], inputs->sides[r], inputs->triangulations[r], *map, *embedded,
          sphere_source_publisher(), workLimit);
    };
    const auto refusal = [&](const std::size_t workLimit) {
      const auto result = locate(workLimit);
      const auto *failure = std::get_if<QuadVertexSupportFailure>(&result);
      return failure == nullptr ? std::optional<QuadVertexSupportFailure>{}
                                : std::optional<QuadVertexSupportFailure>{*failure};
    };
    std::size_t scheduleSteps = 0U;
    for (const auto &side : inputs->sides[r].sides) scheduleSteps += side.scheduleSideCount;
    const std::size_t located = scheduleSteps + replayed_support_arithmetic(r);
    const std::size_t total =
        replayed_support_arithmetic(r) +
        support_unit_steps(inputs->schedules[r], inputs->sides[r], embedded->disc);
    const auto at = locate(total);
    ASSERT_TRUE(std::holds_alternative<RegionQuadSupport>(at))
        << "region " << r << ' ' << quad_support_failure_text(at);
    EXPECT_TRUE(at == (*supports)[r]) << "region " << r;
    const auto below = refusal(total - 1U);
    ASSERT_TRUE(below.has_value()) << "region " << r;
    EXPECT_EQ(QuadVertexSupportFailureReason::WorkLimitExceeded, below->reason) << "region " << r;
    EXPECT_FALSE(below->quadVertex.has_value()) << "region " << r;
    const auto boundary = refusal(located);
    ASSERT_TRUE(boundary.has_value()) << "region " << r;
    EXPECT_EQ(QuadVertexSupportFailureReason::WorkLimitExceeded, boundary->reason)
        << "region " << r;
    EXPECT_FALSE(boundary->quadVertex.has_value()) << "region " << r;
    const auto last = refusal(located - 1U);
    ASSERT_TRUE(last.has_value()) << "region " << r;
    EXPECT_EQ(QuadVertexSupportFailureReason::WorkLimitExceeded, last->reason) << "region " << r;
    EXPECT_EQ(std::optional<std::size_t>{embedded->disc.vertexCount - 1U}, last->quadVertex)
        << "region " << r;
  }
}

// Every sphere region is supported within an eighth of the default work
// limit, as it is under the default limit itself.
TEST(RegionQuadSupport, EverySphereRegionIsSupportedWithinAnEighthOfTheWorkLimit) {
  const auto inputs = sphere_region_inputs();
  const auto &maps = sphere_square_maps();
  const auto &supports = sphere_quad_supports();
  ASSERT_TRUE(inputs && maps && supports);
  const auto limited = support_sphere_regions(
      *inputs, *maps, directional::geometry::kRegionQuadSupportWorkLimit / 8U);
  ASSERT_TRUE(limited.has_value());
  ASSERT_EQ(8U, limited->size());
  for (std::size_t r = 0U; r < limited->size(); ++r) {
    ASSERT_TRUE(std::holds_alternative<RegionQuadSupport>((*limited)[r]))
        << "region " << r << ' ' << quad_support_failure_text((*limited)[r]);
    EXPECT_TRUE((*limited)[r] == (*supports)[r]) << "region " << r;
  }
}

namespace {

// Sphere region r's lift certificate charge, given by the same exact replay
// at commit c5c59a790 (the rule of certify_region_quad_lift, on the published
// support points). It is the program's work threshold for that certificate.
std::size_t replayed_certificate_arithmetic(const std::size_t r) {
  constexpr std::array<std::size_t, 8> charges{100688422U, 89154079U, 1762342U,   86213070U,
                                               1751395U,   111338491U, 97764064U, 78496964U};
  return charges.at(r);
}

std::optional<QuadVertexSupportFailure> limited_sphere_lift_certificate(
    const RegionQuadSupport &support, const std::size_t workLimit) {
  const auto &run = prescribed_sphere_run();
  return directional::geometry::certify_region_quad_lift(
      support, run.mesh.V, run.mesh.F,
      *run.result.surfaceCellContext.productSnapshots.sourceTopologyRegions, workLimit);
}

} // namespace

// Every sphere region's lift certificate is charged exactly the arithmetic
// its replay is charged: certified at that charge, and one short of it
// refused as over the work limit at the last quad, whose last dot product is
// the last charge.
TEST(RegionQuadSupport, EverySphereLiftIsCertifiedAtExactlyItsReplayedCharge) {
  const auto &supports = sphere_quad_supports();
  ASSERT_TRUE(supports.has_value());
  ASSERT_EQ(8U, supports->size());
  for (std::size_t r = 0U; r < supports->size(); ++r) {
    const auto *support = std::get_if<RegionQuadSupport>(&(*supports)[r]);
    ASSERT_NE(nullptr, support) << "region " << r;
    ASSERT_FALSE(support->disc.quads.empty()) << "region " << r;
    const std::size_t charge = replayed_certificate_arithmetic(r);
    const auto at = limited_sphere_lift_certificate(*support, charge);
    EXPECT_FALSE(at.has_value()) << "region " << r << ' '
                                 << (at ? directional::geometry::
                                                  quad_vertex_support_failure_reason_name(
                                                      at->reason)
                                        : "");
    const auto below = limited_sphere_lift_certificate(*support, charge - 1U);
    ASSERT_TRUE(below.has_value()) << "region " << r;
    EXPECT_EQ(QuadVertexSupportFailureReason::WorkLimitExceeded, below->reason) << "region " << r;
    EXPECT_EQ(std::optional<std::size_t>{support->disc.quads.size() - 1U}, below->quad)
        << "region " << r;
  }
}

// Every sphere region's lift is certified within an eighth of the default
// work limit.
TEST(RegionQuadSupport, EverySphereLiftIsCertifiedWithinAnEighthOfTheWorkLimit) {
  const auto &supports = sphere_quad_supports();
  ASSERT_TRUE(supports.has_value());
  ASSERT_EQ(8U, supports->size());
  for (std::size_t r = 0U; r < supports->size(); ++r) {
    const auto *support = std::get_if<RegionQuadSupport>(&(*supports)[r]);
    ASSERT_NE(nullptr, support) << "region " << r;
    const auto certified = limited_sphere_lift_certificate(
        *support, directional::geometry::kRegionQuadSupportWorkLimit / 8U);
    EXPECT_FALSE(certified.has_value()) << "region " << r;
  }
}

namespace {

// A charge that counts its calls and refuses once `allowed` have been made.
class CountingCharge final : public directional::geometry::ExactArithmeticCharge {
public:
  explicit CountingCharge(const std::size_t allowed) : allowed_(allowed) {}
  bool operation(const mpq_class &, const mpq_class &) override { return take(); }
  bool lowest_terms(const mpq_class &) override { return take(); }
  [[nodiscard]] std::size_t calls() const { return calls_; }

private:
  bool take() {
    if (calls_ >= allowed_) return false;
    ++calls_;
    return true;
  }
  std::size_t allowed_ = 0U;
  std::size_t calls_ = 0U;
};

} // namespace

// The charged and uncharged forms of evaluate_exact_source_point give
// bitwise-equal doubles at every source point of every sphere support, and
// the charged form is refused, with no position, when its charge refuses
// the last operation it takes.
TEST(AssembledQuadMeshGeometry, ChargedSourcePointEvaluationMatchesTheUnchargedBitwise) {
  const auto &supports = sphere_quad_supports();
  ASSERT_TRUE(supports.has_value());
  const auto &V = prescribed_sphere_run().mesh.V;
  std::size_t points = 0U;
  for (const auto &result : *supports) {
    const auto *support = std::get_if<RegionQuadSupport>(&result);
    ASSERT_NE(nullptr, support);
    for (const auto &point : support->sourcePoints) {
      const auto plain = directional::geometry::evaluate_exact_source_point(V, point);
      ASSERT_TRUE(plain.has_value());
      CountingCharge unlimited(std::numeric_limits<std::size_t>::max());
      const auto charged = directional::geometry::evaluate_exact_source_point(V, point, unlimited);
      const auto *position = std::get_if<Eigen::Vector3d>(&charged);
      ASSERT_NE(nullptr, position);
      for (Eigen::Index axis = 0; axis < 3; ++axis) {
        ASSERT_EQ(std::bit_cast<std::uint64_t>((*plain)(axis)),
                  std::bit_cast<std::uint64_t>((*position)(axis)));
      }
      ASSERT_GT(unlimited.calls(), 0U);
      CountingCharge short_(unlimited.calls() - 1U);
      const auto refused = directional::geometry::evaluate_exact_source_point(V, point, short_);
      ASSERT_TRUE(std::holds_alternative<directional::geometry::ChargedEvaluationFailure>(refused));
      EXPECT_EQ(directional::geometry::ChargedEvaluationFailure::ChargeRefused,
                std::get<directional::geometry::ChargedEvaluationFailure>(refused));
      ++points;
    }
  }
  EXPECT_GT(points, 0U);
}

// The uniform-weight maps give parameter-positive maps whose lift the quality
// census finds self-intersecting at some quads. The census runs on the
// uniform-weight supports through the public seam, assembly and mesh stages,
// and each of its self-intersecting quads is bound to its region-local quad
// by its four vertices. Each of those quads, checked alone, is refused with a
// lift reason, and the supports located through the public stages and
// certified in plan order, as the chain does, are refused with a lift reason
// somewhere. Which quads are hit, which is refused first, and the reasons, are
// printed, not asserted. Fails if the census finds no self-intersecting quad.
TEST(RegionQuadSupport, UniformWeightLiftIsRefusedAtACensusQuadHit) {
  const auto regions = sphere_region_inputs();
  const auto &maps = sphere_square_maps();
  ASSERT_TRUE(regions && maps);
  std::vector<RegionSquareMapResult> uniformMaps;
  for (std::size_t r = 0U; r < regions->triangulations.size(); ++r) {
    const auto *product = std::get_if<RegionSquareMap>(&(*maps)[r]);
    ASSERT_NE(nullptr, product);
    const auto map = uniform_square_map(regions->triangulations[r], *product);
    ASSERT_TRUE(map.has_value()) << "region " << regions->triangulations[r].region.index();
    uniformMaps.push_back(*map);
  }
  const auto located = support_sphere_regions(*regions, uniformMaps);
  ASSERT_TRUE(located.has_value());
  std::optional<QuadVertexSupportFailure> first;
  std::map<std::size_t, RegionQuadSupport> byRegion;
  std::vector<RegionQuadSupport> supports;
  for (const auto &result : *located) {
    const auto *support = std::get_if<RegionQuadSupport>(&result);
    ASSERT_NE(nullptr, support) << quad_support_failure_text(result);
    byRegion.emplace(support->region.index(), *support);
    supports.push_back(*support);
    if (!first) first = sphere_lift_certificate(*support);
  }
  std::cout << "UniformLiftFirstRefusal region="
            << (first && first->region ? std::to_string(first->region->index()) : "-") << ' '
            << lift_text(first) << '\n';
  const auto certified = certify_sphere_seams(regions->schedules, regions->sides, supports);
  const auto *seams = std::get_if<std::vector<CertifiedSeam>>(&certified);
  ASSERT_NE(nullptr, seams) << seam_failure_text(certified);
  const SphereAssemblyInputs assembly{*regions, supports, *seams};
  const auto assembled = assemble_sphere(assembly, assembly.supports, assembly.seams);
  const auto *complex = std::get_if<AssembledQuadComplex>(&assembled);
  ASSERT_NE(nullptr, complex) << assembly_failure_text(assembled);
  const auto &source = prescribed_sphere_run().mesh;
  const auto mesh = directional::geometry::assembled_quad_mesh(*complex, source.V);
  ASSERT_TRUE(mesh.has_value());
  const auto census = quality_census(*complex, *mesh, source);
  ASSERT_FALSE(census.quadHits.empty())
      << "the uniform-weight census finds no self-intersecting quad";
  // Region-local quads by their four global vertices.
  std::map<std::pair<std::size_t, std::size_t>, std::size_t> globalOf;
  for (std::size_t v = 0U; v < complex->vertices.size(); ++v) {
    for (const auto &origin : complex->vertices[v].origins) {
      globalOf[{origin.region.index(), origin.localVertex}] = v;
    }
  }
  using RegionQuad = std::pair<std::size_t, std::size_t>;
  std::map<std::set<std::size_t>, std::vector<RegionQuad>> localOf;
  for (const auto &support : supports) {
    for (std::size_t q = 0U; q < support.disc.quads.size(); ++q) {
      std::set<std::size_t> global;
      for (const std::size_t vertex : support.disc.quads[q]) {
        const auto found = globalOf.find({support.region.index(), vertex});
        ASSERT_NE(globalOf.end(), found);
        global.insert(found->second);
      }
      localOf[global].emplace_back(support.region.index(), q);
    }
  }
  for (const int face : census.quadHits) {
    const auto &corners = mesh->quads[static_cast<std::size_t>(face)];
    const auto bound = localOf.find(std::set<std::size_t>(corners.begin(), corners.end()));
    ASSERT_NE(localOf.end(), bound) << "face " << face << " binds to no region-local quad";
    for (const auto &[region, quad] : bound->second) {
      const auto found = byRegion.find(region);
      ASSERT_NE(byRegion.end(), found);
      ASSERT_LT(quad, found->second.disc.quads.size());
      const auto alone =
          sphere_lift_certificate(with_quads(found->second, {found->second.disc.quads[quad]}));
      std::cout << "UniformLiftCensusQuad region=" << region << " localQuad=" << quad
                << " face=" << face << ' ' << lift_text(alone) << '\n';
      ASSERT_TRUE(alone.has_value()) << "region " << region << " quad " << quad << " certified";
      EXPECT_TRUE(is_lift_refusal(alone->reason)) << lift_text(alone);
      EXPECT_EQ(std::optional<std::size_t>{0U}, alone->quad);
    }
  }
  ASSERT_TRUE(first.has_value()) << "the uniform-weight lift passes the certificate";
  EXPECT_TRUE(is_lift_refusal(first->reason)) << lift_text(first);
  EXPECT_TRUE(first->region.has_value() && first->quad.has_value()) << lift_text(first);
}

// A certified quad with its corners reversed: every projected corner turns
// clockwise, so the second quad of the support is refused as not positive.
TEST(RegionQuadSupport, RefusesAReversedLiftedQuadAsNotPositive) {
  const auto supports = sphere_support_list();
  ASSERT_TRUE(supports.has_value() && !supports->empty());
  const auto &support = supports->front();
  const auto quad = first_face_point_quad(support);
  ASSERT_TRUE(quad.has_value());
  ASSERT_FALSE(sphere_lift_certificate(with_quads(support, {*quad})).has_value());
  const std::array<std::size_t, 4> reversed{(*quad)[0], (*quad)[3], (*quad)[2], (*quad)[1]};
  const auto failure = sphere_lift_certificate(with_quads(support, {*quad, reversed}));
  ASSERT_TRUE(failure.has_value());
  EXPECT_EQ(QuadVertexSupportFailureReason::LiftedQuadNotPositive, failure->reason);
  EXPECT_TRUE(failure->region == std::optional{support.region});
  EXPECT_EQ(std::optional<std::size_t>{1U}, failure->quad);
}

// A certified quad with its last two corners swapped: its edges now include
// both diagonals of a strictly convex projected quad, which cross, so the
// second quad of the support is refused as self-intersecting.
TEST(RegionQuadSupport, RefusesABowTieLiftedQuadAsSelfIntersecting) {
  const auto supports = sphere_support_list();
  ASSERT_TRUE(supports.has_value() && !supports->empty());
  const auto &support = supports->front();
  const auto quad = first_face_point_quad(support);
  ASSERT_TRUE(quad.has_value());
  ASSERT_FALSE(sphere_lift_certificate(with_quads(support, {*quad})).has_value());
  const std::array<std::size_t, 4> bowTie{(*quad)[0], (*quad)[1], (*quad)[3], (*quad)[2]};
  const auto failure = sphere_lift_certificate(with_quads(support, {*quad, bowTie}));
  ASSERT_TRUE(failure.has_value());
  EXPECT_EQ(QuadVertexSupportFailureReason::LiftedQuadSelfIntersecting, failure->reason);
  EXPECT_TRUE(failure->region == std::optional{support.region});
  EXPECT_EQ(std::optional<std::size_t>{1U}, failure->quad);
}

namespace {

// Every support quad of the chain, keyed by the chain mesh vertices its
// corners stand for, as "region:localQuad". The chain mesh keeps the
// complex's vertex ids (assembled_quad_mesh), and each complex vertex lists
// the region-local vertices it stands for.
std::map<std::vector<int>, std::string> chain_region_local_quads(
    const RegionQuadChainProducts &chain) {
  std::map<std::pair<std::size_t, std::size_t>, int> globalOf;
  for (std::size_t g = 0U; g < chain.complex.vertices.size(); ++g) {
    for (const auto &origin : chain.complex.vertices[g].origins) {
      globalOf[{origin.region.index(), origin.localVertex}] = static_cast<int>(g);
    }
  }
  std::map<std::vector<int>, std::string> joined;
  for (const auto &support : chain.supports) {
    for (std::size_t q = 0U; q < support.disc.quads.size(); ++q) {
      std::vector<int> corners;
      for (const std::size_t local : support.disc.quads[q]) {
        const auto found = globalOf.find({support.region.index(), local});
        corners.push_back(found == globalOf.end() ? -1 : found->second);
      }
      std::string &text = joined[corners];
      if (!text.empty()) text += ',';
      text += std::to_string(support.region.index()) + ':' + std::to_string(q);
    }
  }
  return joined;
}

// The sphere chain's final validation inputs completed into the arguments of
// the pipeline's pre-optimizer gate: validate_source_authoritative_final_surface_mesh
// called as the pipeline calls it (RemeshPipeline.cpp:14998-15001), with the
// constraints the pipeline assembles there (:14831-14983) taken from the
// sphere run's products, on the branch without source-grid recovery. The
// vertex chart authority is the builder's, projected from the chain lineage
// as the phase-front branch projects it (:14909-14913).
struct SphereChainGateInputs {
  SphereChainFinalValidationInputs validation;
  directional::geometry::SurfaceOptimizationOptions options;
  directional::geometry::SurfaceOptimizationResult checkpoint;
  Eigen::Index singularities = 0;
};

// Fills `gate`; returns the first failed premise, or "" when every input was
// built: the inputs are the chain's own mesh, the field, size and singularity
// inputs are complete, and the sphere has no rails and no boundary.
std::string build_sphere_chain_gate_inputs(SphereChainGateInputs &gate) {
  namespace g = directional::geometry;
  SphereChainFinalValidationInputs &inputs = gate.validation;
  const std::string premise = build_sphere_chain_final_validation_inputs(inputs);
  if (!premise.empty()) return premise;
  const auto *chain = sphere_chain_products();
  if (chain == nullptr) return "the sphere chain did not complete";
  if (inputs.quads.rows() <= 0) return "premise failed: the chain mesh has quads";
  if (!(inputs.mesh.vertexPositions == chain->mesh.vertexPositions)) {
    return "premise failed: the measured positions are the chain mesh's";
  }
  if (chain->mesh.quads != inputs.mesh.quads) {
    return "premise failed: the measured quads are the chain mesh's";
  }
  const auto &run = prescribed_sphere_run();
  const auto &context = run.result.surfaceCellContext;
  const auto &snapshots = context.productSnapshots;
  if (!snapshots.authoritativeRails.empty()) return "premise failed: the sphere has no rails";
  if (!snapshots.hasCrossField || !snapshots.crossField.singularitiesComputed) {
    return "premise failed: the sphere run kept its cross field and singularities";
  }
  const auto &field = snapshots.crossField;
  if (field.primaryDirections.rows() != run.mesh.F.rows() ||
      field.secondaryDirections.rows() != run.mesh.F.rows()) {
    return "premise failed: one field row per source face";
  }
  if (field.singularCycles.size() != field.singularIndices.size() ||
      field.singularCycles.size() <= 0) {
    return "premise failed: the sphere field is singular";
  }
  if (!context.hasMetricField || context.metricField.targetSize.size() != run.mesh.V.rows()) {
    return "premise failed: the sphere run kept one target size per source vertex";
  }
  if (run.mesh.faceNormals.rows() != run.mesh.F.rows()) {
    return "premise failed: one normal per source face";
  }

  g::SurfaceOptimizationConstraints &constraints = inputs.constraints;
  constraints.sourceNormals = run.mesh.faceNormals;
  constraints.sourceFieldX = field.primaryDirections;
  constraints.sourceFieldY = field.secondaryDirections;
  constraints.constrainVerticesToProvenanceEntities = false;
  constraints.sourceVertexFaces.resize(static_cast<std::size_t>(run.mesh.V.rows()));
  for (int face = 0; face < run.mesh.F.rows(); ++face) {
    for (int corner = 0; corner < run.mesh.F.cols(); ++corner) {
      const int vertex = run.mesh.F(face, corner);
      if (vertex >= 0 && vertex < run.mesh.V.rows()) {
        constraints.sourceVertexFaces[static_cast<std::size_t>(vertex)].push_back(face);
      }
      const int next = run.mesh.F(face, (corner + 1) % run.mesh.F.cols());
      if (vertex >= 0 && next >= 0 && vertex != next) {
        constraints.sourceEdgeFaces[std::minmax(vertex, next)].push_back(face);
      }
    }
  }
  constraints.localTargetSize = context.metricField.targetSize;
  if (!constraints.authoritativeBoundaryLoops.empty() ||
      !constraints.authoritativeBoundaryEdges.empty()) {
    return "premise failed: the sphere has no boundary loop";
  }
  g::fill_required_singularity_valence_targets(
      run.mesh.V, run.mesh.F, field.singularCycles, field.singularIndices,
      inputs.mesh.vertexPositions, inputs.mesh.vertexProvenance, constraints);
  gate.options.targetSize = context.metricField.targetSize.mean();
  const auto runOptions = surface_cell_options(-1);
  gate.options.enforceOptimizerTimeGate = runOptions.surfaceCells.enforceOptimizerTimeGate;
  gate.options.maxOptimizerTimeRatio = runOptions.surfaceCells.maxOptimizerTimeRatio;
  gate.checkpoint.vertices = inputs.mesh.vertexPositions;
  gate.checkpoint.quads = inputs.quads;
  gate.checkpoint.vertexProvenance = inputs.mesh.vertexProvenance;
  gate.singularities = field.singularCycles.size();
  return {};
}

directional::geometry::SurfaceFinalValidationReport run_sphere_chain_final_gate(
    const SphereChainGateInputs &gate) {
  return directional::geometry::validate_source_authoritative_final_surface_mesh(
      gate.checkpoint.vertices, gate.checkpoint.quads, gate.validation.constraints,
      gate.checkpoint, gate.options, 0.0, std::numeric_limits<double>::infinity());
}

// Prints the gate's inputs, every report field and every strict issue.
void print_sphere_chain_final_gate_receipt(
    const SphereChainGateInputs &gate, const RegionQuadChainProducts &chain,
    const directional::geometry::SurfaceFinalValidationReport &report) {
  std::ostringstream receipt;
  receipt.precision(17);
  receipt << std::boolalpha;
  const auto line = [&](const char *name, const auto value) {
    receipt << "SphereChainFinalGate " << name << '=' << value << '\n';
  };
  line("quads", gate.validation.quads.rows());
  line("vertices", gate.validation.mesh.vertexPositions.rows());
  line("singularities", gate.singularities);
  line("optionsTargetSize", gate.options.targetSize);
  line("accepted", report.accepted);
  line("quadToSourceP95", report.quadToSourceP95);
  line("quadToSourceMax", report.quadToSourceMax);
  line("sourceToOutputP95", report.sourceToOutputP95);
  line("sourceToOutputMax", report.sourceToOutputMax);
  line("surfaceP95", report.surfaceP95);
  line("surfaceMax", report.surfaceMax);
  line("normalP95Degrees", report.normalP95Degrees);
  line("featureP95", report.featureP95);
  line("featureMax", report.featureMax);
  line("featureTangentP95Degrees", report.featureTangentP95Degrees);
  line("fieldMedianDegrees", report.fieldMedianDegrees);
  line("fieldP95Degrees", report.fieldP95Degrees);
  line("sizeP5", report.sizeP5);
  line("sizeP95", report.sizeP95);
  line("angleMinDegrees", report.angleMinDegrees);
  line("angleMaxDegrees", report.angleMaxDegrees);
  line("angleP5Degrees", report.angleP5Degrees);
  line("angleP95Degrees", report.angleP95Degrees);
  line("warpageP95Degrees", report.warpageP95Degrees);
  line("warpageMaxDegrees", report.warpageMaxDegrees);
  line("aspectP95", report.aspectP95);
  line("aspectP99", report.aspectP99);
  line("scaledJacobianMin", report.scaledJacobianMin);
  line("scaledJacobianP5", report.scaledJacobianP5);
  line("tJunctions", report.tJunctions);
  line("nonManifold", report.nonManifold);
  line("degenerate", report.degenerate);
  line("inverted", report.inverted);
  line("selfIntersecting", report.selfIntersecting);
  line("nonConvex", report.nonConvex);
  line("boundaryValenceTargetCount", report.boundaryValenceTargetCount);
  line("boundaryValenceMismatchCount", report.boundaryValenceMismatchCount);
  line("requiredSingularityValenceTargetCount", report.requiredSingularityValenceTargetCount);
  line("requiredSingularityValenceMismatchCount", report.requiredSingularityValenceMismatchCount);
  line("quadToSourceSampleCount", report.quadToSourceSampleCount);
  line("sourceToOutputSampleCount", report.sourceToOutputSampleCount);
  line("topologyHashFixed", report.topologyHashFixed);
  line("featureParametersOrdered", report.featureParametersOrdered);
  line("projectionStayedOnComponents", report.projectionStayedOnComponents);
  line("optimizerTimeWithinGate", report.optimizerTimeWithinGate);
  line("strictValidationUsed", report.strictValidationUsed);
  line("authoritativeBoundaryUsed", report.authoritativeBoundaryUsed);
  line("authoritativeFeatureRailsUsed", report.authoritativeFeatureRailsUsed);
  line("provenanceValidationUsed", report.provenanceValidationUsed);
  line("sourceAuthoritativeValidationUsed", report.sourceAuthoritativeValidationUsed);
  line("spatialAccelerationUsed", report.spatialAccelerationUsed);
  line("orderedBoundaryCyclesPassed", report.orderedBoundaryCyclesPassed);
  line("authoritativeFeatureRailsPassed", report.authoritativeFeatureRailsPassed);
  line("localSheetCompatibilityPassed", report.localSheetCompatibilityPassed);
  line("connectedComponentMismatchCount", report.connectedComponentMismatchCount);
  line("eulerCharacteristicMismatchCount", report.eulerCharacteristicMismatchCount);
  line("boundaryCycleMismatchCount", report.boundaryCycleMismatchCount);
  line("featureRailMismatchCount", report.featureRailMismatchCount);
  line("provenanceFailureCount", report.provenanceFailureCount);
  line("localSheetMismatchCount", report.localSheetMismatchCount);
  line("duplicateFaceCount", report.duplicateFaceCount);
  line("bowTieVertexCount", report.bowTieVertexCount);
  line("strictValidationIssues", report.strictValidationIssues.size());
  const auto joined = chain_region_local_quads(chain);
  const auto &meshQuads = gate.validation.mesh.quads;
  for (const auto &issue : report.strictValidationIssues) {
    std::string quads = "-";
    if (issue.face >= 0 && static_cast<std::size_t>(issue.face) < meshQuads.size()) {
      const auto found = joined.find(meshQuads[static_cast<std::size_t>(issue.face)]);
      quads = found == joined.end() ? "none" : found->second;
    }
    receipt << "SphereChainFinalGateIssue code="
            << directional::validation::mesh_validation_failure_name(issue.code)
            << " face=" << issue.face << " vertex=" << issue.vertex << " edge=" << issue.edgeFirst
            << ',' << issue.edgeSecond << " regionLocalQuads=" << quads << '\n';
  }
  line("missingFeatureRailIds", report.missingFeatureRailIds.size());
  for (const auto &rail : report.missingFeatureRailIds) {
    receipt << "SphereChainFinalGateMissingRail id=" << rail.index() << '\n';
  }
  std::cout << receipt.str();
}

// The premises that make a gate receipt non-vacuous: the gate ran its strict,
// provenance and source authority validation, kept one valence target per
// singularity and measured samples in both directions.
void expect_sphere_chain_final_gate_ran(
    const SphereChainGateInputs &gate,
    const directional::geometry::SurfaceFinalValidationReport &report) {
  EXPECT_TRUE(report.strictValidationUsed && report.provenanceValidationUsed);
  EXPECT_TRUE(report.sourceAuthoritativeValidationUsed);
  EXPECT_EQ(static_cast<int>(gate.singularities), report.requiredSingularityValenceTargetCount)
      << "premise failed: one valence target per sphere singularity";
  EXPECT_GT(report.quadToSourceSampleCount, 0U);
  EXPECT_GT(report.sourceToOutputSampleCount, 0U);
}

} // namespace

// Receipt of the pipeline's pre-optimizer gate on the sphere chain mesh that
// SphereChainMeshPassesTheFinalSourceAuthorityValidator measures:
// validate_source_authoritative_final_surface_mesh, called as the pipeline
// calls it before the optimizer (RemeshPipeline.cpp:14998-15001), with the
// constraints the pipeline assembles there (:14831-14983) taken from the
// sphere run's products. The verdict, every report field and every strict
// issue are printed, not asserted. Asserted are only the premises that make
// the measurement non-vacuous: the inputs were built on the chain's own mesh,
// the field, size and singularity inputs are complete, the sphere has no
// rails and no boundary, and the gate ran its strict, provenance and source
// authority validation and kept one valence target per singularity.
TEST(RegionQuadMeshChain, SphereChainMeshFinalSurfaceGateReceipt) {
  SphereChainGateInputs gate;
  const std::string premise = build_sphere_chain_gate_inputs(gate);
  ASSERT_TRUE(premise.empty()) << premise;
  const auto report = run_sphere_chain_final_gate(gate);
  print_sphere_chain_final_gate_receipt(gate, *sphere_chain_products(), report);
  expect_sphere_chain_final_gate_ran(gate, report);
}

// The same gate on the same mesh and constraints with one difference: no
// vertex chart authority, the value the pipeline leaves on its branches
// without a phase front (RemeshPipeline.cpp:14909-14913). The receipt has the
// same lines as the receipt above, so the two can be compared field by field.
TEST(RegionQuadMeshChain, SphereChainMeshFinalSurfaceGateWithoutChartAuthorityReceipt) {
  SphereChainGateInputs gate;
  const std::string premise = build_sphere_chain_gate_inputs(gate);
  ASSERT_TRUE(premise.empty()) << premise;
  ASSERT_FALSE(gate.validation.constraints.vertexChartAuthority.empty())
      << "premise failed: the chain's chart authority is projected";
  gate.validation.constraints.vertexChartAuthority.clear();
  const auto report = run_sphere_chain_final_gate(gate);
  print_sphere_chain_final_gate_receipt(gate, *sphere_chain_products(), report);
  expect_sphere_chain_final_gate_ran(gate, report);
}

namespace {

// Where a chain mesh quad sits in its region's disc, in priority order: it
// touches a vertex with a required singularity valence target, a corner of
// its region's disc, an interior irregular vertex of the disc, has an edge on
// the disc boundary (a span of the region's plan arcs, shared with the
// neighbouring region), or none of these.
enum class ChainQuadPlace : std::size_t { Singular, Corner, Irregular, Seam, Interior };
constexpr std::array<const char *, 5> kChainQuadPlaceNames{"singular", "corner", "irregular",
                                                           "seam", "interior"};

struct ChainMeshPlaces {
  std::vector<std::size_t> region;     // per gate quad: its region id
  std::vector<std::size_t> localQuad;  // per gate quad: its quad in the region's disc
  std::vector<ChainQuadPlace> place;   // per gate quad
  // Per gate quad corner row 4 q + c, the gate's edge order: edge (c, c + 1)
  // lies on a disc boundary.
  std::vector<unsigned char> seamEdge;
  std::vector<std::size_t> regions;                // region ids in plan order
  std::map<std::size_t, std::size_t> cornerQuads;  // per region: quads touching a disc corner
  std::size_t singularQuads = 0U;
};

// Joins every gate quad to its region and local disc quad through the
// complex's vertex origins (each complex vertex lists the region-local
// vertices it stands for; the chain mesh keeps the complex's vertex ids and
// corner order) and reads its place from the disc's boundary cycle, corners
// (boundary[sideStarts[k]]) and irregular vertices. Returns the first failed
// premise, or "".
std::string chain_mesh_places(const RegionQuadChainProducts &chain, const Eigen::MatrixXi &quads,
                              const std::map<int, int> &singularTargets, ChainMeshPlaces &places) {
  std::map<std::size_t, std::size_t> supportOf;
  for (std::size_t s = 0U; s < chain.supports.size(); ++s) {
    supportOf[chain.supports[s].region.index()] = s;
    places.regions.push_back(chain.supports[s].region.index());
    places.cornerQuads[chain.supports[s].region.index()] = 0U;
  }
  std::map<std::pair<std::size_t, std::size_t>, int> globalOf;
  for (std::size_t g = 0U; g < chain.complex.vertices.size(); ++g) {
    for (const auto &origin : chain.complex.vertices[g].origins) {
      const auto support = supportOf.find(origin.region.index());
      if (support == supportOf.end()) return "a complex vertex origin names no support";
      globalOf[{support->second, origin.localVertex}] = static_cast<int>(g);
    }
  }
  bool unjoined = false;
  const auto global = [&](const std::size_t s, const std::size_t local) {
    const auto found = globalOf.find({s, local});
    unjoined = unjoined || found == globalOf.end();
    return found == globalOf.end() ? -1 : found->second;
  };
  std::map<std::vector<int>, std::pair<std::size_t, std::size_t>> quadOf;
  std::set<std::pair<int, int>> seams;
  std::vector<std::set<int>> corners(chain.supports.size());
  std::vector<std::set<int>> irregular(chain.supports.size());
  for (std::size_t s = 0U; s < chain.supports.size(); ++s) {
    const auto &disc = chain.supports[s].disc;
    for (std::size_t q = 0U; q < disc.quads.size(); ++q) {
      std::vector<int> corner;
      for (const std::size_t local : disc.quads[q]) corner.push_back(global(s, local));
      if (!quadOf.emplace(corner, std::pair{s, q}).second) {
        return "two disc quads stand for one mesh quad";
      }
    }
    const std::size_t n = disc.boundary.size();
    for (const std::size_t start : disc.sideStarts) {
      if (start >= n) return "a disc corner lies off its boundary cycle";
      corners[s].insert(global(s, disc.boundary[start]));
    }
    for (std::size_t i = 0U; i < n; ++i) {
      seams.insert(
          std::minmax(global(s, disc.boundary[i]), global(s, disc.boundary[(i + 1U) % n])));
    }
    for (const auto &vertex : disc.irregularVertices) irregular[s].insert(global(s, vertex.vertex));
  }
  if (unjoined) return "a disc vertex is the origin of no complex vertex";
  if (quadOf.size() != static_cast<std::size_t>(quads.rows())) {
    return "the discs have as many quads as the gate mesh";
  }
  const auto count = static_cast<std::size_t>(quads.rows());
  places.region.resize(count);
  places.localQuad.resize(count);
  places.place.resize(count);
  places.seamEdge.assign(4U * count, 0U);
  for (std::size_t f = 0U; f < count; ++f) {
    std::vector<int> key;
    for (int c = 0; c < 4; ++c) key.push_back(quads(static_cast<Eigen::Index>(f), c));
    const auto found = quadOf.find(key);
    if (found == quadOf.end()) return "gate quad " + std::to_string(f) + " joins no disc quad";
    const auto [s, q] = found->second;
    bool singular = false;
    bool corner = false;
    bool irregularVertex = false;
    bool seam = false;
    for (std::size_t c = 0U; c < 4U; ++c) {
      const int vertex = key[c];
      singular = singular || singularTargets.count(vertex) != 0U;
      corner = corner || corners[s].count(vertex) != 0U;
      irregularVertex = irregularVertex || irregular[s].count(vertex) != 0U;
      const bool onSeam = seams.count(std::minmax(vertex, key[(c + 1U) % 4U])) != 0U;
      places.seamEdge[4U * f + c] = onSeam ? 1U : 0U;
      seam = seam || onSeam;
    }
    places.region[f] = chain.supports[s].region.index();
    places.localQuad[f] = q;
    places.place[f] = singular          ? ChainQuadPlace::Singular
                      : corner          ? ChainQuadPlace::Corner
                      : irregularVertex ? ChainQuadPlace::Irregular
                      : seam            ? ChainQuadPlace::Seam
                                        : ChainQuadPlace::Interior;
    if (corner) ++places.cornerQuads[places.region[f]];
    if (singular) ++places.singularQuads;
  }
  return {};
}

// The sphere chain's gate inputs and the places of their quads; the first
// failed premise, or "".
std::string build_sphere_chain_attribution_inputs(SphereChainGateInputs &gate,
                                                  ChainMeshPlaces &places) {
  const std::string premise = build_sphere_chain_gate_inputs(gate);
  if (!premise.empty()) return premise;
  return chain_mesh_places(*sphere_chain_products(), gate.checkpoint.quads,
                           gate.validation.constraints.requiredSingularityValenceTargets, places);
}

// Asserts the place premises the sphere guarantees: eight regions, each with
// a quad at a disc corner, quads at the singularities, and both disc-boundary
// and interior edges.
void assert_sphere_chain_places(const ChainMeshPlaces &places) {
  ASSERT_EQ(8U, places.regions.size()) << "premise failed: the sphere plan has eight regions";
  for (const auto &[region, count] : places.cornerQuads) {
    ASSERT_GT(count, 0U) << "premise failed: region " << region << " has a corner quad";
  }
  ASSERT_GT(places.singularQuads, 0U) << "premise failed: quads touch the singularities";
  const auto seamEdges = std::count(places.seamEdge.begin(), places.seamEdge.end(), 1U);
  ASSERT_GT(seamEdges, 0) << "premise failed: edges lie on the disc boundaries";
  ASSERT_LT(static_cast<std::size_t>(seamEdges), places.seamEdge.size())
      << "premise failed: edges lie inside the discs";
}

std::string exact_text(const double value) {
  std::ostringstream text;
  text.precision(17);
  text << value;
  return text.str();
}

std::string chain_quad_text(const ChainMeshPlaces &places, const std::size_t quad) {
  return "quad=" + std::to_string(quad) + " region=" + std::to_string(places.region[quad]) +
         " localQuad=" + std::to_string(places.localQuad[quad]) +
         " place=" + kChainQuadPlaceNames[static_cast<std::size_t>(places.place[quad])];
}

std::string chain_edge_text(const ChainMeshPlaces &places, const std::size_t row) {
  return chain_quad_text(places, row / 4U) + " corner=" + std::to_string(row % 4U) +
         " edge=" + (places.seamEdge[row] != 0U ? "seam" : "interior");
}

// The scope source_face_scope gives a source face: component/sheet.
std::string source_scope_text(
    const directional::geometry::SurfaceOptimizationConstraints &constraints, const int face) {
  const auto scope =
      directional::geometry::surface_optimizer_detail::source_face_scope(constraints, face);
  if (!scope.has_value()) return "scope=none";
  return "scope=" +
         (scope->component ? std::to_string(scope->component->index()) : std::string("-")) + '/' +
         (scope->sheet ? std::to_string(scope->sheet->index()) : std::string("-"));
}

// NaN-last orders, so a NaN never ranks among the worst and sorting stays a
// strict weak order.
bool nan_last_less(const double a, const double b) {
  if (std::isnan(a)) return false;
  if (std::isnan(b)) return true;
  return a < b;
}

bool nan_last_greater(const double a, const double b) {
  if (std::isnan(a)) return false;
  if (std::isnan(b)) return true;
  return a > b;
}

// One line: the count, the NaN count and, over the values that are not NaN,
// the gate's own rank values (surface_optimizer_detail::percentile, the
// floor(p (n - 1))-th smallest) at p = 0, 0.05, 0.5, 0.95, 0.99 and 1.
void print_rank_line(std::ostream &out, const std::string &label,
                     const std::vector<double> &values) {
  namespace d = directional::geometry::surface_optimizer_detail;
  std::vector<double> ranked;
  for (const double value : values) {
    if (!std::isnan(value)) ranked.push_back(value);
  }
  out << label << " count=" << values.size() << " nan=" << values.size() - ranked.size();
  if (!ranked.empty()) {
    out << " min=" << d::percentile(ranked, 0.0) << " p5=" << d::percentile(ranked, 0.05)
        << " p50=" << d::percentile(ranked, 0.5) << " p95=" << d::percentile(ranked, 0.95)
        << " p99=" << d::percentile(ranked, 0.99) << " max=" << d::percentile(ranked, 1.0);
  }
  out << '\n';
}

// Rank lines of per-quad values, or of k values per quad stored quad by
// quad, over all regions and then per region, each for all quads and then per
// place: 9 x 6 lines.
void print_quad_rank_lines(std::ostream &out, const std::string &label,
                           const ChainMeshPlaces &places, const std::vector<double> &values) {
  const std::size_t perQuad = values.size() / places.place.size();
  std::vector<std::optional<std::size_t>> scopes{std::nullopt};
  for (const std::size_t region : places.regions) scopes.emplace_back(region);
  for (const auto &scope : scopes) {
    for (std::size_t place = 0U; place <= kChainQuadPlaceNames.size(); ++place) {
      std::vector<double> selected;
      for (std::size_t row = 0U; row < values.size(); ++row) {
        const std::size_t quad = row / perQuad;
        if ((!scope || *scope == places.region[quad]) &&
            (place == 0U || static_cast<std::size_t>(places.place[quad]) == place - 1U)) {
          selected.push_back(values[row]);
        }
      }
      print_rank_line(out,
                      label + " region=" + (scope ? std::to_string(*scope) : "all") + " place=" +
                          (place == 0U ? "all" : kChainQuadPlaceNames[place - 1U]),
                      selected);
    }
  }
}

// Rank lines of per-quad-corner edge values over all regions and then per
// region, each for all edges, disc-boundary edges and interior edges: 9 x 3
// lines.
void print_edge_rank_lines(std::ostream &out, const std::string &label,
                           const ChainMeshPlaces &places, const std::vector<double> &values) {
  std::vector<std::optional<std::size_t>> scopes{std::nullopt};
  for (const std::size_t region : places.regions) scopes.emplace_back(region);
  for (const auto &scope : scopes) {
    for (const int edges : {0, 1, 2}) {
      std::vector<double> selected;
      for (std::size_t row = 0U; row < values.size(); ++row) {
        const bool seam = places.seamEdge[row] != 0U;
        if ((!scope || *scope == places.region[row / 4U]) &&
            (edges == 0 || seam == (edges == 1))) {
          selected.push_back(values[row]);
        }
      }
      print_rank_line(out,
                      label + " region=" + (scope ? std::to_string(*scope) : "all") +
                          " edges=" + (edges == 0 ? "all" : edges == 1 ? "seam" : "interior"),
                      selected);
    }
  }
}

// The k = 10 rows of `values` first in `before` order (ties keep row order),
// each with `describe(row)`.
template <typename Before, typename Describe>
void print_worst_rows(std::ostream &out, const std::string &label,
                      const std::vector<double> &values, Before before, Describe describe) {
  std::vector<std::size_t> rows(values.size());
  for (std::size_t row = 0U; row < rows.size(); ++row) rows[row] = row;
  std::stable_sort(rows.begin(), rows.end(), [&](const std::size_t a, const std::size_t b) {
    return before(values[a], values[b]);
  });
  for (std::size_t rank = 0U; rank < std::min<std::size_t>(10U, rows.size()); ++rank) {
    out << label << " rank=" << rank << " value=" << values[rows[rank]] << ' '
        << describe(rows[rank]) << '\n';
  }
}

} // namespace

// The gate's per-quad loop on the sphere chain mesh, element by element
// (SurfaceMeshOptimizer.cpp:2722-2769): for each quad, its reference point
// (quad_reference_surface_point with the gate's provenance, projection cache
// and label support), local_source_normal there, and
// evaluate_surface_quad_quality against that normal; for each quad edge in
// the gate's order, effective_edge_target_size and best_source_field_alignment
// at the nearest source point of its midpoint in the scope of its first
// vertex's provenance face. Printed, not judged: rank values per region and
// place (quads) or per region and disc-boundary/interior edge (edges), the
// gate's combined angle list, the non-convex and invalid-reference-point
// counts, and the ten worst quads or edges of each value with their region,
// local quad and place. Asserted are only the premises: the gate inputs and
// places were built, the sphere's places are all present and every value
// list has one value per quad or quad corner.
TEST(RegionQuadMeshChain, SphereChainMeshGateQuadLoopAttributionReceipt) {
  namespace g = directional::geometry;
  namespace d = directional::geometry::surface_optimizer_detail;
  SphereChainGateInputs gate;
  ChainMeshPlaces places;
  const std::string premise = build_sphere_chain_attribution_inputs(gate, places);
  ASSERT_TRUE(premise.empty()) << premise;
  ASSERT_NO_FATAL_FAILURE(assert_sphere_chain_places(places));
  const auto &constraints = gate.validation.constraints;
  const auto &vertices = gate.checkpoint.vertices;
  const auto &quads = gate.checkpoint.quads;
  const auto &provenance = gate.checkpoint.vertexProvenance;
  d::SourceProjectionCache sourceProjection(constraints);
  const directional::validation::source_authoritative_detail::SourcePointLabelSupport labels(
      &constraints.sourceFaces, constraints.sourceAuthority, &constraints.sourceHardFeatureEdges);
  std::vector<double> jacobian;
  std::vector<double> minimumAngle;
  std::vector<double> maximumAngle;
  std::vector<double> angles;
  std::vector<double> warpage;
  std::vector<double> aspect;
  std::vector<double> field;
  std::vector<double> size;
  std::size_t nonConvex = 0U;
  std::size_t invalidReference = 0U;
  for (int face = 0; face < quads.rows(); ++face) {
    const g::SurfacePoint faceSource = d::quad_reference_surface_point(
        vertices, quads, face, constraints, provenance, &sourceProjection, &labels);
    const Eigen::RowVector3d sourceNormal = d::local_source_normal(constraints, faceSource, face);
    const g::SurfaceQuadQualityMetrics quality =
        g::evaluate_surface_quad_quality(vertices, quads, face, sourceNormal);
    if (!quality.convex) ++nonConvex;
    if (!faceSource.valid()) ++invalidReference;
    jacobian.push_back(quality.signedScaledJacobian);
    minimumAngle.push_back(quality.minimumAngleDegrees);
    maximumAngle.push_back(quality.maximumAngleDegrees);
    angles.push_back(quality.minimumAngleDegrees);
    angles.push_back(quality.maximumAngleDegrees);
    warpage.push_back(quality.warpageDegrees);
    aspect.push_back(quality.aspectRatio);
    for (int corner = 0; corner < 4; ++corner) {
      const int firstVertex = quads(face, corner);
      const int secondVertex = quads(face, (corner + 1) % 4);
      const Eigen::RowVector3d first = vertices.row(firstVertex);
      const Eigen::RowVector3d second = vertices.row(secondVertex);
      const Eigen::RowVector3d edge = second - first;
      const g::SurfacePoint firstPoint = firstVertex < static_cast<int>(provenance.size())
                                             ? provenance[static_cast<std::size_t>(firstVertex)]
                                             : g::SurfacePoint{};
      const g::SurfacePoint secondPoint = secondVertex < static_cast<int>(provenance.size())
                                              ? provenance[static_cast<std::size_t>(secondVertex)]
                                              : g::SurfacePoint{};
      const double target =
          d::effective_edge_target_size(constraints, firstPoint, secondPoint, firstVertex,
                                        secondVertex, edge.norm(), gate.options.targetSize);
      size.push_back(edge.norm() / std::max(1.0e-12, target));
      const auto scope = d::bound_source_face_scope(*constraints.sourceAuthority, firstPoint.face);
      const g::SurfacePoint edgeSource =
          d::nearest_source_point(0.5 * (first + second), constraints, scope, &sourceProjection);
      const double alignment = d::best_source_field_alignment(
          edge, constraints, edgeSource.valid() ? edgeSource : faceSource, face, &firstPoint,
          &secondPoint);
      field.push_back(std::acos(alignment) * 180.0 / 3.14159265358979323846);
    }
  }

  std::ostringstream receipt;
  receipt.precision(17);
  print_quad_rank_lines(receipt, "SphereChainQuadLoop scaledJacobian", places, jacobian);
  print_quad_rank_lines(receipt, "SphereChainQuadLoop minimumAngleDegrees", places, minimumAngle);
  print_quad_rank_lines(receipt, "SphereChainQuadLoop maximumAngleDegrees", places, maximumAngle);
  print_quad_rank_lines(receipt, "SphereChainQuadLoop warpageDegrees", places, warpage);
  print_quad_rank_lines(receipt, "SphereChainQuadLoop aspect", places, aspect);
  print_rank_line(receipt, "SphereChainQuadLoop anglesDegrees region=all place=all", angles);
  receipt << "SphereChainQuadLoop nonConvex=" << nonConvex
          << " invalidReferencePoints=" << invalidReference << '\n';
  print_edge_rank_lines(receipt, "SphereChainQuadLoop fieldDegrees", places, field);
  print_edge_rank_lines(receipt, "SphereChainQuadLoop sizeRatio", places, size);
  const auto quadText = [&](const std::size_t quad) { return chain_quad_text(places, quad); };
  const auto edgeText = [&](const std::size_t row) { return chain_edge_text(places, row); };
  print_worst_rows(receipt, "SphereChainQuadLoopWorst scaledJacobian", jacobian, nan_last_less,
                   quadText);
  print_worst_rows(receipt, "SphereChainQuadLoopWorst minimumAngleDegrees", minimumAngle,
                   nan_last_less, quadText);
  print_worst_rows(receipt, "SphereChainQuadLoopWorst maximumAngleDegrees", maximumAngle,
                   nan_last_greater, quadText);
  print_worst_rows(receipt, "SphereChainQuadLoopWorst warpageDegrees", warpage, nan_last_greater,
                   quadText);
  print_worst_rows(receipt, "SphereChainQuadLoopWorst aspect", aspect, nan_last_greater, quadText);
  print_worst_rows(receipt, "SphereChainQuadLoopWorst fieldDegrees", field, nan_last_greater,
                   edgeText);
  print_worst_rows(receipt, "SphereChainQuadLoopWorst sizeRatioLow", size, nan_last_less, edgeText);
  print_worst_rows(receipt, "SphereChainQuadLoopWorst sizeRatioHigh", size, nan_last_greater,
                   edgeText);
  std::cout << receipt.str();

  EXPECT_EQ(static_cast<std::size_t>(quads.rows()), jacobian.size());
  EXPECT_EQ(static_cast<std::size_t>(4 * quads.rows()), field.size());
}

// The gate's forward samples on the sphere chain mesh, sample by sample
// (SurfaceMeshOptimizer.cpp:2590-2638): for each quad, its compatible chart
// faces (quad_chart_authority and compatible_chart_faces with the gate's
// provenance and chart authority) and its consistent source scope; for each of
// the 3 x 3 bilinear samples, the projection onto those chart faces, or onto
// the source in that scope when there are none, with its local target size
// and their quotient, the gate's sample value. Printed, not judged: how many
// quads per region resolve chart faces, rank values of the quotient per
// region and place, and the ten largest quotients, each with its quad's
// region, local quad, place and chart face count, the sample and the source
// face and scope it projected to. Asserted are only the premises: the gate
// inputs and places were built, the sphere's places are all present and the
// sample count is the gate's.
TEST(RegionQuadMeshChain, SphereChainMeshGateForwardSampleAttributionReceipt) {
  namespace g = directional::geometry;
  namespace d = directional::geometry::surface_optimizer_detail;
  SphereChainGateInputs gate;
  ChainMeshPlaces places;
  const std::string premise = build_sphere_chain_attribution_inputs(gate, places);
  ASSERT_TRUE(premise.empty()) << premise;
  ASSERT_NO_FATAL_FAILURE(assert_sphere_chain_places(places));
  const auto &constraints = gate.validation.constraints;
  const auto &vertices = gate.checkpoint.vertices;
  const auto &quads = gate.checkpoint.quads;
  const auto &provenance = gate.checkpoint.vertexProvenance;
  d::SourceProjectionCache sourceProjection(constraints);
  const directional::validation::source_authoritative_detail::SourcePointLabelSupport labels(
      &constraints.sourceFaces, constraints.sourceAuthority, &constraints.sourceHardFeatureEdges);
  constexpr std::array<double, 3> quadSamples{0.0, 0.5, 1.0};
  std::vector<double> quotient;
  std::vector<int> sampleFace;
  std::vector<std::size_t> chartFaceCount;
  std::map<std::size_t, std::size_t> chartResolved;
  for (int face = 0; face < quads.rows(); ++face) {
    std::vector<const g::SurfacePoint *> facePoints;
    for (int corner = 0; corner < 4; ++corner) {
      const int vertex = quads(face, corner);
      if (vertex < 0 || vertex >= static_cast<int>(provenance.size())) {
        facePoints.clear();
        break;
      }
      facePoints.push_back(&provenance[static_cast<std::size_t>(vertex)]);
    }
    const d::FaceChartAuthorityView authority =
        d::quad_chart_authority(quads, face, constraints, provenance.size());
    const std::vector<int> chartFaces =
        authority.valid ? labels.compatible_chart_faces(facePoints, authority.vertices,
                                                        &provenance,
                                                        &constraints.vertexChartAuthority)
                        : std::vector<int>{};
    const auto sourceScope =
        d::consistent_source_scope(quads, face, provenance, &constraints, &labels);
    chartFaceCount.push_back(chartFaces.size());
    if (!chartFaces.empty()) ++chartResolved[places.region[static_cast<std::size_t>(face)]];
    for (const double u : quadSamples) {
      for (const double v : quadSamples) {
        const Eigen::RowVector3d sample = d::quad_bilinear_sample(vertices, quads, face, u, v);
        const g::SurfacePoint sourcePoint =
            !chartFaces.empty()
                ? sourceProjection.project(sample, chartFaces)
                : d::nearest_source_point(sample, constraints, sourceScope, &sourceProjection);
        sampleFace.push_back(sourcePoint.face);
        if (!sourcePoint.valid()) {
          quotient.push_back(std::numeric_limits<double>::infinity());
          continue;
        }
        const double target =
            d::local_target_size(constraints, sourcePoint, 0, gate.options.targetSize);
        quotient.push_back(std::sqrt(sourcePoint.squaredDistance) / std::max(1.0e-12, target));
      }
    }
  }

  std::ostringstream receipt;
  receipt.precision(17);
  receipt << "SphereChainForward chartResolvedQuads region=all count="
          << std::count_if(chartFaceCount.begin(), chartFaceCount.end(),
                           [](const std::size_t count) { return count > 0U; })
          << " of=" << quads.rows() << '\n';
  for (const std::size_t region : places.regions) {
    receipt << "SphereChainForward chartResolvedQuads region=" << region
            << " count=" << chartResolved[region] << '\n';
  }
  print_quad_rank_lines(receipt, "SphereChainForward sampleValue", places, quotient);
  print_worst_rows(receipt, "SphereChainForwardWorst sampleValue", quotient, nan_last_greater,
                   [&](const std::size_t sample) {
                     const std::size_t quad = sample / 9U;
                     return chain_quad_text(places, quad) +
                            " chartFaces=" + std::to_string(chartFaceCount[quad]) +
                            " u=" + exact_text(quadSamples[(sample % 9U) / 3U]) +
                            " v=" + exact_text(quadSamples[sample % 3U]) +
                            " sourceFace=" + std::to_string(sampleFace[sample]) + ' ' +
                            source_scope_text(constraints, sampleFace[sample]);
                   });
  std::cout << receipt.str();

  EXPECT_EQ(static_cast<std::size_t>(9 * quads.rows()), quotient.size());
}

// The gate's reverse samples on the sphere chain mesh, sample by sample
// (SurfaceMeshOptimizer.cpp:2647-2679): the gate's output projection cache,
// built from the gate's provenance and constraints, and for each source face
// and each of triangle_sample_barycentrics() the projection of the sample onto
// the output in the face's source scope, with the sample's local target size
// and their quotient, the gate's sample value. Printed, not judged: per region
// the quads whose triangles carry no output scope (excluded from every scoped
// projection), the source and output scopes, rank values of distance, target
// size and quotient, and the ten largest quotients, each with its source face
// and scope and the region, local quad, place and scopes of the nearest output
// quad. Asserted are only the premises: the gate inputs and places were
// built, the sphere's places are all present, the cache has two triangles per
// quad and the sample count is the gate's.
TEST(RegionQuadMeshChain, SphereChainMeshGateReverseSampleAttributionReceipt) {
  namespace g = directional::geometry;
  namespace d = directional::geometry::surface_optimizer_detail;
  SphereChainGateInputs gate;
  ChainMeshPlaces places;
  const std::string premise = build_sphere_chain_attribution_inputs(gate, places);
  ASSERT_TRUE(premise.empty()) << premise;
  ASSERT_NO_FATAL_FAILURE(assert_sphere_chain_places(places));
  const auto &constraints = gate.validation.constraints;
  const auto &quads = gate.checkpoint.quads;
  d::OutputProjectionCache output(gate.checkpoint.vertices, quads, gate.checkpoint.vertexProvenance,
                                  &constraints);
  ASSERT_EQ(2 * quads.rows(), output.triangles.rows());
  ASSERT_EQ(static_cast<std::size_t>(2 * quads.rows()), output.faceScopes.size());
  const auto scopeText = [](const d::SourceProjectionScope &scope) {
    return (scope.component ? std::to_string(scope.component->index()) : std::string("-")) + '/' +
           (scope.sheet ? std::to_string(scope.sheet->index()) : std::string("-"));
  };

  std::map<std::size_t, std::size_t> scopeless;
  std::set<std::string> outputScopes;
  for (std::size_t quad = 0U; quad < places.place.size(); ++quad) {
    const auto &scopes = output.faceScopes[2U * quad];
    if (scopes.empty()) ++scopeless[places.region[quad]];
    for (const auto &scope : scopes) outputScopes.insert(scopeText(scope));
  }
  std::set<std::string> sourceScopes;
  std::vector<double> distance;
  std::vector<double> target;
  std::vector<double> quotient;
  std::vector<int> sampleFace;
  std::vector<int> nearestQuad;
  const auto barycentrics = d::triangle_sample_barycentrics();
  for (int face = 0; face < constraints.sourceFaces.rows(); ++face) {
    const auto scope = d::bound_source_face_scope(*constraints.sourceAuthority, face);
    sourceScopes.insert(scope ? scopeText(*scope) : std::string("none"));
    for (const Eigen::Vector3d &barycentric : barycentrics) {
      g::SurfacePoint sample;
      sample.face = face;
      sample.barycentric = barycentric;
      sample.position =
          d::source_point_position(constraints.sourceVertices, constraints.sourceFaces, sample)
              .transpose();
      sample.squaredDistance = 0.0;
      const g::SurfacePoint nearest = output.project(sample.position.transpose(), scope);
      const double size = d::local_target_size(constraints, sample, 0, gate.options.targetSize);
      const double length = nearest.valid() ? std::sqrt(nearest.squaredDistance)
                                            : std::numeric_limits<double>::infinity();
      distance.push_back(length);
      target.push_back(size);
      quotient.push_back(nearest.valid() ? length / std::max(1.0e-12, size)
                                         : std::numeric_limits<double>::infinity());
      sampleFace.push_back(face);
      nearestQuad.push_back(nearest.valid() ? nearest.face / 2 : -1);
    }
  }

  std::ostringstream receipt;
  receipt.precision(17);
  receipt << "SphereChainReverse scopelessQuads region=all count="
          << std::count_if(output.faceScopes.begin(), output.faceScopes.end(),
                           [](const auto &scopes) { return scopes.empty(); }) /
                 2
          << '\n';
  for (const std::size_t region : places.regions) {
    receipt << "SphereChainReverse scopelessQuads region=" << region
            << " count=" << scopeless[region] << '\n';
  }
  receipt << "SphereChainReverse sourceScopes=";
  for (const auto &scope : sourceScopes) receipt << scope << ',';
  receipt << " outputScopes=";
  for (const auto &scope : outputScopes) receipt << scope << ',';
  receipt << '\n';
  print_rank_line(receipt, "SphereChainReverse sampleDistance", distance);
  print_rank_line(receipt, "SphereChainReverse sampleTargetSize", target);
  print_rank_line(receipt, "SphereChainReverse sampleValue", quotient);
  print_worst_rows(receipt, "SphereChainReverseWorst sampleValue", quotient, nan_last_greater,
                   [&](const std::size_t sample) {
                     const int face = sampleFace[sample];
                     std::string text = "distance=" + exact_text(distance[sample]) +
                                        " targetSize=" + exact_text(target[sample]) +
                                        " sourceFace=" + std::to_string(face) + " barycentric=" +
                                        std::to_string(sample % barycentrics.size()) + ' ' +
                                        source_scope_text(constraints, face) + " nearest ";
                     const int quad = nearestQuad[sample];
                     if (quad < 0) return text + "none";
                     text += chain_quad_text(places, static_cast<std::size_t>(quad)) + " scopes=";
                     const auto &scopes = output.faceScopes[2U * static_cast<std::size_t>(quad)];
                     for (const auto &scope : scopes) text += scopeText(scope) + ',';
                     return text;
                   });
  std::cout << receipt.str();

  EXPECT_EQ(static_cast<std::size_t>(constraints.sourceFaces.rows()) * barycentrics.size(),
            quotient.size());
}

namespace {

// Vertex neighbourhoods of a quad disc, read from its quads and boundary.
struct QuadDiscAdjacency {
  std::vector<std::vector<std::size_t>> quadsOf;
  std::vector<std::set<std::size_t>> neighbours;
  std::vector<unsigned char> onBoundary;
  std::map<std::pair<std::size_t, std::size_t>, std::vector<std::size_t>> edgeQuads;
};

QuadDiscAdjacency quad_disc_adjacency(
    const directional::geometry::FourSidedDiscQuadrangulation &disc) {
  QuadDiscAdjacency adjacency;
  adjacency.quadsOf.resize(disc.vertexCount);
  adjacency.neighbours.resize(disc.vertexCount);
  adjacency.onBoundary.assign(disc.vertexCount, 0U);
  for (std::size_t q = 0U; q < disc.quads.size(); ++q) {
    for (std::size_t c = 0U; c < 4U; ++c) {
      const std::size_t vertex = disc.quads[q][c];
      const std::size_t next = disc.quads[q][(c + 1U) % 4U];
      adjacency.quadsOf[vertex].push_back(q);
      adjacency.neighbours[vertex].insert(next);
      adjacency.neighbours[next].insert(vertex);
      adjacency.edgeQuads[std::minmax(vertex, next)].push_back(q);
    }
  }
  for (const std::size_t vertex : disc.boundary) adjacency.onBoundary[vertex] = 1U;
  return adjacency;
}

// The vertex after `current` on the grid line arriving from `previous`: when
// `current` is an interior vertex with four neighbours, the one neighbour that
// shares no quad with the edge (previous, current); otherwise none.
std::optional<std::size_t> straight_on(
    const QuadDiscAdjacency &adjacency,
    const directional::geometry::FourSidedDiscQuadrangulation &disc, const std::size_t previous,
    const std::size_t current) {
  if (adjacency.onBoundary[current] != 0U || adjacency.neighbours[current].size() != 4U) {
    return std::nullopt;
  }
  std::set<std::size_t> beside{previous};
  for (const std::size_t q : adjacency.quadsOf[current]) {
    const auto &quad = disc.quads[q];
    const auto at = static_cast<std::size_t>(std::find(quad.begin(), quad.end(), current) -
                                             quad.begin());
    const std::size_t before = quad[(at + 3U) % 4U];
    const std::size_t after = quad[(at + 1U) % 4U];
    if (before == previous || after == previous) {
      beside.insert(before);
      beside.insert(after);
    }
  }
  std::vector<std::size_t> rest;
  for (const std::size_t neighbour : adjacency.neighbours[current]) {
    if (beside.count(neighbour) == 0U) rest.push_back(neighbour);
  }
  if (rest.size() != 1U) return std::nullopt;
  return rest.front();
}

// The grid line from `start` through `first`, continued straight on until it
// reaches a boundary vertex or a vertex without four neighbours. Empty when
// it runs longer than the disc has vertices.
std::vector<std::size_t> grid_line(const QuadDiscAdjacency &adjacency,
                                   const directional::geometry::FourSidedDiscQuadrangulation &disc,
                                   const std::size_t start, const std::size_t first) {
  std::vector<std::size_t> line{start, first};
  while (const auto next = straight_on(adjacency, disc, line[line.size() - 2U], line.back())) {
    if (line.size() > disc.vertexCount) return {};
    line.push_back(*next);
  }
  return line;
}

// A disc's grid blocks and the construction parameters they show, derived
// from the disc's quads, boundary, irregular vertices and exact positions.
struct DiscBlock {
  std::string name;
  std::size_t width = 0U;   // the smaller dimension, in quads
  std::size_t height = 0U;  // the larger dimension, in quads
  std::size_t quads = 0U;
};

struct FourSidedDiscLayout {
  bool grid = false;
  std::size_t rotation = 0U;
  std::array<std::size_t, 6> g{};  // spokes 1..5 of hub5 (index 0 unused)
  std::size_t hg = 0U;
  std::size_t hu = 0U;
  std::size_t hv = 0U;
  std::size_t hub5 = 0U;
  std::size_t hub3 = 0U;
  std::vector<DiscBlock> blocks;
  std::vector<std::size_t> blockOf;  // per quad
  std::vector<int> ring5;            // per quad: quad rings from hub5
  std::vector<int> ring3;            // per quad: quad rings from hub3
};

// The walk side a boundary vertex lies strictly inside, or none (a corner or
// an interior vertex).
std::optional<std::size_t> strict_side_of(
    const directional::geometry::FourSidedDiscQuadrangulation &disc, const std::size_t vertex) {
  const auto found = std::find(disc.boundary.begin(), disc.boundary.end(), vertex);
  if (found == disc.boundary.end()) return std::nullopt;
  const auto index = static_cast<std::size_t>(found - disc.boundary.begin());
  std::size_t side = 0U;
  for (std::size_t k = 1U; k < 4U; ++k) {
    if (disc.sideStarts[k] <= index) side = k;
  }
  if (disc.sideStarts[side] == index) return std::nullopt;
  return side;
}

// The valence-3 hub's spokes: its grid lines, each cut at its spoke end. The
// header places that hub at the centroid of its spoke ends; every spoke but
// one ends on the boundary, where its grid line stops, and the remaining spoke
// ends at an interior vertex of its grid line. That vertex is the unique one
// whose position completes the centroid exactly; any other count of solutions
// is a failed premise.
std::string hub_spokes(const QuadDiscAdjacency &adjacency,
                       const directional::geometry::EmbeddedFourSidedDisc &embedded,
                       const std::size_t hub, std::vector<std::vector<std::size_t>> &spokes,
                       std::size_t &interiorSpoke) {
  const auto &disc = embedded.disc;
  const auto &positions = embedded.positions;
  std::vector<std::vector<std::size_t>> lines;
  for (const std::size_t neighbour : adjacency.neighbours[hub]) {
    lines.push_back(grid_line(adjacency, disc, hub, neighbour));
    if (lines.back().empty()) return "a hub grid line does not end";
  }
  const ENumber count(EInt(static_cast<long long>(lines.size())));
  const ENumber targetX = count * positions[hub].x;
  const ENumber targetY = count * positions[hub].y;
  std::vector<std::pair<std::size_t, std::size_t>> solutions;
  for (std::size_t j = 0U; j < lines.size(); ++j) {
    ENumber x(EInt(0));
    ENumber y(EInt(0));
    for (std::size_t i = 0U; i < lines.size(); ++i) {
      if (i == j) continue;
      x += positions[lines[i].back()].x;
      y += positions[lines[i].back()].y;
    }
    for (std::size_t k = 1U; k < lines[j].size(); ++k) {
      if (x + positions[lines[j][k]].x == targetX && y + positions[lines[j][k]].y == targetY) {
        solutions.emplace_back(j, k);
      }
    }
  }
  if (solutions.size() != 1U) return "the hub's spoke ends are not determined by its centroid";
  const auto [j, k] = solutions.front();
  if (adjacency.onBoundary[lines[j][k]] != 0U) return "every spoke of a hub ends on the boundary";
  for (std::size_t i = 0U; i < lines.size(); ++i) {
    if (i != j && adjacency.onBoundary[lines[i].back()] == 0U) {
      return "a hub spoke ends inside the disc";
    }
  }
  lines[j].resize(k + 1U);
  spokes = std::move(lines);
  interiorSpoke = j;
  return {};
}

// The valence-5 hub's spokes: its grid lines, each cut at its spoke end. Four
// end on the boundary, where their grid lines stop; the fifth runs to the
// glued side (`glued`, its vertices) and ends where it first meets it, at an
// interior vertex. Any other arrangement is a failed premise.
std::string glued_hub_spokes(const QuadDiscAdjacency &adjacency,
                             const directional::geometry::FourSidedDiscQuadrangulation &disc,
                             const std::size_t hub, const std::set<std::size_t> &glued,
                             std::vector<std::vector<std::size_t>> &spokes,
                             std::size_t &interiorSpoke) {
  std::vector<std::vector<std::size_t>> lines;
  std::optional<std::size_t> interior;
  for (const std::size_t neighbour : adjacency.neighbours[hub]) {
    std::vector<std::size_t> line = grid_line(adjacency, disc, hub, neighbour);
    if (line.empty()) return "a hub grid line does not end";
    const auto onGlued = std::find_if(line.begin() + 1, line.end(), [&](const std::size_t v) {
      return glued.count(v) != 0U;
    });
    if (onGlued != line.end()) {
      if (interior || adjacency.onBoundary[*onGlued] != 0U) {
        return "one hub5 spoke ends on the glued side, inside the disc";
      }
      line.erase(onGlued + 1, line.end());
      interior = lines.size();
    } else if (adjacency.onBoundary[line.back()] == 0U) {
      return "every hub5 spoke off the glued side ends on the boundary";
    }
    lines.push_back(std::move(line));
  }
  if (!interior) return "one hub5 spoke ends on the glued side, inside the disc";
  spokes = std::move(lines);
  interiorSpoke = *interior;
  return {};
}

// Fills `layout` for an embedded disc with side counts `counts`: the class
// from the irregular vertices; for the pentagon-triangle class the hubs (the
// valence-5 and valence-3 irregular vertices), hub3's spokes (hub_spokes), the
// glued side (the grid line through hub3's interior spoke end, across that
// spoke), hub5's spokes (glued_hub_spokes), the blocks (the quads joined
// across every interior edge
// that is not on a spoke or the glued side), the rotation and spoke labels
// from the sides the spoke ends lie on (A and B carry one hub5 spoke end
// each; C carries hub5's spoke 4 and hub3's spoke U, D hub3's spoke V and
// hub5's spoke 1), and the quad rings from each hub. The header places hub5
// where the lines through its spoke ends 1, 3 and 2, 4 cross; that is checked
// exactly. Returns the first failed premise, or "".
std::string derive_four_sided_disc_layout(
    const directional::geometry::EmbeddedFourSidedDisc &embedded,
    const std::array<std::size_t, 4> &counts, FourSidedDiscLayout &layout) {
  const auto &disc = embedded.disc;
  const QuadDiscAdjacency adjacency = quad_disc_adjacency(disc);
  std::set<std::pair<std::size_t, std::size_t>> cut;
  const auto cut_along = [&](const std::vector<std::size_t> &line) {
    for (std::size_t i = 0U; i + 1U < line.size(); ++i) {
      cut.insert(std::minmax(line[i], line[i + 1U]));
    }
  };
  std::map<std::string, std::size_t> seedQuad;  // block name -> a quad of the block
  const auto quad_with = [&](const std::size_t a, const std::size_t b, const std::size_t c) {
    for (const std::size_t q : adjacency.quadsOf[a]) {
      const auto &quad = disc.quads[q];
      if (std::find(quad.begin(), quad.end(), b) != quad.end() &&
          std::find(quad.begin(), quad.end(), c) != quad.end()) {
        return std::optional<std::size_t>(q);
      }
    }
    return std::optional<std::size_t>();
  };
  std::map<std::string, std::pair<std::size_t, std::size_t>> expectedDims;

  if (disc.irregularVertices.empty()) {
    if (counts[0] != counts[2] || counts[1] != counts[3]) {
      return "a disc without irregular vertices has equal opposite sides";
    }
    layout.grid = true;
    seedQuad["grid"] = 0U;
    expectedDims["grid"] = std::minmax(counts[0], counts[1]);
  } else {
    if (disc.irregularVertices.size() != 2U) return "a pentagon-triangle disc has two hubs";
    for (const auto &irregular : disc.irregularVertices) {
      if (irregular.valence == 5) layout.hub5 = irregular.vertex;
      else if (irregular.valence == 3) layout.hub3 = irregular.vertex;
      else return "an irregular vertex has valence 3 or 5";
    }
    if (layout.hub5 == layout.hub3) return "the disc has one valence-5 and one valence-3 hub";
    std::vector<std::vector<std::size_t>> fan5;
    std::vector<std::vector<std::size_t>> fan3;
    std::size_t interior5 = 0U;
    std::size_t interior3 = 0U;
    if (const std::string failed = hub_spokes(adjacency, embedded, layout.hub3, fan3, interior3);
        !failed.empty()) {
      return failed;
    }
    if (fan3.size() != 3U) return "the hubs have five and three spokes";
    // The glued side: the grid line through hub3's interior spoke end, across
    // that spoke.
    const auto &spokeG = fan3[interior3];
    const std::size_t endG = spokeG.back();
    const std::size_t beforeG = spokeG[spokeG.size() - 2U];
    const auto afterG = straight_on(adjacency, disc, beforeG, endG);
    if (!afterG) return "hub3's interior spoke ends at an interior vertex with four neighbours";
    std::vector<std::size_t> across;
    for (const std::size_t neighbour : adjacency.neighbours[endG]) {
      if (neighbour != beforeG && neighbour != *afterG) across.push_back(neighbour);
    }
    if (across.size() != 2U) return "hub3's interior spoke end has two neighbours across the spoke";
    std::vector<std::vector<std::size_t>> gluedLines;
    std::set<std::size_t> gluedVertices;
    for (const std::size_t first : across) {
      gluedLines.push_back(grid_line(adjacency, disc, endG, first));
      const auto &line = gluedLines.back();
      if (line.empty() || adjacency.onBoundary[line.back()] == 0U) {
        return "the glued side runs from boundary to boundary";
      }
      gluedVertices.insert(line.begin(), line.end());
    }
    if (const std::string failed =
            glued_hub_spokes(adjacency, disc, layout.hub5, gluedVertices, fan5, interior5);
        !failed.empty()) {
      return failed;
    }
    if (fan5.size() != 5U) return "the hubs have five and three spokes";
    // Rotation: hub3's two boundary spoke ends lie on C and then D.
    std::vector<std::pair<std::size_t, std::size_t>> sides3;  // (side, spoke)
    for (std::size_t i = 0U; i < 3U; ++i) {
      if (i == interior3) continue;
      const auto side = strict_side_of(disc, fan3[i].back());
      if (!side) return "a hub3 spoke end lies strictly inside a side";
      sides3.emplace_back(*side, i);
    }
    std::size_t sideC = sides3[0].first;
    std::size_t spokeU = sides3[0].second;
    std::size_t spokeV = sides3[1].second;
    if (sides3[0].first == (sides3[1].first + 1U) % 4U) {
      sideC = sides3[1].first;
      std::swap(spokeU, spokeV);
    } else if (sides3[1].first != (sides3[0].first + 1U) % 4U) {
      return "hub3's boundary spoke ends lie on consecutive sides";
    }
    layout.rotation = (sideC + 2U) % 4U;
    // hub5's spokes 1..4 end on D, A, B and C; spoke 5 is the interior one.
    std::array<std::optional<std::size_t>, 6> label;  // spoke number -> line
    label[5] = interior5;
    for (std::size_t i = 0U; i < 5U; ++i) {
      if (i == interior5) continue;
      const auto side = strict_side_of(disc, fan5[i].back());
      if (!side) return "a hub5 spoke end lies strictly inside a side";
      const std::size_t canonical = (*side + 4U - layout.rotation) % 4U;  // A = 0 .. D = 3
      const std::size_t spoke = canonical == 3U ? 1U : canonical + 2U;
      if (label[spoke]) return "hub5's boundary spoke ends lie one on each side";
      label[spoke] = i;
    }
    std::array<std::vector<std::size_t>, 6> spoke;
    for (std::size_t s = 1U; s <= 5U; ++s) {
      if (!label[s]) return "hub5's boundary spoke ends lie one on each side";
      spoke[s] = fan5[*label[s]];
      layout.g[s] = spoke[s].size() - 1U;
      cut_along(spoke[s]);
    }
    layout.hg = spokeG.size() - 1U;
    layout.hu = fan3[spokeU].size() - 1U;
    layout.hv = fan3[spokeV].size() - 1U;
    for (const auto &line : fan3) cut_along(line);
    std::size_t gluedEdges = 0U;
    for (const auto &line : gluedLines) {
      cut_along(line);
      gluedEdges += line.size() - 1U;
    }
    // hub5 lies on the line through spoke ends 1 and 3 and on the line through
    // spoke ends 2 and 4.
    const auto &position = embedded.positions;
    const auto on_line = [&](const std::size_t from, const std::size_t to) {
      const auto &p = position[from];
      const auto &q = position[to];
      const auto &h = position[layout.hub5];
      return (q.x - p.x) * (h.y - p.y) == (q.y - p.y) * (h.x - p.x);
    };
    if (!on_line(spoke[1].back(), spoke[3].back()) || !on_line(spoke[2].back(), spoke[4].back())) {
      return "hub5 sits where the lines through spoke ends 1, 3 and 2, 4 cross";
    }
    // The side identities of the family (FourSidedDiscQuadrangulation.cpp
    // header comment) on the derived parameters.
    const auto &g = layout.g;
    const std::size_t A = counts[layout.rotation];
    const std::size_t B = counts[(layout.rotation + 1U) % 4U];
    const std::size_t C = counts[(layout.rotation + 2U) % 4U];
    const std::size_t D = counts[(layout.rotation + 3U) % 4U];
    if (A != g[1] + g[3] || B != g[2] + g[4] || C != g[3] + g[5] + layout.hg + layout.hv ||
        D != layout.hu + layout.hg + g[5] + g[2] || gluedEdges != g[1] + g[4] ||
        gluedEdges != layout.hu + layout.hv) {
      return "the derived spokes satisfy the family's side identities";
    }
    const std::size_t difference = C > D ? C - D : D - C;
    if (!(A >= 2U && B >= 2U && C + D >= A + B + 4U && A + B >= difference + 4U)) {
      return "the derived rotation lies in the documented construction domain";
    }
    for (std::size_t s = 1U; s <= 5U; ++s) {
      const std::size_t n = s == 5U ? 1U : s + 1U;
      const std::string name = "pentagon-" + std::to_string(s) + '-' + std::to_string(n);
      const auto q = quad_with(layout.hub5, spoke[s][1], spoke[n][1]);
      if (!q) return "hub5 has a quad between consecutive spokes";
      seedQuad[name] = *q;
      expectedDims[name] = std::minmax(g[s], g[n]);
    }
    const std::array<std::tuple<const char *, std::size_t, std::size_t>, 3> triangle{
        {{"triangle-g-u", interior3, spokeU}, {"triangle-u-v", spokeU, spokeV},
         {"triangle-v-g", spokeV, interior3}}};
    const std::array<std::size_t, 3> length{layout.hg, layout.hu, layout.hv};
    for (std::size_t t = 0U; t < 3U; ++t) {
      const auto &[name, first, second] = triangle[t];
      const auto q = quad_with(layout.hub3, fan3[first][1], fan3[second][1]);
      if (!q) return "hub3 has a quad between consecutive spokes";
      seedQuad[name] = *q;
      expectedDims[name] = std::minmax(length[t], length[(t + 1U) % 3U]);
    }
  }

  // Blocks: quads joined across interior edges that are not cut.
  const std::size_t quadCount = disc.quads.size();
  std::vector<std::size_t> parent(quadCount);
  for (std::size_t q = 0U; q < quadCount; ++q) parent[q] = q;
  const auto root = [&](std::size_t q) {
    while (parent[q] != q) q = parent[q] = parent[parent[q]];
    return q;
  };
  for (const auto &[edge, quads] : adjacency.edgeQuads) {
    if (quads.size() == 2U && cut.count(edge) == 0U) parent[root(quads[0])] = root(quads[1]);
  }
  std::map<std::size_t, std::string> nameOfRoot;
  for (const auto &[name, q] : seedQuad) {
    if (!nameOfRoot.emplace(root(q), name).second) return "two named blocks are one block";
  }
  layout.blockOf.assign(quadCount, 0U);
  std::map<std::string, std::size_t> indexOf;
  for (const auto &[name, q] : seedQuad) {
    indexOf[name] = layout.blocks.size();
    layout.blocks.push_back({name, 0U, 0U, 0U});
  }
  std::vector<std::map<std::size_t, std::size_t>> incidence(layout.blocks.size());
  for (std::size_t q = 0U; q < quadCount; ++q) {
    const auto named = nameOfRoot.find(root(q));
    if (named == nameOfRoot.end()) return "every quad lies in a named block";
    const std::size_t b = indexOf[named->second];
    layout.blockOf[q] = b;
    ++layout.blocks[b].quads;
    for (const std::size_t vertex : disc.quads[q]) ++incidence[b][vertex];
  }
  for (std::size_t b = 0U; b < layout.blocks.size(); ++b) {
    std::array<std::size_t, 5> byCount{};
    for (const auto &[vertex, n] : incidence[b]) {
      if (n > 4U) return "a block vertex lies in at most four block quads";
      ++byCount[n];
    }
    // A w x h grid has 4 corners in one quad, 2(w + h) - 4 side vertices in
    // two, (w - 1)(h - 1) interior vertices in four and none in three.
    if (byCount[1] != 4U || byCount[3] != 0U || byCount[2] % 2U != 0U) {
      return "block " + layout.blocks[b].name + " is a grid";
    }
    const std::size_t sum = (byCount[2] + 4U) / 2U;
    const std::size_t product = layout.blocks[b].quads;
    std::size_t width = 1U;
    while (width * (sum - width) < product && 2U * width < sum) ++width;
    if (width * (sum - width) != product || (width - 1U) * (sum - width - 1U) != byCount[4]) {
      return "block " + layout.blocks[b].name + " is a grid";
    }
    layout.blocks[b].width = width;
    layout.blocks[b].height = sum - width;
    if (expectedDims[layout.blocks[b].name] != std::pair{width, sum - width}) {
      return "block " + layout.blocks[b].name + " has its spokes' dimensions";
    }
  }

  // Quad rings: 0 for the quads at the hub, k + 1 for the quads sharing a
  // vertex with ring k.
  const auto rings = [&](const std::size_t hub) {
    std::vector<int> ring(quadCount, -1);
    std::vector<std::size_t> front;
    for (const std::size_t q : adjacency.quadsOf[hub]) {
      ring[q] = 0;
      front.push_back(q);
    }
    for (int level = 0; !front.empty(); ++level) {
      std::vector<std::size_t> next;
      for (const std::size_t q : front) {
        for (const std::size_t vertex : disc.quads[q]) {
          for (const std::size_t other : adjacency.quadsOf[vertex]) {
            if (ring[other] < 0) {
              ring[other] = level + 1;
              next.push_back(other);
            }
          }
        }
      }
      front = std::move(next);
    }
    return ring;
  };
  if (!layout.grid) {
    layout.ring5 = rings(layout.hub5);
    layout.ring3 = rings(layout.hub3);
  }
  return {};
}

// One chain region's disc in square space: the chain's own disc and side
// counts, the derived layout, and per quad the product quality of the planar
// quad (evaluate_surface_quad_quality against the square's normal), and per
// quad corner row 4 q + c the length of edge (c, c + 1) and its ratio to the
// uniform spacing 1 / n_k of the relevant side k: of the two square sides
// the edge is closer to parallel with (sides 0 and 2 when |dx| >= |dy|,
// otherwise 1 and 3), the one nearer its midpoint (ties to the lower side).
struct SphereDiscSquare {
  std::size_t region = 0U;
  std::array<std::size_t, 4> counts{};
  const directional::geometry::EmbeddedFourSidedDisc *embedded = nullptr;
  FourSidedDiscLayout layout;
  std::vector<double> minimumAngle;
  std::vector<double> maximumAngle;
  std::vector<double> aspect;
  std::vector<double> edgeLength;
  std::vector<double> edgeRatio;
};

// The chain's eight discs in square space. Premises: the chain completed with
// eight regions in one order across its side, disc and support stages; each
// region's side counts, read as the chain's disc stage reads them
// (RegionQuadMeshChain.cpp:174-184), embed to exactly the chain's disc and
// positions; each support keeps that disc; six discs have 985 quads and two
// have 32 (the pentagon-triangle schedules (30, 35, 35, 32) and
// (31, 35, 35, 31) in their rotations and reflections take spokes
// (4, 28, 28, 2, 1), (2, 28, 28, 4, 1) or (3, 28, 28, 3, 1) and
// hg = hu = hv = 3: 958 + 27 quads; the 1 x 32 strips have 32); and every
// layout derives. Returns the first failed premise, or "".
std::string build_sphere_disc_squares(std::vector<SphereDiscSquare> &discs) {
  namespace g = directional::geometry;
  const auto *chain = sphere_chain_products();
  if (chain == nullptr) return "the sphere chain did not complete";
  if (chain->sides.size() != 8U || chain->discs.size() != 8U || chain->supports.size() != 8U) {
    return "premise failed: the sphere chain has eight regions";
  }
  std::size_t large = 0U;
  std::size_t small = 0U;
  for (std::size_t r = 0U; r < 8U; ++r) {
    const auto &sides = chain->sides[r];
    if (sides.sides.size() != 4U || sides.region.index() != chain->supports[r].region.index()) {
      return "premise failed: region " + std::to_string(r) + " has four sides in plan order";
    }
    SphereDiscSquare square;
    square.region = sides.region.index();
    for (std::size_t k = 0U; k < 4U; ++k) {
      const auto &count = sides.sides[k].count.raw();
      if (count < 0 || !count.fits_ulong_p()) return "premise failed: a side count fits";
      square.counts[k] = static_cast<std::size_t>(count.get_ui());
    }
    const auto stage = g::embed_four_sided_disc_in_unit_square(square.counts);
    const auto *embedded = std::get_if<g::EmbeddedFourSidedDisc>(&stage);
    if (embedded == nullptr || !(*embedded == chain->discs[r])) {
      return "premise failed: region " + std::to_string(square.region) +
             "'s disc and square positions are the disc stage's output";
    }
    if (!(chain->supports[r].disc == chain->discs[r].disc)) {
      return "premise failed: region " + std::to_string(square.region) +
             "'s support keeps the disc's local quad order";
    }
    square.embedded = &chain->discs[r];
    const std::size_t quads = square.embedded->disc.quads.size();
    large += quads == 985U ? 1U : 0U;
    small += quads == 32U ? 1U : 0U;
    if (const std::string failed = derive_four_sided_disc_layout(*square.embedded, square.counts,
                                                                 square.layout);
        !failed.empty()) {
      return "premise failed: region " + std::to_string(square.region) + ": " + failed;
    }
    const auto &positions = square.embedded->positions;
    Eigen::MatrixXd vertices =
        Eigen::MatrixXd::Zero(static_cast<Eigen::Index>(positions.size()), 3);
    for (std::size_t v = 0U; v < positions.size(); ++v) {
      vertices(static_cast<Eigen::Index>(v), 0) = static_cast<double>(positions[v].x.to_double());
      vertices(static_cast<Eigen::Index>(v), 1) = static_cast<double>(positions[v].y.to_double());
    }
    Eigen::MatrixXi faces(static_cast<Eigen::Index>(quads), 4);
    for (std::size_t q = 0U; q < quads; ++q) {
      for (std::size_t c = 0U; c < 4U; ++c) {
        faces(static_cast<Eigen::Index>(q), static_cast<Eigen::Index>(c)) =
            static_cast<int>(square.embedded->disc.quads[q][c]);
      }
    }
    for (int face = 0; face < faces.rows(); ++face) {
      const g::SurfaceQuadQualityMetrics quality = g::evaluate_surface_quad_quality(
          vertices, faces, face, Eigen::RowVector3d(0.0, 0.0, 1.0));
      square.minimumAngle.push_back(quality.minimumAngleDegrees);
      square.maximumAngle.push_back(quality.maximumAngleDegrees);
      square.aspect.push_back(quality.aspectRatio);
      for (int c = 0; c < 4; ++c) {
        const Eigen::RowVector3d from = vertices.row(faces(face, c));
        const Eigen::RowVector3d to = vertices.row(faces(face, (c + 1) % 4));
        const Eigen::RowVector3d middle = 0.5 * (from + to);
        const bool horizontal = std::abs(to.x() - from.x()) >= std::abs(to.y() - from.y());
        const std::size_t side = horizontal ? (middle.y() <= 0.5 ? 0U : 2U)
                                            : (middle.x() >= 0.5 ? 1U : 3U);
        square.edgeLength.push_back((to - from).norm());
        square.edgeRatio.push_back((to - from).norm() * static_cast<double>(square.counts[side]));
      }
    }
    discs.push_back(std::move(square));
  }
  if (large != 6U || small != 2U) {
    return "premise failed: six discs have 985 quads and two have 32";
  }
  return {};
}

std::string counts_text(const std::array<std::size_t, 4> &counts) {
  return std::to_string(counts[0]) + ',' + std::to_string(counts[1]) + ',' +
         std::to_string(counts[2]) + ',' + std::to_string(counts[3]);
}

std::string block_dims_text(const DiscBlock &block) {
  return std::to_string(block.width) + 'x' + std::to_string(block.height);
}

} // namespace

// The square-space shape of the sphere chain's eight discs, as the disc stage
// embeds them (embed_four_sided_disc_in_unit_square on the side counts the
// chain used). Per disc: its counts, class, rotation, spoke parameters and
// hubs, derived from the disc's quads, boundary, irregular vertices and exact
// positions (derive_four_sided_disc_layout); per block its dimensions and the
// rank values of its edge-length ratio to the uniform spacing of the relevant
// side, minimum angle and aspect; per disc the rank values of minimum angle,
// maximum angle, aspect and edge ratio over all quads, and of minimum angle
// and aspect over the bulk blocks (both dimensions at least 2); and the
// minimum angle over all discs' quads and over all bulk-block quads. Quality is
// the product's evaluate_surface_quad_quality on the planar quad. Printed,
// not judged. Asserted are only the premises of build_sphere_disc_squares.
TEST(RegionQuadMeshChain, SphereChainDiscSquareEmbeddingShapeReceipt) {
  std::vector<SphereDiscSquare> discs;
  const std::string premise = build_sphere_disc_squares(discs);
  ASSERT_TRUE(premise.empty()) << premise;

  std::ostringstream receipt;
  receipt.precision(17);
  std::vector<double> allMinimumAngle;
  std::vector<double> allBulkMinimumAngle;
  for (const SphereDiscSquare &disc : discs) {
    const auto &layout = disc.layout;
    const std::string region = "region=" + std::to_string(disc.region);
    receipt << "SphereDiscLayout " << region << " counts=" << counts_text(disc.counts)
            << " quads=" << disc.minimumAngle.size();
    if (layout.grid) {
      receipt << " class=grid rotation=- g=- hg=- hu=- hv=- hub5=- hub3=-\n";
    } else {
      receipt << " class=pentagon-triangle rotation=" << layout.rotation << " g=" << layout.g[1]
              << ',' << layout.g[2] << ',' << layout.g[3] << ',' << layout.g[4] << ','
              << layout.g[5] << " hg=" << layout.hg << " hu=" << layout.hu << " hv=" << layout.hv
              << " hub5=" << layout.hub5 << " hub3=" << layout.hub3 << '\n';
    }
    std::vector<double> bulkMinimumAngle;
    std::vector<double> bulkAspect;
    for (std::size_t b = 0U; b < layout.blocks.size(); ++b) {
      const DiscBlock &block = layout.blocks[b];
      const std::string label = "SphereDiscBlock " + region + " block=" + block.name;
      receipt << label << " dims=" << block_dims_text(block) << " quads=" << block.quads << '\n';
      std::vector<double> ratio;
      std::vector<double> minimum;
      std::vector<double> aspect;
      for (std::size_t q = 0U; q < layout.blockOf.size(); ++q) {
        if (layout.blockOf[q] != b) continue;
        for (std::size_t c = 0U; c < 4U; ++c) ratio.push_back(disc.edgeRatio[4U * q + c]);
        minimum.push_back(disc.minimumAngle[q]);
        aspect.push_back(disc.aspect[q]);
        allMinimumAngle.push_back(disc.minimumAngle[q]);
        if (block.width >= 2U) {
          bulkMinimumAngle.push_back(disc.minimumAngle[q]);
          bulkAspect.push_back(disc.aspect[q]);
          allBulkMinimumAngle.push_back(disc.minimumAngle[q]);
        }
      }
      print_rank_line(receipt, label + " edgeRatio", ratio);
      print_rank_line(receipt, label + " minimumAngleDegrees", minimum);
      print_rank_line(receipt, label + " aspect", aspect);
    }
    const std::string label = "SphereDiscSquare " + region;
    print_rank_line(receipt, label + " blocks=all minimumAngleDegrees", disc.minimumAngle);
    print_rank_line(receipt, label + " blocks=all maximumAngleDegrees", disc.maximumAngle);
    print_rank_line(receipt, label + " blocks=all aspect", disc.aspect);
    print_rank_line(receipt, label + " blocks=all edgeRatio", disc.edgeRatio);
    print_rank_line(receipt, label + " blocks=bulk minimumAngleDegrees", bulkMinimumAngle);
    print_rank_line(receipt, label + " blocks=bulk aspect", bulkAspect);
  }
  print_rank_line(receipt, "SphereDiscSquare region=all blocks=all minimumAngleDegrees",
                  allMinimumAngle);
  print_rank_line(receipt, "SphereDiscSquare region=all blocks=bulk minimumAngleDegrees",
                  allBulkMinimumAngle);
  std::cout << receipt.str();
}

// The pentagon-triangle discs' blocks, square space beside the lift. For each
// block of each pentagon-triangle region (derive_four_sided_disc_layout), and
// for the quads at each hub (quad ring 0): the rank values of the square
// minimum angle, maximum angle and aspect over those quads, and of the same
// over the same quads on the gate's mesh as the gate's per-quad loop measures
// them (SurfaceMeshOptimizer.cpp:2722-2769): evaluate_surface_quad_quality
// against local_source_normal at quad_reference_surface_point. The lifted
// minimum angle, maximum angle and aspect over every quad are printed in the
// gate quad loop receipt's form. Printed, not judged. Asserted are only the
// premises: the gate inputs and places were built, the sphere's places are
// all present, the discs' premises hold and every local quad of every
// pentagon-triangle region joins a gate quad.
TEST(RegionQuadMeshChain, SphereChainBlockSquareAndLiftedShapeReceipt) {
  namespace g = directional::geometry;
  namespace d = directional::geometry::surface_optimizer_detail;
  SphereChainGateInputs gate;
  ChainMeshPlaces places;
  const std::string premise = build_sphere_chain_attribution_inputs(gate, places);
  ASSERT_TRUE(premise.empty()) << premise;
  ASSERT_NO_FATAL_FAILURE(assert_sphere_chain_places(places));
  std::vector<SphereDiscSquare> discs;
  const std::string discPremise = build_sphere_disc_squares(discs);
  ASSERT_TRUE(discPremise.empty()) << discPremise;
  const auto &constraints = gate.validation.constraints;
  const auto &vertices = gate.checkpoint.vertices;
  const auto &quads = gate.checkpoint.quads;
  const auto &provenance = gate.checkpoint.vertexProvenance;
  d::SourceProjectionCache sourceProjection(constraints);
  const directional::validation::source_authoritative_detail::SourcePointLabelSupport labels(
      &constraints.sourceFaces, constraints.sourceAuthority, &constraints.sourceHardFeatureEdges);
  std::vector<double> minimumAngle;
  std::vector<double> maximumAngle;
  std::vector<double> aspect;
  for (int face = 0; face < quads.rows(); ++face) {
    const g::SurfacePoint faceSource = d::quad_reference_surface_point(
        vertices, quads, face, constraints, provenance, &sourceProjection, &labels);
    const g::SurfaceQuadQualityMetrics quality = g::evaluate_surface_quad_quality(
        vertices, quads, face, d::local_source_normal(constraints, faceSource, face));
    minimumAngle.push_back(quality.minimumAngleDegrees);
    maximumAngle.push_back(quality.maximumAngleDegrees);
    aspect.push_back(quality.aspectRatio);
  }
  std::map<std::pair<std::size_t, std::size_t>, std::size_t> gateQuadOf;
  for (std::size_t q = 0U; q < places.region.size(); ++q) {
    gateQuadOf[{places.region[q], places.localQuad[q]}] = q;
  }

  std::ostringstream receipt;
  receipt.precision(17);
  print_rank_line(receipt, "SphereChainBlockLift minimumAngleDegrees region=all place=all",
                  minimumAngle);
  print_rank_line(receipt, "SphereChainBlockLift maximumAngleDegrees region=all place=all",
                  maximumAngle);
  print_rank_line(receipt, "SphereChainBlockLift aspect region=all place=all", aspect);
  // The square and lifted rank lines of the local quads `members` of `disc`.
  const auto print_pair = [&](const SphereDiscSquare &disc, const std::string &label,
                              const std::vector<std::size_t> &members) {
    std::array<std::vector<double>, 3> square;
    std::array<std::vector<double>, 3> lifted;
    for (const std::size_t local : members) {
      const std::size_t quad = gateQuadOf.at({disc.region, local});
      square[0].push_back(disc.minimumAngle[local]);
      square[1].push_back(disc.maximumAngle[local]);
      square[2].push_back(disc.aspect[local]);
      lifted[0].push_back(minimumAngle[quad]);
      lifted[1].push_back(maximumAngle[quad]);
      lifted[2].push_back(aspect[quad]);
    }
    const std::array<const char *, 3> measure{"minimumAngleDegrees", "maximumAngleDegrees",
                                              "aspect"};
    for (std::size_t m = 0U; m < 3U; ++m) {
      print_rank_line(receipt, label + " space=square " + measure[m], square[m]);
      print_rank_line(receipt, label + " space=lifted " + measure[m], lifted[m]);
    }
  };
  for (const SphereDiscSquare &disc : discs) {
    if (disc.layout.grid) continue;
    for (std::size_t local = 0U; local < disc.minimumAngle.size(); ++local) {
      ASSERT_TRUE(gateQuadOf.count({disc.region, local}) == 1U)
          << "premise failed: region " << disc.region << " local quad " << local
          << " joins a gate quad";
    }
    const std::string region = "SphereChainBlockShape region=" + std::to_string(disc.region);
    for (std::size_t b = 0U; b < disc.layout.blocks.size(); ++b) {
      std::vector<std::size_t> members;
      for (std::size_t q = 0U; q < disc.layout.blockOf.size(); ++q) {
        if (disc.layout.blockOf[q] == b) members.push_back(q);
      }
      const DiscBlock &block = disc.layout.blocks[b];
      print_pair(disc, region + " block=" + block.name + " dims=" + block_dims_text(block),
                 members);
    }
    std::vector<std::size_t> atHub5;
    std::vector<std::size_t> atHub3;
    for (std::size_t q = 0U; q < disc.layout.ring5.size(); ++q) {
      if (disc.layout.ring5[q] == 0) atHub5.push_back(q);
      if (disc.layout.ring3[q] == 0) atHub3.push_back(q);
    }
    print_pair(disc, region + " hub=5 ring=0", atHub5);
    print_pair(disc, region + " hub=3 ring=0", atHub3);
  }
  std::cout << receipt.str();

  EXPECT_EQ(static_cast<std::size_t>(quads.rows()), minimumAngle.size());
}

namespace {

using directional::geometry::RegionQuadSeparationFailure;
using directional::geometry::RegionQuadSeparationFailureReason;
using RegionQuads = std::vector<std::vector<std::array<std::size_t, 4>>>;

// Quads over given points, laid out as the chain hands them to the separation
// certificate: support r holds regionQuads[r], its local vertex ids are the
// point indices, every vertex a region uses lists that region and its index
// among its origins, and the complex and the mesh hold the quads region by
// region.
struct SeparationInput {
  std::vector<RegionQuadSupport> supports;
  AssembledQuadComplex complex;
  directional::geometry::PureQuadMesh mesh;
};

directional::authority::NetworkRegionId region_of(const std::size_t index,
                                                  const std::size_t count) {
  return directional::authority::NetworkRegionId::from_index(static_cast<std::int64_t>(index),
                                                             count)
      .value();
}

std::optional<SeparationInput> separation_input(
    const std::vector<directional::authority::ExactSourcePoint> &points, const Eigen::MatrixXd &V,
    const RegionQuads &regionQuads) {
  SeparationInput input;
  for (const auto &point : points) input.complex.vertices.push_back({point, {}});
  for (std::size_t r = 0U; r < regionQuads.size(); ++r) {
    directional::geometry::FourSidedDiscQuadrangulation disc;
    disc.vertexCount = points.size();
    disc.quads = regionQuads[r];
    RegionQuadSupport support{region_of(r, regionQuads.size()), std::move(disc), points};
    for (const auto &quad : regionQuads[r]) {
      for (const std::size_t vertex : quad) {
        auto &origins = input.complex.vertices[vertex].origins;
        const directional::geometry::AssembledVertexOrigin origin{support.region, vertex};
        if (std::find(origins.begin(), origins.end(), origin) == origins.end()) {
          origins.push_back(origin);
        }
      }
      input.complex.quads.push_back(quad);
    }
    input.supports.push_back(std::move(support));
  }
  auto mesh = directional::geometry::assembled_quad_mesh(input.complex, V);
  if (!mesh) return std::nullopt;
  input.mesh = std::move(*mesh);
  return input;
}

// Source vertices at the given coordinates, each quad corner a vertex point.
struct VertexQuads {
  Eigen::MatrixXd V;
  SeparationInput input;
};

std::optional<VertexQuads> vertex_quads(const std::vector<std::array<double, 3>> &coordinates,
                                        const RegionQuads &regionQuads) {
  VertexQuads built;
  built.V.resize(static_cast<Eigen::Index>(coordinates.size()), 3);
  std::vector<directional::authority::ExactSourcePoint> points;
  for (std::size_t v = 0U; v < coordinates.size(); ++v) {
    for (Eigen::Index axis = 0; axis < 3; ++axis) {
      built.V(static_cast<Eigen::Index>(v), axis) =
          coordinates[v][static_cast<std::size_t>(axis)];
    }
    points.push_back(source_vertex(v, coordinates.size()));
  }
  auto input = separation_input(points, built.V, regionQuads);
  if (!input) return std::nullopt;
  built.input = std::move(*input);
  return built;
}

std::optional<RegionQuadSeparationFailure> separation_of(
    const SeparationInput &input,
    const std::size_t workLimit = directional::geometry::kRegionQuadSupportWorkLimit) {
  return directional::geometry::certify_region_quad_separation(input.mesh, input.complex,
                                                               input.supports, workLimit);
}

RegionQuadSeparationFailure separation_refusal(
    const RegionQuadSeparationFailureReason reason, const std::size_t region,
    const std::size_t regionCount, const std::optional<std::size_t> quad,
    const std::optional<std::size_t> otherQuad = std::nullopt) {
  return {reason, region_of(region, regionCount), quad, otherQuad};
}

std::string separation_text(const std::optional<RegionQuadSeparationFailure> &failure) {
  if (!failure) return "separated";
  const auto index = [](const std::optional<std::size_t> &value) {
    return value ? std::to_string(*value) : std::string("-");
  };
  return std::string(directional::geometry::region_quad_separation_failure_reason_name(
             failure->reason)) +
         " region=" + (failure->region ? std::to_string(failure->region->index()) : "-") +
         " quad=" + index(failure->quad) + " other=" + index(failure->otherQuad);
}

// Two quads of one region, corners 0-3 and 4-7 of `coordinates`.
std::optional<RegionQuadSeparationFailure> pair_separation(
    const std::vector<std::array<double, 3>> &coordinates) {
  const auto built = vertex_quads(coordinates, {{{0U, 1U, 2U, 3U}, {4U, 5U, 6U, 7U}}});
  if (!built) return RegionQuadSeparationFailure{};
  return separation_of(built->input);
}

} // namespace

// An eight-quad strip whose rungs turn more than once around the origin, on a
// flat source triangle with integer corners and every vertex a face point with
// rational weights, so the emitted positions are the integers below. Every
// quad is strictly convex and counter-clockwise about the source normal, so
// the lifted-quad certificate passes; quad 7 overlaps quad 0, with which it
// shares no vertex. The separation certificate refuses exactly that pair:
// (0, 7) is the only meeting pair of the strip (derived with an exact model
// and checked with an independent separating-axis test). Fails if the
// certificate trusts the lift, reads local adjacency instead of positions, or
// names another pair.
TEST(RegionQuadSeparation, RefusesTheOverlapOfAnImmersedStripThatPassesTheLift) {
  namespace a = directional::authority;
  Eigen::MatrixXd V(3, 3);
  V << -32.0, -32.0, 0.0, 64.0, -32.0, 0.0, -32.0, 64.0, 0.0;
  Eigen::MatrixXi F(1, 3);
  F << 0, 1, 2;
  const auto regions = labelled_regions(F, {0}, {0});
  ASSERT_TRUE(regions.has_value());
  const auto key = a::SourceFaceTopologyKey::make(
                       {source_vertex(0, 3), source_vertex(1, 3), source_vertex(2, 3)})
                       .value();
  // Rung k joins outer vertex k (point k) to inner vertex k (point 9 + k).
  const std::array<std::array<std::int64_t, 2>, 9> outer{
      {{6, 0}, {5, 5}, {0, 7}, {-5, 5}, {-7, 0}, {-5, -5}, {0, -8}, {6, -6}, {8, 2}}};
  const std::array<std::array<std::int64_t, 2>, 9> inner{
      {{2, 0}, {2, 2}, {0, 3}, {-2, 2}, {-3, 0}, {-2, -2}, {0, -3}, {3, -3}, {4, 1}}};
  std::vector<a::ExactSourcePoint> points;
  std::vector<std::array<std::int64_t, 2>> placed;
  for (const auto *ring : {&outer, &inner}) {
    for (const auto &[x, y] : *ring) {
      points.push_back(a::ExactSourceFacePoint{
          key, {exact_ratio(32 - x - y, 96), exact_ratio(x + 32, 96), exact_ratio(y + 32, 96)}});
      placed.push_back({x, y});
    }
  }
  std::vector<std::array<std::size_t, 4>> quads;
  for (std::size_t k = 0U; k < 8U; ++k) quads.push_back({k, k + 1U, k + 10U, k + 9U});
  const auto input = separation_input(points, V, {quads});
  ASSERT_TRUE(input.has_value());
  for (std::size_t v = 0U; v < placed.size(); ++v) {
    const Eigen::RowVector3d expected(static_cast<double>(placed[v][0]),
                                      static_cast<double>(placed[v][1]), 0.0);
    ASSERT_TRUE(input->mesh.vertexPositions.row(static_cast<Eigen::Index>(v)) == expected) << v;
  }
  const auto lift = directional::geometry::certify_region_quad_lift(input->supports[0], V, F,
                                                                    *regions);
  ASSERT_FALSE(lift.has_value()) << "every strip quad is strictly convex about the source normal";

  const auto failure = separation_of(*input);
  EXPECT_TRUE(failure == separation_refusal(RegionQuadSeparationFailureReason::QuadsIntersect, 0U,
                                            1U, 0U, 7U))
      << separation_text(failure);
}

// Contact is closed and exact on the emitted doubles, and covers both
// diagonal splits. Against the square z = 0, [0, 2]^2, a quad sloping down
// across its edge x = 2 with overlapping corner boxes is apart at height
// 2^-30, touches the edge at 0 and crosses it at -2^-30; a quad standing on
// the square at one corner touches it at one point; a coplanar square on the
// edge x = 2 under other vertex ids meets it along that edge; a crossing quad
// meets it. A saddle quad meets a small upright quad only through its
// triangles (0, 1, 3) and (1, 2, 3), so a reader splitting it along 0-2 alone
// would miss the contact; it is refused, and so is the saddle with its corners
// rotated by one. Fails on a tolerance, an open contact rule, a box-only
// test, or one split.
TEST(RegionQuadSeparation, RefusesClosedContactUnderEitherSplitAndNotAGap) {
  using Reason = RegionQuadSeparationFailureReason;
  const auto intersect = separation_refusal(Reason::QuadsIntersect, 0U, 1U, 0U, 1U);
  const std::vector<std::array<double, 3>> square{{0, 0, 0}, {2, 0, 0}, {2, 2, 0}, {0, 2, 0}};
  const auto with_square = [&](const std::vector<std::array<double, 3>> &other) {
    auto coordinates = square;
    coordinates.insert(coordinates.end(), other.begin(), other.end());
    return pair_separation(coordinates);
  };
  const auto sloping = [&](const double height) {
    return with_square({{1.5, 0.5, 0.5 + height},
                        {3.0, 0.5, -1.0 + height},
                        {3.0, 1.5, -1.0 + height},
                        {1.5, 1.5, 0.5 + height}});
  };
  const double gap = std::ldexp(1.0, -30);
  EXPECT_FALSE(sloping(gap).has_value()) << separation_text(sloping(gap));
  EXPECT_TRUE(sloping(0.0) == intersect) << separation_text(sloping(0.0));
  EXPECT_TRUE(sloping(-gap) == intersect) << separation_text(sloping(-gap));

  const auto standing = with_square({{1, 1, 0}, {1, 1.5, 1}, {1, 1, 2}, {1, 0.5, 1}});
  EXPECT_TRUE(standing == intersect) << separation_text(standing);
  const auto beside = with_square({{2, 0, 0}, {4, 0, 0}, {4, 2, 0}, {2, 2, 0}});
  EXPECT_TRUE(beside == intersect) << separation_text(beside);
  const auto crossing = with_square({{1, 0.5, -1}, {1, 1.5, -1}, {1, 1.5, 1}, {1, 0.5, 1}});
  EXPECT_TRUE(crossing == intersect) << separation_text(crossing);

  const std::vector<std::array<double, 3>> saddle{{0, 0, 0}, {2, 0, 1}, {2, 2, 0}, {0, 2, 1}};
  const std::vector<std::array<double, 3>> upright{
      {1, 0.875, 0.5}, {1, 1.125, 0.5}, {1, 1.125, 2}, {1, 0.875, 2}};
  for (std::size_t rotation = 0U; rotation < 2U; ++rotation) {
    std::vector<std::array<double, 3>> coordinates;
    for (std::size_t c = 0U; c < 4U; ++c) coordinates.push_back(saddle[(c + rotation) % 4U]);
    coordinates.reserve(coordinates.size() + upright.size());
    coordinates.insert(coordinates.end(), upright.begin(), upright.end());
    const auto failure = pair_separation(coordinates);
    EXPECT_TRUE(failure == intersect) << rotation << ' ' << separation_text(failure);
  }
}

// Only quads of one region that share no mesh vertex id are tested. A kite
// that crosses the square through its corner is not tested when the corner
// is one vertex of both, and is refused when the same position is a second
// vertex; a crossing pair is not tested when its quads are in different
// regions, and is refused in one region. Fails if shared positions stand in
// for shared ids, if vertex-sharing quads are tested, or if regions are
// mixed.
TEST(RegionQuadSeparation, TestsOnlyQuadsOfOneRegionThatShareNoVertex) {
  using Reason = RegionQuadSeparationFailureReason;
  const std::vector<std::array<double, 3>> coordinates{
      {0, 0, 0}, {2, 0, 0}, {2, 2, 0}, {0, 2, 0}, {0, 0, 0}, {1.5, 1.5, -1}, {3, 3, 0},
      {1.5, 1.5, 1}};
  const auto shared = vertex_quads(coordinates, {{{0U, 1U, 2U, 3U}, {0U, 5U, 6U, 7U}}});
  ASSERT_TRUE(shared.has_value());
  EXPECT_FALSE(separation_of(shared->input).has_value())
      << separation_text(separation_of(shared->input));
  const auto apart = vertex_quads(coordinates, {{{0U, 1U, 2U, 3U}, {4U, 5U, 6U, 7U}}});
  ASSERT_TRUE(apart.has_value());
  EXPECT_TRUE(separation_of(apart->input) ==
              separation_refusal(Reason::QuadsIntersect, 0U, 1U, 0U, 1U))
      << separation_text(separation_of(apart->input));

  const std::vector<std::array<double, 3>> crossing{
      {0, 0, 0}, {2, 0, 0}, {2, 2, 0}, {0, 2, 0}, {1, 0.5, -1}, {1, 1.5, -1}, {1, 1.5, 1},
      {1, 0.5, 1}};
  const auto regions = vertex_quads(crossing, {{{0U, 1U, 2U, 3U}}, {{4U, 5U, 6U, 7U}}});
  ASSERT_TRUE(regions.has_value());
  EXPECT_FALSE(separation_of(regions->input).has_value())
      << separation_text(separation_of(regions->input));
  const auto one = vertex_quads(crossing, {{{0U, 1U, 2U, 3U}, {4U, 5U, 6U, 7U}}});
  ASSERT_TRUE(one.has_value());
  EXPECT_TRUE(separation_of(one->input) ==
              separation_refusal(Reason::QuadsIntersect, 0U, 1U, 0U, 1U))
      << separation_text(separation_of(one->input));
}

// Each region is charged, against a fresh limit, one step per quad and then
// one per pair in order (0, 1), (0, 2), (1, 2) before it is tested. Three
// separated squares cost 3 + 3 = 6: limit 6 passes; limit 5 stops at pair
// (1, 2), limit 3 at pair (0, 1) and limit 2 at binding quad 2. Two such
// regions pass at limit 6 each. Fails if a step is skipped or added, if the
// budget is shared across regions, or if a refusal names another place.
TEST(RegionQuadSeparation, ChargesEachRegionOneStepPerQuadAndPerPair) {
  using Reason = RegionQuadSeparationFailureReason;
  std::vector<std::array<double, 3>> coordinates;
  for (const double x : {0.0, 3.0, 6.0}) {
    for (const auto &[dx, dy] : {std::pair{0.0, 0.0}, {1.0, 0.0}, {1.0, 1.0}, {0.0, 1.0}}) {
      coordinates.push_back({x + dx, dy, 0.0});
    }
  }
  const std::vector<std::array<std::size_t, 4>> squares{
      {0U, 1U, 2U, 3U}, {4U, 5U, 6U, 7U}, {8U, 9U, 10U, 11U}};
  const auto one = vertex_quads(coordinates, {squares});
  ASSERT_TRUE(one.has_value());
  EXPECT_FALSE(separation_of(one->input, 6U).has_value())
      << separation_text(separation_of(one->input, 6U));
  EXPECT_TRUE(separation_of(one->input, 5U) ==
              separation_refusal(Reason::WorkLimitExceeded, 0U, 1U, 1U, 2U))
      << separation_text(separation_of(one->input, 5U));
  EXPECT_TRUE(separation_of(one->input, 3U) ==
              separation_refusal(Reason::WorkLimitExceeded, 0U, 1U, 0U, 1U))
      << separation_text(separation_of(one->input, 3U));
  EXPECT_TRUE(separation_of(one->input, 2U) ==
              separation_refusal(Reason::WorkLimitExceeded, 0U, 1U, 2U))
      << separation_text(separation_of(one->input, 2U));
  const auto two = vertex_quads(coordinates, {squares, squares});
  ASSERT_TRUE(two.has_value());
  EXPECT_FALSE(separation_of(two->input, 6U).has_value())
      << separation_text(separation_of(two->input, 6U));
}

// The mesh must hold the supports' quads: a missing quad, a corner that is not
// its local quad's vertex, and a non-finite corner position are input
// mismatches, as is a tested quad with three collinear corners, whose split
// triangles have no plane. Fails if any of these is certified or refused for
// another reason or at another quad.
TEST(RegionQuadSeparation, RefusesAMeshThatDoesNotHoldTheSupportsQuads) {
  using Reason = RegionQuadSeparationFailureReason;
  const std::vector<std::array<double, 3>> coordinates{
      {0, 0, 0}, {2, 0, 0}, {2, 2, 0}, {0, 2, 0}, {1, 0.5, -1}, {1, 1.5, -1}, {1, 1.5, 1},
      {1, 0.5, 1}};
  const auto built = vertex_quads(coordinates, {{{0U, 1U, 2U, 3U}, {4U, 5U, 6U, 7U}}});
  ASSERT_TRUE(built.has_value());
  ASSERT_TRUE(separation_of(built->input) ==
              separation_refusal(Reason::QuadsIntersect, 0U, 1U, 0U, 1U));

  auto missing = built->input;
  missing.mesh.quads.pop_back();
  const RegionQuadSeparationFailure unplaced{Reason::InputMismatch, std::nullopt, std::nullopt,
                                             std::nullopt};
  EXPECT_TRUE(separation_of(missing) == unplaced)
      << separation_text(separation_of(missing));
  auto unbound = built->input;
  unbound.mesh.quads[1][2] = 0;
  EXPECT_TRUE(separation_of(unbound) == separation_refusal(Reason::InputMismatch, 0U, 1U, 1U))
      << separation_text(separation_of(unbound));
  auto infinite = built->input;
  infinite.mesh.vertexPositions(5, 1) = std::numeric_limits<double>::infinity();
  EXPECT_TRUE(separation_of(infinite) == separation_refusal(Reason::InputMismatch, 0U, 1U, 1U))
      << separation_text(separation_of(infinite));

  const auto collinear = vertex_quads(
      {{0, 0, 0}, {1, 0, 0}, {2, 0, 0}, {1, 1, 0}, {0.5, 0.25, -1}, {1.5, 0.25, -1},
       {1.5, 0.25, 1}, {0.5, 0.25, 1}},
      {{{0U, 1U, 2U, 3U}, {4U, 5U, 6U, 7U}}});
  ASSERT_TRUE(collinear.has_value());
  EXPECT_TRUE(separation_of(collinear->input) ==
              separation_refusal(Reason::InputMismatch, 0U, 1U, 0U))
      << separation_text(separation_of(collinear->input));
}

// The sphere chain's mesh passes the separation certificate when each region
// is charged exactly its quads plus its quad pairs: the six 985-quad discs
// cost 985 + 484,620 = 485,605 steps each and the two 32-quad grids
// 32 + 496 = 528. At the largest charge every region is separated; one step
// less, the first 985-quad region stops before its last pair (983, 984).
// Counted on the emitted ids, each disc has 3,745 vertex-sharing quad pairs
// and each grid 31, as the construction gives; the pairs left whose corner
// boxes overlap are printed, not asserted. The mesh validators run on the
// same mesh in SphereChainMeshHasNoSelfIntersectingOrOpposedQuad. Fails if two
// quads of one region meet without a shared vertex, if a step is skipped or
// added, or if the derived counts are wrong.
TEST(RegionQuadMeshChain, SphereChainRegionsAreSeparatedWithinTheirExactWorkCharge) {
  namespace g = directional::geometry;
  const auto *chain = sphere_chain_products();
  ASSERT_NE(nullptr, chain);
  ASSERT_EQ(8U, chain->supports.size());
  const auto &positions = chain->mesh.vertexPositions;
  const auto box_overlap = [&](const std::vector<int> &a, const std::vector<int> &b) {
    for (Eigen::Index axis = 0; axis < 3; ++axis) {
      double lowA = positions(a[0], axis), highA = lowA, lowB = positions(b[0], axis),
             highB = lowB;
      for (std::size_t c = 1U; c < 4U; ++c) {
        lowA = std::min(lowA, positions(a[c], axis));
        highA = std::max(highA, positions(a[c], axis));
        lowB = std::min(lowB, positions(b[c], axis));
        highB = std::max(highB, positions(b[c], axis));
      }
      if (highA < lowB || highB < lowA) return false;
    }
    return true;
  };
  std::ostringstream receipt;
  std::size_t offset = 0U;
  std::size_t discs = 0U;
  std::optional<std::size_t> firstDisc;
  for (std::size_t r = 0U; r < chain->supports.size(); ++r) {
    const std::size_t count = chain->supports[r].disc.quads.size();
    ASSERT_TRUE(count == 985U || count == 32U) << r << ' ' << count;
    std::size_t sharing = 0U;
    std::size_t overlapping = 0U;
    for (std::size_t first = 0U; first < count; ++first) {
      const std::vector<int> &a = chain->mesh.quads[offset + first];
      for (std::size_t second = first + 1U; second < count; ++second) {
        const std::vector<int> &b = chain->mesh.quads[offset + second];
        const bool shares = std::any_of(a.begin(), a.end(), [&](const int vertex) {
          return std::find(b.begin(), b.end(), vertex) != b.end();
        });
        sharing += shares ? 1U : 0U;
        overlapping += !shares && box_overlap(a, b) ? 1U : 0U;
      }
    }
    EXPECT_EQ(count == 985U ? 3745U : 31U, sharing) << r;
    receipt << "SeparationCandidates region=" << chain->supports[r].region.index()
            << " quads=" << count << " vertexSharingPairs=" << sharing
            << " boxOverlapPairs=" << overlapping << '\n';
    if (count == 985U) {
      ++discs;
      if (!firstDisc) firstDisc = r;
    }
    offset += count;
  }
  std::cout << receipt.str();
  ASSERT_EQ(6U, discs);
  ASSERT_EQ(chain->mesh.quads.size(), offset);
  const std::size_t charge = 985U + 985U * 984U / 2U;
  ASSERT_EQ(485605U, charge);
  const auto separated =
      g::certify_region_quad_separation(chain->mesh, chain->complex, chain->supports, charge);
  EXPECT_FALSE(separated.has_value()) << separation_text(separated);
  const auto stopped =
      g::certify_region_quad_separation(chain->mesh, chain->complex, chain->supports, charge - 1U);
  const RegionQuadSeparationFailure lastPair{RegionQuadSeparationFailureReason::WorkLimitExceeded,
                                             chain->supports[*firstDisc].region, 983U, 984U};
  EXPECT_TRUE(stopped == lastPair) << separation_text(stopped);
}

// The chain runs the separation certificate on its own mesh and reports its
// refusal as a Mesh failure with the certificate's reason name and region.
// With the separation limit one step below the largest region's charge
// (985 + 484,620 = 485,605), the certificate on the default chain's mesh
// refuses region 0, and the chain built with that limit completes every stage
// through Assembly and stops at Mesh with "work-limit-exceeded" at the same
// region, classified Rejected. Nothing else in the chain reads the limit.
// Fails if the chain does not run the certificate (it would complete), does
// not pass it the limit, or maps its refusal to another stage, reason or
// region.
TEST(RegionQuadMeshChain, SphereChainRefusesAtMeshWhenTheSeparationLimitIsShort) {
  namespace g = directional::geometry;
  using Stage = RegionQuadChainStage;
  const auto *products = sphere_chain_products();
  ASSERT_NE(nullptr, products);
  ASSERT_FALSE(products->supports.empty());
  const std::size_t shortLimit = 985U + 985U * 984U / 2U - 1U;
  const auto direct = g::certify_region_quad_separation(products->mesh, products->complex,
                                                        products->supports, shortLimit);
  ASSERT_TRUE(direct.has_value());
  ASSERT_EQ(RegionQuadSeparationFailureReason::WorkLimitExceeded, direct->reason);
  ASSERT_TRUE(direct->region == std::optional{products->supports[0].region});

  const auto &run = prescribed_sphere_run();
  const auto &snapshots = run.result.surfaceCellContext.productSnapshots;
  const auto result = g::build_region_quad_mesh(
      run.mesh.V, run.mesh.F, *snapshots.sourceTopologyRegions,
      *snapshots.fieldAlignedCurveNetwork, *snapshots.globalTopologyPlan,
      *snapshots.globalConformityBaseline, g::kQuadAssemblyResourceBudget, shortLimit);
  const auto *failure = std::get_if<RegionQuadChainFailure>(&result);
  ASSERT_NE(nullptr, failure) << "the chain completed without the separation refusal";
  EXPECT_EQ(Stage::Mesh, failure->stage);
  EXPECT_FALSE(failure->admission.has_value());
  ASSERT_NE(nullptr, failure->reason);
  EXPECT_EQ(std::string("work-limit-exceeded"), std::string(failure->reason));
  EXPECT_TRUE(failure->region == direct->region);
  EXPECT_EQ((std::vector<Stage>{Stage::Schedules, Stage::CornerSides, Stage::Fragments,
                                Stage::Triangulation, Stage::SquareMaps, Stage::Discs,
                                Stage::QuadSupports, Stage::Seams, Stage::Assembly}),
            failure->completed);
  EXPECT_EQ(RegionQuadChainOutcomeKind::Rejected,
            g::classify_region_quad_chain_failure(*failure).kind);
}

namespace {

// A triangulated disc of side m for the square-map census: vertex (i, j),
// 0 <= i, j <= m, of a grid on a curved source surface, each source position
// jittered and each cell split along a diagonal chosen per cell, so the
// mean-value weights are irregular. Each side is one span of m edges whose
// breakpoints are the side's grid vertices, so the (m - 1)^2 interior vertices
// are free. Vertex ids follow the grid rows or, when hashOrdered, a
// multiplicative hash of the row-major index. The map eliminates the free
// vertices in id order, so the order changes the fill and the work charge.
// Vertex v is source vertex v.
struct GridDiscInputs {
  directional::geometry::RegionBoundarySchedule schedule;
  directional::geometry::RegionCornerSides sides;
  RegionFillTriangulation triangulation;
  Eigen::MatrixXd V;
};

GridDiscInputs grid_disc_inputs(const std::size_t m, const bool hashOrdered) {
  namespace a = directional::authority;
  namespace g = directional::geometry;
  const std::size_t count = (m + 1U) * (m + 1U);
  std::vector<std::size_t> order(count);
  for (std::size_t k = 0U; k < count; ++k) order[k] = k;
  if (hashOrdered) {
    const auto key = [](const std::size_t k) {
      return std::pair{static_cast<std::uint32_t>(k * 2654435761ULL), k};
    };
    std::sort(order.begin(), order.end(),
              [&](const std::size_t l, const std::size_t r) { return key(l) < key(r); });
  }
  std::vector<std::size_t> id(count);
  for (std::size_t rank = 0U; rank < count; ++rank) id[order[rank]] = rank;
  const auto vid = [&](const std::size_t i, const std::size_t j) { return id[j * (m + 1U) + i]; };

  Eigen::MatrixXd V(static_cast<Eigen::Index>(count), 3);
  for (std::size_t j = 0U; j <= m; ++j) {
    for (std::size_t i = 0U; i <= m; ++i) {
      const auto ii = static_cast<long long>(i);
      const auto jj = static_cast<long long>(j);
      const auto mm = static_cast<long long>(m);
      const auto row = static_cast<Eigen::Index>(vid(i, j));
      V(row, 0) = static_cast<double>(8 * ii + (ii * 7 + jj * 13 + ii * jj) % 5 - 2);
      V(row, 1) = static_cast<double>(8 * jj + (ii * 11 + jj * 5 + 3 * ii * jj) % 5 - 2);
      V(row, 2) =
          static_cast<double>(((2 * ii - mm) * (2 * ii - mm) + (2 * jj - mm) * (2 * jj - mm)) / 4);
    }
  }

  const auto region = a::NetworkRegionId::from_index(0, 1U).value();
  const EInt span(static_cast<long long>(m));
  g::RegionBoundarySchedule schedule{region, {}, EInt(static_cast<long long>(4U * m))};
  g::RegionCornerSides sides{region, {}, {}};
  std::vector<g::ConformitySpanId> spans;
  for (std::size_t k = 0U; k < 4U; ++k) {
    const auto arc = a::NetworkArcId::from_index(static_cast<std::int64_t>(k), 4U).value();
    const auto node = a::NetworkNodeId::from_index(static_cast<std::int64_t>(k), 4U).value();
    const auto next =
        a::NetworkNodeId::from_index(static_cast<std::int64_t>((k + 1U) % 4U), 4U).value();
    spans.push_back(g::ConformitySpanId::from_network_arc(arc));
    schedule.sides.push_back({g::GlobalTopologyOrientedArc{arc, a::Orientation::Forward}, node,
                              next, spans.back(), g::ConformityBoundaryIncidenceId{region, k}, 0U,
                              true, span});
    sides.corners.push_back({node, k, 1});
    sides.sides.push_back({k, 1U, span});
  }

  RegionFillTriangulation triangulation{region, {}, {}, {}, 0U};
  for (std::size_t v = 0U; v < count; ++v) {
    triangulation.vertices.push_back(source_vertex(v, count));
  }
  const auto triangle = [&](const std::size_t p, const std::size_t q, const std::size_t r) {
    triangulation.triangles.push_back(
        {{p, q, r},
         a::SourceFaceTopologyKey::make(
             {source_vertex(p, count), source_vertex(q, count), source_vertex(r, count)})
             .value()});
  };
  for (std::size_t j = 0U; j < m; ++j) {
    for (std::size_t i = 0U; i < m; ++i) {
      const std::size_t p = vid(i, j), q = vid(i + 1U, j), r = vid(i + 1U, j + 1U),
                        s = vid(i, j + 1U);
      if ((i * 3U + j * 5U + i * j) % 2U == 0U) {
        triangle(p, q, r);
        triangle(p, r, s);
      } else {
        triangle(p, q, s);
        triangle(q, r, s);
      }
    }
  }
  for (std::size_t k = 0U; k < 4U; ++k) {
    for (std::size_t t = 0U; t < m; ++t) {
      const std::size_t v = k == 0U   ? vid(t, 0U)
                            : k == 1U ? vid(m, t)
                            : k == 2U ? vid(m - t, m)
                                      : vid(0U, m - t);
      std::vector<directional::geometry::ConformityBreakpointId> breakpoints;
      if (t != 0U) breakpoints.push_back({spans[k], EInt(static_cast<long long>(t))});
      triangulation.boundary.push_back({v, k, t == 0U, std::move(breakpoints), std::nullopt});
    }
  }
  return GridDiscInputs{std::move(schedule), std::move(sides), std::move(triangulation),
                        std::move(V)};
}

// The side-m disc maps with a certified image within exactly `charge` work
// units and is refused for work at one unit fewer. The bit lengths of the
// free vertices' exact positions are printed, not asserted.
void expect_map_scaling_row(const std::size_t m, const bool hashOrdered,
                            const std::size_t charge) {
  const GridDiscInputs inputs = grid_disc_inputs(m, hashOrdered);
  const auto result = directional::geometry::map_region_to_unit_square(
      inputs.schedule, inputs.sides, inputs.triangulation, inputs.V, charge);
  const auto *map = std::get_if<RegionSquareMap>(&result);
  ASSERT_NE(nullptr, map) << square_map_failure_text(result);
  const std::size_t freeCount = (m - 1U) * (m - 1U);
  EXPECT_EQ(freeCount, map->freeVertices);
  expect_square_map_certified(inputs.schedule, inputs.sides, inputs.triangulation, *map);
  std::vector<bool> onBoundary(inputs.triangulation.vertices.size(), false);
  for (const auto &vertex : inputs.triangulation.boundary) onBoundary[vertex.vertex] = true;
  std::size_t maxNumerator = 0U, maxDenominator = 0U, total = 0U;
  std::size_t minDenominator = std::numeric_limits<std::size_t>::max();
  for (std::size_t v = 0U; v < map->positions.size(); ++v) {
    if (onBoundary[v]) continue;
    for (const ENumber *coordinate : {&map->positions[v].x, &map->positions[v].y}) {
      const std::size_t numerator = mpz_sizeinbase(coordinate->raw().get_num().get_mpz_t(), 2);
      const std::size_t denominator = mpz_sizeinbase(coordinate->raw().get_den().get_mpz_t(), 2);
      maxNumerator = std::max(maxNumerator, numerator);
      maxDenominator = std::max(maxDenominator, denominator);
      minDenominator = std::min(minDenominator, denominator);
      total += numerator + denominator;
    }
  }
  std::cout << "RegionSquareMapScaling order=" << (hashOrdered ? "hash" : "row") << " side=" << m
            << " freeVertices=" << freeCount
            << " triangles=" << inputs.triangulation.triangles.size() << " work=" << charge
            << " maxNumeratorBits=" << maxNumerator << " maxDenominatorBits=" << maxDenominator
            << " minDenominatorBits=" << minDenominator << " totalBits=" << total << '\n';
  const auto shorter = directional::geometry::map_region_to_unit_square(
      inputs.schedule, inputs.sides, inputs.triangulation, inputs.V, charge - 1U);
  const auto *failure = std::get_if<RegionSquareMapFailure>(&shorter);
  ASSERT_NE(nullptr, failure) << "the map completed within one unit less than its charge";
  EXPECT_EQ(RegionSquareMapFailureReason::WorkLimitExceeded, failure->reason);
}

} // namespace

// Census of the exact square-map solve on irregular grid discs of growing
// free-vertex count, read through the map's own inputs and work limit. Each
// row's charge is the map's work accounting: 4(m + 1) for the breakpoint
// index, 4m for the boundary walk, n^2 for the system and one per triangle
// for the weights (n = (m - 1)^2), plus (1 + |u|)(1 + |v|) for every exact
// operation on u and v in the elimination, the back substitution and the
// certificate (kRegionSquareMapWorkLimit). The charges are those of an exact
// replay of the solve with 48-bit weights, which reproduces the program's
// charge for each row and refuses one unit less. (With 32-bit weights the
// same rows cost 59690, 1674978, 46418764, 64031, 2073330 and 90948797.)
// The unit-per-operation counts these rows measured before (398, 2883, 23112,
// 434, 3416 and 27429) are unchanged in meaning. Fails if the
// map spends another amount, if its image is not certified, or if it builds
// another number of free vertices.
TEST(RegionSquareMapScaling, RowOrderedDiscOfSide4) { expect_map_scaling_row(4U, false, 106624U); }
TEST(RegionSquareMapScaling, RowOrderedDiscOfSide6) {
  expect_map_scaling_row(6U, false, 3190806U);
}
TEST(RegionSquareMapScaling, RowOrderedDiscOfSide9) {
  expect_map_scaling_row(9U, false, 92754310U);
}
TEST(RegionSquareMapScaling, HashOrderedDiscOfSide4) { expect_map_scaling_row(4U, true, 114722U); }
TEST(RegionSquareMapScaling, HashOrderedDiscOfSide6) {
  expect_map_scaling_row(6U, true, 4005702U);
}
TEST(RegionSquareMapScaling, HashOrderedDiscOfSide9) {
  expect_map_scaling_row(9U, true, 180992504U);
}

// At one unit per operation the side-14 row-ordered disc cost 226563 units,
// far within the default limit, although its exact positions reach 6411-bit
// denominators. Its size-aware charge is 3551959467 units with 48-bit weights,
// beyond the default limit of 2^31 units.
TEST(RegionSquareMapScaling, RowOrderedDiscOfSide14IsRefusedAtTheDefaultWorkLimit) {
  const GridDiscInputs inputs = grid_disc_inputs(14U, false);
  const auto result = directional::geometry::map_region_to_unit_square(
      inputs.schedule, inputs.sides, inputs.triangulation, inputs.V);
  const auto *failure = std::get_if<RegionSquareMapFailure>(&result);
  ASSERT_NE(nullptr, failure) << "the map completed within the default work limit";
  EXPECT_EQ(RegionSquareMapFailureReason::WorkLimitExceeded, failure->reason);
}

namespace {

using directional::authority::SourceSupport;
using directional::geometry::PureQuadVertexLineage;

// The source support that carries an exact source point: its vertex, the
// edge it lies inside, or the face it lies inside.
SourceSupport support_of_exact_source_point(const ExactSourcePoint &point) {
  if (const auto *vertex = std::get_if<directional::authority::SourceVertexId>(&point)) {
    return directional::authority::SourceVertexSupport{*vertex};
  }
  if (const auto *edge = std::get_if<directional::authority::ExactSourceEdgePoint>(&point)) {
    return directional::authority::SourceEdgeSupport{edge->edge};
  }
  return directional::authority::SourceFaceInteriorSupport{
      std::get<directional::authority::ExactSourceFacePoint>(point).face};
}

// True when source face row `face` contains every source vertex of `support`.
bool source_face_contains_support(const SourceSupport &support, const int face,
                                  const Eigen::MatrixXi &F) {
  std::vector<std::size_t> required;
  if (const auto *vertex = std::get_if<directional::authority::SourceVertexSupport>(&support)) {
    required = {vertex->vertex.index()};
  } else if (const auto *edge = std::get_if<directional::authority::SourceEdgeSupport>(&support)) {
    required = {edge->edge.first().index(), edge->edge.second().index()};
  } else {
    for (const auto &corner :
         std::get<directional::authority::SourceFaceInteriorSupport>(support).face.vertices()) {
      required.push_back(corner.index());
    }
  }
  return std::all_of(required.begin(), required.end(), [&](const std::size_t vertex) {
    for (int corner = 0; corner < 3; ++corner) {
      if (static_cast<std::size_t>(F(face, corner)) == vertex) return true;
    }
    return false;
  });
}

// Adds the canonical chart of source face row `face`, with that row's
// topology region and isolation sheet, to `lineage`.
bool add_canonical_face_chart(PureQuadVertexLineage &lineage, const int face,
                              const directional::geometry::SourceTopologyRegions &authority,
                              const directional::geometry::SourceChartTransitionGraph &charts) {
  const auto chart = charts.chart(face);
  const auto row = directional::authority::SourceFaceId::from_index(face, authority.face_count());
  if (!chart.has_value() || !row.has_value()) return false;
  lineage.sourceCharts.push_back(chart.value());
  lineage.sourceTopologyRegions.push_back(authority.region_for_row(row.value()));
  lineage.sourceIsolationSheets.push_back(authority.sheet_for_row(row.value()));
  return true;
}

// The typed lineage of chain vertex `row`: its support is the support of its
// exact source point, and its charts are the canonical charts of every source
// face that contains that support, with those faces' regions and sheets. The
// stitch identity is a fixed valid placeholder; it is not under test.
std::optional<PureQuadVertexLineage>
chain_vertex_chart_set_lineage(const directional::geometry::AssembledVertex &vertex,
                               const std::size_t row, const Eigen::MatrixXi &F,
                               const directional::geometry::SourceTopologyRegions &authority,
                               const directional::geometry::SourceChartTransitionGraph &charts) {
  PureQuadVertexLineage lineage;
  lineage.outputVertex = static_cast<int>(row);
  lineage.sourceSupport = support_of_exact_source_point(vertex.point);
  using directional::geometry::PureQuadStitchIdentityKind;
  lineage.stitchIdentity.kind = PureQuadStitchIdentityKind::CanonicalSourcePoint;
  lineage.stitchIdentity.canonical.valid = true;
  lineage.stitchIdentity.canonical.values = {static_cast<std::int64_t>(row)};
  for (int face = 0; face < F.rows(); ++face) {
    if (source_face_contains_support(*lineage.sourceSupport, face, F) &&
        !add_canonical_face_chart(lineage, face, authority, charts)) {
      return std::nullopt;
    }
  }
  return lineage;
}

struct SphereChainChartSetInputs {
  const directional::geometry::AssembledQuadComplex *complex = nullptr;
  const Eigen::MatrixXi *F = nullptr;
  const directional::geometry::SourceTopologyRegions *authority = nullptr;
};

const SphereChainChartSetInputs &sphere_chain_chart_set_inputs() {
  static const directional::geometry::RegionQuadChainResult result =
      sphere_region_quad_chain(directional::geometry::kQuadAssemblyResourceBudget);
  static const SphereChainChartSetInputs inputs = [] {
    SphereChainChartSetInputs value;
    const auto *chain = std::get_if<RegionQuadChainProducts>(&result);
    const auto &run = prescribed_sphere_run();
    if (chain == nullptr || !run.result.surfaceCellContext.productSnapshots.sourceTopologyRegions) {
      return value;
    }
    value.complex = &chain->complex;
    value.F = &run.mesh.F;
    value.authority = &*run.result.surfaceCellContext.productSnapshots.sourceTopologyRegions;
    return value;
  }();
  return inputs;
}

const std::set<directional::authority::SourceEdgeTopologyKey> kNoHardFeatureEdges;

} // namespace

// Every vertex of the sphere chain mesh, given as its source charts the
// canonical charts of all source faces that contain its exact point's
// support (with their regions and sheets), passes the completion owner check
// that canonical_authoritative_identity applies: all 5976 are accepted. Fails
// if any chain vertex's chart set is refused or a face has no canonical chart.
TEST(RegionQuadMeshChain, SphereChainVertexChartSetsPassTheOwnerCheck) {
  const auto &inputs = sphere_chain_chart_set_inputs();
  ASSERT_NE(nullptr, inputs.complex);
  const directional::geometry::SourceChartTransitionGraph charts(*inputs.F, *inputs.authority,
                                                                  kNoHardFeatureEdges);
  ASSERT_TRUE(charts.available());
  std::size_t accepted = 0U;
  for (std::size_t row = 0U; row < inputs.complex->vertices.size(); ++row) {
    const auto lineage = chain_vertex_chart_set_lineage(inputs.complex->vertices[row], row,
                                                        *inputs.F, *inputs.authority, charts);
    ASSERT_TRUE(lineage.has_value()) << "vertex " << row << " has a face without a chart";
    const auto identity = directional::geometry::pure_quad_detail::canonical_authoritative_identity(
        *lineage, *inputs.F, *inputs.authority, nullptr);
    if (identity.valid()) ++accepted;
  }
  EXPECT_EQ(5976U, accepted);
  EXPECT_EQ(inputs.complex->vertices.size(), accepted);
}

// Control: chain vertex 0's accepted chart set, plus the canonical chart (with
// its region and sheet) of the first source face that does not contain its
// support, is refused. Only the incidence condition differs from the accepted
// set, so the owner check must refuse on incidence.
TEST(RegionQuadMeshChain, SphereChainVertexChartSetWithANonIncidentChartIsRefused) {
  const auto &inputs = sphere_chain_chart_set_inputs();
  ASSERT_NE(nullptr, inputs.complex);
  ASSERT_FALSE(inputs.complex->vertices.empty());
  const directional::geometry::SourceChartTransitionGraph charts(*inputs.F, *inputs.authority,
                                                                  kNoHardFeatureEdges);
  ASSERT_TRUE(charts.available());
  auto lineage = chain_vertex_chart_set_lineage(inputs.complex->vertices[0], 0U, *inputs.F,
                                                *inputs.authority, charts);
  ASSERT_TRUE(lineage.has_value());
  ASSERT_TRUE(directional::geometry::pure_quad_detail::canonical_authoritative_identity(
                  *lineage, *inputs.F, *inputs.authority, nullptr)
                  .valid());
  int outside = 0;
  while (outside < inputs.F->rows() &&
         source_face_contains_support(*lineage->sourceSupport, outside, *inputs.F)) {
    ++outside;
  }
  ASSERT_LT(outside, inputs.F->rows());
  ASSERT_TRUE(add_canonical_face_chart(*lineage, outside, *inputs.authority, charts));
  EXPECT_FALSE(directional::geometry::pure_quad_detail::canonical_authoritative_identity(
                   *lineage, *inputs.F, *inputs.authority, nullptr)
                   .valid());
}

// Census of the vertex chart authority pass in resolve_compatible_chart on the
// sphere chain mesh, called once per quad as the final source validator calls
// it (SourceAuthoritativeMeshValidator.cpp, face loop). With authority, each
// call enters the pass once and visits every one of the 5976 vertex records,
// whatever the quad, so 5974 calls visit 5974 * 5976 = 35700624 records. The
// same calls without authority never enter it. Fails if any count differs or
// a quad's chart does not resolve.
TEST(RegionQuadMeshChain, SphereChainChartAuthorityPassVisitsEveryVertexRecordPerQuad) {
  SphereChainFinalValidationInputs inputs;
  const std::string premise = build_sphere_chain_final_validation_inputs(inputs);
  ASSERT_TRUE(premise.empty()) << premise;
  const auto &run = prescribed_sphere_run();
  const auto &constraints = inputs.constraints;
  const auto &provenance = inputs.mesh.vertexProvenance;
  const auto &records = constraints.vertexChartAuthority;
  ASSERT_EQ(5974, inputs.quads.rows());
  ASSERT_EQ(5976U, records.size());
  ASSERT_EQ(records.size(), provenance.size());
  namespace sad = directional::validation::source_authoritative_detail;
  const sad::SourcePointLabelSupport labels(
      &run.mesh.F, &*run.result.surfaceCellContext.productSnapshots.sourceTopologyRegions,
      &constraints.sourceHardFeatureEdges);
  ASSERT_TRUE(labels.available());

  const auto census = [&](const bool withAuthority) {
    sad::ChartAuthorityResolutionTally tally;
    std::optional<sad::ScopedChartAuthorityResolutionTally> window(std::in_place, tally);
    std::size_t resolved = 0U;
    for (int face = 0; face < inputs.quads.rows(); ++face) {
      std::vector<const directional::geometry::SurfacePoint *> points;
      std::vector<const directional::validation::SourceVertexChartAuthority *> authorities;
      for (int corner = 0; corner < 4; ++corner) {
        const auto vertex = static_cast<std::size_t>(inputs.quads(face, corner));
        points.push_back(&provenance[vertex]);
        if (withAuthority) authorities.push_back(&records[vertex]);
      }
      if (labels.resolve_compatible_chart(points, authorities, &provenance, &records).valid()) {
        ++resolved;
      }
    }
    window.reset();
    return std::array<std::uint64_t, 3>{tally.authorityPasses, tally.authorityRecords, resolved};
  };
  const auto with = census(true);
  EXPECT_EQ(5974U, with[0]);
  EXPECT_EQ(35700624U, with[1]);
  EXPECT_EQ(5974U, with[2]);
  const auto without = census(false);
  EXPECT_EQ(0U, without[0]);
  EXPECT_EQ(0U, without[1]);
  EXPECT_EQ(5974U, without[2]);
}

// Census of chart graph builds behind the completion owner check on the
// sphere chain vertices. canonical_authoritative_identity builds its own
// SourceChartTransitionGraph per call, so the 5976 vertex checks bind 5976
// graphs, each over the sphere's 192 source faces and 288 distinct edges:
// 1147392 face rows and 1721088 edges. Control: one shared graph answering
// the same vertices' charts binds exactly one graph. Fails if any count
// differs or a vertex is refused.
TEST(RegionQuadMeshChain, SphereChainOwnerCheckBuildsOneChartGraphPerVertex) {
  const auto &inputs = sphere_chain_chart_set_inputs();
  ASSERT_NE(nullptr, inputs.complex);
  ASSERT_EQ(5976U, inputs.complex->vertices.size());
  ASSERT_EQ(192, inputs.F->rows());
  const directional::geometry::SourceChartTransitionGraph charts(*inputs.F, *inputs.authority,
                                                                  kNoHardFeatureEdges);
  std::vector<PureQuadVertexLineage> lineages;
  for (std::size_t row = 0U; row < inputs.complex->vertices.size(); ++row) {
    auto lineage = chain_vertex_chart_set_lineage(inputs.complex->vertices[row], row, *inputs.F,
                                                  *inputs.authority, charts);
    ASSERT_TRUE(lineage.has_value()) << "vertex " << row;
    lineages.push_back(std::move(*lineage));
  }
  using directional::geometry::ScopedSourceChartTransitionBuildTally;
  directional::geometry::SourceChartTransitionBuildTally ownerTally;
  std::optional<ScopedSourceChartTransitionBuildTally> window(std::in_place, ownerTally);
  std::size_t accepted = 0U;
  for (const auto &lineage : lineages) {
    if (directional::geometry::pure_quad_detail::canonical_authoritative_identity(
            lineage, *inputs.F, *inputs.authority, nullptr)
            .valid()) {
      ++accepted;
    }
  }
  window.reset();
  EXPECT_EQ(5976U, accepted);
  EXPECT_EQ(5976U, ownerTally.boundBuilds);
  EXPECT_EQ(1147392U, ownerTally.faceRows);
  EXPECT_EQ(1721088U, ownerTally.distinctEdges);

  directional::geometry::SourceChartTransitionBuildTally sharedTally;
  window.emplace(sharedTally);
  const directional::geometry::SourceChartTransitionGraph shared(*inputs.F, *inputs.authority,
                                                                  kNoHardFeatureEdges);
  std::size_t answered = 0U;
  for (const auto &lineage : lineages) {
    for (const auto &chart : lineage.sourceCharts) {
      const auto row = shared.source_face_row(chart);
      if (row.has_value() && shared.chart(static_cast<int>(row->index())) == chart) ++answered;
    }
  }
  window.reset();
  EXPECT_GT(answered, 0U);
  EXPECT_EQ(1U, sharedTally.boundBuilds);
  EXPECT_EQ(192U, sharedTally.faceRows);
  EXPECT_EQ(288U, sharedTally.distinctEdges);
}

namespace {

std::vector<PureQuadVertexLineage> sphere_chain_vertex_chart_set_lineages() {
  const auto &inputs = sphere_chain_chart_set_inputs();
  std::vector<PureQuadVertexLineage> lineages;
  if (inputs.complex == nullptr) return lineages;
  const directional::geometry::SourceChartTransitionGraph charts(*inputs.F, *inputs.authority,
                                                                  kNoHardFeatureEdges);
  for (std::size_t row = 0U; row < inputs.complex->vertices.size(); ++row) {
    auto lineage = chain_vertex_chart_set_lineage(inputs.complex->vertices[row], row, *inputs.F,
                                                  *inputs.authority, charts);
    if (!lineage.has_value()) return {};
    lineages.push_back(std::move(*lineage));
  }
  return lineages;
}

} // namespace

// The owner check given one caller graph that borrows the sphere's source
// faces, authority and the owner's own empty hard-feature set returns, for
// every one of the 5976 chain vertices, exactly the identity of the per-call
// check, and binds that one graph in place of 5976: 1 build, 192 face rows
// and 288 edges. Fails if any identity differs, a vertex is refused, or the
// borrowed graph is not used.
TEST(RegionQuadMeshChain, SphereChainOwnerCheckWithASharedChartGraphMatchesThePerCallCheck) {
  namespace pqd = directional::geometry::pure_quad_detail;
  const auto &inputs = sphere_chain_chart_set_inputs();
  ASSERT_NE(nullptr, inputs.complex);
  const auto lineages = sphere_chain_vertex_chart_set_lineages();
  ASSERT_EQ(5976U, lineages.size());
  std::vector<directional::geometry::PureQuadStitchIdentity> perCall;
  for (const auto &lineage : lineages) {
    perCall.push_back(pqd::canonical_authoritative_identity(lineage, *inputs.F,
                                                            *inputs.authority, nullptr));
  }
  directional::geometry::SourceChartTransitionBuildTally tally;
  std::optional<directional::geometry::ScopedSourceChartTransitionBuildTally> window(
      std::in_place, tally);
  const directional::geometry::SourceChartTransitionGraph shared(
      *inputs.F, *inputs.authority, directional::geometry::empty_hard_feature_edges());
  std::size_t accepted = 0U;
  std::size_t equal = 0U;
  for (std::size_t row = 0U; row < lineages.size(); ++row) {
    const auto identity = pqd::canonical_authoritative_identity(
        lineages[row], *inputs.F, *inputs.authority, nullptr, &shared);
    if (identity.valid()) ++accepted;
    if (identity == perCall[row]) ++equal;
  }
  window.reset();
  EXPECT_EQ(5976U, accepted);
  EXPECT_EQ(5976U, equal);
  EXPECT_EQ(1U, tally.boundBuilds);
  EXPECT_EQ(192U, tally.faceRows);
  EXPECT_EQ(288U, tally.distinctEdges);
}

// Control: with the shared borrowed graph, chain vertex 0's chart set is
// accepted, and the same set plus the canonical chart of the first source
// face that does not contain its support is refused, as by the per-call
// check. Fails if the shared graph lets the owner accept a nonincident chart.
TEST(RegionQuadMeshChain, SphereChainSharedChartGraphOwnerCheckRefusesANonIncidentChart) {
  namespace pqd = directional::geometry::pure_quad_detail;
  const auto &inputs = sphere_chain_chart_set_inputs();
  ASSERT_NE(nullptr, inputs.complex);
  const auto lineages = sphere_chain_vertex_chart_set_lineages();
  ASSERT_FALSE(lineages.empty());
  const directional::geometry::SourceChartTransitionGraph shared(
      *inputs.F, *inputs.authority, directional::geometry::empty_hard_feature_edges());
  ASSERT_TRUE(shared.available());
  auto lineage = lineages[0];
  ASSERT_TRUE(pqd::canonical_authoritative_identity(lineage, *inputs.F, *inputs.authority,
                                                    nullptr, &shared)
                  .valid());
  int outside = 0;
  while (outside < inputs.F->rows() &&
         source_face_contains_support(*lineage.sourceSupport, outside, *inputs.F)) {
    ++outside;
  }
  ASSERT_LT(outside, inputs.F->rows());
  ASSERT_TRUE(add_canonical_face_chart(lineage, outside, *inputs.authority, shared));
  EXPECT_FALSE(pqd::canonical_authoritative_identity(lineage, *inputs.F, *inputs.authority,
                                                     nullptr, &shared)
                   .valid());
  EXPECT_FALSE(
      pqd::canonical_authoritative_identity(lineage, *inputs.F, *inputs.authority, nullptr)
          .valid());
}

// Control: a caller graph bound to a different hard-feature set object (an
// equal empty set at another address) does not borrow the owner's inputs, so
// it is ignored: every one of the 5976 identities equals the per-call one and
// the check still builds its own graph per vertex, 1 + 5976 = 5977 builds
// with the ignored graph's own. Fails if the wrong-binding graph is used.
TEST(RegionQuadMeshChain, SphereChainOwnerCheckIgnoresAWrongBindingChartGraph) {
  namespace pqd = directional::geometry::pure_quad_detail;
  const auto &inputs = sphere_chain_chart_set_inputs();
  ASSERT_NE(nullptr, inputs.complex);
  const auto lineages = sphere_chain_vertex_chart_set_lineages();
  ASSERT_EQ(5976U, lineages.size());
  ASSERT_NE(&kNoHardFeatureEdges, &directional::geometry::empty_hard_feature_edges());
  directional::geometry::SourceChartTransitionBuildTally tally;
  std::optional<directional::geometry::ScopedSourceChartTransitionBuildTally> window(
      std::in_place, tally);
  const directional::geometry::SourceChartTransitionGraph wrongBinding(
      *inputs.F, *inputs.authority, kNoHardFeatureEdges);
  std::size_t equal = 0U;
  for (const auto &lineage : lineages) {
    const auto identity = pqd::canonical_authoritative_identity(
        lineage, *inputs.F, *inputs.authority, nullptr, &wrongBinding);
    window.reset();
    const auto perCall =
        pqd::canonical_authoritative_identity(lineage, *inputs.F, *inputs.authority, nullptr);
    window.emplace(tally);
    if (identity.valid() && identity == perCall) ++equal;
  }
  window.reset();
  EXPECT_EQ(5976U, equal);
  EXPECT_EQ(5977U, tally.boundBuilds);
  EXPECT_EQ(5977U * 192U, tally.faceRows);
  EXPECT_EQ(5977U * 288U, tally.distinctEdges);
}

namespace {

namespace chart_resolution = directional::validation::source_authoritative_detail;

bool same_chart_resolution(const chart_resolution::SourceChartCompatibility &first,
                           const chart_resolution::SourceChartCompatibility &second) {
  return first.chartComponent == second.chartComponent &&
         first.semanticSide == second.semanticSide && first.chartFaces == second.chartFaces &&
         first.pointFaces == second.pointFaces;
}

// The sphere chain mesh's validation inputs and the label support the final
// source validator builds from them.
struct SphereChainChartResolutionInputs {
  SphereChainFinalValidationInputs validation;
  std::optional<chart_resolution::SourcePointLabelSupport> labels;
};

std::string build_sphere_chain_chart_resolution_inputs(SphereChainChartResolutionInputs &inputs) {
  const std::string premise = build_sphere_chain_final_validation_inputs(inputs.validation);
  if (!premise.empty()) return premise;
  const auto &run = prescribed_sphere_run();
  inputs.labels.emplace(&run.mesh.F,
                        &*run.result.surfaceCellContext.productSnapshots.sourceTopologyRegions,
                        &inputs.validation.constraints.sourceHardFeatureEdges);
  if (!inputs.labels->available()) return "premise failed: the label support is available";
  return {};
}

// Quad `face`'s corner points, and their records in `records`.
std::pair<std::vector<const directional::geometry::SurfacePoint *>,
          std::vector<const directional::validation::SourceVertexChartAuthority *>>
quad_chart_arguments(
    const SphereChainChartResolutionInputs &inputs, const int face,
    const std::vector<directional::validation::SourceVertexChartAuthority> &records) {
  std::pair<std::vector<const directional::geometry::SurfacePoint *>,
            std::vector<const directional::validation::SourceVertexChartAuthority *>>
      arguments;
  for (int corner = 0; corner < 4; ++corner) {
    const auto vertex = static_cast<std::size_t>(inputs.validation.quads(face, corner));
    arguments.first.push_back(&inputs.validation.mesh.vertexProvenance[vertex]);
    arguments.second.push_back(&records[vertex]);
  }
  return arguments;
}

} // namespace

// A prepared authority pass resolves each of the 5974 sphere chain quads to
// exactly the per-call result (component, semantic side, chart faces and
// point faces). Preparing once visits the 5976 vertex records once; the 5974
// prepared calls visit none, against 5974 * 5976 = 35700624 for the per-call
// pass. Fails on any result difference or other count.
TEST(RegionQuadMeshChain, SphereChainPreparedChartAuthorityResolvesEveryQuadAsThePerCallPass) {
  SphereChainChartResolutionInputs inputs;
  const std::string premise = build_sphere_chain_chart_resolution_inputs(inputs);
  ASSERT_TRUE(premise.empty()) << premise;
  const auto &provenance = inputs.validation.mesh.vertexProvenance;
  const auto &records = inputs.validation.constraints.vertexChartAuthority;
  ASSERT_EQ(5974, inputs.validation.quads.rows());
  ASSERT_EQ(5976U, records.size());
  chart_resolution::ChartAuthorityResolutionTally perCallTally;
  std::optional<chart_resolution::ScopedChartAuthorityResolutionTally> window(std::in_place,
                                                                              perCallTally);
  std::vector<chart_resolution::SourceChartCompatibility> perCall;
  for (int face = 0; face < inputs.validation.quads.rows(); ++face) {
    const auto arguments = quad_chart_arguments(inputs, face, records);
    perCall.push_back(inputs.labels->resolve_compatible_chart(arguments.first, arguments.second,
                                                              &provenance, &records));
  }
  window.reset();
  EXPECT_EQ(35700624U, perCallTally.authorityRecords);

  chart_resolution::ChartAuthorityResolutionTally preparedTally;
  window.emplace(preparedTally);
  const auto prepared = inputs.labels->prepare_chart_authority(&provenance, &records);
  ASSERT_TRUE(prepared.accepted);
  std::size_t equal = 0U;
  std::size_t resolved = 0U;
  for (int face = 0; face < inputs.validation.quads.rows(); ++face) {
    const auto arguments = quad_chart_arguments(inputs, face, records);
    const auto result =
        inputs.labels->resolve_compatible_chart(arguments.first, arguments.second, prepared);
    if (same_chart_resolution(result, perCall[static_cast<std::size_t>(face)])) ++equal;
    if (result.valid()) ++resolved;
  }
  window.reset();
  EXPECT_EQ(1U, preparedTally.authorityPasses);
  EXPECT_EQ(5976U, preparedTally.authorityRecords);
  EXPECT_EQ(5974U, equal);
  EXPECT_EQ(5974U, resolved);
}

// Refusal controls on quad 0: each altered authority set or call is refused
// (the unaltered call resolves), and the prepared pass refuses it exactly as
// the per-call pass does. Set-wide refusals (an unretained record, a
// duplicated chart, an unsatisfiable hard-rail relation, a set one record
// short) refuse in preparation; a record outside the set refuses per call
// with an accepted preparation.
TEST(RegionQuadMeshChain, SphereChainPreparedChartAuthorityRefusesAsThePerCallPass) {
  SphereChainChartResolutionInputs inputs;
  const std::string premise = build_sphere_chain_chart_resolution_inputs(inputs);
  ASSERT_TRUE(premise.empty()) << premise;
  const auto &provenance = inputs.validation.mesh.vertexProvenance;
  const auto &records = inputs.validation.constraints.vertexChartAuthority;
  ASSERT_EQ(5976U, records.size());
  const std::size_t last = records.size() - 1U;
  int face = 0;
  while (face < inputs.validation.quads.rows() &&
         (inputs.validation.quads.row(face).array() == static_cast<int>(last)).any()) {
    ++face;
  }
  ASSERT_LT(face, inputs.validation.quads.rows());
  {
    const auto arguments = quad_chart_arguments(inputs, face, records);
    ASSERT_TRUE(inputs.labels
                    ->resolve_compatible_chart(arguments.first, arguments.second, &provenance,
                                               &records)
                    .valid());
  }

  const auto expect_same_refusal = [&](const char *control,
                                       const std::vector<directional::validation::
                                                             SourceVertexChartAuthority> &set,
                                       const bool refusedInPreparation) {
    const auto arguments = quad_chart_arguments(inputs, face, set);
    const auto perCall = inputs.labels->resolve_compatible_chart(arguments.first,
                                                                 arguments.second, &provenance,
                                                                 &set);
    const auto prepared = inputs.labels->prepare_chart_authority(&provenance, &set);
    const auto result =
        inputs.labels->resolve_compatible_chart(arguments.first, arguments.second, prepared);
    EXPECT_FALSE(perCall.valid()) << control << ": the control is not refused";
    EXPECT_FALSE(result.valid()) << control;
    EXPECT_TRUE(same_chart_resolution(result, perCall)) << control;
    EXPECT_EQ(refusedInPreparation, !prepared.accepted) << control;
  };

  auto unretained = records;
  unretained[last].retained = false;
  expect_same_refusal("unretained record", unretained, true);

  auto duplicated = records;
  ASSERT_FALSE(duplicated[last].sourceCharts.empty());
  duplicated[last].sourceCharts.push_back(duplicated[last].sourceCharts.back());
  expect_same_refusal("duplicated chart", duplicated, true);

  auto related = records;
  ASSERT_TRUE(related[last].hardRailEquivalences.empty());
  related[last].hardRailEquivalences.emplace_back();
  expect_same_refusal("unsatisfiable hard-rail relation", related, true);

  auto shortSet = records;
  shortSet.pop_back();
  expect_same_refusal("set one record short", shortSet, true);

  // A record that is not in the set: preparation accepts, the call refuses.
  const auto outsider = records[static_cast<std::size_t>(inputs.validation.quads(face, 0))];
  auto arguments = quad_chart_arguments(inputs, face, records);
  arguments.second[0] = &outsider;
  const auto perCall = inputs.labels->resolve_compatible_chart(arguments.first, arguments.second,
                                                               &provenance, &records);
  const auto prepared = inputs.labels->prepare_chart_authority(&provenance, &records);
  ASSERT_TRUE(prepared.accepted);
  const auto result =
      inputs.labels->resolve_compatible_chart(arguments.first, arguments.second, prepared);
  EXPECT_FALSE(perCall.valid());
  EXPECT_FALSE(result.valid());
  EXPECT_TRUE(same_chart_resolution(result, perCall));
}

// The chart authority tallies count only inside a scope on the opting-in
// thread. Before the scope no record is active. Inside it, one source-bound
// chart graph build charges 1 build, the sphere's 192 face rows and its 288
// distinct edges, and one per-call chart resolution of a chain quad charges 1
// authority pass and the 5976 vertex records. A sibling thread joined inside
// the scope sees no active record, repeats both operations with equal results
// and charges nothing. After the scope the previous (null) records are back,
// and the same operations give equal results without charging the record.
TEST(RegionQuadMeshChain, ChartAuthorityTalliesAreInactiveOutsideScopedOptIn) {
  namespace g = directional::geometry;
  SphereChainChartResolutionInputs inputs;
  const std::string premise = build_sphere_chain_chart_resolution_inputs(inputs);
  ASSERT_TRUE(premise.empty()) << premise;
  const auto &run = prescribed_sphere_run();
  const auto &authority = *run.result.surfaceCellContext.productSnapshots.sourceTopologyRegions;
  const auto &hardEdges = inputs.validation.constraints.sourceHardFeatureEdges;
  const auto &provenance = inputs.validation.mesh.vertexProvenance;
  const auto &records = inputs.validation.constraints.vertexChartAuthority;
  ASSERT_EQ(192, run.mesh.F.rows());
  ASSERT_EQ(5976U, records.size());
  const auto arguments = quad_chart_arguments(inputs, 0, records);

  struct Observation {
    std::vector<std::optional<g::SourceProjectionChart>> charts;
    chart_resolution::SourceChartCompatibility resolution;
    bool available = false;
  };
  const auto observe = [&] {
    Observation observation;
    const g::SourceChartTransitionGraph graph(run.mesh.F, authority, hardEdges);
    observation.available = graph.available();
    for (int face = 0; face < run.mesh.F.rows(); ++face) {
      observation.charts.push_back(graph.chart(face));
    }
    observation.resolution = inputs.labels->resolve_compatible_chart(
        arguments.first, arguments.second, &provenance, &records);
    return observation;
  };
  const auto same = [](const Observation &first, const Observation &second) {
    return first.available == second.available && first.charts == second.charts &&
           same_chart_resolution(first.resolution, second.resolution);
  };

  ASSERT_EQ(nullptr, g::active_source_chart_transition_build_tally());
  ASSERT_EQ(nullptr, chart_resolution::active_chart_authority_resolution_tally());
  g::SourceChartTransitionBuildTally builds;
  chart_resolution::ChartAuthorityResolutionTally passes;
  Observation scoped;
  bool siblingSawNoRecord = false;
  Observation sibling;
  {
    const g::ScopedSourceChartTransitionBuildTally buildScope(builds);
    const chart_resolution::ScopedChartAuthorityResolutionTally passScope(passes);
    EXPECT_EQ(&builds, g::active_source_chart_transition_build_tally());
    EXPECT_EQ(&passes, chart_resolution::active_chart_authority_resolution_tally());
    scoped = observe();
    EXPECT_EQ(1U, builds.boundBuilds);
    EXPECT_EQ(192U, builds.faceRows);
    EXPECT_EQ(288U, builds.distinctEdges);
    EXPECT_EQ(1U, passes.authorityPasses);
    EXPECT_EQ(5976U, passes.authorityRecords);
    std::thread worker([&] {
      siblingSawNoRecord = g::active_source_chart_transition_build_tally() == nullptr &&
                           chart_resolution::active_chart_authority_resolution_tally() == nullptr;
      sibling = observe();
    });
    worker.join();
    EXPECT_EQ(1U, builds.boundBuilds);
    EXPECT_EQ(192U, builds.faceRows);
    EXPECT_EQ(288U, builds.distinctEdges);
    EXPECT_EQ(1U, passes.authorityPasses);
    EXPECT_EQ(5976U, passes.authorityRecords);
  }
  ASSERT_TRUE(scoped.available);
  ASSERT_TRUE(scoped.resolution.valid());
  EXPECT_TRUE(siblingSawNoRecord);
  EXPECT_TRUE(same(scoped, sibling));

  EXPECT_EQ(nullptr, g::active_source_chart_transition_build_tally());
  EXPECT_EQ(nullptr, chart_resolution::active_chart_authority_resolution_tally());
  const Observation after = observe();
  EXPECT_TRUE(same(scoped, after));
  EXPECT_EQ(1U, builds.boundBuilds);
  EXPECT_EQ(192U, builds.faceRows);
  EXPECT_EQ(288U, builds.distinctEdges);
  EXPECT_EQ(1U, passes.authorityPasses);
  EXPECT_EQ(5976U, passes.authorityRecords);
}

// One final source validator call on the sphere chain mesh, with the options
// of SphereChainMeshPassesTheFinalSourceAuthorityValidator, prepares the
// vertex chart authority once: the scoped tally records exactly 1 authority
// pass and the 5976 vertex records, whatever the number of face and edge
// checks that use it, and the call is accepted with the same substantive
// results. Fails if the validator takes the authority-off path (0 passes),
// repeats the pass, or visits another number of records.
TEST(RegionQuadMeshChain, SphereChainValidatorPreparesAuthorityOnceWithScopedTally) {
  SphereChainFinalValidationInputs inputs;
  const std::string premise = build_sphere_chain_final_validation_inputs(inputs);
  ASSERT_TRUE(premise.empty()) << premise;
  ASSERT_EQ(5974, inputs.quads.rows());
  ASSERT_EQ(5976, inputs.mesh.vertexPositions.rows());
  ASSERT_EQ(5976U, inputs.mesh.vertexProvenance.size());
  ASSERT_EQ(5976U, inputs.constraints.vertexChartAuthority.size());
  const auto options = sphere_chain_final_validation_options(inputs);
  ASSERT_EQ(&inputs.constraints.vertexChartAuthority, options.vertexChartAuthority);
  ASSERT_EQ(&inputs.mesh.vertexProvenance, options.vertexProvenance);

  namespace sad = directional::validation::source_authoritative_detail;
  sad::ChartAuthorityResolutionTally tally;
  std::optional<sad::ScopedChartAuthorityResolutionTally> window(std::in_place, tally);
  const auto result = directional::validation::validate_source_authoritative_surface_mesh(
      inputs.mesh.vertexPositions, inputs.quads, options);
  window.reset();

  ASSERT_TRUE(result.sourceAuthorityUsed) << validation_issue_names(result);
  ASSERT_EQ(0, result.sourceTopology.boundaryLoopCount)
      << "premise failed: the source sphere is closed";
  EXPECT_TRUE(result.strictValidationUsed);
  EXPECT_TRUE(result.provenanceValidationUsed);
  EXPECT_TRUE(result.featureRailAuthorityUsed);
  EXPECT_EQ(static_cast<int>(inputs.quads.rows()), result.outputTopology.faces);
  EXPECT_TRUE(result.accepted) << validation_issue_names(result);
  EXPECT_TRUE(result.issues.empty()) << validation_issue_names(result);
  EXPECT_TRUE(result.provenanceCoverageComplete);
  EXPECT_TRUE(result.localSheetCompatibilityPassed);
  EXPECT_TRUE(result.orderedBoundaryCyclesPassed);
  EXPECT_TRUE(result.featureRailsPassed);
  EXPECT_EQ(1U, tally.authorityPasses);
  EXPECT_EQ(5976U, tally.authorityRecords);
}

namespace {

directional::geometry::PureQuadMesh face_lineage_digest_mesh() {
  namespace g = directional::geometry;
  g::PureQuadMesh mesh;
  mesh.sourcePatch = 2;
  mesh.vertices = {0, 1, 2, 3};
  mesh.boundaryVertices = {0, 1, 2, 3};
  mesh.backend = g::PureQuadCompletionBackend::Pattern;
  mesh.usesCenterFan = true;
  mesh.quadLineage = {
      {0, 2, g::PureQuadCompletionBackend::Pattern, 0, 1, false, 11U, 12U},
      {1, 2, g::PureQuadCompletionBackend::SourceGridRecovery, 4, 0, true, 0U,
       0xfedcba9876543210ULL},
      {2, 2, g::PureQuadCompletionBackend::ClosedForm, 7, 3, false, 5U, 6U}};
  return mesh;
}

} // namespace

TEST(AssembledQuadMeshProvenance, CompletionDigestOfFaceLineageWithoutRegionIsUnchanged) {
  // The reference mixes each face lineage record as exactly its eight fields,
  // the record stream hash_completion used before faces could carry a region.
  namespace p = directional::pipeline;
  const auto mesh = face_lineage_digest_mesh();
  ASSERT_TRUE(mesh.vertexPositions.size() == 0 && mesh.quads.empty() &&
              mesh.vertexProvenance.empty() && mesh.vertexLineage.empty() &&
              mesh.boundaryNodeIdentities.empty());
  std::uint64_t reference = p::structural_hash_seed("completion");
  p::hash_combine_i64(reference, mesh.sourcePatch);
  p::hash_combine_u64(reference, mesh.domainIdentity.hash());
  p::hash_combine_i64(reference, mesh.domainIdentity.boundaryNodeCount);
  p::hash_combine_i64(reference, mesh.domainIdentity.boundaryHalfedgeCount);
  p::hash_combine_i64(reference, mesh.domainIdentity.sourceSupportCount);
  p::hash_vector(reference, mesh.vertices);
  p::hash_combine_u64(reference, 0U);
  p::hash_matrix(reference, mesh.vertexPositions);
  p::hash_combine_u64(reference, 0U);
  p::hash_combine_u64(reference, 0U);
  p::hash_combine_u64(reference, mesh.quadLineage.size());
  for (const auto &lineage : mesh.quadLineage) {
    p::hash_combine_i64(reference, lineage.outputQuad);
    p::hash_combine_i64(reference, lineage.sourcePatch);
    p::hash_combine_i64(reference, static_cast<int>(lineage.operation));
    p::hash_combine_i64(reference, lineage.operationLocalQuad);
    p::hash_combine_i64(reference, lineage.completionVariant);
    p::hash_combine_i64(reference, lineage.boundaryOnly ? 1 : 0);
    p::hash_combine_u64(reference, lineage.canonicalStitchCycleHash);
    p::hash_combine_u64(reference, lineage.canonicalAuthoritativeCycleHash);
  }
  p::hash_vector(reference, mesh.boundaryVertices);
  p::hash_combine_i64(reference, static_cast<int>(mesh.backend));
  p::hash_combine_i64(reference, mesh.usesCenterFan ? 1 : 0);
  EXPECT_EQ(reference, p::hash_completion(mesh));
}

TEST(AssembledQuadMeshProvenance, CompletionDigestSeparatesFaceLineageRegions) {
  namespace g = directional::geometry;
  const auto unset = face_lineage_digest_mesh();
  ASSERT_EQ(-1, g::PureQuadFaceLineage{}.region);
  auto first = unset;
  first.quadLineage[1].region = 0;
  auto second = unset;
  second.quadLineage[1].region = 1;
  const std::uint64_t unsetHash = directional::pipeline::hash_completion(unset);
  const std::uint64_t firstHash = directional::pipeline::hash_completion(first);
  EXPECT_NE(unsetHash, firstHash);
  EXPECT_NE(firstHash, directional::pipeline::hash_completion(second));
}

TEST(AssembledQuadMeshProvenance, CertifiedRegionAssemblyBackendIsAppendedWithItsName) {
  using Backend = directional::geometry::PureQuadCompletionBackend;
  const std::vector<std::pair<Backend, std::string>> expected = {
      {Backend::ClosedForm, "closed-form"},
      {Backend::TransitionTemplate, "transition-template"},
      {Backend::Pattern, "pattern"},
      {Backend::BoundedCombinatorial, "bounded-combinatorial"},
      {Backend::PoleTemplate, "pole-template"},
      {Backend::SourceGridRecovery, "source-grid-recovery"},
      {Backend::CertifiedRegionAssembly, "certified-region-assembly"}};
  for (std::size_t value = 0; value < expected.size(); ++value) {
    EXPECT_EQ(static_cast<int>(value), static_cast<int>(expected[value].first));
    EXPECT_EQ(expected[value].second,
              directional::geometry::pure_quad_completion_backend_name(
                  expected[value].first));
  }
}

namespace {

// One quad lineage record per row of a four-quad mesh: region 0's quads 0 and
// 1, region 1's quad 0 and a Pattern quad without a region.
std::vector<directional::geometry::PureQuadFaceLineage> region_quad_lineage() {
  namespace g = directional::geometry;
  using Backend = g::PureQuadCompletionBackend;
  std::vector<g::PureQuadFaceLineage> records = {
      {0, 0, Backend::CertifiedRegionAssembly, 0},
      {1, 0, Backend::CertifiedRegionAssembly, 1},
      {2, 0, Backend::CertifiedRegionAssembly, 0},
      {3, 0, Backend::Pattern, 0}};
  records[0].region = 0;
  records[1].region = 0;
  records[2].region = 1;
  return records;
}

// Both completed-output lineage gates on a four-quad mesh with `records` and
// no vertices, whose output is not paired source-triangle boundaries.
std::array<directional::geometry::PureQuadOutputLineageValidation, 2>
region_quad_lineage_gates(
    const std::vector<directional::geometry::PureQuadFaceLineage> &records) {
  namespace g = directional::geometry;
  g::PureQuadMesh mesh;
  mesh.sourcePatch = 0;
  mesh.quads = {{0, 1, 2, 3}, {1, 4, 5, 2}, {4, 6, 7, 5}, {6, 8, 9, 7}};
  mesh.quadLineage = records;
  const Eigen::MatrixXi sourceFaces;
  return {g::validate_completed_output_lineage(
              mesh.vertexLineage, 0, mesh.quadLineage,
              static_cast<Eigen::Index>(mesh.quads.size()), mesh, sourceFaces),
          g::validate_pure_quad_output_lineage(mesh, sourceFaces, true)};
}

void expect_region_quad_lineage_rejected(
    const std::vector<directional::geometry::PureQuadFaceLineage> &records,
    const std::string &failure) {
  for (const auto &validation : region_quad_lineage_gates(records)) {
    EXPECT_TRUE(validation.allVerticesMapped);
    EXPECT_TRUE(validation.allQuadsMapped);
    EXPECT_FALSE(validation.solelyPairedSourceTriangleBoundaries);
    EXPECT_FALSE(validation.valid);
    EXPECT_EQ(failure, validation.failure);
  }
}

} // namespace

TEST(AssembledQuadMeshProvenance, LineageGatesAcceptRowAlignedRegionQuadRecords) {
  for (const auto &validation : region_quad_lineage_gates(region_quad_lineage())) {
    EXPECT_TRUE(validation.allVerticesMapped);
    EXPECT_TRUE(validation.allQuadsMapped);
    EXPECT_FALSE(validation.solelyPairedSourceTriangleBoundaries);
    EXPECT_TRUE(validation.valid);
    EXPECT_TRUE(validation.failure.empty()) << validation.failure;
  }
}

TEST(AssembledQuadMeshProvenance, LineageGatesRejectAPermutedOutputQuad) {
  auto records = region_quad_lineage();
  std::swap(records[0].outputQuad, records[1].outputQuad);
  expect_region_quad_lineage_rejected(records, "OutputQuadLineageRowMismatch");
  // The record-level checks follow the quad count check.
  records.pop_back();
  for (const auto &validation : region_quad_lineage_gates(records)) {
    EXPECT_FALSE(validation.allQuadsMapped);
    EXPECT_EQ("MissingOutputQuadLineage", validation.failure);
  }
}

TEST(AssembledQuadMeshProvenance, LineageGatesRejectADuplicateRegionQuad) {
  auto records = region_quad_lineage();
  records[2].region = 0;
  expect_region_quad_lineage_rejected(records, "DuplicateCertifiedRegionQuadLineage");
}

TEST(AssembledQuadMeshProvenance, LineageGatesRejectRegionAssemblyWithoutARegion) {
  auto records = region_quad_lineage();
  records[1].region = -1;
  expect_region_quad_lineage_rejected(records, "QuadLineageRegionBackendMismatch");
}

TEST(AssembledQuadMeshProvenance, LineageGatesRejectARegionOnAnotherBackend) {
  auto records = region_quad_lineage();
  records[3].region = 2;
  expect_region_quad_lineage_rejected(records, "QuadLineageRegionBackendMismatch");
}

namespace {

// Two regions over a 4 x 2 grid of source vertices, as the chain hands them
// to the quad lineage writer: region 0 holds the quads (0 1 5 4) and
// (1 2 6 5), region 1 the quad (2 3 7 6), so vertices 2 and 6 carry an origin
// in each region and the mesh rows are region 0's two quads, then region 1's.
std::optional<VertexQuads> two_region_strip() {
  return vertex_quads({{0.0, 0.0, 0.0},
                       {1.0, 0.0, 0.0},
                       {2.0, 0.0, 0.0},
                       {3.0, 0.0, 0.0},
                       {0.0, 1.0, 0.0},
                       {1.0, 1.0, 0.0},
                       {2.0, 1.0, 0.0},
                       {3.0, 1.0, 0.0}},
                      {{{0U, 1U, 5U, 4U}, {1U, 2U, 6U, 5U}}, {{2U, 3U, 7U, 6U}}});
}

directional::geometry::AssembledMeshQuadLineageResult quad_lineage_of(
    const SeparationInput &input) {
  return directional::geometry::assembled_mesh_quad_lineage(input.mesh, input.complex,
                                                            input.supports);
}

// `result` is the writer's refusal with `reason`, `region` and `quad`.
void expect_quad_lineage_refused(
    const directional::geometry::AssembledMeshQuadLineageResult &result,
    const directional::geometry::AssembledMeshQuadLineageFailureReason reason,
    const std::optional<directional::authority::NetworkRegionId> region,
    const std::optional<std::size_t> quad) {
  const auto *failure =
      std::get_if<directional::geometry::AssembledMeshQuadLineageFailure>(&result);
  ASSERT_NE(nullptr, failure) << "the writer returned a mesh";
  EXPECT_EQ(reason, failure->reason);
  EXPECT_EQ(region, failure->region);
  EXPECT_EQ(quad, failure->quad);
}

} // namespace

// Every mesh row gets the record of its region-local quad, written as literals
// here, not from support offsets: rows 0 and 1 are region 0's quads 0 and 1,
// row 2 is region 1's quad 0. Each record has its row, source patch 0,
// CertifiedRegionAssembly, variant 0, not boundary-only and zero cycle hashes;
// the mesh gets source patch 0 and that backend and keeps its vertices,
// positions, quads and (empty) vertex lineage. Fails if a record names another
// row, region or local quad, if a field differs, or if the mesh changes
// otherwise.
TEST(AssembledMeshQuadLineage, WritesEachRowItsRegionLocalQuad) {
  namespace g = directional::geometry;
  const auto strip = two_region_strip();
  ASSERT_TRUE(strip.has_value());
  const SeparationInput &input = strip->input;
  const auto written = quad_lineage_of(input);
  const auto *mesh = std::get_if<g::PureQuadMesh>(&written);
  ASSERT_NE(nullptr, mesh) << g::assembled_mesh_quad_lineage_failure_reason_name(
      std::get<g::AssembledMeshQuadLineageFailure>(written).reason);
  const std::array<std::pair<int, int>, 3> expected{{{0, 0}, {0, 1}, {1, 0}}};
  ASSERT_EQ(expected.size(), mesh->quadLineage.size());
  for (std::size_t row = 0U; row < expected.size(); ++row) {
    const g::PureQuadFaceLineage &record = mesh->quadLineage[row];
    EXPECT_EQ(static_cast<int>(row), record.outputQuad) << row;
    EXPECT_EQ(0, record.sourcePatch) << row;
    EXPECT_EQ(g::PureQuadCompletionBackend::CertifiedRegionAssembly, record.operation) << row;
    EXPECT_EQ(expected[row].first, record.region) << row;
    EXPECT_EQ(expected[row].second, record.operationLocalQuad) << row;
    EXPECT_EQ(0, record.completionVariant) << row;
    EXPECT_FALSE(record.boundaryOnly) << row;
    EXPECT_EQ(0U, record.canonicalStitchCycleHash) << row;
    EXPECT_EQ(0U, record.canonicalAuthoritativeCycleHash) << row;
  }
  EXPECT_EQ(0, mesh->sourcePatch);
  EXPECT_EQ(g::PureQuadCompletionBackend::CertifiedRegionAssembly, mesh->backend);
  EXPECT_EQ(input.mesh.vertices, mesh->vertices);
  EXPECT_EQ(input.mesh.quads, mesh->quads);
  EXPECT_TRUE(input.mesh.vertexPositions == mesh->vertexPositions);
  EXPECT_TRUE(mesh->vertexLineage.empty());
  EXPECT_TRUE(input.mesh.quadLineage.empty());
}

// Supports handed in the other region order: region 1's quad is checked
// against mesh row 0, whose corners have no region 1 origin, so the writer
// refuses as QuadOriginMismatch at region 1, quad 0. Fails if records are
// assigned by position in the support list without the origin binding.
TEST(AssembledMeshQuadLineage, RefusesSupportsInAnotherRegionOrder) {
  auto strip = two_region_strip();
  ASSERT_TRUE(strip.has_value());
  SeparationInput &input = strip->input;
  std::swap(input.supports[0], input.supports[1]);
  expect_quad_lineage_refused(quad_lineage_of(input),
                              directional::geometry::AssembledMeshQuadLineageFailureReason::
                                  QuadOriginMismatch,
                              region_of(1U, 2U), 0U);
}

// Region 1's local quad rotated by one corner, (3 7 6 2), has the same
// vertices as mesh row 2 in another cyclic position: refused as
// QuadOriginMismatch at region 1, quad 0, after region 0's two quads bound,
// and only the failure is returned. Fails if corners are compared as a set or
// up to rotation, or if a partial record list is published.
TEST(AssembledMeshQuadLineage, RefusesARotatedQuadWithoutPartialRecords) {
  auto strip = two_region_strip();
  ASSERT_TRUE(strip.has_value());
  SeparationInput &input = strip->input;
  input.supports[1].disc.quads[0] = {3U, 7U, 6U, 2U};
  expect_quad_lineage_refused(quad_lineage_of(input),
                              directional::geometry::AssembledMeshQuadLineageFailureReason::
                                  QuadOriginMismatch,
                              region_of(1U, 2U), 0U);
}

// Both supports name region 0, and the complex gives vertices 3 and 7 a
// region 0 origin as well, so every quad binds and only the distinct-region
// check stops region 0's quad 0 from being recorded twice: refused as
// RegionRepeated at region 0. Fails if that check is missing (the writer would
// then record (0, 0) for rows 0 and 2).
TEST(AssembledMeshQuadLineage, RefusesARegionNamedByTwoSupports) {
  auto strip = two_region_strip();
  ASSERT_TRUE(strip.has_value());
  SeparationInput &input = strip->input;
  const auto region = region_of(0U, 2U);
  input.supports[1].region = region;
  input.complex.vertices[3].origins.push_back({region, 3U});
  input.complex.vertices[7].origins.push_back({region, 7U});
  expect_quad_lineage_refused(
      quad_lineage_of(input),
      directional::geometry::AssembledMeshQuadLineageFailureReason::RegionRepeated, region,
      std::nullopt);
}

// The second support names region 2, which no complex vertex has as an
// origin, while its local quad's corner ids are exactly the region 1 origins
// of mesh row 2: refused as QuadOriginMismatch at region 2, quad 0. Fails if
// the binding compares local corner ids without their region.
TEST(AssembledMeshQuadLineage, RefusesARegionTheComplexDoesNotName) {
  auto strip = two_region_strip();
  ASSERT_TRUE(strip.has_value());
  SeparationInput &input = strip->input;
  input.supports[1].region = region_of(2U, 3U);
  expect_quad_lineage_refused(quad_lineage_of(input),
                              directional::geometry::AssembledMeshQuadLineageFailureReason::
                                  QuadOriginMismatch,
                              region_of(2U, 3U), 0U);
}

// With region 1's quad dropped from its support, the supports hold two quads
// for a mesh of three: refused as InputMismatch with no region or quad. Fails
// if the writer records only the supports' quads and leaves a mesh row
// without a record.
TEST(AssembledMeshQuadLineage, RefusesSupportsThatDoNotHoldEveryMeshQuad) {
  auto strip = two_region_strip();
  ASSERT_TRUE(strip.has_value());
  SeparationInput &input = strip->input;
  input.supports[1].disc.quads.clear();
  expect_quad_lineage_refused(
      quad_lineage_of(input),
      directional::geometry::AssembledMeshQuadLineageFailureReason::InputMismatch, std::nullopt,
      std::nullopt);
}

// The face lineage region of a network region is its plan index, and the
// inverse returns that region; the inverse refuses -1 and an index outside the
// plan, and an index beyond int has no face lineage value. Fails if either
// direction changes the index, accepts a value outside the plan, or narrows
// an index that does not fit.
TEST(AssembledMeshQuadLineage, FaceLineageRegionIsThePlanIndexBothWays) {
  namespace g = directional::geometry;
  const auto region = region_of(3U, 8U);
  EXPECT_EQ(std::optional<int>{3}, g::face_lineage_region(region));
  EXPECT_EQ(std::optional<directional::authority::NetworkRegionId>{region},
            g::face_lineage_network_region(3, 8U));
  EXPECT_FALSE(g::face_lineage_network_region(-1, 8U).has_value());
  EXPECT_FALSE(g::face_lineage_network_region(8, 8U).has_value());
  const auto beyondInt = static_cast<std::size_t>(std::numeric_limits<int>::max()) + 1U;
  EXPECT_FALSE(g::face_lineage_region(region_of(beyondInt, beyondInt + 1U)).has_value());
}

// Every vertex lineage of the chain's product mesh carries exactly the typed
// authority of the chain's validated chart-set rule (chain_vertex_chart_set_lineage,
// the rule the owner check accepts for every chain vertex): the canonical
// charts of every source row that contains the vertex's exact support, with
// those rows' topology regions and isolation sheets, compared as sorted sets.
// The oracle reads only the complex's exact points, the source faces, the
// source authority and the chart graph, never the writer's output or its
// provenance row. A copy keyed with the oracle's placeholder stitch identity
// passes canonical_authoritative_identity, so the published authority is the
// one the owner check accepts; the lineage's own stitch and authoritative
// identities are published and valid. Fails if a vertex misses a chart,
// carries the chart of a row that does not contain its support, carries
// another region or sheet, or lacks a valid identity.
TEST(AssembledQuadMeshProvenance, SphereChainVertexLineageCarriesTheValidatedChartSets) {
  namespace g = directional::geometry;
  const auto *chain = sphere_chain_products();
  ASSERT_NE(nullptr, chain);
  const auto &run = prescribed_sphere_run();
  const auto &snapshots = run.result.surfaceCellContext.productSnapshots;
  ASSERT_TRUE(snapshots.sourceTopologyRegions.has_value());
  const auto &regions = *snapshots.sourceTopologyRegions;
  const Eigen::MatrixXi &F = run.mesh.F;
  const g::SourceChartTransitionGraph charts(F, regions, kNoHardFeatureEdges);
  ASSERT_TRUE(charts.available());
  ASSERT_EQ(5976U, chain->mesh.vertexLineage.size());
  ASSERT_EQ(chain->complex.vertices.size(), chain->mesh.vertexLineage.size());
  const auto normalized = [](auto values) {
    std::sort(values.begin(), values.end());
    values.erase(std::unique(values.begin(), values.end()), values.end());
    return values;
  };
  std::size_t matching = 0U;
  std::size_t accepted = 0U;
  for (std::size_t v = 0U; v < chain->mesh.vertexLineage.size(); ++v) {
    const auto expected =
        chain_vertex_chart_set_lineage(chain->complex.vertices[v], v, F, regions, charts);
    ASSERT_TRUE(expected.has_value()) << "vertex " << v << " has a face without a chart";
    const PureQuadVertexLineage &lineage = chain->mesh.vertexLineage[v];
    const bool matches =
        lineage.sourceCharts == normalized(expected->sourceCharts) &&
        lineage.sourceTopologyRegions == normalized(expected->sourceTopologyRegions) &&
        lineage.sourceIsolationSheets == normalized(expected->sourceIsolationSheets) &&
        lineage.stitchIdentity.valid() && lineage.authoritativeIdentity.valid();
    EXPECT_TRUE(matches) << "vertex " << v;
    if (matches) ++matching;
    PureQuadVertexLineage keyed = lineage;
    keyed.stitchIdentity = expected->stitchIdentity;
    if (g::pure_quad_detail::canonical_authoritative_identity(keyed, F, regions,
                                                              &kNoHardFeatureEdges, &charts)
            .valid()) {
      ++accepted;
    }
  }
  EXPECT_EQ(5976U, matching);
  EXPECT_EQ(5976U, accepted);
}

namespace {

// The seed of the sphere's source-face row shuffle, pinned.
constexpr std::uint32_t kSphereRowShuffleSeed = 20261208U;

// A permutation of `count` indices by Fisher-Yates on std::mt19937, whose
// output sequence the standard fixes, so every platform draws the same order.
// Entry i is the index placed at position i.
std::vector<int> seeded_shuffle(const int count, const std::uint32_t seed) {
  std::vector<int> order(static_cast<std::size_t>(count));
  std::iota(order.begin(), order.end(), 0);
  std::mt19937 engine(seed);
  for (int i = count - 1; i > 0; --i) {
    const auto j = static_cast<int>(engine() % static_cast<std::uint32_t>(i + 1));
    std::swap(order[static_cast<std::size_t>(i)], order[static_cast<std::size_t>(j)]);
  }
  return order;
}

// The prescribed sphere with its source face rows shuffled, and its region
// chain, built once per process.
struct ShuffledSphere {
  std::vector<int> originalOfRow;
  FixtureRun run;
  std::optional<directional::geometry::RegionQuadChainResult> chain;
};

const ShuffledSphere &shuffled_sphere() {
  static const ShuffledSphere sphere = [] {
    ShuffledSphere built;
    built.run = run_fixture_with_face_row_order("sphere_prescribed", [&](const int faces) {
      built.originalOfRow = seeded_shuffle(faces, kSphereRowShuffleSeed);
      return built.originalOfRow;
    });
    const auto &snapshots = built.run.result.surfaceCellContext.productSnapshots;
    if (snapshots.sourceTopologyRegions && snapshots.fieldAlignedCurveNetwork &&
        snapshots.globalTopologyPlan && snapshots.globalConformityBaseline) {
      built.chain = directional::geometry::build_region_quad_mesh(
          built.run.mesh.V, built.run.mesh.F, *snapshots.sourceTopologyRegions,
          *snapshots.fieldAlignedCurveNetwork, *snapshots.globalTopologyPlan,
          *snapshots.globalConformityBaseline);
    }
    return built;
  }();
  return sphere;
}

// Empty when `order` (entry i = the old row placed at row i) is a real
// reordering: it is nonempty, a permutation of 0..n-1, more than half its
// rows move, and row 0 moves.
std::string moving_permutation_premise(const std::vector<int> &order) {
  if (order.empty()) return "the order is empty";
  std::vector<int> sorted = order;
  std::sort(sorted.begin(), sorted.end());
  for (std::size_t i = 0U; i < sorted.size(); ++i) {
    if (sorted[i] != static_cast<int>(i)) return "the order is not a permutation";
  }
  std::size_t moved = 0U;
  for (std::size_t row = 0U; row < order.size(); ++row) {
    if (order[row] != static_cast<int>(row)) ++moved;
  }
  if (2U * moved <= order.size()) return "fewer than half the rows move";
  if (order.front() == 0) return "row 0 stays in place";
  return {};
}

// Empty when the shuffled run is a real reordering of the sphere's rows: the
// shuffle passes moving_permutation_premise and the run's row i is original
// row originalOfRow[i] over the same vertices.
std::string shuffled_rows_premise(const ShuffledSphere &shuffled) {
  const Eigen::MatrixXi &F = prescribed_sphere_run().mesh.F;
  const auto &order = shuffled.originalOfRow;
  if (order.size() != static_cast<std::size_t>(F.rows()) ||
      shuffled.run.mesh.F.rows() != F.rows() ||
      !(shuffled.run.mesh.V == prescribed_sphere_run().mesh.V)) {
    return "the shuffled run does not have the sphere's rows";
  }
  const std::string permutation = moving_permutation_premise(order);
  if (!permutation.empty()) return permutation;
  for (Eigen::Index row = 0; row < F.rows(); ++row) {
    const int original = order[static_cast<std::size_t>(row)];
    if (!(shuffled.run.mesh.F.row(row) == F.row(original))) return "row " + std::to_string(row);
  }
  return {};
}

using RegionFacesKey =
    std::pair<std::vector<directional::authority::SourceFaceTopologyKey>, std::size_t>;

// A plan region's geometric key: its sorted source-face fragments and its
// boundary length, neither of which names a row or an id.
RegionFacesKey region_faces_key(const directional::geometry::GlobalTopologyRegion &region) {
  return {region.sourceFaces, region.boundary.size()};
}

// For each region of `before`, the index of its counterpart in `after` by
// geometric key; empty unless the keys pair the two plans one to one.
std::optional<std::vector<std::size_t>> region_counterparts(
    const std::vector<directional::geometry::GlobalTopologyRegion> &before,
    const std::vector<directional::geometry::GlobalTopologyRegion> &after) {
  if (before.empty() || before.size() != after.size()) return std::nullopt;
  std::map<RegionFacesKey, std::size_t> afterByKey;
  for (std::size_t i = 0U; i < after.size(); ++i) {
    if (!afterByKey.emplace(region_faces_key(after[i]), i).second) return std::nullopt;
  }
  std::vector<std::size_t> counterparts;
  std::set<std::size_t> used;
  for (const auto &region : before) {
    const auto found = afterByKey.find(region_faces_key(region));
    if (found == afterByKey.end() || !used.insert(found->second).second) return std::nullopt;
    counterparts.push_back(found->second);
  }
  return counterparts;
}

// For each vertex of `before`, the vertex of `after` at the same exact source
// point; empty unless the points pair the two complexes one to one.
std::optional<std::vector<std::size_t>> vertex_counterparts(const AssembledQuadComplex &before,
                                                            const AssembledQuadComplex &after) {
  if (before.vertices.empty() || before.vertices.size() != after.vertices.size()) {
    return std::nullopt;
  }
  std::map<directional::authority::ExactSourcePoint, std::size_t> afterByPoint;
  for (std::size_t v = 0U; v < after.vertices.size(); ++v) {
    if (!afterByPoint.emplace(after.vertices[v].point, v).second) return std::nullopt;
  }
  std::vector<std::size_t> counterparts;
  std::set<std::size_t> used;
  for (const auto &vertex : before.vertices) {
    const auto found = afterByPoint.find(vertex.point);
    if (found == afterByPoint.end() || !used.insert(found->second).second) return std::nullopt;
    counterparts.push_back(found->second);
  }
  return counterparts;
}

// The least (region index, local vertex) origin of a chain vertex, read
// independently of the writer.
std::pair<std::size_t, std::size_t> minimum_origin(
    const directional::geometry::AssembledVertex &vertex) {
  std::pair<std::size_t, std::size_t> least{std::numeric_limits<std::size_t>::max(),
                                            std::numeric_limits<std::size_t>::max()};
  for (const auto &origin : vertex.origins) {
    least = std::min(least, std::pair{origin.region.index(), origin.localVertex});
  }
  return least;
}

// The complex with its vertex rows placed in order[new row] = old row, its
// quads renumbered to match, with the mesh assembled_quad_mesh builds for it.
std::optional<PointComplex> complex_with_vertex_rows(const AssembledQuadComplex &complex,
                                                     const std::vector<int> &order) {
  PointComplex moved;
  std::vector<std::size_t> newOfOld(complex.vertices.size());
  for (std::size_t row = 0U; row < order.size(); ++row) {
    moved.complex.vertices.push_back(complex.vertices[static_cast<std::size_t>(order[row])]);
    newOfOld[static_cast<std::size_t>(order[row])] = row;
  }
  for (const auto &quad : complex.quads) {
    moved.complex.quads.push_back(
        {newOfOld[quad[0]], newOfOld[quad[1]], newOfOld[quad[2]], newOfOld[quad[3]]});
  }
  auto mesh =
      directional::geometry::assembled_quad_mesh(moved.complex, prescribed_sphere_run().mesh.V);
  if (!mesh) return std::nullopt;
  moved.mesh = std::move(*mesh);
  return moved;
}

// The sphere chain's vertex lineage written again from `complex`.
std::optional<std::vector<PureQuadVertexLineage>> sphere_lineage_of(
    const directional::geometry::PureQuadMesh &mesh, const AssembledQuadComplex &complex) {
  const auto &run = prescribed_sphere_run();
  const auto converted = directional::geometry::assembled_mesh_source_provenance(
      mesh, complex, run.mesh.V, run.mesh.F,
      *run.result.surfaceCellContext.productSnapshots.sourceTopologyRegions);
  const auto *written = std::get_if<directional::geometry::PureQuadMesh>(&converted);
  if (written == nullptr) return std::nullopt;
  return written->vertexLineage;
}

} // namespace

// Plan layer of the row-order witnesses. With the sphere's source face rows
// shuffled (pinned seed; most rows and the lowest row move), every plan
// region pairs one to one with a region of the shuffled plan by its sorted
// source-face fragments and boundary length, and the two carry the same
// NetworkRegionId and the same boundary arcs. Fails if region or arc
// numbering depends on source-face row order.
TEST(GlobalTopologyPlanRowOrder, RegionIdsFollowTheirSourceFacesUnderARowShuffle) {
  const auto &shuffled = shuffled_sphere();
  const std::string premise = shuffled_rows_premise(shuffled);
  ASSERT_TRUE(premise.empty()) << premise;
  const auto &before = prescribed_sphere_run().result.surfaceCellContext.productSnapshots;
  const auto &after = shuffled.run.result.surfaceCellContext.productSnapshots;
  ASSERT_TRUE(before.globalTopologyPlan.has_value());
  ASSERT_TRUE(after.globalTopologyPlan.has_value());
  const auto &regions = before.globalTopologyPlan->regions();
  const auto &shuffledRegions = after.globalTopologyPlan->regions();
  ASSERT_GT(regions.size(), 0U);
  const auto counterparts = region_counterparts(regions, shuffledRegions);
  ASSERT_TRUE(counterparts.has_value()) << "regions do not pair one to one";
  for (std::size_t r = 0U; r < regions.size(); ++r) {
    const auto &other = shuffledRegions[(*counterparts)[r]];
    EXPECT_EQ(regions[r].id, other.id) << "region " << r;
    EXPECT_TRUE(regions[r].boundary == other.boundary) << "region " << r;
  }
}

// Disc layer of the row-order witnesses. Each region support of the sphere
// chain pairs one to one, through its plan region's geometric counterpart,
// with a support of the shuffled chain, and the two have the same disc and
// the same exact source point at every local vertex index. Fails if local
// vertex numbering depends on source-face row order.
TEST(RegionQuadMeshChain, DiscLocalVerticesKeepTheirSourcePointsUnderARowShuffle) {
  const auto &shuffled = shuffled_sphere();
  const std::string premise = shuffled_rows_premise(shuffled);
  ASSERT_TRUE(premise.empty()) << premise;
  const auto *chain = sphere_chain_products();
  ASSERT_NE(nullptr, chain);
  ASSERT_TRUE(shuffled.chain.has_value());
  const auto *shuffledChain = std::get_if<RegionQuadChainProducts>(&*shuffled.chain);
  ASSERT_NE(nullptr, shuffledChain);
  const auto &snapshots = prescribed_sphere_run().result.surfaceCellContext.productSnapshots;
  const auto &shuffledSnapshots = shuffled.run.result.surfaceCellContext.productSnapshots;
  ASSERT_TRUE(snapshots.globalTopologyPlan.has_value());
  ASSERT_TRUE(shuffledSnapshots.globalTopologyPlan.has_value());
  const auto &regions = snapshots.globalTopologyPlan->regions();
  const auto &shuffledRegions = shuffledSnapshots.globalTopologyPlan->regions();
  const auto counterparts = region_counterparts(regions, shuffledRegions);
  ASSERT_TRUE(counterparts.has_value()) << "regions do not pair one to one";
  ASSERT_GT(chain->supports.size(), 0U);
  ASSERT_EQ(chain->supports.size(), shuffledChain->supports.size());
  std::set<std::size_t> used;
  std::size_t localVertices = 0U;
  for (const auto &support : chain->supports) {
    const auto region = std::find_if(regions.begin(), regions.end(),
                                     [&](const auto &item) { return item.id == support.region; });
    ASSERT_NE(regions.end(), region);
    const auto counterpartId =
        shuffledRegions[(*counterparts)[static_cast<std::size_t>(region - regions.begin())]].id;
    const auto names = [&](const RegionQuadSupport &item) { return item.region == counterpartId; };
    const auto &others = shuffledChain->supports;
    ASSERT_EQ(1, std::count_if(others.begin(), others.end(), names));
    const auto other = std::find_if(others.begin(), others.end(), names);
    ASSERT_TRUE(used.insert(static_cast<std::size_t>(other - others.begin())).second);
    EXPECT_TRUE(support.disc == other->disc) << "region " << support.region.index();
    EXPECT_TRUE(support.sourcePoints == other->sourcePoints) << "region " << support.region.index();
    localVertices += support.sourcePoints.size();
  }
  EXPECT_EQ(chain->supports.size(), used.size());
  EXPECT_GT(localVertices, 0U);
}

// Identity layer of the row-order witnesses. Every sphere chain vertex pairs
// one to one with the shuffled chain's vertex at the same exact source point,
// and the two have equal, valid stitch and authoritative identities. Fails if
// a chain identity depends on source-face row order.
TEST(AssembledQuadMeshProvenance, ChainVertexIdentitiesSurviveASourceFaceRowShuffle) {
  const auto &shuffled = shuffled_sphere();
  const std::string premise = shuffled_rows_premise(shuffled);
  ASSERT_TRUE(premise.empty()) << premise;
  const auto *chain = sphere_chain_products();
  ASSERT_NE(nullptr, chain);
  ASSERT_TRUE(shuffled.chain.has_value());
  const auto *shuffledChain = std::get_if<RegionQuadChainProducts>(&*shuffled.chain);
  ASSERT_NE(nullptr, shuffledChain);
  ASSERT_EQ(5976U, chain->complex.vertices.size());
  const auto counterparts = vertex_counterparts(chain->complex, shuffledChain->complex);
  ASSERT_TRUE(counterparts.has_value()) << "vertices do not pair one to one";
  ASSERT_EQ(chain->mesh.vertexLineage.size(), shuffledChain->mesh.vertexLineage.size());
  std::size_t equal = 0U;
  for (std::size_t v = 0U; v < chain->mesh.vertexLineage.size(); ++v) {
    const auto &lineage = chain->mesh.vertexLineage[v];
    const auto &other = shuffledChain->mesh.vertexLineage[(*counterparts)[v]];
    const bool same = lineage.stitchIdentity.valid() && lineage.authoritativeIdentity.valid() &&
                      lineage.stitchIdentity == other.stitchIdentity &&
                      lineage.authoritativeIdentity == other.authoritativeIdentity;
    EXPECT_TRUE(same) << "vertex " << v;
    if (same) ++equal;
  }
  EXPECT_EQ(5976U, equal);
}

// Every one of the 5976 sphere chain vertices has a valid stitch identity
// equal to the test-local minimum-origin reference: kind
// ArrangementBoundaryNode exactly when it has more than one origin, values
// {region index, local vertex} of its least origin, and its lineage's
// topology regions and isolation sheets; and a valid authoritative identity
// equal to canonical_authoritative_identity of that lineage. Both kinds occur,
// and the stitch and authoritative identities are pairwise distinct. Fails
// if any vertex lacks an identity, is keyed otherwise, or collides.
TEST(AssembledQuadMeshProvenance, SphereChainVerticesCarryValidDistinctMinimumOriginIdentities) {
  namespace g = directional::geometry;
  const auto *chain = sphere_chain_products();
  ASSERT_NE(nullptr, chain);
  const auto &run = prescribed_sphere_run();
  const auto &regions = *run.result.surfaceCellContext.productSnapshots.sourceTopologyRegions;
  const g::SourceChartTransitionGraph charts(run.mesh.F, regions, kNoHardFeatureEdges);
  ASSERT_EQ(5976U, chain->mesh.vertexLineage.size());
  ASSERT_EQ(chain->complex.vertices.size(), chain->mesh.vertexLineage.size());
  std::set<g::PureQuadStitchIdentity> stitches;
  std::set<g::PureQuadStitchIdentity> authoritative;
  std::size_t matching = 0U;
  std::size_t boundary = 0U;
  for (std::size_t v = 0U; v < chain->mesh.vertexLineage.size(); ++v) {
    const auto &vertex = chain->complex.vertices[v];
    const auto &lineage = chain->mesh.vertexLineage[v];
    ASSERT_FALSE(vertex.origins.empty()) << "vertex " << v;
    const auto [region, localVertex] = minimum_origin(vertex);
    g::PureQuadStitchIdentity expected;
    using Kind = g::PureQuadStitchIdentityKind;
    expected.kind = vertex.origins.size() > 1U ? Kind::ArrangementBoundaryNode
                                               : Kind::GeneratedPatchInterior;
    expected.canonical.valid = true;
    expected.canonical.values = {static_cast<std::int64_t>(region),
                                 static_cast<std::int64_t>(localVertex)};
    expected.canonical.topologyRegions = lineage.sourceTopologyRegions;
    expected.canonical.isolationSheets = lineage.sourceIsolationSheets;
    const bool matches =
        lineage.stitchIdentity.valid() && lineage.stitchIdentity == expected &&
        lineage.authoritativeIdentity.valid() &&
        lineage.authoritativeIdentity == g::pure_quad_detail::canonical_authoritative_identity(
                                             lineage, run.mesh.F, regions, &kNoHardFeatureEdges,
                                             &charts);
    EXPECT_TRUE(matches) << "vertex " << v;
    if (matches) ++matching;
    if (vertex.origins.size() > 1U) ++boundary;
    stitches.insert(lineage.stitchIdentity);
    authoritative.insert(lineage.authoritativeIdentity);
  }
  EXPECT_EQ(5976U, matching);
  EXPECT_GT(boundary, 0U);
  EXPECT_LT(boundary, 5976U);
  EXPECT_EQ(5976U, stitches.size());
  EXPECT_EQ(5976U, authoritative.size());
}

// The writer run again on the sphere complex with every vertex's origins in
// reverse order gives every vertex the same stitch and authoritative
// identities. Some vertices have more than one origin, so their first origin
// changes. Fails if an identity depends on origin order.
TEST(AssembledQuadMeshProvenance, ChainVertexIdentitiesIgnoreOriginOrder) {
  const auto *chain = sphere_chain_products();
  ASSERT_NE(nullptr, chain);
  AssembledQuadComplex reordered = chain->complex;
  std::size_t changed = 0U;
  for (auto &vertex : reordered.vertices) {
    std::reverse(vertex.origins.begin(), vertex.origins.end());
    if (vertex.origins.size() > 1U) ++changed;
  }
  ASSERT_GT(changed, 0U);
  const auto lineage = sphere_lineage_of(chain->mesh, reordered);
  ASSERT_TRUE(lineage.has_value());
  ASSERT_EQ(chain->mesh.vertexLineage.size(), lineage->size());
  std::size_t equal = 0U;
  for (std::size_t v = 0U; v < lineage->size(); ++v) {
    const auto &original = chain->mesh.vertexLineage[v];
    const bool same = original.stitchIdentity.valid() &&
                      (*lineage)[v].stitchIdentity == original.stitchIdentity &&
                      (*lineage)[v].authoritativeIdentity == original.authoritativeIdentity;
    EXPECT_TRUE(same) << "vertex " << v;
    if (same) ++equal;
  }
  EXPECT_EQ(5976U, equal);
}

// The writer run again on the sphere complex with its vertex rows shuffled
// (pinned seed; a permutation in which most rows and row 0 move) and its
// quads renumbered gives the vertex at each new row exactly the identities of
// the vertex it was. Fails if an identity depends on the output row.
TEST(AssembledQuadMeshProvenance, ChainVertexIdentitiesFollowTheirVertexUnderAnOutputRowShuffle) {
  const auto *chain = sphere_chain_products();
  ASSERT_NE(nullptr, chain);
  const int count = static_cast<int>(chain->complex.vertices.size());
  ASSERT_EQ(5976, count);
  const auto order = seeded_shuffle(count, kSphereRowShuffleSeed);
  const std::string premise = moving_permutation_premise(order);
  ASSERT_TRUE(premise.empty()) << premise;
  const auto shuffled = complex_with_vertex_rows(chain->complex, order);
  ASSERT_TRUE(shuffled.has_value());
  const auto lineage = sphere_lineage_of(shuffled->mesh, shuffled->complex);
  ASSERT_TRUE(lineage.has_value());
  ASSERT_EQ(static_cast<std::size_t>(count), lineage->size());
  std::size_t equal = 0U;
  for (int row = 0; row < count; ++row) {
    const auto old = static_cast<std::size_t>(order[static_cast<std::size_t>(row)]);
    const auto &original = chain->mesh.vertexLineage[old];
    const auto &written = (*lineage)[static_cast<std::size_t>(row)];
    const bool same = original.stitchIdentity.valid() &&
                      written.stitchIdentity == original.stitchIdentity &&
                      written.authoritativeIdentity == original.authoritativeIdentity;
    EXPECT_TRUE(same) << "row " << row;
    if (same) ++equal;
  }
  EXPECT_EQ(static_cast<std::size_t>(count), equal);
}

// Discriminator, with test-local keys only. On the sphere complex:
// - a first-origin key changes for some vertex when origins are reversed;
// - a row-index key changes for some vertex under the output-row shuffle;
// - a source-patch key gives every vertex the same value;
// while the minimum-origin key is unchanged by reversing origins (it is a
// property of the vertex, so the output-row shuffle carries it along),
// distinct for all 5976 vertices, and equal to the values of every published
// stitch identity. Fails if any of these alternative keys would pass or the
// published values are not the minimum origin.
TEST(AssembledQuadMeshProvenance, FirstOriginRowAndSourcePatchKeysFailWhereTheMinimumOriginHolds) {
  const auto *chain = sphere_chain_products();
  ASSERT_NE(nullptr, chain);
  const auto &vertices = chain->complex.vertices;
  ASSERT_EQ(5976U, vertices.size());
  ASSERT_EQ(vertices.size(), chain->mesh.vertexLineage.size());

  std::size_t firstOriginChanged = 0U;
  std::set<std::pair<std::size_t, std::size_t>> minimumKeys;
  std::set<int> sourcePatches;
  std::size_t published = 0U;
  for (std::size_t v = 0U; v < vertices.size(); ++v) {
    auto reversed = vertices[v];
    std::reverse(reversed.origins.begin(), reversed.origins.end());
    ASSERT_FALSE(reversed.origins.empty());
    const auto first = [](const auto &vertex) {
      return std::pair{vertex.origins.front().region.index(), vertex.origins.front().localVertex};
    };
    if (first(vertices[v]) != first(reversed)) ++firstOriginChanged;
    EXPECT_EQ(minimum_origin(vertices[v]), minimum_origin(reversed)) << "vertex " << v;
    minimumKeys.insert(minimum_origin(vertices[v]));
    sourcePatches.insert(chain->mesh.vertexLineage[v].sourcePatch);
    const auto [region, localVertex] = minimum_origin(vertices[v]);
    if (chain->mesh.vertexLineage[v].stitchIdentity.canonical.values ==
        std::vector<std::int64_t>{static_cast<std::int64_t>(region),
                                  static_cast<std::int64_t>(localVertex)}) {
      ++published;
    }
  }
  EXPECT_GT(firstOriginChanged, 0U) << "a first-origin key would follow origin order";
  EXPECT_EQ(1U, sourcePatches.size()) << "a source-patch key would collide";
  EXPECT_EQ(5976U, minimumKeys.size());
  EXPECT_EQ(5976U, published);

  const auto order = seeded_shuffle(static_cast<int>(vertices.size()), kSphereRowShuffleSeed);
  std::size_t rowKeyChanged = 0U;
  for (std::size_t row = 0U; row < order.size(); ++row) {
    const auto old = static_cast<std::size_t>(order[row]);
    if (old != row) ++rowKeyChanged;
  }
  EXPECT_GT(rowKeyChanged, 0U) << "a row-index key would follow the output row";
}

// A complex vertex that stands for no region-local vertex has no canonical
// origin: the writer refuses as UncertifiedVertexIdentity at that vertex and
// returns only the failure, after every earlier check and the closure pass.
// Fails if an identity is fabricated for it or a partial mesh is returned.
TEST(AssembledQuadMeshProvenance, RefusesAVertexWithoutAnOriginAsAnUncertifiedIdentity) {
  namespace g = directional::geometry;
  const auto *chain = sphere_chain_products();
  ASSERT_NE(nullptr, chain);
  ASSERT_GT(chain->complex.vertices.size(), 100U);
  AssembledQuadComplex orphaned = chain->complex;
  orphaned.vertices[100].origins.clear();
  const auto &run = prescribed_sphere_run();
  const auto refused = g::assembled_mesh_source_provenance(
      chain->mesh, orphaned, run.mesh.V, run.mesh.F,
      *run.result.surfaceCellContext.productSnapshots.sourceTopologyRegions);
  EXPECT_EQ(nullptr, std::get_if<g::PureQuadMesh>(&refused));
  const auto *failure = std::get_if<g::AssembledMeshProvenanceFailure>(&refused);
  ASSERT_NE(nullptr, failure);
  EXPECT_EQ(g::AssembledMeshProvenanceFailureReason::UncertifiedVertexIdentity, failure->reason);
  EXPECT_EQ(std::optional<std::size_t>{100U}, failure->vertex);
}

// Typed authority does not change the chain's quad records or vertex
// reference: the product mesh has assembled_quad_mesh's vertices, quads and
// positions; source provenance written on assembled_mesh_quad_lineage's mesh
// keeps that writer's records field for field, cycle hashes included; and the
// product's records equal those records field for field except the two cycle
// hashes, which equal what assembled_mesh_face_cycle_hashes writes on the
// provenance mesh. Every vertex lineage keeps its output and local vertex,
// kind, source patch 0, its provenance point bit for bit, the exact point's
// support, and no quotient, occurrence, equivalence or relation-path field.
// Fails if the closure reorders or rewrites any of these, or the chain's
// hashes are not the face hash writer's on the provenance mesh.
TEST(AssembledQuadMeshProvenance, SphereChainTypedAuthorityKeepsQuadRecordsAndVertexReference) {
  namespace g = directional::geometry;
  const auto *chain = sphere_chain_products();
  ASSERT_NE(nullptr, chain);
  const auto &run = prescribed_sphere_run();
  const auto unwritten = g::assembled_quad_mesh(chain->complex, run.mesh.V);
  ASSERT_TRUE(unwritten.has_value());
  const auto quadWritten =
      g::assembled_mesh_quad_lineage(*unwritten, chain->complex, chain->supports);
  const auto *records = std::get_if<g::PureQuadMesh>(&quadWritten);
  ASSERT_NE(nullptr, records);
  const auto provenanceWritten = g::assembled_mesh_source_provenance(
      *records, chain->complex, run.mesh.V, run.mesh.F,
      *run.result.surfaceCellContext.productSnapshots.sourceTopologyRegions);
  const auto *closed = std::get_if<g::PureQuadMesh>(&provenanceWritten);
  ASSERT_NE(nullptr, closed);
  const auto hashWritten = g::assembled_mesh_face_cycle_hashes(*closed);
  const auto *hashed = std::get_if<g::PureQuadMesh>(&hashWritten);
  ASSERT_NE(nullptr, hashed);
  const g::PureQuadMesh &mesh = chain->mesh;
  EXPECT_EQ(unwritten->vertices, mesh.vertices);
  EXPECT_EQ(unwritten->quads, mesh.quads);
  EXPECT_TRUE(unwritten->vertexPositions == mesh.vertexPositions);
  EXPECT_EQ(0, mesh.sourcePatch);
  EXPECT_EQ(g::PureQuadCompletionBackend::CertifiedRegionAssembly, mesh.backend);
  ASSERT_EQ(5974U, mesh.quadLineage.size());
  ASSERT_EQ(records->quadLineage.size(), mesh.quadLineage.size());
  ASSERT_EQ(records->quadLineage.size(), closed->quadLineage.size());
  ASSERT_EQ(records->quadLineage.size(), hashed->quadLineage.size());
  const auto sameRecord = [](const g::PureQuadFaceLineage &want,
                             const g::PureQuadFaceLineage &have) {
    return want.outputQuad == have.outputQuad && want.sourcePatch == have.sourcePatch &&
           want.operation == have.operation &&
           want.operationLocalQuad == have.operationLocalQuad &&
           want.completionVariant == have.completionVariant &&
           want.boundaryOnly == have.boundaryOnly && want.region == have.region;
  };
  for (std::size_t o = 0U; o < mesh.quadLineage.size(); ++o) {
    const g::PureQuadFaceLineage &want = records->quadLineage[o];
    const g::PureQuadFaceLineage &kept = closed->quadLineage[o];
    const g::PureQuadFaceLineage &have = mesh.quadLineage[o];
    const g::PureQuadFaceLineage &hashes = hashed->quadLineage[o];
    EXPECT_TRUE(sameRecord(want, kept) &&
                want.canonicalStitchCycleHash == kept.canonicalStitchCycleHash &&
                want.canonicalAuthoritativeCycleHash == kept.canonicalAuthoritativeCycleHash)
        << "quad " << o;
    EXPECT_TRUE(sameRecord(want, have) &&
                hashes.canonicalStitchCycleHash == have.canonicalStitchCycleHash &&
                hashes.canonicalAuthoritativeCycleHash == have.canonicalAuthoritativeCycleHash)
        << "quad " << o;
  }
  ASSERT_EQ(chain->complex.vertices.size(), mesh.vertexLineage.size());
  ASSERT_EQ(mesh.vertexLineage.size(), mesh.vertexProvenance.size());
  for (std::size_t v = 0U; v < mesh.vertexLineage.size(); ++v) {
    const g::PureQuadVertexLineage &lineage = mesh.vertexLineage[v];
    const g::SurfacePoint &provenance = mesh.vertexProvenance[v];
    const Eigen::Vector3d position =
        mesh.vertexPositions.row(static_cast<Eigen::Index>(v)).transpose();
    EXPECT_TRUE(lineage.outputVertex == static_cast<int>(v) &&
                lineage.localVertex == static_cast<int>(v) &&
                lineage.kind == g::PureQuadVertexLineageKind::SourceTriangle &&
                lineage.sourcePatch == 0 && lineage.sourcePoint.face == provenance.face &&
                lineage.sourcePoint.barycentric == provenance.barycentric &&
                lineage.sourcePoint.position == provenance.position &&
                provenance.position == position && lineage.sourceSupport.has_value() &&
                *lineage.sourceSupport == exact_point_support(chain->complex.vertices[v].point) &&
                !lineage.quotientClass.has_value() && lineage.sourceOccurrences.empty() &&
                lineage.equivalences.empty() && lineage.selectedRelationPaths.empty())
        << "vertex " << v;
  }
}

namespace {

// Two triangles over the unit square sharing edge (0, 2): row 0 is (0 1 2),
// row 1 runs the shared edge as `secondRow` does, and the points are source
// vertex 1 (row 0 only), then the centroid of row 1, then the midpoint of the
// shared edge.
struct SharedEdgePair {
  Eigen::MatrixXd V;
  Eigen::MatrixXi F;
  std::optional<PointComplex> points;
};

SharedEdgePair shared_edge_pair(const std::array<int, 3> &secondRow) {
  namespace a = directional::authority;
  SharedEdgePair pair;
  pair.V.resize(4, 3);
  pair.V << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 0.0;
  pair.F.resize(2, 3);
  pair.F << 0, 1, 2, secondRow[0], secondRow[1], secondRow[2];
  const auto faceKey = a::SourceFaceTopologyKey::make(
                           {source_vertex(0, 4), source_vertex(2, 4), source_vertex(3, 4)})
                           .value();
  const auto sharedEdge =
      a::SourceEdgeTopologyKey::make(source_vertex(0, 4), source_vertex(2, 4)).value();
  pair.points = point_complex(
      {a::ExactSourcePoint{source_vertex(1, 4)},
       a::ExactSourceFacePoint{faceKey, {exact_ratio(1, 3), exact_ratio(1, 3), exact_ratio(1, 3)}},
       a::ExactSourceEdgePoint{sharedEdge, exact_ratio(1, 2)}},
      pair.V);
  return pair;
}

} // namespace

// Missing chart authority: when row 1 runs the shared edge in the same
// direction as row 0, the source-chart graph is inconsistent and publishes no
// chart, so the closure refuses the written lineage as UnclosedSourceAuthority
// and only the failure is returned. The same points on the consistently
// oriented pair are accepted, each lineage with its row's region and sheet and
// at least one chart. Fails if lineage without a published chart is returned,
// or if the control is refused or lacks typed authority.
TEST(AssembledQuadMeshProvenance, RefusesLineageWithoutAPublishedSourceChart) {
  namespace g = directional::geometry;
  using Reason = g::AssembledMeshProvenanceFailureReason;
  const SharedEdgePair consistent = shared_edge_pair({0, 2, 3});
  ASSERT_TRUE(consistent.points.has_value());
  const auto consistentRegions = labelled_regions(consistent.F, {0, 0}, {0, 0});
  ASSERT_TRUE(consistentRegions.has_value());
  const auto control =
      g::assembled_mesh_source_provenance(consistent.points->mesh, consistent.points->complex,
                                          consistent.V, consistent.F, *consistentRegions);
  const auto *controlMesh = std::get_if<g::PureQuadMesh>(&control);
  ASSERT_NE(nullptr, controlMesh) << provenance_refusal(control);
  ASSERT_EQ(3U, controlMesh->vertexLineage.size());
  for (std::size_t v = 0U; v < 3U; ++v) {
    const auto &lineage = controlMesh->vertexLineage[v];
    const auto row = directional::authority::SourceFaceId::from_index(
                         controlMesh->vertexProvenance[v].face, 2U)
                         .value();
    EXPECT_FALSE(lineage.sourceCharts.empty()) << v;
    EXPECT_TRUE(lineage.sourceTopologyRegions ==
                std::vector<directional::authority::TopologyRegionId>{
                    consistentRegions->region_for_row(row)})
        << v;
    EXPECT_TRUE(lineage.sourceIsolationSheets ==
                std::vector<directional::authority::IsolationSheetId>{
                    consistentRegions->sheet_for_row(row)})
        << v;
  }

  const SharedEdgePair sameDirection = shared_edge_pair({2, 0, 3});
  ASSERT_TRUE(sameDirection.points.has_value());
  const auto sameDirectionRegions = labelled_regions(sameDirection.F, {0, 0}, {0, 0});
  ASSERT_TRUE(sameDirectionRegions.has_value());
  ASSERT_FALSE(g::SourceChartTransitionGraph(sameDirection.F, *sameDirectionRegions,
                                             kNoHardFeatureEdges)
                   .available());
  const auto refused = g::assembled_mesh_source_provenance(
      sameDirection.points->mesh, sameDirection.points->complex, sameDirection.V,
      sameDirection.F, *sameDirectionRegions);
  EXPECT_EQ(nullptr, std::get_if<g::PureQuadMesh>(&refused));
  const auto *failure = std::get_if<g::AssembledMeshProvenanceFailure>(&refused);
  ASSERT_NE(nullptr, failure);
  EXPECT_EQ(Reason::UnclosedSourceAuthority, failure->reason);
  EXPECT_FALSE(failure->vertex.has_value());
  EXPECT_TRUE(sameDirection.points->mesh.vertexLineage.empty());
}

// Ambiguous sheet authority: on the consistently oriented pair labelled with
// one sheet per row, vertices 0 and 1 each lie in one row, but vertex 2, on
// the shared edge, lies in rows of two sheets. The writer refuses as
// AmbiguousSourceSheet at vertex 2 and returns only the failure, never the
// typed lineage already written for vertices 0 and 1; the input mesh keeps no
// lineage. Fails if the ambiguity is settled by choosing a row or a partial
// mesh is returned.
TEST(AssembledQuadMeshProvenance, RefusesAmbiguousSheetAuthorityWithoutAPartialWrite) {
  namespace g = directional::geometry;
  const SharedEdgePair pair = shared_edge_pair({0, 2, 3});
  ASSERT_TRUE(pair.points.has_value());
  const auto twoSheets = labelled_regions(pair.F, {0, 0}, {0, 1});
  ASSERT_TRUE(twoSheets.has_value());
  const auto refused = g::assembled_mesh_source_provenance(pair.points->mesh,
                                                           pair.points->complex, pair.V, pair.F,
                                                           *twoSheets);
  EXPECT_EQ(nullptr, std::get_if<g::PureQuadMesh>(&refused));
  const auto *failure = std::get_if<g::AssembledMeshProvenanceFailure>(&refused);
  ASSERT_NE(nullptr, failure);
  EXPECT_EQ(g::AssembledMeshProvenanceFailureReason::AmbiguousSourceSheet, failure->reason);
  EXPECT_EQ(std::optional<std::size_t>{2U}, failure->vertex);
  EXPECT_TRUE(pair.points->mesh.vertexLineage.empty());
}

namespace {

directional::geometry::PureQuadStitchIdentity cycle_test_identity(
    const directional::geometry::PureQuadStitchIdentityKind kind, const std::int64_t value) {
  directional::geometry::PureQuadStitchIdentity identity;
  identity.kind = kind;
  identity.canonical.valid = true;
  identity.canonical.values = {value};
  return identity;
}

// Corners in face order: (kind 2, 7), (kind 1, 5), (kind 4, 9), (kind 2, 3).
// Its smallest forward rotation starts at (kind 1, 5); the smallest rotation
// of its reversal, (1, 5) (2, 7) (2, 3) (4, 9), is smaller still.
std::array<directional::geometry::PureQuadStitchIdentity, 4> asymmetric_test_cycle() {
  using Kind = directional::geometry::PureQuadStitchIdentityKind;
  return {cycle_test_identity(Kind::CanonicalSourcePoint, 7),
          cycle_test_identity(Kind::ArrangementBoundaryNode, 5),
          cycle_test_identity(Kind::GeneratedPatchInterior, 9),
          cycle_test_identity(Kind::CanonicalSourcePoint, 3)};
}

constexpr std::uint64_t kCycleHashOffset = 1469598103934665603ULL;
constexpr std::uint64_t kCycleHashPrime = 1099511628211ULL;

// canonical.hash() of a valid identity with one value and no typed authority:
// FNV steps over valid = 1, values.size() = 1, then the value.
std::uint64_t single_value_identity_hash(const std::uint64_t value) {
  std::uint64_t seed = kCycleHashOffset;
  seed ^= 1U;
  seed *= kCycleHashPrime;
  seed ^= 1U;
  seed *= kCycleHashPrime;
  seed ^= value;
  seed *= kCycleHashPrime;
  return seed;
}

} // namespace

// The stored quad cycle hash of the asymmetric cycle, unrolled by hand over
// its smallest forward rotation (1, 5) (4, 9) (2, 3) (2, 7), equals the shared
// encoding and the literal derived offline from the same steps. Fails if the
// offset, prime, step order (kind, then canonical hash) or the chosen
// rotation changes, which would change every stored cycle hash.
TEST(PureQuadCycleEncoding, ForwardCanonicalCycleHashIsTheLiteralFnvOfTheSmallestRotation) {
  std::uint64_t seed = kCycleHashOffset;
  seed ^= 1U;
  seed *= kCycleHashPrime;
  seed ^= single_value_identity_hash(5);
  seed *= kCycleHashPrime;
  seed ^= 4U;
  seed *= kCycleHashPrime;
  seed ^= single_value_identity_hash(9);
  seed *= kCycleHashPrime;
  seed ^= 2U;
  seed *= kCycleHashPrime;
  seed ^= single_value_identity_hash(3);
  seed *= kCycleHashPrime;
  seed ^= 2U;
  seed *= kCycleHashPrime;
  seed ^= single_value_identity_hash(7);
  seed *= kCycleHashPrime;
  EXPECT_EQ(0x0d7e0cf525b8285eULL, seed);
  EXPECT_EQ(seed, directional::geometry::pure_quad_detail::canonical_stitch_cycle_hash(
                      asymmetric_test_cycle()));
}

// Each of the four rotations of the cycle is the same quad, so each stores
// the same hash. Fails if the encoding depends on which corner comes first.
TEST(PureQuadCycleEncoding, ForwardCanonicalCycleHashIsRotationInvariant) {
  namespace pqd = directional::geometry::pure_quad_detail;
  auto cycle = asymmetric_test_cycle();
  for (int start = 0; start < 4; ++start) {
    EXPECT_EQ(0x0d7e0cf525b8285eULL, pqd::canonical_stitch_cycle_hash(cycle))
        << "start " << start;
    std::rotate(cycle.begin(), cycle.begin() + 1, cycle.end());
  }
}

// Reversed orders are not candidates: the reversed cycle hashes as its own
// smallest forward rotation (1, 5) (2, 7) (2, 3) (4, 9), not as the forward
// one. Fails if the stored encoding starts treating a cycle and its reversal
// as one.
TEST(PureQuadCycleEncoding, ForwardCanonicalCycleHashSeparatesAnAsymmetricReversal) {
  namespace pqd = directional::geometry::pure_quad_detail;
  auto reversed = asymmetric_test_cycle();
  std::reverse(reversed.begin(), reversed.end());
  std::uint64_t seed = kCycleHashOffset;
  for (const auto &[kind, value] : std::array<std::pair<std::uint64_t, std::uint64_t>, 4>{
           {{1U, 5U}, {2U, 7U}, {2U, 3U}, {4U, 9U}}}) {
    seed ^= kind;
    seed *= kCycleHashPrime;
    seed ^= single_value_identity_hash(value);
    seed *= kCycleHashPrime;
  }
  EXPECT_EQ(0x42d339d97d5ff7b6ULL, seed);
  EXPECT_EQ(seed, pqd::canonical_stitch_cycle_hash(reversed));
  EXPECT_NE(pqd::canonical_stitch_cycle_hash(asymmetric_test_cycle()),
            pqd::canonical_stitch_cycle_hash(reversed));
}

namespace {

// SurfaceCellCanonicalIdentity::hash() unrolled from its definition: FNV
// steps from the offset over valid, the value count and each value, then,
// when any typed collection is nonempty, the tag "TYPE" and the eight
// collection sizes in declaration order.
std::uint64_t reference_canonical_identity_hash(
    const directional::geometry::SurfaceCellCanonicalIdentity &identity) {
  std::uint64_t seed = kCycleHashOffset;
  const auto mix = [&](const std::int64_t value) {
    seed ^= static_cast<std::uint64_t>(value);
    seed *= kCycleHashPrime;
  };
  mix(identity.valid ? 1 : 0);
  mix(static_cast<std::int64_t>(identity.values.size()));
  for (const std::int64_t value : identity.values) mix(value);
  const std::array<std::size_t, 8> typedSizes{
      identity.topologyRegions.size(), identity.isolationSheets.size(),
      identity.ownershipClasses.size(), identity.sourceCharts.size(),
      identity.hardRails.size(),       identity.supportVertices.size(),
      identity.supportEdges.size(),    identity.supportFaces.size()};
  const auto nonempty = [](const std::size_t size) { return size > 0U; };
  if (std::any_of(typedSizes.begin(), typedSizes.end(), nonempty)) {
    mix(0x54595045);
    for (const std::size_t size : typedSizes) mix(static_cast<std::int64_t>(size));
  }
  return seed;
}

using CornerCycle = std::array<directional::geometry::PureQuadStitchIdentity, 4>;

// The stored cycle hash of `cycle`, computed independently of the product
// encoding: the least of its four forward rotations (identity order), then
// for each corner the kind and the canonical identity hash folded with FNV
// from the offset.
std::uint64_t reference_forward_cycle_hash(const CornerCycle &cycle) {
  CornerCycle least = cycle;
  for (std::size_t start = 1U; start < 4U; ++start) {
    CornerCycle rotation;
    for (std::size_t k = 0U; k < 4U; ++k) rotation[k] = cycle[(start + k) % 4U];
    if (rotation < least) least = rotation;
  }
  std::uint64_t seed = kCycleHashOffset;
  for (const auto &identity : least) {
    seed ^= static_cast<std::uint64_t>(identity.kind);
    seed *= kCycleHashPrime;
    seed ^= reference_canonical_identity_hash(identity.canonical);
    seed *= kCycleHashPrime;
  }
  return seed;
}

// The identities of quad o's corners, in the order `corners` lists them.
CornerCycle corner_cycle(const directional::geometry::PureQuadMesh &mesh,
                         const std::vector<int> &corners, const bool authoritative) {
  CornerCycle cycle;
  for (std::size_t c = 0U; c < 4U; ++c) {
    const auto &lineage = mesh.vertexLineage[static_cast<std::size_t>(corners[c])];
    cycle[c] = authoritative ? lineage.authoritativeIdentity : lineage.stitchIdentity;
  }
  return cycle;
}

// The quads of `mesh` whose stored stitch and authoritative cycle hashes both
// equal the reference of their corners in emitted order, with a record that
// names its row and four in-range corners.
std::size_t quads_matching_reference_hashes(const directional::geometry::PureQuadMesh &mesh) {
  std::size_t matching = 0U;
  for (std::size_t o = 0U; o < mesh.quads.size() && o < mesh.quadLineage.size(); ++o) {
    const auto &corners = mesh.quads[o];
    const auto &record = mesh.quadLineage[o];
    bool matches = record.outputQuad == static_cast<int>(o) && corners.size() == 4U;
    for (std::size_t c = 0U; matches && c < 4U; ++c) {
      matches = corners[c] >= 0 &&
                static_cast<std::size_t>(corners[c]) < mesh.vertexLineage.size();
    }
    matches = matches &&
              record.canonicalStitchCycleHash ==
                  reference_forward_cycle_hash(corner_cycle(mesh, corners, false)) &&
              record.canonicalAuthoritativeCycleHash ==
                  reference_forward_cycle_hash(corner_cycle(mesh, corners, true));
    if (matches) ++matching;
  }
  return matching;
}

// The first quad of `mesh` with `vertex` as a corner, if any.
std::optional<std::size_t> first_quad_with_corner(const directional::geometry::PureQuadMesh &mesh,
                                                  const int vertex) {
  for (std::size_t o = 0U; o < mesh.quads.size(); ++o) {
    if (std::find(mesh.quads[o].begin(), mesh.quads[o].end(), vertex) != mesh.quads[o].end()) {
      return o;
    }
  }
  return std::nullopt;
}

} // namespace

// Every one of the sphere chain's 5974 quad lineage records names its row,
// has four corners, and stores a nonzero stitch and a nonzero authoritative
// cycle hash, each equal to a reference computed in this test from the
// corners' identities in emitted order: least forward rotation, then the FNV
// fold of kind and canonical hash, both unrolled here rather than taken from
// the product encoding. Every corner identity is valid. Fails if a hash is
// missing, unset, computed from other corners or another corner order, or
// from invalid identities.
TEST(AssembledMeshFaceCycleHashes, SphereChainFaceHashesEqualAnIndependentForwardFold) {
  const auto *chain = sphere_chain_products();
  ASSERT_NE(nullptr, chain);
  const auto &mesh = chain->mesh;
  ASSERT_EQ(5974U, mesh.quads.size());
  ASSERT_EQ(mesh.quads.size(), mesh.quadLineage.size());
  ASSERT_EQ(5976U, mesh.vertexLineage.size());
  std::size_t nonzero = 0U;
  std::size_t validCorners = 0U;
  for (std::size_t o = 0U; o < mesh.quads.size(); ++o) {
    const auto &record = mesh.quadLineage[o];
    ASSERT_EQ(static_cast<int>(o), record.outputQuad) << "quad " << o;
    ASSERT_EQ(4U, mesh.quads[o].size()) << "quad " << o;
    if (record.canonicalStitchCycleHash != 0U && record.canonicalAuthoritativeCycleHash != 0U) {
      ++nonzero;
    }
    for (const int vertex : mesh.quads[o]) {
      ASSERT_GE(vertex, 0);
      ASSERT_LT(static_cast<std::size_t>(vertex), mesh.vertexLineage.size());
      const auto &lineage = mesh.vertexLineage[static_cast<std::size_t>(vertex)];
      if (lineage.stitchIdentity.valid() && lineage.authoritativeIdentity.valid()) ++validCorners;
    }
  }
  EXPECT_EQ(5974U, nonzero);
  EXPECT_EQ(4U * 5974U, validCorners);
  EXPECT_EQ(5974U, quads_matching_reference_hashes(mesh));
}

// On every sphere chain quad the stitch cycle and the authoritative cycle of
// its corners differ (the authoritative identity carries typed authority the
// stitch identity does not), and so do its two stored hashes. Fails if one
// hash is written from the other cycle, or both from the same identities.
TEST(AssembledMeshFaceCycleHashes, SphereChainStitchAndAuthoritativeHashesDifferWhereCyclesDiffer) {
  const auto *chain = sphere_chain_products();
  ASSERT_NE(nullptr, chain);
  const auto &mesh = chain->mesh;
  ASSERT_EQ(5974U, mesh.quads.size());
  ASSERT_EQ(mesh.quads.size(), mesh.quadLineage.size());
  std::size_t differingCycles = 0U;
  std::size_t separated = 0U;
  for (std::size_t o = 0U; o < mesh.quads.size(); ++o) {
    ASSERT_EQ(4U, mesh.quads[o].size()) << "quad " << o;
    const bool cyclesDiffer =
        corner_cycle(mesh, mesh.quads[o], false) != corner_cycle(mesh, mesh.quads[o], true);
    if (!cyclesDiffer) continue;
    ++differingCycles;
    const auto &record = mesh.quadLineage[o];
    const bool differs = record.canonicalStitchCycleHash != record.canonicalAuthoritativeCycleHash;
    EXPECT_TRUE(differs) << "quad " << o;
    if (differs) ++separated;
  }
  EXPECT_EQ(5974U, differingCycles);
  EXPECT_EQ(differingCycles, separated);
}

// Discriminators on the sphere chain mesh, whose quads have four distinct
// corners:
// - one deliberately wrong stored hash (quad 0's stitch hash plus one) is the
//   only quad the reference check rejects;
// - the writer run on the mesh with every quad's corners rotated by one gives
//   every quad the same two hashes;
// - run with every quad's corners reversed it changes both hashes of every
//   quad, and the reference of the emitted reversal matches the new values.
// Fails if the check cannot see a wrong value, the hash depends on the first
// corner, or a reversal hashes as the forward cycle.
TEST(AssembledMeshFaceCycleHashes, DiscriminatesAWrongStoredHashARotationAndAReversal) {
  namespace g = directional::geometry;
  const auto *chain = sphere_chain_products();
  ASSERT_NE(nullptr, chain);
  const g::PureQuadMesh &mesh = chain->mesh;
  ASSERT_EQ(5974U, mesh.quads.size());
  ASSERT_EQ(mesh.quads.size(), mesh.quadLineage.size());
  for (std::size_t o = 0U; o < mesh.quads.size(); ++o) {
    ASSERT_EQ(4U, mesh.quads[o].size());
    const std::set<int> corners(mesh.quads[o].begin(), mesh.quads[o].end());
    ASSERT_EQ(4U, corners.size()) << "quad " << o;
  }
  ASSERT_EQ(5974U, quads_matching_reference_hashes(mesh));

  g::PureQuadMesh wrong = mesh;
  wrong.quadLineage[0].canonicalStitchCycleHash += 1U;
  EXPECT_EQ(5973U, quads_matching_reference_hashes(wrong));

  g::PureQuadMesh rotated = mesh;
  g::PureQuadMesh reversed = mesh;
  for (std::size_t o = 0U; o < mesh.quads.size(); ++o) {
    auto &turn = rotated.quads[o];
    std::rotate(turn.begin(), turn.begin() + 1, turn.end());
    std::reverse(reversed.quads[o].begin(), reversed.quads[o].end());
    ASSERT_NE(mesh.quads[o], turn);
    ASSERT_NE(mesh.quads[o], reversed.quads[o]);
  }
  const auto rotatedResult = g::assembled_mesh_face_cycle_hashes(rotated);
  const auto *rotatedMesh = std::get_if<g::PureQuadMesh>(&rotatedResult);
  ASSERT_NE(nullptr, rotatedMesh);
  const auto reversedResult = g::assembled_mesh_face_cycle_hashes(reversed);
  const auto *reversedMesh = std::get_if<g::PureQuadMesh>(&reversedResult);
  ASSERT_NE(nullptr, reversedMesh);
  std::size_t sameUnderRotation = 0U;
  std::size_t changedUnderReversal = 0U;
  for (std::size_t o = 0U; o < mesh.quads.size(); ++o) {
    const auto &forward = mesh.quadLineage[o];
    const auto &turned = rotatedMesh->quadLineage[o];
    const auto &back = reversedMesh->quadLineage[o];
    const bool same = turned.canonicalStitchCycleHash == forward.canonicalStitchCycleHash &&
                      turned.canonicalAuthoritativeCycleHash ==
                          forward.canonicalAuthoritativeCycleHash;
    const bool changed = back.canonicalStitchCycleHash != forward.canonicalStitchCycleHash &&
                         back.canonicalAuthoritativeCycleHash !=
                             forward.canonicalAuthoritativeCycleHash;
    EXPECT_TRUE(same) << "quad " << o;
    EXPECT_TRUE(changed) << "quad " << o;
    if (same) ++sameUnderRotation;
    if (changed) ++changedUnderReversal;
  }
  EXPECT_EQ(5974U, sameUnderRotation);
  EXPECT_EQ(5974U, changedUnderReversal);
  EXPECT_EQ(5974U, quads_matching_reference_hashes(*reversedMesh));
}

// The face hash writer accepts the sphere chain mesh, whose corner v of quad
// 7 has valid identities, and refuses, never hashes: with corner vertex v
// given an invalid stitch identity, then separately an invalid authoritative
// identity, it refuses as UncertifiedCornerIdentity at the first quad with
// corner v, naming v, and returns only the failure. A quad lineage record
// that names another row is refused as InputMismatch at that quad. Fails if
// an invalid identity is hashed or a partial mesh is returned.
TEST(AssembledMeshFaceCycleHashes, RefusesAQuadWithAnInvalidCornerIdentity) {
  namespace g = directional::geometry;
  using Reason = g::AssembledMeshFaceCycleHashFailureReason;
  const auto *chain = sphere_chain_products();
  ASSERT_NE(nullptr, chain);
  ASSERT_GT(chain->mesh.quads.size(), 7U);
  ASSERT_EQ(4U, chain->mesh.quads[7].size());
  const int vertex = chain->mesh.quads[7][2];
  const auto firstQuad = first_quad_with_corner(chain->mesh, vertex);
  ASSERT_TRUE(firstQuad.has_value());
  ASSERT_LE(*firstQuad, 7U);
  const auto &cornerLineage = chain->mesh.vertexLineage.at(static_cast<std::size_t>(vertex));
  ASSERT_TRUE(cornerLineage.stitchIdentity.valid() && cornerLineage.authoritativeIdentity.valid());
  const auto control = g::assembled_mesh_face_cycle_hashes(chain->mesh);
  ASSERT_NE(nullptr, std::get_if<g::PureQuadMesh>(&control));

  const auto expect_refused = [&](const g::PureQuadMesh &input, const Reason reason,
                                  const std::optional<std::size_t> quad,
                                  const std::optional<std::size_t> corner) {
    const auto result = g::assembled_mesh_face_cycle_hashes(input);
    EXPECT_EQ(nullptr, std::get_if<g::PureQuadMesh>(&result));
    const auto *failure = std::get_if<g::AssembledMeshFaceCycleHashFailure>(&result);
    ASSERT_NE(nullptr, failure);
    EXPECT_EQ(reason, failure->reason);
    EXPECT_EQ(quad, failure->quad);
    EXPECT_EQ(corner, failure->vertex);
  };
  g::PureQuadMesh stitchless = chain->mesh;
  stitchless.vertexLineage[static_cast<std::size_t>(vertex)].stitchIdentity = {};
  expect_refused(stitchless, Reason::UncertifiedCornerIdentity, firstQuad,
                 static_cast<std::size_t>(vertex));
  g::PureQuadMesh unauthorized = chain->mesh;
  unauthorized.vertexLineage[static_cast<std::size_t>(vertex)].authoritativeIdentity = {};
  expect_refused(unauthorized, Reason::UncertifiedCornerIdentity, firstQuad,
                 static_cast<std::size_t>(vertex));
  g::PureQuadMesh misnumbered = chain->mesh;
  misnumbered.quadLineage[7].outputQuad = 8;
  expect_refused(misnumbered, Reason::InputMismatch, std::optional<std::size_t>{7U},
                 std::nullopt);
}

namespace {

using LineageGateResults = std::array<directional::geometry::PureQuadOutputLineageValidation, 3>;

// The lineage gates on `mesh` with the arguments their callers pass: the
// remesh pipeline's completed-output gate (vertex lineage, position rows,
// quad lineage, quad rows, the mesh, the source faces), then the completed
// patch gate as the patch cache calls it (rejectPaired true), then the patch
// gate with paired boundaries only diagnosed.
LineageGateResults lineage_gates(const directional::geometry::PureQuadMesh &mesh,
                                 const Eigen::MatrixXi &F) {
  namespace g = directional::geometry;
  return {g::validate_completed_output_lineage(mesh.vertexLineage, mesh.vertexPositions.rows(),
                                               mesh.quadLineage,
                                               static_cast<Eigen::Index>(mesh.quads.size()),
                                               mesh, F),
          g::validate_pure_quad_output_lineage(mesh, F, true),
          g::validate_pure_quad_output_lineage(mesh, F, false)};
}

// The number of gate results in `results` that report exactly `failure`,
// with validity matching (valid exactly when `failure` is empty).
std::size_t gates_reporting(const LineageGateResults &results, const std::string &failure) {
  return static_cast<std::size_t>(
      std::count_if(results.begin(), results.end(), [&](const auto &result) {
        return result.failure == failure && result.valid == failure.empty();
      }));
}

const Eigen::MatrixXi &sphere_source_faces() { return prescribed_sphere_run().mesh.F; }

// A copy of the sphere chain mesh, which the caller tampers with.
directional::geometry::PureQuadMesh sphere_chain_mesh_copy() {
  const auto *chain = sphere_chain_products();
  if (chain == nullptr) throw std::runtime_error("sphere chain unavailable");
  return chain->mesh;
}

// One CertifiedRegionAssembly quad over two source triangles sharing an edge,
// so its output is solely a paired source-triangle boundary. Its vertex
// lineage is valid but carries no identity and its record no cycle hash.
struct PairedCertifiedQuad {
  directional::geometry::PureQuadMesh mesh;
  Eigen::MatrixXi F;
};

PairedCertifiedQuad paired_certified_quad() {
  namespace g = directional::geometry;
  PairedCertifiedQuad fixture;
  fixture.F.resize(2, 3);
  fixture.F << 0, 1, 2, 0, 2, 3;
  g::PureQuadMesh &mesh = fixture.mesh;
  mesh.sourcePatch = 0;
  mesh.backend = g::PureQuadCompletionBackend::CertifiedRegionAssembly;
  mesh.vertices = {0, 1, 2, 3};
  mesh.quads = {{0, 1, 2, 3}};
  mesh.vertexPositions = Eigen::MatrixXd::Zero(4, 3);
  for (int v = 0; v < 4; ++v) {
    g::SurfacePoint point;
    point.face = v == 3 ? 1 : 0;
    point.barycentric = Eigen::Vector3d::Zero();
    point.barycentric(v == 3 ? 2 : v) = 1.0;
    mesh.vertexProvenance.push_back(point);
    g::PureQuadVertexLineage lineage;
    lineage.outputVertex = v;
    lineage.sourcePoint = point;
    mesh.vertexLineage.push_back(lineage);
  }
  g::PureQuadFaceLineage record{0, 0, g::PureQuadCompletionBackend::CertifiedRegionAssembly, 0};
  record.region = 0;
  mesh.quadLineage.push_back(record);
  return fixture;
}

} // namespace

// The actual sphere chain output (build_region_quad_mesh's mesh, backend
// CertifiedRegionAssembly) passes the completed-output gate with the
// pipeline's arguments and the patch gate with and without paired
// rejection: every vertex and quad is mapped, the output is not paired
// source-triangle boundaries, and no failure is reported. The certified
// checks have work to do: all 5976 vertices carry valid identities and all
// 5974 quads two nonzero hashes. Fails if any existing or certified check
// rejects the chain's output.
TEST(CertifiedLineageGates, SphereChainOutputPassesBothLineageGates) {
  namespace g = directional::geometry;
  const auto *chain = sphere_chain_products();
  ASSERT_NE(nullptr, chain);
  const g::PureQuadMesh &mesh = chain->mesh;
  ASSERT_EQ(g::PureQuadCompletionBackend::CertifiedRegionAssembly, mesh.backend);
  ASSERT_EQ(5976, mesh.vertexPositions.rows());
  ASSERT_EQ(5976U, mesh.vertices.size());
  ASSERT_EQ(5976U, mesh.vertexLineage.size());
  ASSERT_EQ(5974U, mesh.quads.size());
  ASSERT_EQ(5974U, mesh.quadLineage.size());
  const auto identified = std::count_if(
      mesh.vertexLineage.begin(), mesh.vertexLineage.end(), [](const auto &lineage) {
        return lineage.stitchIdentity.valid() && lineage.authoritativeIdentity.valid();
      });
  EXPECT_EQ(5976, identified);
  const auto hashed = std::count_if(
      mesh.quadLineage.begin(), mesh.quadLineage.end(), [](const auto &record) {
        return record.canonicalStitchCycleHash != 0U &&
               record.canonicalAuthoritativeCycleHash != 0U;
      });
  EXPECT_EQ(5974, hashed);
  const auto results = lineage_gates(mesh, sphere_source_faces());
  for (const auto &result : results) {
    EXPECT_TRUE(result.allVerticesMapped);
    EXPECT_TRUE(result.allQuadsMapped);
    EXPECT_FALSE(result.solelyPairedSourceTriangleBoundaries);
    EXPECT_TRUE(result.valid);
    EXPECT_TRUE(result.failure.empty()) << result.failure;
  }
  EXPECT_EQ(3U, gates_reporting(results, ""));
}

// On the sphere chain output, vertex 1234's stitch identity made invalid
// (it was valid, and the untampered output passes) is refused by every gate
// as MissingCertifiedStitchIdentity, and its authoritative identity made
// invalid instead as MissingCertifiedAuthoritativeIdentity. Fails if a gate
// accepts a certified vertex without an identity or names another reason.
TEST(CertifiedLineageGates, RejectAnInvalidStitchOrAuthoritativeIdentityOnSphereChainOutput) {
  auto mesh = sphere_chain_mesh_copy();
  ASSERT_GT(mesh.vertexLineage.size(), 1234U);
  ASSERT_EQ(3U, gates_reporting(lineage_gates(mesh, sphere_source_faces()), ""));
  auto &lineage = mesh.vertexLineage[1234];
  ASSERT_TRUE(lineage.stitchIdentity.valid() && lineage.authoritativeIdentity.valid());
  auto stitchless = mesh;
  stitchless.vertexLineage[1234].stitchIdentity = {};
  EXPECT_EQ(3U, gates_reporting(lineage_gates(stitchless, sphere_source_faces()),
                                "MissingCertifiedStitchIdentity"));
  auto unauthorized = mesh;
  unauthorized.vertexLineage[1234].authoritativeIdentity = {};
  EXPECT_EQ(3U, gates_reporting(lineage_gates(unauthorized, sphere_source_faces()),
                                "MissingCertifiedAuthoritativeIdentity"));
}

// On the sphere chain output, quad 100's stitch hash set to zero, then its
// authoritative hash set to zero instead, is refused by every gate as
// UnsetCertifiedQuadCycleHash. Both hashes were nonzero and the untampered
// output passes. Fails if a gate accepts an unset certified hash.
TEST(CertifiedLineageGates, RejectAnUnsetCycleHashOnSphereChainOutput) {
  auto mesh = sphere_chain_mesh_copy();
  ASSERT_GT(mesh.quadLineage.size(), 100U);
  ASSERT_EQ(3U, gates_reporting(lineage_gates(mesh, sphere_source_faces()), ""));
  ASSERT_NE(0U, mesh.quadLineage[100].canonicalStitchCycleHash);
  ASSERT_NE(0U, mesh.quadLineage[100].canonicalAuthoritativeCycleHash);
  auto stitchUnset = mesh;
  stitchUnset.quadLineage[100].canonicalStitchCycleHash = 0U;
  EXPECT_EQ(3U, gates_reporting(lineage_gates(stitchUnset, sphere_source_faces()),
                                "UnsetCertifiedQuadCycleHash"));
  auto authoritativeUnset = mesh;
  authoritativeUnset.quadLineage[100].canonicalAuthoritativeCycleHash = 0U;
  EXPECT_EQ(3U, gates_reporting(lineage_gates(authoritativeUnset, sphere_source_faces()),
                                "UnsetCertifiedQuadCycleHash"));
}

// On the sphere chain output, every gate refuses as
// CertifiedQuadCycleHashMismatch: quad 100's stitch hash plus one (still
// nonzero), its authoritative hash plus one, and, with both hashes kept, a
// still-valid stitch identity of quad 100's first corner whose values were
// changed after hashing. Fails if a gate accepts a stored hash that is not
// the recomputation from the stored corner identities.
TEST(CertifiedLineageGates, RejectAMismatchedCycleHashOnSphereChainOutput) {
  auto mesh = sphere_chain_mesh_copy();
  ASSERT_GT(mesh.quadLineage.size(), 100U);
  ASSERT_EQ(3U, gates_reporting(lineage_gates(mesh, sphere_source_faces()), ""));
  auto stitchWrong = mesh;
  stitchWrong.quadLineage[100].canonicalStitchCycleHash += 1U;
  ASSERT_NE(0U, stitchWrong.quadLineage[100].canonicalStitchCycleHash);
  EXPECT_EQ(3U, gates_reporting(lineage_gates(stitchWrong, sphere_source_faces()),
                                "CertifiedQuadCycleHashMismatch"));
  auto authoritativeWrong = mesh;
  authoritativeWrong.quadLineage[100].canonicalAuthoritativeCycleHash += 1U;
  ASSERT_NE(0U, authoritativeWrong.quadLineage[100].canonicalAuthoritativeCycleHash);
  EXPECT_EQ(3U, gates_reporting(lineage_gates(authoritativeWrong, sphere_source_faces()),
                                "CertifiedQuadCycleHashMismatch"));
  auto identityMoved = mesh;
  ASSERT_EQ(4U, identityMoved.quads[100].size());
  auto &identity =
      identityMoved.vertexLineage[static_cast<std::size_t>(identityMoved.quads[100][0])]
          .stitchIdentity;
  ASSERT_EQ(2U, identity.canonical.values.size());
  identity.canonical.values[1] += 1000000;
  ASSERT_TRUE(identity.valid());
  EXPECT_EQ(3U, gates_reporting(lineage_gates(identityMoved, sphere_source_faces()),
                                "CertifiedQuadCycleHashMismatch"));
}

// On the sphere chain output, quad 100 with a corner that is no output vertex
// id is refused by every gate as UnresolvedCertifiedQuadCorner. Fails if a
// gate hashes or skips a corner it cannot resolve.
TEST(CertifiedLineageGates, RejectAnUnresolvedCornerOnSphereChainOutput) {
  auto mesh = sphere_chain_mesh_copy();
  ASSERT_GT(mesh.quads.size(), 100U);
  ASSERT_EQ(3U, gates_reporting(lineage_gates(mesh, sphere_source_faces()), ""));
  ASSERT_EQ(mesh.vertices.end(), std::find(mesh.vertices.begin(), mesh.vertices.end(), -5));
  mesh.quads[100][2] = -5;
  EXPECT_EQ(3U, gates_reporting(lineage_gates(mesh, sphere_source_faces()),
                                "UnresolvedCertifiedQuadCorner"));
}

// Existing checks precede the certified ones. Each input below also has
// vertex 10's stitch identity invalid and quad 0's stitch hash unset, which
// alone every gate refuses as MissingCertifiedStitchIdentity; adding one
// earlier violation makes every applicable gate report that earlier reason:
// an invalid vertex lineage record (MissingOutputVertexLineage), an invalid
// quad lineage record (MissingOutputQuadLineage), two swapped record rows
// (OutputQuadLineageRowMismatch), a certified record without a region
// (QuadLineageRegionBackendMismatch) and a repeated (region, local quad)
// (DuplicateCertifiedRegionQuadLineage). On a certified quad that is solely
// a paired source-triangle boundary, without identities or hashes, the gates
// that reject paired output report PairedSourceTriangleBoundaryOutput and
// the diagnosing patch gate MissingCertifiedStitchIdentity. Fails if a
// certified check runs before, or hides, an existing one.
TEST(CertifiedLineageGates, ExistingChecksPrecedeTheCertifiedChecks) {
  auto base = sphere_chain_mesh_copy();
  ASSERT_GT(base.quadLineage.size(), 3U);
  ASSERT_GT(base.vertexLineage.size(), 10U);
  base.vertexLineage[10].stitchIdentity = {};
  base.quadLineage[0].canonicalStitchCycleHash = 0U;
  ASSERT_EQ(3U, gates_reporting(lineage_gates(base, sphere_source_faces()),
                                "MissingCertifiedStitchIdentity"));

  auto vertexInvalid = base;
  vertexInvalid.vertexLineage[5].outputVertex = -1;
  EXPECT_EQ(3U, gates_reporting(lineage_gates(vertexInvalid, sphere_source_faces()),
                                "MissingOutputVertexLineage"));
  auto quadInvalid = base;
  quadInvalid.quadLineage[3].operationLocalQuad = -1;
  EXPECT_EQ(3U, gates_reporting(lineage_gates(quadInvalid, sphere_source_faces()),
                                "MissingOutputQuadLineage"));
  auto swapped = base;
  std::swap(swapped.quadLineage[1].outputQuad, swapped.quadLineage[2].outputQuad);
  EXPECT_EQ(3U, gates_reporting(lineage_gates(swapped, sphere_source_faces()),
                                "OutputQuadLineageRowMismatch"));
  auto regionless = base;
  regionless.quadLineage[2].region = -1;
  EXPECT_EQ(3U, gates_reporting(lineage_gates(regionless, sphere_source_faces()),
                                "QuadLineageRegionBackendMismatch"));
  auto repeated = base;
  repeated.quadLineage[2].region = repeated.quadLineage[1].region;
  repeated.quadLineage[2].operationLocalQuad = repeated.quadLineage[1].operationLocalQuad;
  EXPECT_EQ(3U, gates_reporting(lineage_gates(repeated, sphere_source_faces()),
                                "DuplicateCertifiedRegionQuadLineage"));

  const auto paired = paired_certified_quad();
  const auto results = lineage_gates(paired.mesh, paired.F);
  for (const auto &result : results) {
    EXPECT_TRUE(result.allVerticesMapped);
    EXPECT_TRUE(result.allQuadsMapped);
    EXPECT_TRUE(result.solelyPairedSourceTriangleBoundaries);
    EXPECT_FALSE(result.valid);
  }
  EXPECT_EQ("PairedSourceTriangleBoundaryOutput", results[0].failure);
  EXPECT_EQ("PairedSourceTriangleBoundaryOutput", results[1].failure);
  EXPECT_EQ("MissingCertifiedStitchIdentity", results[2].failure);
}

// The certified checks report in their defined order on the sphere chain
// output: every vertex before any quad, and at one vertex the stitch identity
// before the authoritative one; quads in row order, and within one quad its
// corners, then unset hashes, then mismatched hashes. Pairs of violations:
// - vertex 9's stitch invalid and quad 0's hash unset: stitch identity;
// - vertex 5's authoritative invalid and vertex 9's stitch invalid: the
//   authoritative identity of the earlier vertex;
// - vertex 7's stitch and authoritative both invalid: stitch identity;
// - quad 0's hash mismatched and quad 1's unset: mismatch;
// - quad 2's stitch hash unset and authoritative mismatched: unset;
// - quad 3's corner unresolved and its hash mismatched: unresolved.
// Fails if any check runs out of that order.
TEST(CertifiedLineageGates, CertifiedChecksReportInTheirDefinedOrder) {
  const auto base = sphere_chain_mesh_copy();
  ASSERT_GT(base.quadLineage.size(), 3U);
  ASSERT_GT(base.vertexLineage.size(), 9U);
  ASSERT_EQ(3U, gates_reporting(lineage_gates(base, sphere_source_faces()), ""));
  const auto expect = [](const directional::geometry::PureQuadMesh &mesh,
                         const std::string &failure) {
    EXPECT_EQ(3U, gates_reporting(lineage_gates(mesh, sphere_source_faces()), failure))
        << failure;
  };
  auto vertexBeforeQuad = base;
  vertexBeforeQuad.vertexLineage[9].stitchIdentity = {};
  vertexBeforeQuad.quadLineage[0].canonicalStitchCycleHash = 0U;
  expect(vertexBeforeQuad, "MissingCertifiedStitchIdentity");
  auto earlierVertex = base;
  earlierVertex.vertexLineage[5].authoritativeIdentity = {};
  earlierVertex.vertexLineage[9].stitchIdentity = {};
  expect(earlierVertex, "MissingCertifiedAuthoritativeIdentity");
  auto sameVertex = base;
  sameVertex.vertexLineage[7].stitchIdentity = {};
  sameVertex.vertexLineage[7].authoritativeIdentity = {};
  expect(sameVertex, "MissingCertifiedStitchIdentity");
  auto earlierQuad = base;
  earlierQuad.quadLineage[0].canonicalStitchCycleHash += 1U;
  earlierQuad.quadLineage[1].canonicalStitchCycleHash = 0U;
  ASSERT_NE(0U, earlierQuad.quadLineage[0].canonicalStitchCycleHash);
  expect(earlierQuad, "CertifiedQuadCycleHashMismatch");
  auto unsetBeforeMismatch = base;
  unsetBeforeMismatch.quadLineage[2].canonicalStitchCycleHash = 0U;
  unsetBeforeMismatch.quadLineage[2].canonicalAuthoritativeCycleHash += 1U;
  ASSERT_NE(0U, unsetBeforeMismatch.quadLineage[2].canonicalAuthoritativeCycleHash);
  expect(unsetBeforeMismatch, "UnsetCertifiedQuadCycleHash");
  auto cornerBeforeHash = base;
  cornerBeforeHash.quads[3][1] = -5;
  cornerBeforeHash.quadLineage[3].canonicalStitchCycleHash += 1U;
  expect(cornerBeforeHash, "UnresolvedCertifiedQuadCorner");
}

// The record checks keep their order (row, then region/backend coupling,
// then duplicate) when one input violates two of them, on the four-record
// fixture (a mesh of another backend) and on the sphere chain output:
// - two swapped rows and a certified record without a region: row;
// - a certified record without a region and a repeated (region, local quad):
//   coupling;
// - two swapped rows and a repeated (region, local quad): row.
// Fails if a later record check hides an earlier one.
TEST(CertifiedLineageGates, RecordChecksKeepTheirOrderUnderConflictingFields) {
  auto rowAndCoupling = region_quad_lineage();
  std::swap(rowAndCoupling[0].outputQuad, rowAndCoupling[1].outputQuad);
  rowAndCoupling[2].region = -1;
  expect_region_quad_lineage_rejected(rowAndCoupling, "OutputQuadLineageRowMismatch");
  auto couplingAndDuplicate = region_quad_lineage();
  couplingAndDuplicate[0].region = -1;
  couplingAndDuplicate[2].region = couplingAndDuplicate[1].region;
  couplingAndDuplicate[2].operationLocalQuad = couplingAndDuplicate[1].operationLocalQuad;
  expect_region_quad_lineage_rejected(couplingAndDuplicate, "QuadLineageRegionBackendMismatch");
  auto rowAndDuplicate = region_quad_lineage();
  std::swap(rowAndDuplicate[0].outputQuad, rowAndDuplicate[3].outputQuad);
  rowAndDuplicate[2].region = 0;
  expect_region_quad_lineage_rejected(rowAndDuplicate, "OutputQuadLineageRowMismatch");

  const auto base = sphere_chain_mesh_copy();
  ASSERT_GT(base.quadLineage.size(), 5U);
  ASSERT_EQ(3U, gates_reporting(lineage_gates(base, sphere_source_faces()), ""));
  auto chainRowAndCoupling = base;
  std::swap(chainRowAndCoupling.quadLineage[0].outputQuad,
            chainRowAndCoupling.quadLineage[1].outputQuad);
  chainRowAndCoupling.quadLineage[4].region = -1;
  EXPECT_EQ(3U, gates_reporting(lineage_gates(chainRowAndCoupling, sphere_source_faces()),
                                "OutputQuadLineageRowMismatch"));
  auto chainCouplingAndDuplicate = base;
  chainCouplingAndDuplicate.quadLineage[5].region = -1;
  chainCouplingAndDuplicate.quadLineage[2].region = chainCouplingAndDuplicate.quadLineage[1].region;
  chainCouplingAndDuplicate.quadLineage[2].operationLocalQuad =
      chainCouplingAndDuplicate.quadLineage[1].operationLocalQuad;
  EXPECT_EQ(3U, gates_reporting(lineage_gates(chainCouplingAndDuplicate, sphere_source_faces()),
                                "QuadLineageRegionBackendMismatch"));
  auto chainRowAndDuplicate = base;
  std::swap(chainRowAndDuplicate.quadLineage[3].outputQuad,
            chainRowAndDuplicate.quadLineage[4].outputQuad);
  chainRowAndDuplicate.quadLineage[2].region = chainRowAndDuplicate.quadLineage[1].region;
  chainRowAndDuplicate.quadLineage[2].operationLocalQuad =
      chainRowAndDuplicate.quadLineage[1].operationLocalQuad;
  EXPECT_EQ(3U, gates_reporting(lineage_gates(chainRowAndDuplicate, sphere_source_faces()),
                                "OutputQuadLineageRowMismatch"));
}

// Region -2, a negative region other than the -1 sentinel, is refused as
// QuadLineageRegionBackendMismatch by both gates under both branches of the
// coupling check: on the four-record fixture's Pattern record (which must be
// exactly -1) and its certified record (which must be nonnegative), and on
// a record of the sphere chain output. Fails if a gate treats any negative
// region as unset or accepts it on a certified record.
TEST(CertifiedLineageGates, RejectRegionMinusTwoUnderBothBranches) {
  using Backend = directional::geometry::PureQuadCompletionBackend;
  auto otherBackend = region_quad_lineage();
  ASSERT_EQ(Backend::Pattern, otherBackend[3].operation);
  otherBackend[3].region = -2;
  expect_region_quad_lineage_rejected(otherBackend, "QuadLineageRegionBackendMismatch");
  auto certified = region_quad_lineage();
  ASSERT_EQ(Backend::CertifiedRegionAssembly, certified[0].operation);
  certified[0].region = -2;
  expect_region_quad_lineage_rejected(certified, "QuadLineageRegionBackendMismatch");

  auto mesh = sphere_chain_mesh_copy();
  ASSERT_GT(mesh.quadLineage.size(), 100U);
  ASSERT_EQ(3U, gates_reporting(lineage_gates(mesh, sphere_source_faces()), ""));
  ASSERT_EQ(Backend::CertifiedRegionAssembly, mesh.quadLineage[100].operation);
  mesh.quadLineage[100].region = -2;
  EXPECT_EQ(3U, gates_reporting(lineage_gates(mesh, sphere_source_faces()),
                                "QuadLineageRegionBackendMismatch"));
}

// The certified checks apply only to a CertifiedRegionAssembly output mesh.
// The sphere chain output with every vertex identity cleared and every cycle
// hash zero is refused as MissingCertifiedStitchIdentity under its own
// backend, and passes every gate unchanged under each of the six other
// backends, as zero-hash output of those producers does today. Fails if the
// certified checks reach another backend or stop applying to their own.
TEST(CertifiedLineageGates, OtherBackendsSkipTheCertifiedChecks) {
  using Backend = directional::geometry::PureQuadCompletionBackend;
  auto mesh = sphere_chain_mesh_copy();
  ASSERT_EQ(5976U, mesh.vertexLineage.size());
  ASSERT_EQ(5974U, mesh.quadLineage.size());
  for (auto &lineage : mesh.vertexLineage) {
    lineage.stitchIdentity = {};
    lineage.authoritativeIdentity = {};
  }
  for (auto &record : mesh.quadLineage) {
    record.canonicalStitchCycleHash = 0U;
    record.canonicalAuthoritativeCycleHash = 0U;
  }
  ASSERT_EQ(Backend::CertifiedRegionAssembly, mesh.backend);
  EXPECT_EQ(3U, gates_reporting(lineage_gates(mesh, sphere_source_faces()),
                                "MissingCertifiedStitchIdentity"));
  const std::array<Backend, 6> others{Backend::ClosedForm,   Backend::TransitionTemplate,
                                      Backend::Pattern,      Backend::BoundedCombinatorial,
                                      Backend::PoleTemplate, Backend::SourceGridRecovery};
  std::size_t passing = 0U;
  for (const Backend backend : others) {
    mesh.backend = backend;
    const std::size_t accepted = gates_reporting(lineage_gates(mesh, sphere_source_faces()), "");
    EXPECT_EQ(3U, accepted) << static_cast<int>(backend);
    passing += accepted;
  }
  EXPECT_EQ(18U, passing);
}

// The sphere chain's input carries no rail: its network has no mandatory edge
// and its plan only Trace arcs, so the chain's refusal of non-Trace walk nodes
// never applies, and the chain completes every stage.
TEST(RegionQuadMeshChain, SphereChainInputHasNoMandatoryEdgeAndCompletes) {
  const auto &snapshots = prescribed_sphere_run().result.surfaceCellContext.productSnapshots;
  ASSERT_TRUE(snapshots.fieldAlignedCurveNetwork.has_value());
  ASSERT_TRUE(snapshots.globalTopologyPlan.has_value());
  EXPECT_TRUE(snapshots.fieldAlignedCurveNetwork->mandatory_edges().empty());
  const auto &arcs = snapshots.globalTopologyPlan->arcs();
  ASSERT_FALSE(arcs.empty());
  EXPECT_TRUE(std::all_of(arcs.begin(), arcs.end(), [](const auto &arc) {
    return arc.kind == directional::geometry::GlobalTopologyArcKind::Trace;
  }));
  const auto *chain = sphere_chain_products();
  ASSERT_NE(nullptr, chain);
  EXPECT_FALSE(chain->sides.empty());
  EXPECT_FALSE(chain->mesh.quads.empty());
}

// The shared coincidence threshold of a feature, worked out by hand from the triangle geometry:
// the terms are the longest edge, the least altitude and the feature norm, and the threshold is the
// smaller of 16384 eps length + 4 eps norm and 2^-20 altitude (eps is the binary64 epsilon).
TEST(CoincidenceFeatureThreshold, RoundingTermWinsForAUnitRightTriangle) {
  const double eps = std::numeric_limits<double>::epsilon();
  // Legs 1 and 1: longest edge sqrt(2), doubled area 1, altitude 1/sqrt(2); norm 1.
  const std::vector<std::array<Eigen::Vector3d, 3>> candidates{
      {Eigen::Vector3d(0.0, 0.0, 0.0), Eigen::Vector3d(1.0, 0.0, 0.0),
       Eigen::Vector3d(0.0, 1.0, 0.0)}};
  const double threshold =
      directional::geometry::surface_cell_tracing_detail::coincidence_feature_threshold(candidates,
                                                                                        1.0);
  EXPECT_NEAR(16384.0 * eps * std::sqrt(2.0) + 4.0 * eps, threshold, 1e-12 * threshold);
}

TEST(CoincidenceFeatureThreshold, AltitudeTermWinsForAThinTriangle) {
  // Edges 1 and 1e-9 at a right angle: longest edge 1, doubled area 1e-9, altitude 1e-9.
  const std::vector<std::array<Eigen::Vector3d, 3>> candidates{
      {Eigen::Vector3d(0.0, 0.0, 0.0), Eigen::Vector3d(1.0, 0.0, 0.0),
       Eigen::Vector3d(0.0, 1e-9, 0.0)}};
  const double threshold =
      directional::geometry::surface_cell_tracing_detail::coincidence_feature_threshold(candidates,
                                                                                        1.0);
  EXPECT_NEAR(std::ldexp(1.0, -20) * 1e-9, threshold, 1e-12 * threshold);
}

TEST(CoincidenceFeatureThreshold, MergesLongestEdgeAndLeastAltitudeOverCandidatesInAnyOrder) {
  const double eps = std::numeric_limits<double>::epsilon();
  // Triangle A: longest sqrt(2), altitude 1/sqrt(2). Triangle B (legs 4): longest 4 sqrt(2),
  // altitude 2 sqrt(2). Merged: longest 4 sqrt(2) (maximum), altitude 1/sqrt(2) (minimum).
  const std::array<Eigen::Vector3d, 3> a{Eigen::Vector3d(0.0, 0.0, 0.0),
                                         Eigen::Vector3d(1.0, 0.0, 0.0),
                                         Eigen::Vector3d(0.0, 1.0, 0.0)};
  const std::array<Eigen::Vector3d, 3> b{Eigen::Vector3d(0.0, 0.0, 0.0),
                                         Eigen::Vector3d(4.0, 0.0, 0.0),
                                         Eigen::Vector3d(0.0, 4.0, 0.0)};
  const double forward =
      directional::geometry::surface_cell_tracing_detail::coincidence_feature_threshold({a, b},
                                                                                        1.0);
  const double backward =
      directional::geometry::surface_cell_tracing_detail::coincidence_feature_threshold({b, a},
                                                                                        1.0);
  EXPECT_EQ(forward, backward);
  EXPECT_NEAR(16384.0 * eps * 4.0 * std::sqrt(2.0) + 4.0 * eps, forward, 1e-12 * forward);
}

TEST(CoincidenceFeatureThreshold, NoUsableCandidateKeepsOnlyTheNormTerm) {
  const double eps = std::numeric_limits<double>::epsilon();
  // A collinear candidate has no area and adds nothing: the threshold is the 4 eps norm term.
  const std::vector<std::array<Eigen::Vector3d, 3>> collinear{
      {Eigen::Vector3d(0.0, 0.0, 0.0), Eigen::Vector3d(1.0, 0.0, 0.0),
       Eigen::Vector3d(2.0, 0.0, 0.0)}};
  EXPECT_EQ(4.0 * eps * 2.0,
            directional::geometry::surface_cell_tracing_detail::coincidence_feature_threshold(
                collinear, 2.0));
  EXPECT_EQ(4.0 * eps * 2.0,
            directional::geometry::surface_cell_tracing_detail::coincidence_feature_threshold({},
                                                                                             2.0));
}

namespace {

// The torus run, whose regions each repeat a seam arc. Its plan and baseline are the snapshots
// the region chain consumes; the corner sides are built here from each walk, not by the field.
const FixtureRun &torus_bands_run() {
  static const FixtureRun run = run_fixture("torus");
  return run;
}

const directional::geometry::GlobalTopologyPlan &torus_bands_plan() {
  const auto &plan = torus_bands_run().result.surfaceCellContext.productSnapshots.globalTopologyPlan;
  if (!plan) throw std::runtime_error("torus run kept no topology plan");
  return *plan;
}

const directional::geometry::GlobalConformityBaselinePlan &torus_bands_baseline() {
  const auto &baseline =
      torus_bands_run().result.surfaceCellContext.productSnapshots.globalConformityBaseline;
  if (!baseline) throw std::runtime_error("torus run kept no conformity baseline");
  return *baseline;
}

directional::geometry::GlobalTopologyArcKind torus_arc_kind(
    const directional::authority::NetworkArcId arc) {
  for (const auto &candidate : torus_bands_plan().arcs()) {
    if (candidate.id.index() == arc.index()) return candidate.kind;
  }
  throw std::runtime_error("torus walk names an arc the plan does not have");
}

std::size_t as_count(const EInt &value) {
  return static_cast<std::size_t>(std::stoull(value.to_string()));
}

struct TorusBandInputs {
  std::vector<directional::geometry::RegionBoundarySchedule> schedules;
  std::vector<directional::geometry::RegionFillDomain> domains;
  std::vector<directional::geometry::RegionCornerSides> corners;
};

// Corner sides read from each band's own walk, the way the field defines them: a corner is a walk
// node where the arc kind changes, so a seam run begins or ends there, and its interior angle is two
// quarter turns. A side runs from one corner to the next; its count is the sum of its span counts.
std::vector<directional::geometry::RegionCornerSides> torus_corner_sides(
    const std::vector<directional::geometry::RegionBoundarySchedule> &schedules) {
  using directional::geometry::RegionBoundaryCorner;
  using directional::geometry::RegionCornerSide;
  std::vector<directional::geometry::RegionCornerSides> all;
  for (const auto &schedule : schedules) {
    const std::size_t n = schedule.sides.size();
    std::vector<std::size_t> starts;
    for (std::size_t i = 0U; i < n; ++i) {
      const auto before = torus_arc_kind(schedule.sides[(i + n - 1U) % n].arc.arc);
      if (torus_arc_kind(schedule.sides[i].arc.arc) != before) starts.push_back(i);
    }
    directional::geometry::RegionCornerSides sides{schedule.region, {}, {}};
    for (const std::size_t s : starts) {
      sides.corners.push_back(RegionBoundaryCorner{schedule.sides[s].startNode, s, 2});
    }
    for (std::size_t k = 0U; k < starts.size(); ++k) {
      const std::size_t first = starts[k];
      const std::size_t count = (starts[(k + 1U) % starts.size()] + n - first) % n;
      EInt total(0);
      for (std::size_t j = 0U; j < count; ++j) total += schedule.sides[(first + j) % n].spanCount;
      sides.sides.push_back(RegionCornerSide{first, count, total});
    }
    all.push_back(sides);
  }
  return all;
}

TorusBandInputs torus_band_inputs() {
  const auto inputs = fill_inputs_of(torus_bands_run());
  const auto fragments = build_fill_fragments(torus_bands_run());
  const auto *domains =
      std::get_if<std::vector<directional::geometry::RegionFillDomain>>(&fragments);
  if (!inputs || domains == nullptr) {
    throw std::runtime_error("torus bands: no schedules or fragments");
  }
  return TorusBandInputs{inputs->schedules, *domains, torus_corner_sides(inputs->schedules)};
}

std::vector<RegionFillTriangulationResult> torus_band_triangulations(
    const TorusBandInputs &inputs, const std::vector<directional::geometry::RegionCornerSides> &corners) {
  return directional::geometry::triangulate_region_fill_domains(
      torus_bands_plan(), torus_bands_baseline(), inputs.schedules,
      directional::geometry::RegionCornerSidesResult(corners), inputs.domains,
      directional::geometry::kRegionFillTriangulationWorkLimit);
}

// Boundary length of a band's walk, with its breakpoints: the sum of its side span counts.
std::size_t walk_boundary_length(const directional::geometry::RegionBoundarySchedule &schedule) {
  EInt total(0);
  for (const auto &side : schedule.sides) total += side.spanCount;
  return as_count(total);
}

// Interior breakpoints of a band's seam sides: each seam point is on both banks, so it is counted once
// per bank and appears as two triangulation vertices.
std::size_t seam_interior_breakpoints(const directional::geometry::RegionBoundarySchedule &schedule) {
  std::size_t count = 0U;
  for (const auto &side : schedule.sides) {
    if (torus_arc_kind(side.arc.arc) == directional::geometry::GlobalTopologyArcKind::Cut) {
      count += as_count(side.spanCount) - 1U;
    }
  }
  return count;
}

// Distinct end nodes of a band's seam sides: each is one source point on both banks.
std::size_t seam_endpoint_count(const directional::geometry::RegionBoundarySchedule &schedule) {
  std::set<std::pair<std::size_t, std::size_t>> nodes;
  for (const auto &side : schedule.sides) {
    if (torus_arc_kind(side.arc.arc) != directional::geometry::GlobalTopologyArcKind::Cut) continue;
    nodes.insert({side.startNode.index(), side.endNode.index()});
  }
  std::set<std::size_t> distinct;
  for (const auto &[from, to] : nodes) {
    distinct.insert(from);
    distinct.insert(to);
  }
  return distinct.size();
}

struct DiscCounts {
  std::size_t vertices = 0U;
  std::size_t edges = 0U;
  std::size_t faces = 0U;
  std::size_t boundaryEdges = 0U;
};

DiscCounts disc_counts(const RegionFillTriangulation &triangulation) {
  std::map<std::pair<std::size_t, std::size_t>, std::size_t> uses;
  for (const auto &triangle : triangulation.triangles) {
    for (std::size_t k = 0U; k < 3U; ++k) {
      const std::size_t a = triangle.vertices[k];
      const std::size_t b = triangle.vertices[(k + 1U) % 3U];
      ++uses[{std::min(a, b), std::max(a, b)}];
    }
  }
  DiscCounts counts;
  counts.vertices = triangulation.vertices.size();
  counts.edges = uses.size();
  counts.faces = triangulation.triangles.size();
  for (const auto &[edge, count] : uses) {
    (void)edge;
    if (count == 1U) ++counts.boundaryEdges;
  }
  return counts;
}

// Source points carried by exactly two triangulation vertices: the two banks of one seam point.
std::size_t coincident_vertex_pairs(const RegionFillTriangulation &triangulation) {
  std::map<directional::authority::ExactSourcePoint, std::size_t> copies;
  for (const auto &point : triangulation.vertices) ++copies[point];
  std::size_t pairs = 0U;
  for (const auto &[point, count] : copies) {
    (void)point;
    if (count == 2U) ++pairs;
  }
  return pairs;
}

// The breakpoints of every walk side, indexed by span and ordinal. A seam's two banks share a span,
// so the index keeps every entry; the logical side tells the banks apart.
struct SideBreakpoint {
  std::size_t side = 0U;
  EInt index;
};

std::multimap<std::pair<directional::geometry::ConformitySpanId, EInt>, SideBreakpoint>
banked_breakpoint_index(const directional::geometry::RegionBoundarySchedule &schedule,
                        const directional::geometry::RegionCornerSides &sides) {
  std::multimap<std::pair<directional::geometry::ConformitySpanId, EInt>, SideBreakpoint> index;
  for (std::size_t k = 0U; k < sides.sides.size(); ++k) {
    EInt offset(0);
    for (std::size_t t = 0U; t < sides.sides[k].scheduleSideCount; ++t) {
      const auto &walkSide =
          schedule.sides[(sides.sides[k].firstScheduleSide + t) % schedule.sides.size()];
      for (EInt ordinal(0); ordinal <= walkSide.spanCount; ordinal += EInt(1)) {
        index.emplace(std::pair{walkSide.span, ordinal},
                      SideBreakpoint{k, offset + (walkSide.alongSpan ? ordinal
                                                                     : walkSide.spanCount - ordinal)});
      }
      offset += walkSide.spanCount;
    }
  }
  return index;
}

// The square map of a band places each bank's breakpoints on their own logical side, at their own
// index: a seam breakpoint on one bank is never placed on the other bank's side.
void expect_breakpoints_on_own_sides(const directional::geometry::RegionBoundarySchedule &schedule,
                                     const directional::geometry::RegionCornerSides &sides,
                                     const RegionFillTriangulation &triangulation,
                                     const RegionSquareMap &map) {
  ASSERT_EQ(triangulation.vertices.size(), map.positions.size());
  const auto index = banked_breakpoint_index(schedule, sides);
  for (std::size_t b = 0U; b < triangulation.boundary.size(); ++b) {
    const auto &vertex = triangulation.boundary[b];
    const auto &p = map.positions[vertex.vertex];
    ASSERT_LT(vertex.side, 4U);
    if (vertex.corner) {
      EXPECT_TRUE(p == unit_corner(vertex.side)) << "corner " << b;
    }
    for (const auto &id : vertex.breakpoints) {
      const auto range = index.equal_range({id.span, id.exactOrdinal});
      std::size_t placed = 0U;
      const std::size_t entries = static_cast<std::size_t>(std::distance(range.first, range.second));
      EXPECT_GE(entries, 1U) << "breakpoint with no walk entry at boundary vertex " << b;
      for (auto found = range.first; found != range.second; ++found) {
        if (found->second.side != vertex.side) continue;
        ++placed;
        EXPECT_TRUE(p == along_unit_side(vertex.side,
                                         ENumber(found->second.index) /
                                             ENumber(sides.sides[vertex.side].count)))
            << "breakpoint at boundary vertex " << b;
      }
      // A breakpoint of the neighbouring side is placed there, at a corner vertex.
      if (placed == 0U) {
        EXPECT_TRUE(vertex.corner) << "boundary vertex " << b;
      }
      EXPECT_LE(placed, 1U) << "boundary vertex " << b;
    }
    const auto from = unit_corner(vertex.side);
    const auto to = unit_corner((vertex.side + 1U) % 4U);
    const ENumber t = to.x != from.x ? (p.x - from.x) / (to.x - from.x)
                                     : (p.y - from.y) / (to.y - from.y);
    EXPECT_TRUE(p == along_unit_side(vertex.side, t)) << "off its side: " << b;
  }
}

} // namespace

// Every walk side of a band's boundary carries its arc in the fragments: the darts of the ring edges
// are exactly the walk's darts, and each seam arc appears with both banks.
TEST(RegionFillTorusBands, FragmentDartsCarryEachBandsWalkWithBothBanksOfItsSeams) {
  const auto inputs = torus_band_inputs();
  ASSERT_EQ(4U, inputs.domains.size());
  for (std::size_t r = 0U; r < inputs.domains.size(); ++r) {
    std::set<directional::geometry::RegionFillDart> walk;
    for (const auto &side : inputs.schedules[r].sides) {
      walk.insert(directional::geometry::RegionFillDart{side.arc.arc, side.arc.orientation});
    }
    std::set<directional::geometry::RegionFillDart> carried;
    for (const auto &fragment : inputs.domains[r].fragments) {
      EXPECT_EQ(fragment.ring.size(), fragment.ringDarts.size()) << "band " << r;
      for (const auto &dart : fragment.ringDarts) {
        if (dart) carried.insert(*dart);
      }
    }
    EXPECT_EQ(walk, carried) << "band " << r;
    for (const auto &dart : walk) {
      if (torus_arc_kind(dart.arc) != directional::geometry::GlobalTopologyArcKind::Cut) continue;
      EXPECT_EQ(1U, walk.count(directional::geometry::RegionFillDart{
                        dart.arc, directional::authority::reverse_orientation(dart.orientation)}))
          << "seam of band " << r;
    }
  }
}

// Every band is a disc in its own vertices with one boundary cycle, whose length is its walk with
// breakpoints, and each seam point is two vertices.
TEST(RegionFillTorusBands, EveryBandTriangulatesToADiscWhoseBoundaryIsItsWalk) {
  const auto inputs = torus_band_inputs();
  const auto results = torus_band_triangulations(inputs, inputs.corners);
  ASSERT_EQ(4U, results.size());
  for (std::size_t r = 0U; r < results.size(); ++r) {
    const auto *triangulation = std::get_if<RegionFillTriangulation>(&results[r]);
    ASSERT_NE(nullptr, triangulation)
        << "band " << r << ": " << triangulation_failure_text(results[r]);
    const auto counts = disc_counts(*triangulation);
    EXPECT_EQ(1L, static_cast<long>(counts.vertices) - static_cast<long>(counts.edges) +
                      static_cast<long>(counts.faces))
        << "band " << r;
    EXPECT_EQ(counts.boundaryEdges, triangulation->boundary.size()) << "band " << r;
    EXPECT_EQ(walk_boundary_length(inputs.schedules[r]), triangulation->boundary.size())
        << "band " << r;
    EXPECT_EQ(seam_interior_breakpoints(inputs.schedules[r]) / 2U + seam_endpoint_count(inputs.schedules[r]),
              coincident_vertex_pairs(*triangulation))
        << "band " << r;
  }
}

// Hand counts, on the balanced schedule: the rails are shared rims, so each rail's 12 spans sum to 240
// (20 segments per span). Region 0 has one seam, arc 50, of length 13 on each bank: its boundary is
// 13 + 12 * 20 + 13 + 12 * 20 = 506 segments. Its two rails were 12 * 17 and 12 * 23 before the balance,
// a total of 480 that the balance keeps, so its boundary is unchanged. Its seam has 12 interior points per
// bank, which give 12 coincident pairs, and 2 end points, which give 2 more: 14 pairs. Region 1 has two
// seams, arcs 48 and 49, of length 10 on each bank, and 24 rail spans: its boundary is
// 4 * 10 + 24 * 20 = 520 segments. Before the balance its rail spans were 23 segments each, giving
// 2 * 23 + 12 * 23 + 10 * 23 + 40 = 592. Its seams have 9 interior points per bank, so 36 / 2 = 18 pairs;
// they share one end point, so there are 3 end points, and 18 + 3 = 21 pairs.
TEST(RegionFillTorusBands, SingleAndDoubleSeamBandsHaveTheHandCountedSizes) {
  const auto inputs = torus_band_inputs();
  const auto results = torus_band_triangulations(inputs, inputs.corners);
  const auto *single = std::get_if<RegionFillTriangulation>(&results[0]);
  const auto *twin = std::get_if<RegionFillTriangulation>(&results[1]);
  ASSERT_NE(nullptr, single) << triangulation_failure_text(results[0]);
  ASSERT_NE(nullptr, twin) << triangulation_failure_text(results[1]);
  EXPECT_EQ(506U, single->boundary.size());
  EXPECT_EQ(14U, coincident_vertex_pairs(*single));
  EXPECT_EQ(520U, twin->boundary.size());
  EXPECT_EQ(21U, coincident_vertex_pairs(*twin));
}

// The square map of every band places each bank's breakpoints on that bank's own side.
TEST(RegionFillTorusBands, EachBankOfASeamLiesOnItsOwnSideOfTheSquare) {
  const auto inputs = torus_band_inputs();
  const auto results = torus_band_triangulations(inputs, inputs.corners);
  ASSERT_EQ(4U, results.size());
  for (std::size_t r = 0U; r < results.size(); ++r) {
    const auto *triangulation = std::get_if<RegionFillTriangulation>(&results[r]);
    ASSERT_NE(nullptr, triangulation) << "band " << r;
    const auto map = directional::geometry::map_region_to_unit_square(
        inputs.schedules[r], inputs.corners[r], *triangulation, torus_bands_run().mesh.V);
    const auto *built = std::get_if<RegionSquareMap>(&map);
    ASSERT_NE(nullptr, built) << "band " << r;
    expect_breakpoints_on_own_sides(inputs.schedules[r], inputs.corners[r], *triangulation, *built);
  }
}

// A corner moved by one walk step onto another walk node: the triangulation accepts it, because it
// checks that a corner is a walk start point, not that the field turns there (that rule belongs to
// corner-side construction). The boundary is still the walk; only the corner's place on it moved.
TEST(RegionFillTorusBands, ACornerMovedByOneWalkStepIsAcceptedAsAWalkNode) {
  const auto inputs = torus_band_inputs();
  auto corners = inputs.corners;
  corners[0].corners[1].scheduleSide += 1U;
  const auto results = torus_band_triangulations(inputs, corners);
  const auto *moved = std::get_if<RegionFillTriangulation>(&results[0]);
  ASSERT_NE(nullptr, moved) << triangulation_failure_text(results[0]);
  EXPECT_NE(inputs.corners[0].corners[1].scheduleSide, corners[0].corners[1].scheduleSide);
  EXPECT_EQ(506U, moved->boundary.size());
}

namespace {

// The cylinder with chained rim schedules, the rim-and-seam fixture of the rail tests.
const FixtureRun &run_fixture_chained_cylinder() {
  static const FixtureRun run = run_fixture("cylinder", true);
  return run;
}

// The torus with chained rim schedules, so the pipeline keeps the rail facts of its run. The
// perturbed run turns the uploaded field by up to 15 degrees.
const FixtureRun &torus_rail_run(const bool perturbed) {
  static const FixtureRun uploaded = run_fixture("torus", true);
  static const FixtureRun turned = run_fixture("torus", true, 15.0);
  return perturbed ? turned : uploaded;
}

const directional::geometry::RailCornerFacts &rail_facts_of(const FixtureRun &run) {
  const auto &facts = run.result.surfaceCellContext.productSnapshots.railCorners;
  if (!facts) throw std::runtime_error("chained run kept no rail facts");
  return *facts;
}

const directional::geometry::FieldAlignedCurveNetwork &network_of(const FixtureRun &run) {
  const auto &network = run.result.surfaceCellContext.productSnapshots.fieldAlignedCurveNetwork;
  if (!network) throw std::runtime_error("run kept no field-aligned network");
  return *network;
}

std::vector<directional::geometry::RegionBoundarySchedule> schedules_of(const FixtureRun &run) {
  const auto &snapshots = run.result.surfaceCellContext.productSnapshots;
  const auto built = directional::geometry::build_region_boundary_schedules(
      *snapshots.globalTopologyPlan, *snapshots.globalConformityBaseline);
  const auto *schedules =
      std::get_if<std::vector<directional::geometry::RegionBoundarySchedule>>(&built);
  if (schedules == nullptr) throw std::runtime_error("torus run gave no schedules");
  return *schedules;
}

directional::geometry::RegionCornerSidesResult rail_corner_sides(
    const FixtureRun &run, const std::optional<directional::geometry::RailCornerFacts> &facts) {
  const auto &snapshots = run.result.surfaceCellContext.productSnapshots;
  return directional::geometry::build_region_corner_sides(
      *snapshots.globalTopologyPlan, network_of(run), schedules_of(run), facts);
}

// For each source vertex on a hard-feature rail, the two source vertices its rail edges reach.
std::map<std::size_t, std::vector<std::size_t>> rail_neighbours(const FixtureRun &run) {
  const auto &network = network_of(run);
  std::map<std::size_t, std::size_t> vertexOfNode;
  for (const auto &node : network.nodes()) {
    vertexOfNode[node.id.index()] = node.sourceVertex.index();
  }
  std::map<std::size_t, std::vector<std::size_t>> neighbours;
  for (const auto &edge : network.mandatory_edges()) {
    if (edge.kind != directional::geometry::SurfaceCellRailKind::HardFeature) continue;
    const std::size_t first = vertexOfNode.at(edge.firstNode.index());
    const std::size_t second = vertexOfNode.at(edge.secondNode.index());
    neighbours[first].push_back(second);
    neighbours[second].push_back(first);
  }
  return neighbours;
}

std::size_t node_of_vertex(const FixtureRun &run, const std::size_t vertex) {
  for (const auto &node : network_of(run).nodes()) {
    if (node.sourceVertex.index() == vertex) return node.id.index();
  }
  throw std::runtime_error("no network node on the vertex");
}

// The corner-sides outcome as text: "accepted", or the refusal reason with its region and side.
std::string corner_sides_outcome(const directional::geometry::RegionCornerSidesResult &sides) {
  const auto *failure = std::get_if<directional::geometry::RegionCornerSidesFailure>(&sides);
  if (failure == nullptr) return "accepted";
  std::string text = directional::geometry::region_corner_sides_failure_reason_name(failure->reason);
  if (failure->region) text += " region " + std::to_string(failure->region->index());
  if (failure->scheduleSide) text += " side " + std::to_string(*failure->scheduleSide);
  return text;
}

directional::authority::SourceVertexId vertex_id(const FixtureRun &run, const std::size_t index) {
  return directional::authority::SourceVertexId::from_index(
             static_cast<std::int64_t>(index), static_cast<std::size_t>(run.mesh.V.rows()))
      .value();
}

std::set<std::size_t> indices_of(const std::vector<directional::authority::SourceVertexId> &ids) {
  std::set<std::size_t> indices;
  for (const auto &id : ids) indices.insert(id.index());
  return indices;
}

} // namespace

TEST(RailCornerSides, RailVerticesAreStraightForBothFieldsAndBendAtEveryVertex) {
  for (const bool perturbed : {false, true}) {
    SCOPED_TRACE(perturbed ? "perturbed field" : "uploaded field");
    const FixtureRun &run = torus_rail_run(perturbed);
    const auto &facts = rail_facts_of(run);
    const auto fieldCorners = indices_of(facts.fieldCornerVertices);
    const auto features = indices_of(facts.featureVertices);
    const auto singular = indices_of(facts.singularVertices);
    const auto neighbours = rail_neighbours(run);
    ASSERT_FALSE(neighbours.empty());
    const Eigen::MatrixXd &V = run.mesh.V;
    for (const auto &[vertex, reached] : neighbours) {
      SCOPED_TRACE("rail vertex " + std::to_string(vertex));
      ASSERT_EQ(2U, reached.size());
      EXPECT_EQ(0U, fieldCorners.count(vertex));
      EXPECT_EQ(0U, features.count(vertex));
      EXPECT_EQ(0U, singular.count(vertex));
      // The rail bends at this vertex: its two edges leave it well short of a straight line.
      const Eigen::Vector3d p = V.row(vertex).transpose();
      const Eigen::Vector3d toFirst = V.row(reached[0]).transpose() - p;
      const Eigen::Vector3d toSecond = V.row(reached[1]).transpose() - p;
      const double bend = std::numbers::pi - std::acos(std::clamp(
                              toFirst.normalized().dot(toSecond.normalized()), -1.0, 1.0));
      EXPECT_GE(bend, 20.0 * std::numbers::pi / 180.0);
    }
  }
}

TEST(RailCornerSides, EveryTorusBandReadsItsFourCornersFromTheField) {
  for (const bool perturbed : {false, true}) {
    SCOPED_TRACE(perturbed ? "perturbed field" : "uploaded field");
    const FixtureRun &run = torus_rail_run(perturbed);
    const auto rails = rail_neighbours(run);
    const auto sides = rail_corner_sides(run, rail_facts_of(run));
    const auto *regions = std::get_if<std::vector<directional::geometry::RegionCornerSides>>(&sides);
    ASSERT_NE(nullptr, regions) << corner_sides_outcome(sides);
    EXPECT_EQ(4U, regions->size());
    for (const auto &region : *regions) {
      EXPECT_EQ(4U, region.corners.size());
      int turning = 0;
      for (const auto &corner : region.corners) {
        turning += 2 - corner.quarterTurns;
        EXPECT_EQ(1, corner.quarterTurns);
      }
      EXPECT_EQ(4, turning);
    }
  }
}

namespace {

// Nodes of the plan that are cut junctions: exactly two incidences, both cut arcs, and no
// network node. Each names the source vertex its two cut edges share.
std::map<std::size_t, std::size_t> cut_junction_vertices(const FixtureRun &run) {
  const auto &plan = *run.result.surfaceCellContext.productSnapshots.globalTopologyPlan;
  const auto network = network_of(run).nodes();
  std::set<std::size_t> networkNodes;
  for (const auto &node : network) networkNodes.insert(node.id.index());
  const auto arc_of = [&plan](const directional::authority::NetworkArcId id) {
    for (const auto &arc : plan.arcs()) {
      if (arc.id == id) return &arc;
    }
    throw std::runtime_error("rotation names an arc the plan does not have");
  };
  std::map<std::size_t, std::size_t> junctions;
  for (const auto &rotation : plan.rotation_system()) {
    if (networkNodes.count(rotation.node.index()) != 0U) continue;
    if (rotation.counterClockwise.size() != 2U) continue;
    const auto *first = arc_of(rotation.counterClockwise[0].arc);
    const auto *second = arc_of(rotation.counterClockwise[1].arc);
    if (first->kind != directional::geometry::GlobalTopologyArcKind::Cut ||
        second->kind != directional::geometry::GlobalTopologyArcKind::Cut ||
        !first->cutEdge || !second->cutEdge) {
      continue;
    }
    const std::set<std::size_t> ends{first->cutEdge->first().index(), first->cutEdge->second().index()};
    std::optional<std::size_t> shared;
    int count = 0;
    for (const std::size_t end : {second->cutEdge->first().index(), second->cutEdge->second().index()}) {
      if (ends.count(end) != 0U) {
        shared = end;
        ++count;
      }
    }
    if (count == 1 && shared) junctions[rotation.node.index()] = *shared;
  }
  return junctions;
}

} // namespace

namespace {

// A renumbered copy of the torus: vertex i moves to vertex[i], each original face's
// corners are cyclically rotated by rotation[face], and row r of the faces is original
// face faceOrder[r]. The copies are the shuffles of CLAUDE_mk_variants.py, seeds 1 and 3.
struct TorusRenumbering {
  std::vector<int> vertex;
  std::vector<int> rotation;
  std::vector<int> faceOrder;
};

// Renumbered torus 1: the copy written by the seeded shuffle, in the same order.
const TorusRenumbering &torus_renumbering_1() {
  static const TorusRenumbering copy{
    {
      67, 35, 51, 25, 4, 16, 2, 68, 10, 45, 70, 12, 23, 19, 69, 18, 22, 5, 3, 30, 54, 39, 9, 40,
      55, 36, 21, 29, 11, 7, 58, 61, 50, 47, 33, 41, 56, 13, 59, 52, 34, 42, 43, 65, 20, 62, 37,
      14, 46, 71, 28, 44, 0, 49, 64, 38, 27, 24, 53, 66, 1, 31, 6, 26, 48, 60, 57, 63, 15, 32, 8,
      17},
    {
      2, 0, 1, 0, 2, 1, 1, 2, 0, 1, 2, 2, 2, 2, 1, 0, 1, 2, 2, 0, 0, 2, 1, 1, 1, 2, 0, 1, 0, 1, 2,
      2, 2, 2, 1, 2, 0, 0, 2, 0, 0, 0, 2, 2, 0, 1, 2, 1, 2, 1, 1, 1, 2, 2, 2, 2, 0, 1, 2, 2, 0, 2,
      2, 0, 1, 0, 1, 1, 2, 2, 0, 2, 1, 1, 1, 1, 1, 0, 2, 2, 2, 2, 1, 1, 2, 0, 0, 2, 0, 2, 2, 0, 0,
      2, 1, 0, 2, 0, 0, 0, 1, 0, 1, 0, 1, 0, 2, 0, 1, 1, 0, 0, 0, 1, 2, 0, 2, 1, 2, 2, 1, 1, 2, 1,
      1, 1, 0, 0, 1, 1, 1, 1, 0, 1, 0, 1, 2, 2, 0, 2, 1, 0, 0, 0},
    {
      11, 81, 89, 77, 117, 52, 0, 33, 45, 119, 127, 118, 14, 136, 28, 22, 103, 50, 42, 30, 29, 40,
      19, 3, 113, 130, 59, 100, 68, 66, 102, 91, 133, 74, 122, 35, 88, 31, 47, 60, 18, 135, 70, 80,
      23, 110, 111, 116, 131, 97, 108, 84, 61, 69, 10, 8, 5, 87, 46, 96, 128, 67, 83, 62, 93, 134,
      92, 34, 105, 54, 43, 17, 78, 94, 139, 98, 36, 51, 140, 2, 85, 64, 142, 49, 13, 63, 24, 106,
      55, 86, 73, 26, 12, 44, 25, 48, 107, 65, 79, 90, 99, 21, 58, 125, 124, 104, 75, 4, 71, 1,
      126, 32, 72, 53, 20, 95, 38, 121, 120, 138, 141, 39, 6, 112, 27, 123, 16, 76, 15, 137, 82,
      143, 7, 57, 115, 132, 56, 109, 129, 114, 41, 9, 37, 101}
  };
  return copy;
}

// Renumbered torus 3: the copy written by the seeded shuffle, in the same order.
const TorusRenumbering &torus_renumbering_3() {
  static const TorusRenumbering copy{
    {
      41, 50, 44, 49, 57, 68, 7, 26, 59, 5, 36, 18, 55, 39, 23, 29, 64, 70, 22, 48, 20, 13, 21, 31,
      6, 15, 43, 38, 3, 11, 32, 66, 28, 56, 27, 46, 54, 17, 65, 19, 2, 37, 10, 4, 42, 0, 24, 63,
      51, 52, 61, 9, 40, 25, 58, 62, 53, 34, 71, 45, 12, 14, 35, 33, 67, 1, 8, 60, 47, 16, 69, 30},
    {
      2, 2, 0, 2, 2, 1, 1, 0, 0, 1, 2, 1, 0, 1, 0, 1, 0, 0, 1, 1, 1, 0, 0, 2, 2, 0, 1, 2, 2, 1, 2,
      1, 2, 0, 0, 1, 0, 0, 0, 2, 2, 0, 0, 1, 1, 2, 1, 0, 2, 0, 1, 1, 1, 0, 1, 1, 1, 2, 1, 2, 2, 2,
      2, 0, 2, 2, 1, 1, 2, 2, 2, 0, 1, 1, 1, 2, 1, 2, 1, 0, 1, 2, 1, 0, 1, 2, 2, 2, 0, 0, 2, 2, 1,
      1, 1, 2, 1, 2, 2, 1, 2, 1, 0, 2, 0, 2, 0, 1, 1, 2, 1, 1, 2, 2, 1, 0, 1, 0, 1, 1, 2, 1, 1, 1,
      0, 0, 2, 2, 2, 0, 1, 2, 0, 2, 1, 0, 1, 0, 2, 1, 2, 2, 0, 0},
    {
      133, 106, 109, 92, 11, 40, 13, 23, 9, 104, 47, 32, 130, 73, 77, 18, 100, 138, 83, 67, 49, 35,
      87, 76, 124, 110, 26, 24, 88, 33, 93, 27, 45, 42, 41, 63, 74, 129, 78, 98, 56, 17, 142, 122,
      128, 54, 70, 12, 14, 22, 62, 50, 51, 140, 111, 117, 123, 68, 7, 39, 89, 60, 3, 113, 2, 132,
      38, 64, 21, 96, 97, 1, 6, 94, 99, 95, 90, 5, 31, 15, 137, 118, 131, 29, 126, 134, 36, 114,
      84, 58, 102, 28, 91, 127, 136, 65, 120, 61, 0, 25, 19, 121, 4, 52, 72, 107, 135, 116, 81,
      119, 59, 34, 108, 101, 66, 37, 53, 16, 75, 44, 79, 125, 10, 143, 105, 103, 139, 71, 46, 80,
      48, 8, 30, 141, 69, 115, 55, 86, 20, 43, 112, 57, 85, 82}
  };
  return copy;
}

// The torus of the committed fixture under a renumbering. Positions and the raw field
// are the same; only the numbering moves. The field rows move with their faces.
FixtureRun run_renumbered_torus(const TorusRenumbering &copy) {
  directional::TriMesh source;
  const auto stem = directional::tests::benchmark_fixture_path("milestone-g/torus");
  if (!directional::readOBJ(stem.string() + ".obj", source)) {
    throw std::runtime_error("Failed to read fixture torus");
  }
  std::ifstream stream(stem.string() + ".rawfield");
  int degree = 0;
  int faces = 0;
  if (!(stream >> degree >> faces) || degree != 4 || faces != source.F.rows()) {
    throw std::runtime_error("Invalid rawfield for torus");
  }
  Eigen::MatrixXd raw(faces, 12);
  for (int face = 0; face < faces; ++face) {
    for (int column = 0; column < 12; ++column) stream >> raw(face, column);
  }
  const auto vertices = static_cast<int>(source.V.rows());
  if (static_cast<int>(copy.vertex.size()) != vertices ||
      static_cast<int>(copy.rotation.size()) != faces ||
      static_cast<int>(copy.faceOrder.size()) != faces) {
    throw std::runtime_error("Renumbering does not cover the torus");
  }
  Eigen::MatrixXd renumberedV(vertices, 3);
  for (int old = 0; old < vertices; ++old) {
    renumberedV.row(copy.vertex[static_cast<std::size_t>(old)]) = source.V.row(old);
  }
  Eigen::MatrixXi renumberedF(faces, 3);
  Eigen::MatrixXd renumberedRaw(faces, 12);
  for (int row = 0; row < faces; ++row) {
    const auto original = static_cast<std::size_t>(copy.faceOrder[static_cast<std::size_t>(row)]);
    const int turn = copy.rotation[original];
    for (int corner = 0; corner < 3; ++corner) {
      renumberedF(row, corner) = copy.vertex[static_cast<std::size_t>(
          source.F(static_cast<int>(original), (corner + turn) % 3))];
    }
    renumberedRaw.row(row) = raw.row(static_cast<int>(original));
  }
  FixtureRun run;
  run.mesh.set_mesh(renumberedV, renumberedF);
  run.result = directional::pipeline::remesh_from_raw_cross_field(
      run.mesh.V, run.mesh.F, renumberedRaw, surface_cell_options(-1));
  return run;
}

// Angle of each vertex round the torus axis. The axis is the direction of least variance of
// the vertices, the major circle lies in the other two.
std::vector<double> torus_major_angles(const Eigen::MatrixXd &V) {
  const Eigen::RowVector3d centre = V.colwise().mean();
  const Eigen::MatrixXd X = V.rowwise() - centre;
  const Eigen::Matrix3d covariance = X.transpose() * X / static_cast<double>(V.rows());
  const Eigen::SelfAdjointEigenSolver<Eigen::Matrix3d> solver(covariance);
  const Eigen::Vector3d e1 = solver.eigenvectors().col(2);
  const Eigen::Vector3d e2 = solver.eigenvectors().col(1);
  std::vector<double> angles;
  for (Eigen::Index v = 0; v < X.rows(); ++v) {
    const Eigen::Vector3d p = X.row(v).transpose();
    angles.push_back(std::atan2(p.dot(e2), p.dot(e1)));
  }
  return angles;
}

double angular_gap(const double a, const double b) {
  const double full = 2.0 * std::numbers::pi;
  const double difference = std::fmod(std::fabs(a - b), full);
  return std::min(difference, full - difference);
}

// Ends of the cut arcs of a run: each maximal path of cut edges whose inner vertices are not
// rail vertices, as the pair of rail vertices it joins (smaller index first).
std::vector<std::pair<std::size_t, std::size_t>> cut_arc_ends(const FixtureRun &run) {
  const auto &graph = run.result.surfaceCellContext.productSnapshots.surfaceCutGraph;
  if (!graph) throw std::runtime_error("run kept no cut graph");
  std::set<std::size_t> rails;
  for (const auto &edge : network_of(run).mandatory_edges()) {
    rails.insert(edge.sourceEdge.first().index());
    rails.insert(edge.sourceEdge.second().index());
  }
  std::map<std::size_t, std::vector<std::size_t>> adjacency;
  for (const auto &edge : graph->cut_edges()) {
    adjacency[edge.first().index()].push_back(edge.second().index());
    adjacency[edge.second().index()].push_back(edge.first().index());
  }
  std::vector<std::pair<std::size_t, std::size_t>> arcs;
  for (const auto &[start, neighbours] : adjacency) {
    if (rails.count(start) == 0U) continue;
    for (const std::size_t first : neighbours) {
      std::size_t previous = start;
      std::size_t current = first;
      while (rails.count(current) == 0U) {
        const auto &next = adjacency.at(current);
        const std::size_t step = next[0] == previous ? next[1] : next[0];
        previous = current;
        current = step;
      }
      if (start < current) arcs.push_back({start, current});
    }
  }
  return arcs;
}

// A produced renumbered torus has four cut arcs, one per strip, and each arc's two rail ends
// lie at the same angle round the torus: the cut runs along a meridian, not slantwise.
void expect_cut_arcs_stay_on_their_ring_position(const FixtureRun &run) {
  ASSERT_TRUE(run.result.is_produced())
      << run.result.diagnostics.terminalFailureStage << " "
      << run.result.diagnostics.terminalFailureCode;
  const auto arcs = cut_arc_ends(run);
  ASSERT_EQ(4U, arcs.size());
  const auto angles = torus_major_angles(run.mesh.V);
  for (const auto &[start, end] : arcs) {
    EXPECT_LT(angular_gap(angles[start], angles[end]), 1e-6)
        << "cut arc " << start << " to " << end << " drifts round the ring";
  }
}

} // namespace

// Renumbered torus, seed 1: its cut arcs end on the same ring position.
TEST(TorusCutRule, RenumberedTorusOneCutArcsEndOnTheSameRingPosition) {
  expect_cut_arcs_stay_on_their_ring_position(run_renumbered_torus(torus_renumbering_1()));
}

// Renumbered torus, seed 3: refused before the shortest-arc rule; now produced, with the
// same ring positions.
TEST(TorusCutRule, RenumberedTorusThreeIsProducedWithCutArcsOnTheSameRingPosition) {
  expect_cut_arcs_stay_on_their_ring_position(run_renumbered_torus(torus_renumbering_3()));
}

TEST(RailCornerSides, WithoutRailFactsARailNodeIsRefusedAsBefore) {
  const auto sides = rail_corner_sides(torus_rail_run(false), std::nullopt);
  const auto *failure = std::get_if<directional::geometry::RegionCornerSidesFailure>(&sides);
  ASSERT_NE(nullptr, failure);
  EXPECT_EQ(directional::geometry::RegionCornerSidesFailureReason::UnsupportedArcKind,
            failure->reason);
}

TEST(RailCornerSides, AFieldCornerOrFeatureVertexOnARailNodeIsRefusedWithItsReason) {
  const FixtureRun &run = torus_rail_run(false);
  const std::size_t vertex = rail_neighbours(run).begin()->first;
  for (const bool feature : {false, true}) {
    SCOPED_TRACE(feature ? "feature vertex" : "field corner");
    auto facts = rail_facts_of(run);
    (feature ? facts.featureVertices : facts.fieldCornerVertices)
        .push_back(vertex_id(run, vertex));
    const auto sides = rail_corner_sides(run, facts);
    const auto *failure = std::get_if<directional::geometry::RegionCornerSidesFailure>(&sides);
    ASSERT_NE(nullptr, failure);
    EXPECT_EQ(feature ? directional::geometry::RegionCornerSidesFailureReason::RailNodeFeatureVertex
                      : directional::geometry::RegionCornerSidesFailureReason::RailNodeFieldCorner,
              failure->reason);
    EXPECT_TRUE(failure->region.has_value());
  }
}

TEST(RailCornerSides, SingularVerticesAreKeyedByVertexNotByNodeIndex) {
  const FixtureRun &run = torus_rail_run(false);
  const auto neighbours = rail_neighbours(run);
  // A rail node whose node index is a vertex index that no rail uses. Naming that number as a
  // singular vertex must not refuse the rail node; naming its vertex must.
  // The sampled number must also not be the vertex of a cut junction, which is refused for good.
  std::set<std::size_t> junctionVertices;
  for (const auto &[junctionNode, junctionVertex] : cut_junction_vertices(run)) {
    (void)junctionNode;
    junctionVertices.insert(junctionVertex);
  }
  std::optional<std::size_t> rail;
  for (const auto &[vertex, reached] : neighbours) {
    (void)reached;
    const std::size_t node = node_of_vertex(run, vertex);
    if (node != vertex && neighbours.count(node) == 0U && junctionVertices.count(node) == 0U) {
      rail = vertex;
      break;
    }
  }
  ASSERT_TRUE(rail.has_value());
  auto facts = rail_facts_of(run);
  facts.singularVertices = {vertex_id(run, node_of_vertex(run, *rail))};
  const auto accepted = rail_corner_sides(run, facts);
  EXPECT_TRUE(std::holds_alternative<std::vector<directional::geometry::RegionCornerSides>>(accepted))
      << corner_sides_outcome(accepted);
  facts.singularVertices = {vertex_id(run, *rail)};
  const auto sides = rail_corner_sides(run, facts);
  const auto *failure = std::get_if<directional::geometry::RegionCornerSidesFailure>(&sides);
  ASSERT_NE(nullptr, failure);
  EXPECT_EQ(directional::geometry::RegionCornerSidesFailureReason::RailNodeSingularVertex,
            failure->reason);
}

TEST(RailCornerSides, ACutJunctionIsStraightSoTheDoubleSeamBandsHaveNoCornerThere) {
  const FixtureRun &run = torus_rail_run(false);
  const auto junctions = cut_junction_vertices(run);
  ASSERT_FALSE(junctions.empty());
  const auto sides = rail_corner_sides(run, rail_facts_of(run));
  const auto *regions = std::get_if<std::vector<directional::geometry::RegionCornerSides>>(&sides);
  ASSERT_NE(nullptr, regions) << corner_sides_outcome(sides);
  for (const auto &region : *regions) {
    int turning = 0;
    for (const auto &corner : region.corners) {
      EXPECT_EQ(0U, junctions.count(corner.node.index()))
          << "region " << region.region.index() << " corners at a cut junction";
      turning += 2 - corner.quarterTurns;
    }
    EXPECT_EQ(4, turning) << "region " << region.region.index();
  }
}

TEST(RailCornerSides, ASingularOrFieldVertexAtACutJunctionIsRefusedWithItsReason) {
  const FixtureRun &run = torus_rail_run(false);
  const auto junctions = cut_junction_vertices(run);
  ASSERT_FALSE(junctions.empty());
  const std::size_t vertex = junctions.begin()->second;
  for (const bool singular : {true, false}) {
    SCOPED_TRACE(singular ? "singular vertex" : "field corner");
    auto facts = rail_facts_of(run);
    (singular ? facts.singularVertices : facts.fieldCornerVertices).push_back(vertex_id(run, vertex));
    const auto sides = rail_corner_sides(run, facts);
    const auto *failure = std::get_if<directional::geometry::RegionCornerSidesFailure>(&sides);
    ASSERT_NE(nullptr, failure) << corner_sides_outcome(sides);
    EXPECT_EQ(singular ? directional::geometry::RegionCornerSidesFailureReason::CutJunctionSingularVertex
                       : directional::geometry::RegionCornerSidesFailureReason::CutJunctionFieldCorner,
              failure->reason);
    EXPECT_TRUE(failure->region.has_value());
  }
}

// Of the cylinder's 32 rim nodes, 28 are feature corners of its feature curves. The rail
// reading refuses the first of them on the real run, with its reason.
TEST(RailCornerSides, CylinderRimVertexThatIsAFeatureCornerIsRefusedWithItsReason) {
  const FixtureRun &run = run_fixture_chained_cylinder();
  const auto sides = rail_corner_sides(run, rail_facts_of(run));
  const auto *failure = std::get_if<directional::geometry::RegionCornerSidesFailure>(&sides);
  ASSERT_NE(nullptr, failure) << corner_sides_outcome(sides);
  EXPECT_EQ(directional::geometry::RegionCornerSidesFailureReason::RailNodeFeatureVertex,
            failure->reason);
}

// With the feature vertices cleared, the cylinder's rim still refuses: a rim node where two
// different rails meet. Its rim is split into several rails, so no rim-and-seam region on this
// fixture reads straight; the one-and-one rule on a rim has no success case here.
TEST(RailCornerSides, CylinderRimNodeWhereTwoRailsMeetIsRefusedAsDifferentRails) {
  const FixtureRun &run = run_fixture_chained_cylinder();
  auto facts = rail_facts_of(run);
  facts.featureVertices.clear();
  const auto sides = rail_corner_sides(run, facts);
  const auto *failure = std::get_if<directional::geometry::RegionCornerSidesFailure>(&sides);
  ASSERT_NE(nullptr, failure) << corner_sides_outcome(sides);
  EXPECT_EQ(directional::geometry::RegionCornerSidesFailureReason::RailNodeDifferentRails,
            failure->reason);
}


// A field singularity that a barrier absorbs has no port, but it is still a singularity of the
// field. The rail facts must name it, or a rail node at it would read as straight. The
// mechanical feature fixture has absorbed singularities.
TEST(RailCornerSides, EveryFieldSingularityIsInTheRailFactsEvenWithoutAPort) {
  const FixtureRun run = run_fixture("mechanical_feature", true);
  const auto &snapshots = run.result.surfaceCellContext.productSnapshots;
  ASSERT_TRUE(snapshots.fieldTransportAtlas.has_value());
  const auto singular = indices_of(rail_facts_of(run).singularVertices);
  std::set<std::size_t> ported;
  for (const auto &port : network_of(run).singularity_ports()) {
    ported.insert(port.sourceVertex.index());
  }
  std::size_t absorbed = 0;
  for (const auto &singularity : snapshots.fieldTransportAtlas->singularities()) {
    const std::size_t vertex = singularity.sourceVertex.index();
    SCOPED_TRACE("field singularity at vertex " + std::to_string(vertex));
    EXPECT_EQ(1U, singular.count(vertex));
    if (singularity.portPolicy ==
        directional::authority::FieldSingularityFact::PortPolicy::BarrierAbsorbed) {
      ++absorbed;
      EXPECT_EQ(0U, ported.count(vertex));
    }
  }
  EXPECT_GT(absorbed, 0U) << "the fixture must have an absorbed singularity";
}

namespace {

namespace reference_authority = directional::authority;

// Two source faces (0,1,2) and (0,2,3) of a square in the plane z = 0, with the
// fill of both faces and the midpoint of the shared edge (0,2) as vertex 4.
struct OutlineSource {
  Eigen::MatrixXi F;
  directional::geometry::RegionFillTriangulation fill;
  std::vector<reference_authority::ExactSourcePoint> points;
};

OutlineSource outline_source(const bool bothFaces) {
  namespace g = directional::geometry;
  const auto region = reference_authority::NetworkRegionId::from_index(0, 1U).value();
  OutlineSource source{Eigen::MatrixXi(2, 3), g::RegionFillTriangulation{region, {}, {}, {}, 0U}, {}};
  source.F << 0, 1, 2, 0, 2, 3;
  for (std::size_t i = 0U; i < 4U; ++i) source.points.push_back(source_vertex(i, 4));
  const auto edge = reference_authority::SourceEdgeTopologyKey::make(source_vertex(0, 4),
                                                                     source_vertex(2, 4))
                        .value();
  source.points.push_back(reference_authority::ExactSourceEdgePoint{
      edge, reference_authority::FieldExactRational::from_ratio(1, 2).value()});
  source.fill.vertices = source.points;
  const auto faceA = reference_authority::SourceFaceTopologyKey::make(
                         {source_vertex(0, 4), source_vertex(1, 4), source_vertex(2, 4)})
                         .value();
  const auto faceB = reference_authority::SourceFaceTopologyKey::make(
                         {source_vertex(0, 4), source_vertex(2, 4), source_vertex(3, 4)})
                         .value();
  source.fill.triangles.push_back(g::RegionFillTriangle{{0U, 1U, 2U}, faceA});
  if (bothFaces) source.fill.triangles.push_back(g::RegionFillTriangle{{0U, 2U, 3U}, faceB});
  return source;
}

// Certifies one quad over `points` (disc vertex i is points[i]) on the source `V` with faces `F`.
std::optional<directional::geometry::QuadVertexSupportFailure> outline_lift(
    const Eigen::MatrixXd &V, const Eigen::MatrixXi &F, const OutlineSource &source,
    const std::array<std::size_t, 4> &quad, const bool withFill,
    const std::size_t limit = directional::geometry::kRegionQuadSupportWorkLimit) {
  namespace g = directional::geometry;
  auto authority = g::surface_cell_tracing_detail::build_source_topology_regions(
      F, g::SurfaceCellTracingOptions{});
  if (!authority.has_value()) throw std::runtime_error("the two-face source has no topology");
  g::RegionQuadSupport support{source.fill.region, {}, source.points};
  support.disc.vertexCount = source.points.size();
  support.disc.quads = {quad};
  return g::certify_region_quad_lift(support, V, F, *authority, limit,
                                     withFill ? &source.fill : nullptr);
}

Eigen::MatrixXd outline_vertices(const Eigen::Vector3d &v2, const Eigen::Vector3d &v3) {
  Eigen::MatrixXd V(4, 3);
  V << 0.0, 0.0, 0.0, 2.0, 0.0, 0.0, v2.x(), v2.y(), v2.z(), v3.x(), v3.y(), v3.z();
  return V;
}

void expect_refused_as_not_positive(const std::optional<directional::geometry::QuadVertexSupportFailure> &lift) {
  ASSERT_TRUE(lift.has_value()) << "the quad was certified";
  EXPECT_EQ(directional::geometry::QuadVertexSupportFailureReason::LiftedQuadNotPositive, lift->reason)
      << directional::geometry::quad_vertex_support_failure_reason_name(lift->reason);
}

} // namespace

// A convex quad whose corners are the square's vertices: its reference normal is the sum of the two
// faces it lies on, both +z, so it is certified.
TEST(RegionQuadLiftReference, CertifiesAConvexQuadOnItsTwoFaces) {
  const auto source = outline_source(true);
  const auto lift = outline_lift(outline_vertices({1, 1, 0}, {0, 1, 0}), source.F, source,
                                 {0U, 1U, 2U, 3U}, true);
  EXPECT_FALSE(lift.has_value()) << (lift ? directional::geometry::quad_vertex_support_failure_reason_name(lift->reason) : "");
}

// A quad with two outline corners and the midpoint of the shared edge (0,2): the midpoint lies on
// both faces, so the reference is their sum, and the quad is certified.
TEST(RegionQuadLiftReference, CertifiesAQuadWithAnEdgeCorner) {
  const auto source = outline_source(true);
  const auto lift = outline_lift(outline_vertices({1, 1, 0}, {0, 1, 0}), source.F, source,
                                 {1U, 2U, 3U, 4U}, true);
  EXPECT_FALSE(lift.has_value()) << (lift ? directional::geometry::quad_vertex_support_failure_reason_name(lift->reason) : "");
}

// A quad with a face-point corner: a point (21/40, 1/40, 9/20 barycentric in face (0,1,2)) inside the
// first face and three outline vertices. Its reference is that face's normal, so it is certified.
TEST(RegionQuadLiftReference, CertifiesAQuadWithAnInteriorCorner) {
  auto source = outline_source(true);
  const auto faceA = reference_authority::SourceFaceTopologyKey::make(
                         {source_vertex(0, 4), source_vertex(1, 4), source_vertex(2, 4)})
                         .value();
  source.points = {source_vertex(1, 4), source_vertex(2, 4), source_vertex(3, 4),
                   reference_authority::ExactSourceFacePoint{
                       faceA,
                       {reference_authority::FieldExactRational::from_ratio(21, 40).value(),
                        reference_authority::FieldExactRational::from_ratio(1, 40).value(),
                        reference_authority::FieldExactRational::from_ratio(9, 20).value()}}};
  const auto lift = outline_lift(outline_vertices({1, 1, 0}, {0, 1, 0}), source.F, source,
                                 {0U, 1U, 2U, 3U}, true);
  EXPECT_FALSE(lift.has_value()) << (lift ? directional::geometry::quad_vertex_support_failure_reason_name(lift->reason) : "");
}

// The smallest work limit at which the quad is certified, or the bound when it never is.
std::size_t minimal_lift_limit(const Eigen::MatrixXd &V, const Eigen::MatrixXi &F,
                               const OutlineSource &source,
                               const std::array<std::size_t, 4> &quad, const bool withFill) {
  constexpr std::size_t bound = std::size_t{1} << 20U;
  std::size_t lo = 0U;
  std::size_t hi = bound;
  while (lo < hi) {
    const std::size_t mid = lo + (hi - lo) / 2U;
    if (outline_lift(V, F, source, quad, withFill, mid).has_value()) {
      lo = mid + 1U;
    } else {
      hi = mid;
    }
  }
  return lo;
}

// A face-point quad keeps the reference of its face-point corners: face B's normal, folded under the
// square, would make the sum of both faces disagree with it, so a rule that also read the outline
// corners' faces would refuse this quad. It is certified with or without the fill, at the same exact
// work charge.
TEST(RegionQuadLiftReference, AFacePointQuadKeepsItsFaceNormalWithAndWithoutTheFill) {
  auto source = outline_source(true);
  const auto faceA = reference_authority::SourceFaceTopologyKey::make(
                         {source_vertex(0, 4), source_vertex(1, 4), source_vertex(2, 4)})
                         .value();
  source.points = {reference_authority::ExactSourceFacePoint{
                       faceA,
                       {reference_authority::FieldExactRational::from_ratio(3, 5).value(),
                        reference_authority::FieldExactRational::from_ratio(1, 5).value(),
                        reference_authority::FieldExactRational::from_ratio(1, 5).value()}},
                   source_vertex(0, 4), source_vertex(1, 4), source_vertex(3, 4)};
  const auto V = outline_vertices({1, 1, 0}, {1, 0.2, -0.1});
  const auto withFill = outline_lift(V, source.F, source, {0U, 1U, 2U, 3U}, true);
  const auto withoutFill = outline_lift(V, source.F, source, {0U, 1U, 2U, 3U}, false);
  EXPECT_FALSE(withFill.has_value()) << (withFill ? directional::geometry::quad_vertex_support_failure_reason_name(withFill->reason) : "");
  EXPECT_FALSE(withoutFill.has_value()) << (withoutFill ? directional::geometry::quad_vertex_support_failure_reason_name(withoutFill->reason) : "");
  const std::size_t chargeWithFill = minimal_lift_limit(V, source.F, source, {0U, 1U, 2U, 3U}, true);
  const std::size_t chargeWithoutFill = minimal_lift_limit(V, source.F, source, {0U, 1U, 2U, 3U}, false);
  EXPECT_LT(chargeWithFill, std::size_t{1} << 20U);
  EXPECT_EQ(chargeWithoutFill, chargeWithFill);
}

// The same convex quad traversed clockwise: every turn is negative, so it is refused.
TEST(RegionQuadLiftReference, RefusesAReversedQuad) {
  const auto source = outline_source(true);
  expect_refused_as_not_positive(outline_lift(outline_vertices({1, 1, 0}, {0, 1, 0}), source.F, source,
                                              {0U, 3U, 2U, 1U}, true));
}

// Vertex 2 pulled inside the square makes a reflex corner: its turn is negative while the others are
// positive, so the quad is refused without a crossing.
TEST(RegionQuadLiftReference, RefusesAConcaveQuad) {
  const auto source = outline_source(true);
  expect_refused_as_not_positive(outline_lift(outline_vertices({1, 0.2, 0}, {0, 1, 0}), source.F, source,
                                              {0U, 1U, 2U, 3U}, true));
}

// Vertex 3 lowered below the plane: face (0,2,3) has a normal that points against the sum of the two
// faces, so the faces disagree and the quad is refused.
TEST(RegionQuadLiftReference, RefusesQuadWhoseFaceNormalsDisagree) {
  const auto source = outline_source(true);
  expect_refused_as_not_positive(outline_lift(outline_vertices({1, 1, 0}, {1, 0.2, -0.1}), source.F, source,
                                              {0U, 1U, 2U, 3U}, true));
}

// Only face (0,1,2) is in the fill, so corner 3 lies on no region face and the quad is refused.
TEST(RegionQuadLiftReference, RefusesACornerTheFillDoesNotTouch) {
  const auto source = outline_source(false);
  expect_refused_as_not_positive(outline_lift(outline_vertices({1, 1, 0}, {0, 1, 0}), source.F, source,
                                              {0U, 1U, 2U, 3U}, true));
}

// Without the region's fill an outline quad has no face-point corner to name a face, so it is refused.
TEST(RegionQuadLiftReference, RefusesAnOutlineQuadWithoutTheFill) {
  const auto source = outline_source(true);
  expect_refused_as_not_positive(outline_lift(outline_vertices({1, 1, 0}, {0, 1, 0}), source.F, source,
                                              {0U, 1U, 2U, 3U}, false));
}

namespace {

// The torus's region chain on its own snapshots, with the sharp source edges of its authoritative rails
// and its field transport atlas, as the pipeline passes them to the chain.
directional::geometry::RegionQuadChainResult torus_record_chain(const FixtureRun &run) {
  const auto &snapshots = run.result.surfaceCellContext.productSnapshots;
  if (!snapshots.fieldTransportAtlas) throw std::runtime_error("torus run kept no field atlas");
  const auto hardEdges = directional::pipeline::hard_feature_edge_keys_from_rails(
      snapshots.authoritativeRails, static_cast<std::size_t>(run.mesh.V.rows()));
  return directional::geometry::build_region_quad_mesh(
      run.mesh.V, run.mesh.F, *snapshots.sourceTopologyRegions,
      *snapshots.fieldAlignedCurveNetwork, *snapshots.globalTopologyPlan,
      *snapshots.globalConformityBaseline, directional::geometry::kQuadAssemblyResourceBudget,
      directional::geometry::kRegionQuadSupportWorkLimit, snapshots.railCorners, &hardEdges,
      &*snapshots.fieldTransportAtlas);
}

std::string chain_failure_text(const directional::geometry::RegionQuadChainResult &result) {
  const auto *failure = std::get_if<directional::geometry::RegionQuadChainFailure>(&result);
  if (failure == nullptr) return "produced";
  return std::string(directional::geometry::region_quad_chain_stage_name(failure->stage)) + " " +
         failure->reason;
}

} // namespace

// Every output edge on a sharp source edge is a rail seam edge with one HardRail record, owned by
// its two vertices. Each point that records meet has one selected relation path, valid, with the
// composed transport of its step, and every vertex carries chart authority. Fails if a record
// misses an owner, a point has no path, or a path does not compose its transport.
TEST(RegionQuadMeshChain, TorusRailRecordsLinkEachSharpEdgeToItsTwoOwners) {
  for (const bool perturbed : {false, true}) {
    SCOPED_TRACE(perturbed ? "perturbed field" : "uploaded field");
    const auto result = torus_record_chain(torus_rail_run(perturbed));
    const auto *chain = std::get_if<directional::geometry::RegionQuadChainProducts>(&result);
    ASSERT_NE(nullptr, chain) << chain_failure_text(result);
    const auto &lineage = chain->mesh.vertexLineage;
    ASSERT_EQ(chain->mesh.vertices.size(), lineage.size());

    std::map<directional::geometry::PureQuadEquivalenceProvenance, std::size_t> owners;
    std::size_t recordedPoints = 0U;
    for (std::size_t v = 0U; v < lineage.size(); ++v) {
      SCOPED_TRACE("vertex " + std::to_string(v));
      EXPECT_FALSE(lineage[v].sourceCharts.empty());
      for (const auto &record : lineage[v].equivalences) {
        EXPECT_EQ(directional::geometry::PureQuadEquivalenceKind::HardRail, record.kind);
        EXPECT_TRUE(record.railId.has_value());
        ++owners[record];
      }
      if (lineage[v].equivalences.empty()) {
        EXPECT_TRUE(lineage[v].selectedRelationPaths.empty());
        continue;
      }
      ++recordedPoints;
      ASSERT_EQ(1U, lineage[v].selectedRelationPaths.size());
      const auto &path = lineage[v].selectedRelationPaths.front();
      EXPECT_TRUE(path.valid());
      ASSERT_EQ(1U, path.orderedSteps.size());
      EXPECT_EQ(path.composedTransport, path.orderedSteps.front().appliedTransport);
    }
    ASSERT_GT(recordedPoints, 0U);
    for (const auto &[record, count] : owners) {
      EXPECT_EQ(2U, count) << "front edges " << record.firstFrontEdge << " and "
                           << record.secondFrontEdge;
    }
    // A record has two owners, so the owner incidences are twice the records.
    EXPECT_EQ(2U * owners.size(), [&] {
      std::size_t incidences = 0U;
      for (const auto &vertex : lineage) incidences += vertex.equivalences.size();
      return incidences;
    }());
  }
}

// Each typed refusal of the rail records is reached by the fault it names, on the torus's own rail
// seam edges. The unmutated input is produced. Fails if a check is removed or a fault reaches another
// refusal first.
TEST(RegionQuadMeshChain, TorusRailRecordFaultsAreRefusedByTheirTypedChecks) {
  namespace g = directional::geometry;
  const FixtureRun &run = torus_rail_run(false);
  const auto result = torus_record_chain(run);
  const auto *chain = std::get_if<g::RegionQuadChainProducts>(&result);
  ASSERT_NE(nullptr, chain) << chain_failure_text(result);
  const auto &snapshots = run.result.surfaceCellContext.productSnapshots;
  const auto hardEdges = directional::pipeline::hard_feature_edge_keys_from_rails(
      snapshots.authoritativeRails, static_cast<std::size_t>(run.mesh.V.rows()));
  const auto scan = g::scan_rail_seam_edges(*snapshots.globalTopologyPlan,
                                            *snapshots.fieldAlignedCurveNetwork, chain->complex);
  const auto *rails = std::get_if<std::vector<g::RailSeamEdge>>(&scan);
  ASSERT_NE(nullptr, rails);
  ASSERT_GE(rails->size(), 2U);
  const auto &atlas = *snapshots.fieldTransportAtlas;

  const auto provenance = [&](const std::vector<g::RailSeamEdge> &railSeams,
                              const directional::authority::FieldTransportAtlas *transport) {
    return g::assembled_mesh_source_provenance(chain->mesh, chain->complex, run.mesh.V, run.mesh.F,
                                               *snapshots.sourceTopologyRegions, &hardEdges,
                                               &railSeams, transport);
  };
  const auto reason_of = [&](const std::vector<g::RailSeamEdge> &railSeams,
                             const directional::authority::FieldTransportAtlas *transport) {
    const auto outcome = provenance(railSeams, transport);
    const auto *failure = std::get_if<g::AssembledMeshProvenanceFailure>(&outcome);
    return failure == nullptr ? std::string("produced")
                              : std::string(g::assembled_mesh_provenance_failure_reason_name(
                                    failure->reason));
  };
  EXPECT_EQ("produced", reason_of(*rails, &atlas));

  {
    SCOPED_TRACE("rail seam edge missing");
    std::vector<g::RailSeamEdge> missing = *rails;
    missing.erase(missing.begin());
    EXPECT_EQ("rail-record-missing", reason_of(missing, &atlas));
  }
  {
    SCOPED_TRACE("record with one owner");
    std::vector<g::RailSeamEdge> oneOwner = *rails;
    oneOwner.front().seam.vertices[1] = oneOwner.front().seam.vertices[0];
    EXPECT_EQ("rail-record-owner-count at " + std::to_string(rails->front().seam.vertices[0]),
              provenance_refusal(provenance(oneOwner, &atlas)));
  }
  {
    SCOPED_TRACE("gap in the order along an arc");
    std::vector<g::RailSeamEdge> gap = *rails;
    const auto arc = rails->front().seam.span.network_arc();
    for (g::RailSeamEdge &edge : gap) {
      if (edge.seam.span.network_arc() == arc) ++edge.seam.spanOrdinal;
    }
    EXPECT_EQ("rail-arc-ordinal-gap", reason_of(gap, &atlas));
  }
  {
    SCOPED_TRACE("record whose two quads lie in one band");
    std::vector<g::RailSeamEdge> sameBand = *rails;
    sameBand.front().seam.quadSides[1] = sameBand.front().seam.quadSides[0];
    EXPECT_EQ("rail-band-mismatch at " + std::to_string(rails->front().seam.vertices[0]),
              provenance_refusal(provenance(sameBand, &atlas)));
  }
  {
    SCOPED_TRACE("no atlas for the rail seam edges");
    EXPECT_EQ("rail-transport-missing at " + std::to_string(rails->front().seam.vertices[0]),
              provenance_refusal(provenance(*rails, nullptr)));
  }
}

namespace {

namespace authority = directional::authority;

// The one-triangle source mesh of the publication tests: corners (0,0,0),
// (1,0,0) and (0,1,0). Its smallest altitude is 1/sqrt(2), so every threshold
// is 2^-38 times the longest edge, sqrt(2), plus its 4 DBL_EPSILON term: about
// 5.1e-12 for a vertex of the triangle, and about 5.1e-12 + 8.9e-16 for an edge
// whose endpoints have norm 1.
struct PublicationTriangle {
  Eigen::MatrixXd V{3, 3};
  Eigen::MatrixXi F{1, 3};
  PublicationTriangle() {
    V << 0, 0, 0, 1, 0, 0, 0, 1, 0;
    F << 0, 1, 2;
  }
};

authority::SourceVertexId publication_vertex(const std::int64_t index) {
  return authority::SourceVertexId::from_index(index, 3).value();
}

authority::FieldExactRational publication_rational(const double value) {
  return authority::FieldExactRational::from_double_exact(value).value();
}

// The barycentric point (b0, b1, b2) of the triangle, exact in its binary64 weights.
authority::ExactSourcePoint publication_face_point(const double b0, const double b1,
                                                   const double b2) {
  const auto face = authority::SourceFaceTopologyKey::make(
                        {publication_vertex(0), publication_vertex(1), publication_vertex(2)})
                        .value();
  return authority::ExactSourceFacePoint{
      face, {publication_rational(b0), publication_rational(b1), publication_rational(b2)}};
}

authority::SourceEdgeTopologyKey publication_edge(const std::int64_t a, const std::int64_t b) {
  return authority::SourceEdgeTopologyKey::make(publication_vertex(a), publication_vertex(b))
      .value();
}

} // namespace

TEST(SourcePointPublisher, VertexWithinItsThresholdPublishesTheVertex) {
  const PublicationTriangle mesh;
  const directional::geometry::SourcePointPublisher publisher(mesh.V, mesh.F);
  // The point is 1e-12 from corner 1, inside the threshold of about 5.1e-12.
  const auto published = publisher.publish(publication_face_point(1e-12, 1.0 - 1e-12, 0.0));
  ASSERT_TRUE(std::holds_alternative<authority::SourceVertexId>(published));
  EXPECT_EQ(publication_vertex(1), std::get<authority::SourceVertexId>(published));
}

TEST(SourcePointPublisher, VertexBeyondItsThresholdIsNotPublishedOnTheVertex) {
  const PublicationTriangle mesh;
  const directional::geometry::SourcePointPublisher publisher(mesh.V, mesh.F);
  // 1e-11 from corner 1 lies outside the threshold, and on edge (0,1), so it
  // publishes on that edge at its own parameter.
  const double u = 1.0 - 1e-11;
  const auto published = publisher.publish(publication_face_point(1.0 - u, u, 0.0));
  ASSERT_TRUE(std::holds_alternative<authority::ExactSourceEdgePoint>(published));
  const auto &edge = std::get<authority::ExactSourceEdgePoint>(published);
  EXPECT_EQ(publication_edge(0, 1), edge.edge);
  EXPECT_EQ(publication_rational(u), edge.parameter);
}

TEST(SourcePointPublisher, EdgeWithinItsThresholdPublishesTheFootAtItsParameter) {
  const PublicationTriangle mesh;
  const directional::geometry::SourcePointPublisher publisher(mesh.V, mesh.F);
  // The point is (0.5, 1e-12): 1e-12 from edge (0,1), whose foot is at 1/2.
  const auto published = publisher.publish(publication_face_point(0.5 - 1e-12, 0.5, 1e-12));
  ASSERT_TRUE(std::holds_alternative<authority::ExactSourceEdgePoint>(published));
  const auto &edge = std::get<authority::ExactSourceEdgePoint>(published);
  EXPECT_EQ(publication_edge(0, 1), edge.edge);
  EXPECT_EQ(authority::FieldExactRational::from_ratio(1, 2).value(), edge.parameter);
}

TEST(SourcePointPublisher, EdgeBeyondItsThresholdKeepsThePoint) {
  const PublicationTriangle mesh;
  const directional::geometry::SourcePointPublisher publisher(mesh.V, mesh.F);
  // 1e-11 from edge (0,1) lies outside its threshold, so the point is kept as it is.
  const auto point = publication_face_point(0.5 - 1e-11, 0.5, 1e-11);
  EXPECT_EQ(point, publisher.publish(point));
}

TEST(SourcePointPublisher, TwoEdgesAtEqualDistancePublishTheLowerEdge) {
  const PublicationTriangle mesh;
  const directional::geometry::SourcePointPublisher publisher(mesh.V, mesh.F);
  // The point (a, a) is equally far from edges (0,1) and (0,2), with feet on
  // both. Its distance a is the threshold of edge (0,1), an inclusive bound,
  // and exceeds the threshold of corner 0, so no vertex takes it. The
  // thresholds come from the shared function; the candidate corners are the triangle.
  using Corners = std::array<Eigen::Vector3d, 3>;
  const std::vector<Corners> fan{{mesh.V.row(0).transpose(), mesh.V.row(1).transpose(),
                                  mesh.V.row(2).transpose()}};
  const double edgeThreshold = directional::geometry::surface_cell_tracing_detail::coincidence_feature_threshold(fan, 1.0);
  const double vertexThreshold = directional::geometry::surface_cell_tracing_detail::coincidence_feature_threshold(fan, 0.0);
  ASSERT_LT(vertexThreshold, edgeThreshold);
  const double a = edgeThreshold;
  const auto published = publisher.publish(publication_face_point(1.0 - 2.0 * a, a, a));
  ASSERT_TRUE(std::holds_alternative<authority::ExactSourceEdgePoint>(published));
  const auto &edge = std::get<authority::ExactSourceEdgePoint>(published);
  EXPECT_EQ(publication_edge(0, 1), edge.edge);
  EXPECT_EQ(publication_rational(a), edge.parameter);
}

TEST(RegionQuadSupportInteriorSnap, InteriorVertexPublishedOntoTheOutlineIsRefused) {
  // Quad vertices 0 and 1 are on the outline, at corners 0 and 1; vertex 2 is
  // interior, located near corner 1 and published on it.
  const std::vector<authority::ExactSourcePoint> located{
      publication_vertex(0), publication_vertex(1), publication_face_point(1e-12, 1.0 - 1e-12, 0.0)};
  const std::vector<authority::ExactSourcePoint> published{
      publication_vertex(0), publication_vertex(1), publication_vertex(1)};
  const auto refusal = directional::geometry::interior_snap_refusal(
      authority::NetworkRegionId::from_index(3, 8U).value(), located, published,
      {false, false, true}, {0, 1});
  ASSERT_TRUE(refusal.has_value());
  EXPECT_EQ(directional::geometry::QuadVertexSupportFailureReason::InteriorSnapOnBoundary,
            refusal->reason);
  EXPECT_EQ(std::optional<std::size_t>(2U), refusal->quadVertex);
}

TEST(RegionQuadSupportInteriorSnap, InteriorVertexSharingAnotherQuadPointIsRefused) {
  // Vertex 0 is on the outline, published at the middle of edge (0,1). Vertices
  // 1 and 2 are interior and snap to the same point of edge (1,2), which is not
  // on the outline.
  const auto shared = authority::ExactSourceEdgePoint{publication_edge(1, 2),
                                                      publication_rational(0.3)};
  const std::vector<authority::ExactSourcePoint> located{
      authority::ExactSourceEdgePoint{publication_edge(0, 1), publication_rational(0.5)},
      publication_face_point(0.2, 0.5, 0.3), publication_face_point(0.1, 0.6, 0.3)};
  const std::vector<authority::ExactSourcePoint> published{
      authority::ExactSourceEdgePoint{publication_edge(0, 1), publication_rational(0.5)}, shared,
      shared};
  const auto refusal = directional::geometry::interior_snap_refusal(
      authority::NetworkRegionId::from_index(3, 8U).value(), located, published,
      {false, true, true}, {0});
  ASSERT_TRUE(refusal.has_value());
  EXPECT_EQ(directional::geometry::QuadVertexSupportFailureReason::InteriorSnapCoincident,
            refusal->reason);
  EXPECT_EQ(std::optional<std::size_t>(1U), refusal->quadVertex);
}

TEST(RegionQuadSupportInteriorSnap, UnsnappedInteriorVerticesAreNotRefused) {
  const std::vector<authority::ExactSourcePoint> located{
      publication_vertex(0), publication_vertex(1), publication_face_point(0.2, 0.5, 0.3)};
  EXPECT_FALSE(directional::geometry::interior_snap_refusal(
                   authority::NetworkRegionId::from_index(3, 8U).value(), located, located,
                   {false, false, true}, {0, 1})
                   .has_value());
}


// The torus lies inside the chain domain, so the chain is the producer: the legacy stages it
// replaces are recorded as not run, and no stage record exists for them.
TEST(RegionQuadMeshChain, TorusInsideTheDomainIsProducedByTheChainAlone) {
  const auto run = run_fixture("torus");
  ASSERT_TRUE(run.result.is_produced()) << run.result.diagnostics.terminalFailureStage;
  EXPECT_EQ("region-quad-chain", run.result.diagnostics.surfaceCellAuthoritativeProducerDisposition);
  const std::vector<std::string> notRun{"tracing", "strands", "embedding", "arrangement",
                                        "simplification"};
  EXPECT_EQ(notRun, run.result.diagnostics.surfaceCellStagesNotRun);
  for (const auto &lineage : run.result.diagnostics.surfaceCellStageLineage) {
    EXPECT_EQ(std::find(notRun.begin(), notRun.end(), lineage.stage), notRun.end()) << lineage.stage;
  }
  EXPECT_FALSE(run.result.surfaceCellContext.hasTraceNetwork);
}
