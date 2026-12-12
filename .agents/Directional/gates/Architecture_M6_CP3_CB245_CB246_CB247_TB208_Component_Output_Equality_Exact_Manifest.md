# CB-245, CB-246, CB-247 exact manifest and TB-EXEC-208 contract (2026-12-01 UTC)

Authority:
- [DEFN P13 component output equality](../Architecture_M6_CP3_DEFN_P13_Component_Output_Equality_20261201.md) CE1–CE4;
- [TB-REV-207 adversarial review](../Architecture_M6_CP3_TB_REV_207_Adversarial_Review_20261201.md) XX1–XX3;
- [TB-REV-207 independent review](../Architecture_M6_CP3_TB_REV_207_Fill_Capacity_Component_Order_Independent_Review_20261201.md) (UU3/WW3);
- DESIGN §2.1 items 8 and 10.

Each CB is Code + Build only, applied in order (CB-245, then CB-246, then CB-247):
- apply exactly one diff each;
- compile the eight GMP/GMPXX targets with `runtimeExecution=false`;
- STOP on any hash, path, patch or compile mismatch, and do not adapt.

Base: HEAD `ad8f77f18` (equal to origin).

## `M6-CP3-CB-245-P13-FRAGMENT-DIAGNOSTICS-GATE` — gate the stderr emission, one test

Diff [`Architecture_M6_CP3_CB245_P13_Fragment_Diagnostics_Gate_Exact.diff`](../Architecture_M6_CP3_CB245_P13_Fragment_Diagnostics_Gate_Exact.diff): SHA-256 `d7d6e7ffe1e3b4f71036d3c63c90b87998589247a6025d87c6f99cedcda7aa97`, 4,831 B, +87/−1. It changes one argument at `src/geometry/GlobalTopologyPlan.cpp:2589` from `true` to `diagnostics != nullptr`, and adds one test.

| Path | Preimage git blob | Postimage git blob | Preimage SHA-256 | Postimage SHA-256 |
|---|---|---|---|---|
| `src/geometry/GlobalTopologyPlan.cpp` | `aa99cabe` | `65cc7c25` | `37b7cd52d1a22b602aff856716f25e8185732ac0cc3d37268dba8ca58564446c` | `43514d3ad72a982b4be15a7a54265778485c1b7091ca34ce525bb17494780f13` |
| `tests/SurfaceCellsPhase10Tests.cpp` | `3511a7a6` | `4c872ad1` | `28cd2ef315987ec52f894d59b3afaf0367e39b63e97f75d14303c0c53dfdac1a` | `8f04fb5f115847e41bd57f2b6f30a2ec45e8a8bdf59bbe27e3e5b7141290a155` |

Content (CE1): the stderr write of `region_support_projection` becomes conditional on the existing fragment-diagnostics switch. Only the stderr text changes. New test `SurfaceCellAuthorityContractCutover.ComponentPlanBuildWritesNoFragmentDiagnosticsByDefault` (directional_surface_cell_producer_tests, gate row 1092).

## `M6-CP3-CB-246-P13-COMPLETE-COMPONENT-OUTPUT-EQUALITY` — serial versus parallel, one test

Diff [`Architecture_M6_CP3_CB246_P13_Complete_Component_Output_Equality_Exact.diff`](../Architecture_M6_CP3_CB246_P13_Complete_Component_Output_Equality_Exact.diff): SHA-256 `e40a2a279e064020f9f6dcc0a21b5c910b4df5ab10262c929637e8f7ce041b0c`, 20,083 B, +364/−0. It applies on the CB-245 postimage. Tests only.

| Path | Preimage git blob | Postimage git blob | Preimage SHA-256 | Postimage SHA-256 |
|---|---|---|---|---|
| `tests/SurfaceCellsPhase10Tests.cpp` | `4c872ad1` | `f0daa986` | `8f04fb5f115847e41bd57f2b6f30a2ec45e8a8bdf59bbe27e3e5b7141290a155` | `a33d8881685dcf246bb24bd6cbeae349ef668891ba129ea655b576ffe1ba171f` |

Content (CE2): new test `SurfaceCellAuthorityContractCutover.ProducedFeaturePairIsIdenticalUnderSerialAndParallelComponentExecution` (directional_surface_cell_producer_tests, gate row 1093). It runs row 172's configuration with one thread (serial) and two threads (parallel); both runs must produce, and the comparison is bitwise on doubles. The comparison's coverage is limited, and the DEFN lists the uncovered parts.

## `M6-CP3-CB-247-P13-FILL-SLACK-ASSERTIONS` — assert the ratio bound, no new test

Diff [`Architecture_M6_CP3_CB247_P13_Fill_Slack_Assertions_Exact.diff`](../Architecture_M6_CP3_CB247_P13_Fill_Slack_Assertions_Exact.diff): SHA-256 `5f46aa7f9ae195705a7702c6d15099cf1a09759d30f8ba5f910aada2e6493c13`, 1,832 B, +18/−0. It applies on the CB-246 postimage. Tests only.

| Path | Preimage git blob | Postimage git blob | Preimage SHA-256 | Postimage SHA-256 |
|---|---|---|---|---|
| `tests/SurfaceCellTracingDisplayTests.cpp` | `f8319cbd` | `692d6db6` | `2bbab6f4ab42b45f5aaf5920e478630efd2fb50a4b639fdbd5bcee9c9320756c` | `537c231f9eced0f94e2be6fdffb6ec5f121b423acf165780edcfd0d44aade0e3` |

Content (CE3): row 1087 asserts demand ≤ 10 × actual for all six printed ratios (actual > 0; overflow guarded). No test is added.

**Blob chain check.** The three diffs were applied in order in a scratch worktree at `ad8f77f18`, and every blob and SHA-256 above was observed. The worktree was removed.

## Gate: `gates/Architecture_M6_CP3_CB245_CB246_CB247_TB208_Component_Output_Equality_Full_Gate_Case_Manifest.tsv`

- 1093 rows, 1094 lines. Full SHA-256 `c7a93fe19739dacf0b5cc84bbfc4aab2848458fc1e00f2c844f7e3da5a085470`.
- The first 1091 rows are byte-identical to the TB207 TSV `6424dae4d073979dee9b455f0a1c59e3e63b1362425d3eef55c32c2f5f89312b`.
- Row 1092: `SurfaceCellAuthorityContractCutover.ComponentPlanBuildWritesNoFragmentDiagnosticsByDefault` (CB-245).
- Row 1093: `SurfaceCellAuthorityContractCutover.ProducedFeaturePairIsIdenticalUnderSerialAndParallelComponentExecution` (CB-246).
- Binary `directional_surface_cell_producer_tests`, identity prefix `defn-component-output-equality:` followed by the lowercase test id, expect `PASS`.
- RR4, asserted when the TSV was prepared: every row id, identity and (binary, test) pair is unique (0 duplicates).
- Neither new test is in the deferred ledger `Architecture_M6_CP3_RP01_Off_Gate_Deferred_Ledger_v5.tsv` (81 rows, SHA-256 `fd433f54…64ce`).
- Membership: 1093 gated rows + 81 deferred = **1174**. TB207 was 1172.

## Selector manifest

The `selector_manifest.py` tool regenerates a derived index over the byte-frozen `selectors/*.txt` files. It does not add gate TSVs, so it does not apply to this gate. Following the convention for the earlier gate TSVs, an additive prose entry was added to `Required_Green_Selector_Manifest.md`. Existing prose was not edited. The tool was not run.

## `M6-CP3-TB-EXEC-208` — artifact-only full gate on the CB-245, CB-246 and CB-247 package

**Inputs:**
- the CB-245 + CB-246 + CB-247 package (HEAD `ad8f77f18` beneath it);
- harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`;
- the 1093-row TSV above, membership 1174;
- TB-EXEC-207 comparator: result `15443438599` (run 46551817415), from the TB207 execution record.

**Criteria:**
- all 1093 rows PASS;
- rows 1–1091 are N1/N2-equal to TB-EXEC-207 result `15443438599`, after removing ONLY complete `M3_CP4AB_FRAGMENT_DIAG record=region_support_projection` records from the TB207 baseline raw logs;
- the candidate N3 tolerance is ZERO. Any `M3_CP4AB_FRAGMENT_DIAG` text in any candidate raw log is a STOP;
- receipts at rows 1045, 1050, 1056, 1067, 1072 and 1083–1087 are byte-identical to TB207;
- rows 1092 and 1093 PASS, with raw output recorded verbatim.

**Falsifiers.**
- Row 1092 RED: the gate is incomplete. STOP.
- Row 1093 RED on production: production output depends on thread count. A product finding, routed to TB-REV-208.
- Row 1093 RED on difference: UU3 is a real nondeterminism.
- Row 1087 RED: the capacity bound regressed.
- Any `M3_CP4AB_FRAGMENT_DIAG` text in a candidate raw log: STOP.

**Not allowed.** Running tests in the CB; changing other product code or diagnostics; raising the budget; a tier decision; φ weight or solver changes; wiring admission into product; dispatch or veto changes; A3 counts or breakpoints; corner ownership; sliver deletion; B1 or fallback repair; validator or test weakening; CP3/497/D0/H4/V5 promotion; gate credit before TB-REV-208.

**Verification.** The diff hashes, the blobs and the TSV checks above were run in this turn. The independent Haiku pass named in the closeout brief reported these as PASS, and I did not re-run it: hashes and blobs match; the chain applies and reverse-applies on `ad8f77f18`; `-fsyntax-only` gives 0 errors with warnings unchanged (21/27/24), which is not compile evidence; one product `-` line; no assertion removed; no plan identifiers; no CMake, header or fixture change; the new test names are unique. Compile and TB-EXEC-208 are pending.
