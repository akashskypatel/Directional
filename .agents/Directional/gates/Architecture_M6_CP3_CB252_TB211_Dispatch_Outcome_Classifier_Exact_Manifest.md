# CB-252 exact manifest and TB-EXEC-211 contract (DRAFT, 2026-12-01 UTC)

Authority:
- [blocker resolution](../Architecture_M6_CP3_DEFN_P13_Dispatch_Option_Off_Caller_Blocker_Resolution_20261201.md) DR1–DR6;
- [stop record](../Architecture_M6_CP3_DEFN_P13_Dispatch_Option_Off_Caller_Stop_20261201.md) (outcome table);
- [definition](../Architecture_M6_CP3_DEFN_P13_Dispatch_Option_Off_Caller_20261201.md);
- TB-REV-210 AC2;
- DESIGN §6.5 (`:364–370`) and `:847`.

CB-252 is Code + Build only:
- apply exactly one diff;
- compile the eight GMP/GMPXX targets with `runtimeExecution=false`;
- STOP on any hash, path, patch or compile mismatch, and do not adapt.

Base: HEAD `8ee0d7797`.

## `M6-CP3-CB-252-P13-DISPATCH-OPTION-OUTCOME-TYPE`

Diff `Architecture_M6_CP3_CB252_P13_Dispatch_Outcome_Classifier_Exact.diff`: SHA-256 `3a82dedd972e197680ef00a9e0998a81bbe67258e24dada0c11a13f67cff5c0a`, 17,971 B, +308/−2.

| Path | Pre blob | Post blob | Post SHA-256 |
|---|---|---|---|
| `include/directional/geometry/RegionQuadMeshChain.h` | `cc528e00` | `ffb43a65` | `eae7d986ac72766988f166aa3c9d593d1fcbf0465b24a29d990a297aa9dad80b` |
| `src/geometry/RegionQuadMeshChain.cpp` | `c5247958` | `d88fd151` | `a28892a973e419f90a0bd45332103c89ed66e2fbe1901eae53c833e56a341510` |
| `src/geometry/QuadAssemblyResourceAdmission.cpp` | `edd5f5d0` | `37fd2d12` | `60414358678b5273ee860cedf14a2fd6fdf94526ea8dc768a94b9009d61177ce` |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `9eaeed46` | `77b34fe5` | `54016b142574bba4dcaffc7a26fb537ea6f3b0c2f7200a8fb956bdbea188959b` |

**Content.**
- **Pure classifier:** `classify_region_quad_chain_failure` maps a chain failure to `RegionQuadChainOutcome{kind, stage, reason, region, admission}`, where `kind` is `NotApplicable` or `Rejected`.
  - NotApplicable exactly for the DR4 domain declines.
  - Rejected for every other reason, for any admission refusal, and for any unlisted or missing reason.
- **Comment-only hunk** (`QuadAssemblyResourceAdmission.cpp`, `seam_mesh_resources`): the "5 rationals" claim is replaced by the lifetime argument. No arithmetic change.
- No caller, option field or pipeline change. All existing tests are byte-unchanged.

**Check.** In a scratch worktree at `8ee0d7797`, the diff passes `git apply --check`, applies, and reverse-applies to a clean tree. `-fsyntax-only` reports 0 errors, with warnings identical before and after: 19 / 19 / 24 for the chain .cpp, the admission .cpp and the test TU. This is not compile evidence.

## Gate: `gates/Architecture_M6_CP3_CB252_TB211_Dispatch_Outcome_Classifier_Full_Gate_Case_Manifest.tsv`

- 1105 rows, 1106 lines. SHA-256 `3a823d6e3369dbe900ac6996f91848788eca27a9610d5be020fd1ba70e8b0344`.
- The first 1103 lines are byte-identical to `09a116ae7701d84432c7a120380eb50adf8087b01851a841659b47b1d956ff76`.
- New rows (binary `directional_compiled_api_tests`, identity prefix `defn-dispatch-option-off-caller:`, GUARD, PASS):
  - 1103 `RegionQuadMeshChain.ClassifiesEveryStageReasonAsTheDeclaredOutcome`;
  - 1104 `RegionQuadMeshChain.ClassifiesEveryAdmissionRefusalAsRejectedWithItsStage`;
  - 1105 `RegionQuadMeshChain.ClassifiesTheSphereSeamsAndMeshRefusalAsRejected`.
- RR4 is asserted: row ids are unique and equal their line positions, and identities and (binary, filter) pairs are unique. No new pair is in the deferred ledger (`fd433f54…`, 81).
- Membership: 1105 + 81 = **1186**.

## `M6-CP3-TB-EXEC-211`

**Pass rule:**
- All 1105 rows PASS.
- Rows 1–1102 each equal the TB210 result `15541791880` raw log (ZIP `f1f89fff…146a`) under N1 (GoogleTest elapsed time) and N2 (CRLF) only. Zero tolerance; no N3, strip or count contract.

**Expected output of the new rows** (none of the three tests writes to any stream):
- **Rows 1103 and 1104** call only the stages' failure-name functions, `NetworkRegionId::from_index` and the classifier. They never touch `prescribed_sphere_run()`, so they print **no** fixture block.
  - Each must equal TB210 row 1101's raw log (`RegionQuadMeshChain.RefusesSeamsAndMeshWhenTheBudgetCoversOnlyTheEarlierStages`, same suite) under N1/N2, with the test name replaced and the shared 334-line fixture block removed.
- **Row 1105** builds the sphere once through `prescribed_sphere_run()`. It must equal TB210 row 1101's raw log under N1/N2, with the test name replaced; the 334-line block appears once, in the same position.

**Falsifiers.**
- **1103:**
  - a stage gains or loses a reason name without the frozen list changing;
  - a domain decline is dropped from or added to the classifier;
  - an unlisted name, a decline name at the wrong stage, or a missing reason becomes NotApplicable;
  - the stage, reason or region is lost.
- **1104:**
  - an admission refusal is classified by its text;
  - it loses its admission stage or failure;
  - the admission enums gain an unlisted value.
- **1105:** the real sphere refusal is not Rejected, or its stage is not Seams, or its admission is not `SeamsAndMesh` with `BudgetExceeded`.
- **Inherited rows:** any difference beyond N1/N2.
- **New rows:** any output beyond the derived logs.

**STOP conditions.**
- A hash or compile mismatch.
- An inherited-row difference.
- A new-row output difference.
- An emitted reason outside the DR4 table.
- Any need to edit an existing test.

**Not allowed.** A caller or option field; pipeline, dispatch, veto, φ or budget changes; a tier decision; weakening tests.
