#include <directional/geometry/QuadAssemblyResourceAdmission.h>

#include <limits>

#include <directional/geometry/GlobalConformityBaseline.h>
#include <directional/geometry/RegionFillTriangulation.h>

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
    const QuadAssemblyResources &budget) {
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
    const auto disc = four_sided_disc_resources(counts, true);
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

} // namespace directional::geometry
