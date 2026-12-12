# M6-CP3-DEFN-P13-SPHERE-CHAIN-QUALITY-ATTRIBUTION — definition (2026-12-03 UTC)

## Situation

Four receipt-only attribution rows are defined, and CB-258 (test only) is frozen with the TB-EXEC-217 contract. The turn was runtime-free: nothing was built, linked or run, and `-fsyntax-only` is not compile evidence. The diff is stored, never applied.

Authority:
- the [TB-REV-216 adversarial review](Architecture_M6_CP3_TB_REV_216_Adversarial_Review_20261203.md), whose QR1–QR6 and NEXT_TURN are binding;
- the [TB-REV-216 independent review](Architecture_M6_CP3_TB_REV_216_Sphere_Chain_Production_Gate_Census_Independent_Review_20261203.md);
- [TB-EXEC-216](Architecture_M6_CP3_TB216_Sphere_Chain_Production_Gate_Census_Execution_Report_20261203.md), result `15724976759`: the comparator, with row 1119 at 329.60 s.

S is `src/geometry/SurfaceMeshOptimizer.cpp`, R is `src/pipeline/RemeshPipeline.cpp`, and T is `tests/SurfaceCellTracingDisplayTests.cpp` (post-image line numbers).

## Design

### D1 Rows: one measurement each

All four rows measure row 1119's mesh and constraints. They do so by construction, through the shared helper `build_sphere_chain_gate_inputs` (T:7533). That helper is row 1119's own constraint completion, moved out of the test unchanged (D2). Its premises are row 1119's.

| Row | Test | The one measurement | QR |
|---|---|---|---|
| 1120 | `SphereChainMeshFinalSurfaceGateWithoutChartAuthorityReceipt` | `validate_source_authoritative_final_surface_mesh` with `vertexChartAuthority` cleared, everything else row 1119's; the full row-1119 receipt | QR2 |
| 1121 | `SphereChainMeshGateQuadLoopAttributionReceipt` | the gate's per-quad loop (S:2722–2769), element by element, except its normal-angle step (`normalErrors`, `angle_degrees(quad_normal(...), sourceNormal)`, S:2728–2729), which is not reproduced (D5 #7): `quad_reference_surface_point`, `local_source_normal`, `evaluate_surface_quad_quality`, and per edge `effective_edge_target_size` and `best_source_field_alignment` at `nearest_source_point` in `bound_source_face_scope` | QR1, QR3 |
| 1122 | `SphereChainMeshGateForwardSampleAttributionReceipt` | the gate's forward loop (S:2590–2638), sample by sample: `quad_chart_authority`, `compatible_chart_faces`, `consistent_source_scope`, `quad_bilinear_sample`, the chart-face or scoped projection, and `local_target_size` | QR2 (quadToSource) |
| 1123 | `SphereChainMeshGateReverseSampleAttributionReceipt` | the gate's reverse block (S:2644–2683; per-face loop S:2654–2679, loop body S:2655–2678), sample by sample: `OutputProjectionCache` from the gate's provenance, `triangle_sample_barycentrics`, `bound_source_face_scope`, `source_point_position`, the scoped output projection and `local_target_size` | QR2 (far reverse samples) |

**Why three loop rows rather than one attribution row.** QR4 forbids stacking gate-sized work in one row. The gate's three loops together cost about 227 s on top of the roughly 85 s builder (D7). Splitting them keeps each row below the 1119 bound and makes each row exactly one product loop.

**Only public product functions are used.** Every call is declared in `SurfaceMeshOptimizer.h` or `SourceAuthoritativeMeshValidator.h`.
- **The one private function** the gate calls in these loops is `quad_normal` (S:977). It feeds only `normalErrors` (S:2728). The gate's per-quad normal error is therefore not computed (D5).
- **The test reimplements no product function.** It does compute two one-line quotients, `distance / max(1e-12, target)`. These are the gate's sample values (S:2632–2634, S:2675–2677), copied with the gate's own constant. Neither is a new metric.

**The overlay was considered and not used.** `make_surface_optimization_overlay` (S:2985) is a public per-element product, but its rules differ from the gate's in four places:
- it re-projects every vertex with `project_vertices` (S:3008) instead of reading the gate's provenance;
- it scopes edges with `source_face_scope` (S:3056) instead of `bound_source_face_scope` (S:2759);
- it samples source vertices, using the first incident face's scope (S:3093–3121), instead of 7 barycentrics per source triangle;
- its per-vertex surface error has no counterpart among the gate's values.

It would also be one more gate-sized call (QR4). Every gate value it could attribute is attributed more directly by rows 1121–1123, except the normal error. The normal error is a PASS conjunct (10.21° ≤ 15°).

### D2 Shared constraint assembly; row 1119's log stays byte-identical

Row 1119's body becomes four helpers, called in the original order (T:7523–7731, T:7734):
- `build_sphere_chain_gate_inputs`, which completes the inputs and returns a premise string;
- `run_sphere_chain_final_gate`;
- `print_sphere_chain_final_gate_receipt`;
- `expect_sphere_chain_final_gate_ran`.

Byte identity holds by construction:
- **Receipt lines.** The 64 `line(...)` calls have the same names in the same order. The first four read the same values through the struct: `gate.singularities` is `field.singularCycles.size()`, stored as `Eigen::Index`, the type `VectorXi::size()` returns, so the decimal printed is unchanged.
- **Issue and rail lines** are unchanged.
- **Premise checks.** The pre-run checks are the same checks in the same order. They are now returned as a string and asserted once. Assertion text prints only on failure.
- **Run-time check.** TB-EXEC-217 compares row 1119's log byte for byte with TB216's. Any difference is a STOP.

### D3 Class derivation (from existing product data)

`chain_mesh_places` (T:7788) joins each gate quad to its disc quad:
- **Origins.** It inverts `AssembledVertex::origins` (`CertifiedQuadComplexAssembly.h:75`). Each complex vertex lists the (region, local vertex) pairs it stands for.
- **Ids and corner order.** The complex keeps each disc quad's corner order (`CertifiedQuadComplexAssembly.cpp:295–310`). `assembled_quad_mesh` copies complex vertex ids and quads unchanged (`AssembledQuadMeshGeometry.cpp:76–87`). The builder copies `mesh.quads` into the gate's matrix row for row (T:7007–7013).
- **Exact join.** Each gate quad's corner tuple must equal exactly one disc quad's mapped tuple. The quad counts must agree, and every disc vertex must have a complex origin. Otherwise the row STOPs on a premise.

**Edge class (`seamEdge`, per gate row 4q + c, the gate's edge order):**
- **seam:** the edge's two endpoints are consecutive in some region's disc `boundary` cycle (`FourSidedDiscQuadrangulation.h:68`), mapped to complex ids;
- **interior:** every other edge.
- **Source of the seam set.** The disc boundary is the region's side schedule along its plan arcs. So seam edges are exactly the chain-mesh edges lying on the network arcs that separate regions.
- **Not established.** That those arcs are field-aligned (see H-auth, D6).

**Quad place.** These flags do not exclude each other, and the reported place is the first that holds, in this priority order:
1. **singular:** a corner is a key of `requiredSingularityValenceTargets`, the gate's own singularity vertices;
2. **corner:** a corner is a disc corner `boundary[sideStarts[k]]` (`FourSidedDiscQuadrangulation.h:58–69`);
3. **irregular:** a corner is a disc `irregularVertices` entry (`:70`);
4. **seam:** the quad has a seam edge;
5. **interior:** none of the above.

**Regions** are taken in plan order (`chain.supports`). The region of a quad is its disc's region.

**Asserted place premises** (`assert_sphere_chain_places`, exactly these):
- 8 regions;
- for each region, `cornerQuads > 0`: at least one of its quads touches one of its disc corners. Whether every disc corner touches a quad is not asserted;
- `singularQuads > 0`: at least one quad touches a `requiredSingularityValenceTargets` vertex. The target count itself (8) is not asserted here; row 1119 asserts it (one target per singular cycle);
- at least one seam edge and at least one interior edge.

### D4 Statistics

The rows use order statistics only. There is no threshold, no new metric and no reimplemented percentile.
- **Rank values.** Every rank value is the gate's own `surface_optimizer_detail::percentile` (S:998–1006): sort, then take the `floor(clamp(p,0,1)·(n−1))`-th element.
- **Fixed p.** The rows use p ∈ {0, 0.05, 0.5, 0.95, 0.99, 1}, so p = 0.5 and 0.95 are the exact rank rules behind `fieldMedianDegrees` and the gate's P95 fields.
- **Worst-k.** k = 10 rows by `stable_sort`, NaN last, ties in row order.
- **Counts.** Each rank line also prints the class count and the NaN count.

### D5 Rule differences: per-element receipt vs gate aggregate

| # | Receipt rule | Gate rule | Effect |
|---|---|---|---|
| 1 | Ranks over the values that are not NaN; NaN count printed | `percentile` sorts all values (S:1002) | Identical when `nan=0`. With NaN the gate's sort has no defined order, so the check is left to Review. |
| 2 | min/max as `percentile(·,0)`/`(·,1)` | `min_element`/`max_element` (S:2774–2782, S:2800–2813) | Identical when `nan=0`. |
| 3 | Each loop row builds its own `SourceProjectionCache`, label support or `OutputProjectionCache` from the same constraints and provenance | One cache and label support shared by all loops (S:2582–2585); its own output cache (S:2649) | The caches memoize masks only. Results are expected to be bitwise equal; derivation checks enforce it at run time. The test builds a fresh `SourceProjectionCache` and `SourcePointLabelSupport` for each row, whereas the gate shares one across its forward and per-quad loops. Equality therefore assumes the cache is pure memoization, and the `region=all` derivation check is what tests that assumption: a mismatch is a STOP. |
| 4 | Forward row: no fallback for an empty sample list | `quadToSourceErrors` gets one `+∞` when empty (S:2640–2642) | Not reachable: quads > 0 is a premise. |
| 5 | Reverse row: distance and target size printed separately, as well as their quotient | quotient only (S:2675–2677) | Additional data from the same values. |
| 6 | Reverse row: the nearest output quad is `nearest.face / 2` of the scoped projection | same projection (S:2666–2667); triangles `2f`, `2f+1` belong to quad f (`SurfaceMeshOptimizer.h:664–665`) | The nearest quad is in scope by construction. The unscoped nearest quad is not exposed: `OutputProjectionCache::project` returns nothing without a constrained scope (`SurfaceMeshOptimizer.h:735–738`). It is not computed. |
| 7 | Normal error per quad not computed | `angle_degrees(quad_normal(...), sourceNormal)` (S:2728–2729) | `quad_normal` is not public, so it is not computed. This is a PASS conjunct. |
| 8 | Quad place and edge class | none: the gate pools all quads and edges | These are the attribution itself. Class sizes are printed, so pooled values can be rebuilt. |
| 9 | Row 1120: chart authority empty | 1119: chart authority from the chain lineage, the census's declared choice D3 | This is the measured difference. With it empty, `quad_chart_authority` returns a valid view without vertices (S:1029–1031). Chart faces are then resolved from provenance alone, and the strict validator gets no chart authority (S:1864–1867). |

### D6 Pre-registered hypotheses, predictions and routes

The family of each conjunct that row 1119 failed is attributed separately:
- **field:** `fieldMedian`, `fieldP95`;
- **distance:** `quadToSourceMax`, `sourceToOutputP95`, `sourceToOutputMax`;
- **shape:** `angleP5`, `angleP95`, `warpageMax`, `aspectP95`, `aspectP99`.

"Gate limit" below means the existing constant in S:2933–2944. No new threshold is introduced.

**H-map: the chain interior is field-blind by construction.** The positive mean-value map has no quality term (DESIGN §4.9). Seams follow the plan arcs.
- **Field (row 1121):** `fieldDegrees region=all edges=seam` p50 and p95 are both below `edges=interior` p50 and p95. Interior p50 is not below the all-edge p50 (24.757°). The ordering holds in most per-region lines.
- **Shape:** `place=interior` rank values fail the gate limit as well (diffuse distortion), not only the singular and corner places.
- **Route:** QR5 option (i), an in-producer field-aware quality stage that keeps certified injectivity. The owner packet can state that the failure is the producer's architecture. Option (ii) remains open, with optimizer reach unmeasured; option (iii) remains unlikely.

**H-auth: the frame, scope or chart mismatches.** The census measures in the wrong frame, or the authority choice restricts projection.
- **Field (row 1121):** seam p50 is at or above interior p50. This is QR1's falsifier: seam edges are no better aligned than interior edges, so either the frame is wrong or the network is not field-aligned.
- **Distance (row 1120):** any of the four distance conjuncts (S:2935–2936) changes its outcome between rows 1119 and 1120, or a validity count or issue changes.
- **Distance (rows 1122 and 1123):**
  - the worst forward samples come from quads with `chartFaces>0` whose projections land in a different scope from the quad's;
  - or the worst reverse samples show `nearest none`, a nearest quad whose `scopes` lack the sample's scope, or `scopelessQuads` > 0. This points to the gate's own exclusion rather than to geometric distance.
- **Route:** measurement authority, not the producer.
  - The R5 caller choice (chart authority, scope) becomes decision-relevant.
  - The owner must not be asked on row 1119's numbers.
  - The next step would be a measurement-authority DEFN before any QR5 question.

**H-local: a concentrated defect.**
- **Shape (row 1121):** most of each worst-10 list lies in `singular`, `corner` or `irregular` places, or in at most two regions. The `place=interior` rank value at the gate's p, for example aspect p95 or angle p5/p95, meets the gate limit while `place=all` fails it.
- **Distance (rows 1122 and 1123):** the worst samples cluster at a few quads, source faces or places, and the class medians are small.
- **Route:** a producer defect at the named places, such as corner or singularity handling. This is a targeted producer slice under QR5 option (i). It does not by itself support (ii) or (iii).

**Further reading rules:**
- **Combinations.** The hypotheses do not exclude each other. TB-REV-217 assigns each family on its own, and families may land on different hypotheses.
- **No fit.** A family whose receipts fit none of the predictions is recorded as unattributed, not forced into one.
- **Checks that cannot discriminate:**
  - field and size do not read chart authority (`bound_source_face_scope` and `nearest_source_point`), so row 1120's field and size values should equal row 1119's;
  - shape values depend on chart authority only through the reference normal.
  - A field or size change in row 1120 would itself be a finding for Review.

### D7 Cost (QR4)

The estimates start from row 1119's measured 329.60 s:
- **Builder, fixture and chain:** about 85 s. Row 1110 is 102.76 s with one strict validation, and row 1111 is 155.75 s with four, so one strict validation is about 17.7 s.
- **The gate:** about 245 s, of which about 227 s are its three loops plus aggregation, and the rest is one strict validation.
- **Rows 1121–1123** each run the builder plus one loop. Each is a strict subset of row 1119's work, so each is ≤ 329.60 s. Estimate 100–330 s each, about 480 s together. The split between the loops is unmeasured.
- **Row 1120** has row 1119's work, with chart resolution run without authority. The subset argument does not bound it.
  - Estimate: 250–400 s, below the 450 s planned ceiling with about 36% headroom over 329.60 s.
  - Over 450 s is an estimate miss for Review. Over 600 s is a cost STOP with no rerun.
- **Expected gate-run increase:** about 730–880 s, and at most 4 × 450 s.

### D8 STOP rules for this definition and its successors

- **Scope STOP.** Any need for new product code, a CMake change, a threshold or a DESIGN change in CB-258 or TB-EXEC-217 is a STOP, reported to Review.
- **Premise failures.** A failed premise, an inherited-row difference, or a failed derivation check (manifest table) is a STOP. There is no rerun and no adaptation.
- **Cost.** Over 600 s per row is a cost STOP with no rerun.

### D9 Not established

- **Compilation and linking.** Only clang `-fsyntax-only` was run, and GCC was not. Linking was not tested; the default symbol visibility makes it expected.
- **Costs.** The per-loop split of the gate is unknown, and so is row 1120's chart-resolution cost without authority.
- **Bitwise reproduction** of row 1119's aggregates by rows 1121–1123 is expected and checked at run time, not proven here.
- **Field alignment of the plan arcs.** Seam edges lie on the network arcs, but whether those arcs are field-aligned is not established here. Without it, seam ≈ interior cannot tell H-auth from "network not field-aligned"; QR1 lists both.
- **The unscoped nearest output quad** of a far reverse sample is not exposed by a public product function, so it is not computed.
- **The gate's per-quad normal error** is not computed, because `quad_normal` is private.
- **Code-comment citations.** The frozen test comments cite the reverse loop as `SurfaceMeshOptimizer.cpp:2647-2679`, from the block's `if` to the end of its per-face loop. The full block is S:2644–2683 (D1). The diff is frozen, so the comment is left as it is.
- **Comment accuracy.** Row 1119's comment said the constraints were those "on the branch without source-grid recovery or a phase front". The chart authority there is the census's declared D3 choice (the phase-front value). The shared helper's comment now says so; this touches no logged bytes.

## Sequence

CB-258 → TB-EXEC-217 → TB-REV-217, which attributes H-map, H-auth and H-local per family and assembles the owner packet per QR5. Then come the owner's route-B decision (options i/ii/iii), and then DEFN-P13-REGION-PAIR-INTERSECTION and the rest of the realigned successor list in TB-REV-216.

## Carried

- CH1–CH5;
- AF/BG owners;
- R5d lineage;
- A8 cross-region pairs;
- BG1 scaling;
- AC2/SA3/UU1/HH2;
- YY4/YY5;
- the owner items (Certified-vs-D1, AF4 confirmation, the ORIENTATION move, REVIEW_TURN_POLICY §3.1 wording);
- the ROADMAP bloat warning;
- stable 67/17/50, debt1/deferred81 and CP2 491/491.

No promotion.
