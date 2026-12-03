# CB-257 exact manifest and TB-EXEC-216 contract (2026-12-03 UTC)

Authority:
- the sphere chain production gate census definition (this turn);
- TB-REV-215 adversarial review CH1–CH5;
- TB-REV-215 independent review;
- DESIGN §2.1 item 10, §4.9.

CB-257 is Code + Build only and test-only:
- apply exactly one diff;
- compile the CB-256 target set (`directional_core`, `directional_pipeline`, the four surface-cell test binaries, `directional_compiled_api_tests`, `directional_benchmarks`) with GMP/GMPXX and `runtimeExecution=false`;
- STOP on any hash, path, patch or compile mismatch. Do not adapt.

Base: HEAD `70709a41c`. CB-256 is applied there: the test file's blob is `5a952a10`, CB-256's postimage.

## `M6-CP3-CB-257-P13-SPHERE-CHAIN-PRODUCTION-GATE-CENSUS`

Diff `Architecture_M6_CP3_CB257_P13_Sphere_Chain_Production_Gate_Census_Exact.diff`: SHA-256 `2bfa2c4855cea41f883639ccaa117537595da9da7bac3f4ebf6285c9a393782b`, 12,083 B, +207/−0, one path.

| Path | Pre blob | Post blob | Post SHA-256 |
|---|---|---|---|
| `tests/SurfaceCellTracingDisplayTests.cpp` | `5a952a10d027fa915dfd9fec5cf31710769bf352` | `56764b53df841b21cc3b7e993de8fc4fa5465218` | `c25cdb591bdb93ca64be023bdd040dcf8fb96ce5142cc2b711a3843bcffac833` |

**What the diff adds.** It adds one test, `RegionQuadMeshChain.SphereChainMeshFinalSurfaceGateReceipt`, and one helper, `chain_region_local_quads`, appended at the end of the file. It changes no product, CMake, fixture or other test bytes.

**What the test does.**
- **Inputs.** It builds row 1110's inputs with row 1110's own builder (`build_sphere_chain_final_validation_inputs`) on the process-wide sphere chain (`sphere_chain_products()`).
- **Constraints.** It completes the constraints the pipeline assembles before its pre-optimizer gate (`RemeshPipeline.cpp:14831–14983`) from the sphere run's products.
- **Gate call.** It calls `validate_source_authoritative_final_surface_mesh` with the arguments of `RemeshPipeline.cpp:14998–15001`.
- **Receipt.** It prints the receipt, then checks the post-run premises.
- **Constraint sources.** The definition's constraint table names the source of every field.

**Linking.** The test binary needs no CMake change. `directional_compiled_api_tests` already compiles this file (`cmake/DirectionalTests.cmake:59–69`). It links `Directional::directional`, which links `Directional::pipeline`, whose `directional_core` holds `src/geometry/SurfaceMeshOptimizer.cpp` (`CMakeLists.txt:220`). Row 1110 already calls `source_optimization_has_complete_authority` from that file in this translation unit.

**Check.**
- The diff passes `git apply --check` on HEAD `70709a41c` (clean tree).
- It reverse-applies to the preimage and re-applies to the postimage blob.
- `git diff --check` is clean, no line exceeds 100 columns, and the code holds no plan or turn IDs.

**Warning flags.**
- **Project and CI.** The project sets no warning flags (`CMakeLists.txt`, `cmake/*.cmake`). CI (`agent-compile-reusable.yml`, ubuntu-24.04 default compiler) configures `-DCMAKE_BUILD_TYPE=Release` with no `CMAKE_CXX_FLAGS`, no `-Werror` and no `COMPILE_WARNING_AS_ERROR`.
- **This check.** It used the Release defines plus `-Wall -Wextra`, which is stricter than CI.

`-fsyntax-only` of the test translation unit, base blob vs post blob:
- **Setup.** Homebrew clang, `-std=c++20 -O3 -DNDEBUG -Wall -Wextra`, the GMP defines, `-include iterator`.
- **Result.** 0 errors on both, and 28→28 warnings. The warning multisets are identical once line numbers are stripped. All 28 come from existing headers.
- **Negative control.** One unused local injected into the new test raises the count to 29.
- **Not covered.** CI compiles with GCC. GCC-only diagnostics are not covered by this clang check.
- This is not compile evidence.

## Gate: `gates/Architecture_M6_CP3_CB257_TB216_Sphere_Chain_Production_Gate_Census_Full_Gate_Case_Manifest.tsv`

- 1119 rows, 1120 lines, 173,133 B. SHA-256 `62016608a4fb98423337aa7fd863d4b4ee41e7737ceb2a0955d51b88ebc3d10f`.
- The first 1119 lines (header and rows 1–1118) are byte-identical to the TB215 TSV `af63656a920e824d80dbfbf7ec13e4012526505decb28585c37f81dbc566cdf6`.
- New row: binary `directional_compiled_api_tests`, identity prefix `defn-sphere-chain-production-gate-census:`, GUARD, PASS:
  - 1119 `RegionQuadMeshChain.SphereChainMeshFinalSurfaceGateReceipt`
- RR4 holds: ids equal line positions, and identities and (binary, filter) pairs are unique. There is no overlap with the deferred ledger v5 `fd433f54…` (81).
- Membership: 1119 + 81 = **1200**. This is counted as the TB215 manifest counts it, gated rows plus deferred rows (1118 + 81 = 1199 there).

## `M6-CP3-TB-EXEC-216`

The comparator is TB215 result `15700898951`, under N1 (GoogleTest timing fields) and N2 (CRLF) only.

**Byte-equal rows (N1/N2), PASS: all 1118 inherited rows.** The diff only adds a test, so no inherited row's log may change.

**New row 1119: PASS with a complete receipt.**
- **No expected log bytes.** The receipt values are recorded, not judged. They are run-only data, and no threshold outcome is predicted.
- **Receipt order.** The receipt is printed after the gate runs and before the post-run premise checks, in this fixed order:
  - `SphereChainFinalGate quads=`, `vertices=`, `singularities=`, `optionsTargetSize=`;
  - one `SphereChainFinalGate <field>=<value>` line for each of the 58 scalar fields of `SurfaceFinalValidationReport`, in declaration order, starting with `accepted` and ending with `bowTieVertexCount`;
  - `SphereChainFinalGate strictValidationIssues=<n>`, then n lines of the form `SphereChainFinalGateIssue code=<name> face=<f> vertex=<v> edge=<a>,<b> regionLocalQuads=<region:quad,…|none|->`;
  - `SphereChainFinalGate missingFeatureRailIds=<m>`, then m lines of the form `SphereChainFinalGateMissingRail id=<i>`.
- **Value format.** Doubles are printed with 17 significant digits and bools as `true`/`false`.
- **Complete receipt.** The receipt has 64 + n + m lines and every named field is present once.
- **Determinism.** The receipt is deterministic for a fixed binary and platform.

**Premises (a failure is STOP, routed to Review; it is not census evidence).**
- **Pre-run ASSERTs:**
  - the row-1110 builder premise string is empty;
  - the chain exists and its quad count is greater than 0;
  - the measured positions and quads equal the chain mesh's, bit for bit;
  - the authoritative rails are empty;
  - the cross field and its singularities are kept, the X and Y field rows equal the source face count, and the singular cycles and indices have the same length, greater than 0;
  - the metric field is kept, with one target size per source vertex;
  - there is one face normal per source face;
  - the constraints have no boundary loop or boundary edge.
- **Post-run EXPECTs:**
  - `strictValidationUsed && provenanceValidationUsed`;
  - `sourceAuthoritativeValidationUsed`;
  - `requiredSingularityValenceTargetCount` equals the singular-cycle count;
  - `quadToSourceSampleCount > 0` and `sourceToOutputSampleCount > 0`.

**Reading results.**
- **Premise failure** (ASSERT or EXPECT above): STOP. Review decides; no rerun, no adaptation.
- **Derivation check:**
  - `make_source_authoritative_validator_options` builds strict-validator options equal to row 1110's `sphere_chain_final_validation_options`, on the same mesh.
  - So a receipt with `strictValidationIssues` > 0 while row 1110 PASSes in the same run is a derivation error: STOP, never a census value.
  - The same holds for `sourceAuthoritativeValidationUsed`, `localSheetCompatibilityPassed`, `orderedBoundaryCyclesPassed` or `authoritativeFeatureRailsPassed` reading false.
- **Any inherited row differing:** derivation error, STOP.
- **Cost STOP.** The harness has no per-row kill in gate mode, so each of the following is STOP, not evidence, with no retry or rerun:
  - elapsed time over 600 s in `resources/<row>.time.txt` (`/usr/bin/time -v`);
  - `HARNESS_TIMEOUT 600s` or exit 124;
  - the job ending before a verdict.
- **Cost estimate for 1119** (an estimate, not a measurement):
  - TB214 measured row 1110 at 102.76 s, and the TB215 inherited rows moved by only +0.19% in total.
  - TB214 measured row 1111 at 155.75 s; it runs the same builder and four strict validations.
  - TB215 measured row 1115 at 53.35 s, which bounds the shared fixture and chain cost.
  - Row 1119 runs row 1110's builder and one final gate. The gate runs one strict validation, plus 3×3 bilinear projections per quad, a fixed sample set per source triangle, and per-quad normal and field lookups. These loops have never been measured on this mesh.
  - Expected: about 120–250 s, below 600 s.
- **Routing (A/B/C) is decided by TB-REV-216, not by TB-EXEC-216.** TB-EXEC records the receipt and the PASS and claims no route.

**Pass rule.** All 1119 rows PASS. Byte-equal rows have zero tolerance.

**Not allowed:**
- validator, optimizer, pipeline, threshold or DESIGN changes;
- running the optimizer before the gate, or a counterfactual optimizer run;
- product code or a caller;
- a tier decision;
- promotion.
