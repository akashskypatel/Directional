# CB-242 exact manifest and TB-EXEC-206 contract (2026-11-30 UTC)

Authority:
- [DEFN P13 staged resource admission](../Architecture_M6_CP3_DEFN_P13_Staged_Resource_Admission_20261130.md) SA1–SA3;
- [TB-REV-205 successor determination](../Architecture_M6_CP3_TB_REV_205_Successor_Determination_20261130.md): the successor, and UU1/HH2 carried to 65D;
- [TB-REV-205 independent review](../Architecture_M6_CP3_TB_REV_205_Sphere_Quality_Diagnosis_Independent_Review_20261130.md) (accepted TB205 1086/1086 for the frozen test gate only);
- [TB-REV-203R adversarial review](../Architecture_M6_CP3_TB_REV_203R_Adversarial_Review_20261130.md) UU1;
- DESIGN §2.1 item 9.

CB-242 is Code + Build only:
- apply exactly one diff;
- compile the eight GMP/GMPXX targets with `runtimeExecution=false`;
- the diff adds an unwired admission function and three appended tests. It adds no product caller;
- STOP on any hash, path, patch or compile mismatch, and do not adapt.

## `M6-CP3-CB-242-P13-STAGED-FILL-RESOURCE-ADMISSION` — fill-stage admission function and witnesses, unwired

Diff [`Architecture_M6_CP3_CB242_P13_Staged_Fill_Resource_Admission_Exact.diff`](../Architecture_M6_CP3_CB242_P13_Staged_Fill_Resource_Admission_Exact.diff): SHA-256 `ef42b36e85cea38b1307767f2d2f321c6579dee8f04ab942ad0a91b7b61230d1`, 18,537 B, +293/−1. It applies on HEAD `4a3363569`.

| Path | Preimage git blob | Postimage git blob | Preimage SHA-256 | Postimage SHA-256 |
|---|---|---|---|---|
| `include/directional/geometry/QuadAssemblyResourceAdmission.h` | `ee15fa9e` | `73e8519a` | `4af76fbdabbf02d7e615cd573f6e1d6620d788c30c95e955a89330f7196286de` | `0037724fb64456cb4e1324c8e3347e86f5b9d2149668ffe3ac420da4334bfd1b` |
| `src/geometry/QuadAssemblyResourceAdmission.cpp` | `cafbab0d` | `fc5f4aec` | `bbaa8d1ac91a7aae5d448ce723cec8cdcff85a0735fb610b976e4eebce708c55` | `d6ca27930618b9aa26f93aaa571a5960126b057ca52e292e80930d201540e68d` |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `4bb68ed7` | `b2f195b4` | `4e4d06d2bc9cdec8b9c35b9166a614cbf18f433cfb0ea16c42fa697916fc9cfd` | `83e8fade53706cd80767b6c9d8027cf3308f37dd1b37aeabe6806c1f077a12ef` |

Hashes were computed by applying the diff in a temporary detached worktree at HEAD `4a3363569`, which was then removed. `git apply --check` passed before the apply. The pre-image blobs match the values above.

Content (DEFN SA1):
- `RegionFillShape`, `region_fill_shape`, `region_fill_resources` and `admit_region_fill` are added. They take only pre-stage inputs: source faces, plan arcs and regions, the baseline, schedules and corner sides;
- they use the existing checked arithmetic and the existing failure types;
- the bound is E ≤ 5P+3F, D = 2E, L ≤ 3F+6P, rings ≤ D, R = D+B, ears ≤ R, splits ≤ 2T. Splits are at most 3T/2, because each split removes a dividing edge and creates none.

## Gate: `gates/Architecture_M6_CP3_CB242_TB206_Staged_Fill_Resource_Admission_Full_Gate_Case_Manifest.tsv`

- 1089 rows. Full SHA-256 `d4c9f764c5b58bff8e01713a7b7a6eaa35c332f84f4c69739b847afe4803ae4d`.
- The first 1087 lines are byte-identical to the TB205 TSV `eecd8a5761de358bddb6f99fa391b3f31e2cdf160ab46c4a125b3c63661be073`.
- Rows 1087–1089 are GUARD rows on binary `directional_compiled_api_tests`, identity prefix `defn-staged-resource-admission:` followed by the lowercase test name, expect `PASS`.
- RR4, asserted when the TSV was prepared: row ids, identities and binary/test pairs are each unique (0 duplicates).
- Membership: 1089 gated rows plus the 81-row deferred ledger `Architecture_M6_CP3_RP01_Off_Gate_Deferred_Ledger_v5.tsv` (SHA-256 `fd433f54…64ce`) = **1170**. None of the three new tests is in the deferred ledger.

| Row | Test | Falsifies, if RED |
|---|---|---|
| 1087 | `QuadAssemblyResourceAdmission.FillDemandBoundsTheBuiltSphereFill` | The fill bound is unsound for an output size. Product defect; do not adapt. |
| 1088 | `QuadAssemblyResourceAdmission.RefusesFillDemandOverBudgetOverflowingOrMismatched` | A typed refusal is wrong. |
| 1089 | `QuadAssemblyResourceAdmission.SphereFillAndAggregateAdmitUnderTheDefaultBudget` | The default budget is too small for the sphere. Record it; do not raise the budget without a DEFN. |

## `M6-CP3-TB-EXEC-206` — artifact-only full gate on the CB-242 package

**Inputs:**
- the CB-242 package (HEAD `4a3363569` beneath it);
- harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`;
- the 1089-row TSV above, membership 1170;
- TB-EXEC-205 comparator: result artifact `15386196133` (ZIP `8965f5857712938700203e73cedaf565fcacafad119d1644335f39e245c479fb`), from the [TB205 execution report](../Architecture_M6_CP3_TB205_Sphere_Quality_Diagnosis_Execution_Report_20261130.md).

**Criteria:**
- all 1089 rows PASS;
- rows 1–1086 are N1–N3-equal to the TB205 result `15386196133`;
- receipts at rows 1045, 1050, 1056, 1067, 1072, 1083, 1084, 1085 and 1086 are byte-identical to TB205;
- the receipts of rows 1087–1089 are recorded verbatim in the execution report.

**Falsifiers.**
- Row 1087 RED: the fill bound is unsound for an output size. Product defect; do not adapt.
- Row 1088 RED: a typed refusal is wrong.
- Row 1089 RED: the default budget is too small for the sphere. Record it; do not raise the budget without a DEFN.
- Any change in rows 1–1086 or in the nine listed receipts: STOP.

**Not allowed.** Running tests in the CB; wiring the admission into product code; any other product code change; raising the budget; a tier decision; φ weight changes; dispatch or veto changes; A3 counts or breakpoints; corner ownership; sliver deletion; B1 or fallback repair; validator weakening; CP3/497/D0/H4/V5 promotion; gate credit before TB-REV-206.

**Verification:** diff applied in a scratch worktree; pre- and postimage blob ids match this manifest; the TSV checks above. Compile and TB-EXEC-206 are pending.
