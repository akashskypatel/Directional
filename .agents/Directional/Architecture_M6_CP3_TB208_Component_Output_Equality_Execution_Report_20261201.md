# TB-EXEC-208 — component output equality (2026-12-01 UTC)

## Situation

Execution finished: 1093/1093 test rows PASS, but the strict CE4 inherited raw-output equality gate FAILS at rows 645, 669, 686 and 1006. Route this candidate to `M6-CP3-TB-REV-208` for independent disposition. UU3 remains open. Do not promote the candidate, claim gate credit or change the frozen comparison. Last accepted gate remains TB-REV-207 (1091/1091); CP2 491/491; stable events/categories/recurrences 67/17/50; produced-witness debt 1; deferred 81. New candidate output-order differences await independent classification; no stable accounting change is claimed.

## Background

Authority: [CE1–CE4 definition](Architecture_M6_CP3_DEFN_P13_Component_Output_Equality_20261201.md), [exact manifest](gates/Architecture_M6_CP3_CB245_CB246_CB247_TB208_Component_Output_Equality_Exact_Manifest.md), [CB-247 build](Architecture_M6_CP3_CB247_P13_Fill_Slack_Assertions_Code_Build_Record_20261201.md), [TB207 execution](Architecture_M6_CP3_TB207_Fill_Capacity_Component_Order_Execution_Report_20261201.md).

| Item | Exact authority |
|---|---|
| Candidate | 15460192167; source `4a7fb228f9dad35fb8664744a540c802a561a9c0`; ZIP `1d5eb089dc8311c9f53e03a0027997451e9a54fbd24751b8c383c67dd7254234`; root manifest `8df838ebfbbc32a7bb5dd493f71c07dcce57f7c431096e1600a730c56f59f1b2`; source archive `ad751759d62036f2f17093913e2cfa0fb7f67c570c7c7680484cf44e8cbc3d82`; 28/28 checks. |
| Source snapshot / executor | `c5cffa3857648975bedd6d76746af925cab593a0`; run 46595289482, job 142462912988, artifact 15461396612, ZIP `6ec1c47ea859a6c09b76d3d5c31ad57203e0ebfcd7421d69456e7aa12af5d24e`, 6063/6063 checks. |
| Harness | `.agents/Directional/tools/m6_cp3_targeted_artifact_harness.sh`; SHA-256 `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`. |
| Gate | 1093 rows; TSV `c7a93fe19739dacf0b5cc84bbfc4aab2848458fc1e00f2c844f7e3da5a085470`; inherited 1091 rows byte-identical to TB207. Deferred ledger 81 rows `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`; membership 1174. |
| Comparator | TB207 result 15443438599, run 46551817415; ZIP `1362ef7648d7ea2b41f3979fb6bfc7214f2e40b4d1d351a612707b66e41132c0`; manifest `2beebcfbdda22153a37d317c985108397482caa1b1be6e3628c0206360b6854e`; 2190/2190 checks. |
| Dispatch | Event `434825869a746164be1bf9dfcd23e2b7eeb04fa9`; request/mailbox `m6-cp3-tb208-exec`; SHA-256 `75fc035a8570b13b57092e9750a222660d2b118bc05c8475a2278cf6d95544f9`. |
| Runtime | [run 46595867886](https://github.com/akashskypatel/Directional/actions/runs/46595867886), attempt 1, job 142464954743, wrapper 07:08:31Z–07:40:37Z. Both schema validators, parser, runtime and mailbox succeeded. Compile, drive_apply and noop skipped. Mailbox event and semantic source match. |
| Result | 15462494323; ZIP `ac814d5e1b29acccf71afb298bc2610614aa518275f2b649a0781d60a215ce5c`; root manifest `ccc6582ff08b6f61332cbc3a990be336d8b7f077d3407a41957f7926d0ff87f4`; 2194/2194 checks. |
| Logs | Harness 15462449353 ZIP `0dc1d848bf250a7e54f087feced162cacb933231e7f879bfe1cc54ce206ae58e`; wrapper 15462743880 ZIP `821402897e366cf42e41400466439e6d3176cbba5df2096fb44229ab4283b483`. |

## Assessment

Package compile-only record `runtimeExecution=false`, exact GMP/GMPXX links, five empty source-status files. Wrapper records exact executor, semantic source, harness SHA, runtimeExecution=true and harness_exit=0. Outer result and both log ZIP digests match server inventory. All result files match the self-excluding manifest with exact coverage. All 1093 ledger entries match ordered harness CASE records and frozen row/identity/test/binary; each raw log SHA and exact single-test selection, PASS, exit 0, no skips and resource command/exit checked. All boundary counters other than planned/executed/passed/membership are zero, postflight=true, compile/configure/relink/benchmark=false. Membership exactly 1093 gated and 81 deferred unique pairs. No local project execution, rebuild, product/test/fixture/selector/harness/workflow change.

### CE4 — strict inherited output equality: FAIL

All 1091 non-log-hash ledger records match. Removed **3782 complete** `M3_CP4AB_FRAGMENT_DIAG record=region_support_projection` records from TB207 only, with the complete field sequence checked. Candidate contains **zero** `M3_CP4AB_FRAGMENT_DIAG` tokens in all 1093 raw logs. N1 is elapsed-time normalization of GoogleTest lines, N2 is CRLF/LF normalization. No N3 relaxation is permitted. After removal: 586 exact, 501 N1, zero N2-only, four unequal. Do not accept an extra normalization.

| Row | Test | Normalized bytes per side | Observed difference |
|---|---|---:|---|
| 645 | `GlobalTopologyPlan.Cp4c2IndependentNetworkOnlyCellularityOracleIsObservable` | 52293 | A prescribed-sphere `m3Cp4c2Y1` record is split around `FieldTransportAtlas.partition` output; the baseline contains the complete record after that partition block. |
| 669 | `M4CPScaleS1.ExactTraceParameterScaleCensusIsDeterministicAndDecisionNeutral` | 140761 | Three `m4CpScaleS1` witness records (two-ring, torus, mechanical feature) move to the end of the diagnostic block. |
| 686 | `ResolvedBranchCorrection.ActualEmbeddedGraphCellularityOracleIsPublishedNonGating` | 72626 | The `m3Cp4c2ActualGraphOracle` torus record is split at different positions around partition output. |
| 1006 | `TraceTerminationCorrection.SlideEntryActivationReachByReaderRecipe` | 305465 | Nine `SlideEntryActivationReach` records move to the final diagnostic block. |

Each unequal pair has equal total length and an equal byte inventory after permitted normalization. This is consistent with mixed standard output and standard error interleaving, not proof of identical records, product values or determinism. The candidate does not satisfy the required raw equality. The differences are not the formerly permitted fragment-record N3 cases. Classify and decide the correction in TB-REV-208. No replay or repair in this execution turn.

| Row | TB207 raw SHA-256 | TB208 raw SHA-256 |
|---|---|---|
| 645 | `f05f147502b97efd6c6cb851f0e37fe7ccc73a6007d2d3f9d28630ef04c21417` | `cc1e4a2adada80d8b63d343a465f7178567d0411528d904af5e6e9b795574764` |
| 669 | `82550539383c4e94b4c2bafb63b2279f3c64c3723dd7ebf4b3a4855232ee77d9` | `548fea8b9429dc30ba09a9d037bfbcdf17de56d9c1ae4f81017be6ccfe1e97ea` |
| 686 | `b401cfae909f3eaeb31a07911780777074e5779f1eb5bde705c076f2b7c98be8` | `4658def2dbc947df34caa9d2820801fd314fe4e0d8f25217df63da89edbcc6cd` |
| 1006 | `5c389b4d02be49f3b8e650140955f50de73e21dd1fb219ac3054fdc73b4220a3` | `e3911aa5e98a701671e35405adbbf58b30c056f1c43d4f638775aa8175e88748` |

The immutable raw logs remain in the two result artifacts. Test source locations for review: `tests/FieldAlignedCurveNetworkTests.cpp` (actual graph oracle around 15335/15349; scale census around 17035/17138; slide-entry receipt around 24111). The independent review must examine the raw split records and distinguish merged-stream ordering from a product-data change; equal byte inventory alone is insufficient.

### Required receipts — all byte-identical

| Row | Lines | SHA-256 (no terminal LF) | Comparison |
|---|---:|---|---|
| 1045 | 8 | `65661a9f7faf8c9cb297d86238c14cb18fcd1c7096d2046ca872d33f89c1d97e` | Equal |
| 1050 | 8 | `763a367555df98a4a8f629f533590cf728e7c88843cd53212a463ae41d0cf46f` | Equal |
| 1056 | 1 | `de8bb5e213bad055522c2de0174542e4f06b6c3dcd8087783eb2c77b32543c6f` | Equal |
| 1067 | 1 | `7207f6435f5e5d1405ede0d5a06b773eabce8eb734978584e0bee48d7cccd20c` | Equal |
| 1072 | 1 | `f8dfd22825d80198a0fc99f47d104b15702cabd64eef2b6fbca46d801aff9fad` | Equal |
| 1083 | 10 | `9e2da4783993b1fae06c643289f4a5a48c18049be06093897851f1b104572845` | Equal |
| 1084 | 2 | `511d151913a9aa14563738aaf6321c8f9a06c5e1a5657e14bc7dc86dab07c592` | Equal |
| 1085 | 20 | `db1cc427c6e4d84c43c04103bf8954e2f64447fc5bac18ac196554765e72c5e3` | Equal |
| 1086 | 3 | `513c6c1a24e1c4b346718b4dce993cdd4d26f962a12fc4be7ed361c0fd56efcf` | Equal |
| 1087 | 10 | `469f9823772c0c8733d5fdcfb2de6297a357de28e9adf9503262dd8a024b288a` | Equal |

### CE1–CE3 pinned execution witnesses

Row 1092 PASS (no default fragment diagnostics); no prohibited fragment token in any candidate log. Row 1093 PASS (both serial/parallel produced runs and the frozen equality/negative witnesses); coverage limits in CE2 remain. Row 1087 PASS, six upper-bound assertions executed on the pinned sphere; all ten receipt lines equal TB207. Fragment ratios 6.30793, 1, 4.48147; triangulation ratios 3.62183, 6.63024, 4.57586. These are logical count bounds for this fixture, not a general memory bound or product admission proof.

Row 1092: `SurfaceCellAuthorityContractCutover.ComponentPlanBuildWritesNoFragmentDiagnosticsByDefault`; raw SHA-256 `8b1122b92e4c088ba86096ca260b7f0218aa8ec0cb566dc85d1f3363dfe7f994`.

```text
Running main() from ../../Directional/Directional/external/googletest/googletest/src/gtest_main.cc
Note: Google Test filter = SurfaceCellAuthorityContractCutover.ComponentPlanBuildWritesNoFragmentDiagnosticsByDefault
[==========] Running 1 test from 1 test suite.
[----------] Global test environment set-up.
[----------] 1 test from SurfaceCellAuthorityContractCutover
[ RUN      ] SurfaceCellAuthorityContractCutover.ComponentPlanBuildWritesNoFragmentDiagnosticsByDefault
[       OK ] SurfaceCellAuthorityContractCutover.ComponentPlanBuildWritesNoFragmentDiagnosticsByDefault (2879 ms)
[----------] 1 test from SurfaceCellAuthorityContractCutover (2879 ms total)

[----------] Global test environment tear-down
[==========] 1 test from 1 test suite ran. (2879 ms total)
[  PASSED  ] 1 test.
```

Row 1093: `SurfaceCellAuthorityContractCutover.ProducedFeaturePairIsIdenticalUnderSerialAndParallelComponentExecution`; raw SHA-256 `1e825ec373f0369e589bf970bc01565e84203c10d850db707909cbd22eea5f49`.

```text
Running main() from ../../Directional/Directional/external/googletest/googletest/src/gtest_main.cc
Note: Google Test filter = SurfaceCellAuthorityContractCutover.ProducedFeaturePairIsIdenticalUnderSerialAndParallelComponentExecution
[==========] Running 1 test from 1 test suite.
[----------] Global test environment set-up.
[----------] 1 test from SurfaceCellAuthorityContractCutover
[ RUN      ] SurfaceCellAuthorityContractCutover.ProducedFeaturePairIsIdenticalUnderSerialAndParallelComponentExecution
[       OK ] SurfaceCellAuthorityContractCutover.ProducedFeaturePairIsIdenticalUnderSerialAndParallelComponentExecution (4554 ms)
[----------] 1 test from SurfaceCellAuthorityContractCutover (4554 ms total)

[----------] Global test environment tear-down
[==========] 1 test from 1 test suite ran. (4554 ms total)
[  PASSED  ] 1 test.
```

### Resource observations (not a benchmark)

Inherited case-wall sum 1901.49 s versus TB207 2840.15 s (−33.05%); maximum resident set 91124 KiB versus 91244 KiB. All candidate case-wall sum 1908.92 s. Different uncontrolled runners and changed diagnostics; cause not established, no performance gate credit or claimed speedup.

## Recommendation

`M6-CP3-TB-REV-208` is the exact next action after the execution turn closes. Independently verify the result, frozen normalization and four mismatches; adjudicate UU3 without weakening CE4, distinguish log serialization from any data nondeterminism, verify CE1/CE2/CE3 non-vacuity and coverage, and determine any bounded corrective successor. Retain TB-REV-207 as accepted authority. Owner Certified-vs-D1 remains pending; no tier decision, production, CP3/497/D0/H4/V5 promotion, budget change, admission wiring or subsequent implementation. The execution agent did not start review.
