# CB-238 / CB-239 exact manifest and TB-EXEC-204 contract (2026-11-30 UTC)

Authority:
- [TB-REV-203R adversarial review](../Architecture_M6_CP3_TB_REV_203R_Adversarial_Review_20261130.md): UU2 (the OO4 count of 3 is a first-failure lower bound, so the census must be exhaustive) and UU3 (the N3 drift is carried with a candidate cause; CB-239 tests it);
- [TB-REV-202 adversarial review](../Architecture_M6_CP3_TB_REV_202_Adversarial_Review_20261129.md) RR3 (OO4 is classified under DESIGN §2.1 item 10);
- DESIGN §2.1 items 8 and 10.

CB-238 and CB-239 are Code + Build only, and test-only:
- apply exactly two diffs, in order;
- compile the eight GMP/GMPXX targets with `runtimeExecution=false`;
- STOP on any hash, path, patch or compile mismatch, and do not adapt.

Both diffs apply on HEAD `57662e97c`.

## `M6-CP3-CB-238-P13-SPHERE-QUALITY-CENSUS` — exhaustive sphere quality census, test only

Diff [`Architecture_M6_CP3_CB238_P13_Sphere_Quality_Census_Exact.diff`](../Architecture_M6_CP3_CB238_P13_Sphere_Quality_Census_Exact.diff): SHA-256 `80def0e243decf8469a17ab525058f8d8ddf77d603ef4f81e80020c0758e797b`, 11,256 B, +213/−0.

| Path | Preimage SHA-256 | Postimage SHA-256 |
|---|---|---|
| `tests/SurfaceCellTracingDisplayTests.cpp` | `b583f60563b39663a4dd467622a4826e9103c1022741c62900e9a1630d6a1559` | `da6d2e62b9a3c8b6098e381e45b2f8290549228b9b6d1fd50f0f5e6fa98348ca` |

Content: one include (`directional/validation/MeshValidator.h`), two local helpers, and one appended test, `AssembledQuadMeshGeometry.SphereQualityCensusNamesEveryHit`.

**Predicate route.**
- `quad_self_intersects` and `triangles_intersect3` are private members of `MeshValidator`. The test reaches them only through the public `MeshValidator::validate_surface_mesh`, with default options (tolerance 1e-9, the same call `validate_pure_quad_completion` makes).
- **(a) Quad test.** Each quad is validated as a one-face mesh. Its four coordinates are copied bit for bit, so the predicate inputs are unchanged.
- **(b) Pair test.** Each face pair that shares no vertex is validated as a two-face mesh of eight copied vertices, in the original corner order, so the validator's fan triangulation is the same. A pair counts as a hit when face 1 has more SelfIntersectingFace issues than its own quad test accounts for.
- Nothing is copied from or reimplemented of the predicates. There is no early return across pairs.
- **(c) Normals.** Opposition to the source normal is counted with the row-1072 receipt's definition.
- **(d)–(e) Output.** One `SphereQualityHit` line is printed per hit, with the predicate, the face(s) and the regions of their corner origins, then a `SphereQualityCensus` summary.

**Pair pruning (conservative).**
- A flagged pair has a common point within each face's bounding box widened by at most about 4·tol·extent plus rounding.
- That bound depends on the barycentric error. It holds for fan triangles with twice their area ≥ 1e-3 × (longest edge)².
- Faces whose fan fails that bound are never pruned.
- Every other pair is skipped only if the two boxes, each widened by 1e-6·max(1, extent), are disjoint.

**Expected cost:**
- about 2.6e7 box tests;
- one validator call per face;
- one validator call per surviving pair.

That is seconds to about a minute.

**Non-vacuity.**
- The whole-mesh validator runs on the same mesh. Every face it reports as SelfIntersectingFace must be in the census, face for face: a quad hit, or the second face of a pair hit, which is the face the validator's pair loop names.
- The census must hold at least as many records as the validator reports.
- No tier or zero count is asserted.

## `M6-CP3-CB-239-P13-REGION-DRAFT-DETERMINISM` — region-draft run-to-run and source-row diagnostic, test only

Diff [`Architecture_M6_CP3_CB239_P13_Region_Draft_Determinism_Exact.diff`](../Architecture_M6_CP3_CB239_P13_Region_Draft_Determinism_Exact.diff): SHA-256 `f2ba0c6f41ce12f0342abf4ee8b3e086bbd63d377f0a3b728e7509b96bd6a8c3`, 11,657 B, +239/−0. It applies on top of the unchanged CB-238.

| Path | Preimage SHA-256 | Postimage SHA-256 |
|---|---|---|
| `tests/SurfaceCellsPhase10Tests.cpp` | `5ee06553b733f49258fd21ed6b1b7d63e28e63ce205d477c3d77ee6cd2ae2c9a` | `0adc2d24ce87a0dd96e58381360ed662e6d28a791bb90c0f5a2e280a1b4789ef` |

This is the revision after the CB-239 review. The earlier diff (`f3f2f404…518d`, 8,427 B) asserted region-id order under the permutation, which is stricter than DESIGN §2.1 item 8 (`DESIGN.md:45`, `:821`, `:826`). That diff is withdrawn.

**Static finding: no draft-sort ties.**
- The region-draft sort (`GlobalTopologyPlan.cpp:1111`) keys on the orbit boundary.
- Every dart belongs to exactly one orbit, and each orbit is rotated to its least start (`EmbeddedGraphTopology.cpp:3328`, `:3433`). So no two drafts compare equal.
- Region ids are the sorted positions (`GlobalTopologyPlan.cpp:1626–1628`). `record=region_support_projection` (`:1879`) is emitted in region-id order (`:2241` inside the region loop at `:2329`).
- So plan emission order is deterministic for a fixed input. The cause of UU3's run-to-run drift is not established statically; part (1) below is its in-process check.
- Region ids do follow arc ids (the ArcDraft sort, `EmbeddedGraphTopology.cpp:1894–1901`, keyed on source edge ids). Those may legitimately follow face enumeration, so id order is not asserted under permutation.

**Chosen row and test.** Row 164 (`ComponentFeatureRailTamperRejectsAtAggregationSeam`) has the same 16-face disconnected rectangular feature pair as rows 172–179, with a single hard feature. Its public aggregation seam, `remesh_surface_cell_components_from_cross_field_counterfactual`, hands each completed component's `globalTopologyPlan` and component mesh to the test.

The new test is `SurfaceCellAuthorityContractCutover.RegionBoundariesAreRunStableAndSourceFaceRowPermutationInvariant`.
- **Canonical boundaries.** Components are matched by their sorted vertex positions. Each region boundary is its cycle of path points in walk order. Each point is written as merged (position, exact weight) terms, never as an index, and each cycle starts at its least rotation.
- **(1) Run to run.** The same input is built twice in-process. Per component, the test asserts identical region ids in order and an identical canonical boundary per region.
- **(2) Permutation.** Row i becomes original row n−1−((i+n/3) mod n); the raw field is rebuilt per row, and the feature is vertex-indexed. Per component, the test asserts the multiset of canonical boundaries is equal. A failure names the component and prints the missing or extra canonical boundary.
- **(3) Receipt.** One line per component, `RegionDraftPermutationReceipt component=… regions=… permutedRegions=… idOrderCoincides=0|1`. It is a measurement and is not asserted.

## Gate: `gates/Architecture_M6_CP3_CB238_CB239_TB204_Sphere_Quality_Census_Full_Gate_Case_Manifest.tsv`

- Full SHA-256: `3c9d18ef4c9e7f8052e6ac29666e25145383ca248137b612a2c9dc64aea243cc`; 1,085 lines (a header plus 1,084 rows).
- The header plus rows 1–1082 (the first 1,083 lines) hash to `4ee8019f537412e48974e6a1bb127200d847012eddf59f02fe3348f8ab12c455`, byte-identical to the TB203 / TB203R manifest.
- Row 1083: `defn-sphere-quality-census:assembledquadmeshgeometry.spherequalitycensusnameseveryhit`, `directional_compiled_api_tests`, GUARD, PASS.
- Row 1084: `defn-sphere-quality-census:surfacecellauthoritycontractcutover.regionboundariesarerunstableandsourcefacerowpermutationinvariant`, `directional_surface_cell_producer_tests`, GUARD, PASS.
- Checked unique: row ids (equal to their line positions), identities, and binary/test pairs. Neither new identity or test is in the deferred ledger.
- Deferred ledger: `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce` (81), so membership is 1165.

## `M6-CP3-TB-EXEC-204` — artifact-only gate on the CB-238 + CB-239 package

**Inputs:**
- the CB-238 + CB-239 package;
- harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`;
- the 1084-row manifest above;
- the deferred ledger above;
- comparator: TB203R result `15352096042`, ZIP `908f7815dc7946de4523c3fa31d4362e807afcd15641bbe44b998aa8d979c085`.

**Pass criteria:**
- All 1084 rows PASS.
- Rows 1–1082 are N1–N3-equal to TB203R result `15352096042`.
- Receipts at rows 1045, 1050, 1056, 1067 and 1072 are byte-identical.
- The row-1083 receipts (every `SphereQualityHit` line and the `SphereQualityCensus` line) are recorded verbatim.
- The row-1084 output, including every `RegionDraftPermutationReceipt` line, is recorded verbatim.

**Falsifiers.**
- **Row 1083:** a validator-reported face missing from the census, or a census smaller than the validator report, means the census is not exhaustive. STOP.
- **Row 1084:** a failure of part (1), or a multiset mismatch in part (2), is a product determinism defect. Record it, do not adapt, and STOP for review. The `idOrderCoincides` value is recorded, never judged.
- Any other row change means the CB changed behaviour outside its scope. STOP.
- Any non-zero process exit.

**Not allowed.** Any product, header or validator change; a quality-tier claim; gate credit before TB-REV-204.

**Verification** (syntax only; this is not compile evidence):
- Both diffs apply in order with `git apply --check` / `git apply` on `57662e97c`, and reverse-apply to a clean tree.
- The hashes, sizes and line counts above were computed in a temporary detached worktree, which was then removed.
- `-fsyntax-only` with the earlier flags exits 0 at base, after CB-238 and after CB-239.
- The location-stripped warning sets are identical to base: 24 for `SurfaceCellTracingDisplayTests.cpp` and 27 for `SurfaceCellsPhase10Tests.cpp`.
