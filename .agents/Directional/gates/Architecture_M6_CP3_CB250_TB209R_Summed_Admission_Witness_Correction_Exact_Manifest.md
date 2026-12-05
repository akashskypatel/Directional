# CB-250 exact manifest and TB-EXEC-209R contract (DRAFT, 2026-12-01 UTC)

Authority:
- [TB-REV-209 adversarial review](../Architecture_M6_CP3_TB_REV_209_Adversarial_Review_20261201.md) ZZ1–ZZ6 and its Realignment;
- [TB-REV-209 independent review](../Architecture_M6_CP3_TB_REV_209_Summed_Resource_Admission_Independent_Review_20261201.md);
- [TB209 execution report](../Architecture_M6_CP3_TB209_Summed_Resource_Admission_Execution_Report_20261201.md);
- [DEFN summed admission witness correction](../Architecture_M6_CP3_DEFN_P13_Summed_Admission_Witness_Correction_20261201.md).

CB-250 is Code + Build only and test-only:
- apply exactly one diff;
- compile the eight GMP/GMPXX targets with `runtimeExecution=false`;
- STOP on any hash, path, patch or compile mismatch, and do not adapt.

Base: HEAD `3a3275b90`, which holds the CB-248 and CB-249 postimages.

**The TB209 STOP is preserved.** TB209 receives no gate credit, retrospectively or otherwise. Its result artifact serves only as the byte reference below.

## `M6-CP3-CB-250-P13-SUMMED-ADMISSION-WITNESS-CORRECTION`

Diff `Architecture_M6_CP3_CB250_P13_Summed_Admission_Witness_Correction_Exact.diff`: SHA-256 `ee11f95e3af5c94d95b32ae40661c9ca67f2cac46435cd7e9f66ca66f77ff750`, 5,950 B, +30/−9. The only lines it removes are comment lines.

| Path | Pre blob | Post blob | Pre SHA-256 | Post SHA-256 |
|---|---|---|---|---|
| `tests/SurfaceCellTracingDisplayTests.cpp` | `0516e2ac` | `bcbf4c32` | `ef6cb59d413dac6ed930235bbfd259e2fca96819a4b4e4c706c0bb7dd596da9b` | `ac8242558a09e85315d95919794f0c63c22d7360986e986f3593d4202741ff88` |

**Content**
- **Row 1095** `QuadAssemblyResourceAdmission.StagedAdmissionRefusalNamesItsStage`.
  - It covers all four refusal paths: fragments budget; triangulation budget, followed by an out-of-order aggregate; aggregate budget; and a fresh out-of-order triangulation.
  - On each path it asserts the full `admitted()` value and `admitted_stages()` immediately before and immediately after the refusing call.
  - The expected values are the test's own stage demands or the empty total. None is read back from `admitted()`.
- **Row 1098** `RegionQuadMeshChain.RefusesEachStageBeforeItRunsWhenTheBudgetIsShort`.
  - Only its comment changes. The comment now claims removal detection and the typed stage refusal.
  - It states that ordering before allocation is established by static review (`RegionQuadMeshChain.cpp:84/88, 97/101, 116/120`), not by this test.
  - The assertions and the test name are unchanged.
- **Row 1097** `RegionQuadMeshChain.SphereChainEqualsTheStageByStageComposition`. No change.
  - It is a **composition-equality** witness only: the chain composes the same product stages as the test helpers, bit for bit.
  - It makes no claim about correctness, production or the pipeline.
- No product, selector, harness or TSV change. Nothing new is printed.

**Check.** In a scratch worktree at `3a3275b90`, the diff passes `git apply --check` and reverse-applies back to `0516e2ac`. `-fsyntax-only` on the test TU (earlier flags) reports 0 errors and 24 warnings both before and after, with an identical location-stripped warning set. This is not compile evidence.

## Gate: unchanged TSV

- `gates/Architecture_M6_CP3_CB248_CB249_TB209_Summed_Resource_Admission_Full_Gate_Case_Manifest.tsv`, SHA-256 `2753917885991b52b89c7fe5b8530a3598e4c882019546424aa5be743e477d7c`.
- 1098 rows with the same identities. Membership is 1179 (81 deferred, ledger `fd433f54…64ce`). RR4 is as asserted for TB209.

## `M6-CP3-TB-EXEC-209R`

**Inputs:**
- the CB-250 package (CB-248 and CB-249 beneath it);
- the harness;
- the TSV and ledger above;
- **reference:** TB209 result artifact `15501335286` (ZIP `314e9816c119ac7ba24dfc3e110818a2fb0d19ed0ccb31e6b274f793183aabb6`, manifest `9813e5ec…256a`).

**Pass rule:**
- All 1098 rows PASS.
- Every row's raw log equals the TB209 reference raw log for the same row under N1/N2 only. N1 removes only GoogleTest elapsed-time suffixes; N2 maps CRLF to LF. Zero tolerance.
- No N3, no reorder, no stripping, and no line-count or strip-rule contract. The added assertions print nothing, so rows 1095 and 1098 must also be equal.
- If a strip-rule receipt is reported, it is informational and must state its exact rule.

**Falsifiers.**
- **Row 1095:**
  - FAIL means the staged admission changes its admitted total or stage count on a refusal or an out-of-order call, or names the wrong stage or reason. That is a product finding; do not adapt.
  - Any raw-log difference beyond N1/N2 means the correction printed output or behaved differently. STOP.
- **Row 1098:**
  - FAIL means a check was removed, or a refusal is untyped or names the wrong stage.
  - A PASS does not establish ordering before allocation. That stays a static-review property.
  - Any raw-log difference beyond N1/N2: STOP.
- **Row 1097:** a FAIL is a composition-equality difference only.
- **Any other row:** a raw-log difference beyond N1/N2 means a change outside CB-250's scope. STOP.
- Any non-zero exit.

**Not allowed.** A product change; a test rename or TSV identity change; a selector or harness change; output changes; retrospective credit for TB209; gate credit before TB-REV-209R.
