#include <directional/fields/FieldCombing.h>

namespace directional {

void combing(const directional::CartesianField &rawField,
                    directional::CartesianField &combedField,
                    const Eigen::MatrixXi &_spaceIsCut) {
  using namespace Eigen;
  combedField.init(*(rawField.tb), fieldTypeEnum::RAW_FIELD, rawField.N);
  Eigen::MatrixXi spaceIsCut(rawField.intField.rows(), 3);
  if (_spaceIsCut.rows() == 0)
    spaceIsCut.setZero();
  else
    spaceIsCut = _spaceIsCut;

  VectorXi spaceTurns(rawField.intField.rows());

  // flood-filling through the matching to comb field

  // dual tree to find combing routes. Each connected component is traversed from
  // its lowest-index unvisited face with turn 0, so every face is combed.
  VectorXi visitedSpaces = VectorXi::Constant(rawField.intField.rows(), 1, 0);
  std::queue<std::pair<int, int>> spaceMatchingQueue;
  MatrixXd combedIntField(combedField.intField.rows(),
                          combedField.intField.cols());
  for (int seed = 0; seed < rawField.intField.rows(); seed++) {
    if (visitedSpaces(seed))
      continue;
    spaceMatchingQueue.push(std::pair<int, int>(seed, 0));
    do {
      std::pair<int, int> currSpaceMatching = spaceMatchingQueue.front();
      spaceMatchingQueue.pop();
      if (visitedSpaces(currSpaceMatching.first))
        continue;
      visitedSpaces(currSpaceMatching.first) = 1;

      // combing field to start from the matching index
      combedIntField.block(currSpaceMatching.first, 0, 1,
                           2 * (rawField.N - currSpaceMatching.second)) =
          rawField.intField.block(currSpaceMatching.first,
                                  2 * currSpaceMatching.second, 1,
                                  2 * (rawField.N - currSpaceMatching.second));
      combedIntField.block(currSpaceMatching.first,
                           2 * (rawField.N - currSpaceMatching.second), 1,
                           2 * currSpaceMatching.second) =
          rawField.intField.block(currSpaceMatching.first, 0, 1,
                                  2 * currSpaceMatching.second);

      spaceTurns(currSpaceMatching.first) = currSpaceMatching.second;

      for (int i = 0; i < 3; i++) {
        int nextMatching =
            (rawField.matching(rawField.tb->oneRing(currSpaceMatching.first, i)));
        int nextFace =
            (rawField.tb->adjSpaces(
                 rawField.tb->oneRing(currSpaceMatching.first, i), 0) ==
                     currSpaceMatching.first
                 ? rawField.tb->adjSpaces(
                       rawField.tb->oneRing(currSpaceMatching.first, i), 1)
                 : rawField.tb->adjSpaces(
                       rawField.tb->oneRing(currSpaceMatching.first, i), 0));
        nextMatching *= (rawField.tb->adjSpaces(
                             rawField.tb->oneRing(currSpaceMatching.first, i),
                             0) == currSpaceMatching.first
                             ? 1
                             : -1);
        nextMatching =
            (nextMatching + currSpaceMatching.second + 1000 * rawField.N) %
            rawField.N; // killing negatives
        if (nextMatching < 0 || nextMatching >= rawField.N) {
          throw std::runtime_error("combing(): nextMatching is out of bounds");
        }
        if ((nextFace != -1) && (!visitedSpaces(nextFace)) &&
            (!spaceIsCut(currSpaceMatching.first, i)))
          spaceMatchingQueue.push(std::pair<int, int>(nextFace, nextMatching));
      }

    } while (!spaceMatchingQueue.empty());
  }

  combedField.set_intrinsic_field(combedIntField);
  combedField.matching.resize(rawField.tb->adjSpaces.rows());
  // Combed matching
  for (int i = 0; i < rawField.tb->adjSpaces.rows(); i++) {
    if ((rawField.tb->adjSpaces(i, 0) == -1) ||
        (rawField.tb->adjSpaces(i, 1) == -1))
      combedField.matching(i) = -1;
    else
      combedField.matching(i) = (spaceTurns(rawField.tb->adjSpaces(i, 0)) -
                                 spaceTurns(rawField.tb->adjSpaces(i, 1)) +
                                 rawField.matching(i) + 1000 * rawField.N) %
                                rawField.N;
  }

  // Recompute matching and effort to keep the combed field self-consistent.
  principal_matching(combedField);
}

} // namespace directional
