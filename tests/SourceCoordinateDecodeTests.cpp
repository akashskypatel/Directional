#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <initializer_list>
#include <limits>
#include <optional>
#include <stdexcept>
#include <variant>
#include <vector>

#include <Eigen/Core>
#include <gmpxx.h>

#include <directional/authority/FieldTransportAtlas.h>
#include <directional/core/TriMesh.h>
#include <directional/io/ReadOBJ.h>
#include <directional/meshing/TriFlowSimplificationDCEL.h>
#include <directional/pipeline/InputConditioner.h>
#include <directional/pipeline/RemeshPipeline.h>

namespace {

using directional::authority::FieldExactRational;
using directional::geometry::Produced;
using directional::pipeline::ConditionedSourceProduct;
using directional::pipeline::ConditioningFailureCode;
using directional::pipeline::ConditioningOperationKind;
using directional::pipeline::ConditioningPolicy;
using directional::pipeline::ConditioningResult;
using directional::pipeline::RawSurfaceCellInput;
using directional::pipeline::RemeshFailureKind;
using directional::pipeline::RemeshOptions;
using directional::pipeline::RemeshResult;

// Independent exact reference: 2^exponent as a GMP integer, never through the decoder.
mpz_class power_of_two(const unsigned long exponent) {
  mpz_class result;
  mpz_ui_pow_ui(result.get_mpz_t(), 2, exponent);
  return result;
}

// The canonical (reduced, positive-denominator) rational an expectation denotes.
mpq_class canonical(const mpz_class &numerator, const mpz_class &denominator) {
  mpq_class value(numerator, denominator);
  value.canonicalize();
  return value;
}

double from_bits(const std::uint64_t bits) { return std::bit_cast<double>(bits); }

// The decoder's admitted value must be reduced with a positive denominator and equal
// the independently derived canonical rational.
void expect_decodes_to(const double value, const mpq_class &expected) {
  const auto decoded = FieldExactRational::from_double_exact(value);
  ASSERT_TRUE(decoded.has_value());
  // exact_numerator() returns by value, so copy the GMP integers out of the temporaries.
  const mpz_class numerator = decoded->exact_numerator().raw();
  const mpz_class denominator = decoded->exact_denominator().raw();
  EXPECT_GT(denominator, 0);
  mpz_class common;
  mpz_gcd(common.get_mpz_t(), numerator.get_mpz_t(), denominator.get_mpz_t());
  EXPECT_EQ(common, 1);
  EXPECT_EQ(numerator, expected.get_num());
  EXPECT_EQ(denominator, expected.get_den());
}

} // namespace

TEST(SourceCoordinateDecode, SignedZeroDecodesToCanonicalZero) {
  // Both inputs are zeros; the sign bit distinguishes them only in the stored double.
  ASSERT_TRUE(std::signbit(-0.0));
  ASSERT_FALSE(std::signbit(0.0));
  const mpq_class zero = canonical(mpz_class(0), mpz_class(1));
  expect_decodes_to(0.0, zero);
  expect_decodes_to(-0.0, zero);
  EXPECT_EQ(FieldExactRational::from_double_exact(0.0),
            FieldExactRational::from_double_exact(-0.0));
}

TEST(SourceCoordinateDecode, SmallestSubnormalIsNegativeExponentPowerOfTwo) {
  // Bit pattern 0x1 is one unit of the subnormal grid, 2^-1074.
  const double smallest = from_bits(0x1U);
  ASSERT_GT(smallest, 0.0);
  expect_decodes_to(smallest, canonical(mpz_class(1), power_of_two(1074)));
}

TEST(SourceCoordinateDecode, MidSubnormalIsExactDyadic) {
  // Fraction 3 is 3 * 2^-1074 and reduces to 3 / 2^1074 because 3 is odd.
  expect_decodes_to(from_bits(0x3U), canonical(mpz_class(3), power_of_two(1074)));
  // Fraction bit 51 alone is 2^51 * 2^-1074 = 2^-1023.
  expect_decodes_to(from_bits(std::uint64_t{1} << 51U),
                    canonical(mpz_class(1), power_of_two(1023)));
}

TEST(SourceCoordinateDecode, LargestFiniteValueIsExactInteger) {
  // DBL_MAX = (2^53 - 1) * 2^971.
  const double largest = std::numeric_limits<double>::max();
  ASSERT_EQ(std::bit_cast<std::uint64_t>(largest), 0x7FEFFFFFFFFFFFFFULL);
  const mpz_class mantissa = power_of_two(53) - 1;
  expect_decodes_to(largest, canonical(mantissa * power_of_two(971), mpz_class(1)));
}

TEST(SourceCoordinateDecode, DecimalTextAdmittedAsBinary64NotAsDecimal) {
  // 0.1 as binary64 is mantissa 0x1999999999999A times 2^-56.
  const double admitted = 0.1;
  ASSERT_EQ(std::bit_cast<std::uint64_t>(admitted), 0x3FB999999999999AULL);
  mpz_class mantissa;
  mpz_set_str(mantissa.get_mpz_t(), "1999999999999A", 16);
  const mpq_class binaryValue = canonical(mantissa, power_of_two(56));
  expect_decodes_to(admitted, binaryValue);
  // The admitted value is the binary64 value, not the decimal 1/10.
  EXPECT_NE(binaryValue, canonical(mpz_class(1), mpz_class(10)));
}

TEST(SourceCoordinateDecode, NonFiniteValuesAreRefused) {
  EXPECT_FALSE(FieldExactRational::from_double_exact(
                   std::numeric_limits<double>::quiet_NaN())
                   .has_value());
  EXPECT_FALSE(FieldExactRational::from_double_exact(
                   std::numeric_limits<double>::signaling_NaN())
                   .has_value());
  EXPECT_FALSE(FieldExactRational::from_double_exact(
                   std::numeric_limits<double>::infinity())
                   .has_value());
  EXPECT_FALSE(FieldExactRational::from_double_exact(
                   -std::numeric_limits<double>::infinity())
                   .has_value());
}

TEST(SourceCoordinateDecode, TriFlowPositionDecodesExactly) {
  const Eigen::RowVector3d position(0.1, -0.0, 3.0);
  const auto exact = directional::detail::triflow_dcel_exact_from_double(position);
  EXPECT_EQ(exact[0].raw(), canonical(mpz_class("3602879701896397"), power_of_two(55)));
  EXPECT_EQ(exact[1].raw(), canonical(mpz_class(0), mpz_class(1)));
  EXPECT_EQ(exact[2].raw(), canonical(mpz_class(3), mpz_class(1)));
  EXPECT_THROW(directional::detail::triflow_dcel_exact_from_double(
                   Eigen::RowVector3d(std::numeric_limits<double>::quiet_NaN(), 0.0, 0.0)),
               std::invalid_argument);
}

namespace {

// A unit square split into two triangles, with one exact cross per face.
RawSurfaceCellInput square_input() {
  RawSurfaceCellInput raw;
  raw.vertices.resize(4, 3);
  raw.vertices << 0.0, 0.0, 0.0,
                  1.0, 0.0, 0.0,
                  1.0, 1.0, 0.0,
                  0.0, 1.0, 0.0;
  raw.faces.resize(2, 3);
  raw.faces << 0, 1, 2,
               0, 2, 3;
  raw.rawCrossField.resize(2, 12);
  // Face 0 uses unit branches; face 1 uses doubled branches so rows differ.
  raw.rawCrossField << 1, 0, 0,  0, 1, 0,  -1, 0, 0,  0, -1, 0,
                       2, 0, 0,  0, 2, 0,  -2, 0, 0,  0, -2, 0;
  return raw;
}

const directional::pipeline::ConditionedSourceProduct *produced_product(
    const ConditioningResult &result) {
  return std::get_if<Produced<ConditionedSourceProduct>>(&result) == nullptr
             ? nullptr
             : &std::get<Produced<ConditionedSourceProduct>>(result).product;
}

} // namespace

TEST(SourceCoordinateConditioning, NonFiniteVertexRefusedWithNonFiniteInputCode) {
  RawSurfaceCellInput raw = square_input();
  raw.vertices(2, 1) = std::numeric_limits<double>::infinity();
  const auto result = directional::pipeline::condition_surface_cell_input(
      raw, ConditioningPolicy::production_identity());
  const auto *rejected = std::get_if<directional::geometry::Rejected<directional::pipeline::ConditioningFailure>>(&result);
  ASSERT_NE(rejected, nullptr);
  EXPECT_EQ(rejected->failure.code, ConditioningFailureCode::NonFiniteInput);
}

TEST(SourceCoordinateConditioning, FacePermutationKeepsRowMaps) {
  const RawSurfaceCellInput raw = square_input();
  const auto reference = directional::pipeline::condition_surface_cell_input(
      raw, ConditioningPolicy::production_identity());
  const auto *ref = produced_product(reference);
  ASSERT_NE(ref, nullptr);
  EXPECT_EQ(ref->faces, raw.faces);
  EXPECT_EQ(ref->vertices, raw.vertices);
  for (std::size_t i = 0; i < ref->certificate.faces.size(); ++i) {
    EXPECT_EQ(ref->certificate.faces[i].rawFace, static_cast<int>(i));
    EXPECT_EQ(ref->certificate.faces[i].conditionedFace, static_cast<int>(i));
    EXPECT_EQ(ref->certificate.fields[i].branchPermutation,
              (std::array<int, 4>{0, 1, 2, 3}));
  }

  // Swap the two face rows, and their fields with them.
  RawSurfaceCellInput permuted = raw;
  permuted.faces.row(0).swap(permuted.faces.row(1));
  permuted.rawCrossField.row(0).swap(permuted.rawCrossField.row(1));
  const auto result = directional::pipeline::condition_surface_cell_input(
      permuted, ConditioningPolicy::production_identity());
  const auto *out = produced_product(result);
  ASSERT_NE(out, nullptr);
  EXPECT_EQ(out->faces, permuted.faces);
  EXPECT_EQ(out->rawCrossField, permuted.rawCrossField);
  EXPECT_EQ(out->vertices, raw.vertices);
  for (std::size_t i = 0; i < out->certificate.faces.size(); ++i) {
    EXPECT_EQ(out->certificate.faces[i].rawFace, static_cast<int>(i));
    EXPECT_EQ(out->certificate.faces[i].conditionedFace, static_cast<int>(i));
  }
}

TEST(SourceCoordinateConditioning, DecimalImportProvenanceIsRecorded) {
  RawSurfaceCellInput raw = square_input();
  raw.decimalTextImportedToBinary64 = true;
  const auto result = directional::pipeline::condition_surface_cell_input(
      raw, ConditioningPolicy::production_identity());
  const auto *product = produced_product(result);
  if (product == nullptr) {
    const auto *rejected = std::get_if<directional::geometry::Rejected<directional::pipeline::ConditioningFailure>>(&result);
    ADD_FAILURE() << "flagged input was rejected: "
                  << (rejected ? rejected->failure.locus + " / " + rejected->failure.evidence : std::string("no rejection"));
  }
  ASSERT_NE(product, nullptr);
  const auto &operations = product->certificate.operations;
  const auto record = std::find_if(
      operations.begin(), operations.end(), [](const auto &op) {
        return op.kind == ConditioningOperationKind::DecimalTextBinary64Import;
      });
  ASSERT_NE(record, operations.end());
  EXPECT_EQ(std::count_if(operations.begin(), operations.end(), [](const auto &op) {
              return op.kind == ConditioningOperationKind::DecimalTextBinary64Import;
            }),
            1);
  // The admitted values are the binary64 values, not rounded or snapped again.
  EXPECT_EQ(product->vertices, raw.vertices);

  // Without the import, the certificate carries no provenance record.
  const auto plain = directional::pipeline::condition_surface_cell_input(
      square_input(), ConditioningPolicy::production_identity());
  const auto *plainProduct = produced_product(plain);
  ASSERT_NE(plainProduct, nullptr);
  EXPECT_TRUE(plainProduct->certificate.operations.empty());

  // Dropping the record from a flagged certificate is a certificate mismatch.
  ConditionedSourceProduct tampered = *product;
  tampered.certificate.operations.erase(
      tampered.certificate.operations.begin() +
      (record - operations.begin()));
  const auto mismatch = directional::pipeline::validate_conditioned_source_product(
      raw, ConditioningPolicy::production_identity(), tampered);
  ASSERT_TRUE(mismatch.has_value());
  EXPECT_EQ(mismatch->code, ConditioningFailureCode::CertificateMismatch);
}

TEST(SourceCoordinateConditioning, SignedZeroDuplicatesMergeUnderQuantization) {
  // Vertex 4 is -0.0 in every coordinate and coincides with vertex 0. Both share
  // vertex 2 as a common neighbour, so the exact merge is admissible.
  RawSurfaceCellInput raw;
  raw.vertices.resize(5, 3);
  raw.vertices << 0.0, 0.0, 0.0,
                  1.0, 0.0, 0.0,
                  0.0, 1.0, 0.0,
                  -1.0, 0.0, 0.0,
                  -0.0, -0.0, -0.0;
  raw.faces.resize(2, 3);
  raw.faces << 0, 1, 2,
               4, 2, 3;
  raw.rawCrossField.resize(2, 12);
  raw.rawCrossField << 1, 0, 0,  0, 1, 0,  -1, 0, 0,  0, -1, 0,
                       1, 0, 0,  0, 1, 0,  -1, 0, 0,  0, -1, 0;
  ConditioningPolicy policy = ConditioningPolicy::production_identity();
  policy.quantizeGeometry = true;
  policy.latticeExponent = 0;
  policy.mergeExactDuplicates = true;
  const auto result = directional::pipeline::condition_surface_cell_input(raw, policy);
  const auto *product = produced_product(result);
  ASSERT_NE(product, nullptr);
  EXPECT_EQ(product->vertices.rows(), 4);
  EXPECT_EQ(product->certificate.vertices[4].conditionedVertex,
            product->certificate.vertices[0].conditionedVertex);

  // Quantization is the step that makes the stored zero canonical: -0.0 becomes +0.0.
  const auto canonicalized = std::find_if(
      product->certificate.operations.begin(), product->certificate.operations.end(),
      [](const auto &op) { return op.locus == "vertex:4:0"; });
  ASSERT_NE(canonicalized, product->certificate.operations.end());
  EXPECT_EQ(canonicalized->beforeBits,
            std::vector<std::uint64_t>{std::bit_cast<std::uint64_t>(-0.0)});
  EXPECT_EQ(canonicalized->afterBits,
            std::vector<std::uint64_t>{std::bit_cast<std::uint64_t>(0.0)});
}

TEST(SourceCoordinateReaders, ObjImportAdmitsBinary64AndKeepsFileRowOrder) {
  const std::filesystem::path path =
      std::filesystem::temp_directory_path() / "directional_source_decode_square.obj";
  {
    std::ofstream file(path);
    file << "v 0.1 0 0\nv 1 0 0\nv 1 1 0\nv 0 1 0\nf 1 2 3\nf 1 3 4\n";
  }
  directional::TriMesh mesh;
  const bool read = directional::readOBJ(path.string(), mesh);
  std::filesystem::remove(path);
  ASSERT_TRUE(read);
  // The admitted coordinate is the binary64 value of the decimal text.
  EXPECT_EQ(mesh.V(0, 0), 0.1);
  mpz_class mantissa;
  mpz_set_str(mantissa.get_mpz_t(), "1999999999999A", 16);
  expect_decodes_to(mesh.V(0, 0), canonical(mantissa, power_of_two(56)));
  // Face rows keep file order, shifted to zero-based indices.
  EXPECT_EQ(mesh.F.row(0), Eigen::RowVector3i(0, 1, 2));
  EXPECT_EQ(mesh.F.row(1), Eigen::RowVector3i(0, 2, 3));
}

namespace {

void expect_nonfinite_refusal(const RemeshResult &result) {
  ASSERT_TRUE(result.is_rejected());
  ASSERT_NE(result.rejection(), nullptr);
  EXPECT_EQ(result.rejection()->kind, RemeshFailureKind::InputRejected);
  EXPECT_EQ(result.rejection()->stage, "input/NonFiniteInput");
}

} // namespace

TEST(SourceCoordinateEntries, NonFiniteValuesAreRefusedOnEveryPublicEntry) {
  const std::vector<double> badValues = {
      std::numeric_limits<double>::quiet_NaN(),
      std::numeric_limits<double>::infinity(),
      -std::numeric_limits<double>::infinity(),
  };
  const RawSurfaceCellInput square = square_input();
  const Eigen::MatrixXd primary = Eigen::MatrixXd::Constant(2, 3, 1.0);
  const Eigen::MatrixXd secondary = Eigen::MatrixXd::Constant(2, 3, 0.5);
  RemeshOptions options;

  for (const double bad : badValues) {
    Eigen::MatrixXd vertices = square.vertices;
    vertices(1, 2) = bad;
    SCOPED_TRACE(::testing::Message() << "vertex value " << bad);

    expect_nonfinite_refusal(directional::pipeline::remesh_from_mesh(
        vertices, square.faces, options));
    expect_nonfinite_refusal(directional::pipeline::remesh_from_cross_field(
        vertices, square.faces, primary, options));
    expect_nonfinite_refusal(directional::pipeline::remesh_from_cross_field(
        vertices, square.faces, primary, secondary, options));
    expect_nonfinite_refusal(directional::pipeline::remesh_from_raw_cross_field(
        vertices, square.faces, square.rawCrossField, options));

    directional::fields::CrossFieldResult crossField;
    crossField.rawField = square.rawCrossField;
    expect_nonfinite_refusal(directional::pipeline::remesh_from_cross_field_result(
        vertices, square.faces, crossField, options));
  }

  // A non-finite field value is refused on the raw-field and direction entries.
  Eigen::MatrixXd rawField = square.rawCrossField;
  rawField(1, 5) = std::numeric_limits<double>::quiet_NaN();
  expect_nonfinite_refusal(directional::pipeline::remesh_from_raw_cross_field(
      square.vertices, square.faces, rawField, options));
  Eigen::MatrixXd badPrimary = primary;
  badPrimary(0, 0) = std::numeric_limits<double>::infinity();
  expect_nonfinite_refusal(directional::pipeline::remesh_from_cross_field(
      square.vertices, square.faces, badPrimary, options));
}

namespace {

// Two disjoint unit squares: faces 0-1 use vertices 0-3, faces 2-3 use vertices 4-7.
struct TwoSquares {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
  Eigen::MatrixXd rawCrossField;
};

TwoSquares two_square_input() {
  const RawSurfaceCellInput single = square_input();
  TwoSquares pair;
  pair.vertices.resize(8, 3);
  pair.vertices.topRows(4) = single.vertices;
  pair.vertices.bottomRows(4) = single.vertices;
  pair.vertices.bottomRows(4).col(0).array() += 5.0;
  pair.faces.resize(4, 3);
  pair.faces.topRows(2) = single.faces;
  pair.faces.bottomRows(2) = single.faces + Eigen::MatrixXi::Constant(2, 3, 4);
  pair.rawCrossField.resize(4, 12);
  pair.rawCrossField.topRows(2) = single.rawCrossField;
  pair.rawCrossField.bottomRows(2) = single.rawCrossField;
  return pair;
}

} // namespace

TEST(SourceCoordinateEntries, NonFiniteComponentEntriesAreRefused) {
  const std::vector<double> badValues = {
      std::numeric_limits<double>::quiet_NaN(),
      std::numeric_limits<double>::infinity(),
      -std::numeric_limits<double>::infinity(),
  };
  const RawSurfaceCellInput square = square_input();
  const TwoSquares pair = two_square_input();
  const RemeshOptions options;

  for (const double bad : badValues) {
    SCOPED_TRACE(::testing::Message() << "value " << bad);

    // remesh_components_from_raw_cross_field: one component, then two components.
    Eigen::MatrixXd badVertex = square.vertices;
    badVertex(1, 2) = bad;
    expect_nonfinite_refusal(directional::pipeline::remesh_components_from_raw_cross_field(
        badVertex, square.faces, square.rawCrossField, options));

    Eigen::MatrixXd pairVertex = pair.vertices;
    pairVertex(5, 2) = bad;
    expect_nonfinite_refusal(directional::pipeline::remesh_components_from_raw_cross_field(
        pairVertex, pair.faces, pair.rawCrossField, options));

    Eigen::MatrixXd pairField = pair.rawCrossField;
    pairField(3, 5) = bad;
    expect_nonfinite_refusal(directional::pipeline::remesh_components_from_raw_cross_field(
        pair.vertices, pair.faces, pairField, options));

    // remesh_surface_cell_components_from_cross_field: vertex, raw field and direction values.
    directional::fields::CrossFieldResult crossField;
    crossField.rawField = square.rawCrossField;
    crossField.primaryDirections = Eigen::MatrixXd::Constant(2, 3, 1.0);
    crossField.secondaryDirections = Eigen::MatrixXd::Constant(2, 3, 0.5);
    expect_nonfinite_refusal(directional::pipeline::remesh_surface_cell_components_from_cross_field(
        badVertex, square.faces, crossField, options));

    directional::fields::CrossFieldResult badRaw = crossField;
    badRaw.rawField(1, 5) = bad;
    expect_nonfinite_refusal(directional::pipeline::remesh_surface_cell_components_from_cross_field(
        square.vertices, square.faces, badRaw, options));

    directional::fields::CrossFieldResult badPrimary = crossField;
    badPrimary.primaryDirections(0, 0) = bad;
    expect_nonfinite_refusal(directional::pipeline::remesh_surface_cell_components_from_cross_field(
        square.vertices, square.faces, badPrimary, options));

    // remesh_from_cross_field_result: a direction value is refused as well as the raw field.
    directional::fields::CrossFieldResult badSecondary = crossField;
    badSecondary.secondaryDirections(1, 2) = bad;
    expect_nonfinite_refusal(directional::pipeline::remesh_from_cross_field_result(
        square.vertices, square.faces, badSecondary, options));
  }
}
