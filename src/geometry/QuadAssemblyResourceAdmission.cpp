#include <directional/geometry/QuadAssemblyResourceAdmission.h>

#include <algorithm>
#include <limits>

#include <directional/geometry/GlobalConformityBaseline.h>
#include <directional/geometry/GlobalTopologyPlan.h>
#include <directional/geometry/RegionFillFragments.h>
#include <directional/geometry/RegionFillTriangulation.h>
#include <directional/geometry/RegionQuadSupport.h>

namespace directional::geometry {
namespace {

using Count = std::optional<std::size_t>;

Count add(const Count a, const Count b) {
  if (!a || !b || *a > std::numeric_limits<std::size_t>::max() - *b) return std::nullopt;
  return *a + *b;
}

Count multiply(const Count a, const Count b) {
  if (!a || !b) return std::nullopt;
  if (*a != 0U && *b > std::numeric_limits<std::size_t>::max() / *a) return std::nullopt;
  return *a * *b;
}

ResourceAdmissionResult resources(const Count vertices, const Count quads, const Count triangles,
                                  const Count exactNumbers) {
  if (!vertices || !quads || !triangles || !exactNumbers) {
    return ResourceAdmissionFailure::CountOverflow;
  }
  return QuadAssemblyResources{*vertices, *quads, *triangles, *exactNumbers};
}

// The pentagon-triangle layout's quads for rotation (a, b, c, d), nothing when
// the rotation does not fit, or an overflow.
std::variant<std::optional<std::size_t>, ResourceAdmissionFailure>
pentagon_triangle_quads(const std::size_t a, const std::size_t b, const std::size_t c,
                        const std::size_t d) {
  const Count ab = add(a, b);
  const Count cd = add(c, d);
  const Count abFour = add(ab, 4U);
  const Count differenceFour = add(c > d ? c - d : d - c, 4U);
  if (!ab || !cd || !abFour || !differenceFour) return ResourceAdmissionFailure::CountOverflow;
  if (a < 2U || b < 2U || *cd < *abFour || *ab < *differenceFour) {
    return std::optional<std::size_t>{};
  }
  // Positive by the fit: hg = (C + D - A - B) / 2 - 1, hv = (A + B - 2 + C - D) / 2
  // and hu = (A + B - 2 - C + D) / 2, each halving exact for an even total.
  const auto halved_side = [&](const std::size_t plus, const std::size_t minus) -> Count {
    const Count sum = add(*ab - 2U, plus);
    if (!sum || *sum < minus) return std::nullopt;
    return (*sum - minus) / 2U;
  };
  const std::size_t hg = (*cd - *ab) / 2U - 1U;
  const Count hv = halved_side(c, d);
  const Count hu = halved_side(d, c);
  // Five pentagon blocks g(i) x g(i + 1) with spokes (A - 1, 1, 1, B - 1, 1)
  // hold 2 (A + B) - 3 quads; three triangle blocks hold hg hu + hu hv + hv hg.
  const Count triangle = add(add(multiply(hg, hu), multiply(hu, hv)), multiply(hv, hg));
  const Count total = add(triangle, multiply(*ab, 2U));
  if (!total) return ResourceAdmissionFailure::CountOverflow;
  return std::optional<std::size_t>{*total - 3U};
}

} // namespace

const char *resource_admission_failure_name(const ResourceAdmissionFailure failure) noexcept {
  switch (failure) {
  case ResourceAdmissionFailure::CountOverflow:
    return "count-overflow";
  case ResourceAdmissionFailure::BudgetExceeded:
    return "budget-exceeded";
  case ResourceAdmissionFailure::InputMismatch:
    return "input-mismatch";
  }
  return "unknown";
}

ResourceAdmissionResult four_sided_disc_resources(const std::array<std::size_t, 4> &sideCounts,
                                                  const bool embedded) {
  Count total = 0U;
  for (const std::size_t count : sideCounts) {
    total = add(total, count);
    if (count == 0U) return QuadAssemblyResources{};
  }
  if (!total) return ResourceAdmissionFailure::CountOverflow;
  if (*total % 2U != 0U) return QuadAssemblyResources{};
  Count quads;
  if (sideCounts[0] == sideCounts[2] && sideCounts[1] == sideCounts[3]) {
    quads = multiply(sideCounts[0], sideCounts[1]);
    if (!quads) return ResourceAdmissionFailure::CountOverflow;
  } else {
    for (std::size_t rotation = 0U; rotation < 4U && !quads; ++rotation) {
      const auto fitted = pentagon_triangle_quads(
          sideCounts[rotation], sideCounts[(rotation + 1U) % 4U],
          sideCounts[(rotation + 2U) % 4U], sideCounts[(rotation + 3U) % 4U]);
      if (const auto *failure = std::get_if<ResourceAdmissionFailure>(&fitted)) return *failure;
      quads = std::get<std::optional<std::size_t>>(fitted);
    }
    if (!quads) return QuadAssemblyResources{};
  }
  const Count vertices = add(add(quads, *total / 2U), 1U);
  return resources(vertices, quads, 0U, embedded ? multiply(vertices, 2U) : Count{0U});
}

ResourceAdmissionResult region_square_map_resources(const std::size_t vertexCount,
                                                    const std::size_t boundaryCount,
                                                    const std::size_t triangleCount) {
  // The free vertices are the ones off the boundary: an n x n system, two
  // right-hand sides, two solutions, and two exact coordinates per vertex in
  // the working and returned positions.
  const std::size_t free = vertexCount > boundaryCount ? vertexCount - boundaryCount : 0U;
  const Count exact =
      add(add(multiply(free, free), multiply(free, 4U)), multiply(vertexCount, 4U));
  return resources(vertexCount, 0U, triangleCount, exact);
}

ResourceAdmissionResult region_quad_support_resources(const std::size_t discVertexCount,
                                                      const std::size_t discQuadCount,
                                                      const std::size_t triangleCount) {
  // Three coordinates per source point; per triangle an area and three
  // corners' three weights.
  return resources(discVertexCount, discQuadCount, triangleCount,
                   add(multiply(discVertexCount, 3U), multiply(triangleCount, 10U)));
}

ResourceAdmissionResult quad_complex_assembly_resources(const std::size_t localVertexCount,
                                                        const std::size_t quadCount) {
  // Two key arrays, the global vertices and their origins; each quad and its
  // four directed edge uses; up to three coordinates per global point.
  return resources(multiply(localVertexCount, 4U), multiply(quadCount, 5U), 0U,
                   multiply(localVertexCount, 3U));
}

ResourceAdmissionResult add_resources(const ResourceAdmissionResult &first,
                                      const ResourceAdmissionResult &second) {
  if (const auto *failure = std::get_if<ResourceAdmissionFailure>(&first)) return *failure;
  if (const auto *failure = std::get_if<ResourceAdmissionFailure>(&second)) return *failure;
  const auto &a = std::get<QuadAssemblyResources>(first);
  const auto &b = std::get<QuadAssemblyResources>(second);
  return resources(add(a.vertices, b.vertices), add(a.quads, b.quads),
                   add(a.triangles, b.triangles), add(a.exactNumbers, b.exactNumbers));
}

std::optional<ResourceAdmissionFailure> admit_resources(const ResourceAdmissionResult &demand,
                                                        const QuadAssemblyResources &budget) {
  if (const auto *failure = std::get_if<ResourceAdmissionFailure>(&demand)) return *failure;
  const auto &need = std::get<QuadAssemblyResources>(demand);
  if (need.vertices > budget.vertices || need.quads > budget.quads ||
      need.triangles > budget.triangles || need.exactNumbers > budget.exactNumbers) {
    return ResourceAdmissionFailure::BudgetExceeded;
  }
  return std::nullopt;
}

ResourceAdmissionResult admit_region_quad_assembly(
    const std::vector<RegionCornerSides> &sides,
    const std::vector<RegionFillTriangulation> &triangulations,
    const QuadAssemblyResources &budget, const bool embedded) {
  if (sides.size() != triangulations.size()) return ResourceAdmissionFailure::InputMismatch;
  ResourceAdmissionResult total = QuadAssemblyResources{};
  Count localVertices = 0U;
  Count quads = 0U;
  for (std::size_t r = 0U; r < sides.size(); ++r) {
    if (sides[r].sides.size() != 4U || sides[r].region != triangulations[r].region) {
      return ResourceAdmissionFailure::InputMismatch;
    }
    std::array<std::size_t, 4> counts{};
    for (std::size_t k = 0U; k < 4U; ++k) {
      const auto &count = sides[r].sides[k].count.raw();
      if (count < 0 || !count.fits_ulong_p()) return ResourceAdmissionFailure::CountOverflow;
      counts[k] = static_cast<std::size_t>(count.get_ui());
    }
    const auto disc = four_sided_disc_resources(counts, embedded);
    const auto *discNeed = std::get_if<QuadAssemblyResources>(&disc);
    if (discNeed == nullptr) return disc;
    const auto &triangulation = triangulations[r];
    total = add_resources(total, disc);
    total = add_resources(total, region_square_map_resources(triangulation.vertices.size(),
                                                             triangulation.boundary.size(),
                                                             triangulation.triangles.size()));
    total = add_resources(total,
                          region_quad_support_resources(discNeed->vertices, discNeed->quads,
                                                        triangulation.triangles.size()));
    localVertices = add(localVertices, discNeed->vertices);
    quads = add(quads, discNeed->quads);
  }
  if (!localVertices || !quads) return ResourceAdmissionFailure::CountOverflow;
  total = add_resources(total, quad_complex_assembly_resources(*localVertices, *quads));
  if (const auto failure = admit_resources(total, budget)) return *failure;
  return total;
}

RegionFragmentShapeResult region_fragment_shape(const std::size_t sourceFaceCount,
                                                const GlobalTopologyPlan &topology) {
  Count pieces = 0U;
  std::vector<authority::SourceFaceTopologyKey> pieceFaces;
  std::vector<std::pair<authority::SourceEdgeTopologyKey, authority::ExactSourcePoint>> edgePoints;
  for (const GlobalTopologyArc &arc : topology.arcs()) {
    pieces = add(pieces, arc.sourcePath.size());
    for (const auto &piece : arc.sourcePath) {
      for (const authority::ExactSourcePoint *end : {&piece.first, &piece.second}) {
        if (const auto *edgePoint = std::get_if<authority::ExactSourceEdgePoint>(end)) {
          edgePoints.push_back({edgePoint->edge, *end});
        }
      }
      if (const auto *face = std::get_if<authority::SourceFaceInteriorSupport>(&piece.carrier)) {
        pieceFaces.push_back(face->face);
      }
    }
  }
  // The longest run of equal keys after sorting.
  const auto largest_run = [](auto &keys, const auto &same) {
    std::size_t best = 0U;
    for (std::size_t first = 0U; first < keys.size();) {
      std::size_t last = first + 1U;
      while (last < keys.size() && same(keys[first], keys[last])) ++last;
      best = std::max(best, last - first);
      first = last;
    }
    return best;
  };
  std::sort(pieceFaces.begin(), pieceFaces.end());
  std::sort(edgePoints.begin(), edgePoints.end());
  edgePoints.erase(std::unique(edgePoints.begin(), edgePoints.end()), edgePoints.end());
  const std::size_t facePieces =
      largest_run(pieceFaces, [](const auto &a, const auto &b) { return a == b; });
  const std::size_t edgePointCount =
      largest_run(edgePoints, [](const auto &a, const auto &b) { return a.first == b.first; });
  Count darts = 0U;
  Count listed = 0U;
  for (const GlobalTopologyRegion &region : topology.regions()) {
    darts = add(darts, region.boundary.size());
    listed = add(listed, region.sourceFaces.size());
  }
  if (!pieces || !darts || !listed) return ResourceAdmissionFailure::CountOverflow;
  return RegionFragmentShape{sourceFaceCount, *pieces,   topology.regions().size(), *darts,
                             *listed,         facePieces, edgePointCount};
}

ResourceAdmissionResult region_fragment_resources(const RegionFragmentShape &shape) {
  const Count p = shape.pathPieces;
  const Count f = shape.sourceFaces;
  // All face graphs (RegionFillFragments.cpp:142-177): a face's edges are its
  // pieces plus, per face edge, one interval more than the edge's points.
  const Count darts = multiply(add(multiply(p, 5U), multiply(f, 3U)), 2U);
  // The largest face graph: three corners, two ends per piece in the face and
  // the arc points of its three edges (:129-168); edges likewise (:142-177).
  const Count faceEdgePoints = multiply(shape.largestEdgePoints, 3U);
  const Count facePoints =
      add(add(3U, multiply(shape.largestFacePieces, 2U)), faceEdgePoints);
  const Count faceDarts = multiply(add(add(shape.largestFacePieces, 3U), faceEdgePoints), 2U);
  // Vertex records. Per face, freed before the next (:353-356): local points
  // (:135), their lookup (:128), rotations (:206), and the per-edge
  // edge-point sets and orderings (:159-160), 5 per point; graph edges with
  // their set (:142-143, one per dart), rotation entries (:207), successors
  // (:232), visit marks (:241), fragment rings (:250), ring-distinctness sets
  // (:265), piece-dart sets (:255), owner sets (:358) and fragments (:240),
  // 9 per dart. Kept: published rings (:379-385, one per dart of all faces);
  // edge points with their edge keys and face pieces with their face keys
  // (:307-321), 6 per piece; walk darts (:340); listed faces and their keys
  // (:344); the source index's edge and vertex incidence keys and lists
  // (EmbeddedGraphTopology.cpp:91-96), 12 per face; the domains (:347-349).
  const Count vertices =
      add(add(add(multiply(facePoints, 5U), multiply(faceDarts, 9U)), darts),
          add(add(multiply(p, 6U), add(shape.walkDarts, multiply(shape.listedFaces, 2U))),
              add(multiply(f, 12U), shape.regions)));
  // Exact rationals. Per face: a local point's key (at most 3), barycentric
  // (3) and plane x and y (2) (:24-29), its lookup key (3), its edge-point
  // set entry (3) and ordering parameter (1): 15. Kept: a published ring
  // vertex's point and barycentric (6) (:379-385); an edge point's parameter
  // (2 per piece) and a face piece's two ends (6 per piece).
  const Count exact =
      add(add(multiply(facePoints, 15U), multiply(darts, 6U)), multiply(p, 8U));
  // Triangle records: the source index's face records (EmbeddedGraphTopology.cpp:88).
  return resources(vertices, 0U, f, exact);
}

ResourceAdmissionResult admit_region_fragments(const std::size_t sourceFaceCount,
                                               const GlobalTopologyPlan &topology,
                                               const QuadAssemblyResources &budget) {
  const auto shape = region_fragment_shape(sourceFaceCount, topology);
  if (const auto *failure = std::get_if<ResourceAdmissionFailure>(&shape)) return *failure;
  const auto demand = region_fragment_resources(std::get<RegionFragmentShape>(shape));
  if (const auto failure = admit_resources(demand, budget)) return *failure;
  return demand;
}

RegionTriangulationShapeResult region_triangulation_shapes(
    const GlobalTopologyPlan &topology, const GlobalConformityBaselinePlan &baseline,
    const std::vector<RegionBoundarySchedule> &schedules,
    const std::vector<RegionCornerSides> &sides, const std::vector<RegionFillDomain> &domains) {
  const auto &regions = topology.regions();
  if (schedules.size() != regions.size() || sides.size() != regions.size() ||
      domains.size() != regions.size()) {
    return ResourceAdmissionFailure::InputMismatch;
  }
  std::vector<RegionTriangulationShape> shapes;
  shapes.reserve(regions.size());
  for (std::size_t r = 0U; r < regions.size(); ++r) {
    if (schedules[r].region != regions[r].id || sides[r].region != regions[r].id ||
        domains[r].region != regions[r].id) {
      return ResourceAdmissionFailure::InputMismatch;
    }
    Count ring = 0U;
    Count rationals = 0U;
    Count ears = 0U;
    for (const RegionFillFragment &fragment : domains[r].fragments) {
      const std::size_t n = fragment.ring.size();
      ring = add(ring, n);
      ears = add(ears, n > 2U ? n - 2U : 0U);
      for (const RegionFillVertex &vertex : fragment.ring) {
        rationals = add(rationals,
                        std::holds_alternative<authority::ExactSourceFacePoint>(vertex.point)  ? 3U
                        : std::holds_alternative<authority::ExactSourceEdgePoint>(vertex.point) ? 1U
                                                                                                 : 0U);
      }
    }
    Count breakpoints = 0U;
    for (const RegionBoundaryScheduleSide &side : schedules[r].sides) {
      const ConformityScheduleEntry *entry = baseline.find_schedule(side.span);
      if (entry == nullptr) return ResourceAdmissionFailure::InputMismatch;
      const auto &count = entry->count.raw();
      if (count < 0 || !count.fits_ulong_p()) return ResourceAdmissionFailure::CountOverflow;
      breakpoints = add(breakpoints, add(static_cast<std::size_t>(count.get_ui()), 1U));
    }
    if (!ring || !rationals || !ears || !breakpoints) return ResourceAdmissionFailure::CountOverflow;
    shapes.push_back(RegionTriangulationShape{*ring, *rationals, *ears,
                                              domains[r].fragments.size(), *breakpoints,
                                              sides[r].corners.size()});
  }
  return shapes;
}

ResourceAdmissionResult region_triangulation_resources(
    const std::vector<RegionTriangulationShape> &shapes) {
  // One result per region (RegionFillTriangulation.cpp:415-416).
  ResourceAdmissionResult results = QuadAssemblyResources{shapes.size(), 0U, 0U, 0U};
  QuadAssemblyResources largestWorking;
  for (const RegionTriangulationShape &shape : shapes) {
    const Count b = shape.breakpoints;
    // Breakpoint placement (:181-221) inserts each breakpoint point at most
    // once into one ring, adding one vertex and at most one ear.
    const Count ring = add(shape.ringVertices, b);
    const Count ears = add(shape.ringEars, b);
    // Midpoint splits (:329-369): each removes an interior edge (both
    // directions present) between boundary vertices and adds only edges at
    // its interior midpoint, which is never a boundary vertex; so splits are
    // at most the ear triangulation's interior edges, floor(3 T0 / 2).
    const Count tripled = multiply(ears, 3U);
    const Count splits = tripled ? Count{*tripled / 2U} : Count{};
    // Vertices are the distinct ring points (:226-231) and one per split
    // (:365); triangles the ears (:236-241) and two per split (:343-344).
    const Count vertices = add(ring, splits);
    const Count triangles = add(ears, multiply(splits, 2U));
    // A vertex point's rationals: the ring points', 3 per placed breakpoint
    // and 3 per midpoint (a face point, :361).
    const Count pointRationals =
        add(add(shape.ringRationals, multiply(b, 3U)), multiply(splits, 3U));
    // Results (:225, :284-286, :379-382): vertices and boundary vertices
    // (at most one per vertex) with their breakpoint ids (at most b);
    // triangles; vertex points.
    results = add_resources(
        results, resources(add(multiply(vertices, 2U), b), 0U, triangles, pointRationals));
    // Working storage, freed with the region: ring point and coordinate
    // copies and fragment records (:168-177), breakpoint keys and ids
    // (:181-192), vertex lookup (:226), boundary successors (:254, at most
    // one per vertex), boundary index (:274), corners (:262-271), ear polygon
    // (:121) -- vertex records; working triangles (:232), directed edges
    // (:245, three per triangle) and ears (:123) -- triangle records; ring
    // points and coordinates, breakpoint keys and vertex lookup keys --
    // rationals.
    const auto working = resources(
        add(add(multiply(ring, 3U), shape.fragments),
            add(add(multiply(b, 2U), multiply(vertices, 3U)), shape.corners)),
        0U, add(multiply(triangles, 4U), ears),
        add(add(add(shape.ringRationals, multiply(b, 3U)), multiply(ring, 3U)),
            add(multiply(b, 3U), pointRationals)));
    const auto *need = std::get_if<QuadAssemblyResources>(&working);
    if (need == nullptr) return working;
    largestWorking.vertices = std::max(largestWorking.vertices, need->vertices);
    largestWorking.triangles = std::max(largestWorking.triangles, need->triangles);
    largestWorking.exactNumbers = std::max(largestWorking.exactNumbers, need->exactNumbers);
  }
  return add_resources(results, largestWorking);
}

ResourceAdmissionResult admit_region_triangulation(
    const GlobalTopologyPlan &topology, const GlobalConformityBaselinePlan &baseline,
    const std::vector<RegionBoundarySchedule> &schedules,
    const std::vector<RegionCornerSides> &sides, const std::vector<RegionFillDomain> &domains,
    const QuadAssemblyResources &budget) {
  const auto shapes = region_triangulation_shapes(topology, baseline, schedules, sides, domains);
  if (const auto *failure = std::get_if<ResourceAdmissionFailure>(&shapes)) return *failure;
  const auto demand =
      region_triangulation_resources(std::get<std::vector<RegionTriangulationShape>>(shapes));
  if (const auto failure = admit_resources(demand, budget)) return *failure;
  return demand;
}

const char *resource_admission_stage_name(const ResourceAdmissionStage stage) noexcept {
  switch (stage) {
  case ResourceAdmissionStage::Fragments:
    return "fragments";
  case ResourceAdmissionStage::Triangulation:
    return "triangulation";
  case ResourceAdmissionStage::Aggregate:
    return "aggregate";
  case ResourceAdmissionStage::SeamsAndMesh:
    return "seams-and-mesh";
  }
  return "unknown";
}

ResourceAdmissionResult region_fragment_admission_scratch(const RegionFragmentShape &shape) {
  // region_fragment_shape copies each face-interior piece's face key and
  // each edge-point end with its edge (QuadAssemblyResourceAdmission.cpp,
  // region_fragment_shape): at most P + 2P records and 2P parameters.
  return resources(multiply(shape.pathPieces, 3U), 0U, 0U, multiply(shape.pathPieces, 2U));
}

ResourceAdmissionResult region_triangulation_admission_scratch(const std::size_t regionCount) {
  return resources(regionCount, 0U, 0U, 0U);
}

std::optional<StagedAdmissionRefusal> StagedResourceAdmission::admit(
    const ResourceAdmissionStage stage, const ResourceAdmissionResult &demand) {
  if (admittedStages_ != static_cast<std::size_t>(stage)) {
    return StagedAdmissionRefusal{stage, ResourceAdmissionFailure::InputMismatch};
  }
  const auto total = add_resources(admitted_, demand);
  if (const auto failure = admit_resources(total, budget_)) {
    return StagedAdmissionRefusal{stage, *failure};
  }
  admitted_ = std::get<QuadAssemblyResources>(total);
  ++admittedStages_;
  return std::nullopt;
}

std::optional<StagedAdmissionRefusal> StagedResourceAdmission::admit_fragments(
    const std::size_t sourceFaceCount, const GlobalTopologyPlan &topology) {
  const auto shape = region_fragment_shape(sourceFaceCount, topology);
  if (const auto *failure = std::get_if<ResourceAdmissionFailure>(&shape)) {
    return admit(ResourceAdmissionStage::Fragments, *failure);
  }
  const auto &fragmentShape = std::get<RegionFragmentShape>(shape);
  return admit(ResourceAdmissionStage::Fragments,
               add_resources(region_fragment_resources(fragmentShape),
                             region_fragment_admission_scratch(fragmentShape)));
}

std::optional<StagedAdmissionRefusal> StagedResourceAdmission::admit_triangulation(
    const GlobalTopologyPlan &topology, const GlobalConformityBaselinePlan &baseline,
    const std::vector<RegionBoundarySchedule> &schedules,
    const std::vector<RegionCornerSides> &sides, const std::vector<RegionFillDomain> &domains) {
  const auto shapes = region_triangulation_shapes(topology, baseline, schedules, sides, domains);
  if (const auto *failure = std::get_if<ResourceAdmissionFailure>(&shapes)) {
    return admit(ResourceAdmissionStage::Triangulation, *failure);
  }
  const auto &regionShapes = std::get<std::vector<RegionTriangulationShape>>(shapes);
  return admit(ResourceAdmissionStage::Triangulation,
               add_resources(region_triangulation_resources(regionShapes),
                             region_triangulation_admission_scratch(regionShapes.size())));
}

std::optional<StagedAdmissionRefusal> StagedResourceAdmission::admit_aggregate(
    const std::vector<RegionCornerSides> &sides,
    const std::vector<RegionFillTriangulation> &triangulations, const bool embedded) {
  // The aggregate demand itself, compared below against what is left.
  constexpr std::size_t unbounded = std::numeric_limits<std::size_t>::max();
  return admit(ResourceAdmissionStage::Aggregate,
               admit_region_quad_assembly(sides, triangulations,
                                          QuadAssemblyResources{unbounded, unbounded, unbounded,
                                                                unbounded},
                                          embedded));
}

SeamMeshShapeResult region_seam_mesh_shape(const GlobalTopologyPlan &topology,
                                           const std::vector<RegionBoundarySchedule> &schedules,
                                           const std::vector<RegionCornerSides> &sides,
                                           const std::vector<RegionQuadSupport> &supports) {
  const auto &regions = topology.regions();
  if (schedules.size() != regions.size() || sides.size() != regions.size()) {
    return ResourceAdmissionFailure::InputMismatch;
  }
  Count darts = 0U;
  for (const GlobalTopologyRegion &region : regions) darts = add(darts, region.boundary.size());
  Count scheduleSides = 0U;
  for (const RegionBoundarySchedule &schedule : schedules) {
    scheduleSides = add(scheduleSides, schedule.sides.size());
  }
  Count runs = 0U;
  Count counts = 0U;
  for (const RegionCornerSides &region : sides) {
    for (const RegionCornerSide &side : region.sides) {
      runs = add(runs, side.scheduleSideCount);
      const auto &count = side.count.raw();
      if (count < 0 || !count.fits_ulong_p()) return ResourceAdmissionFailure::CountOverflow;
      counts = add(counts, static_cast<std::size_t>(count.get_ui()));
    }
  }
  Count localVertices = 0U;
  Count quads = 0U;
  for (const RegionQuadSupport &support : supports) {
    localVertices = add(localVertices, support.disc.vertexCount);
    quads = add(quads, support.disc.quads.size());
  }
  if (!darts || !scheduleSides || !runs || !counts || !localVertices || !quads) {
    return ResourceAdmissionFailure::CountOverflow;
  }
  return SeamMeshShape{*darts, regions.size(), *scheduleSides, *runs, *counts, *localVertices,
                       *quads};
}

ResourceAdmissionResult seam_mesh_resources(const SeamMeshShape &shape) {
  const Count w = shape.walkDarts;
  const Count z = shape.scheduleSides;
  const Count o = shape.sideRuns;
  // certify_seam_reciprocity (SeamReciprocityCertificate.cpp). Occurrence
  // points (:163-169): n + 1 per occurrence of span count n, at most C + O.
  const Count points = add(shape.sideCounts, o);
  // Vertex records: walk-use counts (:89, :98), walk owners with their keys
  // (:90, :99) and one owner copy at a time (:43, :113, :234), 4 per dart;
  // region index (:91) and supported regions (:125), 2 per region;
  // scheduled owners with their keys (:105, :108), spans (:183, :185) and
  // seams (:191, :224), 4 per schedule walk side; occurrences with their
  // span keys (:124, :173), per-side incidence map (:146, :171), occurrence
  // arcs (:152, :160), consumed arcs with their keys (:193, :220) and owner
  // lists (:231), 7 per side run; points.
  const Count seamVertices = add(
      add(multiply(w, 4U), multiply(shape.regions, 2U)),
      add(add(multiply(z, 4U), multiply(o, 7U)), points));
  // Exact rationals: up to 3 per source point (:169); one count per
  // occurrence (:160) and per seam (:224).
  const Count seamExact = add(multiply(points, 3U), add(o, z));
  // assembled_quad_mesh (AssembledQuadMeshGeometry.cpp): one position row
  // (:72) and one id (:73, :79) per global vertex, at most the local
  // vertices; one quad per complex quad (:81-84). One evaluation (:38-58,
  // with rounding :20-30) can hold up to 16 live exact values, not 5; the
  // constant 5 is not a standalone bound for it. The stage's exact demand
  // still covers it by lifetime: the seam scratch (occurrence points, counts)
  // is destroyed before the mesh is evaluated, and any successful assembly
  // has C >= 4 and O >= 4, so 3(C + O) + O + Z + 5 leaves at least 33 slots
  // beyond the surviving seam counts. See the seam and mesh demand review's
  // lifetime derivation.
  const Count meshVertices = multiply(shape.localVertices, 2U);
  return resources(add(seamVertices, meshVertices), shape.quads, 0U, add(seamExact, 5U));
}

std::optional<StagedAdmissionRefusal> StagedResourceAdmission::admit_seams_and_mesh(
    const GlobalTopologyPlan &topology, const std::vector<RegionBoundarySchedule> &schedules,
    const std::vector<RegionCornerSides> &sides, const std::vector<RegionQuadSupport> &supports) {
  const auto shape = region_seam_mesh_shape(topology, schedules, sides, supports);
  if (const auto *failure = std::get_if<ResourceAdmissionFailure>(&shape)) {
    return admit(ResourceAdmissionStage::SeamsAndMesh, *failure);
  }
  // The shape is read from counts alone; the admission holds no scratch.
  return admit(ResourceAdmissionStage::SeamsAndMesh,
               seam_mesh_resources(std::get<SeamMeshShape>(shape)));
}

} // namespace directional::geometry
