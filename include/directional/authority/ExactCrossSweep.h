#pragma once

#include <directional/authority/AuthorityIds.h>
#include <directional/authority/ExactTangentRays.h>

#include <cstddef>
#include <cstdint>
#include <optional>
#include <utility>
#include <variant>
#include <vector>

namespace directional {
class TriMesh;
}

namespace directional::authority {

/**
 * Hard rail of the mesh-only producer, in the strict route's representation
 * (SurfaceCellRail::sourceEdges). Its tangent on each incident face is the exact
 * direction of the rail edge, so a face incident to a rail edge is fixed to that
 * edge's cross.
 */
struct ExactHardRail {
  HardRailId id;
  std::vector<SourceEdgeTopologyKey> sourceEdges;
};

/**
 * Constraints of the mesh-only producer. The strict route has no pin input and
 * no soft-feature term yet, so both lists are refused when non-empty rather than
 * ignored.
 */
struct ExactCrossSweepConstraints {
  std::vector<ExactHardRail> hardRails;
  std::vector<SourceVertexId> pinnedVertices;
  std::vector<SourceEdgeTopologyKey> softFeatureEdges;
};

struct ExactCrossSweepOptions {
  /// Sweep limit. A sweep that makes no move ends the run as converged. Zero
  /// returns the seed field unswept with converged == false.
  std::size_t maxSweeps = 64;
};

enum class ExactCrossSweepErrorCode : std::uint8_t {
  TangentRayRefused,         ///< an exact tangent-ray primitive refused; tangentRayCode names it
  NonFiniteVertex,           ///< a vertex coordinate is not finite
  HardConstraintConflict,    ///< a face carries two hard rails whose crosses differ
  HardRailEdgeNotInMesh,     ///< a hard rail names an edge that is not in the mesh
  UnsupportedHardConstraint, ///< pinned vertex: no pin input on the strict route
  UnsupportedSoftConstraint, ///< soft feature: no soft term in the sweep yet
};

/** A refusal. Each field names the affected row when one applies. */
struct ExactCrossSweepFailure {
  ExactCrossSweepErrorCode code;
  std::optional<ExactTangentRayErrorCode> tangentRayCode;
  std::optional<std::size_t> face;   ///< face row
  std::optional<std::size_t> edge;   ///< edge row of the mesh
  std::optional<std::size_t> vertex; ///< vertex row
  std::optional<HardRailId> firstRail;
  std::optional<HardRailId> secondRail;
};

/** Label of a boundary edge, which has no matching. */
inline constexpr int kNoEdgeMatchingLabel = -1;

/**
 * The Z/4 label counted from EF(edge, 0). A canonical label counts from the forward face of the
 * edge; it is negated when that face is EF(edge, 1) (reciprocity).
 */
inline int first_face_matching_label(const int canonicalLabel, const bool forwardIsFirst) {
  return ((forwardIsFirst ? canonicalLabel : -canonicalLabel) % 4 + 4) % 4;
}

/** Output of a completed sweep. The representatives are exact; there is no floating value. */
struct ExactSweptCrossField {
  /// Per face row: an exact tangent ray whose cross is the face's cross.
  std::vector<ExactVector3> faceRays;
  /// Per edge row: Z/4 label of the nearest-branch matching in the canonical
  /// edge direction, or kNoEdgeMatchingLabel on a boundary edge.
  std::vector<int> edgeLabels;
  /// Per edge row: the face whose branches the label is counted from (the
  /// lower-rank face of the canonical order), or -1 on a boundary edge.
  std::vector<int> edgeLabelForwardFaces;
  std::size_t sweepsRun = 0;
  std::size_t movesMade = 0;
  bool converged = false;
};

class ExactCrossSweepResult {
public:
  ExactCrossSweepResult(ExactSweptCrossField field) : outcome_(std::move(field)) {}
  ExactCrossSweepResult(ExactCrossSweepFailure failure) : outcome_(std::move(failure)) {}

  [[nodiscard]] bool ok() const { return std::holds_alternative<ExactSweptCrossField>(outcome_); }
  [[nodiscard]] const ExactSweptCrossField &value() const {
    return std::get<ExactSweptCrossField>(outcome_);
  }
  [[nodiscard]] const ExactCrossSweepFailure &failure() const {
    return std::get<ExactCrossSweepFailure>(outcome_);
  }

private:
  std::variant<ExactSweptCrossField, ExactCrossSweepFailure> outcome_;
};

/**
 * Mesh-only exact cross field by certified local sweeps (DESIGN "An exact cross
 * without normalized vectors"). Seeds: a face fixed by a hard rail takes the rail's
 * cross; every other face takes the first candidate of face_candidate_set. Energy:
 * the sum over interior hinges that carry no rail edge of hinge_mismatch_term
 * with unit weight. Each sweep visits the free faces in canonical order (sorted
 * exact corners) and takes the first candidate whose certified energy delta over
 * its incident hinges is Negative. The run stops at the first sweep without a
 * move, or after options.maxSweeps sweeps. Each interior edge then gets its
 * nearest-branch label, checked for reciprocity. Non-manifold and inconsistently
 * oriented meshes are already refused by TriMesh construction.
 */
[[nodiscard]] ExactCrossSweepResult
sweep_exact_cross_field(const TriMesh &mesh, const ExactCrossSweepConstraints &constraints,
                        const ExactCrossSweepOptions &options);

} // namespace directional::authority
