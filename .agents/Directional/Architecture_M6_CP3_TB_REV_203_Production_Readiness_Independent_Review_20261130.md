# TB-REV-203 — independent production-readiness review (2026-11-30 UTC)

## Situation

TB-EXEC-203 execution is valid: 1082/1082 PASS. **Do not accept the expanded gate:** row 1080 does not reach its required product-overflow guard. Preserve the last independently accepted 1072/1072 gate (TB-REV-202), CP2 491/491, stable 67/17/50, debt1/deferred81. No production, V5, CP3/497, D0 or H4 promotion. This review is runtime-free.

## Background — exact authority

| Package | ID | SHA-256 | Manifest |
|---|---|---|---|
| CB-236 candidate | 15335445782 | `d2aaadd56ae86810abfc069c3c6694e5398c2e40956e105879e5d8e3eec23e4d` | 28/28 |
| TB203 result | 15337362463 | `374a324c971f3277bb207fba82d4650e7e9d0c4a8ab83d2fdeee0031b319a9e3` | 2172/2172 |
| TB202R comparator | 15325175434 | `ff86176432a180e6661c615e0cca7ad5b68a3ce238a51605fa0ba1f8a3784699` | 2152/2152 |

Source/executor `e52f327cff10df2b1d5f58705e6fc556259ab375`; build run 46324069766, eight compile targets, GMP/GMPXX, five empty source-status receipts, `runtimeExecution=false`; 12/12 frozen CB-236 postimages checked. TB203 run 46325938599, job 141544741040, event `477eb00de7386e34005573cb1cbe3a7c9871947d`. Request, gate and deferred ledger identities match. See [execution report](Architecture_M6_CP3_TB203_Production_Readiness_Execution_Report_20261130.md) and [frozen hardening definition](Architecture_M6_CP3_DEFN_P13_A4_Production_Readiness_Hardening_20261129.md).

## Assessment

Independent offline verification: 1082 unique row IDs, case identities and binary/test pairs; 1082 exact raw log hashes, one selected/run/passed test per row, resource receipts bind the binary/filter and exit zero. Membership 1163 = 1082 selected + 81 deferred. Gate `4ee8019f537412e48974e6a1bb127200d847012eddf59f02fe3348f8ab12c455`; first 1072 rows including header hash `bf77e4e0a1229c6811eea69cb63cedab1488ab2c90152c77b52ea48d4ef8cce7` (byte-identical accepted prefix). Deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`. Harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`. Execution boundary excludes configuration, compilation, linking and benchmarks.

Inherited: 583 exact, 485 N1, zero N2, 4 N3-only (164,174,176,179); 3464 projection records per package. N3 preserves full records as a multiset and non-record order. Controls reject deleted, duplicated or changed records. Rows 1016–1019: two exact and two N1; 1042–1072: 31 N1. Receipt groups 1045/1050/1056/1067/1072 match byte-for-byte, respectively 8/8/1/1/1 lines. Receipt SHA-256 in that order: `65661a9f7faf8c9cb297d86238c14cb18fcd1c7096d2046ca872d33f89c1d97e`, `763a367555df98a4a8f629f533590cf728e7c88843cd53212a463ae41d0cf46f`, `de8bb5e213bad055522c2de0174542e4f06b6c3dcd8087783eb2c77b32543c6f`, `7207f6435f5e5d1405ede0d5a06b773eabce8eb734978584e0bee48d7cccd20c`, `f8dfd22825d80198a0fc99f47d104b15702cabd64eef2b6fbca46d801aff9fad`.

| Rows | Independent witness disposition |
|---|---|
| 1073–1075 | HR1/RR2/PP1: independent expected owners come from plan walks; schedule omission on both owners changes the refusal reason (not necessarily refusal versus acceptance); wrong owner and under-consumed side refuse. Pinned witness credit. Exact span binding stays with baseline validator; no chained spans in this sphere. |
| 1076–1077 | Origin audit refuses duplicate plus omission with equal cardinality (across/within classes), baseline passes; production assembly invokes the audit before success. Reversed region orientation refuses with typed reason. Pinned witness credit; no universal assembly proof. |
| 1078 | HR2/RR1: nontrivial source-face row permutation with raw field data moved correspondingly. Exact canonical point multisets, oriented cyclic quad sets, seam point runs, census and origin histogram agree. Pinned permutation only, not proof for every ordering or complete origin-to-class correspondence. |
| 1079 | HR3: exact disc demand agrees with construction size; plain path has zero exact-number slots. Pinned credit. |
| 1080 | **TB203-SS1: insufficient witness** (below). PASS is an actual executed result, not product-overflow evidence. |
| 1081–1082 | Aggregate/stage budget refusal at the measured demand minus one; the default/adequate budget succeeds. Mid-assembly work budget gives the expected typed refusal. These establish pinned logical record/work guards, not all allocations, all dimensions or bytes of exact arithmetic. |

### TB203-SS1 — non-stable test-authority defect, HR3/HH2

`tests/SurfaceCellTracingDisplayTests.cpp:4556–4581` uses four equal side counts `1 << 62` on the Linux 64-bit candidate. In `src/geometry/QuadAssemblyResourceAdmission.cpp:77–89`, checked boundary addition occurs before the equal-side product. Four counts sum to 2^64, so `CountOverflow` returns before `multiply`. The second aggregate witness uses the same overflowing sum; the third tests conversion of a non-representable exact count. Removing the multiplication guard would not alter these outcomes. No claim that the checked production multiply is wrong: lines 18–21 implement the expected check. The frozen HR3 requirement remains unsatisfied and HR4's non-vacuity condition fails on inspection. This is not an accepted-green loss. Keep the exact gate and source immutable during review.

For the 64-bit control, four equal side counts 2^32 sum to 2^34 (representable), but their product is 2^64 (not representable). Without the multiplication guard the unsigned product becomes zero; the subsequent vertex and embedded-coordinate calculations fit. Therefore `CountOverflow` from the direct size-only function discriminates the multiplication check. Derive the operand from `numeric_limits<size_t>::digits` and prove both preconditions for the supported width; avoid a hard-coded invalid shift on narrower platforms. Keep the existing addition and conversion coverage, correct misleading test comments, and do not allocate the huge mesh.

HH2 remains open until the corrected witness passes and is independently accepted. Aggregate admission currently has no pipeline caller; stage entry guards are wired in the isolated producers. The aggregate test invokes admission on already constructed input records; it does not demonstrate a pre-allocation production-wide admission path. Preserve that integration obligation for the first 65D caller, with checked logical limits before dependent allocations. No claim of actual resident-memory or GMP limb byte bounds.

### Timing and geometry

1072 inherited wall sum 1317.52 -> 2134.77 s (+62.03%); CP2 222.69 -> 358.60, rows492–1015 616.38 -> 985.55, rows1016–1041 114.13 -> 190.50, rows1042–1072 364.32 -> 600.12 s. Peak RSS 91268 -> 91276 KiB, both row899. Separate uncontrolled hosted runners; broad prefix slowdown; no frozen timing threshold. Non-stable observation, cause unknown; no product regression attribution or accepted-green loss.

OO3 unchanged V7272/E14540/F7270, χ2, valences 3:14/4:7252/5:6, one component. OO4/RR3 remains open: three intersection issue records, one non-positive source-normal dot product; not necessarily four distinct faces. No geometric validity or Certified/D1 tier claim. Owner question remains after quality census. RR4 gate uniqueness verified. NN3a and NN4a remain accepted on frozen contracts; GG3 latent chained-span refusal and boundary-phase budget control carried. O53/HH1, O50, O52, O51 pinned, D7, B1 held, B2 unmeasured, J6 unexercised, Vase and O41/switch retain their prior disposition. No unrelated repair.

## Recommendation — frozen corrective successor (do not start until review closes)

`M6-CP3-CB-237-P13-RESOURCE-OVERFLOW-WITNESS` — tests-only Code + Build. Change only the row1080 test body/comments in `tests/SurfaceCellTracingDisplayTests.cpp`; retain its identity and existing boundary-addition and count-conversion cases. Add a direct size-only case with representable positive even boundary sum and overflowing equal-side product, with independently computed preconditions. Prove statically that deleting the multiplication guard would make that case fail (subsequent counts must fit on the unguarded path). Correct any nonportable hard-coded shift in that same witness if necessary, preserving both original refusal families. Compile/package only with existing GMP/GMPXX target and workflow contract. STOP if a product change, selector identity change, huge allocation or a different test change is necessary; return to review. No test execution in CB. Subsequent artifact-only TB must rerun the frozen 1082 cases; compare all other 1081 rows with TB203 under frozen N1–N3 and retain all five receipts; row1080 must pass its corrected witness. Any changed other row, failed precondition, vacuous refusal or nonzero exit falsifies acceptance. Independent review before the OO4 diagnostic census and the owner's Certified-vs-D1 question. Then retain 65D option-off/flip, O53/HH1, GG3, Vase, O50, O41 order. Do not change production, A3, validator, dispatch or veto.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | 1072-row `bf77e4e0…cce7`; 1082 `4ee8019f…c455`; byte-identical prefix. |
| Decisive claims independently re-derived | Three archives 4352 checksum entries, all 1082 raw logs/identities, inherited comparisons, receipt groups, membership, time sums, frozen source and postimages. |
| Non-vacuity checked | HR1/2 pinned credit; HR3 row1080 insufficient; SS1 corrective successor. |
| Prior obligations discharged/carried | HR1/RR1/RR2/RR4 pinned evidence; HR3/HH2/SS1 open; RR3/OO4, GG3, O53/HH1, O50/O52, D7, B1/B2/J6 and O41 retained. |
| Stable accounting | 67/17/50, debt1/deferred81; accepted TB202R 1072, CP2 491. |
| New candidates/obligations recorded | SS1 non-stable and timing observation non-stable; tracker updated and verified on the working branch. |
| ORIENTATION currency line | TB-REV-203 2026-11-30. |
| ORIENTATION §3 / §4 / §7 / §8 | Gate unchanged, witness disposition and current priority updated, stale pending claims replaced. |
| CHANGELOG | Review entry committed; links repaired in consolidation. |
| ROADMAP | No checkpoint movement; no roadmap change required. |
| Selector manifest | Execution and withheld acceptance recorded; no selector bytes changed. |
| LESSONS | Existing Witnesses, tests, and independent oracles: negative must reach intended guard; no new lesson needed. |
| Consolidation under CLEAN_UP_POLICY | Folded CB-234 and CB-235 compile records and TB203 execution progress verbatim in [volume D3](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-203-folded-cb234); [exact filename index](M6_Consolidated_Record.md#tb-rev-203-folded-document-index-2026-11-30-utc), hashes, line counts and historical source recorded. Repaired live links. Current candidate, comparator, invalid-attempt evidence, hardening definition and frozen gate inputs retained. |
| Successor frozen | `M6-CP3-CB-237-P13-RESOURCE-OVERFLOW-WITNESS`; conditions above. Authorization to start depends on COMPLETE beacon. |
| Turn boundary held | Runtime-free, no product/test/selector/fixture/build mutation. |
| review_check.py boundary | The previous and continuation snapshot-local checks return exit 1 because Git history is absent. Code/selector checks pass. The GitHub compare operation independently confirms `8b7299b43764a6ba3444e5bc774a2f1b65e99731` is an ancestor of `32ae5a80f9c38c6da21337750d1f664190545f1d`. Exact historical-heading comparisons use the checker pattern on the original and live files: handoff 4/4, orientation 1/1, tracker 0/0. No missing protected heading. The local document drift audit has zero errors and the existing orientation-size warning. The base-relative audit has zero errors and two warnings: the existing size warning and the routine handoff update authorized by the review and handoff policies. Retain protected content rather than truncate it. No policy or protected heading changed. |
| STATUS lifecycle maintained | Entry and resume recorded. Original start `2026-11-30T01:06:28Z`, current resume `2026-11-30T01:29:36Z`. Root STATUS is the final lifecycle authority. No successor work in this review. |
| Pushed to origin, branch in sync | Prior review patch applied by run 46334024879, receipt 15338768181. Exact 8/8 postimages match the fresh working-branch snapshot `c1df81d44ca2af8a401d535e1a7f699d2bafbd29` (run 46335479982, artifact 15339064284, ZIP `47e8950c10fe218d4cf3a5c242608837499ac844c5b1297a94bcb2df7feb73e4`, 6014/6014 checks, runtimeExecution=false). Branch synchronization and final consolidation application must be checked before the final STATUS write. Local snapshot is not an origin checkout; connector commit comparison and application receipts provide the remote checks. |
