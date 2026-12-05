# CB-255 exact manifest and TB-EXEC-214 contract (2026-12-03 UTC)

Review rulings applied:
- **R1 (row 1051):** accepted as a contract update, with a positive source-dependence check added.
- **R2 (row 1085):** option (c). The row is rebound to a test-side uniform-weight map.

Authority:
- region lift validity definition (this turn);
- TB-REV-213 adversarial review AF1–AF5;
- TB-REV-205 QD1/QD2;
- DESIGN §4.9, §6.5, §9, §10.1.

CB-255 is Code + Build only:
- apply exactly one diff;
- compile the eight GMP/GMPXX targets with `runtimeExecution=false`;
- STOP on any hash, path, patch or compile mismatch, and do not adapt.

Base: HEAD `ec8b8f2df`. Code is identical to `04f41f5a4`; the commits between them change only STATUS.

## `M6-CP3-CB-255-P13-POSITIVE-WEIGHT-SQUARE-MAP`

Diff `Architecture_M6_CP3_CB255_P13_Positive_Weight_Square_Map_Exact.diff`: SHA-256 `d74a9b0f836f896b66e66a760f74187fa5e4e3b7bb84f2bc45083cd790f07420`, 49,896 B, +570/−158.

| Path | Pre blob | Post blob | Post SHA-256 |
|---|---|---|---|
| `include/directional/geometry/RegionSquareMap.h` | `a01b9097` | `286b718d` | `ee132e404c4241f64b2004189e78178214142dbf4e594faaad97dea4de70dca4` |
| `src/geometry/RegionSquareMap.cpp` | `f44c76bc` | `2e1ccb74` | `c24c0fce8ea8eba77c564dcdfdadd88b4f17f50bc696f4a265dc02baa229cd1a` |
| `src/geometry/RegionQuadMeshChain.cpp` | `d88fd151` | `8ee69460` | `f5e76862a3e10a53aa2243bb93e80655b6f1d134fe2e177049ffdc1e88fca6fc` |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `d5b97288` | `fc7b7b22` | `714ac6dca795e0587011f8c3e0f0317695385efbe0735424ef0efe1f6a8d1658` |

**Product.** `map_region_to_unit_square` takes `sourceVertices`.

Boundary placement, breakpoint authority and the certificate are unchanged. The boundary reads no source position.

Free vertices are solved with mean-value weights (Floater 2003) built from the source geometry:
- **Inputs.** Each triangle with a free corner reads the positions `evaluate_exact_source_point` gives for its three vertices, taken as exact dyadics.
- **Square roots.** Each one is `floor(sqrt(floor(q·4^e)))/2^e`.
- **Weights.** Each added weight is `floor(w·2^e)/2^e`. In both cases `e` makes the integer at least 2^32.
- **Arithmetic.** Everything is GMP integer or rational arithmetic. No libm call, floating-point arithmetic or FMA enters a weight.
- **Half-angle tangent.** It uses a branch with no cancellation: `|a×b|/(|a||b|+a·b)` when `a·b>0`, otherwise `(|a||b|−a·b)/|a×b|`.

Positivity follows by construction. With `|a×b|²>0`, every rounded root is at least `2^-e·2^32 > 0`. Each branch's numerator and denominator are then positive, so every weight is strictly positive. A non-positive weight is unreachable, so it gets no reason of its own.

A triangle with a free corner and `|a×b|²=0` (collinear, including a zero-length edge) returns `DegenerateSourceNeighbourhood` (6), naming the triangle. There is no fallback.

A position that cannot be evaluated is `InputMismatch`. An isolated free vertex still gives `SingularSystem`, now through its zero column.

Storage stays within `region_square_map_resources`: the weights go straight into the dense system, and positions are evaluated per triangle. Work is charged one per triangle. The chain passes its `sourceVertices`.

**Tests.**
- Mechanical: call sites pass the source vertices (`map_sphere_regions`, `assemble_run`, rows 1046 and 1081).
- Row 1103: the stage reason list gains `degenerate-source-neighbourhood`, as designed.
  - This is the only pinned enumeration of square-map reasons. It is built by `emitted_reason_names`, which walks enum values 0–255.
  - The chain classifier leaves every SquareMaps reason Rejected, because that stage has no declines (`RegionQuadMeshChain.cpp`, `classify_region_quad_chain_failure`, `default: break`). Its header says the same: "any reason this list does not name is Rejected". The new reason is therefore Rejected.
- **Row 1051 (R1)** keeps the built-map assertion and the exact `BoundaryNotConforming` quad-vertex assertion, and checks two new things:
  - (i) Every boundary position is unchanged under the breakpoint tamper.
  - (ii) Source dependence:
    - **Choice.** In the same region, take the first triangle in index order that has a free corner `f` (the first free corner in k order). Its corner `c` is the first `ExactSourceFacePoint` corner after `f` in cyclic order.
    - **Move.** `c` moves exactly to the barycentric midpoint between itself and `f` in the triangle's face, via `canonical_exact_source_face_point`.
    - **Assertion.** The map must refuse with exactly `DegenerateSourceNeighbourhood`, or be built with every boundary position unchanged and at least one free position changed.
    - If no such triangle exists, that is `FAIL`.
- **Row 1085 (R2)** is rebound:
  - `uniform_square_map` (test side) builds all eight regions with weight 1 on each distinct neighbour, keeping the product's boundary positions. This is the pre-CB-255 system: diagonal = neighbour count, off-diagonal −1.
  - **Independent check, exact.** Each free vertex satisfies `degree·p_v = Σ p_u` over its distinct neighbours, computed separately from the solve. With the boundary fixed, a non-singular system has exactly one such solution. That fixes the map as the one the product built before CB-255: its boundary placement is untouched by the diff and reads no source point.
  - **Downstream path.** The maps go through `support_sphere_regions` (default work limit), `certify_sphere_seams` and `assemble_sphere` (`assemble_certified_quad_complex`). This is the same path, in the same order and with the same limits, as `sphere_complex()`. Then `assembled_quad_mesh` and `quality_census`, as before.
  - Every assertion and print after the complex is byte-unchanged, `ASSERT_FALSE(implicated.empty())` included.
- **Shared exact solve.** Row 1086's helper is split into `weighted_square_map`, which reuses row 1085's solve, plus `mean_value_square_map` and `uniform_square_map`.
  - The block moves above row 1085.
  - Row 1086's weights, solve and validity checks are unchanged. Its body is unchanged; only its comment changes.
- **Comments made true.**
  - Row 1085's header now says phi is the rebuilt uniform-weight map.
  - Row 1086's header now says the other regions keep the product's maps.
  - The helper no longer claims "the product's uniform weights".
  - Row 1051's header describes (i) and (ii).
- Three tests appended:
  - `RegionQuadMeshChain.SphereChainMeshHasNoSelfIntersectingOrOpposedQuad`;
  - `RegionSquareMap.RefusesADegenerateSourceNeighbourhood`;
  - `RegionSquareMap.SourceFaceRowPermutationLeavesTheMapPositionsUnchanged`.
- The test bodies of rows 1083 and 1110 are byte-unchanged; each extracted body hashes equal at base and post. Row 1086's body is byte-unchanged too.

**Check.** In a scratch worktree at `ec8b8f2df`:
- the diff passes `git apply --check`, applies to the four post blobs, and reverse-applies to a clean tree;
- `git diff --check` is clean;
- there are no plan IDs in the diff;
- one added line is over 100 columns. It is a pre-existing line of the moved helper, copied verbatim.

`-fsyntax-only` reports 0 errors, with identical warning multisets on base and post (line numbers stripped):
- Compiler: Homebrew clang with `-std=c++20`, the project standard.
- `-include iterator` is added on both sides, for a local libc++ header gap.
- Warning counts:
  - RegionSquareMap.cpp 3→3;
  - RegionQuadMeshChain.cpp 3→3;
  - RegionQuadSupport.cpp 3→3;
  - QuadAssemblyResourceAdmission.cpp 3→3;
  - test TU 8→8.
- The previous draft's 22/27 counts came from runs without `-std=c++20`, so the two sets of counts are not comparable.

This is not compile evidence.

## Gate: `gates/Architecture_M6_CP3_CB255_TB214_Positive_Weight_Square_Map_Full_Gate_Case_Manifest.tsv`

- 1114 rows, 1115 lines, 172,119 B. SHA-256 `606d8c9bba63d6c174d81dcab19fb58d0a8f4eddb1b31e118e6539002d794f22`.
- The first 1112 lines are byte-identical to `7c0c94b7…f96b` (TB213).
- New rows: binary `directional_compiled_api_tests`, identity prefix `defn-region-lift-validity:`, GUARD, PASS:
  - 1112 `RegionQuadMeshChain.SphereChainMeshHasNoSelfIntersectingOrOpposedQuad`
  - 1113 `RegionSquareMap.RefusesADegenerateSourceNeighbourhood`
  - 1114 `RegionSquareMap.SourceFaceRowPermutationLeavesTheMapPositionsUnchanged`
- RR4 holds: ids equal line positions, and identities and (binary, filter) pairs are unique. There is no overlap with the deferred ledger `fd433f54…` (81).
- Membership: 1114 + 81 = **1195**.
- The TSV is unchanged by the R1/R2 revision. Rows 1051 and 1085 keep GUARD PASS.

## `M6-CP3-TB-EXEC-214`

The comparator is TB213 result `15653730204`, under N1 (GoogleTest timing fields) and N2 (CRLF) only.

**Byte-equal rows (N1/N2), PASS.** Every inherited row not listed below. This includes:
- the map, support, seam, assembly, mesh, provenance and chain rows that print nothing;
- the edited rows 1046, 1051 and 1081 (no output on PASS), and row 1103;
- **row 1085**: its log must be byte-equal to TB213 row 1085 under N1 only. All its `SphereDiagnosis*` lines, the implicated faces and every value must match. Any difference is a derivation error (STOP);
- the weight-independent receipts 1056 (`seams=18 seamPoints=480 chainedSpanArcs=0`), 1067 (counts, valences, origins per vertex) and 1040/1029/1087;
- row 1084 (other binary);
- row 1111.

**Rows whose log may change; PASS required; only the named fields may differ. A change in any other byte is STOP.**
- **1045 `SphereRegionSquareMap`:** `built=1` and freeVertices 18, 21, 3, 15, 3, 18, 18, 20 are exact. `minTwiceArea` and `maxDenominatorBits` may differ.
- **1050 `SphereRegionQuadSupport`:** `built`, `quads`, `quadVertices` and `boundaryVertices` are exact. `onSharedImageEdgeOrVertex` and `faceInterior` may differ, because interior coincidences depend on the weights.
- **1072 `SphereQuadMeshGeometry`:** `pureQuads=1`, `nonManifold=0` and `chi=2` are exact. Under the hypothesis `quadsOpposingSourceNormal=0`, the same predicate as row 1112. The other fields may differ.
- **1083:** no `SphereQualityHit` lines. `faces=7270` and `pairsSharingVertex=29074` are exact. Predicted under the hypothesis: `quadSelfIntersecting=0 pairIntersecting=0 opposedSourceNormal=0 validatorSelfIntersecting=0`. `pairsPrunedDisjoint + pairsTested = 26393741`, the pair count C(7270,2) minus the sharing pairs.
- **1086:** `region=1 freeVertices=21` and `region=7 freeVertices=20` are exact, with `movedVertices` at most the free count. `V=7272 E=14540 F=7270` are exact. The other fields may differ.
- **1110:** predicted PASS. Its log must equal the TB213-derived expected PASS log (`606af4b4…33d0`, from TB212 row 1108) under N1/N2.

**Causal counterfactual.** Rows 1085 and 1112 run on the same triangulations and boundary positions, through the same downstream stages; only the free-vertex weights differ. The expected joint outcome is:
- **row 1085 PASS**: the uniform map still yields the implicated faces (TB213's 2337, 2338, 2367, 2397, 6154, 6264, 6266, 6269, 6270, 6271, 6338);
- **row 1112 PASS**: the product's positive-weight mesh has no hit.

Together they attribute the defect's removal to the weight change.

**Row 1051 prediction: PASS.**
- (i) and the `BoundaryNotConforming` assertion are exact consequences of unchanged code: the boundary placement reads no source point.
- (ii) is pre-registered, and rests on a genericity argument rather than a proof:
  - **Why it should pass.** The moved corner `c` is a corner of a triangle with a free corner, so its evaluated position enters the weights of `f`'s row. Moving `c` changes those weights.
  - **Other refusals are excluded.** A built map remains certain apart from the typed degenerate case. Every weight is strictly positive. The triangulation already refuses `dividing-edge-on-one-side`, so by Floater's theorem for positive weights on a weakly convex boundary every triangle image stays strictly positive. The sparsity pattern, and with it the work charged, is unchanged.
  - **Why it is not a proof.** The check fails only if the exact solution is identical despite the changed weights, that is, if `Σ_j (w'_vj − w_vj)(x_j − x_v) = 0` holds exactly in every affected row at the old solution. This exact cancellation in dyadic weights rounded to 2^-32 cannot be excluded statically. It can only be observed by a run. An exact zero `|a×b|²` among the double-evaluated positions after the breakpoint tamper is likewise excluded only generically; it would make the kept built-map assertion RED. For (ii) such a zero is the accepted typed refusal.
  - **If (ii) is RED** (no free position changed, or a refusal other than `DegenerateSourceNeighbourhood`): derivation error, STOP and route to Review. Never weaken the check.
  - **Falsifier property.** The pre-CB-255 uniform map would fail (ii), since no position changes and there is no refusal.

**Expected logs of the new rows:** PASS, with logs equal under N1/N2 to the following TB213 raw logs with the test name replaced:
- 1112: row 1097 (same suite);
- 1113: row 1046 (same suite);
- 1114: row 1078, with the suite name replaced as well. Both runs follow the same fixture order: the prescribed sphere first, then the permuted run.

The derivation assumes that `quality_census` and the map print nothing. Row 1086's accepted log, which calls `quality_census`, shows only its own receipts. Any other output is STOP.

**Pass rule.** All 1114 rows PASS. Byte-equal rows, row 1085 included, are zero-tolerance.

**RED and STOP semantics:**
- **Premise or fixture failure** (`ASSERT` on input availability or chain products, or a SquareMaps-stage refusal of the sphere, `degenerate-source-neighbourhood` included): STOP, route to Review. This is not hypothesis evidence.
- **Weight hypothesis falsified, not the product:**
  - Row 1112 RED on census hits.
  - Row 1110 RED whose issues are only geometry codes (`SelfIntersectingFace`, `FlippedFace`, or quality thresholds).
  - Expected coupling: row 1083 printing hits. Row 1085 is unaffected, because it does not read the product's weights.
  - Route to the region-lift certificate DEFN, with the issue faces.
- **Derivation error (STOP, correct the derivation, never weaken the test):**
  - row 1042 (certificate) RED;
  - rows 1113 or 1114 RED;
  - row 1083 RED;
  - row 1051 RED, including (ii);
  - row 1110 RED with any authority, provenance or topology code;
  - row 1085 RED anywhere (the uniform-map check, location, seams, assembly, or `ASSERT_FALSE(implicated.empty())`), or a row 1085 log that differs from TB213 under N1;
  - any byte-equal row differing;
  - any changed row differing outside its named fields.
- **Cost:** not measured.
  - Map denominators grow from 45–75 bits to an estimated several hundred, and the location runs one exact test per (quad vertex, triangle).
  - Row 1085 now also builds the eight product maps (for their boundary positions) and runs its own location, seams and assembly.
- **Timeout STOP rule (pre-registered).**
  - **The harness has no per-row kill in gate mode.** TB-EXEC runs `m6_cp3_targeted_artifact_harness.sh`, whose `gate = cases[0][1] != 'OBSERVE'`. Gate rows run under `process.wait()`; the 600 s kill (`HARNESS_TIMEOUT 600s`, exit 124) applies only to OBSERVE/census runs. `m6_cp3_local_gate_driver.py` applies the same 600 s kill to every row. The test-benchmark workflow sets no `timeout-minutes`.
  - **Rule.** The existing limit, 600 s, is read from the harness's existing per-row record `resources/<row>.time.txt` (`/usr/bin/time -v`, "Elapsed (wall clock) time"). No harness change is made.
  - **Rows covered.** Every row; the new cost is concentrated in 1045, 1046, 1050, 1051, 1056, 1067, 1072, 1081, 1083, 1085, 1086, 1110 and 1112–1114, and in every other row that builds the sphere square maps or chain.
  - **STOP conditions.** Any of these is a cost STOP, not evidence:
    - the row's elapsed time exceeds 600 s;
    - its log carries `HARNESS_TIMEOUT 600s` or exit 124;
    - the job ends before the row's verdict.
  - Its verdict is not used, and there is no retry, rerun or timeout substitution. Route to Review.

**Not allowed.** Validator, optimizer, pipeline, dispatch, veto or admission changes; a lifted-quad certificate; a caller or option field; a tier decision; weakening tests; editing rows 1083 or 1110.
