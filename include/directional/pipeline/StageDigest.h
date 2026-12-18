#pragma once

#include <cstdint>
#include <string_view>

#include <Eigen/Core>

#include <directional/geometry/AdaptiveFeatureMap.h>
#include <directional/geometry/SurfaceArrangement.h>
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
