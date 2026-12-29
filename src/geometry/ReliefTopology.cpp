#include <directional/geometry/ReliefTopology.h>

namespace directional::geometry::relief_topology_detail {

std::uint64_t edge_key(const int a, const int b) {
  const auto lo = static_cast<std::uint32_t>(std::min(a, b));
  const auto hi = static_cast<std::uint32_t>(std::max(a, b));
  return (static_cast<std::uint64_t>(lo) << 32u) | hi;
}

} // namespace directional::geometry::relief_topology_detail

namespace directional::geometry::relief_topology_detail {

bool symbolic_less(const ExactReliefOrder &order, const int a, const int b) {
  return order.rank[static_cast<std::size_t>(a)] <
         order.rank[static_cast<std::size_t>(b)];
}

void validate_relief_options(const ReliefOptions &options) {
  const double weights[] = {options.featureWeight, options.curvatureWeight,
                            options.densityWeight, options.thicknessWeight,
                            options.patchEnergyWeight};
  for (const double weight : weights) {
    if (!std::isfinite(weight) || weight < 0.0) {
      throw std::invalid_argument(
          "relief weights must be finite and nonnegative.");
    }
  }
  if (!std::isfinite(options.persistenceThreshold)) {
    throw std::invalid_argument("relief persistence threshold must be finite.");
  }
}

} // namespace directional::geometry::relief_topology_detail

namespace directional::geometry::relief_topology_detail {

Eigen::RowVector3d row3(const Eigen::MatrixXd &vertices,
                               const int vertex) {
  return {vertices(vertex, 0), vertices(vertex, 1), vertices(vertex, 2)};
}

} // namespace directional::geometry::relief_topology_detail

namespace directional::geometry::relief_topology_detail {

std::vector<std::vector<int>>
vertex_neighbors_from_faces(const int vertexCount, const Eigen::MatrixXi &faces) {
  std::vector<std::set<int>> sets(static_cast<std::size_t>(vertexCount));
  for (int face = 0; face < faces.rows(); ++face) {
    for (int corner = 0; corner < 3; ++corner) {
      const int a = faces(face, corner);
      const int b = faces(face, (corner + 1) % 3);
      if (a < 0 || b < 0 || a >= vertexCount || b >= vertexCount || a == b) {
        continue;
      }
      sets[static_cast<std::size_t>(a)].insert(b);
      sets[static_cast<std::size_t>(b)].insert(a);
    }
  }
  std::vector<std::vector<int>> result(static_cast<std::size_t>(vertexCount));
  for (int vertex = 0; vertex < vertexCount; ++vertex) {
    result[static_cast<std::size_t>(vertex)].assign(
        sets[static_cast<std::size_t>(vertex)].begin(),
        sets[static_cast<std::size_t>(vertex)].end());
  }
  return result;
}

} // namespace directional::geometry::relief_topology_detail

namespace directional::geometry::relief_topology_detail {

std::map<int, std::set<int>>
link_adjacency(const Eigen::MatrixXi &faces, const int center) {
  std::map<int, std::set<int>> adjacency;
  for (int face = 0; face < faces.rows(); ++face) {
    int local = -1;
    for (int corner = 0; corner < 3; ++corner) {
      if (faces(face, corner) == center) {
        local = corner;
        break;
      }
    }
    if (local < 0) {
      continue;
    }
    const int a = faces(face, (local + 1) % 3);
    const int b = faces(face, (local + 2) % 3);
    adjacency[a].insert(b);
    adjacency[b].insert(a);
  }
  return adjacency;
}

} // namespace directional::geometry::relief_topology_detail

namespace directional::geometry::relief_topology_detail {

int count_restricted_components(const std::map<int, std::set<int>> &graph,
                                       const std::set<int> &enabled) {
  if (enabled.empty()) {
    return 0;
  }
  std::set<int> visited;
  int components = 0;
  for (const int seed : enabled) {
    if (visited.count(seed) != 0) {
      continue;
    }
    ++components;
    std::vector<int> stack{seed};
    visited.insert(seed);
    while (!stack.empty()) {
      const int vertex = stack.back();
      stack.pop_back();
      const auto found = graph.find(vertex);
      if (found == graph.end()) {
        continue;
      }
      for (const int next : found->second) {
        if (enabled.count(next) != 0 && visited.insert(next).second) {
          stack.push_back(next);
        }
      }
    }
  }
  return components;
}

} // namespace directional::geometry::relief_topology_detail

namespace directional::geometry::relief_topology_detail {

void append_unique_sorted(std::vector<int> &values, const int value,
                                 const int vertexCount) {
  if (value >= 0 && value < vertexCount) {
    values.push_back(value);
  }
}

} // namespace directional::geometry::relief_topology_detail

namespace directional::geometry::relief_topology_detail {

Eigen::VectorXd zero_or_validate(const Eigen::VectorXd &values,
                                        const int count, const char *name) {
  if (values.size() == 0) {
    return Eigen::VectorXd::Zero(count);
  }
  if (values.size() != count) {
    throw std::invalid_argument(std::string(name) + " has the wrong size.");
  }
  return values;
}

} // namespace directional::geometry::relief_topology_detail

namespace directional::geometry {

std::vector<ENumber> compute_salience_relief(const ReliefInput &input,
                                             const ReliefOptions &options) {
  relief_topology_detail::validate_relief_options(options);
  const int count = static_cast<int>(
      std::max({input.salience.size(), input.curvature.size(),
                input.density.size(), input.thickness.size(),
                input.patchEnergy.size()}));
  if (count <= 0) {
    return {};
  }

  const Eigen::VectorXd salience =
      relief_topology_detail::zero_or_validate(input.salience, count,
                                               "salience");
  const Eigen::VectorXd curvature =
      relief_topology_detail::zero_or_validate(input.curvature, count,
                                               "curvature");
  const Eigen::VectorXd density =
      relief_topology_detail::zero_or_validate(input.density, count, "density");
  const Eigen::VectorXd thickness =
      relief_topology_detail::zero_or_validate(input.thickness, count,
                                               "thickness");
  const Eigen::VectorXd patchEnergy =
      relief_topology_detail::zero_or_validate(input.patchEnergy, count,
                                               "patchEnergy");

  Eigen::VectorXd inverseThickness(count);
  for (int vertex = 0; vertex < count; ++vertex) {
    inverseThickness[vertex] =
        std::isfinite(thickness[vertex])
            ? options.baseSize / (std::max(0.0, thickness[vertex]) +
                                  options.thicknessEpsilon)
            : 0.0;
  }

  const Eigen::VectorXd normalizedSalience =
      adaptive_target_size_detail::robust_normalize(salience, count);
  const Eigen::VectorXd normalizedCurvature =
      adaptive_target_size_detail::robust_normalize(curvature.cwiseAbs(), count);
  const Eigen::VectorXd normalizedDensity =
      adaptive_target_size_detail::robust_normalize(density, count);
  const Eigen::VectorXd normalizedThickness =
      adaptive_target_size_detail::robust_normalize(inverseThickness, count);
  const Eigen::VectorXd normalizedPatch =
      adaptive_target_size_detail::robust_normalize(patchEnergy, count);

  // The normalized terms are the doubles produced above. The weights are doubles
  // too. Their products and sums are exact rationals, so relief order does not
  // depend on rounding or on floating-point contraction. The floating origin of
  // the normalized terms (robust_normalize and the inverse-thickness division) is
  // outside this rule; see E02-T09.
  std::vector<ENumber> relief(static_cast<std::size_t>(count));
  for (int vertex = 0; vertex < count; ++vertex) {
    relief[static_cast<std::size_t>(vertex)] =
        ENumber(options.featureWeight) *
            ENumber(normalizedSalience[vertex]) +
        ENumber(options.curvatureWeight) *
            ENumber(normalizedCurvature[vertex]) +
        ENumber(options.densityWeight) * ENumber(normalizedDensity[vertex]) +
        ENumber(options.thicknessWeight) *
            ENumber(normalizedThickness[vertex]) +
        ENumber(options.patchEnergyWeight) *
            ENumber(normalizedPatch[vertex]);
  }
  return relief;
}

ExactReliefOrder build_exact_relief_order(const Eigen::MatrixXd &vertices,
                                          std::vector<ENumber> values) {
  const int count = static_cast<int>(values.size());
  if (vertices.rows() != count || vertices.cols() != 3) {
    throw std::invalid_argument("relief values must match the vertex positions.");
  }
  const auto position_less = [&](const int a, const int b) {
    for (int axis = 0; axis < 3; ++axis) {
      if (vertices(a, axis) != vertices(b, axis)) {
        return vertices(a, axis) < vertices(b, axis);
      }
    }
    return false;
  };
  std::vector<int> sorted(static_cast<std::size_t>(count));
  std::iota(sorted.begin(), sorted.end(), 0);
  std::sort(sorted.begin(), sorted.end(), [&](const int a, const int b) {
    const auto ia = static_cast<std::size_t>(a);
    const auto ib = static_cast<std::size_t>(b);
    if (values[ia] == values[ib]) {
      return position_less(a, b);
    }
    return values[ia] < values[ib];
  });

  ExactReliefOrder order;
  order.rank.assign(static_cast<std::size_t>(count), 0);
  for (int position = 0; position < count; ++position) {
    const int vertex = sorted[static_cast<std::size_t>(position)];
    if (position > 0) {
      // Equal values and equal positions are contiguous after sorting.
      const int previous = sorted[static_cast<std::size_t>(position - 1)];
      if (values[static_cast<std::size_t>(previous)] ==
              values[static_cast<std::size_t>(vertex)] &&
          !position_less(previous, vertex) && !position_less(vertex, previous)) {
        throw std::invalid_argument(
            "distinct relief vertices share an exact value and position.");
      }
    }
    order.rank[static_cast<std::size_t>(vertex)] = position;
  }
  order.values = std::move(values);
  return order;
}

} // namespace directional::geometry

namespace directional::geometry {

std::vector<ReliefCriticalPoint>
classify_pl_critical_points(const Eigen::MatrixXi &faces,
                            const ExactReliefOrder &reliefOrder) {
  const int vertexCount = static_cast<int>(reliefOrder.rank.size());
  std::vector<ReliefCriticalPoint> points(static_cast<std::size_t>(vertexCount));
  for (int vertex = 0; vertex < vertexCount; ++vertex) {
    const std::map<int, std::set<int>> link =
        relief_topology_detail::link_adjacency(faces, vertex);
    std::set<int> lower;
    std::set<int> upper;
    for (const auto &[neighbor, adjacent] : link) {
      (void)adjacent;
      if (relief_topology_detail::symbolic_less(reliefOrder, neighbor, vertex)) {
        lower.insert(neighbor);
      } else {
        upper.insert(neighbor);
      }
    }
    ReliefCriticalPoint point;
    point.vertex = vertex;
    point.lowerComponents =
        relief_topology_detail::count_restricted_components(link, lower);
    point.upperComponents =
        relief_topology_detail::count_restricted_components(link, upper);
    if (lower.empty()) {
      point.type = ReliefCriticalType::Minimum;
    } else if (upper.empty()) {
      point.type = ReliefCriticalType::Maximum;
    } else if (point.lowerComponents == 1 && point.upperComponents == 1) {
      point.type = ReliefCriticalType::Regular;
    } else {
      point.type = ReliefCriticalType::Saddle;
      point.multiplicity =
          std::max(point.lowerComponents, point.upperComponents) - 1;
    }
    points[static_cast<std::size_t>(vertex)] = point;
  }
  return points;
}

} // namespace directional::geometry

namespace directional::geometry {

std::vector<ReliefPersistencePair>
compute_relief_persistence_pairs(const Eigen::MatrixXd &vertices,
                                 const Eigen::MatrixXi &faces,
                                 const ExactReliefOrder &reliefOrder,
                                 const double threshold) {
  const int vertexCount = static_cast<int>(reliefOrder.rank.size());
  const auto graph =
      relief_topology_detail::vertex_neighbors_from_faces(vertexCount, faces);
  std::vector<ReliefPersistencePair> pairs;

  const auto run_pass = [&](const bool ascending) {
    std::vector<int> order(vertexCount);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](const int a, const int b) {
      if (ascending) {
        return relief_topology_detail::symbolic_less(reliefOrder, a, b);
      }
      return relief_topology_detail::symbolic_less(reliefOrder, b, a);
    });

    relief_topology_detail::UnionFind uf(vertexCount);
    std::vector<unsigned char> active(static_cast<std::size_t>(vertexCount), 0);
    std::vector<int> extremum(static_cast<std::size_t>(vertexCount), -1);
    for (const int vertex : order) {
      active[static_cast<std::size_t>(vertex)] = 1;
      extremum[static_cast<std::size_t>(vertex)] = vertex;
      std::set<int> adjacentRoots;
      for (const int neighbor : graph[static_cast<std::size_t>(vertex)]) {
        if (active[static_cast<std::size_t>(neighbor)] != 0) {
          adjacentRoots.insert(uf.find(neighbor));
        }
      }
      if (adjacentRoots.empty()) {
        continue;
      }

      int keepRoot = *adjacentRoots.begin();
      for (const int root : adjacentRoots) {
        const int currentExtremum = extremum[static_cast<std::size_t>(root)];
        const int keepExtremum = extremum[static_cast<std::size_t>(keepRoot)];
        const bool rootIsBetter =
            ascending ? relief_topology_detail::symbolic_less(
                            reliefOrder, currentExtremum, keepExtremum)
                      : relief_topology_detail::symbolic_less(
                            reliefOrder, keepExtremum, currentExtremum);
        if (rootIsBetter) {
          keepRoot = root;
        }
      }
      uf.unite_keep(vertex, keepRoot, keepRoot);
      for (const int root : adjacentRoots) {
        const int currentRoot = uf.find(root);
        const int currentExtremum =
            extremum[static_cast<std::size_t>(currentRoot)];
        const int keepExtremum = extremum[static_cast<std::size_t>(keepRoot)];
        if (currentExtremum == keepExtremum) {
          continue;
        }
        ReliefPersistencePair pair;
        pair.extremum = currentExtremum;
        pair.saddle = vertex;
        pair.minimumPair = ascending;
        // Exact gap against the exact threshold. The double is for diagnostics only.
        const ENumber gap =
            (reliefOrder.values[static_cast<std::size_t>(vertex)] -
             reliefOrder.values[static_cast<std::size_t>(currentExtremum)])
                .abs();
        pair.persistence = static_cast<double>(gap.to_double());
        pair.canceled = gap < ENumber(threshold);
        pairs.push_back(pair);
        uf.unite_keep(keepRoot, currentRoot, keepRoot);
        extremum[static_cast<std::size_t>(uf.find(keepRoot))] = keepExtremum;
      }
    }
  };

  (void)vertices;
  run_pass(true);
  run_pass(false);
  std::sort(pairs.begin(), pairs.end(),
            [](const ReliefPersistencePair &a,
               const ReliefPersistencePair &b) {
              if (a.persistence != b.persistence) {
                return a.persistence < b.persistence;
              }
              if (a.extremum != b.extremum) {
                return a.extremum < b.extremum;
              }
              if (a.saddle != b.saddle) {
                return a.saddle < b.saddle;
              }
              return a.minimumPair > b.minimumPair;
            });
  return pairs;
}

} // namespace directional::geometry

namespace directional::geometry {

Eigen::VectorXi watershed_to_roots(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const std::vector<int> &roots,
    const std::set<std::uint64_t> &barrierEdges) {
  using QueueItem = std::tuple<double, int, int>;
  struct Greater {
    bool operator()(const QueueItem &a, const QueueItem &b) const {
      if (std::get<0>(a) != std::get<0>(b)) {
        return std::get<0>(a) > std::get<0>(b);
      }
      if (std::get<1>(a) != std::get<1>(b)) {
        return std::get<1>(a) > std::get<1>(b);
      }
      return std::get<2>(a) > std::get<2>(b);
    }
  };

  const int vertexCount = static_cast<int>(vertices.rows());
  const auto graph =
      relief_topology_detail::vertex_neighbors_from_faces(vertexCount, faces);
  Eigen::VectorXi labels = Eigen::VectorXi::Constant(vertexCount, -1);
  Eigen::VectorXd costs =
      Eigen::VectorXd::Constant(vertexCount, std::numeric_limits<double>::infinity());
  std::priority_queue<QueueItem, std::vector<QueueItem>, Greater> queue;

  std::vector<int> sortedRoots = roots;
  std::sort(sortedRoots.begin(), sortedRoots.end());
  sortedRoots.erase(std::unique(sortedRoots.begin(), sortedRoots.end()),
                    sortedRoots.end());
  for (int rootIndex = 0; rootIndex < static_cast<int>(sortedRoots.size());
       ++rootIndex) {
    const int root = sortedRoots[static_cast<std::size_t>(rootIndex)];
    if (root < 0 || root >= vertexCount) {
      continue;
    }
    labels[root] = rootIndex;
    costs[root] = 0.0;
    queue.push({0.0, rootIndex, root});
  }

  while (!queue.empty()) {
    const auto [cost, root, vertex] = queue.top();
    queue.pop();
    if (labels[vertex] != root || cost != costs[vertex]) {
      continue;
    }
    for (const int neighbor : graph[static_cast<std::size_t>(vertex)]) {
      if (barrierEdges.count(relief_topology_detail::edge_key(vertex, neighbor)) != 0) {
        continue;
      }
      const double edgeLength =
          (relief_topology_detail::row3(vertices, vertex) -
           relief_topology_detail::row3(vertices, neighbor))
              .norm();
      const double candidate = cost + edgeLength;
      if (candidate + 1.0e-14 < costs[neighbor] ||
          (std::abs(candidate - costs[neighbor]) <= 1.0e-14 &&
           root < labels[neighbor])) {
        costs[neighbor] = candidate;
        labels[neighbor] = root;
        queue.push({candidate, root, neighbor});
      }
    }
  }
  return labels;
}

} // namespace directional::geometry

namespace directional::geometry {

Eigen::VectorXd normalized_dijkstra_to_roots(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const std::vector<int> &roots, const Eigen::VectorXd &targetSize,
    const std::set<std::uint64_t> &barrierEdges) {
  using QueueItem = std::pair<double, int>;
  struct Greater {
    bool operator()(const QueueItem &a, const QueueItem &b) const {
      if (a.first != b.first) {
        return a.first > b.first;
      }
      return a.second > b.second;
    }
  };
  const int vertexCount = static_cast<int>(vertices.rows());
  const auto graph =
      relief_topology_detail::vertex_neighbors_from_faces(vertexCount, faces);
  Eigen::VectorXd distances =
      Eigen::VectorXd::Constant(vertexCount, std::numeric_limits<double>::infinity());
  std::priority_queue<QueueItem, std::vector<QueueItem>, Greater> queue;
  for (const int root : roots) {
    if (root < 0 || root >= vertexCount) {
      continue;
    }
    if (distances[root] > 0.0) {
      distances[root] = 0.0;
      queue.push({0.0, root});
    }
  }
  const auto safe_size = [&](const int vertex) {
    if (vertex >= 0 && vertex < targetSize.size() && std::isfinite(targetSize[vertex]) &&
        targetSize[vertex] > 0.0) {
      return targetSize[vertex];
    }
    return 1.0;
  };
  while (!queue.empty()) {
    const auto [distance, vertex] = queue.top();
    queue.pop();
    if (distance != distances[vertex]) {
      continue;
    }
    for (const int neighbor : graph[static_cast<std::size_t>(vertex)]) {
      if (barrierEdges.count(relief_topology_detail::edge_key(vertex, neighbor)) != 0) {
        continue;
      }
      const double h = 0.5 * (safe_size(vertex) + safe_size(neighbor));
      const double edgeLength =
          (relief_topology_detail::row3(vertices, vertex) -
           relief_topology_detail::row3(vertices, neighbor))
              .norm();
      const double candidate = distance + edgeLength / std::max(h, 1.0e-12);
      if (candidate + 1.0e-14 < distances[neighbor]) {
        distances[neighbor] = candidate;
        queue.push({candidate, neighbor});
      }
    }
  }
  return distances;
}

} // namespace directional::geometry

namespace directional::geometry {

std::vector<ReliefBranch> trace_relief_branches(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const ExactReliefOrder &reliefOrder,
    const std::vector<ReliefCriticalPoint> &criticalPoints,
    const std::set<std::uint64_t> &barrierEdges) {
  const int vertexCount = static_cast<int>(vertices.rows());
  const auto graph =
      relief_topology_detail::vertex_neighbors_from_faces(vertexCount, faces);
  std::vector<ReliefBranch> branches;

  const auto better = [&](const int a, const int b, const bool ascending) {
    return ascending ? relief_topology_detail::symbolic_less(reliefOrder, a, b)
                     : relief_topology_detail::symbolic_less(reliefOrder, b, a);
  };
  const auto is_extremum = [&](const int vertex, const bool ascending) {
    if (vertex < 0 || vertex >= static_cast<int>(criticalPoints.size())) {
      return false;
    }
    return ascending
               ? criticalPoints[static_cast<std::size_t>(vertex)].type ==
                     ReliefCriticalType::Maximum
               : criticalPoints[static_cast<std::size_t>(vertex)].type ==
                     ReliefCriticalType::Minimum;
  };

  for (const ReliefCriticalPoint &point : criticalPoints) {
    if (point.type != ReliefCriticalType::Saddle) {
      continue;
    }
    for (const bool ascending : {false, true}) {
      std::vector<int> seeds;
      for (const int neighbor : graph[static_cast<std::size_t>(point.vertex)]) {
        if (barrierEdges.count(relief_topology_detail::edge_key(point.vertex,
                                                                neighbor)) != 0) {
          continue;
        }
        if (better(point.vertex, neighbor, ascending)) {
          seeds.push_back(neighbor);
        }
      }
      std::sort(seeds.begin(), seeds.end(), [&](const int a, const int b) {
        // The exact order has no ties between distinct vertices.
        const auto rankA = reliefOrder.rank[static_cast<std::size_t>(a)];
        const auto rankB = reliefOrder.rank[static_cast<std::size_t>(b)];
        return ascending ? rankA > rankB : rankA < rankB;
      });
      seeds.erase(std::unique(seeds.begin(), seeds.end()), seeds.end());

      for (const int seed : seeds) {
        ReliefBranch branch;
        branch.saddle = point.vertex;
        branch.ascending = ascending;
        branch.vertices = {point.vertex, seed};
        std::set<int> visited{point.vertex, seed};
        int current = seed;
        while (!is_extremum(current, ascending)) {
          int next = -1;
          for (const int neighbor : graph[static_cast<std::size_t>(current)]) {
            if (visited.count(neighbor) != 0) {
              continue;
            }
            if (barrierEdges.count(
                    relief_topology_detail::edge_key(current, neighbor)) != 0) {
              continue;
            }
            if (!better(current, neighbor, ascending)) {
              continue;
            }
            if (next < 0 ||
                (ascending ? relief_topology_detail::symbolic_less(reliefOrder, next,
                                                                    neighbor)
                           : relief_topology_detail::symbolic_less(reliefOrder,
                                                                    neighbor,
                                                                    next))) {
              next = neighbor;
            }
          }
          if (next < 0) {
            break;
          }
          branch.vertices.push_back(next);
          visited.insert(next);
          current = next;
        }
        branch.extremum = current;
        branches.push_back(std::move(branch));
      }
    }
  }

  std::sort(branches.begin(), branches.end(),
            [](const ReliefBranch &a, const ReliefBranch &b) {
              if (a.saddle != b.saddle) {
                return a.saddle < b.saddle;
              }
              if (a.ascending != b.ascending) {
                return a.ascending < b.ascending;
              }
              if (a.extremum != b.extremum) {
                return a.extremum < b.extremum;
              }
              return a.vertices < b.vertices;
            });
  return branches;
}

} // namespace directional::geometry

namespace directional::geometry {

ReliefTopologyResult analyze_relief_topology(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const ExactReliefOrder &reliefOrder,
    const std::set<std::uint64_t> &barrierEdges,
    const ReliefOptions &options) {
  relief_topology_detail::validate_relief_options(options);
  ReliefTopologyResult result;
  result.relief = Eigen::VectorXd(static_cast<Eigen::Index>(reliefOrder.values.size()));
  for (std::size_t vertex = 0; vertex < reliefOrder.values.size(); ++vertex) {
    result.relief[static_cast<Eigen::Index>(vertex)] =
        static_cast<double>(reliefOrder.values[vertex].to_double());
  }
  result.criticalPoints = classify_pl_critical_points(faces, reliefOrder);
  result.persistencePairs = compute_relief_persistence_pairs(
      vertices, faces, reliefOrder, options.persistenceThreshold);

  std::set<int> canceledMinima;
  std::set<int> canceledMaxima;
  for (const ReliefPersistencePair &pair : result.persistencePairs) {
    if (pair.minimumPair && pair.canceled) {
      canceledMinima.insert(pair.extremum);
    } else if (!pair.minimumPair && pair.canceled) {
      canceledMaxima.insert(pair.extremum);
    }
  }
  for (ReliefCriticalPoint &point : result.criticalPoints) {
    if (point.type == ReliefCriticalType::Minimum &&
        canceledMinima.count(point.vertex) != 0) {
      point.retained = false;
    }
    if (point.type == ReliefCriticalType::Maximum &&
        canceledMaxima.count(point.vertex) != 0) {
      point.retained = false;
    }
  }

  // Plateau: every relief value is exactly equal, so no order is induced by values.
  if (!reliefOrder.values.empty()) {
    const bool plateau = std::all_of(
        reliefOrder.values.begin(), reliefOrder.values.end(),
        [&](const ENumber &value) { return value == reliefOrder.values.front(); });
    if (plateau) {
      for (ReliefCriticalPoint &point : result.criticalPoints) {
        if (point.type != ReliefCriticalType::Regular) {
          point.retained = false;
        }
      }
    }
  }

  result.branches =
      trace_relief_branches(vertices, faces, reliefOrder, result.criticalPoints,
                            barrierEdges);
  result.branches.erase(
      std::remove_if(result.branches.begin(), result.branches.end(),
                     [&](const ReliefBranch &branch) {
                       if (branch.saddle < 0 ||
                           branch.saddle >= static_cast<int>(result.criticalPoints.size()) ||
                           branch.extremum < 0 ||
                           branch.extremum >= static_cast<int>(result.criticalPoints.size())) {
                         return true;
                       }
                       const ReliefCriticalPoint &saddle =
                           result.criticalPoints[static_cast<std::size_t>(branch.saddle)];
                       const ReliefCriticalPoint &extremum =
                           result.criticalPoints[static_cast<std::size_t>(branch.extremum)];
                       return !saddle.retained || !extremum.retained;
                     }),
      result.branches.end());

  for (const ReliefCriticalPoint &point : result.criticalPoints) {
    if (point.type == ReliefCriticalType::Minimum && point.retained) {
      result.watershedRoots.push_back(point.vertex);
    }
  }
  if (result.watershedRoots.empty() && !reliefOrder.values.empty()) {
    int best = 0;
    for (int vertex = 1; vertex < static_cast<int>(reliefOrder.values.size());
         ++vertex) {
      if (relief_topology_detail::symbolic_less(reliefOrder, vertex, best)) {
        best = vertex;
      }
    }
    result.watershedRoots.push_back(best);
  }
  result.watershedLabels =
      watershed_to_roots(vertices, faces, result.watershedRoots, barrierEdges);
  return result;
}

} // namespace directional::geometry

namespace directional::geometry {

ReliefRootSelectionResult select_relief_roots(
    const Eigen::MatrixXd &vertices, const Eigen::MatrixXi &faces,
    const ReliefTopologyResult &topology, const Eigen::VectorXd &targetSize,
    const ReliefRootSelectionOptions &options) {
  const int vertexCount = static_cast<int>(vertices.rows());
  std::vector<int> roots;
  std::set<int> canceledCriticalVertices;
  for (const ReliefCriticalPoint &point : topology.criticalPoints) {
    if (!point.retained && point.type != ReliefCriticalType::Regular &&
        point.vertex >= 0 && point.vertex < vertexCount) {
      canceledCriticalVertices.insert(point.vertex);
    }
    if (point.retained && point.type != ReliefCriticalType::Regular) {
      roots.push_back(point.vertex);
    }
  }
  for (const int vertex : options.featureJunctions) {
    relief_topology_detail::append_unique_sorted(roots, vertex, vertexCount);
  }
  for (const int vertex : options.singularities) {
    relief_topology_detail::append_unique_sorted(roots, vertex, vertexCount);
  }
  for (const int vertex : options.skeletonAnchors) {
    relief_topology_detail::append_unique_sorted(roots, vertex, vertexCount);
  }
  std::sort(roots.begin(), roots.end());
  roots.erase(std::unique(roots.begin(), roots.end()), roots.end());
  roots.erase(std::remove_if(roots.begin(), roots.end(),
                             [&](const int vertex) {
                               return canceledCriticalVertices.count(vertex) !=
                                      0;
                             }),
              roots.end());
  if (roots.empty() && vertexCount > 0) {
    for (int vertex = 0; vertex < vertexCount; ++vertex) {
      if (canceledCriticalVertices.count(vertex) == 0) {
        roots.push_back(vertex);
        break;
      }
    }
    if (roots.empty()) {
      roots.push_back(0);
    }
  }

  Eigen::VectorXd safeSize =
      targetSize.size() == vertexCount
          ? targetSize
          : Eigen::VectorXd::Constant(vertexCount, 1.0);
  for (int vertex = 0; vertex < vertexCount; ++vertex) {
    if (!std::isfinite(safeSize[vertex]) || safeSize[vertex] <= 0.0) {
      safeSize[vertex] = 1.0;
    }
  }

  while (!roots.empty()) {
    const Eigen::VectorXi labels =
        watershed_to_roots(vertices, faces, roots, options.hardBarrierEdges);
    const Eigen::VectorXd normalizedDistance = normalized_dijkstra_to_roots(
        vertices, faces, roots, safeSize, options.hardBarrierEdges);
    double worst = 0.0;
    int worstVertex = -1;
    for (int vertex = 0; vertex < vertexCount; ++vertex) {
      if (canceledCriticalVertices.count(vertex) != 0) {
        continue;
      }
      if (labels[vertex] < 0) {
        continue;
      }
      const double distance = normalizedDistance[vertex];
      if (!std::isfinite(distance)) {
        continue;
      }
      if (distance > worst + 1.0e-14 ||
          (std::abs(distance - worst) <= 1.0e-14 && vertex < worstVertex)) {
        worst = distance;
        worstVertex = vertex;
      }
    }
    if (worstVertex < 0 || worst <= options.maximumNormalizedDistance) {
      break;
    }
    roots.push_back(worstVertex);
    std::sort(roots.begin(), roots.end());
    roots.erase(std::unique(roots.begin(), roots.end()), roots.end());
  }

  ReliefRootSelectionResult result;
  result.roots = roots;
  result.labels =
      watershed_to_roots(vertices, faces, result.roots, options.hardBarrierEdges);
  result.targets.resize(static_cast<int>(result.roots.size()), 3);
  for (int root = 0; root < static_cast<int>(result.roots.size()); ++root) {
    result.targets.row(root) =
        vertices.row(result.roots[static_cast<std::size_t>(root)]);
  }
  return result;
}

} // namespace directional::geometry
