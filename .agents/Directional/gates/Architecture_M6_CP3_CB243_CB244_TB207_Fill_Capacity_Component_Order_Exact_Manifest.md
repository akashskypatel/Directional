# CB-243, CB-244 exact manifest and TB-EXEC-207 contract (2026-11-30 UTC)

Authority:
- [DEFN P13 admission capacity and component order](../Architecture_M6_CP3_DEFN_P13_Admission_Capacity_Component_Order_20261130.md) AC1–AC3;
- [TB-REV-206 successor determination](../Architecture_M6_CP3_TB_REV_206_Successor_Determination_20261130.md): WW1 (fill-demand capacity), WW3 (UU3 localized to diagnostic order);
- [TB-REV-206 independent review](../Architecture_M6_CP3_TB_REV_206_Staged_Fill_Resource_Admission_Independent_Review_20261130.md);
- [staged resource admission DEFN](../Architecture_M6_CP3_DEFN_P13_Staged_Resource_Admission_20261130.md) SA1–SA3;
- DESIGN §2.1 items 8 and 9.

CB-243 and CB-244 are Code + Build only, applied in order:
- apply exactly one diff each, CB-243 first, then CB-244 on top of it;
- compile the eight GMP/GMPXX targets with `runtimeExecution=false`;
- STOP on any hash, path, patch or compile mismatch, and do not adapt.

## `M6-CP3-CB-243-P13-STAGED-FILL-CAPACITY` — two-stage fill admission, tests updated and added

Diff [`Architecture_M6_CP3_CB243_P13_Staged_Fill_Capacity_Exact.diff`](../Architecture_M6_CP3_CB243_P13_Staged_Fill_Capacity_Exact.diff): SHA-256 `1b94a4e50252f5d2c5e99576e15671349c60d950c0e38de0fbe781275050df61`, 43,700 B, +438/−180. It applies on HEAD `0b4c9cc32`.

| Path | Preimage git blob | Postimage git blob | Preimage SHA-256 | Postimage SHA-256 |
|---|---|---|---|---|
| `include/directional/geometry/QuadAssemblyResourceAdmission.h` | `73e8519a` | `9e1d12be` | `0037724fb64456cb4e1324c8e3347e86f5b9d2149668ffe3ac420da4334bfd1b` | `f5f63591d14d3268e0e8ea7f6938fe9c4e751c2916831240fba4b394703b956c` |
| `src/geometry/QuadAssemblyResourceAdmission.cpp` | `fc5f4aec` | `1ee69df4` | `d6ca27930618b9aa26f93aaa571a5960126b057ca52e292e80930d201540e68d` | `28886423253b4ad37f112764e9fdb5a5a2eab0d8d7d6b9d9694406af85e05c1a` |
| `tests/SurfaceCellTracingDisplayTests.cpp` | `b2f195b4` | `f8319cbd` | `83e8fade53706cd80767b6c9d8027cf3308f37dd1b37aeabe6806c1f077a12ef` | `2bbab6f4ab42b45f5aaf5920e478630efd2fb50a4b639fdbd5bcee9c9320756c` |

Hashes were computed by applying the diffs in a temporary detached worktree at HEAD `0b4c9cc32`, which was then removed. `git apply --check` passed before each apply, and the pre-image blobs match the values above.

Content (DEFN AC1):
- CB-242's single fill demand is replaced by two stages. The fragment stage is admitted from F and the plan. It adds the per-face maxima of pieces and edge points, and counts only the peak per-face working storage. The triangulation stage is admitted from the built fragments' ring vertices, ears, breakpoints and corners: T0 = ears + b, splits ≤ ⌊3T0/2⌋, and only the peak per-region working storage is counted.
- Coefficient corrections against CB-242: face-piece keys are 6, not 5; per-point rationals are 15, not 20.
- Tests 1087–1089 were changed. The verifier listed every removed assertion and its replacement, and no checked property was lost.
- New test row 1090: `QuadAssemblyResourceAdmission.RefusesTriangulationDemandOverBudgetOverflowingOrMismatched`.
- Slack target: ≤10× per component on the sphere. The split bound (triangles ≤ 4·T0) is the irreducible factor.
- Author's static estimates, to be measured by TB-EXEC-207: fragment stage about 6.3× (vertices), 1× and 3.4×; triangulation about 4.2× (vertices) and 4.6–8.3× (triangles). Binding capacity is about 230k source faces at the sphere's ratios, against 23,977 before.
- No Vase receipt is provided. No test helper drives `vase.off` into the fill snapshots, and Vase is still completion-RED with GG3 open. Its capacity there is unmeasured.

## `M6-CP3-CB-244-P13-SERIAL-PARALLEL-COMPONENT-EQUALITY` — tests only, UU3

Diff [`Architecture_M6_CP3_CB244_P13_Serial_Parallel_Component_Equality_Exact.diff`](../Architecture_M6_CP3_CB244_P13_Serial_Parallel_Component_Equality_Exact.diff): SHA-256 `9b99a900c1d153400c7c370080427d9bd3a35162e78db4e270378f96aa87368a`, 9,752 B, +178/−0. It applies on the CB-243 postimage.

| Path | Preimage git blob | Postimage git blob | Preimage SHA-256 | Postimage SHA-256 |
|---|---|---|---|---|
| `tests/SurfaceCellsPhase10Tests.cpp` | `9523d172` | `3511a7a6` | `0adc2d24ce87a0dd96e58381360ed662e6d28a791bb90c0f5a2e280a1b4789ef` | `28cd2ef315987ec52f894d59b3afaf0367e39b63e97f75d14303c0c53dfdac1a` |

Content (DEFN AC3):
- Static finding: component runs are stored and read by index, not by completion order. The relevant sites are `src/pipeline/RemeshPipeline.cpp:17751`, `:17762`, `:17773`, `:17807–17809` and `:18060–18065`. The counterfactual path's equivalent block is at `:19590–19611`. Execution is truly concurrent: `std::launch::async` with a worker count of 2 (`:17541–17548`, `:17758`, `:19603`).
- The N3 drift is therefore attributed to diagnostics emitted from worker threads. This is an attribution from the static reading, not a measured proof.
- New test row 1091 `SurfaceCellAuthorityContractCutover.SerialAndParallelComponentExecutionProduceIdenticalOutputs` compares, in index order: outcomes, region ids, canonical boundaries, arc and rail counts, completed patches, product fields, cross-field matrices, provenance and lineage scalars. Known omissions: lineage stitch-identity structs, other stage products, and only four failure fields on rejection.
- ~~If row 1091 is GREEN, UU3 closes for product outputs.~~ TB-REV-207 correction: row 1091 accepts the specified comparisons only. Matched rejection is permitted; no receipt proves the produced branch, and stitch identities and other consumed stage products are omitted. UU3 remains open until a nonvacuous complete semantic comparison passes independent review. The original equality obligation is not weakened.

## Gate: `gates/Architecture_M6_CP3_CB243_CB244_TB207_Fill_Capacity_Component_Order_Full_Gate_Case_Manifest.tsv`

- 1091 rows, 1092 lines. Full SHA-256 `6424dae4d073979dee9b455f0a1c59e3e63b1362425d3eef55c32c2f5f89312b`.
- The first 1089 rows (1087–1089 included) are byte-identical to the TB206 TSV `d4c9f764c5b58bff8e01713a7b7a6eaa35c332f84f4c69739b847afe4803ae4d`. Rows 1087–1089 keep their test names, and their bodies changed under CB-243. Their receipts are therefore recorded verbatim, not compared.
- Row 1090: binary `directional_compiled_api_tests`. Row 1091: binary `directional_surface_cell_producer_tests`. Both use identity prefix `defn-admission-capacity-component-order:` followed by the lowercase test name, and expect `PASS`.
- RR4, asserted when the TSV was prepared: row ids, identities and binary/test pairs are each unique (0 duplicates).
- Membership: 1091 gated rows plus the 81-row deferred ledger `Architecture_M6_CP3_RP01_Off_Gate_Deferred_Ledger_v5.tsv` (SHA-256 `fd433f54…64ce`) = **1172**. Neither new test is in the deferred ledger.

## `M6-CP3-TB-EXEC-207` — artifact-only full gate on the CB-243 and CB-244 package

**Inputs:**
- the CB-243 + CB-244 package (HEAD `0b4c9cc32` beneath it);
- harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`;
- the 1091-row TSV above, membership 1172;
- TB-EXEC-206 comparator: result artifact `15409955915` (ZIP `b65cea89624419647ccfe64e7fe92d4e853db7ca82acb7d7d5285bbc894f3443`), from the [TB206 execution report](../Architecture_M6_CP3_TB206_Staged_Fill_Resource_Admission_Execution_Report_20261130.md).

**Criteria:**
- all 1091 rows PASS;
- rows 1–1086 are N1–N3-equal to the TB206 result `15409955915`;
- receipts at rows 1045, 1050, 1056, 1067, 1072, 1083, 1084, 1085 and 1086 are byte-identical to TB206;
- rows 1087–1089 have changed bodies (CB-243), so their receipts are recorded verbatim in the execution report and are not compared;
- rows 1090 and 1091 PASS, with their receipts recorded verbatim;
- N3 is tolerated only in `M3_CP4AB_FRAGMENT_DIAG` stderr diagnostics. Any other N3 difference is a STOP.

**Falsifiers.**
- Row 1087 RED: a stage bound is unsound. Product defect; do not adapt.
- Row 1088 or row 1090 RED: a typed refusal is wrong.
- Row 1089 RED: the default budget does not admit the sphere's stages or their sum. Record it; never raise the budget without a DEFN.
- Row 1091 RED: product output differs between serial and parallel component execution. This is a determinism defect (UU3 confirmed), routed to a fix DEFN before 65D.
- Any change in the nine listed receipts for rows 1–1086: STOP.

**Not allowed.** Running tests in the CB; wiring admission into product code; any other product change; raising the budget; a tier decision; φ weight or solver changes; dispatch or veto changes; A3 counts or breakpoints; corner ownership; sliver deletion; B1 or fallback repair; validator weakening; CP3/497/D0/H4/V5 promotion; gate credit before TB-REV-207.

**Verification:** the diff hashes, pre-image blobs and post-image blobs were checked by applying both diffs in order in a scratch worktree at HEAD `0b4c9cc32`, and the TSV checks above were run. The independent Haiku pass (hashes, apply and reverse-apply, `-fsyntax-only` with 0 errors and unchanged warnings; not compile evidence) and the bound claims (freed-before-next, splits, per-face maxima) are reported as PASS by the closeout brief and were not re-run in this turn. Compile and TB-EXEC-207 are pending.
