# M6-CP3-DEFN-P13-SPHERE-QUALITY-CENSUS — exhaustive quality census and region-draft determinism (2026-11-30 UTC)

## Situation

This turn was defined by [TB-REV-203R adv.](Architecture_M6_CP3_TB_REV_203R_Adversarial_Review_20261130.md):
- UU2: OO4's "3 self-intersecting" is a lower bound, because the validator's inter-face check stops at its first hit;
- UU3: N3 record-order drift on feature-rail rows.

It freezes two compile-only, tests-only CBs and one gate. It is runtime-free: nothing was built or run, and no product, test or selector byte changes on the branch. It decides no quality tier. The owner's Certified-vs-D1 question waits for the CB-238 census measured in TB-EXEC-204.

## QC1 — CB-238: exhaustive sphere quality census (UU2, RR3, DESIGN §2.1 item 10)

New test `AssembledQuadMeshGeometry.SphereQualityCensusNamesEveryHit` in `directional_compiled_api_tests`, gate row 1083.

**Predicate access.** It uses no copy or reimplementation of the private predicates. It calls the public `MeshValidator::validate_surface_mesh` with default options (tolerance 1e-9, the same call `PureQuadCompletion.cpp:4249` makes) on small sub-meshes whose coordinates are copied bit for bit:
- **Quads:** a one-face mesh per quad, for `quad_self_intersects`.
- **Pairs:** a two-face mesh per pair of faces that share no vertex, with corners in their original order, so the fan triangles are the same. The pair is a hit when face 1 has more `SelfIntersectingFace` issues than its own quad test explains.
  - I checked that the validator has no early return before the face-to-face pass (`MeshValidator.h:92–226`). An open boundary does not stop it.
  - There is no early return across pairs.
  - Pairs that share a vertex are skipped, which is the validator's own rule (`faces_share_vertex`). So the census inherits the validator's scope. Adjacent-face folds are measured only through the opposing-normal count.

**Output.** Every hit is printed with:
- its face id or ids;
- the predicate that fired;
- the regions, taken from `complex.vertices[v].origins`.

The opposing-normal faces are printed with their regions, using the existing receipt's definition (tests `:4089–4129`), followed by summary counts.

**Pruning.** A pair is skipped only when both faces pass a conditioning guard (twice each fan triangle's area ≥ 1e-3 × its longest edge squared) and the faces' boxes, each widened by 1e-6 · max(1, extent), are disjoint.
- **Why this is conservative.** I checked it against the predicate (`MeshValidator.h`, `triangles_intersect3`, `segment_intersects_triangle`, `point_in_triangle3`):
  - Any hit puts a point on a segment of one face, with t in [−tol, 1+tol].
  - It also puts that point within tol·scale of the other triangle's plane, with barycentrics in [−tol, 1+tol].
  - Under the guard, the rounding error in the barycentrics is far below the 1000× margin between 1e-6 and 1e-9.
- The cost is about 2.6e7 box tests plus the validator calls. This is an estimate, not a measurement.

**Non-vacuity, the only assertions:**
- every face the whole-mesh validator reports as `SelfIntersectingFace` is in the census;
- the number of census records is at least the validator's count.

There is no tier assertion and no zero assertion.

## QC2 — CB-239: region-draft determinism (UU3, DESIGN §2.1 item 8, §10.1 `:821–826`)

New test `SurfaceCellAuthorityContractCutover.RegionBoundariesAreRunStableAndSourceFaceRowPermutationInvariant` in `directional_surface_cell_producer_tests`, gate row 1084. It uses row 164's 16-face fixture, which has a single hard feature, through its public counterfactual seam.

**Static finding: the region-draft sort has no ties.**
- The sort at `GlobalTopologyPlan.cpp:1111` keys on each region's oriented boundary.
- Every dart lies in exactly one orbit, and each orbit is rotated to its least arc (`EmbeddedGraphTopology.cpp:3328`, `:3433`).
- Region ids are the sorted positions (`:1626`).
- The records are emitted in region-id order (`:1879`, inside the loop at `:2329`).

So for a fixed input, the order is deterministic, and **the cause of UU3's run-to-run drift is not established statically.**

**The test has three parts:**
1. **The same input is built twice in-process.** It asserts the same region ids in the same order, with identical canonical boundaries. This is the in-process check for UU3.
2. **A fixed, documented face-row permutation against the original.** Every face-indexed input is remapped. It asserts that the *multiset* of canonical boundaries is equal for each matched component.
   - Boundaries are written as cycles of points with exact weights, each starting at its least rotation, never as indices.
   - Region ids derive from source-edge ids (`EmbeddedGraphTopology.cpp:1894–1901`), which legitimately depend on face order. DESIGN asks for invariant *semantic identity* (`:45`, `:821`, `:826`), so id order is not asserted.
3. **A receipt** reporting whether the id order happened to coincide (`idOrderCoincides`). It is printed, not asserted.

A failure in part 1 or part 2 is a product defect. It is recorded, not adapted to.

**My review correction.** The first draft (`f3f2f404…518d`, withdrawn) asserted id order under the permutation. That is stricter than DESIGN and could have gone RED for a reason DESIGN allows.

## QC3 — Frozen successors

The exact identities are in the [exact manifest](gates/Architecture_M6_CP3_CB238_CB239_TB204_Sphere_Quality_Census_Exact_Manifest.md).

| CB | Diff | SHA-256 | Size | Test file |
|---|---|---|---|---|
| CB-238 | [`…CB238_P13_Sphere_Quality_Census_Exact.diff`](Architecture_M6_CP3_CB238_P13_Sphere_Quality_Census_Exact.diff) | `80def0e243decf8469a17ab525058f8d8ddf77d603ef4f81e80020c0758e797b` | 11,256 B, +213/−0 | `SurfaceCellTracingDisplayTests.cpp` `b583f605…1559` → `da6d2e62…48ca` |
| CB-239 (on CB-238) | [`…CB239_P13_Region_Draft_Determinism_Exact.diff`](Architecture_M6_CP3_CB239_P13_Region_Draft_Determinism_Exact.diff) | `f2ba0c6f41ce12f0342abf4ee8b3e086bbd63d377f0a3b728e7509b96bd6a8c3` | 11,657 B, +239/−0 | `SurfaceCellsPhase10Tests.cpp` `5ee06553…2ae9c` → `0adc2d24…89ef` |

**Gate.**
- The 1084-row TSV has SHA-256 `3c9d18ef4c9e7f8052e6ac29666e25145383ca248137b612a2c9dc64aea243cc`.
- Its header plus rows 1–1082 equal `4ee8019f…c455`.
- Membership is 1165, and neither new pair is in the deferred ledger.
- **RR4 is asserted:** every row id, identity and binary/test pair is unique.

**TB-EXEC-204:**
- All 1084 rows must pass.
- Rows 1–1082 must be N1–N3-equal to TB203R result `15352096042`.
- Receipts 1045, 1050, 1056, 1067 and 1072 must be byte-identical.
- The receipts from rows 1083 and 1084 are recorded verbatim.

**Falsifiers:**

| Failing row | What it falsifies |
|---|---|
| 1083 | The census missed a face the validator reports: the pruning or the pair construction is wrong. Do not adapt. |
| 1084, part 1 | Determinism on a repeated in-process build. |
| 1084, part 2 | Determinism under §2.1 item 8. |

Either failure in row 1084 is a product defect, routed to a fix DEFN before 65D.

**Verification.** An independent Haiku pass, syntax only. This is not compile evidence.
- The hashes, sizes and line counts match, and so do the pre- and postimages. The two diffs apply in order on `57662e97c` and reverse-apply exactly, with no deletions.
- `-fsyntax-only` gives 0 errors, with warnings unchanged: 24 in the first test file, 27 in the second.
- The TSV prefix is identical, there are no duplicates, CMake membership is confirmed, and no identifier is a plan ID.
- The code facts match, with one wording correction: the census also skips pairs that share a vertex, as noted in QC1.

The author briefly used `git stash` in its worktree and restored it. The repository's pre-existing stash is intact.

## Turn sequence

1. `M6-CP3-CB-238-P13-SPHERE-QUALITY-CENSUS` — NEXT. Compile only.
2. `M6-CP3-CB-239-P13-REGION-DRAFT-DETERMINISM`. Compile only.
3. TB-EXEC-204, then TB-REV-204.
4. The owner's Certified-vs-D1 question, asked with the exhaustive census. If the answer requires it, a quality-mechanism DEFN under the exact certificate (RR3).
5. DEFN 65D per-disc dispatch.
   - It includes the UU1 staged admission: the fill stage is admitted from plan data, and the aggregate admission runs before any downstream allocation. It also covers the `embeds` flag.
   - It records per-row timing on the 27 sphere rows.
   - It is built option-off first, then flipped.
6. Four-sided domain completion (O53/HH1), then GG3, then Vase, then O50, then O41 and the switch.

Not allowed in any of these: changing A3 counts or breakpoints, changing corner ownership, deleting slivers, B1 or fallback repair, weakening the validator, changing dispatch or the veto outside step 5, deciding the tier without the owner, or promoting CP3/497/D0/H4/V5.

## Closeout

| Duty | Answer |
|---|---|
| Prior obligations | UU2 is frozen in QC1 and UU3 in QC2. UU1 is carried to 65D. OO4 is open until TB-REV-204 and the owner's answer. |
| Owner questions | None in this turn. Certified-vs-D1 comes after TB-EXEC-204. |
| Boundary | Runtime-free. Definition, frozen diffs and manifest only. |
