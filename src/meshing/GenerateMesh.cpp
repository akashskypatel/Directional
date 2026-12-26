#include <directional/meshing/GenerateMesh.h>
#include <directional/util/DiagnosticSink.h>

#include <directional/meshing/NFunctionMesher.h>

#include <numeric>

namespace directional {


// arranging a line set on a triangle
// triangle is represented by a 3x2 matrix of (CCW) coordinates
// lines are Nx4 matrices of (origin, direction).
// line data is an integer associated with data on the line that gets inherited
// to the halfedges output is the DCEL of the result Outer face is deleted in
// post-process

/*
 * Total order: nonzero directions by exact counterclockwise angle in (0, 2 pi],
 * as the permutation of direction indices. The positive x-axis itself sorts
 * last. slope_function is injective on nonzero directions, so equal keys mean
 * the same direction. A properly noded arrangement has at most one edge per
 * direction at a vertex; a repeated direction is refused rather than ordered
 * by index.
 */
std::vector<int> NFunctionMesher::ccw_direction_order(
    const std::vector<EVector2> &directions) {
  std::vector<std::pair<ENumber, int>> keyed;
  keyed.reserve(directions.size());
  for (int i = 0; i < static_cast<int>(directions.size()); ++i) {
    keyed.emplace_back(slope_function(directions[i]), i);
  }
  std::sort(keyed.begin(), keyed.end(),
            [](const auto &left, const auto &right) {
              return left.first < right.first;
            });

  std::vector<int> order;
  order.reserve(keyed.size());
  for (std::size_t k = 0; k < keyed.size(); ++k) {
    if (k > 0 && keyed[k - 1].first == keyed[k].first) {
      throw LocalArrangementRefusal(
          "ccw_direction_order(): two edges leave a vertex in the same exact "
          "direction, so their counterclockwise order is not defined");
    }
    order.push_back(keyed[k].second);
  }
  return order;
}

/*
 * Total order: larger face count first, then the lexicographically smaller
 * ascending list of exact vertex coordinates. Components of one surface that
 * share every vertex have no order and are refused rather than ordered by
 * their position in the input list.
 */
std::vector<std::size_t> NFunctionMesher::component_prune_order(
    const std::vector<ComponentPruneKey> &keys) {
  std::vector<std::size_t> order(keys.size());
  std::iota(order.begin(), order.end(), std::size_t{0});
  std::sort(order.begin(), order.end(),
            [&keys](const std::size_t left, const std::size_t right) {
              if (keys[left].faceCount != keys[right].faceCount) {
                return keys[left].faceCount > keys[right].faceCount;
              }
              return keys[left].vertices < keys[right].vertices;
            });

  for (std::size_t k = 1; k < order.size(); ++k) {
    const ComponentPruneKey &previous = keys[order[k - 1]];
    const ComponentPruneKey &current = keys[order[k]];
    if (previous.faceCount == current.faceCount &&
        previous.vertices == current.vertices) {
      throw LocalArrangementRefusal(
          "component_prune_order(): two components have the same face count "
          "and vertex set, so their prune order is not defined");
    }
  }
  return order;
}

/*
 * The bounded faces must be positively oriented and must tile the triangle
 * exactly. Any other face set would mesh with holes or overlaps, so it is
 * refused rather than returned.
 */
void NFunctionMesher::require_bounded_faces_tile_triangle(
    const std::vector<EVector2> &triangle, const std::vector<EVector2> &V,
    const FunctionDCEL &triDcel) {
  ENumber tiledTwiceArea(0);
  bool everyFacePositive = true;
  for (int f = 0; f < static_cast<int>(triDcel.faces.size()); ++f) {
    if (!triDcel.valid_face(f)) {
      continue;
    }
    const int start = triDcel.faces[f].halfedge;
    if (!triDcel.valid_halfedge(start)) {
      throw std::runtime_error(
          "require_bounded_faces_tile_triangle(): bounded face has invalid "
          "halfedge");
    }
    ENumber twiceArea(0);
    int h = start;
    std::size_t steps = 0;
    do {
      if (!triDcel.valid_halfedge(h) ||
          !triDcel.valid_halfedge(triDcel.halfedges[h].next)) {
        throw std::runtime_error(
            "require_bounded_faces_tile_triangle(): bounded face has invalid "
            "cycle");
      }
      const EVector2 &p = V[triDcel.halfedges[h].vertex];
      const EVector2 &q =
          V[triDcel.halfedges[triDcel.halfedges[h].next].vertex];
      twiceArea = twiceArea + (p[0] * q[1] - p[1] * q[0]);
      h = triDcel.halfedges[h].next;
      if (++steps > triDcel.halfedges.size()) {
        throw std::runtime_error(
            "require_bounded_faces_tile_triangle(): bounded face cycle "
            "does not close");
      }
    } while (h != start);
    if (!(ENumber(0) < twiceArea)) {
      everyFacePositive = false;
    }
    tiledTwiceArea = tiledTwiceArea + twiceArea;
  }

  const EVector2 sideA = triangle[1] - triangle[0];
  const EVector2 sideB = triangle[2] - triangle[0];
  const ENumber triangleTwiceArea = sideA[0] * sideB[1] - sideA[1] * sideB[0];
  if (!everyFacePositive || !(tiledTwiceArea == triangleTwiceArea)) {
    throw LocalArrangementRefusal(
        "require_bounded_faces_tile_triangle(): bounded faces do not tile the "
        "triangle exactly or are not all positively oriented");
  }
}

void NFunctionMesher::arrange_on_triangle(
    const std::vector<EVector2> &triangle,
    const std::vector<std::pair<int, bool>> &triangleData,
    const std::vector<LinePencil> &linePencils,
    const std::vector<int> &linePencilData, std::vector<EVector2> &V,
    FunctionDCEL &triDcel, const int triangleIndex) {
  using namespace std;
  using namespace Eigen;

  if (triangle.size() != 3) {
    throw std::invalid_argument(
        "arrange_on_triangle(): triangle must contain exactly "
        "three vertices");
  }

  if (triangleData.size() != 3) {
    throw std::invalid_argument(
        "arrange_on_triangle(): triangleData must contain "
        "exactly three entries");
  }

  if (linePencilData.size() != linePencils.size()) {
    throw std::invalid_argument(
        "arrange_on_triangle(): linePencilData size does not "
        "match linePencils size");
  }

  V = triangle;

  std::size_t maximumSegmentCount = 3;

  for (const LinePencil &pencil : linePencils) {
    if (pencil.numLines < 0) {
      throw std::runtime_error(
          "arrange_on_triangle(): line pencil has a negative "
          "line count");
    }

    const std::size_t lineCount = static_cast<std::size_t>(pencil.numLines);

    if (lineCount >
        std::numeric_limits<std::size_t>::max() - maximumSegmentCount) {
      throw std::overflow_error(
          "arrange_on_triangle(): segment capacity overflow");
    }

    maximumSegmentCount += lineCount;
  }

  std::vector<SegmentData> inData;
  std::vector<Segment2> inSegments;

  inData.reserve(maximumSegmentCount);

  inSegments.reserve(maximumSegmentCount);

  /*
   * uint8_t avoids std::vector<bool>'s proxy-reference behavior.
   */
  std::vector<std::uint8_t> isPencilActive(linePencils.size(), std::uint8_t{0});

  /*
   * ------------------------------------------------------------
   * Phase 2: insert the three triangle boundary segments.
   * ------------------------------------------------------------
   */

  for (int edge = 0; edge < 3; ++edge) {
    SegmentData newData;

    newData.isFunction = false;
    newData.origHalfedge = triangleData[static_cast<std::size_t>(edge)].first;

    newData.origNFunctionIndex = -1;
    newData.localPencilIndex = -1;
    newData.lineInPencil = -1;

    newData.intParams.insert(ENumber(0));
    newData.intParams.insert(ENumber(1));

    inData.push_back(std::move(newData));
  }

  for (int edge = 0; edge < 3; ++edge) {
    inSegments.emplace_back(triangle[static_cast<std::size_t>(edge)],
                            triangle[static_cast<std::size_t>((edge + 1) % 3)]);
  }

  const std::array<int, 3> originalHalfedges = {
      triangleData[0].first, triangleData[1].first, triangleData[2].first};

  /*
   * ------------------------------------------------------------
   * Phase 3: clip every line pencil against the triangle.
   * ------------------------------------------------------------
   */
  for (std::size_t pencilIndex = 0; pencilIndex < linePencils.size();
       ++pencilIndex) {
    const LinePencil &pencil = linePencils[pencilIndex];

    std::vector<ENumber> inParams;
    std::vector<ENumber> outParams;
    std::vector<bool> intEdges;
    std::vector<bool> intFaces;
    std::vector<std::vector<ENumber>> triangleParameters;

    /*
     * This call contains the geometric clipping work. Exact
     * comparisons internal to the helper cannot be separated here
     * without instrumenting that helper itself.
     */

    linepencil_triangle_intersection(
        pencil, triangle, intEdges, intFaces, inParams, outParams,
        triangleParameters, triangleIndex, static_cast<int>(pencilIndex),
        linePencilData[pencilIndex], &originalHalfedges);

    const std::size_t lineCount = static_cast<std::size_t>(pencil.numLines);

    if (intEdges.size() < lineCount || intFaces.size() < lineCount ||
        inParams.size() < lineCount || outParams.size() < lineCount) {
      throw std::runtime_error("arrange_on_triangle(): triangle intersection "
                               "returned undersized line-result arrays");
    }

    if (triangleParameters.size() != 3) {
      throw std::runtime_error("arrange_on_triangle(): triangle intersection "
                               "returned an invalid triangle-parameter count");
    }

    /*
     * Add intersections lying on each source triangle edge.
     */

    for (int edge = 0; edge < 3; ++edge) {
      const auto &parameters =
          triangleParameters[static_cast<std::size_t>(edge)];

      SegmentData &boundaryData = inData[static_cast<std::size_t>(edge)];

      for (const ENumber &localParameter : parameters) {
        boundaryData.intParams.insert(localParameter);
      }
    }

    bool pencilActive = false;

    for (std::size_t lineIndex = 0; lineIndex < lineCount; ++lineIndex) {
      /*
       * These are Boolean result checks, not exact arithmetic.
       * Do not charge them to exactComparisons.
       */
      if (!intEdges[lineIndex] && !intFaces[lineIndex]) {
        continue;
      }

      pencilActive = true;

      /*
       * Build metadata independently from geometric segment
       * construction so the costs are visible separately.
       */

      SegmentData newData;

      newData.isFunction = true;
      newData.origHalfedge = -1;

      /*
       * The original code assigned this twice:
       *
       *   newData.origNFunctionIndex = i;
       *   newData.origNFunctionIndex = linePencilData[i];
       *
       * Only the second assignment had any effect.
       */
      newData.origNFunctionIndex = linePencilData[pencilIndex];

      newData.localPencilIndex = static_cast<int>(pencilIndex);

      newData.lineInPencil = static_cast<int>(lineIndex);

      newData.intParams.insert(inParams[lineIndex]);

      newData.intParams.insert(outParams[lineIndex]);

      inData.push_back(std::move(newData));

      const ENumber lineOffset(static_cast<int>(lineIndex));

      const EVector2 basePoint = pencil.p0 + pencil.pVec * lineOffset;

      const EVector2 segmentSource =
          basePoint + pencil.direction * inParams[lineIndex];

      const EVector2 segmentTarget =
          basePoint + pencil.direction * outParams[lineIndex];

      inSegments.emplace_back(segmentSource, segmentTarget);
    }

    if (pencilActive) {
      isPencilActive[pencilIndex] = std::uint8_t{1};
    }
  }

  /*
   * ------------------------------------------------------------
   * Phase 4: precompute intersections between active line pencils.
   * ------------------------------------------------------------
   */

  const std::size_t pencilCount = linePencils.size();

  if (pencilCount > std::numeric_limits<std::size_t>::max() /
                        std::max<std::size_t>(pencilCount, std::size_t{1}) /
                        std::size_t{2}) {
    throw std::overflow_error(
        "arrange_on_triangle(): pencil-intersection matrix "
        "size overflow");
  }

  const std::size_t intersectionRowCount =
      std::size_t{2} * pencilCount * pencilCount;

  if (intersectionRowCount >
      static_cast<std::size_t>(std::numeric_limits<Eigen::Index>::max())) {
    throw std::overflow_error(
        "arrange_on_triangle(): pencil-intersection matrix "
        "exceeds Eigen index range");
  }

  Matrix<ENumber, Dynamic, 2> I2dts(
      static_cast<Eigen::Index>(intersectionRowCount), 2);

  Matrix<ENumber, Dynamic, 1> t00s(
      static_cast<Eigen::Index>(intersectionRowCount), 1);

  /*
   * A value of 1 means the pencil pair has a nonparallel affine
   * point-intersection grid stored in I2dts/t00s.
   */
  std::vector<std::uint8_t> pencilPairHasPointIntersections(
      linePencils.size() * linePencils.size(), std::uint8_t{0});
  I2dts.setZero();
  t00s.setZero();

  for (std::size_t i = 0; i < linePencils.size(); ++i) {
    if (!isPencilActive[i]) {
      continue;
    }

    for (std::size_t j = i + 1; j < linePencils.size(); ++j) {
      if (!isPencilActive[j]) {
        continue;
      }

      Eigen::Matrix<ENumber, 2, 2> I2dt;
      Eigen::Matrix<ENumber, 2, 1> t00;
      EInt iso1Overlap;

      const int intersectionType = linepencil_intersection(
          linePencils[i], linePencils[j], t00, I2dt, iso1Overlap);

      /*
       * Only result 1 represents a grid of isolated intersections.
       *
       * result 0: parallel/disjoint
       * result 2: overlapping line, not an isolated point grid
       */
      if (intersectionType != 1) {
        continue;
      }

      const std::size_t forwardPair = i * linePencils.size() + j;

      pencilPairHasPointIntersections[forwardPair] = std::uint8_t{1};

      const Eigen::Index forwardRow =
          static_cast<Eigen::Index>(2 * j + 2 * linePencils.size() * i);

      I2dts.block(forwardRow, 0, 2, 2) = I2dt;
      t00s.segment(forwardRow, 2) = t00;

      /*
       * Build the reverse mapping explicitly because swapping pencil order
       * swaps the two parameter rows and the two isovalue columns.
       */
      Eigen::Matrix<ENumber, 2, 2> reverseI2dt;
      Eigen::Matrix<ENumber, 2, 1> reverseT00;

      reverseT00(0) = t00(1);
      reverseT00(1) = t00(0);

      reverseI2dt(0, 0) = I2dt(1, 1);
      reverseI2dt(0, 1) = I2dt(1, 0);
      reverseI2dt(1, 0) = I2dt(0, 1);
      reverseI2dt(1, 1) = I2dt(0, 0);

      const std::size_t reversePair = j * linePencils.size() + i;

      pencilPairHasPointIntersections[reversePair] = std::uint8_t{1};

      const Eigen::Index reverseRow =
          static_cast<Eigen::Index>(2 * i + 2 * linePencils.size() * j);

      I2dts.block(reverseRow, 0, 2, 2) = reverseI2dt;

      t00s.segment(reverseRow, 2) = reverseT00;
    }
  }

  segment_arrangement(inSegments, inData, I2dts, t00s,
                      pencilPairHasPointIntersections, V, triDcel);

  require_bounded_faces_tile_triangle(triangle, V, triDcel);
}

void NFunctionMesher::segment_arrangement(
    const std::vector<Segment2> &segments, const std::vector<SegmentData> &data,
    const Eigen::Matrix<ENumber, Eigen::Dynamic, 2> &I2dts,
    const Eigen::Matrix<ENumber, Eigen::Dynamic, 1> &t00s,
    const std::vector<std::uint8_t> &pencilPairHasPointIntersections,
    std::vector<EVector2> &V, FunctionDCEL &triDcel) {

  // First creating a graph of segment intersection

  // Creating arrangement vertices
  std::vector<EVector2> arrVertices;
  std::vector<std::set<std::pair<ENumber, int>>> SV(
      segments.size()); // set of coordinates of intersection per segment
  const std::size_t pairTableSize = pencilPairHasPointIntersections.size();

  const int linePencilSize =
      static_cast<int>(std::sqrt(static_cast<double>(pairTableSize)));

  if (linePencilSize < 0 || static_cast<std::size_t>(linePencilSize) *
                                    static_cast<std::size_t>(linePencilSize) !=
                                pairTableSize) {
    throw std::runtime_error(
        "segment_arrangement(): pencil-pair table is not square");
  }

  const Eigen::Index expectedIntersectionRows =
      static_cast<Eigen::Index>(2) * static_cast<Eigen::Index>(linePencilSize) *
      static_cast<Eigen::Index>(linePencilSize);

  if (I2dts.rows() != expectedIntersectionRows || I2dts.cols() != 2 ||
      t00s.rows() != expectedIntersectionRows || t00s.cols() != 1) {
    throw std::runtime_error(
        "segment_arrangement(): precomputed pencil-intersection "
        "matrix dimensions do not match the pair table");
  }
  std::vector<ENumber> tScales(segments.size());
  std::vector<EVector2> segDirections(segments.size());

  // first unloading intersections with triangle - this assume they are the
  // first intersections
  for (std::size_t i = 0; i < segments.size(); i++) {
    tScales[i] =
        ENumber(1) / (*data[i].intParams.rbegin() - *data[i].intParams.begin());
    segDirections[i] = segments[i].target - segments[i].source;
    for (ENumber intParam : data[i].intParams) {
      ENumber t = (intParam - *data[i].intParams.begin()) * tScales[i];
      arrVertices.push_back(segments[i].source + segDirections[i] * t);
      // if (data[i].origNFunctionIndex!=-1)
      // arrVertices.push_back(linePencils[data[i].origNFunctionIndex].p0+
      //                       linePencils[data[i].origNFunctionIndex].pVec*EInt(data[i].lineInPencil)+
      //                       linePencils[data[i].origNFunctionIndex].direction*intParam);
      // else  //triangle segment
      //     arrVertices.push_back(segments[i].source * (ENumber(1) - intParam)
      //     + segments[i].target * intParam);
      if (arrVertices.size() >
          static_cast<std::size_t>(std::numeric_limits<int>::max())) {
        throw std::overflow_error(
            "segment_arrangement(): too many arrangement vertices");
      }
      const int vertexIndex = static_cast<int>(arrVertices.size()) - 1;
      SV[static_cast<std::size_t>(i)].insert(std::make_pair(t, vertexIndex));
      // "<<segments[i].source<<"->"<<segments[i].target<<std::endl;
    }
  }

  // Intersections between non-triangle function segments.
  for (int i = 3; i < static_cast<int>(segments.size()); ++i) {
    if (!data[i].isFunction) {
      continue;
    }

    if (data[i].localPencilIndex < 0 ||
        data[i].localPencilIndex >= linePencilSize) {
      throw std::runtime_error(
          "segment_arrangement(): function segment has invalid "
          "localPencilIndex");
    }

    if (data[i].lineInPencil < 0) {
      throw std::runtime_error(
          "segment_arrangement(): function segment has invalid "
          "lineInPencil");
    }

    for (int j = i + 1; j < static_cast<int>(segments.size()); ++j) {
      if (!data[j].isFunction) {
        continue;
      }

      if (data[j].localPencilIndex < 0 ||
          data[j].localPencilIndex >= linePencilSize) {
        throw std::runtime_error(
            "segment_arrangement(): function segment has invalid "
            "localPencilIndex");
      }

      if (data[j].lineInPencil < 0) {
        throw std::runtime_error(
            "segment_arrangement(): function segment has invalid "
            "lineInPencil");
      }

      const int firstPencil = data[i].localPencilIndex;

      const int secondPencil = data[j].localPencilIndex;

      /*
       * Members of the same local pencil are parallel and cannot create
       * isolated point intersections.
       */
      if (firstPencil == secondPencil) {
        continue;
      }

      const std::size_t pairIndex =
          static_cast<std::size_t>(firstPencil) *
              static_cast<std::size_t>(linePencilSize) +
          static_cast<std::size_t>(secondPencil);

      if (pairIndex >= pencilPairHasPointIntersections.size()) {
        throw std::runtime_error(
            "segment_arrangement(): pencil-pair index out of range");
      }

      /*
       * No affine point-intersection grid exists for this pencil pair.
       *
       * This normally means the supporting pencil directions are parallel.
       * The clipped segments may still be:
       *
       *   1. disjoint;
       *   2. touching at one endpoint;
       *   3. collinear and overlapping over a nonzero interval.
       *
       * Handle those cases directly using the exact clipped segments.
       */
      if (!pencilPairHasPointIntersections[pairIndex]) {
        const auto overlapIntersections =
            segment_segment_intersection(segments[static_cast<std::size_t>(i)],
                                         segments[static_cast<std::size_t>(j)]);

        for (const auto &intersection : overlapIntersections) {
          const ENumber &t1 = intersection.first;

          const ENumber &t2 = intersection.second;

          /*
           * segment_segment_intersection() returns parameters in each
           * Segment2's normalized [0,1] parameterization.
           */
          if (t1 < ENumber(0) || t1 > ENumber(1) || t2 < ENumber(0) ||
              t2 > ENumber(1)) {
            throw std::runtime_error(
                "segment_arrangement(): parallel-segment intersection "
                "returned an out-of-range parameter");
          }

          const EVector2 point1 =
              segments[static_cast<std::size_t>(i)].source +
              segDirections[static_cast<std::size_t>(i)] * t1;

          const EVector2 point2 =
              segments[static_cast<std::size_t>(j)].source +
              segDirections[static_cast<std::size_t>(j)] * t2;

          /*
           * This is exact arithmetic. Both parameterizations must identify
           * exactly the same geometric point.
           */
          if (point1 != point2) {
            throw std::runtime_error(
                "segment_arrangement(): parallel-segment intersection "
                "produced inconsistent exact points");
          }

          arrVertices.push_back(point1);

          const int vertexIndex = static_cast<int>(arrVertices.size()) - 1;

          /*
           * Split both segments at the shared point. For a collinear
           * overlap, the helper returns both overlap endpoints, ensuring
           * both chains receive identical subdivisions.
           */
          SV[static_cast<std::size_t>(i)].insert(
              std::make_pair(t1, vertexIndex));

          SV[static_cast<std::size_t>(j)].insert(
              std::make_pair(t2, vertexIndex));
        }

        continue;
      }

      const Eigen::Index matrixRow = static_cast<Eigen::Index>(
          2 * secondPencil + 2 * linePencilSize * firstPencil);

      if (matrixRow < 0 || matrixRow + 1 >= I2dts.rows() ||
          matrixRow + 1 >= t00s.rows()) {
        throw std::runtime_error(
            "segment_arrangement(): precomputed pencil-intersection "
            "row is out of range");
      }

      const ENumber firstLine(data[i].lineInPencil);

      const ENumber secondLine(data[j].lineInPencil);

      /*
       * Scalar form avoids temporary Eigen matrices and guarantees that
       * the lookup uses local pencil indices rather than persistent
       * origNFunctionIndex metadata.
       */
      const ENumber firstParameter = t00s(matrixRow) +
                                     I2dts(matrixRow, 0) * firstLine +
                                     I2dts(matrixRow, 1) * secondLine;

      const ENumber secondParameter = t00s(matrixRow + 1) +
                                      I2dts(matrixRow + 1, 0) * firstLine +
                                      I2dts(matrixRow + 1, 1) * secondLine;

      const ENumber &firstMin = *data[i].intParams.begin();

      const ENumber &firstMax = *data[i].intParams.rbegin();

      const ENumber &secondMin = *data[j].intParams.begin();

      const ENumber &secondMax = *data[j].intParams.rbegin();

      if (firstParameter < firstMin || firstParameter > firstMax ||
          secondParameter < secondMin || secondParameter > secondMax) {
        continue;
      }

      const ENumber t1 =
          (firstParameter - firstMin) * tScales[static_cast<std::size_t>(i)];

      const ENumber t2 =
          (secondParameter - secondMin) * tScales[static_cast<std::size_t>(j)];

      const EVector2 point = segments[static_cast<std::size_t>(i)].source +
                             segDirections[static_cast<std::size_t>(i)] * t1;

      arrVertices.push_back(point);

      const int vertexIndex = static_cast<int>(arrVertices.size()) - 1;

      SV[static_cast<std::size_t>(i)].insert(std::make_pair(t1, vertexIndex));

      SV[static_cast<std::size_t>(j)].insert(std::make_pair(t2, vertexIndex));
    }
  }

  // Creating the arrangement edges
  std::vector<std::pair<int, int>> arrEdges;
  std::vector<std::vector<SegmentData>> edgeData;
  for (std::size_t i = 0; i < SV.size(); i++) {
    for (std::set<std::pair<ENumber, int>>::iterator si = SV[i].begin();
         si != SV[i].end(); si++) {
      std::set<std::pair<ENumber, int>>::iterator nextsi = si;
      nextsi++;
      if (nextsi != SV[i].end()) {
        arrEdges.push_back(std::pair<int, int>(si->second, nextsi->second));
        // "<<nextsi->second<<")"<<std::endl;
        std::vector<SegmentData> newEdgeData(1);
        newEdgeData[0] = data[i];
        edgeData.push_back(newEdgeData);
      }
    }
  }

  // unifying vertices with the same coordinates (necessary because some
  // segments may intersect at the same point and segment overlaps
  auto VertexCompare = [](const std::pair<EVector2, int> a,
                          const std::pair<EVector2, int> b) {
    return a.first < b.first;
  };
  std::set<std::pair<EVector2, int>,
           std::function<bool(const std::pair<EVector2, int>,
                              const std::pair<EVector2, int>)>>
      uniqueVertices(VertexCompare);
  std::vector<int> uniqueVertexMap(arrVertices.size());
  std::vector<EVector2> uniqueArrVertices;
  int uniqueCounter = 0;
  for (std::size_t i = 0; i < arrVertices.size(); i++) {
    std::pair<EVector2, int> searchElement(arrVertices[i], -1);
    std::set<std::pair<EVector2, int>, decltype(VertexCompare)>::iterator si =
        uniqueVertices.find(searchElement);
    if (si == uniqueVertices.end()) {
      uniqueVertexMap[i] = uniqueCounter;
      std::pair<EVector2, int> newElement =
          std::pair<EVector2, int>(arrVertices[i], uniqueCounter++);
      uniqueVertices.insert(newElement);
      uniqueArrVertices.push_back(arrVertices[i]);
    } else {
      uniqueVertexMap[i] = si->second;
    }
  }

  arrVertices = uniqueArrVertices;
  V = arrVertices;
  for (std::size_t i = 0; i < arrEdges.size(); i++)
    arrEdges[i] = std::pair<int, int>(uniqueVertexMap[arrEdges[i].first],
                                      uniqueVertexMap[arrEdges[i].second]);

  /*
// unifying edges with the same vertices (aggregating data) or degenerated
Eigen::VectorXi isDeadEdge = Eigen::VectorXi::Constant(arrEdges.size(), 0);
for (int i = 0; i < arrEdges.size(); i++) {
// "<<arrEdges[i].second<<")"<<std::endl;
if (arrEdges[i].first == arrEdges[i].second)
  isDeadEdge[i] = 1;
for (int j = i + 1; j < arrEdges.size(); j++) {
  if (((arrEdges[i].first == arrEdges[j].first) &&
       (arrEdges[i].second == arrEdges[j].second)) ||
      ((arrEdges[i].first == arrEdges[j].first) &&
       (arrEdges[i].second == arrEdges[j].second))) {
    isDeadEdge(j) = 1;
    edgeData[i].insert(edgeData[i].end(), edgeData[j].begin(),
                       edgeData[j].end());
  }
}
}
// cleaning dead edges
std::vector<std::pair<int, int>> newArrEdges;
std::vector<std::vector<SegmentData>> newEdgeData;
for (int i = 0; i < arrEdges.size(); i++) {
if (isDeadEdge[i])
  continue;
newArrEdges.push_back(arrEdges[i]);
newEdgeData.push_back(edgeData[i]);
}
arrEdges = newArrEdges;
edgeData = newEdgeData;
  */
  /*
   * Merge duplicate topological edges in expected O(E).
   *
   * An arrangement edge is undirected. Its stored orientation is taken
   * from the first occurrence, while all metadata from duplicate and
   * reverse-oriented occurrences is merged into that edge.
   */
  const auto undirectedEdgeKey =
      [](const int first, const int second) noexcept -> std::uint64_t {
    const std::uint32_t low =
        static_cast<std::uint32_t>(std::min(first, second));

    const std::uint32_t high =
        static_cast<std::uint32_t>(std::max(first, second));

    return (static_cast<std::uint64_t>(low) << 32U) |
           static_cast<std::uint64_t>(high);
  };

  std::unordered_map<std::uint64_t, int> uniqueEdgeIndex;

  uniqueEdgeIndex.reserve(arrEdges.size());
  uniqueEdgeIndex.max_load_factor(0.7f);

  std::vector<std::pair<int, int>> uniqueArrEdges;

  std::vector<std::vector<SegmentData>> uniqueEdgeData;

  uniqueArrEdges.reserve(arrEdges.size());
  uniqueEdgeData.reserve(edgeData.size());

  for (std::size_t edgeIndex = 0; edgeIndex < arrEdges.size(); ++edgeIndex) {
    const int first = arrEdges[edgeIndex].first;

    const int second = arrEdges[edgeIndex].second;

    /*
     * Vertex merging can collapse an arrangement segment. Do not create
     * a DCEL edge for a zero-length topological edge.
     */
    if (first == second) {
      continue;
    }

    if (first < 0 || second < 0 ||
        first >= static_cast<int>(arrVertices.size()) ||
        second >= static_cast<int>(arrVertices.size())) {
      throw std::runtime_error(
          "segment_arrangement(): arrangement edge endpoint "
          "is out of range during edge merge");
    }

    const std::uint64_t key = undirectedEdgeKey(first, second);

    const auto existing = uniqueEdgeIndex.find(key);

    if (existing == uniqueEdgeIndex.end()) {
      const int newIndex = static_cast<int>(uniqueArrEdges.size());

      uniqueEdgeIndex.emplace(key, newIndex);

      /*
       * Preserve the orientation of the first occurrence.
       */
      uniqueArrEdges.emplace_back(first, second);

      uniqueEdgeData.push_back(std::move(edgeData[edgeIndex]));

      continue;
    }

    const int destinationIndex = existing->second;

    if (destinationIndex < 0 ||
        destinationIndex >= static_cast<int>(uniqueEdgeData.size())) {
      throw std::runtime_error("segment_arrangement(): invalid duplicate-edge "
                               "destination index");
    }

    std::vector<SegmentData> &destination =
        uniqueEdgeData[static_cast<std::size_t>(destinationIndex)];

    std::vector<SegmentData> &source = edgeData[edgeIndex];

    destination.insert(destination.end(),
                       std::make_move_iterator(source.begin()),
                       std::make_move_iterator(source.end()));
  }

  arrEdges = std::move(uniqueArrEdges);
  edgeData = std::move(uniqueEdgeData);

  // Generating the DCEL
  triDcel.vertices.resize(arrVertices.size());
  triDcel.edges.resize(arrEdges.size());
  triDcel.halfedges.resize(2 * arrEdges.size());

  for (int i = 0; i < static_cast<int>(arrVertices.size()); i++) {
    triDcel.vertices[i].ID = i;
  }

  std::vector<EVector2> slopeVecs(arrEdges.size());
  for (int i = 0; i < static_cast<int>(arrEdges.size()); i++) {
    triDcel.edges[i].ID = i;

    triDcel.halfedges[2 * i].ID = 2 * i;
    triDcel.halfedges[2 * i + 1].ID = 2 * i + 1;

    // Consolidating the edge data
    triDcel.halfedges[2 * i].data.isFunction = false;
    triDcel.halfedges[2 * i + 1].data.isFunction = false;
    for (std::size_t j = 0; j < edgeData[i].size(); j++) {
      if (edgeData[i][j].isFunction) {
        triDcel.halfedges[2 * i].data.isFunction =
            triDcel.halfedges[2 * i + 1].data.isFunction = true;
        triDcel.halfedges[2 * i].data.origNFunctionIndex =
            triDcel.halfedges[2 * i + 1].data.origNFunctionIndex =
                edgeData[i][j].origNFunctionIndex;
      }
      if (edgeData[i][j].origHalfedge >= 0)
        triDcel.halfedges[2 * i].data.origHalfedge =
            triDcel.halfedges[2 * i + 1].data.origHalfedge =
                edgeData[i][j].origHalfedge;
    }

    triDcel.edges[i].halfedge = 2 * i;
    triDcel.halfedges[2 * i].vertex = arrEdges[i].first;
    triDcel.halfedges[2 * i + 1].vertex = arrEdges[i].second;
    triDcel.vertices[arrEdges[i].first].halfedge = 2 * i;
    triDcel.vertices[arrEdges[i].second].halfedge = 2 * i + 1;
    triDcel.halfedges[2 * i].edge = triDcel.halfedges[2 * i + 1].edge = i;
    triDcel.halfedges[2 * i].twin = 2 * i + 1;
    triDcel.halfedges[2 * i + 1].twin = 2 * i;
    // EVector2 edgeVec = arrVertices[arrEdges[i].second] -
    // arrVertices[arrEdges[i].first]; slopeVec[i] = slope_function(edgeVec);
  }

  /*
   * Build vertex-to-edge incidence once in O(E).
   *
   * bool:
   *   true  -> vertex is arrEdges[edge].first
   *   false -> vertex is arrEdges[edge].second
   */
  std::vector<std::vector<std::pair<int, bool>>> adjacentEdges(
      arrVertices.size());

  for (int edge = 0; edge < static_cast<int>(arrEdges.size()); ++edge) {
    const int first = arrEdges[edge].first;

    const int second = arrEdges[edge].second;

    if (first < 0 || first >= static_cast<int>(arrVertices.size()) ||
        second < 0 || second >= static_cast<int>(arrVertices.size())) {
      throw std::runtime_error(
          "segment_arrangement(): edge endpoint out of range");
    }

    adjacentEdges[static_cast<std::size_t>(first)].emplace_back(edge, true);

    adjacentEdges[static_cast<std::size_t>(second)].emplace_back(edge, false);
  }

  // Orienting segments around each vertex by CCW order
  double tolerance = 1e-7;
  for (int i = 0; i < static_cast<int>(arrVertices.size()); ++i) {
    const auto &adjArrEdges = adjacentEdges[static_cast<std::size_t>(i)];

    if (adjArrEdges.empty()) {
      /*
       * This should not normally occur, but do not dereference an empty
       * ordering container below.
       */
      continue;
    }

    // doing the lazy thing first, since this is very unlikely to fail unless
    // parameterization is very degenerate
    std::vector<std::pair<double, int>> dCCWSegments;

    dCCWSegments.reserve(adjArrEdges.size());

    for (int j = 0; j < static_cast<int>(adjArrEdges.size()); ++j) {
      const int edge = adjArrEdges[j].first;

      /*
       * Subtract exactly and round once. Subtracting two rounded endpoints
       * can cancel to a zero vector for distinct exact points.
       */
      EVector2 exactEdgeVec = arrVertices[arrEdges[edge].second] -
                              arrVertices[arrEdges[edge].first];

      if (!adjArrEdges[j].second) {
        exactEdgeVec = -exactEdgeVec;
      }

      dCCWSegments.emplace_back(
          slope_function_double(exactEdgeVec.to_double()), j);
    }

    /*
     * A non-finite slope has no place in the double ordering, and std::sort
     * requires a strict weak order. Such a vertex takes the exact path.
     */
    bool tooClose = false;

    for (const auto &entry : dCCWSegments) {
      if (!std::isfinite(entry.first)) {
        tooClose = true;
        break;
      }
    }

    /*
     * Ordered by the double slope alone. Equal slopes are adjacent after the
     * sort and fail the difference test below, so the adjacency index never
     * decides an emitted order.
     */
    if (!tooClose) {
      std::sort(dCCWSegments.begin(), dCCWSegments.end(),
                [](const auto &left, const auto &right) {
                  return left.first < right.first;
                });
    }

    // if two slopes are too close together, we use exact numbers
    for (std::size_t index = 1; index < dCCWSegments.size(); ++index) {
      if (std::abs(dCCWSegments[index - 1].first - dCCWSegments[index].first) <
          tolerance) {
        tooClose = true;
        break;
      }
    }

    if (!tooClose && dCCWSegments.size() > 1) {
      const double firstSlope = dCCWSegments.front().first;

      const double lastSlope = dCCWSegments.back().first;

      if (lastSlope < 7.0 + tolerance && lastSlope > 7.0 - tolerance &&
          firstSlope > -1.0 - tolerance && firstSlope < -1.0 + tolerance) {
        tooClose = true;
      }
    }

    std::vector<int> edgeOrder;
    edgeOrder.reserve(adjArrEdges.size());

    if (!tooClose) {
      for (const auto &entry : dCCWSegments) {
        edgeOrder.push_back(entry.second);
      }
    } else {
      // doing everything in exact numbers
      std::vector<EVector2> outwardVectors;

      outwardVectors.reserve(adjArrEdges.size());

      for (int j = 0; j < static_cast<int>(adjArrEdges.size()); ++j) {
        const int edge = adjArrEdges[j].first;

        EVector2 edgeVec = arrVertices[arrEdges[edge].second] -
                           arrVertices[arrEdges[edge].first];

        if (!adjArrEdges[j].second) {
          edgeVec = -edgeVec;
        }

        outwardVectors.push_back(edgeVec);
      }

      edgeOrder = ccw_direction_order(outwardVectors);
    }

    for (std::size_t s = 0; s < edgeOrder.size(); s++) {
      bool outgoing = adjArrEdges[edgeOrder[s]].second;
      int outCurrHE =
          (outgoing
               ? triDcel.edges[adjArrEdges[edgeOrder[s]].first].halfedge
               : triDcel
                     .halfedges[triDcel.edges[adjArrEdges[edgeOrder[s]].first]
                                    .halfedge]
                     .twin);
      std::size_t nexts = (s + 1) % edgeOrder.size();
      // std::set<std::pair<ENumber, int>>::iterator nextsi = si; nextsi++;
      // if (nextsi==CCWSegments.end())
      //     nextsi = CCWSegments.begin();

      outgoing = adjArrEdges[edgeOrder[nexts]].second;
      int outNextHE =
          (outgoing
               ? triDcel.edges[adjArrEdges[edgeOrder[nexts]].first].halfedge
               : triDcel
                     .halfedges[triDcel
                                    .edges[adjArrEdges[edgeOrder[nexts]].first]
                                    .halfedge]
                     .twin);
      triDcel.halfedges[outCurrHE].prev = triDcel.halfedges[outNextHE].twin;
      triDcel.halfedges[triDcel.halfedges[outNextHE].twin].next = outCurrHE;

      // triDcel.halfedges[triDcel.halfedges[outCurrHE].twin].next=outNextHE;
      // triDcel.halfedges[outNextHE].prev = triDcel.halfedges[outCurrHE].twin;
    }
  }

  // generating faces (at this stage, there is also an outer face)
  int currFace = 0;
  for (int i = 0; i < static_cast<int>(triDcel.halfedges.size()); i++) {
    if (triDcel.halfedges[i].face != -1)
      continue; // already been assigned

    FunctionDCEL::Face newFace;
    newFace.ID = currFace++;

    int beginHE = i;
    newFace.halfedge = beginHE;
    int currHE = beginHE;
    int counter = 0;
    do {
      triDcel.halfedges[currHE].face = newFace.ID;
      currHE = triDcel.halfedges[currHE].next;
      counter++;
      if (counter >= static_cast<int>(triDcel.halfedges.size()) + 1) {
        throw std::runtime_error("segment_arrangement(): "
                                 "face traversal did not close");
      }
    } while (currHE != beginHE);
    triDcel.faces.push_back(newFace);
  }
  int numFaces = currFace;

  constexpr bool checkLocalPureBoundaryFaces = false;

  if (!triDcel.check_consistency(mData.verbose, true, true,
                                 checkLocalPureBoundaryFaces)) {
    throw std::runtime_error(
        "segment_arrangement(): "
        "local DCEL is inconsistent before outer-face removal");
  }

  // Removing the outer face and deleting all associated halfedges
  // identifying it by the only polygon with negative signed area (expensive?)
  int outerFace = -1;
  int outerFaceCandidates = 0;
  double minSfa = 32767.0;
  for (int f = 0; f < numFaces; ++f) {
    if (!triDcel.faces[f].valid) {
      continue;
    }

    std::vector<EVector2> faceVectors;

    const int beginHE = triDcel.faces[f].halfedge;

    if (!triDcel.valid_halfedge(beginHE)) {
      throw std::runtime_error("segment_arrangement(): "
                               "face has invalid representative halfedge");
    }

    int currHE = beginHE;
    bool closed = false;

    for (int step = 0; step < static_cast<int>(triDcel.halfedges.size());
         ++step) {
      if (!triDcel.valid_halfedge(currHE)) {
        throw std::runtime_error("segment_arrangement(): "
                                 "invalid halfedge during outer-face scan");
      }

      const int next = triDcel.halfedges[currHE].next;

      if (!triDcel.valid_halfedge(next)) {
        throw std::runtime_error(
            "segment_arrangement(): "
            "invalid next halfedge during outer-face scan");
      }

      faceVectors.push_back(V[triDcel.halfedges[next].vertex] -
                            V[triDcel.halfedges[currHE].vertex]);

      currHE = next;

      if (currHE == beginHE) {
        closed = true;
        break;
      }
    }

    if (!closed) {
      throw std::runtime_error(
          "segment_arrangement(): "
          "face traversal did not close during outer-face scan");
    }

    const double sfa = signed_face_area(faceVectors);

    if (sfa < minSfa) {
      minSfa = sfa;
    }

    if (sfa < -100.0 * tolerance) {
      outerFaceCandidates += 1;
      outerFace = f;
    }
  }
  /*
   * The outer face is the only face with negative area. Two candidates mean
   * the boundary has more than one outer cycle (the arrangement is
   * disconnected), so no single outer face is defined. The scan does not stop
   * at the first candidate, which would depend on face order.
   */
  if (outerFaceCandidates > 1) {
    throw LocalArrangementRefusal(
        "segment_arrangement(): more than one face has outer-face area, so "
        "the outer face is not defined");
  }
  if (outerFace < 0) {
    throw std::runtime_error(
        "segment_arrangement(): failed to identify outer face");
  }

  // invalidating outer face
  triDcel.faces[outerFace].valid = false;
  triDcel.faces[outerFace].halfedge = -1;

  /*
   * Membership of the outer face is fixed before any halfedge is invalidated,
   * so the removal does not depend on the order in which outer halfedges are
   * visited. A chord that borders the outer face on both sides has no inner
   * side: both of its halfedges are removed and its edge is deleted.
   */
  const int halfedgeCount = static_cast<int>(triDcel.halfedges.size());
  std::vector<char> isOuter(static_cast<std::size_t>(halfedgeCount), 0);
  for (int i = 0; i < halfedgeCount; ++i) {
    const auto &halfedge = triDcel.halfedges[i];
    isOuter[static_cast<std::size_t>(i)] =
        halfedge.valid && halfedge.face == outerFace;
  }

  // Surviving successor of each inner twin, used as the vertex anchor.
  std::vector<std::pair<int, int>> vertexAnchors;

  for (int i = 0; i < halfedgeCount; ++i) {
    if (!isOuter[static_cast<std::size_t>(i)]) {
      continue;
    }

    const auto &halfedge = triDcel.halfedges[i];
    const int twin = halfedge.twin;
    const int edge = halfedge.edge;

    if (twin >= 0 && !triDcel.valid_halfedge(twin)) {
      throw std::runtime_error("segment_arrangement(): "
                               "outer-face halfedge has invalid twin");
    }

    if (twin >= 0 && !isOuter[static_cast<std::size_t>(twin)]) {
      triDcel.halfedges[twin].twin = -1;

      if (triDcel.valid_edge(edge)) {
        triDcel.edges[edge].halfedge = twin;
      }

      if (triDcel.valid_vertex(halfedge.vertex)) {
        vertexAnchors.emplace_back(halfedge.vertex,
                                   triDcel.halfedges[twin].next);
      }
    } else if (triDcel.valid_edge(edge)) {
      triDcel.edges[edge].valid = false;
      triDcel.edges[edge].halfedge = -1;
    }
  }

  for (int i = 0; i < halfedgeCount; ++i) {
    if (!isOuter[static_cast<std::size_t>(i)]) {
      continue;
    }

    triDcel.halfedges[i].twin = -1;
    triDcel.halfedges[i].valid = false;
  }

  // Each vertex next to a removed chord takes the successor of the surviving
  // inner twin as its anchor. Later visits overwrite earlier anchors.
  for (const auto &[vertex, anchor] : vertexAnchors) {
    if (triDcel.valid_halfedge(anchor)) {
      triDcel.vertices[vertex].halfedge = anchor;
    }
  }

  const int vertexCount = static_cast<int>(triDcel.vertices.size());
  std::vector<int> survivingOutgoing(static_cast<std::size_t>(vertexCount), -1);
  for (int h = 0; h < static_cast<int>(triDcel.halfedges.size()); ++h) {
    if (!triDcel.valid_halfedge(h)) {
      continue;
    }

    const int origin = triDcel.halfedges[h].vertex;
    if (triDcel.valid_vertex(origin) &&
        survivingOutgoing[static_cast<std::size_t>(origin)] < 0) {
      survivingOutgoing[static_cast<std::size_t>(origin)] = h;
    }
  }

  for (int v = 0; v < vertexCount; ++v) {
    if (!triDcel.valid_vertex(v)) {
      continue;
    }

    const int anchor = triDcel.vertices[v].halfedge;
    if (triDcel.valid_halfedge(anchor) &&
        triDcel.halfedges[anchor].vertex == v) {
      continue;
    }

    const int replacement = survivingOutgoing[static_cast<std::size_t>(v)];
    if (replacement >= 0) {
      triDcel.vertices[v].halfedge = replacement;
    } else {
      triDcel.vertices[v].valid = false;
      triDcel.vertices[v].halfedge = -1;
    }
  }

  /*
   * clean_mesh compacts the vertex records. Keep the coordinate array aligned
   * with the surviving records, in the same order.
   */
  if (V.size() != triDcel.vertices.size()) {
    throw std::runtime_error(
        "segment_arrangement(): vertex coordinates do not match DCEL vertices");
  }
  {
    std::vector<EVector2> survivingVertices;
    survivingVertices.reserve(V.size());
    for (int v = 0; v < static_cast<int>(triDcel.vertices.size()); ++v) {
      if (triDcel.valid_vertex(v)) {
        survivingVertices.push_back(V[static_cast<std::size_t>(v)]);
      }
    }
    V = std::move(survivingVertices);
  }

  // removing dead edges
  if (!triDcel.clean_mesh(mData.verbose, false)) {
    throw std::runtime_error(
        "segment_arrangement(): local DCEL cleanup failed");
  }

  if (!triDcel.check_consistency(mData.verbose, true, true, false)) {
    throw std::runtime_error("segment_arrangement(): "
                             "local DCEL is inconsistent after cleanup");
  }
}

// The top mesh generation function
void NFunctionMesher::generate_mesh(const unsigned long resolution) {

  using namespace std;
  using namespace Eigen;

  const std::vector<EVector2> canonicalTriangle2D = {
      EVector2({ENumber(0), ENumber(0)}), EVector2({ENumber(1), ENumber(0)}),
      EVector2({ENumber(0), ENumber(1)})};

  const EVector2 canonicalE01({ENumber(1), ENumber(0)});
  const EVector2 canonicalE12({ENumber(-1), ENumber(1)});
  const EVector2 canonicalE20({ENumber(0), ENumber(-1)});

  const double coordinateTolerance = 1.0 / static_cast<double>(resolution);
  const int faceCount = static_cast<int>(origMesh.F.rows());
  const int progressInterval = faceCount > 100 ? faceCount / 100 : 1;

  report_progress(mData.progress, 10, 100,
                  "Generating per-triangle mesh arrangements");

  for (int findex = 0; findex < faceCount; ++findex) {
    const char *triangleStage = "triangle initialization";
    try {

      const std::vector<ENumber> &triExactNFunction = exactNFunction[findex];

      std::vector<ENumber> minFuncs(mData.N);
      std::vector<ENumber> maxFuncs(mData.N);

      for (int function = 0; function < mData.N; ++function) {
        minFuncs[function] = ENumber(327600);
        maxFuncs[function] = ENumber(-327600);
      }

      for (int corner = 0; corner < 3; ++corner) {
        for (int function = 0; function < mData.N; ++function) {
          const ENumber &value = triExactNFunction[mData.N * corner + function];

          if (value > maxFuncs[function]) {
            maxFuncs[function] = value;
          }

          if (value < minFuncs[function]) {
            minFuncs[function] = value;
          }
        }
      }

      std::array<EVector3, 3> trianglePoints3D;

      for (int corner = 0; corner < 3; ++corner) {
        const RowVector3d position = origMesh.V.row(origMesh.F(findex, corner));

        trianglePoints3D[corner] =
            EVector3({ENumber(position(0), coordinateTolerance),
                      ENumber(position(1), coordinateTolerance),
                      ENumber(position(2), coordinateTolerance)});
      }

      std::vector<std::pair<int, bool>> triangleData(3);
      int currentHalfedge = origMesh.dcel.faces[findex].halfedge;

      for (int corner = 0; corner < 3; ++corner) {
        if (!origMesh.dcel.valid_halfedge(currentHalfedge)) {
          throw std::runtime_error(
              "generate_mesh(): face contains an invalid halfedge");
        }

        const int twin = origMesh.dcel.halfedges[currentHalfedge].twin;

        /*
         * Give both incident triangle sides the same canonical source-edge ID.
         *
         * For an interior edge, use the smaller halfedge index.
         * For a boundary edge, the current halfedge is the canonical side.
         */
        const int canonicalHalfedge =
            twin < 0 ? currentHalfedge : std::min(currentHalfedge, twin);

        /*
         * True means the local triangle-edge direction agrees with the
         * canonical halfedge direction.
         *
         * The previous implementation used `twin < 0`, which only detected
         * boundary edges and incorrectly marked both sides of every interior
         * edge as reversed.
         */
        const bool orientationMatchesCanonical =
            currentHalfedge == canonicalHalfedge;

        triangleData[static_cast<std::size_t>(corner)] = {
            canonicalHalfedge, orientationMatchesCanonical};

        currentHalfedge = origMesh.dcel.halfedges[currentHalfedge].next;
      }
      std::vector<LinePencil> linePencils;
      std::vector<int> linePencilData;
      linePencils.reserve(mData.N);
      linePencilData.reserve(mData.N);

      for (int function = 0; function < mData.N; ++function) {
        EInt quotient;
        EInt remainder;

        div_mod(enumber_num(minFuncs[function]),
                enumber_den(minFuncs[function]), quotient, remainder);

        const EInt minIsoValue =
            quotient +
            (enumber_num(minFuncs[function]) < EInt(0) ? EInt(-1) : EInt(0));

        div_mod(enumber_num(maxFuncs[function]),
                enumber_den(maxFuncs[function]), quotient, remainder);

        const EInt maxIsoValue =
            quotient +
            (enumber_num(maxFuncs[function]) < EInt(0) ? EInt(0) : EInt(1));

        const EInt isoCountExact = maxIsoValue - minIsoValue + EInt(1);

        const long long isoCount = isoCountExact.convert();

        if (isoCount <= 0) {
          continue;
        }

        if (isoCount >
            static_cast<long long>(std::numeric_limits<int>::max())) {
          throw std::overflow_error(
              "generate_mesh(): iso-line count exceeds int range");
        }

        const EVector2 gradVector =
            triExactNFunction[2 * mData.N + function] *
                EVector2({-canonicalE01[1], canonicalE01[0]}) +
            triExactNFunction[0 * mData.N + function] *
                EVector2({-canonicalE12[1], canonicalE12[0]}) +
            triExactNFunction[1 * mData.N + function] *
                EVector2({-canonicalE20[1], canonicalE20[0]});

        const ENumber &a = triExactNFunction[0 * mData.N + function];
        const ENumber &b = triExactNFunction[1 * mData.N + function];
        const ENumber &c = triExactNFunction[2 * mData.N + function];

        if (a == b && b == c) {
          continue;
        }

        ENumber rhs[3];
        rhs[0] = ENumber(0);
        rhs[1] = -gradVector[0];
        rhs[2] = -gradVector[1];

        ENumber inverseMatrix[2][3];
        inverseMatrix[0][0] = ENumber(2) * a - b - c;
        inverseMatrix[0][1] = ENumber(2) * b - a - c;
        inverseMatrix[0][2] = ENumber(2) * c - b - a;
        inverseMatrix[1][0] = b * b - a * b + c * c - a * c;
        inverseMatrix[1][1] = a * a - b * a + c * c - b * c;
        inverseMatrix[1][2] = a * a - c * a + b * b - c * b;

        const ENumber denominator =
            ENumber(2) * (a * a - a * b - a * c + b * b - b * c + c * c);

        if (denominator == ENumber(0)) {
          continue;
        }

        const ENumber inverseDenominator = ENumber(1) / denominator;

        for (int row = 0; row < 2; ++row) {
          for (int column = 0; column < 3; ++column) {
            inverseMatrix[row][column] =
                inverseMatrix[row][column] * inverseDenominator;
          }
        }

        ENumber solution[2];
        solution[0] = inverseMatrix[0][0] * rhs[0] +
                      inverseMatrix[0][1] * rhs[1] +
                      inverseMatrix[0][2] * rhs[2];
        solution[1] = inverseMatrix[1][0] * rhs[0] +
                      inverseMatrix[1][1] * rhs[1] +
                      inverseMatrix[1][2] * rhs[2];

        LinePencil linePencil;
        linePencil.direction[0] = -gradVector[1];
        linePencil.direction[1] = gradVector[0];

        if (gradVector[1] != ENumber(0)) {
          linePencil.p0[0] = ENumber(0);
          linePencil.p0[1] =
              -(solution[0] * minIsoValue + solution[1]) / gradVector[1];
          linePencil.pVec[0] = ENumber(0);
          linePencil.pVec[1] = -solution[0] / gradVector[1];
        } else {
          if (gradVector[0] == ENumber(0)) {
            continue;
          }

          linePencil.p0[1] = ENumber(0);
          linePencil.p0[0] =
              -(solution[0] * minIsoValue + solution[1]) / gradVector[0];
          linePencil.pVec[1] = ENumber(0);
          linePencil.pVec[0] = -solution[0] / gradVector[0];
        }

        linePencil.numLines = static_cast<int>(isoCount);
        linePencils.push_back(std::move(linePencil));
        linePencilData.push_back(function);
      }

      FunctionDCEL localArrangement;
      std::vector<EVector2> localVertices2D;

      triangleStage = "triangle arrangement";

      arrange_on_triangle(canonicalTriangle2D, triangleData, linePencils,
                          linePencilData, localVertices2D, localArrangement,
                          findex);

      if (localArrangement.vertices.size() != localVertices2D.size()) {
        throw std::runtime_error(
            "generate_mesh(): local vertex/DCEL size mismatch");
      }
      triangleStage = "3D projection";
      for (std::size_t vertexIndex = 0; vertexIndex < localVertices2D.size();
           ++vertexIndex) {
        const ENumber &u = localVertices2D[vertexIndex][0];
        const ENumber &v = localVertices2D[vertexIndex][1];
        const ENumber w0 = ENumber(1) - u - v;

        const EVector3 point3D = trianglePoints3D[0] * w0 +
                                 trianglePoints3D[1] * u +
                                 trianglePoints3D[2] * v;

        auto &vertex = localArrangement.vertices[vertexIndex];
        vertex.data.eCoords = point3D;
        vertex.data.coords << static_cast<double>(point3D[0].to_double()),
            static_cast<double>(point3D[1].to_double()),
            static_cast<double>(point3D[2].to_double());
      }

      /*
       * Approximate global arrangement capacity.
       *
       * The values are estimates, not correctness requirements. The vectors
       * will still grow geometrically if the estimates are exceeded.
       */
      const std::size_t triangleCount =
          static_cast<std::size_t>(origMesh.F.rows());

      genDcel.vertices.reserve(std::max(genDcel.vertices.capacity(),
                                        triangleCount * std::size_t{8}));

      genDcel.halfedges.reserve(std::max(genDcel.halfedges.capacity(),
                                         triangleCount * std::size_t{16}));

      genDcel.edges.reserve(
          std::max(genDcel.edges.capacity(), triangleCount * std::size_t{8}));

      genDcel.faces.reserve(
          std::max(genDcel.faces.capacity(), triangleCount * std::size_t{4}));

      if (!genDcel.aggregate_dcel(localArrangement, mData.verbose, false)) {
        throw std::runtime_error("Failed to aggregate DCEL");
      }

      const int completedFaces = findex + 1;
      if (completedFaces == faceCount ||
          completedFaces % progressInterval == 0) {
        const std::size_t mappedProgress =
            std::size_t{10} +
            static_cast<std::size_t>(completedFaces) * std::size_t{68} /
                static_cast<std::size_t>(faceCount);

        report_progress(
            mData.progress, mappedProgress, std::size_t{100},
            "Generating mesh triangles (" +
                std::to_string(completedFaces) + "/" +
                std::to_string(faceCount) + ")");
      }

    } catch (const std::exception &error) {
      directional::diagnostic_stderr() << "[Directional::NFunctionMesher::generate_mesh()]: "
                << "triangle " << findex << " failed during " << triangleStage
                << ": " << error.what() << '\n';

      throw;
    } catch (...) {
      directional::diagnostic_stderr() << "[Directional::NFunctionMesher::generate_mesh()]: "
                << "triangle " << findex << " failed during " << triangleStage
                << " with an unknown exception\n";

      throw;
    }
  }

  report_progress(mData.progress, 80, 100,
                  "Validating generated mesh topology");

  if (!genDcel.check_consistency(mData.verbose, false, false, false)) {
    throw std::runtime_error(
        "NFunctionMesher::generate_mesh(): generated DCEL is inconsistent");
  }
}


} // namespace directional
