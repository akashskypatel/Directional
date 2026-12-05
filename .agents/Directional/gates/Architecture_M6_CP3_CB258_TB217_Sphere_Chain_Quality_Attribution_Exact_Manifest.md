# CB-258 exact manifest and TB-EXEC-217 contract (2026-12-03 UTC)

Authority:
- the sphere chain quality attribution definition (this turn);
- TB-REV-216 adversarial review QR1–QR6 and its NEXT_TURN;
- TB-REV-216 independent review;
- TB-EXEC-216, result `15724976759` (the comparator; row 1119 measured at 329.60 s).

CB-258 is Code + Build only and test-only:
- apply exactly one diff;
- compile the CB-257 target set (`directional_core`, `directional_pipeline`, the four surface-cell test binaries, `directional_compiled_api_tests`, `directional_benchmarks`) with GMP/GMPXX and `runtimeExecution=false`;
- STOP on any hash, path, patch or compile mismatch. Do not adapt.

Base: HEAD `9e0e4b815`. CB-257 is applied there: the test file's blob is `56764b53`, CB-257's postimage.

## `M6-CP3-CB-258-P13-SPHERE-CHAIN-QUALITY-ATTRIBUTION`

Diff `Architecture_M6_CP3_CB258_P13_Sphere_Chain_Quality_Attribution_Exact.diff`: SHA-256 `586ea5fe0a7301d1b3b01bfd017dcbbdf837032db22bab08ed6a855b46c8e9c7`, 45,728 B, +719/−58, one path.

| Path | Pre blob | Post blob | Post SHA-256 |
|---|---|---|---|
| `tests/SurfaceCellTracingDisplayTests.cpp` | `56764b53df841b21cc3b7e993de8fc4fa5465218` | `4f642125a2679e5ef0653bbd851fa57decc69334` | `420feaefb6142cd55e508a82c8971e7ed1399e754a0ddbc42a53dcabbdab531d` |

**What the diff changes.** Every hunk lies inside the CB-257 block at the end of the file (old lines 7516–7691). No product, CMake, fixture or other test bytes change.
- **Row 1119 refactored, log unchanged.** Its constraint completion, gate call, receipt printing and post-run checks move, in the same order and with the same expressions, into four helpers: `build_sphere_chain_gate_inputs`, `run_sphere_chain_final_gate`, `print_sphere_chain_final_gate_receipt` and `expect_sphere_chain_final_gate_ran`. Row 1119 calls them in sequence.
  - The 64 `line(...)` calls are identical in name and order. Only the four input lines read the same values through the shared struct: `gate.validation.quads.rows()`, `gate.validation.mesh.vertexPositions.rows()`, `gate.singularities` (`= field.singularCycles.size()`, `Eigen::Index`, as before) and `gate.options.targetSize`.
  - The issue and rail lines are unchanged.
  - Pre-run premises are the same checks in the same order, now returned as a premise string and asserted once. Their messages print only on failure.
- **Four new tests,** all receipt-only:
  - 1120 `RegionQuadMeshChain.SphereChainMeshFinalSurfaceGateWithoutChartAuthorityReceipt`;
  - 1121 `RegionQuadMeshChain.SphereChainMeshGateQuadLoopAttributionReceipt`;
  - 1122 `RegionQuadMeshChain.SphereChainMeshGateForwardSampleAttributionReceipt`;
  - 1123 `RegionQuadMeshChain.SphereChainMeshGateReverseSampleAttributionReceipt`.
- **Helpers they share:**
  - `chain_mesh_places`, which gives each quad's region, local quad and place, and each edge's seam/interior class;
  - `assert_sphere_chain_places`;
  - the rank and worst-row printers, which use the gate's own `surface_optimizer_detail::percentile`.

**Linking.**
- **No CMake change is needed.** `directional_compiled_api_tests` already compiles this file (`cmake/DirectionalTests.cmake:67`).
- **Where the functions live.** Every function the new rows call is declared in `include/directional/geometry/SurfaceMeshOptimizer.h` or `include/directional/validation/SourceAuthoritativeMeshValidator.h`. They are defined in `src/geometry/SurfaceMeshOptimizer.cpp` and `src/validation/SourceAuthoritativeMeshValidator.cpp`, both in `directional_core` (`CMakeLists.txt:220`, `:239`). `OutputProjectionCache` and `bound_source_face_scope` are header-inline.
- **Symbol visibility.** The project sets no visibility preset. The export macro acts only on Windows (`include/directional/core/Export.h:13`). Other tests already call `surface_optimizer_detail` functions (`SurfaceMeshOptimizerPhase19Tests.cpp:540–546`, `SurfaceMeshOptimizerPhase22Tests.cpp:1871`).
- **Not established.** Linking itself is not, because this turn was runtime-free.

**Check.**
- The diff passes `git apply --check` on HEAD `9e0e4b815` (clean tree).
- It reverse-applies to the preimage `56764b53` and re-applies to the postimage `4f642125`.
- `git diff --check` is clean. No line in the CB-257/CB-258 block exceeds 100 columns, and the code holds no plan, turn or row IDs.

**Warning flags.**
- **Project and CI.** The project sets no warning flags. CI (ubuntu-24.04 GCC) configures `-DCMAKE_BUILD_TYPE=Release` with no `-Werror`.
- **This check** used the Release optimization level and defines (`-O3 -DNDEBUG`) plus `-Wall -Wextra`, which is stricter than CI.

`-fsyntax-only` of the test translation unit, base blob vs post blob:
- **Setup.** Homebrew clang, `-std=c++20 -O3 -DNDEBUG -Wall -Wextra`, the GMP defines, `-include iterator`.
- **Result.** 0 errors on both, and 28→28 warnings. The warning multisets are identical once line numbers are stripped. All 28 come from existing headers; none is in the test file.
- **Negative controls.**
  - One unused local injected into row 1122 raises the count to 29.
  - Passing an `int` as the describe callback of one `print_worst_rows` call fails with an error, which shows the templates are instantiated.
- **Not covered.** CI compiles with GCC, and GCC-only diagnostics are not covered.
- This is not compile evidence.

## Gate: `gates/Architecture_M6_CP3_CB258_TB217_Sphere_Chain_Quality_Attribution_Full_Gate_Case_Manifest.tsv`

- 1123 rows, 1124 lines, 174,057 B. SHA-256 `60504caa9e9e7f13ca0133f05db61cd2f6b1e81a8affa975d0e504ed34de32d4`.
- The first 1120 lines (header and rows 1–1119) are byte-identical to the TB216 TSV `62016608a4fb98423337aa7fd863d4b4ee41e7737ceb2a0955d51b88ebc3d10f`.
- New rows: binary `directional_compiled_api_tests`, identity prefix `defn-sphere-chain-quality-attribution:`, GUARD, PASS:
  - 1120 `RegionQuadMeshChain.SphereChainMeshFinalSurfaceGateWithoutChartAuthorityReceipt`
  - 1121 `RegionQuadMeshChain.SphereChainMeshGateQuadLoopAttributionReceipt`
  - 1122 `RegionQuadMeshChain.SphereChainMeshGateForwardSampleAttributionReceipt`
  - 1123 `RegionQuadMeshChain.SphereChainMeshGateReverseSampleAttributionReceipt`
- RR4 holds:
  - ids equal line positions;
  - identities and (binary, filter) pairs are unique;
  - no filter holds a wildcard;
  - each new filter names exactly one `TEST` in the post file;
  - there is no overlap with the deferred ledger v5 `fd433f54…` (81) by identity or by test.
- Membership: 1123 + 81 = **1204**, counted as TB216 counts it (1119 + 81 = 1200 there).

## `M6-CP3-TB-EXEC-217`

The comparator is TB216 result `15724976759`, under N1 (GoogleTest timing fields) and N2 (CRLF) only.

**Byte-equal rows (N1/N2), PASS: all 1119 inherited rows, row 1119 included.** Row 1119 carries no expected bytes of its own, but the refactor must leave its log byte-identical to TB216's. So its log is compared like every other inherited row. A difference in any inherited row is a derivation error: STOP.

**New rows 1120–1123: PASS with a complete receipt.**
- **No expected log bytes.** Receipt values are recorded, not judged, and no outcome is predicted in the gate.
- **Value format.** Doubles are printed with 17 significant digits.
- **Determinism.** Every receipt is deterministic for a fixed binary and platform: maps, sets, plan-ordered regions, and a stable sort whose ties keep row order.

**Common rank-line format:** `<label> count=<n> nan=<k>`, followed by ` min=… p5=… p50=… p95=… p99=… max=…` over the values that are not NaN when at least one exists. A class with no members prints `count=0 nan=0` and no ranks.
- **Rank rule.** The rank values are `surface_optimizer_detail::percentile(values, p)`, the gate's own function (`SurfaceMeshOptimizer.cpp:998–1006`): the `floor(p·(n−1))`-th smallest value.
- **Quad rank-line set** (per metric, 54 lines): `region=all`, then the eight region ids in plan order, each crossed with `place=all|singular|corner|irregular|seam|interior`.
- **Edge rank-line set** (per metric, 27 lines): the same nine regions crossed with `edges=all|seam|interior`.
- **Worst lines:** `<label> rank=<0..9> value=<v> quad=<f> region=<r> localQuad=<q> place=<p>`, followed by the row's own fields.

**Row 1120: 64 + n + m lines.** The format is row 1119's exactly, prefix `SphereChainFinalGate` included:
- 4 input lines;
- the 58 report scalars in declaration order;
- `strictValidationIssues=n` and n issue lines;
- `missingFeatureRailIds=m` and m rail lines.

**Row 1121: 406 lines, in this order:**
- quad rank-line sets for `SphereChainQuadLoop scaledJacobian`, `minimumAngleDegrees`, `maximumAngleDegrees`, `warpageDegrees` and `aspect` (270);
- `SphereChainQuadLoop anglesDegrees region=all place=all` (1), over the gate's combined list of minimum and maximum angles;
- `SphereChainQuadLoop nonConvex=<n> invalidReferencePoints=<m>` (1);
- edge rank-line sets for `SphereChainQuadLoop fieldDegrees` and `sizeRatio` (54);
- `SphereChainQuadLoopWorst` lines, 10 each (80):
  - `scaledJacobian` and `minimumAngleDegrees`, lowest first;
  - `maximumAngleDegrees`, `warpageDegrees` and `aspect`, highest first;
  - `fieldDegrees` highest first, `sizeRatioLow` lowest first and `sizeRatioHigh` highest first, these three with ` corner=<c> edge=<seam|interior>`.

**Row 1122: 73 lines, in this order:**
- `SphereChainForward chartResolvedQuads region=all count=<n> of=<quads>` (1), then one line per region (8);
- the quad rank-line set for `SphereChainForward sampleValue` (54), over the 9 samples of each quad;
- `SphereChainForwardWorst sampleValue` (10), highest first, with ` chartFaces=<k> u=<u> v=<v> sourceFace=<f> scope=<component/sheet|none>`.

**Row 1123: 23 lines, in this order:**
- `SphereChainReverse scopelessQuads region=all count=<n>` (1), then one line per region (8);
- `SphereChainReverse sourceScopes=<c/s,…> outputScopes=<c/s,…>` (1);
- rank lines `SphereChainReverse sampleDistance`, `sampleTargetSize` and `sampleValue` (3);
- `SphereChainReverseWorst sampleValue` (10), highest first, with ` distance=… targetSize=… sourceFace=<f> barycentric=<0..6> scope=… nearest <quad fields> scopes=<…>` or ` nearest none`.

**Premises (a failure is STOP, routed to Review; it is not attribution evidence).**
- **All four rows:** `build_sphere_chain_gate_inputs` returns no premise. These are row 1119's pre-run premises, unchanged, on the same builder and chain.
- **Row 1120:**
  - the projected chart authority is non-empty before it is cleared;
  - after the gate, row 1119's post-run EXPECTs hold: strict, provenance and source-authoritative validation used, one valence target per singular cycle, and sample counts greater than 0.
- **Rows 1121–1123:**
  - `chain_mesh_places` returns no premise: every complex origin names a support; every disc vertex is the origin of a complex vertex; no two disc quads share corners; the disc quad count equals the gate quad count; every gate quad joins a disc quad in corner order; and every disc corner lies on its boundary cycle;
  - eight regions, each with at least one corner-touching quad;
  - at least one singularity-touching quad;
  - at least one seam edge and at least one interior edge.
- **Per-row sizes:**
  - row 1121: one value per quad and four per quad corner;
  - row 1122: `9 × quads` samples;
  - row 1123: two output triangles and two scope sets per quad, and `7 × source faces` samples.

**Derivation checks (same run; a mismatch is a derivation error, STOP).** Rows 1121–1123 replay the gate's own loops with its own functions on its own inputs, so their `region=all … =all` lines reproduce row 1119's aggregates bit for bit. Each check applies when that line's `nan=0`. If `nan>0`, record it and leave the check to Review.

| Row 1119 field | Must equal |
|---|---|
| `scaledJacobianMin`, `scaledJacobianP5` | 1121 `scaledJacobian region=all place=all` `min`, `p5` |
| `angleMinDegrees`, `angleMaxDegrees`, `angleP5Degrees`, `angleP95Degrees` | 1121 `anglesDegrees` `min`, `max`, `p5`, `p95` |
| `warpageP95Degrees`, `warpageMaxDegrees` | 1121 `warpageDegrees region=all place=all` `p95`, `max` |
| `aspectP95`, `aspectP99` | 1121 `aspect region=all place=all` `p95`, `p99` |
| `fieldMedianDegrees`, `fieldP95Degrees` | 1121 `fieldDegrees region=all edges=all` `p50`, `p95` |
| `sizeP5`, `sizeP95` | 1121 `sizeRatio region=all edges=all` `p5`, `p95` |
| `nonConvex` | 1121 `nonConvex` |
| `quadToSourceSampleCount`, `quadToSourceP95`, `quadToSourceMax` | 1122 `sampleValue region=all place=all` `count`, `p95`, `max` |
| `sourceToOutputSampleCount`, `sourceToOutputP95`, `sourceToOutputMax` | 1123 `sampleValue` `count`, `p95`, `max` |
| `quads`, `vertices`, `singularities`, `optionsTargetSize` | 1120's same four lines |

**Reading results.**
- **Premise failure** (an ASSERT or EXPECT above): STOP. Review decides; there is no rerun and no adaptation.
- **Any inherited row differing, or any derivation check failing:** derivation error, STOP.
- **Row 1120's values differing from row 1119's** are the measurement, not an error.
- **Cost STOP.** Each of the following is STOP, not evidence, with no retry or rerun:
  - elapsed time over 600 s in `resources/<row>.time.txt`;
  - `HARNESS_TIMEOUT 600s` or exit 124;
  - the job ending before a verdict.
- **Planned ceiling.** A row between 450 s and 600 s is not a STOP. It is recorded as an estimate miss for Review.
- **Cost estimates** (from row 1119's measured 329.60 s; estimates, not measurements):

  | Row | Work | Estimate | Planned ceiling |
  |---|---|---|---|
  | 1120 | builder plus one full gate call | 250–400 s | 450 s |
  | 1121 | builder plus the gate's per-quad loop | 100–330 s | 450 s |
  | 1122 | builder plus the gate's forward loop | 100–330 s | 450 s |
  | 1123 | builder plus the gate's reverse loop | 100–330 s | 450 s |

  - **Row 1120** has the same work as row 1119, with chart resolution run without chart authority. The cost change is unmeasured.
  - **Rows 1121–1123** each run a strict subset of row 1119's work.
  - **Total.** About 3 × 85 s of builder plus about 227 s of loops for 1121–1123, so roughly 480 s, plus 250–400 s for 1120. The expected gate-run increase is about 730–880 s, and at most 4 × 450 s.
- **Routing (H-map, H-auth, H-local) is decided by TB-REV-217, not by TB-EXEC-217.** TB-EXEC records the receipts and the PASSes and claims no route.

**Pass rule.** All 1123 rows PASS. Byte-equal rows have zero tolerance.

**Not allowed:**
- validator, optimizer, pipeline, threshold or DESIGN changes;
- running the optimizer, or a counterfactual optimizer run;
- product code or a caller;
- a tier or owner decision;
- promotion.
