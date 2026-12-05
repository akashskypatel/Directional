# CB-248 / CB-249 exact manifest and TB-EXEC-209 contract (DRAFT, 2026-12-01 UTC)

Authority:
- [DEFN P13 summed resource admission](../Architecture_M6_CP3_DEFN_P13_Summed_Resource_Admission_20261201.md);
- [blocker resolution](../Architecture_M6_CP3_DEFN_P13_Summed_Resource_Admission_Blocker_Resolution_20261201.md) R2(a);
- staged admission DEFN SA1–SA3; admission capacity DEFN AC1–AC3;
- DESIGN `:46` (item 9), `:847`.

Each CB is Code + Build only, applied in order (CB-248, then CB-249):
- apply exactly one diff each;
- compile the eight GMP/GMPXX targets with `runtimeExecution=false`;
- STOP on any hash, path, patch or compile mismatch, and do not adapt.

Base: HEAD `e35120f65`.

## `M6-CP3-CB-248-P13-STAGED-SUMMED-RESOURCE-ADMISSION`

Diff `Architecture_M6_CP3_CB248_P13_Staged_Summed_Resource_Admission_Exact.diff`: SHA-256 `1163346927bb5c1af28bed7a64c096d9c8655a2820bd9f0858badca417616717`, 19,778 B, +317/−7.

| Path | Pre blob | Post blob | Post SHA-256 |
|---|---|---|---|
| `include/directional/geometry/QuadAssemblyResourceAdmission.h` | `9e1d12be` | `ee28c101` | `dd70a75aad86e9c1b8af731fa2bafdb64a0e63f02da2cf52dbaa7dd55ec20524` |
| `src/geometry/QuadAssemblyResourceAdmission.cpp` | `1ee69df4` | `eaf6a215` | `7cc567065df85869cb14dcee3bd6b18fadba5b0d554321f0398de7bc998f0189` |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `692d6db6` | `0fd1ce4e` | `0f9e84d8982cde9e348fa17eef8b706d42e7a86b5cda8123946b2c4aed722a45` |

## `M6-CP3-CB-249-P13-REGION-QUAD-MESH-CHAIN`

Diff `Architecture_M6_CP3_CB249_P13_Region_Quad_Mesh_Chain_Exact.diff`: SHA-256 `2acdd1f4d0e7adfae06ad9c0fb729fff084ed2c7550a8e5516f59c2895887903`, 20,101 B, +392/−0. It applies on the CB-248 postimage.

| Path | Pre blob | Post blob | Post SHA-256 |
|---|---|---|---|
| `CMakeLists.txt` | `a8bc11b8` | `4d0f10a9` | `1ded2be72609ffaa7336af8039d87be44fcea47f9c6fb60efaf6c8e808d1f19d` |
| `include/directional/geometry/RegionQuadMeshChain.h` | new | `1f536152` | `57a0239b040f9584c59fa8aaa62a177b4a95888746c708774e760d066e0a3cc4` |
| `src/geometry/RegionQuadMeshChain.cpp` | new | `315a2135` | `4c9f0307a1db338290e1111478676e433d51e6172493fbd8d63cb26635da5ecb` |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `0fd1ce4e` | `0516e2ac` | `ef6cb59d413dac6ed930235bbfd259e2fca96819a4b4e4c706c0bb7dd596da9b` |

**Chain check.** In a scratch worktree at `e35120f65`, the chain passed `git apply --check`, both diffs applied, and every blob above was observed. Reverse-applying both left a clean tree. `-fsyntax-only` reported 0 errors, and its warning sets were identical to base for every touched TU. The new TU's 19 warnings all come from existing headers. This is not compile evidence.

## Gate: `gates/Architecture_M6_CP3_CB248_CB249_TB209_Summed_Resource_Admission_Full_Gate_Case_Manifest.tsv`

- 1098 rows, 1099 lines. Full SHA-256 `2753917885991b52b89c7fe5b8530a3598e4c882019546424aa5be743e477d7c`.
- The first 1094 lines are byte-identical to TB208 `c7a93fe19739dacf0b5cc84bbfc4aab2848458fc1e00f2c844f7e3da5a085470`.
- New rows (binary `directional_compiled_api_tests`, identity prefix `defn-summed-resource-admission:`, GUARD, PASS):
  - 1094 `QuadAssemblyResourceAdmission.StagedAdmissionAdmitsTheSphereStagesInOrderAgainstOneBudget`;
  - 1095 `QuadAssemblyResourceAdmission.StagedAdmissionRefusalNamesItsStage`;
  - 1096 `QuadAssemblyResourceAdmission.StagedAdmissionUsesTheActualEmbedsFlag`;
  - 1097 `RegionQuadMeshChain.SphereChainEqualsTheStageByStageComposition`;
  - 1098 `RegionQuadMeshChain.RefusesEachStageBeforeItRunsWhenTheBudgetIsShort`.
- RR4, asserted: every row id equals its line position, and identities and (binary, test) pairs are unique, with no duplicates. No new test or identity is in the deferred ledger `fd433f54…64ce` (81).
- Membership: 1098 gated + 81 deferred = **1179**.

## `M6-CP3-TB-EXEC-209`

**Inputs:**
- the CB-248 and CB-249 package;
- the harness;
- the 1098-row TSV above and the deferred ledger;
- comparators: TB208 result `15462494323` (ZIP `ac814d5e…5c`) and the accepted TB208R replay.

**Pass criteria:**
- All 1098 rows PASS.
- Rows 1–1093 are equal to the TB208 / TB208R reference with zero tolerance under N1/N2/N3, with no further normalization.
- Receipts from inherited rows are byte-identical.
- The new rows' output is recorded verbatim. ~~They print nothing beyond GoogleTest records.~~ Falsified by [TB-REV-209](../Architecture_M6_CP3_TB_REV_209_Summed_Resource_Admission_Independent_Review_20261201.md): 334 exact ordered existing sphere diagnostic records per new row. Original STOP remains. Prospective correction must be frozen by `M6-CP3-DEFN-P13-SUMMED-ADMISSION-WITNESS-CORRECTION`; no retrospective acceptance or extra normalization.

**Falsifiers.**
- **Row 1094:** a sphere stage is refused under the default budget, or the admitted total differs from the independently summed stage demands plus scratch.
- **Row 1095:** a refusal names the wrong stage or reason, the admitted total changes on a refusal, or an out-of-order stage is admitted.
- **Row 1096:** the aggregate ignores the embeds flag. The difference must be exactly 2 × the disc vertices, in exact numbers only.
- **Row 1097:** any product of the chain differs from the stage-by-stage test composition, including any vertex-coordinate bit, or the admitted total differs from the staged sum.
- **Row 1098:** for a budget exactly short of stage X, the chain is not refused at X, or the refusal is not X's admission, or `completed` is not exactly the stages before X. ~~That last case would mean a check was removed or moved after X's allocation.~~ It detects a check removed or moved after X's recorded completion. [TB-REV-209](../Architecture_M6_CP3_TB_REV_209_Summed_Resource_Admission_Independent_Review_20261201.md) confirms this witness cannot observe allocation itself. Source-order proof and HH2 remain required.
- **Any row 1–1093:** a change is out of scope. STOP.
- Any non-zero exit.

**Not allowed.** A pipeline caller; a dispatch, veto, φ, A3, corner, sliver, B1 or validator change; raising the budget; a tier decision; gate credit before TB-REV-209.
