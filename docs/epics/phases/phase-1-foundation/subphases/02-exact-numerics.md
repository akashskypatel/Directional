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
- **Output / action:** Make the exact support rule the named rule for exact carriers: `canonical_exact_source_face_point`, its edge and boundary siblings, and `canonical_exact_source_directed_edge_point` in `ExactSourcePath.h`. Resolve rational barycentrics by exact zero sets, with canonical source topology keys. Refuse invalid weights with a typed failure. Permute corner-ordered weights into the face key's order. Record edge orientation separately, with t ↦ 1−t under reversal. The binary64 tolerance resolver (`SurfacePointSourceSupportResolver`) is the carrier boundary. It stays until E02-T31 removes it and migrates its last callers to exact carriers. The tolerance inventory is owned by E02-T09.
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
- **Output / action:** Classify every tolerance reachable from the SurfaceCells route as D (diagnostic only; no read feeds control flow or product data), P (proposal heuristic; a named exact verifier checks its output before it becomes a claim or product), X (decides an outcome; replaced by the card named for it), or O (owned by another card or outside the route). Assign each X site to a card: E02-T10 (carriers and keys), E02-T25 (trace branches), E02-T26 (rail-follow, support, and recovery), E02-T27 (arrangement and phase fronts), E02-T28 (accept path and completion embedding), or E02-T29 (sharpness, relief, and flow-rep ties). Legacy-only sites belong to E10. Basis: `docs/DESIGN.md` (proposal and verifier rules). Record the dispositions in `docs/ARCHITECTURE.md`. The per-site inventory stays outside the repository.
- **Test evidence:** Review each decision path with its owner. Test each replacement with a near-tie and exact-tie witness.
- **Acceptance:** Every tolerance has one disposition. Every X site names a card. Every P site names its exact verifier by function and file. Diagnostic tolerances do not affect outcomes.

### E02-T10 — Carry exact source points (M)

- **Purpose:** A rounded trace point can change event order or source identity.
- **Depends:** E02-T06, E02-T07, E02-T09, and E02-T15.
- **Output / action:** Carry exact vertex, edge, and face-interior points in each segment. The vertex producers and the accepted-boundary producer set `SurfaceTracePoint::exactPoint`, and the walks clear it when they leave a vertex. Remove the fixed 2^52 exit snap in `resolve_field_branch_continuation` (`src/geometry/SurfaceCellTracing.cpp`), together with `field_dyadic_interior_exit_parameter` and its comment, which cites a "DESIGN Amendment 24" that the docs do not contain. The published exit is the exact rational parameter. A parameter wider than the 4096-bit local limit returns a typed refusal (`BranchContinuationExactMagnitudeExceeded`) before it is published. Keep local number-width limits deterministic: refusals at the 4096-bit cap are the correct outcome. Wire edge reversal (t ↦ 1−t) into the trace path through `canonical_exact_source_directed_edge_point`. No binary64 support, key, or walk site stays in this card, because none has admitted-data-only inputs: each takes binary64 points from a floating producer. The walk predicates and keys belong to E02-T31, which needs the exact walk from E02-T12. The arrangement and phase-front sites belong to E02-T27. The ownership and output-validator sites belong to E02-T30. Each support site is listed by file and function on the card that owns it, and E02-T31 removes the binary64 resolver `SurfacePointSourceSupportResolver`.
- **Length rule:** A length that decides an event uses squared norms or sign-aware products. Radicals use exact signs or outward rational enclosures with refinement, otherwise a typed indeterminate result. A declared rational surrogate is allowed only at P (proposal) sites and never in a claim. The curved-disk boundary hash is an identity key, so it keys exact points, not lengths. Its producer gets exact points with E02-T31.
- **Test evidence:** Exit: a published exit whose exact parameter differs from its 2^52-rounded value keeps the exact value. Width: 4096 bits is kept and 4097 bits is refused. Near-tie and exact-tie: two exits that the snap merged stay distinct, and equal exact exits merge. Edge reversal: an exit on an edge carries its exact t, and the same exit read from the reversed edge has 1−t.
- **Acceptance:** The path stores each exact exit without a snap. No producer in this card's scope emits only binary64 points. Edge reversal maps t to 1−t. A width limit refuses before an approximate point enters the product. Each exact exit carries its carrier, and no tolerance decides any exit.

### E02-T11 — Generate a strict mesh-only field without factorization (L)

- **Purpose:** A strict mesh-only request must not use a floating power-system solve.
- **Depends:** E01-T01, E02-T01, E02-T02, and E02-T15.
- **Output / action:** Implement the finite rational tangent-ray candidate method from DESIGN.md. Check matching, winding, ports, and hard constraints before tracing.
- **Test evidence:** Use a plane, a curved two-face mesh, a pinned rail, and an exact candidate tie. Trap the current Eigen factorization call.
- **Acceptance:** Supported cases return a checked field. A hard conflict returns a typed failure. The strict path records zero forbidden solver calls.
- **Trap:** `FloatingSolveCountScope` and `record_floating_solve` (`include/directional/diagnostics/RemeshDiagnostics.h`) count the floating power-system, barycentric-derivative and 2x2 inverse solves. `StrictRouteSolverTrap.MeshOnlyRunRecordsPowerFieldFactorizationToday` is the positive control, and `StrictRouteSolverTokens.ForbiddenSolverTokensAreAllowlistedSites` is the source-token allowlist of the strict-route files. The strict-core build target (`docs/ARCHITECTURE.md`) is deferred.
- **Method:** The card implements the finite rational tangent-ray method in `docs/DESIGN.md` "An exact cross without normalized vectors" (lines 72-83).
- **Exact ray API:** `authority/ExactTangentRays.h` provides the exact rays, nearest-branch matching with the declared tie order, and the quarter-turn residue; the mesh-only producer (next slice) uses it. The integer index lift remains open.
- **Candidate scoring:** `authority/ExactTangentRays.h` provides the finite per-face candidate set with equivalent crosses reduced, the exact per-hinge squared-sine term in the form `(p + q sqrt(AB)) / d`, and the certified sign of a local energy delta, where `Unresolved` is not a decrease. The sweep that uses them is the next slice.
- **Mesh-only sweep:** `authority/ExactCrossSweep.h` provides `sweep_exact_cross_field`: seeds from the declared candidate order and hard-rail edges, bounded certified sweeps, per-edge reciprocal labels, and typed refusals for conflicting rails, pins and soft features. The strict route does not call it yet (strict dispatch and the integer index are the next slice).
- **Integer index:** `authority/ExactCrossIndex.h` provides `exact_vertex_index_numerators`, the integer index numerator `k(v)` of each interior vertex of a swept field from the representatives alone (half-open spoke-crossing count, exact sign tests), checked against the star residue of the edge labels; boundary vertices have no index; `check_poincare_hopf_index_sum` checks the closed-surface sum `4 chi`. Nothing on the strict route calls it yet.
- **Exact cross carried (S4a4):** `authority/ExactCrossFieldImport.h` converts a swept exact field into a `CrossFieldResult` with the exact per-face representatives, correctly rounded binary64 directions, and the existing binary64 import path. Its matching and singularities must equal the exact labels and indices, or it refuses with `ExactImportDisagreement`.
- **Strict route field (S4b P2c):** `remesh_from_mesh` on the strict SurfaceCells route takes its field from the exact chain: HardFeature rails are hard, combing is kept, and `normalizeDirections=false` is refused. Boundary alignment and soft features are not yet used, and sweep counts are not recorded. The floating power solve is not called on this route (`StrictMeshOnlyRunRecordsNoFloatingSolveAtAnySite`). The card stays open.

### E02-T12 — Remove floating solves from strict tracing (L)

- **Purpose:** A strict trace must not depend on a floating local solve or rounded chart point.
- **Depends:** E02-T06, E02-T09, E02-T10, and E02-T17.
- **Output / action:** Replace strict local normal-equation solves with exact face minors. Replace bounded-disk solves with a propose-then-certify chart. Binary64 sweeps propose the chart. An exact certificate (`solve_bounded_disk_chart` and `certify_bounded_disk_triangles`) accepts it, or the producer refuses with a typed reason. This follows the factorization-free chart proposal rule in `docs/DESIGN.md`. Refuse unsupported cases. The exact walk sets `SurfaceTracePoint::exactPoint` for every walk point it produces; E02-T10 supplies the carrier type.
- **Test evidence:** Use exact edge, vertex, and interior events. Add a case where the old solve returns a different point after rounding.
- **Acceptance:** The trace uses exact witnesses or returns a typed refusal. It makes zero forbidden solve calls.
- **Routed from E02-T17:** `barycentric_derivative` in `src/geometry/SurfaceCellTracing.cpp` (floating LDLT solve). Its callers are in `SurfaceCellTracing.cpp`, including `trace_surface_field`.
- **Barycentric derivative (W1):** `barycentric_derivative` computes the exact cross-product form x = ((d×v)·N)/(N·N), y = ((u×d)·N)/(N·N) with u = b−a, v = c−a, N = u×v, dbary = (−x−y, x, y), over the binary64 inputs, and publishes each component nearest-binary64. A zero-area face is refused. The LDLT solve, `FloatingSolveSite::barycentric_derivative_solve` and its allowlist entry are deleted.
- **Boundary trace parameter:** `accepted_boundary_trace_point` publishes the canonical exact parameter as `nearest_binary64` (previously the truncating `to_double`). The other corner is `1 − fl(t)`, so a boundary point's binary64 view is determined by the one rounded parameter. The witness-free comparison in `same_interior_carrier_point` relies on this, so it is the contract, not a residual.
- **Admission discrepancy (routed to E10-T03):** the code admits the whole-surface tracer on the strict route when there are no hard-feature edges (`RemeshPipeline.cpp` ~14187–14213), while ARCHITECTURE.md says it needs an explicit domain and plan-consumption proof before strict admission. Unresolved; not changed by this slice.
- **Bounded-disk chart:** The interior is a binary64 proposal. Unit-weight synchronous sweeps start at the boundary mean and stop only at an exact binary64 fixed point (a sweep that changes no bit) or after 16 sweeps per interior vertex. The proposal is accepted only when the exact boundary, shared-occurrence equality and orientation certificates pass on the stored values. Budget exhaustion refuses as `UncertifiedBoundedDiskChart`; a placement whose exact width exceeds the bound refuses as `BoundedDiskChartWidthExceeded`. No factorization is used.
- **Bounded-disk lattice nodes:** The curved bounded-disk producer locates each lattice node that has no accepted boundary point exactly in the certified chart (`locate_bounded_disk_point`), giving the exact barycentrics and source point. The binary64 barycentric is the correctly rounded projection of the exact one (`FieldExactRational::nearest_binary64`). A projection that would change the exact zero or one pattern refuses as an unlocated point. A point outside the chart refuses as `InvalidBoundedDiskChart`, and a placement whose exact width exceeds the bound refuses as `BoundedDiskChartWidthExceeded`. A boundary node publishes its exact accepted boundary point, and its sampled location is diagnostic only. The bounded-disk side clip (`clip_bounded_disk_side`) computes the chart barycentrics of each side end point and each piece end point exactly, and projects them to the nearest binary64 value. Its coverage window, merges, and snaps stay with E02-T27. An accepted boundary point takes the nearest binary64 value of its exact edge parameter (`bounded_disk_boundary_uv`).
- **Point location and frame:** `face_barycentric_from_uv`, `segment_on_source`, and the planar frame depend on E02-T11's rational tangent-ray field and a rational frame. An exact solve on rounded frame inputs would move points meant to lie on edges. `barycentric_derivative` depends on the same inputs.
- **Scope:** E02-T12 owns floating solves, inverses, factorizations, and the rounding of exact values that feed them. Tolerance predicates on their results stay with E02-T27 (phase fronts) and E02-T31 (walk). The bounded-disk polygon closure check (`polygonTolerance` in the bounded-disk producer) is routed to E02-T27.
- **Uniform phase-front exact frame (U1):** When the field carries exact representatives, the uniform planar producer records the exact reference frame (d, N×d) of each produced region's reference face (`UniformPhaseExactFrame`); location uses it (U2a). A zero exact normal is refused as `InvalidInput`.
- **Uniform phase-front exact location (U2a):** With an exact frame, each lattice node is located by exact Cramer's rule in `activeFaces` order and publishes `exactPoint` (vertex, edge, or face point) with binary64 barycentrics as nearest-binary64 views; refusals 72 and 73. Segment endpoints carry their exact point (S2). Without exact representatives the floating inverse runs.
- **Uniform phase-front exact lattice counts (U2b):** With an exact frame the lattice counts are decided exactly: llround of the exact metric width over the exact target, where the target is the exact mean of the binary64 target sizes when the binary64 mean rule applies and the exact default otherwise. Halves round away from zero; the count is (n + 1) / 2 for n = floor(sqrt(R)), R = 4W² / (t²·|a|²), clamped to one cell. Refusals 72, `InvalidInput`, `InvalidTargetSize`. Without exact representatives the binary64 counts run.
- **Periodic phase-front exact location:** With the stored chart certified (one strict orientation sign; a reversed chart is flipped as a whole), each periodic node is located exactly on the stored chart and publishes `exactPoint`, with binary64 barycentrics as nearest-binary64 views. Zero or mixed signs, width overflow and projections that change an exact zero or one are refused as `UncertifiedPeriodicChart`, `PeriodicChartWidthExceeded` and `ExactBarycentricRoundingChangedPattern`.
- **Periodic phase-front exact side clipping (P1b):** Each periodic side is clipped exactly on the stored chart between its exact node points, with exact breakpoints and exact face choice; the floating `chart_barycentric` solve no longer runs on the periodic path.
- **Floating chart inverse removed (P1c):** The bounded-disk evidence probe (`latticeUvCandidateProbes`) takes its barycentrics from the exact chart locator, with nearest-binary64 values for printing, so `chart_barycentric` and its `FloatingSolveSite` are deleted. The periodic seam closes by construction: the period is the stored `s.back()`, and the seam corners and seam column carry that same value. The binary64 closure check that compared two copies of it is removed.
- **Exact segment endpoints (S2):** `SurfaceTraceSegment` carries `startExactPoint` and `endExactPoint`, the canonical exact source point of each endpoint. `segment_on_source_exact` (uniform exact frame) and `clip_periodic_chart_side` with `periodic_chart_segment` (periodic) set them, reversal swaps them, and the merge branches update the end. The published binary64 barycentrics are unchanged and are nearest-binary64 views of the exact barycentrics. Every strict-cylinder side endpoint (2048) is checked exactly against its corner node.
- **Residual (S2):** Bounded-disk segment endpoints carry no exact point, because the bounded-disk side clip is binary64: the breakpoints and piece uv are rounded, so a carrier would name a rounded point, not the exact crossing. The exact side clip waits for the classification item "Bounded-disk side clip" on E02-T27. E02-T12 acceptance depends on that item.
- **Network rejection probe located exactly (B1):** The network a2b rejection probe locates each endpoint's admissible faces by its exact point and the exact face test whenever the field carries exact representatives; without them it keeps the legacy floating call until the strict refusal slice.
- **Routed from E02-T12 (lattice phase identity):** The 1e-10 binary64 phase compare in `RemeshPipeline.cpp` (lattice-state equality and relation checks) is routed to E02-T27; phases of exact states are nearest_binary64 views of exact values.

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
- **Routed from E02-T10 (removal-cost tie):** `PureQuadCompletion.cpp` `resolve_completion_endpoints` (`abs(ca-cb) > 1e-14`). The `1e-14` band makes the comparator non-transitive. Replace it with an exact cost comparison, followed by the tie order that E02-T02 defines for legacy comparators, so that an exact tie that cannot be ordered refuses.
- **Routed from E02-T17 (square-root bounds):** `FieldExactRational::sqrt_bounds` (`include/directional/authority/FieldTransportAtlas.h`) at the top refinement step forms `numerator * 2^(2 * bits)`, about twice the 4096-bit continuation limit, and has no width guard. It must refuse before exceeding that bound, or be bounded.
- **Routed from E02-T12 (exact-to-binary64 projection):** `FieldExactRational::to_double` (`include/directional/authority/FieldTransportAtlas.h`) is not correctly rounded. In the GMP build, which is the only configuration that `CMakeLists.txt` accepts, it returns `mpq` `get_d`, which truncates toward zero. The non-GMP `ExactNumber.h` fallback instead builds an 18-digit decimal string and parses it with `std::stod`, so nonzero values below 1e-18 become 0.0 there. Strict decision sites must use `FieldExactRational::nearest_binary64` (round to nearest, ties to even, exact for subnormals), and must refuse a projection that changes an exact zero or one. About 40 lines still call `to_double` (`grep -rn "to_double(" src include`, excluding declarations, in 13 files); they are not listed here, and this audit is where they are routed.
- **Test evidence:** Check positive and negative fixtures for each listed decision. Trap forbidden calls in mesh-field generation, raw-field import, and prescribed-field import. E10 repeats these traps through every public route.
- **Acceptance:** No listed geometry decision uses an unowned tolerance, rounded event, or unchecked integer operation. Each internal route records zero forbidden solver calls.

### E02-T15 — Decode source coordinates exactly (M)

- **Purpose:** Exact geometry must refer to the values that entered the library.
- **Depends:** E01-T01 and E02-T02.
- **Output / action:** Decode each finite binary64 coordinate as its exact dyadic value. Canonicalize signed zero in the exact value and keep the stored bits. Refuse NaN and infinity with the existing NonFiniteInput failure on every public remesh entry before a mesh is built. Preserve the face and vertex row maps. Declare decimal-text readers binary64 importers: the decimal-to-binary64 conversion is recorded as provenance on the SurfaceCells input, set by the caller. Exact decimal parsing is deferred until an input format declares decimal text.
- **Test evidence:** Test positive and negative zero, subnormal values, the largest finite value, NaN and infinity on each public entry, a face-row permutation, the exact binary64 value of a decimal coordinate (0.1), a TriFlow position, and the provenance record of a decimal-text import.
- **Acceptance:** Finite values keep their exact binary64 value and row maps. Non-finite values return a typed refusal. The decoder does not snap an input value. A decimal-text import is admitted as its binary64 value with the conversion recorded in the certificate. The legacy route records no provenance; that gap is owned by E09 and E10.

### E02-T16 — Import and check prescribed fields (L)

- **Purpose:** A supplied field must not gain invented rays, matchings, or singularities.
- **Depends:** E02-T02 and E02-T15.
- **Output / action:** Keep four exact rays or record the import policy for a sampled primary ray. Check tangent projection, positive ray scale, cyclic order, reciprocal matching, and supplied singularity data.
- **Import policy (decided, T16a):** `import_prescribed_rays` takes a caller-declared mode. `ExactRays` checks the four supplied rays exactly against one cross (tangent `u0`, `u2 = -mu u0`, `u1` and `u3` on `N x u0` with `u1` positive and `u3` negative, no tolerance) and uses `d = u0`. `SampledPrimary` uses the declared projection `d = (N.N)u0 - (N.u0)N` (zero refused), requires `u1 . (N x d) > 0`, and reports every supplied ray against its reconstruction (`u0` against `d`, `u1` against `N x d`, `u2` against `-d`, `u3` against `-(N x d)`) as an exact squared-sine pair plus the sign of the dot product, without a threshold and without refusal. Published rays are the supplied binary64 bytes, unchanged. Values wider than `kFieldExactContinuationMagnitudeBits` are refused. Generated-versus-prescribed provenance labelling follows in later slices.
- **Matching and singularity policy (decided, T16b):** `import_prescribed_records` takes one Z/4 label per interior edge, relative to `EF(e,0)`, and checks it exactly against the labels of the two representatives. A missing edge record, swapped `firstFace`/`secondFace`, label outside 0..3, or mismatch refuses with the edge. Reciprocity is checked exactly. Each supplied singularity must equal the exact index at its interior vertex; an unlisted interior vertex counts as 0. Poincare-Hopf is checked per closed connected component (T16c1; open components are skipped). A mismatch or a boundary record refuses with the vertex. Absent records are generated exactly and marked `Generated`; supplied records are marked `Prescribed`. The generated marking is the T16b decision for the raw route, so the acceptance line on missing records holds only through that marking.
- **Strict entry (decided, T16c1):** `import_strict_cross_field` is the one strict entry. Without a result (raw route), it imports the rays in `SampledPrimary` mode and generates matching and singularities exactly, marked `Generated`. With a result, it requires computed matching and singularities (else `MissingMatching` or `MissingSingularities`, as the pipeline refuses them), requires the rays to equal `rawField` bit for bit, and keeps supplied matching and singularities as `Prescribed`, refusing mismatches. Hand-set representatives must be nonzero, exactly tangent, and within the magnitude bound; they are used as given, and the discrepancy report is computed against each one and its cross.
- **Size change:** M to L, because pipeline wiring (T16c) is in scope.
- **Test evidence:** Test one exact cross, one valid sampled frame, zero tangent projection, reversed ray order, missing inverse matching, and a wrong singularity record.
- **Acceptance:** Valid declared data keeps its identity. Invalid data returns a typed refusal with the face or edge. Import does not infer missing records.

### E02-T17 — Order exact trace events without snapping (M)

- **Purpose:** Rounded event order can change trace topology.
- **Depends:** E02-T10 and E02-T13.
- **Output / action:** Compare rational event parameters by exact signs and cross-products. Treat equal events with the tie rule. Return a typed width refusal at the declared local limit.
- **Test evidence:** Test parameters less than 2^-52 apart, an exact tie, a vertex hit, and an event at the local width limit.
- **Acceptance:** Distinct events keep their exact order. Equal events use the tie rule. A limit refuses before it merges events or claims infeasibility.
- **Open test item:** The producer path that records `BoundaryParameterMagnitudeExceeded` (the `boundary_trace_point` lambda in the bounded-disk phase-front producer, `src/geometry/SurfaceCellTracing.cpp`) has no producer-level test; its breakpoints come from `GlobalTopologyPlan` and `GlobalConformityBaselinePlan`, which have private constructors, and no fixture reaches 4096-bit endpoints. The helper `accepted_boundary_trace_point_or_refusal` is tested directly. Revisit when exact walk inputs (E02-T12, E02-T31) can produce wide breakpoints.
- **Vertex hit:** `TraceTerminationCorrection.VertexHitArcLengthOrdersExactlyAgainstNearPointAndTie` builds arrivals from barycentric points on a face through `field_aligned_exact_arrival_measure`, the production point-to-arc-length construction. It orders a vertex arrival exactly against a point 2^-60 of barycentric weight short of the vertex, and ties it with the same vertex reached through a midpoint. Its queue events are hand-assigned; no fixture reaches a vertex-exact queue event.
- **After-stop crossings (decided: ignored by rule):** A trace is truncated at its first registered stop and becomes inactive. Later crossings on that chord are never registered. Production first-stop selection is the event queue. Its witness is `TraceTerminationCorrection.ArcLengthQueueOrdersByExactArrivalBeforeIndex` together with `ArcLengthOrderOnSumsOfRadicalsIsExact` (a 2^-60 arrival difference orders the earlier event first).
- **Legacy diagnostic (B15):** `finalize_field_aligned_events` is the finalizer of the legacy diagnostic observation (the contact census path). It does not feed production and is out of scope here.
- **Symmetric collision (B9):** The "both stop" branch for a shared carrier point on distinct faces is the declared symmetric tie rule. It reads no index order and is consistent with E02-T02. It applies only to an exact tie. Equal sums are proven equal exactly, by cancelling shared radicands and by square class. Only a genuinely unequal pair left undecided at the local width limit, or a check that would exceed that limit, is refused at contact decisions; the queue falls back to the identity order for it.
- **Index tie-breaks (B5, B7):** A bare container-index tie-break is forbidden by E02-T02. A seniority taken from a declared semantic order is allowed if it is documented. `BarycentricTime` and `TraceSeniority` were removed from `FieldTraceArrivalPriority`. The queue's identity fallback for exactly tied events (source face, trace and segment ids) is row-order dependent and is routed to E02-T20.
- **Arc-length priority (B2, P):** The arc-length radical comparison is a P (proposal) site. Slice E decides its sign exactly by outward rational enclosures, refined up to the local limit. Equal sums are proven equal exactly, by square class. A genuinely unequal pair whose sign is still undecided at the local limit is unresolved: the queue falls back to the identity order, and a contact decision refuses with `ContactArrivalOrderUnresolvedAtWidthLimit`. The typed-indeterminate rule of E02-T10 (length rule, DESIGN 68) applies to X sites that decide an event; B2 is a P site, so that rule does not apply here.
- **Routing:** Sites outside this card are routed by file and function on their owning cards: E02-T12, E02-T21, E02-T26, E02-T27, E02-T30 and E02-T31.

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
- **Test evidence:** Permute source rows for fixed seeds and compare the canonical output. Include coincident vertices with distinct bindings. Row permutation through field-aligned tracing with exactly tied arrivals must leave the event order and the contact outcome unchanged.
- **Acceptance:** Row permutation leaves the semantic output unchanged. Contradictory coincident points refuse.

### E02-T21 — Canonicalize output numbering or carry a transported identity map (M)

- **Purpose:** Output vertex, edge, and face numbers follow the emission order of the arrangement.
- **Depends:** E02-T02.
- **Output / action:** Choose one canonical numbering, or carry an explicit transported identity map between representations. Record the decision in the architecture.
- **Test evidence:** Compare outputs under fixed-seed row permutations up to isomorphism, and check the map where one is carried.
- **Acceptance:** Numbering does not change the semantic result. The chosen numbering or map is verified on each test fixture.
- **Routed from E02-T17:** the discrete identity sorts `field_aligned_sort_event` and `field_aligned_sort_events` in `src/geometry/SurfaceCellTracing.cpp`. They order incidences by (trace, port, role) and events by (face, edge, kind, node, incidences), and the finalize step calls them last.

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

### E02-T28 — Make the accept path exact and timing-free (L)

- **Purpose:** The final accept decision depends only on exact topology and embedding facts. Wall time and slack do not enter it.
- **Depends:** E02-T15.
- **Output / action:** Split into two slices. Slice 2a-1: the shared exact predicate set `exact_predicates` in `include/directional/numerics/ExactGeometry.h` (exact binary64 decoding, 2D and 3D orientation, point-on-segment, segment-triangle, and triangle-triangle contact with exact allowed points) becomes the only orientation and contact decision in `include/directional/validation/MeshValidator.h`, in `src/validation/SourceAuthoritativeMeshValidator.cpp` (`triangles_intersect`, `triangulate_faces`, `quad_fan_corner`, the flipped-face test, and the T-junction test), and in `src/bench/BenchmarkQuality.cpp`. `MeshValidatorOptions::geometricTolerance` is removed; it had no other meaning. Slice 2a-2: replace the tolerances in `src/geometry/PureQuadCompletion.cpp` (`quad_embedding_failure` and the completion gates), the quality and timing terms in `src/geometry/SurfaceMeshOptimizer.cpp` (`validate_final_surface_mesh`: quality thresholds become named soft misses, and the optimizer timing term leaves `report.accepted`), and the pipeline timing gate and its hash and failure-count terms in `src/pipeline/RemeshPipeline.cpp`. The E-carrier sites (source position tolerance, barycentric tests, `SourcePositionMismatch`, domain ownership, stitch position) belong to E02-T30. The `orient2d` copy in `src/geometry/SurfaceCellTracing.cpp` belongs to E02-T27. Slice 2a-2 decisions: the completion cone and the validator's convexity and Jacobian sign use the exact unnormalized normal of the quad's source face or faces, oriented by vertex order; a quad with a corner that has no lineage keeps the floating check, which E02-T30 owns. The sixteen quality thresholds are named soft misses in `SurfaceFinalValidationReport::softMisses`. The valence target is an exact squared test.
- **Test evidence:** Slice 2a-1: near touch at 1e-12 and 1e-10 classifies by the exact sign; exact touch at a shared vertex is allowed and at a non-shared point is refused; a face at 1e-300 extent is non-degenerate. Slice 2a-2: the timing witness (forced slow and fast optimizer timing, gate enabled) gives the same accepted verdict.
- **Acceptance:** The accept path uses no tolerance. The near-touch and exact-touch witnesses classify exactly. The timing witness returns the same verdict.

### E02-T25 — Decide trace branches and continuations exactly (M)

- **Purpose:** Each branch, continuation, and face-entry choice follows from an exact comparison. Slack does not pick a winner.
- **Depends:** E02-T08, E02-T10, and E02-T28.
- **Output / action:** Re-check each listed site against the exact accept path from E02-T28. A site whose outcome that path verifies exactly becomes P: record its verifier and do not replace it. Replace only the sites that remain X. In `src/geometry/SurfaceCellTracing.cpp`, replace the slack ties in `resolve_branch_transition` and `continuation_is_better` with exact comparisons. Replace the `acos` ranking in `resolve_vertex_continuation` with an exact order. Replace the derivative sign tests in `orient_transition_into_face_from_edge`, `direction_enters_face_from_vertex`, and `transport_direction_between_faces` with exact barycentric-derivative signs. In `build_surface_cell_network`, replace the wedge `acos(start·end)` fold with an exact sector test. The wedge `atan2` in the same function (`src/geometry/SurfaceCellTracing.cpp` ~24722) takes the same exact sector test. Replace the periodic ring-candidate `acos` score in `build_periodic_annulus_phase_front_for_faces` (`src/geometry/SurfaceCellTracing.cpp` ~17449) with an exact order. Scope includes every zero-threshold sign test on a floating value inside these functions.
- **Test evidence:** Near-tie: two continuations whose turns differ by one binary64 step rank by exact order. Exact tie: two continuations with equal turns fall to the declared index rule. Reflex: a wedge of 240 degrees keeps 240 degrees.
- **Acceptance:** No replaced rule uses a tolerance. The near-tie witness ranks by exact order. The exact-tie witness follows the declared index rule. The reflex witness keeps its sector. Each listed site is recorded as P with its verifier, or replaced; none stays X by default.
- **Routed from E02-T11:** `transport_direction_between_faces` in `src/geometry/SurfaceCellTracing.cpp` transports a direction by a floating normal and a Rodrigues rotation. Its result feeds `resolve_branch_transition` and the branch transitions. Replace it with the hinge-frame transport in `docs/DESIGN.md` ("Connection and holonomy").

### E02-T26 — Make rail-follow, support, and recovery decisions exact (L)

- **Purpose:** Rail following, support classification, and source-quad recovery do not depend on binary64 slack.
- **Depends:** E02-T06, E02-T07, E02-T09, E02-T10, and E02-T28.
- **Output / action:** Re-check each listed site against the exact accept path from E02-T28. A site whose outcome that path verifies exactly becomes P: record its verifier and do not replace it. Replace only the sites that remain X. In `src/geometry/SurfaceCellTracing.cpp`, replace the `railAlignment >= 0.7` tests in `trace_surface_field` and the rail-follow test with an exact alignment rule. Replace the position and parameter slack in `rail_sample_geometry_is_valid` and `rail_interval_refs`. Replace the seed blend clamp (lower bound 1e-12) in `generate_deterministic_surface_seeds` with an exact seed rule. In `src/geometry/SurfaceOptimizationRailConstraints.cpp`, replace the `abs(ta·tb) < 0.999` parallel tests. In `src/pipeline/RemeshPipeline.cpp`, replace the barycentric support test (`<= 1e-10`) in `make_source_grid_recovery_target_size`, its relaxation validity test (`+ 1e-12`), the recovery target merge (1e-12 relative) in `remesh_surface_cell_components_from_cross_field_aggregate_impl`, the score near-tie (`<= 1e-10`) and coplanarity test in `recover_unique_field_aligned_source_quads`, and the effort equality (1e-12) in `cross_field_transitions_match_source_edges`. In `src/pipeline/RemeshPipeline.cpp`, replace the 1e-12 norm tests in `source_quad_edge_family` with exact tests. In `finalize_surface_cell_raw_cross_field`, derive the singularity index as an exact integer from the exact field instead of `std::round` of a floating value. Scope includes every zero-threshold sign test on a floating value inside these functions.
- **Test evidence:** Near-tie: a support at 1e-10 plus one binary64 step classifies by exact value. Exact tie: a support exactly on a corner stays supported. Rail: an alignment exactly at the declared cosine and one step below classify differently. Singularity: an integer index is kept, and a non-integer index returns a typed refusal.
- **Acceptance:** No replaced rule uses a tolerance. Each witness gives its exact-order result. A non-integer singularity index returns a typed refusal and is not rounded. Each listed site is recorded as P with its verifier, or replaced; none stays X by default.
- **Routed from E02-T17:** the `railAlignment >= 0.7` initial-edge and rail tests in `trace_surface_field` (`src/geometry/SurfaceCellTracing.cpp`). There are two sites in that function, one at the initial edge and one at the rail test.

### E02-T27 — Make arrangement, phase-front, and incidence predicates exact (L)

- **Purpose:** Event order, incidence, and phase-front authority come from exact predicates.
- **Depends:** E02-T10, E02-T18, E02-T24, and E02-T28.
- **Output / action:** Re-check each listed site against the exact accept path from E02-T28. A site whose outcome that path verifies exactly becomes P: record its verifier and do not replace it. Replace only the sites that remain X. In `src/geometry/SurfaceArrangement.cpp`, replace the 1e-12 slack in `segment_intersection_params`, the area, normal, and orientation thresholds in `polygon_geometry`, the angle and parameter order in `vertex_corner_angle` and `intrinsic_vertex_outgoing_parameter`, and the tests in `adjacent_face_across_vertex_edge`, `polygon_area`, `consecutive_halfedge_alignment`, and `build_source_boundary_topology` with exact predicates. In `src/geometry/SurfaceCellTracing.cpp`, replace the tolerance tests in `segments_intersect_2d`, `point_on_segment_2d`, `segments_intersect_beyond_shared_endpoint_2d`, `classify_quad_loop`, `directed_face_side`, `ordered_vertex_fan_path`, `segment_on_source`, `point_on_source`, `build_planar_phase_frame`, `orient_and_validate_phase_front_cell`, and `assign_open_front_boundary_authority`. Replace the `256 * epsilon * scale` tolerance in `build_periodic_annulus_phase_front_for_faces`, the path-closure and loop-normal tests in `build_periodic_annulus_phase_front_for_faces` and `build_curved_bounded_disk_phase_front_for_faces`, and the phase-choice and coefficient tests in `build_surface_cell_network`. In `src/geometry/PatchDescriptor.cpp`, replace the completion-pass tolerances in `complete_surface_cell_complex_pass` with exact tests. In `src/authority/FieldTransportAtlas.cpp`, replace the closed-wedge membership tolerance in `direction_in_closed_vertex_wedge` with an exact membership test. Scope includes every zero-threshold sign test on a floating value inside these functions. The `orient2d` copy in `src/geometry/SurfaceCellTracing.cpp` is replaced with the shared exact predicate from E02-T28 under this card.
- **Test evidence:** Near-tie: two segments that touch by one binary64 step in a parameter classify by exact order. Exact tie: a shared endpoint follows the declared incidence rule. Wedge: a direction exactly on a closed wedge boundary is classified exactly.
- **Acceptance:** No replaced rule uses a tolerance. The near-tie and exact-tie witnesses classify as specified. The wedge witness is classified exactly on both boundaries. Each listed site is recorded as P with its verifier, or replaced; none stays X by default.
- **Routed from E02-T17:** (a) in `build_surface_cell_complex` (`src/geometry/SurfaceArrangement.cpp`), the split-parameter pass that filters to `[-1e-12, 1+1e-12]`, clamps, sorts and merges with `1e-10`, and drops intervals of width `1e-12` or less. This pass is outside the canonicalization range named above. The canonical-split merge inside the named range is also this card's. (b) In `src/geometry/SurfaceCellTracing.cpp`, the coverage-break sort and merge in `segment_on_source` (merge `1e-11`), `periodic_chart_segment` and `bounded_disk_chart_segment` (merge `1e-10`). These are phase-front sites.
- **Binary64 support sites:** Each takes arrangement or phase-front points: `interpolated_barycentric` and its range check in `subdivide_surface_cell_complex_edges` (`src/geometry/SurfaceCellFeasibilityRepair.cpp`); `canonicalize_barycentric`, `local_edge_parameter`, and `source_vertex` in `src/geometry/SurfaceArrangement.cpp`, with the segment split-parameter canonicalization in `build_surface_cell_complex` (lines 2004-2095); `SourceChartTransitionGraph::rebind` and `resolve_entity` in `include/directional/geometry/SourceChartTransitions.h`, for their arrangement and phase-front callers; `point_on_source`, `segment_on_source`, `shared_transition_vertex`, `periodic_chart_segment`, and `bounded_disk_chart_segment` in `src/geometry/SurfaceCellTracing.cpp`, with the `resolve_entity` calls in `publish_cell_side_routes` (same file); and the `SurfacePointSourceSupportResolver` use in `complete_surface_cell_complex_pass` (`src/geometry/PatchDescriptor.cpp`). Bounded-disk lattice nodes of the curved producer no longer use the `kPeriodicChartCoverageTolerance` check: E02-T12 locates them exactly.
- **Routed from E02-T12 (tolerance sites):** (a) The 1e-10 binary64 phase compare in `SurfaceQuotientProducer::produce` (`src/pipeline/RemeshPipeline.cpp` ~5899). (b) The `polygonTolerance` polygon closure check in `build_curved_bounded_disk_phase_front_for_faces` (`src/geometry/SurfaceCellTracing.cpp` ~20769). (c) The 1e-10 snaps in `canonicalize_periodic_chart_barycentric` (`src/geometry/SurfaceCellTracing.cpp` ~16377-16433). (d) The 1e-12 parameter range test in `accepted_boundary_trace_point` (`src/geometry/SurfaceCellTracing.cpp` ~95).
- **Reciprocal isolation evidence:** `reciprocal_isolation_evidence` in `src/pipeline/RemeshPipeline.cpp` depends on the bounded-disk chart being the harmonic placement rather than any certified chart. DESIGN accepts any certified chart, so this check must become independent of the placement.
- **Bounded-disk side clip:** An exact side clip, without the coverage, merge, and snap tolerances of `clip_bounded_disk_side`, is parked. Exact segment endpoint carriers now exist (`SurfaceTraceSegment::startExactPoint` and `endExactPoint`). The remaining prerequisite is exact downstream classification of near-vertex piece ends: a piece end whose exact barycentric is 1 - eps publishes 1.0 as its binary64 value, so the exact clip must neither snap it nor refuse it. The parked exact clip refused the torus quotient fixture (`MultiplePeriodicRelationsSurviveRelationReorderingByExplicitOwner`) with `InvalidBoundedDiskChart`; the 1 - eps cause is inferred from its zero/one refusal and is not yet confirmed by a side dump. `ExactHardRailCounterpartsStitchAcrossTopologyRegions` (hard-rail fixture) passes with the latest exact clip attempt.

### E02-T29 — Decide feature sharpness, relief ties, and flow-rep affinity exactly (L)

- **Purpose:** Feature corners, relief roots, and retained flow-rep arcs do not flip on slack.
- **Depends:** E02-T02, E02-T08, E02-T10, and E02-T28.
- **Output / action:** Re-check each listed site against the exact accept path from E02-T28. A site whose outcome that path verifies exactly becomes P: record its verifier and do not replace it. Replace only the sites that remain X. In `include/directional/geometry/AdaptiveFeatureMap.h`, the tangent continuation test in `tangent_compatible_at_vertex` adopts the inclusive corner rule of `docs/ARCHITECTURE.md` ("Feature corner rule", decided in E02-T08): the unsigned turn is compared in cosine form against the threshold, with the exact 90-degree value, and is never folded. It currently compares an `acos` turn with `<=`. `is_corner` already follows that rule and is not changed. In `src/geometry/ReliefTopology.cpp`, sort persistence pairs in `compute_relief_persistence_pairs` by the exact gap (`ExactReliefOrder`), replace the 1e-14 tie slack in `watershed_to_roots` and `select_relief_roots`, and give `normalized_dijkstra_to_roots` a total tie rule. In `src/geometry/SurfaceCellTracing.cpp`, give `intrinsic_distances_from_points` a total tie rule. In `classify_source_surface_labels`, replace the sharp-bend dot test and the `normalCompatibility` threshold (default 0.25) with an exact rule. In `src/geometry/FlowRepStrands.cpp`, replace the `parallel < 0.25` affinity, the `parallelDotThreshold` (0.94), and the `adjacentDistance` (1e-8) tests in `compute_flow_rep_affinity` and their use in `select_sparse_flow_rep_network` with exact comparisons. The barycentric validity test `valid_barycentric` in `src/geometry/FlowRepStrands.cpp` (sum and range within a tolerance) is replaced with an exact check under this card. The 1e9 rounded-barycentric hash in `endpoint_key` (`src/geometry/FlowRepStrands.cpp`) is a flow-rep identity key and is replaced under this card. Scope includes every zero-threshold sign test on a floating value inside these functions.
- **Test evidence:** Near tie: two relief costs one binary64 step apart select the lower cost exactly. Exact tie: equal costs select by the declared vertex rule. Corner: a dihedral exactly at the threshold gets one answer in both the corner and tangent tests. Flow rep: two arcs with dot exactly 0.94, and one step below it, classify exactly.
- **Acceptance:** No replaced rule uses a tolerance. Each witness gives its exact-tie or exact-order result. The corner test and the tangent test agree at the threshold. Each listed site is recorded as P with its verifier, or replaced; none stays X by default.

### E02-T30 — Check source position and ownership exactly with exact carriers (M)

- **Purpose:** Source position, barycentric authority, and domain ownership decisions use exact carriers, so source identity does not depend on a length tolerance.
- **Depends:** E02-T10 and E02-T28.
- **Output / action:** Replace the E-carrier sites that remain after E02-T28: the barycentric sum (1e-7) and range (-1e-8 to 1+1e-8) tests and the `SourcePositionMismatch` test in `validate_source_authoritative_surface_mesh` (`src/validation/SourceAuthoritativeMeshValidator.cpp`); the `source_position_tolerance` they use (`src/validation/SourceAuthoritativeMeshValidator.cpp`, `src/geometry/PatchDescriptor.cpp`); the domain-ownership weight-sum test (`weightSum <= 1e-15`) in `validate_completion_domain_ownership` and the stitch position check in `stitch_pure_quad_patches` (`src/geometry/PureQuadCompletion.cpp`). The two lineage-free floating fallbacks left by E02-T28 are owned here: `floating_source_orientation_passes` in `src/geometry/PureQuadCompletion.cpp` (quads with a corner that has no lineage), and the no-reference-face convexity fallback in `validate_final_surface_mesh` (`src/geometry/SurfaceMeshOptimizer.cpp`). The `SurfaceProductVerifier` weight-sum and midpoint tests in `verify_records_with_diagnostic_authority` (`src/pipeline/RemeshPipeline.cpp`, the 1e-8 tests at lines 8774-8813 and 9025-9026) are accept-path tests: they are X and are replaced here, never P. Each D3 corner whose supporting source face cannot be recovered from lineage keeps its current check until this card replaces it. Feature fidelity has no other owner in the epics: `featureMax` and `featureP95` are computed in `validate_final_surface_mesh` (`src/geometry/SurfaceMeshOptimizer.cpp`) but do not enter the verdict. This card adds a hard check that refuses on a feature fidelity miss (`docs/DESIGN.md`, "Topology, source ownership, feature fidelity and hard constraints have no quality waiver").
- **Test evidence:** Near position: a point 1e-12 off its source position is refused by the exact carrier. Exact position: an exact source point is accepted. Feature fidelity: a miss on a feature vertex refuses the verdict.
- **Acceptance:** No E-carrier site uses a length tolerance. A feature fidelity miss refuses the verdict. Both lineage-free floating fallbacks (`floating_source_orientation_passes` and the no-reference-face convexity fallback) are either exact or refuse; neither floating check remains. Each D3 corner without lineage support is listed in this card's report.
- **Routed from E02-T17:** `build_domain_identity_audit` in `src/geometry/PatchDescriptor.cpp`, in its accept test on barycentric points (range `-1e-10` to `1+1e-10`, sum within `1e-8`). This is an ownership check, not a completion-pass check.
- **Binary64 support sites:** Each takes ownership or output-validator points: `project_triangle` in `include/directional/geometry/SurfacePoint.h` (its 1e-10 snap), with its identity caller `project_to_provenance_entity` in `src/geometry/SurfaceMeshOptimizer.cpp`; `provenance_is_complete` in `src/geometry/SurfaceMeshOptimizer.cpp`; `provenance_supports_bound_interval_sheet` in `src/geometry/SurfaceOptimizationRailConstraints.cpp`; `build_domain_identity_audit` in `src/geometry/PatchDescriptor.cpp`; `close_lineage_source_authority_with_graph`, `validate_materialized_completion_domain_ownership`, `validate_completion_domain_ownership`, `complete_pure_quad_patch`, and `stitch_pure_quad_patches` in `src/geometry/PureQuadCompletion.cpp`, with their resolver and `rebind` uses; `SourcePointLabelSupport` in `include/directional/validation/SourceAuthoritativeMeshValidator.h`, with its `rebind` call in `src/validation/SourceAuthoritativeMeshValidator.cpp`; and the resolver use in `SurfaceProductVerifier::verify_records_with_diagnostic_authority` (`src/pipeline/RemeshPipeline.cpp`).

### E02-T31 — Decide walk predicates and keys on exact walk points (L)

- **Purpose:** The walk and the identity keys built from its points decide event order, closure, source identity, and repeat detection from binary64 values. This card gives them exact carriers and exact predicates.
- **Depends:** E02-T12 and E02-T17.
- **Output / action:** Every walk point that E02-T12's exact walk produces sets `SurfaceTracePoint::exactPoint`. Replace the binary64 tests with exact predicates that reuse `exact_predicates` (`include/directional/numerics/ExactGeometry.h`) and the canonical rules in `ExactSourcePath.h`. In `src/geometry/SurfaceCellTracing.cpp`, these are the initial-edge and exit-edge tests, the corner stop, and the repeat classification in `trace_surface_field`; the flowline and crossing tests in `intersect_proposal_flowlines` and `extract_proposal_flowline_path`; the closure tests in `make_surface_cell_proposal`, `make_intersection_surface_cell_proposal`, and `validate_closed_boundary_paths`; and the frame degeneracy test in `make_intersection_surface_cell_proposal`. Replace the repeat key in `SurfaceTraceState` and `quantized_barycentric_value` with exact points. Replace the identity and order keys listed under the slice B dispositions below. The length gates (`trace_path_length`, and the minimum and maximum side checks in both proposal builders) are P (proposal) sites. The exact accept path verifies them: `validate_completed_output_lineage`, `quad_embedding_failure`, and `validate_final_surface_mesh`. Their floating sum of square roots is replaced by a declared rational surrogate, as DESIGN allows for proposal metrics. Record each verifier named here. The length rule is in E02-T10. Re-check each listed item against the exact accept path from E02-T28. A site that path verifies exactly becomes P, and its verifier is recorded. A key or test that decides source identity, event order, or repeat detection is replaced.
- **Slice B dispositions (no key is replaced until this card's exact carriers exist):** Each key below decides source identity, event order, repeat detection, or an authority-validator result, so each is X. None is P, and validators are never P. Each key's input is a binary64 walk, seed, or arrangement point today. A key built from a rounded double is not an option, and a mixed exact and rounded key is unsound.
  - `make_node_key` (K01) takes a binary64 `Eigen::Vector2d` uv.
  - `SurfaceTraceState` and `quantized_barycentric_value` (K02): walk points are binary64 after the first step.
  - `initialize_seed` 1e15 key (K03): rail samples, adaptive blends, and edge samples are binary64.
  - Curved-disk boundary hash (K04): run lengths and vertex coordinates are binary64. The hash keys exact points, not lengths.
  - Arrangement parameter keys (K05, K06): `sourceT0` and `railT0` are binary64 record fields.
  - Provenance merge check `SurfaceArrangement.cpp` (about line 2253, `1e-12` on `sourceT` and `railT`): it decides provenance deduplication.
  - `PatchDescriptor` `quantized_parameter` identity values (K07): barycentric weights and provenance parameters are binary64.
  - `stable_patch_owner` (K08): hashes binary64 `vertexPositions`.
  - `validate_phase_front_authority_after_a5` same-point lambdas (K11): compare binary64 barycentrics and phase.
  - Each replaced key has witnesses (near-tie, exact-tie, RepeatedState) with its site.
- **Binary64 support sites and resolver:** This card removes `SurfacePointSourceSupportResolver` (`include/directional/geometry/SurfacePointSupport.h`) and migrates its last callers. Its own walk-fed sites are `trace_point_is_valid` in `src/geometry/SurfaceCellTracing.cpp`, and the resolver constructions and certified-seam direction checks in `SurfaceOccurrenceComplexProducer::produce` and `SourceAttachedGeometryProducer::produce` (`src/pipeline/RemeshPipeline.cpp`). The arrangement, phase-front, and ownership sites are listed on E02-T27 and E02-T30.
- **Resolver removal order:** The resolver-removal item depends on E02-T27 and E02-T30, whose callers migrate first.
- **Test evidence:** Each replaced predicate and key has a near-tie witness (one binary64 step) and an exact-tie witness. Repeat: two points 1e-10 apart stay distinct, and the same exact point repeats. Walk exit: an edge exit read from the reversed edge has 1−t, and a face-interior exit and a vertex hit classify exactly. Flowline: an endpoint 1e-13 beyond a segment boundary classifies exactly. Length gate: the declared surrogate is recorded, and its verifier refuses an inexact claim.
- **Acceptance:** No replaced rule uses a tolerance. Each witness gives its exact-order or exact-tie result. Every walk point carries an exact carrier. The length gates are P with their named verifiers. Each listed site is recorded as P with its verifier, or replaced. None stays X by default.
- **Routed from E02-T17:** in `trace_surface_field` (`src/geometry/SurfaceCellTracing.cpp`), the exit selection with its `1e-14` and `1e-12` tests and the corner-index tie, and the `nextBary` snap (`1e-10`) and renormalisation (`1e-14` sum). In `build_surface_cell_complex` (`src/geometry/SurfaceArrangement.cpp`), the provenance merge on `sourceT` and `railT` (`1e-12`), which decides deduplication. The walk and flowline functions named above are also this card's.
