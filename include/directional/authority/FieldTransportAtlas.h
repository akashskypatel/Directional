// This file is part of Directional, a library for directional field processing.
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#pragma once

#ifndef DIRECTIONAL_AUTHORITY_FIELD_TRANSPORT_ATLAS_H
#define DIRECTIONAL_AUTHORITY_FIELD_TRANSPORT_ATLAS_H

#include <array>
#include <bit>
#include <cmath>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <set>
#include <cstdlib>
#include <string>
#include <utility>
#include <variant>
#include <vector>

#include <Eigen/Core>

#include <directional/authority/AuthorityIds.h>
#include <directional/authority/GridAutomorphism.h>
#include <directional/authority/SourceSupport.h>
#include <directional/core/Export.h>

#ifdef USE_GMP_ENABLED
#include <directional/numerics/ENumberGMP.h>
#else
#include <directional/numerics/ExactNumber.h>
#endif

namespace directional {

class TriMesh;

namespace fields {
struct CrossFieldResult;
}

namespace geometry {
class SourceTopologyRegions;
}

namespace authority {

/** Gauge-invariant Z4 branch value in a canonical source-face frame. */
class FieldBranch {
public:
  constexpr FieldBranch() noexcept = default;

  [[nodiscard]] static constexpr FieldBranch from_integer(int value) noexcept {
    const int normalized = ((value % 4) + 4) % 4;
    return FieldBranch(static_cast<std::uint8_t>(normalized));
  }

  [[nodiscard]] constexpr std::uint8_t value() const noexcept { return value_; }

  [[nodiscard]] constexpr FieldBranch rotated(const int quarterTurns) const noexcept {
    return from_integer(static_cast<int>(value_) + quarterTurns);
  }

  auto operator<=>(const FieldBranch &) const = default;

private:
  explicit constexpr FieldBranch(const std::uint8_t value) noexcept
      : value_(value) {}

  std::uint8_t value_ = 0U;
};

enum class FieldTransportBarrierKind : std::uint8_t {
  SourceBoundary,
  HardFeature,
  NonTraversable,
};

enum class FieldCycleKind : std::uint8_t {
  LocalVertex,
  BoundaryLoop,
  HandleGenerator,
};

enum class CycleOrderingFailureReason : std::uint8_t {
  DuplicateFromFace,
  MissingSuccessorFromFace,
  SupportEdgeReused,
  DirectedAdjacencyFaceMismatch,
  OpenOrUnconsumedSupport,
};

enum class FieldQuadrangulabilityWitnessKind : std::uint8_t {
  ClosedShenSufficient,
  RelativeBoundary,
};

enum class IncompleteCycleBasisReason : std::uint8_t {
  LocalTangentBundleInitializationFailed = 0,
  CycleDimensionCountMismatch = 1,
  CycleCoefficientInvalid = 2,
  CycleTransportAdjacencyMissing = 3,
  CycleEdgeIncidentFaceMissing = 4,
  CycleOrderingFailed = 5,
  CycleKindPartitionMismatch = 6,
  BoundaryCycleCountMismatch = 7,
  HandleGeneratorCrossesSlit = 8,
};

struct FieldAtlasRegionCycleBasisDiagnostics {
  TopologyRegionId topologyRegion;
  bool localMeshAvailable = false;
  bool bundleInitialized = false;
  std::size_t vertexCount = 0U;
  std::size_t edgeCount = 0U;
  std::size_t faceCount = 0U;
  int eulerCharacteristic = 0;
  int boundaryLoopCount = 0;
  int genus = -1;
  std::size_t interiorLocalVertexCount = 0U;
  int expectedCycleCount = -1;
  std::size_t cycleRowCount = 0U;
  std::size_t cycleCurvatureCount = 0U;
  std::size_t innerAdjacencyCount = 0U;

  auto operator<=>(const FieldAtlasRegionCycleBasisDiagnostics &) const = default;
};

struct FieldCycleOrderingDiagnostics {
  std::size_t cycleRowIndex = 0U;
  FieldCycleKind cycleKind = FieldCycleKind::HandleGenerator;
  std::size_t supportEdgeCount = 0U;
  std::size_t uniqueFromFaceCount = 0U;
  std::optional<SourceFaceId> currentFace;
  std::optional<SourceEdgeTopologyKey> sourceEdge;
  CycleOrderingFailureReason reason =
      CycleOrderingFailureReason::OpenOrUnconsumedSupport;

  auto operator<=>(const FieldCycleOrderingDiagnostics &) const = default;
};

struct FieldBarrierComponentDiagnostics {
  std::size_t vertexCount = 0U;
  std::size_t edgeCount = 0U;
  int eulerCharacteristic = 0;
  bool tree = false;
  bool containsCycle = false;
  std::vector<SourceVertexId> tipVertices;
  std::vector<SourceVertexId> branchVertices;
  std::size_t regionBoundaryVertexCount = 0U;

  auto operator<=>(const FieldBarrierComponentDiagnostics &) const = default;
};

enum class FieldBarrierSingularityClass : std::uint8_t {
  Tip,
  InteriorArc,
  Branch,
};

struct FieldBarrierIncidentSingularityDiagnostics {
  SourceVertexId sourceVertex;
  int indexNumerator = 0;
  std::size_t barrierDegree = 0U;
  std::size_t transportStarComponentCount = 0U;
  FieldBarrierSingularityClass classification =
      FieldBarrierSingularityClass::InteriorArc;

  auto operator<=>(const FieldBarrierIncidentSingularityDiagnostics &) const =
      default;
};

/** Derived, non-authoritative diagnostics for one A1 transport domain. */
struct FieldTransportRegionDiagnostics {
  explicit FieldTransportRegionDiagnostics(TopologyRegionId regionId)
      : topologyRegion(regionId) {}

  TopologyRegionId topologyRegion;
  std::size_t hardFeatureEdgeCount = 0U;
  std::vector<SourceEdgeTopologyKey> barrierEdges;
  std::vector<FieldBarrierComponentDiagnostics> barrierComponents;
  std::size_t barrierVertexCount = 0U;
  std::size_t barrierEdgeCount = 0U;
  std::size_t barrierComponentCount = 0U;
  int barrierEulerCharacteristic = 0;
  std::size_t barrierRegionBoundaryVertexCount = 0U;
  std::size_t barrierIncidentSingularityCount = 0U;
  std::vector<FieldBarrierIncidentSingularityDiagnostics>
      barrierIncidentSingularities;
  int uncutEulerCharacteristic = 0;
  int uncutBoundaryLoopCount = 0;
  int cutEulerCharacteristic = 0;
  int cutBoundaryLoopCount = 0;
  int newSlitBoundaryLoopCount = 0;
  FieldQuadrangulabilityWitnessKind witnessKind =
      FieldQuadrangulabilityWitnessKind::ClosedShenSufficient;
  int requiredIndexSum = 0;
  int interiorIndexSum = 0;
  int boundaryIndexSum = 0;
  int absorbedCorrection = 0;
  std::size_t prescribedSingularityCount = 0U;
  std::size_t localVertexBoundSingularityCount = 0U;
  std::size_t slitBoundaryBoundSingularityCount = 0U;
  std::size_t separatingFeatureBoundaryBoundSingularityCount = 0U;
  std::size_t sourceBoundaryBoundSingularityCount = 0U;
  std::size_t unboundSingularityCount = 0U;

  auto operator<=>(const FieldTransportRegionDiagnostics &) const = default;
};

enum class FieldAtlasBuildErrorCode : std::uint8_t {
  InvalidInput,
  CanonicalBindingMismatch,
  MissingAdjacency,
  DuplicateAdjacency,
  NonReciprocalAdjacency,
  IncompleteCycleBasis,
  NonIntegralCycleLift,
  CycleTransportMismatch,
  SingularityMismatch,
  InvalidBranchTopology,
  AmbiguousBranchTopology,
  InvalidSingularityPortAttachment,
  GaussBonnetPoincareHopfMismatch,
  UnestablishedAdmissibility,
  InvalidBranchBoundaryBasis,
  InvalidBranchBoundaryDerivative,
  InvalidBranchBoundaryEdge,
  InvalidBranchBoundaryFlow,
  InvalidSingularityMetadata,
  InvalidSingularityIncidentFan,
  InvalidSingularityFrameRow,
  InvalidSingularityFrameOwnership,
  InvalidSingularityOppositeEdge,
  InvalidSingularityBranchIndex,
  InvalidSingularityOutgoingCarrier,
  EmptySingularityIncidence,
  InvalidSingularityRadialEdge,
  MissingSingularityBranchTransport,
  InvalidSingularityDirectedTransport,
  SingularityPortClassCountMismatch,
  DuplicateSingularityClassRepresentative,
  DuplicateSingularityPortRepresentative,
  BranchDirectionNotBarycentric,
  CutTransportDomainIdentityMismatch,
};

struct FieldAtlasBuildError {
  FieldAtlasBuildErrorCode code = FieldAtlasBuildErrorCode::InvalidInput;
  std::optional<SourceEdgeTopologyKey> sourceEdge;
  std::optional<SourceFaceId> sourceFace;
  std::optional<SourceVertexId> sourceVertex;
  std::optional<TopologyRegionId> topologyRegion;
  std::optional<FieldBranch> branch;
  std::optional<IncompleteCycleBasisReason> incompleteCycleBasisReason;
  std::optional<FieldCycleOrderingDiagnostics> cycleOrderingDiagnostics;
  std::vector<FieldAtlasRegionCycleBasisDiagnostics> regionCycleBasisDiagnostics;
  std::vector<FieldTransportRegionDiagnostics> regionTransportDiagnostics;
  std::string site;

  auto operator<=>(const FieldAtlasBuildError &) const = default;
};

struct FieldTransportAdjacency {
  FieldTransportAdjacencyId id;
  SourceEdgeTopologyKey sourceEdge;
  SourceFaceId firstFace;
  SourceFaceId secondFace;
  SourceFaceTopologyKey firstFaceTopology;
  SourceFaceTopologyKey secondFaceTopology;
  TopologyRegionId topologyRegion;
  SourceComponentId sourceComponent;
  QuarterTurn forward;
  QuarterTurn reverse;
  int forwardLift = 0;
  double effort = 0.0;

  auto operator<=>(const FieldTransportAdjacency &) const = default;
};

struct FieldNonTraversableEdge {
  SourceEdgeTopologyKey sourceEdge;
  FieldTransportBarrierKind kind = FieldTransportBarrierKind::NonTraversable;
  std::optional<SourceFaceId> firstFace;
  std::optional<SourceFaceId> secondFace;

  auto operator<=>(const FieldNonTraversableEdge &) const = default;
};

/** Validated transition value retained independently of edge traversability. */
struct FieldTransportTransitionValue {
  SourceEdgeTopologyKey sourceEdge;
  SourceFaceId firstFace;
  SourceFaceId secondFace;
  SourceFaceTopologyKey firstFaceTopology;
  SourceFaceTopologyKey secondFaceTopology;
  QuarterTurn forward;
  QuarterTurn reverse;
  int forwardLift = 0;
  double effort = 0.0;

  auto operator<=>(const FieldTransportTransitionValue &) const = default;
};

struct FieldTransportStep {
  FieldTransportAdjacencyId adjacency;
  SourceEdgeTopologyKey sourceEdge;
  SourceFaceId fromFace;
  SourceFaceId toFace;
  QuarterTurn transport;
  int signedLift = 0;

  auto operator<=>(const FieldTransportStep &) const = default;
};

struct FieldCycleWitness {
  FieldCycleId id;
  FieldCycleKind kind = FieldCycleKind::LocalVertex;
  TopologyRegionId topologyRegion;
  SourceComponentId sourceComponent;
  std::optional<SourceVertexId> localVertex;
  std::vector<FieldTransportStep> steps;
  QuarterTurn composedTransport;
  int turningLift = 0;

  auto operator<=>(const FieldCycleWitness &) const = default;
};

struct FieldSourceBoundaryCycleFact {
  SourceBoundaryCycleId id;
  SourceComponentId sourceComponent;
  std::vector<SourceVertexId> canonicalVertices;
  std::vector<SourceEdgeTopologyKey> sourceEdges;
  int indexNumerator = 0;

  auto operator<=>(const FieldSourceBoundaryCycleFact &) const = default;
};

struct FieldSourceBoundaryCycleAssociation {
  SourceBoundaryCycleId sourceBoundaryCycle;
  TopologyRegionId topologyRegion;
  FieldCycleId regionalCycle;
  std::vector<SourceEdgeTopologyKey> sourceBoundaryEdges;

  auto operator<=>(const FieldSourceBoundaryCycleAssociation &) const = default;
};

struct FieldSingularityFact {
  enum class PortPolicy : std::uint8_t {
    Emit,
    BarrierAbsorbed,
  };

  FieldSingularityId id;
  SourceVertexId sourceVertex;
  SourceComponentId sourceComponent;
  int indexNumerator = 0;
  std::optional<TopologyRegionId> topologyRegion;
  std::optional<FieldCycleId> localCycle;
  PortPolicy portPolicy = PortPolicy::Emit;

  auto operator<=>(const FieldSingularityFact &) const = default;
};

struct FieldComponentTopology {
  TopologyRegionId topologyRegion;
  SourceComponentId sourceComponent;
  int eulerCharacteristic = 0;
  int boundaryLoopCount = 0;
  int genus = 0;
  std::size_t vertexCount = 0U;
  std::size_t edgeCount = 0U;
  std::size_t faceCount = 0U;
  std::size_t localCycleCount = 0U;
  std::size_t handleGeneratorCount = 0U;

  auto operator<=>(const FieldComponentTopology &) const = default;
};

struct FieldQuadrangulabilityWitness {
  TopologyRegionId topologyRegion;
  SourceComponentId sourceComponent;
  FieldQuadrangulabilityWitnessKind kind =
      FieldQuadrangulabilityWitnessKind::ClosedShenSufficient;
  std::vector<int> fullSignature;
  std::vector<FieldCycleId> exactCycleLifts;
  std::vector<FieldCycleId> boundaryCycles;
  int numeratorGcd = 0;
  int indexSum = 0;
  int requiredIndexSum = 0;
  std::uint64_t holonomySignatureDigest = 0U;
  std::vector<int> singularityNumerators;

  auto operator<=>(const FieldQuadrangulabilityWitness &) const = default;
};

class FieldQuadrangulabilityCertificate {
public:
  [[nodiscard]] const std::vector<FieldQuadrangulabilityWitness> &
  witnesses() const noexcept {
    return witnesses_;
  }

  [[nodiscard]] bool established() const noexcept { return established_; }

  [[nodiscard]] std::uint64_t source_digest() const noexcept {
    return sourceDigest_;
  }

  [[nodiscard]] std::uint64_t atlas_digest() const noexcept {
    return atlasDigest_;
  }

  auto operator<=>(const FieldQuadrangulabilityCertificate &) const = default;

private:
  friend class FieldTransportAtlas;

  explicit FieldQuadrangulabilityCertificate(
      std::vector<FieldQuadrangulabilityWitness> witnesses,
      bool established, std::uint64_t sourceDigest,
      std::uint64_t atlasDigest)
      : witnesses_(std::move(witnesses)), established_(established),
        sourceDigest_(sourceDigest), atlasDigest_(atlasDigest) {}

  std::vector<FieldQuadrangulabilityWitness> witnesses_;
  bool established_ = false;
  std::uint64_t sourceDigest_ = 0U;
  std::uint64_t atlasDigest_ = 0U;
};

struct FieldDirectedTransport {
  FieldTransportAdjacencyId adjacency;
  QuarterTurn transport;
  int signedLift = 0;
  double effort = 0.0;

  auto operator<=>(const FieldDirectedTransport &) const = default;
};

/** Directed transition value with no traversal-adjacency authority. */
struct FieldDirectedTransitionValue {
  QuarterTurn transport;
  int signedLift = 0;
  double effort = 0.0;

  auto operator<=>(const FieldDirectedTransitionValue &) const = default;
};

enum class FieldBoundaryFlow : std::uint8_t {
  Inflow,
  Outflow,
  Tangent,
};

/** Exact rational used by A1/A2a field-continuation topology decisions. */
class FieldExactRational {
public:
  FieldExactRational() : value_(EInt(0)) {}

  [[nodiscard]] static std::optional<FieldExactRational>
  from_double_exact(const double value) {
    if (!std::isfinite(value)) return std::nullopt;
    const std::uint64_t bits = std::bit_cast<std::uint64_t>(value);
    const bool negative = (bits >> 63U) != 0U;
    const std::uint64_t exponentBits = (bits >> 52U) & 0x7ffU;
    const std::uint64_t fractionBits = bits & ((std::uint64_t{1} << 52U) - 1U);
    if (exponentBits == 0U && fractionBits == 0U) {
      return FieldExactRational(ENumber(EInt(0)));
    }

    const std::uint64_t mantissa =
        exponentBits == 0U ? fractionBits
                           : ((std::uint64_t{1} << 52U) | fractionBits);
    const int exponent = exponentBits == 0U
                             ? -1074
                             : static_cast<int>(exponentBits) - 1023 - 52;
    EInt numerator(static_cast<long long>(mantissa));
    EInt denominator(1);
    if (exponent > 0) {
      numerator = numerator * power_of_two(exponent);
    } else if (exponent < 0) {
      denominator = power_of_two(-exponent);
    }
    if (negative) numerator = -numerator;
    return FieldExactRational(ENumber(numerator, denominator, true));
  }

  [[nodiscard]] static FieldExactRational from_integer(const std::int64_t value) {
    return FieldExactRational(ENumber(EInt(static_cast<long long>(value))));
  }

  [[nodiscard]] static std::optional<FieldExactRational>
  from_ratio(const std::int64_t numerator, const std::int64_t denominator) {
    if (denominator == 0) return std::nullopt;
    const auto n = from_integer(numerator);
    const auto d = from_integer(denominator);
    return FieldExactRational(n.value_ / d.value_);
  }

  /** Construct directly from arbitrary-precision exact integer authority. */
  [[nodiscard]] static std::optional<FieldExactRational>
  from_exact_fraction(const EInt &numerator, const EInt &denominator) {
    if (denominator == EInt(0)) return std::nullopt;
    return FieldExactRational(ENumber(numerator, denominator, true));
  }

  [[nodiscard]] EInt exact_numerator() const { return enumber_num(value_); }
  [[nodiscard]] EInt exact_denominator() const { return enumber_den(value_); }

  [[nodiscard]] bool is_zero() const { return value_ == ENumber(EInt(0)); }
  /**
   * Truncates toward zero under GMP (mpq_get_d); maxDigits only affects the
   * non-GMP fallback. Published binary64 values use nearest_binary64().
   */
  [[nodiscard]] long double to_double(const int maxDigits = 18) const {
    return value_.to_double(maxDigits);
  }
  /**
   * @brief Nearest binary64 value to this rational, ties to even.
   *
   * to_double truncates, so it is not the nearest binary64 value. This rounds
   * the exact quotient once: the quotient is scaled to at least 56 bits, its
   * top 53 bits are kept (or the bits at weight 2^-1074 and above in the
   * subnormal range) and the rounding decision uses the exact remainder. A
   * magnitude beyond the binary64 range returns an infinity.
   */
  [[nodiscard]] double nearest_binary64() const {
    const EInt numerator = exact_numerator();
    if (numerator == EInt(0)) return 0.0;
    const bool negative = numerator < EInt(0);
    const EInt magnitude = negative ? -numerator : numerator;
    const EInt denominator = exact_denominator();
    // magnitude / denominator lies in (2^(d-1), 2^(d+1)) for this bit-length
    // difference d, so this scale gives a quotient of at least 56 bits.
    const int bitDifference = static_cast<int>(magnitude.magnitude_bits()) -
                              static_cast<int>(denominator.magnitude_bits());
    const int scale = 56 - bitDifference > 1076 ? 56 - bitDifference : 1076;
    const EInt scaled = magnitude * power_of_two(scale);
    const EInt quotient = scaled / denominator;
    const EInt remainder = scaled - quotient * denominator;
    // The binary exponent of the value is the quotient's bit length minus one,
    // less the scale. Normal values keep 53 bits; subnormal values keep the
    // bits at weight 2^-1074 and above, so the scale is at least 1076.
    const int quotientBits = static_cast<int>(quotient.magnitude_bits());
    const int exponent = quotientBits - 1 - scale;
    const int drop = exponent >= -1022 ? quotientBits - 53 : scale - 1074;
    const EInt unit = power_of_two(drop);
    EInt kept = quotient / unit;
    const EInt low = quotient - kept * unit;
    const EInt half = power_of_two(drop - 1);
    const bool roundUp =
        low > half || (low == half && (remainder != EInt(0) || kept % EInt(2) != EInt(0)));
    if (roundUp) kept = kept + EInt(1);
    // kept has at most 54 bits, so both the conversion and the scaling are exact.
    const double result =
        std::ldexp(static_cast<double>(kept.convert()), drop - scale);
    return negative ? -result : result;
  }
  [[nodiscard]] std::string numerator_string() const {
    return enumber_num(value_).to_string();
  }
  [[nodiscard]] std::string denominator_string() const {
    return enumber_den(value_).to_string();
  }

  /**
   * @brief Deterministic bit-width of the widest of numerator and denominator.
   *
   * Exact continuation recomputes every parameter from the published direction,
   * so a value's width grows with the number of steps a trace has taken. This
   * measure lets a consumer bound the cost of exact arithmetic deterministically
   * instead of discovering the cost as an unbounded run time. It is a size, not
   * a numeric value: it never participates in a topological decision and it is
   * never compared against another rational.
   */
  [[nodiscard]] std::size_t magnitude_bits() const noexcept {
    const std::size_t numeratorBits = enumber_num(value_).magnitude_bits();
    const std::size_t denominatorBits = enumber_den(value_).magnitude_bits();
    return numeratorBits > denominatorBits ? numeratorBits : denominatorBits;
  }

  /** Exact rational square root when reduced numerator and denominator are squares. */
  [[nodiscard]] std::optional<FieldExactRational> rational_square_root() const {
    if (value_ < ENumber(EInt(0))) return std::nullopt;
    const EInt numerator = enumber_num(value_);
    const EInt denominator = enumber_den(value_);
    const EInt numeratorRoot = integer_sqrt_floor(numerator);
    const EInt denominatorRoot = integer_sqrt_floor(denominator);
    if (numeratorRoot * numeratorRoot != numerator ||
        denominatorRoot * denominatorRoot != denominator) {
      return std::nullopt;
    }
    return FieldExactRational(ENumber(numeratorRoot, denominatorRoot, true));
  }

  /** Certified dyadic enclosure of the non-negative square root. */
  [[nodiscard]] std::optional<std::pair<FieldExactRational, FieldExactRational>>
  sqrt_bounds(const std::size_t fractionalBits) const {
    if (value_ < ENumber(EInt(0))) return std::nullopt;
    if (value_ == ENumber(EInt(0))) {
      const FieldExactRational zero = from_integer(0);
      return std::pair<FieldExactRational, FieldExactRational>{zero, zero};
    }
    if (fractionalBits >
        static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      return std::nullopt;
    }
    const EInt numerator = enumber_num(value_);
    const EInt denominator = enumber_den(value_);
    const EInt scale = power_of_two(static_cast<int>(fractionalBits));
    const EInt scaledNumerator = numerator * scale * scale;
    const EInt quotient = scaledNumerator / denominator;
    const EInt root = integer_sqrt_floor(quotient);
    const FieldExactRational lower(ENumber(root, scale, true));
    if (lower * lower == *this) {
      return std::pair<FieldExactRational, FieldExactRational>{lower, lower};
    }
    const FieldExactRational upper(ENumber(root + EInt(1), scale, true));
    return std::pair<FieldExactRational, FieldExactRational>{lower, upper};
  }

  friend FieldExactRational operator+(const FieldExactRational &a,
                                      const FieldExactRational &b) {
    return FieldExactRational(a.value_ + b.value_);
  }
  friend FieldExactRational operator-(const FieldExactRational &a,
                                      const FieldExactRational &b) {
    return FieldExactRational(a.value_ - b.value_);
  }
  friend FieldExactRational operator-(const FieldExactRational &value) {
    return FieldExactRational(-value.value_);
  }
  friend FieldExactRational operator*(const FieldExactRational &a,
                                      const FieldExactRational &b) {
    return FieldExactRational(a.value_ * b.value_);
  }
  friend FieldExactRational operator/(const FieldExactRational &a,
                                      const FieldExactRational &b) {
    return FieldExactRational(a.value_ / b.value_);
  }
  friend bool operator==(const FieldExactRational &a,
                         const FieldExactRational &b) {
    return a.value_ == b.value_;
  }
  friend std::strong_ordering operator<=>(const FieldExactRational &a,
                                           const FieldExactRational &b) {
    if (a.value_ < b.value_) return std::strong_ordering::less;
    if (a.value_ > b.value_) return std::strong_ordering::greater;
    return std::strong_ordering::equal;
  }

private:
  // Every caller passes a canonical value: an ENumber built with simplification
  // or the result of rational arithmetic, which is canonical already.
  explicit FieldExactRational(const ENumber &value) : value_(value) {}

  [[nodiscard]] static EInt power_of_two(int exponent) {
    EInt result(1);
    EInt base(2);
    while (exponent > 0) {
      if ((exponent & 1) != 0) result = result * base;
      exponent >>= 1;
      if (exponent != 0) base = base * base;
    }
    return result;
  }

  [[nodiscard]] static EInt integer_sqrt_floor(const EInt &value) {
    if (value <= EInt(0)) return EInt(0);
    const std::size_t bits = value.magnitude_bits();
    const std::size_t exponent = (bits + 1U) / 2U;
    if (exponent > static_cast<std::size_t>(std::numeric_limits<int>::max())) {
      throw std::overflow_error("exact integer square-root exponent overflow");
    }
    EInt estimate = power_of_two(static_cast<int>(exponent));
    const EInt two(2);
    while (true) {
      const EInt next = (estimate + value / estimate) / two;
      if (next >= estimate) return estimate;
      estimate = next;
    }
  }

  ENumber value_;
};

struct ExactUnitParameter {
  FieldExactRational value;

  [[nodiscard]] bool in_unit_interval() const {
    return value >= FieldExactRational::from_integer(0) &&
           value <= FieldExactRational::from_integer(1);
  }

  auto operator<=>(const ExactUnitParameter &) const = default;
};

struct FieldBoundaryPoint {
  SourceEdgeTopologyKey edge;
  ExactUnitParameter parameter;

  [[nodiscard]] std::optional<SourceSupport> source_support() const {
    if (!parameter.in_unit_interval()) return std::nullopt;
    if (parameter.value == FieldExactRational::from_integer(0)) {
      return SourceSupport{SourceVertexSupport{edge.first()}};
    }
    if (parameter.value == FieldExactRational::from_integer(1)) {
      return SourceSupport{SourceVertexSupport{edge.second()}};
    }
    return SourceSupport{SourceEdgeSupport{edge}};
  }

  auto operator<=>(const FieldBoundaryPoint &) const = default;
};

struct FieldBranchDirection {
  std::array<FieldExactRational, 3> barycentric{};

  [[nodiscard]] bool is_barycentric() const {
    const FieldExactRational zero = FieldExactRational::from_integer(0);
    return barycentric[0] + barycentric[1] + barycentric[2] == zero &&
           !(barycentric[0] == zero && barycentric[1] == zero &&
             barycentric[2] == zero);
  }

  [[nodiscard]] const FieldExactRational &operator[](const std::size_t index) const {
    return barycentric[index];
  }

  auto operator<=>(const FieldBranchDirection &) const = default;
};

/** Half-open canonical source-face boundary carrier [startVertex,endVertex). */
struct FieldBranchBoundaryInterval {
  SourceVertexId startVertex;
  SourceVertexId endVertex;
  SourceEdgeTopologyKey sourceEdge;
  FieldBoundaryFlow flow = FieldBoundaryFlow::Tangent;

  auto operator<=>(const FieldBranchBoundaryInterval &) const = default;
};

// Scratch trial switch (not product): publish launch points for the interior
// field directions of absorbed corner sectors with three or more quarter turns.
inline bool trial_inward_launch_enabled() {
  const char *value = std::getenv("CLAUDE_TRIAL_INWARD_LAUNCH");
  return value != nullptr && value[0] == '1' && value[1] == '\0';
}

// Scratch trial (not product): the atlas label s of a face is the raw direction
// (gauge + s) mod 4, where the raw frame is {primary, secondary, -primary,
// -secondary} = the reader's face-axis frame (0=+X, 1=+Y, 2=-X, 3=-Y).
struct TrialFaceRawGauge {
  SourceFaceTopologyKey face;
  int rawGauge;
};

inline std::vector<TrialFaceRawGauge> &trial_face_raw_gauges() {
  static std::vector<TrialFaceRawGauge> gauges;
  return gauges;
}

struct FieldBranchBoundaryPairing {
  FieldBranch branch;
  FieldBranchDirection direction;
  std::vector<FieldBranchBoundaryInterval> intervals;
  std::vector<SourceEdgeTopologyKey> incomingCarriers;
  std::vector<SourceEdgeTopologyKey> outgoingCarriers;

  auto operator<=>(const FieldBranchBoundaryPairing &) const = default;
};

struct FieldFaceBranchFrame {
  SourceFaceTopologyKey sourceFace;
  TopologyRegionId topologyRegion;
  SourceComponentId sourceComponent;
  std::vector<FieldBranchBoundaryPairing> branches;

  auto operator<=>(const FieldFaceBranchFrame &) const = default;
};

struct FieldBranchTransportAdjacency {
  SourceEdgeTopologyKey sourceEdge;
  SourceFaceTopologyKey firstFace;
  SourceFaceTopologyKey secondFace;
  QuarterTurn forward;
  QuarterTurn reverse;
  int forwardLift = 0;
  double effort = 0.0;

  auto operator<=>(const FieldBranchTransportAdjacency &) const = default;
};

struct FieldDirectedBranchTransport {
  QuarterTurn transport;
  int signedLift = 0;
  double effort = 0.0;

  auto operator<=>(const FieldDirectedBranchTransport &) const = default;
};

/**
 * One separatrix leaving a singular vertex. For a face-supported port the
 * branch points into the start face's wedge and firstOutgoingCarrier is the
 * start face's edge opposite the vertex. For an edge-supported port the
 * separatrix lies on a radial edge: both incident faces push the branch across
 * that edge towards each other and its slide along the edge leaves the vertex.
 * firstOutgoingCarrier is then that radial edge, so it contains sourceVertex,
 * and startFace is the incident face whose next-vertex ray it is.
 */
struct FieldSingularityPortAttachment {
  FieldSingularityId singularity;
  SourceVertexId sourceVertex;
  int localSlot = 0;
  SourceFaceTopologyKey startFace;
  FieldBranch branch;
  SourceEdgeTopologyKey firstOutgoingCarrier;
  TopologyRegionId topologyRegion;
  SourceComponentId sourceComponent;

  auto operator<=>(const FieldSingularityPortAttachment &) const = default;
};

/**
 * One field ray leaving a singular vertex into an incident face's wedge, and
 * the slot of its separatrix class's port. Rays of neighbouring faces whose
 * branches transport into each other across a radial edge form one class; the
 * class's port is its first ray in face-topology order. alongRadialEdge is the
 * radial edge the ray lies on, when it lies on one. An edge-supported port has
 * no face ray.
 */
struct FieldSingularityRay {
  FieldSingularityId singularity;
  SourceVertexId sourceVertex;
  SourceFaceTopologyKey startFace;
  FieldBranch branch;
  int portSlot = 0;
  std::optional<SourceEdgeTopologyKey> alongRadialEdge;

  auto operator<=>(const FieldSingularityRay &) const = default;
};

[[nodiscard]] DIRECTIONAL_API bool direction_in_vertex_sector(
    const TriMesh &sourceMesh, SourceFaceId sourceFace, SourceVertexId vertex,
    const FieldBranchDirection &direction);

[[nodiscard]] DIRECTIONAL_API bool direction_in_closed_vertex_wedge(
    const TriMesh &sourceMesh, SourceFaceId sourceFace, SourceVertexId vertex,
    const FieldBranchDirection &direction);

/** Immutable canonical local branch topology nested inside the A1 atlas. */
class FieldBranchTopology {
public:
  [[nodiscard]] const std::vector<FieldFaceBranchFrame> &frames() const noexcept {
    return frames_;
  }

  [[nodiscard]] const std::vector<FieldBranchTransportAdjacency> &
  transports() const noexcept {
    return transports_;
  }

  [[nodiscard]] const std::vector<FieldSingularityPortAttachment> &
  singularity_port_attachments() const noexcept {
    return singularityPortAttachments_;
  }

  /** Every face ray of every port class, in ray order. semantic_digest() does
   * not cover them: they derive from the frames and transports it covers. */
  [[nodiscard]] const std::vector<FieldSingularityRay> &
  singularity_rays() const noexcept {
    return singularityRays_;
  }

  [[nodiscard]] std::uint64_t semantic_digest() const noexcept {
    return semanticDigest_;
  }

  [[nodiscard]] DIRECTIONAL_API const FieldFaceBranchFrame *
  find_frame(const SourceFaceTopologyKey &sourceFace) const noexcept;

  [[nodiscard]] DIRECTIONAL_API std::optional<FieldDirectedBranchTransport>
  transport(const SourceEdgeTopologyKey &sourceEdge,
            const SourceFaceTopologyKey &fromFace,
            const SourceFaceTopologyKey &toFace) const noexcept;

  auto operator<=>(const FieldBranchTopology &) const = default;

private:
  friend class FieldTransportAtlas;

  explicit FieldBranchTopology(
      std::vector<FieldFaceBranchFrame> frames,
      std::vector<FieldBranchTransportAdjacency> transports,
      std::vector<FieldSingularityPortAttachment> singularityPortAttachments,
      std::vector<FieldSingularityRay> singularityRays,
      std::uint64_t semanticDigest)
      : frames_(std::move(frames)), transports_(std::move(transports)),
        singularityPortAttachments_(std::move(singularityPortAttachments)),
        singularityRays_(std::move(singularityRays)),
        semanticDigest_(semanticDigest) {}

  std::vector<FieldFaceBranchFrame> frames_;
  std::vector<FieldBranchTransportAdjacency> transports_;
  std::vector<FieldSingularityPortAttachment> singularityPortAttachments_;
  std::vector<FieldSingularityRay> singularityRays_;
  std::uint64_t semanticDigest_ = 0U;
};

class FieldTransportAtlasBuildResult;

/**
 * Immutable A1 authority for cross-field transport and conservative
 * field-quadrangulability.  Construction validates source authority; input
 * TriMesh edge tables must come from a checked set_mesh call (which verifies
 * optional injected tables against face-derived DCEL topology). Callers
 * receive no mutable access to atlas adjacency, cycle, singularity, or
 * certificate storage.
 */
class FieldTransportAtlas {
public:
  [[nodiscard]] static DIRECTIONAL_API FieldTransportAtlasBuildResult make(
      const TriMesh &sourceMesh,
      const geometry::SourceTopologyRegions &sourceAuthority,
      const std::set<SourceEdgeTopologyKey> &hardFeatureEdges,
      const fields::CrossFieldResult &crossField);

  [[nodiscard]] const std::vector<FieldTransportAdjacency> &
  adjacencies() const noexcept {
    return adjacencies_;
  }
  [[nodiscard]] const std::vector<FieldNonTraversableEdge> &
  nontraversable_edges() const noexcept {
    return nontraversableEdges_;
  }
  [[nodiscard]] const std::vector<FieldCycleWitness> &cycles() const noexcept {
    return cycles_;
  }
  [[nodiscard]] const std::vector<FieldSingularityFact> &
  singularities() const noexcept {
    return singularities_;
  }
  [[nodiscard]] const std::vector<FieldSourceBoundaryCycleFact> &
  source_boundary_cycles() const noexcept {
    return sourceBoundaryCycles_;
  }
  [[nodiscard]] const std::vector<FieldSourceBoundaryCycleAssociation> &
  source_boundary_cycle_associations() const noexcept {
    return sourceBoundaryCycleAssociations_;
  }
  [[nodiscard]] const std::vector<FieldComponentTopology> &
  component_topology() const noexcept {
    return componentTopology_;
  }
  [[nodiscard]] const FieldQuadrangulabilityCertificate &
  quadrangulability() const noexcept {
    return quadrangulability_;
  }
  [[nodiscard]] const FieldBranchTopology &branch_topology() const noexcept {
    return branchTopology_;
  }
  [[nodiscard]] const std::vector<FieldTransportRegionDiagnostics> &
  region_transport_diagnostics() const noexcept {
    return regionTransportDiagnostics_;
  }

  [[nodiscard]] DIRECTIONAL_API const FieldTransportAdjacency *
  find_adjacency(const SourceEdgeTopologyKey &sourceEdge) const noexcept;

  [[nodiscard]] DIRECTIONAL_API std::optional<FieldDirectedTransport>
  transport(const SourceEdgeTopologyKey &sourceEdge, SourceFaceId fromFace,
            SourceFaceId toFace) const noexcept;

  [[nodiscard]] DIRECTIONAL_API std::optional<FieldDirectedTransitionValue>
  transition_value(const SourceEdgeTopologyKey &sourceEdge,
                   SourceFaceId fromFace, SourceFaceId toFace) const noexcept;

  [[nodiscard]] DIRECTIONAL_API bool matches_source_faces(
      const Eigen::MatrixXi &sourceFaces,
      const geometry::SourceTopologyRegions &sourceAuthority,
      std::size_t sourceVertexCount) const noexcept;

  auto operator<=>(const FieldTransportAtlas &) const = default;

private:
  friend class FieldTransportAtlasBuildResult;

  FieldTransportAtlas(
      std::size_t sourceVertexCount,
      std::vector<SourceFaceTopologyKey> rowTopology,
      std::vector<TopologyRegionId> rowRegions,
      std::vector<SourceComponentId> rowComponents,
      std::vector<FieldTransportTransitionValue> transitionValues,
      std::vector<FieldTransportAdjacency> adjacencies,
      std::vector<FieldNonTraversableEdge> nontraversableEdges,
      std::vector<FieldCycleWitness> cycles,
      std::vector<FieldSingularityFact> singularities,
      std::vector<FieldSourceBoundaryCycleFact> sourceBoundaryCycles,
      std::vector<FieldSourceBoundaryCycleAssociation>
          sourceBoundaryCycleAssociations,
      std::vector<FieldComponentTopology> componentTopology,
      std::vector<FieldTransportRegionDiagnostics> regionTransportDiagnostics,
      FieldBranchTopology branchTopology,
      FieldQuadrangulabilityCertificate quadrangulability)
      : sourceVertexCount_(sourceVertexCount),
        rowTopology_(std::move(rowTopology)),
        rowRegions_(std::move(rowRegions)),
        rowComponents_(std::move(rowComponents)),
        transitionValues_(std::move(transitionValues)),
        adjacencies_(std::move(adjacencies)),
        nontraversableEdges_(std::move(nontraversableEdges)),
        cycles_(std::move(cycles)), singularities_(std::move(singularities)),
        sourceBoundaryCycles_(std::move(sourceBoundaryCycles)),
        sourceBoundaryCycleAssociations_(
            std::move(sourceBoundaryCycleAssociations)),
        componentTopology_(std::move(componentTopology)),
        regionTransportDiagnostics_(std::move(regionTransportDiagnostics)),
        branchTopology_(std::move(branchTopology)),
        quadrangulability_(std::move(quadrangulability)) {}

  std::size_t sourceVertexCount_ = 0U;
  std::vector<SourceFaceTopologyKey> rowTopology_;
  std::vector<TopologyRegionId> rowRegions_;
  std::vector<SourceComponentId> rowComponents_;
  std::vector<FieldTransportTransitionValue> transitionValues_;
  std::vector<FieldTransportAdjacency> adjacencies_;
  std::vector<FieldNonTraversableEdge> nontraversableEdges_;
  std::vector<FieldCycleWitness> cycles_;
  std::vector<FieldSingularityFact> singularities_;
  std::vector<FieldSourceBoundaryCycleFact> sourceBoundaryCycles_;
  std::vector<FieldSourceBoundaryCycleAssociation>
      sourceBoundaryCycleAssociations_;
  std::vector<FieldComponentTopology> componentTopology_;
  std::vector<FieldTransportRegionDiagnostics> regionTransportDiagnostics_;
  FieldBranchTopology branchTopology_;
  FieldQuadrangulabilityCertificate quadrangulability_;
};

class FieldTransportAtlasBuildResult {
public:
  explicit FieldTransportAtlasBuildResult(FieldTransportAtlas atlas)
      : state_(std::move(atlas)) {}
  explicit FieldTransportAtlasBuildResult(FieldAtlasBuildError error)
      : state_(std::move(error)) {}

  [[nodiscard]] bool has_value() const noexcept {
    return std::holds_alternative<FieldTransportAtlas>(state_);
  }
  [[nodiscard]] explicit operator bool() const noexcept { return has_value(); }
  [[nodiscard]] const FieldTransportAtlas &value() const {
    return std::get<FieldTransportAtlas>(state_);
  }
  [[nodiscard]] FieldTransportAtlas &value() {
    return std::get<FieldTransportAtlas>(state_);
  }
  [[nodiscard]] const FieldAtlasBuildError &error() const {
    return std::get<FieldAtlasBuildError>(state_);
  }

private:
  std::variant<FieldTransportAtlas, FieldAtlasBuildError> state_;
};

[[nodiscard]] DIRECTIONAL_API const char *
field_atlas_build_error_code_name(FieldAtlasBuildErrorCode code) noexcept;

[[nodiscard]] DIRECTIONAL_API const char *
incomplete_cycle_basis_reason_name(IncompleteCycleBasisReason reason) noexcept;

[[nodiscard]] DIRECTIONAL_API const char *
field_cycle_kind_name(FieldCycleKind kind) noexcept;

[[nodiscard]] DIRECTIONAL_API const char *
cycle_ordering_failure_reason_name(CycleOrderingFailureReason reason) noexcept;

[[nodiscard]] DIRECTIONAL_API std::uint64_t
field_transport_atlas_hash(const FieldTransportAtlas &atlas) noexcept;

/**
 * @brief Deterministic magnitude policy for exact continuation values.
 *
 * Exact continuation recomputes each parameter from the published direction, so
 * a value's width grows with the number of steps a trace has taken. Measured on
 * the prescribed sphere from the committed fixture, every trace that terminates
 * at a singularity stays under 1500 bits; a circulating trace passes that within
 * a few laps and keeps growing linearly. The bound is set well above the
 * terminating maximum so it never binds on legitimate work, and well below the
 * width at which exact arithmetic stops being affordable.
 *
 * Exceeding it is a typed refusal, never a fallback to inexact arithmetic, so no
 * topological outcome is ever decided by a magnitude. The policy applies to the
 * entry of each continuation step and to the exact exit that step publishes
 * (BranchContinuationExactMagnitudeExceeded), so a wider exit is refused before
 * it becomes a product point. It also applies to the exact parameter of each
 * accepted-boundary trace point (BoundaryParameterMagnitudeExceeded).
 */
inline constexpr std::size_t kFieldExactContinuationMagnitudeBits = 4096U;

} // namespace authority
} // namespace directional

#endif // DIRECTIONAL_AUTHORITY_FIELD_TRANSPORT_ATLAS_H
