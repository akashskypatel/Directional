# M6-CP3 DEFN-P13-CHART-AUTHORITY-COST-CENSUS (2026-12-06 UTC)

Runtime-free definition. Base `414033c71`. **Review errata (TB-REV-230):** The original frozen execution-authority bytes (SHA-256 `d886ace5206fb45e475db3e2744566efa67ed72797df256c46583c578b7fb89f`) remain at semantic source `33801598dea09b09822c2f49ffa7821fa4a2f84a` and in candidate 15968977621. The struck claims below are corrected narrative, not changes to the exact diff, manifest, or test predictions. This is slice S1 of the [DISPATCH DEFN](Architecture_M6_CP3_DEFN_P13_Dispatch_Component_Caller_20261205.md), amended by [TB-REV-229](Architecture_M6_CP3_TB_REV_229_Chain_Chart_Set_Independent_Review_20261206.md) AA-3/AA-4 and constrained by CA-1/CA-2: counts only, no wall-clock attribution, and only work that depends on the authority.

**Outcome:** one exact diff is frozen. It is a product diagnostic seam (inert) plus two census tests ([manifest](gates/Architecture_M6_CP3_CB271_TB230_Chart_Authority_Cost_Census_Exact_Manifest.md)). Line numbers below are base lines.

## A What depends on the authority (CA-2)

`SourcePointLabelSupport::resolve_compatible_chart` (`src/validation/SourceAuthoritativeMeshValidator.cpp:662`):
- **Authority off** (`authorities` empty): the branch at `:806-824` resolves each of the call's own points once (`initialize_scalar_state`).
- **Authority on**: the branch at `:825-975`, after checking its complete inputs (`:826-830`), loops over **every** complete authority record (`:837`). Each record runs `initialize_scalar_state` on that record's own point, a chart loop and a reachability walk. The loop reads no data of the calling face: the face's points are consulted only afterwards (`:956-974`).

So a call either visits all |records| records or returns at the same failing record, whatever the face. That whole-mesh loop is the authority-dependent work.

## B Why the census replays the validator's face calls instead of the whole gate

On the pinned chain mesh, the gate calls the resolver from:
- the validator face loop (from `:1256`; resolver call at `:1279`, once per quad);
- the validator's edge/vertex AABB pairs (`:1409-1445`, `have_compatible_chart`, once per tree hit);
- the optimizer's `compatible_chart_faces` (`SurfaceMeshOptimizer.cpp:2608`), `consistent_source_scope` (`:1102`), `quad_reference_surface_point` (`:1170`, called at `:2723`/`:3028`);
- the projection scope cache (`SurfaceMeshOptimizer.h:685`).

The AABB hit count is geometric and is pinned by no retained evidence.

**BLOCKED finding:** the total number of resolver calls (and so the total records visited) in one final-gate run cannot be derived exactly without runtime. The census therefore replays exactly the validator face-loop calls, with the validator's own arguments. Their count is the quad count, and the derived total covers that share only.

## C Census and exact predictions

**Pinned inputs** (retained evidence):
- Source sphere: V = 98, F = 192. These are pinned by the accepted test `RegionFillFragments.BuildsTheFragmentsOfEveryRegionOnTheSphereAndGenusPlans` (`tests/…:1456-1457`), and the fixture `benchmarks/fixtures/milestone-g/sphere_prescribed.obj` has 98 `v` and 192 `f` lines.
- Distinct edges: 288. Recomputed from the OBJ, every edge has exactly 2 faces, every face has 3 distinct vertices, all 98 vertices are used, and Euler gives 98 − 288 + 192 = 2.
- Chain mesh: 5974 quads and 5976 vertices (`CertifiedQuadComplexAssembly.SphereComplexHasThePredictedCountsAndValences`; TB229 accepted 5976). There is one chart record and one provenance point per vertex (premise at `tests/…:7200`).
- All authority-on face calls succeed: the validator with authority reports `localSheetCompatibilityPassed=true` (TB216 receipt line 90; the accepted test at `:7293`), and a failed call would fail that face.
- Authority-off calls succeed too: TB217 rows 1119 and 1120 have byte-identical gate fields, including that line (TB-REV-217 TR5).

**(a) Row 3, `SphereChainChartAuthorityPassVisitsEveryVertexRecordPerQuad`.** For each of the 5974 quads it calls `resolve_compatible_chart(points, authorities, &provenance, &records)` with the validator's label support arguments.

| Count | On | Off | Derivation |
|---|---|---|---|
| passes entered | **5974** | **0** | one per call that passes the input check at `:826-830`; off never enters the else-branch |
| records visited | **35700624** | **0** | 5976 per pass (§A; no early return, because every call succeeds) × 5974 |
| resolved quads | **5974** | **5974** | the localSheet evidence above |

Per chain vertex, each authority-on call visits 1 record per vertex. The validator face loop alone visits 5974 records per vertex.

**(b) Row 4, `SphereChainOwnerCheckBuildsOneChartGraphPerVertex`.** Lineages are built per B3 before the measured window. The test then calls `canonical_authoritative_identity` once per chain vertex. That function constructs one `SourceChartTransitionGraph` unconditionally (`PureQuadCompletion.cpp:3269`), and the build binds because the authority matches F (TB229 accepted all 5976).

| Count | Owner path (5976 calls) | Control: one shared graph | Derivation |
|---|---|---|---|
| bound builds | **5976** | **1** | one per call, against one construction |
| face rows | **1147392** | **192** | 192 per build (`build()` reads `faces_->rows()`) |
| distinct edges | **1721088** | **288** | 288 per build (`edgeIncidence` keyed by edge) |
| accepted | **5976** | answered > 0 | TB229 row 1 |

Per chain vertex: 1 build, 192 face rows and 288 edges.

## D Controls

- **Row 3, off half.** It changes only the `authorities` argument. Passes drop by exactly 5974 and records by exactly 35700624, while resolved stays at 5974. If authority work did not depend on the authority, the off counts would not be 0. If the loop were per face rather than whole-mesh, records would be 4 × 5974 = 23896, not 35700624.
- **Row 4, shared-graph control.** It answers charts for the same vertices from one graph: builds 1, not 5976. ~~Only the construction count differs between the two windows.~~ [TB-REV-230](Architecture_M6_CP3_TB_REV_230_Chart_Authority_Cost_Census_Independent_Review_20261206.md) found that the shared control checks chart lookups only, not the complete owner certificate or stitch identity. The exact count assertions remain binding.
- **Rows 1–2.** These are the TB229 rows, re-run under the seam as normalized-equal inertness guards.

## E Adversarial self-review

- **Vacuity.**
  - The counts are read as differences around the measured loops. Lineage building and graph and label-support construction happen before each window, so they cannot inflate the counts; the shared-graph build is inside its own window on purpose.
  - Exact constants (not ≥ bounds) are asserted, and so are the resolution and acceptance totals, so a silently refusing path cannot pass.
- **Discrimination.**
  - On and off differ only in the authority argument.
  - ~~The owner path and the shared path differ only in the number of constructions.~~ The shared path also omits owner validation; the one-build count is valid but cannot prove equivalent owner behavior ([TB-REV-230](Architecture_M6_CP3_TB_REV_230_Chart_Authority_Cost_Census_Independent_Review_20261206.md)).
  - A seam that counted something else (for example builds that never bound, or per-face records) would give 5976 × k or 23896 and fail.
- **Derivability.**
  - Every constant follows from the pinned F/V/E, the 5974/5976 chain counts, the code structure in §A, and the retained localSheet and TB229 evidence. Nothing is measured to be re-pinned.
  - The total for the whole gate is BLOCKED (§B) and not predicted.
- **Seam risk.**
  - The seam is a product change (three files) to directional_core. It is not read by the library and changes no output or layout, but it adds a relaxed atomic increment per record visited in production validation (35.7 M on this mesh's face loop).
  - The tallies are process-global, so a concurrent caller would pollute a window. Test bodies run single-threaded after the static fixture run.
  - No shared-graph entry point, validator rule or production wiring changes.
- **Residuals for TB-REV.**
  - Confirm that rows 1–2 stay normalized-equal (inertness).
  - Confirm the helper silence premise on the actual logs (callees of `fill_surface_cell_rail_constraints` and similar helpers were checked only at the top level).
  - Confirm that row 3's records count is the per-pass loop and not a different `:837` code path.
  - Confirm that the counts carry no wall-clock reading.
  - The decision on a shared-graph owner entry point (AA-4) belongs to the next DEFN.

## F Carried

- B1 (owner).
- B3 wiring.
- B4–B7.
- B8 production sizes.
- B9 aggregate admission.
- B10 R5(a) verifier.

TB213 RED and the accepted selector are preserved. There is no validator relaxation, production wiring, budget or tier change.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-CB-271-P13-CHART-AUTHORITY-COST-CENSUS
Owner: compile-only CB; apply the frozen diff exactly (inert diagnostic tally seam + two census tests).
Authority: Architecture_M6_CP3_DEFN_P13_Chart_Authority_Cost_Census_20261206.md; gates/Architecture_M6_CP3_CB271_TB230_Chart_Authority_Cost_Census_Exact_Manifest.md (sha256 fdb7de46b09cc90352f597b47174a559638e2ce131f2ae4b2ca8bb17b307ffdc); diff 2f744707c0a40b610cf1f4dfa2910ba94d6a18db0b58f0f0658cc16e6c356b42.
Do: verify diff sha and the four pre blobs; apply; verify the four post blobs and that no other path changed; compile directional_compiled_api_tests; no runtime.
STOP: any blob/sha mismatch, any edit beyond the diff, behaviour or output change outside the tallies, compile failure (report, do not fix), production wiring, validator relaxation, gate hiding TB213 RED, tier decision.
Then: TB-EXEC-230 slice (TSV 43be25771de725643100e564c59decd2b1f10ec36487d4bad3b34535a93d69b8, 4 rows, pins per manifest) -> TB-REV-230 -> S1 shared-graph decision DEFN -> S2 insertion-line DEFN -> owner B8/B9/B10 -> hard-feature scope -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

## Independent verification (Haiku verifier)

The following result was reported by an independent Haiku verifier. The closing agent did not run the verifier.

- All four artifact shas match. The diff applies and changes exactly 4 files (+156/−0). The post blobs match. The product hunks only add tallies and accessors, with zero deleted product lines.
- V=98 and F=192, with 288 edges, recounted from `benchmarks/fixtures/milestone-g/sphere_prescribed.obj`.
- The (a) derivation 5974×5976=35,700,624 is confirmed at `SourceAuthoritativeMeshValidator.cpp` ~824–841 and `:1282`. The off path gives 0.
- The (b) derivation 192×5976 and 288×5976 is confirmed; the shared control is 1 build.
- The BLOCKED claim is upheld. Caveat: the "no retained evidence" check covered only the `gates` directory.
- The row 3 and row 4 predicted hashes were recomputed from `TB229` `raw/1.log`, and the row 2 control was reproduced.

Residuals for TB-REV-230:

- The 5976/5974 chain counts are asserted only in the new tests and were not recomputed from source.
- The diff is not test-only. It adds a process-global relaxed-atomic tally on the production validator hot path in `directional_core`, about 35.7M increments per pass on this mesh. TB-REV must judge whether it may stay or must be reverted or gated after the census.
- Finding: the authority branch visits every vertex record per quad, which is O(V·Q) per pass. ~~This is the dominant structural cost~~ This is a confirmed repeated structural cost, not a ranking of total work or timing; it is an input to B9 and S1 decisions ([TB-REV-230](Architecture_M6_CP3_TB_REV_230_Chart_Authority_Cost_Census_Independent_Review_20261206.md)).

Closing-agent recheck (repository artifacts, not the verifier's run): diff sha `2f744707…`, manifest `fdb7de46…`, TSV `43be2577…` match; applying the diff to a temporary index gives four changed files, +156/−0, with post blobs `31879662`, `a4bd83c8`, `80aa8741` and `a547dcab`, all present in the manifest; OBJ counts V=98, F=192, 288 edges agree.

