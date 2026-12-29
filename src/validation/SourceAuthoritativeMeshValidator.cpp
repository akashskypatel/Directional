#include <directional/validation/SourceAuthoritativeMeshValidator.h>

#include <directional/numerics/CertifiedSignFilter.h>
#include <directional/numerics/ExactGeometry.h>

namespace directional::validation::source_authoritative_detail {

std::vector<int> face_vertices(const Eigen::MatrixXi &faces,
                                      const int face) {
  std::vector<int> vertices;
  for (int corner = 0; corner < faces.cols(); ++corner) {
    const int vertex = faces(face, corner);
    if (vertex >= 0) {
      vertices.push_back(vertex);
    }
  }
  return vertices;
}

} // namespace directional::validation::source_authoritative_detail

namespace directional::validation::source_authoritative_detail {

MeshTopologySummary summarize_topology(const Eigen::MatrixXi &faces) {
  MeshTopologySummary summary;
  std::set<int> usedVertices;
  std::map<std::pair<int, int>, std::vector<int>> edgeFaces;
  std::vector<unsigned char> validFace(static_cast<std::size_t>(faces.rows()), 0);

  for (int face = 0; face < faces.rows(); ++face) {
    const std::vector<int> vertices = face_vertices(faces, face);
    if (vertices.size() < 3U) {
      continue;
    }
    validFace[static_cast<std::size_t>(face)] = 1;
    ++summary.faces;
    for (const int vertex : vertices) {
      usedVertices.insert(vertex);
    }
    for (std::size_t index = 0; index < vertices.size(); ++index) {
      edgeFaces[canonical_edge(vertices[index],
                               vertices[(index + 1U) % vertices.size()])]
          .push_back(face);
    }
  }
  summary.usedVertices = static_cast<int>(usedVertices.size());
  summary.edges = static_cast<int>(edgeFaces.size());
  summary.eulerCharacteristic =
      summary.usedVertices - summary.edges + summary.faces;

  std::vector<std::set<int>> faceAdjacency(
      static_cast<std::size_t>(faces.rows()));
  for (const auto &[edge, incidentFaces] : edgeFaces) {
    (void)edge;
    for (const int first : incidentFaces) {
      for (const int second : incidentFaces) {
        if (first != second) {
          faceAdjacency[static_cast<std::size_t>(first)].insert(second);
        }
      }
    }
  }
  std::vector<unsigned char> visitedFaces(
      static_cast<std::size_t>(faces.rows()), 0);
  for (int face = 0; face < faces.rows(); ++face) {
    if (!validFace[static_cast<std::size_t>(face)] ||
        visitedFaces[static_cast<std::size_t>(face)] != 0) {
      continue;
    }
    ++summary.connectedComponents;
    std::vector<int> stack{face};
    visitedFaces[static_cast<std::size_t>(face)] = 1;
    while (!stack.empty()) {
      const int current = stack.back();
      stack.pop_back();
      for (const int next : faceAdjacency[static_cast<std::size_t>(current)]) {
        if (visitedFaces[static_cast<std::size_t>(next)] == 0) {
          visitedFaces[static_cast<std::size_t>(next)] = 1;
          stack.push_back(next);
        }
      }
    }
  }

  std::map<int, std::set<int>> boundaryAdjacency;
  for (const auto &[edge, incidentFaces] : edgeFaces) {
    if (incidentFaces.size() == 1U) {
      boundaryAdjacency[edge.first].insert(edge.second);
      boundaryAdjacency[edge.second].insert(edge.first);
    }
  }
  for (const auto &[vertex, neighbors] : boundaryAdjacency) {
    (void)vertex;
    if (neighbors.size() != 2U) {
      summary.boundaryCyclesClosed = false;
    }
  }
  std::set<int> visitedBoundary;
  for (const auto &[start, neighbors] : boundaryAdjacency) {
    (void)neighbors;
    if (visitedBoundary.count(start) != 0) {
      continue;
    }
    ++summary.boundaryLoopCount;
    std::vector<int> stack{start};
    visitedBoundary.insert(start);
    while (!stack.empty()) {
      const int current = stack.back();
      stack.pop_back();
      for (const int next : boundaryAdjacency[current]) {
        if (visitedBoundary.insert(next).second) {
          stack.push_back(next);
        }
      }
    }
  }
  return summary;
}

} // namespace directional::validation::source_authoritative_detail

namespace directional::validation::source_authoritative_detail {

std::vector<int> shared_vertices(const TrianglePrimitive &first,
                                        const TrianglePrimitive &second) {
  std::vector<int> shared;
  for (const int a : first.vertices) {
    for (const int b : second.vertices) {
      if (a == b) {
        shared.push_back(a);
      }
    }
  }
  std::sort(shared.begin(), shared.end());
  shared.erase(std::unique(shared.begin(), shared.end()), shared.end());
  return shared;
}

} // namespace directional::validation::source_authoritative_detail

namespace directional::validation::source_authoritative_detail {

exact_predicates::ExactPoint3 exact_vertex(const Eigen::MatrixXd &vertices,
                                           const int vertex) {
  return exact_predicates::exact_point(
      Eigen::Vector3d(vertices.row(vertex).transpose()));
}

bool triangles_intersect(const Eigen::MatrixXd &vertices,
                         const TrianglePrimitive &first,
                         const TrianglePrimitive &second) {
  const std::vector<int> shared = shared_vertices(first, second);
  if (shared.size() >= 3U) {
    return false;
  }
  std::array<Eigen::Vector3d, 3> a;
  std::array<Eigen::Vector3d, 3> b;
  for (std::size_t index = 0; index < 3U; ++index) {
    a[index] = vertices.row(first.vertices[index]).transpose();
    b[index] = vertices.row(second.vertices[index]).transpose();
  }
  std::vector<Eigen::Vector3d> allowedTouches;
  for (const int vertex : shared) {
    allowedTouches.push_back(vertices.row(vertex).transpose());
  }
  return exact_predicates::triangles_intersect_binary64(a, b, allowedTouches);
}

} // namespace directional::validation::source_authoritative_detail

namespace directional::validation::source_authoritative_detail {

std::size_t quad_fan_corner(const Eigen::MatrixXd &vertices,
                            const std::vector<int> &quad) {
  // A concave quad's fan from corner 0 covers its convex hull when the reflex
  // corner is 1 or 3, so faces that only reach into the notch were reported
  // as contacts. A fan from the reflex corner keeps both triangles inside the
  // polygon (RA-210).
  if (quad.size() != 4U ||
      std::any_of(quad.begin(), quad.end(), [&](const int vertex) {
        return vertex < 0 || vertex >= vertices.rows();
      })) {
    return 0U;
  }
  // Reflex when the turn at the corner opposes the polygon normal. The
  // certified filter decides each sign when its bound allows; the exact
  // rational normal and corners are built only when some sign is undecided.
  std::array<Eigen::Vector3d, 4> corners;
  for (std::size_t corner = 0; corner < 4U; ++corner) {
    corners[corner] = vertices.row(quad[corner]).transpose();
  }
  numerics::certified_sign::CrossCycleSum normal;
  normal.add_cycle(corners.data(), corners.size());
  std::array<exact_predicates::ExactPoint3, 4> p;
  exact_predicates::ExactPoint3 exactNormal;
  bool exactReady = false;
  for (std::size_t corner = 0; corner < 4U; ++corner) {
    // The turn cross(b - a, c - a) equals the cycle sum a x b + b x c + c x a.
    const std::array<Eigen::Vector3d, 3> turnCycle = {
        corners[(corner + 3U) % 4U], corners[corner], corners[(corner + 1U) % 4U]};
    numerics::certified_sign::CrossCycleSum turn;
    turn.add_cycle(turnCycle.data(), turnCycle.size());
    int orientation = numerics::certified_sign::certified_dot_sign(turn, normal);
    if (orientation == 0) {
      if (!exactReady) {
        for (std::size_t index = 0; index < 4U; ++index) {
          p[index] = exact_vertex(vertices, quad[index]);
        }
        exactNormal = exact_predicates::exact_polygon_normal(
            std::vector<exact_predicates::ExactPoint3>(p.begin(), p.end()));
        exactReady = true;
      }
      orientation = exact_predicates::exact_orient_on_normal(
          p[(corner + 3U) % 4U], p[corner], p[(corner + 1U) % 4U], exactNormal);
    }
    if (orientation < 0) {
      return corner;
    }
  }
  return 0U;
}

std::vector<TrianglePrimitive>
triangulate_faces(const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces) {
  std::vector<TrianglePrimitive> triangles;
  for (int face = 0; face < faces.rows(); ++face) {
    const std::vector<int> polygon = face_vertices(faces, face);
    if (polygon.size() < 3U) {
      continue;
    }
    const std::size_t count = polygon.size();
    const std::size_t start = quad_fan_corner(vertices, polygon);
    for (std::size_t index = 1; index + 1U < count; ++index) {
      TrianglePrimitive triangle;
      triangle.vertices = {polygon[start], polygon[(start + index) % count],
                           polygon[(start + index + 1U) % count]};
      triangle.parentFace = face;
      bool valid = true;
      for (const int vertex : triangle.vertices) {
        if (vertex < 0 || vertex >= vertices.rows()) {
          valid = false;
          break;
        }
        triangle.bounds.expand(vertices.row(vertex).transpose());
      }
      if (valid) {
        triangles.push_back(triangle);
      }
    }
  }
  return triangles;
}

} // namespace directional::validation::source_authoritative_detail

namespace directional::validation::source_authoritative_detail {

std::vector<std::vector<int>> extract_loops_from_edges(
    const std::set<std::pair<int, int>> &edges, bool &closed) {
  std::map<int, std::set<int>> adjacency;
  for (const auto &edge : edges) {
    adjacency[edge.first].insert(edge.second);
    adjacency[edge.second].insert(edge.first);
  }
  closed = true;
  for (const auto &[vertex, neighbors] : adjacency) {
    (void)vertex;
    if (neighbors.size() != 2U) {
      closed = false;
    }
  }
  std::set<std::pair<int, int>> visited;
  std::vector<std::vector<int>> loops;
  for (const auto &[start, neighbors] : adjacency) {
    for (const int firstNext : neighbors) {
      if (visited.count(canonical_edge(start, firstNext)) != 0) {
        continue;
      }
      std::vector<int> loop{start};
      int previous = start;
      int current = firstNext;
      visited.insert(canonical_edge(previous, current));
      while (current != start) {
        loop.push_back(current);
        const auto found = adjacency.find(current);
        if (found == adjacency.end()) {
          closed = false;
          break;
        }
        int next = -1;
        for (const int candidate : found->second) {
          if (candidate != previous &&
              visited.count(canonical_edge(current, candidate)) == 0) {
            next = candidate;
            break;
          }
        }
        if (next < 0 && found->second.count(start) != 0) {
          next = start;
        }
        if (next < 0 || loop.size() > adjacency.size() + 1U) {
          closed = false;
          break;
        }
        previous = current;
        current = next;
        visited.insert(canonical_edge(previous, current));
      }
      if (loop.size() >= 3U) {
        loops.push_back(loop);
      }
    }
  }
  return loops;
}

} // namespace directional::validation::source_authoritative_detail

namespace directional::validation::source_authoritative_detail {

std::vector<std::vector<int>> extract_boundary_loops(
    const Eigen::MatrixXi &faces, bool &closed) {
  std::map<std::pair<int, int>, int> incidence;
  for (int face = 0; face < faces.rows(); ++face) {
    const std::vector<int> polygon = face_vertices(faces, face);
    for (std::size_t index = 0; index < polygon.size(); ++index) {
      ++incidence[canonical_edge(polygon[index],
                                polygon[(index + 1U) % polygon.size()])];
    }
  }
  std::map<int, std::set<int>> adjacency;
  for (const auto &[edge, count] : incidence) {
    if (count == 1) {
      adjacency[edge.first].insert(edge.second);
      adjacency[edge.second].insert(edge.first);
    }
  }
  closed = true;
  for (const auto &[vertex, neighbors] : adjacency) {
    (void)vertex;
    if (neighbors.size() != 2U) {
      closed = false;
    }
  }

  std::set<std::pair<int, int>> visitedEdges;
  std::vector<std::vector<int>> loops;
  for (const auto &[start, neighbors] : adjacency) {
    for (const int firstNext : neighbors) {
      const auto firstEdge = canonical_edge(start, firstNext);
      if (visitedEdges.count(firstEdge) != 0) {
        continue;
      }
      std::vector<int> loop{start};
      int previous = -1;
      int current = start;
      int next = firstNext;
      while (true) {
        visitedEdges.insert(canonical_edge(current, next));
        previous = current;
        current = next;
        if (current == start) {
          break;
        }
        loop.push_back(current);
        const auto found = adjacency.find(current);
        if (found == adjacency.end() || found->second.empty()) {
          closed = false;
          break;
        }
        next = -1;
        for (const int candidate : found->second) {
          if (candidate != previous &&
              visitedEdges.count(canonical_edge(current, candidate)) == 0) {
            next = candidate;
            break;
          }
        }
        if (next < 0) {
          for (const int candidate : found->second) {
            if (candidate == start) {
              next = candidate;
              break;
            }
          }
        }
        if (next < 0 || loop.size() > adjacency.size() + 1U) {
          closed = false;
          break;
        }
      }
      if (loop.size() >= 3U) {
        loops.push_back(loop);
      }
    }
  }
  return loops;
}

} // namespace directional::validation::source_authoritative_detail

namespace directional::validation::source_authoritative_detail {

std::vector<int> canonical_loop(const std::vector<int> &input) {
  std::vector<int> loop = input;
  if (loop.size() > 1U && loop.front() == loop.back()) {
    loop.pop_back();
  }
  if (loop.empty()) {
    return loop;
  }
  std::vector<int> best;
  auto consider = [&](const std::vector<int> &candidate) {
    for (std::size_t offset = 0; offset < candidate.size(); ++offset) {
      std::vector<int> rotated;
      rotated.reserve(candidate.size());
      for (std::size_t index = 0; index < candidate.size(); ++index) {
        rotated.push_back(candidate[(offset + index) % candidate.size()]);
      }
      if (best.empty() || rotated < best) {
        best = std::move(rotated);
      }
    }
  };
  consider(loop);
  std::reverse(loop.begin(), loop.end());
  consider(loop);
  return best;
}

} // namespace directional::validation::source_authoritative_detail

namespace directional::validation::source_authoritative_detail {

bool SourcePointLabelSupport::scalar_chart_state(
    const geometry::SurfacePoint &point,
    geometry::SurfacePointSourceSupport &support,
    std::optional<geometry::SourceProjectionChart> &declared,
    std::set<int> &scalarComponents,
    std::map<int, std::set<int>> &exactFaces) const {
  if (point.face < 0 || point.face >= sourceFaces->rows()) {
    return false;
  }
  declared = transitionGraph.chart(point.face);
  if (!declared.has_value()) {
    return false;
  }
  const auto declaredComponent =
      transitionGraph.source_component(declared.value());
  const auto declaredSheet =
      transitionGraph.isolation_sheet(declared.value());
  if (!declaredComponent.has_value() || !declaredSheet.has_value()) {
    return false;
  }
  support = sourceSupport.resolve(point);
  if (!support.valid()) {
    return false;
  }
  for (const authority::SourceFaceId sourceFace : support.incidentFaces) {
    const auto faceRow = sourceFaceRows.find(sourceFace);
    if (faceRow == sourceFaceRows.end()) {
      return false;
    }
    const int face = faceRow->second;
    geometry::SurfacePoint rebound;
    if (!transitionGraph.rebind(point, face, rebound)) {
      continue;
    }
    const int component = transitionGraph.chart_component(face);
    if (component >= 0) {
      scalarComponents.insert(component);
      exactFaces[component].insert(face);
    }
  }
  return !scalarComponents.empty();
}

PreparedChartAuthority SourcePointLabelSupport::prepare_chart_authority(
    const std::vector<geometry::SurfacePoint> *completePoints,
    const std::vector<SourceVertexChartAuthority> *completeAuthorities) const {
  const auto route_is_well_formed = [](
                                        const authority::CanonicalRoute &route) {
    if (route.empty()) return false;
    std::set<authority::SourceEdgeTopologyKey> uniqueTopology;
    for (const authority::TransitionStep &step : route.steps()) {
      if (step.kind() != authority::TransitionStepKind::Interior ||
          !step.interior().has_value() ||
          !uniqueTopology.insert(step.topology()).second) {
        return false;
      }
    }
    return true;
  };
  const auto point_touches_edge = [](
                                      const geometry::SurfacePointSourceSupport
                                          &support,
                                      const authority::SourceEdgeTopologyKey
                                          &topology) {
    if (!support.identity.has_value()) return false;
    if (const auto *edgeSupport =
            std::get_if<authority::SourceEdgeSupport>(&support.identity.value())) {
      return edgeSupport->edge == topology;
    }
    if (const auto *vertexSupport =
            std::get_if<authority::SourceVertexSupport>(&support.identity.value())) {
      return vertexSupport->vertex == topology.first() ||
             vertexSupport->vertex == topology.second();
    }
    return false;
  };
  const auto relation_components = [&](
                                        const SourceHardRailChartEquivalence
                                            &equivalence,
                                        const geometry::SurfacePointSourceSupport
                                            &support,
                                        std::pair<int, int> &components) {
    if (equivalence.firstFrontEdge < 0 ||
        equivalence.firstFrontEdge >= equivalence.secondFrontEdge ||
        !equivalence.rail.has_value() ||
        !route_is_well_formed(equivalence.route)) {
      return false;
    }
    bool touchesPoint = false;
    std::pair<int, int> separated{-1, -1};
    for (const authority::TransitionStep &step : equivalence.route.steps()) {
      const authority::SourceEdgeTopologyKey &topology = step.topology();
      const auto incidence = sourceEdgeFaces.find(topology);
      if (hardFeatureTopologies.count(topology) == 0U ||
          incidence == sourceEdgeFaces.end() ||
          incidence->second.size() != 2U) {
        return false;
      }
      const int firstComponent =
          transitionGraph.chart_component(incidence->second[0]);
      const int secondComponent =
          transitionGraph.chart_component(incidence->second[1]);
      if (firstComponent < 0 || secondComponent < 0 ||
          firstComponent == secondComponent) {
        return false;
      }
      const std::pair<int, int> edgeComponents{
          std::min(firstComponent, secondComponent),
          std::max(firstComponent, secondComponent)};
      if (separated.first < 0) {
        separated = edgeComponents;
      } else if (separated != edgeComponents) {
        return false;
      }
      touchesPoint = touchesPoint || point_touches_edge(support, topology);
    }
    if (!touchesPoint || separated.first < 0) {
      return false;
    }
    components = separated;
    return true;
  };
  if (!available() || completePoints == nullptr || completeAuthorities == nullptr ||
      completePoints->size() != completeAuthorities->size() ||
      completePoints->empty()) {
    return {};
  }
  ChartAuthorityResolutionTally *const tally = active_chart_authority_resolution_tally();
  if (tally != nullptr) {
    ++tally->authorityPasses;
  }

  std::map<const SourceVertexChartAuthority *, std::size_t>
      authorityIndices;
  std::vector<ChartAuthorityRecordGraph> graphs(completeAuthorities->size());
  std::map<SourceHardRailChartEquivalence, std::set<std::size_t>>
      relationOwners;
  // The records this pass visits are charged once, when it ends by any
  // return or exception: every record it began, read from the loop index.
  std::size_t vertex = 0;
  struct RecordVisitCharge {
    ChartAuthorityResolutionTally *tally;
    const std::size_t &next;
    std::size_t count;
    ~RecordVisitCharge() {
      if (tally != nullptr) {
        tally->authorityRecords += next < count ? next + 1U : count;
      }
    }
  } charge{tally, vertex, completeAuthorities->size()};
  for (; vertex < completeAuthorities->size(); ++vertex) {
    const SourceVertexChartAuthority &vertexAuthority =
        (*completeAuthorities)[vertex];
    authorityIndices.emplace(&vertexAuthority, vertex);
    if (!vertexAuthority.retained || vertexAuthority.sourceCharts.empty() ||
        !std::is_sorted(vertexAuthority.sourceCharts.begin(),
                        vertexAuthority.sourceCharts.end()) ||
        std::adjacent_find(vertexAuthority.sourceCharts.begin(),
                           vertexAuthority.sourceCharts.end()) !=
            vertexAuthority.sourceCharts.end() ||
        !std::is_sorted(vertexAuthority.hardRailEquivalences.begin(),
                        vertexAuthority.hardRailEquivalences.end()) ||
        std::adjacent_find(vertexAuthority.hardRailEquivalences.begin(),
                           vertexAuthority.hardRailEquivalences.end()) !=
            vertexAuthority.hardRailEquivalences.end()) {
      return {};
    }

    geometry::SurfacePointSourceSupport support;
    std::optional<geometry::SourceProjectionChart> declared;
    std::set<int> scalarComponents;
    std::map<int, std::set<int>> scalarFaces;
    if (!scalar_chart_state((*completePoints)[vertex], support,
                            declared, scalarComponents, scalarFaces)) {
      return {};
    }
    if (!declared.has_value() ||
        !std::binary_search(vertexAuthority.sourceCharts.begin(),
                            vertexAuthority.sourceCharts.end(), declared.value())) {
      return {};
    }

    ChartAuthorityRecordGraph &graph = graphs[vertex];
    for (const geometry::SourceProjectionChart &chart :
         vertexAuthority.sourceCharts) {
      const auto sourceFaceId = transitionGraph.source_face_row(chart);
      if (!chart.valid() || !sourceFaceId.has_value() ||
          !std::binary_search(support.incidentFaces.begin(),
                              support.incidentFaces.end(),
                              sourceFaceId.value())) {
        return {};
      }
      const int sourceFace = static_cast<int>(sourceFaceId->index());
      const auto actual = transitionGraph.chart(sourceFace);
      if (!actual.has_value() || actual.value() != chart ||
          !declared.has_value()) {
        return {};
      }
      const auto actualComponent =
          transitionGraph.source_component(actual.value());
      const auto declaredComponent =
          transitionGraph.source_component(declared.value());
      if (!actualComponent.has_value() || !declaredComponent.has_value() ||
          actualComponent.value() != declaredComponent.value()) {
        return {};
      }
      const int component = transitionGraph.chart_component(actual.value());
      if (component < 0) {
        return {};
      }
      graph.exactFaces[component].insert(sourceFace);
    }
    for (const int component : scalarComponents) {
      if (graph.exactFaces.count(component) != 0U) {
        graph.scalarRoots.insert(component);
        graph.exactFaces[component].insert(
            scalarFaces[component].begin(), scalarFaces[component].end());
      }
    }
    if (graph.scalarRoots.empty()) {
      return {};
    }

    for (const SourceHardRailChartEquivalence &equivalence :
         vertexAuthority.hardRailEquivalences) {
      std::pair<int, int> endpoints;
      if (!relation_components(equivalence, support, endpoints) ||
          graph.exactFaces.count(endpoints.first) == 0U ||
          graph.exactFaces.count(endpoints.second) == 0U) {
        return {};
      }
      graph.adjacency[endpoints.first].insert(endpoints.second);
      graph.adjacency[endpoints.second].insert(endpoints.first);
      relationOwners[equivalence].insert(vertex);
    }

    std::vector<int> stack(graph.scalarRoots.begin(),
                           graph.scalarRoots.end());
    graph.reachable.insert(graph.scalarRoots.begin(),
                           graph.scalarRoots.end());
    while (!stack.empty()) {
      const int component = stack.back();
      stack.pop_back();
      const auto adjacent = graph.adjacency.find(component);
      if (adjacent == graph.adjacency.end()) {
        continue;
      }
      for (const int next : adjacent->second) {
        if (graph.reachable.insert(next).second) {
          graph.witnessed.insert(next);
          stack.push_back(next);
        }
      }
    }
    for (const auto &[component, faces] : graph.exactFaces) {
      if (faces.empty() || graph.reachable.count(component) == 0U) {
        return {};
      }
    }
  }

  for (const auto &[equivalence, owners] : relationOwners) {
    (void)equivalence;
    if (owners.size() != 2U) {
      return {};
    }
  }
  PreparedChartAuthority prepared;
  prepared.completePoints = completePoints;
  prepared.completeAuthorities = completeAuthorities;
  prepared.accepted = true;
  prepared.authorityIndices = std::move(authorityIndices);
  prepared.graphs = std::move(graphs);
  return prepared;
}

SourceChartCompatibility SourcePointLabelSupport::resolve_compatible_chart(
    const std::vector<const geometry::SurfacePoint *> &points,
    const std::vector<const SourceVertexChartAuthority *> &authorities,
    const std::vector<geometry::SurfacePoint> *completePoints,
    const std::vector<SourceVertexChartAuthority> *completeAuthorities) const {
  // Per call: the vertexAuthority pass is prepared for this call alone.
  if (authorities.empty() || !available() || points.empty() ||
      authorities.size() != points.size()) {
    return resolve_compatible_chart(points, authorities, PreparedChartAuthority{});
  }
  return resolve_compatible_chart(
      points, authorities, prepare_chart_authority(completePoints, completeAuthorities));
}

SourceChartCompatibility SourcePointLabelSupport::resolve_compatible_chart(
    const std::vector<const geometry::SurfacePoint *> &points,
    const std::vector<const SourceVertexChartAuthority *> &authorities,
    const PreparedChartAuthority &prepared) const {
  SourceChartCompatibility result;
  if (!available() || points.empty() ||
      (!authorities.empty() && authorities.size() != points.size())) {
    return result;
  }

  struct PointCandidate {
    bool scalar = false;
    bool witnessed = false;
    std::set<int> exactFaces;
  };
  std::vector<std::map<int, PointCandidate>> candidates(points.size());
  if (authorities.empty()) {
    for (std::size_t pointIndex = 0; pointIndex < points.size(); ++pointIndex) {
      const geometry::SurfacePoint *point = points[pointIndex];
      geometry::SurfacePointSourceSupport support;
      std::optional<geometry::SourceProjectionChart> declared;
      std::set<int> scalarComponents;
      std::map<int, std::set<int>> exactFaces;
      if (point == nullptr ||
          !scalar_chart_state(*point, support, declared,
                              scalarComponents, exactFaces)) {
        return {};
      }
      for (const int component : scalarComponents) {
        PointCandidate &candidate = candidates[pointIndex][component];
        candidate.scalar = true;
        candidate.witnessed = true;
        candidate.exactFaces = exactFaces[component];
      }
    }
  } else {
    if (!prepared.accepted) {
      return {};
    }
    const auto *completePoints = prepared.completePoints;
    const auto &authorityIndices = prepared.authorityIndices;
    const auto &graphs = prepared.graphs;
    for (std::size_t pointIndex = 0; pointIndex < points.size(); ++pointIndex) {
      const SourceVertexChartAuthority *pointAuthority = authorities[pointIndex];
      const auto found = authorityIndices.find(pointAuthority);
      if (pointAuthority == nullptr || found == authorityIndices.end() ||
          points[pointIndex] != &(*completePoints)[found->second]) {
        return {};
      }
      const ChartAuthorityRecordGraph &graph = graphs[found->second];
      for (const auto &[component, faces] : graph.exactFaces) {
        if (graph.reachable.count(component) == 0U) {
          continue;
        }
        PointCandidate &candidate = candidates[pointIndex][component];
        candidate.scalar = graph.scalarRoots.count(component) != 0U;
        candidate.witnessed = candidate.scalar ||
                              graph.witnessed.count(component) != 0U;
        candidate.exactFaces = faces;
      }
    }
  }

  std::set<int> commonComponents;
  for (const auto &[component, candidate] : candidates.front()) {
    (void)candidate;
    commonComponents.insert(component);
  }
  for (std::size_t pointIndex = 1; pointIndex < candidates.size();
       ++pointIndex) {
    std::set<int> intersection;
    for (const int component : commonComponents) {
      if (candidates[pointIndex].count(component) != 0U) {
        intersection.insert(component);
      }
    }
    commonComponents = std::move(intersection);
  }
  if (commonComponents.size() != 1U) {
    return {};
  }
  const int selectedComponent = *commonComponents.begin();
  for (std::size_t pointIndex = 0; pointIndex < candidates.size();
       ++pointIndex) {
    const PointCandidate &candidate =
        candidates[pointIndex].at(selectedComponent);
    if (!candidate.scalar && !candidate.witnessed) {
      return {};
    }
  }

  result.chartComponent = selectedComponent;
  result.semanticSide =
      transitionGraph.chart_component_identity(selectedComponent);
  result.chartFaces =
      transitionGraph.chart_component_faces(selectedComponent);
  result.pointFaces.reserve(candidates.size());
  for (const auto &pointCandidates : candidates) {
    const PointCandidate &candidate =
        pointCandidates.at(selectedComponent);
    result.pointFaces.emplace_back(candidate.exactFaces.begin(),
                                   candidate.exactFaces.end());
  }
  return result.valid() ? result : SourceChartCompatibility{};
}

} // namespace directional::validation::source_authoritative_detail

namespace directional::validation::source_authoritative_detail {

Eigen::Vector3d polygon_normal(const Eigen::MatrixXd &vertices,
                                      const std::vector<int> &polygon) {
  Eigen::Vector3d normal = Eigen::Vector3d::Zero();
  if (polygon.size() < 3U) {
    return normal;
  }
  const Eigen::Vector3d origin = vertices.row(polygon[0]).transpose();
  for (std::size_t index = 1; index + 1U < polygon.size(); ++index) {
    const Eigen::Vector3d first =
        vertices.row(polygon[index]).transpose() - origin;
    const Eigen::Vector3d second =
        vertices.row(polygon[index + 1U]).transpose() - origin;
    normal += first.cross(second);
  }
  return normal;
}

} // namespace directional::validation::source_authoritative_detail

namespace directional::validation {

MeshTopologySummary summarize_mesh_topology(const Eigen::MatrixXi &faces) {
  return source_authoritative_detail::summarize_topology(faces);
}

} // namespace directional::validation

namespace directional::validation {

double source_position_tolerance(const Eigen::MatrixXd &sourceVertices,
                                 const double geometricTolerance) {
  const double sourceScale =
      sourceVertices.rows() == 0
          ? 1.0
          : std::max(std::numeric_limits<double>::epsilon(),
                     (sourceVertices.colwise().maxCoeff() -
                      sourceVertices.colwise().minCoeff())
                         .norm());
  return std::max(geometricTolerance, 1.0e-12) * sourceScale * 32.0;
}

SourceAuthoritativeMeshValidationResult
validate_source_authoritative_surface_mesh(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const SourceAuthoritativeMeshValidatorOptions &options) {
  using namespace source_authoritative_detail;
  SourceAuthoritativeMeshValidationResult result;
  result.spatialAccelerationUsed = true;
  if (options.sourceVertices == nullptr || options.sourceFaces == nullptr ||
      options.sourceAuthority == nullptr || options.vertexProvenance == nullptr ||
      options.sourceVertices->cols() != 3 || options.sourceFaces->cols() != 3 ||
      !options.sourceAuthority->matches_source_faces(
          *options.sourceFaces,
          static_cast<std::size_t>(options.sourceVertices->rows()))) {
    result.fail({MeshValidationFailureCode::MissingSourceAuthority});
    return result;
  }
  result.sourceAuthorityUsed = true;
  result.strictValidationUsed =
      options.requireBoundaryAuthority && options.requireFeatureRailAuthority &&
      options.requireLocalSheetCompatibility;
  result.provenanceValidationUsed = true;
  result.featureRailAuthorityUsed = options.requireFeatureRailAuthority;
  result.sourceTopology = summarize_topology(*options.sourceFaces);
  result.boundaryAuthorityUsed =
      options.requireBoundaryAuthority && result.sourceTopology.boundaryLoopCount > 0;
  result.outputTopology = summarize_topology(faces);

  MeshValidatorOptions topologyOptions;
  topologyOptions.topologyOnly = true;
  topologyOptions.requireConsistentOrientation = true;
  topologyOptions.expectedConnectedComponents =
      static_cast<std::size_t>(std::max(0, result.sourceTopology.connectedComponents));
  topologyOptions.authoritativeBoundaryEdges =
      options.authoritativeBoundaryEdges;
  for (const auto &loop : options.authoritativeBoundaryLoops) {
    for (std::size_t index = 0; index < loop.size(); ++index) {
      topologyOptions.authoritativeBoundaryEdges.insert(canonical_edge(
          loop[index], loop[(index + 1U) % loop.size()]));
    }
  }
  topologyOptions.requireAuthoritativeBoundary =
      options.requireBoundaryAuthority &&
      result.sourceTopology.boundaryLoopCount > 0;
  const MeshValidationResult topology =
      MeshValidator::validate_surface_mesh(vertices, faces, topologyOptions);
  for (const MeshValidationIssue &issue : topology.issues) {
    result.fail(issue);
  }

  if (result.outputTopology.connectedComponents !=
      result.sourceTopology.connectedComponents) {
    result.fail({MeshValidationFailureCode::ComponentMerge});
  }
  if (result.outputTopology.eulerCharacteristic !=
      result.sourceTopology.eulerCharacteristic) {
    result.fail({MeshValidationFailureCode::ChangedEulerCharacteristic});
  }

  bool actualBoundaryClosed = true;
  std::vector<std::vector<int>> actualLoops =
      extract_boundary_loops(faces, actualBoundaryClosed);
  bool authorityBoundaryClosed = true;
  std::vector<std::vector<int>> expectedLoops =
      extract_loops_from_edges(topologyOptions.authoritativeBoundaryEdges,
                               authorityBoundaryClosed);
  if (topologyOptions.authoritativeBoundaryEdges.empty()) {
    expectedLoops = options.authoritativeBoundaryLoops;
  }
  for (auto &loop : actualLoops) {
    loop = canonical_loop(loop);
  }
  for (auto &loop : expectedLoops) {
    loop = canonical_loop(loop);
  }
  std::sort(actualLoops.begin(), actualLoops.end());
  std::sort(expectedLoops.begin(), expectedLoops.end());
  result.orderedBoundaryCyclesPassed =
      actualBoundaryClosed && authorityBoundaryClosed &&
      actualLoops == expectedLoops &&
      static_cast<int>(actualLoops.size()) ==
          result.sourceTopology.boundaryLoopCount;
  if (!result.orderedBoundaryCyclesPassed) {
    if (options.requireBoundaryAuthority &&
        result.sourceTopology.boundaryLoopCount > 0 && expectedLoops.empty()) {
      result.fail({MeshValidationFailureCode::MissingBoundaryAuthority});
    } else {
      result.fail({MeshValidationFailureCode::ChangedBoundaryLoop});
    }
  }

  std::map<std::pair<int, int>, int> outputEdges;
  for (int face = 0; face < faces.rows(); ++face) {
    const std::vector<int> polygon = face_vertices(faces, face);
    for (std::size_t index = 0; index < polygon.size(); ++index) {
      ++outputEdges[canonical_edge(polygon[index],
                                   polygon[(index + 1U) % polygon.size()])];
    }
  }
  result.featureRailsPassed =
      options.authoritativeFeatureRails.size() == options.expectedFeatureRailCount;
  for (const auto &rail : options.authoritativeFeatureRails) {
    if (rail.size() < 2U) {
      result.featureRailsPassed = false;
      continue;
    }
    for (std::size_t index = 0; index + 1U < rail.size(); ++index) {
      if (outputEdges.count(canonical_edge(rail[index], rail[index + 1U])) == 0) {
        result.featureRailsPassed = false;
      }
    }
  }
  if (options.requireFeatureRailAuthority && !result.featureRailsPassed) {
    result.fail({MeshValidationFailureCode::MissingFeatureRail});
  }

  const auto &provenance = *options.vertexProvenance;
  const SourcePointLabelSupport labelSupport(
      options.sourceFaces, options.sourceAuthority,
      &options.sourceHardFeatureEdges);
  const double positionTolerance = source_position_tolerance(
      *options.sourceVertices, options.geometricTolerance);
  result.provenanceCoverageComplete =
      provenance.size() >= static_cast<std::size_t>(vertices.rows());
  if (!result.provenanceCoverageComplete) {
    result.fail({MeshValidationFailureCode::MissingProvenance});
  }
  const bool chartAuthorityCardinalityValid =
      options.vertexChartAuthority == nullptr ||
      options.vertexChartAuthority->size() ==
          static_cast<std::size_t>(vertices.rows());
  // The source binding is loop-invariant: check it once, not once per vertex.
  const bool sourceBound =
      options.sourceAuthority != nullptr &&
      options.sourceAuthority->matches_source_faces(
          *options.sourceFaces,
          static_cast<std::size_t>(options.sourceVertices->rows()));

  for (int vertex = 0; vertex < vertices.rows(); ++vertex) {
    if (static_cast<std::size_t>(vertex) >= provenance.size()) {
      continue;
    }
    const geometry::SurfacePoint &point =
        provenance[static_cast<std::size_t>(vertex)];
    if (!point.valid() || point.face < 0 ||
        point.face >= options.sourceFaces->rows() ||
        !point.barycentric.allFinite() ||
        std::abs(point.barycentric.sum() - 1.0) > 1.0e-7 ||
        point.barycentric.minCoeff() < -1.0e-8 ||
        point.barycentric.maxCoeff() > 1.0 + 1.0e-8) {
      result.provenanceCoverageComplete = false;
      result.fail({MeshValidationFailureCode::InvalidProvenance, vertex});
      continue;
    }
    const int a = (*options.sourceFaces)(point.face, 0);
    const int b = (*options.sourceFaces)(point.face, 1);
    const int c = (*options.sourceFaces)(point.face, 2);
    if (a < 0 || b < 0 || c < 0 || a >= options.sourceVertices->rows() ||
        b >= options.sourceVertices->rows() || c >= options.sourceVertices->rows()) {
      result.provenanceCoverageComplete = false;
      result.fail({MeshValidationFailureCode::InvalidProvenance, vertex});
      continue;
    }
    const Eigen::Vector3d reconstructed =
        point.barycentric(0) * options.sourceVertices->row(a).transpose() +
        point.barycentric(1) * options.sourceVertices->row(b).transpose() +
        point.barycentric(2) * options.sourceVertices->row(c).transpose();
    if ((vertices.row(vertex).transpose() - reconstructed).norm() >
            positionTolerance ||
        (point.position - reconstructed).norm() > positionTolerance) {
      result.provenanceCoverageComplete = false;
      result.fail({MeshValidationFailureCode::SourcePositionMismatch, vertex});
    }
    if (sourceBound) {
      const auto sourceFaceId = authority::SourceFaceId::from_index(
          point.face, options.sourceAuthority->face_count());
      if (!sourceFaceId) {
        result.fail({MeshValidationFailureCode::InvalidProvenance, vertex});
      }
    }
  }

  result.localSheetCompatibilityPassed = true;
  if (options.requireLocalSheetCompatibility &&
      (!sourceBound || !chartAuthorityCardinalityValid)) {
    result.localSheetCompatibilityPassed = false;
    if (!chartAuthorityCardinalityValid) {
      result.fail({MeshValidationFailureCode::LocalSheetMismatch});
    } else {
      result.fail({MeshValidationFailureCode::MissingSourceAuthority});
    }
  }
  // The authority pass reads no face, so it runs once for every face and
  // edge check below instead of once per call.
  const PreparedChartAuthority preparedChartAuthority =
      options.vertexChartAuthority != nullptr && chartAuthorityCardinalityValid
          ? labelSupport.prepare_chart_authority(&provenance,
                                                 options.vertexChartAuthority)
          : PreparedChartAuthority{};
  for (int face = 0; face < faces.rows(); ++face) {
    const std::vector<int> polygon = face_vertices(faces, face);
    // Two distinct corners of one face within the position tolerance coincide:
    // an edge has collapsed, or the face is pinched. The exact area and
    // intersection tests cannot see this, because binary64 corners a rounding
    // distance apart are distinct points with a nonzero exact area.
    for (std::size_t first = 0; first < polygon.size(); ++first) {
      for (std::size_t second = first + 1U; second < polygon.size(); ++second) {
        if (polygon[first] == polygon[second]) {
          continue;
        }
        if ((vertices.row(polygon[first]) - vertices.row(polygon[second]))
                .norm() <= positionTolerance) {
          result.fail({MeshValidationFailureCode::CoincidentFaceCorners,
                       polygon[first], polygon[first], polygon[second], face});
        }
      }
    }
    std::vector<const geometry::SurfacePoint *> facePoints;
    std::vector<const SourceVertexChartAuthority *> faceAuthorities;
    facePoints.reserve(polygon.size());
    faceAuthorities.reserve(polygon.size());
    int invalidVertex = -1;
    bool faceProvenanceValid = chartAuthorityCardinalityValid;
    for (const int vertex : polygon) {
      if (vertex < 0 || static_cast<std::size_t>(vertex) >= provenance.size()) {
        invalidVertex = vertex;
        faceProvenanceValid = false;
        break;
      }
      facePoints.push_back(&provenance[static_cast<std::size_t>(vertex)]);
      if (options.vertexChartAuthority != nullptr &&
          chartAuthorityCardinalityValid) {
        faceAuthorities.push_back(&(*options.vertexChartAuthority)[
            static_cast<std::size_t>(vertex)]);
      }
    }
    const SourceChartCompatibility faceChart =
        faceProvenanceValid
            ? labelSupport.resolve_compatible_chart(facePoints,
                                                    faceAuthorities,
                                                    preparedChartAuthority)
            : SourceChartCompatibility{};
    if (options.requireLocalSheetCompatibility && !faceChart.valid()) {
      result.localSheetCompatibilityPassed = false;
      result.fail({MeshValidationFailureCode::LocalSheetMismatch,
                   invalidVertex, -1, -1, face});
    }

    int authoritativeSourceFace = -1;
    if (options.outputQuadSourceFaces != nullptr && face >= 0 &&
        face < static_cast<int>(options.outputQuadSourceFaces->size())) {
      authoritativeSourceFace =
          (*options.outputQuadSourceFaces)[static_cast<std::size_t>(face)];
      if (authoritativeSourceFace >= 0 && faceChart.valid() &&
          !std::binary_search(faceChart.chartFaces.begin(),
                              faceChart.chartFaces.end(),
                              authoritativeSourceFace)) {
        result.localSheetCompatibilityPassed = false;
        result.fail({MeshValidationFailureCode::LocalSheetMismatch,
                     -1, -1, -1, face});
        authoritativeSourceFace = -1;
      }
    }
    // Source faces whose cycles sum to the source normal (duplicates kept).
    std::vector<int> normalSourceFaces;
    if (authoritativeSourceFace >= 0) {
      normalSourceFaces.push_back(authoritativeSourceFace);
    } else if (faceChart.valid()) {
      std::set<int> exactFaceAuthority;
      for (const std::vector<int> &pointFaces : faceChart.pointFaces) {
        exactFaceAuthority.insert(pointFaces.begin(), pointFaces.end());
      }
      normalSourceFaces.assign(exactFaceAuthority.begin(),
                               exactFaceAuthority.end());
    } else {
      for (const int vertex : polygon) {
        if (vertex < 0 ||
            static_cast<std::size_t>(vertex) >= provenance.size()) {
          continue;
        }
        normalSourceFaces.push_back(
            provenance[static_cast<std::size_t>(vertex)].face);
      }
    }
    // The flip test needs the sign of dot(outputNormal, sourceNormal) when
    // both normals are nonzero. A certified nonzero sign decides it; the
    // exact rational normals decide only when the filter is undecided.
    std::vector<Eigen::Vector3d> outputPoints;
    outputPoints.reserve(polygon.size());
    for (const int vertex : polygon) {
      outputPoints.push_back(vertices.row(vertex).transpose());
    }
    numerics::certified_sign::CrossCycleSum outputSum;
    outputSum.add_cycle(outputPoints.data(), outputPoints.size());
    numerics::certified_sign::CrossCycleSum sourceSum;
    for (const int sourceFace : normalSourceFaces) {
      if (sourceFace < 0 || sourceFace >= options.sourceFaces->rows()) {
        continue;
      }
      const std::array<Eigen::Vector3d, 3> sourceCycle = {
          options.sourceVertices->row((*options.sourceFaces)(sourceFace, 0))
              .transpose(),
          options.sourceVertices->row((*options.sourceFaces)(sourceFace, 1))
              .transpose(),
          options.sourceVertices->row((*options.sourceFaces)(sourceFace, 2))
              .transpose()};
      sourceSum.add_cycle(sourceCycle.data(), sourceCycle.size());
    }
    const int flipSign =
        numerics::certified_sign::certified_dot_sign(outputSum, sourceSum);
    if (flipSign < 0) {
      result.fail({MeshValidationFailureCode::FlippedFace, -1, -1, -1,
                   face});
    } else if (flipSign == 0) {
      std::vector<exact_predicates::ExactPoint3> outputCorners;
      outputCorners.reserve(polygon.size());
      for (const int vertex : polygon) {
        outputCorners.push_back(exact_vertex(vertices, vertex));
      }
      const exact_predicates::ExactPoint3 outputNormal =
          exact_predicates::exact_polygon_normal(outputCorners);
      exact_predicates::ExactPoint3 sourceNormal =
          exact_predicates::exact_point(Eigen::Vector3d::Zero());
      for (const int sourceFace : normalSourceFaces) {
        if (sourceFace < 0 || sourceFace >= options.sourceFaces->rows()) {
          continue;
        }
        const auto source_corner = [&](const int corner) {
          return exact_vertex(*options.sourceVertices,
                              (*options.sourceFaces)(sourceFace, corner));
        };
        const exact_predicates::ExactPoint3 sa = source_corner(0);
        const exact_predicates::ExactPoint3 sb = source_corner(1);
        const exact_predicates::ExactPoint3 sc = source_corner(2);
        sourceNormal = exact_predicates::exact_add(
            sourceNormal, exact_predicates::exact_cross(
                              exact_predicates::exact_sub(sb, sa),
                              exact_predicates::exact_sub(sc, sa)));
      }
      if (!exact_predicates::exact_is_zero(outputNormal) &&
          !exact_predicates::exact_is_zero(sourceNormal) &&
          exact_predicates::exact_sign(
              exact_predicates::exact_dot(outputNormal, sourceNormal)) <= 0) {
        result.fail({MeshValidationFailureCode::FlippedFace, -1, -1, -1,
                     face});
      }
    }
  }

  const std::vector<TrianglePrimitive> triangles =
      triangulate_faces(vertices, faces);
  std::vector<Aabb> triangleBoxes;
  triangleBoxes.reserve(triangles.size());
  for (const TrianglePrimitive &triangle : triangles) {
    triangleBoxes.push_back(triangle.bounds);
  }
  const AabbTree triangleTree(triangleBoxes);
  bool selfIntersectionFound = false;
  for (int first = 0; first < static_cast<int>(triangles.size()) &&
                      !selfIntersectionFound;
       ++first) {
    triangleTree.query(triangleBoxes[static_cast<std::size_t>(first)],
                       [&](const int second) {
      if (selfIntersectionFound || second <= first ||
          triangles[static_cast<std::size_t>(first)].parentFace ==
              triangles[static_cast<std::size_t>(second)].parentFace) {
        return;
      }
      const int firstParent =
          triangles[static_cast<std::size_t>(first)].parentFace;
      const int secondParent =
          triangles[static_cast<std::size_t>(second)].parentFace;
      const std::vector<int> firstPolygon =
          face_vertices(faces, firstParent);
      const std::vector<int> secondPolygon =
          face_vertices(faces, secondParent);
      const bool adjacentAtOutputVertex = std::any_of(
          firstPolygon.begin(), firstPolygon.end(), [&](const int vertex) {
            return std::find(secondPolygon.begin(), secondPolygon.end(),
                             vertex) != secondPolygon.end();
          });
      // Incident output faces are allowed to meet along their shared vertex
      // or edge. Their local fan is checked separately by incidence,
      // orientation, bow-tie, convexity, and Jacobian tests; treating a legal
      // shared-edge contact as a global self-intersection produces false
      // positives after polygon triangulation.
      if (adjacentAtOutputVertex) {
        return;
      }
      if (triangles_intersect(vertices,
                              triangles[static_cast<std::size_t>(first)],
                              triangles[static_cast<std::size_t>(second)])) {
        const int firstFace =
            triangles[static_cast<std::size_t>(first)].parentFace;
        const int secondFace =
            triangles[static_cast<std::size_t>(second)].parentFace;
        result.fail({MeshValidationFailureCode::SelfIntersectingFace, -1,
                     firstFace, secondFace, secondFace});
        selfIntersectionFound = true;
      }
    });
  }

  std::vector<Aabb> pointBoxes(static_cast<std::size_t>(vertices.rows()));
  for (int vertex = 0; vertex < vertices.rows(); ++vertex) {
    pointBoxes[static_cast<std::size_t>(vertex)].expand(
        vertices.row(vertex).transpose());
  }
  const AabbTree pointTree(pointBoxes);
  for (const auto &[edge, incidence] : outputEdges) {
    (void)incidence;
    const Eigen::Vector3d a = vertices.row(edge.first).transpose();
    const Eigen::Vector3d b = vertices.row(edge.second).transpose();
    const exact_predicates::ExactPoint3 exactA = exact_predicates::exact_point(a);
    const exact_predicates::ExactPoint3 exactB = exact_predicates::exact_point(b);
    Aabb edgeBox;
    edgeBox.expand(a);
    edgeBox.expand(b);
    pointTree.query(edgeBox, [&](const int vertex) {
      if (vertex == edge.first || vertex == edge.second ||
          static_cast<std::size_t>(std::max({vertex, edge.first, edge.second})) >=
              provenance.size()) {
        return;
      }
      const std::vector<const geometry::SurfacePoint *> edgePoints = {
          &provenance[static_cast<std::size_t>(vertex)],
          &provenance[static_cast<std::size_t>(edge.first)],
          &provenance[static_cast<std::size_t>(edge.second)]};
      std::vector<const SourceVertexChartAuthority *> edgeAuthorities;
      if (options.vertexChartAuthority != nullptr &&
          chartAuthorityCardinalityValid) {
        edgeAuthorities = {
            &(*options.vertexChartAuthority)[static_cast<std::size_t>(vertex)],
            &(*options.vertexChartAuthority)[
                static_cast<std::size_t>(edge.first)],
            &(*options.vertexChartAuthority)[
                static_cast<std::size_t>(edge.second)]};
      }
      if (!labelSupport.have_compatible_chart(edgePoints, edgeAuthorities,
                                              preparedChartAuthority)) {
        return;
      }
      // A vertex exactly on a non-incident edge refuses (no tolerance band).
      if (exact_predicates::exact_point_on_open_segment(
              exact_vertex(vertices, vertex), exactA, exactB)) {
        result.fail({MeshValidationFailureCode::GeometricVertexOnUnsplitEdge,
                     vertex, edge.first, edge.second, -1});
      }
    });
  }

  return result;
}

} // namespace directional::validation
