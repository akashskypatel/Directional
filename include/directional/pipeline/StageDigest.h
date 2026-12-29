#pragma once

#include <cstdint>
#include <optional>
#include <string_view>
#include <vector>

#include <Eigen/Core>

#include <directional/authority/AuthorityIds.h>
#include <directional/geometry/AdaptiveFeatureMap.h>
#include <directional/geometry/SurfaceArrangement.h>
#include <directional/geometry/SurfaceCellTracing.h>
#include <directional/geometry/SurfaceCutGraph.h>
#include <directional/geometry/SurfaceMeshOptimizer.h>

namespace directional::pipeline {

/**
 * @brief Version of the semantic stage digest byte stream.
 *
 * Any change to a serializer below (field set, field order, sort rule or
 * rotation rule) must bump this value, so a committed expected digest cannot
 * silently match a different encoding.
 */
inline constexpr std::uint32_t kStageDigestSchemaVersion = 1U;

/**
 * @brief Semantic digests of stage products, for cross-platform comparison.
 *
 * Each function serializes the exact, discrete content of one stage product
 * into a versioned byte stream and hashes it with 64-bit FNV-1a. The stream
 * never contains floating-point values, addresses, timings or upstream
 * digests. Collections are encoded in canonical order: each element is
 * encoded on its own and the encodings are sorted, so storage order does not
 * change the digest. Cyclic sequences are rotated to their minimal rotation.
 *
 * Fields excluded from every digest:
 *  - all doubles (coordinates, parameters, angles, areas, error metrics);
 *  - diagnostic counters and timing data;
 *  - threshold-derived counters whose inputs are floating;
 *  - wall-time validity terms.
 *
 * Numbering-dependent identifiers (node, halfedge, cell and quad vertex
 * indices, and edge row indices) are encoded as stored. A digest over those
 * identifiers is comparable across platforms only when the producer's
 * numbering is canonical (E02-T21). Until then, the stage is not part of the
 * comparable set.
 */

/**
 * @brief Digest of the source input (context product "source").
 *
 * Each vertex coordinate is encoded as its exact rational value (a finite
 * double is a dyadic rational, so this loses nothing), then the face
 * connectivity in input order. Signed zeros are equal. The input numbering is
 * the input itself, so it is not canonicalized. Returns nullopt when a
 * coordinate is not finite, so the absent digest is never confused with zero.
 */
std::optional<std::uint64_t> stage_digest_source(const Eigen::MatrixXd &vertices,
                                                 const Eigen::MatrixXi &faces);

/**
 * @brief Digest of the source surface labels (context product "source-labels").
 *
 * Encodes the component and local-sheet label of each source face, in source
 * face order. Classifier options are not encoded: they are inputs to the
 * stage, and the labels are the stage's product.
 */
std::uint64_t stage_digest_source_labels(
    const geometry::SourceSurfaceLabels &labels);

/**
 * @brief Digest of the topology of a surface cut graph (context product
 * "surface-cut-graph").
 *
 * Encodes the cut edges as source edge keys (sorted), the cellularity
 * counts and Euler terms, the saturation locus, the face walk shape of each
 * face certificate (sorted), and the cut candidate evidence (sorted).
 *
 * Excluded from the digest:
 *  - certificate.faces[].orbit: the producer's face-walk enumeration index;
 *  - certificate.faces[].boundaryAnchorArc and boundaryAnchorOrientation:
 *    network arc numbering (E02-T19 to E02-T22);
 *  - certificate.sourceFaceOwners and certifiedOwnerConflictCensus: they
 *    carry trace identities and face-orbit indices;
 *  - certificate.uncutComponentCensuses and both publication flags: per-component
 *    diagnostics whose partition identity and face-set digest are producer
 *    values this encoding does not cover.
 */
std::uint64_t stage_digest_surface_cut_graph(
    const std::vector<authority::SourceEdgeTopologyKey> &cutEdges,
    const geometry::SurfaceCutGraphCellularityCertificate &certificate);

/**
 * No digest is defined for the global topology plan (context product
 * "global-topology-plan"). Its arcs, node rotations and region boundaries
 * refer to NetworkNodeId, NetworkArcId and NetworkRegionId values, which the
 * field-aligned network mints in construction order (E02-T19 to E02-T22). A
 * digest without those references cannot see a connectivity change, so the
 * stage is not comparable.
 */

/** @brief Digest of the adaptive feature map (stage "feature"). */
std::uint64_t stage_digest_feature(const geometry::AdaptiveFeatureMap &map);

/**
 * @brief Digest of a surface cell complex under a stage label.
 *
 * Used for the "arrangement" and "simplification" stages. The label is part of
 * the stream, so the same content under two stages yields two digests.
 */
std::uint64_t stage_digest_surface_complex(
    std::string_view stage, const geometry::SurfaceCellComplex &complex);

/**
 * @brief Digest of quad connectivity and the vertex count under a stage label.
 *
 * Used for the "completion" and "optimization" stages. Vertex positions are
 * excluded.
 */
std::uint64_t stage_digest_quad_mesh(std::string_view stage,
                                     const Eigen::MatrixXi &quads,
                                     Eigen::Index vertexCount);

/**
 * @brief Digest of the final validation verdict and integer evidence
 * (stage "validation"). Error metrics and the optimizer wall-time flag are
 * excluded.
 */
std::uint64_t stage_digest_validation(
    const geometry::SurfaceFinalValidationReport &report);

} // namespace directional::pipeline
