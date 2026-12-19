# 1.2 Exact numerics

Part of [Phase 1 — Foundation](../README.md).

[Plan entry](../../../README.md) · [Geometry index](../../../Geometry-epics.md) · [Evidence](../../../Implementation-evidence.md)

The epic goals, scope, and cross-phase notes remain in the linked indexes.

## Task cards

### E02-T01 — Set the floating-point contraction policy (S)

- **Purpose:** Compiler defaults can change floating results.
- **Depends:** E01-T03 and E01-T04.
- **Output / action:** Set contraction off for GCC, Clang, and MSVC project targets. Record the policy and reason in the architecture.
- **Test evidence:** Check compile commands on all three platforms. Add an exact-tie witness for fused and non-fused builds.
- **Acceptance:** All targets show the declared flag and the tie result stays equal. A target without the flag fails the policy check.
- **Deferred:** Windows compile-command evidence is attached when E01-T12 re-enables the Windows job.

### E02-T02 — Define total tie-break rules (M)

- **Purpose:** Row or container order must not select a different semantic result.
- **Depends:** E01-T03 and E02-T01.
- **Output / action:** Record a total order for each legacy arrangement comparator: the exact CCW slope order at a vertex, the component prune order, the greedy vertex match order, and the outer-face choice. Use typed exact keys. Do not use addresses, hashes, rows, or emission order as identity. An exact tie that cannot be ordered fails closed with a typed refusal surfaced as MesherRejected, never an index tie-break.
- **Test evidence:** Arrangement-stage invariance: permute the triangle and vertex order fed into the arrangement while the integrated data stays fixed. Each named comparator or key function is tested directly for one exact tie per rule, as unit-level evidence, where no public input reaches the tie.
- **Acceptance:** The arrangement-stage result is invariant under the permutation. Each comparator is total on its declared domain. An exact tie that cannot be ordered refuses. Full-route row-permutation invariance is owned by Pipeline B (E02-T18 to E02-T20), not by this card.

### E02-T03 — Compare stage digests across platforms (M)

- **Purpose:** A digest must locate the first platform split.
- **Depends:** E01-T03, E01-T04, E02-T01, and E02-T02.
- **Output / action:** Record a semantic digest after each comparable stage. Exclude raw double bits, timestamps, and upstream digests.
- **Test evidence:** Run small exact fixtures on Linux, macOS, and Windows. E03 later adds the licensed corpus.
- **Acceptance:** Strict fixture digests match. A difference names the first stage and case.
- **Deferred:** Windows digests are compared when E01-T12 re-enables the Windows job.

### E02-T04 — Resolve the legacy segment-arrangement case (S)

- **Purpose:** The macOS-only failure is an old, unverified report.
- **Depends:** E01-T03 and E01-T04.
- **Output / action:** Reproduce it on Linux, macOS, and Windows. Fix a defect if the test reproduces it. If it does not, record that result and keep a regression test.
- **Test evidence:** Use the segment-arrangement fixture. Compare canonical connectivity and output identity.
- **Acceptance:** The case passes on all three platforms. An endpoint or ordering fault fails the semantic check.
- **Deferred:** Windows reproduction is attached when E01-T12 re-enables the Windows job. Until then the Windows known-failure list is unchanged.

### E02-T05 — Make relief classification independent of FMA (S)

- **Purpose:** Floating round-off must not change a relief class.
- **Depends:** E02-T01 and E02-T02.
- **Output / action:** Replace the weighted floating decision with the exact sign rule from the relief policy.
- **Premise (checked):** The default weights (1, 1/2, 1/2, 1/4, 1/2) are dyadic, so the default weighted sum is FMA-invariant. The defect was addition round-off, where a sub-ulp term can vanish, plus FMA under non-dyadic weights.
- **Test evidence:** Use a hand-computed exact tie and values on both sides.
- **Acceptance:** The tie has one class with and without FMA. Both neighboring values get their expected classes.

### E02-T06 — Resolve source support from exact coordinates (M)

- **Purpose:** A tolerance must not change whether a point belongs to a vertex, edge, or face.
- **Depends:** E02-T02.
- **Output / action:** Make the exact support rule the named rule for exact carriers: `canonical_exact_source_face_point`, its edge and boundary siblings, and `canonical_exact_source_directed_edge_point` in `ExactSourcePath.h`. Resolve rational barycentrics by exact zero sets, with canonical source topology keys. Refuse invalid weights with a typed failure. Permute corner-ordered weights into the face key's order. Record edge orientation separately, with t ↦ 1−t under reversal. The binary64 tolerance resolver (`SurfacePointSourceSupportResolver`) is the carrier boundary. It stays until E02-T10 migrates its callers to exact carriers. The tolerance inventory is owned by E02-T09.
- **Test evidence:** Test exact points on each support type. Add a point 10^-9 from an edge with exact face-interior weights.
- **Acceptance:** Exact zeros select the exact support. The 10^-9 point stays in the face. Invalid weights return a typed failure.

### E02-T07 — Refuse conflicting point witnesses (S)

- **Purpose:** Point insertion must not remove exact evidence.
- **Depends:** E02-T06.
- **Output / action:** Keep distinct source bindings distinct, even when their rounded coordinates match. Refuse only when one binding has contradictory exact points.
- **Test evidence:** Test one repeated binding, two nearby points, two rounded-coordinate-equal points with distinct bindings, and one binding with conflicting witnesses.
- **Acceptance:** Distinct bindings stay separate. An exact repeat reuses its identity. Contradictory evidence for one binding refuses at insertion.
- **Scope:** This card covers the exact binding tables: retraced contact nodes (`src/geometry/RetracedTraceReferences.h`), cut-node bindings and carrier contacts (`src/geometry/EmbeddedGraphTopology.cpp`), and the embedded point index. The rounded-key sites (arrangement node keys and trace-state quantization) move to E02-T10.

### E02-T08 — Preserve full turn angles (S)

- **Purpose:** Sharp turns above 90 degrees must not fold to their supplements.
- **Depends:** E02-T02.
- **Output / action:** Scope: the `AdaptiveFeatureMap` corner test (`is_corner`) only. Compare the unsigned turn, in [0, 180], with `cornerAngleDegrees` through its cosine, without an absolute value. Rule: a corner iff turn >= threshold (inclusive), recorded in ARCHITECTURE.md. A 3D feature curve has no reference normal, so the signed turn is not tested. The other angle sites are routed to E02-T09.
- **Test evidence:** Turns of 60, 90, 120, and 170 degrees against a 90-degree threshold. The fold pair: turn 170 and turn 10 degrees against 45 degrees. Each expected value is derived by hand in the test.
- **Acceptance:** 60 degrees is not a corner at 90. 90 degrees is a corner at the inclusive threshold. 120 and 170 degrees are corners at 90. At 45 degrees, 170 degrees is a corner and 10 degrees is not.

### E02-T09 — Assign every topology tolerance an owner (M)

- **Purpose:** A tolerance must not decide support, incidence, order, identity, or topology.
- **Depends:** E02-T06 through E02-T08.
- **Output / action:** Inventory tolerances in tracing, support, relief, arrangement, rails, and validation. Mark each diagnostic-only or replace it with a named exact rule. Link each replacement to an implementation task.
- **Routed from E02-T08 (angle thresholds and equality rules to classify):** `SurfaceCellTracing.cpp` 12793-12796 and 13113-13116 (`|edge·dir| >= 0.7` rail-follow; the absolute value may be intentional for unoriented line tangents); `SurfaceOptimizationRailConstraints.cpp` 293 (`|ta·tb| < 0.999`); `FlowRepStrands.cpp` 1457-1479 (`|ta·tb|` against 0.25 and `parallelDotThreshold`); `SurfaceCellTracing.cpp` 8424-8429 (continuation turn recorded after the forward flip; ranking at 8502-8505 and 8704); `RegularizedProxyMesh.cpp` 228, `FaceCurvature.cpp` 194 and 459, `RegularizedCurvatureCrossField.cpp` 97 (strict `< cos T` sharpness, which disagrees with the corner rule at equality); `AdaptiveFeatureMap.h` 565 (inclusive tangent continuation).
- **Test evidence:** Review each decision path with its owner. Test each replacement with a near-tie and exact-tie witness.
- **Acceptance:** Every tolerance has one disposition. No topology tolerance lacks a replacement task. Diagnostic tolerances do not affect outcomes.

### E02-T10 — Carry exact source points (M)

- **Purpose:** A rounded trace point can change event order or source identity.
- **Depends:** E02-T06, E02-T07, E02-T09, and E02-T15.
- **Output / action:** Carry exact vertex, edge, and face-interior points in each segment. Remove the fixed 2^52 exit snap. Keep local number-width limits deterministic. Migrate the binary64 support sites found by E02-T06 (classification: E02-T09): `include/directional/geometry/SurfacePointSupport.h` (resolver), `include/directional/geometry/SurfacePoint.h` (projection snap), `include/directional/geometry/SourceChartTransitions.h`, `src/pipeline/RemeshPipeline.cpp`, `src/geometry/PureQuadCompletion.cpp`, `src/geometry/PatchDescriptor.cpp`, `src/geometry/SurfaceCellFeasibilityRepair.cpp`, `src/geometry/SurfaceArrangement.cpp`, `src/geometry/SurfaceCellTracing.cpp`, `src/validation/SourceAuthoritativeMeshValidator.cpp`, `src/geometry/SurfaceMeshOptimizer.cpp`, `src/geometry/SurfaceOptimizationRailConstraints.cpp`. Also migrate the rounded-key sites found by E02-T07: `src/geometry/SurfaceArrangement.cpp` (`make_node_key` rounds edge parameters and face UVs to 1e-10, and a position mismatch only sets a diagnostic flag) and `include/directional/geometry/SurfaceCellTracing.h` with `src/geometry/SurfaceCellTracing.cpp` (`SurfaceTraceState` quantizes barycentrics to 1e-9 for repeat detection, so distinct nearby points can end a trace as `RepeatedState`).
- **Test evidence:** Test each support type, edge reversal, and a point at the declared width limit.
- **Acceptance:** The path stores each exact point without a snap. Edge reversal maps t to 1-t. A width limit refuses before an approximate point enters the product.

### E02-T11 — Generate a strict mesh-only field without factorization (L)

- **Purpose:** A strict mesh-only request must not use a floating power-system solve.
- **Depends:** E01-T01, E02-T01, E02-T02, and E02-T15.
- **Output / action:** Implement the finite rational tangent-ray candidate method from DESIGN.md. Check matching, winding, ports, and hard constraints before tracing.
- **Test evidence:** Use a plane, a curved two-face mesh, a pinned rail, and an exact candidate tie. Trap the current Eigen factorization call.
- **Acceptance:** Supported cases return a checked field. A hard conflict returns a typed failure. The strict path records zero forbidden solver calls.

### E02-T12 — Remove floating solves from strict tracing (L)

- **Purpose:** A strict trace must not depend on a floating local solve or rounded chart point.
- **Depends:** E02-T06, E02-T09, E02-T10, and E02-T17.
- **Output / action:** Replace strict local normal-equation solves with exact face minors. Replace bounded-disk solves with a declared rational construction. Refuse unsupported cases.
- **Test evidence:** Use exact edge, vertex, and interior events. Add a case where the old solve returns a different point after rounding.
- **Acceptance:** The trace uses exact witnesses or returns a typed refusal. It makes zero forbidden solve calls.

### E02-T13 — Check lattice arithmetic before each operation (S)

- **Purpose:** Signed overflow can change a route or placement.
- **Depends:** E02-T02.
- **Output / action:** Check range before addition, negation, rotation, composition, and inverse. Use arbitrary precision or return a typed range failure.
- **Test evidence:** Test minimum and maximum values, all quarter turns, inverse composition, and in-range associativity.
- **Acceptance:** In-range results match the exact formula. Out-of-range operations refuse before overflow.

### E02-T14 — Audit strict numeric decision sites (M)

- **Purpose:** Exact local arithmetic does not prove an exact end-to-end route.
- **Depends:** E02-T01 through E02-T13 and E02-T15 through E02-T17.
- **Output / action:** List each strict-core numeric decision. Link it to an exact rule or typed refusal. Keep view conversion outside decision code. Leave public selector order to E10.
- **Routed from E02-T13 (int64 to int narrowing):** `RemeshPipeline.cpp` 13982-13983 and 14010-14012 (lattice shifts cast to `int`); `SurfaceCellTracing.cpp` 15472-15475 (`node_index` of lattice coordinates).
- **Routed from E02-T13 (double to int64 quantization):** `PatchDescriptor.cpp` 315 (`llround(value * 1.0e10)` stored as `int64`).
- **Test evidence:** Check positive and negative fixtures for each listed decision. Trap forbidden calls in mesh-field generation, raw-field import, and prescribed-field import. E10 repeats these traps through every public route.
- **Acceptance:** No listed geometry decision uses an unowned tolerance, rounded event, or unchecked integer operation. Each internal route records zero forbidden solver calls.

### E02-T15 — Decode source coordinates exactly (M)

- **Purpose:** Exact geometry must refer to the values that entered the library.
- **Depends:** E01-T01 and E02-T02.
- **Output / action:** Decode each finite binary64 coordinate as its exact dyadic value. Canonicalize signed zero in the exact value and keep the stored bits. Refuse NaN and infinity with the existing NonFiniteInput failure on every public remesh entry before a mesh is built. Preserve the face and vertex row maps. Declare decimal-text readers binary64 importers: the decimal-to-binary64 conversion is recorded as provenance on the SurfaceCells input, set by the caller. Exact decimal parsing is deferred until an input format declares decimal text.
- **Test evidence:** Test positive and negative zero, subnormal values, the largest finite value, NaN and infinity on each public entry, a face-row permutation, the exact binary64 value of a decimal coordinate (0.1), a TriFlow position, and the provenance record of a decimal-text import.
- **Acceptance:** Finite values keep their exact binary64 value and row maps. Non-finite values return a typed refusal. The decoder does not snap an input value. A decimal-text import is admitted as its binary64 value with the conversion recorded in the certificate. The legacy route records no provenance; that gap is owned by E09 and E10.

### E02-T16 — Import and check prescribed fields (M)

- **Purpose:** A supplied field must not gain invented rays, matchings, or singularities.
- **Depends:** E02-T02 and E02-T15.
- **Output / action:** Keep four exact rays or record the import policy for a sampled primary ray. Check tangent projection, positive ray scale, cyclic order, reciprocal matching, and supplied singularity data.
- **Test evidence:** Test one exact cross, one valid sampled frame, zero tangent projection, reversed ray order, missing inverse matching, and a wrong singularity record.
- **Acceptance:** Valid declared data keeps its identity. Invalid data returns a typed refusal with the face or edge. Import does not infer missing records.

### E02-T17 — Order exact trace events without snapping (M)

- **Purpose:** Rounded event order can change trace topology.
- **Depends:** E02-T10 and E02-T13.
- **Output / action:** Compare rational event parameters by exact signs and cross-products. Treat equal events with the tie rule. Return a typed width refusal at the declared local limit.
- **Test evidence:** Test parameters less than 2^-52 apart, an exact tie, a vertex hit, and an event at the local width limit.
- **Acceptance:** Distinct events keep their exact order. Equal events use the tie rule. A limit refuses before it merges events or claims infeasibility.

### E02-T18 — Order pipeline B arrangement comparators exactly (L)

- **Purpose:** Tolerance-decided comparators and row-based keys in the surface arrangement can change the order of wedges and boundary witnesses.
- **Depends:** E02-T02.
- **Output / action:** Replace tolerance-equivalence comparators with exact comparisons, and make each membership key the full canonical tuple. Refuse exact ties with the existing ambiguity failures.
- **Test evidence:** Permute source face and vertex rows of a fixed-seed arrangement fixture. Include one exact tie per comparator.
- **Acceptance:** Permuted inputs give the same semantic arrangement. A tie refuses with the existing ambiguity failure and no partial product.

### E02-T19 — Make pipeline B selections and cyclic starts canonical (M)

- **Purpose:** First-found selections on ties and row-derived cyclic starts can change which product is produced.
- **Depends:** E02-T02 and E02-T20.
- **Output / action:** Replace index-based minimum selections on ties with canonical keys or typed refusals. Declare the canonical cyclic start for each fan and cell.
- **Test evidence:** Permute rows and rotate each cyclic sequence for fixed seeds, with one exact tie per selection site.
- **Acceptance:** Rotations and permutations give the same semantic selection. A tie that cannot be ordered refuses.

### E02-T20 — Derive canonical source keys from exact coordinates (M)

- **Purpose:** Source row indices are input labels. Ordering by them makes a row permutation change the output.
- **Depends:** E02-T02, E02-T07.
- **Output / action:** Order source vertices and faces by exact coordinates and topology. Keep distinct source bindings distinct under the E02-T07 rule. Refuse a contradictory coincidence.
- **Test evidence:** Permute source rows for fixed seeds and compare the canonical output. Include coincident vertices with distinct bindings.
- **Acceptance:** Row permutation leaves the semantic output unchanged. Contradictory coincident points refuse.

### E02-T21 — Canonicalize output numbering or carry a transported identity map (M)

- **Purpose:** Output vertex, edge, and face numbers follow the emission order of the arrangement.
- **Depends:** E02-T02.
- **Output / action:** Choose one canonical numbering, or carry an explicit transported identity map between representations. Record the decision in the architecture.
- **Test evidence:** Compare outputs under fixed-seed row permutations up to isomorphism, and check the map where one is carried.
- **Acceptance:** Numbering does not change the semantic result. The chosen numbering or map is verified on each test fixture.

### E02-T22 — Verify address and hash containers are never ordered (S)

- **Purpose:** Address-keyed and hash-keyed containers are not stable across runs or platforms.
- **Depends:** E02-T02.
- **Output / action:** Check each address- or hash-keyed container on a pipeline output path. Prove it is lookup-only, or replace its iteration with a canonical key.
- **Test evidence:** Run the fixed-seed permutation fixtures in fresh processes and compare outputs.
- **Acceptance:** No output depends on the iteration order of an address- or hash-keyed container. Each container's use is recorded.

### E02-T23 — Stop legacy arrangement crashes under row permutation (M)

- **Purpose:** A public default-route request must never end in an uncaught arrangement exception.
- **Depends:** E02-T04.
- **Output / action:** Localize the first stage where row-permuted inputs diverge. Root-cause and fix the "surviving twin has invalid next" crash at its shared source. If the input is legitimately unsupported, return a typed refusal. Record that the legacy route's output still depends on row order through the floating integration. That gap is owned by E10 (backend switch) and E02-T11 and is not fixed in the legacy route.
- **Test evidence:** The fixed-seed row-permuted two-triangle square through the public route, including seed 7. Assert that each produced arrangement is internally valid: twin and next consistency, and the cycle and area checks.
- **Acceptance:** No permutation seed throws. Each result is either a produced mesh or a typed refusal. Output equality across seeds is not asserted on this route.

### E02-T24 — Subdivide triangle sides under coincident pencil lines (M)

- **Purpose:** An isoline that lies exactly on a triangle side is legitimate input and must produce a tiling of that triangle, not a refusal.
- **Depends:** E02-T23.
- **Output / action:** Subdivide each triangle side at every point where a pencil line meets it, including the endpoints of a line that lies on the side, so that the side and the line pieces share vertices. Keep the exact tiling check of E02-T23 in place as the guard.
- **Test evidence:** The seed-7 side-coincident fixture produces an exact tiling (twice-area sum 1) with positive orientation.
- **Acceptance:** The side-coincident fixture produces instead of refusing. The tiling check stays in place as the guard.
