# M6-CP3-DEFN-P13-A4-SPHERE-ASSEMBLY — exact sphere assembly, geometry and validation (2026-11-29 UTC)

## Situation

Re-ordered by [TB-REV-201 adv.](Architecture_M6_CP3_TB_REV_201_Adversarial_Review_20261129.md) QQ1–QQ4. This turn freezes two compile-only CBs and one shared gate. All are pure functions, sphere only, with no pipeline or dispatch change:
- **CB-232:** the exact assembly of the eight sphere regions into one closed quad complex. It is the first global test of the OO3 predictions.
- **CB-233:** A7 geometry and A8 validation for that complex.

Runtime-free: nothing was built or run, and no product, test or selector byte changes on the branch. The Opus author hit a rate limit and was resumed after it reset, against unchanged origin `850ec6885`.

## SA1 — CB-232: exact sphere assembly

**Function.** `assemble_certified_quad_complex(plan, schedules, sides, supports, seams, workLimit)` in `CertifiedQuadComplexAssembly.{h,cpp}` returns an `AssembledQuadComplex`:
- vertices, each with one `ExactSourcePoint` and the list of its {region, localVertex} origins;
- quads, as `array<size_t,4>`.

**Merge rule** (DESIGN §3 A6: "only certified equivalences merge occurrences"):
- Span ends (walk index 0 and n) are joined at the schedule side's start and end walk nodes.
- Certified seams join walk index i with n−i, for interior i.
- No other merge is made. In particular, vertices are never merged because their points are equal.
- Each identified class must share one canonical point, or the assembly refuses `IdentifiedPointsDiffer`.

**Typed refusals:**
- `InputMismatch`;
- `IdentifiedPointsDiffer`;
- `OpenOrNonManifoldEdge` (including a quad that repeats a vertex);
- `InconsistentOrientation`;
- `Disconnected`;
- `WorkLimitExceeded`.

The product holds no doubles.

## SA2 — CB-233: A7 geometry and A8 validation

- **A7.** `evaluate_exact_source_point` takes the exact sum of weight × dyadic coordinate, reading each `double` coordinate exactly, and rounds once to the nearest double, ties to even.
- **Mesh.** `assembled_quad_mesh` builds a `PureQuadMesh` with only vertices, positions and quads filled. Lineage is left at its defaults rather than invented, because `validate_pure_quad_completion` (`PureQuadCompletion.cpp:4219`) reads only those three fields.
- **A8.** The test asserts pure quads, a manifold mesh and χ = 2, using `pure_quad_detail::mesh_euler_characteristic`.
- **Inverted elements are a receipt, not an assertion (QQ3).** The receipt also prints degenerate quads, T-junctions, self-intersections, edge-length and quad-area ranges, an opposed-normal count, and how many coordinates plain double arithmetic gets differently.
  - **Accepted deviation:** the opposed-normal count compares each quad's vector area with the area-weighted source normals at its four corners, not at its centroid. The centroid is never located on the source.

## SA3 — Tests

All tests are new cases in `directional_compiled_api_tests`, appended after the existing ones, and run on the sphere only.

**`CertifiedQuadComplexAssembly`:**
- **All eight regions assemble into one closed complex.**
- **The predicted counts and valences hold.** Test-side counters computed from the returned quads must give:
  - F = 7270, E = 14540, V = 7272;
  - 14 valence-3 and 6 valence-5 vertices, with every other vertex valence 4 and only valences 3, 4 and 5 occurring;
  - χ = 2, in one component.
- **Every vertex point equals its provenance points.** The number of origins must also equal the number of region-local vertices.
- **Walk-node vertices are the plan's node points.** The node points come from the ends of the arc source paths, and there must be 12 nodes.
- **Determinism:** repeated assemblies are equal.
- **Receipt:** printed.
- **Each tamper is refused for its own reason:**
  - dropping a seam with count ≥ 2 gives `OpenOrNonManifoldEdge`;
  - setting one seam vertex to its neighbour's point, after asserting the two differ, gives `IdentifiedPointsDiffer`;
  - adding a local vertex with the same point as a seam vertex, and substituting it in that region's quads, gives `OpenOrNonManifoldEdge`. The new vertex is never merged because nothing pairs it.
- **Carried to the hardening turn:** `WorkLimitExceeded` and `InconsistentOrientation` have no witness yet.

**`AssembledQuadMeshGeometry`:**
- **Evaluation rounds the exact sum once.** The test picks a face-point vertex whose barycentric coordinates are not integers. It recomputes the exact sum with `mpq`, reading each double through `frexp`, and checks the result is no farther from the exact value than either neighbouring double. A second evaluation must be bit-equal.
- **Repeated meshes are bit-equal and match the evaluator.**
- **The sphere mesh validates as a closed, manifold, pure-quad mesh.** The test also checks the row count and that every id is valid, so the validator's edge check cannot be skipped silently.
- **Receipt:** printed.

## SA4 — Frozen successors

The exact identities are in the [exact manifest](gates/Architecture_M6_CP3_CB232_CB233_TB202_Sphere_Assembly_Exact_Manifest.md).

| CB | Diff | SHA-256 | Size | New gate rows |
|---|---|---|---|---|
| CB-232 | [`…CB232_P13_Exact_Sphere_Assembly_Exact.diff`](Architecture_M6_CP3_CB232_P13_Exact_Sphere_Assembly_Exact.diff) | `84f84819c806ad466a8f009d451d7bb5f7aeba72b51328d6b56d94b4dfac606d` | 32,556 B, +719/−0 | 1062–1068 |
| CB-233 (on CB-232) | [`…CB233_P13_Sphere_Geometry_And_Validation_Exact.diff`](Architecture_M6_CP3_CB233_P13_Sphere_Geometry_And_Validation_Exact.diff) | `8c4555740a34dfde43beb7eb0152622319ffd7e3f67e47b7423a731d7cfe7df1` | 17,559 B, +339/−0 | 1069–1072 |

**TB-EXEC-202:**
- All 1072 rows must pass.
- Rows 1–1061 must be N1–N3-equal to TB201.
- The receipts in rows 1067 and 1072 are recorded verbatim.

**Falsifiers:**

| Failing row | What it falsifies |
|---|---|
| 1063 | OO3. Record the measured V, E, F and valence census; do not adapt. |
| 1062 or 1071 | Names its typed refusal or validator finding. |
| 1068 | A witness is vacuous. |
| 1072 with a non-zero inverted count | Nothing. It is a measurement for the OO4 census. |

**Risk:** the validator does about 2e8 linear lookups and runs twice, so rows 1071–1072 may be slow.

**Authoring and review.** An Opus sub-agent wrote both diffs against SA1 and SA2 with no stop. I reviewed:
- that merges come only from certified sources;
- that the OO3 counters live in test code;
- the honesty of the extra-vertex tamper;
- that the validator fields are genuinely filled, with no fake lineage;
- the receipt-only treatment of inversion.

**Verification** (independent Haiku pass, syntax only; this is not compile evidence):
- Both diffs apply in order on `850ec6885` and reverse-apply in order exactly. Their hashes, sizes and line counts match.
- The CB-233 test-file postimage is `4272b292aff622c26459c11784631363a6403078d0bdb2d255603624e1b37d2f`. The verifier and the gate-file preparer computed it independently, and the manifest uses it. The author reported `5097905a…`, which was a reporting slip; the diff bytes are authoritative.
- The test hunks only append.
- `-fsyntax-only` gives 0 errors at every step. The test file's 24 warnings are unchanged, and the warnings in the new `.cpp` files all come from existing headers.
- Each CMake change adds one file, there are no plan identifiers, and there is no production caller.
- **Merge rule:** a union-find structure. Classes are joined only through the node-key map (`:182`) and certified seam pairs (`:208`). Points are compared only to refuse `IdentifiedPointsDiffer` (`:225–226`).
- **Test (b)** uses its own test-side census (`:3659`) and asserts every OO3 figure (`:3726–3738`).
- **The validator** reads only `quads`, `vertexPositions` and `vertices` (`PureQuadCompletion.cpp:4219–4294`).
- **Doubles in CB-233:** the input coordinates are read and converted exactly to `mpq` (`AssembledQuadMeshGeometry.cpp:56`), rounding happens once at `:19–25`, and the output positions are doubles. The verifier flagged the exact input read as a mismatch, but it is the specified dyadic read, so I don't accept it as a defect.

**Gate manifest:** 1072 rows, SHA-256 `22e4078aa5f2b11007c5daaa982ca556493c53270201a639f79af869e3d785c4`. Its header plus rows 1–1061 equal TB201's `b86a8347…08ea`, and membership is 1153. The comparator is TB201 result `15309579314`.

## Turn sequence

1. CB-232 — NEXT. Compile only.
2. CB-233. Compile only.
3. TB-EXEC-202, then TB-REV-202.
4. DEFN production-readiness hardening, then CB, TB and review. It covers:
   - HH2: an aggregate budget;
   - PP1: an independent seam inventory;
   - witnesses for `WorkLimitExceeded` and `InconsistentOrientation` in the assembly.
5. Sphere quality census (OO4): DESIGN §2.1 invariants versus the A8 gates, and the classification of inversion.
6. DEFN 65D per-disc dispatch: an option-off build first, then a separate switch-on.
7. DEFN four-sided domain completion (O53, HH1).
8. Rail/cut corners and chained seams (GG3) → Vase → O50 → O41 and the switch.

## Closeout

| Duty | Answer |
|---|---|
| Prior obligations | QQ2 and QQ3 are frozen. OO3 is a hard falsifier, and OO4 is scheduled. PP1, HH2, O53, HH1 and GG3 are carried, along with the two missing assembly witnesses. |
| Owner questions | None. |
| Boundary | Runtime-free. Definition, frozen diffs and manifest only. |
