#include "support/FuzzInputOracles.h"

#include <directional/core/TriMesh.h>
#include <directional/geometry/SurfaceCellTracing.h>
#include <directional/io/ReadOBJ.h>
#include <directional/io/ReadOFF.h>
#include <directional/pipeline/InputConditioner.h>

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <fstream>
#include <sstream>
#include <variant>

namespace directional::fuzz {
namespace {

std::string untouched_mesh_after_refusal(const directional::TriMesh &mesh) {
  return mesh.V.size() == 0 && mesh.F.size() == 0
             ? std::string()
             : std::string("refused input modified the mesh");
}

// Decimal integer with at most nine significant digits; leading zeros are allowed
// and do not count. Returns 0 for anything else, so a zero result always means "not
// a positive index".
long long positive_index(const std::string &token) {
  if (token.empty()) {
    return 0;
  }
  long long value = 0;
  std::size_t significant = 0;
  for (const char character : token) {
    if (character < '0' || character > '9') {
      return 0;
    }
    if (value != 0 || character != '0') {
      ++significant;
    }
    if (significant > 9U) {
      return 0;
    }
    value = value * 10 + (character - '0');
  }
  return value;
}

// Forward-only byte reader. Bytes past the end read as zero, so every input
// decodes to a well-formed case.
class ByteCursor {
public:
  explicit ByteCursor(const std::vector<std::uint8_t> &bytes) : bytes_(bytes) {}

  std::uint8_t next() {
    const std::uint8_t value = position_ < bytes_.size() ? bytes_[position_] : std::uint8_t{0};
    ++position_;
    return value;
  }

  // Exact dyadic value, including zero: small signed integer over four.
  double small_value() {
    return static_cast<double>(static_cast<std::int8_t>(next())) / 4.0;
  }

  // Exact dyadic value: signed 16-bit integer over eight.
  double lattice_value() {
    const std::uint16_t low = next();
    const std::uint16_t high = next();
    const auto bits = static_cast<std::uint16_t>(low | static_cast<std::uint16_t>(high << 8U));
    return static_cast<double>(static_cast<std::int16_t>(bits)) / 8.0;
  }

  // Any binary64 bit pattern, including NaN, infinities, and subnormals.
  double raw_double() {
    std::uint64_t bits = 0;
    for (int byte = 0; byte < 8; ++byte) {
      bits |= std::uint64_t{next()} << (8 * byte);
    }
    return std::bit_cast<double>(bits);
  }

private:
  const std::vector<std::uint8_t> &bytes_;
  std::size_t position_ = 0;
};

struct DecodedConditioningCase {
  pipeline::RawSurfaceCellInput raw;
  pipeline::ConditioningPolicy policy;
};

// Layout: flags, lattice exponent, sliver ratio, then counts, then the values.
// Flag bit 5 selects raw binary64 values instead of small dyadic ones.
DecodedConditioningCase decode_conditioning_case(const std::vector<std::uint8_t> &bytes) {
  ByteCursor in(bytes);
  const std::uint8_t flags = in.next();
  const bool rawDoubles = (flags & 0x20U) != 0U;

  DecodedConditioningCase result;
  result.policy = pipeline::ConditioningPolicy::production_identity();
  result.policy.quantizeGeometry = (flags & 0x01U) != 0U;
  result.policy.quantizeField = (flags & 0x02U) != 0U;
  result.policy.mergeExactDuplicates = (flags & 0x04U) != 0U;
  result.policy.canonicalizeFieldBranches = (flags & 0x08U) != 0U;
  result.policy.refuseSlivers = (flags & 0x10U) != 0U;
  result.policy.latticeExponent = static_cast<int>(in.next() % 56U) - 2;
  result.policy.sliverRatioNumerator = static_cast<std::int64_t>(in.next() % 5U);
  result.policy.sliverRatioDenominator = static_cast<std::int64_t>(in.next() % 5U);

  const std::size_t vertexCount = in.next() % 13U;
  const std::size_t faceCount = in.next() % 13U;
  const std::size_t featureCount = in.next() % 6U;
  // Indices run one past the last vertex and below zero, so invalid connectivity
  // reaches the refusal paths as well as the valid ones.
  const auto index_for = [&in](const std::size_t vertices) {
    return static_cast<int>(in.next() % (vertices + 2U)) - 1;
  };

  result.raw.vertices.resize(static_cast<Eigen::Index>(vertexCount), 3);
  for (Eigen::Index r = 0; r < result.raw.vertices.rows(); ++r) {
    for (Eigen::Index c = 0; c < 3; ++c) {
      result.raw.vertices(r, c) = rawDoubles ? in.raw_double() : in.lattice_value();
    }
  }

  result.raw.faces.resize(static_cast<Eigen::Index>(faceCount), 3);
  for (Eigen::Index f = 0; f < result.raw.faces.rows(); ++f) {
    for (Eigen::Index c = 0; c < 3; ++c) {
      result.raw.faces(f, c) = index_for(vertexCount);
    }
  }

  result.raw.rawCrossField.resize(static_cast<Eigen::Index>(faceCount), 12);
  for (Eigen::Index f = 0; f < result.raw.rawCrossField.rows(); ++f) {
    for (Eigen::Index c = 0; c < 12; ++c) {
      result.raw.rawCrossField(f, c) = rawDoubles ? in.raw_double() : in.small_value();
    }
  }

  for (std::size_t i = 0; i < featureCount; ++i) {
    pipeline::RawConditioningFeatureEdge edge;
    edge.vertex0 = index_for(vertexCount);
    edge.vertex1 = index_for(vertexCount);
    result.raw.hardFeatures.push_back(edge);
  }
  return result;
}

std::string describe_failure(const pipeline::ConditioningFailure &failure) {
  return pipeline::conditioning_failure_code_name(failure.code) + " at " +
         failure.locus + " (" + failure.evidence + ")";
}

} // namespace

std::string check_obj_input(const std::string &path) {
  directional::TriMesh mesh;
  if (!directional::readOBJ(path, mesh)) {
    return untouched_mesh_after_refusal(mesh);
  }

  // The expected records come from the file itself, not from the reader.
  std::size_t vertexRecords = 0;
  std::vector<std::array<long long, 3>> faces;
  std::ifstream file(path);
  std::string line;
  while (std::getline(file, line)) {
    std::istringstream stream(line);
    std::string type;
    stream >> type;
    if (type == "v") {
      double coordinate = 0.0;
      for (int axis = 0; axis < 3; ++axis) {
        if (!(stream >> coordinate)) {
          return "accepted OBJ with a malformed vertex record";
        }
      }
      ++vertexRecords;
    } else if (type == "f") {
      std::array<long long, 3> corners{};
      for (std::size_t corner = 0; corner < 3U; ++corner) {
        std::string token;
        if (!(stream >> token)) {
          return "accepted OBJ with a face of fewer than three corners";
        }
        corners[corner] = positive_index(token.substr(0, token.find('/')));
        if (corners[corner] == 0) {
          return "accepted OBJ with a non-positive or non-numeric face index";
        }
      }
      std::string extra;
      if (stream >> extra) {
        return "accepted OBJ with a non-triangular face";
      }
      faces.push_back(corners);
    }
  }

  if (faces.empty()) {
    return "accepted OBJ without faces";
  }
  if (mesh.V.rows() != static_cast<Eigen::Index>(vertexRecords)) {
    return "accepted OBJ vertex count differs from the file";
  }
  if (mesh.F.rows() != static_cast<Eigen::Index>(faces.size())) {
    return "accepted OBJ face count differs from the file";
  }
  for (std::size_t f = 0; f < faces.size(); ++f) {
    for (std::size_t c = 0; c < 3U; ++c) {
      if (faces[f][c] > static_cast<long long>(vertexRecords)) {
        return "accepted OBJ face names a vertex that does not exist";
      }
      const auto stored = mesh.F(static_cast<Eigen::Index>(f), static_cast<Eigen::Index>(c));
      if (static_cast<long long>(stored) != faces[f][c] - 1) {
        return "accepted OBJ face index differs from the file's 1-based index";
      }
    }
  }
  if (!mesh.V.allFinite()) {
    return "accepted OBJ vertex is not finite";
  }
  return {};
}

std::string check_off_input(const std::string &path) {
  directional::TriMesh mesh;
  if (!directional::readOFF(path, mesh)) {
    return untouched_mesh_after_refusal(mesh);
  }

  std::ifstream file(path);
  std::string magic;
  long long vertexCount = 0;
  long long faceCount = 0;
  if (!(file >> magic >> vertexCount >> faceCount)) {
    return "accepted OFF with an unreadable header";
  }
  if (vertexCount < 0 || faceCount < 0) {
    return "accepted OFF with a negative count";
  }
  std::string headerRest;
  std::getline(file, headerRest);

  std::vector<std::array<double, 3>> vertices;
  for (long long v = 0; v < vertexCount; ++v) {
    std::array<double, 3> position{};
    if (!(file >> position[0] >> position[1] >> position[2])) {
      return "accepted OFF with truncated vertex data";
    }
    for (const double value : position) {
      if (!std::isfinite(value)) {
        return "accepted OFF vertex is not finite";
      }
    }
    vertices.push_back(position);
  }

  std::vector<std::array<long long, 3>> faces;
  for (long long f = 0; f < faceCount; ++f) {
    long long degree = 0;
    if (!(file >> degree) || degree != 3) {
      return "accepted OFF with a non-triangular face";
    }
    std::array<long long, 3> corners{};
    if (!(file >> corners[0] >> corners[1] >> corners[2])) {
      return "accepted OFF with truncated face data";
    }
    for (const long long corner : corners) {
      if (corner < 0 || corner >= vertexCount) {
        return "accepted OFF face names a vertex that does not exist";
      }
    }
    faces.push_back(corners);
  }

  if (mesh.V.rows() != vertexCount || mesh.F.rows() != faceCount) {
    return "accepted OFF counts differ from the file";
  }
  for (long long v = 0; v < vertexCount; ++v) {
    for (Eigen::Index c = 0; c < 3; ++c) {
      if (mesh.V(static_cast<Eigen::Index>(v), c) != vertices[static_cast<std::size_t>(v)][static_cast<std::size_t>(c)]) {
        return "accepted OFF vertex differs from the file";
      }
    }
  }
  for (long long f = 0; f < faceCount; ++f) {
    for (Eigen::Index c = 0; c < 3; ++c) {
      const auto stored = mesh.F(static_cast<Eigen::Index>(f), c);
      if (static_cast<long long>(stored) != faces[static_cast<std::size_t>(f)][static_cast<std::size_t>(c)]) {
        return "accepted OFF face differs from the file";
      }
    }
  }
  return {};
}

std::string check_input_conditioner_bytes(const std::vector<std::uint8_t> &bytes) {
  const DecodedConditioningCase input = decode_conditioning_case(bytes);
  const pipeline::ConditioningResult first =
      pipeline::condition_surface_cell_input(input.raw, input.policy);
  const pipeline::ConditioningResult second =
      pipeline::condition_surface_cell_input(input.raw, input.policy);
  if (first.index() != second.index()) {
    return "conditioning outcome kind differs between two runs of one input";
  }

  if (const auto *produced =
          std::get_if<geometry::Produced<pipeline::ConditionedSourceProduct>>(&first)) {
    const auto *again =
        std::get_if<geometry::Produced<pipeline::ConditionedSourceProduct>>(&second);
    if (again == nullptr ||
        pipeline::conditioning_semantic_digest(again->product, input.policy) !=
            pipeline::conditioning_semantic_digest(produced->product, input.policy)) {
      return "conditioned product differs between two runs of one input";
    }
    if (const auto violation = pipeline::validate_conditioned_source_product(
            input.raw, input.policy, produced->product)) {
      return "conditioned product fails the independent oracle: " +
             describe_failure(*violation);
    }
    return {};
  }

  if (const auto *rejected = std::get_if<geometry::Rejected<pipeline::ConditioningFailure>>(&first)) {
    const auto *again = std::get_if<geometry::Rejected<pipeline::ConditioningFailure>>(&second);
    if (again == nullptr || again->failure.code != rejected->failure.code) {
      return "refusal code differs between two runs of one input";
    }
    if (const auto violation = pipeline::validate_conditioning_failure(
            input.raw, input.policy, rejected->failure)) {
      return "refusal is not derivable from the input: " + describe_failure(*violation);
    }
    return {};
  }

  return "conditioner returned NotApplicable for a surface input";
}

} // namespace directional::fuzz
