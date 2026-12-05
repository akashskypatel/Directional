# CB-251 exact manifest and TB-EXEC-210 contract (DRAFT, 2026-12-01 UTC)

Authority:
- [TB-REV-209R adversarial review](../Architecture_M6_CP3_TB_REV_209R_Adversarial_Review_20261201.md) AB2–AB3;
- [summed admission DEFN](../Architecture_M6_CP3_DEFN_P13_Summed_Resource_Admission_20261201.md);
- [seam/mesh demand DEFN](../Architecture_M6_CP3_DEFN_P13_Seam_Mesh_Demand_Admission_20261201.md);
- DESIGN item 9 and `:847`.

CB-251 is Code + Build only:
- apply exactly one diff;
- compile the eight GMP/GMPXX targets with `runtimeExecution=false`;
- STOP on any hash, path, patch or compile mismatch, and do not adapt.

Base: HEAD `516d333e0`, test blob `bcbf4c32` (the CB-250 postimage).

## `M6-CP3-CB-251-P13-SEAM-MESH-DEMAND-ADMISSION`

Diff `Architecture_M6_CP3_CB251_P13_Seam_Mesh_Demand_Admission_Exact.diff`: SHA-256 `de777b846efcc668c401a7a55186bdf722cf1d8c10bbd76d650f38283183b62f`, 23,114 B, +316/−5.

| Path | Pre blob | Post blob | Post SHA-256 |
|---|---|---|---|
| `include/directional/geometry/QuadAssemblyResourceAdmission.h` | `ee28c101` | `d040f79b` | `e7ed95260071c6d9a2506ee5752b8428df1641ae43c9725e0963d02174041126` |
| `include/directional/geometry/RegionQuadMeshChain.h` | `1f536152` | `cc528e00` | `0eb8e9d3deae0c2d153f68c0737e8d9d11ee5dbaa89845b43fd949b57db9af29` |
| `src/geometry/QuadAssemblyResourceAdmission.cpp` | `eaf6a215` | `edd5f5d0` | `00cf73d86279aab809b905e05be28e0377ef0a849cab757e346f03266ffaba15` |
| `src/geometry/RegionQuadMeshChain.cpp` | `315a2135` | `c5247958` | `0b4fc9e4e481e0e8add922b0852b2550709ed2ee0565bcabb46d471cd200c260` |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `bcbf4c32` | `9eaeed46` | `dea92a72cb7a13e72c783e879378118d0b73d4c3756aba057cd6dd6233a26782` |

**Content.**
- New `ResourceAdmissionStage::SeamsAndMesh = 3`.
- New `SeamMeshShape`, `region_seam_mesh_shape`, `seam_mesh_resources` and `StagedResourceAdmission::admit_seams_and_mesh`.
- The chain admits this stage before `certify_seam_reciprocity`. Its refusal is reported at chain stage `Seams`; no new chain stage is added.
- The three existing stage demands and their functions are unchanged.

**Corrected expected value (authorized).** Row 1097, `RegionQuadMeshChain.SphereChainEqualsTheStageByStageComposition`.
- Its admitted-total expectation changes from the three-stage sum to the four-stage sum. The fourth term is computed in the test from `region_seam_mesh_shape` and `seam_mesh_resources`.
- Reason: the chain now admits a fourth stage, so a three-stage expectation would under-report.
- The comment changes from "the staged admission's total" to "the staged admission's total over all four stages". No other change.
- The assertion prints nothing when it passes, so row 1097's raw log is unchanged.

**Other existing rows that read the admission or chain state; all unchanged:**
- Row 1094 counts 3 stages after the aggregate, without calling the fourth.
- Row 1095's refusal paths all precede the fourth stage.
- Row 1096 checks the aggregate's embeds flag only.
- Row 1098's per-stage budgets refuse at Fragments, Triangulation or Aggregate, all before the new stage.
- No test enumerates the stage names.

**Check.** In a scratch worktree at `516d333e0` the diff passes `git apply --check`, applies, and reverse-applies to a clean tree. `-fsyntax-only` reports 0 errors, and the warning sets are identical before and after on all eight checked TUs (19/19/19/19/19/3/24/3). This is not compile evidence.

## Gate: `gates/Architecture_M6_CP3_CB251_TB210_Seam_Mesh_Demand_Admission_Full_Gate_Case_Manifest.tsv`

- 1102 rows, 1103 lines. SHA-256 `09a116ae7701d84432c7a120380eb50adf8087b01851a841659b47b1d956ff76`.
- The first 1099 lines are byte-identical to `2753917885991b52b89c7fe5b8530a3598e4c882019546424aa5be743e477d7c`.
- New rows (binary `directional_compiled_api_tests`, identity prefix `defn-seam-mesh-demand-admission:`, GUARD, PASS):
  - 1099 `QuadAssemblyResourceAdmission.SeamMeshDemandBoundsTheBuiltSeamsAndMesh`;
  - 1100 `QuadAssemblyResourceAdmission.SeamMeshRefusalLeavesTheAdmittedTotalUnchanged`;
  - 1101 `RegionQuadMeshChain.RefusesSeamsAndMeshWhenTheBudgetCoversOnlyTheEarlierStages`;
  - 1102 `RegionQuadMeshChain.SphereChainCompletesAtTheExactFourStageBudget`.
- RR4 is asserted: row ids are unique and equal their line positions, and identities and (binary, filter) pairs are unique. No new pair is in the deferred ledger (`fd433f54…`, 81).
- Membership: 1102 + 81 = **1183**.

## `M6-CP3-TB-EXEC-210`

**Pass rule:**
- All 1102 rows PASS.
- Rows 1–1098 each equal their TB209R result `15512851985` raw log (ZIP `90249c87…dcdb`) under N1 (GoogleTest elapsed time) and N2 (CRLF) only. Zero tolerance; no N3, strip or count contract.

**Expected output of the new rows** (derived; none of the four tests writes to any stream):
- Each new test reaches the sphere through `prescribed_sphere_run()`, a function-local static built once per process. Building it runs the pipeline, whose unconditional `std::clog` emitters (YY5) write the shared 334-line fixture block. The chain and the admission write nothing.
- So rows 1099 and 1100 (suite `QuadAssemblyResourceAdmission`) must each equal TB209R row 1094's raw log under N1/N2, after replacing the test name `StagedAdmissionAdmitsTheSphereStagesInOrderAgainstOneBudget` with the row's own name wherever it appears. That covers the filter note and the RUN, OK and summary records.
- Rows 1101 and 1102 (suite `RegionQuadMeshChain`) must equal TB209R row 1097's raw log in the same way, after replacing `SphereChainEqualsTheStageByStageComposition`.
- No other line may differ: the 334-line block appears exactly once, in the same position.

**Falsifiers.**
- **1099:** a demand below the built mesh's 2 × rows + seams, below its quads, or below the seam count. This is a non-vacuity lower bound on the built sphere only. Term-by-term soundness rests on the static derivation in the DEFN, and no mutation claim is made for this row.
- **1100:** a refusal changes the admitted total or count; an out-of-order fourth stage is admitted; the refusal names a stage other than `SeamsAndMesh`.
- **1101:** the chain completes (check removed), refuses at another stage, or `completed` does not end at `QuadSupports`.
- **1102:** the chain does not complete at the exact four-stage budget (double admission, or a larger demand), its admitted total is not the four-stage sum, or its products differ from the composition.
- **Any inherited row unequal:** STOP.
- **Any new-row raw log** that differs from the derived expectation: STOP.

**STOP conditions.** A hash or compile mismatch; any inherited row difference; any new-row output beyond the derived log; any need to edit another existing test.

**Not allowed.** A pipeline caller or `SurfaceCellOptions` field; a change to the budget constant, dispatch, veto or φ; a tier decision; weakening tests; TB209 credit.
